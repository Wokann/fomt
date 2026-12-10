#include "utility/container_algorithms.hh"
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


InitializedGameMenuItemIcon::InitializedGameMenuItemIcon()
{
    quantity = 0;
    tiles = nullptr;
    palette = nullptr;
}

InitializedGameMenuItemIcon::InitializedGameMenuItemIcon(u8 const * data, u16 index, u32 count)
{
    IndexedResourceArchive archive(data);
    GameSceneMenuResourceState sprite(&archive, index, 256);
    IndexedResourceGroupResult group = sprite.handle.GetGroupData();
    tiles = group.tiles.GetData();
    palette = group.palettes.GetData();
    quantity = count;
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

inline GameMenuIconList::GameMenuIconList(u32 const & size, GameMenuItemIcon const & value)
{
    u32 const requested_count = size;
    GameMenuItemIcon const * prototype = &value;
    count = 0;
    if (requested_count <= ARRAY_COUNT(storage)) {
        uninitialized_fill_n_ptrs(storage, requested_count, *prototype);
        count = requested_count;
    }
}

GameMenuTilemapPanel::GameMenuTilemapPanel(HardwareDmaQueue * queue,
    HardwareLinkedList * list, u32 count, char const * title, bool show)
    : GameMenuPanel(list), icons(count, InitializedGameMenuItemIcon()), dma_queue(queue),
      show_header(show), header_icon(), heading(title), item_count(count)
{
}

asm_unified(
);

static inline void ClearMenuFrameRows(u16 * background, u16 * frame)
{
    for (int row = 19; row >= 0; --row) {
        FillHardwareDma3(0x00030003, frame, 28);
        FillHardwareDma3(0x03ff03ff, background, 32);
        background += 32;
        frame += 32;
    }
}

template <u32 Tile>
static inline void PrepareMenuHeadingTransfer(DmaTransferDescriptor * transfer, void const * glyph, u32 bytes)
{
    transfer->SetCopy(glyph, BG_CHAR_BLOCKS[0] + Tile * TILE_SIZE_4BPP, bytes);
}

void GameMenuTilemapPanel::DrawFrame()
{
    u16 * background = BG_VRAM_DATA->screen_rows[30][0];
    u16 * frame = BG_VRAM_DATA->screen_rows[31][0];
    ClearMenuFrameRows(background, frame);

    MenuGridPosition position = gMenuGridTilePositions[0];
    if (show_header) {
        QueueMenuPanelTilemapRect(this,
            BG_VRAM_DATA->screen_rows[31][position.GetY()] + position.GetX(),
            0x1c, 2, 2, 1, 32);
    }
    for (u32 index = 0; index < icons.count; ++index) {
        position = (&gMenuGridTilePositions[1])[index];
        QueueMenuPanelTilemapRect(this,
            BG_VRAM_DATA->screen_rows[31][position.GetY()] + position.GetX(),
            0x1c, 2, 2, 1, 32);
    }

    bool no_heading = heading.IsEmpty();
    if (no_heading)
        return;
    {
        UiTextTileDimensions size(8, 2);
        Clear2DGfxBuffer(size.Pack(), glyph_tiles, 0);
    }
    i32 x = 64 - 8 * strlen(heading);
    {
        UiTextTileDimensions size(8, 2);
        DrawStringTo2DGfxBufferExt(size.Pack(),
            glyph_tiles, x, 0, heading, no_heading, 1);
    }
    // In the native build the draw call and the queue growth each set up
    // their own constant arguments; do not keep the foreground color live.
    asm volatile ("" : : : "r5", "r9");
    u32 bytes = sizeof(glyph_tiles);
    HardwareDmaQueue * queue = dma_queue;
    DmaTransferDescriptor transfer;
    PrepareMenuHeadingTransfer<0x58>(&transfer, glyph_tiles, bytes);
    queue->PushBack(transfer);
    QueueMenuPanelTilemapRect(this, BG_VRAM_DATA->screen_rows[30][0] + 6,
        0x58, 8, 2, 0, 32);
}


GameMenuItemIcon * GetMenuPanelItemIcon(GameMenuTilemapPanel * panel, u32 index)
{
    return &panel->icons[index];
}

GameMenuItemIcon * GetMenuPanelHeaderIcon(GameMenuTilemapPanel * panel)
{
    return &panel->header_icon;
}

extern "C" void SetMenuGridCellIconFromArchive(GameMenuTilemapPanel * panel, u32 index,
    u8 const * archive, u16 icon, u32 quantity)
{
    LoadMenuItemIconFromArchive(&panel->icons[index], archive, icon, quantity);
    {
        IndexedResourceTileUnit const * source = panel->icons[index].GetTiles();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            &BG_CHAR_BLOCKS[0][0x34 * TILE_SIZE_4BPP + index * (4 * TILE_SIZE_4BPP)], 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->icons[index].GetPalette();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            BG_PLTT_BANKS[index + 3], PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY()] + position.GetX(),
        0x34 + index * 4, 2, 2, index + 3, 32);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void SetMenuGridCellIconFromData(GameMenuTilemapPanel * panel, u32 index,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->icons[index], tiles, palette, quantity);
    {
        IndexedResourceTileUnit const * source = tiles;
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            &BG_CHAR_BLOCKS[0][0x34 * TILE_SIZE_4BPP + index * (4 * TILE_SIZE_4BPP)], 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = palette;
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            BG_PLTT_BANKS[index + 3], PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY()] + position.GetX(),
        0x34 + index * 4, 2, 2, index + 3, 32);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}



