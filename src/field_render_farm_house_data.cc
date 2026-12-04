#include "field_render_farm_house_data.hh"
#include "map_terrain.hh"

// Resource symbols are defined at the actual regional source boundaries.
// These tables keep real relocations to them; generated tiles, palettes and
// tilemaps remain direct graphics build inputs.
extern u8 const gUnk_FarmHouseTilePatchResource_000[];
extern u8 const gUnk_FarmHouseTilePatchResource_001[];
extern u8 const gUnk_FarmHouseTilePatchResource_002[];
extern u8 const gUnk_FarmHouseTilePatchResource_003[];
extern u8 const gUnk_FarmHouseTilePatchResource_004[];
extern u8 const gUnk_FarmHouseTilePatchResource_005[];
extern u8 const gFarmhouseStockingFrames[];
extern u8 const gFarmRiverAnimationFrames[];
extern u8 const gFarmRiverWinterAnimationFrames[];
extern u8 const gFarmWestRiverbankAnimationFrames[];
extern u8 const gFarmWestRiverbankWinterAnimationFrames[];
extern u8 const gFarmShipmentBoxDepositFrames[];
extern u8 const gFarmShipmentBoxDepositWinterFrames[];
extern u8 const gIndoorShipmentBoxDepositFrames[];
extern u8 const gSouthTownRiverAnimationFrames[];
extern u8 const gSouthTownRiversidePlatformAnimationFrames[];
extern u8 const gSouthTownRiverWinterAnimationFrames[];
extern u8 const gSouthTownRiversidePlatformWinterAnimationFrames[];
extern u8 const gMothersHillWaterSurfaceAnimationFrames[];
extern u8 const gMothersHillWaterfallAnimationFrames[];
extern u8 const gMothersHillHotSpringAnimationFrames[];
extern u8 const gMothersHillWaterSurfaceWinterAnimationFrames[];
extern u8 const gMothersHillWaterfallWinterAnimationFrames[];
extern u8 const gMothersHillHotSpringWinterAnimationFrames[];
extern u8 const gMineralBeachSurfAnimationFrames[];
extern u8 const gChurchSideWallAnimationFrames[];
extern u8 const gMineralBeachSurfWinterAnimationFrames[];
extern u8 const gLakeMineEntranceWaterAnimationFrames[];
extern u8 const gUnk_FarmHouseTilePatchAnimationResource_000[];
extern u8 const gUnk_FarmHouseTilePatchAnimationResource_001[];

extern u8 const gUnk_FarmHouseVisualResource_000[];
extern u8 const gUnk_FarmHouseVisualResource_001[];
extern u8 const gUnk_FarmHouseVisualResource_004[];
extern u8 const gUnk_FarmHouseVisualResource_005[];
extern u8 const gUnk_FarmHouseVisualResource_006[];
extern u8 const gUnk_FarmHouseVisualResource_007[];
extern u8 const gUnk_FarmHouseVisualResource_010[];
extern u8 const gUnk_FarmHouseVisualResource_011[];
extern u8 const gUnk_FarmHouseVisualResource_012[];
extern u8 const gUnk_FarmHouseVisualResource_013[];
extern u8 const gUnk_FarmHouseVisualResource_014[];
extern u8 const gUnk_FarmHouseVisualResource_015[];
extern u8 const gUnk_FarmHouseVisualResource_016[];
extern u8 const gUnk_FarmHouseVisualResource_017[];
extern u8 const gUnk_FarmHouseVisualResource_018[];
extern u8 const gUnk_FarmHouseVisualResource_019[];
extern u8 const gUnk_FarmHouseVisualResource_022[];
extern u8 const gUnk_FarmHouseVisualResource_023[];
extern u8 const gUnk_FarmHouseVisualResource_024[];
extern u8 const gUnk_FarmHouseVisualResource_025[];
extern u8 const gUnk_FarmHouseVisualResource_028[];
extern u8 const gUnk_FarmHouseVisualResource_029[];
extern u8 const gUnk_FarmHouseVisualResource_030[];
extern u8 const gUnk_FarmHouseVisualResource_031[];
extern u8 const gUnk_FarmHouseVisualResource_034[];
extern u8 const gUnk_FarmHouseVisualResource_035[];
extern u8 const gUnk_FarmHouseVisualResource_036[];
extern u8 const gUnk_FarmHouseVisualResource_037[];
extern u8 const gUnk_FarmHouseVisualResource_038[];
extern u8 const gUnk_FarmHouseVisualResource_041[];
extern u8 const gUnk_FarmHouseVisualResource_042[];

