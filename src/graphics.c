#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#include "graphics/common/navigation_arrow/navigation_arrow.c"

const u8 gFarmMapBg3TilemapLz[] = INCBIN_U8("graphics/common/farm_status_secondary_tilemaps/secondary_00.map.lz");

const u8 gFarmMapBg2TilemapLz[] = INCBIN_U8("graphics/common/farm_status_secondary_tilemaps/secondary_01.map.lz");

const u8 gFarmMapBg1TilemapLz[] = INCBIN_U8("graphics/common/farm_status_secondary_tilemaps/secondary_02.map.lz");

const u8 gFarmMapBackgroundTilesLz[] = INCBIN_U8("graphics/common/farm_status/base_tiles.4bpp.lz");

const u16 gFarmMapBackgroundPalette[] = INCBIN_U16("graphics/common/farm_status/base_palettes.gbapal");

#define FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES \
    "graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp", \
    "graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_01.4bpp", \
    "graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_02.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES)];
} gFarmMapDoghouseStyleTiles = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp") / 32,
    .frame_count = sizeof(gFarmMapDoghouseStyleTiles.tiles) / INCBIN_SIZE("graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp"),
    .tiles = INCBIN_U8(FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES

const u16 gFarmMapCoopLevel1PrimaryTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/coop_level_1_primary.map");

const u16 gFarmMapCoopLevel0PrimaryTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/coop_level_0_primary.map");

#define FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES \
    "graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp", \
    "graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_01.4bpp", \
    "graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_02.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES)];
} gFarmMapMailboxStyleTiles = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp") / 32,
    .frame_count = sizeof(gFarmMapMailboxStyleTiles.tiles) / INCBIN_SIZE("graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp"),
    .tiles = INCBIN_U8(FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES

const u16 gFarmMapHouseLevel2PrimaryTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/farm_house_level_2_primary.map");

const u16 gFarmMapHouseLevel1PrimaryTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/farm_house_level_1_primary.map");

const u16 gFarmMapHouseLevel0PrimaryTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/farm_house_level_0_primary.map");

#define FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES \
    "graphics/common/farm_status_exterior_styles_window/window_style_00.4bpp", \
    "graphics/common/farm_status_exterior_styles_window/window_style_01.4bpp", \
    "graphics/common/farm_status_exterior_styles_window/window_style_02.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES)];
} gFarmMapWindowStyleTiles = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/farm_status_exterior_styles_window/window_style_00.4bpp") / 32,
    .frame_count = sizeof(gFarmMapWindowStyleTiles.tiles) / INCBIN_SIZE("graphics/common/farm_status_exterior_styles_window/window_style_00.4bpp"),
    .tiles = INCBIN_U8(FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES

const u16 gFarmMapBarnLevel1PrimaryTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/barn_level_1_primary.map");

const u16 gFarmMapBarnLevel0PrimaryTilemap[] ALIGN(4) = INCBIN_U16("graphics/common/farm_status_tilemaps/barn_level_0_primary.map");

const u8 gFarmMapWinterBg3TilemapLz[] = INCBIN_U8("graphics/common/farm_status_secondary_tilemaps/secondary_03.map.lz");

const u8 gFarmMapWinterBg2TilemapLz[] = INCBIN_U8("graphics/common/farm_status_secondary_tilemaps/secondary_04.map.lz");

const u8 gFarmMapWinterBg1TilemapLz[] = INCBIN_U8("graphics/common/farm_status_secondary_tilemaps/secondary_05.map.lz");

const u8 gFarmMapWinterBackgroundTilesLz[] = INCBIN_U8("graphics/common/farm_status_winter/farm_map_winter_tiles.4bpp.lz");

const u16 gFarmMapWinterBackgroundPalette[] = INCBIN_U16("graphics/common/farm_status_winter/background.gbapal");

#define FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES \
    "graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp", \
    "graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_01.4bpp", \
    "graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_02.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES)];
} gFarmMapWinterDoghouseStyleTiles = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp") / 32,
    .frame_count = sizeof(gFarmMapWinterDoghouseStyleTiles.tiles) / INCBIN_SIZE("graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp"),
    .tiles = INCBIN_U8(FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES

const u16 gFarmMapCoopLevel1AlternateTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/coop_level_1_alternate.map");

const u16 gFarmMapCoopLevel0AlternateTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/coop_level_0_alternate.map");

#define FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES \
    "graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp", \
    "graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_01.4bpp", \
    "graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_02.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES)];
} gFarmMapWinterMailboxStyleTiles = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp") / 32,
    .frame_count = sizeof(gFarmMapWinterMailboxStyleTiles.tiles) / INCBIN_SIZE("graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp"),
    .tiles = INCBIN_U8(FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES

const u16 gFarmMapHouseLevel2AlternateTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/farm_house_level_2_alternate.map");

const u16 gFarmMapHouseLevel1AlternateTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/farm_house_level_1_alternate.map");

const u16 gFarmMapHouseLevel0AlternateTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/farm_house_level_0_alternate.map");

#define FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES \
    "graphics/common/farm_status_winter_exterior_styles_window/window_style_00.4bpp", \
    "graphics/common/farm_status_winter_exterior_styles_window/window_style_01.4bpp", \
    "graphics/common/farm_status_winter_exterior_styles_window/window_style_02.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES)];
} gFarmMapWinterWindowStyleTiles = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/farm_status_winter_exterior_styles_window/window_style_00.4bpp") / 32,
    .frame_count = sizeof(gFarmMapWinterWindowStyleTiles.tiles) / INCBIN_SIZE("graphics/common/farm_status_winter_exterior_styles_window/window_style_00.4bpp"),
    .tiles = INCBIN_U8(FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES

const u16 gFarmMapBarnLevel1AlternateTilemap[] = INCBIN_U16("graphics/common/farm_status_tilemaps/barn_level_1_alternate.map");

const u16 gFarmMapBarnLevel0AlternateTilemap[] ALIGN(4) = INCBIN_U16("graphics/common/farm_status_tilemaps/barn_level_0_alternate.map");

#include "graphics/common/dialogue_portraits/dialogue_portraits.c"

const u16 gPortraitArchivePaletteTrailer[] =
    INCBIN_U16("graphics/common/dialogue_portraits/palette_trailer.gbapal");

#include "graphics/common/actors/actors.c"

#include "graphics/common/town_map_sprites/town_map_sprites.c"

#include "graphics/common/object_icons/object_icons.c"

const u8 gMapMothersHillMiddleTilesLz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle/mothers_hill_middle_tiles.4bpp.lz");

const u8 gMapMothersHillMiddleDayPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle/mothers_hill_middle_day_palette.gbapal.lz");

const u8 gMapMothersHillMiddleTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle/mothers_hill_middle_layer_0.map.lz");

const u8 gMapMothersHillMiddleTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle/mothers_hill_middle_layer_1.map.lz");

const u8 gMapMothersHillMiddleTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle/mothers_hill_middle_layer_2.map.lz");

const u8 gMapMothersHillMiddleNightPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle/mothers_hill_middle_night_palette.gbapal.lz");

const u8 gMapMothersHillMiddleWinterTilesLz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_tiles.4bpp.lz");

const u8 gMapMothersHillMiddleWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_day_palette.gbapal.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_0.map.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_1.map.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_2.map.lz");

const u8 gMapMothersHillMiddleWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_night_palette.gbapal.lz");

const u8 gMapHorseStableTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/horse_stable/horse_stable_layer_0.map.lz");

const u8 gMapHorseStableTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/horse_stable/horse_stable_layer_1.map.lz");

const u8 gMapHorseStableTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/horse_stable/horse_stable_layer_2.map.lz");

const u8 gMapMineralBeachTilesLz[] = INCBIN_U8("graphics/common/map/mineral_beach/mineral_beach_tiles.4bpp.lz");

const u8 gMapMineralBeachDayPaletteLz[] = INCBIN_U8("graphics/common/map/mineral_beach/mineral_beach_day_palette.gbapal.lz");

const u8 gMapMineralBeachTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mineral_beach/mineral_beach_layer_0.map.lz");

const u8 gMapMineralBeachTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mineral_beach/mineral_beach_layer_1.map.lz");

const u8 gMapMineralBeachTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mineral_beach/mineral_beach_layer_2.map.lz");

const u8 gMapMineralBeachNightPaletteLz[] = INCBIN_U8("graphics/common/map/mineral_beach/mineral_beach_night_palette.gbapal.lz");

const u8 gMapMineralBeachWinterTilesLz[] = INCBIN_U8("graphics/common/map/mineral_beach_winter/mineral_beach_winter_tiles.4bpp.lz");

const u8 gMapMineralBeachWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/mineral_beach_winter/mineral_beach_winter_day_palette.gbapal.lz");

const u8 gMapMineralBeachWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mineral_beach_winter/mineral_beach_winter_layer_0.map.lz");

const u8 gMapMineralBeachWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mineral_beach_winter/mineral_beach_winter_layer_1.map.lz");

const u8 gMapMineralBeachWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mineral_beach_winter/mineral_beach_winter_layer_2.map.lz");

const u8 gMapMineralBeachWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/mineral_beach_winter/mineral_beach_winter_night_palette.gbapal.lz");

const u8 gMapFarmAnimalBuildingsAndMineEntranceTilesLz[] = INCBIN_U8("graphics/common/map/chicken_coop/farm_animal_buildings_and_mine_entrance_tiles.4bpp.lz");

const u8 gMapFarmAnimalBuildingsAndMineEntrancePaletteLz[] = INCBIN_U8("graphics/common/map/chicken_coop/farm_animal_buildings_and_mine_entrance_palette.gbapal.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_1f/poultry_farm_house_1f_layer_0.map.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_1f/poultry_farm_house_1f_layer_1.map.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_1f/poultry_farm_house_1f_layer_2.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_2f/poultry_farm_house_2f_layer_0.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_2f/poultry_farm_house_2f_layer_1.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_2f/poultry_farm_house_2f_layer_2.map.lz");

const u8 gMapPoultryFarmHouseTilesLz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_1f/poultry_farm_house_tiles.4bpp.lz");

const u8 gMapPoultryFarmHousePaletteLz[] = INCBIN_U8("graphics/common/map/poultry_farm_house_1f/poultry_farm_house_palette.gbapal.lz");

const u8 gMapChurchTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/church/church_layer_0.map.lz");

const u8 gMapChurchTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/church/church_layer_1.map.lz");

const u8 gMapChurchTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/church/church_layer_2.map.lz");

const u8 gMapCottagesTilesLz[] = INCBIN_U8("graphics/common/map/mountain_cottage/cottages_tiles.4bpp.lz");

const u8 gMapCottagesPaletteLz[] = INCBIN_U8("graphics/common/map/mountain_cottage/cottages_palette.gbapal.lz");

const u8 gFarmFallFieldDetailTiles[] = INCBIN_U8("graphics/common/map/farm/fall_field_detail_tiles.4bpp");

const u16 gFarmFallPalette[] = INCBIN_U16("graphics/common/map/farm/fall_palette.gbapal");

const u16 gFieldPlotCabbageRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC39E, 0xC39F, 0xC3A0, 0xC3A1, 0xC3FF, 0xC3FF,
    0xC3A2, 0xC3A3, 0xC3A4, 0xC3A5, 0xC3FF, 0xC3FF, 0xC3A6, 0xC3A7,
    0xC3A8, 0xC3A9, 0xF3FF, 0xF3FF, 0xF383, 0xF384, 0xF385, 0xF386,
};

const u16 gFieldPlotCarrotRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xD3B9, 0xD3BA, 0xD3BB, 0xD3BC, 0xD3BD, 0xD3BE,
    0xD3BF, 0xD3C0, 0xD3C1, 0xD3C2,
};

const u16 gFieldPlotCornRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xC3A5, 0xC3A6, 0xC3A7, 0xC3A8, 0xC3A9, 0xC3AA,
    0xC3AB, 0xC3AC, 0xC3AD, 0xF3FF, 0xC3AE, 0xC3AF, 0xC3B0, 0xC3B1,
    0xC3B2, 0xC3B3, 0xC3B4, 0xC3B5, 0xC3B6, 0xC3B7, 0xC3B8, 0xC3B9,
    0xF375, 0xF376, 0xF377, 0xF378, 0xF379, 0xF37A,
};

const u16 gFieldPlotCucumberRenderVariants[] = {
    0xD3FF, 0xD3FF, 0xD385, 0xD386, 0xD387, 0xD388, 0xD3FF, 0xD3FF,
    0xD389, 0xD38A, 0xD38B, 0xD38C, 0xD3FF, 0xD38D, 0xD38E, 0xD38F,
    0xD390, 0xD391, 0xF3FF, 0xF3FF, 0xF37B, 0xF37C, 0xF37D, 0xF37E,
};

const u16 gFieldPlotEggplantRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xE38E, 0xE38F, 0xE390, 0xE391, 0xE392, 0xE393,
    0xE394, 0xE395, 0xE396, 0xE397, 0xE398, 0xE399, 0xE39A, 0xE39B,
    0xE39C, 0xE39D,
};

const u16 gFieldPlotGreenPepperRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xE3A9, 0xE3AA, 0xE3AB, 0xC3FF, 0xE3AC, 0xE3AD,
    0xE3AE, 0xE3AF, 0xE3AB, 0xC3FF, 0xE3B0, 0xE3B1, 0xE3B2, 0xE3B3,
    0xE3AB, 0xC3FF, 0xE3B4, 0xE3B5, 0xE3B6, 0xE3B7, 0xE3AB, 0xE3B8,
};

const u16 gFieldPlotBlueMagicGrassRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC3CD, 0xC3CE, 0xC3CF, 0xC3D0, 0xC3FF, 0xC3FF,
    0xC3D1, 0xC3D2, 0xC3FF, 0xC3D3, 0xC3DF, 0xC3E0, 0xC3E1, 0xC3D7,
    0xC3D8, 0xC3D9, 0xC3E2, 0xC3E3, 0xC3E4, 0xC3E5, 0xC3FF, 0xC3DE,
};

const u16 gFieldPlotRedMagicGrassRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC3CD, 0xC3CE, 0xC3CF, 0xC3D0, 0xC3FF, 0xC3FF,
    0xC3D1, 0xC3D2, 0xC3FF, 0xC3D3, 0xC3D4, 0xC3D5, 0xC3D6, 0xC3D7,
    0xC3D8, 0xC3D9, 0xC3DA, 0xC3DB, 0xC3DC, 0xC3DD, 0xC3FF, 0xC3DE,
};

const u16 gFieldPlotMoonDropRenderVariants[] = {
    0xE3FF, 0xE3FF, 0xE3AA, 0xE3AB, 0xE3AC, 0xE3AD, 0xE3AE, 0xE3AF,
    0xE3B0, 0xE3B1, 0xE3FF, 0xE3B2, 0xE3B3, 0xE3B4, 0xE3B5, 0xE3B6,
    0xE3FF, 0xE3B7, 0xF3FF, 0xF3FF, 0xF387, 0xF388, 0xF389, 0xF38A,
};

const u16 gFieldPlotOnionRenderVariants[] = {
    0xE3E0, 0xE3E1, 0xE3E2, 0xE3E3, 0xE3E4, 0xE3E5, 0xE3E6, 0xE3E7,
    0xE3E8, 0xE3E9, 0xE3EA, 0xE3EB, 0xF3FF, 0xF3FF, 0xF386, 0xF387,
    0xF388, 0xF389,
};

const u16 gFieldPlotPineappleRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xC3CB, 0xC3CC, 0xC3CD, 0xC3CE, 0xF3FF, 0xC3CF,
    0xC3D0, 0xC3D1, 0xC3D2, 0xC3D3, 0xC3D4, 0xC3D5, 0xC3D6, 0xC3D7,
    0xC3D8, 0xC3D9, 0xC3DA, 0xC3DB, 0xC3DC, 0xC3DD, 0xC3DE, 0xC3DF,
    0xF380, 0xF381, 0xF382, 0xF383, 0xF384, 0xF385,
};

const u16 gFieldPlotPinkCatRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xD3EC, 0xD3ED, 0xD3EE, 0xD3EF, 0xF3FF, 0xF3FF,
    0xD3F0, 0xD3F1, 0xD3F2, 0xD3F3, 0xD3F4, 0xD3F5, 0xD3F6, 0xD3F7,
    0xD3F8, 0xD3F9, 0xF3FF, 0xF3FF, 0xF38A, 0xF38B, 0xF38C, 0xF38D,
};

const u16 gFieldPlotPotatoRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC37B, 0xC37C, 0xC37D, 0xC37E, 0xC37F, 0xC380,
    0xC381, 0xC382, 0xC383, 0xC384, 0xF3FF, 0xF3FF, 0xF377, 0xF378,
    0xF379, 0xF37A,
};

const u16 gFieldPlotPumpkinRenderVariants[] = {
    0xF3FF, 0xD3BA, 0xD3BB, 0xD3BC, 0xD3BD, 0xD3BE, 0xD3BF, 0xD3C0,
    0xD3C1, 0xD3C2, 0xD3C3, 0xD3C4, 0xD3C5, 0xD3C6, 0xD3C7, 0xD3C8,
    0xD3C9, 0xD3CA, 0xF3FF, 0xF37B, 0xF37C, 0xF37D, 0xF37E, 0xF37F,
};

const u16 gFieldPlotSpinachRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xE3C3, 0xE3C4, 0xE3C5, 0xE3C6, 0xE3C7, 0xE3C8,
    0xE3C9, 0xE3CA, 0xE3CB, 0xE3CC,
};

const u8 gFarmSpringFieldDetailTiles[] = INCBIN_U8("graphics/common/map/farm/spring_field_detail_tiles.4bpp");

const u16 gFarmSpringPalette[] = INCBIN_U16("graphics/common/map/farm/spring_palette.gbapal");

const u16 gFieldPlotStrawberryRenderVariants[] = {
    0xE3FF, 0xE3FF, 0xE392, 0xE393, 0xE394, 0xE395, 0xE3FF, 0xE3FF,
    0xE396, 0xE397, 0xE398, 0xE399, 0xE3FF, 0xE3FF, 0xE39A, 0xE39B,
    0xE39C, 0xE39D, 0xF3FF, 0xF3FF, 0xF37F, 0xF380, 0xF381, 0xF382,
};

const u8 gFarmSummerFieldDetailTiles[] = INCBIN_U8("graphics/common/map/farm/summer_field_detail_tiles.4bpp");

const u16 gFarmSummerPalette[] = INCBIN_U16("graphics/common/map/farm/summer_palette.gbapal");

const u16 gFieldPlotSweetPotatoRenderVariants[] = {
    0xD39E, 0xC3FF, 0xD39F, 0xD3A0, 0xD3A1, 0xD3A2, 0xD3A3, 0xD3A4,
    0xD3A5, 0xD3A6, 0xD3A7, 0xD3A8,
};

const u16 gFieldPlotTomatoRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xE38F, 0xE390, 0xE391, 0xE392, 0xE393, 0xE394,
    0xE395, 0xE396, 0xE397, 0xE398, 0xE399, 0xE39A, 0xE39B, 0xE39C,
    0xE39D, 0xE39E, 0xE39F, 0xE3A0, 0xE3A1, 0xE3A2, 0xE3A3, 0xE3A4,
    0xF3FF, 0xF3FF, 0xF371, 0xF372, 0xF373, 0xF374,
};

const u16 gFieldPlotToyFlowerRenderVariants[] = {
    0xD3FF, 0xD3FF, 0xD3B8, 0xD3B9, 0xD3FF, 0xD3BA, 0xD3FF, 0xD3FF,
    0xD3BB, 0xD3BC, 0xD3FF, 0xD3BD, 0xD3BE, 0xD3FF, 0xD3BF, 0xD3C0,
    0xD3FF, 0xD3C1, 0xD3C2, 0xD3FF, 0xD3C3, 0xD3C4, 0xD3FF, 0xD3C5,
    0xF3FF, 0xF3FF, 0xF38B, 0xF38C, 0xF38D, 0xF38E,
};

const u16 gFieldPlotTurnipRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC371, 0xC372, 0xC373, 0xC374, 0xC375, 0xC376,
    0xC377, 0xC378, 0xC379, 0xC37A, 0xF371, 0xF372, 0xF373, 0xF374,
    0xF375, 0xF376,
};

const u8 gMapZackHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/zack_house/zack_house_layer_0.map.lz");

const u8 gMapZackHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/zack_house/zack_house_layer_1.map.lz");

const u8 gMapZackHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/zack_house/zack_house_layer_2.map.lz");

const u8 gMapFarmAndTutorialTilesLz[] = INCBIN_U8("graphics/common/map/farm/farm_and_tutorial_tiles.4bpp.lz");

const u8 gMapFarmDayAndTutorialPaletteLz[] = INCBIN_U8("graphics/common/map/farm/farm_day_and_tutorial_palette.gbapal.lz");

const u8 gMapFarmTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/farm/farm_layer_0.map.lz");

const u8 gMapFarmTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/farm/farm_layer_1.map.lz");

const u8 gMapFarmTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/farm/farm_layer_2.map.lz");

const u8 gMapFarmNightPaletteLz[] = INCBIN_U8("graphics/common/map/farm/farm_night_palette.gbapal.lz");

const u8 gMapFarmWinterTilesLz[] = INCBIN_U8("graphics/common/map/farm_winter/farm_winter_tiles.4bpp.lz");

const u8 gMapFarmWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/farm_winter/farm_winter_day_palette.gbapal.lz");

const u8 gMapFarmWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/farm_winter/farm_winter_layer_0.map.lz");

const u8 gMapFarmWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/farm_winter/farm_winter_layer_1.map.lz");

const u8 gMapFarmWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/farm_winter/farm_winter_layer_2.map.lz");

const u8 gMapFarmWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/farm_winter/farm_winter_night_palette.gbapal.lz");

const u8 gMapBehindChurchAndForestTilesLz[] = INCBIN_U8("graphics/common/map/behind_church/behind_church_and_forest_tiles.4bpp.lz");