extern "C" void SetMenuGridCellQuantity(GameMenuTilemapPanel * panel, u32 index, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->icons[index], quantity);
    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void SetMenuGridHeaderQuantity(GameMenuTilemapPanel * panel, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->header_icon, quantity);
    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void ClearMenuGridCellIcon(GameMenuTilemapPanel * panel, u32 index)
{
    ClearMenuItemIcon(&panel->icons[index]);
    MenuGridPosition position = (&gMenuGridTilePositions[1])[index];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY()] + position.GetX(),
        0x54, 2, 2, 0, 32);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
}

extern "C" void SetMenuGridHeaderIconFromArchive(GameMenuTilemapPanel * panel,
    u8 const * archive, u16 icon, u32 quantity)
{
    LoadMenuItemIconFromArchive(&panel->header_icon, archive, icon, quantity);
    {
        IndexedResourceTileUnit const * source = panel->header_icon.GetTiles();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            &BG_CHAR_BLOCKS[0][0x30 * TILE_SIZE_4BPP], 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->header_icon.GetPalette();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            BG_PLTT_BANKS[2], PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY()] + position.GetX(),
        0x30, 2, 2, 2, 32);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (GetMenuItemIconQuantity(&panel->header_icon) > 1)
        QueueMenuPanelDecimal(panel, GetMenuItemIconQuantity(&panel->header_icon),
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}



extern "C" void SetMenuGridHeaderIconFromData(GameMenuTilemapPanel * panel,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->header_icon, tiles, palette, quantity);
    {
        IndexedResourceTileUnit const * source = panel->header_icon.GetTiles();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            &BG_CHAR_BLOCKS[0][0x30 * TILE_SIZE_4BPP], 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->header_icon.GetPalette();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            BG_PLTT_BANKS[2], PLTT_SIZE_4BPP);
    }

    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY()] + position.GetX(),
        0x30, 2, 2, 2, 32);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (GetMenuItemIconQuantity(&panel->header_icon) > 1)
        QueueMenuPanelDecimal(panel, GetMenuItemIconQuantity(&panel->header_icon),
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void ClearMenuGridHeaderIcon(GameMenuTilemapPanel * panel)
{
    ClearMenuItemIcon(&panel->header_icon);
    MenuGridPosition position = gMenuGridTilePositions[0];
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY()] + position.GetX(),
        0x54, 2, 2, 0, 32);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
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

