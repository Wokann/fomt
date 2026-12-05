#include "field_render_farm_house_data.hh"
#include "map_terrain.hh"

// Resource symbols are defined at the actual regional source boundaries.
// These tables keep real relocations to them; generated tiles, palettes and
// tilemaps remain direct graphics build inputs.
extern u8 const gFarmMailboxStyleFrames[];
extern u8 const gFarmWinterMailboxStyleFrames[];
extern u8 const gFarmDoghouseStyleFrames[];
extern u8 const gFarmWinterDoghouseStyleFrames[];
extern u8 const gFarmHouseWindowStyleFrames[];
extern u8 const gFarmWinterHouseWindowStyleFrames[];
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

extern u16 const gRoseSquareContestReceptionTilemapLayer0[];
extern u16 const gRoseSquareContestReceptionTilemapLayer1[];
extern u8 const gRoseSquareContestReceptionTilesLz[];
extern u16 const gRoseSquareContestReceptionPalette0[];
extern u16 const gRoseSquareCookingFestivalTilemapLayer0[];
extern u16 const gRoseSquareCookingFestivalTilemapLayer1[];
extern u8 const gRoseSquareCookingFestivalTilesLz[];
extern u16 const gRoseSquareCookingFestivalPalette0[];
extern u16 const gRoseSquareCookingFestivalPalette1[];
extern u16 const gRoseSquareNewYearsEveNoodlesTilemapLayer0[];
extern u16 const gRoseSquareNewYearsEveNoodlesTilemapLayer1[];
extern u8 const gRoseSquareNewYearsEveNoodlesTilesLz[];
extern u16 const gRoseSquareNewYearsEveNoodlesPalette0[];
extern u16 const gRoseSquareNewYearsEveNoodlesPalette1[];
extern u16 const gRoseSquareChickenFestivalTilemapLayer0[];
extern u16 const gRoseSquareChickenFestivalTilemapLayer1[];
extern u8 const gRoseSquareChickenFestivalTilesLz[];
extern u16 const gRoseSquareChickenFestivalPalette0[];
extern u16 const gRoseSquareHorseRaceTilemapLayer0[];
extern u16 const gRoseSquareHorseRaceTilemapLayer1[];
extern u8 const gRoseSquareHorseRaceTilesLz[];
extern u16 const gRoseSquareHorseRacePalette0[];
extern u16 const gRoseSquareRiceCakeFestivalTilemapLayer0[];
extern u16 const gRoseSquareRiceCakeFestivalTilemapLayer1[];
extern u8 const gRoseSquareRiceCakeFestivalTilesLz[];
extern u16 const gRoseSquareRiceCakeFestivalPalette0[];
extern u16 const gRoseSquareRiceCakeFestivalPalette1[];
extern u16 const gRoseSquareHarvestFestivalTilemapLayer0[];
extern u16 const gRoseSquareHarvestFestivalTilemapLayer1[];
extern u8 const gRoseSquareHarvestFestivalTilesLz[];
extern u16 const gRoseSquareHarvestFestivalPalette0[];

FarmHouseTilePatchDescriptor const gFarmMailboxStyleTilePatch = {
    0x0099, gFarmMailboxStyleFrames,
};

FarmHouseTilePatchDescriptor const gFarmWinterMailboxStyleTilePatch = {
    0x0099, gFarmWinterMailboxStyleFrames,
};

FarmHouseTilePatchDescriptor const gFarmDoghouseStyleTilePatch = {
    0x009F, gFarmDoghouseStyleFrames,
};

FarmHouseTilePatchDescriptor const gFarmWinterDoghouseStyleTilePatch = {
    0x009F, gFarmWinterDoghouseStyleFrames,
};

FarmHouseTilePatchDescriptor const gFarmHouseWindowStyleTilePatch = {
    0x00AB, gFarmHouseWindowStyleFrames,
};

FarmHouseTilePatchDescriptor const gFarmWinterHouseWindowStyleTilePatch = {
    0x00AB, gFarmWinterHouseWindowStyleFrames,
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

#include "data/maps/rose_square/festival_visuals.inc"

FarmHouseTilePatchAnimationDescriptor const gMapTilePatchAnimation0 = {
    { 0x0200, gUnk_FarmHouseTilePatchAnimationResource_000 }, 12,
};

FarmHouseTilePatchAnimationDescriptor const gMapTilePatchAnimation1 = {
    { 0x0212, gUnk_FarmHouseTilePatchAnimationResource_001 }, 8,
};
