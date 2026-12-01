#include "game_menu_item_icon_ops.hh"
#include "game_menu_command_queue_ops.hh"
#include "game_menu_panels.hh"
#include "game_menu_lifetimes.hh"
#include "hardware_dma_queue.hh"
#include "gbaio.h"
#include "font_draw.hh"
#include "font_decimal.hh"

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

static inline MenuGridPosition GetSpriteMenuTilePosition(MenuGridPosition const & source)
{
    MenuGridPosition position = source;
    position.x += 15;
    return position;
}


void InitializeMenuItemIcon(GameMenuItemIcon * icon)
{
    icon->quantity = 0;
    icon->tiles = nullptr;
    icon->palette = nullptr;
}

GameMenuItemIcon * InitializeMenuItemIconFromArchive(GameMenuItemIcon * icon, u8 const * data, u16 index, u32 quantity)
{
    IndexedResourceArchive archive(data);
    GameSceneMenuResourceState sprite(&archive, index, 256);
    IndexedResourceGroupResult group = sprite.handle.GetGroupData();
    icon->tiles = group.tiles.GetData();
    icon->palette = group.palettes.GetData();
    icon->quantity = quantity;
    return icon;
}

GameMenuItemIcon * InitializeMenuItemIconFromData(GameMenuItemIcon * icon, IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    icon->tiles = tiles;
    icon->palette = palette;
    icon->quantity = quantity;
    return icon;
}

void SetMenuItemIconQuantity(GameMenuItemIcon * icon, u32 quantity)
{
    icon->quantity = quantity;
}

u32 GetMenuItemIconQuantity(GameMenuItemIcon const * icon)
{
    return icon->quantity;
}

void LoadMenuItemIconFromArchive(GameMenuItemIcon * icon, u8 const * data, u16 index, u32 quantity)
{
    IndexedResourceArchive archive(data);
    GameSceneMenuResourceState sprite(&archive, index, 256);
    IndexedResourceGroupResult group = sprite.handle.GetGroupData();
    icon->tiles = group.tiles.GetData();
    icon->palette = group.palettes.GetData();
    icon->quantity = quantity;
}

void SetMenuItemIconData(GameMenuItemIcon * icon, IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    icon->tiles = tiles;
    icon->palette = palette;
    icon->quantity = quantity;
}

void ClearMenuItemIcon(GameMenuItemIcon * icon)
{
    icon->quantity = 0;
    icon->tiles = nullptr;
    icon->palette = nullptr;
}

GameMenuPanel::GameMenuPanel(HardwareLinkedList * list)
    : link_list(list), commands()
{
}

GameMenuPanel::~GameMenuPanel()
{
    GameSceneMenuCommandIterator current = commands.Begin();
    GameSceneMenuCommandIterator end = commands.End();
    while (current != end)
    {
        delete *current;
        ++current;
    }
}

extern "C" void QueueMenuPanelTilemapRect(GameMenuPanel * panel, u16 * destination,
    u16 first_tile, u32 width, u32 height, u16 palette, u32 row_stride)
{
    FontTilemapRectCommand * command = new FontTilemapRectCommand(destination,
        first_tile, width, height, palette, row_stride);
    panel->commands.Insert(panel->commands.End(), command);
    panel->link_list->Append(command);
}

extern "C" void QueueMenuPanelDecimal(GameMenuPanel * panel, u32 value,
    u16 * right_tile, u16 base_tile, u16 palette, u32 row_stride)
{
    FontTilemapSingleTileDecimalCommand * command = new FontTilemapSingleTileDecimalCommand(
        value, right_tile, base_tile, palette, row_stride);
    panel->commands.Insert(panel->commands.End(), command);
    panel->link_list->Append(command);
}

void GameMenuPanel::PruneCompletedCommands()
{
    GameSceneMenuCommandIterator current = commands.Begin();
    GameSceneMenuCommandIterator end = commands.End();
    while (current != end)
    {
        HardwareLinkBase * command = *current;
        bool linked = command->previous_slot != nullptr;
        if (!linked)
        {
            delete command;
            current = commands.Erase(current);
        }
        else
            ++current;
    }
}

