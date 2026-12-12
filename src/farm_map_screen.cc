#include "farm_map_screen.hh"
#include <memory>
#include "calendar.hh"
#include "game_state.hh"
#include "hardware_blend.hh"
#include "hardware_dma.hh"
#include "map_tile_patch_frame_header.h"
#include "compression.hh"
#include "allocation_failure.hh"
#include "unknown_inlines.hh"
#include "utility/container_algorithms.hh"
#include "hardware_display_state.hh"

void * operator new(unsigned long);

#include "gbaio.h"

static inline volatile u16 * GetFarmMapTilemapEntry(u32 screen_block, u32 x, u32 y)
{
    u32 block = (y >> 5) * 2 + (x >> 5) + screen_block;
    return BG_SCREEN_BLOCKS[block] + (y & 31) * 32 + (x & 31);
}

void FarmMapScreenCore::FadeIn()
{
    GetHardwareDisplayState(&this->state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(&this->state));
    blend.blend.Begin(0x889, 1, 1);
    GetHardwareCommandList(&this->state)->Append(&blend);
    while (blend.IsLinked()) {
        RenderMarkers();
        UpdateHardwareFrame(this);
    }
}

void FarmMapScreenCore::FadeOut()
{
    GetHardwareDisplayState(&this->state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(&this->state));
    blend.blend.End(0x889, 1, 1);
    GetHardwareCommandList(&this->state)->Append(&blend);
    while (blend.IsLinked()) {
        RenderMarkers();
        UpdateHardwareFrame(this);
    }
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

struct FarmMapTilemapAllocator {
    FarmMapTilemapAllocator() {}
    FarmMapTilemapAllocator(FarmMapTilemapAllocator const &) {}
    u16 * Allocate(u32 count) const
    {
        if (count == 0)
            return nullptr;
        void * storage = malloc(count * sizeof(u16));
        if (storage == nullptr)
            storage = RetryMemoryAllocation(count * sizeof(u16));
        return static_cast<u16 *>(storage);
    }
    void Deallocate(u16 * storage) const { free(storage); }
};

struct FarmMapTilemapAllocation : FarmMapTilemapAllocator {
    explicit FarmMapTilemapAllocation(FarmMapTilemapAllocator const & value)
        : FarmMapTilemapAllocator(value), end(nullptr) {}
    u16 * end;
};

struct FarmMapTilemapStorage {
    FarmMapTilemapStorage(u32 count, FarmMapTilemapAllocator const & allocator)
        : first(nullptr), last(nullptr), allocation(allocator)
    {
        first = allocation.Allocate(count);
        last = first;
        allocation.end = count != 0 ? first + count : first;
    }
    ~FarmMapTilemapStorage()
    {
        if (first != nullptr)
            allocation.Deallocate(first);
    }
    u16 * first;
    u16 * last;
    FarmMapTilemapAllocation allocation;
};

struct FarmMapTilemapBuffer : FarmMapTilemapStorage {
    explicit inline FarmMapTilemapBuffer(u32 count);
    ~FarmMapTilemapBuffer() { destroy_ptrs(first, last); }
private:
    inline void Initialize(u32 count, u16 const & value = u16());
};

inline void FarmMapTilemapBuffer::Initialize(u32 count, u16 const & value)
{
    last = fill_n_inl(first, count, value);
}

inline FarmMapTilemapBuffer::FarmMapTilemapBuffer(u32 count)
    : FarmMapTilemapStorage(count, FarmMapTilemapAllocator())
{
    Initialize(count);
}

void FarmMapScreenCore::LoadTilemap(u32 screen_block, u8 const * compressed_tilemap)
{
    if (compressed_tilemap != nullptr) {
        FarmMapTilemapBuffer tilemap(64 * 44);
        Unpack(compressed_tilemap, tilemap.first);
        u16 const * source = tilemap.first;
        for (u32 y = 0; y < 44; ++y) {
            for (u32 x = 0; x < 64; ++x)
                *GetFarmMapTilemapEntry(screen_block, x, y) = *source++;
        }
    }
}

void FarmMapScreenCore::CopyTilemapRect(u32 screen_block, u32 x, u32 y,
    u32 width, u32 height, u16 const * tilemap)
{
    u32 max_x = x + width;
    u32 max_y = y + height;
    for (; y < max_y; ++y) {
        for (u32 column = x; column < max_x; ++column) {
            volatile u16 * destination = GetFarmMapTilemapEntry(screen_block, column, y);
            *destination = *tilemap++;
        }
    }
}

extern u8 const gFarmMapScreenDoghouseStylePalettes[3];
extern u8 const gFarmMapScreenMailboxStylePalettes[9];

extern "C" {
extern u16 const gFarmMapBackgroundPalette[];
extern u8 const gFarmMapBackgroundTilesLz[];
extern u8 const gFarmMapBg1TilemapLz[];
extern u8 const gFarmMapBg2TilemapLz[];
extern u8 const gFarmMapBg3TilemapLz[];
extern MapTilePatchFrameHeader const gFarmMapDoghouseStyleTiles;
extern MapTilePatchFrameHeader const gFarmMapMailboxStyleTiles;
extern MapTilePatchFrameHeader const gFarmMapWindowStyleTiles;
extern u16 const gFarmMapWinterBackgroundPalette[];
extern u8 const gFarmMapWinterBackgroundTilesLz[];
extern u8 const gFarmMapWinterBg1TilemapLz[];
extern u8 const gFarmMapWinterBg2TilemapLz[];
extern u8 const gFarmMapWinterBg3TilemapLz[];
extern MapTilePatchFrameHeader const gFarmMapWinterDoghouseStyleTiles;
extern MapTilePatchFrameHeader const gFarmMapWinterMailboxStyleTiles;
extern MapTilePatchFrameHeader const gFarmMapWinterWindowStyleTiles;
}

static inline volatile u16 * GetFarmMapOverlayTile(u32 first_screen, u32 x, u32 y, u32 mask)
{
    uptr row_address = BG_VRAM + ((y & mask) << 6);
    u32 screen = (y >> 5) * 2 + (x >> 5) + first_screen;
    return reinterpret_cast<volatile u16 *>(screen * BG_SCREEN_SIZE + row_address) + (x & mask);
}
// Separate the soil address from the row shared by the other tile writes.
// The halfword conversion contributes zero for the valid map coordinates.

static inline u32 KeepFarmMapSoilAddressSeparate(u32 coordinate)
{
    return static_cast<u32>(static_cast<u16>(coordinate)) >> 16;
}

static inline volatile u16 * GetFarmMapSoilTile(u32 first_screen, u32 x, u32 screen_row, u32 y, u32 row_bias, u32 mask)
{
    uptr screen_address = (screen_row + (x >> 5) + first_screen) * BG_SCREEN_SIZE;
    uptr row_address = BG_VRAM + (((y + row_bias) & mask) << 6);
    return reinterpret_cast<volatile u16 *>(screen_address + row_address) + (x & mask);
}

void FarmMapScreenCore::LoadGraphics()
{
    enum
    {
        SceneryScreen = 20,
        CropScreen = 24,
        SoilScreen = 28,
        PlotOriginX = 17,
        PlotOriginY = 11,
        ShadedTilledGround = 0x9186,
        WateredGround = 0x9187,
        FirstCropStage = 1,
        LastCropStage = 8,
        LastCropTile = 38,
        DoghouseTile = 22,
        MailboxTile = 26,
    };
    u32 row;
    i32 winter;
    {
        i32 season = GetCalendarEffectiveSeason(save->clock.calendar);
        i32 winter_index = 0;
        if (season == SEASON_WINTER)
            winter_index = 1;
        winter = winter_index;
    }
    Unpack(winter ? gFarmMapWinterBackgroundTilesLz : gFarmMapBackgroundTilesLz, BG_VRAM_TILES[0]);
    CopyHardwareDma3(winter ? gFarmMapWinterBackgroundPalette : gFarmMapBackgroundPalette, BG_PLTT_BANKS, BG_PLTT_SIZE);
    LoadTilemap(SoilScreen, winter ? gFarmMapWinterBg3TilemapLz : gFarmMapBg3TilemapLz);
    LoadTilemap(CropScreen, winter ? gFarmMapWinterBg2TilemapLz : gFarmMapBg2TilemapLz);
    LoadTilemap(SceneryScreen, winter ? gFarmMapWinterBg1TilemapLz : gFarmMapBg1TilemapLz);

    for (row = 0; row < Farm::FIELD_HEIGHT; ++row)
    {
        u32 column = 0;
        FieldPlot const * plots = save->farm.field.plots;
        u32 screen_mask = 31;
        u32 map_y = row + PlotOriginY;
        u32 soil_block_bias = KeepFarmMapSoilAddressSeparate(row);
        for (; column < Farm::FIELD_WIDTH; ++column)
        {
            u32 map_x = column + PlotOriginX;
            // The original display path reads soil and crop state as separate words.
            u32 const volatile * packed_plot =
                reinterpret_cast<u32 const volatile *>(&plots[row * Farm::FIELD_WIDTH + column]);
            switch (static_cast<i32>((*packed_plot << 30) >> 30))
            {
                case 0:
                    break;
                case 1:
                    *GetFarmMapSoilTile(SoilScreen, map_x, (map_y >> 5) * 2 + soil_block_bias, map_y, KeepFarmMapSoilAddressSeparate(map_x), screen_mask) =
                        ShadedTilledGround;
                    break;
                case 2:
                    *GetFarmMapOverlayTile(SoilScreen, map_x, map_y, screen_mask) = WateredGround;
                    break;
            }
            u32 crop_fields = *packed_plot;
            u32 stage = (crop_fields << 20) >> 28;
            switch (static_cast<i32>(stage))
            {
                case FirstCropStage ... LastCropStage:
                {
                    u32 crop = (crop_fields << 24) >> 26;
                    if (crop <= LastCropTile)
                        *GetFarmMapOverlayTile(CropScreen, map_x, map_y, screen_mask) = gFarmMapScreenTileLookup[crop];
                }
            }
        }
    }

    {
        FarmMapScreenBuildingPreview const & preview = gFarmMapScreenFarmHousePreviews[save->farm.farm_house.GetUpgradeLevel()];
        CopyTilemapRect(CropScreen, preview.x, preview.y, preview.width, preview.height, preview.tilemaps[winter]);
    }
    {
        FarmMapScreenBuildingPreview const & preview = gFarmMapScreenCoopPreviews[save->farm.coop.GetUpgradeLevel()];
        CopyTilemapRect(CropScreen, preview.x, preview.y, preview.width, preview.height, preview.tilemaps[winter]);
    }
    {
        FarmMapScreenBuildingPreview const & preview = gFarmMapScreenBarnPreviews[save->farm.barn.GetUpgradeLevel()];
        CopyTilemapRect(CropScreen, preview.x, preview.y, preview.width, preview.height, preview.tilemaps[winter]);
    }

    i32 style = save->farm.farm_house.GetDoghouseStyle();
    {
        MapTilePatchFrameHeader const * bank = winter ? &gFarmMapWinterDoghouseStyleTiles : &gFarmMapDoghouseStyleTiles;
        u8 const * tiles = reinterpret_cast<u8 const *>(bank + 1);
        CopyHardwareDma3(tiles + bank->tiles_per_frame * style * TILE_SIZE_4BPP, BG_VRAM_TILES[DoghouseTile], bank->tiles_per_frame * TILE_SIZE_4BPP);
    }
    SetTilemapPalette(SceneryScreen, 24, 3, 2, 2, gFarmMapScreenDoghouseStylePalettes[style]);
    style = save->farm.farm_house.GetMailboxStyle();
    {
        MapTilePatchFrameHeader const * bank = winter ? &gFarmMapWinterMailboxStyleTiles : &gFarmMapMailboxStyleTiles;
        u8 const * tiles = reinterpret_cast<u8 const *>(bank + 1);
        CopyHardwareDma3(tiles + bank->tiles_per_frame * style * TILE_SIZE_4BPP, BG_VRAM_TILES[MailboxTile], bank->tiles_per_frame * TILE_SIZE_4BPP);
    }
    SetTilemapPalette(SceneryScreen, 17, 3, 1, 2,
        gFarmMapScreenMailboxStylePalettes[style + winter * 3]);

    MapTilePatchFrameHeader const * bank = winter ? &gFarmMapWinterWindowStyleTiles : &gFarmMapWindowStyleTiles;
    i32 window_style = save->farm.farm_house.GetWindowStyle();
    u8 const * tiles = reinterpret_cast<u8 const *>(bank + 1);
    CopyHardwareDma3(tiles + window_style * bank->tiles_per_frame * TILE_SIZE_4BPP, BG_VRAM_TILES[0], bank->tiles_per_frame * TILE_SIZE_4BPP);
}

void FarmMapScreenCore::ScrollAndDrawArrows(i32 dx, i32 dy)
{
    i32 y = scroll_y + dy;
    if (y < 0)
        y = 0;
    else if (y > 192 * 256)
        y = 192 * 256;
    i32 x = scroll_x + dx;
    if (x < 0)
        x = 0;
    else if (x > 272 * 256)
        x = 272 * 256;

    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    u16 vertical_offset = y / 256;
    u16 horizontal_offset = x / 256;
    display->SetVerticalOffset(3, vertical_offset);
    display->SetVerticalOffset(2, vertical_offset);
    display->SetVerticalOffset(1, vertical_offset);
    display->SetHorizontalOffset(3, horizontal_offset);
    display->SetHorizontalOffset(2, horizontal_offset);
    display->SetHorizontalOffset(1, horizontal_offset);
    UpdateIndexedResourceHandle(&up_arrow);
    UpdateIndexedResourceHandle(&down_arrow);
    UpdateIndexedResourceHandle(&right_arrow);
    UpdateIndexedResourceHandle(&left_arrow);
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
    if (y > 0)
        DrawResourceSprite(&renderer, buffer, up_arrow.GetGroupData(), 116, 0);
    if (y < 192 * 256)
        DrawResourceSprite(&renderer, buffer, down_arrow.GetGroupData(), 116, 152);
    if (x < 272 * 256)
        DrawResourceSprite(&renderer, buffer, right_arrow.GetGroupData(), 232, 76);
    if (x > 0)
        DrawResourceSprite(&renderer, buffer, left_arrow.GetGroupData(), 0, 76);
    scroll_y = y;
    scroll_x = x;
}

asm_unified(
    ".text\n"
    "\t.global AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "\t.thumb_func\n"
    "AddLocationMarker__17FarmMapScreenCoreUiiiUi:\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tsub sp, #0xb0\n"
    "\tadds r7, r0, #0\n"
    "\tadds r4, r2, #0\n"
    "\tldr r2, [sp, #0xd0]\n"
    "\tadds r0, #0xa0\n"
    "\tldrh r0, [r0, #0x20]\n"
    "\tcmp r2, r0\n"
    "\tblo .Ljp_0806EDE2\n"
    "\tbl .Ljp_0806F7EE\n"
    ".Ljp_0806EDE2:\n"
    "\tsubs r0, r1, #2\n"
    "\tcmp r0, #0x23\n"
    "\tbls .Ljp_0806EDEC\n"
    "\tbl .Ljp_0806F7EE\n"
    ".Ljp_0806EDEC:\n"
    "\tlsls r0, r0, #2\n"
    "\tldr r1, .Ljp_0806EDF8\n"
    "\tadds r0, r0, r1\n"
    "\tldr r0, [r0]\n"
    "\tmov pc, r0\n"
    "\t.align 2, 0\n"
    ".Ljp_0806EDF8: .word .Ljp_0806EDFC\n"
    ".Ljp_0806EDFC: .word .Ljp_0806EE8C\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F5D2\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F1EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806EFF6\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F7EE\n"
    "\t.word .Ljp_0806F3DA\n"
    ".Ljp_0806EE8C:\n"
    "\tlsrs r0, r4, #0x1f\n"
    "\tadds r0, r4, r0\n"
    "\tasrs r6, r0, #1\n"
    "\tlsrs r0, r3, #0x1f\n"
    "\tadds r0, r3, r0\n"
    "\tasrs r5, r0, #1\n"
    "\tcmp r6, #0\n"
    "\tbge .Ljp_0806EEA0\n"
    "\tmovs r6, #0\n"
    "\tb .Ljp_0806EEAA\n"
    ".Ljp_0806EEA0:\n"
    "\tmovs r0, #0x80\n"
    "\tlsls r0, r0, #2\n"
    "\tcmp r6, r0\n"
    "\tbls .Ljp_0806EEAA\n"
    "\tadds r6, r0, #0\n"
    ".Ljp_0806EEAA:\n"
    "\tcmp r5, #0\n"
    "\tbge .Ljp_0806EEB2\n"
    "\tmovs r5, #0\n"
    "\tb .Ljp_0806EEBC\n"
    ".Ljp_0806EEB2:\n"
    "\tmovs r0, #0xb0\n"
    "\tlsls r0, r0, #1\n"
    "\tcmp r5, r0\n"
    "\tbls .Ljp_0806EEBC\n"
    "\tadds r5, r0, #0\n"
    ".Ljp_0806EEBC:\n"
    "\tadd r4, sp, #0x1c\n"
    "\tadds r1, r7, #0\n"
    "\tadds r1, #0xa0\n"
    "\tmovs r3, #0x80\n"
    "\tlsls r3, r3, #1\n"
    "\tadds r0, r4, #0\n"
    "\tbl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "\tstr r6, [sp]\n"
    "\tstr r5, [sp, #4]\n"
    "\tadd r0, sp, #8\n"
    "\tldm r4!, {r1, r2, r3}\n"
    "\tstm r0!, {r1, r2, r3}\n"
    "\tldm r4!, {r1, r5}\n"
    "\tstm r0!, {r1, r5}\n"
    "\tadds r6, r7, #0\n"
    "\tadds r6, #0xd0\n"
    "\tmov sb, sp\n"
    "\tldr r1, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r1, r0\n"
    "\tbeq .Ljp_0806EF06\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_0806EEFC\n"
    "\tadds r0, r1, #0\n"
    "\tmov r1, sp\n"
    "\tldm r1!, {r2, r3, r4}\n"
    "\tstm r0!, {r2, r3, r4}\n"
    "\tldm r1!, {r2, r5, r7}\n"
    "\tstm r0!, {r2, r5, r7}\n"
    "\tldr r1, [r1]\n"
    "\tstr r1, [r0]\n"
    ".Ljp_0806EEFC:\n"
    "\tldr r0, [r6, #4]\n"
    "\tadds r0, #0x1c\n"
    "\tstr r0, [r6, #4]\n"
    "\tbl .Ljp_0806F7EE\n"
    ".Ljp_0806EF06:\n"
    "\tstr r1, [sp, #0xa8]\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x34]\n"
    "\tldr r2, [r6]\n"
    "\tadds r3, r1, #0\n"
    "\tsubs r1, r3, r2\n"
    "\tldr r0, .Ljp_0806EF50\n"
    "\tmuls r0, r1, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tstr r4, [sp, #0x30]\n"
    "\tadd r3, sp, #0x34\n"
    "\tadd r0, sp, #0x30\n"
    "\tadds r1, r2, #0\n"
    "\tcmp r4, #1\n"
    "\tbhs .Ljp_0806EF26\n"
    "\tadds r0, r3, #0\n"
    ".Ljp_0806EF26:\n"
    "\tldr r0, [r0]\n"
    "\tadds r4, r4, r0\n"
    "\tmov r8, r4\n"
    "\tcmp r4, #0\n"
    "\tbeq .Ljp_0806EF54\n"
    "\tlsls r4, r4, #3\n"
    "\tmov r5, r8\n"
    "\tsubs r0, r4, r5\n"
    "\tlsls r5, r0, #2\n"
    "\tadds r0, r5, #0\n"
    "\tbl malloc\n"
    "\tmov sl, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806EF4A\n"
    "\tadds r0, r5, #0\n"
    "\tbl RetryMemoryAllocation\n"
    ".Ljp_0806EF4A:\n"
    "\tldr r1, [r6]\n"
    "\tb .Ljp_0806EF58\n"
    "\t.align 2, 0\n"
    ".Ljp_0806EF50: .word 0xB6DB6DB7\n"
    ".Ljp_0806EF54:\n"
    "\tmovs r0, #0\n"
    "\tmov sl, r0\n"
    ".Ljp_0806EF58:\n"
    "\tadds r4, r0, #0\n"
    "\tstr r4, [sp, #0xac]\n"
    "\tadds r2, r1, #0\n"
    "\tadds r3, r4, #0\n"
    "\tldr r7, [sp, #0xa8]\n"
    "\tcmp r2, r7\n"
    "\tbeq .Ljp_0806EF84\n"
    ".Ljp_0806EF66:\n"
    "\tcmp r3, #0\n"
    "\tbeq .Ljp_0806EF7A\n"
    "\tadds r0, r3, #0\n"
    "\tadds r1, r2, #0\n"
    "\tldm r1!, {r4, r5, r7}\n"
    "\tstm r0!, {r4, r5, r7}\n"
    "\tldm r1!, {r4, r5, r7}\n"
    "\tstm r0!, {r4, r5, r7}\n"
    "\tldr r1, [r1]\n"
    "\tstr r1, [r0]\n"
    ".Ljp_0806EF7A:\n"
    "\tadds r2, #0x1c\n"
    "\tadds r3, #0x1c\n"
    "\tldr r0, [sp, #0xa8]\n"
    "\tcmp r2, r0\n"
    "\tbne .Ljp_0806EF66\n"
    ".Ljp_0806EF84:\n"
    "\tadds r4, r3, #0\n"
    "\tldr r0, [sp, #0x34]\n"
    "\tcmp r0, #1\n"
    "\tbne .Ljp_0806EFA4\n"
    "\tcmp r4, #0\n"
    "\tbeq .Ljp_0806EFA0\n"
    "\tadds r0, r4, #0\n"
    "\tmov r1, sb\n"
    "\tldm r1!, {r2, r3, r5}\n"
    "\tstm r0!, {r2, r3, r5}\n"
    "\tldm r1!, {r2, r3, r7}\n"
    "\tstm r0!, {r2, r3, r7}\n"
    "\tldr r1, [r1]\n"
    "\tstr r1, [r0]\n"
    ".Ljp_0806EFA0:\n"
    "\tadds r4, #0x1c\n"
    "\tb .Ljp_0806EFCA\n"
    ".Ljp_0806EFA4:\n"
    "\tadds r3, r0, #0\n"
    "\tadds r2, r4, #0\n"
    "\tcmp r3, #0\n"
    "\tbeq .Ljp_0806EFC8\n"
    ".Ljp_0806EFAC:\n"
    "\tcmp r2, #0\n"
    "\tbeq .Ljp_0806EFC0\n"
    "\tadds r0, r2, #0\n"
    "\tmov r1, sb\n"
    "\tldm r1!, {r4, r5, r7}\n"
    "\tstm r0!, {r4, r5, r7}\n"
    "\tldm r1!, {r4, r5, r7}\n"
    "\tstm r0!, {r4, r5, r7}\n"
    "\tldr r1, [r1]\n"
    "\tstr r1, [r0]\n"
    ".Ljp_0806EFC0:\n"
    "\tsubs r3, #1\n"
    "\tadds r2, #0x1c\n"
    "\tcmp r3, #0\n"
    "\tbne .Ljp_0806EFAC\n"
    ".Ljp_0806EFC8:\n"
    "\tadds r4, r2, #0\n"
    ".Ljp_0806EFCA:\n"
    "\tldr r3, [r6, #4]\n"
    "\tldr r1, [r6]\n"
    "\tadds r0, r1, #0\n"
    "\tcmp r1, r3\n"
    "\tbeq .Ljp_0806EFDA\n"
    ".Ljp_0806EFD4:\n"
    "\tadds r0, #0x1c\n"
    "\tcmp r0, r3\n"
    "\tbne .Ljp_0806EFD4\n"
    ".Ljp_0806EFDA:\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_0806EFE4\n"
    "\tadds r0, r1, #0\n"
    "\tbl free\n"
    ".Ljp_0806EFE4:\n"
    "\tmov r1, sl\n"
    "\tmov r2, r8\n"
    "\tsubs r0, r1, r2\n"
    "\tlsls r0, r0, #2\n"
    "\tldr r3, [sp, #0xac]\n"
    "\tadds r0, r0, r3\n"
    "\tstr r3, [r6]\n"
    "\tbl .Lfarm_map_insert_commit\n"
    ".Ljp_0806EFF6:\n"
    "\tadds r5, r7, #0\n"
    "\tadds r5, #0xe0\n"
    "\tstr r2, [sp, #0x38]\n"
    "\tcmp r2, #0x10\n"
    "\tbls .Ljp_0806F004\n"
    "\tbl .Ljp_0806F7EE\n"
    ".Ljp_0806F004:\n"
    "\tlsls r0, r2, #2\n"
    "\tldr r1, .Ljp_0806F010\n"
    "\tadds r0, r0, r1\n"
    "\tldr r0, [r0]\n"
    "\tmov pc, r0\n"
    "\t.align 2, 0\n"
    ".Ljp_0806F010: .word .Ljp_0806F014\n"
    ".Ljp_0806F014: .word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F16A\n"
    "\t.word .Ljp_0806F16A\n"
    "\t.word .Ljp_0806F0E6\n"
    "\t.word .Ljp_0806F0E6\n"
    "\t.word .Ljp_0806F16A\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    "\t.word .Ljp_0806F058\n"
    ".Ljp_0806F058:\n"
    "\tadd r4, sp, #0x38\n"
    "\tmov sb, r4\n"
    "\tldr r4, [r5, #4]\n"
    "\tldr r0, [r5, #0xc]\n"
    "\tadds r1, r4, #0\n"
    "\tcmp r1, r0\n"
    "\tbeq .Ljp_0806F070\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F06C\n"
    "\tb .Ljp_0806F64C\n"
    ".Ljp_0806F06C:\n"
    "\tldr r0, [sp, #0x38]\n"
    "\tb .Ljp_0806F64A\n"
    ".Ljp_0806F070:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x40]\n"
    "\tldr r0, [r5]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tstr r4, [sp, #0x3c]\n"
    "\tadd r1, sp, #0x40\n"
    "\tadd r0, sp, #0x3c\n"
    "\tcmp r4, #1\n"
    "\tbhs .Ljp_0806F088\n"
    "\tadds r0, r1, #0\n"
    ".Ljp_0806F088:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r4, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F0A6\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F0AA\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F0AA\n"
    ".Ljp_0806F0A6:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F0AA:\n"
    "\tadds r6, r0, #0\n"
    "\tldr r1, [r5]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F0BE\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F0C0\n"
    ".Ljp_0806F0BE:\n"
    "\tadds r0, r6, #0\n"
    ".Ljp_0806F0C0:\n"
    "\tadds r4, r0, #0\n"
    "\tldr r1, [sp, #0x40]\n"
    "\tldr r2, [r5]\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_0806F0D6\n"
    ".Ljp_0806F0CA:\n"
    "\tmov r7, sb\n"
    "\tldr r0, [r7]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F0CA\n"
    ".Ljp_0806F0D6:\n"
    "\tcmp r2, #0\n"
    "\tbeq .Ljp_0806F0E0\n"
    "\tadds r0, r2, #0\n"
    "\tbl free\n"
    ".Ljp_0806F0E0:\n"
    "\tmov r1, r8\n"
    "\tadds r0, r1, r6\n"
    "\tb .Ljp_0806F6CC\n"
    ".Ljp_0806F0E6:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x10\n"
    "\tadd r2, sp, #0x38\n"
    "\tmov sb, r2\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbeq .Ljp_0806F100\n"
    "\tcmp r4, #0\n"
    "\tbne .Ljp_0806F0FC\n"
    "\tb .Ljp_0806F766\n"
    ".Ljp_0806F0FC:\n"
    "\tldr r0, [sp, #0x38]\n"
    "\tb .Ljp_0806F764\n"
    ".Ljp_0806F100:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x48]\n"
    "\tldr r0, [r5, #0x10]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r1, r0, #2\n"
    "\tstr r1, [sp, #0x44]\n"
    "\tadd r2, sp, #0x48\n"
    "\tadd r0, sp, #0x44\n"
    "\tcmp r1, #1\n"
    "\tbhs .Ljp_0806F118\n"
    "\tadds r0, r2, #0\n"
    ".Ljp_0806F118:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r1, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F136\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F13A\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F13A\n"
    ".Ljp_0806F136:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F13A:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F14E\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F150\n"
    ".Ljp_0806F14E:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F150:\n"
    "\tadds r4, r0, #0\n"
    "\tldr r1, [sp, #0x48]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F15C\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F15C:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F15C\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F16A:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x20\n"
    "\tadd r0, sp, #0x38\n"
    "\tmov sb, r0\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbeq .Ljp_0806F184\n"
    "\tcmp r4, #0\n"
    "\tbne .Ljp_0806F180\n"
    "\tb .Ljp_0806F766\n"
    ".Ljp_0806F180:\n"
    "\tldr r0, [sp, #0x38]\n"
    "\tb .Ljp_0806F764\n"
    ".Ljp_0806F184:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x50]\n"
    "\tldr r0, [r5, #0x20]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r1, r0, #2\n"
    "\tstr r1, [sp, #0x4c]\n"
    "\tadd r2, sp, #0x50\n"
    "\tadd r0, sp, #0x4c\n"
    "\tcmp r1, #1\n"
    "\tbhs .Ljp_0806F19C\n"
    "\tadds r0, r2, #0\n"
    ".Ljp_0806F19C:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r1, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F1BA\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F1BE\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F1BE\n"
    ".Ljp_0806F1BA:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F1BE:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F1D2\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F1D4\n"
    ".Ljp_0806F1D2:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F1D4:\n"
    "\tadds r4, r0, #0\n"
    "\tldr r1, [sp, #0x50]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F1E0\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F1E0:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F1E0\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F1EE:\n"
    "\tmovs r0, #0x88\n"
    "\tlsls r0, r0, #1\n"
    "\tadds r5, r7, r0\n"
    "\tstr r2, [sp, #0x54]\n"
    "\tcmp r2, #0x10\n"
    "\tbls .Ljp_0806F1FC\n"
    "\tb .Ljp_0806F7EE\n"
    ".Ljp_0806F1FC:\n"
    "\tlsls r0, r2, #2\n"
    "\tldr r1, .Ljp_0806F208\n"
    "\tadds r0, r0, r1\n"
    "\tldr r0, [r0]\n"
    "\tmov pc, r0\n"
    "\t.align 2, 0\n"
    ".Ljp_0806F208: .word .Ljp_0806F20C\n"
    ".Ljp_0806F20C: .word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F356\n"
    "\t.word .Ljp_0806F356\n"
    "\t.word .Ljp_0806F2D2\n"
    "\t.word .Ljp_0806F2D2\n"
    "\t.word .Ljp_0806F356\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    "\t.word .Ljp_0806F250\n"
    ".Ljp_0806F250:\n"
    "\tadd r1, sp, #0x54\n"
    "\tmov sb, r1\n"
    "\tldr r4, [r5, #4]\n"
    "\tldr r0, [r5, #0xc]\n"
    "\tadds r1, r4, #0\n"
    "\tcmp r1, r0\n"
    "\tbeq .Ljp_0806F268\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F264\n"
    "\tb .Ljp_0806F64C\n"
    ".Ljp_0806F264:\n"
    "\tldr r0, [sp, #0x54]\n"
    "\tb .Ljp_0806F64A\n"
    ".Ljp_0806F268:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x5c]\n"
    "\tldr r0, [r5]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tstr r4, [sp, #0x58]\n"
    "\tadd r1, sp, #0x5c\n"
    "\tadd r0, sp, #0x58\n"
    "\tcmp r4, #1\n"
    "\tbhs .Ljp_0806F280\n"
    "\tadds r0, r1, #0\n"
    ".Ljp_0806F280:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r4, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F29E\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F2A2\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F2A2\n"
    ".Ljp_0806F29E:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F2A2:\n"
    "\tadds r6, r0, #0\n"
    "\tldr r1, [r5]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F2B6\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F2B8\n"
    ".Ljp_0806F2B6:\n"
    "\tadds r0, r6, #0\n"
    ".Ljp_0806F2B8:\n"
    "\tadds r4, r0, #0\n"
    "\tldr r1, [sp, #0x5c]\n"
    "\tldr r2, [r5]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F2C4\n"
    "\tb .Ljp_0806F6BE\n"
    ".Ljp_0806F2C4:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F2C4\n"
    "\tb .Ljp_0806F6BE\n"
    ".Ljp_0806F2D2:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x10\n"
    "\tadd r0, sp, #0x54\n"
    "\tmov sb, r0\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbeq .Ljp_0806F2EC\n"
    "\tcmp r4, #0\n"
    "\tbne .Ljp_0806F2E8\n"
    "\tb .Ljp_0806F766\n"
    ".Ljp_0806F2E8:\n"
    "\tldr r0, [sp, #0x54]\n"
    "\tb .Ljp_0806F764\n"
    ".Ljp_0806F2EC:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x64]\n"
    "\tldr r0, [r5, #0x10]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r1, r0, #2\n"
    "\tstr r1, [sp, #0x60]\n"
    "\tadd r2, sp, #0x64\n"
    "\tadd r0, sp, #0x60\n"
    "\tcmp r1, #1\n"
    "\tbhs .Ljp_0806F304\n"
    "\tadds r0, r2, #0\n"
    ".Ljp_0806F304:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r1, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F322\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F326\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F326\n"
    ".Ljp_0806F322:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F326:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F33A\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F33C\n"
    ".Ljp_0806F33A:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F33C:\n"
    "\tadds r4, r0, #0\n"
    "\tldr r1, [sp, #0x64]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F348\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F348:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F348\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F356:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x20\n"
    "\tadd r0, sp, #0x54\n"
    "\tmov sb, r0\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbeq .Ljp_0806F370\n"
    "\tcmp r4, #0\n"
    "\tbne .Ljp_0806F36C\n"
    "\tb .Ljp_0806F766\n"
    ".Ljp_0806F36C:\n"
    "\tldr r0, [sp, #0x54]\n"
    "\tb .Ljp_0806F764\n"
    ".Ljp_0806F370:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x6c]\n"
    "\tldr r0, [r5, #0x20]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r1, r0, #2\n"
    "\tstr r1, [sp, #0x68]\n"
    "\tadd r2, sp, #0x6c\n"
    "\tadd r0, sp, #0x68\n"
    "\tcmp r1, #1\n"
    "\tbhs .Ljp_0806F388\n"
    "\tadds r0, r2, #0\n"
    ".Ljp_0806F388:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r1, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F3A6\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F3AA\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F3AA\n"
    ".Ljp_0806F3A6:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F3AA:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F3BE\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F3C0\n"
    ".Ljp_0806F3BE:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F3C0:\n"
    "\tadds r4, r0, #0\n"
    "\tldr r1, [sp, #0x6c]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F3CC\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F3CC:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F3CC\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F3DA:\n"
    "\tmovs r0, #0xa0\n"
    "\tlsls r0, r0, #1\n"
    "\tadds r5, r7, r0\n"
    "\tstr r2, [sp, #0x70]\n"
    "\tcmp r2, #0x10\n"
    "\tbls .Ljp_0806F3E8\n"
    "\tb .Ljp_0806F7EE\n"
    ".Ljp_0806F3E8:\n"
    "\tlsls r0, r2, #2\n"
    "\tldr r1, .Ljp_0806F3F4\n"
    "\tadds r0, r0, r1\n"
    "\tldr r0, [r0]\n"
    "\tmov pc, r0\n"
    "\t.align 2, 0\n"
    ".Ljp_0806F3F4: .word .Ljp_0806F3F8\n"
    ".Ljp_0806F3F8: .word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F548\n"
    "\t.word .Ljp_0806F548\n"
    "\t.word .Ljp_0806F4BE\n"
    "\t.word .Ljp_0806F4BE\n"
    "\t.word .Ljp_0806F548\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    "\t.word .Ljp_0806F43C\n"
    ".Ljp_0806F43C:\n"
    "\tadd r1, sp, #0x70\n"
    "\tmov sb, r1\n"
    "\tldr r4, [r5, #4]\n"
    "\tldr r0, [r5, #0xc]\n"
    "\tadds r1, r4, #0\n"
    "\tcmp r1, r0\n"
    "\tbeq .Ljp_0806F454\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F450\n"
    "\tb .Ljp_0806F64C\n"
    ".Ljp_0806F450:\n"
    "\tldr r0, [sp, #0x70]\n"
    "\tb .Ljp_0806F64A\n"
    ".Ljp_0806F454:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tstr r0, [sp, #0x78]\n"
    "\tldr r0, [r5]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tstr r4, [sp, #0x74]\n"
    "\tadd r1, sp, #0x78\n"
    "\tadd r0, sp, #0x74\n"
    "\tcmp r4, #1\n"
    "\tbhs .Ljp_0806F46C\n"
    "\tadds r0, r1, #0\n"
    ".Ljp_0806F46C:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r4, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F48A\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F48E\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F48E\n"
    ".Ljp_0806F48A:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F48E:\n"
    "\tadds r6, r0, #0\n"
    "\tldr r1, [r5]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F4A2\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F4A4\n"
    ".Ljp_0806F4A2:\n"
    "\tadds r0, r6, #0\n"
    ".Ljp_0806F4A4:\n"
    "\tadds r4, r0, #0\n"
    "\tldr r1, [sp, #0x78]\n"
    "\tldr r2, [r5]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F4B0\n"
    "\tb .Ljp_0806F6BE\n"
    ".Ljp_0806F4B0:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F4B0\n"
    "\tb .Ljp_0806F6BE\n"
    ".Ljp_0806F4BE:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x10\n"
    "\tadd r0, sp, #0x70\n"
    "\tmov sb, r0\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbeq .Ljp_0806F4D8\n"
    "\tcmp r4, #0\n"
    "\tbne .Ljp_0806F4D4\n"
    "\tb .Ljp_0806F766\n"
    ".Ljp_0806F4D4:\n"
    "\tldr r0, [sp, #0x70]\n"
    "\tb .Ljp_0806F764\n"
    ".Ljp_0806F4D8:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tadd r1, sp, #0x80\n"
    "\tstr r0, [r1]\n"
    "\tldr r0, [r5, #0x10]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r2, r0, #2\n"
    "\tstr r2, [sp, #0x7c]\n"
    "\tldr r0, [r1]\n"
    "\tadd r3, sp, #0x7c\n"
    "\tmov sl, r1\n"
    "\tcmp r2, r0\n"
    "\tbhs .Ljp_0806F4F4\n"
    "\tmov r3, sl\n"
    ".Ljp_0806F4F4:\n"
    "\tldr r0, [r3]\n"
    "\tadds r0, r2, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F512\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F516\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F516\n"
    ".Ljp_0806F512:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F516:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F52A\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F52C\n"
    ".Ljp_0806F52A:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F52C:\n"
    "\tadds r4, r0, #0\n"
    "\tmov r2, sl\n"
    "\tldr r1, [r2]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F53A\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F53A:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F53A\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F548:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x20\n"
    "\tadd r0, sp, #0x70\n"
    "\tmov sb, r0\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbeq .Ljp_0806F562\n"
    "\tcmp r4, #0\n"
    "\tbne .Ljp_0806F55E\n"
    "\tb .Ljp_0806F766\n"
    ".Ljp_0806F55E:\n"
    "\tldr r0, [sp, #0x70]\n"
    "\tb .Ljp_0806F764\n"
    ".Ljp_0806F562:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tadd r1, sp, #0x88\n"
    "\tstr r0, [r1]\n"
    "\tldr r0, [r5, #0x20]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tadd r0, sp, #0x84\n"
    "\tstr r4, [r0]\n"
    "\tldr r2, [r1]\n"
    "\tmov sl, r1\n"
    "\tcmp r4, r2\n"
    "\tbhs .Ljp_0806F57E\n"
    "\tmov r0, sl\n"
    ".Ljp_0806F57E:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r4, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F59C\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F5A0\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F5A0\n"
    ".Ljp_0806F59C:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F5A0:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F5B4\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F5B6\n"
    ".Ljp_0806F5B4:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F5B6:\n"
    "\tadds r4, r0, #0\n"
    "\tmov r2, sl\n"
    "\tldr r1, [r2]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F5C4\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F5C4:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F5C4\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F5D2:\n"
    "\tmovs r0, #0xb8\n"
    "\tlsls r0, r0, #1\n"
    "\tadds r5, r7, r0\n"
    "\tadd r0, sp, #0x8c\n"
    "\tstr r2, [r0]\n"
    "\tadds r3, r0, #0\n"
    "\tcmp r2, #0x10\n"
    "\tbls .Ljp_0806F5E4\n"
    "\tb .Ljp_0806F7EE\n"
    ".Ljp_0806F5E4:\n"
    "\tlsls r0, r2, #2\n"
    "\tldr r1, .Ljp_0806F5F0\n"
    "\tadds r0, r0, r1\n"
    "\tldr r0, [r0]\n"
    "\tmov pc, r0\n"
    "\t.align 2, 0\n"
    ".Ljp_0806F5F0: .word .Ljp_0806F5F4\n"
    ".Ljp_0806F5F4: .word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F750\n"
    "\t.word .Ljp_0806F750\n"
    "\t.word .Ljp_0806F6D4\n"
    "\t.word .Ljp_0806F6D4\n"
    "\t.word .Ljp_0806F750\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    "\t.word .Ljp_0806F638\n"
    ".Ljp_0806F638:\n"
    "\tmov sb, r3\n"
    "\tldr r4, [r5, #4]\n"
    "\tldr r0, [r5, #0xc]\n"
    "\tadds r1, r4, #0\n"
    "\tcmp r1, r0\n"
    "\tbeq .Ljp_0806F652\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_0806F64C\n"
    "\tldr r0, [r3]\n"
    ".Ljp_0806F64A:\n"
    "\tstr r0, [r1]\n"
    ".Ljp_0806F64C:\n"
    "\tadds r0, r1, #4\n"
    "\tstr r0, [r5, #4]\n"
    "\tb .Ljp_0806F7EE\n"
    ".Ljp_0806F652:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tadd r1, sp, #0x94\n"
    "\tstr r0, [r1]\n"
    "\tldr r0, [r5]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tadd r0, sp, #0x90\n"
    "\tstr r4, [r0]\n"
    "\tldr r2, [r1]\n"
    "\tmov sl, r1\n"
    "\tcmp r4, r2\n"
    "\tbhs .Ljp_0806F66E\n"
    "\tmov r0, sl\n"
    ".Ljp_0806F66E:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r4, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F68C\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F690\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F690\n"
    ".Ljp_0806F68C:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F690:\n"
    "\tadds r6, r0, #0\n"
    "\tldr r1, [r5]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F6A4\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F6A6\n"
    ".Ljp_0806F6A4:\n"
    "\tadds r0, r6, #0\n"
    ".Ljp_0806F6A6:\n"
    "\tadds r4, r0, #0\n"
    "\tmov r2, sl\n"
    "\tldr r1, [r2]\n"
    "\tldr r2, [r5]\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_0806F6BE\n"
    ".Ljp_0806F6B2:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F6B2\n"
    ".Ljp_0806F6BE:\n"
    "\tcmp r2, #0\n"
    "\tbeq .Ljp_0806F6C8\n"
    "\tadds r0, r2, #0\n"
    "\tbl free\n"
    ".Ljp_0806F6C8:\n"
    "\tmov r7, r8\n"
    "\tadds r0, r7, r6\n"
    ".Ljp_0806F6CC:\n"
    "\tstr r6, [r5]\n"
    "\tstr r4, [r5, #4]\n"
    "\tstr r0, [r5, #0xc]\n"
    "\tb .Ljp_0806F7EE\n"
    ".Ljp_0806F6D4:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x10\n"
    "\tmov sb, r3\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbne .Ljp_0806F75E\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tadd r1, sp, #0x9c\n"
    "\tstr r0, [r1]\n"
    "\tldr r0, [r5, #0x10]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tadd r0, sp, #0x98\n"
    "\tstr r4, [r0]\n"
    "\tldr r2, [r1]\n"
    "\tmov sl, r1\n"
    "\tcmp r4, r2\n"
    "\tbhs .Ljp_0806F6FE\n"
    "\tmov r0, sl\n"
    ".Ljp_0806F6FE:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r4, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F71C\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F720\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F720\n"
    ".Ljp_0806F71C:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F720:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F734\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F736\n"
    ".Ljp_0806F734:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F736:\n"
    "\tadds r4, r0, #0\n"
    "\tmov r0, sl\n"
    "\tldr r1, [r0]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_0806F7DA\n"
    ".Ljp_0806F742:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F742\n"
    "\tb .Ljp_0806F7DA\n"
    ".Ljp_0806F750:\n"
    "\tadds r6, r5, #0\n"
    "\tadds r6, #0x20\n"
    "\tmov sb, r3\n"
    "\tldr r4, [r6, #4]\n"
    "\tldr r0, [r6, #0xc]\n"
    "\tcmp r4, r0\n"
    "\tbeq .Ljp_0806F76E\n"
    ".Ljp_0806F75E:\n"
    "\tcmp r4, #0\n"
    "\tbeq .Ljp_0806F766\n"
    "\tldr r0, [r3]\n"
    ".Ljp_0806F764:\n"
    "\tstr r0, [r4]\n"
    ".Ljp_0806F766:\n"
    "\tldr r0, [r6, #4]\n"
    "\tadds r0, #4\n"
    "\tstr r0, [r6, #4]\n"
    "\tb .Ljp_0806F7EE\n"
    ".Ljp_0806F76E:\n"
    "\tadds r7, r4, #0\n"
    "\tmovs r0, #1\n"
    "\tadd r1, sp, #0xa4\n"
    "\tstr r0, [r1]\n"
    "\tldr r0, [r5, #0x20]\n"
    "\tsubs r0, r7, r0\n"
    "\tasrs r4, r0, #2\n"
    "\tadd r0, sp, #0xa0\n"
    "\tstr r4, [r0]\n"
    "\tldr r2, [r1]\n"
    "\tmov sl, r1\n"
    "\tcmp r4, r2\n"
    "\tbhs .Ljp_0806F78A\n"
    "\tmov r0, sl\n"
    ".Ljp_0806F78A:\n"
    "\tldr r0, [r0]\n"
    "\tadds r0, r4, r0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_0806F7A8\n"
    "\tlsls r4, r0, #2\n"
    "\tadds r0, r4, #0\n"
    "\tbl malloc\n"
    "\tmov r8, r4\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0806F7AC\n"
    "\tmov r0, r8\n"
    "\tbl RetryMemoryAllocation\n"
    "\tb .Ljp_0806F7AC\n"
    ".Ljp_0806F7A8:\n"
    "\tmovs r0, #0\n"
    "\tmov r8, r0\n"
    ".Ljp_0806F7AC:\n"
    "\tadds r5, r0, #0\n"
    "\tldr r1, [r6]\n"
    "\tcmp r7, r1\n"
    "\tbeq .Ljp_0806F7C0\n"
    "\tsubs r4, r7, r1\n"
    "\tadds r2, r4, #0\n"
    "\tbl memmove\n"
    "\tadds r0, r0, r4\n"
    "\tb .Ljp_0806F7C2\n"
    ".Ljp_0806F7C0:\n"
    "\tadds r0, r5, #0\n"
    ".Ljp_0806F7C2:\n"
    "\tadds r4, r0, #0\n"
    "\tmov r0, sl\n"
    "\tldr r1, [r0]\n"
    "\tldr r2, [r6]\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_0806F7DA\n"
    ".Ljp_0806F7CE:\n"
    "\tmov r3, sb\n"
    "\tldr r0, [r3]\n"
    "\tstm r4!, {r0}\n"
    "\tsubs r1, #1\n"
    "\tcmp r1, #0\n"
    "\tbne .Ljp_0806F7CE\n"
    ".Ljp_0806F7DA:\n"
    "\tcmp r2, #0\n"
    "\tbeq .Ljp_0806F7E4\n"
    "\tadds r0, r2, #0\n"
    "\tbl free\n"
    ".Ljp_0806F7E4:\n"
    "\tmov r7, r8\n"
    "\tadds r0, r7, r5\n"
    "\tstr r5, [r6]\n"
    ".Lfarm_map_insert_commit:\n"
    "\tstr r4, [r6, #4]\n"
    "\tstr r0, [r6, #0xc]\n"
    ".Ljp_0806F7EE:\n"
    "\tadd sp, #0xb0\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r0}\n"
    "\tbx r0\n"
    "\t.align 2, 0\n"
);

static inline void SetFarmMapMarkerStorage(FarmMapScreenMarkers & markers,
    FarmMapScreenMarker * first, FarmMapScreenMarker * last, FarmMapScreenMarker * capacity_end)
{
    markers.first = first;
    markers.last = last;
    markers.capacity_end = capacity_end;
}

static inline void * AllocateMarkerBytes(size_t bytes)
{
    void * storage = malloc(bytes);
    if (storage == nullptr)
        storage = RetryMemoryAllocation(bytes);
    return storage;
}

template<class T>
static inline T * AllocateFarmMarkers(u32 count)
{
    return count == 0 ? nullptr : static_cast<T *>(AllocateMarkerBytes(count * sizeof(T)));
}

template<class T>
static inline void FreeFarmMarkers(T * first, size_t count)
{
    if (first != nullptr)
        free(first);
}

static inline FarmMapScreenMarker * CopyFarmMapMarkers(FarmMapScreenMarker * first,
    FarmMapScreenMarker * last, FarmMapScreenMarker * output)
{
    for (; first != last; ++first, ++output)
        std::construct(output, *first);
    return output;
}

static inline void GrowFarmMapMarker(FarmMapScreenMarkers & markers, FarmMapScreenMarker * old_end,
    u32 count, FarmMapScreenMarker const & marker)
{
    u32 old_size = old_end - markers.first;
    u32 new_size = old_size + max_ref_inl(old_size, count);
    FarmMapScreenMarker * replacement = AllocateFarmMarkers<FarmMapScreenMarker>(new_size);
    FarmMapScreenMarker * end = replacement;
    end = CopyFarmMapMarkers(markers.first, old_end, end);
    if (count == 1) {
        std::construct(end, marker);
        ++end;
    } else {
        end = std::uninitialized_fill_n(end, count, marker);
    }
    std::destroy(markers.first, markers.last);
    // Keep the allocator capacity argument to preserve the spill order across rows.
    FreeFarmMarkers(markers.first, markers.capacity_end - markers.first);
    SetFarmMapMarkerStorage(markers, replacement, end, replacement + new_size);
}

static inline void AppendFarmMapMarker(FarmMapScreenMarkers & markers, FarmMapScreenMarker const & marker)
{
    if (markers.last != markers.capacity_end) {
        std::construct(markers.last, marker);
        ++markers.last;
    } else {
        // Growth reloads the insertion point after the capacity check.
        GrowFarmMapMarker(markers, static_cast<volatile FarmMapScreenMarkers &>(markers).last,
            1, marker);
    }
}

struct FarmMapMarkerStorage
{
    // Word-aligned storage keeps the marker before its borrowed handle on the stack.
    u32 entry[sizeof(FarmMapScreenMarker) / sizeof(u32)];
    u32 handle[sizeof(IndexedResourceHandle) / sizeof(u32)];

    IndexedResourceHandle * Resource()
    {
        return reinterpret_cast<IndexedResourceHandle *>(handle);
    }

    FarmMapScreenMarker * Marker()
    {
        return reinterpret_cast<FarmMapScreenMarker *>(entry);
    }
};

static inline void ConstructIndoorMarker(FarmMapScreenCore & core, FarmMapMarkerStorage & storage,
    i32 x, i32 y, u32 const * current)
{
    // Initializing the entry index separately preserves the spill order across rows.
    u32 id = 0;
    id = *current;
    IndexedResourceProvider * archive = &core.marker_archive;
    i32 step = 256;
    new (storage.Resource()) IndexedResourceHandle(archive, id, step);
    new (storage.Marker()) FarmMapScreenMarker(x, y, *storage.Resource());
}

void FarmMapScreenCore::AddIndoorMarkers(u32 index)
{
    // Only nonempty rows advance y. All rows reuse the same marker and handle.
    FarmMapMarkerStorage storage;
    FarmMapScreenIndoorMarkerOrigin const & origin = gFarmMapScreenIndoorMarkerOrigins[index];
    i32 y = origin.y;

    FarmMapScreenIndoorMarkers const & rows = indoor_markers[index];
    FarmMapScreenIndoorMarkerRow const & first = rows.row_00;
    u32 const * current;
    u32 const * end;

    if (!first.Empty()) {
        i32 x = 0; // Retain the row cursor initialization for register allocation.
        x = origin.x;
        current = first.Begin();
        end = first.End();
        do {
            i32 horizontal_spacing = 4;
            ConstructIndoorMarker(*this, storage, x, y, current);
            AppendFarmMapMarker(markers, *storage.Marker());
            x += horizontal_spacing;
            ++current;
        } while (current != end);
        y += 12;
    }

    if (!rows.row_10.Empty()) {
        i32 x = 0; // Retain the row cursor initialization for register allocation.
        x = origin.x;
        current = rows.row_10.Begin();
        end = rows.row_10.End();
        do {
            i32 horizontal_spacing = 4;
            ConstructIndoorMarker(*this, storage, x, y, current);
            AppendFarmMapMarker(markers, *storage.Marker());
            x += horizontal_spacing;
            ++current;
        } while (current != end);
        y += 12;
    }

    if (!rows.row_20.Empty()) {
        i32 x = 0; // Retain the row cursor initialization for register allocation.
        x = origin.x;
        current = rows.row_20.Begin();
        end = rows.row_20.End();
        do {
            i32 horizontal_spacing = 4;
            ConstructIndoorMarker(*this, storage, x, y, current);
            AppendFarmMapMarker(markers, *storage.Marker());
            x += horizontal_spacing;
            ++current;
        } while (current != end);
        y += 12; // Keep the same cursor update on the last row for register allocation.
    }
}

void FarmMapScreenCore::SetTilemapPalette(u32 first_screen, u32 left, u32 row,
    u32 width, u32 height, u32 palette)
{
    // Keep the palette mask as a halfword object for the original agbcp codegen.
    u16 palette_field[1];
    *palette_field = 0xf000u;
    u32 right = left + width;
    u32 bottom = height + row;
    if (row < bottom) {
        do {
            u32 palette_bits = (u16)(palette << 12) & *palette_field;
            u32 column = left;
            u32 following_row = row + 1;
            if (column < right) {
                u32 row_block = (row >> 5) * 2;
                row &= 31;
                // This empty block changes the row-offset register, not the VRAM accesses.
                do {} while (0);
                u32 row_address = reinterpret_cast<u32>(BG_SCREEN_BLOCKS[0]) + (row << 6);
                u32 tile_flags = 0xfff;
                do {
                    u32 low_column;
                    u16 *entry = reinterpret_cast<u16 *>(
                        ((first_screen + (row_block + (column >> 5))) << 11) + row_address
                        + (low_column = ((column & 31) << 1)));
                    // Keep the device access visible to agbcp; these constraints emit no instructions.
                    __asm__ volatile ("" : "+m"(*entry));
                    u32 entry_bits = *entry;
                    entry_bits &= tile_flags;
                    entry_bits |= palette_bits;
                    *entry = (u16)entry_bits;
                    __asm__ volatile ("" : "+m"(*entry));
                    ++column;
                } while (column < right);
            }
            row = following_row;
        } while (row < bottom);
    }
}




void FarmMapScreenCore::RenderMarkers()
{
    FarmMapScreenMarkers const & entries = markers;
    FarmMapScreenMarker * marker = entries.first;
    FarmMapScreenMarker * end = entries.last;
    for (; marker != end; ++marker) {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
        DrawResourceSprite(&renderer, buffer, marker->resource.GetGroupData(),
            marker->x - scroll_x / 256, marker->y - scroll_y / 256);
    }
}

static inline void AddFarmMapLocation(FarmMapScreenCore * map, Location location, u32 entry)
{
    map->AddLocationMarker(location.GetMap(), location.GetX(), location.GetY(), entry);
}

static inline void AddFarmMapActor(FarmMapScreenCore * map, Actor const & actor, u32 entry)
{
    AddFarmMapLocation(map, actor.GetLocation(), entry);
}

inline FarmMapScreenCore::FarmMapScreenCore(GameStateSaveImage * image, SceneTransitionOwner next)
    : save(image), continuation(next), scroll_y(0), scroll_x(0),
      arrow_archive(gUiNavigationArrowArchive),
      up_arrow(&arrow_archive, 0, 0x100), down_arrow(&arrow_archive, 1, 0x100),
      right_arrow(&arrow_archive, 2, 0x100), left_arrow(&arrow_archive, 3, 0x100),
      marker_archive(gFarmStatusMapIndexedResourceArchive)
{
    u32 count = arrow_archive.group_descriptor_count;
    for (u32 index = 0; index < count; ++index) {
        IndexedResourceGroupResult group = arrow_archive.IndexedResourceArchive::GetGroupData(index);
        LoadResourceSprite(&renderer, &group);
    }
    count = marker_archive.group_descriptor_count;
    for (u32 index = 0; index < count; ++index) {
        IndexedResourceGroupResult group = marker_archive.IndexedResourceArchive::GetGroupData(index);
        LoadResourceSprite(&renderer, &group);
    }

    Farmer & player = save->farmer;
    AddFarmMapLocation(this, player.GetLocation(), 0);
    if (!save->event_state.frisbee_tournament_player_dog_entry_selected)
        AddFarmMapActor(this, save->dog, 1);

    Horse * horse = save->farm.GetHorse();
    if (horse != nullptr
        && !save->event_state.festival_horse_race_player_entry_selected
        && !save->event_state.fall_festival_horse_race_player_entry_selected)
        AddFarmMapActor(this, *horse, 4);

    if (player.HasShippingBasket()
        && (IsHeldItemEmpty(&player.held_item) || player.held_item.GetKind() != HeldItem::KIND_BASKET))
        AddFarmMapLocation(this, save->shipping_basket.GetLocation(), 3);

    if (player.HasDogBall()
        && (IsHeldItemEmpty(&player.held_item)
            || player.held_item.GetKind() != HeldItem::KIND_ARTICLE
            || player.held_item.GetArticle().GetId() != ITEM_ARTICLE_BALL)
        && static_cast<i32>(player.rucksack.GetFirstSlotWithArticle(ITEM_ARTICLE_BALL)) < 0) {
        Shelf * shelf = save->farm.farm_house.GetShelf();
        if (shelf == nullptr || static_cast<i32>(shelf->GetFirstSlotWith(ITEM_ARTICLE_BALL)) < 0)
            AddFarmMapLocation(this, save->ball_location, 2);
        else
            AddLocationMarker(MAP_FARMHOUSE, 0, 0, 2);
    }

    AddFarmMapLocation(this, save->npcs.staid.GetLocation(), 14);
    AddFarmMapLocation(this, save->npcs.nappy.GetLocation(), 11);
    AddFarmMapLocation(this, save->npcs.bold.GetLocation(), 15);
    AddFarmMapLocation(this, save->npcs.chef.GetLocation(), 10);
    AddFarmMapLocation(this, save->npcs.aqua.GetLocation(), 16);
    AddFarmMapLocation(this, save->npcs.hoggy.GetLocation(), 13);
    AddFarmMapLocation(this, save->npcs.timid.GetLocation(), 12);

    Barn const & barn = save->farm.barn;
    u32 capacity = barn.GetCapacity();
    i32 selected = barn.GetContestAnimalIndex();
    for (u32 index = 0; index < capacity; ++index) {
        if (selected >= 0 && index == static_cast<u32>(selected))
            continue;
        u32 entry = 7;
        Animal const * animal = barn.GetCow(index);
        if (animal == nullptr) {
            entry = 8;
            animal = barn.GetSheep(index);
        }
        if (animal != nullptr)
            AddFarmMapActor(this, *animal, entry);
    }

    Coop const & coop = save->farm.coop;
    capacity = coop.GetCapacity();
    selected = coop.GetContestAnimalIndex();
    for (u32 index = 0; index < capacity; ++index) {
        if (selected < 0 || index != static_cast<u32>(selected)) {
            Chicken const * chicken = coop.GetChicken(index);
            if (chicken != nullptr) {
                u32 entry = chicken->GetGrowthStage() == Chicken::STAGE_1 ? 5 : 6;
                AddFarmMapActor(this, *chicken, entry);
            }
        }
        Coop::Egg const * egg = coop.GetEgg(index);
        if (egg != nullptr)
            AddFarmMapLocation(this, egg->location, 9);
    }

    AddFarmMapActor(this, save->wild_dog, 19);
    if (GetCalendarEffectiveSeason(save->clock.calendar) == SEASON_FALL) {
        FieldItemState const & items = save->field_items;
        for (u32 index = FIELD_ITEM_RECORD_FALL_APPLES_BEGIN;
            index < FIELD_ITEM_RECORD_FALL_APPLES_END; ++index) {
            if (items.IsAvailable(index, SEASON_FALL)) {
                FieldItemInstance item = items.GetRecord(index);
                AddLocationMarker(item.map, item.x + 8, item.y + 8, 17);
            }
        }
    }
    if (save->farm.HasBeehiveHoney())
        AddLocationMarker(MAP_FARM, 0x88, 0x168, 18);
    for (u32 building = 0; building < ARRAY_COUNT(indoor_markers); ++building)
        AddIndoorMarkers(building);
}

asm_unified(
    ".text\n"
    "thumb_func_start __18FarmMapScreenSceneP18GameStateSaveImageG20SceneTransitionOwner\n"
    "__18FarmMapScreenSceneP18GameStateSaveImageG20SceneTransitionOwner:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, r9\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #72\n"
    "    str r0, [sp, #48]\n"
    "    adds r4, r1, #0\n"
    "    str r2, [sp, #52]\n"
    "    ldr r0, .Lscalar_6_11\n"
    "    ldr r1, [sp, #48]\n"
    "    str r0, [r1, #0]\n"
    "    movs r0, #208\n"
    "    lsls r0, r0, #1\n"
    "    bl __builtin_new\n"
    "    ldr r2, [sp, #52]\n"
    "    ldr r1, [r2, #0]\n"
    "    movs r5, #0\n"
    "    str r5, [r2, #0]\n"
    "    str r1, [sp, #4]\n"
    "    adds r7, r0, #0\n"
    "    bl __15HardwareContext\n"
    "    ldr r0, .Lscalar_6_12\n"
    "    str r0, [r7, #4]\n"
    "    str r4, [r7, #8]\n"
    "    ldr r0, [sp, #4]\n"
    "    str r5, [sp, #4]\n"
    "    str r0, [r7, #12]\n"
    "    str r5, [r7, #16]\n"
    "    str r5, [r7, #20]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #24\n"
    "    bl __22ResourceSpriteRenderer\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #32\n"
    "    ldr r1, .Lscalar_6_13\n"
    "    adds r0, r4, #0\n"
    "    bl __22IndexedResourceArchivePCUc\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #80\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0\n"
    "    movs r3, #128\n"
    "    lsls r3, r3, #1\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #100\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #1\n"
    "    movs r3, #128\n"
    "    lsls r3, r3, #1\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #120\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #2\n"
    "    movs r3, #128\n"
    "    lsls r3, r3, #1\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #140\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #3\n"
    "    movs r3, #128\n"
    "    lsls r3, r3, #1\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #160\n"
    "    ldr r1, .Lscalar_6_14\n"
    "    bl __22IndexedResourceArchivePCUc\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #208\n"
    "    str r5, [r0, #0]\n"
    "    str r5, [r0, #4]\n"
    "    adds r0, #8\n"
    "    str r5, [r0, #4]\n"
    "    adds r4, #192\n"
    "    movs r5, #3\n"
    "    add r6, sp, #12\n"
    "    movs r3, #1\n"
    "    negs r3, r3\n"
    "    mov r8, r3\n"
    ".Lscalar_6_0:\n"
    "    adds r0, r4, #0\n"
    "    bl __26FarmMapScreenIndoorMarkers\n"
    "    adds r4, #48\n"
    "    subs r5, #1\n"
    "    cmp r5, r8\n"
    "    bne .Lscalar_6_0\n"
    "    movs r4, #0\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #32\n"
    "    ldrh r5, [r0, #34]\n"
    "    mov r9, r0\n"
    "    movs r0, #160\n"
    "    adds r0, r0, r7\n"
    "    mov r8, r0\n"
    "    cmp r4, r5\n"
    "    bcs .Lscalar_6_2\n"
    ".Lscalar_6_1:\n"
    "    add r0, sp, #12\n"
    "    mov r1, r9\n"
    "    adds r2, r4, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #24\n"
    "    add r1, sp, #12\n"
    "    bl LoadResourceSprite\n"
    "    adds r4, #1\n"
    "    cmp r4, r5\n"
    "    bcc .Lscalar_6_1\n"
    ".Lscalar_6_2:\n"
    "    movs r4, #0\n"
    "    mov r1, r8\n"
    "    ldrh r5, [r1, #34]\n"
    "    cmp r4, r5\n"
    "    bcs .Lscalar_6_4\n"
    ".Lscalar_6_3:\n"
    "    add r0, sp, #12\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #24\n"
    "    add r1, sp, #12\n"
    "    bl LoadResourceSprite\n"
    "    adds r4, #1\n"
    "    cmp r4, r5\n"
    "    bcc .Lscalar_6_3\n"
    ".Lscalar_6_4:\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r2, .Lscalar_6_15\n"
    "    adds r2, r2, r0\n"
    "    mov r8, r2\n"
    "    movs r4, #0\n"
    "    add r0, sp, #20\n"
    "    mov r1, r8\n"
    "    bl GetLocation__C6Farmer\n"
    "    add r0, sp, #12\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ldr r5, .Lscalar_6_16\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    ldr r2, [r7, #8]\n"
    "    ldr r3, .Lscalar_6_17\n"
    "    adds r0, r2, r3\n"
    "    ldrb r1, [r0, #0]\n"
    "    movs r0, #16\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_6_5\n"
    "    movs r4, #1\n"
    "    ldr r0, .Lscalar_6_18\n"
    "    adds r1, r2, r0\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C5Actor\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_5:\n"
    "    ldr r0, [r7, #8]\n"
    "    adds r0, #20\n"
    "    bl GetHorse__4Farm\n"
    "    adds r3, r0, #0\n"
    "    cmp r3, #0\n"
    "    beq .Lscalar_6_6\n"
    "    ldr r2, [r7, #8]\n"
    "    ldr r1, .Lscalar_6_19\n"
    "    adds r0, r2, r1\n"
    "    ldrb r1, [r0, #0]\n"
    "    movs r0, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_6_6\n"
    "    ldr r4, .Lscalar_6_20\n"
    "    adds r0, r2, r4\n"
    "    ldrb r1, [r0, #0]\n"
    "    movs r4, #4\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_6_6\n"
    "    add r0, sp, #20\n"
    "    adds r1, r3, #0\n"
    "    bl GetLocation__C5Actor\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_6:\n"
    "    mov r0, r8\n"
    "    bl HasShippingBasket__C6Farmer\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    beq .Lscalar_6_8\n"
    "    mov r4, r8\n"
    "    adds r4, #84\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_6_7\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #4\n"
    "    beq .Lscalar_6_8\n"
    ".Lscalar_6_7:\n"
    "    movs r5, #3\n"
    "    ldr r1, [r7, #8]\n"
    "    movs r0, #229\n"
    "    lsls r0, r0, #5\n"
    "    adds r1, r1, r0\n"
    "    add r0, sp, #12\n"
    "    bl GetLocation__C22ShippingBasketContents\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ldr r4, .Lscalar_6_16\n"
    "    ands r2, r4\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r4\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r5, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_8:\n"
    "    mov r0, r8\n"
    "    bl HasDogBall__C6Farmer\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    beq .Lscalar_6_23\n"
    "    mov r4, r8\n"
    "    adds r4, #84\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_6_9\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #1\n"
    "    bne .Lscalar_6_9\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #44\n"
    "    strb r1, [r0, #0]\n"
    "    bl GetId__C7Article\n"
    "    cmp r0, #53\n"
    "    beq .Lscalar_6_23\n"
    ".Lscalar_6_9:\n"
    "    mov r0, r8\n"
    "    adds r0, #96\n"
    "    movs r1, #53\n"
    "    bl GetFirstSlotWithArticle__C8RucksackUi\n"
    "    cmp r0, #0\n"
    "    bge .Lscalar_6_23\n"
    "    ldr r0, [r7, #8]\n"
    "    movs r1, #250\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl GetShelf__9FarmHouse\n"
    "    cmp r0, #0\n"
    "    beq .Lscalar_6_10\n"
    "    movs r1, #53\n"
    "    bl GetFirstSlotWith__C5ShelfUi\n"
    "    cmp r0, #0\n"
    "    bge .Lscalar_6_22\n"
    ".Lscalar_6_10:\n"
    "    movs r5, #2\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r2, .Lscalar_6_21\n"
    "    adds r1, r1, r2\n"
    "    add r0, sp, #12\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ldr r4, .Lscalar_6_16\n"
    "    ands r2, r4\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r4\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r5, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    b .Lscalar_6_23\n"
    "    .align 2, 0\n"
    ".Lscalar_6_11: .word __vt_18FarmMapScreenScene\n"
    ".Lscalar_6_12: .word __vt_17FarmMapScreenCore\n"
    ".Lscalar_6_13: .word gUiNavigationArrowArchive\n"
    ".Lscalar_6_14: .word gFarmStatusMapIndexedResourceArchive\n"
    ".Lscalar_6_15: .word 0x00001bd8\n"
    ".Lscalar_6_16: .word 0x000003ff\n"
    ".Lscalar_6_17: .word 0x0000219c\n"
    ".Lscalar_6_18: .word 0x00001c70\n"
    ".Lscalar_6_19: .word 0x0000219a\n"
    ".Lscalar_6_20: .word 0x000021a1\n"
    ".Lscalar_6_21: .word 0x00001ccc\n"
    ".Lscalar_6_22:\n"
    "    movs r0, #2\n"
    "    str r0, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #29\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_23:\n"
    "    movs r4, #14\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r3, .Lscalar_6_35\n"
    "    adds r1, r1, r3\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C3Npc\n"
    "    add r0, sp, #12\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ldr r5, .Lscalar_6_36\n"
    "    mov sl, r5\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    movs r4, #11\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r0, .Lscalar_6_37\n"
    "    adds r1, r1, r0\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C3Npc\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    movs r4, #15\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r2, .Lscalar_6_38\n"
    "    adds r1, r1, r2\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C3Npc\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    movs r4, #10\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r3, .Lscalar_6_39\n"
    "    adds r1, r1, r3\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C3Npc\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    movs r4, #16\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r5, .Lscalar_6_40\n"
    "    adds r1, r1, r5\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C3Npc\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    mov r3, sl\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    mov r5, sl\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    movs r4, #13\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r0, .Lscalar_6_41\n"
    "    adds r1, r1, r0\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C3Npc\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    movs r4, #12\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r2, .Lscalar_6_42\n"
    "    adds r1, r1, r2\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C3Npc\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r4, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    ldr r0, [r7, #8]\n"
    "    movs r3, #190\n"
    "    lsls r3, r3, #3\n"
    "    adds r3, r3, r0\n"
    "    mov r8, r3\n"
    "    mov r0, r8\n"
    "    bl GetCapacity__C4Barn\n"
    "    str r0, [sp, #56]\n"
    "    mov r0, r8\n"
    "    bl GetContestAnimalIndex__C4Barn\n"
    "    mov r9, r0\n"
    "    movs r5, #0\n"
    "    ldr r4, [sp, #56]\n"
    "    cmp r5, r4\n"
    "    bcs .Lscalar_6_28\n"
    "    adds r4, r6, #0\n"
    ".Lscalar_6_24:\n"
    "    mov r0, r9\n"
    "    cmp r0, #0\n"
    "    blt .Lscalar_6_25\n"
    "    cmp r5, r9\n"
    "    beq .Lscalar_6_27\n"
    ".Lscalar_6_25:\n"
    "    movs r1, #7\n"
    "    mov sl, r1\n"
    "    mov r0, r8\n"
    "    adds r1, r5, #0\n"
    "    bl GetCow__C4BarnUi\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .Lscalar_6_26\n"
    "    movs r2, #8\n"
    "    mov sl, r2\n"
    "    mov r0, r8\n"
    "    adds r1, r5, #0\n"
    "    bl GetSheep__C4BarnUi\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .Lscalar_6_27\n"
    ".Lscalar_6_26:\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C5Actor\n"
    "    add r0, sp, #12\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r4, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r4, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r4, #2]\n"
    "    ldr r3, .Lscalar_6_36\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    mov ip, r2\n"
    "    ldrb r0, [r4, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r4, #4]\n"
    "    ldr r2, .Lscalar_6_36\n"
    "    ands r3, r2\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    mov r0, sl\n"
    "    str r0, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    mov r2, ip\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_27:\n"
    "    adds r5, #1\n"
    "    ldr r1, [sp, #56]\n"
    "    cmp r5, r1\n"
    "    bcc .Lscalar_6_24\n"
    ".Lscalar_6_28:\n"
    "    ldr r0, [r7, #8]\n"
    "    movs r2, #130\n"
    "    lsls r2, r2, #3\n"
    "    adds r2, r0, r2\n"
    "    str r2, [sp, #60]\n"
    "    adds r0, r2, #0\n"
    "    bl GetCapacity__C4Coop\n"
    "    str r0, [sp, #64]\n"
    "    ldr r0, [sp, #60]\n"
    "    bl GetContestAnimalIndex__C4Coop\n"
    "    str r0, [sp, #68]\n"
    "    movs r3, #0\n"
    "    mov r8, r3\n"
    "    ldr r4, [sp, #64]\n"
    "    cmp r8, r4\n"
    "    bcs .Lscalar_6_34\n"
    "    adds r5, r6, #0\n"
    "    ldr r0, .Lscalar_6_36\n"
    "    mov sl, r0\n"
    ".Lscalar_6_29:\n"
    "    ldr r1, [sp, #68]\n"
    "    cmp r1, #0\n"
    "    blt .Lscalar_6_30\n"
    "    cmp r8, r1\n"
    "    beq .Lscalar_6_32\n"
    ".Lscalar_6_30:\n"
    "    ldr r0, [sp, #60]\n"
    "    mov r1, r8\n"
    "    bl GetChicken__C4CoopUi\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #0\n"
    "    beq .Lscalar_6_32\n"
    "    bl GetGrowthStage__C7Chicken\n"
    "    movs r2, #6\n"
    "    mov r9, r2\n"
    "    cmp r0, #1\n"
    "    bne .Lscalar_6_31\n"
    "    movs r3, #5\n"
    "    mov r9, r3\n"
    ".Lscalar_6_31:\n"
    "    add r0, sp, #20\n"
    "    adds r1, r4, #0\n"
    "    bl GetLocation__C5Actor\n"
    "    add r0, sp, #12\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r5, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r5, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r5, #2]\n"
    "    mov r4, sl\n"
    "    ands r2, r4\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r5, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r5, #4]\n"
    "    ands r3, r4\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    mov r0, r9\n"
    "    str r0, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_32:\n"
    "    ldr r0, [sp, #60]\n"
    "    mov r1, r8\n"
    "    bl GetEgg__C4CoopUi\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .Lscalar_6_33\n"
    "    add r0, sp, #12\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r5, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r5, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r5, #2]\n"
    "    mov r3, sl\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r5, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r5, #4]\n"
    "    mov r4, sl\n"
    "    ands r3, r4\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    movs r0, #9\n"
    "    str r0, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_33:\n"
    "    movs r1, #1\n"
    "    add r8, r1\n"
    "    ldr r2, [sp, #64]\n"
    "    cmp r8, r2\n"
    "    bcc .Lscalar_6_29\n"
    ".Lscalar_6_34:\n"
    "    movs r5, #19\n"
    "    ldr r1, [r7, #8]\n"
    "    ldr r3, .Lscalar_6_43\n"
    "    adds r1, r1, r3\n"
    "    add r0, sp, #20\n"
    "    bl GetLocation__C5Actor\n"
    "    add r0, sp, #12\n"
    "    add r1, sp, #20\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldrh r1, [r6, #0]\n"
    "    lsls r1, r1, #22\n"
    "    lsrs r1, r1, #22\n"
    "    ldrb r0, [r6, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r6, #2]\n"
    "    ldr r4, .Lscalar_6_36\n"
    "    ands r2, r4\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #16\n"
    "    asrs r2, r2, #16\n"
    "    ldrb r0, [r6, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r3, [r6, #4]\n"
    "    ands r3, r4\n"
    "    lsls r3, r3, #6\n"
    "    b .Lscalar_6_44\n"
    "    .align 2, 0\n"
    ".Lscalar_6_35: .word 0x00002010\n"
    ".Lscalar_6_36: .word 0x000003ff\n"
    ".Lscalar_6_37: .word 0x00002034\n"
    ".Lscalar_6_38: .word 0x00002058\n"
    ".Lscalar_6_39: .word 0x0000207c\n"
    ".Lscalar_6_40: .word 0x000020a0\n"
    ".Lscalar_6_41: .word 0x000020c4\n"
    ".Lscalar_6_42: .word 0x000020e8\n"
    ".Lscalar_6_43: .word 0x000034dc\n"
    ".Lscalar_6_44:\n"
    "    orrs r3, r0\n"
    "    lsls r3, r3, #16\n"
    "    asrs r3, r3, #16\n"
    "    str r5, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    "    ldr r0, [r7, #8]\n"
    "    adds r0, #16\n"
    "    bl GetCalendarEffectiveSeason\n"
    "    cmp r0, #2\n"
    "    bne .Lscalar_6_47\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r4, .Lscalar_6_52\n"
    "    adds r4, r4, r0\n"
    "    mov r8, r4\n"
    "    movs r4, #" STRINGIFY(FIELD_ITEM_RECORD_FALL_APPLES_BEGIN) "\n"
    "    adds r5, r6, #0\n"
    ".Lscalar_6_45:\n"
    "    mov r0, r8\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #2\n"
    "    bl IsAvailable__C14FieldItemStateUii\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    beq .Lscalar_6_46\n"
    "    add r0, sp, #12\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl GetRecord__C14FieldItemStateUi\n"
    "    ldr r1, [sp, #16]\n"
    "    movs r0, #8\n"
    "    ldrsh r2, [r5, r0]\n"
    "    adds r2, #8\n"
    "    movs r0, #10\n"
    "    ldrsh r3, [r5, r0]\n"
    "    adds r3, #8\n"
    "    movs r0, #17\n"
    "    str r0, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_46:\n"
    "    adds r4, #1\n"
    "    cmp r4, #(" STRINGIFY(FIELD_ITEM_RECORD_FALL_APPLES_END) " - 1)\n"
    "    bls .Lscalar_6_45\n"
    ".Lscalar_6_47:\n"
    "    ldr r0, [r7, #8]\n"
    "    adds r0, #20\n"
    "    bl HasBeehiveHoney__C4Farm\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    beq .Lscalar_6_48\n"
    "    movs r0, #18\n"
    "    str r0, [sp, #0]\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #2\n"
    "    movs r2, #136\n"
    "    movs r3, #180\n"
    "    lsls r3, r3, #1\n"
    "    bl AddLocationMarker__17FarmMapScreenCoreUiiiUi\n"
    ".Lscalar_6_48:\n"
    "    movs r4, #0\n"
    ".Lscalar_6_49:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r4, #0\n"
    "    bl AddIndoorMarkers__17FarmMapScreenCoreUi\n"
    "    adds r4, #1\n"
    "    cmp r4, #3\n"
    "    bls .Lscalar_6_49\n"
    "    ldr r1, [sp, #4]\n"
    "    cmp r1, #0\n"
    "    beq .Lscalar_6_50\n"
    "    ldr r0, [r1, #0]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Lscalar_6_50:\n"
    "    ldr r1, [sp, #48]\n"
    "    str r7, [r1, #4]\n"
    "    ldr r2, [sp, #52]\n"
    "    ldr r1, [r2, #0]\n"
    "    cmp r1, #0\n"
    "    beq .Lscalar_6_51\n"
    "    ldr r0, [r1, #0]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Lscalar_6_51:\n"
    "    ldr r0, [sp, #48]\n"
    "    add sp, #72\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov r9, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
    ".Lscalar_6_52: .word 0x000034c8\n"
);

FarmMapScreenScene::~FarmMapScreenScene()
{
    delete core;
}

static inline SceneTransitionOwner RunFarmMapSession(FarmMapScreenCore * map)
{
    HardwareDisplayState * display = GetHardwareDisplayState(&map->state);
    HardwareDisplayRegisterValue display_value;
    u16 & staged = display_value.value;
    u16 const dispcnt = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON
        | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP;
    staged = dispcnt;
    asm ("" : : "m"(staged));
    register u16 value asm("r1") = dispcnt;
    // Keep the original order of the halfword writes.
    asm volatile ("strh %1, [%0]"
        :
        : "l"(&display->registers.control.dispcnt), "l"(value)
        : "memory");
    staged = BGCNT_SIZE(3) | BGCNT_SCREENBASE(28) | BGCNT_MOSAIC;
    asm ("" : : "m"(staged));
    display->registers.background_control[3] = staged;
    staged = BGCNT_SIZE(3) | BGCNT_SCREENBASE(24) | BGCNT_MOSAIC;
    asm ("" : : "m"(staged));
    display->registers.background_control[2] = staged;
    staged = BGCNT_SIZE(3) | BGCNT_SCREENBASE(20) | BGCNT_MOSAIC;
    asm ("" : : "m"(staged));
    display->registers.background_control[1] = staged;
    map->LoadGraphics();
    map->FadeIn();

    while (true) {
        UpdateHardwareInput(&map->state);
        if (static_cast<u8>(GetHardwarePressedKeys(&map->state)) & B_BUTTON)
            break;

        HardwareKeySnapshot held;
        u32 bits = GetHardwareHeldKeys(&map->state);
        held.value = bits;
        i32 dx = 0;
        i32 dy = 0;
        u32 diagonal = 0;
        u32 down = bits << 24;
        u32 up = bits << 25;
        if ((down >> 31) != (up >> 31)) {
            u32 left = bits << 26;
            u32 right = bits << 27;
            diagonal = (left >> 31) ^ (right >> 31);
        }
        i32 speed = diagonal ? 724 : 1024;
        u8 const * buttons = held.bytes;
        u8 const & shoulder = buttons[1];
        if (shoulder & (R_BUTTON >> 8))
            speed *= 2;
        if (shoulder & (L_BUTTON >> 8))
            speed /= 2;
        if (buttons[0] & DPAD_DOWN)
            dy = speed;
        if (buttons[0] & DPAD_UP)
            dy -= speed;
        if (buttons[0] & DPAD_LEFT)
            dx = -speed;
        if (buttons[0] & DPAD_RIGHT)
            dx += speed;
        map->ScrollAndDrawArrows(dx, dy);

        FarmMapScreenMarkers const & markers = map->markers;
        FarmMapScreenMarker * first = markers.first;
        FarmMapScreenMarker * last = markers.last;
        for (; first != last; ++first)
            UpdateIndexedResourceHandle(&first->resource);
        if (!held.buttons.a)
            map->RenderMarkers();
        UpdateHardwareFrame(map);
    }

    map->FadeOut();
    return map->continuation;
}

SceneTransitionOwner FarmMapScreenScene::Run()
{
    return RunFarmMapSession(core);
}

FarmMapScreenIndoorMarkerOrigin const gFarmMapScreenIndoorMarkerOrigins[] = {
    { 0x0078, 0x0010 },
    { 0x0048, 0x00D8 },
    { 0x00F8, 0x0010 },
    { 0x0178, 0x0010 },
};

u16 const gFarmMapScreenTileLookup[] = {
    0xF1E0, 0xF1E1, 0xE1E2, 0xC1E3, 0xE1E4, 0xC200, 0xF201,
    0xD204, 0xC202, 0xF203, 0xE220, 0xD223, 0xD221, 0xE224,
    0xE222, 0xF1E5, 0xE205, 0xC225, 0xC226, 0xF1E6, 0xB188,
    0xB185, 0xA180, 0xA184, 0xA181, 0xA182, 0xA183, 0xA1A4,
    0xA1A5, 0xA1C4, 0xA1C5, 0xA1A0, 0xA1A1, 0xA1C0, 0xA1C1,
    0xA1A2, 0xA1A3, 0xA1C2, 0xA1C3, 0x0000,
};

FarmMapScreenBuildingPreview const gFarmMapScreenFarmHousePreviews[] = {
    // The original ROM stores separate primary and alternate tiles even when their contents match.
    { { gFarmMapHouseLevel0PrimaryTilemap, gFarmMapHouseLevel0AlternateTilemap }, 0x000D, 0x0001, 0x04, 0x06, 0x0000 },
    { { gFarmMapHouseLevel1PrimaryTilemap, gFarmMapHouseLevel1AlternateTilemap }, 0x0009, 0x0001, 0x08, 0x06, 0x0000 },
    { { gFarmMapHouseLevel2PrimaryTilemap, gFarmMapHouseLevel2AlternateTilemap }, 0x0005, 0x0001, 0x0C, 0x07, 0x0000 },
};

FarmMapScreenBuildingPreview const gFarmMapScreenCoopPreviews[] = {
    { { gFarmMapCoopLevel0PrimaryTilemap, gFarmMapCoopLevel0AlternateTilemap }, 0x0007, 0x001A, 0x04, 0x06, 0x0000 },
    { { gFarmMapCoopLevel1PrimaryTilemap, gFarmMapCoopLevel1AlternateTilemap }, 0x0007, 0x001A, 0x08, 0x06, 0x0000 },
};

FarmMapScreenBuildingPreview const gFarmMapScreenBarnPreviews[] = {
    { { gFarmMapBarnLevel0PrimaryTilemap, gFarmMapBarnLevel0AlternateTilemap }, 0x001D, 0x0001, 0x06, 0x07, 0x0000 },
    { { gFarmMapBarnLevel1PrimaryTilemap, gFarmMapBarnLevel1AlternateTilemap }, 0x001D, 0x0001, 0x0B, 0x07, 0x0000 },
};

u8 const gFarmMapScreenDoghouseStylePalettes[] ALIGN(1) = {
    0x05, 0x06, 0x05,
};

u8 const gFarmMapScreenMailboxStylePalettes[] ALIGN(1) = {
    0x05, 0x06, 0x08,
    0x05, 0x01, 0x01,
    0x00, 0x00, 0x00,
};
