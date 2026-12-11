#include "prelude.h"
#include "gbaio.h"
#include "thumb_register_scope.h"
#include "ui_state.hh"
#pragma implementation "ui_text_window.hh"
#include "ui_text_window.hh"

static inline void FillUiTextWindowTilemap(void * destination, u32 value)
{
    // The native window clears the first ten rows of its screen block.
    CpuFastSet(&value, destination, (CPUSET_SRC_FIXED | 0xA0));
}

static inline void UploadUiTextWindowPalette(u32 palette)
{
    CpuFastSet(gUiSharedPalette, BG_PLTT_BANKS[palette], PLTT_SIZE_4BPP / sizeof(u32));
}

bool UiTextWindowBorderCommand::Run()
{
    u16 entry = ((first_tile + 3) & 0x3FF) | (palette << 12);
    u32 value = entry | (static_cast<u32>(entry) << 16);
    FillUiTextWindowTilemap(BG_SCREEN_BLOCKS[screen_block],
        value);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[screen_block],
        x, 0, width, height, first_tile, palette);
    UploadUiTextWindowPalette(palette);
    return false;
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    "    .align 2, 0\n"
    "    .global __12UiTextWindowiiUiUiUiUiUiUi\n"
    "    .thumb_func\n"
    "__12UiTextWindowiiUiUiUiUiUiUi:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #12\n"
    "    mov\tip, r0\n"
    "    ldr\tr0, [sp, #44]\t@ 0x2c\n"
    "    ldr\tr5, [sp, #48]\t@ 0x30\n"
    "    ldr\tr4, [sp, #52]\t@ 0x34\n"
    "    ldr\tr6, [sp, #56]\t@ 0x38\n"
    "    movs\tr7, #0\n"
    "    mov\tr9, r7\n"
    "    mov\tr7, ip\n"
    "    strh\tr1, [r7, #0]\n"
    "    strh\tr2, [r7, #2]\n"
    "    strh\tr3, [r7, #4]\n"
    "    strh\tr0, [r7, #6]\n"
    "    movs\tr0, #3\n"
    "    ands\tr5, r0\n"
    "    ldrb\tr0, [r7, #8]\n"
    "    movs\tr1, #4\n"
    "    negs\tr1, r1\n"
    "    mov\tr8, r1\n"
    "    mov\tr2, r8\n"
    "    ands\tr2, r0\n"
    "    orrs\tr2, r5\n"
    "    adds\tr0, r4, #0\n"
    "    movs\tr7, #31\n"
    "    ands\tr0, r7\n"
    "    lsls\tr0, r0, #2\n"
    "    subs\tr1, #121\t@ 0x79\n"
    "    ands\tr2, r1\n"
    "    orrs\tr2, r0\n"
    "    mov\tr8, r2\n"
    "    mov\tr0, ip\n"
    "    strb\tr2, [r0, #8]\n"
    "    lsrs\tr1, r4, #3\n"
    "    movs\tr0, #3\n"
    "    ands\tr1, r0\n"
    "    lsls\tr1, r1, #7\n"
    "    mov\tr2, ip\n"
    "    ldrh\tr0, [r2, #8]\n"
    "    ldr r3, .Ltext_window_0\n"
    "    ands\tr3, r0\n"
    "    orrs\tr3, r1\n"
    "    strh\tr3, [r2, #8]\n"
    "    movs\tr0, #7\n"
    "    ands\tr4, r0\n"
    "    lsls\tr4, r4, #6\n"
    "    adds\tr4, #20\n"
    "    ldr r7, .Ltext_window_1\n"
    "    str\tr7, [sp, #0]\n"
    "    lsls\tr4, r4, #9\n"
    "    ldr\tr5, [r2, #8]\n"
    "    ldr r0, .Ltext_window_2\n"
    "    ands\tr5, r0\n"
    "    orrs\tr5, r4\n"
    "    str\tr5, [r2, #8]\n"
    "    movs\tr0, #15\n"
    "    ands\tr6, r0\n"
    "    lsls\tr6, r6, #3\n"
    "    ldrb\tr0, [r2, #10]\n"
    "    movs\tr1, #121\t@ 0x79\n"
    "    negs\tr1, r1\n"
    "    mov\tsl, r1\n"
    "    mov\tr2, sl\n"
    "    ands\tr2, r0\n"
    "    orrs\tr2, r6\n"
    "    mov\tsl, r2\n"
    "    mov\tr6, ip\n"
    "    strb\tr2, [r6, #10]\n"
    "    movs\tr0, #255\t@ 0xff\n"
    "    ldr\tr1, [sp, #60]\t@ 0x3c\n"
    "    ands\tr1, r0\n"
    "    lsls\tr1, r1, #7\n"
    "    ldrh\tr2, [r6, #10]\n"
    "    ldr r0, .Ltext_window_3\n"
    "    ands\tr0, r2\n"
    "    orrs\tr0, r1\n"
    "    strh\tr0, [r6, #10]\n"
    "    ldrb\tr1, [r6, #11]\n"
    "    movs\tr0, #127\t@ 0x7f\n"
    "    ands\tr0, r1\n"
    "    strb\tr0, [r6, #11]\n"
    "    ldrb\tr1, [r6, #12]\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r1\n"
    "    strb\tr0, [r6, #12]\n"
    "    movs\tr7, #0\n"
    "    strb\tr7, [r6, #13]\n"
    "    mov\tr2, ip\n"
    "    adds\tr2, #16\n"
    "    mov\tr0, r9\n"
    "    str\tr0, [r6, #16]\n"
    "    str\tr0, [r2, #4]\n"
    "    ldr r0, .Ltext_window_4\n"
    "    str\tr0, [r2, #8]\n"
    "    adds\tr1, r2, #0\n"
    "    adds\tr1, #16\n"
    "    str\tr1, [r2, #12]\n"
    "    mov\tr6, r9\n"
    "    str\tr6, [r1, #4]\n"
    "    ldr r0, .Ltext_window_5\n"
    "    str\tr0, [r1, #8]\n"
    "    mov\tr0, ip\n"
    "    adds\tr0, #28\n"
    "    str\tr0, [r2, #16]\n"
    "    str\tr1, [r2, #20]\n"
    "    lsls\tr3, r3, #23\n"
    "    lsrs\tr3, r3, #30\n"
    "    lsls\tr5, r5, #13\n"
    "    lsrs\tr7, r5, #22\n"
    "    lsls\tr3, r3, #9\n"
    "    adds\tr2, r3, r7\n"
    "    ldr r0, .Ltext_window_6\n"
    "    ldr\tr0, [r0, #0]\n"
    "    lsrs\tr5, r0, #5\n"
    "    movs\tr4, #0\n"
    "    ldr\tr0, [sp, #60]\t@ 0x3c\n"
    "    cmp\tr0, #1\n"
    "    bne .Ltext_window_7\n"
    "    movs\tr4, #1\n"
    ".Ltext_window_7:\n"
    "    mov\tr1, ip\n"
    "    adds\tr1, #44\t@ 0x2c\n"
    "    ldr r0, .Ltext_window_8\n"
    "    ldr\tr3, [r0, #0]\n"
    "    lsls\tr2, r2, #5\n"
    "    movs\tr0, #192\t@ 0xc0\n"
    "    lsls\tr0, r0, #19\n"
    "    adds\tr2, r2, r0\n"
    "    mov\tr6, r9\n"
    "    mov\tr0, ip\n"
    "    str\tr6, [r0, #44]\t@ 0x2c\n"
    "    str\tr6, [r1, #4]\n"
    "    ldr r0, .Ltext_window_9\n"
    "    str\tr0, [r1, #8]\n"
    "    str\tr3, [r1, #12]\n"
    "    str\tr2, [r1, #16]\n"
    "    strb\tr5, [r1, #20]\n"
    "    strb\tr4, [r1, #21]\n"
    "    movs\tr2, #0\n"
    "    strb\tr2, [r1, #22]\n"
    "    mov\tr6, ip\n"
    "    movs\tr1, #0\n"
    "    ldrsh\tr0, [r6, r1]\n"
    "    cmp\tr0, #0\n"
    "    bge .Ltext_window_10\n"
    "    adds\tr0, #7\n"
    ".Ltext_window_10:\n"
    "    asrs\tr0, r0, #3\n"
    "    str\tr0, [sp, #4]\n"
    "    mov\tr2, ip\n"
    "    movs\tr0, #2\n"
    "    ldrsh\tr6, [r2, r0]\n"
    "    cmp\tr6, #0\n"
    "    bge .Ltext_window_11\n"
    "    adds\tr6, #7\n"
    ".Ltext_window_11:\n"
    "    asrs\tr6, r6, #3\n"
    "    str\tr6, [sp, #8]\n"
    "    mov\tr1, ip\n"
    "    ldrh\tr4, [r1, #4]\n"
    "    lsrs\tr4, r4, #3\n"
    "    ldrh\tr1, [r1, #6]\n"
    "    lsrs\tr1, r1, #3\n"
    "    mov\tr2, r8\n"
    "    lsls\tr3, r2, #25\n"
    "    lsrs\tr3, r3, #27\n"
    "    mov\tr6, sl\n"
    "    lsls\tr5, r6, #25\n"
    "    mov\tr2, ip\n"
    "    adds\tr2, #68\t@ 0x44\n"
    "    mov\tr0, r9\n"
    "    mov\tr6, ip\n"
    "    str\tr0, [r6, #68]\t@ 0x44\n"
    "    str\tr0, [r2, #4]\n"
    "    ldr r0, .Ltext_window_12\n"
    "    str\tr0, [r2, #8]\n"
    "    ldr\tr0, [sp, #4]\n"
    "    str\tr0, [r2, #12]\n"
    "    ldr\tr6, [sp, #8]\n"
    "    str\tr6, [r2, #16]\n"
    "    str\tr4, [r2, #20]\n"
    "    str\tr1, [r2, #24]\n"
    "    movs\tr0, #31\n"
    "    ands\tr3, r0\n"
    "    ldrb\tr1, [r2, #28]\n"
    "    subs\tr0, #63\t@ 0x3f\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r3\n"
    "    strb\tr0, [r2, #28]\n"
    "    ldr\tr1, [sp, #0]\n"
    "    ands\tr7, r1\n"
    "    lsls\tr3, r7, #5\n"
    "    ldrh\tr1, [r2, #28]\n"
    "    ldr r0, .Ltext_window_13\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r3\n"
    "    strh\tr0, [r2, #28]\n"
    "    lsrs\tr5, r5, #28\n"
    "    lsls\tr5, r5, #15\n"
    "    ldr\tr0, [r2, #28]\n"
    "    ldr r1, .Ltext_window_14\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r5\n"
    "    str\tr0, [r2, #28]\n"
    "    mov\tr0, ip\n"
    "    add\tsp, #12\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r1}\n"
    "    bx\tr1\n"
    "    .align 2, 0\n"
    ".Ltext_window_0: .word 0xFFFFFE7F\n"
    ".Ltext_window_1: .word 0x000003FF\n"
    ".Ltext_window_2: .word 0xFFF801FF\n"
    ".Ltext_window_3: .word 0xFFFF807F\n"
    ".Ltext_window_4: .word __vt_18HardwareLinkedList\n"
    ".Ltext_window_5: .word __vt_12HardwareLink\n"
    ".Ltext_window_6: .word gUiSharedTileByteCount\n"
    ".Ltext_window_8: .word gUiSharedTiles\n"
    ".Ltext_window_9: .word __vt_29UiTextWindowTileUploadCommand\n"
    ".Ltext_window_12: .word __vt_25UiTextWindowBorderCommand\n"
    ".Ltext_window_13: .word 0xFFFF801F\n"
    ".Ltext_window_14: .word 0xFFF87FFF\n"
);