asm_unified(
    "thumb_func_start __20GameMenuTilemapPanelP16HardwareDmaQueueP18HardwareLinkedListUiPCcb\n"
    "__20GameMenuTilemapPanelP16HardwareDmaQueueP18HardwareLinkedListUiPCcb:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x14\n"
    "adds r5, r0, #0\n"
    "mov sb, r1\n"
    "adds r1, r2, #0\n"
    "mov sl, r3\n"
    "add r0, sp, #0x38\n"
    "ldrb r0, [r0]\n"
    "mov r8, r0\n"
    "adds r0, r5, #0\n"
    "bl __13GameMenuPanelP18HardwareLinkedList\n"
    "movs r0, #0x84\n"
    "lsls r0, r0, #2\n"
    "adds r1, r5, r0\n"
    "ldr r0, .Lmenu_1_18_00c8\n"
    "str r0, [r1]\n"
    "mov r0, sp\n"
    "bl InitializeMenuItemIcon\n"
    "movs r1, #0x85\n"
    "lsls r1, r1, #2\n"
    "adds r1, r5, r1\n"
    "str r1, [sp, #0xc]\n"
    "mov ip, sl\n"
    "mov r4, sp\n"
    "str r4, [sp, #0x10]\n"
    "movs r0, #0\n"
    "str r0, [r1]\n"
    "mov r6, sl\n"
    "cmp r6, #8\n"
    "bhi .Lmenu_1_18_006e\n"
    "mov r3, sl\n"
    "movs r7, #0x86\n"
    "lsls r7, r7, #2\n"
    "adds r2, r5, r7\n"
    "cmp r6, #0\n"
    "beq .Lmenu_1_18_0068\n"
    ".Lmenu_1_18_0054:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_1_18_0060\n"
    "adds r1, r2, #0\n"
    "ldr r0, [sp, #0x10]\n"
    "ldm r0!, {r4, r6, r7}\n"
    "stm r1!, {r4, r6, r7}\n"
    ".Lmenu_1_18_0060:\n"
    "subs r3, #1\n"
    "adds r2, #0xc\n"
    "cmp r3, #0\n"
    "bne .Lmenu_1_18_0054\n"
    ".Lmenu_1_18_0068:\n"
    "mov r0, ip\n"
    "ldr r1, [sp, #0xc]\n"
    "str r0, [r1]\n"
    ".Lmenu_1_18_006e:\n"
    "movs r4, #0x9e\n"
    "lsls r4, r4, #2\n"
    "adds r0, r5, r4\n"
    "mov r6, sb\n"
    "str r6, [r0]\n"
    "movs r7, #0x9f\n"
    "lsls r7, r7, #2\n"
    "adds r0, r5, r7\n"
    "mov r1, r8\n"
    "strb r1, [r0]\n"
    "adds r4, #8\n"
    "adds r0, r5, r4\n"
    "bl InitializeMenuItemIcon\n"
    "adds r7, #0x10\n"
    "adds r6, r5, r7\n"
    "ldr r0, [sp, #0x34]\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, #8\n"
    "bls .Lmenu_1_18_009c\n"
    "movs r4, #8\n"
    ".Lmenu_1_18_009c:\n"
    "adds r0, r6, #0\n"
    "ldr r1, [sp, #0x34]\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r6, r4\n"
    "movs r1, #0\n"
    "strb r1, [r0]\n"
    "movs r1, #0xa6\n"
    "lsls r1, r1, #2\n"
    "adds r0, r5, r1\n"
    "mov r4, sl\n"
    "str r4, [r0]\n"
    "adds r0, r5, #0\n"
    "add sp, #0x14\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
#if defined(REGION_JP)
    ".Lmenu_1_18_00c8: .word __vt_20GameMenuTilemapPanel\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lmenu_1_18_00c8: .word __vt_20GameMenuTilemapPanel\n"
#endif
    "\n"
    "thumb_func_start func_080CB090\n"
    "func_080CB090:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x38\n"
    "mov r8, r0\n"
    "ldr r6, .Lmenu_1_19_0148\n"
    "ldr r5, .Lmenu_1_19_014c\n"
    "movs r4, #0x13\n"
    ".Lmenu_1_19_0014:\n"
    "ldr r0, .Lmenu_1_19_0150\n"
    "adds r1, r5, #0\n"
    "movs r2, #0x1c\n"
    "bl FillHardwareDma3\n"
    "ldr r0, .Lmenu_1_19_0154\n"
    "adds r1, r6, #0\n"
    "movs r2, #0x20\n"
    "bl FillHardwareDma3\n"
    "adds r6, #0x40\n"
    "adds r5, #0x40\n"
    "subs r4, #1\n"
    "cmp r4, #0\n"
    "bge .Lmenu_1_19_0014\n"
    "ldr r0, .Lmenu_1_19_0158\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #0x1c]\n"
    "movs r0, #0x9f\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lmenu_1_19_006a\n"
    "add r0, sp, #0x1c\n"
    "ldrb r1, [r0, #1]\n"
    "lsls r1, r1, #6\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #1\n"
    "ldr r2, .Lmenu_1_19_014c\n"
    "adds r0, r0, r2\n"
    "adds r1, r1, r0\n"
    "movs r0, #2\n"
    "str r0, [sp]\n"
    "movs r0, #1\n"
    "str r0, [sp, #4]\n"
    "movs r0, #0x20\n"
    "str r0, [sp, #8]\n"
    "mov r0, r8\n"
    "movs r2, #0x1c\n"
    "movs r3, #2\n"
    "bl QueueMenuPanelTilemapRect\n"
    ".Lmenu_1_19_006a:\n"
    "movs r4, #0\n"
    "movs r0, #0x85\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r4, r0\n"
    "bhs .Lmenu_1_19_00b6\n"
    "add r5, sp, #0x1c\n"
    ".Lmenu_1_19_007a:\n"
    "lsls r0, r4, #2\n"
    "ldr r1, .Lmenu_1_19_015c\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #0x1c]\n"
    "ldrb r1, [r5, #1]\n"
    "lsls r1, r1, #6\n"
    "ldrb r0, [r5]\n"
    "lsls r0, r0, #1\n"
    "ldr r2, .Lmenu_1_19_014c\n"
    "adds r0, r0, r2\n"
    "adds r1, r1, r0\n"
    "movs r0, #2\n"
    "str r0, [sp]\n"
    "movs r0, #1\n"
    "str r0, [sp, #4]\n"
    "movs r0, #0x20\n"
    "str r0, [sp, #8]\n"
    "mov r0, r8\n"
    "movs r2, #0x1c\n"
    "movs r3, #2\n"
    "bl QueueMenuPanelTilemapRect\n"
    "adds r4, #1\n"
    "movs r0, #0x85\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r4, r0\n"
    "blo .Lmenu_1_19_007a\n"
    ".Lmenu_1_19_00b6:\n"
    "movs r7, #0xa3\n"
    "lsls r7, r7, #2\n"
    "add r7, r8\n"
    "movs r1, #0\n"
    "ldrb r0, [r7]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_1_19_00c6\n"
    "movs r1, #1\n"
    ".Lmenu_1_19_00c6:\n"
    "mov sb, r1\n"
    "cmp r1, #0\n"
    "beq .Lmenu_1_19_00ce\n"
    "b .Lmenu_1_19_0242\n"
    ".Lmenu_1_19_00ce:\n"
    "add r0, sp, #0x20\n"
    "movs r5, #8\n"
    "movs r6, #2\n"
    "strh r5, [r0]\n"
    "strh r6, [r0, #2]\n"
    "ldr r0, [sp, #0x20]\n"
    "mov r4, r8\n"
    "adds r4, #0x10\n"
    "adds r1, r4, #0\n"
    "movs r2, #0\n"
    "bl Clear2DGfxBuffer\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x40\n"
    "subs r2, r2, r0\n"
    "add r0, sp, #0x24\n"
    "strh r5, [r0]\n"
    "strh r6, [r0, #2]\n"
    "ldr r0, [sp, #0x24]\n"
    "str r7, [sp]\n"
    "mov r3, sb\n"
    "str r3, [sp, #4]\n"
    "movs r5, #1\n"
    "str r5, [sp, #8]\n"
    "adds r1, r4, #0\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #2\n"
    "movs r0, #0x9e\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldr r6, [r0]\n"
    "add r0, sp, #0xc\n"
    "adds r1, r4, #0\n"
    "ldr r2, .Lmenu_1_19_0160\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r7, sp, #0xc\n"
    "mov sl, r7\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_1_19_0164\n"
    "cmp r1, #0\n"
    "beq .Lmenu_1_19_013e\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0xc\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_1_19_013e:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lmenu_1_19_022a\n"
    ".align 2, 0\n"
    ".Lmenu_1_19_0148: .word 0x600f000\n"
    ".Lmenu_1_19_014c: .word 0x600f800\n"
    ".Lmenu_1_19_0150: .word 0x30003\n"
    ".Lmenu_1_19_0154: .word 0x3ff03ff\n"
    ".Lmenu_1_19_0158: .word gMenuGridTilePositions\n"
    ".Lmenu_1_19_015c: .word gMenuGridTilePositions + 4\n"
    ".Lmenu_1_19_0160: .word 0x6000b00\n"
    ".Lmenu_1_19_0164:\n"
    "str r1, [sp, #0x30]\n"
    "movs r5, #1\n"
    "str r5, [sp, #0x2c]\n"
    "ldr r1, [r6]\n"
    "ldr r7, [sp, #0x30]\n"
    "subs r0, r7, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x28]\n"
    "add r2, sp, #0x2c\n"
    "add r0, sp, #0x28\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_1_19_017e\n"
    "adds r0, r2, #0\n"
    ".Lmenu_1_19_017e:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_1_19_019e\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_1_19_019a\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_1_19_019a:\n"
    "ldr r1, [r6]\n"
    "b .Lmenu_1_19_01a2\n"
    ".Lmenu_1_19_019e:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lmenu_1_19_01a2:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x34]\n"
    "adds r2, r1, #0\n"
    "adds r3, r5, #0\n"
    "b .Lmenu_1_19_01c0\n"
    ".Lmenu_1_19_01ac:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_1_19_01bc\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_1_19_01bc:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lmenu_1_19_01c0:\n"
    "ldr r0, [sp, #0x30]\n"
    "cmp r2, r0\n"
    "bne .Lmenu_1_19_01ac\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x2c]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_1_19_01e2\n"
    "cmp r5, #0\n"
    "beq .Lmenu_1_19_01de\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_1_19_01de:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_1_19_0204\n"
    ".Lmenu_1_19_01e2:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_1_19_0202\n"
    ".Lmenu_1_19_01ea:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_1_19_01fa\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_1_19_01fa:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_1_19_01ea\n"
    ".Lmenu_1_19_0202:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_1_19_0204:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r1, [r6]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_1_19_0214\n"
    ".Lmenu_1_19_020e:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_1_19_020e\n"
    ".Lmenu_1_19_0214:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_1_19_021e\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_1_19_021e:\n"
    "ldr r0, [sp, #0x34]\n"
    "add r0, sb\n"
    "ldr r7, [sp, #0x34]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_1_19_022a:\n"
    "ldr r1, .Lmenu_1_19_0254\n"
    "movs r0, #2\n"
    "str r0, [sp]\n"
    "movs r0, #0\n"
    "str r0, [sp, #4]\n"
    "movs r0, #0x20\n"
    "str r0, [sp, #8]\n"
    "mov r0, r8\n"
    "movs r2, #0x58\n"
    "movs r3, #8\n"
    "bl QueueMenuPanelTilemapRect\n"
    ".Lmenu_1_19_0242:\n"
    "add sp, #0x38\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lmenu_1_19_0254: .word 0x600f00c\n"
    "\n"
);

GameMenuItemIcon * GetMenuPanelItemIcon(GameMenuPanel * panel, u32 index)
{
    GameMenuPanelState * s = &((GameMenuTilemapPanel *)panel)->state;
    return &s->icons.items[index];
}

GameMenuItemIcon * GetMenuPanelHeaderIcon(GameMenuPanel * panel)
{
    return &((GameMenuTilemapPanel *)panel)->state.header_icon;
}