inline GameMenuSpritePaletteSlot::GameMenuSpritePaletteSlot()
    : ObjPaletteCollectionEntry(false)
{
}

GameMenuSpritePanel::GameMenuSpritePanel(HardwareDmaQueue * queue,
    HardwareLinkedList * list, u32 count, char const * title, bool show)
    : GameMenuPanel(list), icons(count, InitializedGameMenuItemIcon()), dma_queue(queue),
      show_header(show), header_icon(), heading(title), item_count(count)
{
    for (u32 i = 0; i < ARRAY_COUNT(item_tiles); ++i) {
        item_tiles[i].Reset(2);
        item_palettes[i].Reset();
    }
    if (show) {
        header_tiles.Reset(2);
        header_palette.Reset();
    }
}

void GameMenuSpritePanel::DrawFrame()
{
    u16 * background = BG_VRAM_DATA->screen_rows[30][0] + 15;
    u16 * frame = BG_VRAM_DATA->screen_rows[31][0] + 17;
    ClearMenuFrameRows(background, frame);

    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    if (show_header) {
        QueueMenuPanelTilemapRect(this,
            BG_VRAM_DATA->screen_rows[31][position.GetY()] + position.GetX(),
            0x1c, 2, 2, 1, 32);
    }
    for (u32 index = 0; index < icons.count; ++index) {
        position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
        QueueMenuPanelTilemapRect(this,
            BG_VRAM_DATA->screen_rows[31][position.GetY()] + position.GetX(),
            0x1c, 2, 2, 1, 32);
    }

    bool no_heading = heading.IsEmpty();
    if (no_heading)
        return;
    {
        UiTextTileDimensions size(8, 2);
        Clear2DGfxBuffer(size.Pack(), glyph_tiles, 0);
    }
    i32 x = 64 - 8 * strlen(heading);
    {
        UiTextTileDimensions size(8, 2);
        DrawStringTo2DGfxBufferExt(size.Pack(),
            glyph_tiles, x, 0, heading, no_heading, 1);
    }
    // In the native build the draw call and the queue growth each set up
    // their own constant arguments; do not keep the foreground color live.
    asm volatile ("" : : : "r5", "r9");
    u32 bytes = sizeof(glyph_tiles);
    HardwareDmaQueue * queue = dma_queue;
    DmaTransferDescriptor transfer;
    PrepareMenuHeadingTransfer<0x68>(&transfer, glyph_tiles, bytes);
    queue->PushBack(transfer);
    QueueMenuPanelTilemapRect(this, BG_VRAM_DATA->screen_rows[30][0] + 21,
        0x68, 8, 2, 0, 32);
}

asm_unified(
    ".text\n"
    ".align 2, 0\n"
    "thumb_func_start DrawItemIcons__19GameMenuSpritePanelP25HardwareSpriteBufferState\n"
    "DrawItemIcons__19GameMenuSpritePanelP25HardwareSpriteBufferState:\n"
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

extern "C" GameMenuItemIcon * GetSpriteMenuCellIcon(GameMenuSpritePanel * panel, u32 index)
{
    return &panel->icons[index];
}

extern "C" GameMenuItemIcon * GetSpriteMenuHeaderIcon(GameMenuSpritePanel * panel)
{
    return &panel->header_icon;
}

extern "C" void SetSpriteMenuCellIconFromArchive(GameMenuSpritePanel * panel, u32 index,
    u8 const * archive, u16 icon, u32 quantity)
{
    InitializedGameMenuItemIcon source_icon(archive, icon, quantity);
    LoadMenuItemIconFromArchive(&panel->icons[index], archive, icon, quantity);
    u32 tile_index = panel->item_tiles[index].GetTileIndex();
    // The zero term preserves agbcp's original spill order for the palette and grid position.
    u16 const palette_remainder = (tile_index % 2u) / 2u;
    u32 palette_bank = palette_remainder + panel->item_palettes[index].GetIndex();
    MenuGridPosition position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
    {
        IndexedResourceTileUnit const * source = source_icon.GetTiles();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            OBJ_VRAM_TILES[tile_index], 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = source_icon.GetPalette();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            OBJ_PLTT_BANKS[palette_bank], PLTT_SIZE_4BPP);
    }
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void SetSpriteMenuCellIconFromData(GameMenuSpritePanel * panel, u32 index,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->icons[index], tiles, palette, quantity);
    u32 tile_index = panel->item_tiles[index].GetTileIndex();
    u32 palette_bank = panel->item_palettes[index].GetIndex();
    MenuGridPosition position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
    {
        IndexedResourceTileUnit const * source = tiles;
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            OBJ_VRAM_TILES[tile_index], 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = palette;
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            OBJ_PLTT_BANKS[palette_bank], PLTT_SIZE_4BPP);
    }
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}




