#include "game_menu_command_queue_ops.hh"
#include "font_draw.hh"
#include "font_decimal.hh"
#include "obj_palette_collection.hh"
#include "prelude.h"
#include "game_state.hh"
#include <new>

#include "game_menu.hh"

asm_unified(
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

inline void GameSceneMenuCursorData::RefreshBounds()
{
    left_limit = core->left_panel.value->state.item_count;
    right_limit = core->right_panel.value->state.item_count + 9;
}

GameSceneMenuCorePrefix::GameSceneMenuCorePrefix(GameStateSaveImage * image)
    : save(image), music(1),
#if defined(REGION_JP)
      archive(gUnk_084DABB8),
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
      archive(gUnk_08754C0C),
#endif
      resource_state(&archive, 0, 0x100), left_panel(), right_panel(),
      ui(0, 29, 0, 0, ObjTileCollection(), ObjPaletteCollection())
{
}

asm_unified(
    ".text\n"
    "thumb_func_start func_080CD620\n"
    "func_080CD620:\n"
    ".align 2, 0\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x58\n"
    "mov r8, r0\n"
    "bl GetHardwareDisplayState\n"
    "mov r2, sp\n"
    "movs r3, #0xea\n"
    "lsls r3, r3, #5\n"
    "adds r1, r3, #0\n"
    "strh r1, [r2]\n"
    "strh r1, [r0, #8]\n"
    "mov r0, r8\n"
    "bl GetHardwareDisplayState\n"
    "mov r2, sp\n"
    "ldr r4, .Lmenu_3_0_011c\n"
    "adds r1, r4, #0\n"
    "strh r1, [r2]\n"
    "strh r1, [r0, #0xa]\n"
    "mov r0, r8\n"
    "bl GetHardwareDisplayState\n"
    "mov r2, sp\n"
    "ldr r5, .Lmenu_3_0_0120\n"
    "adds r1, r5, #0\n"
    "strh r1, [r2]\n"
    "strh r1, [r0, #0xc]\n"
    "movs r4, #1\n"
    "rsbs r4, r4, #0\n"
    "ldr r1, .Lmenu_3_0_0124\n"
    "movs r5, #0x80\n"
    "lsls r5, r5, #4\n"
    "adds r0, r4, #0\n"
    "adds r2, r5, #0\n"
    "bl FillHardwareDma3\n"
    "ldr r6, .Lmenu_3_0_0128\n"
    "adds r0, r4, #0\n"
    "adds r1, r6, #0\n"
    "adds r2, r5, #0\n"
    "bl FillHardwareDma3\n"
    "movs r4, #0xc0\n"
    "lsls r4, r4, #0x13\n"
    "movs r2, #0x80\n"
    "lsls r2, r2, #8\n"
    "movs r0, #0\n"
    "adds r1, r4, #0\n"
    "bl FillHardwareDma3\n"
    "mov r0, r8\n"
    "bl GetHardwareDisplayState\n"
    "mov r2, sp\n"
    "movs r7, #0xb2\n"
    "lsls r7, r7, #5\n"
    "adds r1, r7, #0\n"
    "strh r1, [r2]\n"
    "strh r1, [r0]\n"
    "ldr r0, .Lmenu_3_0_012c\n"
    "ldr r0, [r0]\n"
    "movs r1, #0xa0\n"
    "lsls r1, r1, #0x13\n"
    "movs r2, #0x20\n"
    "bl CopyHardwareDma3\n"
    "ldr r0, .Lmenu_3_0_0130\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lmenu_3_0_0134\n"
    "ldr r2, [r1]\n"
    "adds r1, r4, #0\n"
    "bl CopyHardwareDma3\n"
    "ldr r0, .Lmenu_3_0_0138\n"
    "adds r1, r6, #0\n"
    "adds r2, r5, #0\n"
    "bl FillHardwareDma3\n"
    "add r4, sp, #4\n"
    "mov r0, sp\n"
    "adds r0, #0x14\n"
    "str r0, [sp, #0x4c]\n"
    "mov r1, sp\n"
    "adds r1, #0x1c\n"
    "str r1, [sp, #0x3c]\n"
    "mov r2, sp\n"
    "adds r2, #0x24\n"
    "str r2, [sp, #0x40]\n"
    "movs r3, #8\n"
    "movs r2, #2\n"
    "ldr r0, .Lmenu_3_0_013c\n"
    "movs r1, #0x13\n"
    ".Lmenu_3_0_00c0:\n"
    "strh r3, [r0]\n"
    "strh r2, [r0, #2]\n"
    "adds r0, #0x40\n"
    "subs r1, #1\n"
    "cmp r1, #0\n"
    "bge .Lmenu_3_0_00c0\n"
    "ldr r0, .Lmenu_3_0_0140\n"
    "ldr r1, .Lmenu_3_0_0124\n"
    "movs r2, #0x80\n"
    "lsls r2, r2, #4\n"
    "bl FillHardwareDma3\n"
    "mov r0, r8\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "ldr r1, .Lmenu_3_0_0144\n"
    "add r0, sp, #4\n"
    "ldr r2, .Lmenu_3_0_0148\n"
    "movs r3, #0xe0\n"
    "lsls r3, r3, #1\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sb, r4\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_3_0_014c\n"
    "cmp r1, #0\n"
    "beq .Lmenu_3_0_0108\n"
    "adds r0, r1, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r3, r4, r5}\n"
    "stm r0!, {r3, r4, r5}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_3_0_0108:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "mov r7, r8\n"
    "adds r7, #0x44\n"
    "str r7, [sp, #0x44]\n"
    "mov r0, r8\n"
    "adds r0, #0x80\n"
    "str r0, [sp, #0x48]\n"
    "b .Lmenu_3_0_0222\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lmenu_3_0_011c: .word 0x1e41\n"
    ".Lmenu_3_0_0120: .word 0x3f42\n"
    ".Lmenu_3_0_0124: .word 0x600f000\n"
    ".Lmenu_3_0_0128: .word 0x600f800\n"
    ".Lmenu_3_0_012c: .word gUiSharedPalette\n"
    ".Lmenu_3_0_0130: .word gUiSharedTiles\n"
    ".Lmenu_3_0_0134: .word gUiSharedTileByteCount\n"
    ".Lmenu_3_0_0138: .word 0x30003\n"
    ".Lmenu_3_0_013c: .word 0x600f81c\n"
    ".Lmenu_3_0_0140: .word 0x3ff03ff\n"
    ".Lmenu_3_0_0144: .word gUiNumberGlyphTiles\n"
    ".Lmenu_3_0_0148: .word 0x6000400\n"
    ".Lmenu_3_0_014c:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x38]\n"
    "ldr r1, [r6]\n"
    "ldr r2, [sp, #0x50]\n"
    "subs r0, r2, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x34]\n"
    "add r2, sp, #0x38\n"
    "add r0, sp, #0x34\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_3_0_0166\n"
    "adds r0, r2, #0\n"
    ".Lmenu_3_0_0166:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_3_0_0186\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sl, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_3_0_0182\n"
    "mov r0, sl\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_3_0_0182:\n"
    "ldr r1, [r6]\n"
    "b .Lmenu_3_0_018a\n"
    ".Lmenu_3_0_0186:\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    ".Lmenu_3_0_018a:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x54]\n"
    "adds r2, r1, #0\n"
    "adds r3, r5, #0\n"
    "mov r4, r8\n"
    "adds r4, #0x44\n"
    "str r4, [sp, #0x44]\n"
    "mov r5, r8\n"
    "adds r5, #0x80\n"
    "str r5, [sp, #0x48]\n"
    "ldr r7, [sp, #0x50]\n"
    "cmp r2, r7\n"
    "beq .Lmenu_3_0_01be\n"
    ".Lmenu_3_0_01a4:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_3_0_01b4\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_3_0_01b4:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x50]\n"
    "cmp r2, r0\n"
    "bne .Lmenu_3_0_01a4\n"
    ".Lmenu_3_0_01be:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x38]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_3_0_01da\n"
    "cmp r5, #0\n"
    "beq .Lmenu_3_0_01d6\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_3_0_01d6:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_3_0_01fc\n"
    ".Lmenu_3_0_01da:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_3_0_01fa\n"
    ".Lmenu_3_0_01e2:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_3_0_01f2\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_3_0_01f2:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_3_0_01e2\n"
    ".Lmenu_3_0_01fa:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_3_0_01fc:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r1, [r6]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_3_0_020c\n"
    ".Lmenu_3_0_0206:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_3_0_0206\n"
    ".Lmenu_3_0_020c:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_3_0_0216\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_3_0_0216:\n"
    "ldr r0, [sp, #0x54]\n"
    "add r0, sl\n"
    "ldr r7, [sp, #0x54]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_3_0_0222:\n"
    "mov r0, r8\n"
    "ldr r1, [r0, #0x44]\n"
    "ldr r3, [r1]\n"
    "ldr r4, [sp, #0x44]\n"
    "ldrh r2, [r4, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #0x48]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "ldr r0, [sp, #0x4c]\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "ldr r0, [sp, #0x1c]\n"
    "movs r2, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_3_0_0248\n"
    "ldr r5, [sp, #0x3c]\n"
    "ldrh r2, [r5, #4]\n"
    ".Lmenu_3_0_0248:\n"
    "ldr r1, .Lmenu_3_0_0278\n"
    "bl CopyHardwareDma3\n"
    "ldr r0, [sp, #0x24]\n"
    "movs r2, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_3_0_025a\n"
    "ldr r7, [sp, #0x40]\n"
    "ldrh r2, [r7, #4]\n"
    ".Lmenu_3_0_025a:\n"
    "ldr r1, .Lmenu_3_0_027c\n"
    "bl CopyHardwareDma3\n"
    "ldr r0, [sp, #0x48]\n"
    "bl func_08050D5C\n"
    "add sp, #0x58\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lmenu_3_0_0278: .word 0x6000380\n"
#if defined(REGION_JP)
    ".Lmenu_3_0_027c: .word 0x5000020\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_3_0_027c: .word BG_PLTT + PLTT_SIZE_4BPP\n"
#endif
);

void GameSceneMenuCorePrefix::Update()
{
    // The existing C hardware interface views the first native owner pointer.
    void * const * hardware_owner = reinterpret_cast<void * const *>(this);
    unk_84 = ui.GetState();
    HardwareCoreState * hardware = static_cast<HardwareCoreState *>(GetHardwareCoreState(hardware_owner));
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(hardware_owner);
    HardwareDisplayState * display = GetHardwareDisplayState(hardware_owner);
    HardwareLinkedList * links = GetHardwareCommandList(hardware_owner);
    HardwareInterruptList * manager = GetHardwareInterruptList(hardware_owner);
    HardwareMusicPlayerSlot * music_player = &music;
    unk_88 = ui.Update(&hardware->input, sprites, display, links, manager, music_player);
    if (left_panel.value != nullptr)
        left_panel.value->PruneCompletedCommands();
    GameMenuPanel * renderer = right_panel.value;
    if (renderer != nullptr) {
        UpdateMenuPanelSprites(renderer, GetHardwareSpriteBuffer(hardware_owner));
    }
}

u32 GetMenuPanelItemCount(GameMenuPanel const * panel)
{
    GameMenuPanelState const * state = reinterpret_cast<GameMenuPanelState const *>(panel + 1);
    return state->item_count;
}

u8 GetMenuPanelHeaderEnabled(GameMenuPanel const * panel)
{
    GameMenuPanelState const * state = reinterpret_cast<GameMenuPanelState const *>(panel + 1);
    return state->show_header;
}

GameMenuTilemapPanel::~GameMenuTilemapPanel()
{
}

#include "game_menu_panels.hh"
extern "C" void func_080CD994(MenuGridPosition * out)
{
    *out = gMenuGridHeaderTilePosition;
}

extern "C" void func_080CD9A0(MenuGridPosition * out, u32 unused, u32 index)
{
    *out = gMenuGridCellTilePositions[index];
}

GameSceneMenuCursorData::GameSceneMenuCursorData(GameSceneMenuCorePrefix * owner, u32 input)
    : core(owner), selection(input), previous(input), state(2), resource(),
      archive(gUiHandCursorArchive), sprite(&archive, 0, 0x100)
{
    RefreshBounds();
}

i32 GameSceneMenuCursorData::MoveUp()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].up;
    if (selection == 0)
    {
        if (previous != 9)
        {
            u32 column = previous - 5;
            next = previous + 4;
            if (column <= 3)
                next = previous;
        }
    }
    else if (selection == 9 && previous != 0)
    {
        u32 column = previous - 14;
        next = previous + 4;
        if (column <= 3)
            next = previous;
    }
    i32 old;
    if (next <= 8)
    {
        old = selection;
        if (next == 0 && core->left_panel.value->state.show_header == 0)
            next = old + 4;
        while (next > left_limit)
            next = gMenuGridNavigation[next].up;
    }
    else
    {
        old = selection;
        if (next == 9 && core->right_panel.value->state.show_header == 0)
            next = old + 4;
        while (next > right_limit)
            next = gMenuGridNavigation[next].up;
    }
    if (next != old)
    {
        previous = old;
        selection = next;
    }
    return next;
}