static inline void StoreUiTextWindowHalfword(volatile u16 * destination, u32 value)
{
    *destination = value;
}

static inline void StoreUiTextWindowBackgroundRegister(HardwareDisplayState * display,
    u32 layer_offset, u32 register_offset, u32 value)
{
    // Calculate the indexed register offset before adding the display-shadow base.
    *reinterpret_cast<u16 *>((layer_offset + register_offset) + reinterpret_cast<uptr>(display)) = value;
}

// The original also writes the halfword to its local staging slot.
#define STAGE_UI_WINDOW_BG(staging, display, layer, reg, value) ({ \
    volatile u16 * slot = (staging); \
    u32 flags = (value); \
    StoreUiTextWindowHalfword(slot, flags); \
    StoreUiTextWindowBackgroundRegister(display, layer, reg, flags); \
    0; \
})
#define STAGE_UI_WINDOW_REG(staging, destination, value) ({ \
    volatile u16 * slot = (staging); \
    u32 flags = (value); \
    StoreUiTextWindowHalfword(slot, flags); \
    (destination) = flags; \
    0; \
})

struct UiTextWindowRegisterStaging {
    HardwareDisplayRegisterValue value;
    u8 background_configuration;
};

u32 UiTextWindow::Update(HardwareDisplayState * display, HardwareLinkedList * uploads,
    HardwareLinkedList * commands)
{
    enum { EnableWindow0 = 1 << 13, WindowAllLayers = 63, WindowBlend = 1 << 5 };
    UiTextWindowRegisterStaging staging;
    i32 layer, open_height, open_width, y, x;
    i32 upload_mode, empty;
    u32 opening_frame;
    u16 previous_y;
    u8 configuration;
    i32 background_mask;
    u16 * window_inside;

    switch (phase) {
    case HIDDEN:
        break;
    case OPENING:
        if (frame > 8)
            phase = VISIBLE;
        else
            frame++;
        break;
    case CLOSING:
        if (!frame)
            phase = HIDDEN;
        else
            frame--;
        break;
    }

    HardwareLinkedList * pending = &pending_uploads;
    empty = 0;
    if (pending->first == &pending->sentinel)
        empty = 1;
    if (!empty)
        uploads->Splice(pending);

    if (phase) {
        // Preserve the allocation of the value shared by scroll setup and height calculation.
        THUMB_REGISTER_SCOPE(4, open_height = 0);
        // This packed byte supplies both the background index and the screen block.
        configuration = *(reinterpret_cast<u8 const *>(this)
            + offsetof(UiTextWindow, height) + sizeof(height));
        layer = background;
        {
            register u32 flags asm("r0") = DISPCNT_BG0_ON << layer;
            register u32 window asm("r3") = EnableWindow0;
            // Update DISPCNT with the original halfword access and scratch registers.
            asm volatile(
                "add r1, %2, #0\n\t"
                "orr %0, r1\n\t"
                "mov r5, %1\n\t"
                "ldrh r1, [r5, %3]\n\t"
                "orr %0, r1\n\t"
                "strh %0, [r5, %3]"
                : "+l"(flags)
                : "h"(display), "l"(window), "I"(offsetof(HardwareDisplayState, registers)
                    + offsetof(HardwareDisplayRegisters, control))
                : "r1", "r5", "cc", "memory");
        }
        {
            u32 control_offset = layer * 2;
            u32 scroll_offset = layer * 4;
            STAGE_UI_WINDOW_BG(&staging.value.value, display, control_offset,
                offsetof(HardwareDisplayRegisters, background_control),
                BGCNT_CHARBASE(character_block)
                    | BGCNT_SCREENBASE(((static_cast<u32>(configuration) << 25) >> 27))
                    | BGCNT_MOSAIC);
            STAGE_UI_WINDOW_BG(&staging.value.value, display, scroll_offset,
                offsetof(HardwareDisplayRegisters, background_scroll), open_height);
            {
                UiTextWindowRegisterStaging * saved = &staging;
                u32 y_scroll = -static_cast<i32>(previous_y = position.y);
                saved->value.value = y_scroll;
                StoreUiTextWindowBackgroundRegister(display, scroll_offset,
                    offsetof(HardwareDisplayRegisters, background_scroll) + sizeof(u16), y_scroll);
                // Retain the frame register used by both open-size calculations.
                THUMB_REGISTER_SCOPE(4, opening_frame = frame);
                saved->background_configuration = configuration;
            }
        }

        if (opening_frame > 8) {
            STAGE_UI_WINDOW_REG(&staging.value.value, display->registers.window_horizontal[0],
                (position.x << 8) | (position.x + width));
            STAGE_UI_WINDOW_REG(&staging.value.value, display->registers.window_vertical[0],
                (previous_y << 8) | (previous_y + height));
        } else {
            open_height = (height * opening_frame) / 9;
            {
                i32 y_coordinate = static_cast<i16>(position.y);
                register i32 center asm("r5") = y_coordinate + (y_coordinate + height);
                // Divide both signed values by two with truncation toward zero.
                // Keep the height and center in the registers used by the original.
                asm (
                    "lsr r0, %0, #31\n\t"
                    "add %0, %0, r0\n\t"
                    "asr %0, %0, #1\n\t"
                    "mov r3, %1\n\t"
                    "lsr r0, r3, #31\n\t"
                    "add r0, %1\n\t"
                    "asr r0, r0, #1\n\t"
                    "sub %0, %0, r0"
                    : "+l"(center)
                    : "h"(open_height)
                    : "r0", "r3", "cc");
                y = center;
            }
            open_width = (width * opening_frame) / 9;
            x = (static_cast<i16>(position.x) + (static_cast<i16>(position.x) + width)) / 2
                - open_width / 2;
            STAGE_UI_WINDOW_REG(&staging.value.value, display->registers.window_horizontal[0],
                (static_cast<u32>(x) << 8) | (x + open_width));
            STAGE_UI_WINDOW_REG(&staging.value.value, display->registers.window_vertical[0],
                (static_cast<u32>(y) << 8) | (y + open_height));
        }

        {
            volatile u16 * value = &staging.value.value;
            StoreUiTextWindowHalfword(value, WindowAllLayers);
            window_inside = &display->registers.window_inside;
            *window_inside = WindowAllLayers;
        }
        {
            UiTextWindowRegisterStaging * saved = &staging;
            background_mask = saved->background_configuration;
            background_mask = 1 << ((static_cast<u32>(background_mask) << 30) >> 30);
            u32 visible_layers = WindowAllLayers & ~background_mask;
            saved->value.value = visible_layers;
            display->registers.window_outside = visible_layers;
        }
        upload_mode = mode;
        if (upload_mode == 2) {
            // Keep the inside mask in its original register through the blend write.
            THUMB_REGISTER_SCOPE(5, *window_inside |= WindowBlend);
            {
                register u32 blend asm("r4") = background_mask | (1u << 6)
                    | (BLDCNT_TGT1_ALL << 8) | (8u << 16) | (8u << 24);
                // Update BLDCNT and BLDALPHA in one aligned word write.
                asm volatile(
                    "mov r5, %1\n\t"
                    "str %0, [r5, %2]"
                    :
                    : "l"(blend), "h"(display), "I"(offsetof(HardwareDisplayState, registers)
                        + offsetof(HardwareDisplayRegisters, blend_control))
                    : "r5", "memory");
            }
        }
        if (upload_mode == 1) {
            UiTextWindowTileUploadCommand * tile_upload = &upload;
            if (!tile_upload->IsLinked()) {
                register HardwareLinkedListVTable const * vtable asm("r0");
                // Load the append dispatch table with the original scratch register.
                asm (
                    "mov r1, %1\n\t"
                    "ldr %0, [r1, %2]"
                    : "=l"(vtable)
                    : "h"(commands), "I"(offsetof(HardwareLinkedList, first) - sizeof(vtable))
                    : "r1");
                vtable->append(commands, tile_upload);
            }
        }
    } else {
        display->registers.control.dispcnt &= ~(DISPCNT_BG0_ON << background);
        UiTextWindowTileUploadCommand * tile_upload = &upload;
        if (tile_upload->IsLinked()) {
            register HardwareLinkedListVTable const * vtable asm("r0");
            // The hidden path reads the same dispatch table through a different register.
            asm (
                "mov r4, %1\n\t"
                "ldr %0, [r4, %2]"
                : "=l"(vtable)
                : "h"(commands), "I"(offsetof(HardwareLinkedList, first) - sizeof(vtable))
                : "r4");
            vtable->remove(commands, tile_upload);
        }
    }
    return phase;
}

