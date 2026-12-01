#pragma implementation "scroll_buffer_upload.hh"
#include "hardware_display_state.hh"
#include "gbaio.h"
#include "scroll_state.hh"
#include "hardware_dma.hh"
#include <string.h>
#include "allocation_failure.hh"

static inline void SetScrollBufferTransfers(ScrollBufferUploadCommand * command,
    void const * first, void * target, u32 bytes,
    void const * second, void * other_target, u32 other_bytes)
{
    command->first_source = first;
    command->first_destination = target;
    command->first_bytes = bytes;
    command->second_source = second;
    command->second_destination = other_target;
    command->second_bytes = other_bytes;
}

static inline void * AllocateScrollBufferBytes(u32 bytes)
{
    void * memory = malloc(bytes);
    if (memory == nullptr)
        memory = RetryMemoryAllocation(bytes);
    return memory;
}

inline ScrollBufferRow * ScrollBufferRowAllocator::Allocate(u32 count) const
{
    return count != 0
        ? static_cast<ScrollBufferRow *>(AllocateScrollBufferBytes(count * sizeof(ScrollBufferRow)))
        : nullptr;
}

inline ScrollBufferRowStorage::ScrollBufferRowStorage(u32 count,
    ScrollBufferRowAllocator const & allocator)
    : first(nullptr), last(nullptr), allocation(allocator)
{
    first = allocation.Allocate(count);
    last = first;
    allocation.end = reinterpret_cast<ScrollBufferRow *>(
        reinterpret_cast<uptr>(first) + count * sizeof(ScrollBufferRow));
}

inline void ScrollBufferRows::InitializeRows(u32 count, ScrollBufferRow const & value)
{
    last = uninitialized_fill_n_ptrs(first, count, value);
}

inline ScrollBufferRows::ScrollBufferRows(u32 count)
    : ScrollBufferRowStorage(count, ScrollBufferRowAllocator())
{
    InitializeRows(count);
}

ScrollState::ScrollState(u32 count, HardwareLinkedList * commands,
    HardwareDisplayState * display, u8 * destination)
    : commands(commands), display(display), rows(count), upload()
{
    memset(rows.first, 0xFF, count * sizeof(ScrollBufferRow));
    height = count * 8;
    last_rendered_position = 0xFFFF;
    hardware_position = 0;
    scroll_offset = -1;
    position = 0;
    bottom_limit = 160;
    this->destination = destination;
}


static inline bool IsScrollBufferUploadQueued(ScrollBufferUploadCommand const & command)
{
    return command.previous_slot != nullptr;
}

extern "C" void UploadScrollBufferRows(ScrollState * state, i32 first, i32 last)
{
    if (IsScrollBufferUploadQueued(state->upload) || (first == 0 && last == 0))
        return;
    // Preserve the original arithmetic for requests wider than one screen block.
    if (last - first > 32)
        first = last + 32;
    u32 wrapped = last & 31;
    i32 count = last - first;
    if (wrapped < static_cast<u32>(count) && wrapped != 0) {
        i32 before_wrap = count - wrapped;
        SetScrollBufferTransfers(&state->upload,
            &state->rows[first],
            state->destination + (32 - before_wrap) * 64, before_wrap * 64,
            &state->rows[first + before_wrap],
            state->destination, wrapped * 64);
        state->commands->Append(&state->upload);
    } else {
        SetScrollBufferTransfers(&state->upload,
            &state->rows[first],
            state->destination + (first & 31) * 64, count * 64,
            nullptr, nullptr, 0);
        state->commands->Append(&state->upload);
    }
    state->scroll_offset = state->position - state->position % 8;
}

extern "C" void SetScrollPosition(ScrollState * state, i16 position)
{
    if (position + 160 > state->bottom_limit) {
        state->hardware_position = 96;
        return;
    }
    state->hardware_position = position % 256;
    if (state->hardware_position != state->last_rendered_position) {
        u16 offset = state->hardware_position;
        if (state->display != nullptr)
            state->display->SetVerticalOffset(1, offset);
        else
            REG_BG1VOFS = offset;
        state->last_rendered_position = state->hardware_position;
    }
    i32 top = position - 48;
    if (top <= 0 || state->bottom_limit <= 256)
        state->position = 0;
    else if (position + 208 >= state->bottom_limit)
        state->position = state->bottom_limit - 256;
    else
        state->position = top;

    if (state->position != state->scroll_offset) {
        i32 first = 0;
        i32 last = 0;
        if (state->scroll_offset < 0) {
            first = state->position / 8;
            last = (state->position + 256) / 8;
        } else if (state->position > state->scroll_offset) {
            if (state->position - state->scroll_offset > 7) {
                first = (state->scroll_offset + 256) / 8;
                last = (state->position + 256) / 8;
            }
        } else if (state->scroll_offset > state->position) {
            if (state->scroll_offset - state->position > 7) {
                first = state->position / 8;
                last = state->scroll_offset / 8;
            }
        }
        UploadScrollBufferRows(state, first, last);
    }
}

extern "C" void ResetScrollPosition(ScrollState * state, i32 value)
{
    state->last_rendered_position = 0xFFFF;
    state->scroll_offset = -1;
    SetScrollPosition(state, static_cast<i16>(value));
}

extern "C" void ClearScrollBuffer(ScrollState * state)
{
    u8 * first = reinterpret_cast<u8 *>(state->rows.first);
    u8 * last = reinterpret_cast<u8 *>(state->rows.last);
    u32 size = ((last - first) >> 6) << 6;
    memset(first, 0xFF, size);
}

ScrollBufferUploadCommand::~ScrollBufferUploadCommand() {}

bool ScrollBufferUploadCommand::Run()
{
    CopyHardwareDma3(first_source, first_destination, first_bytes);
    if (second_destination != nullptr)
        CopyHardwareDma3(second_source, second_destination, second_bytes);
    return false;
}

extern "C" void SetScrollBottomLimit(ScrollState * state, i16 limit)
{
    if (limit <= state->height)
        state->bottom_limit = limit;
    else
        state->bottom_limit = state->height;
    if (state->bottom_limit < 160)
        state->bottom_limit = 160;
}

void ScrollBufferUploadCommand::SetTransfers(void const * first, void * target, u32 bytes,
    void const * second, void * other_target, u32 other_bytes)
{
    SetScrollBufferTransfers(this, first, target, bytes, second, other_target, other_bytes);
}
