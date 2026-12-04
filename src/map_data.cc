#include "map_data.hh"
#include "map_terrain.hh"

extern "C" {

// All 272 distinct compressed visual payloads build from PNG/PAL/native maps.
// Shared fields reference the same physical payload, not copied assets.
extern u8 const gMapFarmAndTutorialTilesLz[];
extern u8 const gMapFarmDayAndTutorialPaletteLz[];
extern u8 const gMapFarmNightPaletteLz[];
extern u8 const gMapFarmTilemapLayer0Lz[];
extern u8 const gMapFarmTilemapLayer1Lz[];
extern u8 const gMapFarmTilemapLayer2Lz[];
extern u8 const gMapFarmWinterTilesLz[];
extern u8 const gMapFarmWinterDayPaletteLz[];
extern u8 const gMapFarmWinterNightPaletteLz[];
extern u8 const gMapFarmWinterTilemapLayer0Lz[];
extern u8 const gMapFarmWinterTilemapLayer1Lz[];
extern u8 const gMapFarmWinterTilemapLayer2Lz[];
extern u8 const gMapRoseSquareTilesLz[];
extern u8 const gMapRoseSquareDayPaletteLz[];
extern u8 const gMapRoseSquareNightPaletteLz[];
extern u8 const gMapRoseSquareTilemapLayer0Lz[];
extern u8 const gMapRoseSquareTilemapLayer1Lz[];
extern u8 const gMapRoseSquareTilemapLayer2Lz[];
extern u8 const gMapRoseSquareWinterTilesLz[];
extern u8 const gMapRoseSquareWinterDayPaletteLz[];
extern u8 const gMapRoseSquareWinterNightPaletteLz[];
extern u8 const gMapRoseSquareWinterTilemapLayer0Lz[];
extern u8 const gMapRoseSquareWinterTilemapLayer1Lz[];
extern u8 const gMapRoseSquareWinterTilemapLayer2Lz[];
extern u8 const gMapNorthSideTownTilesLz[];
extern u8 const gMapNorthSideTownDayPaletteLz[];
extern u8 const gMapNorthSideTownNightPaletteLz[];
extern u8 const gMapNorthSideTownTilemapLayer0Lz[];
extern u8 const gMapNorthSideTownTilemapLayer1Lz[];
extern u8 const gMapNorthSideTownTilemapLayer2Lz[];
extern u8 const gMapNorthSideTownWinterTilesLz[];
extern u8 const gMapNorthSideTownWinterDayPaletteLz[];
extern u8 const gMapNorthSideTownWinterNightPaletteLz[];
extern u8 const gMapNorthSideTownWinterTilemapLayer0Lz[];
extern u8 const gMapNorthSideTownWinterTilemapLayer1Lz[];
extern u8 const gMapNorthSideTownWinterTilemapLayer2Lz[];
extern u8 const gMapSouthSideTownTilesLz[];
extern u8 const gMapSouthSideTownDayPaletteLz[];
extern u8 const gMapSouthSideTownNightPaletteLz[];
extern u8 const gMapSouthSideTownTilemapLayer0Lz[];
extern u8 const gMapSouthSideTownTilemapLayer1Lz[];
extern u8 const gMapSouthSideTownTilemapLayer2Lz[];
extern u8 const gMapSouthSideTownWinterTilesLz[];
extern u8 const gMapSouthSideTownWinterDayPaletteLz[];
extern u8 const gMapSouthSideTownWinterNightPaletteLz[];
extern u8 const gMapSouthSideTownWinterTilemapLayer0Lz[];
extern u8 const gMapSouthSideTownWinterTilemapLayer1Lz[];
extern u8 const gMapSouthSideTownWinterTilemapLayer2Lz[];
extern u8 const gMapMineralBeachTilesLz[];
extern u8 const gMapMineralBeachDayPaletteLz[];
extern u8 const gMapMineralBeachNightPaletteLz[];
extern u8 const gMapMineralBeachTilemapLayer0Lz[];
extern u8 const gMapMineralBeachTilemapLayer1Lz[];
extern u8 const gMapMineralBeachTilemapLayer2Lz[];
extern u8 const gMapMineralBeachWinterTilesLz[];
extern u8 const gMapMineralBeachWinterDayPaletteLz[];
extern u8 const gMapMineralBeachWinterNightPaletteLz[];
extern u8 const gMapMineralBeachWinterTilemapLayer0Lz[];
extern u8 const gMapMineralBeachWinterTilemapLayer1Lz[];
extern u8 const gMapMineralBeachWinterTilemapLayer2Lz[];
extern u8 const gMapBehindChurchAndForestTilesLz[];
extern u8 const gMapBehindChurchAndForestDayPaletteLz[];
extern u8 const gMapBehindChurchAndForestNightPaletteLz[];
extern u8 const gMapBehindChurchTilemapLayer0Lz[];
extern u8 const gMapBehindChurchTilemapLayer1Lz[];
extern u8 const gMapBehindChurchTilemapLayer2Lz[];
extern u8 const gMapBehindChurchAndForestWinterTilesLz[];
extern u8 const gMapBehindChurchAndForestWinterDayPaletteLz[];
extern u8 const gMapBehindChurchAndForestWinterNightPaletteLz[];
extern u8 const gMapBehindChurchWinterTilemapLayer0Lz[];
extern u8 const gMapBehindChurchWinterTilemapLayer1Lz[];
extern u8 const gMapBehindChurchWinterTilemapLayer2Lz[];
extern u8 const gMapForestTilemapLayer0Lz[];
extern u8 const gMapForestTilemapLayer1Lz[];
extern u8 const gMapForestTilemapLayer2Lz[];
extern u8 const gMapForestWinterTilemapLayer0Lz[];
extern u8 const gMapForestWinterTilemapLayer1Lz[];
extern u8 const gMapForestWinterTilemapLayer2Lz[];
extern u8 const gMapMothersHillMiddleTilesLz[];
extern u8 const gMapMothersHillMiddleDayPaletteLz[];
extern u8 const gMapMothersHillMiddleNightPaletteLz[];
extern u8 const gMapMothersHillMiddleTilemapLayer0Lz[];
extern u8 const gMapMothersHillMiddleTilemapLayer1Lz[];
extern u8 const gMapMothersHillMiddleTilemapLayer2Lz[];
extern u8 const gMapMothersHillMiddleWinterTilesLz[];
extern u8 const gMapMothersHillMiddleWinterDayPaletteLz[];
extern u8 const gMapMothersHillMiddleWinterNightPaletteLz[];
extern u8 const gMapMothersHillMiddleWinterTilemapLayer0Lz[];
extern u8 const gMapMothersHillMiddleWinterTilemapLayer1Lz[];
extern u8 const gMapMothersHillMiddleWinterTilemapLayer2Lz[];
extern u8 const gMapMothersHillSummitTilesLz[];
extern u8 const gMapMothersHillSummitDayPaletteLz[];
extern u8 const gMapMothersHillSummitNightPaletteLz[];
extern u8 const gMapMothersHillSummitTilemapLayer0Lz[];
extern u8 const gMapMothersHillSummitTilemapLayer1Lz[];
extern u8 const gMapMothersHillSummitTilemapLayer2Lz[];
extern u8 const gMapMothersHillSummitWinterTilesLz[];
extern u8 const gMapMothersHillSummitWinterDayPaletteLz[];
extern u8 const gMapMothersHillSummitWinterNightPaletteLz[];
extern u8 const gMapMothersHillSummitWinterTilemapLayer0Lz[];
extern u8 const gMapMothersHillSummitWinterTilemapLayer1Lz[];
extern u8 const gMapMothersHillSummitWinterTilemapLayer2Lz[];
extern u8 const gMapAjaWineryTilesLz[];
extern u8 const gMapAjaWineryPaletteLz[];
extern u8 const gMapAjaWinery1FTilemapLayer0Lz[];
extern u8 const gMapAjaWinery1FTilemapLayer1Lz[];
extern u8 const gMapAjaWinery1FTilemapLayer2Lz[];
extern u8 const gMapAjaWinery2FTilemapLayer0Lz[];
extern u8 const gMapAjaWinery2FTilemapLayer1Lz[];
extern u8 const gMapAjaWinery2FTilemapLayer2Lz[];
extern u8 const gMapAjaWineryStorage1FTilemapLayer0Lz[];
extern u8 const gMapAjaWineryStorage1FTilemapLayer1Lz[];
extern u8 const gMapAjaWineryStorage1FTilemapLayer2Lz[];
extern u8 const gMapAjaWineryStorageB1FTilemapLayer0Lz[];
extern u8 const gMapAjaWineryStorageB1FTilemapLayer1Lz[];
extern u8 const gMapAjaWineryStorageB1FTilemapLayer2Lz[];
extern u8 const gMapInnTilesLz[];
extern u8 const gMapInnPaletteLz[];
extern u8 const gMapInn1FTilemapLayer0Lz[];
extern u8 const gMapInn1FTilemapLayer1Lz[];
extern u8 const gMapInn1FTilemapLayer2Lz[];
extern u8 const gMapInnBackRoomTilemapLayer0Lz[];
extern u8 const gMapInnBackRoomTilemapLayer1Lz[];
extern u8 const gMapInnBackRoomTilemapLayer2Lz[];
extern u8 const gMapInn2FTilemapLayer0Lz[];
extern u8 const gMapInn2FTilemapLayer1Lz[];
extern u8 const gMapInn2FTilemapLayer2Lz[];
extern u8 const gMapSupermarketTilesLz[];
extern u8 const gMapSupermarketPaletteLz[];
extern u8 const gMapSupermarketTilemapLayer0Lz[];
extern u8 const gMapSupermarketTilemapLayer1Lz[];
extern u8 const gMapSupermarketTilemapLayer2Lz[];
extern u8 const gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz[];
extern u8 const gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz[];
extern u8 const gMapSupermarketBackRoomTilemapLayer0Lz[];
extern u8 const gMapSupermarketBackRoomTilemapLayer1Lz[];
extern u8 const gMapSupermarketBackRoomTilemapLayer2Lz[];
extern u8 const gMapKaiRestaurantTilemapLayer0Lz[];
extern u8 const gMapKaiRestaurantTilemapLayer1Lz[];
extern u8 const gMapKaiRestaurantTilemapLayer2Lz[];
extern u8 const gMapZackHouseTilemapLayer0Lz[];
extern u8 const gMapZackHouseTilemapLayer1Lz[];
extern u8 const gMapZackHouseTilemapLayer2Lz[];
extern u8 const gMapClinicAndChurchTilesLz[];
extern u8 const gMapClinicAndChurchPaletteLz[];
extern u8 const gMapMineralClinic1FTilemapLayer0Lz[];
extern u8 const gMapMineralClinic1FTilemapLayer1Lz[];
extern u8 const gMapMineralClinic1FTilemapLayer2Lz[];
extern u8 const gMapMineralClinic2FTilemapLayer0Lz[];
extern u8 const gMapMineralClinic2FTilemapLayer1Lz[];
extern u8 const gMapMineralClinic2FTilemapLayer2Lz[];
extern u8 const gMapChurchTilemapLayer0Lz[];
extern u8 const gMapChurchTilemapLayer1Lz[];
extern u8 const gMapChurchTilemapLayer2Lz[];
extern u8 const gMapLibraryAndBasilHouseTilesLz[];
extern u8 const gMapLibraryAndBasilHousePaletteLz[];
extern u8 const gMapLibrary1FTilemapLayer0Lz[];
extern u8 const gMapLibrary1FTilemapLayer1Lz[];
extern u8 const gMapLibrary1FTilemapLayer2Lz[];
extern u8 const gMapLibrary2FTilemapLayer0Lz[];
extern u8 const gMapLibrary2FTilemapLayer1Lz[];
extern u8 const gMapLibrary2FTilemapLayer2Lz[];
extern u8 const gMapBasilHouse1FTilemapLayer0Lz[];
extern u8 const gMapBasilHouse1FTilemapLayer1Lz[];
extern u8 const gMapBasilHouse1FTilemapLayer2Lz[];
extern u8 const gMapBasilHouse2FTilemapLayer0Lz[];
extern u8 const gMapBasilHouse2FTilemapLayer1Lz[];
extern u8 const gMapBasilHouse2FTilemapLayer2Lz[];
extern u8 const gMapFarmAnimalBuildingsAndMineEntranceTilesLz[];
extern u8 const gMapFarmAnimalBuildingsAndMineEntrancePaletteLz[];
extern u8 const gMapChickenCoopTilemapLayer0Lz[];
extern u8 const gMapChickenCoopTilemapLayer1Lz[];
extern u8 const gMapChickenCoopTilemapLayer2Lz[];
extern u8 const gMapChickenCoopUpgrade1TilemapLayer0Lz[];
extern u8 const gMapChickenCoopUpgrade1TilemapLayer1Lz[];
extern u8 const gMapChickenCoopUpgrade1TilemapLayer2Lz[];
extern u8 const gMapBarnTilemapLayer0Lz[];
extern u8 const gMapBarnTilemapLayer1Lz[];
extern u8 const gMapBarnTilemapLayer2Lz[];
extern u8 const gMapBarnUpgrade1TilemapLayer0Lz[];
extern u8 const gMapBarnUpgrade1TilemapLayer1Lz[];
extern u8 const gMapBarnUpgrade1TilemapLayer2Lz[];
extern u8 const gMapHorseStableTilemapLayer0Lz[];
extern u8 const gMapHorseStableTilemapLayer1Lz[];
extern u8 const gMapHorseStableTilemapLayer2Lz[];
extern u8 const gMapFarmhouseTilesLz[];
extern u8 const gMapFarmhousePaletteLz[];
extern u8 const gMapFarmhouseTilemapLayer0Lz[];
extern u8 const gMapFarmhouseTilemapLayer1Lz[];
extern u8 const gMapFarmhouseTilemapLayer2Lz[];
extern u8 const gMapFarmhouseUpgrade1TilemapLayer0Lz[];
extern u8 const gMapFarmhouseUpgrade1TilemapLayer1Lz[];
extern u8 const gMapFarmhouseUpgrade1TilemapLayer2Lz[];
extern u8 const gMapFarmhouseUpgrade2TilemapLayer0Lz[];
extern u8 const gMapFarmhouseUpgrade2TilemapLayer1Lz[];
extern u8 const gMapFarmhouseUpgrade2TilemapLayer2Lz[];
extern u8 const gMapPoultryFarmHouseTilesLz[];
extern u8 const gMapPoultryFarmHousePaletteLz[];
extern u8 const gMapPoultryFarmHouse1FTilemapLayer0Lz[];
extern u8 const gMapPoultryFarmHouse1FTilemapLayer1Lz[];
extern u8 const gMapPoultryFarmHouse1FTilemapLayer2Lz[];
extern u8 const gMapPoultryFarmHouse2FTilemapLayer0Lz[];
extern u8 const gMapPoultryFarmHouse2FTilemapLayer1Lz[];
extern u8 const gMapPoultryFarmHouse2FTilemapLayer2Lz[];
extern u8 const gMapYodelRanchHouseTilesLz[];
extern u8 const gMapYodelRanchHousePaletteLz[];
extern u8 const gMapYodelRanchHouse1FTilemapLayer0Lz[];
extern u8 const gMapYodelRanchHouse1FTilemapLayer1Lz[];
extern u8 const gMapYodelRanchHouse1FTilemapLayer2Lz[];
extern u8 const gMapYodelRanchHouse2FTilemapLayer0Lz[];
extern u8 const gMapYodelRanchHouse2FTilemapLayer1Lz[];
extern u8 const gMapYodelRanchHouse2FTilemapLayer2Lz[];
extern u8 const gMapBlacksmithAndGotzHouseTilesLz[];
extern u8 const gMapBlacksmithAndGotzHousePaletteLz[];
extern u8 const gMapBlacksmithTilemapLayer0Lz[];
extern u8 const gMapBlacksmithTilemapLayer1Lz[];
extern u8 const gMapBlacksmithTilemapLayer2Lz[];
extern u8 const gMapGotzHouseTilemapLayer0Lz[];
extern u8 const gMapGotzHouseTilemapLayer1Lz[];
extern u8 const gMapGotzHouseTilemapLayer2Lz[];
extern u8 const gMapMayorAndEllenHousesTilesLz[];
extern u8 const gMapMayorAndEllenHousesPaletteLz[];
extern u8 const gMapMayorHouseTilemapLayer0Lz[];
extern u8 const gMapMayorHouseTilemapLayer1Lz[];
extern u8 const gMapMayorHouseTilemapLayer2Lz[];
extern u8 const gMapEllenHouseTilemapLayer0Lz[];
extern u8 const gMapEllenHouseTilemapLayer1Lz[];
extern u8 const gMapEllenHouseTilemapLayer2Lz[];
extern u8 const gMapHarvestSpritesHutTilesLz[];
extern u8 const gMapHarvestSpritesHutPaletteLz[];
extern u8 const gMapHarvestSpritesHutTilemapLayer0Lz[];
extern u8 const gMapHarvestSpritesHutTilemapLayer1Lz[];
extern u8 const gMapHarvestSpritesHutTilemapLayer2Lz[];
extern u8 const gMapCottagesTilesLz[];
extern u8 const gMapCottagesPaletteLz[];
extern u8 const gMapMountainCottageTilemapLayer0Lz[];
extern u8 const gMapMountainCottageTilemapLayer1Lz[];
extern u8 const gMapMountainCottageTilemapLayer2Lz[];
extern u8 const gMapBeachHouseTilemapLayer0Lz[];
extern u8 const gMapBeachHouseTilemapLayer1Lz[];
extern u8 const gMapBeachHouseTilemapLayer2Lz[];
extern u8 const gMapTownCottageTilemapLayer0Lz[];
extern u8 const gMapTownCottageTilemapLayer1Lz[];
extern u8 const gMapTownCottageTilemapLayer2Lz[];
extern u8 const gMapMineFloorsTilesLz[];
extern u8 const gMapMineFloorsPaletteLz[];
extern u8 const gMapMineStartingFloorTilemapLayer0Lz[];
extern u8 const gMapMineStartingFloorTilemapLayer1Lz[];
extern u8 const gMapMineStartingFloorTilemapLayer2Lz[];
extern u8 const gMapMineFloorMultipleOfFiveTilemapLayer0Lz[];
extern u8 const gMapMineFloorMultipleOfFiveTilemapLayer1Lz[];
extern u8 const gMapMineFloorMultipleOfFiveTilemapLayer2Lz[];
extern u8 const gMapMineFloorMultipleOfThreeTilemapLayer0Lz[];
extern u8 const gMapMineFloorMultipleOfThreeTilemapLayer1Lz[];
extern u8 const gMapMineFloorMultipleOfThreeTilemapLayer2Lz[];
extern u8 const gMapMineStandardFloorTilemapLayer0Lz[];
extern u8 const gMapMineStandardFloorTilemapLayer1Lz[];
extern u8 const gMapMineStandardFloorTilemapLayer2Lz[];
extern u8 const gMapLakeMineEntranceTilemapLayer0Lz[];
extern u8 const gMapLakeMineEntranceTilemapLayer1Lz[];
extern u8 const gMapLakeMineEntranceTilemapLayer2Lz[];
extern u8 const gMapLakeMineUndergroundLakeTilemapLayer0Lz[];
extern u8 const gMapLakeMineUndergroundLakeTilemapLayer1Lz[];
extern u8 const gMapLakeMineUndergroundLakeTilemapLayer2Lz[];
extern u8 const gMapTutorialAnimalFieldTilemapLayer0Lz[];
extern u8 const gMapTutorialAnimalFieldTilemapLayer1Lz[];
extern u8 const gMapTutorialChickenCoopTilemapLayer0Lz[];
extern u8 const gMapTutorialChickenCoopTilemapLayer1Lz[];
extern u8 const gMapTutorialBarnTilemapLayer0Lz[];
extern u8 const gMapTutorialBarnTilemapLayer1Lz[];
extern u8 const gMapSpringMineEntranceTilemapLayer0Lz[];
extern u8 const gMapSpringMineEntranceTilemapLayer1Lz[];

// Each resource label names its payload, not an EU-only archive header.
MapData const gMapData[MAP_DATA_COUNT] = {
    /* 0x00 */ {
        gMapFarmAndTutorialTilesLz,
        { gMapFarmDayAndTutorialPaletteLz, gMapFarmNightPaletteLz },
        { gMapFarmTilemapLayer0Lz, gMapFarmTilemapLayer1Lz, gMapFarmTilemapLayer2Lz },
        gMapFarmTerrainAttributes,
        gMapFarmTerrainGrid,
        0x0080, 0x0058, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x01 */ {
        gMapFarmWinterTilesLz,
        { gMapFarmWinterDayPaletteLz, gMapFarmWinterNightPaletteLz },
        { gMapFarmWinterTilemapLayer0Lz, gMapFarmWinterTilemapLayer1Lz, gMapFarmWinterTilemapLayer2Lz },
        gMapFarmTerrainAttributes,
        gMapFarmTerrainGrid,
        0x0080, 0x0058, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x02 */ {
        gMapRoseSquareTilesLz,
        { gMapRoseSquareDayPaletteLz, gMapRoseSquareNightPaletteLz },
        { gMapRoseSquareTilemapLayer0Lz, gMapRoseSquareTilemapLayer1Lz, gMapRoseSquareTilemapLayer2Lz },
        gMapRoseSquareTerrainAttributes,
        gMapRoseSquareTerrainGrid,
        0x003C, 0x0038, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x03 */ {
        gMapRoseSquareWinterTilesLz,
        { gMapRoseSquareWinterDayPaletteLz, gMapRoseSquareWinterNightPaletteLz },
        { gMapRoseSquareWinterTilemapLayer0Lz, gMapRoseSquareWinterTilemapLayer1Lz, gMapRoseSquareWinterTilemapLayer2Lz },
        gMapRoseSquareTerrainAttributes,
        gMapRoseSquareTerrainGrid,
        0x003C, 0x0038, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x04 */ {
        gMapNorthSideTownTilesLz,
        { gMapNorthSideTownDayPaletteLz, gMapNorthSideTownNightPaletteLz },
        { gMapNorthSideTownTilemapLayer0Lz, gMapNorthSideTownTilemapLayer1Lz, gMapNorthSideTownTilemapLayer2Lz },
        gMapNorthSideTownTerrainAttributes,
        gMapNorthSideTownTerrainGrid,
        0x00B0, 0x0058, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x05 */ {
        gMapNorthSideTownWinterTilesLz,
        { gMapNorthSideTownWinterDayPaletteLz, gMapNorthSideTownWinterNightPaletteLz },
        { gMapNorthSideTownWinterTilemapLayer0Lz, gMapNorthSideTownWinterTilemapLayer1Lz, gMapNorthSideTownWinterTilemapLayer2Lz },
        gMapNorthSideTownTerrainAttributes,
        gMapNorthSideTownTerrainGrid,
        0x00B0, 0x0058, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x06 */ {
        gMapSouthSideTownTilesLz,
        { gMapSouthSideTownDayPaletteLz, gMapSouthSideTownNightPaletteLz },
        { gMapSouthSideTownTilemapLayer0Lz, gMapSouthSideTownTilemapLayer1Lz, gMapSouthSideTownTilemapLayer2Lz },
        gMapSouthSideTownTerrainAttributes,
        gMapSouthSideTownTerrainGrid,
        0x00AD, 0x0040, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x07 */ {
        gMapSouthSideTownWinterTilesLz,
        { gMapSouthSideTownWinterDayPaletteLz, gMapSouthSideTownWinterNightPaletteLz },
        { gMapSouthSideTownWinterTilemapLayer0Lz, gMapSouthSideTownWinterTilemapLayer1Lz, gMapSouthSideTownWinterTilemapLayer2Lz },
        gMapSouthSideTownTerrainAttributes,
        gMapSouthSideTownTerrainGrid,
        0x00AD, 0x0040, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x08 */ {
        gMapMineralBeachTilesLz,
        { gMapMineralBeachDayPaletteLz, gMapMineralBeachNightPaletteLz },
        { gMapMineralBeachTilemapLayer0Lz, gMapMineralBeachTilemapLayer1Lz, gMapMineralBeachTilemapLayer2Lz },
        gMapMineralBeachTerrainAttributes,
        gMapMineralBeachTerrainGrid,
        0x0040, 0x0050, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x09 */ {
        gMapMineralBeachWinterTilesLz,
        { gMapMineralBeachWinterDayPaletteLz, gMapMineralBeachWinterNightPaletteLz },
        { gMapMineralBeachWinterTilemapLayer0Lz, gMapMineralBeachWinterTilemapLayer1Lz, gMapMineralBeachWinterTilemapLayer2Lz },
        gMapMineralBeachTerrainAttributes,
        gMapMineralBeachTerrainGrid,
        0x0040, 0x0050, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x0A */ {
        gMapBehindChurchAndForestTilesLz,
        { gMapBehindChurchAndForestDayPaletteLz, gMapBehindChurchAndForestNightPaletteLz },
        { gMapBehindChurchTilemapLayer0Lz, gMapBehindChurchTilemapLayer1Lz, gMapBehindChurchTilemapLayer2Lz },
        gMapBehindChurchTerrainAttributes,
        gMapBehindChurchTerrainGrid,
        0x0040, 0x0030, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x0B */ {
        gMapBehindChurchAndForestWinterTilesLz,
        { gMapBehindChurchAndForestWinterDayPaletteLz, gMapBehindChurchAndForestWinterNightPaletteLz },
        { gMapBehindChurchWinterTilemapLayer0Lz, gMapBehindChurchWinterTilemapLayer1Lz, gMapBehindChurchWinterTilemapLayer2Lz },
        gMapBehindChurchTerrainAttributes,
        gMapBehindChurchTerrainGrid,
        0x0040, 0x0030, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x0C */ {
        gMapBehindChurchAndForestTilesLz,
        { gMapBehindChurchAndForestDayPaletteLz, gMapBehindChurchAndForestNightPaletteLz },
        { gMapForestTilemapLayer0Lz, gMapForestTilemapLayer1Lz, gMapForestTilemapLayer2Lz },
        gMapForestTerrainAttributes,
        gMapForestTerrainGrid,
        0x0080, 0x0040, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x0D */ {
        gMapBehindChurchAndForestWinterTilesLz,
        { gMapBehindChurchAndForestWinterDayPaletteLz, gMapBehindChurchAndForestWinterNightPaletteLz },
        { gMapForestWinterTilemapLayer0Lz, gMapForestWinterTilemapLayer1Lz, gMapForestWinterTilemapLayer2Lz },
        gMapForestTerrainAttributes,
        gMapForestTerrainGrid,
        0x0080, 0x0040, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x0E */ {
        gMapMothersHillMiddleTilesLz,
        { gMapMothersHillMiddleDayPaletteLz, gMapMothersHillMiddleNightPaletteLz },
        { gMapMothersHillMiddleTilemapLayer0Lz, gMapMothersHillMiddleTilemapLayer1Lz, gMapMothersHillMiddleTilemapLayer2Lz },
        gMapMothersHillMiddleTerrainAttributes,
        gMapMothersHillMiddleTerrainGrid,
        0x0096, 0x0064, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x0F */ {
        gMapMothersHillMiddleWinterTilesLz,
        { gMapMothersHillMiddleWinterDayPaletteLz, gMapMothersHillMiddleWinterNightPaletteLz },
        { gMapMothersHillMiddleWinterTilemapLayer0Lz, gMapMothersHillMiddleWinterTilemapLayer1Lz, gMapMothersHillMiddleWinterTilemapLayer2Lz },
        gMapMothersHillMiddleTerrainAttributes,
        gMapMothersHillMiddleTerrainGrid,
        0x0096, 0x0064, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x10 */ {
        gMapMothersHillSummitTilesLz,
        { gMapMothersHillSummitDayPaletteLz, gMapMothersHillSummitNightPaletteLz },
        { gMapMothersHillSummitTilemapLayer0Lz, gMapMothersHillSummitTilemapLayer1Lz, gMapMothersHillSummitTilemapLayer2Lz },
        gMapMothersHillSummitTerrainAttributes,
        gMapMothersHillSummitTerrainGrid,
        0x003C, 0x003C, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x11 */ {
        gMapMothersHillSummitWinterTilesLz,
        { gMapMothersHillSummitWinterDayPaletteLz, gMapMothersHillSummitWinterNightPaletteLz },
        { gMapMothersHillSummitWinterTilemapLayer0Lz, gMapMothersHillSummitWinterTilemapLayer1Lz, gMapMothersHillSummitWinterTilemapLayer2Lz },
        gMapMothersHillSummitTerrainAttributes,
        gMapMothersHillSummitTerrainGrid,
        0x003C, 0x003C, 0x00, { 0x00, 0x00, 0x00 },
    },
    /* 0x12 */ {
        gMapAjaWineryTilesLz,
        { gMapAjaWineryPaletteLz, gMapAjaWineryPaletteLz },
        { gMapAjaWinery1FTilemapLayer0Lz, gMapAjaWinery1FTilemapLayer1Lz, gMapAjaWinery1FTilemapLayer2Lz },
        gMapAjaWinery1FTerrainAttributes,
        gMapAjaWinery1FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x13 */ {
        gMapAjaWineryTilesLz,
        { gMapAjaWineryPaletteLz, gMapAjaWineryPaletteLz },
        { gMapAjaWinery2FTilemapLayer0Lz, gMapAjaWinery2FTilemapLayer1Lz, gMapAjaWinery2FTilemapLayer2Lz },
        gMapAjaWinery2FTerrainAttributes,
        gMapAjaWinery2FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x14 */ {
        gMapAjaWineryTilesLz,
        { gMapAjaWineryPaletteLz, gMapAjaWineryPaletteLz },
        { gMapAjaWineryStorage1FTilemapLayer0Lz, gMapAjaWineryStorage1FTilemapLayer1Lz, gMapAjaWineryStorage1FTilemapLayer2Lz },
        gMapAjaWineryStorage1FTerrainAttributes,
        gMapAjaWineryStorage1FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x15 */ {
        gMapAjaWineryTilesLz,
        { gMapAjaWineryPaletteLz, gMapAjaWineryPaletteLz },
        { gMapAjaWineryStorageB1FTilemapLayer0Lz, gMapAjaWineryStorageB1FTilemapLayer1Lz, gMapAjaWineryStorageB1FTilemapLayer2Lz },
        gMapAjaWineryStorageB1FTerrainAttributes,
        gMapAjaWineryStorageB1FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x16 */ {
        gMapInnTilesLz,
        { gMapInnPaletteLz, gMapInnPaletteLz },
        { gMapInn1FTilemapLayer0Lz, gMapInn1FTilemapLayer1Lz, gMapInn1FTilemapLayer2Lz },
        gMapInn1FTerrainAttributes,
        gMapInn1FTerrainGrid,
        0x002E, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x17 */ {
        gMapInnTilesLz,
        { gMapInnPaletteLz, gMapInnPaletteLz },
        { gMapInnBackRoomTilemapLayer0Lz, gMapInnBackRoomTilemapLayer1Lz, gMapInnBackRoomTilemapLayer2Lz },
        gMapInnBackRoomTerrainAttributes,
        gMapInnBackRoomTerrainGrid,
        0x002E, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x18 */ {
        gMapInnTilesLz,
        { gMapInnPaletteLz, gMapInnPaletteLz },
        { gMapInn2FTilemapLayer0Lz, gMapInn2FTilemapLayer1Lz, gMapInn2FTilemapLayer2Lz },
        gMapInn2FTerrainAttributes,
        gMapInn2FTerrainGrid,
        0x002E, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x19 */ {
        gMapSupermarketTilesLz,
        { gMapSupermarketPaletteLz, gMapSupermarketPaletteLz },
        { gMapSupermarketTilemapLayer0Lz, gMapSupermarketTilemapLayer1Lz, gMapSupermarketTilemapLayer2Lz },
        gMapSupermarketTerrainAttributes,
        gMapSupermarketTerrainGrid,
        0x0024, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x1A */ {
        gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz,
        { gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz, gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz },
        { gMapSupermarketBackRoomTilemapLayer0Lz, gMapSupermarketBackRoomTilemapLayer1Lz, gMapSupermarketBackRoomTilemapLayer2Lz },
        gMapSupermarketBackRoomTerrainAttributes,
        gMapSupermarketBackRoomTerrainGrid,
        0x0024, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x1B */ {
        gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz,
        { gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz, gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz },
        { gMapKaiRestaurantTilemapLayer0Lz, gMapKaiRestaurantTilemapLayer1Lz, gMapKaiRestaurantTilemapLayer2Lz },
        gMapKaiRestaurantTerrainAttributes,
        gMapKaiRestaurantTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x1C */ {
        gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz,
        { gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz, gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz },
        { gMapZackHouseTilemapLayer0Lz, gMapZackHouseTilemapLayer1Lz, gMapZackHouseTilemapLayer2Lz },
        gMapZackHouseTerrainAttributes,
        gMapZackHouseTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x1D */ {
        gMapClinicAndChurchTilesLz,
        { gMapClinicAndChurchPaletteLz, gMapClinicAndChurchPaletteLz },
        { gMapMineralClinic1FTilemapLayer0Lz, gMapMineralClinic1FTilemapLayer1Lz, gMapMineralClinic1FTilemapLayer2Lz },
        gMapMineralClinic1FTerrainAttributes,
        gMapMineralClinic1FTerrainGrid,
        0x002E, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x1E */ {
        gMapClinicAndChurchTilesLz,
        { gMapClinicAndChurchPaletteLz, gMapClinicAndChurchPaletteLz },
        { gMapMineralClinic2FTilemapLayer0Lz, gMapMineralClinic2FTilemapLayer1Lz, gMapMineralClinic2FTilemapLayer2Lz },
        gMapMineralClinic2FTerrainAttributes,
        gMapMineralClinic2FTerrainGrid,
        0x002E, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x1F */ {
        gMapClinicAndChurchTilesLz,
        { gMapClinicAndChurchPaletteLz, gMapClinicAndChurchPaletteLz },
        { gMapChurchTilemapLayer0Lz, gMapChurchTilemapLayer1Lz, gMapChurchTilemapLayer2Lz },
        gMapChurchTerrainAttributes,
        gMapChurchTerrainGrid,
        0x002E, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x20 */ {
        gMapLibraryAndBasilHouseTilesLz,
        { gMapLibraryAndBasilHousePaletteLz, gMapLibraryAndBasilHousePaletteLz },
        { gMapLibrary1FTilemapLayer0Lz, gMapLibrary1FTilemapLayer1Lz, gMapLibrary1FTilemapLayer2Lz },
        gMapLibrary1FTerrainAttributes,
        gMapLibrary1FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x21 */ {
        gMapLibraryAndBasilHouseTilesLz,
        { gMapLibraryAndBasilHousePaletteLz, gMapLibraryAndBasilHousePaletteLz },
        { gMapLibrary2FTilemapLayer0Lz, gMapLibrary2FTilemapLayer1Lz, gMapLibrary2FTilemapLayer2Lz },
        gMapLibrary2FTerrainAttributes,
        gMapLibrary2FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x22 */ {
        gMapLibraryAndBasilHouseTilesLz,
        { gMapLibraryAndBasilHousePaletteLz, gMapLibraryAndBasilHousePaletteLz },
        { gMapBasilHouse1FTilemapLayer0Lz, gMapBasilHouse1FTilemapLayer1Lz, gMapBasilHouse1FTilemapLayer2Lz },
        gMapBasilHouse1FTerrainAttributes,
        gMapBasilHouse1FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x23 */ {
        gMapLibraryAndBasilHouseTilesLz,
        { gMapLibraryAndBasilHousePaletteLz, gMapLibraryAndBasilHousePaletteLz },
        { gMapBasilHouse2FTilemapLayer0Lz, gMapBasilHouse2FTilemapLayer1Lz, gMapBasilHouse2FTilemapLayer2Lz },
        gMapBasilHouse2FTerrainAttributes,
        gMapBasilHouse2FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x24 */ {
        gMapFarmAnimalBuildingsAndMineEntranceTilesLz,
        { gMapFarmAnimalBuildingsAndMineEntrancePaletteLz, gMapFarmAnimalBuildingsAndMineEntrancePaletteLz },
        { gMapChickenCoopTilemapLayer0Lz, gMapChickenCoopTilemapLayer1Lz, gMapChickenCoopTilemapLayer2Lz },
        gMapChickenCoopTerrainAttributes,
        gMapChickenCoopTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x25 */ {
        gMapFarmAnimalBuildingsAndMineEntranceTilesLz,
        { gMapFarmAnimalBuildingsAndMineEntrancePaletteLz, gMapFarmAnimalBuildingsAndMineEntrancePaletteLz },
        { gMapChickenCoopUpgrade1TilemapLayer0Lz, gMapChickenCoopUpgrade1TilemapLayer1Lz, gMapChickenCoopUpgrade1TilemapLayer2Lz },
        gMapChickenCoopUpgrade1TerrainAttributes,
        gMapChickenCoopUpgrade1TerrainGrid,
        0x002A, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x26 */ {
        gMapFarmAnimalBuildingsAndMineEntranceTilesLz,
        { gMapFarmAnimalBuildingsAndMineEntrancePaletteLz, gMapFarmAnimalBuildingsAndMineEntrancePaletteLz },
        { gMapBarnTilemapLayer0Lz, gMapBarnTilemapLayer1Lz, gMapBarnTilemapLayer2Lz },
        gMapBarnTerrainAttributes,
        gMapBarnTerrainGrid,
        0x002E, 0x0024, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x27 */ {
        gMapFarmAnimalBuildingsAndMineEntranceTilesLz,
        { gMapFarmAnimalBuildingsAndMineEntrancePaletteLz, gMapFarmAnimalBuildingsAndMineEntrancePaletteLz },
        { gMapBarnUpgrade1TilemapLayer0Lz, gMapBarnUpgrade1TilemapLayer1Lz, gMapBarnUpgrade1TilemapLayer2Lz },
        gMapBarnUpgrade1TerrainAttributes,
        gMapBarnUpgrade1TerrainGrid,
        0x004C, 0x0024, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x28 */ {
        gMapFarmAnimalBuildingsAndMineEntranceTilesLz,
        { gMapFarmAnimalBuildingsAndMineEntrancePaletteLz, gMapFarmAnimalBuildingsAndMineEntrancePaletteLz },
        { gMapHorseStableTilemapLayer0Lz, gMapHorseStableTilemapLayer1Lz, gMapHorseStableTilemapLayer2Lz },
        gMapHorseStableTerrainAttributes,
        gMapHorseStableTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x29 */ {
        gMapFarmhouseTilesLz,
        { gMapFarmhousePaletteLz, gMapFarmhousePaletteLz },
        { gMapFarmhouseTilemapLayer0Lz, gMapFarmhouseTilemapLayer1Lz, gMapFarmhouseTilemapLayer2Lz },
        gMapFarmhouseTerrainAttributes,
        gMapFarmhouseTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x2A */ {
        gMapFarmhouseTilesLz,
        { gMapFarmhousePaletteLz, gMapFarmhousePaletteLz },
        { gMapFarmhouseUpgrade1TilemapLayer0Lz, gMapFarmhouseUpgrade1TilemapLayer1Lz, gMapFarmhouseUpgrade1TilemapLayer2Lz },
        gMapFarmhouseUpgrade1TerrainAttributes,
        gMapFarmhouseUpgrade1TerrainGrid,
        0x002D, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x2B */ {
        gMapFarmhouseTilesLz,
        { gMapFarmhousePaletteLz, gMapFarmhousePaletteLz },
        { gMapFarmhouseUpgrade2TilemapLayer0Lz, gMapFarmhouseUpgrade2TilemapLayer1Lz, gMapFarmhouseUpgrade2TilemapLayer2Lz },
        gMapFarmhouseUpgrade2TerrainAttributes,
        gMapFarmhouseUpgrade2TerrainGrid,
        0x003B, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x2C */ {
        gMapPoultryFarmHouseTilesLz,
        { gMapPoultryFarmHousePaletteLz, gMapPoultryFarmHousePaletteLz },
        { gMapPoultryFarmHouse1FTilemapLayer0Lz, gMapPoultryFarmHouse1FTilemapLayer1Lz, gMapPoultryFarmHouse1FTilemapLayer2Lz },
        gMapPoultryFarmHouse1FTerrainAttributes,
        gMapPoultryFarmHouse1FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x2D */ {
        gMapPoultryFarmHouseTilesLz,
        { gMapPoultryFarmHousePaletteLz, gMapPoultryFarmHousePaletteLz },
        { gMapPoultryFarmHouse2FTilemapLayer0Lz, gMapPoultryFarmHouse2FTilemapLayer1Lz, gMapPoultryFarmHouse2FTilemapLayer2Lz },
        gMapPoultryFarmHouse2FTerrainAttributes,
        gMapPoultryFarmHouse2FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x2E */ {
        gMapYodelRanchHouseTilesLz,
        { gMapYodelRanchHousePaletteLz, gMapYodelRanchHousePaletteLz },
        { gMapYodelRanchHouse1FTilemapLayer0Lz, gMapYodelRanchHouse1FTilemapLayer1Lz, gMapYodelRanchHouse1FTilemapLayer2Lz },
        gMapYodelRanchHouse1FTerrainAttributes,
        gMapYodelRanchHouse1FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x2F */ {
        gMapYodelRanchHouseTilesLz,
        { gMapYodelRanchHousePaletteLz, gMapYodelRanchHousePaletteLz },
        { gMapYodelRanchHouse2FTilemapLayer0Lz, gMapYodelRanchHouse2FTilemapLayer1Lz, gMapYodelRanchHouse2FTilemapLayer2Lz },
        gMapYodelRanchHouse2FTerrainAttributes,
        gMapYodelRanchHouse2FTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x30 */ {
        gMapBlacksmithAndGotzHouseTilesLz,
        { gMapBlacksmithAndGotzHousePaletteLz, gMapBlacksmithAndGotzHousePaletteLz },
        { gMapBlacksmithTilemapLayer0Lz, gMapBlacksmithTilemapLayer1Lz, gMapBlacksmithTilemapLayer2Lz },
        gMapBlacksmithTerrainAttributes,
        gMapBlacksmithTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x31 */ {
        gMapBlacksmithAndGotzHouseTilesLz,
        { gMapBlacksmithAndGotzHousePaletteLz, gMapBlacksmithAndGotzHousePaletteLz },
        { gMapGotzHouseTilemapLayer0Lz, gMapGotzHouseTilemapLayer1Lz, gMapGotzHouseTilemapLayer2Lz },
        gMapGotzHouseTerrainAttributes,
        gMapGotzHouseTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x32 */ {
        gMapMayorAndEllenHousesTilesLz,
        { gMapMayorAndEllenHousesPaletteLz, gMapMayorAndEllenHousesPaletteLz },
        { gMapMayorHouseTilemapLayer0Lz, gMapMayorHouseTilemapLayer1Lz, gMapMayorHouseTilemapLayer2Lz },
        gMapMayorHouseTerrainAttributes,
        gMapMayorHouseTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x33 */ {
        gMapMayorAndEllenHousesTilesLz,
        { gMapMayorAndEllenHousesPaletteLz, gMapMayorAndEllenHousesPaletteLz },
        { gMapEllenHouseTilemapLayer0Lz, gMapEllenHouseTilemapLayer1Lz, gMapEllenHouseTilemapLayer2Lz },
        gMapEllenHouseTerrainAttributes,
        gMapEllenHouseTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x34 */ {
        gMapHarvestSpritesHutTilesLz,
        { gMapHarvestSpritesHutPaletteLz, gMapHarvestSpritesHutPaletteLz },
        { gMapHarvestSpritesHutTilemapLayer0Lz, gMapHarvestSpritesHutTilemapLayer1Lz, gMapHarvestSpritesHutTilemapLayer2Lz },
        gMapHarvestSpritesHutTerrainAttributes,
        gMapHarvestSpritesHutTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x35 */ {
        gMapCottagesTilesLz,
        { gMapCottagesPaletteLz, gMapCottagesPaletteLz },
        { gMapMountainCottageTilemapLayer0Lz, gMapMountainCottageTilemapLayer1Lz, gMapMountainCottageTilemapLayer2Lz },
        gMapMountainCottageTerrainAttributes,
        gMapMountainCottageTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x36 */ {
        gMapCottagesTilesLz,
        { gMapCottagesPaletteLz, gMapCottagesPaletteLz },
        { gMapBeachHouseTilemapLayer0Lz, gMapBeachHouseTilemapLayer1Lz, gMapBeachHouseTilemapLayer2Lz },
        gMapBeachHouseTerrainAttributes,
        gMapBeachHouseTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x37 */ {
        gMapCottagesTilesLz,
        { gMapCottagesPaletteLz, gMapCottagesPaletteLz },
        { gMapTownCottageTilemapLayer0Lz, gMapTownCottageTilemapLayer1Lz, gMapTownCottageTilemapLayer2Lz },
        gMapTownCottageTerrainAttributes,
        gMapTownCottageTerrainGrid,
        0x001E, 0x001C, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x38 */ {
        gMapMineFloorsTilesLz,
        { gMapMineFloorsPaletteLz, gMapMineFloorsPaletteLz },
        { gMapMineStartingFloorTilemapLayer0Lz, gMapMineStartingFloorTilemapLayer1Lz, gMapMineStartingFloorTilemapLayer2Lz },
        gMapMineStartingFloorTerrainAttributes,
        gMapMineStartingFloorTerrainGrid,
        0x001E, 0x001A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x39 */ {
        gMapMineFloorsTilesLz,
        { gMapMineFloorsPaletteLz, gMapMineFloorsPaletteLz },
        { gMapMineFloorMultipleOfFiveTilemapLayer0Lz, gMapMineFloorMultipleOfFiveTilemapLayer1Lz, gMapMineFloorMultipleOfFiveTilemapLayer2Lz },
        gMapMineFloorMultipleOfFiveTerrainAttributes,
        gMapMineFloorMultipleOfFiveTerrainGrid,
        0x003C, 0x0046, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x3A */ {
        gMapMineFloorsTilesLz,
        { gMapMineFloorsPaletteLz, gMapMineFloorsPaletteLz },
        { gMapMineFloorMultipleOfThreeTilemapLayer0Lz, gMapMineFloorMultipleOfThreeTilemapLayer1Lz, gMapMineFloorMultipleOfThreeTilemapLayer2Lz },
        gMapMineFloorMultipleOfThreeTerrainAttributes,
        gMapMineFloorMultipleOfThreeTerrainGrid,
        0x001E, 0x002A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x3B */ {
        gMapMineFloorsTilesLz,
        { gMapMineFloorsPaletteLz, gMapMineFloorsPaletteLz },
        { gMapMineStandardFloorTilemapLayer0Lz, gMapMineStandardFloorTilemapLayer1Lz, gMapMineStandardFloorTilemapLayer2Lz },
        gMapMineStandardFloorTerrainAttributes,
        gMapMineStandardFloorTerrainGrid,
        0x001E, 0x001A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x3C */ {
        gMapMineFloorsTilesLz,
        { gMapMineFloorsPaletteLz, gMapMineFloorsPaletteLz },
        { gMapLakeMineEntranceTilemapLayer0Lz, gMapLakeMineEntranceTilemapLayer1Lz, gMapLakeMineEntranceTilemapLayer2Lz },
        gMapLakeMineEntranceTerrainAttributes,
        gMapLakeMineEntranceTerrainGrid,
        0x001E, 0x0014, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x3D */ {
        gMapMineFloorsTilesLz,
        { gMapMineFloorsPaletteLz, gMapMineFloorsPaletteLz },
        { gMapLakeMineUndergroundLakeTilemapLayer0Lz, gMapLakeMineUndergroundLakeTilemapLayer1Lz, gMapLakeMineUndergroundLakeTilemapLayer2Lz },
        gMapLakeMineUndergroundLakeTerrainAttributes,
        gMapLakeMineUndergroundLakeTerrainGrid,
        0x001E, 0x001A, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x3E */ {
        gMapFarmAndTutorialTilesLz,
        { gMapFarmDayAndTutorialPaletteLz, gMapFarmDayAndTutorialPaletteLz },
        { gMapTutorialAnimalFieldTilemapLayer0Lz, gMapTutorialAnimalFieldTilemapLayer1Lz, nullptr },
        gMapTutorialAnimalFieldTerrainAttributes,
        gMapTutorialAnimalFieldTerrainGrid,
        0x001E, 0x0014, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x3F */ {
        gMapFarmAndTutorialTilesLz,
        { gMapFarmDayAndTutorialPaletteLz, gMapFarmDayAndTutorialPaletteLz },
        { gMapTutorialChickenCoopTilemapLayer0Lz, gMapTutorialChickenCoopTilemapLayer1Lz, nullptr },
        nullptr,
        nullptr,
        0x001E, 0x0014, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x40 */ {
        gMapFarmAnimalBuildingsAndMineEntranceTilesLz,
        { gMapFarmAnimalBuildingsAndMineEntrancePaletteLz, gMapFarmAnimalBuildingsAndMineEntrancePaletteLz },
        { gMapTutorialBarnTilemapLayer0Lz, gMapTutorialBarnTilemapLayer1Lz, nullptr },
        nullptr,
        nullptr,
        0x001E, 0x0014, 0x01, { 0x00, 0x00, 0x00 },
    },
    /* 0x41 */ {
        gMapFarmAnimalBuildingsAndMineEntranceTilesLz,
        { gMapFarmAnimalBuildingsAndMineEntrancePaletteLz, gMapFarmAnimalBuildingsAndMineEntrancePaletteLz },
        { gMapSpringMineEntranceTilemapLayer0Lz, gMapSpringMineEntranceTilemapLayer1Lz, nullptr },
        nullptr,
        nullptr,
        0x001E, 0x0014, 0x01, { 0x00, 0x00, 0x00 },
    },
};

}

extern "C" MapData const * GetMapData(u32 map_id)
{
    return gMapData + map_id;
}
