#include "game_menu_command_queue_ops.hh"
#include "font_draw.hh"
#include "font_decimal.hh"
#include "obj_palette_collection.hh"
#include "prelude.h"
#include "game_state.hh"
#include <new>

#include "game_menu.hh"
#include "hardware_dma_queue.hh"

asm_unified(
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

inline void GameSceneMenuCursorData::RefreshBounds()
{
    left_limit = core->left_panel.value->item_count;
    right_limit = core->right_panel.value->item_count + 9;
}

GameSceneMenuCorePrefix::GameSceneMenuCorePrefix(GameStateSaveImage * image)
    : save(image), music(1),
      archive(gMenuSelectionHighlightArchive),
      resource_state(&archive, 0, 0x100), left_panel(), right_panel(),
      ui(0, 29, 0, 0, ObjTileCollection(), ObjPaletteCollection())
{
}

asm_unified(
    ".text\n"
    "thumb_func_start InitializeGameMenuDisplay\n"
    "InitializeGameMenuDisplay:\n"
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
    "bl OpenUiWindow\n"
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
    ui_state_before_update = ui.GetState();
    HardwareCoreState * hardware = static_cast<HardwareCoreState *>(GetHardwareCoreState(hardware_owner));
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(hardware_owner);
    HardwareDisplayState * display = GetHardwareDisplayState(hardware_owner);
    HardwareLinkedList * links = GetHardwareCommandList(hardware_owner);
    HardwareInterruptList * manager = GetHardwareInterruptList(hardware_owner);
    HardwareMusicPlayerSlot * music_player = &music;
    ui_update_state = ui.Update(&hardware->input, sprites, display, links, manager, music_player);
    if (left_panel.value != nullptr)
        left_panel.value->PruneCompletedCommands();
    GameMenuSpritePanel * renderer = right_panel.value;
    if (renderer != nullptr) {
        renderer->DrawItemIcons(GetHardwareSpriteBuffer(hardware_owner));
    }
}

u32 GetMenuPanelItemCount(GameMenuPanel const * panel)
{
    u8 const * storage = reinterpret_cast<u8 const *>(panel + 1);
    return *reinterpret_cast<u32 const *>(storage + offsetof(GameMenuPanelState, item_count));
}

u8 GetMenuPanelHeaderEnabled(GameMenuPanel const * panel)
{
    u8 const * storage = reinterpret_cast<u8 const *>(panel + 1);
    return *reinterpret_cast<u8 const *>(storage + offsetof(GameMenuPanelState, show_header));
}

GameMenuTilemapPanel::~GameMenuTilemapPanel()
{
}

#include "game_menu_panels.hh"
extern "C" void func_080CD994(MenuGridPosition * out)
{
    *out = gMenuGridTilePositions[0];
}

extern "C" void func_080CD9A0(MenuGridPosition * out, u32 unused, u32 index)
{
    *out = (&gMenuGridTilePositions[1])[index];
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
        if (next == 0 && core->left_panel.value->show_header == 0)
            next = old + 4;
        while (next > left_limit)
            next = gMenuGridNavigation[next].up;
    }
    else
    {
        old = selection;
        if (next == 9 && core->right_panel.value->show_header == 0)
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

i32 GameSceneMenuCursorData::MoveDown()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].down;
    if (selection == 0)
    {
        if (previous != 9)
        {
            u32 column = previous - 1;
            next = previous - 4;
            if (column <= 3)
                next = previous;
        }
    }
    else if (selection == 9 && previous != 0)
    {
        u32 column = previous - 10;
        next = previous - 4;
        if (column <= 3)
            next = previous;
    }
    i32 old;
    if (next <= 8)
    {
        old = selection;
        if (next == 0)
        {
            u8 header = core->left_panel.value->show_header;
            if (header == 0)
                next = old - 4;
        }
        while (next > left_limit)
        {
            next = gMenuGridNavigation[next].down;
            if (next == 0) {
                GameMenuPanel const * panel = core->left_panel.value;
                u8 const * storage = reinterpret_cast<u8 const *>(panel + 1);
                u8 header = storage[offsetof(GameMenuPanelState, show_header)];
                next = header ? 0 : old;
            }
        }
    }
    else
    {
        old = selection;
        if (next == 9)
        {
            u8 header = core->right_panel.value->show_header;
            if (header == 0)
                next = old - 4;
        }
        while (next > right_limit)
        {
            next = gMenuGridNavigation[next].down;
            if (next == 9) {
                GameMenuPanel const * panel = core->right_panel.value;
                u8 const * storage = reinterpret_cast<u8 const *>(panel + 1);
                u8 header = storage[offsetof(GameMenuPanelState, show_header)];
                next = header ? 9 : old;
            }
        }
    }
    if (next != old)
    {
        previous = old;
        selection = next;
    }
    return next;
}