asm_unified(
    ".text\n"
    "thumb_func_start MoveDown__23GameSceneMenuCursorData\n"
    "MoveDown__23GameSceneMenuCursorData:\n"
    "    push {r4, r5, r6, lr}\n"
    "    adds r3, r0, #0\n"
    "    ldr r1, [r3, #0]\n"
    "    ldr r0, [r1, #120]\n"
    "    movs r2, #166\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r0, r2\n"
    "    ldr r0, [r0, #0]\n"
    "    str r0, [r3, #12]\n"
    "    ldr r0, [r1, #124]\n"
    "    adds r0, r0, r2\n"
    "    ldr r0, [r0, #0]\n"
    "    adds r0, #9\n"
    "    str r0, [r3, #16]\n"
    "    ldr r1, .Lscalar_3_0\n"
    "    ldr r2, [r3, #4]\n"
    "    lsls r0, r2, #4\n"
    "    adds r1, #4\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0, #0]\n"
    "    cmp r2, #0\n"
    "    bne .Lscalar_3_1\n"
    "    ldr r2, [r3, #8]\n"
    "    cmp r2, #9\n"
    "    beq .Lscalar_3_3\n"
    "    subs r0, r2, #1\n"
    "    b .Lscalar_3_2\n"
    "    .align 2, 0\n"
    ".Lscalar_3_0: .word gMenuGridNavigation\n"
    ".Lscalar_3_1:\n"
    "    cmp r2, #9\n"
    "    bne .Lscalar_3_3\n"
    "    ldr r2, [r3, #8]\n"
    "    cmp r2, #0\n"
    "    beq .Lscalar_3_3\n"
    "    adds r0, r2, #0\n"
    "    subs r0, #10\n"
    ".Lscalar_3_2:\n"
    "    subs r1, r2, #4\n"
    "    cmp r0, #3\n"
    "    bhi .Lscalar_3_3\n"
    "    adds r1, r2, #0\n"
    ".Lscalar_3_3:\n"
    "    cmp r1, #8\n"
    "    bgt .Lscalar_3_8\n"
    "    ldr r2, [r3, #4]\n"
    "    cmp r1, #0\n"
    "    bne .Lscalar_3_4\n"
    "    ldr r0, [r3, #0]\n"
    "    ldr r0, [r0, #120]\n"
    "    movs r4, #159\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0, #0]\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_3_4\n"
    "    subs r1, r2, #4\n"
    ".Lscalar_3_4:\n"
    "    ldr r0, [r3, #12]\n"
    "    cmp r1, r0\n"
    "    ble .Lscalar_3_12\n"
    "    ldr r5, .Lscalar_3_7\n"
    "    adds r4, r0, #0\n"
    ".Lscalar_3_5:\n"
    "    lsls r0, r1, #4\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0]\n"
    "    cmp r1, #0\n"
    "    bne .Lscalar_3_6\n"
    "    ldr r0, [r3, #0]\n"
    "    ldr r0, [r0, #120]\n"
    "    movs r6, #159\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r0, r6\n"
    "    ldrb r0, [r0, #0]\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_3_6\n"
    "    adds r1, r2, #0\n"
    ".Lscalar_3_6:\n"
    "    cmp r1, r4\n"
    "    bgt .Lscalar_3_5\n"
    "    b .Lscalar_3_12\n"
    "    .align 2, 0\n"
    ".Lscalar_3_7: .word gMenuGridNavigation + 4\n"
    ".Lscalar_3_8:\n"
    "    ldr r2, [r3, #4]\n"
    "    cmp r1, #9\n"
    "    bne .Lscalar_3_9\n"
    "    ldr r0, [r3, #0]\n"
    "    ldr r0, [r0, #124]\n"
    "    movs r4, #159\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0, #0]\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_3_9\n"
    "    subs r1, r2, #4\n"
    ".Lscalar_3_9:\n"
    "    ldr r0, [r3, #16]\n"
    "    cmp r1, r0\n"
    "    ble .Lscalar_3_12\n"
    "    ldr r5, .Lscalar_3_14\n"
    "    adds r4, r0, #0\n"
    ".Lscalar_3_10:\n"
    "    lsls r0, r1, #4\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0]\n"
    "    cmp r1, #9\n"
    "    bne .Lscalar_3_11\n"
    "    ldr r0, [r3, #0]\n"
    "    ldr r0, [r0, #124]\n"
    "    movs r6, #159\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r0, r6\n"
    "    ldrb r0, [r0, #0]\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_3_11\n"
    "    adds r1, r2, #0\n"
    ".Lscalar_3_11:\n"
    "    cmp r1, r4\n"
    "    bgt .Lscalar_3_10\n"
    ".Lscalar_3_12:\n"
    "    cmp r1, r2\n"
    "    beq .Lscalar_3_13\n"
    "    str r2, [r3, #8]\n"
    "    str r1, [r3, #4]\n"
    ".Lscalar_3_13:\n"
    "    adds r0, r1, #0\n"
    "    pop {r4, r5, r6}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
    ".Lscalar_3_14: .word gMenuGridNavigation + 4\n"
);

i32 GameSceneMenuCursorData::MoveLeft()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].left;
    if (next <= 8)
    {
        if (next == 0)
        {
            u8 header = core->left_panel.value->state.show_header;
            if (header == 0)
                next = selection;
        }
        else
        {
            while (next > left_limit)
            {
                if (left_limit <= 4)
                    next = left_limit;
                else
                    next = gMenuGridNavigation[next].left;
            }
        }
        if (next == 4 && previous == left_limit && previous > 4)
            next = previous;
    }
    else
    {
        if (next == 9)
        {
            u8 header = core->right_panel.value->state.show_header;
            if (header == 0)
                next = 0;
        }
        else
        {
            while (next > right_limit)
            {
                if (right_limit <= 13)
                    next = right_limit;
                else
                    next = gMenuGridNavigation[next].left;
            }
        }
        if (next == 13 && previous == right_limit && previous > 13)
            next = previous;
    }
    if (next != selection)
    {
        previous = selection;
        selection = next;
    }
    return next;
}

asm_unified(
    ".text\n"
    "thumb_func_start func_080CDCD0\n"
    "func_080CDCD0:\n"
    ".align 2, 0\n"
    "push {r4, r5, r6, r7, lr}\n"
    "adds r5, r0, #0\n"
    "ldr r1, [r5]\n"
    "ldr r7, [r1, #0x78]\n"
    "movs r2, #0xa6\n"
    "lsls r2, r2, #2\n"
    "adds r0, r7, r2\n"
    "ldr r6, [r0]\n"
    "str r6, [r5, #0xc]\n"
    "ldr r1, [r1, #0x7c]\n"
    "mov ip, r1\n"
    "adds r0, r2, #0\n"
    "add r0, ip\n"
    "ldr r0, [r0]\n"
    "adds r4, r0, #0\n"
    "adds r4, #9\n"
    "str r4, [r5, #0x10]\n"
    "ldr r1, .Lmenu_5_0_0048\n"
    "ldr r3, [r5, #4]\n"
    "lsls r0, r3, #4\n"
    "adds r1, #0xc\n"
    "adds r0, r0, r1\n"
    "ldr r2, [r0]\n"
    "cmp r2, #8\n"
    "bgt .Lmenu_5_0_0064\n"
    "cmp r2, #0\n"
    "bne .Lmenu_5_0_004c\n"
    "movs r1, #0x9f\n"
    "lsls r1, r1, #2\n"
    "adds r0, r7, r1\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_5_0_008e\n"
    "movs r2, #9\n"
    "b .Lmenu_5_0_008e\n"
    ".align 2, 0\n"
    ".Lmenu_5_0_0048: .word gMenuGridNavigation\n"
    ".Lmenu_5_0_004c:\n"
    "cmp r2, r6\n"
    "ble .Lmenu_5_0_008e\n"
    "cmp r3, #0x11\n"
    "bne .Lmenu_5_0_005e\n"
    "movs r2, #1\n"
    "b .Lmenu_5_0_008e\n"
    ".Lmenu_5_0_0058:\n"
    "lsls r0, r2, #4\n"
    "adds r0, r0, r1\n"
    "ldr r2, [r0]\n"
    ".Lmenu_5_0_005e:\n"
    "cmp r2, #8\n"
    "ble .Lmenu_5_0_0058\n"
    "b .Lmenu_5_0_008e\n"
    ".Lmenu_5_0_0064:\n"
    "cmp r2, #9\n"
    "bne .Lmenu_5_0_0078\n"
    "movs r0, #0x9f\n"
    "lsls r0, r0, #2\n"
    "add r0, ip\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_5_0_008e\n"
    "movs r2, #0\n"
    "b .Lmenu_5_0_008e\n"
    ".Lmenu_5_0_0078:\n"
    "cmp r2, r4\n"
    "ble .Lmenu_5_0_008e\n"
    "cmp r4, #0xd\n"
    "bgt .Lmenu_5_0_008a\n"
    "movs r2, #1\n"
    "b .Lmenu_5_0_008e\n"
    ".Lmenu_5_0_0084:\n"
    "lsls r0, r2, #4\n"
    "adds r0, r0, r1\n"
    "ldr r2, [r0]\n"
    ".Lmenu_5_0_008a:\n"
    "cmp r2, #8\n"
    "bgt .Lmenu_5_0_0084\n"
    ".Lmenu_5_0_008e:\n"
    "cmp r2, #0xa\n"
    "bne .Lmenu_5_0_009a\n"
    "ldr r0, [r5, #8]\n"
    "cmp r0, #0xe\n"
    "bne .Lmenu_5_0_009a\n"
    "movs r2, #0xe\n"
    ".Lmenu_5_0_009a:\n"
    "cmp r2, r3\n"
    "beq .Lmenu_5_0_00a2\n"
    "str r3, [r5, #8]\n"
    "str r2, [r5, #4]\n"
    ".Lmenu_5_0_00a2:\n"
    "adds r0, r2, #0\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
);

i32 GameSceneMenuCursorData::SwitchPanel()
{
    i32 next = 10;
    if (selection < 9)
    {
        if (core->right_panel.value == nullptr)
            next = selection;
    }
    else
    {
        GameMenuPanel * destination = core->left_panel.value;
        next = 1;
        if (destination == nullptr)
            next = selection;
    }
    if (next != selection)
    {
        previous = selection;
        selection = next;
    }
    return next;
}

void GameSceneMenuCursorData::SetSelection(i32 next)
{
    RefreshBounds();
    previous = selection;
    selection = next;
}