extern "C" void SetMenuGridCellIconFromArchive(GameMenuTilemapPanel * panel, u32 index,
    u8 const * archive, u16 icon, u32 quantity)
{
    LoadMenuItemIconFromArchive(&panel->state.icons[index], archive, icon, quantity);
    {
        IndexedResourceTileUnit const * source = panel->state.icons[index].GetTiles();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_CHAR_ADDR(0) + 0x34 * TILE_SIZE_4BPP + index * (4 * TILE_SIZE_4BPP)), 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->state.icons[index].GetPalette();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_PLTT + (index + 3) * PLTT_SIZE_4BPP), PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY()] + position.GetX(),
        0x34 + index * 4, 2, 2, index + 3, 32);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void SetMenuGridCellIconFromData(GameMenuTilemapPanel * panel, u32 index,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->state.icons[index], tiles, palette, quantity);
    {
        IndexedResourceTileUnit const * source = tiles;
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_CHAR_ADDR(0) + 0x34 * TILE_SIZE_4BPP + index * (4 * TILE_SIZE_4BPP)), 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = palette;
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_PLTT + (index + 3) * PLTT_SIZE_4BPP), PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY()] + position.GetX(),
        0x34 + index * 4, 2, 2, index + 3, 32);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}



extern "C" void SetMenuGridCellQuantity(GameMenuTilemapPanel * panel, u32 index, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->state.icons[index], quantity);
    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void SetMenuGridHeaderQuantity(GameMenuTilemapPanel * panel, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->state.header_icon, quantity);
    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void ClearMenuGridCellIcon(GameMenuTilemapPanel * panel, u32 index)
{
    ClearMenuItemIcon(&panel->state.icons[index]);
    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY()] + position.GetX(),
        0x54, 2, 2, 0, 32);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
}

extern "C" void SetMenuGridHeaderIconFromArchive(GameMenuTilemapPanel * panel,
    u8 const * archive, u16 icon, u32 quantity)
{
    LoadMenuItemIconFromArchive(&panel->state.header_icon, archive, icon, quantity);
    {
        IndexedResourceTileUnit const * source = panel->state.header_icon.GetTiles();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_CHAR_ADDR(0) + 0x30 * TILE_SIZE_4BPP), 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->state.header_icon.GetPalette();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_PLTT + 2 * PLTT_SIZE_4BPP), PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY()] + position.GetX(),
        0x30, 2, 2, 2, 32);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (GetMenuItemIconQuantity(&panel->state.header_icon) > 1)
        QueueMenuPanelDecimal(panel, GetMenuItemIconQuantity(&panel->state.header_icon),
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}



extern "C" void SetMenuGridHeaderIconFromData(GameMenuTilemapPanel * panel,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->state.header_icon, tiles, palette, quantity);
    {
        IndexedResourceTileUnit const * source = panel->state.header_icon.GetTiles();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_CHAR_ADDR(0) + 0x30 * TILE_SIZE_4BPP), 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->state.header_icon.GetPalette();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(BG_PLTT + 2 * PLTT_SIZE_4BPP), PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY()] + position.GetX(),
        0x30, 2, 2, 2, 32);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (GetMenuItemIconQuantity(&panel->state.header_icon) > 1)
        QueueMenuPanelDecimal(panel, GetMenuItemIconQuantity(&panel->state.header_icon),
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void ClearMenuGridHeaderIcon(GameMenuTilemapPanel * panel)
{
    ClearMenuItemIcon(&panel->state.header_icon);
    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY()] + position.GetX(),
        0x54, 2, 2, 0, 32);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
}


MenuGridPosition GetMenuGridLeftCellPosition(GameMenuPanel const *, i32 index)
{
    return (&gMenuGridPositions[1])[index];
}

MenuGridPosition GetMenuGridLeftHeaderPosition(GameMenuPanel const *)
{
    return gMenuGridPositions[0];
}

void GameMenuTilemapPanel::PruneCompletedCommands()
{
    GameMenuPanel::PruneCompletedCommands();
}

