#include "prelude.h"
#include "gbaio.h"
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
    CpuFastSet(gUiSharedPalette, reinterpret_cast<void *>(BG_PLTT + palette * PLTT_SIZE_4BPP), PLTT_SIZE_4BPP / sizeof(u32));
}

bool UiTextWindowBorderCommand::Run()
{
    u16 entry = ((first_tile + 3) & 0x3FF) | (palette << 12);
    u32 value = entry | (static_cast<u32>(entry) << 16);
    FillUiTextWindowTilemap(reinterpret_cast<void *>(BG_SCREEN_ADDR(screen_block)),
        value);
    DrawUiTextWindowBorder(reinterpret_cast<u16 *>(BG_SCREEN_ADDR(screen_block)),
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
    "    .global Update__12UiTextWindowP20HardwareDisplayStateP18HardwareLinkedListT2\n"
    "    .thumb_func\n"
    "Update__12UiTextWindowP20HardwareDisplayStateP18HardwareLinkedListT2:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #8\n"
    "    adds\tr7, r0, #0\n"
    "    mov\tr9, r1\n"
    "    adds\tr4, r2, #0\n"
    "    mov\tsl, r3\n"
    "    ldrb\tr2, [r7, #11]\n"
    "    lsrs\tr1, r2, #7\n"
    "    ldrb\tr0, [r7, #12]\n"
    "    movs\tr3, #127\t@ 0x7f\n"
    "    ands\tr0, r3\n"
    "    lsls\tr0, r0, #1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #1\n"
    "    beq .Ltext_window_15\n"
    "    cmp\tr0, #1\n"
    "    ble .Ltext_window_16\n"
    "    cmp\tr0, #2\n"
    "    beq .Ltext_window_17\n"
    "    b .Ltext_window_16\n"
    ".Ltext_window_15:\n"
    "    ldrb\tr0, [r7, #13]\n"
    "    cmp\tr0, #8\n"
    "    bls .Ltext_window_18\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    orrs\tr0, r2\n"
    "    strb\tr0, [r7, #11]\n"
    "    ldrb\tr1, [r7, #12]\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #1\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r7, #12]\n"
    "    b .Ltext_window_16\n"
    ".Ltext_window_18:\n"
    "    adds\tr0, #1\n"
    "    b .Ltext_window_19\n"
    ".Ltext_window_17:\n"
    "    ldrb\tr0, [r7, #13]\n"
    "    cmp\tr0, #0\n"
    "    bne .Ltext_window_20\n"
    "    adds\tr0, r3, #0\n"
    "    ands\tr0, r2\n"
    "    strb\tr0, [r7, #11]\n"
    "    ldrb\tr1, [r7, #12]\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r1\n"
    "    strb\tr0, [r7, #12]\n"
    "    b .Ltext_window_16\n"
    ".Ltext_window_20:\n"
    "    subs\tr0, #1\n"
    ".Ltext_window_19:\n"
    "    strb\tr0, [r7, #13]\n"
    ".Ltext_window_16:\n"
    "    adds\tr3, r7, #0\n"
    "    adds\tr3, #16\n"
    "    movs\tr2, #0\n"
    "    adds\tr1, r3, #0\n"
    "    adds\tr1, #16\n"
    "    ldr\tr0, [r3, #12]\n"
    "    cmp\tr0, r1\n"
    "    bne .Ltext_window_21\n"
    "    movs\tr2, #1\n"
    ".Ltext_window_21:\n"
    "    cmp\tr2, #0\n"
    "    bne .Ltext_window_22\n"
    "    ldr\tr0, [r4, #8]\n"
    "    ldr\tr2, [r0, #28]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r3, #0\n"
    "    bl _call_via_r2\n"
    ".Ltext_window_22:\n"
    "    ldrb\tr0, [r7, #11]\n"
    "    lsrs\tr0, r0, #7\n"
    "    ldrb\tr1, [r7, #12]\n"
    "    movs\tr2, #127\t@ 0x7f\n"
    "    ands\tr1, r2\n"
    "    lsls\tr1, r1, #1\n"
    "    orrs\tr1, r0\n"
    "    cmp\tr1, #0\n"
    "    bne .Ltext_window_23\n"
    "    b .Ltext_window_24\n"
    ".Ltext_window_23:\n"
    "    movs\tr0, #0\n"
    "    mov\tr8, r0\n"
    "    ldrb\tr4, [r7, #8]\n"
    "    lsls\tr2, r4, #30\n"
    "    lsrs\tr2, r2, #30\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    lsls\tr0, r0, #1\n"
    "    lsls\tr0, r2\n"
    "    movs\tr3, #128\t@ 0x80\n"
    "    lsls\tr3, r3, #6\n"
    "    adds\tr1, r3, #0\n"
    "    orrs\tr0, r1\n"
    "    mov\tr5, r9\n"
    "    ldrh\tr1, [r5, #0]\n"
    "    orrs\tr0, r1\n"
    "    strh\tr0, [r5, #0]\n"
    "    lsls\tr3, r2, #1\n"
    "    lsls\tr2, r2, #2\n"
    "    mov\tr5, sp\n"
    "    ldrh\tr1, [r7, #8]\n"
    "    lsls\tr1, r1, #23\n"
    "    lsrs\tr1, r1, #30\n"
    "    lsls\tr1, r1, #2\n"
    "    lsls\tr0, r4, #25\n"
    "    lsrs\tr0, r0, #27\n"
    "    lsls\tr0, r0, #8\n"
    "    orrs\tr1, r0\n"
    "    movs\tr0, #64\t@ 0x40\n"
    "    orrs\tr1, r0\n"
    "    strh\tr1, [r5, #0]\n"
    "    adds\tr3, #8\n"
    "    add\tr3, r9\n"
    "    strh\tr1, [r3, #0]\n"
    "    mov\tr0, sp\n"
    "    mov\tr1, r8\n"
    "    strh\tr1, [r0, #0]\n"
    "    adds\tr0, r2, #0\n"
    "    adds\tr0, #16\n"
    "    add\tr0, r9\n"
    "    strh\tr1, [r0, #0]\n"
    "    mov\tr1, sp\n"
    "    ldrh\tr5, [r7, #2]\n"
    "    negs\tr0, r5\n"
    "    strh\tr0, [r1, #0]\n"
    "    adds\tr2, #18\n"
    "    add\tr2, r9\n"
    "    strh\tr0, [r2, #0]\n"
    "    ldrb\tr6, [r7, #13]\n"
    "    strb\tr4, [r1, #4]\n"
    "    cmp\tr6, #8\n"
    "    bls .Ltext_window_25\n"
    "    mov\tr3, sp\n"
    "    ldrh\tr0, [r7, #0]\n"
    "    lsls\tr2, r0, #8\n"
    "    ldrh\tr1, [r7, #4]\n"
    "    adds\tr0, r0, r1\n"
    "    orrs\tr2, r0\n"
    "    strh\tr2, [r3, #0]\n"
    "    mov\tr0, r9\n"
    "    adds\tr0, #64\t@ 0x40\n"
    "    strh\tr2, [r0, #0]\n"
    "    mov\tr2, sp\n"
    "    lsls\tr1, r5, #8\n"
    "    ldrh\tr0, [r7, #6]\n"
    "    adds\tr0, r5, r0\n"
    "    orrs\tr1, r0\n"
    "    strh\tr1, [r2, #0]\n"
    "    mov\tr0, r9\n"
    "    adds\tr0, #68\t@ 0x44\n"
    "    strh\tr1, [r0, #0]\n"
    "    b .Ltext_window_26\n"
    ".Ltext_window_25:\n"
    "    ldrh\tr4, [r7, #6]\n"
    "    adds\tr0, r4, #0\n"
    "    muls\tr0, r6\n"
    "    movs\tr1, #9\n"
    "    bl __udivsi3\n"
    "    mov\tr8, r0\n"
    "    movs\tr2, #2\n"
    "    ldrsh\tr5, [r7, r2]\n"
    "    adds\tr4, r5, r4\n"
    "    adds\tr5, r5, r4\n"
    "    lsrs\tr0, r5, #31\n"
    "    adds\tr5, r5, r0\n"
    "    asrs\tr5, r5, #1\n"
    "    mov\tr3, r8\n"
    "    lsrs\tr0, r3, #31\n"
    "    add\tr0, r8\n"
    "    asrs\tr0, r0, #1\n"
    "    subs\tr5, r5, r0\n"
    "    ldrh\tr4, [r7, #4]\n"
    "    adds\tr0, r4, #0\n"
    "    muls\tr0, r6\n"
    "    movs\tr1, #9\n"
    "    bl __udivsi3\n"
    "    movs\tr1, #0\n"
    "    ldrsh\tr2, [r7, r1]\n"
    "    adds\tr4, r2, r4\n"
    "    adds\tr2, r2, r4\n"
    "    lsrs\tr1, r2, #31\n"
    "    adds\tr2, r2, r1\n"
    "    asrs\tr2, r2, #1\n"
    "    lsrs\tr1, r0, #31\n"
    "    adds\tr1, r0, r1\n"
    "    asrs\tr1, r1, #1\n"
    "    subs\tr2, r2, r1\n"
    "    mov\tr3, sp\n"
    "    lsls\tr1, r2, #8\n"
    "    adds\tr2, r2, r0\n"
    "    orrs\tr1, r2\n"
    "    strh\tr1, [r3, #0]\n"
    "    mov\tr0, r9\n"
    "    adds\tr0, #64\t@ 0x40\n"
    "    strh\tr1, [r0, #0]\n"
    "    mov\tr1, sp\n"
    "    lsls\tr0, r5, #8\n"
    "    add\tr5, r8\n"
    "    orrs\tr0, r5\n"
    "    strh\tr0, [r1, #0]\n"
    "    mov\tr1, r9\n"
    "    adds\tr1, #68\t@ 0x44\n"
    "    strh\tr0, [r1, #0]\n"
    ".Ltext_window_26:\n"
    "    mov\tr0, sp\n"
    "    movs\tr1, #63\t@ 0x3f\n"
    "    strh\tr1, [r0, #0]\n"
    "    mov\tr3, r9\n"
    "    adds\tr3, #72\t@ 0x48\n"
    "    strh\tr1, [r3, #0]\n"
    "    mov\tr2, sp\n"
    "    ldrb\tr4, [r2, #4]\n"
    "    lsls\tr0, r4, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    movs\tr4, #1\n"
    "    lsls\tr4, r0\n"
    "    bics\tr1, r4\n"
    "    strh\tr1, [r2, #0]\n"
    "    mov\tr0, r9\n"
    "    adds\tr0, #74\t@ 0x4a\n"
    "    strh\tr1, [r0, #0]\n"
    "    ldrh\tr0, [r7, #10]\n"
    "    lsls\tr0, r0, #17\n"
    "    lsrs\tr2, r0, #24\n"
    "    cmp\tr2, #2\n"
    "    bne .Ltext_window_27\n"
    "    ldrh\tr0, [r3, #0]\n"
    "    movs\tr1, #32\n"
    "    orrs\tr0, r1\n"
    "    strh\tr0, [r3, #0]\n"
    "    ldr r0, .Ltext_window_28\n"
    "    orrs\tr4, r0\n"
    "    mov\tr5, r9\n"
    "    str\tr4, [r5, #80]\t@ 0x50\n"
    ".Ltext_window_27:\n"
    "    cmp\tr2, #1\n"
    "    bne .Ltext_window_29\n"
    "    adds\tr3, r7, #0\n"
    "    adds\tr3, #44\t@ 0x2c\n"
    "    ldr\tr1, [r7, #44]\t@ 0x2c\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    blt .Ltext_window_29\n"
    "    mov\tr1, sl\n"
    "    ldr\tr0, [r1, #8]\n"
    "    ldr\tr2, [r0, #16]\n"
    "    mov\tr0, sl\n"
    "    adds\tr1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    b .Ltext_window_29\n"
    "    .align 2, 0\n"
    ".Ltext_window_28: .hword BLD_MODE_ALPHA | BLD_TARGET2_BG0 | BLD_TARGET2_BG1 | BLD_TARGET2_BG2 | BLD_TARGET2_BG3 | BLD_TARGET2_OBJ | BLD_TARGET2_BD, 8 | (8 << 8)\n"
    ".Ltext_window_24:\n"
    "    ldrb\tr0, [r7, #8]\n"
    "    lsls\tr0, r0, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    movs\tr1, #128\t@ 0x80\n"
    "    lsls\tr1, r1, #1\n"
    "    lsls\tr1, r0\n"
    "    mov\tr2, r9\n"
    "    ldrh\tr0, [r2, #0]\n"
    "    bics\tr0, r1\n"
    "    strh\tr0, [r2, #0]\n"
    "    adds\tr3, r7, #0\n"
    "    adds\tr3, #44\t@ 0x2c\n"
    "    ldr\tr1, [r7, #44]\t@ 0x2c\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Ltext_window_29\n"
    "    mov\tr4, sl\n"
    "    ldr\tr0, [r4, #8]\n"
    "    ldr\tr2, [r0, #20]\n"
    "    mov\tr0, sl\n"
    "    adds\tr1, r3, #0\n"
    "    bl _call_via_r2\n"
    ".Ltext_window_29:\n"
    "    ldrb\tr1, [r7, #11]\n"
    "    lsrs\tr1, r1, #7\n"
    "    ldrb\tr0, [r7, #12]\n"
    "    movs\tr2, #127\t@ 0x7f\n"
    "    ands\tr0, r2\n"
    "    lsls\tr0, r0, #1\n"
    "    orrs\tr0, r1\n"
    "    add\tsp, #8\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r1}\n"
    "    bx\tr1\n"
    "    .align 2, 0\n"
);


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