asm_unified(
    ".text\n"
    "thumb_func_start UpdateMenuCursorRendering\n"
    "UpdateMenuCursorRendering:\n"
    ".align 2, 0\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x70\n"
    "adds r7, r0, #0\n"
    "adds r6, r7, #0\n"
    "adds r6, #0x88\n"
    "movs r4, #0\n"
    "movs r0, #1\n"
    "mov sl, r0\n"
    "mov r1, sl\n"
    "strb r1, [r6]\n"
    "ldr r1, [r7]\n"
    "ldr r2, [r7, #4]\n"
    "add r5, sp, #0x4c\n"
    "adds r0, r5, #0\n"
    "bl GetCursorPosition__C23GameSceneMenuCorePrefixi\n"
    "ldrb r0, [r5]\n"
    "movs r2, #0x54\n"
    "adds r2, r2, r7\n"
    "mov r8, r2\n"
    "movs r1, #0\n"
    "strh r0, [r2]\n"
    "ldrb r0, [r5, #1]\n"
    "adds r5, r7, #0\n"
    "adds r5, #0x56\n"
    "strh r0, [r5]\n"
    "mov r0, sp\n"
    "strh r4, [r0]\n"
    "strh r4, [r0, #2]\n"
    "strh r4, [r0, #4]\n"
    "strh r4, [r0, #6]\n"
    "strh r4, [r0, #8]\n"
    "str r4, [sp, #0xc]\n"
    "strb r1, [r0, #0x10]\n"
    "strb r1, [r0, #0x11]\n"
    "str r4, [sp, #0x14]\n"
    "strb r1, [r0, #0x18]\n"
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_6_0_005a\n"
    "b .Lmenu_6_0_033c\n"
    ".Lmenu_6_0_005a:\n"
    "ldr r0, [r7]\n"
    "adds r0, #0x88\n"
    "ldr r0, [r0]\n"
    "adds r4, r7, #0\n"
    "adds r4, #0x58\n"
    "cmp r0, #3\n"
    "bne .Lmenu_6_0_006e\n"
    "adds r0, r4, #0\n"
    "bl UpdateIndexedResourceHandle\n"
    ".Lmenu_6_0_006e:\n"
    "add r3, sp, #0x1c\n"
    "mov sb, r3\n"
    "ldr r1, [r7, #0x58]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r4, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r7, #0x5c]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "mov r0, sb\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "mov r1, sp\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x6c\n"
    "ldm r0!, {r2, r4, r6}\n"
    "stm r1!, {r2, r4, r6}\n"
    "ldm r0!, {r3, r4, r6}\n"
    "stm r1!, {r3, r4, r6}\n"
    "ldr r0, [r0]\n"
    "str r0, [r1]\n"
    "mov r1, sp\n"
    "mov r2, r8\n"
    "ldrh r0, [r2]\n"
    "strh r0, [r1]\n"
    "ldrh r0, [r5]\n"
    "strh r0, [r1, #2]\n"
    "mov r0, sp\n"
    "movs r5, #1\n"
    "mov r3, sl\n"
    "strh r3, [r0, #8]\n"
    "adds r4, r7, #0\n"
    "adds r4, #0x1c\n"
    "ldr r1, [r4, #4]\n"
    "adds r0, r4, #0\n"
    "bl GetObjPaletteBank\n"
    "mov r1, sp\n"
    "strh r0, [r1, #4]\n"
    "adds r6, r7, #0\n"
    "adds r6, #0x14\n"
    "ldr r1, [r6, #4]\n"
    "adds r0, r6, #0\n"
    "bl GetObjTileIndex\n"
    "mov r1, sp\n"
    "strh r0, [r1, #6]\n"
    "mov r0, sp\n"
    "strb r5, [r0, #0x18]\n"
    "ldr r0, [r7]\n"
    "bl GetHardwareSpriteBuffer\n"
    "ldr r1, [sp, #0x1c]\n"
    "movs r2, #0\n"
    "str r4, [sp, #0x60]\n"
    "cmp r1, #0\n"
    "beq .Lmenu_6_0_00e6\n"
    "mov r4, sb\n"
    "ldrh r2, [r4, #4]\n"
    ".Lmenu_6_0_00e6:\n"
    "mov r3, sp\n"
    "bl DrawIndexedResourceSprites\n"
    "ldr r0, [r7]\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #0x24]\n"
    "ldr r1, [r6, #4]\n"
    "adds r0, r6, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "add r1, sp, #0x24\n"
    "ldr r0, [sp, #0x24]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_6_0_010c\n"
    "ldrh r3, [r1, #4]\n"
    ".Lmenu_6_0_010c:\n"
    "str r4, [sp, #0x68]\n"
    "lsls r2, r2, #5\n"
    "ldr r6, .Lmenu_6_0_0148\n"
    "adds r2, r2, r6\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r5, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r0, sp, #0x3c\n"
    "mov sb, r0\n"
    "ldr r1, [r4, #4]\n"
    "ldr r0, [r4, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_6_0_014c\n"
    "cmp r1, #0\n"
    "beq .Lmenu_6_0_0138\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0x3c\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_0138:\n"
    "ldr r5, [sp, #0x68]\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "mov r6, sp\n"
    "adds r6, #0x2c\n"
    "str r6, [sp, #0x64]\n"
    "b .Lmenu_6_0_0222\n"
    ".align 2, 0\n"
    ".Lmenu_6_0_0148: .word OBJ_VRAM0\n"
    ".Lmenu_6_0_014c:\n"
    "mov r8, r1\n"
    "mov r0, sl\n"
    "str r0, [sp, #0x54]\n"
    "ldr r1, [sp, #0x68]\n"
    "ldr r0, [r1]\n"
    "mov r2, r8\n"
    "subs r0, r2, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x50]\n"
    "add r1, sp, #0x54\n"
    "add r0, sp, #0x50\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_6_0_0168\n"
    "adds r0, r1, #0\n"
    ".Lmenu_6_0_0168:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_6_0_0186\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sl, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_6_0_018a\n"
    "mov r0, sl\n"
    "bl RetryMemoryAllocation\n"
    "b .Lmenu_6_0_018a\n"
    ".Lmenu_6_0_0186:\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    ".Lmenu_6_0_018a:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x6c]\n"
    "ldr r3, [sp, #0x68]\n"
    "ldr r2, [r3]\n"
    "adds r3, r5, #0\n"
    "mov r4, sp\n"
    "adds r4, #0x2c\n"
    "str r4, [sp, #0x64]\n"
    "cmp r2, r8\n"
    "beq .Lmenu_6_0_01b6\n"
    ".Lmenu_6_0_019e:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_6_0_01ae\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r6}\n"
    "stm r0!, {r4, r5, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_01ae:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "cmp r2, r8\n"
    "bne .Lmenu_6_0_019e\n"
    ".Lmenu_6_0_01b6:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x54]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_6_0_01d2\n"
    "cmp r5, #0\n"
    "beq .Lmenu_6_0_01ce\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_01ce:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_6_0_01fa\n"
    ".Lmenu_6_0_01d2:\n"
    "mov r8, r0\n"
    "adds r2, r5, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_6_0_01f8\n"
    ".Lmenu_6_0_01da:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_6_0_01ea\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r6}\n"
    "stm r0!, {r4, r5, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_01ea:\n"
    "movs r0, #1\n"
    "rsbs r0, r0, #0\n"
    "add r8, r0\n"
    "adds r2, #0x10\n"
    "mov r1, r8\n"
    "cmp r1, #0\n"
    "bne .Lmenu_6_0_01da\n"
    ".Lmenu_6_0_01f8:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_6_0_01fa:\n"
    "ldr r3, [sp, #0x68]\n"
    "ldr r2, [r3, #4]\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lmenu_6_0_020c\n"
    ".Lmenu_6_0_0206:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lmenu_6_0_0206\n"
    ".Lmenu_6_0_020c:\n"
    "cmp r0, #0\n"
    "beq .Lmenu_6_0_0214\n"
    "bl free\n"
    ".Lmenu_6_0_0214:\n"
    "ldr r0, [sp, #0x6c]\n"
    "add r0, sl\n"
    "ldr r4, [sp, #0x6c]\n"
    "ldr r6, [sp, #0x68]\n"
    "str r4, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_6_0_0222:\n"
    "ldr r0, [r7]\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #0x2c]\n"
    "ldr r7, [sp, #0x60]\n"
    "ldr r1, [r7, #4]\n"
    "adds r0, r7, #0\n"
    "bl GetObjPaletteBank\n"
    "adds r2, r0, #0\n"
    "ldr r0, [sp, #0x2c]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_6_0_0244\n"
    "ldr r0, [sp, #0x64]\n"
    "ldrh r3, [r0, #4]\n"
    ".Lmenu_6_0_0244:\n"
    "adds r6, r4, #0\n"
    "lsls r2, r2, #5\n"
    "ldr r1, .Lmenu_6_0_0278\n"
    "adds r2, r2, r1\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r5, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r2, sp, #0x3c\n"
    "mov r8, r2\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_6_0_027c\n"
    "cmp r1, #0\n"
    "beq .Lmenu_6_0_0270\n"
    "adds r0, r1, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r3, r4, r5}\n"
    "stm r0!, {r3, r4, r5}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_0270:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lmenu_6_0_033c\n"
    ".align 2, 0\n"
    ".Lmenu_6_0_0278: .word OBJ_PLTT\n"
    ".Lmenu_6_0_027c:\n"
    "mov sl, r1\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x5c]\n"
    "ldr r0, [r6]\n"
    "subs r0, r1, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x58]\n"
    "add r1, sp, #0x5c\n"
    "add r0, sp, #0x58\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_6_0_0294\n"
    "adds r0, r1, #0\n"
    ".Lmenu_6_0_0294:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_6_0_02b2\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_6_0_02b6\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lmenu_6_0_02b6\n"
    ".Lmenu_6_0_02b2:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lmenu_6_0_02b6:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x6c]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "cmp r2, sl\n"
    "beq .Lmenu_6_0_02da\n"
    ".Lmenu_6_0_02c2:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_6_0_02d2\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_02d2:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "cmp r2, sl\n"
    "bne .Lmenu_6_0_02c2\n"
    ".Lmenu_6_0_02da:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x5c]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_6_0_02f6\n"
    "cmp r5, #0\n"
    "beq .Lmenu_6_0_02f2\n"
    "adds r0, r5, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_02f2:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_6_0_0318\n"
    ".Lmenu_6_0_02f6:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_6_0_0316\n"
    ".Lmenu_6_0_02fe:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_6_0_030e\n"
    "adds r0, r2, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_6_0_030e:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_6_0_02fe\n"
    ".Lmenu_6_0_0316:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_6_0_0318:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lmenu_6_0_0328\n"
    ".Lmenu_6_0_0322:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lmenu_6_0_0322\n"
    ".Lmenu_6_0_0328:\n"
    "cmp r0, #0\n"
    "beq .Lmenu_6_0_0330\n"
    "bl free\n"
    ".Lmenu_6_0_0330:\n"
    "ldr r0, [sp, #0x6c]\n"
    "add r0, sb\n"
    "ldr r1, [sp, #0x6c]\n"
    "str r1, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_6_0_033c:\n"
    "add sp, #0x70\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
);

MenuGridPosition GameSceneMenuCorePrefix::GetCursorPosition(i32 index) const
{
    MenuGridPosition position;
    switch (index) {
    case 0:
        if (left_panel.value != nullptr)
            position = GetMenuGridLeftHeaderPosition(left_panel.value);
        break;
    case 9:
        if (right_panel.value != nullptr)
            position = GetMenuGridRightHeaderPosition(right_panel.value);
        break;
    default:
        if (index <= 8) {
            if (left_panel.value != nullptr)
                position = GetMenuGridLeftCellPosition(left_panel.value, index - 1);
        } else {
            if (right_panel.value != nullptr)
                position = GetMenuGridRightCellPosition(right_panel.value, index - 10);
        }
        break;
    }
    return position;
}

i32 GameSceneMenuCorePrefix::GetItemIndex(i32 selection, i32 page) const
{
    i32 offset;
    if (selection <= 8)
        offset = (page << 3) - 1;
    else
        offset = (page << 3) - 10;
    return selection + offset;
}

GameSceneMenuSelectionCore::GameSceneMenuSelectionCore(GameStateSaveImage * image)
    : GameSceneMenuCorePrefix(image), cursor(), sprite(), tilemap()
{
}

bool GameSceneMenuSelectionCore::IsCursedTool(Tool tool) const
{
    switch (tool.GetId()) {
    case ITEM_TOOL_SICKLE_CURSED:
    case ITEM_TOOL_HOE_CURSED:
    case ITEM_TOOL_AXE_CURSED:
    case ITEM_TOOL_HAMMER_CURSED:
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_FISHING_ROD_CURSED:
        return true;
    default:
        return false;
    }
}


extern "C" void func_080CD620(GameSceneMenuCorePrefix * self);

void func_080CE294(GameSceneMenuCorePrefix * self)
{
    func_080CD620(self);

    FirstFieldUiOwner & ui = (FirstFieldUiOwner &)self->ui;

    func_08050E98(ui, 1);
    func_08050E98(ui, 2);
    func_08050E98(ui, 4);
    func_08050E98(ui, 8);
}

void GameSceneMenuSelectionCore::Update()
{
    if (cursor.value != nullptr)
        UpdateMenuCursorRendering(cursor.value);
    if (sprite.value != nullptr)
        UpdateMenuSpriteRendering(sprite.value);
    if (tilemap.value != nullptr) {
        UpdateMenuTilemapRendering(tilemap.value);
    }
    GameSceneMenuCorePrefix::Update();
}

extern "C" u8 const gUnk_08527094[];

GameSceneMenuTilemapData::GameSceneMenuTilemapData(GameSceneMenuCorePrefix * owner)
    : core(owner), unk_04(2), unk_0C(2), unk_14(), archive(gUnk_08527094),
      first(&archive, 0, 0x100), second(&archive, 1, 0x100), unk_BC(0), commands()
{
}

GameSceneMenuTilemapData::~GameSceneMenuTilemapData()
{
    GameSceneMenuCommandIterator current = commands.Begin();
    GameSceneMenuCommandIterator end = commands.End();
    for (; current != end; ++current)
        delete *current;
}

extern "C" void QueueMenuTilemapRect(GameSceneMenuTilemapData * data, u16 * destination,
    u16 first_tile, u32 width, u32 height, u16 palette, u32 row_stride)
{
    FontTilemapRectCommand * command = new FontTilemapRectCommand(destination,
        first_tile, width, height, palette, row_stride);
    data->commands.Insert(data->commands.End(), command);
    GetHardwareCommandList(reinterpret_cast<void * const *>(data->core))->Append(command);
}

extern "C" void QueueMenuTilemapDecimal(GameSceneMenuTilemapData * data, u32 value,
    u16 * right_tile, u16 base_tile, u16 palette, u32 row_stride)
{
    FontTilemapSingleTileDecimalCommand * command = new FontTilemapSingleTileDecimalCommand(
        value, right_tile, base_tile, palette, row_stride);
    data->commands.Insert(data->commands.End(), command);
    GetHardwareCommandList(reinterpret_cast<void * const *>(data->core))->Append(command);
}