i32 GameSceneMenuCursorData::MoveLeft()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].left;
    if (next <= 8)
    {
        if (next == 0)
        {
            u8 header = core->left_panel.value->show_header;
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
            u8 header = core->right_panel.value->show_header;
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
    "thumb_func_start MoveRight__23GameSceneMenuCursorData\n"
    "MoveRight__23GameSceneMenuCursorData:\n"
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


void InitializeItemSelectionMenuDisplay(GameSceneMenuCorePrefix * self)
{
    InitializeGameMenuDisplay(self);

    UiStateOwner & ui = self->ui;

    ClearUiStateLowFlags(ui, 1);
    ClearUiStateLowFlags(ui, 2);
    ClearUiStateLowFlags(ui, 4);
    ClearUiStateLowFlags(ui, 8);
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

extern "C" u8 const gUiNavigationArrowArchive[];

GameSceneMenuTilemapData::GameSceneMenuTilemapData(GameSceneMenuCorePrefix * owner)
    : core(owner),
      upper_arrow_tiles(2), lower_arrow_tiles(2), arrow_palette(),
      archive(gUiNavigationArrowArchive),
      upper_arrow(&archive, 0, 0x100), lower_arrow(&archive, 1, 0x100), page_index(0), commands()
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
    "thumb_func_start InitializeStorageMenuPageDisplay\n"
    "InitializeStorageMenuPageDisplay:\n"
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
);

extern "C" void UpdateMenuTilemapRendering(GameSceneMenuTilemapData * data)
{
    data->upper_arrow.visible = 1;
    data->lower_arrow.visible = 1;
    IndexedResourceSpriteParameters parameters;
    if (data->upper_arrow.visible) {
        if (data->core->ui_update_state == 3)
            UpdateIndexedResourceHandle(&data->upper_arrow.handle);
        IndexedResourceGroupResult group = data->upper_arrow.handle.GetGroupData();
        parameters = data->upper_arrow.parameters;
        parameters.x = data->upper_arrow.x;
        parameters.y = data->upper_arrow.y;
        parameters.priority = 1;
        parameters.palette_offset = data->arrow_palette.GetIndex();
        parameters.tile_offset = data->upper_arrow_tiles.GetTileIndex();
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(data->core)),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(data->core)), group.tiles.GetData(),
            reinterpret_cast<void *>(OBJ_VRAM0 + data->upper_arrow_tiles.GetTileIndex() * TILE_SIZE_4BPP), group.tiles.GetByteCount());
    }
    if (data->lower_arrow.visible) {
        if (data->core->ui_update_state == 3)
            UpdateIndexedResourceHandle(&data->lower_arrow.handle);
        IndexedResourceGroupResult group = data->lower_arrow.handle.GetGroupData();
        parameters = data->lower_arrow.parameters;
        parameters.x = data->lower_arrow.x;
        parameters.y = data->lower_arrow.y;
        parameters.priority = 1;
        parameters.palette_offset = data->arrow_palette.GetIndex();
        parameters.tile_offset = data->lower_arrow_tiles.GetTileIndex();
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(data->core)),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(data->core)), group.tiles.GetData(),
            reinterpret_cast<void *>(OBJ_VRAM0 + data->lower_arrow_tiles.GetTileIndex() * TILE_SIZE_4BPP), group.tiles.GetByteCount());
    }
}