asm_unified(
    "    .align 2, 0\n"
    "thumb_func_start __19GameMenuSpritePanelP16HardwareDmaQueueP18HardwareLinkedListUiPCcb\n"
    "__19GameMenuSpritePanelP16HardwareDmaQueueP18HardwareLinkedListUiPCcb:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x14\n"
    "adds r7, r0, #0\n"
    "mov sb, r1\n"
    "adds r1, r2, #0\n"
    "str r3, [sp, #0xc]\n"
    "add r0, sp, #0x38\n"
    "ldrb r0, [r0]\n"
    "mov sl, r0\n"
    "adds r0, r7, #0\n"
    "bl __13GameMenuPanelP18HardwareLinkedList\n"
    "movs r0, #0x84\n"
    "lsls r0, r0, #2\n"
    "adds r1, r7, r0\n"
    "ldr r0, .Lmenu_2_1_01b0\n"
    "str r0, [r1]\n"
    "mov r0, sp\n"
    "bl InitializeMenuItemIcon\n"
    "movs r1, #0x85\n"
    "lsls r1, r1, #2\n"
    "adds r1, r1, r7\n"
    "mov ip, r1\n"
    "ldr r4, [sp, #0xc]\n"
    "mov r8, r4\n"
    "mov r5, sp\n"
    "str r5, [sp, #0x10]\n"
    "movs r0, #0\n"
    "str r0, [r1]\n"
    "cmp r4, #8\n"
    "bhi .Lmenu_2_1_006e\n"
    "ldr r3, [sp, #0xc]\n"
    "movs r6, #0x86\n"
    "lsls r6, r6, #2\n"
    "adds r2, r7, r6\n"
    "cmp r4, #0\n"
    "beq .Lmenu_2_1_0068\n"
    ".Lmenu_2_1_0054:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_2_1_0060\n"
    "adds r1, r2, #0\n"
    "ldr r0, [sp, #0x10]\n"
    "ldm r0!, {r4, r5, r6}\n"
    "stm r1!, {r4, r5, r6}\n"
    ".Lmenu_2_1_0060:\n"
    "subs r3, #1\n"
    "adds r2, #0xc\n"
    "cmp r3, #0\n"
    "bne .Lmenu_2_1_0054\n"
    ".Lmenu_2_1_0068:\n"
    "mov r0, r8\n"
    "mov r1, ip\n"
    "str r0, [r1]\n"
    ".Lmenu_2_1_006e:\n"
    "movs r4, #0x9e\n"
    "lsls r4, r4, #2\n"
    "adds r0, r7, r4\n"
    "mov r5, sb\n"
    "str r5, [r0]\n"
    "movs r6, #0x9f\n"
    "lsls r6, r6, #2\n"
    "adds r0, r7, r6\n"
    "movs r1, #0\n"
    "mov r8, r1\n"
    "mov r4, sl\n"
    "strb r4, [r0]\n"
    "movs r5, #0xa0\n"
    "lsls r5, r5, #2\n"
    "adds r0, r7, r5\n"
    "bl InitializeMenuItemIcon\n"
    "adds r6, #0x10\n"
    "adds r5, r7, r6\n"
    "ldr r0, [sp, #0x34]\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, #8\n"
    "bls .Lmenu_2_1_00a2\n"
    "movs r4, #8\n"
    ".Lmenu_2_1_00a2:\n"
    "adds r0, r5, #0\n"
    "ldr r1, [sp, #0x34]\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "adds r0, r5, r4\n"
    "mov r1, r8\n"
    "strb r1, [r0]\n"
    "movs r4, #0xa6\n"
    "lsls r4, r4, #2\n"
    "adds r0, r7, r4\n"
    "ldr r5, [sp, #0xc]\n"
    "str r5, [r0]\n"
    "movs r6, #0xa7\n"
    "lsls r6, r6, #2\n"
    "adds r4, r7, r6\n"
    "adds r0, r4, #0\n"
    "bl InitializeObjTilePoolOwner\n"
    "mov r0, r8\n"
    "str r0, [r4, #4]\n"
    "movs r1, #0xa9\n"
    "lsls r1, r1, #2\n"
    "adds r4, r7, r1\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "mov r5, r8\n"
    "str r5, [r4, #4]\n"
    "adds r6, #0x10\n"
    "adds r4, r7, r6\n"
    "movs r5, #7\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    "movs r6, #1\n"
    "rsbs r6, r6, #0\n"
    ".Lmenu_2_1_00ea:\n"
    "adds r0, r4, #0\n"
    "bl InitializeObjTilePoolOwner\n"
    "mov r1, r8\n"
    "str r1, [r4, #4]\n"
    "adds r4, #8\n"
    "subs r5, #1\n"
    "cmp r5, r6\n"
    "bne .Lmenu_2_1_00ea\n"
    "movs r5, #0xbb\n"
    "lsls r5, r5, #2\n"
    "adds r4, r7, r5\n"
    "movs r5, #7\n"
    "movs r6, #0\n"
    "mov r8, r6\n"
    "subs r6, #1\n"
    ".Lmenu_2_1_010a:\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "mov r0, r8\n"
    "str r0, [r4, #4]\n"
    "adds r4, #8\n"
    "subs r5, #1\n"
    "cmp r5, r6\n"
    "bne .Lmenu_2_1_010a\n"
    "movs r1, #0\n"
    "mov r8, r1\n"
    "movs r4, #0xac\n"
    "lsls r4, r4, #2\n"
    "adds r6, r7, r4\n"
    ".Lmenu_2_1_0126:\n"
    "mov r0, r8\n"
    "lsls r5, r0, #3\n"
    "adds r4, r5, r7\n"
    "movs r1, #0xab\n"
    "lsls r1, r1, #2\n"
    "adds r4, r4, r1\n"
    "ldr r1, [r6]\n"
    "adds r0, r4, #0\n"
    "bl ReleaseObjTileHandle\n"
    "adds r0, r4, #0\n"
    "movs r1, #2\n"
    "bl AllocateObjTileHandle\n"
    "str r0, [r6]\n"
    "adds r5, r5, r7\n"
    "movs r4, #0xbb\n"
    "lsls r4, r4, #2\n"
    "adds r5, r5, r4\n"
    "ldr r1, [r6, #0x40]\n"
    "adds r0, r5, #0\n"
    "bl ReleaseObjPaletteHandle\n"
    "adds r0, r5, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r6, #0x40]\n"
    "adds r6, #8\n"
    "movs r5, #1\n"
    "add r8, r5\n"
    "mov r0, r8\n"
    "cmp r0, #7\n"
    "bls .Lmenu_2_1_0126\n"
    "mov r1, sl\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_1_019c\n"
    "movs r5, #0xa7\n"
    "lsls r5, r5, #2\n"
    "adds r4, r7, r5\n"
    "ldr r1, [r4, #4]\n"
    "adds r0, r4, #0\n"
    "bl ReleaseObjTileHandle\n"
    "adds r0, r4, #0\n"
    "movs r1, #2\n"
    "bl AllocateObjTileHandle\n"
    "str r0, [r4, #4]\n"
    "movs r6, #0xa9\n"
    "lsls r6, r6, #2\n"
    "adds r4, r7, r6\n"
    "ldr r1, [r4, #4]\n"
    "adds r0, r4, #0\n"
    "bl ReleaseObjPaletteHandle\n"
    "adds r0, r4, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r4, #4]\n"
    ".Lmenu_2_1_019c:\n"
    "adds r0, r7, #0\n"
    "add sp, #0x14\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_2_1_01b0: .word __vt_19GameMenuSpritePanel\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_2_1_01b0: .word __vt_19GameMenuSpritePanel\n"
#endif
    "\n"
    "thumb_func_start func_080CC310\n"
    "func_080CC310:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x38\n"
    "mov r8, r0\n"
    "ldr r6, .Lmenu_2_2_0164\n"
    "ldr r5, .Lmenu_2_2_0168\n"
    "movs r4, #0x13\n"
    ".Lmenu_2_2_0014:\n"
    "ldr r0, .Lmenu_2_2_016c\n"
    "adds r1, r5, #0\n"
    "movs r2, #0x1c\n"
    "bl FillHardwareDma3\n"
    "ldr r0, .Lmenu_2_2_0170\n"
    "adds r1, r6, #0\n"
    "movs r2, #0x20\n"
    "bl FillHardwareDma3\n"
    "adds r6, #0x40\n"
    "adds r5, #0x40\n"
    "subs r4, #1\n"
    "cmp r4, #0\n"
    "bge .Lmenu_2_2_0014\n"
    "ldr r0, .Lmenu_2_2_0174\n"
    "ldr r1, [r0]\n"
    "adds r0, r1, #0\n"
    "adds r0, #0xf\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r2, .Lmenu_2_2_0178\n"
    "ands r1, r2\n"
    "orrs r1, r0\n"
    "str r1, [sp, #0x1c]\n"
    "movs r0, #0x9f\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_2_0078\n"
    "add r0, sp, #0x1c\n"
    "ldrb r1, [r0, #1]\n"
    "lsls r1, r1, #6\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #1\n"
    "ldr r2, .Lmenu_2_2_017c\n"
    "adds r0, r0, r2\n"
    "adds r1, r1, r0\n"
    "movs r0, #2\n"
    "str r0, [sp]\n"
    "movs r0, #1\n"
    "str r0, [sp, #4]\n"
    "movs r0, #0x20\n"
    "str r0, [sp, #8]\n"
    "mov r0, r8\n"
    "movs r2, #0x1c\n"
    "movs r3, #2\n"
    "bl QueueMenuPanelTilemapRect\n"
    ".Lmenu_2_2_0078:\n"
    "movs r4, #0\n"
    "movs r0, #0x85\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r4, r0\n"
    "bhs .Lmenu_2_2_00d2\n"
    "add r5, sp, #0x1c\n"
    ".Lmenu_2_2_0088:\n"
    "lsls r0, r4, #2\n"
    "ldr r1, .Lmenu_2_2_0180\n"
    "adds r0, r0, r1\n"
    "ldr r2, [r0]\n"
    "adds r1, r2, #0\n"
    "adds r1, #0xf\n"
    "lsls r1, r1, #0x18\n"
    "lsrs r1, r1, #0x18\n"
    "ldr r0, .Lmenu_2_2_0178\n"
    "ands r2, r0\n"
    "orrs r2, r1\n"
    "str r2, [sp, #0x1c]\n"
    "ldrb r1, [r5, #1]\n"
    "lsls r1, r1, #6\n"
    "ldrb r0, [r5]\n"
    "lsls r0, r0, #1\n"
    "ldr r2, .Lmenu_2_2_017c\n"
    "adds r0, r0, r2\n"
    "adds r1, r1, r0\n"
    "movs r0, #2\n"
    "str r0, [sp]\n"
    "movs r0, #1\n"
    "str r0, [sp, #4]\n"
    "movs r0, #0x20\n"
    "str r0, [sp, #8]\n"
    "mov r0, r8\n"
    "movs r2, #0x1c\n"
    "movs r3, #2\n"
    "bl QueueMenuPanelTilemapRect\n"
    "adds r4, #1\n"
    "movs r0, #0x85\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r4, r0\n"
    "blo .Lmenu_2_2_0088\n"
    ".Lmenu_2_2_00d2:\n"
    "movs r7, #0xa3\n"
    "lsls r7, r7, #2\n"
    "add r7, r8\n"
    "movs r1, #0\n"
    "ldrb r0, [r7]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_2_00e2\n"
    "movs r1, #1\n"
    ".Lmenu_2_2_00e2:\n"
    "mov sb, r1\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_2_00ea\n"
    "b .Lmenu_2_2_0266\n"
    ".Lmenu_2_2_00ea:\n"
    "add r0, sp, #0x20\n"
    "movs r5, #8\n"
    "movs r6, #2\n"
    "strh r5, [r0]\n"
    "strh r6, [r0, #2]\n"
    "ldr r0, [sp, #0x20]\n"
    "mov r4, r8\n"
    "adds r4, #0x10\n"
    "adds r1, r4, #0\n"
    "movs r2, #0\n"
    "bl Clear2DGfxBuffer\n"
    "adds r0, r7, #0\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x40\n"
    "subs r2, r2, r0\n"
    "add r0, sp, #0x24\n"
    "strh r5, [r0]\n"
    "strh r6, [r0, #2]\n"
    "ldr r0, [sp, #0x24]\n"
    "str r7, [sp]\n"
    "mov r3, sb\n"
    "str r3, [sp, #4]\n"
    "movs r5, #1\n"
    "str r5, [sp, #8]\n"
    "adds r1, r4, #0\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #2\n"
    "movs r0, #0x9e\n"
    "lsls r0, r0, #2\n"
    "add r0, r8\n"
    "ldr r6, [r0]\n"
    "add r0, sp, #0xc\n"
    "adds r1, r4, #0\n"
    "ldr r2, .Lmenu_2_2_0184\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r7, sp, #0xc\n"
    "mov sl, r7\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_2_2_0188\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_2_015a\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0xc\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_2_015a:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lmenu_2_2_024e\n"
    ".align 2, 0\n"
    ".Lmenu_2_2_0164: .word 0x600f01e\n"
    ".Lmenu_2_2_0168: .word 0x600f822\n"
    ".Lmenu_2_2_016c: .word 0x30003\n"
    ".Lmenu_2_2_0170: .word 0x3ff03ff\n"
    ".Lmenu_2_2_0174: .word gMenuGridTilePositions\n"
    ".Lmenu_2_2_0178: .word 0xffffff00\n"
    ".Lmenu_2_2_017c: .word 0x600f800\n"
    ".Lmenu_2_2_0180: .word gMenuGridTilePositions + 4\n"
    ".Lmenu_2_2_0184: .word 0x6000d00\n"
    ".Lmenu_2_2_0188:\n"
    "str r1, [sp, #0x30]\n"
    "movs r5, #1\n"
    "str r5, [sp, #0x2c]\n"
    "ldr r1, [r6]\n"
    "ldr r7, [sp, #0x30]\n"
    "subs r0, r7, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x28]\n"
    "add r2, sp, #0x2c\n"
    "add r0, sp, #0x28\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_2_2_01a2\n"
    "adds r0, r2, #0\n"
    ".Lmenu_2_2_01a2:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_2_01c2\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_2_01be\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_2_2_01be:\n"
    "ldr r1, [r6]\n"
    "b .Lmenu_2_2_01c6\n"
    ".Lmenu_2_2_01c2:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lmenu_2_2_01c6:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x34]\n"
    "adds r2, r1, #0\n"
    "adds r3, r5, #0\n"
    "b .Lmenu_2_2_01e4\n"
    ".Lmenu_2_2_01d0:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_2_01e0\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_2_01e0:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lmenu_2_2_01e4:\n"
    "ldr r0, [sp, #0x30]\n"
    "cmp r2, r0\n"
    "bne .Lmenu_2_2_01d0\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x2c]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_2_2_0206\n"
    "cmp r5, #0\n"
    "beq .Lmenu_2_2_0202\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_2_0202:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_2_2_0228\n"
    ".Lmenu_2_2_0206:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_2_0226\n"
    ".Lmenu_2_2_020e:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_2_2_021e\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_2_021e:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_2_2_020e\n"
    ".Lmenu_2_2_0226:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_2_2_0228:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r1, [r6]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_2_2_0238\n"
    ".Lmenu_2_2_0232:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_2_2_0232\n"
    ".Lmenu_2_2_0238:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_2_0242\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_2_2_0242:\n"
    "ldr r0, [sp, #0x34]\n"
    "add r0, sb\n"
    "ldr r7, [sp, #0x34]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_2_2_024e:\n"
    "ldr r1, .Lmenu_2_2_0278\n"
    "movs r0, #2\n"
    "str r0, [sp]\n"
    "movs r0, #0\n"
    "str r0, [sp, #4]\n"
    "movs r0, #0x20\n"
    "str r0, [sp, #8]\n"
    "mov r0, r8\n"
    "movs r2, #0x68\n"
    "movs r3, #8\n"
    "bl QueueMenuPanelTilemapRect\n"
    ".Lmenu_2_2_0266:\n"
    "add sp, #0x38\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lmenu_2_2_0278: .word 0x600f02a\n"
    "\n"
    "thumb_func_start UpdateMenuPanelSprites\n"
    "UpdateMenuPanelSprites:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x30\n"
    "mov sl, r0\n"
    "str r1, [sp, #0x20]\n"
    "bl PruneCompletedCommands__13GameMenuPanel\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x24]\n"
    "movs r0, #0x85\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r0, [r0]\n"
    "ldr r1, [sp, #0x24]\n"
    "cmp r1, r0\n"
    "bhs .Lmenu_2_3_00e4\n"
    "movs r2, #0x85\n"
    "lsls r2, r2, #2\n"
    "add r2, sl\n"
    "str r2, [sp, #0x28]\n"
    "movs r0, #0xac\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "mov sb, r0\n"
    "movs r7, #0x87\n"
    "lsls r7, r7, #2\n"
    "add r7, sl\n"
    ".Lmenu_2_3_003c:\n"
    "movs r1, #0\n"
    "ldr r0, [r7]\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_3_004a\n"
    "ldr r0, [r7, #4]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_3_004c\n"
    ".Lmenu_2_3_004a:\n"
    "movs r1, #1\n"
    ".Lmenu_2_3_004c:\n"
    "str r1, [sp, #0x2c]\n"
    "cmp r1, #0\n"
    "bne .Lmenu_2_3_00ce\n"
    "ldr r1, [sp, #0x24]\n"
    "lsls r0, r1, #2\n"
    "ldr r1, .Lmenu_2_3_0174\n"
    "adds r0, r0, r1\n"
    "ldr r5, [r0]\n"
    "adds r6, r5, #0\n"
    "adds r6, #0xf\n"
    "lsls r6, r6, #0x18\n"
    "ldr r2, .Lmenu_2_3_0178\n"
    "ands r5, r2\n"
    "lsrs r6, r6, #0x15\n"
    "lsls r5, r5, #0x10\n"
    "lsrs r5, r5, #0x15\n"
    "ldr r0, [sp, #0x24]\n"
    "lsls r4, r0, #3\n"
    "mov r1, sl\n"
    "adds r0, r4, r1\n"
    "movs r2, #0xab\n"
    "lsls r2, r2, #2\n"
    "adds r0, r0, r2\n"
    "mov r2, sb\n"
    "ldr r1, [r2]\n"
    "bl GetObjTileIndex\n"
    "mov r8, r0\n"
    "add r4, sl\n"
    "movs r0, #0xbb\n"
    "lsls r0, r0, #2\n"
    "adds r4, r4, r0\n"
    "mov r2, sb\n"
    "ldr r1, [r2, #0x40]\n"
    "adds r0, r4, #0\n"
    "bl GetObjPaletteBank\n"
    "str r0, [sp]\n"
    "movs r0, #1\n"
    "str r0, [sp, #4]\n"
    "str r0, [sp, #8]\n"
    "ldr r0, [sp, #0x2c]\n"
    "str r0, [sp, #0xc]\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "adds r1, r6, #0\n"
    "adds r2, r5, #0\n"
    "mov r3, r8\n"
    "bl InitializeMosaicSpriteOam\n"
    "ldr r1, [sp, #0x20]\n"
    "ldrb r2, [r1]\n"
    "cmp r2, #0x7f\n"
    "bhi .Lmenu_2_3_00ce\n"
    "lsls r1, r2, #3\n"
    "adds r1, #4\n"
    "ldr r0, [sp, #0x20]\n"
    "adds r1, r0, r1\n"
    "ldr r0, [sp, #0x10]\n"
    "str r0, [r1]\n"
    "ldrh r0, [r4, #4]\n"
    "strh r0, [r1, #4]\n"
    "adds r0, r2, #1\n"
    "ldr r1, [sp, #0x20]\n"
    "strb r0, [r1]\n"
    ".Lmenu_2_3_00ce:\n"
    "movs r2, #8\n"
    "add sb, r2\n"
    "adds r7, #0xc\n"
    "ldr r0, [sp, #0x24]\n"
    "adds r0, #1\n"
    "str r0, [sp, #0x24]\n"
    "ldr r1, [sp, #0x28]\n"
    "ldr r0, [r1]\n"
    "ldr r2, [sp, #0x24]\n"
    "cmp r2, r0\n"
    "blo .Lmenu_2_3_003c\n"
    ".Lmenu_2_3_00e4:\n"
    "movs r1, #0xa0\n"
    "lsls r1, r1, #2\n"
    "add r1, sl\n"
    "movs r2, #0\n"
    "ldr r0, [r1, #4]\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_3_00f8\n"
    "ldr r0, [r1, #8]\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_3_00fa\n"
    ".Lmenu_2_3_00f8:\n"
    "movs r2, #1\n"
    ".Lmenu_2_3_00fa:\n"
    "adds r7, r2, #0\n"
    "cmp r7, #0\n"
    "bne .Lmenu_2_3_0162\n"
    "ldr r0, .Lmenu_2_3_017c\n"
    "ldr r4, [r0]\n"
    "adds r5, r4, #0\n"
    "adds r5, #0xf\n"
    "lsls r5, r5, #0x18\n"
    "lsrs r5, r5, #0x15\n"
    "lsrs r4, r4, #8\n"
    "lsls r4, r4, #0x18\n"
    "lsrs r4, r4, #0x15\n"
    "movs r0, #0xa7\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r6, r0, #0\n"
    "movs r0, #0xa9\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjPaletteBank\n"
    "str r0, [sp]\n"
    "movs r0, #1\n"
    "str r0, [sp, #4]\n"
    "str r0, [sp, #8]\n"
    "str r7, [sp, #0xc]\n"
    "add r7, sp, #0x18\n"
    "adds r0, r7, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r4, #0\n"
    "adds r3, r6, #0\n"
    "bl InitializeMosaicSpriteOam\n"
    "ldr r0, [sp, #0x20]\n"
    "ldrb r2, [r0]\n"
    "cmp r2, #0x7f\n"
    "bhi .Lmenu_2_3_0162\n"
    "lsls r0, r2, #3\n"
    "adds r0, #4\n"
    "ldr r1, [sp, #0x20]\n"
    "adds r0, r1, r0\n"
    "ldr r1, [sp, #0x18]\n"
    "str r1, [r0]\n"
    "ldrh r1, [r7, #4]\n"
    "strh r1, [r0, #4]\n"
    "adds r0, r2, #1\n"
    "ldr r2, [sp, #0x20]\n"
    "strb r0, [r2]\n"
    ".Lmenu_2_3_0162:\n"
    "add sp, #0x30\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lmenu_2_3_0174: .word gMenuGridTilePositions + 4\n"
    ".Lmenu_2_3_0178: .word 0xffffff00\n"
    ".Lmenu_2_3_017c: .word gMenuGridTilePositions\n"
    "\n"
);