asm_unified(
    ".text\n"
    "thumb_func_start func_080CE598\n"
    "func_080CE598:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x60\n"
    "adds r6, r0, #0\n"
    "adds r0, #0x50\n"
    "ldr r1, [r6, #0x50]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r6, #0x54]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "add r0, sp, #0xc\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "ldr r0, [r6]\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0x1c\n"
    "ldr r0, [sp, #0x1c]\n"
    "mov r8, r0\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x14\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjPaletteBank\n"
    "adds r2, r0, #0\n"
    "ldr r0, [sp, #0x1c]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_2_004a\n"
    "ldrh r3, [r4, #4]\n"
    ".Lmenu_9_2_004a:\n"
    "str r5, [sp, #0x58]\n"
    "lsls r2, r2, #5\n"
    "ldr r1, .Lmenu_9_2_00a0\n"
    "adds r2, r2, r1\n"
    "add r0, sp, #0x2c\n"
    "mov r1, r8\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r2, sp, #0x2c\n"
    "mov sb, r2\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_9_2_00a4\n"
    "cmp r1, #0\n"
    "beq .Lmenu_9_2_0076\n"
    "adds r0, r1, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r3, r4, r5}\n"
    "stm r0!, {r3, r4, r5}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_2_0076:\n"
    "ldr r7, [sp, #0x58]\n"
    "ldr r0, [r7, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r7, #4]\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x4c\n"
    "str r0, [sp, #0x4c]\n"
    "adds r1, r6, #0\n"
    "adds r1, #0x4e\n"
    "str r1, [sp, #0x50]\n"
    "adds r2, r6, #0\n"
    "adds r2, #0x84\n"
    "str r2, [sp, #0x44]\n"
    "adds r3, r6, #0\n"
    "adds r3, #0x86\n"
    "str r3, [sp, #0x48]\n"
    "adds r4, r6, #0\n"
    "adds r4, #0xbc\n"
    "str r4, [sp, #0x54]\n"
    "b .Lmenu_9_2_018a\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_9_2_00a0: .word 0x5000200\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_9_2_00a0: .word OBJ_PLTT\n"
#endif
    ".Lmenu_9_2_00a4:\n"
    "mov r8, r1\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x40]\n"
    "ldr r5, [sp, #0x58]\n"
    "ldr r0, [r5]\n"
    "subs r0, r1, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x3c]\n"
    "add r1, sp, #0x40\n"
    "add r0, sp, #0x3c\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_9_2_00be\n"
    "adds r0, r1, #0\n"
    ".Lmenu_9_2_00be:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_2_00dc\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sl, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_9_2_00e0\n"
    "mov r0, sl\n"
    "bl RetryMemoryAllocation\n"
    "b .Lmenu_9_2_00e0\n"
    ".Lmenu_9_2_00dc:\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    ".Lmenu_9_2_00e0:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x5c]\n"
    "ldr r7, [sp, #0x58]\n"
    "ldr r2, [r7]\n"
    "adds r3, r5, #0\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x4c\n"
    "str r0, [sp, #0x4c]\n"
    "adds r1, r6, #0\n"
    "adds r1, #0x4e\n"
    "str r1, [sp, #0x50]\n"
    "adds r4, r6, #0\n"
    "adds r4, #0x84\n"
    "str r4, [sp, #0x44]\n"
    "adds r5, r6, #0\n"
    "adds r5, #0x86\n"
    "str r5, [sp, #0x48]\n"
    "adds r7, r6, #0\n"
    "adds r7, #0xbc\n"
    "str r7, [sp, #0x54]\n"
    "cmp r2, r8\n"
    "beq .Lmenu_9_2_0124\n"
    ".Lmenu_9_2_010c:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_9_2_011c\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_2_011c:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "cmp r2, r8\n"
    "bne .Lmenu_9_2_010c\n"
    ".Lmenu_9_2_0124:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x40]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_9_2_0140\n"
    "cmp r5, #0\n"
    "beq .Lmenu_9_2_013c\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_2_013c:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_9_2_0162\n"
    ".Lmenu_9_2_0140:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_9_2_0160\n"
    ".Lmenu_9_2_0148:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_9_2_0158\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_2_0158:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_9_2_0148\n"
    ".Lmenu_9_2_0160:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_9_2_0162:\n"
    "ldr r7, [sp, #0x58]\n"
    "ldr r2, [r7, #4]\n"
    "ldr r0, [r7]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lmenu_9_2_0174\n"
    ".Lmenu_9_2_016e:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lmenu_9_2_016e\n"
    ".Lmenu_9_2_0174:\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_2_017c\n"
    "bl free\n"
    ".Lmenu_9_2_017c:\n"
    "ldr r0, [sp, #0x5c]\n"
    "add r0, sl\n"
    "ldr r1, [sp, #0x5c]\n"
    "ldr r2, [sp, #0x58]\n"
    "str r1, [r2]\n"
    "str r5, [r2, #4]\n"
    "str r0, [r2, #0xc]\n"
    ".Lmenu_9_2_018a:\n"
    "movs r5, #0\n"
    "movs r1, #0xe8\n"
    "ldr r3, [sp, #0x4c]\n"
    "strh r1, [r3]\n"
    "movs r0, #0x28\n"
    "ldr r4, [sp, #0x50]\n"
    "strh r0, [r4]\n"
    "ldr r7, [sp, #0x44]\n"
    "strh r1, [r7]\n"
    "movs r0, #0x50\n"
    "ldr r1, [sp, #0x48]\n"
    "strh r0, [r1]\n"
    "ldr r2, [sp, #0x54]\n"
    "ldr r1, [r2]\n"
    "adds r1, #1\n"
    "ldr r2, .Lmenu_9_2_01ec\n"
    "str r5, [sp]\n"
    "movs r4, #0x20\n"
    "str r4, [sp, #4]\n"
    "adds r0, r6, #0\n"
    "movs r3, #0x20\n"
    "bl QueueMenuTilemapDecimal\n"
    "ldr r1, .Lmenu_9_2_01f0\n"
    "movs r0, #1\n"
    "str r0, [sp]\n"
    "str r5, [sp, #4]\n"
    "str r4, [sp, #8]\n"
    "adds r0, r6, #0\n"
    "movs r2, #0x2d\n"
    "movs r3, #1\n"
    "bl QueueMenuTilemapRect\n"
    "ldr r2, .Lmenu_9_2_01f4\n"
    "str r5, [sp]\n"
    "str r4, [sp, #4]\n"
    "adds r0, r6, #0\n"
    "movs r1, #8\n"
    "movs r3, #0x20\n"
    "bl QueueMenuTilemapDecimal\n"
    "add sp, #0x60\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lmenu_9_2_01ec: .word 0x600f0f6\n"
    ".Lmenu_9_2_01f0: .word 0x600f0f8\n"
    ".Lmenu_9_2_01f4: .word 0x600f0fa\n"
    "\n"
    "thumb_func_start UpdateMenuTilemapRendering\n"
    "UpdateMenuTilemapRendering:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x64\n"
    "adds r6, r0, #0\n"
    "adds r3, r6, #0\n"
    "adds r3, #0x80\n"
    "movs r1, #0\n"
    "movs r0, #1\n"
    "mov r8, r0\n"
    "mov r2, r8\n"
    "strb r2, [r3]\n"
    "adds r0, r6, #0\n"
    "adds r0, #0xb8\n"
    "strb r2, [r0]\n"
    "mov r0, sp\n"
    "movs r2, #0\n"
    "strh r1, [r0]\n"
    "strh r1, [r0, #2]\n"
    "strh r1, [r0, #4]\n"
    "strh r1, [r0, #6]\n"
    "strh r1, [r0, #8]\n"
    "str r1, [sp, #0xc]\n"
    "strb r2, [r0, #0x10]\n"
    "strb r2, [r0, #0x11]\n"
    "str r1, [sp, #0x14]\n"
    "strb r2, [r0, #0x18]\n"
    "ldrb r0, [r3]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_9_3_0042\n"
    "b .Lmenu_9_3_0200\n"
    ".Lmenu_9_3_0042:\n"
    "ldr r0, [r6]\n"
    "adds r0, #0x88\n"
    "ldr r0, [r0]\n"
    "adds r4, r6, #0\n"
    "adds r4, #0x50\n"
    "cmp r0, #3\n"
    "bne .Lmenu_9_3_0056\n"
    "adds r0, r4, #0\n"
    "bl UpdateIndexedResourceHandle\n"
    ".Lmenu_9_3_0056:\n"
    "add r7, sp, #0x1c\n"
    "ldr r1, [r6, #0x50]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r4, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r6, #0x54]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "adds r0, r7, #0\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "mov r1, sp\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x64\n"
    "ldm r0!, {r3, r4, r5}\n"
    "stm r1!, {r3, r4, r5}\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldr r0, [r0]\n"
    "str r0, [r1]\n"
    "mov r1, sp\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x4c\n"
    "ldrh r0, [r0]\n"
    "strh r0, [r1]\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x4e\n"
    "ldrh r0, [r0]\n"
    "strh r0, [r1, #2]\n"
    "mov r0, sp\n"
    "movs r4, #1\n"
    "mov r5, r8\n"
    "strh r5, [r0, #8]\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x14\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjPaletteBank\n"
    "mov r1, sp\n"
    "strh r0, [r1, #4]\n"
    "adds r5, r6, #4\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "mov r1, sp\n"
    "strh r0, [r1, #6]\n"
    "mov r0, sp\n"
    "strb r4, [r0, #0x18]\n"
    "ldr r0, [r6]\n"
    "bl GetHardwareSpriteBuffer\n"
    "ldr r1, [sp, #0x1c]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lmenu_9_3_00ca\n"
    "ldrh r2, [r7, #4]\n"
    ".Lmenu_9_3_00ca:\n"
    "mov r3, sp\n"
    "bl DrawIndexedResourceSprites\n"
    "ldr r0, [r6]\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "ldr r7, [sp, #0x24]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "add r1, sp, #0x24\n"
    "ldr r0, [sp, #0x24]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_3_00f0\n"
    "ldrh r3, [r1, #4]\n"
    ".Lmenu_9_3_00f0:\n"
    "str r4, [sp, #0x5c]\n"
    "lsls r2, r2, #5\n"
    "ldr r0, .Lmenu_9_3_0128\n"
    "adds r2, r2, r0\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r1, sp, #0x3c\n"
    "mov sb, r1\n"
    "ldr r1, [r4, #4]\n"
    "ldr r0, [r4, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_9_3_012c\n"
    "cmp r1, #0\n"
    "beq .Lmenu_9_3_011c\n"
    "adds r0, r1, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_011c:\n"
    "ldr r5, [sp, #0x5c]\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lmenu_9_3_0200\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_9_3_0128: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_9_3_0128: .word OBJ_VRAM0\n"
#endif
    ".Lmenu_9_3_012c:\n"
    "str r1, [sp, #0x60]\n"
    "mov r7, r8\n"
    "str r7, [sp, #0x50]\n"
    "ldr r1, [sp, #0x5c]\n"
    "ldr r0, [r1]\n"
    "ldr r2, [sp, #0x60]\n"
    "subs r0, r2, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x4c]\n"
    "add r1, sp, #0x50\n"
    "add r0, sp, #0x4c\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_9_3_0148\n"
    "adds r0, r1, #0\n"
    ".Lmenu_9_3_0148:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_3_0166\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sl, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_9_3_016a\n"
    "mov r0, sl\n"
    "bl RetryMemoryAllocation\n"
    "b .Lmenu_9_3_016a\n"
    ".Lmenu_9_3_0166:\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    ".Lmenu_9_3_016a:\n"
    "adds r4, r0, #0\n"
    "mov r8, r4\n"
    "ldr r3, [sp, #0x5c]\n"
    "ldr r2, [r3]\n"
    "mov r3, r8\n"
    "ldr r4, [sp, #0x60]\n"
    "cmp r2, r4\n"
    "beq .Lmenu_9_3_0194\n"
    ".Lmenu_9_3_017a:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_9_3_018a\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_018a:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r5, [sp, #0x60]\n"
    "cmp r2, r5\n"
    "bne .Lmenu_9_3_017a\n"
    ".Lmenu_9_3_0194:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x50]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_9_3_01b0\n"
    "cmp r4, #0\n"
    "beq .Lmenu_9_3_01ac\n"
    "adds r0, r4, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_01ac:\n"
    "adds r4, #0x10\n"
    "b .Lmenu_9_3_01d8\n"
    ".Lmenu_9_3_01b0:\n"
    "mov ip, r0\n"
    "adds r2, r4, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_3_01d6\n"
    ".Lmenu_9_3_01b8:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_9_3_01c8\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_01c8:\n"
    "movs r0, #1\n"
    "rsbs r0, r0, #0\n"
    "add ip, r0\n"
    "adds r2, #0x10\n"
    "mov r1, ip\n"
    "cmp r1, #0\n"
    "bne .Lmenu_9_3_01b8\n"
    ".Lmenu_9_3_01d6:\n"
    "adds r4, r2, #0\n"
    ".Lmenu_9_3_01d8:\n"
    "ldr r3, [sp, #0x5c]\n"
    "ldr r2, [r3, #4]\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lmenu_9_3_01ea\n"
    ".Lmenu_9_3_01e4:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lmenu_9_3_01e4\n"
    ".Lmenu_9_3_01ea:\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_3_01f2\n"
    "bl free\n"
    ".Lmenu_9_3_01f2:\n"
    "mov r0, sl\n"
    "add r0, r8\n"
    "mov r5, r8\n"
    "ldr r7, [sp, #0x5c]\n"
    "str r5, [r7]\n"
    "str r4, [r7, #4]\n"
    "str r0, [r7, #0xc]\n"
    ".Lmenu_9_3_0200:\n"
    "adds r0, r6, #0\n"
    "adds r0, #0xb8\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_9_3_020c\n"
    "b .Lmenu_9_3_03bc\n"
    ".Lmenu_9_3_020c:\n"
    "ldr r0, [r6]\n"
    "adds r0, #0x88\n"
    "ldr r0, [r0]\n"
    "adds r4, r6, #0\n"
    "adds r4, #0x88\n"
    "cmp r0, #3\n"
    "bne .Lmenu_9_3_0220\n"
    "adds r0, r4, #0\n"
    "bl UpdateIndexedResourceHandle\n"
    ".Lmenu_9_3_0220:\n"
    "add r7, sp, #0x1c\n"
    "ldr r1, [r4]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r4, #0xc]\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x8c\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "adds r0, r7, #0\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "mov r1, sp\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x9c\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldm r0!, {r2, r3, r5}\n"
    "stm r1!, {r2, r3, r5}\n"
    "ldr r0, [r0]\n"
    "str r0, [r1]\n"
    "mov r1, sp\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x84\n"
    "ldrh r0, [r0]\n"
    "strh r0, [r1]\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x86\n"
    "ldrh r0, [r0]\n"
    "strh r0, [r1, #2]\n"
    "mov r0, sp\n"
    "movs r4, #1\n"
    "movs r5, #1\n"
    "mov sb, r5\n"
    "mov r1, sb\n"
    "strh r1, [r0, #8]\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x14\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjPaletteBank\n"
    "mov r1, sp\n"
    "strh r0, [r1, #4]\n"
    "adds r5, r6, #0\n"
    "adds r5, #0xc\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "mov r1, sp\n"
    "strh r0, [r1, #6]\n"
    "mov r0, sp\n"
    "strb r4, [r0, #0x18]\n"
    "ldr r0, [r6]\n"
    "bl GetHardwareSpriteBuffer\n"
    "ldr r1, [sp, #0x1c]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lmenu_9_3_029e\n"
    "ldrh r2, [r7, #4]\n"
    ".Lmenu_9_3_029e:\n"
    "mov r3, sp\n"
    "bl DrawIndexedResourceSprites\n"
    "ldr r0, [r6]\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "ldr r6, [sp, #0x24]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "add r1, sp, #0x24\n"
    "ldr r0, [sp, #0x24]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_3_02c4\n"
    "ldrh r3, [r1, #4]\n"
    ".Lmenu_9_3_02c4:\n"
    "adds r5, r4, #0\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lmenu_9_3_02f8\n"
    "adds r2, r2, r4\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r6, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r6, sp, #0x3c\n"
    "mov r8, r6\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_9_3_02fc\n"
    "cmp r1, #0\n"
    "beq .Lmenu_9_3_02f0\n"
    "adds r0, r1, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_02f0:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lmenu_9_3_03bc\n"
#if defined(REGION_JP)
    ".Lmenu_9_3_02f8: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lmenu_9_3_02f8: .word OBJ_VRAM0\n"
#endif
    ".Lmenu_9_3_02fc:\n"
    "mov sl, r1\n"
    "mov r4, sb\n"
    "str r4, [sp, #0x58]\n"
    "ldr r0, [r5]\n"
    "subs r0, r1, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x54]\n"
    "add r1, sp, #0x58\n"
    "add r0, sp, #0x54\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_9_3_0314\n"
    "adds r0, r1, #0\n"
    ".Lmenu_9_3_0314:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_3_0332\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_9_3_0336\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lmenu_9_3_0336\n"
    ".Lmenu_9_3_0332:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lmenu_9_3_0336:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x60]\n"
    "ldr r2, [r5]\n"
    "adds r3, r4, #0\n"
    "cmp r2, sl\n"
    "beq .Lmenu_9_3_035a\n"
    ".Lmenu_9_3_0342:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_9_3_0352\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_0352:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "cmp r2, sl\n"
    "bne .Lmenu_9_3_0342\n"
    ".Lmenu_9_3_035a:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x58]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_9_3_0376\n"
    "cmp r4, #0\n"
    "beq .Lmenu_9_3_0372\n"
    "adds r0, r4, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r6, r7}\n"
    "stm r0!, {r2, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_0372:\n"
    "adds r4, #0x10\n"
    "b .Lmenu_9_3_0398\n"
    ".Lmenu_9_3_0376:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_9_3_0396\n"
    ".Lmenu_9_3_037e:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_9_3_038e\n"
    "adds r0, r2, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_9_3_038e:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_9_3_037e\n"
    ".Lmenu_9_3_0396:\n"
    "adds r4, r2, #0\n"
    ".Lmenu_9_3_0398:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lmenu_9_3_03a8\n"
    ".Lmenu_9_3_03a2:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lmenu_9_3_03a2\n"
    ".Lmenu_9_3_03a8:\n"
    "cmp r0, #0\n"
    "beq .Lmenu_9_3_03b0\n"
    "bl free\n"
    ".Lmenu_9_3_03b0:\n"
    "ldr r0, [sp, #0x60]\n"
    "add r0, sb\n"
    "ldr r1, [sp, #0x60]\n"
    "str r1, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lmenu_9_3_03bc:\n"
    "add sp, #0x64\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    "\n"
);

extern "C" void func_080CEB5C(GameSceneMenuTilemapData * data, u32 frame)
{
    data->unk_BC = frame;

    QueueMenuTilemapDecimal(data, frame + 1, (u16 *)0x0600F0F6, 32, 0, 32);
}

extern "C" u32 func_080CEB80(GameSceneMenuTilemapData * data)
{
    if (data->unk_BC <= 6)
        data->unk_BC++;
    else
        data->unk_BC = 0;

    QueueMenuTilemapDecimal(data, data->unk_BC + 1, (u16 *)0x0600F0F6, 32, 0, 32);

    return data->unk_BC;
}

extern "C" u32 func_080CEBC0(GameSceneMenuTilemapData * data)
{
    if (data->unk_BC != 0)
        data->unk_BC--;
    else
        data->unk_BC = 7;

    QueueMenuTilemapDecimal(data, data->unk_BC + 1, (u16 *)0x0600F0F6, 32, 0, 32);

    return data->unk_BC;
}

GameSceneMenuSpriteData::GameSceneMenuSpriteData(GameSceneMenuCorePrefix * owner)
    : core(owner),
#if defined(REGION_JP)
      archive(gUnk_084DABB8),
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
      archive(gUnk_08754C0C),
#endif
      sprite(&archive, 1, 0x100), state(4), resource(),
      unk_7C(18), unk_80(0), unk_84(0)
{
}

void GameSceneMenuSpriteData::Show(i32 selection, u32 page)
{
    unk_84 = 1;
    sprite.unk_34 = 1;
    // Wait until the current animation wraps.
    for (;;) {
        if (UpdateIndexedResourceHandle(&sprite.handle).flags.wrapped)
            break;
    }
    MenuGridPosition position = core->GetCursorPosition(selection);
    sprite.unk_00 = position.x + 8;
    sprite.unk_02 = position.y;
    unk_7C = selection;
    unk_80 = page;
}

void GameSceneMenuSpriteData::Hide()
{
    unk_84 = 0;
    sprite.unk_34 = 0;
    unk_7C = 18;
    unk_80 = 0;
}

asm_unified(
    ".text\n"
    "thumb_func_start UpdateMenuSpriteRendering\n"
    "UpdateMenuSpriteRendering:\n"
    ".align 2, 0\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x6c\n"
    "mov r8, r0\n"
    "adds r0, #0x84\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_0048\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "adds r0, #0x94\n"
    "ldr r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_0048\n"
    "mov r2, r8\n"
    "adds r2, #0x80\n"
    "adds r0, #0xbc\n"
    "ldr r1, [r0]\n"
    "ldr r0, [r2]\n"
    "cmp r0, r1\n"
    "beq .Lmenu_10_0_0040\n"
    "mov r2, r8\n"
    "ldr r0, [r2, #0x7c]\n"
    "cmp r0, #9\n"
    "ble .Lmenu_10_0_0040\n"
    "mov r1, r8\n"
    "adds r1, #0x68\n"
    "movs r0, #0\n"
    "b .Lmenu_10_0_0046\n"
    ".Lmenu_10_0_0040:\n"
    "mov r1, r8\n"
    "adds r1, #0x68\n"
    "movs r0, #1\n"
    ".Lmenu_10_0_0046:\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_0_0048:\n"
    "mov r0, r8\n"
    "adds r0, #0x68\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_10_0_0054\n"
    "b .Lmenu_10_0_0358\n"
    ".Lmenu_10_0_0054:\n"
    "mov r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r0, #0x88\n"
    "ldr r0, [r0]\n"
    "mov r4, r8\n"
    "adds r4, #0x38\n"
    "cmp r0, #3\n"
    "bne .Lmenu_10_0_006a\n"
    "adds r0, r4, #0\n"
    "bl UpdateIndexedResourceHandle\n"
    ".Lmenu_10_0_006a:\n"
    "mov r5, r8\n"
    "ldr r1, [r5, #0x38]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r4, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r5, #0x3c]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "mov r0, sp\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "add r6, sp, #0x20\n"
    "movs r1, #0\n"
    "movs r0, #0\n"
    "strh r0, [r6]\n"
    "strh r0, [r6, #2]\n"
    "strh r0, [r6, #4]\n"
    "strh r0, [r6, #6]\n"
    "strh r0, [r6, #8]\n"
    "str r0, [r6, #0xc]\n"
    "strb r1, [r6, #0x10]\n"
    "strb r1, [r6, #0x11]\n"
    "str r0, [r6, #0x14]\n"
    "strb r1, [r6, #0x18]\n"
    "mov r1, sp\n"
    "ldr r0, [sp]\n"
    "movs r2, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_00a8\n"
    "ldrh r2, [r1, #4]\n"
    ".Lmenu_10_0_00a8:\n"
    "cmp r2, #0\n"
    "bne .Lmenu_10_0_00ae\n"
    "b .Lmenu_10_0_0358\n"
    ".Lmenu_10_0_00ae:\n"
    "adds r1, r6, #0\n"
    "mov r0, r8\n"
    "adds r0, #0x4c\n"
    "ldm r0!, {r2, r3, r7}\n"
    "stm r1!, {r2, r3, r7}\n"
    "ldm r0!, {r4, r5, r7}\n"
    "stm r1!, {r4, r5, r7}\n"
    "ldr r0, [r0]\n"
    "str r0, [r1]\n"
    "mov r1, r8\n"
    "ldrh r0, [r1, #0x34]\n"
    "strh r0, [r6]\n"
    "ldrh r0, [r1, #0x36]\n"
    "strh r0, [r6, #2]\n"
    "movs r5, #1\n"
    "movs r2, #1\n"
    "mov sl, r2\n"
    "mov r3, sl\n"
    "strh r3, [r6, #8]\n"
    "mov r4, r8\n"
    "adds r4, #0x74\n"
    "ldr r1, [r4, #4]\n"
    "adds r0, r4, #0\n"
    "bl GetObjPaletteBank\n"
    "strh r0, [r6, #4]\n"
    "mov r7, r8\n"
    "adds r7, #0x6c\n"
    "ldr r1, [r7, #4]\n"
    "adds r0, r7, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r6, #6]\n"
    "strb r5, [r6, #0x18]\n"
    "mov r5, r8\n"
    "ldr r0, [r5]\n"
    "bl GetHardwareSpriteBuffer\n"
    "ldr r1, [sp]\n"
    "mov r3, sp\n"
    "movs r2, #0\n"
    "str r4, [sp, #0x5c]\n"
    "cmp r1, #0\n"
    "beq .Lmenu_10_0_0108\n"
    "ldrh r2, [r3, #4]\n"
    ".Lmenu_10_0_0108:\n"
    "adds r3, r6, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #8\n"
    "ldr r2, [sp, #8]\n"
    "mov sb, r2\n"
    "ldr r1, [r7, #4]\n"
    "adds r0, r7, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [sp, #8]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_0132\n"
    "ldrh r3, [r4, #4]\n"
    ".Lmenu_10_0_0132:\n"
    "adds r6, r5, #0\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lmenu_10_0_016c\n"
    "adds r2, r2, r4\n"
    "add r0, sp, #0x3c\n"
    "mov r1, sb\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r5, sp, #0x3c\n"
    "mov sb, r5\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_10_0_0170\n"
    "cmp r1, #0\n"
    "beq .Lmenu_10_0_015e\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0x3c\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_015e:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "mov r4, sp\n"
    "adds r4, #0x10\n"
    "str r4, [sp, #0x60]\n"
    "b .Lmenu_10_0_023c\n"
    ".align 2, 0\n"
    ".Lmenu_10_0_016c: .word OBJ_VRAM0\n"
    ".Lmenu_10_0_0170:\n"
    "str r1, [sp, #0x64]\n"
    "mov r5, sl\n"
    "str r5, [sp, #0x50]\n"
    "ldr r0, [r6]\n"
    "adds r7, r1, #0\n"
    "subs r0, r7, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x4c]\n"
    "add r1, sp, #0x50\n"
    "add r0, sp, #0x4c\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_10_0_018a\n"
    "adds r0, r1, #0\n"
    ".Lmenu_10_0_018a:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_01a8\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sl, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_10_0_01ac\n"
    "mov r0, sl\n"
    "bl RetryMemoryAllocation\n"
    "b .Lmenu_10_0_01ac\n"
    ".Lmenu_10_0_01a8:\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    ".Lmenu_10_0_01ac:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x68]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x10\n"
    "str r0, [sp, #0x60]\n"
    "ldr r1, [sp, #0x64]\n"
    "cmp r2, r1\n"
    "beq .Lmenu_10_0_01da\n"
    ".Lmenu_10_0_01c0:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_0_01d0\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_01d0:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x64]\n"
    "cmp r2, r0\n"
    "bne .Lmenu_10_0_01c0\n"
    ".Lmenu_10_0_01da:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x50]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_10_0_01f6\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_0_01f2\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_01f2:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_10_0_0218\n"
    ".Lmenu_10_0_01f6:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_0_0216\n"
    ".Lmenu_10_0_01fe:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_10_0_020e\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_020e:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_10_0_01fe\n"
    ".Lmenu_10_0_0216:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_10_0_0218:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lmenu_10_0_0228\n"
    ".Lmenu_10_0_0222:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lmenu_10_0_0222\n"
    ".Lmenu_10_0_0228:\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_0230\n"
    "bl free\n"
    ".Lmenu_10_0_0230:\n"
    "ldr r0, [sp, #0x68]\n"
    "add r0, sl\n"
    "ldr r7, [sp, #0x68]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_10_0_023c:\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #0x10]\n"
    "ldr r2, [sp, #0x5c]\n"
    "ldr r1, [r2, #4]\n"
    "adds r0, r2, #0\n"
    "bl GetObjPaletteBank\n"
    "adds r2, r0, #0\n"
    "ldr r0, [sp, #0x10]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_0260\n"
    "ldr r7, [sp, #0x60]\n"
    "ldrh r3, [r7, #4]\n"
    ".Lmenu_10_0_0260:\n"
    "adds r6, r4, #0\n"
    "lsls r2, r2, #5\n"
    "ldr r0, .Lmenu_10_0_0294\n"
    "adds r2, r2, r0\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r5, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r1, sp, #0x3c\n"
    "mov r8, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_10_0_0298\n"
    "cmp r1, #0\n"
    "beq .Lmenu_10_0_028c\n"
    "adds r0, r1, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_028c:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lmenu_10_0_0358\n"
    ".align 2, 0\n"
    ".Lmenu_10_0_0294: .word OBJ_PLTT\n"
    ".Lmenu_10_0_0298:\n"
    "mov sl, r1\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x58]\n"
    "ldr r0, [r6]\n"
    "subs r0, r1, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x54]\n"
    "add r1, sp, #0x58\n"
    "add r0, sp, #0x54\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_10_0_02b0\n"
    "adds r0, r1, #0\n"
    ".Lmenu_10_0_02b0:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_02ce\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_10_0_02d2\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lmenu_10_0_02d2\n"
    ".Lmenu_10_0_02ce:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lmenu_10_0_02d2:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x68]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "cmp r2, sl\n"
    "beq .Lmenu_10_0_02f6\n"
    ".Lmenu_10_0_02de:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_0_02ee\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_02ee:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "cmp r2, sl\n"
    "bne .Lmenu_10_0_02de\n"
    ".Lmenu_10_0_02f6:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x58]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_10_0_0312\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_0_030e\n"
    "adds r0, r5, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_030e:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_10_0_0334\n"
    ".Lmenu_10_0_0312:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_0_0332\n"
    ".Lmenu_10_0_031a:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_10_0_032a\n"
    "adds r0, r2, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_0_032a:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_10_0_031a\n"
    ".Lmenu_10_0_0332:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_10_0_0334:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lmenu_10_0_0344\n"
    ".Lmenu_10_0_033e:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lmenu_10_0_033e\n"
    ".Lmenu_10_0_0344:\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_0_034c\n"
    "bl free\n"
    ".Lmenu_10_0_034c:\n"
    "ldr r0, [sp, #0x68]\n"
    "add r0, sb\n"
    "ldr r1, [sp, #0x68]\n"
    "str r1, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_10_0_0358:\n"
    "add sp, #0x6c\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    "\n"
);