extern "C" void SetStorageMenuPage(GameSceneMenuTilemapData * data, u32 page_index)
{
    data->page_index = page_index;

    QueueMenuTilemapDecimal(data, page_index + 1, (u16 *)0x0600F0F6, 32, 0, 32);
}

extern "C" u32 AdvanceStorageMenuPage(GameSceneMenuTilemapData * data)
{
    if (data->page_index <= 6)
        data->page_index++;
    else
        data->page_index = 0;

    QueueMenuTilemapDecimal(data, data->page_index + 1, (u16 *)0x0600F0F6, 32, 0, 32);

    return data->page_index;
}

extern "C" u32 RetreatStorageMenuPage(GameSceneMenuTilemapData * data)
{
    if (data->page_index != 0)
        data->page_index--;
    else
        data->page_index = 7;

    QueueMenuTilemapDecimal(data, data->page_index + 1, (u16 *)0x0600F0F6, 32, 0, 32);

    return data->page_index;
}

GameSceneMenuSpriteData::GameSceneMenuSpriteData(GameSceneMenuCorePrefix * owner)
    : core(owner),
      archive(gMenuSelectionHighlightArchive),
      sprite(&archive, 1, 0x100), state(4), resource(),
      highlighted_slot(18), highlighted_page(0), highlight_visible(0)
{
}

void GameSceneMenuSpriteData::Show(i32 selection, u32 page)
{
    highlight_visible = 1;
    sprite.visible = 1;
    // Wait until the current animation wraps.
    for (;;) {
        if (UpdateIndexedResourceHandle(&sprite.handle).flags.wrapped)
            break;
    }
    MenuGridPosition position = core->GetCursorPosition(selection);
    sprite.x = position.x + 8;
    sprite.y = position.y;
    highlighted_slot = selection;
    highlighted_page = page;
}