extern "C" GameMenuItemIcon * func_080CC70C(GameMenuPanel * panel, u32 index)
{
    GameMenuPanelState * s = &((GameMenuTilemapPanel *)panel)->state;
    return &s->icons.items[index];
}

extern "C" GameMenuItemIcon * func_080CC720(GameMenuPanel * panel)
{
    return &((GameMenuTilemapPanel *)panel)->state.header_icon;
}

asm_unified(
    "    .align 2, 0\n"
    "thumb_func_start SetSpriteMenuCellIconFromArchive\n"
    "SetSpriteMenuCellIconFromArchive:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x54\n"
    "mov sl, r0\n"
    "adds r5, r1, #0\n"
    "adds r6, r2, #0\n"
    "adds r4, r3, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "add r0, sp, #0xc\n"
    "adds r1, r6, #0\n"
    "adds r2, r4, #0\n"
    "ldr r3, [sp, #0x74]\n"
    "bl InitializeMenuItemIconFromArchive\n"
    "lsls r0, r5, #1\n"
    "adds r0, r0, r5\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "movs r1, #0x86\n"
    "lsls r1, r1, #2\n"
    "adds r0, r0, r1\n"
    "adds r1, r6, #0\n"
    "adds r2, r4, #0\n"
    "ldr r3, [sp, #0x74]\n"
    "bl LoadMenuItemIconFromArchive\n"
    "lsls r4, r5, #3\n"
    "mov r2, sl\n"
    "adds r0, r4, r2\n"
    "movs r3, #0xab\n"
    "lsls r3, r3, #2\n"
    "adds r0, r0, r3\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r6, r0, #0\n"
    "add r4, sl\n"
    "movs r7, #0xbb\n"
    "lsls r7, r7, #2\n"
    "adds r4, r4, r7\n"
    "ldr r1, [r4, #4]\n"
    "adds r0, r4, #0\n"
    "bl GetObjPaletteBank\n"
    "str r0, [sp, #0x3c]\n"
    "lsls r5, r5, #2\n"
    "ldr r0, .Lmenu_2_6_00c4\n"
    "adds r5, r5, r0\n"
    "ldr r1, [r5]\n"
    "adds r0, r1, #0\n"
    "adds r0, #0xf\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r2, .Lmenu_2_6_00c8\n"
    "ands r1, r2\n"
    "orrs r1, r0\n"
    "str r1, [sp, #0x38]\n"
    "ldr r1, [sp, #0x10]\n"
    "movs r0, #0x9e\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r7, [r0]\n"
    "lsls r6, r6, #5\n"
    "ldr r0, .Lmenu_2_6_00cc\n"
    "adds r6, r6, r0\n"
    "add r0, sp, #0x18\n"
    "adds r2, r6, #0\n"
    "movs r3, #0x80\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r1, sp, #0x18\n"
    "mov r8, r1\n"
    "ldr r1, [r7, #4]\n"
    "ldr r0, [r7, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_2_6_00d0\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_6_00b0\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0x18\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_00b0:\n"
    "ldr r0, [r7, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r7, #4]\n"
    "ldr r5, [sp, #0x3c]\n"
    "lsls r5, r5, #5\n"
    "str r5, [sp, #0x44]\n"
    "mov r6, sp\n"
    "adds r6, #0x38\n"
    "str r6, [sp, #0x40]\n"
    "b .Lmenu_2_6_01a6\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lmenu_2_6_00c4: .word gMenuGridTilePositions + 4\n"
    ".Lmenu_2_6_00c8: .word 0xffffff00\n"
#if defined(REGION_JP)
    ".Lmenu_2_6_00cc: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_2_6_00cc: .word OBJ_VRAM0\n"
#endif
    ".Lmenu_2_6_00d0:\n"
    "str r1, [sp, #0x48]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x2c]\n"
    "ldr r1, [r7]\n"
    "ldr r2, [sp, #0x48]\n"
    "subs r0, r2, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x28]\n"
    "add r2, sp, #0x2c\n"
    "add r0, sp, #0x28\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_2_6_00ea\n"
    "adds r0, r2, #0\n"
    ".Lmenu_2_6_00ea:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_6_010a\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_6_0106\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_2_6_0106:\n"
    "ldr r1, [r7]\n"
    "b .Lmenu_2_6_010e\n"
    ".Lmenu_2_6_010a:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lmenu_2_6_010e:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x4c]\n"
    "adds r2, r1, #0\n"
    "adds r3, r5, #0\n"
    "ldr r4, [sp, #0x3c]\n"
    "lsls r4, r4, #5\n"
    "str r4, [sp, #0x44]\n"
    "mov r5, sp\n"
    "adds r5, #0x38\n"
    "str r5, [sp, #0x40]\n"
    "ldr r6, [sp, #0x48]\n"
    "cmp r2, r6\n"
    "beq .Lmenu_2_6_0142\n"
    ".Lmenu_2_6_0128:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_6_0138\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r6}\n"
    "stm r0!, {r4, r5, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_0138:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x48]\n"
    "cmp r2, r0\n"
    "bne .Lmenu_2_6_0128\n"
    ".Lmenu_2_6_0142:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x2c]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_2_6_015e\n"
    "cmp r5, #0\n"
    "beq .Lmenu_2_6_015a\n"
    "adds r0, r5, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_015a:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_2_6_0180\n"
    ".Lmenu_2_6_015e:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_6_017e\n"
    ".Lmenu_2_6_0166:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_2_6_0176\n"
    "adds r0, r2, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r4, r5, r6}\n"
    "stm r0!, {r4, r5, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_0176:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_2_6_0166\n"
    ".Lmenu_2_6_017e:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_2_6_0180:\n"
    "ldr r2, [r7, #4]\n"
    "ldr r1, [r7]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_2_6_0190\n"
    ".Lmenu_2_6_018a:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_2_6_018a\n"
    ".Lmenu_2_6_0190:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_6_019a\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_2_6_019a:\n"
    "ldr r0, [sp, #0x4c]\n"
    "add r0, sb\n"
    "ldr r6, [sp, #0x4c]\n"
    "str r6, [r7]\n"
    "str r5, [r7, #4]\n"
    "str r0, [r7, #0xc]\n"
    ".Lmenu_2_6_01a6:\n"
    "ldr r1, [sp, #0x14]\n"
    "movs r0, #0x9e\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r6, [r0]\n"
    "ldr r7, [sp, #0x44]\n"
    "ldr r0, .Lmenu_2_6_01e4\n"
    "adds r2, r7, r0\n"
    "add r0, sp, #0x18\n"
    "movs r3, #0x20\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r1, sp, #0x18\n"
    "mov r8, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_2_6_01e8\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_6_01da\n"
    "adds r0, r1, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_01da:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lmenu_2_6_02b2\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_2_6_01e4: .word 0x5000200\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_2_6_01e4: .word OBJ_PLTT\n"
#endif
    ".Lmenu_2_6_01e8:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x34]\n"
    "ldr r1, [r6]\n"
    "ldr r5, [sp, #0x50]\n"
    "subs r0, r5, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x30]\n"
    "add r2, sp, #0x34\n"
    "add r0, sp, #0x30\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_2_6_0202\n"
    "adds r0, r2, #0\n"
    ".Lmenu_2_6_0202:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_6_0222\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_6_021e\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_2_6_021e:\n"
    "ldr r1, [r6]\n"
    "b .Lmenu_2_6_0226\n"
    ".Lmenu_2_6_0222:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lmenu_2_6_0226:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x4c]\n"
    "adds r2, r1, #0\n"
    "adds r3, r5, #0\n"
    "ldr r7, [sp, #0x50]\n"
    "cmp r2, r7\n"
    "beq .Lmenu_2_6_024e\n"
    ".Lmenu_2_6_0234:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_6_0244\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_0244:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x50]\n"
    "cmp r2, r0\n"
    "bne .Lmenu_2_6_0234\n"
    ".Lmenu_2_6_024e:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x34]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_2_6_026a\n"
    "cmp r5, #0\n"
    "beq .Lmenu_2_6_0266\n"
    "adds r0, r5, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_0266:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_2_6_028c\n"
    ".Lmenu_2_6_026a:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_6_028a\n"
    ".Lmenu_2_6_0272:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_2_6_0282\n"
    "adds r0, r2, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_6_0282:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_2_6_0272\n"
    ".Lmenu_2_6_028a:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_2_6_028c:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r1, [r6]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_2_6_029c\n"
    ".Lmenu_2_6_0296:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_2_6_0296\n"
    ".Lmenu_2_6_029c:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_6_02a6\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_2_6_02a6:\n"
    "ldr r0, [sp, #0x4c]\n"
    "add r0, sb\n"
    "ldr r7, [sp, #0x4c]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_2_6_02b2:\n"
    "ldr r0, [sp, #0x40]\n"
    "ldrb r1, [r0, #1]\n"
    "lsls r1, r1, #6\n"
    "add r0, sp, #0x38\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #1\n"
    "ldr r2, .Lmenu_2_6_0310\n"
    "adds r0, r0, r2\n"
    "adds r1, r1, r0\n"
    "movs r0, #1\n"
    "str r0, [sp]\n"
    "movs r5, #0\n"
    "str r5, [sp, #4]\n"
    "movs r4, #0x20\n"
    "str r4, [sp, #8]\n"
    "mov r0, sl\n"
    "movs r2, #0x54\n"
    "movs r3, #2\n"
    "bl QueueMenuPanelTilemapRect\n"
    "ldr r3, [sp, #0x74]\n"
    "cmp r3, #1\n"
    "bls .Lmenu_2_6_02fe\n"
    "ldr r6, [sp, #0x40]\n"
    "ldrb r2, [r6, #1]\n"
    "lsls r2, r2, #6\n"
    "ldrb r0, [r6]\n"
    "lsls r0, r0, #1\n"
    "ldr r7, .Lmenu_2_6_0314\n"
    "adds r0, r0, r7\n"
    "adds r2, r2, r0\n"
    "str r5, [sp]\n"
    "str r4, [sp, #4]\n"
    "mov r0, sl\n"
    "adds r1, r3, #0\n"
    "movs r3, #0x20\n"
    "bl QueueMenuPanelDecimal\n"
    ".Lmenu_2_6_02fe:\n"
    "add sp, #0x54\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lmenu_2_6_0310: .word 0x600f080\n"
    ".Lmenu_2_6_0314: .word 0x600f082\n"
    "\n"
);