extern "C" u32 func_080CF050(GameSceneMenuSpriteData const * self)
{
    return self->unk_7C;
}

extern "C" u32 func_080CF054(GameSceneMenuSpriteData const * self)
{
    return self->unk_80;
}

asm_unified(
    "    .align 2, 0\n"
    "thumb_func_start FormatMenuToolDescription\n"
    "FormatMenuToolDescription:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x1c\n"
    "mov sb, r0\n"
    "adds r7, r1, #0\n"
    "adds r4, r2, #0\n"
    "lsls r3, r3, #0x18\n"
    "lsrs r5, r3, #0x18\n"
    "adds r0, r4, #0\n"
    "bl GetId__C4Tool\n"
    "adds r1, r0, #0\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    "mov r0, sl\n"
    "strb r0, [r7]\n"
    "cmp r1, #0x50\n"
    "beq .Lmenu_10_3_002c\n"
#if defined(REGION_JP)
    "b .Lmenu_10_3_0238\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_3_025c\n"
#endif
    ".Lmenu_10_3_002c:\n"
    "cmp r5, #0\n"
    "bne .Lmenu_10_3_0032\n"
#if defined(REGION_JP)
    "b .Lmenu_10_3_0688\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_3_0604\n"
#endif
    ".Lmenu_10_3_0032:\n"
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
#if defined(REGION_JP)
    "ldr r4, .Lmenu_10_3_021c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r4, .Lmenu_10_3_0240\n"
#endif
    "adds r0, r0, r4\n"
    "bl func_0800E4F0\n"
    "adds r5, r0, #0\n"
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
    "adds r0, r0, r4\n"
    "bl func_0800E4FC\n"
    "adds r6, r0, #0\n"
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
    "adds r0, r0, r4\n"
    "bl func_0800E51C\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "mov r1, sp\n"
    "movs r2, #3\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "add r1, sp, #8\n"
    "adds r0, r6, #0\n"
    "movs r2, #3\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "add r1, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "movs r2, #3\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
    "ldr r0, .Lmenu_10_3_0220\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
    "ldr r0, .Lmenu_10_3_0244\n"
#endif
    "mov r8, r0\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_00a8\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_0098\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_0098:\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r6, r4\n"
    "mov r1, sl\n"
    "strb r1, [r0]\n"
    ".Lmenu_10_3_00a8:\n"
    "mov sb, r7\n"
#if defined(REGION_JP)
    "ldr r0, .Lmenu_10_3_0224\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, .Lmenu_10_3_0248\n"
#endif
    "mov r8, r0\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_00dc\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_00cc\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_00cc:\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_00dc:\n"
    "mov r6, sb\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r1, r6, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_0110\n"
    "mov r0, sp\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_00fe\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_00fe:\n"
    "mov r0, r8\n"
    "mov r1, sp\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_0110:\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_0228\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_024c\n"
#endif
    "mov sb, r1\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r1, r6, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_0146\n"
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_0134\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_0134:\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_0146:\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r1, r6, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_0178\n"
    "add r0, sp, #0x10\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_0166\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_0166:\n"
    "mov r0, r8\n"
    "add r1, sp, #0x10\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_0178:\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_022c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_0250\n"
#endif
    "mov sb, r1\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r1, r6, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_01ae\n"
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_019c\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_019c:\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_01ae:\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_0230\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_0254\n"
#endif
    "mov sb, r1\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r1, r6, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_01e4\n"
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_01d2\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_01d2:\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_01e4:\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r1, r6, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_0216\n"
    "add r0, sp, #8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_0204\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_0204:\n"
    "mov r0, r8\n"
    "add r1, sp, #8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_0216:\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_0234\n"
    "b .Lmenu_10_3_0646\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_0258\n"
    "mov r8, r1\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r6, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "bne .Lmenu_10_3_022c\n"
    "b .Lmenu_10_3_05f8\n"
    ".Lmenu_10_3_022c:\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_023a\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_023a:\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "b .Lmenu_10_3_05ec\n"
#endif
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_021c: .word 0x1bd8\n"
    ".Lmenu_10_3_0220: .word gText_ToolStatus_GemOfTruth\n"
    ".Lmenu_10_3_0224: .word gText_ToolStatus_EnergyLabel\n"
    ".Lmenu_10_3_0228: .word gText_ToolStatus_ValueSeparator\n"
    ".Lmenu_10_3_022c: .word gText_ToolStatus_EnergyFatigueLineBreak\n"
    ".Lmenu_10_3_0230: .word gText_ToolStatus_FatigueLabel\n"
    ".Lmenu_10_3_0234: .word gText_ToolStatus_FatigueMaximum\n"
    ".Lmenu_10_3_0238:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0240: .word 0x1bd8\n"
    ".Lmenu_10_3_0244: .word gText_ToolStatus_GemOfTruth\n"
    ".Lmenu_10_3_0248: .word gText_ToolStatus_EnergyLabel\n"
    ".Lmenu_10_3_024c: .word gText_ToolStatus_ValueSeparator\n"
    ".Lmenu_10_3_0250: .word gText_ToolStatus_EnergyFatigueLineBreak\n"
    ".Lmenu_10_3_0254: .word gText_ToolStatus_FatigueLabel\n"
    ".Lmenu_10_3_0258: .word gText_ToolStatus_FatigueMaximum\n"
    ".Lmenu_10_3_025c:\n"
#endif
    "cmp r1, #0x4c\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_02ec\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_02e8\n"
#endif
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_02e0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_02dc\n"
#endif
    "adds r0, r0, r1\n"
    "bl GetStepCount__C6Farmer\n"
    "mov r1, sp\n"
    "movs r2, #0xa\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
    "ldr r0, .Lmenu_10_3_02e4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
    "ldr r0, .Lmenu_10_3_02e0\n"
#endif
    "mov r8, r0\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0282\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_02a6\n"
#endif
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_0272\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_0296\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0272:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0296:\n"
#endif
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r6, r4\n"
    "mov r1, sl\n"
    "strb r1, [r0]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0282:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_02a6:\n"
#endif
    "mov r8, r7\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_02b2\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_02d6\n"
#endif
    "mov r0, sp\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_02a2\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_02c6\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_02a2:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_02c6:\n"
#endif
    "adds r0, r6, #0\n"
    "mov r1, sp\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_02b2:\n"
    "ldr r0, .Lmenu_10_3_02e8\n"
    "mov sb, r0\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "mov r1, r8\n"
    "adds r6, r1, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "bne .Lmenu_10_3_02ca\n"
    "b .Lmenu_10_3_0676\n"
    ".Lmenu_10_3_02ca:\n"
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_02d8\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_02d8:\n"
    "adds r0, r6, #0\n"
    "mov r1, sb\n"
    "b .Lmenu_10_3_066a\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_02d6:\n"
    "ldr r0, .Lmenu_10_3_02e4\n"
    "b .Lmenu_10_3_05c6\n"
#endif
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_02e0: .word 0x1bd8\n"
    ".Lmenu_10_3_02e4: .word gText_ToolStatus_PedometerLabel\n"
    ".Lmenu_10_3_02e8: .word gText_ToolStatus_PedometerStepsSuffix\n"
    ".Lmenu_10_3_02ec:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_02dc: .word 0x1bd8\n"
    ".Lmenu_10_3_02e0: .word gText_ToolStatus_PedometerLabel\n"
    ".Lmenu_10_3_02e4: .word gText_ToolStatus_PedometerStepsSuffix\n"
    ".Lmenu_10_3_02e8:\n"
#endif
    "cmp r1, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0300\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_02fc\n"
#endif
    "cmp r1, #8\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0300\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_02fc\n"
#endif
    "cmp r1, #0x10\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0300\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_02fc\n"
#endif
    "cmp r1, #0x18\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0300\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_02fc\n"
#endif
    "cmp r1, #0x28\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_03ec\n"
    ".Lmenu_10_3_0300:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_03e4\n"
    ".Lmenu_10_3_02fc:\n"
#endif
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_03e0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_03dc\n"
#endif
    "adds r0, r0, r1\n"
    "ldrb r1, [r4]\n"
    "bl GetUpgradedTool__C6FarmerG4Tool\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #0x18\n"
    "strb r1, [r0]\n"
    "bl GetDesc__C4Tool\n"
    "adds r6, r0, #0\n"
#if defined(REGION_JP)
    "ldr r0, .Lmenu_10_3_03e4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, .Lmenu_10_3_03e0\n"
#endif
    "mov sb, r0\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r7, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0350\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_034c\n"
#endif
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_033e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_033a\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_033e:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_033a:\n"
#endif
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0350:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_034c:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0xd\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_037a\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0376\n"
#endif
    "movs r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0358:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0354:\n"
#endif
    "ldrb r4, [r6]\n"
    "adds r6, #1\n"
    "cmp r4, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0374\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0370\n"
#endif
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r0, #1\n"
    "cmp r1, #0x63\n"
#if defined(REGION_JP)
    "bhi .Lmenu_10_3_0374\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bhi .Lmenu_10_3_0370\n"
#endif
    "adds r0, r7, r0\n"
    "strb r4, [r0]\n"
    "adds r0, r7, r1\n"
    "strb r5, [r0]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0374:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0370:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0xd\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_0358\n"
    ".Lmenu_10_3_037a:\n"
    "ldr r1, .Lmenu_10_3_03e8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_0354\n"
    ".Lmenu_10_3_0376:\n"
    "ldr r1, .Lmenu_10_3_03e0\n"
#endif
    "mov sb, r1\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r7, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_03b0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_03ac\n"
#endif
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_039e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_039a\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_039e:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_039a:\n"
#endif
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_03b0:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_03ac:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_03b8\n"
    "b .Lmenu_10_3_0676\n"
    ".Lmenu_10_3_03b8:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_03b4\n"
    "b .Lmenu_10_3_05f8\n"
    ".Lmenu_10_3_03b4:\n"
#endif
    "movs r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_03ba:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_03b6:\n"
#endif
    "ldrb r4, [r6]\n"
    "adds r6, #1\n"
    "cmp r4, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_03d6\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_03d2\n"
#endif
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r0, #1\n"
    "cmp r1, #0x63\n"
#if defined(REGION_JP)
    "bhi .Lmenu_10_3_03d6\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bhi .Lmenu_10_3_03d2\n"
#endif
    "adds r0, r7, r0\n"
    "strb r4, [r0]\n"
    "adds r0, r7, r1\n"
    "strb r5, [r0]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_03d6:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_03d2:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_03ba\n"
    "b .Lmenu_10_3_0676\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_03b6\n"
    "b .Lmenu_10_3_05f8\n"
#endif
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_03e0: .word 0x1bd8\n"
    ".Lmenu_10_3_03e4: .word gText_ToolStatus_DescriptionQuoteOpen\n"
    ".Lmenu_10_3_03e8: .word gText_ToolStatus_DescriptionQuoteClose\n"
    ".Lmenu_10_3_03ec:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_03dc: .word 0x1bd8\n"
    ".Lmenu_10_3_03e0: .word gText_ToolStatus_DescriptionQuotePrefix\n"
    ".Lmenu_10_3_03e4:\n"
#endif
    "cmp r1, #0x20\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_03f2\n"
    "b .Lmenu_10_3_0580\n"
    ".Lmenu_10_3_03f2:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_03ea\n"
    "b .Lmenu_10_3_0538\n"
    ".Lmenu_10_3_03ea:\n"
#endif
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_056c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_052c\n"
#endif
    "adds r0, r0, r1\n"
    "ldrb r1, [r4]\n"
    "bl GetUpgradedTool__C6FarmerG4Tool\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x19\n"
    "strb r1, [r0]\n"
    "bl GetDesc__C4Tool\n"
    "adds r6, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r7, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0440\n"
    "ldr r0, .Lmenu_10_3_0570\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0438\n"
    "ldr r0, .Lmenu_10_3_0530\n"
#endif
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_042e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_0426\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_042e:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0426:\n"
#endif
    "mov r0, r8\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_0570\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_0530\n"
#endif
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r1, r8\n"
    "adds r0, r1, r4\n"
    "mov r1, sl\n"
    "strb r1, [r0]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0440:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0438:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0xd\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_046a\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0462\n"
#endif
    "movs r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0448:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0440:\n"
#endif
    "ldrb r4, [r6]\n"
    "adds r6, #1\n"
    "cmp r4, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0464\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_045c\n"
#endif
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r0, #1\n"
    "cmp r1, #0x63\n"
#if defined(REGION_JP)
    "bhi .Lmenu_10_3_0464\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bhi .Lmenu_10_3_045c\n"
#endif
    "adds r0, r7, r0\n"
    "strb r4, [r0]\n"
    "adds r0, r7, r1\n"
    "strb r5, [r0]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0464:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_045c:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0xd\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_0448\n"
    ".Lmenu_10_3_046a:\n"
    "ldr r0, .Lmenu_10_3_0574\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_0440\n"
    ".Lmenu_10_3_0462:\n"
    "ldr r0, .Lmenu_10_3_0530\n"
#endif
    "mov sl, r0\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r7, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_04a0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0498\n"
#endif
    "mov r0, sl\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_048e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_0486\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_048e:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0486:\n"
#endif
    "mov r0, r8\n"
    "mov r1, sl\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_04a0:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0498:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_04ca\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_04c2\n"
#endif
    "movs r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_04a8:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_04a0:\n"
#endif
    "ldrb r4, [r6]\n"
    "adds r6, #1\n"
    "cmp r4, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_04c4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_04bc\n"
#endif
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r1, r0, #1\n"
    "cmp r1, #0x63\n"
#if defined(REGION_JP)
    "bhi .Lmenu_10_3_04c4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bhi .Lmenu_10_3_04bc\n"
#endif
    "adds r0, r7, r0\n"
    "strb r4, [r0]\n"
    "adds r0, r7, r1\n"
    "strb r5, [r0]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_04c4:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_04bc:\n"
#endif
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_04a8\n"
    ".Lmenu_10_3_04ca:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_04a0\n"
    ".Lmenu_10_3_04c2:\n"
#endif
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_056c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_052c\n"
#endif
    "adds r0, r0, r1\n"
    "bl func_0800E94C\n"
    "mov r1, sp\n"
    "movs r2, #3\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
    "ldr r0, .Lmenu_10_3_0578\n"
    "mov r8, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0510\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_0500\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_0500:\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_0510:\n"
    "mov r8, r7\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_0540\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0504\n"
#endif
    "mov r0, sp\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_0530\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_04f4\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0530:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_04f4:\n"
#endif
    "adds r0, r6, #0\n"
    "mov r1, sp\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0540:\n"
    "ldr r1, .Lmenu_10_3_057c\n"
    "mov sb, r1\n"
    "mov r0, r8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0504:\n"
    "ldr r0, .Lmenu_10_3_0534\n"
    "mov r8, r0\n"
    "adds r0, r7, #0\n"
#endif
    "bl strlen\n"
#if defined(REGION_JP)
    "mov r1, r8\n"
    "adds r6, r1, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r6, r7, r0\n"
#endif
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_0558\n"
    "b .Lmenu_10_3_0676\n"
    ".Lmenu_10_3_0558:\n"
    "mov r0, sb\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_05f8\n"
    "mov r0, r8\n"
#endif
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_0566\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_0526\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0566:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0526:\n"
#endif
    "adds r0, r6, #0\n"
#if defined(REGION_JP)
    "mov r1, sb\n"
    "b .Lmenu_10_3_066a\n"
    ".Lmenu_10_3_056c: .word 0x1bd8\n"
    ".Lmenu_10_3_0570: .word gText_ToolStatus_DescriptionQuoteOpen\n"
    ".Lmenu_10_3_0574: .word gText_ToolStatus_DescriptionQuoteClose\n"
    ".Lmenu_10_3_0578: .word gText_ToolStatus_RemainingSquaresPrefix\n"
    ".Lmenu_10_3_057c: .word gText_ToolStatus_RemainingSquaresSuffix\n"
    ".Lmenu_10_3_0580:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "mov r1, r8\n"
    "b .Lmenu_10_3_05ec\n"
    ".align 2, 0\n"
    ".Lmenu_10_3_052c: .word 0x1bd8\n"
    ".Lmenu_10_3_0530: .word gText_ToolStatus_DescriptionQuotePrefix\n"
    ".Lmenu_10_3_0534: .word gText_ToolStatus_RemainingSquaresSuffix\n"
    ".Lmenu_10_3_0538:\n"
#endif
    "adds r0, r1, #0\n"
    "subs r0, #0x21\n"
    "cmp r0, #3\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_0590\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_0548\n"
#endif
    "cmp r1, #0x26\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0590\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0548\n"
#endif
    "cmp r1, #0x27\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_3_0688\n"
    ".Lmenu_10_3_0590:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_3_0604\n"
    ".Lmenu_10_3_0548:\n"
#endif
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_3_067c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_3_05fc\n"
#endif
    "adds r0, r0, r1\n"
    "bl func_0800E94C\n"
    "mov r1, sp\n"
    "movs r2, #3\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "adds r0, r4, #0\n"
    "bl GetDesc__C4Tool\n"
    "mov r8, r0\n"
    "mov r4, r8\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_05dc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_0594\n"
#endif
    "adds r0, r4, #0\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_05cc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_0584\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_05cc:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0584:\n"
#endif
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_05dc:\n"
    "mov sb, r7\n"
    "ldr r0, .Lmenu_10_3_0680\n"
    "mov r8, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_0594:\n"
    "mov r8, r7\n"
#endif
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "adds r6, r7, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0610\n"
    "mov r0, r8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_05c4\n"
    "mov r0, sp\n"
#endif
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_0600\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_05b4\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0600:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_05b4:\n"
#endif
    "adds r0, r6, #0\n"
#if defined(REGION_JP)
    "mov r1, r8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "mov r1, sp\n"
#endif
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0610:\n"
    "mov r6, sb\n"
    "adds r0, r6, #0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_05c4:\n"
    "ldr r0, .Lmenu_10_3_0600\n"
    ".Lmenu_10_3_05c6:\n"
    "mov sb, r0\n"
    "mov r0, r8\n"
#endif
    "bl strlen\n"
#if defined(REGION_JP)
    "adds r1, r6, r0\n"
    "mov r8, r1\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "mov r1, r8\n"
    "adds r6, r1, r0\n"
#endif
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_3_0644\n"
    "mov r0, sp\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_3_05f8\n"
    "mov r0, sb\n"
#endif
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_3_0632\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_3_05e8\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0632:\n"
    "mov r0, r8\n"
    "mov r1, sp\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_3_0644:\n"
    "ldr r1, .Lmenu_10_3_0684\n"
    ".Lmenu_10_3_0646:\n"
    "mov r8, r1\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_05e8:\n"
#endif
    "adds r0, r6, #0\n"
#if defined(REGION_JP)
    "bl strlen\n"
    "adds r6, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_3_0676\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_3_0666\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_3_0666:\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    ".Lmenu_10_3_066a:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "mov r1, sb\n"
    ".Lmenu_10_3_05ec:\n"
#endif
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0676:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_05f8:\n"
#endif
    "mov sl, r7\n"
#if defined(REGION_JP)
    "b .Lmenu_10_3_0690\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_3_060c\n"
#endif
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_067c: .word 0x1bd8\n"
    ".Lmenu_10_3_0680: .word gText_ToolStatus_RemainingSquaresPrefix\n"
    ".Lmenu_10_3_0684: .word gText_ToolStatus_RemainingSquaresSuffix\n"
    ".Lmenu_10_3_0688:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_05fc: .word 0x1bd8\n"
    ".Lmenu_10_3_0600: .word gText_ToolStatus_RemainingSquaresSuffix\n"
    ".Lmenu_10_3_0604:\n"
#endif
    "adds r0, r4, #0\n"
    "bl GetDesc__C4Tool\n"
    "mov sl, r0\n"
#if defined(REGION_JP)
    ".Lmenu_10_3_0690:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_3_060c:\n"
#endif
    "mov r0, sl\n"
    "add sp, #0x1c\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
    "\n"
    "thumb_func_start FormatMenuHeldItemDescription\n"
    "FormatMenuHeldItemDescription:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x14\n"
    "adds r7, r0, #0\n"
    "adds r6, r1, #0\n"
    "adds r5, r2, #0\n"
    "movs r4, #0\n"
    "strb r4, [r6]\n"
    "adds r0, r5, #0\n"
    "bl GetKind__C8HeldItem\n"
    "cmp r0, #5\n"
    "bls .Lmenu_10_4_0022\n"
#if defined(REGION_JP)
    "b .Lmenu_10_4_038e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_0398\n"
#endif
    ".Lmenu_10_4_0022:\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lmenu_10_4_002c\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lmenu_10_4_002c: .word .Lmenu_10_4_0030\n"
    ".Lmenu_10_4_0030:\n"
    ".word .Lmenu_10_4_0048\n"
    ".word .Lmenu_10_4_0076\n"
    ".word .Lmenu_10_4_0106\n"
#if defined(REGION_JP)
    ".word .Lmenu_10_4_017c\n"
    ".word .Lmenu_10_4_02c0\n"
    ".word .Lmenu_10_4_038e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".word .Lmenu_10_4_016c\n"
    ".word .Lmenu_10_4_0294\n"
    ".word .Lmenu_10_4_0398\n"
#endif
    ".Lmenu_10_4_0048:\n"
    "adds r0, r5, #0\n"
    "bl func_0800F388\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_4_0064\n"
    "mov r0, sp\n"
    "adds r1, r5, #0\n"
    "bl func_0800F20C\n"
    "mov r0, sp\n"
    "bl GetName__C4Food\n"
    "b .Lmenu_10_4_0092\n"
    ".Lmenu_10_4_0064:\n"
    "mov r0, sp\n"
    "adds r1, r5, #0\n"
    "bl func_0800F20C\n"
    "mov r0, sp\n"
    "bl GetDesc__C4Food\n"
    "adds r4, r0, #0\n"
#if defined(REGION_JP)
    "b .Lmenu_10_4_038e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_0398\n"
#endif
    ".Lmenu_10_4_0076:\n"
    "adds r0, r5, #0\n"
    "bl func_0800F388\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_4_00f0\n"
    "adds r0, r5, #0\n"
    "bl GetArticle__C8HeldItem\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #0x10\n"
    "strb r1, [r0]\n"
    "bl GetName__C7Article\n"
    ".Lmenu_10_4_0092:\n"
    "adds r5, r0, #0\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, #0x63\n"
    "bls .Lmenu_10_4_00a0\n"
    "movs r4, #0x63\n"
    ".Lmenu_10_4_00a0:\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r6, r4\n"
    "movs r1, #0\n"
    "mov sb, r1\n"
    "strb r1, [r0]\n"
    "ldr r0, .Lmenu_10_4_00ec\n"
    "ldr r0, [r0]\n"
    "mov r8, r0\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "bne .Lmenu_10_4_00ca\n"
#if defined(REGION_JP)
    "b .Lmenu_10_4_038c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_0396\n"
#endif
    ".Lmenu_10_4_00ca:\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_4_00d8\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_4_00d8:\n"
    "adds r0, r7, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r7, r4\n"
    "mov r1, sb\n"
    ".Lmenu_10_4_00e6:\n"
    "strb r1, [r0]\n"
#if defined(REGION_JP)
    "b .Lmenu_10_4_038c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_0396\n"
#endif
    ".align 2, 0\n"
    ".Lmenu_10_4_00ec: .word gItemStatusWrappedAsPresentTextRef\n"
    ".Lmenu_10_4_00f0:\n"
    "adds r0, r5, #0\n"
    "bl GetArticle__C8HeldItem\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x11\n"
    "strb r1, [r0]\n"
    "bl GetDesc__C7Article\n"
    "adds r4, r0, #0\n"
#if defined(REGION_JP)
    "b .Lmenu_10_4_038e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_0398\n"
#endif
    ".Lmenu_10_4_0106:\n"
    "ldr r0, [r7, #8]\n"
    "ldr r1, .Lmenu_10_4_0118\n"
    "adds r0, r0, r1\n"
    "bl GetGrowthStage__C3Dog\n"
    "cmp r0, #1\n"
    "bne .Lmenu_10_4_0120\n"
    "ldr r5, .Lmenu_10_4_011c\n"
    "b .Lmenu_10_4_0122\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lmenu_10_4_0118: .word 0x1c70\n"
    ".Lmenu_10_4_011c: .word gText_AnimalStatus_Dog\n"
    ".Lmenu_10_4_0120:\n"
#if defined(REGION_JP)
    "ldr r5, .Lmenu_10_4_0174\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r5, .Lmenu_10_4_0164\n"
#endif
    ".Lmenu_10_4_0122:\n"
    "adds r0, r5, #0\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, #0x63\n"
    "bls .Lmenu_10_4_0130\n"
    "movs r4, #0x63\n"
    ".Lmenu_10_4_0130:\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    "ldr r0, [r7, #8]\n"
#if defined(REGION_JP)
    "ldr r1, .Lmenu_10_4_0178\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lmenu_10_4_0168\n"
#endif
    "adds r0, r0, r1\n"
    "bl GetName__C6Animal\n"
    "mov r8, r0\n"
    "mov r4, r8\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "bne .Lmenu_10_4_0160\n"
#if defined(REGION_JP)
    "b .Lmenu_10_4_038c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_0396\n"
#endif
    ".Lmenu_10_4_0160:\n"
    "adds r0, r4, #0\n"
#if defined(REGION_JP)
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_4_016e\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_4_016e:\n"
    "adds r0, r7, #0\n"
    "mov r1, r8\n"
    "b .Lmenu_10_4_0380\n"
    ".Lmenu_10_4_0174: .word gText_AnimalStatus_Puppy\n"
    ".Lmenu_10_4_0178: .word 0x1c70\n"
    ".Lmenu_10_4_017c:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_037a\n"
    ".align 2, 0\n"
    ".Lmenu_10_4_0164: .word gText_AnimalStatus_Puppy\n"
    ".Lmenu_10_4_0168: .word 0x1c70\n"
    ".Lmenu_10_4_016c:\n"
#endif
    "ldr r4, [r7, #8]\n"
    "movs r0, #0x82\n"
    "lsls r0, r0, #3\n"
    "adds r4, r4, r0\n"
    "adds r0, r5, #0\n"
    "bl GetHeldChickenSlot\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetChicken__4CoopUi\n"
    "mov sb, r0\n"
    "bl GetGrowthStage__C7Chicken\n"
    "cmp r0, #1\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_4_01a4\n"
    "ldr r5, .Lmenu_10_4_01a0\n"
    "b .Lmenu_10_4_01a6\n"
    ".Lmenu_10_4_01a0: .word gText_AnimalStatus_Chicken\n"
    ".Lmenu_10_4_01a4:\n"
    "ldr r5, .Lmenu_10_4_0238\n"
    ".Lmenu_10_4_01a6:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_4_0194\n"
    "ldr r5, .Lmenu_10_4_0190\n"
    "b .Lmenu_10_4_0196\n"
    ".align 2, 0\n"
    ".Lmenu_10_4_0190: .word gText_AnimalStatus_Chicken\n"
    ".Lmenu_10_4_0194:\n"
    "ldr r5, .Lmenu_10_4_020c\n"
    ".Lmenu_10_4_0196:\n"
#endif
    "adds r0, r5, #0\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, #0x63\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_01b4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_01a4\n"
#endif
    "movs r4, #0x63\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_01b4:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_01a4:\n"
#endif
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    "mov r0, sb\n"
    "bl GetName__C6Animal\n"
    "mov r8, r0\n"
    "mov r4, r8\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_4_01fc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_4_01ec\n"
#endif
    "adds r0, r4, #0\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_01ec\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_01dc\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_01ec:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_01dc:\n"
#endif
    "adds r0, r7, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r7, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_01fc:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_01ec:\n"
#endif
    "mov r0, sb\n"
    "bl IsSick__C9Livestock\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "mov sl, r0\n"
    "cmp r0, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_4_0240\n"
    "ldr r1, .Lmenu_10_4_023c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_4_0214\n"
    "ldr r1, .Lmenu_10_4_0210\n"
#endif
    "mov r8, r1\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
#if defined(REGION_JP)
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "bne .Lmenu_10_4_0222\n"
    "b .Lmenu_10_4_038c\n"
    ".Lmenu_10_4_0222:\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_4_0230\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_4_0230:\n"
    "adds r0, r7, #0\n"
    "mov r1, r8\n"
    "b .Lmenu_10_4_0380\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lmenu_10_4_0370\n"
#endif
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_0238: .word gText_AnimalStatus_Chick\n"
    ".Lmenu_10_4_023c: .word gText_AnimalStatus_Sick\n"
    ".Lmenu_10_4_0240:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_020c: .word gText_AnimalStatus_Chick\n"
    ".Lmenu_10_4_0210: .word gText_AnimalStatus_Sick\n"
    ".Lmenu_10_4_0214:\n"
#endif
    "mov r0, sb\n"
    "bl IsUnhappy__C9Livestock\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "mov r8, r0\n"
    "cmp r0, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_4_0288\n"
    "ldr r0, .Lmenu_10_4_0284\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_4_025c\n"
    "ldr r0, .Lmenu_10_4_0258\n"
#endif
    "mov r8, r0\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "bne .Lmenu_10_4_0266\n"
    "b .Lmenu_10_4_038c\n"
    ".Lmenu_10_4_0266:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_4_023a\n"
    "b .Lmenu_10_4_0396\n"
    ".Lmenu_10_4_023a:\n"
#endif
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_0274\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_0248\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_0274:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0248:\n"
#endif
    "adds r0, r7, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r7, r4\n"
    "mov r1, sl\n"
    "b .Lmenu_10_4_00e6\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_0284: .word gText_AnimalStatus_Unhappy\n"
    ".Lmenu_10_4_0288:\n"
    "ldr r0, .Lmenu_10_4_02bc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lmenu_10_4_0258: .word gText_AnimalStatus_Unhappy\n"
    ".Lmenu_10_4_025c:\n"
    "ldr r0, .Lmenu_10_4_0290\n"
#endif
    "mov sb, r0\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_4_038c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lmenu_10_4_0272\n"
    "b .Lmenu_10_4_0396\n"
    ".Lmenu_10_4_0272:\n"
#endif
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_02aa\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_0280\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_02aa:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0280:\n"
#endif
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r7, r4\n"
    "mov r1, r8\n"
    "b .Lmenu_10_4_00e6\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_02bc: .word gText_AnimalStatus_Healthy\n"
    ".Lmenu_10_4_02c0:\n"
    "ldr r5, .Lmenu_10_4_03a0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0290: .word gText_AnimalStatus_Healthy\n"
    ".Lmenu_10_4_0294:\n"
    "ldr r5, .Lmenu_10_4_03ac\n"
#endif
    "adds r0, r5, #0\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, #0x63\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_02d0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_02a4\n"
#endif
    "movs r4, #0x63\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_02d0:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_02a4:\n"
#endif
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r6, r4\n"
    "movs r1, #0\n"
    "mov sb, r1\n"
    "strb r1, [r0]\n"
    "ldr r0, [r7, #8]\n"
    "movs r1, #0xe5\n"
    "lsls r1, r1, #5\n"
    "adds r0, r0, r1\n"
    "bl GetSize__C9MoreItems\n"
    "add r1, sp, #4\n"
    "movs r2, #0\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
    "ldr r0, .Lmenu_10_4_03a4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
    "ldr r0, .Lmenu_10_4_03b0\n"
#endif
    "mov r8, r0\n"
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_4_0328\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_4_02fc\n"
#endif
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_0318\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_02ec\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_0318:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_02ec:\n"
#endif
    "adds r0, r7, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r7, r4\n"
    "mov r1, sb\n"
    "strb r1, [r0]\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_0328:\n"
    "mov r8, r6\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_02fc:\n"
    "mov sb, r6\n"
    "ldr r0, .Lmenu_10_4_03b4\n"
    "mov r8, r0\n"
#endif
    "adds r0, r6, #0\n"
    "bl strlen\n"
    "adds r7, r6, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_4_0358\n"
    "add r0, sp, #4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_4_0330\n"
    "mov r0, r8\n"
#endif
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_0348\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_0320\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_0348:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0320:\n"
#endif
    "adds r0, r7, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "mov r1, r8\n"
#endif
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r7, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_0358:\n"
    "ldr r0, .Lmenu_10_4_03a8\n"
    "mov sb, r0\n"
    "mov r0, r8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0330:\n"
    "mov r7, sb\n"
    "adds r0, r7, #0\n"
#endif
    "bl strlen\n"
#if defined(REGION_JP)
    "mov r1, r8\n"
    "adds r7, r1, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r1, r7, r0\n"
    "mov r8, r1\n"
#endif
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
#if defined(REGION_JP)
    "beq .Lmenu_10_4_038c\n"
    "mov r0, sb\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "beq .Lmenu_10_4_0364\n"
    "add r0, sp, #4\n"
#endif
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
#if defined(REGION_JP)
    "bls .Lmenu_10_4_037c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bls .Lmenu_10_4_0352\n"
#endif
    "adds r4, r5, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_037c:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0352:\n"
    "mov r0, r8\n"
    "add r1, sp, #4\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lmenu_10_4_0364:\n"
    "ldr r1, .Lmenu_10_4_03b8\n"
    "mov r8, r1\n"
#endif
    "adds r0, r7, #0\n"
#if defined(REGION_JP)
    "mov r1, sb\n"
    ".Lmenu_10_4_0380:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl strlen\n"
    "adds r7, r7, r0\n"
    ".Lmenu_10_4_0370:\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lmenu_10_4_0396\n"
    "mov r0, r8\n"
    ".Lmenu_10_4_037a:\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lmenu_10_4_0386\n"
    "adds r4, r5, #0\n"
    ".Lmenu_10_4_0386:\n"
    "adds r0, r7, #0\n"
    "mov r1, r8\n"
#endif
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r1, r7, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_038c:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0396:\n"
#endif
    "adds r4, r6, #0\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_038e:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_10_4_0398:\n"
#endif
    "adds r0, r4, #0\n"
    "add sp, #0x14\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
#if defined(REGION_JP)
    ".Lmenu_10_4_03a0: .word gText_ItemStatus_BasketName\n"
    ".Lmenu_10_4_03a4: .word gText_ItemStatus_BasketDescription\n"
    ".Lmenu_10_4_03a8: .word gText_ItemStatus_BasketHoldingSuffix\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lmenu_10_4_03ac: .word gText_ItemStatus_BasketName\n"
    ".Lmenu_10_4_03b0: .word gText_ItemStatus_BasketDescription\n"
    ".Lmenu_10_4_03b4: .word gText_ItemStatus_BasketHoldingPrefix\n"
    ".Lmenu_10_4_03b8: .word gText_ItemStatus_BasketHoldingSuffix\n"
#endif
    "\n"
);

char const * FormatMenuRucksackItemDescription(GameSceneMenuCorePrefix *, FixedStr<99> & output, RucksackItem item)
{
    char const * description = nullptr;
    output[0] = '\0';
    switch (item.GetKind()) {
    case RucksackItem::KIND_FOOD:
        if (item.IsWrapped()) {
            output = item.GetFood().GetName();
            output += gItemStatusWrappedAsPresentTextRef;
            description = output;
        } else {
            description = item.GetFood().GetDesc();
        }
        break;
    case RucksackItem::KIND_ARTICLE:
        if (item.IsWrapped()) {
            output = item.GetArticle().GetName();
            output += gItemStatusWrappedAsPresentTextRef;
            description = output;
        } else {
            description = item.GetArticle().GetDesc();
        }
        break;
    }
    return description;
}


// Selection targets in up, down, left, right order.
MenuGridNavigation const gMenuGridNavigation[18] = {
    { 5, 1, 9, 9 },
    { 0, 5, 13, 2 },
    { 0, 6, 1, 3 },
    { 0, 7, 2, 4 },
    { 0, 8, 3, 10 },
    { 1, 0, 17, 6 },
    { 2, 0, 5, 7 },
    { 3, 0, 6, 8 },
    { 4, 0, 7, 14 },
    { 14, 10, 0, 0 },
    { 9, 14, 4, 11 },
    { 9, 15, 10, 12 },
    { 9, 16, 11, 13 },
    { 9, 17, 12, 1 },
    { 10, 9, 8, 15 },
    { 11, 9, 14, 16 },
    { 12, 9, 15, 17 },
    { 13, 9, 16, 5 },
};

#include FOMT_TEXT_INCLUDE(game_menu_1.cc)

char const * const gItemStatusWrappedAsPresentTextRef =
    gText_ItemStatus_WrappedAsPresent;

#include FOMT_TEXT_INCLUDE(game_menu_2.cc)

char const * const gItemDiscardConfirmTextRef =
    gText_ItemDiscard_Confirm;

#include FOMT_TEXT_INCLUDE(game_menu_3.cc)

char const * const gItemDiscardCannotDiscardTextRef =
    gText_ItemDiscard_CannotDiscard;

#include FOMT_TEXT_INCLUDE(game_menu_4.cc)

char const * const gItemDiscardCursedTextRef =
    gText_ItemDiscard_Cursed;