const u8 gMapBehindChurchAndForestDayPaletteLz[] = INCBIN_U8("graphics/common/map/behind_church/behind_church_and_forest_day_palette.gbapal.lz");

const u8 gMapForestTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/forest/forest_layer_0.map.lz");

const u8 gMapForestTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/forest/forest_layer_1.map.lz");

const u8 gMapForestTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/forest/forest_layer_2.map.lz");

const u8 gMapBehindChurchAndForestNightPaletteLz[] = INCBIN_U8("graphics/common/map/behind_church/behind_church_and_forest_night_palette.gbapal.lz");

const u8 gMapBehindChurchAndForestWinterTilesLz[] = INCBIN_U8("graphics/common/map/behind_church_winter/behind_church_and_forest_winter_tiles.4bpp.lz");

const u8 gMapBehindChurchAndForestWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/behind_church_winter/behind_church_and_forest_winter_day_palette.gbapal.lz");

const u8 gMapForestWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/forest_winter/forest_winter_layer_0.map.lz");

const u8 gMapForestWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/forest_winter/forest_winter_layer_1.map.lz");

const u8 gMapForestWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/forest_winter/forest_winter_layer_2.map.lz");

const u8 gMapBehindChurchAndForestWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/behind_church_winter/behind_church_and_forest_winter_night_palette.gbapal.lz");

const u8 gMapEllenHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/ellen_house/ellen_house_layer_0.map.lz");

const u8 gMapEllenHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/ellen_house/ellen_house_layer_1.map.lz");

const u8 gMapEllenHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/ellen_house/ellen_house_layer_2.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/supermarket_back_room/supermarket_back_room_layer_0.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/supermarket_back_room/supermarket_back_room_layer_1.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/supermarket_back_room/supermarket_back_room_layer_2.map.lz");

const u8 gMapSupermarketTilesLz[] = INCBIN_U8("graphics/common/map/supermarket/supermarket_tiles.4bpp.lz");

const u8 gMapSupermarketPaletteLz[] = INCBIN_U8("graphics/common/map/supermarket/supermarket_palette.gbapal.lz");

const u8 gMapSupermarketTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/supermarket/supermarket_layer_0.map.lz");

const u8 gMapSupermarketTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/supermarket/supermarket_layer_1.map.lz");

const u8 gMapSupermarketTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/supermarket/supermarket_layer_2.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_0.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_1.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_2.map.lz");

const u8 gMapChickenCoopTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/chicken_coop/chicken_coop_layer_0.map.lz");

const u8 gMapChickenCoopTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/chicken_coop/chicken_coop_layer_1.map.lz");

const u8 gMapChickenCoopTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/chicken_coop/chicken_coop_layer_2.map.lz");

const u8 gMapMountainCottageTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mountain_cottage/mountain_cottage_layer_0.map.lz");

const u8 gMapMountainCottageTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mountain_cottage/mountain_cottage_layer_1.map.lz");

const u8 gMapMountainCottageTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mountain_cottage/mountain_cottage_layer_2.map.lz");

const u8 gMapMineralClinic1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mineral_clinic_1f/mineral_clinic_1f_layer_0.map.lz");

const u8 gMapMineralClinic1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mineral_clinic_1f/mineral_clinic_1f_layer_1.map.lz");

const u8 gMapMineralClinic1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mineral_clinic_1f/mineral_clinic_1f_layer_2.map.lz");

const u8 gMapMineralClinic2FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mineral_clinic_2f/mineral_clinic_2f_layer_0.map.lz");

const u8 gMapMineralClinic2FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mineral_clinic_2f/mineral_clinic_2f_layer_1.map.lz");

const u8 gMapMineralClinic2FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mineral_clinic_2f/mineral_clinic_2f_layer_2.map.lz");

const u8 gMapClinicAndChurchTilesLz[] = INCBIN_U8("graphics/common/map/mineral_clinic_1f/clinic_and_church_tiles.4bpp.lz");

const u8 gMapClinicAndChurchPaletteLz[] = INCBIN_U8("graphics/common/map/mineral_clinic_1f/clinic_and_church_palette.gbapal.lz");

const u8 gMapInn1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/inn_1f/inn_1f_layer_0.map.lz");

const u8 gMapInn1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/inn_1f/inn_1f_layer_1.map.lz");

const u8 gMapInn1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/inn_1f/inn_1f_layer_2.map.lz");

const u8 gMapInnBackRoomTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/inn_back_room/inn_back_room_layer_0.map.lz");

const u8 gMapInnBackRoomTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/inn_back_room/inn_back_room_layer_1.map.lz");

const u8 gMapInnBackRoomTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/inn_back_room/inn_back_room_layer_2.map.lz");

const u8 gMapInn2FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/inn_2f/inn_2f_layer_0.map.lz");

const u8 gMapInn2FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/inn_2f/inn_2f_layer_1.map.lz");

const u8 gMapInn2FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/inn_2f/inn_2f_layer_2.map.lz");

const u8 gMapInnTilesLz[] = INCBIN_U8("graphics/common/map/inn_1f/inn_tiles.4bpp.lz");

const u8 gMapInnPaletteLz[] = INCBIN_U8("graphics/common/map/inn_1f/inn_palette.gbapal.lz");

const u8 gMapMayorAndEllenHousesTilesLz[] = INCBIN_U8("graphics/common/map/mayor_house/mayor_and_ellen_houses_tiles.4bpp.lz");

const u8 gMapMayorAndEllenHousesPaletteLz[] = INCBIN_U8("graphics/common/map/mayor_house/mayor_and_ellen_houses_palette.gbapal.lz");

const u8 gMapBasilHouse1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/basil_house_1f/basil_house_1f_layer_0.map.lz");

const u8 gMapBasilHouse1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/basil_house_1f/basil_house_1f_layer_1.map.lz");

const u8 gMapBasilHouse1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/basil_house_1f/basil_house_1f_layer_2.map.lz");

const u8 gMapBasilHouse2FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/basil_house_2f/basil_house_2f_layer_0.map.lz");

const u8 gMapBasilHouse2FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/basil_house_2f/basil_house_2f_layer_1.map.lz");

const u8 gMapBasilHouse2FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/basil_house_2f/basil_house_2f_layer_2.map.lz");

const u8 gMapLibrary1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/library_1f/library_1f_layer_0.map.lz");

const u8 gMapLibrary1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/library_1f/library_1f_layer_1.map.lz");

const u8 gMapLibrary1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/library_1f/library_1f_layer_2.map.lz");

const u8 gMapLibrary2FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/library_2f/library_2f_layer_0.map.lz");

const u8 gMapLibrary2FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/library_2f/library_2f_layer_1.map.lz");

const u8 gMapLibrary2FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/library_2f/library_2f_layer_2.map.lz");

const u8 gMapLibraryAndBasilHouseTilesLz[] = INCBIN_U8("graphics/common/map/library_1f/library_and_basil_house_tiles.4bpp.lz");

const u8 gMapLibraryAndBasilHousePaletteLz[] = INCBIN_U8("graphics/common/map/library_1f/library_and_basil_house_palette.gbapal.lz");

const u8 gMapHarvestSpritesHutTilesLz[] = INCBIN_U8("graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_tiles.4bpp.lz");

const u8 gMapHarvestSpritesHutPaletteLz[] = INCBIN_U8("graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_palette.gbapal.lz");

const u8 gMapHarvestSpritesHutTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_layer_0.map.lz");

const u8 gMapHarvestSpritesHutTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_layer_1.map.lz");

const u8 gMapHarvestSpritesHutTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_layer_2.map.lz");

const u8 gMapMayorHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mayor_house/mayor_house_layer_0.map.lz");

const u8 gMapMayorHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mayor_house/mayor_house_layer_1.map.lz");

const u8 gMapMayorHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mayor_house/mayor_house_layer_2.map.lz");

const u8 gMapFarmhouseTilesLz[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_tiles.4bpp.lz");

const u8 gMapFarmhousePaletteLz[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_palette.gbapal.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/farmhouse_upgrade_2/farmhouse_upgrade2_layer_0.map.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/farmhouse_upgrade_2/farmhouse_upgrade2_layer_1.map.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/farmhouse_upgrade_2/farmhouse_upgrade2_layer_2.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/farmhouse_upgrade_1/farmhouse_upgrade1_layer_0.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/farmhouse_upgrade_1/farmhouse_upgrade1_layer_1.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/farmhouse_upgrade_1/farmhouse_upgrade1_layer_2.map.lz");

const u8 gMapFarmhouseTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_layer_0.map.lz");

const u8 gMapFarmhouseTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_layer_1.map.lz");

const u8 gMapFarmhouseTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_layer_2.map.lz");

const u8 gMapBehindChurchTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/behind_church/behind_church_layer_0.map.lz");

const u8 gMapBehindChurchTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/behind_church/behind_church_layer_1.map.lz");

const u8 gMapBehindChurchTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/behind_church/behind_church_layer_2.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/behind_church_winter/behind_church_winter_layer_0.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/behind_church_winter/behind_church_winter_layer_1.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/behind_church_winter/behind_church_winter_layer_2.map.lz");

const u8 gMapNorthSideTownTilesLz[] = INCBIN_U8("graphics/common/map/north_side_town/north_side_town_tiles.4bpp.lz");

const u8 gMapNorthSideTownDayPaletteLz[] = INCBIN_U8("graphics/common/map/north_side_town/north_side_town_day_palette.gbapal.lz");

const u8 gMapNorthSideTownTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/north_side_town/north_side_town_layer_0.map.lz");

const u8 gMapNorthSideTownTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/north_side_town/north_side_town_layer_1.map.lz");

const u8 gMapNorthSideTownTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/north_side_town/north_side_town_layer_2.map.lz");

const u8 gMapNorthSideTownNightPaletteLz[] = INCBIN_U8("graphics/common/map/north_side_town/north_side_town_night_palette.gbapal.lz");

const u8 gMapNorthSideTownWinterTilesLz[] = INCBIN_U8("graphics/common/map/north_side_town_winter/north_side_town_winter_tiles.4bpp.lz");

const u8 gMapNorthSideTownWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/north_side_town_winter/north_side_town_winter_day_palette.gbapal.lz");

const u8 gMapNorthSideTownWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/north_side_town_winter/north_side_town_winter_layer_0.map.lz");

const u8 gMapNorthSideTownWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/north_side_town_winter/north_side_town_winter_layer_1.map.lz");

const u8 gMapNorthSideTownWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/north_side_town_winter/north_side_town_winter_layer_2.map.lz");

const u8 gMapNorthSideTownWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/north_side_town_winter/north_side_town_winter_night_palette.gbapal.lz");

const u8 gFarmNonWinterFieldBaseTiles[] = INCBIN_U8("graphics/common/map/farm/non_winter_field_base_tiles.4bpp");

const u16 gFarmDayPalette[] = INCBIN_U16("graphics/common/map/farm/day_palette.gbapal");

const u16 gFieldPlotLargeStoneBottomLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA30A, 0xA30B, 0xA30E, 0xA30F, 0xA3FF, 0xA3FF,
    0xA30A, 0xA30B, 0xA30E, 0xA30F,
};

const u16 gFieldPlotLargeStoneTopLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA302, 0xA303, 0xA306, 0xA307, 0xA3FF, 0xA3FF,
    0xA302, 0xA303, 0xA306, 0xA307,
};

const u16 gFieldPlotLargeStoneBottomRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA30C, 0xA30D, 0xA310, 0xA311, 0xA3FF, 0xA3FF,
    0xA30C, 0xA30D, 0xA310, 0xA311,
};

const u16 gFieldPlotLargeStoneTopRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA304, 0xA305, 0xA308, 0xA309, 0xA3FF, 0xA3FF,
    0xA304, 0xA305, 0xA308, 0xA309,
};

const u16 gFieldPlotBranchRenderVariants[] = {
    0x93FF, 0x93FF, 0xA331, 0xA332, 0xA333, 0xA334, 0xA3FF, 0xA3FF,
    0xA331, 0xA332, 0xA333, 0xA334,
};

const u16 gUnk_FieldPlotRenderRecord_025[] = {
    0x93FF, 0x93FF, 0xA329, 0xA32A, 0xA32B, 0xA32C, 0xA3FF, 0xA3FF,
    0xA329, 0xA32A, 0xA32B, 0xA32C,
};

const u16 gFieldPlotEmptyOverlayTiles[] = {
    0x93FF, 0x93FF, 0x93FF, 0x93FF, 0x93FF, 0x93FF,
};

const u16 gFieldPlotGoldenLumberRenderVariants[] = {
    0x93FF, 0x93FF, 0xA32D, 0xA32E, 0xA32F, 0xA330, 0xA3FF, 0xA3FF,
    0xA32D, 0xA32E, 0xA32F, 0xA330,
};

const u16 gFieldPlotPastureGrassRenderVariants[] = {
    0x93FF, 0x93FF, 0xB365, 0xB366, 0xB36B, 0xB36C, 0x93FF, 0x93FF,
    0xB367, 0xB368, 0xB36B, 0xB36C, 0x93FF, 0x93FF, 0xB365, 0xB366,
    0xB369, 0xB36A, 0x93FF, 0x93FF, 0xB367, 0xB368, 0xB369, 0xB36A,
    0x93FF, 0x93FF, 0xB35D, 0xB35E, 0xB363, 0xB364, 0x93FF, 0x93FF,
    0xB35F, 0xB360, 0xB363, 0xB364, 0x93FF, 0x93FF, 0xB35D, 0xB35E,
    0xB361, 0xB362, 0x93FF, 0x93FF, 0xB35F, 0xB360, 0xB361, 0xB362,
    0x93FF, 0x93FF, 0xB355, 0xB356, 0xB35B, 0xB35C, 0x93FF, 0x93FF,
    0xB357, 0xB358, 0xB35B, 0xB35C, 0x93FF, 0x93FF, 0xB355, 0xB356,
    0xB359, 0xB35A, 0x93FF, 0x93FF, 0xB357, 0xB358, 0xB359, 0xB35A,
    0x93FF, 0x93FF, 0xB36D, 0xB36E, 0xB36F, 0xB370,
};

const u16 gFieldPlotUntilledGroundTiles[] = {
    0x92FE, 0x92FF, 0x9300, 0x9301,
};

const u16 gFieldPlotTilledGroundTiles[] = {
    0x9349, 0x934A, 0x934B, 0x934C,
};

const u16 gFieldPlotWateredGroundTiles[] = {
    0x934D, 0x934E, 0x934F, 0x9350,
};

const u16 gFieldPlotLumberRenderVariants[] = {
    0x93FF, 0x93FF, 0xA325, 0xA326, 0xA327, 0xA328, 0xA3FF, 0xA3FF,
    0xA325, 0xA326, 0xA327, 0xA328,
};

const u16 gFarmNightPalette[] = INCBIN_U16("graphics/common/map/farm/night_palette.gbapal");

const u16 gFieldPlotHugeStoneBottomLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA319, 0xA31A, 0xA31D, 0xA31E, 0xA3FF, 0xA3FF,
    0xA319, 0xA31A, 0xA31D, 0xA31E,
};

const u16 gFieldPlotHugeStoneTopLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA312, 0xA313, 0xA315, 0xA316, 0xA3FF, 0xA3FF,
    0xA312, 0xA313, 0xA315, 0xA316,
};

const u16 gFieldPlotHugeStoneBottomRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA31B, 0xA31C, 0xA31F, 0xA320, 0xA3FF, 0xA3FF,
    0xA31B, 0xA31C, 0xA31F, 0xA320,
};

const u16 gFieldPlotHugeStoneTopRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA314, 0x93FF, 0xA317, 0xA318, 0xA3FF, 0xA3FF,
    0xA314, 0xA3FF, 0xA317, 0xA318,
};

const u16 gFieldPlotSeededOverlayTiles[] = {
    0x93FF, 0x93FF, 0x9351, 0x9352, 0x9353, 0x9354,
};

const u16 gFieldPlotStoneRenderVariants[] = {
    0x93FF, 0x93FF, 0xA321, 0xA322, 0xA323, 0xA324, 0xA3FF, 0xA3FF,
    0xA321, 0xA322, 0xA323, 0xA324,
};

const u16 gFieldPlotStumpBottomLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA33D, 0xA33E, 0xA341, 0xA342, 0xA3FF, 0xA3FF,
    0xA33D, 0xA33E, 0xA341, 0xA342,
};

const u16 gFieldPlotStumpTopLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA335, 0xA336, 0xA339, 0xA33A, 0xA3FF, 0xA3FF,
    0xA335, 0xA336, 0xA339, 0xA33A,
};

const u16 gFieldPlotStumpBottomRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA33F, 0xA340, 0xA343, 0xA344, 0xA3FF, 0xA3FF,
    0xA33F, 0xA340, 0xA343, 0xA344,
};

const u16 gFieldPlotStumpTopRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA337, 0xA338, 0xA33B, 0xA33C, 0xA3FF, 0xA3FF,
    0xA337, 0xA338, 0xA33B, 0xA33C,
};

const u16 gFieldPlotWeedRenderVariants[] = {
    0x93FF, 0x93FF, 0xB345, 0xB346, 0xB347, 0xB348,
};

const u8 gFarmWinterFieldBaseTiles[] = INCBIN_U8("graphics/common/map/farm/winter_field_base_tiles.4bpp");

const u16 gFarmWinterPalette[] = INCBIN_U16("graphics/common/map/farm_winter/weather_palette.gbapal");

const u8 gMapAjaWinery1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/aja_winery_1f/aja_winery_1f_layer_0.map.lz");

const u8 gMapAjaWinery1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/aja_winery_1f/aja_winery_1f_layer_1.map.lz");

const u8 gMapAjaWinery1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/aja_winery_1f/aja_winery_1f_layer_2.map.lz");

const u8 gMapAjaWinery2FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/aja_winery_2f/aja_winery_2f_layer_0.map.lz");

const u8 gMapAjaWinery2FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/aja_winery_2f/aja_winery_2f_layer_1.map.lz");

const u8 gMapAjaWinery2FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/aja_winery_2f/aja_winery_2f_layer_2.map.lz");

const u8 gMapAjaWineryTilesLz[] = INCBIN_U8("graphics/common/map/aja_winery_1f/aja_winery_tiles.4bpp.lz");

const u8 gMapAjaWineryPaletteLz[] = INCBIN_U8("graphics/common/map/aja_winery_1f/aja_winery_palette.gbapal.lz");

const u8 gMapMineFloorsTilesLz[] = INCBIN_U8("graphics/common/map/mine_starting_floor/mine_floors_tiles.4bpp.lz");

const u8 gMapMineFloorsPaletteLz[] = INCBIN_U8("graphics/common/map/mine_starting_floor/mine_floors_palette.gbapal.lz");

const u8 gMapMineStartingFloorTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mine_starting_floor/mine_starting_floor_layer_0.map.lz");

const u8 gMapMineStartingFloorTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mine_starting_floor/mine_starting_floor_layer_1.map.lz");

const u8 gMapMineStartingFloorTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mine_starting_floor/mine_starting_floor_layer_2.map.lz");

const u8 gMapMineFloorMultipleOfFiveTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_0.map.lz");

const u8 gMapMineFloorMultipleOfFiveTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_1.map.lz");

const u8 gMapMineFloorMultipleOfFiveTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_2.map.lz");

const u8 gMapMineFloorMultipleOfThreeTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_0.map.lz");

const u8 gMapMineFloorMultipleOfThreeTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_1.map.lz");

const u8 gMapMineFloorMultipleOfThreeTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_2.map.lz");

const u8 gMapMineStandardFloorTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mine_standard_floor/mine_standard_floor_layer_0.map.lz");

const u8 gMapMineStandardFloorTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mine_standard_floor/mine_standard_floor_layer_1.map.lz");

const u8 gMapMineStandardFloorTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mine_standard_floor/mine_standard_floor_layer_2.map.lz");

const u8 gMapLakeMineEntranceTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/lake_mine_entrance/lake_mine_entrance_layer_0.map.lz");

const u8 gMapLakeMineEntranceTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/lake_mine_entrance/lake_mine_entrance_layer_1.map.lz");

const u8 gMapLakeMineEntranceTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/lake_mine_entrance/lake_mine_entrance_layer_2.map.lz");

const u16 gMineFloorSoilTilemap[] = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

const u16 gMineFloorDugSoilTilemap[] = {
    0x03FF, 0x03FF, 0x60AA, 0x60AB, 0x60AC, 0x60AD,
};

const u16 gMineFloorDownLadderTilemap[] = {
    0x03FF, 0x03FF, 0x20B4, 0x20B5, 0x20B6, 0x20B7,
};

const u16 gMineFloorUpLadderTilemap[] = {
    0x03FF, 0x03FF, 0x20B0, 0x20B1, 0x20B2, 0x20B3,
};

const u16 gMineFloorRockTilemap[] = {
    0x03FF, 0x03FF, 0x70B8, 0x70B9, 0x70BA, 0x70BB,
};

const u8 gMapLakeMineUndergroundLakeTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/lake_mine_underground_lake/lake_mine_underground_lake_layer_0.map.lz");

const u8 gMapLakeMineUndergroundLakeTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/lake_mine_underground_lake/lake_mine_underground_lake_layer_1.map.lz");

const u8 gMapLakeMineUndergroundLakeTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/lake_mine_underground_lake/lake_mine_underground_lake_layer_2.map.lz");

const u16 gMothersHillMiddleHugeStoneTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle/huge_stone_tilemap.map");

const u16 gMothersHillMiddleBranchesTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle/branches_tilemap.map");