extern "C" void SetSpriteMenuCellIconFromData(GameMenuSpritePanel * panel, u32 index,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->state.icons[index], tiles, palette, quantity);
    u32 tile_index = panel->item_tiles[index].GetTileIndex();
    u32 palette_bank = panel->item_palettes[index].GetIndex();
    MenuGridPosition position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
    {
        IndexedResourceTileUnit const * source = tiles;
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(OBJ_VRAM0 + tile_index * TILE_SIZE_4BPP), 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = palette;
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(OBJ_PLTT + palette_bank * PLTT_SIZE_4BPP), PLTT_SIZE_4BPP);
    }
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}




extern "C" void SetSpriteMenuCellQuantity(GameMenuSpritePanel * panel, u32 index, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->state.icons[index], quantity);
    MenuGridPosition position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void ClearSpriteMenuCellIcon(GameMenuSpritePanel * panel, u32 index)
{
    ClearMenuItemIcon(&panel->state.icons[index]);
    MenuGridPosition position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
}

asm_unified(
    ".text\n"
    "thumb_func_start SetSpriteMenuHeaderIconFromArchive\n"
    "SetSpriteMenuHeaderIconFromArchive:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x48\n"
    "mov sl, r0\n"
    "str r3, [sp, #0x30]\n"
    "lsls r2, r2, #0x10\n"
    "lsrs r2, r2, #0x10\n"
    "movs r5, #0xa0\n"
    "lsls r5, r5, #2\n"
    "add r5, sl\n"
    "adds r0, r5, #0\n"
    "bl LoadMenuItemIconFromArchive\n"
    "movs r0, #0xa7\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r4, r0, #0\n"
    "movs r0, #0xa9\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjPaletteBank\n"
    "str r0, [sp, #0x34]\n"
    "ldr r1, [r5, #4]\n"
    "movs r0, #0x9e\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r6, [r0]\n"
    "lsls r4, r4, #5\n"
    "ldr r0, .Lmenu_2_10_0088\n"
    "adds r4, r4, r0\n"
    "add r0, sp, #0xc\n"
    "adds r2, r4, #0\n"
    "movs r3, #0x80\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r1, sp, #0xc\n"
    "mov sb, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_2_10_008c\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_10_0072\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0xc\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_0072:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "ldr r5, [sp, #0x34]\n"
    "lsls r5, r5, #5\n"
    "str r5, [sp, #0x38]\n"
    "mov r7, sp\n"
    "adds r7, #0x2c\n"
    "str r7, [sp, #0x3c]\n"
    "b .Lmenu_2_10_0162\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lmenu_2_10_0088: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lmenu_2_10_0088: .word OBJ_VRAM0\n"
#endif
    ".Lmenu_2_10_008c:\n"
    "str r1, [sp, #0x40]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x20]\n"
    "ldr r1, [r6]\n"
    "ldr r2, [sp, #0x40]\n"
    "subs r0, r2, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x1c]\n"
    "add r2, sp, #0x20\n"
    "add r0, sp, #0x1c\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_2_10_00a6\n"
    "adds r0, r2, #0\n"
    ".Lmenu_2_10_00a6:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_10_00c6\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_10_00c2\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_2_10_00c2:\n"
    "ldr r1, [r6]\n"
    "b .Lmenu_2_10_00ca\n"
    ".Lmenu_2_10_00c6:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lmenu_2_10_00ca:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x44]\n"
    "adds r2, r1, #0\n"
    "adds r3, r5, #0\n"
    "ldr r4, [sp, #0x34]\n"
    "lsls r4, r4, #5\n"
    "str r4, [sp, #0x38]\n"
    "mov r5, sp\n"
    "adds r5, #0x2c\n"
    "str r5, [sp, #0x3c]\n"
    "ldr r7, [sp, #0x40]\n"
    "cmp r2, r7\n"
    "beq .Lmenu_2_10_00fe\n"
    ".Lmenu_2_10_00e4:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_10_00f4\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_00f4:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x40]\n"
    "cmp r2, r0\n"
    "bne .Lmenu_2_10_00e4\n"
    ".Lmenu_2_10_00fe:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x20]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_2_10_011a\n"
    "cmp r5, #0\n"
    "beq .Lmenu_2_10_0116\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_0116:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_2_10_013c\n"
    ".Lmenu_2_10_011a:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_10_013a\n"
    ".Lmenu_2_10_0122:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_2_10_0132\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_0132:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_2_10_0122\n"
    ".Lmenu_2_10_013a:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_2_10_013c:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r1, [r6]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_2_10_014c\n"
    ".Lmenu_2_10_0146:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_2_10_0146\n"
    ".Lmenu_2_10_014c:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_10_0156\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_2_10_0156:\n"
    "ldr r0, [sp, #0x44]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x44]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_2_10_0162:\n"
    "movs r0, #0xa0\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r1, [r0, #8]\n"
    "movs r0, #0x9e\n"
    "lsls r0, r0, #2\n"
    "add r0, sl\n"
    "ldr r6, [r0]\n"
    "ldr r0, [sp, #0x38]\n"
    "ldr r3, .Lmenu_2_10_01a4\n"
    "adds r2, r0, r3\n"
    "add r0, sp, #0xc\n"
    "movs r3, #0x20\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r4, sp, #0xc\n"
    "mov sb, r4\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_2_10_01a8\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_10_019c\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0xc\n"
    "ldm r1!, {r2, r5, r7}\n"
    "stm r0!, {r2, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_019c:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lmenu_2_10_0272\n"
#if defined(REGION_JP)
    ".Lmenu_2_10_01a4: .word 0x5000200\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lmenu_2_10_01a4: .word OBJ_PLTT\n"
#endif
    ".Lmenu_2_10_01a8:\n"
    "str r1, [sp, #0x40]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x28]\n"
    "ldr r1, [r6]\n"
    "ldr r3, [sp, #0x40]\n"
    "subs r0, r3, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x24]\n"
    "add r2, sp, #0x28\n"
    "add r0, sp, #0x24\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_2_10_01c2\n"
    "adds r0, r2, #0\n"
    ".Lmenu_2_10_01c2:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_2_10_01e2\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_2_10_01de\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_2_10_01de:\n"
    "ldr r1, [r6]\n"
    "b .Lmenu_2_10_01e6\n"
    ".Lmenu_2_10_01e2:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lmenu_2_10_01e6:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x44]\n"
    "adds r2, r1, #0\n"
    "adds r3, r5, #0\n"
    "ldr r4, [sp, #0x40]\n"
    "cmp r2, r4\n"
    "beq .Lmenu_2_10_020e\n"
    ".Lmenu_2_10_01f4:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_10_0204\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_0204:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r5, [sp, #0x40]\n"
    "cmp r2, r5\n"
    "bne .Lmenu_2_10_01f4\n"
    ".Lmenu_2_10_020e:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x28]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_2_10_022a\n"
    "cmp r5, #0\n"
    "beq .Lmenu_2_10_0226\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_0226:\n"
    "adds r5, #0x10\n"
    "b .Lmenu_2_10_024c\n"
    ".Lmenu_2_10_022a:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_2_10_024a\n"
    ".Lmenu_2_10_0232:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_2_10_0242\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_2_10_0242:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_2_10_0232\n"
    ".Lmenu_2_10_024a:\n"
    "adds r5, r2, #0\n"
    ".Lmenu_2_10_024c:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r1, [r6]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_2_10_025c\n"
    ".Lmenu_2_10_0256:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_2_10_0256\n"
    ".Lmenu_2_10_025c:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_2_10_0266\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_2_10_0266:\n"
    "ldr r0, [sp, #0x44]\n"
    "add r0, r8\n"
    "ldr r1, [sp, #0x44]\n"
    "str r1, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lmenu_2_10_0272:\n"
    "ldr r0, .Lmenu_2_10_02e4\n"
    "ldr r1, [r0]\n"
    "adds r0, r1, #0\n"
    "adds r0, #0xf\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r2, .Lmenu_2_10_02e8\n"
    "ands r1, r2\n"
    "orrs r1, r0\n"
    "str r1, [sp, #0x2c]\n"
    "ldr r2, [sp, #0x3c]\n"
    "ldrb r1, [r2, #1]\n"
    "lsls r1, r1, #6\n"
    "add r0, sp, #0x2c\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #1\n"
    "ldr r3, .Lmenu_2_10_02ec\n"
    "adds r0, r0, r3\n"
    "adds r1, r1, r0\n"
    "movs r0, #1\n"
    "str r0, [sp]\n"
    "movs r5, #0\n"
    "str r5, [sp, #4]\n"
    "movs r4, #0x20\n"
    "str r4, [sp, #8]\n"
    "mov r0, sl\n"
    "movs r2, #0x54\n"
    "movs r3, #2\n"
    "bl QueueMenuPanelTilemapRect\n"
    "ldr r7, [sp, #0x30]\n"
    "cmp r7, #1\n"
    "bls .Lmenu_2_10_02d2\n"
    "ldr r0, [sp, #0x3c]\n"
    "ldrb r2, [r0, #1]\n"
    "lsls r2, r2, #6\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #1\n"
    "ldr r1, .Lmenu_2_10_02f0\n"
    "adds r0, r0, r1\n"
    "adds r2, r2, r0\n"
    "str r5, [sp]\n"
    "str r4, [sp, #4]\n"
    "mov r0, sl\n"
    "adds r1, r7, #0\n"
    "movs r3, #0x20\n"
    "bl QueueMenuPanelDecimal\n"
    ".Lmenu_2_10_02d2:\n"
    "add sp, #0x48\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lmenu_2_10_02e4: .word gMenuGridTilePositions\n"
    ".Lmenu_2_10_02e8: .word 0xffffff00\n"
    ".Lmenu_2_10_02ec: .word 0x600f080\n"
    ".Lmenu_2_10_02f0: .word 0x600f082\n"
    "\n"
);


extern "C" void SetSpriteMenuHeaderIconFromData(GameMenuSpritePanel * panel,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->state.header_icon, tiles, palette, quantity);
    u32 tile_index = panel->header_tiles.GetTileIndex();
    u32 palette_bank = panel->header_palette.GetIndex();
    {
        IndexedResourceTileUnit const * source = panel->state.header_icon.GetTiles();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(OBJ_VRAM0 + tile_index * TILE_SIZE_4BPP), 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->state.header_icon.GetPalette();
        HardwareDmaQueue * queue = panel->state.dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(OBJ_PLTT + palette_bank * PLTT_SIZE_4BPP), PLTT_SIZE_4BPP);
    }
    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void SetSpriteMenuHeaderQuantity(GameMenuSpritePanel * panel, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->state.header_icon, quantity);
    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void ClearSpriteMenuHeaderIcon(GameMenuSpritePanel * panel)
{
    ClearMenuItemIcon(&panel->state.header_icon);
    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    QueueMenuPanelTilemapRect(panel,
        reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(30))[position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
}



MenuGridPosition GetMenuGridRightCellPosition(GameMenuPanel const *, i32 index)
{
    MenuGridPosition position = (&gMenuGridPositions[1])[index];
    position.x += 120;
    return position;
}

MenuGridPosition GetMenuGridRightHeaderPosition(GameMenuPanel const *)
{
    MenuGridPosition position = gMenuGridPositions[0];
    position.x += 120;
    return position;
}

// Pixel coordinates: header, then cells 1..8 in selection order.
MenuGridPosition const gMenuGridPositions[9] = {
    { 16, 16 },
    { 16, 48 }, { 40, 48 }, { 64, 48 }, { 88, 48 },
    { 16, 80 }, { 40, 80 }, { 64, 80 }, { 88, 80 },
};

// Native text drawers copy one word, then read x/y as separate bytes to
// address a tilemap at y * 64 + x * 2. The aligned type supplies tail padding.
// Tile coordinates use the same header/cell selection order.
MenuGridPosition const gMenuGridTilePositions[9] = {
    { 2, 1 },
    { 2, 5 }, { 5, 5 }, { 8, 5 }, { 11, 5 },
    { 2, 9 }, { 5, 9 }, { 8, 9 }, { 11, 9 },
};