FarmHouseTilePatchDescriptor const gMapTilePatch0 = {
    0x0099, gUnk_FarmHouseTilePatchResource_000,
};

FarmHouseTilePatchDescriptor const gMapTilePatch1 = {
    0x0099, gUnk_FarmHouseTilePatchResource_001,
};

FarmHouseTilePatchDescriptor const gMapTilePatch2 = {
    0x009F, gUnk_FarmHouseTilePatchResource_002,
};

FarmHouseTilePatchDescriptor const gMapTilePatch3 = {
    0x009F, gUnk_FarmHouseTilePatchResource_003,
};

FarmHouseTilePatchDescriptor const gMapTilePatch4 = {
    0x00AB, gUnk_FarmHouseTilePatchResource_004,
};

FarmHouseTilePatchDescriptor const gMapTilePatch5 = {
    0x00AB, gUnk_FarmHouseTilePatchResource_005,
};

FarmHouseTilePatchDescriptor const gFarmhouseStockingTilePatch = {
    0x0000, gFarmhouseStockingFrames,
};

FarmHouseTilePatchAnimationDescriptor const gFarmRiverTileAnimation = {
    { 0x003D, gFarmRiverAnimationFrames }, 16,
};

FarmHouseTilePatchAnimationDescriptor const gFarmRiverWinterTileAnimation = {
    { 0x003D, gFarmRiverWinterAnimationFrames }, 16,
};

FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankTileAnimation = {
    { 0x002F, gFarmWestRiverbankAnimationFrames }, 8,
};

FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankWinterTileAnimation = {
    { 0x002F, gFarmWestRiverbankWinterAnimationFrames }, 8,
};

FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositTilePatch = {
    0x0090, gFarmShipmentBoxDepositFrames,
};

FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositWinterTilePatch = {
    0x0090, gFarmShipmentBoxDepositWinterFrames,
};