const u16 gUnk_FieldRenderResource_143[] = {
    0x2B02, 0x2B03, 0x2B01, 0x2B01,
    0x2B01, 0x2B02, 0x2B02, 0x2B01, 0x2B02, 0x2B03, 0x2B01, 0x2B01,
    0x2B02, 0x2B03, 0x2B01, 0x2B03, 0x2F03, 0x2B01, 0x2B01, 0x2B02,
    0x2B03, 0x2B01, 0x2B01, 0x2B01, 0x2B03, 0x2B01, 0x2B01, 0x2B02,
    0x2B03, 0x2B01, 0x2B01, 0x2B02, 0x2B01, 0x2F02, 0x2B03, 0x2B03,
    0x2B01, 0x2B01, 0x2B01, 0x2B03, 0x2B03, 0x2B01, 0x2B03, 0x2B03,
    0x2B01, 0x2B01, 0x2B03, 0x2B03, 0x2B01, 0x2B03, 0x2F03, 0x2AFC,
    0x2ABB, 0x2ABB, 0x2ABB, 0x2EFC, 0x2AFC, 0x2ABB, 0x2EFC, 0x2AFC,
    0x2ABB, 0x2ABB, 0x2ABB, 0x2EFC, 0x2AFC, 0x2ABB, 0x2EBB, 0x2EFC,
    0x1306, 0x1307, 0x1308, 0x1305, 0x1306, 0x1307, 0x1308, 0x1305,
    0x1306, 0x1307, 0x1308, 0x1305, 0x1306, 0x1307, 0x1308, 0x1305,
    0x1306, 0x1EE0, 0x2259, 0x225A, 0x2258, 0x2259, 0x225A, 0x2258,
    0x2259, 0x225A, 0x2258, 0x2259, 0x225A, 0x2258, 0x2259, 0x225A,
    0x2258, 0x1AE0, 0x26AD, 0x2274, 0x2275, 0x2273, 0x2274, 0x2275,
    0x2273, 0x2274, 0x2275, 0x2273, 0x2274, 0x2275, 0x2273, 0x2274,
    0x2275, 0x227B, 0x22AD, 0x26CC, 0x26CB, 0x22CA, 0x22AB, 0x22CA,
    0x22AB, 0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x22CA, 0x2A75, 0x2A73,
    0x2A74, 0x22EA, 0x22CB, 0x22CC, 0x26EB, 0x26AC, 0x22EA, 0x22CA,
    0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x12E5,
    0x1304, 0x26EB, 0x22EA, 0x22AC, 0x22EB, 0x26AD, 0x26AC, 0x268C,
    0x22AB, 0x22CA, 0x22AB, 0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x22CA,
    0x12E5, 0x16E1, 0x26AD, 0x26CB, 0x22AC, 0x22AD, 0x26EB, 0x26AC,
    0x268C, 0x22AC, 0x22EB, 0x26EB, 0x26AC, 0x22CA, 0x22AB, 0x22AC,
    0x22EB, 0x12E5, 0x16C1, 0x26AD, 0x26CB, 0x22AC, 0x22AD, 0x26CC,
    0x26CB, 0x268C, 0x22CB, 0x22CC, 0x26AD, 0x26CB, 0x22EA, 0x22CA,
    0x22AC, 0x22AD, 0x12E5, 0x16C1, 0x26CC, 0x26CB, 0x22CB, 0x22CC,
    0x26EB, 0x2A73, 0x268C, 0x2E73, 0x22EB, 0x26CC, 0x26CB, 0x22EA,
    0x22CA, 0x22CB, 0x22CC, 0x12E5, 0x16E1, 0x26EB, 0x2A73, 0x2A73,
    0x2AAD, 0x16E0, 0x2A58, 0x2A5A, 0x2A58, 0x2A5A, 0x26EB, 0x2260,
    0x2261, 0x2260, 0x2261, 0x22EB, 0x12E5, 0x1AE3, 0x1AE3, 0x2A58,
    0x2A58, 0x1AE3, 0x1305, 0x1306, 0x51B6, 0x51B6, 0x51B6, 0x55B7,
    0x2A58, 0x2A59, 0x2A5A, 0x2E58, 0x51B7, 0x51B6, 0x51B6, 0x51B6,
    0x1307, 0x1308, 0x51B6,
};

const u16 gUnk_FieldRenderResource_144[] ALIGN(4) = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x832C, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x804C, 0x804D, 0x832C,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x804E, 0x804F,
    0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x830F, 0x8050,
    0x8051, 0x8312, 0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x8349, 0x834A, 0x830F, 0x830F, 0x830F,
    0x8052, 0x8053, 0x8312, 0x8312, 0x8312, 0x832C, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F, 0x830F,
    0x830F, 0x8310, 0x8311, 0x8312, 0x8312, 0x8312, 0x8312, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F,
    0x830F, 0x832D, 0x832E, 0x832F, 0x8330, 0x8312, 0x8312, 0x8312,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366,
    0x830F, 0x8310, 0x834B, 0x834C, 0x834C, 0x834E, 0x8311, 0x8312,
    0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365,
    0x8366, 0x832D, 0x8367, 0x8368, 0x8368, 0x8368, 0x8368, 0x8369,
    0x8330, 0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x8313, 0x8314, 0x8315, 0x8317, 0x8029, 0x802A, 0x802B, 0x802C,
    0x8317, 0x832F, 0x8330, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x8331, 0x8332, 0x8333, 0x8334, 0x802D, 0x802E, 0x802F,
    0x8030, 0x8335, 0x8336, 0x834D, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x834F, 0x8350, 0x8351, 0x8352, 0x8031, 0x8032,
    0x8033, 0x8034, 0x8353, 0x8354, 0x71FF, 0x71FF, 0x03FF, 0x03FF,
    0x7200, 0x03FF, 0x03FF, 0x836A, 0x836B, 0x836C, 0x836D, 0x8035,
    0x8036, 0x8037, 0x8038, 0x836E, 0x836F, 0x721B, 0x721B, 0x03FF,
    0x03FF, 0x721C, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_145[] ALIGN(4) = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x832C, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x804C, 0x804D, 0x832C,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x804E, 0x804F,
    0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x830F, 0x8050,
    0x8051, 0x8054, 0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x8349, 0x834A, 0x830F, 0x830F, 0x830F,
    0x8052, 0x8053, 0x8055, 0x8312, 0x8312, 0x832C, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F, 0x830F,
    0x830F, 0x8310, 0x8311, 0x8312, 0x8312, 0x8312, 0x8312, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F,
    0x830F, 0x832D, 0x832E, 0x832F, 0x8330, 0x8312, 0x8312, 0x8312,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366,
    0x830F, 0x8310, 0x834B, 0x834C, 0x834C, 0x834E, 0x8311, 0x8312,
    0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365,
    0x8366, 0x832D, 0x8367, 0x8368, 0x8368, 0x8368, 0x8368, 0x8369,
    0x8330, 0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF,
};

#define MOTHERS_HILL_HOT_SPRING_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mothers_hill_middle/hot_spring_animation_frame_00.4bpp", \
    "graphics/common/map/mothers_hill_middle/hot_spring_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MOTHERS_HILL_HOT_SPRING_ANIMATION_FRAMES_FRAME_FILES)];
} gMothersHillHotSpringAnimationFrames ALIGN(4) = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mothers_hill_middle/hot_spring_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMothersHillHotSpringAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mothers_hill_middle/hot_spring_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MOTHERS_HILL_HOT_SPRING_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MOTHERS_HILL_HOT_SPRING_ANIMATION_FRAMES_FRAME_FILES

const u16 gUnk_FieldRenderResource_223[] = {
    0x4000, 0x4001,
    0x4002, 0x4003, 0x4004, 0x4005, 0x4006, 0x4007, 0x4008, 0x4009,
    0x400A, 0x400B, 0x400C, 0x400D, 0x400E, 0x400F,
};

const u16 gUnk_FieldRenderResource_224[] = {
    0x4378, 0x4379,
    0x437A, 0x437B, 0x437C, 0x437D, 0x437E, 0x437F, 0x4380, 0x4381,
    0x4382, 0x4383, 0x4384, 0x4385, 0x4386, 0x4387,
};

const u16 gMothersHillMiddleLargeStoneTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle/large_stone_tilemap.map");

#define MOTHERS_HILL_WATER_SURFACE_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mothers_hill_middle/water_surface_animation_frame_00.4bpp", \
    "graphics/common/map/mothers_hill_middle/water_surface_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MOTHERS_HILL_WATER_SURFACE_ANIMATION_FRAMES_FRAME_FILES)];
} gMothersHillWaterSurfaceAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mothers_hill_middle/water_surface_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMothersHillWaterSurfaceAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mothers_hill_middle/water_surface_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MOTHERS_HILL_WATER_SURFACE_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MOTHERS_HILL_WATER_SURFACE_ANIMATION_FRAMES_FRAME_FILES

#define MOTHERS_HILL_WATERFALL_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mothers_hill_middle/waterfall_animation_frame_00.4bpp", \
    "graphics/common/map/mothers_hill_middle/waterfall_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MOTHERS_HILL_WATERFALL_ANIMATION_FRAMES_FRAME_FILES)];
} gMothersHillWaterfallAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mothers_hill_middle/waterfall_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMothersHillWaterfallAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mothers_hill_middle/waterfall_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MOTHERS_HILL_WATERFALL_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MOTHERS_HILL_WATERFALL_ANIMATION_FRAMES_FRAME_FILES

const u16 gMothersHillMiddleStumpTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle/stump_tilemap.map");

const u16 gMothersHillMiddleWinterHugeStoneTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle_winter/huge_stone_tilemap.map");

const u16 gMothersHillMiddleWinterBranchesTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle_winter/branches_tilemap.map");

const u16 gUnk_FieldRenderResource_148[] = {
    0x3296, 0x3297, 0x327B, 0x3296,
    0x3297, 0x327B, 0x3296, 0x3297, 0x327B, 0x327C, 0x327D, 0x3295,
    0x3296, 0x3297, 0x327B, 0x327C, 0x327B, 0x125B, 0x125C, 0x125D,
    0x125B, 0x125C, 0x125D, 0x125B, 0x125C, 0x125D, 0x125B, 0x125C,
    0x125D, 0x125B, 0x125C, 0x125D, 0x125B, 0x125C, 0x3295, 0x3296,
    0x3297, 0x3295, 0x3296, 0x3297, 0x3295, 0x3296, 0x3297, 0x327B,
    0x327C, 0x327D, 0x3295, 0x3296, 0x3297, 0x327B, 0x327C, 0x22AF,
    0x22B0, 0x22AE, 0x22AF, 0x22B0, 0x22AE, 0x22AF, 0x22B0, 0x22AE,
    0x22AF, 0x22B0, 0x22AE, 0x22AF, 0x22B0, 0x22AE, 0x22AF, 0x22B0,
    0x1167, 0x133D, 0x133E, 0x1166, 0x1167, 0x1AFE, 0x133E, 0x1166,
    0x1167, 0x133D, 0x133E, 0x1166, 0x1167, 0x1AFE, 0x133E, 0x1166,
    0x1167, 0x114D, 0x114E, 0x1322, 0x1323, 0x114D, 0x114E, 0x154E,
    0x1323, 0x114D, 0x114E, 0x1322, 0x1323, 0x114D, 0x114E, 0x154E,
    0x1323, 0x114D, 0x1166, 0x1167, 0x133D, 0x133E, 0x1166, 0x1167,
    0x1567, 0x133E, 0x1166, 0x1167, 0x133D, 0x133E, 0x1166, 0x1167,
    0x1567, 0x133E, 0x1166, 0x1323, 0x114D, 0x114E, 0x1322, 0x1323,
    0x114D, 0x114E, 0x1322, 0x1323, 0x114D, 0x114E, 0x1322, 0x1323,
    0x114D, 0x114E, 0x1322, 0x1323, 0x1322, 0x1323, 0x1301, 0x1301,
    0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301,
    0x16F0, 0x1322, 0x1323, 0x114D, 0x114E, 0x133D, 0x133E, 0x1301,
    0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301,
    0x1301, 0x16F0, 0x133D, 0x133E, 0x1166, 0x1167, 0x114E, 0x1322,
    0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301,
    0x1301, 0x1301, 0x16F0, 0x114E, 0x1322, 0x1323, 0x114D, 0x1167,
    0x133D, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301,
    0x1301, 0x1301, 0x1301, 0x16F0, 0x1167, 0x1AFE, 0x133E, 0x1166,
    0x114D, 0x114E, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301,
    0x1301, 0x1301, 0x1301, 0x1301, 0x16F0, 0x114D, 0x114E, 0x154E,
    0x1323, 0x1166, 0x1167, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301,
    0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1321, 0x1AB5, 0x1AB6,
    0x1567, 0x1AB5, 0x1323, 0x114D, 0x12DA, 0x12DA, 0x12DA, 0x12DA,
    0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA,
    0x12B6, 0x114E, 0x12DA,
};

const u16 gUnk_FieldRenderResource_149[] ALIGN(4) = {
    0x13FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x8344, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x82A0, 0x8344,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x837A, 0x82A0,
    0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x837A, 0x837A,
    0x82A0, 0x82A0, 0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x835F, 0x8360, 0x837A, 0x837A, 0x837A,
    0x8329, 0x832C, 0x82A0, 0x82A0, 0x82A0, 0x8344, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A, 0x837A,
    0x8329, 0x832A, 0x832B, 0x832C, 0x82A0, 0x82A0, 0x8363, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A,
    0x8329, 0x8345, 0x8346, 0x8347, 0x8348, 0x832C, 0x82A0, 0x8363,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A,
    0x8329, 0x832A, 0x8361, 0x8362, 0x8362, 0x8364, 0x832B, 0x832C,
    0x8363, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379,
    0x8329, 0x8345, 0x837B, 0x837C, 0x837C, 0x837C, 0x837C, 0x837E,
    0x8348, 0x837D, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x832D, 0x832E, 0x832F, 0x8331, 0x8029, 0x702A, 0x702B, 0x802C,
    0x8331, 0x8347, 0x8357, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x8349, 0x834A, 0x834B, 0x834C, 0x802D, 0x702E, 0x702F,
    0x8030, 0x834D, 0x834E, 0x835A, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x8365, 0x8366, 0x8367, 0x8368, 0x8031, 0x7032,
    0x7033, 0x8034, 0x8369, 0x836A, 0x721F, 0x721F, 0x03FF, 0x03FF,
    0x7220, 0x03FF, 0x03FF, 0x837F, 0x8380, 0x8381, 0x8382, 0x8035,
    0x7036, 0x7037, 0x8038, 0x8383, 0x8384, 0x723E, 0x723E, 0x03FF,
    0x03FF, 0x723F, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_150[] ALIGN(4) = {
    0x13FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x8344, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x804C, 0x804D, 0x8344,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x804E, 0x804F,
    0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x837A, 0x8050,
    0x8051, 0x8054, 0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x835F, 0x8360, 0x837A, 0x837A, 0x837A,
    0x8052, 0x8053, 0x8055, 0x82A0, 0x82A0, 0x8344, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A, 0x837A,
    0x8329, 0x832A, 0x832B, 0x832C, 0x82A0, 0x82A0, 0x8363, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A,
    0x8329, 0x8345, 0x8346, 0x8347, 0x8348, 0x832C, 0x82A0, 0x8363,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A,
    0x8329, 0x832A, 0x8361, 0x8362, 0x8362, 0x8364, 0x832B, 0x832C,
    0x8363, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379,
    0x837A, 0x8345, 0x837B, 0x837C, 0x837C, 0x837C, 0x837C, 0x837E,
    0x8348, 0x837D, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF,
};

#define MOTHERS_HILL_HOT_SPRING_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mothers_hill_middle_winter/hot_spring_animation_frame_00.4bpp", \
    "graphics/common/map/mothers_hill_middle_winter/hot_spring_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MOTHERS_HILL_HOT_SPRING_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gMothersHillHotSpringWinterAnimationFrames ALIGN(4) = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mothers_hill_middle_winter/hot_spring_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMothersHillHotSpringWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mothers_hill_middle_winter/hot_spring_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MOTHERS_HILL_HOT_SPRING_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MOTHERS_HILL_HOT_SPRING_WINTER_ANIMATION_FRAMES_FRAME_FILES

const u16 gUnk_FieldRenderResource_225[] = {
    0x4000, 0x4001,
    0x4002, 0x4003, 0x4004, 0x4005, 0x4006, 0x4007, 0x4008, 0x4009,
    0x400A, 0x400B, 0x400C, 0x400D, 0x400E, 0x400F,
};

const u16 gUnk_FieldRenderResource_226[] = {
    0x4394, 0x4395,
    0x4396, 0x4397, 0x4398, 0x4399, 0x439A, 0x439B, 0x439C, 0x439D,
    0x439E, 0x439F, 0x43A0, 0x43A1, 0x43A2, 0x43A3,
};

const u16 gMothersHillMiddleWinterLargeStoneTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle_winter/large_stone_tilemap.map");

#define MOTHERS_HILL_WATER_SURFACE_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mothers_hill_middle_winter/water_surface_animation_frame_00.4bpp", \
    "graphics/common/map/mothers_hill_middle_winter/water_surface_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MOTHERS_HILL_WATER_SURFACE_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gMothersHillWaterSurfaceWinterAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mothers_hill_middle_winter/water_surface_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMothersHillWaterSurfaceWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mothers_hill_middle_winter/water_surface_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MOTHERS_HILL_WATER_SURFACE_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MOTHERS_HILL_WATER_SURFACE_WINTER_ANIMATION_FRAMES_FRAME_FILES

#define MOTHERS_HILL_WATERFALL_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mothers_hill_middle_winter/waterfall_animation_frame_00.4bpp", \
    "graphics/common/map/mothers_hill_middle_winter/waterfall_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MOTHERS_HILL_WATERFALL_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gMothersHillWaterfallWinterAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mothers_hill_middle_winter/waterfall_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMothersHillWaterfallWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mothers_hill_middle_winter/waterfall_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MOTHERS_HILL_WATERFALL_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MOTHERS_HILL_WATERFALL_WINTER_ANIMATION_FRAMES_FRAME_FILES

const u16 gMothersHillMiddleWinterStumpTilemap[] = INCBIN_U16("graphics/common/map/mothers_hill_middle_winter/stump_tilemap.map");

const u16 gUnk_FieldRenderResource_134[] = {
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x1059, 0x3824,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1059, 0x381E,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x1058, 0x1059, 0x3818,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1002, 0x1059, 0x3818,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1059, 0x1859, 0x3018,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1058, 0x1059, 0x1058, 0x105A, 0x1859, 0x301E,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x1C66, 0x1C65, 0x1864, 0x1865, 0x1866,
    0x1002, 0x105A, 0x1002, 0x1058, 0x1059, 0x3024,
    0x1058, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1C62, 0x1C61, 0x185F, 0x1861, 0x1862,
    0x1059, 0x1058, 0x1059, 0x1002, 0x1059, 0x3024,
    0x1002, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1462, 0x1461, 0x105F, 0x1061, 0x1062,
    0x105A, 0x1002, 0x105A, 0x1059, 0x1859, 0x3824,
    0x1059, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1466, 0x1465, 0x1064, 0x1065, 0x1066,
    0x1058, 0x1059, 0x1058, 0x105A, 0x1058, 0x381E,
    0x105A, 0x1082, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x1058, 0x1002, 0x3818,
    0x1058, 0x105B, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1058, 0x105F, 0x105F, 0x105F, 0x105F,
    0x1059, 0x1058, 0x1059, 0x1002, 0x1059, 0x3818,
    0x1002, 0x1082, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105F, 0x105F, 0x105F, 0x105F,
    0x105A, 0x1002, 0x105A, 0x1059, 0x105A, 0x3018,
    0x224A, 0x1082, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F,
    0x105F, 0x105F, 0x105F, 0x105F, 0x1058, 0x301E,
    0x2261, 0x105B, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F,
    0x105F, 0x105F, 0x105D, 0x105D, 0x1002, 0x3024,
    0x2277, 0x1082, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105D,
    0x105D, 0x105D, 0x1059, 0x1058, 0x1059, 0x3024,
    0x224A, 0x105B, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x3024,
    0x2261, 0x1082, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3024,
    0x224A, 0x1082, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105A,
    0x1002, 0x105A, 0x1002, 0x105A, 0x3003, 0x381E,
    0x105D, 0x105E, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3000, 0x1001,
    0x1002, 0x3003, 0x3004, 0x3005, 0x3009, 0x300A,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x3006, 0x3007,
    0x3008, 0x3009, 0x300A, 0x300B, 0x300F, 0x3010,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x300C, 0x300D,
    0x300E, 0x300F, 0x3010, 0x3011, 0x3016, 0x3016,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x3012, 0x3013,
    0x3014, 0x3015, 0x3016, 0x3017, 0x301C, 0x301C,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3018, 0x3019,
    0x301A, 0x301B, 0x301C, 0x301D, 0x3029, 0x3023,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x301E, 0x301F,
    0x3020, 0x3021, 0x3022, 0x3023, 0x3023, 0x3029,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x3024, 0x3025,
    0x3026, 0x3027, 0x3028, 0x3029, 0x3029, 0x3023,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105A, 0x1002, 0x105A,
    0x1C66, 0x1C65, 0x1864, 0x1865, 0x1866, 0x105A, 0x3024, 0x3025,
    0x3026, 0x3027, 0x3028, 0x3029, 0x3023, 0x3029,
    0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x1058, 0x1059, 0x1058,
    0x1C62, 0x1C61, 0x185F, 0x1861, 0x1862, 0x1058, 0x3824, 0x3825,
    0x3826, 0x3827, 0x3828, 0x3829, 0x3029, 0x3023,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002,
    0x1462, 0x1461, 0x105F, 0x1061, 0x1062, 0x1859, 0x381E, 0x381F,
    0x3820, 0x3821, 0x3822, 0x3823, 0x3023, 0x3029,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059,
    0x1466, 0x1465, 0x1064, 0x1065, 0x1066, 0x1059, 0x3818, 0x3819,
    0x381A, 0x381B, 0x3023, 0x3023, 0x3029, 0x3023,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x3824, 0x3825, 0x3826,
    0x3827, 0x3828, 0x3829, 0x3023, 0x3023, 0x3029,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x381E, 0x381F, 0x3820,
    0x3821, 0x3822, 0x3023, 0x3029, 0x3029, 0x3023,
    0x105A, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1002,
    0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x3818, 0x3819, 0x381A,
    0x381B, 0x3829, 0x3029, 0x3023, 0x3023, 0x3029,
    0x1058, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105D, 0x1059,
    0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3018, 0x3019, 0x301A,
    0x301B, 0x3829, 0x3023, 0x3029, 0x3029, 0x3023,
    0x1002, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1002, 0x105A,
    0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x3018, 0x3019, 0x301A,
    0x301B, 0x3023, 0x3029, 0x3023, 0x3023, 0x3029,
    0x1059, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1059, 0x1058,
    0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x301E, 0x301F, 0x3020,
    0x3021, 0x3022, 0x3023, 0x3029, 0x3029, 0x3023,
};

const u16 gUnk_FieldRenderResource_135[] = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x519A, 0x5216, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x519B, 0x5230, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x2215, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x222F, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x9159, 0x915A, 0x915B, 0x03FF, 0x03FF,
    0x2247, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x916E, 0x916F, 0x9170, 0x03FF, 0x03FF,
    0x225E, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50EB, 0x50EC, 0x50EC, 0x50EC,
    0x50EC, 0x9187, 0x9188, 0x9189, 0x03FF, 0x03FF,
    0x225E, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5108, 0x5109, 0x5109, 0x5109,
    0x5109, 0x9159, 0x915A, 0x915B, 0x03FF, 0x03FF,
    0x2274, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5108, 0x5109, 0x5109, 0x5109,
    0x5109, 0x916E, 0x916F, 0x9170, 0x03FF, 0x03FF,
    0x224A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x51B1, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x5109,
    0x5109, 0x9187, 0x9188, 0x9189, 0x03FF, 0x03FF,
    0x2261, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x519E, 0x519F, 0x51A0, 0x519F, 0x51A0, 0x519F, 0x51C6, 0x5120,
    0x5120, 0x5121, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x2277, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x51B1, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x51B2, 0x55B1, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x224A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x519E, 0x519F, 0x51A0, 0x519F, 0x51A0, 0x519F, 0x559E, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x2261, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x51B1, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x51B2, 0x55B1, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x224A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x59C3, 0x59C4, 0x59C3, 0x59C4, 0x59C3, 0x59C4, 0x599C, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x519C, 0x519D, 0x519C, 0x519D, 0x599C, 0x599D, 0x519C, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x03FF,
    0x03FF, 0x519A, 0x5216, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x599C, 0x51C4, 0x51C3, 0x51C4, 0x51C3, 0x51C4, 0x51C3, 0x03FF,
    0x03FF, 0x519B, 0x5230, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x9159, 0x915A, 0x915B, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x916E, 0x916F, 0x9170, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x9187, 0x9188, 0x9189, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x9159, 0x915A, 0x915B, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x50EB, 0x50EC, 0x50EC, 0x916E, 0x916F, 0x9170, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x5108, 0x5109, 0x5109, 0x9187, 0x9188, 0x9189, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x5108, 0x5109, 0x5109, 0x5109, 0x510A, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x5108, 0x5109, 0x5109, 0x5109, 0x510A, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x511F, 0x5120, 0x5120, 0x5120, 0x5121, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_136[] = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x528C, 0x528D, 0x528E, 0x528F, 0x5290, 0x52B8,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x5298, 0x5299, 0x529A, 0x529B, 0x529C, 0x529D,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x52A6, 0x52A7, 0x52A8, 0x52A9, 0x52AA, 0x52AB,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x52B6, 0x52B7, 0x5095, 0x5096, 0x5097, 0x5098,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x50A5, 0x50A6, 0x50A7, 0x50A8, 0x50A9, 0x50AA,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x528C,
    0x528D, 0x528E, 0x528F, 0x5290, 0x52B8, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5298,
    0x5299, 0x529A, 0x529B, 0x529C, 0x529D, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x52A6,
    0x52A7, 0x52A8, 0x52A9, 0x52AA, 0x52AB, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x52B6,
    0x52B7, 0x5095, 0x5096, 0x5097, 0x5098, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50A5,
    0x50A6, 0x50A7, 0x50A8, 0x50A9, 0x50AA, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_128[] = {
    0x1058, 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x3829, 0x3029,
    0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x1859, 0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x3823, 0x3023,
    0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x1059, 0x3818, 0x3819, 0x381A, 0x381B, 0x3023, 0x3023, 0x3029,
    0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x5291, 0x5286, 0x5287,
    0x5286, 0x5282, 0x5289, 0x528A, 0x5289, 0x528A, 0x5297, 0x3023,
    0x3029,
    0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x5291, 0x5286, 0x5287,
    0x5292, 0x5288, 0x52B5, 0x5296, 0x5289, 0x528A, 0x5297, 0x80B4,
    0x3023,
    0x3818, 0x3819, 0x381A, 0x381B, 0x3829, 0x5291, 0x5292, 0x5293,
    0x803D, 0x803E, 0x803F, 0x5294, 0x5295, 0x5296, 0x5297, 0x80FE,
    0x3029,
    0x3018, 0x3019, 0x301A, 0x301B, 0x3829, 0x529F, 0x52A0, 0x52A1,
    0x8040, 0x8041, 0x8042, 0x92A2, 0x92A3, 0x52A4, 0x52A5, 0x80CB,
    0x3023,
    0x3018, 0x3019, 0x301A, 0x301B, 0x3023, 0x80DF, 0x52B0, 0x52B1,
    0x8043, 0x8044, 0x8045, 0x92B2, 0x92B3, 0x52B4, 0x80D5, 0x80E2,
    0x3029,
    0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x80FB, 0x50A0, 0x50A1,
    0x8046, 0x8047, 0x8048, 0x50A2, 0x50A3, 0x50A4, 0x80EF, 0x80FE,
    0x3023,
    0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x80C8, 0x80C0, 0x80D2,
    0x80D2, 0x80D3, 0x80D2, 0x80D3, 0x80D2, 0x80D3, 0x80C1, 0x80CB,
    0x3029,
    0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x80DF, 0x80E0, 0x80E0,
    0x80E1, 0x80E0, 0x80E0, 0x80E1, 0x80E0, 0x80E0, 0x80E1, 0x80E2,
    0x3023,
    0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x80FB, 0x80FC, 0x80FC,
    0x80FD, 0x80FC, 0x80FC, 0x80FD, 0x80FC, 0x80FC, 0x80FD, 0x80FE,
    0x3029,
    0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x3029, 0x3023, 0x3023,
    0x3029, 0x3023, 0x3029, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x318E, 0x318F, 0x358F,
    0x318F, 0x358F, 0x318F, 0x358F, 0x318F, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x31A4, 0x31A4, 0x31A4,
    0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x381E, 0x3825, 0x3826, 0x3827, 0x3828, 0x3023, 0x3029, 0x3029,
    0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x3818, 0x381F, 0x3820, 0x3821, 0x3822, 0x3029, 0x3023, 0x3023,
    0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x3023, 0x3029, 0x3029,
    0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x3818, 0x3819, 0x302F, 0x3030, 0x318F, 0x358F, 0x318F, 0x358F,
    0x318F, 0x358F, 0x318F, 0x358F, 0x318F, 0x358F, 0x318F, 0x358F,
    0x3029,
    0x3018, 0x3019, 0x3032, 0x3033, 0x31A4, 0x31A4, 0x31A4, 0x31A4,
    0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4,
    0x3023,
};

const u16 gUnk_FieldRenderResource_129[] = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x5280, 0x52AF, 0x5283, 0x5284, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5280, 0x5281,
    0x5286, 0x5282, 0x5289, 0x528A, 0x5283, 0x5284, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5285, 0x5286, 0x5287,
    0x5286, 0x5282, 0x5289, 0x528A, 0x5289, 0x528A, 0x528B, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6171, 0x6172, 0x6173, 0x6174,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6171, 0x6172, 0x6173, 0x6174,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x618A, 0x618B, 0x618C, 0x618D,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x618A, 0x618B, 0x618C, 0x618D,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61A1, 0x61A2, 0x61A3,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61A1, 0x61A2, 0x61A3,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61B4, 0x61B5, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61B4, 0x61B5, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8112, 0x8113, 0x8114,
    0x8113, 0x8114, 0x8113, 0x8114, 0x8115, 0x80C9, 0x80CA, 0x80CB,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x817D, 0x817B, 0x817D,
    0x817B, 0x817D, 0x817B, 0x817D, 0x80DF, 0x80E0, 0x80E1, 0x80E2,
    0x03FF,
    0x8129, 0x812B, 0x812C, 0x812D, 0x812B, 0x812C, 0x812D, 0x812B,
    0x812C, 0x812D, 0x812B, 0x812C, 0x80BC, 0x80BD, 0x80BE, 0x80BF,
    0x03FF,
    0x813A, 0x813C, 0x813D, 0x813E, 0x813C, 0x813D, 0x813E, 0x813C,
    0x813D, 0x813E, 0x813C, 0x813D, 0x813E, 0x813C, 0x813D, 0x813B,
    0x03FF,
    0x814E, 0x8150, 0x8151, 0x8152, 0x8150, 0x8151, 0x8152, 0x8150,
    0x8151, 0x8152, 0x8150, 0x8151, 0x8152, 0x8150, 0x8151, 0x814F,
    0x03FF,
    0x8164, 0x8166, 0x8167, 0x8168, 0x8166, 0x8167, 0x8168, 0x8166,
    0x8167, 0x8168, 0x8166, 0x8167, 0x8168, 0x8166, 0x8167, 0x8165,
    0x03FF,
    0x817A, 0x817B, 0x817D, 0x817B, 0x817D, 0x817B, 0x817D, 0x817B,
    0x817D, 0x817B, 0x817D, 0x817B, 0x817D, 0x817B, 0x817D, 0x817C,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
};