void GameSceneMenuSpriteData::Hide()
{
    highlight_visible = 0;
    sprite.visible = 0;
    highlighted_slot = 18;
    highlighted_page = 0;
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

extern "C" u32 GetMenuHighlightSlot(GameSceneMenuSpriteData const * self)
{
    return self->highlighted_slot;
}

extern "C" u32 GetMenuHighlightPage(GameSceneMenuSpriteData const * self)
{
    return self->highlighted_page;
}

static inline FixedStr<99> & AppendToolDescription(FixedStr<99> & output,
    char const * const & description)
{
    return output += description;
}

char const * FormatMenuToolDescription(GameSceneMenuCorePrefix * core,
    FixedStr<99> & output, Tool const & tool, u8 held)
{
    i32 id = tool.GetId();
    char const * result = nullptr;
    output[0] = '\0';
    if (id == ITEM_TOOL_GEM_TRUTH) {
        if (held) {
            u32 stamina = GetFarmerStamina(core->save->farmer);
            u32 fatigue = GetFarmerFatigue(core->save->farmer);
            u32 maximum_stamina = GetFarmerMaxStamina(core->save->farmer);
            char stamina_text[8];
            char fatigue_text[8];
            char maximum_stamina_text[8];
#if defined(REGION_JP)
            FormatFullWidthDecimal(stamina, stamina_text, 3);
            FormatFullWidthDecimal(fatigue, fatigue_text, 3);
            FormatFullWidthDecimal(maximum_stamina, maximum_stamina_text, 3);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            FormatSignedDecimal(stamina, stamina_text, 3);
            FormatSignedDecimal(fatigue, fatigue_text, 3);
            FormatSignedDecimal(maximum_stamina, maximum_stamina_text, 3);
#endif
            ((((((((output += gText_ToolStatus_GemOfTruth)
                += gText_ToolStatus_EnergyLabel) += stamina_text)
                += gText_ToolStatus_ValueSeparator) += maximum_stamina_text)
                += gText_ToolStatus_EnergyFatigueLineBreak)
                += gText_ToolStatus_FatigueLabel) += fatigue_text)
                += gText_ToolStatus_FatigueMaximum;
            result = output;
        } else {
            result = tool.GetDesc();
        }
    } else if (id == ITEM_TOOL_PEDOMETER) {
        char number[24];
#if defined(REGION_JP)
        FormatFullWidthDecimal(core->save->farmer.GetStepCount(), number, 10);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        FormatSignedDecimal(core->save->farmer.GetStepCount(), number, 10);
#endif
        ((output += gText_ToolStatus_PedometerLabel) += number)
            += gText_ToolStatus_PedometerStepsSuffix;
        result = output;
    } else if (id == ITEM_TOOL_SICKLE_IRON || id == ITEM_TOOL_HOE_IRON
        || id == ITEM_TOOL_AXE_IRON || id == ITEM_TOOL_HAMMER_IRON
        || id == ITEM_TOOL_FISHING_ROD_IRON) {
        char const * description = core->save->farmer.GetUpgradedTool(tool).GetDesc();
        output += gText_ToolStatus_DescriptionQuoteOpen;
        while (*description != '\r')
            output.AppendByte(*description++);
#if defined(REGION_JP)
        output += gText_ToolStatus_DescriptionQuoteClose;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        output += gText_ToolStatus_DescriptionQuoteOpen;
#endif
        while (*description)
            output.AppendByte(*description++);
        result = output;
    } else if (id == ITEM_TOOL_WATERING_CAN_IRON) {
        char const * description = core->save->farmer.GetUpgradedTool(tool).GetDesc();
        char number[8];
        output += gText_ToolStatus_DescriptionQuoteOpen;
        while (*description != '\r')
            output.AppendByte(*description++);
#if defined(REGION_JP)
        output += gText_ToolStatus_DescriptionQuoteClose;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        output += gText_ToolStatus_DescriptionQuoteOpen;
#endif
        while (*description)
            output.AppendByte(*description++);
#if defined(REGION_JP)
        FormatFullWidthDecimal(func_0800E94C(core->save->farmer), number, 3);
        ((output += gText_ToolStatus_RemainingSquaresPrefix) += number)
            += gText_ToolStatus_RemainingSquaresSuffix;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        FormatSignedDecimal(func_0800E94C(core->save->farmer), number, 3);
        (output += number) += gText_ToolStatus_RemainingSquaresSuffix;
#endif
        result = output;
    } else if ((id >= ITEM_TOOL_WATERING_CAN_COPPER && id <= ITEM_TOOL_WATERING_CAN_MYSTRILE)
        || id == ITEM_TOOL_WATERING_CAN_BLESSED || id == ITEM_TOOL_WATERING_CAN_MYTHIC) {
        char number[8];
#if defined(REGION_JP)
        FormatFullWidthDecimal(func_0800E94C(core->save->farmer), number, 3);
        ((AppendToolDescription(output, tool.GetDesc()) += gText_ToolStatus_RemainingSquaresPrefix) += number)
            += gText_ToolStatus_RemainingSquaresSuffix;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        FormatSignedDecimal(func_0800E94C(core->save->farmer), number, 3);
        (AppendToolDescription(output, tool.GetDesc()) += number) += gText_ToolStatus_RemainingSquaresSuffix;
#endif
        result = output;
    } else {
        result = tool.GetDesc();
    }
    return result;
}

asm_unified(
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
    "bl IsHeldItemWrapped\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_4_0064\n"
    "mov r0, sp\n"
    "adds r1, r5, #0\n"
    "bl GetHeldFood\n"
    "mov r0, sp\n"
    "bl GetName__C4Food\n"
    "b .Lmenu_10_4_0092\n"
    ".Lmenu_10_4_0064:\n"
    "mov r0, sp\n"
    "adds r1, r5, #0\n"
    "bl GetHeldFood\n"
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
    "bl IsHeldItemWrapped\n"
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
    "bl GetSize__C22ShippingBasketContents\n"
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
