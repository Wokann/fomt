#include "hardware_display_state.hh"
#include "gbaio.h"
#include "scroll_state.hh"
#include "hardware_dma.hh"
#include <string.h>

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

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
#if defined(REGION_JP)
    "    .global __11ScrollStateUiP18HardwareLinkedListP20HardwareDisplayStatePUc\n"
    "    .thumb_func\n"
    "__11ScrollStateUiP18HardwareLinkedListP20HardwareDisplayStatePUc: @ 0x0807575C\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, r9\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x44\n"
    "    adds r6, r0, #0\n"
    "    adds r5, r1, #0\n"
    "    str r2, [r6]\n"
    "    str r3, [r6, #0x14]\n"
    "    adds r7, r6, #0\n"
    "    adds r7, #0x18\n"
    "    movs r0, #0\n"
    "    str r0, [r6, #0x18]\n"
    "    str r0, [r7, #4]\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x20\n"
    "    str r0, [r1, #4]\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_0807579A\n"
    "    lsls r4, r5, #6\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0807579E\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .Ljp_0807579E\n"
    ".Ljp_0807579A:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".Ljp_0807579E:\n"
    "    str r0, [r7]\n"
    "    str r0, [r7, #4]\n"
    "    add r0, r8\n"
    "    str r0, [r7, #0xc]\n"
    "    add r0, sp, #4\n"
    "    movs r1, #0\n"
    "    movs r2, #0x40\n"
    "    bl memset\n"
    "    ldr r4, [r7]\n"
    "    movs r0, #0x28\n"
    "    adds r0, r0, r6\n"
    "    mov r9, r0\n"
    "    lsls r1, r5, #3\n"
    "    mov sl, r1\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_080757D6\n"
    ".Ljp_080757C0:\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_080757CE\n"
    "    adds r0, r4, #0\n"
    "    add r1, sp, #4\n"
    "    movs r2, #0x40\n"
    "    bl memcpy\n"
    ".Ljp_080757CE:\n"
    "    subs r5, #1\n"
    "    adds r4, #0x40\n"
    "    cmp r5, #0\n"
    "    bne .Ljp_080757C0\n"
    ".Ljp_080757D6:\n"
    "    str r4, [r7, #4]\n"
    "    movs r4, #0\n"
    "    str r4, [r6, #0x28]\n"
    "    mov r0, r9\n"
    "    str r4, [r0, #4]\n"
    "    ldr r0, .Ljp_0807581C\n"
    "    mov r1, r9\n"
    "    str r0, [r1, #8]\n"
    "    ldr r0, [r6, #0x18]\n"
    "    movs r1, #0xff\n"
    "    mov r2, r8\n"
    "    bl memset\n"
    "    mov r0, sl\n"
    "    strh r0, [r6, #4]\n"
    "    ldr r0, .Ljp_08075820\n"
    "    strh r0, [r6, #6]\n"
    "    strh r4, [r6, #8]\n"
    "    movs r0, #1\n"
    "    negs r0, r0\n"
    "    strh r0, [r6, #0xa]\n"
    "    strh r4, [r6, #0xc]\n"
    "    movs r0, #0xa0\n"
    "    strh r0, [r6, #0xe]\n"
    "    ldr r0, [sp, #0x64]\n"
    "    str r0, [r6, #0x10]\n"
    "    adds r0, r6, #0\n"
    "    add sp, #0x44\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov r9, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
    ".Ljp_0807581C: .word __vt_25ScrollBufferUploadCommand\n"
    ".Ljp_08075820: .word 0x0000FFFF\n"
    "\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "\tthumb_func_start __11ScrollStateUiP18HardwareLinkedListP20HardwareDisplayStatePUc\n"
    "__11ScrollStateUiP18HardwareLinkedListP20HardwareDisplayStatePUc: @ 0x08075B00\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tsub sp, #0x44\n"
    "\tadds r6, r0, #0\n"
    "\tadds r5, r1, #0\n"
    "\tstr r2, [r6]\n"
    "\tstr r3, [r6, #0x14]\n"
    "\tadds r7, r6, #0\n"
    "\tadds r7, #0x18\n"
    "\tmovs r0, #0\n"
    "\tstr r0, [r6, #0x18]\n"
    "\tstr r0, [r7, #4]\n"
    "\tadds r1, r6, #0\n"
    "\tadds r1, #0x20\n"
    "\tstr r0, [r1, #4]\n"
    "\tcmp r5, #0\n"
    "\tbeq .L08075B3E\n"
    "\tlsls r4, r5, #6\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .L08075B42\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .L08075B42\n"
    ".L08075B3E:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".L08075B42:\n"
    "\tstr r0, [r7]\n"
    "\tstr r0, [r7, #4]\n"
    "\tadd r0, r8\n"
    "\tstr r0, [r7, #0xc]\n"
    "\tadd r0, sp, #4\n"
    "\tmovs r1, #0\n"
    "\tmovs r2, #0x40\n"
    "\tbl memset\n"
    "\tldr r4, [r7]\n"
    "\tmovs r0, #0x28\n"
    "\tadds r0, r0, r6\n"
    "\tmov sb, r0\n"
    "\tlsls r1, r5, #3\n"
    "\tmov sl, r1\n"
    "\tcmp r5, #0\n"
    "\tbeq .L08075B7A\n"
    ".L08075B64:\n"
    "\tcmp r4, #0\n"
    "\tbeq .L08075B72\n"
    "\tadds r0, r4, #0\n"
    "\tadd r1, sp, #4\n"
    "\tmovs r2, #0x40\n"
    "\tbl memcpy\n"
    ".L08075B72:\n"
    "\tsubs r5, #1\n"
    "\tadds r4, #0x40\n"
    "\tcmp r5, #0\n"
    "\tbne .L08075B64\n"
    ".L08075B7A:\n"
    "\tstr r4, [r7, #4]\n"
    "\tmovs r4, #0\n"
    "\tstr r4, [r6, #0x28]\n"
    "\tmov r0, sb\n"
    "\tstr r4, [r0, #4]\n"
    "\tldr r0, .L08075BC0 @ =__vt_25ScrollBufferUploadCommand\n"
    "\tmov r1, sb\n"
    "\tstr r0, [r1, #8]\n"
    "\tldr r0, [r6, #0x18]\n"
    "\tmovs r1, #0xff\n"
    "\tmov r2, r8\n"
    "\tbl memset\n"
    "\tmov r0, sl\n"
    "\tstrh r0, [r6, #4]\n"
    "\tldr r0, .L08075BC4 @ =0x0000FFFF\n"
    "\tstrh r0, [r6, #6]\n"
    "\tstrh r4, [r6, #8]\n"
    "\tmovs r0, #1\n"
    "\trsbs r0, r0, #0\n"
    "\tstrh r0, [r6, #0xa]\n"
    "\tstrh r4, [r6, #0xc]\n"
    "\tmovs r0, #0xa0\n"
    "\tstrh r0, [r6, #0xe]\n"
    "\tldr r0, [sp, #0x64]\n"
    "\tstr r0, [r6, #0x10]\n"
    "\tadds r0, r6, #0\n"
    "\tadd sp, #0x44\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r1}\n"
    "\tbx r1\n"
    "\t.align 2, 0\n"
    ".L08075BC0: .word __vt_25ScrollBufferUploadCommand\n"
    ".L08075BC4: .word 0x0000FFFF\n"
    "\n"
#endif
);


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

ScrollBufferUploadCommand::ScrollBufferUploadCommand() {}