const u16 gUnk_FieldRenderResource_139[] = {
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105B,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105B,
    0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105B,
    0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105E,
};

const u16 gUnk_FieldRenderResource_140[] = {
    0x9049, 0x904A, 0x904A, 0x904A, 0x504B, 0x03FF,
    0x904C, 0x904D, 0x904D, 0x904D, 0x504E, 0x03FF,
    0x504F, 0x5050, 0x5050, 0x5050, 0x5051, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

#define MINERAL_BEACH_SURF_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mineral_beach/surf_animation_frame_00.4bpp", \
    "graphics/common/map/mineral_beach/surf_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MINERAL_BEACH_SURF_ANIMATION_FRAMES_FRAME_FILES)];
} gMineralBeachSurfAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mineral_beach/surf_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMineralBeachSurfAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mineral_beach/surf_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MINERAL_BEACH_SURF_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MINERAL_BEACH_SURF_ANIMATION_FRAMES_FRAME_FILES

const u16 gUnk_FieldRenderResource_132[] = {
    0x1002, 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x3829, 0x3029,
    0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x10D5, 0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x3823, 0x3023,
    0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x10C7, 0x3818, 0x3819, 0x381A, 0x381B, 0x3023, 0x3023, 0x3029,
    0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x505B, 0x5057, 0x5057,
    0x5057, 0x5052, 0x5059, 0x5059, 0x5059, 0x5059, 0x5059, 0x3023,
    0x3029,
    0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x505B, 0x5057, 0x5057,
    0x505C, 0x5058, 0x5073, 0x5060, 0x5059, 0x5059, 0x5059, 0x808A,
    0x3023,
    0x3018, 0x3019, 0x381A, 0x381B, 0x3829, 0x505B, 0x505C, 0x505D,
    0x803D, 0x803E, 0x803F, 0x505E, 0x505F, 0x5060, 0x5059, 0x80AE,
    0x3029,
    0x3018, 0x3019, 0x301A, 0x301B, 0x3829, 0x5062, 0x5063, 0x5064,
    0x8040, 0x8041, 0x8042, 0x9065, 0x9066, 0x5067, 0x5068, 0x8095,
    0x3023,
    0x3018, 0x3019, 0x301A, 0x301B, 0x3023, 0x8094, 0x506E, 0x506F,
    0x8043, 0x8044, 0x8045, 0x9070, 0x9071, 0x8072, 0x113E, 0x80A0,
    0x3029,
    0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x809F, 0x507B, 0x507C,
    0x8046, 0x8047, 0x8048, 0x507D, 0x507E, 0x507F, 0x113E, 0x80AE,
    0x3023,
    0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x8094, 0x113F, 0x1154,
    0x1154, 0x1154, 0x1154, 0x1154, 0x1154, 0x1152, 0x1153, 0x8095,
    0x3029,
    0x301E, 0x301F, 0x3026, 0x3027, 0x3028, 0x809F, 0x8057, 0x8057,
    0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x80A0,
    0x3023,
    0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x80AD, 0x8057, 0x8057,
    0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x80AE,
    0x3029,
    0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x3029, 0x3023, 0x3023,
    0x3029, 0x3023, 0x3029, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x311D, 0x311E, 0x351E,
    0x311E, 0x351E, 0x311E, 0x351E, 0x311E, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x3130, 0x3131, 0x3134,
    0x3131, 0x3134, 0x3131, 0x3134, 0x3131, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x381E, 0x3825, 0x3826, 0x3827, 0x3828, 0x3023, 0x3029, 0x3029,
    0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029,
    0x3023,
    0x3818, 0x381F, 0x3820, 0x3821, 0x3822, 0x3029, 0x3023, 0x3023,
    0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023,
    0x3029,
    0x3818, 0x381F, 0x3820, 0x3821, 0x3822, 0x3029, 0x3023, 0x3023,
    0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023,
    0x3023,
    0x381E, 0x3019, 0x302F, 0x3030, 0x311E, 0x351E, 0x311E, 0x351E,
    0x311E, 0x351E, 0x311E, 0x351E, 0x311E, 0x351E, 0x311E, 0x351E,
    0x3029,
    0x3018, 0x3019, 0x3032, 0x3033, 0x3130, 0x3130, 0x3130, 0x3130,
    0x3130, 0x3130, 0x3130, 0x3130, 0x3130, 0x3130, 0x3130, 0x3130,
    0x3029,
};

const u16 gUnk_FieldRenderResource_133[] = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x53FF, 0x504F,
    0x5050, 0x506D, 0x5053, 0x5054, 0x5055, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x504F, 0x5050, 0x5051,
    0x5057, 0x5052, 0x5059, 0x5059, 0x5053, 0x5054, 0x5055, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5056, 0x5057, 0x5057,
    0x5057, 0x5052, 0x5059, 0x5059, 0x5059, 0x5059, 0x505A, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x505B, 0x5057, 0x5057,
    0x5057, 0x5052, 0x5059, 0x5059, 0x5059, 0x5059, 0x5059, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50F2, 0x50F3, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50F2, 0x50F3, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5105, 0x5106, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5105, 0x5106, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x511B, 0x511C, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x511B, 0x511C, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x80BD, 0x80F9, 0x80FA,
    0x80F9, 0x80FA, 0x80F9, 0x80FA, 0x80BE, 0x8057, 0x8057, 0x8095,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x810F, 0x810D, 0x810F,
    0x810D, 0x810F, 0x810D, 0x810F, 0x809F, 0x8057, 0x8057, 0x80A0,
    0x03FF,
    0x80CA, 0x80CD, 0x80CB, 0x80CD, 0x80CB, 0x80CC, 0x80CD, 0x80CB,
    0x80CC, 0x80CD, 0x80CB, 0x80CC, 0x80CD, 0x8057, 0x8057, 0x8095,
    0x03FF,
    0x80DB, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057,
    0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8095,
    0x03FF,
    0x80E9, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057,
    0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x80A0,
    0x03FF,
    0x80F6, 0x80FA, 0x80F8, 0x80FA, 0x80F8, 0x80F9, 0x80FA, 0x80F8,
    0x80F9, 0x80FA, 0x80F8, 0x80F9, 0x80FA, 0x80F8, 0x80F9, 0x80F7,
    0x03FF,
    0x810C, 0x810D, 0x810F, 0x810D, 0x810F, 0x810D, 0x810F, 0x810D,
    0x810F, 0x810D, 0x810F, 0x810D, 0x810F, 0x810D, 0x810F, 0x810E,
    0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF,
};

#define MINERAL_BEACH_SURF_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/mineral_beach_winter/surf_animation_frame_00.4bpp", \
    "graphics/common/map/mineral_beach_winter/surf_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(MINERAL_BEACH_SURF_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gMineralBeachSurfWinterAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/mineral_beach_winter/surf_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gMineralBeachSurfWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/mineral_beach_winter/surf_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(MINERAL_BEACH_SURF_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef MINERAL_BEACH_SURF_WINTER_ANIMATION_FRAMES_FRAME_FILES

#define INDOOR_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES \
    "graphics/common/map/farmhouse/indoor_shipment_box_deposit_frame_00.4bpp", \
    "graphics/common/map/farmhouse/indoor_shipment_box_deposit_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(INDOOR_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES)];
} gIndoorShipmentBoxDepositFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farmhouse/indoor_shipment_box_deposit_frame_00.4bpp") / 32,
    .frame_count = sizeof(gIndoorShipmentBoxDepositFrames.tiles) / INCBIN_SIZE("graphics/common/map/farmhouse/indoor_shipment_box_deposit_frame_00.4bpp"),
    .tiles = INCBIN_U8(INDOOR_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES),
};
#undef INDOOR_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES

#define CHURCH_SIDE_WALL_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/church/church_side_wall_animation_frame_00.4bpp", \
    "graphics/common/map/church/church_side_wall_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(CHURCH_SIDE_WALL_ANIMATION_FRAMES_FRAME_FILES)];
} gChurchSideWallAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/church/church_side_wall_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gChurchSideWallAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/church/church_side_wall_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(CHURCH_SIDE_WALL_ANIMATION_FRAMES_FRAME_FILES),
};
#undef CHURCH_SIDE_WALL_ANIMATION_FRAMES_FRAME_FILES

const u16 gUnk_FieldRenderResource_211[] = {
    0xB000, 0xB001, 0xB002,
    0xB003, 0xB004, 0xB005,
    0xB006, 0xB007, 0xB008,
    0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_214[] ALIGN(4) = {
    0xB020, 0xB021, 0xB022,
    0xB023, 0xB3FF, 0xB024,
    0xB025, 0xB3FF, 0xB026,
    0xB027, 0xB3FF, 0xB028,
    0xB029, 0xB02A, 0xB02B,
};

const u16 gUnk_FieldRenderResource_207[] ALIGN(4) = {
    0xB000, 0xB001, 0xB002,
    0xB003, 0xB004, 0xB005,
    0xB006, 0xB007, 0xB008,
    0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_210[] ALIGN(4) = {
    0xB020, 0xB021, 0xB022,
    0xB023, 0xB3FF, 0xB024,
    0xB025, 0xB3FF, 0xB026,
    0xB027, 0xB3FF, 0xB028,
    0xB029, 0xB02A, 0xB02B,
};

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_002_FRAME_FILES \
    "graphics/common/map/farm/doghouse_style_frame_00.4bpp", \
    "graphics/common/map/farm/doghouse_style_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_002_FRAME_FILES)];
} gUnk_FarmHouseTilePatchResource_002 ALIGN(4) = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/doghouse_style_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchResource_002.tiles) / INCBIN_SIZE("graphics/common/map/farm/doghouse_style_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_002_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_002_FRAME_FILES

const u16 gCoopLevel1PatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/chicken_coop_upgrade_1/patch_tilemap_layer_0.map");

const u16 gCoopLevel1PatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/chicken_coop_upgrade_1/patch_tilemap_layer_1.map");

const u16 gCoopLevel1PatchTilemapLayer2[] = INCBIN_U16("graphics/common/map/chicken_coop_upgrade_1/patch_tilemap_layer_2.map");

const u16 gCoopLevel0PatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/chicken_coop/patch_tilemap_layer_0.map");

const u16 gCoopLevel0PatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/chicken_coop/patch_tilemap_layer_1.map");

const u16 gCoopLevel0PatchTilemapLayer2[] = INCBIN_U16("graphics/common/map/chicken_coop/patch_tilemap_layer_2.map");

const u16 gFarmHouseLevel2PatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse_upgrade_2/patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel2PatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse_upgrade_2/patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel1PatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse_upgrade_1/patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel1PatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse_upgrade_1/patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel0PatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse/patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel0PatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/patch_tilemap_layer_1.map");

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_000_FRAME_FILES \
    "graphics/common/map/farm/mailbox_style_frame_00.4bpp", \
    "graphics/common/map/farm/mailbox_style_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_000_FRAME_FILES)];
} gUnk_FarmHouseTilePatchResource_000 = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/mailbox_style_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchResource_000.tiles) / INCBIN_SIZE("graphics/common/map/farm/mailbox_style_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_000_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_000_FRAME_FILES

#define FARM_RIVER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/farm/river_animation_frame_00.4bpp", \
    "graphics/common/map/farm/river_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_RIVER_ANIMATION_FRAMES_FRAME_FILES)];
} gFarmRiverAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/river_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gFarmRiverAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/farm/river_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(FARM_RIVER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef FARM_RIVER_ANIMATION_FRAMES_FRAME_FILES

const u16 gBarnLevel1PatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/barn_upgrade_1/patch_tilemap_layer_0.map");

const u16 gBarnLevel1PatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/barn_upgrade_1/patch_tilemap_layer_1.map");

const u16 gBarnLevel0PatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/barn/patch_tilemap_layer_0.map");

const u16 gBarnLevel0PatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/barn/patch_tilemap_layer_1.map");

#define FARM_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES \
    "graphics/common/map/farm/shipment_box_deposit_frame_00.4bpp", \
    "graphics/common/map/farm/shipment_box_deposit_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES)];
} gFarmShipmentBoxDepositFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/shipment_box_deposit_frame_00.4bpp") / 32,
    .frame_count = sizeof(gFarmShipmentBoxDepositFrames.tiles) / INCBIN_SIZE("graphics/common/map/farm/shipment_box_deposit_frame_00.4bpp"),
    .tiles = INCBIN_U8(FARM_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES),
};
#undef FARM_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES

#define FARM_WEST_RIVERBANK_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/farm/west_riverbank_animation_frame_00.4bpp", \
    "graphics/common/map/farm/west_riverbank_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_WEST_RIVERBANK_ANIMATION_FRAMES_FRAME_FILES)];
} gFarmWestRiverbankAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/west_riverbank_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gFarmWestRiverbankAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/farm/west_riverbank_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(FARM_WEST_RIVERBANK_ANIMATION_FRAMES_FRAME_FILES),
};
#undef FARM_WEST_RIVERBANK_ANIMATION_FRAMES_FRAME_FILES

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_004_FRAME_FILES \
    "graphics/common/map/farm/house_window_style_frame_00.4bpp", \
    "graphics/common/map/farm/house_window_style_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_004_FRAME_FILES)];
} gUnk_FarmHouseTilePatchResource_004 = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/house_window_style_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchResource_004.tiles) / INCBIN_SIZE("graphics/common/map/farm/house_window_style_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_004_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_004_FRAME_FILES

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_003_FRAME_FILES \
    "graphics/common/map/farm_winter/doghouse_style_frame_00.4bpp", \
    "graphics/common/map/farm_winter/doghouse_style_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_003_FRAME_FILES)];
} gUnk_FarmHouseTilePatchResource_003 = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm_winter/doghouse_style_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchResource_003.tiles) / INCBIN_SIZE("graphics/common/map/farm_winter/doghouse_style_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_003_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_003_FRAME_FILES

const u16 gCoopLevel1WinterPatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/chicken_coop_upgrade_1/winter_patch_tilemap_layer_0.map");

const u16 gCoopLevel1WinterPatchTilemapLayer1[] ALIGN(4) = INCBIN_U16("graphics/common/map/chicken_coop_upgrade_1/winter_patch_tilemap_layer_1.map");

const u16 gCoopLevel1WinterPatchTilemapLayer2[] ALIGN(4) = INCBIN_U16("graphics/common/map/chicken_coop_upgrade_1/winter_patch_tilemap_layer_2.map");

const u16 gCoopLevel0WinterPatchTilemapLayer0[] ALIGN(4) = INCBIN_U16("graphics/common/map/chicken_coop/winter_patch_tilemap_layer_0.map");

const u16 gCoopLevel0WinterPatchTilemapLayer1[] ALIGN(4) = INCBIN_U16("graphics/common/map/chicken_coop/winter_patch_tilemap_layer_1.map");

const u16 gCoopLevel0WinterPatchTilemapLayer2[] ALIGN(4) = INCBIN_U16("graphics/common/map/chicken_coop/winter_patch_tilemap_layer_2.map");

const u16 gFarmHouseLevel2WinterPatchTilemapLayer0[] ALIGN(4) = INCBIN_U16("graphics/common/map/farmhouse_upgrade_2/winter_patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel2WinterPatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse_upgrade_2/winter_patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel1WinterPatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse_upgrade_1/winter_patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel1WinterPatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse_upgrade_1/winter_patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel0WinterPatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse/winter_patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel0WinterPatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/winter_patch_tilemap_layer_1.map");

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_001_FRAME_FILES \
    "graphics/common/map/farm_winter/mailbox_style_frame_00.4bpp", \
    "graphics/common/map/farm_winter/mailbox_style_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_001_FRAME_FILES)];
} gUnk_FarmHouseTilePatchResource_001 = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm_winter/mailbox_style_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchResource_001.tiles) / INCBIN_SIZE("graphics/common/map/farm_winter/mailbox_style_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_001_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_001_FRAME_FILES

#define FARM_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/farm_winter/river_animation_frame_00.4bpp", \
    "graphics/common/map/farm_winter/river_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gFarmRiverWinterAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm_winter/river_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gFarmRiverWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/farm_winter/river_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(FARM_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef FARM_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES

const u16 gBarnLevel1WinterPatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/barn_upgrade_1/winter_patch_tilemap_layer_0.map");

const u16 gBarnLevel1WinterPatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/barn_upgrade_1/winter_patch_tilemap_layer_1.map");

const u16 gBarnLevel0WinterPatchTilemapLayer0[] = INCBIN_U16("graphics/common/map/barn/winter_patch_tilemap_layer_0.map");

const u16 gBarnLevel0WinterPatchTilemapLayer1[] = INCBIN_U16("graphics/common/map/barn/winter_patch_tilemap_layer_1.map");

#define FARM_SHIPMENT_BOX_DEPOSIT_WINTER_FRAMES_FRAME_FILES \
    "graphics/common/map/farm_winter/shipment_box_deposit_frame_00.4bpp", \
    "graphics/common/map/farm_winter/shipment_box_deposit_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_SHIPMENT_BOX_DEPOSIT_WINTER_FRAMES_FRAME_FILES)];
} gFarmShipmentBoxDepositWinterFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm_winter/shipment_box_deposit_frame_00.4bpp") / 32,
    .frame_count = sizeof(gFarmShipmentBoxDepositWinterFrames.tiles) / INCBIN_SIZE("graphics/common/map/farm_winter/shipment_box_deposit_frame_00.4bpp"),
    .tiles = INCBIN_U8(FARM_SHIPMENT_BOX_DEPOSIT_WINTER_FRAMES_FRAME_FILES),
};
#undef FARM_SHIPMENT_BOX_DEPOSIT_WINTER_FRAMES_FRAME_FILES

