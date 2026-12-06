#include "prelude.h"
#include "hardware_context.hh"
#include "hardware_manager.hh"
#include "hardware_sprite_buffer.hh"
#include "gbaio.h"

#include <new>

HardwareContext::HardwareContext()
{
    struct HardwareCoreState * state = new HardwareCoreState(30, 4, 0, 0x20);
    u16 status = state->display.status;
    status |= DISPSTAT_VBLANK_INTR;
    state->display.status = status;
    REG_DISPSTAT = status;
    this->state = state;
}

HardwareContext::HardwareContext(HardwareInputRepeatParameters const & input)
{
    struct HardwareCoreState * state = new HardwareCoreState(input.delay, input.interval, 0, 0x20);
    u16 status = state->display.status;
    status |= DISPSTAT_VBLANK_INTR;
    state->display.status = status;
    REG_DISPSTAT = status;
    this->state = state;
}

HardwareContext::HardwareContext(HardwareSpriteBufferParameters const & buffer)
{
    struct HardwareCoreState * state = new HardwareCoreState(30, 4, buffer);
    u16 status = state->display.status;
    status |= DISPSTAT_VBLANK_INTR;
    state->display.status = status;
    REG_DISPSTAT = status;
    this->state = state;
}

HardwareContext::HardwareContext(HardwareInputRepeatParameters const & input,
    HardwareSpriteBufferParameters const & buffer)
{
    struct HardwareCoreState * state = new HardwareCoreState(input.delay, input.interval, buffer);
    u16 status = state->display.status;
    status |= DISPSTAT_VBLANK_INTR;
    state->display.status = status;
    REG_DISPSTAT = status;
    this->state = state;
}

HardwareContext::~HardwareContext()
{
    delete state;
}

static inline void ApplyDisplayOnNextFrame(HardwareCoreState * state, HardwareDisplayState * display)
{
    HardwareDisplayCommand command(display);
    HardwareManagerOwner * manager = &state->manager;
    GetHardwareManagerFrameCommands(manager)->Append(&command);
    WaitForHardwareVBlank(manager);
}

void EnableHardwareForcedBlank(HardwareContext * owner)
{
    HardwareCoreState * state = owner->state;
    HardwareDisplayState * display = &state->display;
    u16 clear_bits = 0;
    u16 previous = display->control.dispcnt;
    u16 set_bits = DISPCNT_FORCED_BLANK;
    u16 flags = (previous & static_cast<u16>(~clear_bits)) | set_bits;
    WriteHardwareDisplayHalfword(display->control.dispcnt, flags);
    ApplyDisplayOnNextFrame(state, display);
}

void DisableHardwareForcedBlank(HardwareContext * owner)
{
    HardwareCoreState * state = owner->state;
    HardwareDisplayState * display = &state->display;
    u16 set_bits = 0;
    // Preserve the separate DISPCNT shadow halfword read.
    u16 control = static_cast<u16 const volatile &>(display->control.dispcnt);
    u16 preserve = static_cast<u16>(~DISPCNT_FORCED_BLANK);
    WriteHardwareDisplayHalfword(display->control.dispcnt, (preserve & control) | set_bits);
    ApplyDisplayOnNextFrame(state, display);
}

void UpdateHardwareFrame(struct HardwareContext * owner)
{
    struct HardwareCoreState * state = owner->state;
    HardwareDisplayCommand display(&state->display);
    HardwareSpriteBufferCommand sprite(&state->sprite_buffer);
    HardwareDmaQueueCommand dma(&state->dma_queue);
    HardwareLinkedList commands;

    AppendHardwareLink(&commands, &state->links);
    AppendHardwareLink(&commands, &display);
    AppendHardwareLink(&commands, &dma);
    AppendHardwareLink(&commands, &sprite);

    HardwareManagerOwner * manager = &state->manager;
    GetHardwareManagerFrameCommands(manager)->Append(&commands);
    WaitForHardwareVBlank(manager);
    GetHardwareManagerFrameCommands(manager)->Remove(&commands);

    // The list and commands unlink in reverse construction order at scope exit.
}

void UpdateHardwareInput(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    UpdateHardwareKeyRepeat(&state->input);
}

u32 GetHardwareHeldKeys(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return state->input.held;
}

u32 GetHardwarePressedKeys(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return state->input.pressed;
}

u32 GetHardwareRepeatedKeys(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return state->input.repeated;
}

struct HardwareCoreState * GetHardwareCoreState(void * const * state_slot)
{
    return static_cast<HardwareCoreState *>(*state_slot);
}

void SetHardwareRepeatDelay(void * const * state_slot, u16 value)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    SetHardwareKeyRepeatDelay(&state->input, value);
}

void SetHardwareRepeatInterval(void * const * state_slot, u16 value)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    SetHardwareKeyRepeatInterval(&state->input, value);
}

u16 GetHardwareRepeatDelay(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return state->input.repeat_delay;
}

u16 GetHardwareRepeatInterval(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return state->input.repeat_interval;
}

struct HardwareDmaQueue * GetHardwareDmaQueue(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->dma_queue;
}

struct HardwareDisplayState * GetHardwareDisplayState(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->display;
}

struct HardwareSpriteBufferState * GetHardwareSpriteBuffer(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->sprite_buffer;
}

struct HardwareDmaQueue * func_08008928(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->dma_queue;
}

struct HardwareDisplayState * func_08008930(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->display;
}

struct HardwareSpriteBufferState * func_08008938(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->sprite_buffer;
}

struct HardwareLinkedList * GetHardwareCommandList(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->links;
}

struct HardwareInterruptList * GetHardwareInterruptList(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return GetHardwareManagerFrameCommands(&state->manager);
}

struct HardwareLinkedList * func_08008960(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return &state->links;
}

struct HardwareInterruptList * func_0800896C(void * const * state_slot)
{
    struct HardwareCoreState * state = static_cast<HardwareCoreState *>(*state_slot);
    return GetHardwareManagerFrameCommands(&state->manager);
}