extern "C" void SetSpriteMenuCellQuantity(GameMenuSpritePanel * panel, u32 index, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->icons[index], quantity);
    MenuGridPosition position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void ClearSpriteMenuCellIcon(GameMenuSpritePanel * panel, u32 index)
{
    ClearMenuItemIcon(&panel->icons[index]);
    MenuGridPosition position = GetSpriteMenuTilePosition((&gMenuGridTilePositions[1])[index]);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
}

extern "C" void SetSpriteMenuHeaderIconFromArchive(GameMenuSpritePanel * panel,
    u8 const * archive, u16 icon, u32 quantity)
{
    LoadMenuItemIconFromArchive(&panel->header_icon, archive, icon, quantity);
    u32 tile_index = panel->header_tiles.GetTileIndex();
    u32 palette_bank = panel->header_palette.GetIndex();

    // These zero offsets preserve agbcp's spill order for the two uploads and tile position.
    {
        IndexedResourceTileUnit const * source = panel->header_icon.GetTiles();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(OBJ_VRAM0 + tile_index * TILE_SIZE_4BPP + (tile_index % 2u) / 2u),
            4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->header_icon.GetPalette();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            reinterpret_cast<void *>(OBJ_PLTT + palette_bank * PLTT_SIZE_4BPP + (palette_bank % 2u) / 2u),
            PLTT_SIZE_4BPP);
    }
    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2]
            + position.GetX() + (quantity % 8u) / 8u,
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void SetSpriteMenuHeaderIconFromData(GameMenuSpritePanel * panel,
    IndexedResourceTileUnit const * tiles, IndexedResourcePaletteBank const * palette, u32 quantity)
{
    SetMenuItemIconData(&panel->header_icon, tiles, palette, quantity);
    u32 tile_index = panel->header_tiles.GetTileIndex();
    u32 palette_bank = panel->header_palette.GetIndex();
    {
        IndexedResourceTileUnit const * source = panel->header_icon.GetTiles();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            OBJ_VRAM_TILES[tile_index], 4 * TILE_SIZE_4BPP);
    }
    {
        IndexedResourcePaletteBank const * source = panel->header_icon.GetPalette();
        HardwareDmaQueue * queue = panel->dma_queue;
        QueueHardwareDmaTransfer(queue, source,
            OBJ_PLTT_BANKS[palette_bank], PLTT_SIZE_4BPP);
    }
    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}


extern "C" void SetSpriteMenuHeaderQuantity(GameMenuSpritePanel * panel, u32 quantity)
{
    SetMenuItemIconQuantity(&panel->header_icon, quantity);
    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
        0x54, 2, 1, 0, 32);
    if (quantity > 1)
        QueueMenuPanelDecimal(panel, quantity,
            &BG_VRAM_DATA->screen_rows[30][position.GetY() + 2][position.GetX() + 1],
            0x20, 0, 32);
}

extern "C" void ClearSpriteMenuHeaderIcon(GameMenuSpritePanel * panel)
{
    ClearMenuItemIcon(&panel->header_icon);
    MenuGridPosition position = GetSpriteMenuTilePosition(gMenuGridTilePositions[0]);
    QueueMenuPanelTilemapRect(panel,
        BG_VRAM_DATA->screen_rows[30][position.GetY() + 2] + position.GetX(),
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