#define FARM_WEST_RIVERBANK_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/farm_winter/west_riverbank_animation_frame_00.4bpp", \
    "graphics/common/map/farm_winter/west_riverbank_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARM_WEST_RIVERBANK_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gFarmWestRiverbankWinterAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm_winter/west_riverbank_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gFarmWestRiverbankWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/farm_winter/west_riverbank_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(FARM_WEST_RIVERBANK_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef FARM_WEST_RIVERBANK_WINTER_ANIMATION_FRAMES_FRAME_FILES

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_005_FRAME_FILES \
    "graphics/common/map/farm_winter/house_window_style_frame_00.4bpp", \
    "graphics/common/map/farm_winter/house_window_style_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_005_FRAME_FILES)];
} gUnk_FarmHouseTilePatchResource_005 = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm_winter/house_window_style_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchResource_005.tiles) / INCBIN_SIZE("graphics/common/map/farm_winter/house_window_style_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_005_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_005_FRAME_FILES

const u16 gForestBranchesTilemap[] = INCBIN_U16("graphics/common/map/forest/branches_tilemap.map");

const u16 gForestSpringDayPalette[] = INCBIN_U16("graphics/common/map/forest/spring_day_palette.gbapal");

const u16 gForestSpringNightPalette[] = INCBIN_U16("graphics/common/map/forest/spring_night_palette.gbapal");

const u16 gForestFallDayPalette[] = INCBIN_U16("graphics/common/map/forest/fall_day_palette.gbapal");

const u16 gForestFallNightPalette[] = INCBIN_U16("graphics/common/map/forest/fall_night_palette.gbapal");

const u16 gForestStumpTilemap[] = INCBIN_U16("graphics/common/map/forest/stump_tilemap.map");

const u16 gForestWinterBranchesTilemap[] = INCBIN_U16("graphics/common/map/forest_winter/branches_tilemap.map");

const u16 gForestWinterStumpTilemap[] = INCBIN_U16("graphics/common/map/forest_winter/stump_tilemap.map");

const u16 gUnk_FieldRenderResource_154[] = {
    0xA3C2, 0xA3C3, 0xA3C6, 0xA3C7, 0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_219[] = {
    0x6000, 0x6001,
    0x6002, 0x6003, 0x6004, 0x6005, 0x6006, 0x6007, 0x6008, 0x6009,
    0x600A, 0x600B, 0x600C, 0x600D, 0x600E,
};

const u16 gUnk_FieldRenderResource_222[] ALIGN(4) = {
    0x600F, 0x6010,
    0x6011, 0x6012, 0x6013, 0x6014, 0x6015, 0x6016, 0x6017, 0x6018,
    0x6019, 0x601A, 0x601B, 0x601C, 0x601D,
};

const u16 gUnk_FieldRenderResource_157[] ALIGN(4) = {
    0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_151[] = {
    0xC3D0, 0xC3D1, 0xC3D6, 0xC3D7,
    0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_166[] = {
    0x60A0, 0x73A0, 0x73A1, 0x73A2, 0x03FF, 0x73A0,
    0x73A1, 0x73A2, 0x60A1, 0x60C0, 0x73AC, 0x73AD, 0x73AE, 0x03FF,
    0x73AC, 0x73AD, 0x73AE, 0x60C1, 0x60A0, 0x73AF, 0x73B0, 0x73B1,
    0x03FF, 0x73AF, 0x73B0, 0x73B1, 0x60A1, 0x60E0, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x60E1, 0x6100, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6101,
};

const u16 gUnk_FieldRenderResource_160[] ALIGN(4) = {
    0x60A0, 0x93F4, 0x93F5, 0x93F6, 0x03FF, 0x93F4, 0x93F5, 0x93F6,
    0x60A1, 0x60C0, 0x93F7, 0x93F8, 0x93F9, 0x03FF, 0x93F7, 0x93F8,
    0x93F9, 0x60C1, 0x60A0, 0x93FA, 0x93FB, 0x93FC, 0x03FF, 0x93FA,
    0x93FB, 0x93FC, 0x60A1, 0x60E0, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x60E1, 0x6100, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6101,
};

const u16 gUnk_FieldRenderResource_163[] ALIGN(4) = {
    0x60A0, 0x83A9,
    0x83AA, 0x83AB, 0x03FF, 0x83A9, 0x83AA, 0x83AB, 0x60A1, 0x60C0,
    0x83A3, 0x83A4, 0x83A5, 0x03FF, 0x83A3, 0x83A4, 0x83A5, 0x60C1,
    0x60A0, 0x83A6, 0x83A7, 0x83A8, 0x03FF, 0x83A6, 0x83A7, 0x83A8,
    0x60A1, 0x60E0, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x60E1, 0x6100, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x6101,
};

const u16 gCoopIncubatorTilemapLayer1[] ALIGN(4) = INCBIN_U16("graphics/common/map/chicken_coop/incubator_layer_1.map");

const u16 gCoopFeedTroughTilemapLayer1[] = INCBIN_U16("graphics/common/map/chicken_coop/feed_trough_layer_1.map");

const u16 gUnk_FieldRenderResource_106[] = {
    0x306F, 0x3070, 0x3071, 0x3012,
    0x300F, 0x3010, 0x808C, 0x808D, 0x808E, 0x80A2, 0x80A0, 0x80A1,
    0x80B4, 0x80B2, 0x80B3,
};

const u16 gUnk_FieldRenderResource_107[] ALIGN(4) = {
    0x301B, 0x301C, 0x301D, 0x3029,
    0x302A, 0x302B, 0x303D, 0x303E, 0x303F, 0x3050, 0x3051, 0x3052,
    0x03FF, 0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_203[] ALIGN(4) = {
    0xB000, 0xB001, 0xB002, 0xB003,
    0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_206[] ALIGN(4) = {
    0xB020, 0xB021, 0xB022, 0xB023,
    0xB3FF, 0xB024, 0xB025, 0xB3FF, 0xB026, 0xB027, 0xB3FF, 0xB028,
    0xB029, 0xB02A, 0xB02B,
};

const u16 gUnk_FieldRenderResource_199[] ALIGN(4) = {
    0xB00F, 0xB010, 0xB011, 0xB012,
    0xB013, 0xB014, 0xB015, 0xB016, 0xB017, 0xB018, 0xB019, 0xB01A,
    0xB01B, 0xB01C, 0xB01D,
};

const u16 gUnk_FieldRenderResource_202[] ALIGN(4) = {
    0xB020, 0xB021, 0xB022, 0xB023,
    0xB3FF, 0xB024, 0xB025, 0xB3FF, 0xB026, 0xB027, 0xB3FF, 0xB028,
    0xB029, 0xB02A, 0xB02B,
};

const u16 gUnk_FieldRenderResource_179[] ALIGN(4) = {
    0xB000, 0xB001, 0xB002, 0xB003,
    0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_182[] ALIGN(4) = {
    0xB010, 0xB011, 0xB012, 0xB013,
    0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018,
    0xB019, 0xB01A, 0xB01B,
};

const u16 gUnk_FieldRenderResource_187[] ALIGN(4) = {
    0xB000, 0xB001, 0xB002, 0xB003,
    0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_190[] ALIGN(4) = {
    0xB010, 0xB011, 0xB012, 0xB013,
    0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018,
    0xB019, 0xB01A, 0xB01B,
};

const u16 gUnk_FieldRenderResource_183[] ALIGN(4) = {
    0xB000, 0xB001, 0xB002, 0xB003,
    0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_186[] ALIGN(4) = {
    0xB010, 0xB011, 0xB012, 0xB013,
    0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018,
    0xB019, 0xB01A, 0xB01B,
};

const u16 gUnk_FieldRenderResource_169[] ALIGN(4) = {
    0x30D6, 0x30D7, 0x30D8, 0x1025,
    0x1026, 0x1025, 0x1040, 0x1041, 0x1040, 0x1025, 0x1026, 0x1025,
};

const u16 gUnk_FieldRenderResource_170[] = {
    0x90EF, 0x90F0, 0x90F1, 0x910C, 0x910D, 0x910E, 0x9127, 0x9128,
    0x9129, 0x9141, 0x9142, 0x9143,
};

const u16 gUnk_FieldRenderResource_195[] = {
    0xB000, 0xB001, 0xB002, 0xB003,
    0xB01C, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_198[] ALIGN(4) = {
    0xB010, 0xB011, 0xB012, 0xB013,
    0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018,
    0xB019, 0xB01A, 0xB01B,
};

const u16 gUnk_FieldRenderResource_191[] ALIGN(4) = {
    0xB000, 0xB001, 0xB002, 0xB003,
    0xB01C, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B,
    0xB00C, 0xB00D, 0xB00E,
};

const u16 gUnk_FieldRenderResource_194[] ALIGN(4) = {
    0xB010, 0xB011, 0xB012, 0xB013,
    0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018,
    0xB019, 0xB01A, 0xB01B,
};

const u16 gUnk_FieldRenderResource_103[] ALIGN(4) = {
    0x6053, 0x6054, 0x6055, 0x6056,
    0x6057, 0x6058, 0x6059, 0x605A, 0x605B, 0x605C, 0x605D, 0x605E,
    0x605F, 0x6060, 0x6061,
};

const u16 gUnk_FieldRenderResource_102[] ALIGN(4) = {
    0x6062, 0x6063, 0x6064, 0x6065,
    0x6066, 0x6067, 0x6068, 0x6069, 0x606A, 0x606B, 0x606C, 0x606D,
    0x606E, 0x606F, 0x6070,
};

const u16 gUnk_FieldRenderResource_089[] ALIGN(4) = {
    0x3092, 0x3093, 0x3109, 0x310A,
    0x3094, 0x3095, 0x30AC, 0x30AD, 0x3124, 0x3125, 0x30AE, 0x30AF,
    0x3036, 0x3037, 0x3038, 0x3037, 0x3038, 0x3039, 0x303A, 0x303B,
    0x303C, 0x303B, 0x303C, 0x303D, 0x303E, 0x303F, 0x3040, 0x303F,
    0x3040, 0x3041, 0x30C5, 0x30C6, 0x30C7, 0x30C6, 0x30C7, 0x30C8,
    0x30E3, 0x30E4, 0x30E5, 0x30E4, 0x30E5, 0x30E6, 0x120F, 0x1210,
    0x122C, 0x1210, 0x120F, 0x1214,
};

const u16 gUnk_FieldRenderResource_099[] = {
    0x03FF, 0x5071, 0x5072, 0x03FF,
    0x507D, 0x507E, 0x03FF, 0x508F, 0x5090, 0x03FF, 0x50A9, 0x50AA,
    0x1214, 0x50C2, 0x50C3, 0x1216, 0x120F, 0x122C,
};

const u16 gUnk_FieldRenderResource_082[] = {
    0x2119, 0x211A,
    0x211B, 0x2118, 0x2119, 0x211A, 0x211B, 0x2118, 0x2119, 0x211A,
    0x2132, 0x2133, 0x2134, 0x2131, 0x2132, 0x2133, 0x2134, 0x2131,
    0x2132, 0x2133, 0x2147, 0x2148, 0x2149, 0x2146, 0x2147, 0x2148,
    0x2149, 0x2146, 0x2147, 0x2148, 0x2158, 0x2157, 0x2158, 0x2157,
    0x2158, 0x2157, 0x2158, 0x2157, 0x2157, 0x2158, 0x2165, 0x50DF,
    0x50E0, 0x514B, 0x514C, 0x514B, 0x514C, 0x50E1, 0x50E2, 0x2166,
    0x4178, 0x50FC, 0x50FD, 0x515A, 0x515B, 0x515A, 0x515B, 0x5116,
    0x5117, 0x4179, 0x1214, 0x5114, 0x5115, 0x5169, 0x516A, 0x516B,
    0x516C, 0x512F, 0x5130, 0x1217, 0x1224, 0x512D, 0x512E, 0x517C,
    0x517D, 0x517E, 0x517F, 0x5144, 0x5145, 0x1213, 0x1212, 0x512D,
    0x512E, 0x2173, 0x2174, 0x2175, 0x2176, 0x50E1, 0x50E2, 0x120D,
    0x1224, 0x5114, 0x5115, 0x2187, 0x2188, 0x2189, 0x218A, 0x50FE,
    0x50FF, 0x1223, 0x1212, 0x512D, 0x512E, 0x21A1, 0x21A2, 0x21A3,
    0x21A4, 0x50E1, 0x50E2, 0x1211, 0x1224, 0x5142, 0x5143, 0x21BF,
    0x21C0, 0x21C1, 0x21C2, 0x50FE, 0x50FF, 0x1223, 0x1212, 0x5153,
    0x5154, 0x21DA, 0x21DB, 0x21DC, 0x21DD, 0x5155, 0x5156, 0x1211,
    0x1224, 0x5162, 0x5163, 0x21F1, 0x21F2, 0x21F3, 0x21F4, 0x5162,
    0x5163, 0x1223, 0x1216, 0x122C, 0x1210, 0x1215, 0x11F5, 0x11F6,
    0x1216, 0x120F, 0x162C, 0x1215,
};

const u16 gUnk_FieldRenderResource_083[] = {
    0x03FF, 0x03FF, 0x03FF, 0x6139,
    0x613A, 0x6139, 0x613A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x614D, 0x614E, 0x614D, 0x614E, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x615C, 0x615D, 0x615C, 0x615D, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5139, 0x513A, 0x5139,
    0x513A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xC23D, 0xC23E, 0xB239,
    0xB23A, 0xB235, 0xB236, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xC23F,
    0xC240, 0xB23B, 0xB23C, 0xB237, 0xB238, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0xC241, 0xC242, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0xC243, 0xC244, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xD245, 0xD246, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0xB231, 0xB232, 0x03FF, 0x03FF, 0xD247,
    0xD248, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xB233, 0xB234, 0x03FF,
    0x03FF, 0xE249, 0xE24A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xB22D,
    0xB22E, 0x03FF, 0x03FF, 0xE24B, 0xE24C, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0xB22F, 0xB230, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF,
};

const u16 gUnk_FieldRenderResource_096[] = {
    0x207A, 0x207B, 0x207C, 0x208A, 0x208B, 0x208C,
    0x20A4, 0x20A5, 0x20A6, 0x20B8, 0x20B9, 0x20BA,
};

const u16 gUnk_FieldRenderResource_070[] = {
    0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0xA008, 0xA009, 0xA00A, 0xA00B, 0xA00C, 0xA00D,
    0xA00E, 0xA00F,
};

const u16 gUnk_FieldRenderResource_071[] = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

const u16 gFarmhouseRecordPlayerEmptyTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/record_player_empty_layer_1.map");

const u16 gFarmhouseRecordPlayerEmptyTilemapLayer2[] = INCBIN_U16("graphics/common/map/farmhouse/record_player_empty_layer_2.map");

const u16 gFarmhouseRecordPlayerWithAlbumTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/record_player_with_album_layer_1.map");

const u16 gFarmhouseRecordPlayerWithAlbumTilemapLayer2[] = INCBIN_U16("graphics/common/map/farmhouse/record_player_with_album_layer_2.map");

const u16 gFarmhouseCookingRestoreTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse/cooking_restore_layer_0.map");

const u16 gFarmhouseCookingRestoreTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/cooking_restore_layer_1.map");

const u16 gFarmhouseCookingMenuTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse/cooking_menu_layer_0.map");

const u16 gFarmhouseCookingMenuTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/cooking_menu_layer_1.map");

const u16 gUnk_FieldRenderResource_092[] = {
    0x818C, 0x818D,
    0x858D, 0x818D, 0x858D, 0x818D, 0x858D, 0x818D, 0x858D, 0x818D,
    0x858D, 0x858C, 0x81A5, 0x81A6, 0x81A7, 0x81A6, 0x81A7, 0x81A6,
    0x81A7, 0x81A6, 0x81A7, 0x81A6, 0x81A7, 0x85A5, 0x89A5, 0x81C3,
    0x81C4, 0x81C3, 0x81C4, 0x81C3, 0x81C4, 0x81C3, 0x81C4, 0x81C3,
    0x81C4, 0x8DA5, 0x81A5, 0x81A6, 0x8194, 0x8192, 0x8193, 0x8192,
    0x8193, 0x8192, 0x8193, 0x8594, 0x81A7, 0x85A5, 0x89A5, 0x81C3,
    0x81AE, 0x81AC, 0x50F4, 0x50F5, 0x50F6, 0x50F7, 0x81AD, 0x85AE,
    0x81C4, 0x8DA5, 0x81A5, 0x81A6, 0x8194, 0x8192, 0x5110, 0x5111,
    0x5112, 0x5113, 0x8193, 0x8594, 0x81A7, 0x85A5, 0x89A5, 0x81C3,
    0x81AE, 0x81AC, 0x81AD, 0x81AC, 0x81AD, 0x81AC, 0x81AD, 0x85AE,
    0x81C4, 0x8DA5, 0x81A5, 0x81A6, 0x8194, 0x8192, 0x8193, 0x8192,
    0x8193, 0x8192, 0x8193, 0x8594, 0x81A7, 0x85A5, 0x89A5, 0x81C3,
    0x81C9, 0x81C7, 0x81C8, 0x81C7, 0x81C8, 0x81C7, 0x81C8, 0x85C9,
    0x81C4, 0x8DA5, 0x898C, 0x898D, 0x8D8D, 0x898D, 0x8D8D, 0x898D,
    0x8D8D, 0x898D, 0x8D8D, 0x898D, 0x8D8D, 0x8D8C,
};

const u16 gFarmhouseRecipeRestoreTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse/recipe_restore_layer_0.map");

const u16 gFarmhouseRecipeRestoreTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/recipe_restore_layer_1.map");

const u16 gFarmhouseRecipeMenuTilemapLayer0[] = INCBIN_U16("graphics/common/map/farmhouse/recipe_menu_layer_0.map");

const u16 gFarmhouseRecipeMenuTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/recipe_menu_layer_1.map");

#define FARMHOUSE_STOCKING_FRAMES_FRAME_FILES \
    "graphics/common/map/farmhouse/farmhouse_stocking_frame_00.4bpp", \
    "graphics/common/map/farmhouse/farmhouse_stocking_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(FARMHOUSE_STOCKING_FRAMES_FRAME_FILES)];
} gFarmhouseStockingFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farmhouse/farmhouse_stocking_frame_00.4bpp") / 32,
    .frame_count = sizeof(gFarmhouseStockingFrames.tiles) / INCBIN_SIZE("graphics/common/map/farmhouse/farmhouse_stocking_frame_00.4bpp"),
    .tiles = INCBIN_U8(FARMHOUSE_STOCKING_FRAMES_FRAME_FILES),
};
#undef FARMHOUSE_STOCKING_FRAMES_FRAME_FILES

const u16 gUnk_FieldRenderResource_086[] = {
    0x03FF, 0x03FF, 0x416D, 0x416E, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x4180, 0x4181, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x4180, 0x4181,
    0x03FF, 0x03FF, 0x03FF, 0x418E, 0x418F, 0x4190, 0x4191, 0x03FF,
    0x03FF, 0x41A8, 0x41A9, 0x41AA, 0x41AB, 0x03FF, 0x03FF, 0x41C5,
    0x03FF, 0x03FF, 0x41C6, 0x03FF, 0x1214, 0x41DE, 0x41DF, 0x41E0,
    0x41E1, 0x1213, 0x1216, 0x120F, 0x122C, 0x1210, 0x1210, 0x1215,
};

const u16 gFarmhouseClockRestoreTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/clock_restore_layer_1.map");

const u16 gFarmhouseClockRestoreTilemapLayer2[] = INCBIN_U16("graphics/common/map/farmhouse/clock_restore_layer_2.map");

const u16 gFarmhouseClockMenuTilemapLayer1[] = INCBIN_U16("graphics/common/map/farmhouse/clock_menu_layer_1.map");

const u16 gFarmhouseClockMenuTilemapLayer2[] = INCBIN_U16("graphics/common/map/farmhouse/clock_menu_layer_2.map");

const u16 gUnk_FieldRenderResource_093[] = {
    0x504F, 0x5050, 0x5051, 0x5052, 0x409E, 0x409F,
};

const u16 gUnk_FieldRenderResource_173[] = {
    0xA000, 0xA001,
    0xA002, 0xA003, 0xA004, 0xA005, 0xA006, 0xA007, 0xA008, 0xA009,
    0xA00A, 0xA00B, 0xA00C, 0xA00D, 0xA00E,
};

const u16 gUnk_FieldRenderResource_176[] ALIGN(4) = {
    0xB00F, 0xB010,
    0xB011, 0xB012, 0xB3FF, 0xB013, 0xB014, 0xB3FF, 0xB015, 0xB016,
    0xB3FF, 0xB017, 0xB018, 0xB019, 0xB01A,
};

#define LAKE_MINE_ENTRANCE_WATER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/lake_mine_entrance/water_animation_frame_00.4bpp", \
    "graphics/common/map/lake_mine_entrance/water_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(LAKE_MINE_ENTRANCE_WATER_ANIMATION_FRAMES_FRAME_FILES)];
} gLakeMineEntranceWaterAnimationFrames ALIGN(4) = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/lake_mine_entrance/water_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gLakeMineEntranceWaterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/lake_mine_entrance/water_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(LAKE_MINE_ENTRANCE_WATER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef LAKE_MINE_ENTRANCE_WATER_ANIMATION_FRAMES_FRAME_FILES

const u8 gUnk_FarmHouseVisualResource_004[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_fixture_tiles_00.4bpp.lz");

const u16 gUnk_FarmHouseVisualResource_005[] = INCBIN_U16("graphics/common/map/farmhouse/palette_00_buffer_0.gbapal");

const u16 gUnk_FarmHouseVisualResource_000[] = INCBIN_U16("graphics/common/map/farmhouse/patch_00_buffer_0.map");

const u16 gUnk_FarmHouseVisualResource_001[] = INCBIN_U16("graphics/common/map/farmhouse/patch_00_buffer_1.map");

const u8 gUnk_FarmHouseVisualResource_010[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_fixture_tiles_01.4bpp.lz");

const u16 gUnk_FarmHouseVisualResource_011[] = INCBIN_U16("graphics/common/map/farmhouse/palette_01_buffer_0.gbapal");

const u16 gUnk_FarmHouseVisualResource_006[] = INCBIN_U16("graphics/common/map/farmhouse/patch_01_buffer_0.map");

const u16 gUnk_FarmHouseVisualResource_007[] ALIGN(4) = INCBIN_U16("graphics/common/map/farmhouse/patch_01_buffer_1.map");

const u16 gUnk_FarmHouseVisualResource_012[] ALIGN(4) = INCBIN_U16("graphics/common/map/farmhouse/palette_01_buffer_1.gbapal");

const u8 gUnk_FarmHouseVisualResource_034[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_fixture_tiles_05.4bpp.lz");

const u16 gUnk_FarmHouseVisualResource_035[] = INCBIN_U16("graphics/common/map/farmhouse/palette_05_buffer_0.gbapal");

const u16 gUnk_FarmHouseVisualResource_030[] = INCBIN_U16("graphics/common/map/farmhouse/patch_05_buffer_0.map");

const u16 gUnk_FarmHouseVisualResource_031[] = INCBIN_U16("graphics/common/map/farmhouse/patch_05_buffer_1.map");

const u16 gUnk_FarmHouseVisualResource_036[] = INCBIN_U16("graphics/common/map/farmhouse/palette_05_buffer_1.gbapal");

const u8 gUnk_FarmHouseVisualResource_041[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_fixture_tiles_06.4bpp.lz");

const u16 gUnk_FarmHouseVisualResource_042[] = INCBIN_U16("graphics/common/map/farmhouse/palette_06_buffer_0.gbapal");

const u16 gUnk_FarmHouseVisualResource_037[] = INCBIN_U16("graphics/common/map/farmhouse/patch_06_buffer_0.map");

const u16 gUnk_FarmHouseVisualResource_038[] = INCBIN_U16("graphics/common/map/farmhouse/patch_06_buffer_1.map");

#define UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_001_FRAME_FILES \
    "graphics/common/map/farm/tile_patch_animation_001_frame_00.4bpp", \
    "graphics/common/map/farm/tile_patch_animation_001_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_001_FRAME_FILES)];
} gUnk_FarmHouseTilePatchAnimationResource_001 = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/tile_patch_animation_001_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchAnimationResource_001.tiles) / INCBIN_SIZE("graphics/common/map/farm/tile_patch_animation_001_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_001_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_001_FRAME_FILES

#define UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_000_FRAME_FILES \
    "graphics/common/map/farm/tile_patch_animation_000_frame_00.4bpp", \
    "graphics/common/map/farm/tile_patch_animation_000_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_000_FRAME_FILES)];
} gUnk_FarmHouseTilePatchAnimationResource_000 = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/farm/tile_patch_animation_000_frame_00.4bpp") / 32,
    .frame_count = sizeof(gUnk_FarmHouseTilePatchAnimationResource_000.tiles) / INCBIN_SIZE("graphics/common/map/farm/tile_patch_animation_000_frame_00.4bpp"),
    .tiles = INCBIN_U8(UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_000_FRAME_FILES),
};
#undef UNK_FARM_HOUSE_TILE_PATCH_ANIMATION_RESOURCE_000_FRAME_FILES

const u8 gUnk_FarmHouseVisualResource_022[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_fixture_tiles_03.4bpp.lz");

const u16 gUnk_FarmHouseVisualResource_023[] = INCBIN_U16("graphics/common/map/farmhouse/palette_03_buffer_0.gbapal");

const u16 gUnk_FarmHouseVisualResource_018[] = INCBIN_U16("graphics/common/map/farmhouse/patch_03_buffer_0.map");

const u16 gUnk_FarmHouseVisualResource_019[] = INCBIN_U16("graphics/common/map/farmhouse/patch_03_buffer_1.map");

const u8 gUnk_FarmHouseVisualResource_028[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_fixture_tiles_04.4bpp.lz");

const u16 gUnk_FarmHouseVisualResource_029[] = INCBIN_U16("graphics/common/map/farmhouse/palette_04_buffer_0.gbapal");

const u16 gUnk_FarmHouseVisualResource_024[] = INCBIN_U16("graphics/common/map/farmhouse/patch_04_buffer_0.map");

const u16 gUnk_FarmHouseVisualResource_025[] = INCBIN_U16("graphics/common/map/farmhouse/patch_04_buffer_1.map");

const u8 gUnk_FarmHouseVisualResource_015[] = INCBIN_U8("graphics/common/map/farmhouse/farmhouse_fixture_tiles_02.4bpp.lz");

const u16 gUnk_FarmHouseVisualResource_016[] = INCBIN_U16("graphics/common/map/farmhouse/palette_02_buffer_0.gbapal");

const u16 gUnk_FarmHouseVisualResource_013[] = INCBIN_U16("graphics/common/map/farmhouse/patch_02_buffer_0.map");

const u16 gUnk_FarmHouseVisualResource_014[] ALIGN(4) = INCBIN_U16("graphics/common/map/farmhouse/patch_02_buffer_1.map");

const u16 gUnk_FarmHouseVisualResource_017[] ALIGN(4) = INCBIN_U16("graphics/common/map/farmhouse/palette_02_buffer_1.gbapal");

#include "graphics/common/beach_house_sprites/beach_house_sprites.c"

const u16 gUnk_FieldRenderResource_114[] = {
    0x306F, 0x3070,
    0x3071, 0x3012, 0x300F, 0x3010, 0x808C, 0x808D, 0x808E, 0x809F,
    0x80A0, 0x80A1, 0x80B1, 0x80B2, 0x80B3,
};

const u16 gUnk_FieldRenderResource_115[] ALIGN(4) = {
    0x501B, 0x501C,
    0x501D, 0x5029, 0x502A, 0x502B, 0x503D, 0x503E, 0x503F, 0x5050,
    0x5051, 0x5052, 0x03FF, 0x03FF, 0x03FF,
};

const u16 gBarnFeedTroughTilemapLayer1[] ALIGN(4) = INCBIN_U16("graphics/common/map/barn/feed_trough_layer_1.map");

const u16 gUnk_FieldRenderResource_110[] = {
    0x306F, 0x3070, 0x3071, 0x3012, 0x300F, 0x3010,
    0x808C, 0x808D, 0x808E, 0x809F, 0x80A0, 0x80A1, 0x80B1, 0x80B2,
    0x80B3,
};

const u16 gUnk_FieldRenderResource_111[] ALIGN(4) = {
    0x601B, 0x601C, 0x601D, 0x6029, 0x602A, 0x602B,
    0x603D, 0x603E, 0x603F, 0x6050, 0x6051, 0x6052, 0x03FF, 0x03FF,
    0x03FF,
};

const u16 gUnk_FieldRenderResource_215[] ALIGN(4) = {
    0x5000, 0x5001, 0x5002, 0x5003, 0x5004, 0x5005,
    0x5006, 0x5007, 0x5008, 0x5009, 0x500A, 0x500B, 0x500C, 0x500D,
    0x500E,
};

const u16 gUnk_FieldRenderResource_218[] ALIGN(4) = {
    0x500F, 0x5010, 0x5011, 0x5012, 0x53FF, 0x5013,
    0x5014, 0x53FF, 0x5015, 0x5016, 0x53FF, 0x5017, 0x5018, 0x5019,
    0x501A,
};

#define SOUTH_TOWN_RIVER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/south_side_town/river_animation_frame_00.4bpp", \
    "graphics/common/map/south_side_town/river_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(SOUTH_TOWN_RIVER_ANIMATION_FRAMES_FRAME_FILES)];
} gSouthTownRiverAnimationFrames ALIGN(4) = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/south_side_town/river_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gSouthTownRiverAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/south_side_town/river_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef SOUTH_TOWN_RIVER_ANIMATION_FRAMES_FRAME_FILES

const u16 gUnk_FieldRenderResource_122[] = {
    0x13BD, 0x1359, 0x135A, 0x135A,
    0x135B, 0x135C, 0x1359, 0x135A, 0x135B, 0x135C, 0x1359, 0x135A,
    0x135B, 0x135C, 0x13BE, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D,
    0x179D, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D,
    0x725F, 0x7263, 0x1BB5, 0x1FB5, 0x1BB5, 0x1FB5, 0x1BB5, 0x1BB6,
    0x1BB7, 0x135B, 0x135C, 0x1359, 0x725F, 0x7263, 0x729D, 0x72A1,
    0x13B3, 0x13B0, 0x13B3, 0x13B3, 0x13B0, 0x13B1, 0x13B2, 0x1377,
    0x1378, 0x1375, 0x729D, 0x72A1, 0x72BD, 0x72C1, 0x1B9A, 0x1378,
    0x1391, 0x1392, 0x1393, 0x1390, 0x1391, 0x135A, 0x135B, 0x135C,
    0x72BD, 0x72C1, 0x725F, 0x7263, 0x1B59, 0x1378, 0x13B1, 0x13B2,
    0x13B3, 0x13B0, 0x13B1, 0x1376, 0x1377, 0x1378, 0x725F, 0x7263,
    0x729D, 0x72A1, 0x1780, 0x1378, 0x1390, 0x1391, 0x1392, 0x1393,
    0x1390, 0x1391, 0x1777, 0x127F, 0x729D, 0x72A1, 0x72BD, 0x72C1,
    0x179B, 0x135C, 0x13B0, 0x13B1, 0x13B2, 0x13B3, 0x13B0, 0x13B1,
    0x175B, 0x127F, 0x72BD, 0x72C1, 0x725F, 0x7263, 0x179B, 0x1378,
    0x1393, 0x1393, 0x1391, 0x1392, 0x1393, 0x1390, 0x1777, 0x127F,
    0x725F, 0x7263, 0x729D, 0x72A1, 0x1780, 0x1B78, 0x13B3, 0x13B3,
    0x13B1, 0x13B2, 0x1B78, 0x1B78, 0x1F77, 0x127F, 0x729D, 0x72A1,
    0x72BD, 0x72C1, 0x1388, 0x1388, 0x137F, 0x139E, 0x139E, 0x139E,
    0x13BE, 0x139E, 0x1388, 0x1388, 0x72BD, 0x72C1, 0x1350, 0x1351,
    0x1375, 0x1B5C, 0x1F5C, 0x1B5C, 0x1777, 0x1798, 0x235D, 0x1398,
    0x1B5C, 0x1B5C, 0x1350, 0x1351, 0x137C, 0x1BB5, 0x1395, 0x1395,
    0x1796, 0x1396, 0x1FB5, 0x1701, 0x1390, 0x1301, 0x1BB5, 0x1BB7,
    0x1BB5, 0x1359, 0x1798, 0x13B2, 0x13B3, 0x13B0, 0x13B1, 0x1BB2,
    0x1BB3, 0x1BB0, 0x1BB1, 0x13B2, 0x13B3, 0x13B0, 0x1BB3, 0x1B9A,
    0x17B8, 0x1391, 0x1392, 0x1393, 0x1390, 0x1391, 0x1392, 0x1393,
    0x1390, 0x1391, 0x1392, 0x1B01, 0x13B5, 0x139E, 0x13D0, 0x13D1,
    0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D,
    0x2B5D, 0x137D, 0x1B77, 0x135A,
};

const u16 gUnk_FieldRenderResource_123[] = {
    0x731D, 0x731E, 0xA594, 0xA593,
    0xA592, 0xA192, 0xA192, 0xA193, 0xA192, 0xA192, 0xA193, 0xA194,
    0x731D, 0x731E, 0x7342, 0x7343, 0xA5B2, 0xA5B1, 0xA5B0, 0xA1B0,
    0xA1B0, 0xA1B1, 0xA1B0, 0xA1B0, 0xA1B1, 0xA1B2, 0x7342, 0x7343,
    0xC3E0, 0xC3E1, 0xA5D1, 0xA5D0, 0xA5CF, 0xA1CF, 0xA1CF, 0xA1D0,
    0xA1CF, 0xA1CF, 0xA1D0, 0xA1D1, 0xC3E0, 0xC3E1, 0xC3E2, 0xC3E3,
    0xA5F1, 0xA5F0, 0xA5EF, 0xA1EF, 0xA1EF, 0xA1F0, 0xA1EF, 0xA1EF,
    0x6338, 0xA1F1, 0xC3E2, 0xC3E3, 0x03FF, 0x03FF, 0xA611, 0xA610,
    0xA60F, 0xA20F, 0xA20F, 0xA210, 0xA20F, 0xA20F, 0x6358, 0xA211,
    0x03FF, 0x03FF, 0xC3E0, 0xC3E1, 0xA630, 0xA62F, 0xA62E, 0xA22E,
    0xA22E, 0xA22F, 0xA22E, 0xA22E, 0xA22F, 0xA230, 0xC3E0, 0xC3E1,
    0xC3E2, 0xC3E3, 0xA231, 0xA235, 0xA236, 0xA232, 0xA633, 0xA067,
    0xA068, 0xA069, 0xA233, 0xA234, 0xC3E2, 0xC3E3, 0x03FF, 0x03FF,
    0xA250, 0xA237, 0xA238, 0xA251, 0xA652, 0xA06A, 0xA06B, 0xA06C,
    0xA252, 0xA253, 0x03FF, 0x03FF, 0xC3E0, 0xC3E1, 0xA26F, 0xA239,
    0xA23A, 0xA270, 0xA671, 0xA06D, 0xA06E, 0xA06F, 0xA271, 0xA272,
    0xC3E0, 0xC3E1, 0xC3E2, 0xC3E3, 0xA28E, 0xA65A, 0xA25A, 0xA28F,
    0xA690, 0xA070, 0xA071, 0xA072, 0xA290, 0xA291, 0xC3E2, 0xC3E3,
    0x03FF, 0x03FF, 0xA2AE, 0xA659, 0xA259, 0xA2AF, 0xA6B0, 0xA23B,
    0xA23C, 0xA63B, 0xA2B0, 0xA2B1, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xA25B, 0xA25C, 0xA65B,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x2336, 0x2337, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x2356, 0x2357, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

#define SOUTH_TOWN_RIVERSIDE_PLATFORM_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/south_side_town/riverside_platform_animation_frame_00.4bpp", \
    "graphics/common/map/south_side_town/riverside_platform_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(SOUTH_TOWN_RIVERSIDE_PLATFORM_ANIMATION_FRAMES_FRAME_FILES)];
} gSouthTownRiversidePlatformAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/south_side_town/riverside_platform_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gSouthTownRiversidePlatformAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/south_side_town/riverside_platform_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVERSIDE_PLATFORM_ANIMATION_FRAMES_FRAME_FILES),
};
#undef SOUTH_TOWN_RIVERSIDE_PLATFORM_ANIMATION_FRAMES_FRAME_FILES

#define SOUTH_TOWN_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/south_side_town_winter/river_animation_frame_00.4bpp", \
    "graphics/common/map/south_side_town_winter/river_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(SOUTH_TOWN_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gSouthTownRiverWinterAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/south_side_town_winter/river_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gSouthTownRiverWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/south_side_town_winter/river_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef SOUTH_TOWN_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES

const u16 gUnk_FieldRenderResource_126[] = {
    0x13BB, 0x1357, 0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356,
    0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358, 0x13BC, 0x139D,
    0x139D, 0x139D, 0x1374, 0x1375, 0x1372, 0x1373, 0x1374, 0x1375,
    0x1372, 0x1373, 0x139D, 0x139D, 0x13BB, 0x1356, 0x1358, 0x1355,
    0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358, 0x1355,
    0x1356, 0x1357, 0x13BC, 0x139E, 0x1375, 0x1372, 0x1373, 0x1374,
    0x1375, 0x1372, 0x1373, 0x1374, 0x1375, 0x1372, 0x1373, 0x1374,
    0x13BB, 0x1355, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358,
    0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x13BC, 0x139E,
    0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1,
    0x15E1, 0x15E1, 0x177D, 0x1373, 0x13BB, 0x1358, 0x15E1, 0x15E1,
    0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1,
    0x177D, 0x1357, 0x13BC, 0x139E, 0x15E1, 0x15E1, 0x15E1, 0x15E1,
    0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x177D, 0x1374,
    0x13BB, 0x1357, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1,
    0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x177D, 0x1358, 0x13BC, 0x139E,
    0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1,
    0x15E1, 0x15E1, 0x177D, 0x1375, 0x13BB, 0x1356, 0x1379, 0x13BA,
    0x13BA, 0x13BA, 0x1779, 0x15E1, 0x15E1, 0x15E1, 0x1379, 0x17BA,
    0x17B9, 0x1357, 0x130F, 0x1310, 0x1358, 0x1372, 0x1373, 0x1374,
    0x1798, 0x13B6, 0x13B6, 0x13B6, 0x1398, 0x1372, 0x13B6, 0x13B6,
    0x13BB, 0x1355, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358,
    0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x13BC, 0x139E,
    0x1374, 0x1375, 0x1372, 0x1373, 0x1374, 0x1375, 0x1372, 0x1373,
    0x1374, 0x1375, 0x1372, 0x1373, 0x13BB, 0x1358, 0x1356, 0x1357,
    0x1358, 0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357,
    0x139C, 0x139D, 0x13BC, 0x139E, 0x1374, 0x1374, 0x1375, 0x1372,
    0x1373, 0x1374, 0x1375, 0x1372, 0x1373, 0x1374, 0x1375, 0x1372,
};

const u16 gUnk_FieldRenderResource_127[] = {
    0xC31A, 0xC31B, 0xA599, 0xA598, 0xA598, 0xA198, 0xA198, 0xA198,
    0xA198, 0xA198, 0xA198, 0xA199, 0xC31A, 0xC31B, 0xC322, 0xC323,
    0xA5B6, 0xA5B5, 0xA5B4, 0xA1B4, 0xA1B4, 0xA1B5, 0xA1B4, 0xA1B4,
    0xA1B5, 0xA1B6, 0xC339, 0xC33A, 0xC263, 0xC267, 0xA5D5, 0xA5D4,
    0xA5D3, 0xA1D3, 0xA1D3, 0xA1D4, 0xA1D3, 0xA1D3, 0xA1D4, 0xA1D5,
    0xC263, 0xC267, 0xC2A0, 0xC2A4, 0xA5F5, 0xA5F4, 0xA5F3, 0xA1F3,
    0xA1F3, 0xA1F4, 0xA1F3, 0xA1F3, 0xC337, 0xA1F5, 0xC2A0, 0xC2A4,
    0xC2C0, 0xC2C4, 0xA615, 0xA614, 0xA613, 0xA213, 0xA213, 0xA214,
    0xA213, 0xA213, 0xC354, 0xA215, 0xC2C0, 0xC2C4, 0xC263, 0xC267,
    0xA635, 0xA634, 0xA633, 0xA233, 0xA233, 0xA234, 0xA233, 0xA233,
    0xA234, 0xA235, 0xC263, 0xC267, 0xC2A0, 0xC2A4, 0xA274, 0xA236,
    0xA237, 0xA275, 0xA676, 0xA075, 0xA076, 0xA077, 0xA276, 0xA277,
    0xC2A0, 0xC2A4, 0xC2C0, 0xC2C4, 0xA291, 0xA256, 0xA257, 0xA292,
    0xA693, 0xA078, 0xA079, 0xA07A, 0xA293, 0xA294, 0xC2C0, 0xC2C4,
    0xC263, 0xC267, 0xA2B1, 0xA238, 0xA239, 0xA2B2, 0xA6B3, 0xA07B,
    0xA07C, 0xA07D, 0xA2B3, 0xA2B4, 0xC263, 0xC267, 0xC2A0, 0xC2A4,
    0xA2D0, 0xA659, 0xA259, 0xA2D1, 0xA6D2, 0xA07E, 0xA07F, 0xA080,
    0xA2D2, 0xA2D3, 0xC2A0, 0xC2A4, 0xC2C0, 0xC2C4, 0xA2EF, 0xA658,
    0xA258, 0xA2F0, 0xA6F1, 0xA241, 0xA242, 0xA641, 0xA2F1, 0xA2F2,
    0xC2C0, 0xC2C4, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0xA25F, 0xA260, 0xA65F, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x2335, 0x2336, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x2352,
    0x2353, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

#define SOUTH_TOWN_RIVERSIDE_PLATFORM_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/common/map/south_side_town_winter/riverside_platform_animation_frame_00.4bpp", \
    "graphics/common/map/south_side_town_winter/riverside_platform_animation_frames_01_onward.4bpp"
const struct
{
    u16 tiles_per_frame;
    u16 frame_count;
    u8 tiles[INCBIN_SIZE(SOUTH_TOWN_RIVERSIDE_PLATFORM_WINTER_ANIMATION_FRAMES_FRAME_FILES)];
} gSouthTownRiversidePlatformWinterAnimationFrames = {
    .tiles_per_frame = INCBIN_SIZE("graphics/common/map/south_side_town_winter/riverside_platform_animation_frame_00.4bpp") / 32,
    .frame_count = sizeof(gSouthTownRiversidePlatformWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/common/map/south_side_town_winter/riverside_platform_animation_frame_00.4bpp"),
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVERSIDE_PLATFORM_WINTER_ANIMATION_FRAMES_FRAME_FILES),
};
#undef SOUTH_TOWN_RIVERSIDE_PLATFORM_WINTER_ANIMATION_FRAMES_FRAME_FILES

#include "graphics/common/fireplace/fireplace.c"

const u8 gMapRoseSquareTilesLz[] = INCBIN_U8("graphics/common/map/rose_square/rose_square_tiles.4bpp.lz");

extern const u8 gFarmOutdoorTilesLz[sizeof(gMapRoseSquareTilesLz)] ALIAS(gMapRoseSquareTilesLz);

const u8 gMapRoseSquareDayPaletteLz[] = INCBIN_U8("graphics/common/map/rose_square/rose_square_day_palette.gbapal.lz");

extern const u8 gFarmOutdoorPaletteLz[sizeof(gMapRoseSquareDayPaletteLz)] ALIAS(gMapRoseSquareDayPaletteLz);

const u8 gMapRoseSquareTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/rose_square/rose_square_layer_0.map.lz");

extern const u8 gFarmOutdoorBaseTilemapLz[sizeof(gMapRoseSquareTilemapLayer0Lz)] ALIAS(gMapRoseSquareTilemapLayer0Lz);

const u8 gMapRoseSquareTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/rose_square/rose_square_layer_1.map.lz");

const u8 gMapRoseSquareTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/rose_square/rose_square_layer_2.map.lz");

const u8 gMapRoseSquareNightPaletteLz[] = INCBIN_U8("graphics/common/map/rose_square/rose_square_night_palette.gbapal.lz");

const u8 gMapRoseSquareWinterTilesLz[] = INCBIN_U8("graphics/common/map/rose_square_winter/rose_square_winter_tiles.4bpp.lz");

const u8 gMapRoseSquareWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/rose_square_winter/rose_square_winter_day_palette.gbapal.lz");

const u8 gMapRoseSquareWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/rose_square_winter/rose_square_winter_layer_0.map.lz");

const u8 gMapRoseSquareWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/rose_square_winter/rose_square_winter_layer_1.map.lz");

const u8 gMapRoseSquareWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/rose_square_winter/rose_square_winter_layer_2.map.lz");

const u8 gMapRoseSquareWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/rose_square_winter/rose_square_winter_night_palette.gbapal.lz");

const u8 gMapAjaWineryStorage1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/aja_winery_storage_1f/aja_winery_storage_1f_layer_0.map.lz");

const u8 gMapAjaWineryStorage1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/aja_winery_storage_1f/aja_winery_storage_1f_layer_1.map.lz");

const u8 gMapAjaWineryStorage1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/aja_winery_storage_1f/aja_winery_storage_1f_layer_2.map.lz");

const u8 gMapAjaWineryStorageB1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_0.map.lz");

const u8 gMapAjaWineryStorageB1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_1.map.lz");

const u8 gMapAjaWineryStorageB1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_2.map.lz");

const u8 gMapBeachHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/beach_house/beach_house_layer_0.map.lz");

const u8 gMapBeachHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/beach_house/beach_house_layer_1.map.lz");

const u8 gMapBeachHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/beach_house/beach_house_layer_2.map.lz");

const u8 gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz[] = INCBIN_U8("graphics/common/map/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_tiles.4bpp.lz");

const u8 gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz[] = INCBIN_U8("graphics/common/map/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_palette.gbapal.lz");

const u8 gMapKaiRestaurantTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/kai_restaurant/kai_restaurant_layer_0.map.lz");

const u8 gMapKaiRestaurantTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/kai_restaurant/kai_restaurant_layer_1.map.lz");

const u8 gMapKaiRestaurantTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/kai_restaurant/kai_restaurant_layer_2.map.lz");

const u8 gMapBarnUpgrade1TilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/barn_upgrade_1/barn_upgrade1_layer_0.map.lz");

const u8 gMapBarnUpgrade1TilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/barn_upgrade_1/barn_upgrade1_layer_1.map.lz");

const u8 gMapBarnUpgrade1TilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/barn_upgrade_1/barn_upgrade1_layer_2.map.lz");

const u8 gMapBarnTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/barn/barn_layer_0.map.lz");

const u8 gMapBarnTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/barn/barn_layer_1.map.lz");

const u8 gMapBarnTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/barn/barn_layer_2.map.lz");

const u8 gMapBlacksmithTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/blacksmith/blacksmith_layer_0.map.lz");

const u8 gMapBlacksmithTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/blacksmith/blacksmith_layer_1.map.lz");

const u8 gMapBlacksmithTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/blacksmith/blacksmith_layer_2.map.lz");

const u8 gMapSouthSideTownTilesLz[] = INCBIN_U8("graphics/common/map/south_side_town/south_side_town_tiles.4bpp.lz");

const u8 gMapSouthSideTownDayPaletteLz[] = INCBIN_U8("graphics/common/map/south_side_town/south_side_town_day_palette.gbapal.lz");

const u8 gMapSouthSideTownTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/south_side_town/south_side_town_layer_0.map.lz");

const u8 gMapSouthSideTownTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/south_side_town/south_side_town_layer_1.map.lz");

const u8 gMapSouthSideTownTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/south_side_town/south_side_town_layer_2.map.lz");

const u8 gMapSouthSideTownNightPaletteLz[] = INCBIN_U8("graphics/common/map/south_side_town/south_side_town_night_palette.gbapal.lz");

const u8 gMapSouthSideTownWinterTilesLz[] = INCBIN_U8("graphics/common/map/south_side_town_winter/south_side_town_winter_tiles.4bpp.lz");

const u8 gMapSouthSideTownWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/south_side_town_winter/south_side_town_winter_day_palette.gbapal.lz");

const u8 gMapSouthSideTownWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/south_side_town_winter/south_side_town_winter_layer_0.map.lz");

const u8 gMapSouthSideTownWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/south_side_town_winter/south_side_town_winter_layer_1.map.lz");

const u8 gMapSouthSideTownWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/south_side_town_winter/south_side_town_winter_layer_2.map.lz");

const u8 gMapSouthSideTownWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/south_side_town_winter/south_side_town_winter_night_palette.gbapal.lz");

const u8 gMapMothersHillSummitTilesLz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit/mothers_hill_summit_tiles.4bpp.lz");

const u8 gMapMothersHillSummitDayPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit/mothers_hill_summit_day_palette.gbapal.lz");

const u8 gMapMothersHillSummitTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit/mothers_hill_summit_layer_0.map.lz");

const u8 gMapMothersHillSummitTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit/mothers_hill_summit_layer_1.map.lz");

const u8 gMapMothersHillSummitTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit/mothers_hill_summit_layer_2.map.lz");

const u8 gSummitBadWeatherDayPaletteLz[] = INCBIN_U8("graphics/common/map/state_palettes/fallback_00.gbapal.lz");

const u8 gMapMothersHillSummitNightPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit/mothers_hill_summit_night_palette.gbapal.lz");

const u8 gSummitBadWeatherNightPaletteLz[] = INCBIN_U8("graphics/common/map/state_palettes/fallback_01.gbapal.lz");

const u8 gSummitNewYearSunrisePaletteLz[] = INCBIN_U8("graphics/common/map/state_palettes/fallback_02.gbapal.lz");

const u8 gMapMothersHillSummitWinterTilesLz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_tiles.4bpp.lz");

const u8 gMapMothersHillSummitWinterDayPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_day_palette.gbapal.lz");

const u8 gMapMothersHillSummitWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_0.map.lz");

const u8 gMapMothersHillSummitWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_1.map.lz");

const u8 gMapMothersHillSummitWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_2.map.lz");

const u8 gSummitWinterBadWeatherDayPaletteLz[] = INCBIN_U8("graphics/common/map/state_palettes/fallback_03.gbapal.lz");

const u8 gMapMothersHillSummitWinterNightPaletteLz[] = INCBIN_U8("graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_night_palette.gbapal.lz");

const u8 gSummitWinterBadWeatherNightPaletteLz[] = INCBIN_U8("graphics/common/map/state_palettes/fallback_04.gbapal.lz");

const u8 gMapTownCottageTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/town_cottage/town_cottage_layer_0.map.lz");

const u8 gMapTownCottageTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/town_cottage/town_cottage_layer_1.map.lz");

const u8 gMapTownCottageTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/town_cottage/town_cottage_layer_2.map.lz");

const u8 gMapTutorialAnimalFieldTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/tutorial_animal_field/tutorial_animal_field_layer_0.map.lz");

const u8 gMapTutorialAnimalFieldTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/tutorial_animal_field/tutorial_animal_field_layer_1.map.lz");

const u8 gMapTutorialChickenCoopTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/tutorial_chicken_coop/tutorial_chicken_coop_layer_0.map.lz");

const u8 gMapTutorialChickenCoopTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/tutorial_chicken_coop/tutorial_chicken_coop_layer_1.map.lz");

const u8 gMapTutorialBarnTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/tutorial_barn/tutorial_barn_layer_0.map.lz");

const u8 gMapTutorialBarnTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/tutorial_barn/tutorial_barn_layer_1.map.lz");

const u8 gMapSpringMineEntranceTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/spring_mine_entrance/spring_mine_entrance_layer_0.map.lz");

const u8 gMapSpringMineEntranceTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/spring_mine_entrance/spring_mine_entrance_layer_1.map.lz");

const u8 gMapGotzHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/gotz_house/gotz_house_layer_0.map.lz");

const u8 gMapGotzHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/gotz_house/gotz_house_layer_1.map.lz");

const u8 gMapGotzHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/gotz_house/gotz_house_layer_2.map.lz");

const u8 gMapBlacksmithAndGotzHouseTilesLz[] = INCBIN_U8("graphics/common/map/blacksmith/blacksmith_and_gotz_house_tiles.4bpp.lz");

const u8 gMapBlacksmithAndGotzHousePaletteLz[] = INCBIN_U8("graphics/common/map/blacksmith/blacksmith_and_gotz_house_palette.gbapal.lz");

const u8 gMapYodelRanchHouse1FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_0.map.lz");

const u8 gMapYodelRanchHouse1FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_1.map.lz");

const u8 gMapYodelRanchHouse1FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_2.map.lz");

const u8 gMapYodelRanchHouse2FTilemapLayer0Lz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_0.map.lz");

const u8 gMapYodelRanchHouse2FTilemapLayer1Lz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_1.map.lz");

const u8 gMapYodelRanchHouse2FTilemapLayer2Lz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_2.map.lz");

const u8 gMapYodelRanchHouseTilesLz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_tiles.4bpp.lz");

const u8 gMapYodelRanchHousePaletteLz[] = INCBIN_U8("graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_palette.gbapal.lz");

#if defined(REGION_JP)
#include "graphics/jp/emotion_bubbles/emotion_bubbles.c"
#elif defined(REGION_US)
#include "graphics/us/emotion_bubbles/emotion_bubbles.c"
#elif defined(REGION_EU)
#include "graphics/eu/emotion_bubbles/emotion_bubbles.c"
#elif defined(REGION_DE)
#include "graphics/de/emotion_bubbles/emotion_bubbles.c"
#endif

#include "graphics/common/main_menu/main_menu.c"

#include "graphics/common/weather_rain/weather_rain.c"

#include "graphics/common/weather_snow/weather_snow.c"

#include "graphics/common/television/television.c"

#include "graphics/common/event_scrolling_sprites/event_scrolling_sprites.c"

#include "graphics/common/festival_moon_viewing/festival_moon_viewing.c"

#include "graphics/common/event_star_sparkle/event_star_sparkle.c"

#include "graphics/common/festival_new_year_sunrise/festival_new_year_sunrise.c"

#if defined(REGION_JP)
#include "graphics/jp/hand_cursor/hand_cursor.c"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#include "graphics/us/hand_cursor/hand_cursor.c"
#endif

#include "graphics/common/heart_indicator/heart_indicator.c"

#include "graphics/common/dialogue_choice_cursor/dialogue_choice_cursor.c"

#include "graphics/common/festival_chicken_match_backdrop/festival_chicken_match_backdrop.c"

#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
#include "graphics/jp/minigame_clear_banner/minigame_clear_banner.c"
#elif defined(REGION_DE)
#include "graphics/de/minigame_clear_banner/minigame_clear_banner.c"
#endif

const u8 gUiLayeredSceneAuxMap0[] = INCBIN_U8("graphics/common/festival_chicken_overlay/festival_chicken_overlay_layer_0.map.lz");

const u8 gUiLayeredSceneAuxMap1[] = INCBIN_U8("graphics/common/festival_chicken_overlay/festival_chicken_overlay_layer_1.map.lz");

const u8 gUiLayeredSceneAuxTiles[] = INCBIN_U8("graphics/common/festival_chicken_overlay/festival_chicken_overlay_tiles.4bpp.lz");

const u16 gChickenFestivalArenaPaletteBank7[] = INCBIN_U16("graphics/common/festival_chicken/chicken_arena_bank_7.gbapal");

const u8 gUiTwoLayerBackgroundMap0[] = INCBIN_U8("graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_layer_0.map.lz");

const u8 gUiTwoLayerBackgroundMap1[] = INCBIN_U8("graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_layer_1.map.lz");

const u8 gUiTwoLayerBackgroundTiles[] = INCBIN_U8("graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_tiles.4bpp.lz");

const u16 gChickenFestivalNameEntryBackgroundPalette[] = INCBIN_U16("graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_palettes.gbapal");

#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
#include "graphics/jp/minigame_frisbee_interface/minigame_frisbee_interface.c"
#elif defined(REGION_DE)
#include "graphics/de/minigame_frisbee_interface/minigame_frisbee_interface.c"
#endif

#include "graphics/common/festival_horse_race_lane_marker/festival_horse_race_lane_marker.c"

const u8 gUiThreeLayerBackgroundTilemap0[] = INCBIN_U8("graphics/common/festival_horse_race_background/layout_0.map.lz");

const u8 gUiThreeLayerBackgroundTilemap1[] = INCBIN_U8("graphics/common/festival_horse_race_background/layout_1.map.lz");

const u8 gUiThreeLayerBackgroundTilemap2[] = INCBIN_U8("graphics/common/festival_horse_race_background/layout_2.map.lz");

const u8 gUiThreeLayerBackgroundTiles[] = INCBIN_U8("graphics/common/festival_horse_race_background/festival_horse_race_background_tiles.4bpp.lz");

const u16 gUiThreeLayerBackgroundPalette[] = INCBIN_U16("graphics/common/festival_horse_race_background/festival_horse_race_background_palettes.gbapal");

const u8 gUiThreeLayerBackgroundTilemap3[] = INCBIN_U8("graphics/common/festival_horse_race_background/layout_3.map.lz");

const u8 gUiResourcePageMap0[] = INCBIN_U8("graphics/common/minigame_animal_care_background/minigame_animal_care_background_layer_0.map.lz");

const u8 gUiResourcePageMap1[] = INCBIN_U8("graphics/common/minigame_animal_care_background/minigame_animal_care_background_layer_1.map.lz");

const u8 gUiResourcePageTiles[] = INCBIN_U8("graphics/common/minigame_animal_care_background/minigame_animal_care_background_tiles.4bpp.lz");

const u16 gUiResourcePagePalette[] = INCBIN_U16("graphics/common/minigame_animal_care_background/palette_banks.gbapal");

#include "graphics/common/festival_chicken_left_portraits/festival_chicken_left_portraits.c"

#if defined(REGION_JP)
#include "graphics/jp/festival_chicken_round_label/festival_chicken_round_label.c"
#elif defined(REGION_US) || defined(REGION_EU)
#include "graphics/us/festival_chicken_round_label/festival_chicken_round_label.c"
#elif defined(REGION_DE)
#include "graphics/de/festival_chicken_round_label/festival_chicken_round_label.c"
#endif

const u8 gFrisbeeBackgroundTilemap[] = INCBIN_U8("graphics/common/minigame_frisbee_background/background.map.lz");

const u8 gFrisbeeOverlayTilemap[] = INCBIN_U8("graphics/common/minigame_frisbee_background/overlay.map.lz");

const u8 gFrisbeeOverlayTopTilemap[] = INCBIN_U8("graphics/common/minigame_frisbee_background/overlay_top.map.lz");

const u8 gBeachBackgroundTiles[] = INCBIN_U8("graphics/common/minigame_frisbee_background/frisbee_beach_tiles.4bpp.lz");

const u16 gFrisbeeBackgroundPalettes[] = INCBIN_U16("graphics/common/minigame_frisbee_background/frisbee_beach_palettes.gbapal");

const u8 gFrisbeeBackgroundAnimationTiles[] = INCBIN_U8("graphics/common/minigame_frisbee_background/animation.4bpp.lz");

#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
#include "graphics/jp/minigame_frisbee_good_banner/minigame_frisbee_good_banner.c"
#elif defined(REGION_DE)
#include "graphics/de/minigame_frisbee_good_banner/minigame_frisbee_good_banner.c"
#endif

#include "graphics/common/minigame_animal_care_feed/minigame_animal_care_feed.c"

#include "graphics/common/festival_chicken_right_portraits/festival_chicken_right_portraits.c"

const u8 gHarvestingMinigameBg2TilemapLz[] = INCBIN_U8("graphics/common/minigame_harvesting_background/minigame_harvesting_background_layer_0.map.lz");

const u8 gHarvestingMinigameBg1TilemapLz[] = INCBIN_U8("graphics/common/minigame_harvesting_background/minigame_harvesting_background_layer_1.map.lz");

const u8 gHarvestingMinigameBgTilesLz[] = INCBIN_U8("graphics/common/minigame_harvesting_background/minigame_harvesting_background_tiles.4bpp.lz");

const u16 gHarvestingMinigameBgPalettes[] = INCBIN_U16("graphics/common/minigame_harvesting_background/minigame_harvesting_background_palettes.gbapal");

#include "graphics/common/festival_horse_race_track_dust/festival_horse_race_track_dust.c"

#include "graphics/common/festival_chicken_chicken_icon/festival_chicken_chicken_icon.c"

#include "graphics/common/festival_horse_race_ticket_marker/festival_horse_race_ticket_marker.c"

#include "graphics/common/festival_horse_race_stamina_indicator/festival_horse_race_stamina_indicator.c"

#include "graphics/common/minigame_watering_soil/minigame_watering_soil.c"

#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
#include "graphics/jp/minigame_miss_banner/minigame_miss_banner.c"
#elif defined(REGION_DE)
#include "graphics/de/minigame_miss_banner/minigame_miss_banner.c"
#endif

#include "graphics/common/minigame_pause_banner/minigame_pause_banner.c"

#include "graphics/common/minigame_start_banner/minigame_start_banner.c"

#include "graphics/common/dust_puff/dust_puff.c"

const u8 gWateringMinigameBg2TilemapLz[] = INCBIN_U8("graphics/common/minigame_watering_background/minigame_watering_background_layer_0.map.lz");

const u8 gWateringMinigameBg1TilemapLz[] = INCBIN_U8("graphics/common/minigame_watering_background/minigame_watering_background_layer_1.map.lz");

const u8 gWateringMinigameBgTilesLz[] = INCBIN_U8("graphics/common/minigame_watering_background/minigame_watering_background_tiles.4bpp.lz");

const u16 gWateringMinigameBgPalettes[] = INCBIN_U16("graphics/common/minigame_watering_background/minigame_watering_background_palettes.gbapal");

#include "graphics/common/festival_horse_race_boost/festival_horse_race_boost.c"

#include "graphics/common/minigame_frisbee_direction_arrow/minigame_frisbee_direction_arrow.c"

#include "graphics/common/golden_swirl/golden_swirl.c"

#include "graphics/common/minigame_watering_seedling/minigame_watering_seedling.c"

#include "graphics/common/festival_chicken_versus_badge/festival_chicken_versus_badge.c"

const u8 gIntroStoryFrame00Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_00_bg3.map.lz");

const u8 gIntroStoryFrame00Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_00_bg2.map.lz");

const u8 gIntroStoryFrame01Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_01_bg3.map.lz");

const u8 gIntroStoryFrame01Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_01_bg2.map.lz");

const u8 gIntroStoryFrame02Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_02_bg3.map.lz");

const u8 gIntroStoryFrame02Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_02_bg2.map.lz");

const u8 gIntroStoryFrame03Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_03_bg3.map.lz");

const u8 gIntroStoryFrame03Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_03_bg2.map.lz");

const u8 gIntroStoryFrame04Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_04_bg3.map.lz");

const u8 gIntroStoryFrame04Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_04_bg2.map.lz");

const u8 gIntroStoryFrame05Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_05_bg3.map.lz");

const u8 gIntroStoryFrame05Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_05_bg2.map.lz");

const u8 gIntroStoryFrame06Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_06_bg3.map.lz");

const u8 gIntroStoryFrame06Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_06_bg2.map.lz");

const u8 gIntroStoryFrame07Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_07_bg3.map.lz");

const u8 gIntroStoryFrame07Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_07_bg2.map.lz");

const u8 gIntroStoryFrame08Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_08_bg3.map.lz");

const u8 gIntroStoryFrame08Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_08_bg2.map.lz");

const u8 gIntroStoryFrame09Bg3Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_09_bg3.map.lz");

const u8 gIntroStoryFrame09Bg2Tilemap[] = INCBIN_U8("graphics/common/intro_story/frame_09_bg2.map.lz");

const u8 gIntroStoryBackgroundTiles[] = INCBIN_U8("graphics/common/intro_story/background_tiles.4bpp.lz");

const u16 gIntroStoryBackgroundPalettes[] = INCBIN_U16("graphics/common/intro_story/background_palettes.gbapal");

const u8 gIntroSceneIndexedArchiveCompressed[] = INCBIN_U8(
#if defined(REGION_JP)
    "graphics/jp/intro_title_screen/archive.bin.lz"
#elif defined(REGION_US) || defined(REGION_EU)
    "graphics/us/intro_title_screen/archive.bin.lz"
#elif defined(REGION_DE)
    "graphics/de/intro_title_screen/archive.bin.lz"
#endif
);

const u8 gIntroSceneStartupBg0Tilemap[] = INCBIN_U8("graphics/common/intro_startup/bg0.map.lz");

const u8 gIntroSceneStartupBg1Tilemap[] = INCBIN_U8("graphics/common/intro_startup/bg1.map.lz");

const u8 gIntroSceneStartupBg2Tilemap[] = INCBIN_U8("graphics/common/intro_startup/bg2.map.lz");

const u8 gIntroSceneStartupBg3Tilemap[] = INCBIN_U8("graphics/common/intro_startup/bg3.map.lz");

const u8 gIntroSceneStartupTiles[] = INCBIN_U8("graphics/common/intro_startup/startup_tiles.4bpp.lz");

const u16 gIntroSceneStartupPaletteBanks[] = INCBIN_U16("graphics/common/intro_startup/startup_palette_banks.gbapal");

#include "graphics/common/intro_sprites/intro_sprites.c"

const u8 gSharedSceneBackgroundTiles[] = INCBIN_U8(
#if defined(REGION_JP)
    "graphics/jp/intro_credits_background/credits_background_tiles.4bpp.lz"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "graphics/us/intro_credits_background/credits_background_tiles.4bpp.lz"
#endif
);

const u16 gSharedSceneBackgroundPalette[] = INCBIN_U16(
#if defined(REGION_JP)
    "graphics/jp/intro_credits_background/credits_background_tiles.gbapal"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "graphics/us/intro_credits_background/credits_background_tiles.gbapal"
#endif
);

const u8 gSharedSceneBackgroundLayer1Tilemap[] = INCBIN_U8(
#if defined(REGION_JP)
    "graphics/jp/intro_credits_background/credits_background_layer_1.map.lz"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "graphics/us/intro_credits_background/credits_background_layer_1.map.lz"
#endif
);

#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
const u8 gSharedSceneBackgroundLayer0Tilemap[] = INCBIN_U8("graphics/us/intro_credits_background/credits_background_layer_0.map.lz");
#endif

#include "graphics/common/blacksmith_cheese_maker/blacksmith_cheese_maker.c"

const u8 gUiSceneBackgroundLayer0Tilemap[] = INCBIN_U8("graphics/common/calendar_background/calendar_background_layer_0.map.lz");

const u8 gUiSceneBackgroundLayer1Tilemap[] = INCBIN_U8("graphics/common/calendar_background/calendar_background_layer_1.map.lz");

const u8 gUiSceneBackgroundLayer2Tilemap[] = INCBIN_U8("graphics/common/calendar_background/calendar_background_layer_2.map.lz");

const u8 gUiSceneBackgroundTiles[] = INCBIN_U8("graphics/common/calendar_background/calendar_background_tiles.4bpp.lz");

const u16 gCalendarBackgroundPalette[] = INCBIN_U16("graphics/common/calendar/background.gbapal");

#if defined(REGION_JP)
#include "graphics/jp/calendar_interface/calendar_interface.c"
#elif defined(REGION_US) || defined(REGION_EU)
#include "graphics/us/calendar_interface/calendar_interface.c"
#elif defined(REGION_DE)
#include "graphics/de/calendar_interface/calendar_interface.c"
#endif

#include "graphics/common/calendar_markers/calendar_markers.c"

const u8 gFarmStatusHarvestSpriteTaskIconTiles[] = INCBIN_U8("graphics/common/farm_status_harvest_sprite_task_ui_tile/harvest_sprite_task_ui_tile.4bpp");

const u16 gFarmStatusHarvestSpriteTaskIconPalette[] = INCBIN_U16("graphics/common/farm_status_harvest_sprite_task_ui_tile/harvest_sprite_task_ui_tile.gbapal");

const u8 gUiNumberGlyphTiles[] = INCBIN_U8("graphics/common/number_glyphs/number_glyphs_tiles.4bpp");

const u8 gFarmStatusHarvestSpritesTiles0AE[] = INCBIN_U8("graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_0_ae.4bpp");

const u16 gFarmStatusHarvestSpritesPagePalette[] = INCBIN_U16("graphics/common/farm_status_harvest_sprites/page_palette.gbapal");

const u8 gFarmStatusHarvestSpritesTiles0A5[] = INCBIN_U8("graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_0_a_5.4bpp");

const u8 gFarmStatusEarningsTiles0A5[] = INCBIN_U8("graphics/common/farm_status_earnings/earnings_tiles_0_a_5.4bpp");

const u8 gFarmStatusToolsTiles09C[] = INCBIN_U8("graphics/common/farm_status_tools/tools_tiles_09_c.4bpp");

const u16 gFarmStatusToolsPagePalette[] = INCBIN_U16("graphics/common/farm_status_tools/page_palette.gbapal");

const u8 gFarmStatusToolsTiles0AE[] = INCBIN_U8("graphics/common/farm_status_tools/tools_tiles_0_ae.4bpp");

const u8 gFarmStatusToolsTiles0B7[] = INCBIN_U8("graphics/common/farm_status_tools/tools_tiles_0_b_7.4bpp");

const u8 gFarmStatusToolsTiles0A5[] = INCBIN_U8("graphics/common/farm_status_tools/tools_tiles_0_a_5.4bpp");

const u8 gFarmStatusEarningsTiles09C[] = INCBIN_U8("graphics/common/farm_status_earnings/earnings_tiles_09_c.4bpp");

const u16 gFarmStatusEarningsPagePalette[] = INCBIN_U16("graphics/common/farm_status_earnings/page_palette.gbapal");

const u8 gFarmStatusHarvestSpritesTiles09C[] = INCBIN_U8("graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_09_c.4bpp");

const u8 gFarmStatusFarmerPortraitTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_00.4bpp");

const u16 gFarmStatusFarmerPortraitPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_00.gbapal");

const u8 gAnimalFestivalIcon01Tiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_01.4bpp");

const u16 gAnimalFestivalIcon01Palette[] = INCBIN_U16("graphics/common/festival_chicken/icon_01.gbapal");

const u8 gFarmStatusPopuriPortraitTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_02.4bpp");

const u16 gFarmStatusPopuriPortraitPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_02.gbapal");

const u8 gFarmStatusChildPortraitTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_03.4bpp");

const u16 gFarmStatusChildPortraitPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_03.gbapal");

const u8 gAdultCowIconTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_04.4bpp");

const u16 gAdultCowIconPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_04.gbapal");

const u8 gYoungCowIconTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_05.4bpp");

const u16 gYoungCowIconPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_05.gbapal");

const u8 gPregnantCowIconTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_06.4bpp");

const u16 gPregnantCowIconPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_06.gbapal");

const u8 gCalfIconTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_07.4bpp");

const u16 gCalfIconPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_07.gbapal");

const u8 gMilkedCowIconTiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_08.4bpp");

const u16 gMilkedCowIconPalette[] = INCBIN_U16("graphics/common/festival_chicken/icon_08.gbapal");

const u8 gAnimalFestivalIcon09Tiles[] = INCBIN_U8("graphics/common/festival_chicken/icon_09.4bpp");

const u16 gAnimalFestivalIcon09Palette[] = INCBIN_U16("graphics/common/festival_chicken/icon_09.gbapal");

const u8 gRecordsMinigameTask00Tiles[] = INCBIN_U8("graphics/common/records_minigame_icons/task_00.4bpp");

const u16 gRecordsMinigameTask00Palette[] = INCBIN_U16("graphics/common/records_minigame_icons/task_00.gbapal");

const u8 gRecordsMinigameTask01Tiles[] = INCBIN_U8("graphics/common/records_minigame_icons/task_01.4bpp");

const u16 gRecordsMinigameTask01Palette[] = INCBIN_U16("graphics/common/records_minigame_icons/task_01.gbapal");

const u8 gRecordsMinigameTask02Tiles[] = INCBIN_U8("graphics/common/records_minigame_icons/task_02.4bpp");

const u16 gRecordsMinigameTask02Palette[] = INCBIN_U16("graphics/common/records_minigame_icons/task_02.gbapal");

const u8 gRecordsMinigameTask03Tiles[] = INCBIN_U8("graphics/common/records_minigame_icons/task_03.4bpp");

const u16 gRecordsMinigameTask03Palette[] = INCBIN_U16("graphics/common/records_minigame_icons/task_03.gbapal");

const u8 gRecordsMinigameTask04Tiles[] = INCBIN_U8("graphics/common/records_minigame_icons/task_04.4bpp");

const u16 gRecordsMinigameTask04Palette[] = INCBIN_U16("graphics/common/records_minigame_icons/task_04.gbapal");

const u8 gRecordsMinigameTask05Tiles[] = INCBIN_U8("graphics/common/records_minigame_icons/task_05.4bpp");

const u16 gRecordsMinigameTask05Palette[] = INCBIN_U16("graphics/common/records_minigame_icons/task_05.gbapal");

const u8 gRecordsMinigameTask06Tiles[] = INCBIN_U8("graphics/common/records_minigame_icons/task_06.4bpp");

const u16 gRecordsMinigameTask06Palette[] = INCBIN_U16("graphics/common/records_minigame_icons/task_06.gbapal");

const u8 gFarmStatusCowCountIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_00.4bpp");

const u16 gFarmStatusCowCountIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_00.gbapal");

const u8 gFarmStatusHarvestGoddessPortraitTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_01.4bpp");

const u16 gFarmStatusHarvestGoddessPortraitPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_01.gbapal");

const u8 gFarmStatusKarenPortraitTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_02.4bpp");

const u16 gFarmStatusKarenPortraitPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_02.gbapal");

const u8 gAnimalAffectionHeartIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_03.4bpp");

const u16 gAnimalAffectionHeartIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_03.gbapal");

const u8 gFarmStatusChickenCountIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_04.4bpp");

const u16 gFarmStatusChickenCountIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_04.gbapal");

const u8 gAdultChickenIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_05.4bpp");

const u16 gAdultChickenIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_05.gbapal");

const u8 gChickIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_06.4bpp");

const u16 gChickIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_06.gbapal");

const u8 gFarmStatusHorsePortraitTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_07.4bpp");

const u16 gFarmStatusHorsePortraitPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_07.gbapal");

const u8 gFarmStatusAnnPortraitTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_08.4bpp");

const u16 gFarmStatusAnnPortraitPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_08.gbapal");

const u8 gFarmStatusHarvestSpriteCakeIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_09.4bpp");

const u16 gFarmStatusHarvestSpriteCakeIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_09.gbapal");

const u8 gFarmStatusHarvestSpritesTile072[INCBIN_SIZE("graphics/common/farm_status_harvest_sprites/tile_072.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/common/farm_status_harvest_sprites/tile_072.4bpp");

const u8 gFarmStatusToolsTile058[INCBIN_SIZE("graphics/common/farm_status_tools/tile_058.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/common/farm_status_tools/tile_058.4bpp");

const u16 gFarmStatusToolsPaletteBank1[] = INCBIN_U16("graphics/common/farm_status_tools/palette_bank_1.gbapal");

const u8 gFarmStatusHarvestSpritesTiles077[] = INCBIN_U8("graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_077.4bpp");

const u8 gFarmStatusHarvestSpritesTile071[INCBIN_SIZE("graphics/common/farm_status_harvest_sprites/tile_071.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/common/farm_status_harvest_sprites/tile_071.4bpp");

const u8 gFarmStatusToolsTile05A[INCBIN_SIZE("graphics/common/farm_status_tools/tile_05_a.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/common/farm_status_tools/tile_05_a.4bpp");

const u8 gFarmStatusToolsTile05B[INCBIN_SIZE("graphics/common/farm_status_tools/tile_05_b.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/common/farm_status_tools/tile_05_b.4bpp");

const u8 gFarmStatusToolsTile059[INCBIN_SIZE("graphics/common/farm_status_tools/tile_059.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/common/farm_status_tools/tile_059.4bpp");

const u8 gFarmStatusHarvestSpritesTiles073[] = INCBIN_U8("graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_073.4bpp");

const u8 gFarmStatusHarvestSpritesTile070[INCBIN_SIZE("graphics/common/farm_status_harvest_sprites/tile_070.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/common/farm_status_harvest_sprites/tile_070.4bpp");

const u8 gFarmStatusMaryPortraitTiles[] = INCBIN_U8("graphics/common/farm_status_auxiliary_icons/selector_case_09.4bpp");

const u16 gFarmStatusMaryPortraitPalette[] = INCBIN_U16("graphics/common/farm_status_auxiliary_icons/selector_case_09.gbapal");

const u8 gFarmStatusLearnedRecipeCountIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_10.4bpp");

const u16 gFarmStatusLearnedRecipeCountIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_10.gbapal");

const u8 gFarmStatusCreatureIcon11Tiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_11.4bpp");

const u16 gFarmStatusCreatureIcon11Palette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_11.gbapal");

const u8 gFarmStatusElliPortraitTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_12.4bpp");

const u16 gFarmStatusElliPortraitPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_12.gbapal");

const u8 gFarmStatusPowerBerryIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_13.4bpp");

const u16 gFarmStatusPowerBerryIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_13.gbapal");

const u8 gFarmStatusSheepCountIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_14.4bpp");

const u16 gFarmStatusSheepCountIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_14.gbapal");

const u8 gAdultSheepIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_15.4bpp");

const u16 gAdultSheepIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_15.gbapal");

const u8 gShearedSheepIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_16.4bpp");

const u16 gShearedSheepIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_16.gbapal");

const u8 gPregnantSheepIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_17.4bpp");

const u16 gPregnantSheepIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_17.gbapal");

const u8 gLambIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_18.4bpp");

const u16 gLambIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_18.gbapal");

const u8 gFarmStatusMysticBerryIconTiles[] = INCBIN_U8("graphics/common/farm_status_creature_icons/icon_19.4bpp");

const u16 gFarmStatusMysticBerryIconPalette[] = INCBIN_U16("graphics/common/farm_status_creature_icons/icon_19.gbapal");

#include "graphics/common/blacksmith_mayonnaise_maker/blacksmith_mayonnaise_maker.c"

#include "graphics/common/special_merchant_record_player/special_merchant_record_player.c"

#include "graphics/common/shop_quantity_arrow/shop_quantity_arrow.c"

#include "graphics/common/farm_status_resource_archive/farm_status_resource_archive.c"

#include "graphics/common/cooking_seasoning_mark/cooking_seasoning_mark.c"

#include "graphics/common/menu_selection_highlight/menu_selection_highlight.c"

#include "graphics/common/blacksmith_yarn_maker/blacksmith_yarn_maker.c"

const u16 gTownMapNonWinterBaseTilemap[] = INCBIN_U16("graphics/common/town_map/bg_30.map");

const u16 gTownMapNonWinterOverlayTilemap[] = INCBIN_U16("graphics/common/town_map/bg_29.map");

const u8 gTownMapNonWinterTiles[] = INCBIN_U8("graphics/common/town_map/nonwinter_tiles.4bpp.lz");

const u16 gTownMapNonWinterPalette[] = INCBIN_U16("graphics/common/town_map/nonwinter_palette_banks.gbapal");

const u16 gTownMapMountainCottageTilemap[] = INCBIN_U16("graphics/common/town_map/town_map_mountain_cottage_tilemap.map");

const u16 gTownMapFallTilemapPatch[] = INCBIN_U16("graphics/common/town_map/town_map_fall_tilemap_patch.map");

const u16 gTownMapSummerTilemapPatch[] = INCBIN_U16("graphics/common/town_map/town_map_summer_tilemap_patch.map");

const u16 gTownMapSpringTilemapPatch[] = INCBIN_U16("graphics/common/town_map/town_map_spring_tilemap_patch.map");

const u16 gTownMapSeasideCottageTilemap[] = INCBIN_U16("graphics/common/town_map/town_map_seaside_cottage_tilemap.map");

const u16 gTownMapTownCottageTilemap[] = INCBIN_U16("graphics/common/town_map/town_map_town_cottage_tilemap.map");

const u16 gTownMapWinterBaseTilemap[] = INCBIN_U16("graphics/common/town_map/bg_30.map");

const u16 gTownMapWinterOverlayTilemap[] = INCBIN_U16("graphics/common/town_map_winter/winter_bg_29.map");

const u8 gTownMapWinterTiles[] = INCBIN_U8("graphics/common/town_map_winter/winter_tiles.4bpp.lz");

const u16 gTownMapWinterPalette[] = INCBIN_U16("graphics/common/town_map_winter/winter_palette_banks.gbapal");

const u16 gTownMapMountainCottageWinterTilemap[] = INCBIN_U16("graphics/common/town_map/town_map_mountain_cottage_winter_tilemap.map");

const u16 gTownMapSeasideCottageWinterTilemap[] = INCBIN_U16("graphics/common/town_map/town_map_seaside_cottage_winter_tilemap.map");

const u16 gTownMapTownCottageWinterTilemap[] = INCBIN_U16("graphics/common/town_map/town_map_town_cottage_winter_tilemap.map");

const u8 gMapClockStatusGlyphTiles[] =
#if defined(REGION_JP)
    INCBIN_U8("graphics/jp/clock_font/clock_status_glyphs.4bpp")
#elif defined(REGION_US) || defined(REGION_EU)
    INCBIN_U8(
        "graphics/us/clock_font/clock_status_glyphs.4bpp",
        "graphics/common/clock_font/tail.bin"
    )
#elif defined(REGION_DE)
    INCBIN_U8(
        "graphics/de/clock_font/clock_status_glyphs.4bpp",
        "graphics/common/clock_font/tail.bin"
    )
#endif
;

#if defined(REGION_JP)
#include "graphics/jp/clock_indicators/clock_indicators.c"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#include "graphics/us/clock_indicators/clock_indicators.c"
#endif

const u8 gUiSharedTileData[] = INCBIN_U8("graphics/common/text_window/border.4bpp");

const u16 gUiSharedPaletteData[] = INCBIN_U16("graphics/common/text_window/border.gbapal");