#undef STAGE_UI_WINDOW_REG
#undef STAGE_UI_WINDOW_BG


void UiTextWindow::Open()
{
    u32 previous = phase;
    if (previous == HIDDEN) {
        u32 copy_mode = mode;
        if (copy_mode != 1)
            pending_uploads.Append(&upload);
        pending_uploads.Append(&border);
        frame = previous;
    }
    switch (phase) {
    case HIDDEN:
    case OPENING:
    case CLOSING:
        phase = OPENING;
        break;
    case VISIBLE:
        break;
    default:
        break;
    }
}

void UiTextWindow::OpenImmediate()
{
    Open();
    phase = VISIBLE;
    frame = 9;
}

void UiTextWindow::Close()
{
    if (phase != HIDDEN)
        phase = CLOSING;
}

void UiTextWindow::CloseImmediate()
{
    if (phase != HIDDEN)
        phase = HIDDEN;
}

void UiPosition::Set(u32 x, u32 y)
{
    this->x = x;
    this->y = y;
}

void UiPosition::Offset(u32 dx, u32 dy)
{
    x += dx;
    y += dy;
}

ControlWidget::ControlWidget(i32 x, i32 y, u32 width, u32 height,
    u32 background, u32 screen, u32 palette, u32 mode)
    : state(new UiTextWindow(x, y, width, height, background, screen, palette, mode))
{
}

ControlWidget::~ControlWidget()
{
    delete state;
}

u32 ControlWidget::GetPhase() const
{
    return state->phase;
}

u32 ControlWidget::Update(HardwareDisplayState * display,
    HardwareLinkedList * uploads, HardwareLinkedList * commands)
{
    return state->Update(display, uploads, commands);
}

void ControlWidget::Open()
{
    state->Open();
}

void ControlWidget::OpenImmediate()
{
    state->OpenImmediate();
}

void ControlWidget::Close()
{
    state->Close();
}

void ControlWidget::CloseImmediate()
{
    state->CloseImmediate();
}

i32 ControlWidget::GetX() const
{
    return static_cast<i16>(state->position.x);
}

i32 ControlWidget::GetY() const
{
    return static_cast<i16>(state->position.y);
}

void ControlWidget::SetPosition(u32 x, u32 y)
{
    state->position.Set(x, y);
}

void ControlWidget::OffsetPosition(u32 x, u32 y)
{
    state->position.Offset(x, y);
}