FarmHouseTilePatchDescriptor const gIndoorShipmentBoxDepositTilePatch = {
    0x0000, gIndoorShipmentBoxDepositFrames,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverTileAnimation = {
    { 0x0000, gSouthTownRiverAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformTileAnimation = {
    { 0x0010, gSouthTownRiversidePlatformAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverWinterTileAnimation = {
    { 0x0000, gSouthTownRiverWinterAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformWinterTileAnimation = {
    { 0x0010, gSouthTownRiversidePlatformWinterAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceTileAnimation = {
    { 0x0025, gMothersHillWaterSurfaceAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallTileAnimation = {
    { 0x0010, gMothersHillWaterfallAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringTileAnimation = {
    { 0x0039, gMothersHillHotSpringAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceWinterTileAnimation = {
    { 0x0025, gMothersHillWaterSurfaceWinterAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallWinterTileAnimation = {
    { 0x0010, gMothersHillWaterfallWinterAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringWinterTileAnimation = {
    { 0x0039, gMothersHillHotSpringWinterAnimationFrames }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfTileAnimation = {
    { 0x0000, gMineralBeachSurfAnimationFrames }, 30,
};

FarmHouseTilePatchAnimationDescriptor const gChurchSideWallTileAnimation = {
    { 0x001E, gChurchSideWallAnimationFrames }, 7,
};

FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfWinterTileAnimation = {
    { 0x0000, gMineralBeachSurfWinterAnimationFrames }, 30,
};

FarmHouseTilePatchAnimationDescriptor const gLakeMineEntranceWaterTileAnimation = {
    { 0x0000, gLakeMineEntranceWaterAnimationFrames }, 10,
};

FarmHouseVisualDescriptor const gFarmHouseVisualDescriptors[7] = {
    {
        { 0x06, 0x04,
          { gUnk_FarmHouseVisualResource_000, gUnk_FarmHouseVisualResource_001, nullptr },
          gUnk_FarmHouseVisualResource_002, gUnk_FarmHouseVisualResource_003[0] },
        gUnk_FarmHouseVisualResource_004, 0x00000180,
        { gUnk_FarmHouseVisualResource_005, nullptr }, 0x0A, 0x01,
    },
    {
        { 0x15, 0x05,
          { gUnk_FarmHouseVisualResource_006, gUnk_FarmHouseVisualResource_007, nullptr },
          gUnk_FarmHouseVisualResource_008, gUnk_FarmHouseVisualResource_009[0] },
        gUnk_FarmHouseVisualResource_010, 0x000001C0,
        { gUnk_FarmHouseVisualResource_011, gUnk_FarmHouseVisualResource_012 }, 0x09, 0x03,
    },
    {
        { 0x15, 0x05,
          { gUnk_FarmHouseVisualResource_013, gUnk_FarmHouseVisualResource_014, nullptr },
          gUnk_FarmHouseVisualResource_008, gUnk_FarmHouseVisualResource_009[0] },
        gUnk_FarmHouseVisualResource_015, 0x000001C0,
        { gUnk_FarmHouseVisualResource_016, gUnk_FarmHouseVisualResource_017 }, 0x09, 0x03,
    },
    {
        { 0x0D, 0x0C,
          { gUnk_FarmHouseVisualResource_018, gUnk_FarmHouseVisualResource_019, nullptr },
          gUnk_FarmHouseVisualResource_020, gUnk_FarmHouseVisualResource_021[0] },
        gUnk_FarmHouseVisualResource_022, 0x00000200,
        { gUnk_FarmHouseVisualResource_023, nullptr }, 0x07, 0x01,
    },
    {
        { 0x18, 0x1B,
          { gUnk_FarmHouseVisualResource_024, gUnk_FarmHouseVisualResource_025, nullptr },
          gUnk_FarmHouseVisualResource_026, gUnk_FarmHouseVisualResource_027[0] },
        gUnk_FarmHouseVisualResource_028, 0x00000200,
        { gUnk_FarmHouseVisualResource_029, nullptr }, 0x07, 0x03,
    },
    {
        { 0x04, 0x05,
          { gUnk_FarmHouseVisualResource_030, gUnk_FarmHouseVisualResource_031, nullptr },
          gUnk_FarmHouseVisualResource_032, gUnk_FarmHouseVisualResource_033[0] },
        gUnk_FarmHouseVisualResource_034, 0x00000220,
        { gUnk_FarmHouseVisualResource_035, gUnk_FarmHouseVisualResource_036 }, 0x07, 0x01,
    },
    {
        { 0x0C, 0x0C,
          { gUnk_FarmHouseVisualResource_037, gUnk_FarmHouseVisualResource_038, nullptr },
          gUnk_FarmHouseVisualResource_039, gUnk_FarmHouseVisualResource_040[0] },
        gUnk_FarmHouseVisualResource_041, 0x00000200,
        { gUnk_FarmHouseVisualResource_042, nullptr }, 0x07, 0x04,
    },
};

FarmHouseTilePatchAnimationDescriptor const gMapTilePatchAnimation0 = {
    { 0x0200, gUnk_FarmHouseTilePatchAnimationResource_000 }, 12,
};

FarmHouseTilePatchAnimationDescriptor const gMapTilePatchAnimation1 = {
    { 0x0212, gUnk_FarmHouseTilePatchAnimationResource_001 }, 8,
};
