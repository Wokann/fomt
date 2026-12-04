    .section .rodata

    @ The JP archive is byte-identical to the three overseas archives.
    @ Use the shared archive tables, tiles and palettes.
    .global gUiNavigationArrowArchive
gUiNavigationArrowArchive:
    .include "graphics/common/navigation_arrow/archive.inc"
    .global gFarmMapBg3TilemapLz
gFarmMapBg3TilemapLz:
    .incbin "graphics/common/farm_status_secondary_tilemaps/secondary_00.map.lz"
    .global gFarmMapBg2TilemapLz
gFarmMapBg2TilemapLz:
    .incbin "graphics/common/farm_status_secondary_tilemaps/secondary_01.map.lz"
    .global gFarmMapBg1TilemapLz
gFarmMapBg1TilemapLz:
    .incbin "graphics/common/farm_status_secondary_tilemaps/secondary_02.map.lz"

    @ Farm-status screen: the native stream expands to an 8bpp tile grid and
    @ is paired with its 256-colour background palette.  Keep these labels
    @ stable for the common screen code while sourcing their payloads from the
    @ verified editable graphics path.
    .global gFarmMapBackgroundTilesLz
gFarmMapBackgroundTilesLz:
    .incbin "graphics/common/farm_status/base_tiles.4bpp.lz"
    .global gFarmMapBackgroundPalette
gFarmMapBackgroundPalette:
    .incbin "graphics/common/farm_status/base_palettes.gbapal"
    .global gFarmMapDoghouseStyleTiles
gFarmMapDoghouseStyleTiles:
    .hword (.Lfarm_map_doghouse_style_frame_1 - .Lfarm_map_doghouse_style_frame_0) / 32
    .hword (.Lfarm_map_doghouse_style_frames_end - .Lfarm_map_doghouse_style_frame_0) / (.Lfarm_map_doghouse_style_frame_1 - .Lfarm_map_doghouse_style_frame_0)
.Lfarm_map_doghouse_style_frame_0:
    .incbin "graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp"
.Lfarm_map_doghouse_style_frame_1:
    .incbin "graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_01.4bpp"
    .incbin "graphics/common/farm_status_exterior_styles_doghouse/doghouse_style_02.4bpp"
.Lfarm_map_doghouse_style_frames_end:

    @ Farm Status preview tilemap labels.  Every table entry selects one raw
    @ BG map; the non-map spans between them stay native ROM data.
    .global gFarmMapCoopLevel1PrimaryTilemap
gFarmMapCoopLevel1PrimaryTilemap:
    .incbin "graphics/common/farm_status_tilemaps/coop_level_1_primary.map"
    .global gFarmMapCoopLevel0PrimaryTilemap
gFarmMapCoopLevel0PrimaryTilemap:
    .incbin "graphics/common/farm_status_tilemaps/coop_level_0_primary.map"
    .global gFarmMapMailboxStyleTiles
gFarmMapMailboxStyleTiles:
    .hword (.L08529BA8_frame_1 - .L08529BA8_frame_0) / 32
    .hword (.L08529BA8_frames_end - .L08529BA8_frame_0) / (.L08529BA8_frame_1 - .L08529BA8_frame_0)
.L08529BA8_frame_0:
    .incbin "graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp"
.L08529BA8_frame_1:
    .incbin "graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_01.4bpp"
    .incbin "graphics/common/farm_status_exterior_styles_mailbox/mailbox_style_02.4bpp"
.L08529BA8_frames_end:
    .global gFarmMapHouseLevel2PrimaryTilemap
gFarmMapHouseLevel2PrimaryTilemap:
    .incbin "graphics/common/farm_status_tilemaps/farm_house_level_2_primary.map"
    .global gFarmMapHouseLevel1PrimaryTilemap
gFarmMapHouseLevel1PrimaryTilemap:
    .incbin "graphics/common/farm_status_tilemaps/farm_house_level_1_primary.map"
    .global gFarmMapHouseLevel0PrimaryTilemap
gFarmMapHouseLevel0PrimaryTilemap:
    .incbin "graphics/common/farm_status_tilemaps/farm_house_level_0_primary.map"
    .global gFarmMapWindowStyleTiles
gFarmMapWindowStyleTiles:
    .hword (.L08529DA4_frame_1 - .L08529DA4_frame_0) / 32
    .hword (.L08529DA4_frames_end - .L08529DA4_frame_0) / (.L08529DA4_frame_1 - .L08529DA4_frame_0)
.L08529DA4_frame_0:
    .incbin "graphics/common/farm_status_exterior_styles_window/window_style_00.4bpp"
.L08529DA4_frame_1:
    .incbin "graphics/common/farm_status_exterior_styles_window/window_style_01.4bpp"
    .incbin "graphics/common/farm_status_exterior_styles_window/window_style_02.4bpp"
.L08529DA4_frames_end:
    .global gFarmMapBarnLevel1PrimaryTilemap
gFarmMapBarnLevel1PrimaryTilemap:
    .incbin "graphics/common/farm_status_tilemaps/barn_level_1_primary.map"
    .align 2, 0
    .global gFarmMapBarnLevel0PrimaryTilemap
gFarmMapBarnLevel0PrimaryTilemap:
    .incbin "graphics/common/farm_status_tilemaps/barn_level_0_primary.map"
    .global gFarmMapWinterBg3TilemapLz
gFarmMapWinterBg3TilemapLz:
    .incbin "graphics/common/farm_status_secondary_tilemaps/secondary_03.map.lz"
    .global gFarmMapWinterBg2TilemapLz
gFarmMapWinterBg2TilemapLz:
    .incbin "graphics/common/farm_status_secondary_tilemaps/secondary_04.map.lz"
    .global gFarmMapWinterBg1TilemapLz
gFarmMapWinterBg1TilemapLz:
    .incbin "graphics/common/farm_status_secondary_tilemaps/secondary_05.map.lz"
    .global gFarmMapWinterBackgroundTilesLz
gFarmMapWinterBackgroundTilesLz:
    .incbin "graphics/common/farm_status_winter/farm_map_winter_tiles.4bpp.lz"
    .global gFarmMapWinterBackgroundPalette
gFarmMapWinterBackgroundPalette:
    .incbin "graphics/common/farm_status_winter/background.gbapal"
    .global gFarmMapWinterDoghouseStyleTiles
gFarmMapWinterDoghouseStyleTiles:
    .hword (.L0852CC40_frame_1 - .L0852CC40_frame_0) / 32
    .hword (.L0852CC40_frames_end - .L0852CC40_frame_0) / (.L0852CC40_frame_1 - .L0852CC40_frame_0)
.L0852CC40_frame_0:
    .incbin "graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp"
.L0852CC40_frame_1:
    .incbin "graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_01.4bpp"
    .incbin "graphics/common/farm_status_winter_exterior_styles_doghouse/doghouse_style_02.4bpp"
.L0852CC40_frames_end:
    .global gFarmMapCoopLevel1AlternateTilemap
gFarmMapCoopLevel1AlternateTilemap:
    .incbin "graphics/common/farm_status_tilemaps/coop_level_1_alternate.map"
    .global gFarmMapCoopLevel0AlternateTilemap
gFarmMapCoopLevel0AlternateTilemap:
    .incbin "graphics/common/farm_status_tilemaps/coop_level_0_alternate.map"
    .global gFarmMapWinterMailboxStyleTiles
gFarmMapWinterMailboxStyleTiles:
    .hword (.L0852CE54_frame_1 - .L0852CE54_frame_0) / 32
    .hword (.L0852CE54_frames_end - .L0852CE54_frame_0) / (.L0852CE54_frame_1 - .L0852CE54_frame_0)
.L0852CE54_frame_0:
    .incbin "graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp"
.L0852CE54_frame_1:
    .incbin "graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_01.4bpp"
    .incbin "graphics/common/farm_status_winter_exterior_styles_mailbox/mailbox_style_02.4bpp"
.L0852CE54_frames_end:
    .global gFarmMapHouseLevel2AlternateTilemap
gFarmMapHouseLevel2AlternateTilemap:
    .incbin "graphics/common/farm_status_tilemaps/farm_house_level_2_alternate.map"
    .global gFarmMapHouseLevel1AlternateTilemap
gFarmMapHouseLevel1AlternateTilemap:
    .incbin "graphics/common/farm_status_tilemaps/farm_house_level_1_alternate.map"
    .global gFarmMapHouseLevel0AlternateTilemap
gFarmMapHouseLevel0AlternateTilemap:
    .incbin "graphics/common/farm_status_tilemaps/farm_house_level_0_alternate.map"
    .global gFarmMapWinterWindowStyleTiles
gFarmMapWinterWindowStyleTiles:
    .hword (.L0852D050_frame_1 - .L0852D050_frame_0) / 32
    .hword (.L0852D050_frames_end - .L0852D050_frame_0) / (.L0852D050_frame_1 - .L0852D050_frame_0)
.L0852D050_frame_0:
    .incbin "graphics/common/farm_status_winter_exterior_styles_window/window_style_00.4bpp"
.L0852D050_frame_1:
    .incbin "graphics/common/farm_status_winter_exterior_styles_window/window_style_01.4bpp"
    .incbin "graphics/common/farm_status_winter_exterior_styles_window/window_style_02.4bpp"
.L0852D050_frames_end:
    .global gFarmMapBarnLevel1AlternateTilemap
gFarmMapBarnLevel1AlternateTilemap:
    .incbin "graphics/common/farm_status_tilemaps/barn_level_1_alternate.map"
    .align 2, 0
    .global gFarmMapBarnLevel0AlternateTilemap
gFarmMapBarnLevel0AlternateTilemap:
    .incbin "graphics/common/farm_status_tilemaps/barn_level_0_alternate.map"
    .global gPortraitIndexedResourceArchive
gPortraitIndexedResourceArchive:
    .include "graphics/common/dialogue_portraits/archive.inc"
    .global gActorIndexedResourceArchive
gActorIndexedResourceArchive:
    .include "graphics/common/actors/archive.inc"
    .global gWorldMapSpriteArchive
gWorldMapSpriteArchive:
    .include "graphics/common/town_map_sprites/archive.inc"

    .global gCommonIndexedResourceArchive
gCommonIndexedResourceArchive:
    .include "graphics/common/object_icons/archive.inc"

    .ifdef REGION_DE
	@ Direct DE gMapData resource labels recovered from the matched pointer table.
	.global gMapMothersHillMiddleTilesLz
gMapMothersHillMiddleTilesLz:
	.incbin "graphics/common/map/mothers_hill_middle/mothers_hill_middle_tiles.4bpp.lz"
	.global gMapMothersHillMiddleDayPaletteLz
gMapMothersHillMiddleDayPaletteLz:
	.incbin "graphics/common/map/mothers_hill_middle/mothers_hill_middle_day_palette.gbapal.lz"
	.global gMapMothersHillMiddleTilemapLayer0Lz
gMapMothersHillMiddleTilemapLayer0Lz:
	.incbin "graphics/common/map/mothers_hill_middle/mothers_hill_middle_layer_0.map.lz"
	.global gMapMothersHillMiddleTilemapLayer1Lz
gMapMothersHillMiddleTilemapLayer1Lz:
	.incbin "graphics/common/map/mothers_hill_middle/mothers_hill_middle_layer_1.map.lz"
	.global gMapMothersHillMiddleTilemapLayer2Lz
gMapMothersHillMiddleTilemapLayer2Lz:
	.incbin "graphics/common/map/mothers_hill_middle/mothers_hill_middle_layer_2.map.lz"
	.global gMapMothersHillMiddleNightPaletteLz
gMapMothersHillMiddleNightPaletteLz:
	.incbin "graphics/common/map/mothers_hill_middle/mothers_hill_middle_night_palette.gbapal.lz"
	.global gMapMothersHillMiddleWinterTilesLz
gMapMothersHillMiddleWinterTilesLz:
	.incbin "graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_tiles.4bpp.lz"
	.global gMapMothersHillMiddleWinterDayPaletteLz
gMapMothersHillMiddleWinterDayPaletteLz:
	.incbin "graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_day_palette.gbapal.lz"
	.global gMapMothersHillMiddleWinterTilemapLayer0Lz
gMapMothersHillMiddleWinterTilemapLayer0Lz:
	.incbin "graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_0.map.lz"
	.global gMapMothersHillMiddleWinterTilemapLayer1Lz
gMapMothersHillMiddleWinterTilemapLayer1Lz:
	.incbin "graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_1.map.lz"
	.global gMapMothersHillMiddleWinterTilemapLayer2Lz
gMapMothersHillMiddleWinterTilemapLayer2Lz:
	.incbin "graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_2.map.lz"
	.global gMapMothersHillMiddleWinterNightPaletteLz
gMapMothersHillMiddleWinterNightPaletteLz:
	.incbin "graphics/common/map/mothers_hill_middle_winter/mothers_hill_middle_winter_night_palette.gbapal.lz"
	.global gMapHorseStableTilemapLayer0Lz
gMapHorseStableTilemapLayer0Lz:
	.incbin "graphics/common/map/horse_stable/horse_stable_layer_0.map.lz"
	.global gMapHorseStableTilemapLayer1Lz
gMapHorseStableTilemapLayer1Lz:
	.incbin "graphics/common/map/horse_stable/horse_stable_layer_1.map.lz"
	.global gMapHorseStableTilemapLayer2Lz
gMapHorseStableTilemapLayer2Lz:
	.incbin "graphics/common/map/horse_stable/horse_stable_layer_2.map.lz"
	.global gMapMineralBeachTilesLz
gMapMineralBeachTilesLz:
	.incbin "graphics/common/map/mineral_beach/mineral_beach_tiles.4bpp.lz"
	.global gMapMineralBeachDayPaletteLz
gMapMineralBeachDayPaletteLz:
	.incbin "graphics/common/map/mineral_beach/mineral_beach_day_palette.gbapal.lz"
	.global gMapMineralBeachTilemapLayer0Lz
gMapMineralBeachTilemapLayer0Lz:
	.incbin "graphics/common/map/mineral_beach/mineral_beach_layer_0.map.lz"
	.global gMapMineralBeachTilemapLayer1Lz
gMapMineralBeachTilemapLayer1Lz:
	.incbin "graphics/common/map/mineral_beach/mineral_beach_layer_1.map.lz"
	.global gMapMineralBeachTilemapLayer2Lz
gMapMineralBeachTilemapLayer2Lz:
	.incbin "graphics/common/map/mineral_beach/mineral_beach_layer_2.map.lz"
	.global gMapMineralBeachNightPaletteLz
gMapMineralBeachNightPaletteLz:
	.incbin "graphics/common/map/mineral_beach/mineral_beach_night_palette.gbapal.lz"
	.global gMapMineralBeachWinterTilesLz
gMapMineralBeachWinterTilesLz:
	.incbin "graphics/common/map/mineral_beach_winter/mineral_beach_winter_tiles.4bpp.lz"
	.global gMapMineralBeachWinterDayPaletteLz
gMapMineralBeachWinterDayPaletteLz:
	.incbin "graphics/common/map/mineral_beach_winter/mineral_beach_winter_day_palette.gbapal.lz"
	.global gMapMineralBeachWinterTilemapLayer0Lz
gMapMineralBeachWinterTilemapLayer0Lz:
	.incbin "graphics/common/map/mineral_beach_winter/mineral_beach_winter_layer_0.map.lz"
	.global gMapMineralBeachWinterTilemapLayer1Lz
gMapMineralBeachWinterTilemapLayer1Lz:
	.incbin "graphics/common/map/mineral_beach_winter/mineral_beach_winter_layer_1.map.lz"
	.global gMapMineralBeachWinterTilemapLayer2Lz
gMapMineralBeachWinterTilemapLayer2Lz:
	.incbin "graphics/common/map/mineral_beach_winter/mineral_beach_winter_layer_2.map.lz"
	.global gMapMineralBeachWinterNightPaletteLz
gMapMineralBeachWinterNightPaletteLz:
	.incbin "graphics/common/map/mineral_beach_winter/mineral_beach_winter_night_palette.gbapal.lz"
	.global gMapFarmAnimalBuildingsAndMineEntranceTilesLz
gMapFarmAnimalBuildingsAndMineEntranceTilesLz:
	.incbin "graphics/common/map/chicken_coop/farm_animal_buildings_and_mine_entrance_tiles.4bpp.lz"
	.global gMapFarmAnimalBuildingsAndMineEntrancePaletteLz
gMapFarmAnimalBuildingsAndMineEntrancePaletteLz:
	.incbin "graphics/common/map/chicken_coop/farm_animal_buildings_and_mine_entrance_palette.gbapal.lz"
	.global gMapPoultryFarmHouse1FTilemapLayer0Lz
gMapPoultryFarmHouse1FTilemapLayer0Lz:
	.incbin "graphics/common/map/poultry_farm_house_1f/poultry_farm_house_1f_layer_0.map.lz"
	.global gMapPoultryFarmHouse1FTilemapLayer1Lz
gMapPoultryFarmHouse1FTilemapLayer1Lz:
	.incbin "graphics/common/map/poultry_farm_house_1f/poultry_farm_house_1f_layer_1.map.lz"
	.global gMapPoultryFarmHouse1FTilemapLayer2Lz
gMapPoultryFarmHouse1FTilemapLayer2Lz:
	.incbin "graphics/common/map/poultry_farm_house_1f/poultry_farm_house_1f_layer_2.map.lz"
	.global gMapPoultryFarmHouse2FTilemapLayer0Lz
gMapPoultryFarmHouse2FTilemapLayer0Lz:
	.incbin "graphics/common/map/poultry_farm_house_2f/poultry_farm_house_2f_layer_0.map.lz"
	.global gMapPoultryFarmHouse2FTilemapLayer1Lz
gMapPoultryFarmHouse2FTilemapLayer1Lz:
	.incbin "graphics/common/map/poultry_farm_house_2f/poultry_farm_house_2f_layer_1.map.lz"
	.global gMapPoultryFarmHouse2FTilemapLayer2Lz
gMapPoultryFarmHouse2FTilemapLayer2Lz:
	.incbin "graphics/common/map/poultry_farm_house_2f/poultry_farm_house_2f_layer_2.map.lz"
	.global gMapPoultryFarmHouseTilesLz
gMapPoultryFarmHouseTilesLz:
	.incbin "graphics/common/map/poultry_farm_house_1f/poultry_farm_house_tiles.4bpp.lz"
	.global gMapPoultryFarmHousePaletteLz
gMapPoultryFarmHousePaletteLz:
	.incbin "graphics/common/map/poultry_farm_house_1f/poultry_farm_house_palette.gbapal.lz"
	.global gMapChurchTilemapLayer0Lz
gMapChurchTilemapLayer0Lz:
	.incbin "graphics/common/map/church/church_layer_0.map.lz"
	.global gMapChurchTilemapLayer1Lz
gMapChurchTilemapLayer1Lz:
	.incbin "graphics/common/map/church/church_layer_1.map.lz"
	.global gMapChurchTilemapLayer2Lz
gMapChurchTilemapLayer2Lz:
	.incbin "graphics/common/map/church/church_layer_2.map.lz"
	.global gMapCottagesTilesLz
gMapCottagesTilesLz:
	.incbin "graphics/common/map/mountain_cottage/cottages_tiles.4bpp.lz"
	.global gMapCottagesPaletteLz
gMapCottagesPaletteLz:
	.incbin "graphics/common/map/mountain_cottage/cottages_palette.gbapal.lz"
    .else
    .include "data/maps/graphics.inc"
    .endif

    .global gFarmFallFieldDetailTiles
gFarmFallFieldDetailTiles:
    .incbin "graphics/common/map/farm/fall_field_detail_tiles.4bpp"
    .global gFarmFallPalette
gFarmFallPalette:
    .incbin "graphics/common/map/farm/fall_palette.gbapal"
    .global gFieldPlotCabbageRenderVariants
gFieldPlotCabbageRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xC39E, 0xC39F, 0xC3A0, 0xC3A1, 0xC3FF, 0xC3FF
    .hword 0xC3A2, 0xC3A3, 0xC3A4, 0xC3A5, 0xC3FF, 0xC3FF, 0xC3A6, 0xC3A7
    .hword 0xC3A8, 0xC3A9, 0xF3FF, 0xF3FF, 0xF383, 0xF384, 0xF385, 0xF386
    .global gFieldPlotCarrotRenderVariants
gFieldPlotCarrotRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xD3B9, 0xD3BA, 0xD3BB, 0xD3BC, 0xD3BD, 0xD3BE
    .hword 0xD3BF, 0xD3C0, 0xD3C1, 0xD3C2
    .global gFieldPlotCornRenderVariants
gFieldPlotCornRenderVariants:
    .hword 0xF3FF, 0xF3FF, 0xC3A5, 0xC3A6, 0xC3A7, 0xC3A8, 0xC3A9, 0xC3AA
    .hword 0xC3AB, 0xC3AC, 0xC3AD, 0xF3FF, 0xC3AE, 0xC3AF, 0xC3B0, 0xC3B1
    .hword 0xC3B2, 0xC3B3, 0xC3B4, 0xC3B5, 0xC3B6, 0xC3B7, 0xC3B8, 0xC3B9
    .hword 0xF375, 0xF376, 0xF377, 0xF378, 0xF379, 0xF37A
    .global gFieldPlotCucumberRenderVariants
gFieldPlotCucumberRenderVariants:
    .hword 0xD3FF, 0xD3FF, 0xD385, 0xD386, 0xD387, 0xD388, 0xD3FF, 0xD3FF
    .hword 0xD389, 0xD38A, 0xD38B, 0xD38C, 0xD3FF, 0xD38D, 0xD38E, 0xD38F
    .hword 0xD390, 0xD391, 0xF3FF, 0xF3FF, 0xF37B, 0xF37C, 0xF37D, 0xF37E
    .global gFieldPlotEggplantRenderVariants
gFieldPlotEggplantRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xE38E, 0xE38F, 0xE390, 0xE391, 0xE392, 0xE393
    .hword 0xE394, 0xE395, 0xE396, 0xE397, 0xE398, 0xE399, 0xE39A, 0xE39B
    .hword 0xE39C, 0xE39D
    .global gFieldPlotGreenPepperRenderVariants
gFieldPlotGreenPepperRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xE3A9, 0xE3AA, 0xE3AB, 0xC3FF, 0xE3AC, 0xE3AD
    .hword 0xE3AE, 0xE3AF, 0xE3AB, 0xC3FF, 0xE3B0, 0xE3B1, 0xE3B2, 0xE3B3
    .hword 0xE3AB, 0xC3FF, 0xE3B4, 0xE3B5, 0xE3B6, 0xE3B7, 0xE3AB, 0xE3B8
    .global gFieldPlotBlueMagicGrassRenderVariants
gFieldPlotBlueMagicGrassRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xC3CD, 0xC3CE, 0xC3CF, 0xC3D0, 0xC3FF, 0xC3FF
    .hword 0xC3D1, 0xC3D2, 0xC3FF, 0xC3D3, 0xC3DF, 0xC3E0, 0xC3E1, 0xC3D7
    .hword 0xC3D8, 0xC3D9, 0xC3E2, 0xC3E3, 0xC3E4, 0xC3E5, 0xC3FF, 0xC3DE
    .global gFieldPlotRedMagicGrassRenderVariants
gFieldPlotRedMagicGrassRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xC3CD, 0xC3CE, 0xC3CF, 0xC3D0, 0xC3FF, 0xC3FF
    .hword 0xC3D1, 0xC3D2, 0xC3FF, 0xC3D3, 0xC3D4, 0xC3D5, 0xC3D6, 0xC3D7
    .hword 0xC3D8, 0xC3D9, 0xC3DA, 0xC3DB, 0xC3DC, 0xC3DD, 0xC3FF, 0xC3DE
    .global gFieldPlotMoonDropRenderVariants
gFieldPlotMoonDropRenderVariants:
    .hword 0xE3FF, 0xE3FF, 0xE3AA, 0xE3AB, 0xE3AC, 0xE3AD, 0xE3AE, 0xE3AF
    .hword 0xE3B0, 0xE3B1, 0xE3FF, 0xE3B2, 0xE3B3, 0xE3B4, 0xE3B5, 0xE3B6
    .hword 0xE3FF, 0xE3B7, 0xF3FF, 0xF3FF, 0xF387, 0xF388, 0xF389, 0xF38A
    .global gFieldPlotOnionRenderVariants
gFieldPlotOnionRenderVariants:
    .hword 0xE3E0, 0xE3E1, 0xE3E2, 0xE3E3, 0xE3E4, 0xE3E5, 0xE3E6, 0xE3E7
    .hword 0xE3E8, 0xE3E9, 0xE3EA, 0xE3EB, 0xF3FF, 0xF3FF, 0xF386, 0xF387
    .hword 0xF388, 0xF389
    .global gFieldPlotPineappleRenderVariants
gFieldPlotPineappleRenderVariants:
    .hword 0xF3FF, 0xF3FF, 0xC3CB, 0xC3CC, 0xC3CD, 0xC3CE, 0xF3FF, 0xC3CF
    .hword 0xC3D0, 0xC3D1, 0xC3D2, 0xC3D3, 0xC3D4, 0xC3D5, 0xC3D6, 0xC3D7
    .hword 0xC3D8, 0xC3D9, 0xC3DA, 0xC3DB, 0xC3DC, 0xC3DD, 0xC3DE, 0xC3DF
    .hword 0xF380, 0xF381, 0xF382, 0xF383, 0xF384, 0xF385
    .global gFieldPlotPinkCatRenderVariants
gFieldPlotPinkCatRenderVariants:
    .hword 0xF3FF, 0xF3FF, 0xD3EC, 0xD3ED, 0xD3EE, 0xD3EF, 0xF3FF, 0xF3FF
    .hword 0xD3F0, 0xD3F1, 0xD3F2, 0xD3F3, 0xD3F4, 0xD3F5, 0xD3F6, 0xD3F7
    .hword 0xD3F8, 0xD3F9, 0xF3FF, 0xF3FF, 0xF38A, 0xF38B, 0xF38C, 0xF38D
    .global gFieldPlotPotatoRenderVariants
gFieldPlotPotatoRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xC37B, 0xC37C, 0xC37D, 0xC37E, 0xC37F, 0xC380
    .hword 0xC381, 0xC382, 0xC383, 0xC384, 0xF3FF, 0xF3FF, 0xF377, 0xF378
    .hword 0xF379, 0xF37A
    .global gFieldPlotPumpkinRenderVariants
gFieldPlotPumpkinRenderVariants:
    .hword 0xF3FF, 0xD3BA, 0xD3BB, 0xD3BC, 0xD3BD, 0xD3BE, 0xD3BF, 0xD3C0
    .hword 0xD3C1, 0xD3C2, 0xD3C3, 0xD3C4, 0xD3C5, 0xD3C6, 0xD3C7, 0xD3C8
    .hword 0xD3C9, 0xD3CA, 0xF3FF, 0xF37B, 0xF37C, 0xF37D, 0xF37E, 0xF37F
    .global gFieldPlotSpinachRenderVariants
gFieldPlotSpinachRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xE3C3, 0xE3C4, 0xE3C5, 0xE3C6, 0xE3C7, 0xE3C8
    .hword 0xE3C9, 0xE3CA, 0xE3CB, 0xE3CC
    .global gFarmSpringFieldDetailTiles
gFarmSpringFieldDetailTiles:
    .incbin "graphics/common/map/farm/spring_field_detail_tiles.4bpp"
    .global gFarmSpringPalette
gFarmSpringPalette:
    .incbin "graphics/common/map/farm/spring_palette.gbapal"
    .global gFieldPlotStrawberryRenderVariants
gFieldPlotStrawberryRenderVariants:
    .hword 0xE3FF, 0xE3FF, 0xE392, 0xE393, 0xE394, 0xE395, 0xE3FF, 0xE3FF
    .hword 0xE396, 0xE397, 0xE398, 0xE399, 0xE3FF, 0xE3FF, 0xE39A, 0xE39B
    .hword 0xE39C, 0xE39D, 0xF3FF, 0xF3FF, 0xF37F, 0xF380, 0xF381, 0xF382
    .global gFarmSummerFieldDetailTiles
gFarmSummerFieldDetailTiles:
    .incbin "graphics/common/map/farm/summer_field_detail_tiles.4bpp"
    .global gFarmSummerPalette
gFarmSummerPalette:
    .incbin "graphics/common/map/farm/summer_palette.gbapal"
    .global gFieldPlotSweetPotatoRenderVariants
gFieldPlotSweetPotatoRenderVariants:
    .hword 0xD39E, 0xC3FF, 0xD39F, 0xD3A0, 0xD3A1, 0xD3A2, 0xD3A3, 0xD3A4
    .hword 0xD3A5, 0xD3A6, 0xD3A7, 0xD3A8
    .global gFieldPlotTomatoRenderVariants
gFieldPlotTomatoRenderVariants:
    .hword 0xF3FF, 0xF3FF, 0xE38F, 0xE390, 0xE391, 0xE392, 0xE393, 0xE394
    .hword 0xE395, 0xE396, 0xE397, 0xE398, 0xE399, 0xE39A, 0xE39B, 0xE39C
    .hword 0xE39D, 0xE39E, 0xE39F, 0xE3A0, 0xE3A1, 0xE3A2, 0xE3A3, 0xE3A4
    .hword 0xF3FF, 0xF3FF, 0xF371, 0xF372, 0xF373, 0xF374
    .global gFieldPlotToyFlowerRenderVariants
gFieldPlotToyFlowerRenderVariants:
    .hword 0xD3FF, 0xD3FF, 0xD3B8, 0xD3B9, 0xD3FF, 0xD3BA, 0xD3FF, 0xD3FF
    .hword 0xD3BB, 0xD3BC, 0xD3FF, 0xD3BD, 0xD3BE, 0xD3FF, 0xD3BF, 0xD3C0
    .hword 0xD3FF, 0xD3C1, 0xD3C2, 0xD3FF, 0xD3C3, 0xD3C4, 0xD3FF, 0xD3C5
    .hword 0xF3FF, 0xF3FF, 0xF38B, 0xF38C, 0xF38D, 0xF38E
    .global gFieldPlotTurnipRenderVariants
gFieldPlotTurnipRenderVariants:
    .hword 0xC3FF, 0xC3FF, 0xC371, 0xC372, 0xC373, 0xC374, 0xC375, 0xC376
    .hword 0xC377, 0xC378, 0xC379, 0xC37A, 0xF371, 0xF372, 0xF373, 0xF374
    .hword 0xF375, 0xF376
    .global gMapZackHouseTilemapLayer0Lz
gMapZackHouseTilemapLayer0Lz:
    .incbin "graphics/common/map/zack_house/zack_house_layer_0.map.lz"
    .global gMapZackHouseTilemapLayer1Lz
gMapZackHouseTilemapLayer1Lz:
    .incbin "graphics/common/map/zack_house/zack_house_layer_1.map.lz"
    .global gMapZackHouseTilemapLayer2Lz
gMapZackHouseTilemapLayer2Lz:
    .incbin "graphics/common/map/zack_house/zack_house_layer_2.map.lz"
    .global gMapFarmAndTutorialTilesLz
gMapFarmAndTutorialTilesLz:
    .incbin "graphics/common/map/farm/farm_and_tutorial_tiles.4bpp.lz"
    .global gMapFarmDayAndTutorialPaletteLz
gMapFarmDayAndTutorialPaletteLz:
    .incbin "graphics/common/map/farm/farm_day_and_tutorial_palette.gbapal.lz"
    .global gMapFarmTilemapLayer0Lz
gMapFarmTilemapLayer0Lz:
    .incbin "graphics/common/map/farm/farm_layer_0.map.lz"
    .global gMapFarmTilemapLayer1Lz
gMapFarmTilemapLayer1Lz:
    .incbin "graphics/common/map/farm/farm_layer_1.map.lz"
    .global gMapFarmTilemapLayer2Lz
gMapFarmTilemapLayer2Lz:
    .incbin "graphics/common/map/farm/farm_layer_2.map.lz"
    .global gMapFarmNightPaletteLz
gMapFarmNightPaletteLz:
    .incbin "graphics/common/map/farm/farm_night_palette.gbapal.lz"
    .global gMapFarmWinterTilesLz
gMapFarmWinterTilesLz:
    .incbin "graphics/common/map/farm_winter/farm_winter_tiles.4bpp.lz"
    .global gMapFarmWinterDayPaletteLz
gMapFarmWinterDayPaletteLz:
    .incbin "graphics/common/map/farm_winter/farm_winter_day_palette.gbapal.lz"
    .global gMapFarmWinterTilemapLayer0Lz
gMapFarmWinterTilemapLayer0Lz:
    .incbin "graphics/common/map/farm_winter/farm_winter_layer_0.map.lz"
    .global gMapFarmWinterTilemapLayer1Lz
gMapFarmWinterTilemapLayer1Lz:
    .incbin "graphics/common/map/farm_winter/farm_winter_layer_1.map.lz"
    .global gMapFarmWinterTilemapLayer2Lz
gMapFarmWinterTilemapLayer2Lz:
    .incbin "graphics/common/map/farm_winter/farm_winter_layer_2.map.lz"
    .global gMapFarmWinterNightPaletteLz
gMapFarmWinterNightPaletteLz:
    .incbin "graphics/common/map/farm_winter/farm_winter_night_palette.gbapal.lz"
    .global gMapBehindChurchAndForestTilesLz
gMapBehindChurchAndForestTilesLz:
    .incbin "graphics/common/map/behind_church/behind_church_and_forest_tiles.4bpp.lz"
    .global gMapBehindChurchAndForestDayPaletteLz
gMapBehindChurchAndForestDayPaletteLz:
    .incbin "graphics/common/map/behind_church/behind_church_and_forest_day_palette.gbapal.lz"
    .global gMapForestTilemapLayer0Lz
gMapForestTilemapLayer0Lz:
    .incbin "graphics/common/map/forest/forest_layer_0.map.lz"
    .global gMapForestTilemapLayer1Lz
gMapForestTilemapLayer1Lz:
    .incbin "graphics/common/map/forest/forest_layer_1.map.lz"
    .global gMapForestTilemapLayer2Lz
gMapForestTilemapLayer2Lz:
    .incbin "graphics/common/map/forest/forest_layer_2.map.lz"
    .global gMapBehindChurchAndForestNightPaletteLz
gMapBehindChurchAndForestNightPaletteLz:
    .incbin "graphics/common/map/behind_church/behind_church_and_forest_night_palette.gbapal.lz"
    .global gMapBehindChurchAndForestWinterTilesLz
gMapBehindChurchAndForestWinterTilesLz:
    .incbin "graphics/common/map/behind_church_winter/behind_church_and_forest_winter_tiles.4bpp.lz"
    .global gMapBehindChurchAndForestWinterDayPaletteLz
gMapBehindChurchAndForestWinterDayPaletteLz:
    .incbin "graphics/common/map/behind_church_winter/behind_church_and_forest_winter_day_palette.gbapal.lz"
    .global gMapForestWinterTilemapLayer0Lz
gMapForestWinterTilemapLayer0Lz:
    .incbin "graphics/common/map/forest_winter/forest_winter_layer_0.map.lz"
    .global gMapForestWinterTilemapLayer1Lz
gMapForestWinterTilemapLayer1Lz:
    .incbin "graphics/common/map/forest_winter/forest_winter_layer_1.map.lz"
    .global gMapForestWinterTilemapLayer2Lz
gMapForestWinterTilemapLayer2Lz:
    .incbin "graphics/common/map/forest_winter/forest_winter_layer_2.map.lz"
    .global gMapBehindChurchAndForestWinterNightPaletteLz
gMapBehindChurchAndForestWinterNightPaletteLz:
    .incbin "graphics/common/map/behind_church_winter/behind_church_and_forest_winter_night_palette.gbapal.lz"
    .global gMapEllenHouseTilemapLayer0Lz
gMapEllenHouseTilemapLayer0Lz:
    .incbin "graphics/common/map/ellen_house/ellen_house_layer_0.map.lz"
    .global gMapEllenHouseTilemapLayer1Lz
gMapEllenHouseTilemapLayer1Lz:
    .incbin "graphics/common/map/ellen_house/ellen_house_layer_1.map.lz"
    .global gMapEllenHouseTilemapLayer2Lz
gMapEllenHouseTilemapLayer2Lz:
    .incbin "graphics/common/map/ellen_house/ellen_house_layer_2.map.lz"
    .global gMapSupermarketBackRoomTilemapLayer0Lz
gMapSupermarketBackRoomTilemapLayer0Lz:
    .incbin "graphics/common/map/supermarket_back_room/supermarket_back_room_layer_0.map.lz"
    .global gMapSupermarketBackRoomTilemapLayer1Lz
gMapSupermarketBackRoomTilemapLayer1Lz:
    .incbin "graphics/common/map/supermarket_back_room/supermarket_back_room_layer_1.map.lz"
    .global gMapSupermarketBackRoomTilemapLayer2Lz
gMapSupermarketBackRoomTilemapLayer2Lz:
    .incbin "graphics/common/map/supermarket_back_room/supermarket_back_room_layer_2.map.lz"
    .global gMapSupermarketTilesLz
gMapSupermarketTilesLz:
    .incbin "graphics/common/map/supermarket/supermarket_tiles.4bpp.lz"
    .global gMapSupermarketPaletteLz
gMapSupermarketPaletteLz:
    .incbin "graphics/common/map/supermarket/supermarket_palette.gbapal.lz"
    .global gMapSupermarketTilemapLayer0Lz
gMapSupermarketTilemapLayer0Lz:
    .incbin "graphics/common/map/supermarket/supermarket_layer_0.map.lz"
    .global gMapSupermarketTilemapLayer1Lz
gMapSupermarketTilemapLayer1Lz:
    .incbin "graphics/common/map/supermarket/supermarket_layer_1.map.lz"
    .global gMapSupermarketTilemapLayer2Lz
gMapSupermarketTilemapLayer2Lz:
    .incbin "graphics/common/map/supermarket/supermarket_layer_2.map.lz"
    .global gMapChickenCoopUpgrade1TilemapLayer0Lz
gMapChickenCoopUpgrade1TilemapLayer0Lz:
    .incbin "graphics/common/map/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_0.map.lz"
    .global gMapChickenCoopUpgrade1TilemapLayer1Lz
gMapChickenCoopUpgrade1TilemapLayer1Lz:
    .incbin "graphics/common/map/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_1.map.lz"
    .global gMapChickenCoopUpgrade1TilemapLayer2Lz
gMapChickenCoopUpgrade1TilemapLayer2Lz:
    .incbin "graphics/common/map/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_2.map.lz"
    .global gMapChickenCoopTilemapLayer0Lz
gMapChickenCoopTilemapLayer0Lz:
    .incbin "graphics/common/map/chicken_coop/chicken_coop_layer_0.map.lz"
    .global gMapChickenCoopTilemapLayer1Lz
gMapChickenCoopTilemapLayer1Lz:
    .incbin "graphics/common/map/chicken_coop/chicken_coop_layer_1.map.lz"
    .global gMapChickenCoopTilemapLayer2Lz
gMapChickenCoopTilemapLayer2Lz:
    .incbin "graphics/common/map/chicken_coop/chicken_coop_layer_2.map.lz"
    .global gMapMountainCottageTilemapLayer0Lz
gMapMountainCottageTilemapLayer0Lz:
    .incbin "graphics/common/map/mountain_cottage/mountain_cottage_layer_0.map.lz"
    .global gMapMountainCottageTilemapLayer1Lz
gMapMountainCottageTilemapLayer1Lz:
    .incbin "graphics/common/map/mountain_cottage/mountain_cottage_layer_1.map.lz"
    .global gMapMountainCottageTilemapLayer2Lz
gMapMountainCottageTilemapLayer2Lz:
    .incbin "graphics/common/map/mountain_cottage/mountain_cottage_layer_2.map.lz"
    .global gMapMineralClinic1FTilemapLayer0Lz
gMapMineralClinic1FTilemapLayer0Lz:
    .incbin "graphics/common/map/mineral_clinic_1f/mineral_clinic_1f_layer_0.map.lz"
    .global gMapMineralClinic1FTilemapLayer1Lz
gMapMineralClinic1FTilemapLayer1Lz:
    .incbin "graphics/common/map/mineral_clinic_1f/mineral_clinic_1f_layer_1.map.lz"
    .global gMapMineralClinic1FTilemapLayer2Lz
gMapMineralClinic1FTilemapLayer2Lz:
    .incbin "graphics/common/map/mineral_clinic_1f/mineral_clinic_1f_layer_2.map.lz"
    .global gMapMineralClinic2FTilemapLayer0Lz
gMapMineralClinic2FTilemapLayer0Lz:
    .incbin "graphics/common/map/mineral_clinic_2f/mineral_clinic_2f_layer_0.map.lz"
    .global gMapMineralClinic2FTilemapLayer1Lz
gMapMineralClinic2FTilemapLayer1Lz:
    .incbin "graphics/common/map/mineral_clinic_2f/mineral_clinic_2f_layer_1.map.lz"
    .global gMapMineralClinic2FTilemapLayer2Lz
gMapMineralClinic2FTilemapLayer2Lz:
    .incbin "graphics/common/map/mineral_clinic_2f/mineral_clinic_2f_layer_2.map.lz"
    .global gMapClinicAndChurchTilesLz
gMapClinicAndChurchTilesLz:
    .incbin "graphics/common/map/mineral_clinic_1f/clinic_and_church_tiles.4bpp.lz"
    .global gMapClinicAndChurchPaletteLz
gMapClinicAndChurchPaletteLz:
    .incbin "graphics/common/map/mineral_clinic_1f/clinic_and_church_palette.gbapal.lz"
    .global gMapInn1FTilemapLayer0Lz
gMapInn1FTilemapLayer0Lz:
    .incbin "graphics/common/map/inn_1f/inn_1f_layer_0.map.lz"
    .global gMapInn1FTilemapLayer1Lz
gMapInn1FTilemapLayer1Lz:
    .incbin "graphics/common/map/inn_1f/inn_1f_layer_1.map.lz"
    .global gMapInn1FTilemapLayer2Lz
gMapInn1FTilemapLayer2Lz:
    .incbin "graphics/common/map/inn_1f/inn_1f_layer_2.map.lz"
    .global gMapInnBackRoomTilemapLayer0Lz
gMapInnBackRoomTilemapLayer0Lz:
    .incbin "graphics/common/map/inn_back_room/inn_back_room_layer_0.map.lz"
    .global gMapInnBackRoomTilemapLayer1Lz
gMapInnBackRoomTilemapLayer1Lz:
    .incbin "graphics/common/map/inn_back_room/inn_back_room_layer_1.map.lz"
    .global gMapInnBackRoomTilemapLayer2Lz
gMapInnBackRoomTilemapLayer2Lz:
    .incbin "graphics/common/map/inn_back_room/inn_back_room_layer_2.map.lz"
    .global gMapInn2FTilemapLayer0Lz
gMapInn2FTilemapLayer0Lz:
    .incbin "graphics/common/map/inn_2f/inn_2f_layer_0.map.lz"
    .global gMapInn2FTilemapLayer1Lz
gMapInn2FTilemapLayer1Lz:
    .incbin "graphics/common/map/inn_2f/inn_2f_layer_1.map.lz"
    .global gMapInn2FTilemapLayer2Lz
gMapInn2FTilemapLayer2Lz:
    .incbin "graphics/common/map/inn_2f/inn_2f_layer_2.map.lz"
    .global gMapInnTilesLz
gMapInnTilesLz:
    .incbin "graphics/common/map/inn_1f/inn_tiles.4bpp.lz"
    .global gMapInnPaletteLz
gMapInnPaletteLz:
    .incbin "graphics/common/map/inn_1f/inn_palette.gbapal.lz"
    .global gMapMayorAndEllenHousesTilesLz
gMapMayorAndEllenHousesTilesLz:
    .incbin "graphics/common/map/mayor_house/mayor_and_ellen_houses_tiles.4bpp.lz"
    .global gMapMayorAndEllenHousesPaletteLz
gMapMayorAndEllenHousesPaletteLz:
    .incbin "graphics/common/map/mayor_house/mayor_and_ellen_houses_palette.gbapal.lz"
    .global gMapBasilHouse1FTilemapLayer0Lz
gMapBasilHouse1FTilemapLayer0Lz:
    .incbin "graphics/common/map/basil_house_1f/basil_house_1f_layer_0.map.lz"
    .global gMapBasilHouse1FTilemapLayer1Lz
gMapBasilHouse1FTilemapLayer1Lz:
    .incbin "graphics/common/map/basil_house_1f/basil_house_1f_layer_1.map.lz"
    .global gMapBasilHouse1FTilemapLayer2Lz
gMapBasilHouse1FTilemapLayer2Lz:
    .incbin "graphics/common/map/basil_house_1f/basil_house_1f_layer_2.map.lz"
    .global gMapBasilHouse2FTilemapLayer0Lz
gMapBasilHouse2FTilemapLayer0Lz:
    .incbin "graphics/common/map/basil_house_2f/basil_house_2f_layer_0.map.lz"
    .global gMapBasilHouse2FTilemapLayer1Lz
gMapBasilHouse2FTilemapLayer1Lz:
    .incbin "graphics/common/map/basil_house_2f/basil_house_2f_layer_1.map.lz"
    .global gMapBasilHouse2FTilemapLayer2Lz
gMapBasilHouse2FTilemapLayer2Lz:
    .incbin "graphics/common/map/basil_house_2f/basil_house_2f_layer_2.map.lz"
    .global gMapLibrary1FTilemapLayer0Lz
gMapLibrary1FTilemapLayer0Lz:
    .incbin "graphics/common/map/library_1f/library_1f_layer_0.map.lz"
    .global gMapLibrary1FTilemapLayer1Lz
gMapLibrary1FTilemapLayer1Lz:
    .incbin "graphics/common/map/library_1f/library_1f_layer_1.map.lz"
    .global gMapLibrary1FTilemapLayer2Lz
gMapLibrary1FTilemapLayer2Lz:
    .incbin "graphics/common/map/library_1f/library_1f_layer_2.map.lz"
    .global gMapLibrary2FTilemapLayer0Lz
gMapLibrary2FTilemapLayer0Lz:
    .incbin "graphics/common/map/library_2f/library_2f_layer_0.map.lz"
    .global gMapLibrary2FTilemapLayer1Lz
gMapLibrary2FTilemapLayer1Lz:
    .incbin "graphics/common/map/library_2f/library_2f_layer_1.map.lz"
    .global gMapLibrary2FTilemapLayer2Lz
gMapLibrary2FTilemapLayer2Lz:
    .incbin "graphics/common/map/library_2f/library_2f_layer_2.map.lz"
    .global gMapLibraryAndBasilHouseTilesLz
gMapLibraryAndBasilHouseTilesLz:
    .incbin "graphics/common/map/library_1f/library_and_basil_house_tiles.4bpp.lz"
    .global gMapLibraryAndBasilHousePaletteLz
gMapLibraryAndBasilHousePaletteLz:
    .incbin "graphics/common/map/library_1f/library_and_basil_house_palette.gbapal.lz"
    .global gMapHarvestSpritesHutTilesLz
gMapHarvestSpritesHutTilesLz:
    .incbin "graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_tiles.4bpp.lz"
    .global gMapHarvestSpritesHutPaletteLz
gMapHarvestSpritesHutPaletteLz:
    .incbin "graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_palette.gbapal.lz"
    .global gMapHarvestSpritesHutTilemapLayer0Lz
gMapHarvestSpritesHutTilemapLayer0Lz:
    .incbin "graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_layer_0.map.lz"
    .global gMapHarvestSpritesHutTilemapLayer1Lz
gMapHarvestSpritesHutTilemapLayer1Lz:
    .incbin "graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_layer_1.map.lz"
    .global gMapHarvestSpritesHutTilemapLayer2Lz
gMapHarvestSpritesHutTilemapLayer2Lz:
    .incbin "graphics/common/map/harvest_sprites_hut/harvest_sprites_hut_layer_2.map.lz"
    .global gMapMayorHouseTilemapLayer0Lz
gMapMayorHouseTilemapLayer0Lz:
    .incbin "graphics/common/map/mayor_house/mayor_house_layer_0.map.lz"
    .global gMapMayorHouseTilemapLayer1Lz
gMapMayorHouseTilemapLayer1Lz:
    .incbin "graphics/common/map/mayor_house/mayor_house_layer_1.map.lz"
    .global gMapMayorHouseTilemapLayer2Lz
gMapMayorHouseTilemapLayer2Lz:
    .incbin "graphics/common/map/mayor_house/mayor_house_layer_2.map.lz"
    .global gMapFarmhouseTilesLz
gMapFarmhouseTilesLz:
    .incbin "graphics/common/map/farmhouse/farmhouse_tiles.4bpp.lz"
    .global gMapFarmhousePaletteLz
gMapFarmhousePaletteLz:
    .incbin "graphics/common/map/farmhouse/farmhouse_palette.gbapal.lz"
    .global gMapFarmhouseUpgrade2TilemapLayer0Lz
gMapFarmhouseUpgrade2TilemapLayer0Lz:
    .incbin "graphics/common/map/farmhouse_upgrade_2/farmhouse_upgrade2_layer_0.map.lz"
    .global gMapFarmhouseUpgrade2TilemapLayer1Lz
gMapFarmhouseUpgrade2TilemapLayer1Lz:
    .incbin "graphics/common/map/farmhouse_upgrade_2/farmhouse_upgrade2_layer_1.map.lz"
    .global gMapFarmhouseUpgrade2TilemapLayer2Lz
gMapFarmhouseUpgrade2TilemapLayer2Lz:
    .incbin "graphics/common/map/farmhouse_upgrade_2/farmhouse_upgrade2_layer_2.map.lz"
    .global gMapFarmhouseUpgrade1TilemapLayer0Lz
gMapFarmhouseUpgrade1TilemapLayer0Lz:
    .incbin "graphics/common/map/farmhouse_upgrade_1/farmhouse_upgrade1_layer_0.map.lz"
    .global gMapFarmhouseUpgrade1TilemapLayer1Lz
gMapFarmhouseUpgrade1TilemapLayer1Lz:
    .incbin "graphics/common/map/farmhouse_upgrade_1/farmhouse_upgrade1_layer_1.map.lz"
    .global gMapFarmhouseUpgrade1TilemapLayer2Lz
gMapFarmhouseUpgrade1TilemapLayer2Lz:
    .incbin "graphics/common/map/farmhouse_upgrade_1/farmhouse_upgrade1_layer_2.map.lz"
    .global gMapFarmhouseTilemapLayer0Lz
gMapFarmhouseTilemapLayer0Lz:
    .incbin "graphics/common/map/farmhouse/farmhouse_layer_0.map.lz"
    .global gMapFarmhouseTilemapLayer1Lz
gMapFarmhouseTilemapLayer1Lz:
    .incbin "graphics/common/map/farmhouse/farmhouse_layer_1.map.lz"
    .global gMapFarmhouseTilemapLayer2Lz
gMapFarmhouseTilemapLayer2Lz:
    .incbin "graphics/common/map/farmhouse/farmhouse_layer_2.map.lz"
    .global gMapBehindChurchTilemapLayer0Lz
gMapBehindChurchTilemapLayer0Lz:
    .incbin "graphics/common/map/behind_church/behind_church_layer_0.map.lz"
    .global gMapBehindChurchTilemapLayer1Lz
gMapBehindChurchTilemapLayer1Lz:
    .incbin "graphics/common/map/behind_church/behind_church_layer_1.map.lz"
    .global gMapBehindChurchTilemapLayer2Lz
gMapBehindChurchTilemapLayer2Lz:
    .incbin "graphics/common/map/behind_church/behind_church_layer_2.map.lz"
    .global gMapBehindChurchWinterTilemapLayer0Lz
gMapBehindChurchWinterTilemapLayer0Lz:
    .incbin "graphics/common/map/behind_church_winter/behind_church_winter_layer_0.map.lz"
    .global gMapBehindChurchWinterTilemapLayer1Lz
gMapBehindChurchWinterTilemapLayer1Lz:
    .incbin "graphics/common/map/behind_church_winter/behind_church_winter_layer_1.map.lz"
    .global gMapBehindChurchWinterTilemapLayer2Lz
gMapBehindChurchWinterTilemapLayer2Lz:
    .incbin "graphics/common/map/behind_church_winter/behind_church_winter_layer_2.map.lz"
    .global gMapNorthSideTownTilesLz
gMapNorthSideTownTilesLz:
    .incbin "graphics/common/map/north_side_town/north_side_town_tiles.4bpp.lz"
    .global gMapNorthSideTownDayPaletteLz
gMapNorthSideTownDayPaletteLz:
    .incbin "graphics/common/map/north_side_town/north_side_town_day_palette.gbapal.lz"
    .global gMapNorthSideTownTilemapLayer0Lz
gMapNorthSideTownTilemapLayer0Lz:
    .incbin "graphics/common/map/north_side_town/north_side_town_layer_0.map.lz"
    .global gMapNorthSideTownTilemapLayer1Lz
gMapNorthSideTownTilemapLayer1Lz:
    .incbin "graphics/common/map/north_side_town/north_side_town_layer_1.map.lz"
    .global gMapNorthSideTownTilemapLayer2Lz
gMapNorthSideTownTilemapLayer2Lz:
    .incbin "graphics/common/map/north_side_town/north_side_town_layer_2.map.lz"
    .global gMapNorthSideTownNightPaletteLz
gMapNorthSideTownNightPaletteLz:
    .incbin "graphics/common/map/north_side_town/north_side_town_night_palette.gbapal.lz"
    .global gMapNorthSideTownWinterTilesLz
gMapNorthSideTownWinterTilesLz:
    .incbin "graphics/common/map/north_side_town_winter/north_side_town_winter_tiles.4bpp.lz"
    .global gMapNorthSideTownWinterDayPaletteLz
gMapNorthSideTownWinterDayPaletteLz:
    .incbin "graphics/common/map/north_side_town_winter/north_side_town_winter_day_palette.gbapal.lz"
    .global gMapNorthSideTownWinterTilemapLayer0Lz
gMapNorthSideTownWinterTilemapLayer0Lz:
    .incbin "graphics/common/map/north_side_town_winter/north_side_town_winter_layer_0.map.lz"
    .global gMapNorthSideTownWinterTilemapLayer1Lz
gMapNorthSideTownWinterTilemapLayer1Lz:
    .incbin "graphics/common/map/north_side_town_winter/north_side_town_winter_layer_1.map.lz"
    .global gMapNorthSideTownWinterTilemapLayer2Lz
gMapNorthSideTownWinterTilemapLayer2Lz:
    .incbin "graphics/common/map/north_side_town_winter/north_side_town_winter_layer_2.map.lz"
    .global gMapNorthSideTownWinterNightPaletteLz
gMapNorthSideTownWinterNightPaletteLz:
    .incbin "graphics/common/map/north_side_town_winter/north_side_town_winter_night_palette.gbapal.lz"
    .global gFarmNonWinterFieldBaseTiles
gFarmNonWinterFieldBaseTiles:
    .incbin "graphics/common/map/farm/non_winter_field_base_tiles.4bpp"
    .global gFarmDayPalette
gFarmDayPalette:
    .incbin "graphics/common/map/farm/day_palette.gbapal"
    .global gFieldPlotLargeStoneBottomLeftRenderVariants
gFieldPlotLargeStoneBottomLeftRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA30A, 0xA30B, 0xA30E, 0xA30F, 0xA3FF, 0xA3FF
    .hword 0xA30A, 0xA30B, 0xA30E, 0xA30F
    .global gFieldPlotLargeStoneTopLeftRenderVariants
gFieldPlotLargeStoneTopLeftRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA302, 0xA303, 0xA306, 0xA307, 0xA3FF, 0xA3FF
    .hword 0xA302, 0xA303, 0xA306, 0xA307
    .global gFieldPlotLargeStoneBottomRightRenderVariants
gFieldPlotLargeStoneBottomRightRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA30C, 0xA30D, 0xA310, 0xA311, 0xA3FF, 0xA3FF
    .hword 0xA30C, 0xA30D, 0xA310, 0xA311
    .global gFieldPlotLargeStoneTopRightRenderVariants
gFieldPlotLargeStoneTopRightRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA304, 0xA305, 0xA308, 0xA309, 0xA3FF, 0xA3FF
    .hword 0xA304, 0xA305, 0xA308, 0xA309
    .global gFieldPlotBranchRenderVariants
gFieldPlotBranchRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA331, 0xA332, 0xA333, 0xA334, 0xA3FF, 0xA3FF
    .hword 0xA331, 0xA332, 0xA333, 0xA334
    .global gUnk_FieldPlotRenderRecord_025
gUnk_FieldPlotRenderRecord_025:
    .hword 0x93FF, 0x93FF, 0xA329, 0xA32A, 0xA32B, 0xA32C, 0xA3FF, 0xA3FF
    .hword 0xA329, 0xA32A, 0xA32B, 0xA32C

    .global gFieldPlotEmptyOverlayTiles
gFieldPlotEmptyOverlayTiles:
    .hword 0x93FF, 0x93FF, 0x93FF, 0x93FF, 0x93FF, 0x93FF
    .global gFieldPlotGoldenLumberRenderVariants
gFieldPlotGoldenLumberRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA32D, 0xA32E, 0xA32F, 0xA330, 0xA3FF, 0xA3FF
    .hword 0xA32D, 0xA32E, 0xA32F, 0xA330
    .global gFieldPlotPastureGrassRenderVariants
gFieldPlotPastureGrassRenderVariants:
    .hword 0x93FF, 0x93FF, 0xB365, 0xB366, 0xB36B, 0xB36C, 0x93FF, 0x93FF
    .hword 0xB367, 0xB368, 0xB36B, 0xB36C, 0x93FF, 0x93FF, 0xB365, 0xB366
    .hword 0xB369, 0xB36A, 0x93FF, 0x93FF, 0xB367, 0xB368, 0xB369, 0xB36A
    .hword 0x93FF, 0x93FF, 0xB35D, 0xB35E, 0xB363, 0xB364, 0x93FF, 0x93FF
    .hword 0xB35F, 0xB360, 0xB363, 0xB364, 0x93FF, 0x93FF, 0xB35D, 0xB35E
    .hword 0xB361, 0xB362, 0x93FF, 0x93FF, 0xB35F, 0xB360, 0xB361, 0xB362
    .hword 0x93FF, 0x93FF, 0xB355, 0xB356, 0xB35B, 0xB35C, 0x93FF, 0x93FF
    .hword 0xB357, 0xB358, 0xB35B, 0xB35C, 0x93FF, 0x93FF, 0xB355, 0xB356
    .hword 0xB359, 0xB35A, 0x93FF, 0x93FF, 0xB357, 0xB358, 0xB359, 0xB35A
    .hword 0x93FF, 0x93FF, 0xB36D, 0xB36E, 0xB36F, 0xB370

    .global gFieldPlotUntilledGroundTiles
gFieldPlotUntilledGroundTiles:
    .hword 0x92FE, 0x92FF, 0x9300, 0x9301

    .global gFieldPlotTilledGroundTiles
gFieldPlotTilledGroundTiles:
    .hword 0x9349, 0x934A, 0x934B, 0x934C

    .global gFieldPlotWateredGroundTiles
gFieldPlotWateredGroundTiles:
    .hword 0x934D, 0x934E, 0x934F, 0x9350
    .global gFieldPlotLumberRenderVariants
gFieldPlotLumberRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA325, 0xA326, 0xA327, 0xA328, 0xA3FF, 0xA3FF
    .hword 0xA325, 0xA326, 0xA327, 0xA328

    .global gFarmNightPalette
gFarmNightPalette:
    .incbin "graphics/common/map/farm/night_palette.gbapal"
    .global gFieldPlotHugeStoneBottomLeftRenderVariants
gFieldPlotHugeStoneBottomLeftRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA319, 0xA31A, 0xA31D, 0xA31E, 0xA3FF, 0xA3FF
    .hword 0xA319, 0xA31A, 0xA31D, 0xA31E
    .global gFieldPlotHugeStoneTopLeftRenderVariants
gFieldPlotHugeStoneTopLeftRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA312, 0xA313, 0xA315, 0xA316, 0xA3FF, 0xA3FF
    .hword 0xA312, 0xA313, 0xA315, 0xA316
    .global gFieldPlotHugeStoneBottomRightRenderVariants
gFieldPlotHugeStoneBottomRightRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA31B, 0xA31C, 0xA31F, 0xA320, 0xA3FF, 0xA3FF
    .hword 0xA31B, 0xA31C, 0xA31F, 0xA320
    .global gFieldPlotHugeStoneTopRightRenderVariants
gFieldPlotHugeStoneTopRightRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA314, 0x93FF, 0xA317, 0xA318, 0xA3FF, 0xA3FF
    .hword 0xA314, 0xA3FF, 0xA317, 0xA318

    .global gFieldPlotSeededOverlayTiles
gFieldPlotSeededOverlayTiles:
    .hword 0x93FF, 0x93FF, 0x9351, 0x9352, 0x9353, 0x9354
    .global gFieldPlotStoneRenderVariants
gFieldPlotStoneRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA321, 0xA322, 0xA323, 0xA324, 0xA3FF, 0xA3FF
    .hword 0xA321, 0xA322, 0xA323, 0xA324
    .global gFieldPlotStumpBottomLeftRenderVariants
gFieldPlotStumpBottomLeftRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA33D, 0xA33E, 0xA341, 0xA342, 0xA3FF, 0xA3FF
    .hword 0xA33D, 0xA33E, 0xA341, 0xA342
    .global gFieldPlotStumpTopLeftRenderVariants
gFieldPlotStumpTopLeftRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA335, 0xA336, 0xA339, 0xA33A, 0xA3FF, 0xA3FF
    .hword 0xA335, 0xA336, 0xA339, 0xA33A
    .global gFieldPlotStumpBottomRightRenderVariants
gFieldPlotStumpBottomRightRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA33F, 0xA340, 0xA343, 0xA344, 0xA3FF, 0xA3FF
    .hword 0xA33F, 0xA340, 0xA343, 0xA344
    .global gFieldPlotStumpTopRightRenderVariants
gFieldPlotStumpTopRightRenderVariants:
    .hword 0x93FF, 0x93FF, 0xA337, 0xA338, 0xA33B, 0xA33C, 0xA3FF, 0xA3FF
    .hword 0xA337, 0xA338, 0xA33B, 0xA33C
    .global gFieldPlotWeedRenderVariants
gFieldPlotWeedRenderVariants:
    .hword 0x93FF, 0x93FF, 0xB345, 0xB346, 0xB347, 0xB348

    .global gFarmWinterFieldBaseTiles
gFarmWinterFieldBaseTiles:
    .incbin "graphics/common/map/farm/winter_field_base_tiles.4bpp"
    .global gFarmWinterPalette
gFarmWinterPalette:
    .incbin "graphics/common/map/farm_winter/weather_palette.gbapal"
    .global gMapAjaWinery1FTilemapLayer0Lz
gMapAjaWinery1FTilemapLayer0Lz:
    .incbin "graphics/common/map/aja_winery_1f/aja_winery_1f_layer_0.map.lz"
    .global gMapAjaWinery1FTilemapLayer1Lz
gMapAjaWinery1FTilemapLayer1Lz:
    .incbin "graphics/common/map/aja_winery_1f/aja_winery_1f_layer_1.map.lz"
    .global gMapAjaWinery1FTilemapLayer2Lz
gMapAjaWinery1FTilemapLayer2Lz:
    .incbin "graphics/common/map/aja_winery_1f/aja_winery_1f_layer_2.map.lz"
    .global gMapAjaWinery2FTilemapLayer0Lz
gMapAjaWinery2FTilemapLayer0Lz:
    .incbin "graphics/common/map/aja_winery_2f/aja_winery_2f_layer_0.map.lz"
    .global gMapAjaWinery2FTilemapLayer1Lz
gMapAjaWinery2FTilemapLayer1Lz:
    .incbin "graphics/common/map/aja_winery_2f/aja_winery_2f_layer_1.map.lz"
    .global gMapAjaWinery2FTilemapLayer2Lz
gMapAjaWinery2FTilemapLayer2Lz:
    .incbin "graphics/common/map/aja_winery_2f/aja_winery_2f_layer_2.map.lz"
    .global gMapAjaWineryTilesLz
gMapAjaWineryTilesLz:
    .incbin "graphics/common/map/aja_winery_1f/aja_winery_tiles.4bpp.lz"
    .global gMapAjaWineryPaletteLz
gMapAjaWineryPaletteLz:
    .incbin "graphics/common/map/aja_winery_1f/aja_winery_palette.gbapal.lz"
    .global gMapMineFloorsTilesLz
gMapMineFloorsTilesLz:
    .incbin "graphics/common/map/mine_starting_floor/mine_floors_tiles.4bpp.lz"
    .global gMapMineFloorsPaletteLz
gMapMineFloorsPaletteLz:
    .incbin "graphics/common/map/mine_starting_floor/mine_floors_palette.gbapal.lz"
    .global gMapMineStartingFloorTilemapLayer0Lz
gMapMineStartingFloorTilemapLayer0Lz:
    .incbin "graphics/common/map/mine_starting_floor/mine_starting_floor_layer_0.map.lz"
    .global gMapMineStartingFloorTilemapLayer1Lz
gMapMineStartingFloorTilemapLayer1Lz:
    .incbin "graphics/common/map/mine_starting_floor/mine_starting_floor_layer_1.map.lz"
    .global gMapMineStartingFloorTilemapLayer2Lz
gMapMineStartingFloorTilemapLayer2Lz:
    .incbin "graphics/common/map/mine_starting_floor/mine_starting_floor_layer_2.map.lz"
    .global gMapMineFloorMultipleOfFiveTilemapLayer0Lz
gMapMineFloorMultipleOfFiveTilemapLayer0Lz:
    .incbin "graphics/common/map/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_0.map.lz"
    .global gMapMineFloorMultipleOfFiveTilemapLayer1Lz
gMapMineFloorMultipleOfFiveTilemapLayer1Lz:
    .incbin "graphics/common/map/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_1.map.lz"
    .global gMapMineFloorMultipleOfFiveTilemapLayer2Lz
gMapMineFloorMultipleOfFiveTilemapLayer2Lz:
    .incbin "graphics/common/map/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_2.map.lz"
    .global gMapMineFloorMultipleOfThreeTilemapLayer0Lz
gMapMineFloorMultipleOfThreeTilemapLayer0Lz:
    .incbin "graphics/common/map/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_0.map.lz"
    .global gMapMineFloorMultipleOfThreeTilemapLayer1Lz
gMapMineFloorMultipleOfThreeTilemapLayer1Lz:
    .incbin "graphics/common/map/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_1.map.lz"
    .global gMapMineFloorMultipleOfThreeTilemapLayer2Lz
gMapMineFloorMultipleOfThreeTilemapLayer2Lz:
    .incbin "graphics/common/map/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_2.map.lz"
    .global gMapMineStandardFloorTilemapLayer0Lz
gMapMineStandardFloorTilemapLayer0Lz:
    .incbin "graphics/common/map/mine_standard_floor/mine_standard_floor_layer_0.map.lz"
    .global gMapMineStandardFloorTilemapLayer1Lz
gMapMineStandardFloorTilemapLayer1Lz:
    .incbin "graphics/common/map/mine_standard_floor/mine_standard_floor_layer_1.map.lz"
    .global gMapMineStandardFloorTilemapLayer2Lz
gMapMineStandardFloorTilemapLayer2Lz:
    .incbin "graphics/common/map/mine_standard_floor/mine_standard_floor_layer_2.map.lz"
    .global gMapLakeMineEntranceTilemapLayer0Lz
gMapLakeMineEntranceTilemapLayer0Lz:
    .incbin "graphics/common/map/lake_mine_entrance/lake_mine_entrance_layer_0.map.lz"
    .global gMapLakeMineEntranceTilemapLayer1Lz
gMapLakeMineEntranceTilemapLayer1Lz:
    .incbin "graphics/common/map/lake_mine_entrance/lake_mine_entrance_layer_1.map.lz"
    .global gMapLakeMineEntranceTilemapLayer2Lz
gMapLakeMineEntranceTilemapLayer2Lz:
    .incbin "graphics/common/map/lake_mine_entrance/lake_mine_entrance_layer_2.map.lz"

    .global gMineFloorSoilTilemap
gMineFloorSoilTilemap:
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF

    .global gMineFloorDugSoilTilemap
gMineFloorDugSoilTilemap:
    .hword 0x03FF, 0x03FF, 0x60AA, 0x60AB, 0x60AC, 0x60AD

    .global gMineFloorDownLadderTilemap
gMineFloorDownLadderTilemap:
    .hword 0x03FF, 0x03FF, 0x20B4, 0x20B5, 0x20B6, 0x20B7

    .global gMineFloorUpLadderTilemap
gMineFloorUpLadderTilemap:
    .hword 0x03FF, 0x03FF, 0x20B0, 0x20B1, 0x20B2, 0x20B3

    .global gMineFloorRockTilemap
gMineFloorRockTilemap:
    .hword 0x03FF, 0x03FF, 0x70B8, 0x70B9, 0x70BA, 0x70BB
    .global gMapLakeMineUndergroundLakeTilemapLayer0Lz
gMapLakeMineUndergroundLakeTilemapLayer0Lz:
    .incbin "graphics/common/map/lake_mine_underground_lake/lake_mine_underground_lake_layer_0.map.lz"
    .global gMapLakeMineUndergroundLakeTilemapLayer1Lz
gMapLakeMineUndergroundLakeTilemapLayer1Lz:
    .incbin "graphics/common/map/lake_mine_underground_lake/lake_mine_underground_lake_layer_1.map.lz"
    .global gMapLakeMineUndergroundLakeTilemapLayer2Lz
gMapLakeMineUndergroundLakeTilemapLayer2Lz:
    .incbin "graphics/common/map/lake_mine_underground_lake/lake_mine_underground_lake_layer_2.map.lz"
    .global gMothersHillMiddleHugeStoneTilemap
gMothersHillMiddleHugeStoneTilemap:
    .incbin "graphics/common/map/mothers_hill_middle/huge_stone_tilemap.map"
    .global gMothersHillMiddleBranchesTilemap
gMothersHillMiddleBranchesTilemap:
    .incbin "graphics/common/map/mothers_hill_middle/branches_tilemap.map"
    .global gUnk_FieldRenderResource_143
gUnk_FieldRenderResource_143:
    .hword 0x2B02, 0x2B03, 0x2B01, 0x2B01
    .hword 0x2B01, 0x2B02, 0x2B02, 0x2B01, 0x2B02, 0x2B03, 0x2B01, 0x2B01
    .hword 0x2B02, 0x2B03, 0x2B01, 0x2B03, 0x2F03, 0x2B01, 0x2B01, 0x2B02
    .hword 0x2B03, 0x2B01, 0x2B01, 0x2B01, 0x2B03, 0x2B01, 0x2B01, 0x2B02
    .hword 0x2B03, 0x2B01, 0x2B01, 0x2B02, 0x2B01, 0x2F02, 0x2B03, 0x2B03
    .hword 0x2B01, 0x2B01, 0x2B01, 0x2B03, 0x2B03, 0x2B01, 0x2B03, 0x2B03
    .hword 0x2B01, 0x2B01, 0x2B03, 0x2B03, 0x2B01, 0x2B03, 0x2F03, 0x2AFC
    .hword 0x2ABB, 0x2ABB, 0x2ABB, 0x2EFC, 0x2AFC, 0x2ABB, 0x2EFC, 0x2AFC
    .hword 0x2ABB, 0x2ABB, 0x2ABB, 0x2EFC, 0x2AFC, 0x2ABB, 0x2EBB, 0x2EFC
    .hword 0x1306, 0x1307, 0x1308, 0x1305, 0x1306, 0x1307, 0x1308, 0x1305
    .hword 0x1306, 0x1307, 0x1308, 0x1305, 0x1306, 0x1307, 0x1308, 0x1305
    .hword 0x1306, 0x1EE0, 0x2259, 0x225A, 0x2258, 0x2259, 0x225A, 0x2258
    .hword 0x2259, 0x225A, 0x2258, 0x2259, 0x225A, 0x2258, 0x2259, 0x225A
    .hword 0x2258, 0x1AE0, 0x26AD, 0x2274, 0x2275, 0x2273, 0x2274, 0x2275
    .hword 0x2273, 0x2274, 0x2275, 0x2273, 0x2274, 0x2275, 0x2273, 0x2274
    .hword 0x2275, 0x227B, 0x22AD, 0x26CC, 0x26CB, 0x22CA, 0x22AB, 0x22CA
    .hword 0x22AB, 0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x22CA, 0x2A75, 0x2A73
    .hword 0x2A74, 0x22EA, 0x22CB, 0x22CC, 0x26EB, 0x26AC, 0x22EA, 0x22CA
    .hword 0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x12E5
    .hword 0x1304, 0x26EB, 0x22EA, 0x22AC, 0x22EB, 0x26AD, 0x26AC, 0x268C
    .hword 0x22AB, 0x22CA, 0x22AB, 0x22EA, 0x22CA, 0x22AB, 0x22EA, 0x22CA
    .hword 0x12E5, 0x16E1, 0x26AD, 0x26CB, 0x22AC, 0x22AD, 0x26EB, 0x26AC
    .hword 0x268C, 0x22AC, 0x22EB, 0x26EB, 0x26AC, 0x22CA, 0x22AB, 0x22AC
    .hword 0x22EB, 0x12E5, 0x16C1, 0x26AD, 0x26CB, 0x22AC, 0x22AD, 0x26CC
    .hword 0x26CB, 0x268C, 0x22CB, 0x22CC, 0x26AD, 0x26CB, 0x22EA, 0x22CA
    .hword 0x22AC, 0x22AD, 0x12E5, 0x16C1, 0x26CC, 0x26CB, 0x22CB, 0x22CC
    .hword 0x26EB, 0x2A73, 0x268C, 0x2E73, 0x22EB, 0x26CC, 0x26CB, 0x22EA
    .hword 0x22CA, 0x22CB, 0x22CC, 0x12E5, 0x16E1, 0x26EB, 0x2A73, 0x2A73
    .hword 0x2AAD, 0x16E0, 0x2A58, 0x2A5A, 0x2A58, 0x2A5A, 0x26EB, 0x2260
    .hword 0x2261, 0x2260, 0x2261, 0x22EB, 0x12E5, 0x1AE3, 0x1AE3, 0x2A58
    .hword 0x2A58, 0x1AE3, 0x1305, 0x1306, 0x51B6, 0x51B6, 0x51B6, 0x55B7
    .hword 0x2A58, 0x2A59, 0x2A5A, 0x2E58, 0x51B7, 0x51B6, 0x51B6, 0x51B6
    .hword 0x1307, 0x1308, 0x51B6
    .align 2, 0
    .global gUnk_FieldRenderResource_144
gUnk_FieldRenderResource_144:
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x832C, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x804C, 0x804D, 0x832C
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x804E, 0x804F
    .hword 0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x830F, 0x8050
    .hword 0x8051, 0x8312, 0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x8349, 0x834A, 0x830F, 0x830F, 0x830F
    .hword 0x8052, 0x8053, 0x8312, 0x8312, 0x8312, 0x832C, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F, 0x830F
    .hword 0x830F, 0x8310, 0x8311, 0x8312, 0x8312, 0x8312, 0x8312, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F
    .hword 0x830F, 0x832D, 0x832E, 0x832F, 0x8330, 0x8312, 0x8312, 0x8312
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366
    .hword 0x830F, 0x8310, 0x834B, 0x834C, 0x834C, 0x834E, 0x8311, 0x8312
    .hword 0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365
    .hword 0x8366, 0x832D, 0x8367, 0x8368, 0x8368, 0x8368, 0x8368, 0x8369
    .hword 0x8330, 0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x8313, 0x8314, 0x8315, 0x8317, 0x8029, 0x802A, 0x802B, 0x802C
    .hword 0x8317, 0x832F, 0x8330, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x8331, 0x8332, 0x8333, 0x8334, 0x802D, 0x802E, 0x802F
    .hword 0x8030, 0x8335, 0x8336, 0x834D, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x834F, 0x8350, 0x8351, 0x8352, 0x8031, 0x8032
    .hword 0x8033, 0x8034, 0x8353, 0x8354, 0x71FF, 0x71FF, 0x03FF, 0x03FF
    .hword 0x7200, 0x03FF, 0x03FF, 0x836A, 0x836B, 0x836C, 0x836D, 0x8035
    .hword 0x8036, 0x8037, 0x8038, 0x836E, 0x836F, 0x721B, 0x721B, 0x03FF
    .hword 0x03FF, 0x721C, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF
    .align 2, 0
    .global gUnk_FieldRenderResource_145
gUnk_FieldRenderResource_145:
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x832C, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x804C, 0x804D, 0x832C
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x804E, 0x804F
    .hword 0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x832B, 0x830F, 0x830F, 0x8050
    .hword 0x8051, 0x8054, 0x8312, 0x832C, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x8349, 0x834A, 0x830F, 0x830F, 0x830F
    .hword 0x8052, 0x8053, 0x8055, 0x8312, 0x8312, 0x832C, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F, 0x830F
    .hword 0x830F, 0x8310, 0x8311, 0x8312, 0x8312, 0x8312, 0x8312, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366, 0x830F
    .hword 0x830F, 0x832D, 0x832E, 0x832F, 0x8330, 0x8312, 0x8312, 0x8312
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365, 0x8366
    .hword 0x830F, 0x8310, 0x834B, 0x834C, 0x834C, 0x834E, 0x8311, 0x8312
    .hword 0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8365
    .hword 0x8366, 0x832D, 0x8367, 0x8368, 0x8368, 0x8368, 0x8368, 0x8369
    .hword 0x8330, 0x8312, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF
    .align 2, 0
    .global gMothersHillHotSpringAnimationFrames
gMothersHillHotSpringAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_020_frame_1 - .LFarmHouseTilePatchResource_020_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_020_frames_end - .LFarmHouseTilePatchResource_020_frame_0) / (.LFarmHouseTilePatchResource_020_frame_1 - .LFarmHouseTilePatchResource_020_frame_0)
.LFarmHouseTilePatchResource_020_frame_0:
    .incbin "graphics/common/map/mothers_hill_middle/hot_spring_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_020_frame_1:
    .incbin "graphics/common/map/mothers_hill_middle/hot_spring_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_020_frames_end:
    .global gUnk_FieldRenderResource_223
gUnk_FieldRenderResource_223:
    .hword 0x4000, 0x4001
    .hword 0x4002, 0x4003, 0x4004, 0x4005, 0x4006, 0x4007, 0x4008, 0x4009
    .hword 0x400A, 0x400B, 0x400C, 0x400D, 0x400E, 0x400F
    .global gUnk_FieldRenderResource_224
gUnk_FieldRenderResource_224:
    .hword 0x4378, 0x4379
    .hword 0x437A, 0x437B, 0x437C, 0x437D, 0x437E, 0x437F, 0x4380, 0x4381
    .hword 0x4382, 0x4383, 0x4384, 0x4385, 0x4386, 0x4387
    .global gMothersHillMiddleLargeStoneTilemap
gMothersHillMiddleLargeStoneTilemap:
    .incbin "graphics/common/map/mothers_hill_middle/large_stone_tilemap.map"
    .global gMothersHillWaterSurfaceAnimationFrames
gMothersHillWaterSurfaceAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_018_frame_1 - .LFarmHouseTilePatchResource_018_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_018_frames_end - .LFarmHouseTilePatchResource_018_frame_0) / (.LFarmHouseTilePatchResource_018_frame_1 - .LFarmHouseTilePatchResource_018_frame_0)
.LFarmHouseTilePatchResource_018_frame_0:
    .incbin "graphics/common/map/mothers_hill_middle/water_surface_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_018_frame_1:
    .incbin "graphics/common/map/mothers_hill_middle/water_surface_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_018_frames_end:
    .global gMothersHillWaterfallAnimationFrames
gMothersHillWaterfallAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_019_frame_1 - .LFarmHouseTilePatchResource_019_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_019_frames_end - .LFarmHouseTilePatchResource_019_frame_0) / (.LFarmHouseTilePatchResource_019_frame_1 - .LFarmHouseTilePatchResource_019_frame_0)
.LFarmHouseTilePatchResource_019_frame_0:
    .incbin "graphics/common/map/mothers_hill_middle/waterfall_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_019_frame_1:
    .incbin "graphics/common/map/mothers_hill_middle/waterfall_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_019_frames_end:
    .global gMothersHillMiddleStumpTilemap
gMothersHillMiddleStumpTilemap:
    .incbin "graphics/common/map/mothers_hill_middle/stump_tilemap.map"
    .global gMothersHillMiddleWinterHugeStoneTilemap
gMothersHillMiddleWinterHugeStoneTilemap:
    .incbin "graphics/common/map/mothers_hill_middle_winter/huge_stone_tilemap.map"
    .global gMothersHillMiddleWinterBranchesTilemap
gMothersHillMiddleWinterBranchesTilemap:
    .incbin "graphics/common/map/mothers_hill_middle_winter/branches_tilemap.map"
    .global gUnk_FieldRenderResource_148
gUnk_FieldRenderResource_148:
    .hword 0x3296, 0x3297, 0x327B, 0x3296
    .hword 0x3297, 0x327B, 0x3296, 0x3297, 0x327B, 0x327C, 0x327D, 0x3295
    .hword 0x3296, 0x3297, 0x327B, 0x327C, 0x327B, 0x125B, 0x125C, 0x125D
    .hword 0x125B, 0x125C, 0x125D, 0x125B, 0x125C, 0x125D, 0x125B, 0x125C
    .hword 0x125D, 0x125B, 0x125C, 0x125D, 0x125B, 0x125C, 0x3295, 0x3296
    .hword 0x3297, 0x3295, 0x3296, 0x3297, 0x3295, 0x3296, 0x3297, 0x327B
    .hword 0x327C, 0x327D, 0x3295, 0x3296, 0x3297, 0x327B, 0x327C, 0x22AF
    .hword 0x22B0, 0x22AE, 0x22AF, 0x22B0, 0x22AE, 0x22AF, 0x22B0, 0x22AE
    .hword 0x22AF, 0x22B0, 0x22AE, 0x22AF, 0x22B0, 0x22AE, 0x22AF, 0x22B0
    .hword 0x1167, 0x133D, 0x133E, 0x1166, 0x1167, 0x1AFE, 0x133E, 0x1166
    .hword 0x1167, 0x133D, 0x133E, 0x1166, 0x1167, 0x1AFE, 0x133E, 0x1166
    .hword 0x1167, 0x114D, 0x114E, 0x1322, 0x1323, 0x114D, 0x114E, 0x154E
    .hword 0x1323, 0x114D, 0x114E, 0x1322, 0x1323, 0x114D, 0x114E, 0x154E
    .hword 0x1323, 0x114D, 0x1166, 0x1167, 0x133D, 0x133E, 0x1166, 0x1167
    .hword 0x1567, 0x133E, 0x1166, 0x1167, 0x133D, 0x133E, 0x1166, 0x1167
    .hword 0x1567, 0x133E, 0x1166, 0x1323, 0x114D, 0x114E, 0x1322, 0x1323
    .hword 0x114D, 0x114E, 0x1322, 0x1323, 0x114D, 0x114E, 0x1322, 0x1323
    .hword 0x114D, 0x114E, 0x1322, 0x1323, 0x1322, 0x1323, 0x1301, 0x1301
    .hword 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301
    .hword 0x16F0, 0x1322, 0x1323, 0x114D, 0x114E, 0x133D, 0x133E, 0x1301
    .hword 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301
    .hword 0x1301, 0x16F0, 0x133D, 0x133E, 0x1166, 0x1167, 0x114E, 0x1322
    .hword 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301
    .hword 0x1301, 0x1301, 0x16F0, 0x114E, 0x1322, 0x1323, 0x114D, 0x1167
    .hword 0x133D, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301
    .hword 0x1301, 0x1301, 0x1301, 0x16F0, 0x1167, 0x1AFE, 0x133E, 0x1166
    .hword 0x114D, 0x114E, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301
    .hword 0x1301, 0x1301, 0x1301, 0x1301, 0x16F0, 0x114D, 0x114E, 0x154E
    .hword 0x1323, 0x1166, 0x1167, 0x1301, 0x1301, 0x1301, 0x1301, 0x1301
    .hword 0x1301, 0x1301, 0x1301, 0x1301, 0x1301, 0x1321, 0x1AB5, 0x1AB6
    .hword 0x1567, 0x1AB5, 0x1323, 0x114D, 0x12DA, 0x12DA, 0x12DA, 0x12DA
    .hword 0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA, 0x12DA
    .hword 0x12B6, 0x114E, 0x12DA
    .align 2, 0
    .global gUnk_FieldRenderResource_149
gUnk_FieldRenderResource_149:
    .hword 0x13FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x8344, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x82A0, 0x8344
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x837A, 0x82A0
    .hword 0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x837A, 0x837A
    .hword 0x82A0, 0x82A0, 0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x835F, 0x8360, 0x837A, 0x837A, 0x837A
    .hword 0x8329, 0x832C, 0x82A0, 0x82A0, 0x82A0, 0x8344, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A, 0x837A
    .hword 0x8329, 0x832A, 0x832B, 0x832C, 0x82A0, 0x82A0, 0x8363, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A
    .hword 0x8329, 0x8345, 0x8346, 0x8347, 0x8348, 0x832C, 0x82A0, 0x8363
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A
    .hword 0x8329, 0x832A, 0x8361, 0x8362, 0x8362, 0x8364, 0x832B, 0x832C
    .hword 0x8363, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379
    .hword 0x8329, 0x8345, 0x837B, 0x837C, 0x837C, 0x837C, 0x837C, 0x837E
    .hword 0x8348, 0x837D, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x832D, 0x832E, 0x832F, 0x8331, 0x8029, 0x702A, 0x702B, 0x802C
    .hword 0x8331, 0x8347, 0x8357, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x8349, 0x834A, 0x834B, 0x834C, 0x802D, 0x702E, 0x702F
    .hword 0x8030, 0x834D, 0x834E, 0x835A, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x8365, 0x8366, 0x8367, 0x8368, 0x8031, 0x7032
    .hword 0x7033, 0x8034, 0x8369, 0x836A, 0x721F, 0x721F, 0x03FF, 0x03FF
    .hword 0x7220, 0x03FF, 0x03FF, 0x837F, 0x8380, 0x8381, 0x8382, 0x8035
    .hword 0x7036, 0x7037, 0x8038, 0x8383, 0x8384, 0x723E, 0x723E, 0x03FF
    .hword 0x03FF, 0x723F, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF
    .align 2, 0
    .global gUnk_FieldRenderResource_150
gUnk_FieldRenderResource_150:
    .hword 0x13FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x8344, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x804C, 0x804D, 0x8344
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x804E, 0x804F
    .hword 0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8343, 0x837A, 0x837A, 0x8050
    .hword 0x8051, 0x8054, 0x82A0, 0x8344, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x835F, 0x8360, 0x837A, 0x837A, 0x837A
    .hword 0x8052, 0x8053, 0x8055, 0x82A0, 0x82A0, 0x8344, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A, 0x837A
    .hword 0x8329, 0x832A, 0x832B, 0x832C, 0x82A0, 0x82A0, 0x8363, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A, 0x837A
    .hword 0x8329, 0x8345, 0x8346, 0x8347, 0x8348, 0x832C, 0x82A0, 0x8363
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379, 0x837A
    .hword 0x8329, 0x832A, 0x8361, 0x8362, 0x8362, 0x8364, 0x832B, 0x832C
    .hword 0x8363, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8379
    .hword 0x837A, 0x8345, 0x837B, 0x837C, 0x837C, 0x837C, 0x837C, 0x837E
    .hword 0x8348, 0x837D, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF
    .align 2, 0
    .global gMothersHillHotSpringWinterAnimationFrames
gMothersHillHotSpringWinterAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_023_frame_1 - .LFarmHouseTilePatchResource_023_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_023_frames_end - .LFarmHouseTilePatchResource_023_frame_0) / (.LFarmHouseTilePatchResource_023_frame_1 - .LFarmHouseTilePatchResource_023_frame_0)
.LFarmHouseTilePatchResource_023_frame_0:
    .incbin "graphics/common/map/mothers_hill_middle_winter/hot_spring_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_023_frame_1:
    .incbin "graphics/common/map/mothers_hill_middle_winter/hot_spring_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_023_frames_end:
    .global gUnk_FieldRenderResource_225
gUnk_FieldRenderResource_225:
    .hword 0x4000, 0x4001
    .hword 0x4002, 0x4003, 0x4004, 0x4005, 0x4006, 0x4007, 0x4008, 0x4009
    .hword 0x400A, 0x400B, 0x400C, 0x400D, 0x400E, 0x400F
    .global gUnk_FieldRenderResource_226
gUnk_FieldRenderResource_226:
    .hword 0x4394, 0x4395
    .hword 0x4396, 0x4397, 0x4398, 0x4399, 0x439A, 0x439B, 0x439C, 0x439D
    .hword 0x439E, 0x439F, 0x43A0, 0x43A1, 0x43A2, 0x43A3
    .global gMothersHillMiddleWinterLargeStoneTilemap
gMothersHillMiddleWinterLargeStoneTilemap:
    .incbin "graphics/common/map/mothers_hill_middle_winter/large_stone_tilemap.map"
    .global gMothersHillWaterSurfaceWinterAnimationFrames
gMothersHillWaterSurfaceWinterAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_021_frame_1 - .LFarmHouseTilePatchResource_021_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_021_frames_end - .LFarmHouseTilePatchResource_021_frame_0) / (.LFarmHouseTilePatchResource_021_frame_1 - .LFarmHouseTilePatchResource_021_frame_0)
.LFarmHouseTilePatchResource_021_frame_0:
    .incbin "graphics/common/map/mothers_hill_middle_winter/water_surface_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_021_frame_1:
    .incbin "graphics/common/map/mothers_hill_middle_winter/water_surface_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_021_frames_end:
    .global gMothersHillWaterfallWinterAnimationFrames
gMothersHillWaterfallWinterAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_022_frame_1 - .LFarmHouseTilePatchResource_022_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_022_frames_end - .LFarmHouseTilePatchResource_022_frame_0) / (.LFarmHouseTilePatchResource_022_frame_1 - .LFarmHouseTilePatchResource_022_frame_0)
.LFarmHouseTilePatchResource_022_frame_0:
    .incbin "graphics/common/map/mothers_hill_middle_winter/waterfall_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_022_frame_1:
    .incbin "graphics/common/map/mothers_hill_middle_winter/waterfall_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_022_frames_end:
    .global gMothersHillMiddleWinterStumpTilemap
gMothersHillMiddleWinterStumpTilemap:
    @ BG tilemap: 4 columns x 4 rows, u16 entries.
    .incbin "graphics/common/map/mothers_hill_middle_winter/stump_tilemap.map"
    .global gUnk_FieldRenderResource_134
gUnk_FieldRenderResource_134:
    @ BG tilemap: 22 columns x 36 rows, u16 entries.
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x1059, 0x3824
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1059, 0x381E
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x1058, 0x1059, 0x3818
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1002, 0x1059, 0x3818
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1059, 0x1859, 0x3018
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x105A, 0x1859, 0x301E
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x1C66, 0x1C65, 0x1864, 0x1865, 0x1866
    .hword 0x1002, 0x105A, 0x1002, 0x1058, 0x1059, 0x3024
    .hword 0x1058, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1C62, 0x1C61, 0x185F, 0x1861, 0x1862
    .hword 0x1059, 0x1058, 0x1059, 0x1002, 0x1059, 0x3024
    .hword 0x1002, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1462, 0x1461, 0x105F, 0x1061, 0x1062
    .hword 0x105A, 0x1002, 0x105A, 0x1059, 0x1859, 0x3824
    .hword 0x1059, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1466, 0x1465, 0x1064, 0x1065, 0x1066
    .hword 0x1058, 0x1059, 0x1058, 0x105A, 0x1058, 0x381E
    .hword 0x105A, 0x1082, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x1058, 0x1002, 0x3818
    .hword 0x1058, 0x105B, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x105F, 0x105F, 0x105F, 0x105F
    .hword 0x1059, 0x1058, 0x1059, 0x1002, 0x1059, 0x3818
    .hword 0x1002, 0x1082, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105F, 0x105F, 0x105F, 0x105F
    .hword 0x105A, 0x1002, 0x105A, 0x1059, 0x105A, 0x3018
    .hword 0x224A, 0x1082, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x1058, 0x301E
    .hword 0x2261, 0x105B, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F
    .hword 0x105F, 0x105F, 0x105D, 0x105D, 0x1002, 0x3024
    .hword 0x2277, 0x1082, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105D
    .hword 0x105D, 0x105D, 0x1059, 0x1058, 0x1059, 0x3024
    .hword 0x224A, 0x105B, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x3024
    .hword 0x2261, 0x1082, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3024
    .hword 0x224A, 0x1082, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x3003, 0x381E
    .hword 0x105D, 0x105E, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3000, 0x1001
    .hword 0x1002, 0x3003, 0x3004, 0x3005, 0x3009, 0x300A
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x3006, 0x3007
    .hword 0x3008, 0x3009, 0x300A, 0x300B, 0x300F, 0x3010
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x300C, 0x300D
    .hword 0x300E, 0x300F, 0x3010, 0x3011, 0x3016, 0x3016
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x3012, 0x3013
    .hword 0x3014, 0x3015, 0x3016, 0x3017, 0x301C, 0x301C
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3018, 0x3019
    .hword 0x301A, 0x301B, 0x301C, 0x301D, 0x3029, 0x3023
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x301E, 0x301F
    .hword 0x3020, 0x3021, 0x3022, 0x3023, 0x3023, 0x3029
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x3024, 0x3025
    .hword 0x3026, 0x3027, 0x3028, 0x3029, 0x3029, 0x3023
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105A, 0x1002, 0x105A
    .hword 0x1C66, 0x1C65, 0x1864, 0x1865, 0x1866, 0x105A, 0x3024, 0x3025
    .hword 0x3026, 0x3027, 0x3028, 0x3029, 0x3023, 0x3029
    .hword 0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x1058, 0x1059, 0x1058
    .hword 0x1C62, 0x1C61, 0x185F, 0x1861, 0x1862, 0x1058, 0x3824, 0x3825
    .hword 0x3826, 0x3827, 0x3828, 0x3829, 0x3029, 0x3023
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002
    .hword 0x1462, 0x1461, 0x105F, 0x1061, 0x1062, 0x1859, 0x381E, 0x381F
    .hword 0x3820, 0x3821, 0x3822, 0x3823, 0x3023, 0x3029
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059
    .hword 0x1466, 0x1465, 0x1064, 0x1065, 0x1066, 0x1059, 0x3818, 0x3819
    .hword 0x381A, 0x381B, 0x3023, 0x3023, 0x3029, 0x3023
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x3824, 0x3825, 0x3826
    .hword 0x3827, 0x3828, 0x3829, 0x3023, 0x3023, 0x3029
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x381E, 0x381F, 0x3820
    .hword 0x3821, 0x3822, 0x3023, 0x3029, 0x3029, 0x3023
    .hword 0x105A, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1002
    .hword 0x105A, 0x1002, 0x105A, 0x1002, 0x105A, 0x3818, 0x3819, 0x381A
    .hword 0x381B, 0x3829, 0x3029, 0x3023, 0x3023, 0x3029
    .hword 0x1058, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105D, 0x1059
    .hword 0x1058, 0x1059, 0x1058, 0x1059, 0x1058, 0x3018, 0x3019, 0x301A
    .hword 0x301B, 0x3829, 0x3023, 0x3029, 0x3029, 0x3023
    .hword 0x1002, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1002, 0x105A
    .hword 0x1002, 0x105A, 0x1002, 0x105A, 0x1002, 0x3018, 0x3019, 0x301A
    .hword 0x301B, 0x3023, 0x3029, 0x3023, 0x3023, 0x3029
    .hword 0x1059, 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x1059, 0x1058
    .hword 0x1059, 0x1058, 0x1059, 0x1058, 0x1059, 0x301E, 0x301F, 0x3020
    .hword 0x3021, 0x3022, 0x3023, 0x3029, 0x3029, 0x3023
    .global gUnk_FieldRenderResource_135
gUnk_FieldRenderResource_135:
    @ BG tilemap: 22 columns x 36 rows, u16 entries.
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x519A, 0x5216, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x519B, 0x5230, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x2215, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x222F, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x9159, 0x915A, 0x915B, 0x03FF, 0x03FF
    .hword 0x2247, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x916E, 0x916F, 0x9170, 0x03FF, 0x03FF
    .hword 0x225E, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50EB, 0x50EC, 0x50EC, 0x50EC
    .hword 0x50EC, 0x9187, 0x9188, 0x9189, 0x03FF, 0x03FF
    .hword 0x225E, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5108, 0x5109, 0x5109, 0x5109
    .hword 0x5109, 0x9159, 0x915A, 0x915B, 0x03FF, 0x03FF
    .hword 0x2274, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5108, 0x5109, 0x5109, 0x5109
    .hword 0x5109, 0x916E, 0x916F, 0x9170, 0x03FF, 0x03FF
    .hword 0x224A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x51B1, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x5109
    .hword 0x5109, 0x9187, 0x9188, 0x9189, 0x03FF, 0x03FF
    .hword 0x2261, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x519E, 0x519F, 0x51A0, 0x519F, 0x51A0, 0x519F, 0x51C6, 0x5120
    .hword 0x5120, 0x5121, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x2277, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x51B1, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x51B2, 0x55B1, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x224A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x519E, 0x519F, 0x51A0, 0x519F, 0x51A0, 0x519F, 0x559E, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x2261, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x51B1, 0x51B2, 0x51B3, 0x51B2, 0x51B3, 0x51B2, 0x55B1, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x224A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x59C3, 0x59C4, 0x59C3, 0x59C4, 0x59C3, 0x59C4, 0x599C, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x519C, 0x519D, 0x519C, 0x519D, 0x599C, 0x599D, 0x519C, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x51B0, 0x51AF, 0x03FF
    .hword 0x03FF, 0x519A, 0x5216, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x599C, 0x51C4, 0x51C3, 0x51C4, 0x51C3, 0x51C4, 0x51C3, 0x03FF
    .hword 0x03FF, 0x519B, 0x5230, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x9159, 0x915A, 0x915B, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x916E, 0x916F, 0x9170, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x9187, 0x9188, 0x9189, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x9159, 0x915A, 0x915B, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x50EB, 0x50EC, 0x50EC, 0x916E, 0x916F, 0x9170, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x5108, 0x5109, 0x5109, 0x9187, 0x9188, 0x9189, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x5108, 0x5109, 0x5109, 0x5109, 0x510A, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x5108, 0x5109, 0x5109, 0x5109, 0x510A, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x511F, 0x5120, 0x5120, 0x5120, 0x5121, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .global gUnk_FieldRenderResource_136
gUnk_FieldRenderResource_136:
    @ BG tilemap: 22 columns x 36 rows, u16 entries.
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x528C, 0x528D, 0x528E, 0x528F, 0x5290, 0x52B8
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x5298, 0x5299, 0x529A, 0x529B, 0x529C, 0x529D
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x52A6, 0x52A7, 0x52A8, 0x52A9, 0x52AA, 0x52AB
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x52B6, 0x52B7, 0x5095, 0x5096, 0x5097, 0x5098
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x50A5, 0x50A6, 0x50A7, 0x50A8, 0x50A9, 0x50AA
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x528C
    .hword 0x528D, 0x528E, 0x528F, 0x5290, 0x52B8, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5298
    .hword 0x5299, 0x529A, 0x529B, 0x529C, 0x529D, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x52A6
    .hword 0x52A7, 0x52A8, 0x52A9, 0x52AA, 0x52AB, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x52B6
    .hword 0x52B7, 0x5095, 0x5096, 0x5097, 0x5098, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50A5
    .hword 0x50A6, 0x50A7, 0x50A8, 0x50A9, 0x50AA, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .global gUnk_FieldRenderResource_128
gUnk_FieldRenderResource_128:
    @ BG tilemap: 17 columns x 20 rows, u16 entries.
    .hword 0x1058, 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x3829, 0x3029
    .hword 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x1859, 0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x3823, 0x3023
    .hword 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x1059, 0x3818, 0x3819, 0x381A, 0x381B, 0x3023, 0x3023, 0x3029
    .hword 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x5291, 0x5286, 0x5287
    .hword 0x5286, 0x5282, 0x5289, 0x528A, 0x5289, 0x528A, 0x5297, 0x3023
    .hword 0x3029
    .hword 0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x5291, 0x5286, 0x5287
    .hword 0x5292, 0x5288, 0x52B5, 0x5296, 0x5289, 0x528A, 0x5297, 0x80B4
    .hword 0x3023
    .hword 0x3818, 0x3819, 0x381A, 0x381B, 0x3829, 0x5291, 0x5292, 0x5293
    .hword 0x803D, 0x803E, 0x803F, 0x5294, 0x5295, 0x5296, 0x5297, 0x80FE
    .hword 0x3029
    .hword 0x3018, 0x3019, 0x301A, 0x301B, 0x3829, 0x529F, 0x52A0, 0x52A1
    .hword 0x8040, 0x8041, 0x8042, 0x92A2, 0x92A3, 0x52A4, 0x52A5, 0x80CB
    .hword 0x3023
    .hword 0x3018, 0x3019, 0x301A, 0x301B, 0x3023, 0x80DF, 0x52B0, 0x52B1
    .hword 0x8043, 0x8044, 0x8045, 0x92B2, 0x92B3, 0x52B4, 0x80D5, 0x80E2
    .hword 0x3029
    .hword 0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x80FB, 0x50A0, 0x50A1
    .hword 0x8046, 0x8047, 0x8048, 0x50A2, 0x50A3, 0x50A4, 0x80EF, 0x80FE
    .hword 0x3023
    .hword 0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x80C8, 0x80C0, 0x80D2
    .hword 0x80D2, 0x80D3, 0x80D2, 0x80D3, 0x80D2, 0x80D3, 0x80C1, 0x80CB
    .hword 0x3029
    .hword 0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x80DF, 0x80E0, 0x80E0
    .hword 0x80E1, 0x80E0, 0x80E0, 0x80E1, 0x80E0, 0x80E0, 0x80E1, 0x80E2
    .hword 0x3023
    .hword 0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x80FB, 0x80FC, 0x80FC
    .hword 0x80FD, 0x80FC, 0x80FC, 0x80FD, 0x80FC, 0x80FC, 0x80FD, 0x80FE
    .hword 0x3029
    .hword 0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x3029, 0x3023, 0x3023
    .hword 0x3029, 0x3023, 0x3029, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x318E, 0x318F, 0x358F
    .hword 0x318F, 0x358F, 0x318F, 0x358F, 0x318F, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x31A4, 0x31A4, 0x31A4
    .hword 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x381E, 0x3825, 0x3826, 0x3827, 0x3828, 0x3023, 0x3029, 0x3029
    .hword 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x3818, 0x381F, 0x3820, 0x3821, 0x3822, 0x3029, 0x3023, 0x3023
    .hword 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x3023, 0x3029, 0x3029
    .hword 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x3818, 0x3819, 0x302F, 0x3030, 0x318F, 0x358F, 0x318F, 0x358F
    .hword 0x318F, 0x358F, 0x318F, 0x358F, 0x318F, 0x358F, 0x318F, 0x358F
    .hword 0x3029
    .hword 0x3018, 0x3019, 0x3032, 0x3033, 0x31A4, 0x31A4, 0x31A4, 0x31A4
    .hword 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4, 0x31A4
    .hword 0x3023
    .global gUnk_FieldRenderResource_129
gUnk_FieldRenderResource_129:
    @ BG tilemap: 17 columns x 20 rows, u16 entries.
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x5280, 0x52AF, 0x5283, 0x5284, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5280, 0x5281
    .hword 0x5286, 0x5282, 0x5289, 0x528A, 0x5283, 0x5284, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5285, 0x5286, 0x5287
    .hword 0x5286, 0x5282, 0x5289, 0x528A, 0x5289, 0x528A, 0x528B, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6171, 0x6172, 0x6173, 0x6174
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6171, 0x6172, 0x6173, 0x6174
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x618A, 0x618B, 0x618C, 0x618D
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x618A, 0x618B, 0x618C, 0x618D
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61A1, 0x61A2, 0x61A3
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61A1, 0x61A2, 0x61A3
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61B4, 0x61B5, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x61B4, 0x61B5, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x8112, 0x8113, 0x8114
    .hword 0x8113, 0x8114, 0x8113, 0x8114, 0x8115, 0x80C9, 0x80CA, 0x80CB
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x817D, 0x817B, 0x817D
    .hword 0x817B, 0x817D, 0x817B, 0x817D, 0x80DF, 0x80E0, 0x80E1, 0x80E2
    .hword 0x03FF
    .hword 0x8129, 0x812B, 0x812C, 0x812D, 0x812B, 0x812C, 0x812D, 0x812B
    .hword 0x812C, 0x812D, 0x812B, 0x812C, 0x80BC, 0x80BD, 0x80BE, 0x80BF
    .hword 0x03FF
    .hword 0x813A, 0x813C, 0x813D, 0x813E, 0x813C, 0x813D, 0x813E, 0x813C
    .hword 0x813D, 0x813E, 0x813C, 0x813D, 0x813E, 0x813C, 0x813D, 0x813B
    .hword 0x03FF
    .hword 0x814E, 0x8150, 0x8151, 0x8152, 0x8150, 0x8151, 0x8152, 0x8150
    .hword 0x8151, 0x8152, 0x8150, 0x8151, 0x8152, 0x8150, 0x8151, 0x814F
    .hword 0x03FF
    .hword 0x8164, 0x8166, 0x8167, 0x8168, 0x8166, 0x8167, 0x8168, 0x8166
    .hword 0x8167, 0x8168, 0x8166, 0x8167, 0x8168, 0x8166, 0x8167, 0x8165
    .hword 0x03FF
    .hword 0x817A, 0x817B, 0x817D, 0x817B, 0x817D, 0x817B, 0x817D, 0x817B
    .hword 0x817D, 0x817B, 0x817D, 0x817B, 0x817D, 0x817B, 0x817D, 0x817C
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .global gUnk_FieldRenderResource_139
gUnk_FieldRenderResource_139:
    @ BG tilemap: 6 columns x 4 rows, u16 entries.
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105B
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105B
    .hword 0x105F, 0x105F, 0x105F, 0x105F, 0x105F, 0x105B
    .hword 0x105D, 0x105D, 0x105D, 0x105D, 0x105D, 0x105E
    .global gUnk_FieldRenderResource_140
gUnk_FieldRenderResource_140:
    @ BG tilemap: 6 columns x 4 rows, u16 entries.
    .hword 0x9049, 0x904A, 0x904A, 0x904A, 0x504B, 0x03FF
    .hword 0x904C, 0x904D, 0x904D, 0x904D, 0x504E, 0x03FF
    .hword 0x504F, 0x5050, 0x5050, 0x5050, 0x5051, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .global gMineralBeachSurfAnimationFrames
gMineralBeachSurfAnimationFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_024_frame_1 - .Lfarm_house_tile_patch_024_frames) / 32
    .hword (.Lfarm_house_tile_patch_024_frames_end - .Lfarm_house_tile_patch_024_frames) / (.LFarmHouseTilePatchResource_024_frame_1 - .Lfarm_house_tile_patch_024_frames)
.Lfarm_house_tile_patch_024_frames:
    .incbin "graphics/common/map/mineral_beach/surf_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_024_frame_1:
    .incbin "graphics/common/map/mineral_beach/surf_animation_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_024_frames_end:
    .global gUnk_FieldRenderResource_132
gUnk_FieldRenderResource_132:
    @ BG tilemap: 17 columns x 20 rows, u16 entries.
    .hword 0x1002, 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x3829, 0x3029
    .hword 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x10D5, 0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x3823, 0x3023
    .hword 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x10C7, 0x3818, 0x3819, 0x381A, 0x381B, 0x3023, 0x3023, 0x3029
    .hword 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x505B, 0x5057, 0x5057
    .hword 0x5057, 0x5052, 0x5059, 0x5059, 0x5059, 0x5059, 0x5059, 0x3023
    .hword 0x3029
    .hword 0x381E, 0x381F, 0x3820, 0x3821, 0x3822, 0x505B, 0x5057, 0x5057
    .hword 0x505C, 0x5058, 0x5073, 0x5060, 0x5059, 0x5059, 0x5059, 0x808A
    .hword 0x3023
    .hword 0x3018, 0x3019, 0x381A, 0x381B, 0x3829, 0x505B, 0x505C, 0x505D
    .hword 0x803D, 0x803E, 0x803F, 0x505E, 0x505F, 0x5060, 0x5059, 0x80AE
    .hword 0x3029
    .hword 0x3018, 0x3019, 0x301A, 0x301B, 0x3829, 0x5062, 0x5063, 0x5064
    .hword 0x8040, 0x8041, 0x8042, 0x9065, 0x9066, 0x5067, 0x5068, 0x8095
    .hword 0x3023
    .hword 0x3018, 0x3019, 0x301A, 0x301B, 0x3023, 0x8094, 0x506E, 0x506F
    .hword 0x8043, 0x8044, 0x8045, 0x9070, 0x9071, 0x8072, 0x113E, 0x80A0
    .hword 0x3029
    .hword 0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x809F, 0x507B, 0x507C
    .hword 0x8046, 0x8047, 0x8048, 0x507D, 0x507E, 0x507F, 0x113E, 0x80AE
    .hword 0x3023
    .hword 0x301E, 0x301F, 0x3020, 0x3021, 0x3022, 0x8094, 0x113F, 0x1154
    .hword 0x1154, 0x1154, 0x1154, 0x1154, 0x1154, 0x1152, 0x1153, 0x8095
    .hword 0x3029
    .hword 0x301E, 0x301F, 0x3026, 0x3027, 0x3028, 0x809F, 0x8057, 0x8057
    .hword 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x80A0
    .hword 0x3023
    .hword 0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x80AD, 0x8057, 0x8057
    .hword 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x80AE
    .hword 0x3029
    .hword 0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x3029, 0x3023, 0x3023
    .hword 0x3029, 0x3023, 0x3029, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x3024, 0x3025, 0x3026, 0x3027, 0x3028, 0x311D, 0x311E, 0x351E
    .hword 0x311E, 0x351E, 0x311E, 0x351E, 0x311E, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x3824, 0x3825, 0x3826, 0x3827, 0x3828, 0x3130, 0x3131, 0x3134
    .hword 0x3131, 0x3134, 0x3131, 0x3134, 0x3131, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x381E, 0x3825, 0x3826, 0x3827, 0x3828, 0x3023, 0x3029, 0x3029
    .hword 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029
    .hword 0x3023
    .hword 0x3818, 0x381F, 0x3820, 0x3821, 0x3822, 0x3029, 0x3023, 0x3023
    .hword 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023
    .hword 0x3029
    .hword 0x3818, 0x381F, 0x3820, 0x3821, 0x3822, 0x3029, 0x3023, 0x3023
    .hword 0x3029, 0x3029, 0x3023, 0x3023, 0x3029, 0x3029, 0x3023, 0x3023
    .hword 0x3023
    .hword 0x381E, 0x3019, 0x302F, 0x3030, 0x311E, 0x351E, 0x311E, 0x351E
    .hword 0x311E, 0x351E, 0x311E, 0x351E, 0x311E, 0x351E, 0x311E, 0x351E
    .hword 0x3029
    .hword 0x3018, 0x3019, 0x3032, 0x3033, 0x3130, 0x3130, 0x3130, 0x3130
    .hword 0x3130, 0x3130, 0x3130, 0x3130, 0x3130, 0x3130, 0x3130, 0x3130
    .hword 0x3029
    .global gUnk_FieldRenderResource_133
gUnk_FieldRenderResource_133:
    @ BG tilemap: 17 columns x 20 rows, u16 entries.
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x53FF, 0x504F
    .hword 0x5050, 0x506D, 0x5053, 0x5054, 0x5055, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x504F, 0x5050, 0x5051
    .hword 0x5057, 0x5052, 0x5059, 0x5059, 0x5053, 0x5054, 0x5055, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5056, 0x5057, 0x5057
    .hword 0x5057, 0x5052, 0x5059, 0x5059, 0x5059, 0x5059, 0x505A, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x505B, 0x5057, 0x5057
    .hword 0x5057, 0x5052, 0x5059, 0x5059, 0x5059, 0x5059, 0x5059, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50F2, 0x50F3, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x50F2, 0x50F3, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5105, 0x5106, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5105, 0x5106, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x511B, 0x511C, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x511B, 0x511C, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x80BD, 0x80F9, 0x80FA
    .hword 0x80F9, 0x80FA, 0x80F9, 0x80FA, 0x80BE, 0x8057, 0x8057, 0x8095
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x810F, 0x810D, 0x810F
    .hword 0x810D, 0x810F, 0x810D, 0x810F, 0x809F, 0x8057, 0x8057, 0x80A0
    .hword 0x03FF
    .hword 0x80CA, 0x80CD, 0x80CB, 0x80CD, 0x80CB, 0x80CC, 0x80CD, 0x80CB
    .hword 0x80CC, 0x80CD, 0x80CB, 0x80CC, 0x80CD, 0x8057, 0x8057, 0x8095
    .hword 0x03FF
    .hword 0x80DB, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057
    .hword 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8095
    .hword 0x03FF
    .hword 0x80E9, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057
    .hword 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x8057, 0x80A0
    .hword 0x03FF
    .hword 0x80F6, 0x80FA, 0x80F8, 0x80FA, 0x80F8, 0x80F9, 0x80FA, 0x80F8
    .hword 0x80F9, 0x80FA, 0x80F8, 0x80F9, 0x80FA, 0x80F8, 0x80F9, 0x80F7
    .hword 0x03FF
    .hword 0x810C, 0x810D, 0x810F, 0x810D, 0x810F, 0x810D, 0x810F, 0x810D
    .hword 0x810F, 0x810D, 0x810F, 0x810D, 0x810F, 0x810D, 0x810F, 0x810E
    .hword 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF
    .global gMineralBeachSurfWinterAnimationFrames
gMineralBeachSurfWinterAnimationFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_026_frame_1 - .Lfarm_house_tile_patch_026_frames) / 32
    .hword (.Lfarm_house_tile_patch_026_frames_end - .Lfarm_house_tile_patch_026_frames) / (.LFarmHouseTilePatchResource_026_frame_1 - .Lfarm_house_tile_patch_026_frames)
.Lfarm_house_tile_patch_026_frames:
    .incbin "graphics/common/map/mineral_beach_winter/surf_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_026_frame_1:
    .incbin "graphics/common/map/mineral_beach_winter/surf_animation_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_026_frames_end:
    .global gIndoorShipmentBoxDepositFrames
gIndoorShipmentBoxDepositFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_013_frame_1 - .Lfarm_house_tile_patch_013_frames) / 32
    .hword (.Lfarm_house_tile_patch_013_frames_end - .Lfarm_house_tile_patch_013_frames) / (.LFarmHouseTilePatchResource_013_frame_1 - .Lfarm_house_tile_patch_013_frames)
.Lfarm_house_tile_patch_013_frames:
    .incbin "graphics/common/map/farmhouse/indoor_shipment_box_deposit_frame_00.4bpp"
.LFarmHouseTilePatchResource_013_frame_1:
    .incbin "graphics/common/map/farmhouse/indoor_shipment_box_deposit_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_013_frames_end:
    .global gChurchSideWallAnimationFrames
gChurchSideWallAnimationFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_025_frame_1 - .Lfarm_house_tile_patch_025_frames) / 32
    .hword (.Lfarm_house_tile_patch_025_frames_end - .Lfarm_house_tile_patch_025_frames) / (.LFarmHouseTilePatchResource_025_frame_1 - .Lfarm_house_tile_patch_025_frames)
.Lfarm_house_tile_patch_025_frames:
    .incbin "graphics/common/map/church/church_side_wall_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_025_frame_1:
    .incbin "graphics/common/map/church/church_side_wall_animation_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_025_frames_end:
    .global gUnk_FieldRenderResource_211
gUnk_FieldRenderResource_211:
    @ BG tilemap: 3 columns x 5 rows, u16 entries.
    .hword 0xB000, 0xB001, 0xB002
    .hword 0xB003, 0xB004, 0xB005
    .hword 0xB006, 0xB007, 0xB008
    .hword 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_214
gUnk_FieldRenderResource_214:
    @ BG tilemap: 3 columns x 5 rows, u16 entries.
    .hword 0xB020, 0xB021, 0xB022
    .hword 0xB023, 0xB3FF, 0xB024
    .hword 0xB025, 0xB3FF, 0xB026
    .hword 0xB027, 0xB3FF, 0xB028
    .hword 0xB029, 0xB02A, 0xB02B
    .align 2, 0
    .global gUnk_FieldRenderResource_207
gUnk_FieldRenderResource_207:
    @ BG tilemap: 3 columns x 5 rows, u16 entries.
    .hword 0xB000, 0xB001, 0xB002
    .hword 0xB003, 0xB004, 0xB005
    .hword 0xB006, 0xB007, 0xB008
    .hword 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_210
gUnk_FieldRenderResource_210:
    @ BG tilemap: 3 columns x 5 rows, u16 entries.
    .hword 0xB020, 0xB021, 0xB022
    .hword 0xB023, 0xB3FF, 0xB024
    .hword 0xB025, 0xB3FF, 0xB026
    .hword 0xB027, 0xB3FF, 0xB028
    .hword 0xB029, 0xB02A, 0xB02B
    .align 2, 0
    .global gUnk_FarmHouseTilePatchResource_002
gUnk_FarmHouseTilePatchResource_002:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_002_frame_1 - .Lfarm_house_tile_patch_002_frames) / 32
    .hword (.Lfarm_house_tile_patch_002_frames_end - .Lfarm_house_tile_patch_002_frames) / (.LFarmHouseTilePatchResource_002_frame_1 - .Lfarm_house_tile_patch_002_frames)
.Lfarm_house_tile_patch_002_frames:
    .incbin "graphics/common/map/farm/doghouse_style_frame_00.4bpp"
.LFarmHouseTilePatchResource_002_frame_1:
    .incbin "graphics/common/map/farm/doghouse_style_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_002_frames_end:
    .global gCoopLevel1PatchTilemapLayer0
gCoopLevel1PatchTilemapLayer0:
    @ BG tilemap: 17 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop_upgrade_1/patch_tilemap_layer_0.map"
    .global gCoopLevel1PatchTilemapLayer1
gCoopLevel1PatchTilemapLayer1:
    @ BG tilemap: 17 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop_upgrade_1/patch_tilemap_layer_1.map"
    .global gCoopLevel1PatchTilemapLayer2
gCoopLevel1PatchTilemapLayer2:
    @ BG tilemap: 17 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop_upgrade_1/patch_tilemap_layer_2.map"
    .global gCoopLevel0PatchTilemapLayer0
gCoopLevel0PatchTilemapLayer0:
    @ BG tilemap: 9 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop/patch_tilemap_layer_0.map"
    .global gCoopLevel0PatchTilemapLayer1
gCoopLevel0PatchTilemapLayer1:
    @ BG tilemap: 9 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop/patch_tilemap_layer_1.map"
    .global gCoopLevel0PatchTilemapLayer2
gCoopLevel0PatchTilemapLayer2:
    @ BG tilemap: 9 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop/patch_tilemap_layer_2.map"
    .global gFarmHouseLevel2PatchTilemapLayer0
gFarmHouseLevel2PatchTilemapLayer0:
    @ BG tilemap: 24 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_2/patch_tilemap_layer_0.map"
    .global gFarmHouseLevel2PatchTilemapLayer1
gFarmHouseLevel2PatchTilemapLayer1:
    @ BG tilemap: 24 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_2/patch_tilemap_layer_1.map"
    .global gFarmHouseLevel1PatchTilemapLayer0
gFarmHouseLevel1PatchTilemapLayer0:
    @ BG tilemap: 16 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_1/patch_tilemap_layer_0.map"
    .global gFarmHouseLevel1PatchTilemapLayer1
gFarmHouseLevel1PatchTilemapLayer1:
    @ BG tilemap: 16 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_1/patch_tilemap_layer_1.map"
    .global gFarmHouseLevel0PatchTilemapLayer0
gFarmHouseLevel0PatchTilemapLayer0:
    @ BG tilemap: 8 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse/patch_tilemap_layer_0.map"
    .global gFarmHouseLevel0PatchTilemapLayer1
gFarmHouseLevel0PatchTilemapLayer1:
    @ BG tilemap: 8 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse/patch_tilemap_layer_1.map"
    .global gUnk_FarmHouseTilePatchResource_000
gUnk_FarmHouseTilePatchResource_000:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_000_frame_1 - .Lfarm_house_tile_patch_000_frames) / 32
    .hword (.Lfarm_house_tile_patch_000_frames_end - .Lfarm_house_tile_patch_000_frames) / (.LFarmHouseTilePatchResource_000_frame_1 - .Lfarm_house_tile_patch_000_frames)
.Lfarm_house_tile_patch_000_frames:
    .incbin "graphics/common/map/farm/mailbox_style_frame_00.4bpp"
.LFarmHouseTilePatchResource_000_frame_1:
    .incbin "graphics/common/map/farm/mailbox_style_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_000_frames_end:
    .global gFarmRiverAnimationFrames
gFarmRiverAnimationFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_007_frame_1 - .Lfarm_house_tile_patch_007_frames) / 32
    .hword (.Lfarm_house_tile_patch_007_frames_end - .Lfarm_house_tile_patch_007_frames) / (.LFarmHouseTilePatchResource_007_frame_1 - .Lfarm_house_tile_patch_007_frames)
.Lfarm_house_tile_patch_007_frames:
    .incbin "graphics/common/map/farm/river_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_007_frame_1:
    .incbin "graphics/common/map/farm/river_animation_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_007_frames_end:
    .global gBarnLevel1PatchTilemapLayer0
gBarnLevel1PatchTilemapLayer0:
    @ BG tilemap: 22 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/barn_upgrade_1/patch_tilemap_layer_0.map"
    .global gBarnLevel1PatchTilemapLayer1
gBarnLevel1PatchTilemapLayer1:
    @ BG tilemap: 22 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/barn_upgrade_1/patch_tilemap_layer_1.map"
    .global gBarnLevel0PatchTilemapLayer0
gBarnLevel0PatchTilemapLayer0:
    @ BG tilemap: 12 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/barn/patch_tilemap_layer_0.map"
    .global gBarnLevel0PatchTilemapLayer1
gBarnLevel0PatchTilemapLayer1:
    @ BG tilemap: 12 columns x 14 rows, u16 entries.
    .incbin "graphics/common/map/barn/patch_tilemap_layer_1.map"
    .global gFarmShipmentBoxDepositFrames
gFarmShipmentBoxDepositFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_011_frame_1 - .Lfarm_house_tile_patch_011_frames) / 32
    .hword (.Lfarm_house_tile_patch_011_frames_end - .Lfarm_house_tile_patch_011_frames) / (.LFarmHouseTilePatchResource_011_frame_1 - .Lfarm_house_tile_patch_011_frames)
.Lfarm_house_tile_patch_011_frames:
    .incbin "graphics/common/map/farm/shipment_box_deposit_frame_00.4bpp"
.LFarmHouseTilePatchResource_011_frame_1:
    .incbin "graphics/common/map/farm/shipment_box_deposit_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_011_frames_end:
    .global gFarmWestRiverbankAnimationFrames
gFarmWestRiverbankAnimationFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_009_frame_1 - .Lfarm_house_tile_patch_009_frames) / 32
    .hword (.Lfarm_house_tile_patch_009_frames_end - .Lfarm_house_tile_patch_009_frames) / (.LFarmHouseTilePatchResource_009_frame_1 - .Lfarm_house_tile_patch_009_frames)
.Lfarm_house_tile_patch_009_frames:
    .incbin "graphics/common/map/farm/west_riverbank_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_009_frame_1:
    .incbin "graphics/common/map/farm/west_riverbank_animation_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_009_frames_end:
    .global gUnk_FarmHouseTilePatchResource_004
gUnk_FarmHouseTilePatchResource_004:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_004_frame_1 - .Lfarm_house_tile_patch_004_frames) / 32
    .hword (.Lfarm_house_tile_patch_004_frames_end - .Lfarm_house_tile_patch_004_frames) / (.LFarmHouseTilePatchResource_004_frame_1 - .Lfarm_house_tile_patch_004_frames)
.Lfarm_house_tile_patch_004_frames:
    .incbin "graphics/common/map/farm/house_window_style_frame_00.4bpp"
.LFarmHouseTilePatchResource_004_frame_1:
    .incbin "graphics/common/map/farm/house_window_style_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_004_frames_end:
    .global gUnk_FarmHouseTilePatchResource_003
gUnk_FarmHouseTilePatchResource_003:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_003_frame_1 - .Lfarm_house_tile_patch_003_frames) / 32
    .hword (.Lfarm_house_tile_patch_003_frames_end - .Lfarm_house_tile_patch_003_frames) / (.LFarmHouseTilePatchResource_003_frame_1 - .Lfarm_house_tile_patch_003_frames)
.Lfarm_house_tile_patch_003_frames:
    .incbin "graphics/common/map/farm_winter/doghouse_style_frame_00.4bpp"
.LFarmHouseTilePatchResource_003_frame_1:
    .incbin "graphics/common/map/farm_winter/doghouse_style_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_003_frames_end:
    .global gCoopLevel1WinterPatchTilemapLayer0
gCoopLevel1WinterPatchTilemapLayer0:
    @ BG tilemap: 17 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop_upgrade_1/winter_patch_tilemap_layer_0.map"
    .align 2, 0
    .global gCoopLevel1WinterPatchTilemapLayer1
gCoopLevel1WinterPatchTilemapLayer1:
    @ BG tilemap: 17 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop_upgrade_1/winter_patch_tilemap_layer_1.map"
    .align 2, 0
    .global gCoopLevel1WinterPatchTilemapLayer2
gCoopLevel1WinterPatchTilemapLayer2:
    @ BG tilemap: 17 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop_upgrade_1/winter_patch_tilemap_layer_2.map"
    .align 2, 0
    .global gCoopLevel0WinterPatchTilemapLayer0
gCoopLevel0WinterPatchTilemapLayer0:
    @ BG tilemap: 9 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop/winter_patch_tilemap_layer_0.map"
    .align 2, 0
    .global gCoopLevel0WinterPatchTilemapLayer1
gCoopLevel0WinterPatchTilemapLayer1:
    @ BG tilemap: 9 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop/winter_patch_tilemap_layer_1.map"
    .align 2, 0
    .global gCoopLevel0WinterPatchTilemapLayer2
gCoopLevel0WinterPatchTilemapLayer2:
    @ BG tilemap: 9 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/chicken_coop/winter_patch_tilemap_layer_2.map"
    .align 2, 0
    .global gFarmHouseLevel2WinterPatchTilemapLayer0
gFarmHouseLevel2WinterPatchTilemapLayer0:
    @ BG tilemap: 24 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_2/winter_patch_tilemap_layer_0.map"
    .global gFarmHouseLevel2WinterPatchTilemapLayer1
gFarmHouseLevel2WinterPatchTilemapLayer1:
    @ BG tilemap: 24 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_2/winter_patch_tilemap_layer_1.map"
    .global gFarmHouseLevel1WinterPatchTilemapLayer0
gFarmHouseLevel1WinterPatchTilemapLayer0:
    @ BG tilemap: 16 columns x 12 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_1/winter_patch_tilemap_layer_0.map"
    .global gFarmHouseLevel1WinterPatchTilemapLayer1
gFarmHouseLevel1WinterPatchTilemapLayer1:
    @ BG tilemap: 16 columns x 12 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse_upgrade_1/winter_patch_tilemap_layer_1.map"
    .global gFarmHouseLevel0WinterPatchTilemapLayer0
gFarmHouseLevel0WinterPatchTilemapLayer0:
    @ BG tilemap: 8 columns x 12 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse/winter_patch_tilemap_layer_0.map"
    .global gFarmHouseLevel0WinterPatchTilemapLayer1
gFarmHouseLevel0WinterPatchTilemapLayer1:
    @ BG tilemap: 8 columns x 12 rows, u16 entries.
    .incbin "graphics/common/map/farmhouse/winter_patch_tilemap_layer_1.map"
    .global gUnk_FarmHouseTilePatchResource_001
gUnk_FarmHouseTilePatchResource_001:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_001_frame_1 - .Lfarm_house_tile_patch_001_frames) / 32
    .hword (.Lfarm_house_tile_patch_001_frames_end - .Lfarm_house_tile_patch_001_frames) / (.LFarmHouseTilePatchResource_001_frame_1 - .Lfarm_house_tile_patch_001_frames)
.Lfarm_house_tile_patch_001_frames:
    .incbin "graphics/common/map/farm_winter/mailbox_style_frame_00.4bpp"
.LFarmHouseTilePatchResource_001_frame_1:
    .incbin "graphics/common/map/farm_winter/mailbox_style_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_001_frames_end:
    .global gFarmRiverWinterAnimationFrames
gFarmRiverWinterAnimationFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_008_frame_1 - .Lfarm_house_tile_patch_008_frames) / 32
    .hword (.Lfarm_house_tile_patch_008_frames_end - .Lfarm_house_tile_patch_008_frames) / (.LFarmHouseTilePatchResource_008_frame_1 - .Lfarm_house_tile_patch_008_frames)
.Lfarm_house_tile_patch_008_frames:
    .incbin "graphics/common/map/farm_winter/river_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_008_frame_1:
    .incbin "graphics/common/map/farm_winter/river_animation_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_008_frames_end:
    .global gBarnLevel1WinterPatchTilemapLayer0
gBarnLevel1WinterPatchTilemapLayer0:
    @ BG tilemap: 22 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/barn_upgrade_1/winter_patch_tilemap_layer_0.map"
    .global gBarnLevel1WinterPatchTilemapLayer1
gBarnLevel1WinterPatchTilemapLayer1:
    @ BG tilemap: 22 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/barn_upgrade_1/winter_patch_tilemap_layer_1.map"
    .global gBarnLevel0WinterPatchTilemapLayer0
gBarnLevel0WinterPatchTilemapLayer0:
    @ BG tilemap: 12 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/barn/winter_patch_tilemap_layer_0.map"
    .global gBarnLevel0WinterPatchTilemapLayer1
gBarnLevel0WinterPatchTilemapLayer1:
    @ BG tilemap: 12 columns x 13 rows, u16 entries.
    .incbin "graphics/common/map/barn/winter_patch_tilemap_layer_1.map"
    .global gFarmShipmentBoxDepositWinterFrames
gFarmShipmentBoxDepositWinterFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_012_frame_1 - .Lfarm_house_tile_patch_012_frames) / 32
    .hword (.Lfarm_house_tile_patch_012_frames_end - .Lfarm_house_tile_patch_012_frames) / (.LFarmHouseTilePatchResource_012_frame_1 - .Lfarm_house_tile_patch_012_frames)
.Lfarm_house_tile_patch_012_frames:
    .incbin "graphics/common/map/farm_winter/shipment_box_deposit_frame_00.4bpp"
.LFarmHouseTilePatchResource_012_frame_1:
    .incbin "graphics/common/map/farm_winter/shipment_box_deposit_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_012_frames_end:
    .global gFarmWestRiverbankWinterAnimationFrames
gFarmWestRiverbankWinterAnimationFrames:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_010_frame_1 - .Lfarm_house_tile_patch_010_frames) / 32
    .hword (.Lfarm_house_tile_patch_010_frames_end - .Lfarm_house_tile_patch_010_frames) / (.LFarmHouseTilePatchResource_010_frame_1 - .Lfarm_house_tile_patch_010_frames)
.Lfarm_house_tile_patch_010_frames:
    .incbin "graphics/common/map/farm_winter/west_riverbank_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_010_frame_1:
    .incbin "graphics/common/map/farm_winter/west_riverbank_animation_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_010_frames_end:
    .global gUnk_FarmHouseTilePatchResource_005
gUnk_FarmHouseTilePatchResource_005:
    @ MapTilePatchFrameHeader followed by native 4bpp frame tiles.
    .hword (.LFarmHouseTilePatchResource_005_frame_1 - .Lfarm_house_tile_patch_005_frames) / 32
    .hword (.Lfarm_house_tile_patch_005_frames_end - .Lfarm_house_tile_patch_005_frames) / (.LFarmHouseTilePatchResource_005_frame_1 - .Lfarm_house_tile_patch_005_frames)
.Lfarm_house_tile_patch_005_frames:
    .incbin "graphics/common/map/farm_winter/house_window_style_frame_00.4bpp"
.LFarmHouseTilePatchResource_005_frame_1:
    .incbin "graphics/common/map/farm_winter/house_window_style_frames_01_onward.4bpp"
.Lfarm_house_tile_patch_005_frames_end:
    .global gForestBranchesTilemap
gForestBranchesTilemap:
    .incbin "graphics/common/map/forest/branches_tilemap.map"
    .global gForestSpringDayPalette
gForestSpringDayPalette:
    .incbin "graphics/common/map/forest/spring_day_palette.gbapal"
    .global gForestSpringNightPalette
gForestSpringNightPalette:
    .incbin "graphics/common/map/forest/spring_night_palette.gbapal"
    .global gForestFallDayPalette
gForestFallDayPalette:
    .incbin "graphics/common/map/forest/fall_day_palette.gbapal"
    .global gForestFallNightPalette
gForestFallNightPalette:
    .incbin "graphics/common/map/forest/fall_night_palette.gbapal"
    .global gForestStumpTilemap
gForestStumpTilemap:
    .incbin "graphics/common/map/forest/stump_tilemap.map"
    .global gForestWinterBranchesTilemap
gForestWinterBranchesTilemap:
    .incbin "graphics/common/map/forest_winter/branches_tilemap.map"
    .global gForestWinterStumpTilemap
gForestWinterStumpTilemap:
    .incbin "graphics/common/map/forest_winter/stump_tilemap.map"
    .global gUnk_FieldRenderResource_154
gUnk_FieldRenderResource_154:
    .hword 0xA3C2, 0xA3C3, 0xA3C6, 0xA3C7, 0x03FF, 0x03FF
    .global gUnk_FieldRenderResource_219
gUnk_FieldRenderResource_219:
    .hword 0x6000, 0x6001
    .hword 0x6002, 0x6003, 0x6004, 0x6005, 0x6006, 0x6007, 0x6008, 0x6009
    .hword 0x600A, 0x600B, 0x600C, 0x600D, 0x600E
    .align 2, 0
    .global gUnk_FieldRenderResource_222
gUnk_FieldRenderResource_222:
    .hword 0x600F, 0x6010
    .hword 0x6011, 0x6012, 0x6013, 0x6014, 0x6015, 0x6016, 0x6017, 0x6018
    .hword 0x6019, 0x601A, 0x601B, 0x601C, 0x601D
    .align 2, 0
    .global gUnk_FieldRenderResource_157
gUnk_FieldRenderResource_157:
    .hword 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .global gUnk_FieldRenderResource_151
gUnk_FieldRenderResource_151:
    .hword 0xC3D0, 0xC3D1, 0xC3D6, 0xC3D7
    .hword 0x03FF, 0x03FF
    .global gUnk_FieldRenderResource_166
gUnk_FieldRenderResource_166:
    .hword 0x60A0, 0x73A0, 0x73A1, 0x73A2, 0x03FF, 0x73A0
    .hword 0x73A1, 0x73A2, 0x60A1, 0x60C0, 0x73AC, 0x73AD, 0x73AE, 0x03FF
    .hword 0x73AC, 0x73AD, 0x73AE, 0x60C1, 0x60A0, 0x73AF, 0x73B0, 0x73B1
    .hword 0x03FF, 0x73AF, 0x73B0, 0x73B1, 0x60A1, 0x60E0, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x60E1, 0x6100, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6101
    .align 2, 0
    .global gUnk_FieldRenderResource_160
gUnk_FieldRenderResource_160:
    .hword 0x60A0, 0x93F4, 0x93F5, 0x93F6, 0x03FF, 0x93F4, 0x93F5, 0x93F6
    .hword 0x60A1, 0x60C0, 0x93F7, 0x93F8, 0x93F9, 0x03FF, 0x93F7, 0x93F8
    .hword 0x93F9, 0x60C1, 0x60A0, 0x93FA, 0x93FB, 0x93FC, 0x03FF, 0x93FA
    .hword 0x93FB, 0x93FC, 0x60A1, 0x60E0, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x60E1, 0x6100, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x6101
    .align 2, 0
    .global gUnk_FieldRenderResource_163
gUnk_FieldRenderResource_163:
    .hword 0x60A0, 0x83A9
    .hword 0x83AA, 0x83AB, 0x03FF, 0x83A9, 0x83AA, 0x83AB, 0x60A1, 0x60C0
    .hword 0x83A3, 0x83A4, 0x83A5, 0x03FF, 0x83A3, 0x83A4, 0x83A5, 0x60C1
    .hword 0x60A0, 0x83A6, 0x83A7, 0x83A8, 0x03FF, 0x83A6, 0x83A7, 0x83A8
    .hword 0x60A1, 0x60E0, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x60E1, 0x6100, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x6101
    .align 2, 0
    .global gCoopIncubatorTilemapLayer1
gCoopIncubatorTilemapLayer1:
    .incbin "graphics/common/map/chicken_coop/incubator_layer_1.map"
    .global gCoopFeedTroughTilemapLayer1
gCoopFeedTroughTilemapLayer1:
    .incbin "graphics/common/map/chicken_coop/feed_trough_layer_1.map"
    .global gUnk_FieldRenderResource_106
gUnk_FieldRenderResource_106:
    .hword 0x306F, 0x3070, 0x3071, 0x3012
    .hword 0x300F, 0x3010, 0x808C, 0x808D, 0x808E, 0x80A2, 0x80A0, 0x80A1
    .hword 0x80B4, 0x80B2, 0x80B3
    .align 2, 0
    .global gUnk_FieldRenderResource_107
gUnk_FieldRenderResource_107:
    .hword 0x301B, 0x301C, 0x301D, 0x3029
    .hword 0x302A, 0x302B, 0x303D, 0x303E, 0x303F, 0x3050, 0x3051, 0x3052
    .hword 0x03FF, 0x03FF, 0x03FF
    .align 2, 0
    .global gUnk_FieldRenderResource_203
gUnk_FieldRenderResource_203:
    .hword 0xB000, 0xB001, 0xB002, 0xB003
    .hword 0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_206
gUnk_FieldRenderResource_206:
    .hword 0xB020, 0xB021, 0xB022, 0xB023
    .hword 0xB3FF, 0xB024, 0xB025, 0xB3FF, 0xB026, 0xB027, 0xB3FF, 0xB028
    .hword 0xB029, 0xB02A, 0xB02B
    .align 2, 0
    .global gUnk_FieldRenderResource_199
gUnk_FieldRenderResource_199:
    .hword 0xB00F, 0xB010, 0xB011, 0xB012
    .hword 0xB013, 0xB014, 0xB015, 0xB016, 0xB017, 0xB018, 0xB019, 0xB01A
    .hword 0xB01B, 0xB01C, 0xB01D
    .align 2, 0
    .global gUnk_FieldRenderResource_202
gUnk_FieldRenderResource_202:
    .hword 0xB020, 0xB021, 0xB022, 0xB023
    .hword 0xB3FF, 0xB024, 0xB025, 0xB3FF, 0xB026, 0xB027, 0xB3FF, 0xB028
    .hword 0xB029, 0xB02A, 0xB02B
    .align 2, 0
    .global gUnk_FieldRenderResource_179
gUnk_FieldRenderResource_179:
    .hword 0xB000, 0xB001, 0xB002, 0xB003
    .hword 0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_182
gUnk_FieldRenderResource_182:
    .hword 0xB010, 0xB011, 0xB012, 0xB013
    .hword 0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018
    .hword 0xB019, 0xB01A, 0xB01B
    .align 2, 0
    .global gUnk_FieldRenderResource_187
gUnk_FieldRenderResource_187:
    .hword 0xB000, 0xB001, 0xB002, 0xB003
    .hword 0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_190
gUnk_FieldRenderResource_190:
    .hword 0xB010, 0xB011, 0xB012, 0xB013
    .hword 0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018
    .hword 0xB019, 0xB01A, 0xB01B
    .align 2, 0
    .global gUnk_FieldRenderResource_183
gUnk_FieldRenderResource_183:
    .hword 0xB000, 0xB001, 0xB002, 0xB003
    .hword 0xB004, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_186
gUnk_FieldRenderResource_186:
    .hword 0xB010, 0xB011, 0xB012, 0xB013
    .hword 0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018
    .hword 0xB019, 0xB01A, 0xB01B
    .align 2, 0
    .global gUnk_FieldRenderResource_169
gUnk_FieldRenderResource_169:
    .hword 0x30D6, 0x30D7, 0x30D8, 0x1025
    .hword 0x1026, 0x1025, 0x1040, 0x1041, 0x1040, 0x1025, 0x1026, 0x1025
    .global gUnk_FieldRenderResource_170
gUnk_FieldRenderResource_170:
    .hword 0x90EF, 0x90F0, 0x90F1, 0x910C, 0x910D, 0x910E, 0x9127, 0x9128
    .hword 0x9129, 0x9141, 0x9142, 0x9143
    .global gUnk_FieldRenderResource_195
gUnk_FieldRenderResource_195:
    .hword 0xB000, 0xB001, 0xB002, 0xB003
    .hword 0xB01C, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_198
gUnk_FieldRenderResource_198:
    .hword 0xB010, 0xB011, 0xB012, 0xB013
    .hword 0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018
    .hword 0xB019, 0xB01A, 0xB01B
    .align 2, 0
    .global gUnk_FieldRenderResource_191
gUnk_FieldRenderResource_191:
    .hword 0xB000, 0xB001, 0xB002, 0xB003
    .hword 0xB01C, 0xB005, 0xB006, 0xB007, 0xB008, 0xB009, 0xB00A, 0xB00B
    .hword 0xB00C, 0xB00D, 0xB00E
    .align 2, 0
    .global gUnk_FieldRenderResource_194
gUnk_FieldRenderResource_194:
    .hword 0xB010, 0xB011, 0xB012, 0xB013
    .hword 0xB3FF, 0xB014, 0xB015, 0xB3FF, 0xB016, 0xB017, 0xB3FF, 0xB018
    .hword 0xB019, 0xB01A, 0xB01B
    .align 2, 0
    .global gUnk_FieldRenderResource_103
gUnk_FieldRenderResource_103:
    .hword 0x6053, 0x6054, 0x6055, 0x6056
    .hword 0x6057, 0x6058, 0x6059, 0x605A, 0x605B, 0x605C, 0x605D, 0x605E
    .hword 0x605F, 0x6060, 0x6061
    .align 2, 0
    .global gUnk_FieldRenderResource_102
gUnk_FieldRenderResource_102:
    .hword 0x6062, 0x6063, 0x6064, 0x6065
    .hword 0x6066, 0x6067, 0x6068, 0x6069, 0x606A, 0x606B, 0x606C, 0x606D
    .hword 0x606E, 0x606F, 0x6070
    .align 2, 0
    .global gUnk_FieldRenderResource_089
gUnk_FieldRenderResource_089:
    .hword 0x3092, 0x3093, 0x3109, 0x310A
    .hword 0x3094, 0x3095, 0x30AC, 0x30AD, 0x3124, 0x3125, 0x30AE, 0x30AF
    .hword 0x3036, 0x3037, 0x3038, 0x3037, 0x3038, 0x3039, 0x303A, 0x303B
    .hword 0x303C, 0x303B, 0x303C, 0x303D, 0x303E, 0x303F, 0x3040, 0x303F
    .hword 0x3040, 0x3041, 0x30C5, 0x30C6, 0x30C7, 0x30C6, 0x30C7, 0x30C8
    .hword 0x30E3, 0x30E4, 0x30E5, 0x30E4, 0x30E5, 0x30E6, 0x120F, 0x1210
    .hword 0x122C, 0x1210, 0x120F, 0x1214
    .global gUnk_FieldRenderResource_099
gUnk_FieldRenderResource_099:
    .hword 0x03FF, 0x5071, 0x5072, 0x03FF
    .hword 0x507D, 0x507E, 0x03FF, 0x508F, 0x5090, 0x03FF, 0x50A9, 0x50AA
    .hword 0x1214, 0x50C2, 0x50C3, 0x1216, 0x120F, 0x122C
    .global gUnk_FieldRenderResource_082
gUnk_FieldRenderResource_082:
    .hword 0x2119, 0x211A
    .hword 0x211B, 0x2118, 0x2119, 0x211A, 0x211B, 0x2118, 0x2119, 0x211A
    .hword 0x2132, 0x2133, 0x2134, 0x2131, 0x2132, 0x2133, 0x2134, 0x2131
    .hword 0x2132, 0x2133, 0x2147, 0x2148, 0x2149, 0x2146, 0x2147, 0x2148
    .hword 0x2149, 0x2146, 0x2147, 0x2148, 0x2158, 0x2157, 0x2158, 0x2157
    .hword 0x2158, 0x2157, 0x2158, 0x2157, 0x2157, 0x2158, 0x2165, 0x50DF
    .hword 0x50E0, 0x514B, 0x514C, 0x514B, 0x514C, 0x50E1, 0x50E2, 0x2166
    .hword 0x4178, 0x50FC, 0x50FD, 0x515A, 0x515B, 0x515A, 0x515B, 0x5116
    .hword 0x5117, 0x4179, 0x1214, 0x5114, 0x5115, 0x5169, 0x516A, 0x516B
    .hword 0x516C, 0x512F, 0x5130, 0x1217, 0x1224, 0x512D, 0x512E, 0x517C
    .hword 0x517D, 0x517E, 0x517F, 0x5144, 0x5145, 0x1213, 0x1212, 0x512D
    .hword 0x512E, 0x2173, 0x2174, 0x2175, 0x2176, 0x50E1, 0x50E2, 0x120D
    .hword 0x1224, 0x5114, 0x5115, 0x2187, 0x2188, 0x2189, 0x218A, 0x50FE
    .hword 0x50FF, 0x1223, 0x1212, 0x512D, 0x512E, 0x21A1, 0x21A2, 0x21A3
    .hword 0x21A4, 0x50E1, 0x50E2, 0x1211, 0x1224, 0x5142, 0x5143, 0x21BF
    .hword 0x21C0, 0x21C1, 0x21C2, 0x50FE, 0x50FF, 0x1223, 0x1212, 0x5153
    .hword 0x5154, 0x21DA, 0x21DB, 0x21DC, 0x21DD, 0x5155, 0x5156, 0x1211
    .hword 0x1224, 0x5162, 0x5163, 0x21F1, 0x21F2, 0x21F3, 0x21F4, 0x5162
    .hword 0x5163, 0x1223, 0x1216, 0x122C, 0x1210, 0x1215, 0x11F5, 0x11F6
    .hword 0x1216, 0x120F, 0x162C, 0x1215
    .global gUnk_FieldRenderResource_083
gUnk_FieldRenderResource_083:
    .hword 0x03FF, 0x03FF, 0x03FF, 0x6139
    .hword 0x613A, 0x6139, 0x613A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x614D, 0x614E, 0x614D, 0x614E, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x615C, 0x615D, 0x615C, 0x615D, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x5139, 0x513A, 0x5139
    .hword 0x513A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xC23D, 0xC23E, 0xB239
    .hword 0xB23A, 0xB235, 0xB236, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xC23F
    .hword 0xC240, 0xB23B, 0xB23C, 0xB237, 0xB238, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0xC241, 0xC242, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0xC243, 0xC244, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xD245, 0xD246, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0xB231, 0xB232, 0x03FF, 0x03FF, 0xD247
    .hword 0xD248, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xB233, 0xB234, 0x03FF
    .hword 0x03FF, 0xE249, 0xE24A, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xB22D
    .hword 0xB22E, 0x03FF, 0x03FF, 0xE24B, 0xE24C, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0xB22F, 0xB230, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF
    .global gUnk_FieldRenderResource_096
gUnk_FieldRenderResource_096:
    .hword 0x207A, 0x207B, 0x207C, 0x208A, 0x208B, 0x208C
    .hword 0x20A4, 0x20A5, 0x20A6, 0x20B8, 0x20B9, 0x20BA
    .global gUnk_FieldRenderResource_070
gUnk_FieldRenderResource_070:
    .hword 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0xA008, 0xA009, 0xA00A, 0xA00B, 0xA00C, 0xA00D
    .hword 0xA00E, 0xA00F
    .global gUnk_FieldRenderResource_071
gUnk_FieldRenderResource_071:
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .global gFarmhouseRecordPlayerEmptyTilemapLayer1
gFarmhouseRecordPlayerEmptyTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/record_player_empty_layer_1.map"
    .global gFarmhouseRecordPlayerEmptyTilemapLayer2
gFarmhouseRecordPlayerEmptyTilemapLayer2:
    .incbin "graphics/common/map/farmhouse/record_player_empty_layer_2.map"
    .global gFarmhouseRecordPlayerWithAlbumTilemapLayer1
gFarmhouseRecordPlayerWithAlbumTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/record_player_with_album_layer_1.map"
    .global gFarmhouseRecordPlayerWithAlbumTilemapLayer2
gFarmhouseRecordPlayerWithAlbumTilemapLayer2:
    .incbin "graphics/common/map/farmhouse/record_player_with_album_layer_2.map"
    .global gFarmhouseCookingRestoreTilemapLayer0
gFarmhouseCookingRestoreTilemapLayer0:
    .incbin "graphics/common/map/farmhouse/cooking_restore_layer_0.map"
    .global gFarmhouseCookingRestoreTilemapLayer1
gFarmhouseCookingRestoreTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/cooking_restore_layer_1.map"
    .global gFarmhouseCookingMenuTilemapLayer0
gFarmhouseCookingMenuTilemapLayer0:
    .incbin "graphics/common/map/farmhouse/cooking_menu_layer_0.map"
    .global gFarmhouseCookingMenuTilemapLayer1
gFarmhouseCookingMenuTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/cooking_menu_layer_1.map"
    .global gUnk_FieldRenderResource_092
gUnk_FieldRenderResource_092:
    .hword 0x818C, 0x818D
    .hword 0x858D, 0x818D, 0x858D, 0x818D, 0x858D, 0x818D, 0x858D, 0x818D
    .hword 0x858D, 0x858C, 0x81A5, 0x81A6, 0x81A7, 0x81A6, 0x81A7, 0x81A6
    .hword 0x81A7, 0x81A6, 0x81A7, 0x81A6, 0x81A7, 0x85A5, 0x89A5, 0x81C3
    .hword 0x81C4, 0x81C3, 0x81C4, 0x81C3, 0x81C4, 0x81C3, 0x81C4, 0x81C3
    .hword 0x81C4, 0x8DA5, 0x81A5, 0x81A6, 0x8194, 0x8192, 0x8193, 0x8192
    .hword 0x8193, 0x8192, 0x8193, 0x8594, 0x81A7, 0x85A5, 0x89A5, 0x81C3
    .hword 0x81AE, 0x81AC, 0x50F4, 0x50F5, 0x50F6, 0x50F7, 0x81AD, 0x85AE
    .hword 0x81C4, 0x8DA5, 0x81A5, 0x81A6, 0x8194, 0x8192, 0x5110, 0x5111
    .hword 0x5112, 0x5113, 0x8193, 0x8594, 0x81A7, 0x85A5, 0x89A5, 0x81C3
    .hword 0x81AE, 0x81AC, 0x81AD, 0x81AC, 0x81AD, 0x81AC, 0x81AD, 0x85AE
    .hword 0x81C4, 0x8DA5, 0x81A5, 0x81A6, 0x8194, 0x8192, 0x8193, 0x8192
    .hword 0x8193, 0x8192, 0x8193, 0x8594, 0x81A7, 0x85A5, 0x89A5, 0x81C3
    .hword 0x81C9, 0x81C7, 0x81C8, 0x81C7, 0x81C8, 0x81C7, 0x81C8, 0x85C9
    .hword 0x81C4, 0x8DA5, 0x898C, 0x898D, 0x8D8D, 0x898D, 0x8D8D, 0x898D
    .hword 0x8D8D, 0x898D, 0x8D8D, 0x898D, 0x8D8D, 0x8D8C
    .global gFarmhouseRecipeRestoreTilemapLayer0
gFarmhouseRecipeRestoreTilemapLayer0:
    .incbin "graphics/common/map/farmhouse/recipe_restore_layer_0.map"
    .global gFarmhouseRecipeRestoreTilemapLayer1
gFarmhouseRecipeRestoreTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/recipe_restore_layer_1.map"
    .global gFarmhouseRecipeMenuTilemapLayer0
gFarmhouseRecipeMenuTilemapLayer0:
    .incbin "graphics/common/map/farmhouse/recipe_menu_layer_0.map"
    .global gFarmhouseRecipeMenuTilemapLayer1
gFarmhouseRecipeMenuTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/recipe_menu_layer_1.map"
    .global gFarmhouseStockingFrames
gFarmhouseStockingFrames:
    .hword (.LFarmHouseTilePatchResource_006_frame_1 - .LFarmHouseTilePatchResource_006_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_006_frames_end - .LFarmHouseTilePatchResource_006_frame_0) / (.LFarmHouseTilePatchResource_006_frame_1 - .LFarmHouseTilePatchResource_006_frame_0)
.LFarmHouseTilePatchResource_006_frame_0:
    .incbin "graphics/common/map/farmhouse/farmhouse_stocking_frame_00.4bpp"
.LFarmHouseTilePatchResource_006_frame_1:
    .incbin "graphics/common/map/farmhouse/farmhouse_stocking_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_006_frames_end:
    .global gUnk_FieldRenderResource_086
gUnk_FieldRenderResource_086:
    .hword 0x03FF, 0x03FF, 0x416D, 0x416E, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x4180, 0x4181, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x4180, 0x4181
    .hword 0x03FF, 0x03FF, 0x03FF, 0x418E, 0x418F, 0x4190, 0x4191, 0x03FF
    .hword 0x03FF, 0x41A8, 0x41A9, 0x41AA, 0x41AB, 0x03FF, 0x03FF, 0x41C5
    .hword 0x03FF, 0x03FF, 0x41C6, 0x03FF, 0x1214, 0x41DE, 0x41DF, 0x41E0
    .hword 0x41E1, 0x1213, 0x1216, 0x120F, 0x122C, 0x1210, 0x1210, 0x1215
    .global gFarmhouseClockRestoreTilemapLayer1
gFarmhouseClockRestoreTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/clock_restore_layer_1.map"
    .global gFarmhouseClockRestoreTilemapLayer2
gFarmhouseClockRestoreTilemapLayer2:
    .incbin "graphics/common/map/farmhouse/clock_restore_layer_2.map"
    .global gFarmhouseClockMenuTilemapLayer1
gFarmhouseClockMenuTilemapLayer1:
    .incbin "graphics/common/map/farmhouse/clock_menu_layer_1.map"
    .global gFarmhouseClockMenuTilemapLayer2
gFarmhouseClockMenuTilemapLayer2:
    .incbin "graphics/common/map/farmhouse/clock_menu_layer_2.map"
    .global gUnk_FieldRenderResource_093
gUnk_FieldRenderResource_093:
    .hword 0x504F, 0x5050, 0x5051, 0x5052, 0x409E, 0x409F
    .global gUnk_FieldRenderResource_173
gUnk_FieldRenderResource_173:
    .hword 0xA000, 0xA001
    .hword 0xA002, 0xA003, 0xA004, 0xA005, 0xA006, 0xA007, 0xA008, 0xA009
    .hword 0xA00A, 0xA00B, 0xA00C, 0xA00D, 0xA00E
    .align 2, 0
    .global gUnk_FieldRenderResource_176
gUnk_FieldRenderResource_176:
    .hword 0xB00F, 0xB010
    .hword 0xB011, 0xB012, 0xB3FF, 0xB013, 0xB014, 0xB3FF, 0xB015, 0xB016
    .hword 0xB3FF, 0xB017, 0xB018, 0xB019, 0xB01A
    .align 2, 0
    .global gLakeMineEntranceWaterAnimationFrames
gLakeMineEntranceWaterAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_027_frame_1 - .LFarmHouseTilePatchResource_027_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_027_frames_end - .LFarmHouseTilePatchResource_027_frame_0) / (.LFarmHouseTilePatchResource_027_frame_1 - .LFarmHouseTilePatchResource_027_frame_0)
.LFarmHouseTilePatchResource_027_frame_0:
    .incbin "graphics/common/map/lake_mine_entrance/water_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_027_frame_1:
    .incbin "graphics/common/map/lake_mine_entrance/water_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_027_frames_end:
    .global gUnk_FarmHouseVisualResource_004
gUnk_FarmHouseVisualResource_004:
    .incbin "graphics/common/map/farmhouse/farmhouse_fixture_tiles_00.4bpp.lz"
    .global gUnk_FarmHouseVisualResource_005
gUnk_FarmHouseVisualResource_005:
    .incbin "graphics/common/map/farmhouse/palette_00_buffer_0.gbapal"
    .global gUnk_FarmHouseVisualResource_000
gUnk_FarmHouseVisualResource_000:
    .incbin "graphics/common/map/farmhouse/patch_00_buffer_0.map"
    .global gUnk_FarmHouseVisualResource_001
gUnk_FarmHouseVisualResource_001:
    .incbin "graphics/common/map/farmhouse/patch_00_buffer_1.map"
    .global gUnk_FarmHouseVisualResource_010
gUnk_FarmHouseVisualResource_010:
    .incbin "graphics/common/map/farmhouse/farmhouse_fixture_tiles_01.4bpp.lz"
    .global gUnk_FarmHouseVisualResource_011
gUnk_FarmHouseVisualResource_011:
    .incbin "graphics/common/map/farmhouse/palette_01_buffer_0.gbapal"
    .global gUnk_FarmHouseVisualResource_006
gUnk_FarmHouseVisualResource_006:
    .incbin "graphics/common/map/farmhouse/patch_01_buffer_0.map"
    .align 2, 0
    .global gUnk_FarmHouseVisualResource_007
gUnk_FarmHouseVisualResource_007:
    .incbin "graphics/common/map/farmhouse/patch_01_buffer_1.map"
    .align 2, 0
    .global gUnk_FarmHouseVisualResource_012
gUnk_FarmHouseVisualResource_012:
    .incbin "graphics/common/map/farmhouse/palette_01_buffer_1.gbapal"
    .global gUnk_FarmHouseVisualResource_034
gUnk_FarmHouseVisualResource_034:
    .incbin "graphics/common/map/farmhouse/farmhouse_fixture_tiles_05.4bpp.lz"
    .global gUnk_FarmHouseVisualResource_035
gUnk_FarmHouseVisualResource_035:
    .incbin "graphics/common/map/farmhouse/palette_05_buffer_0.gbapal"
    .global gUnk_FarmHouseVisualResource_030
gUnk_FarmHouseVisualResource_030:
    .incbin "graphics/common/map/farmhouse/patch_05_buffer_0.map"
    .global gUnk_FarmHouseVisualResource_031
gUnk_FarmHouseVisualResource_031:
    .incbin "graphics/common/map/farmhouse/patch_05_buffer_1.map"
    .global gUnk_FarmHouseVisualResource_036
gUnk_FarmHouseVisualResource_036:
    .incbin "graphics/common/map/farmhouse/palette_05_buffer_1.gbapal"
    .global gUnk_FarmHouseVisualResource_041
gUnk_FarmHouseVisualResource_041:
    .incbin "graphics/common/map/farmhouse/farmhouse_fixture_tiles_06.4bpp.lz"
    .global gUnk_FarmHouseVisualResource_042
gUnk_FarmHouseVisualResource_042:
    .incbin "graphics/common/map/farmhouse/palette_06_buffer_0.gbapal"
    .global gUnk_FarmHouseVisualResource_037
gUnk_FarmHouseVisualResource_037:
    .incbin "graphics/common/map/farmhouse/patch_06_buffer_0.map"
    .global gUnk_FarmHouseVisualResource_038
gUnk_FarmHouseVisualResource_038:
    .incbin "graphics/common/map/farmhouse/patch_06_buffer_1.map"
    .global gUnk_FarmHouseTilePatchAnimationResource_001
gUnk_FarmHouseTilePatchAnimationResource_001:
    .hword (.LFarmHouseTilePatchAnimationResource_001_frame_1 - .LFarmHouseTilePatchAnimationResource_001_frame_0) / 32
    .hword (.LFarmHouseTilePatchAnimationResource_001_frames_end - .LFarmHouseTilePatchAnimationResource_001_frame_0) / (.LFarmHouseTilePatchAnimationResource_001_frame_1 - .LFarmHouseTilePatchAnimationResource_001_frame_0)
.LFarmHouseTilePatchAnimationResource_001_frame_0:
    .incbin "graphics/common/map/farm/tile_patch_animation_001_frame_00.4bpp"
.LFarmHouseTilePatchAnimationResource_001_frame_1:
    .incbin "graphics/common/map/farm/tile_patch_animation_001_frames_01_onward.4bpp"
.LFarmHouseTilePatchAnimationResource_001_frames_end:
    .global gUnk_FarmHouseTilePatchAnimationResource_000
gUnk_FarmHouseTilePatchAnimationResource_000:
    .hword (.LFarmHouseTilePatchAnimationResource_000_frame_1 - .LFarmHouseTilePatchAnimationResource_000_frame_0) / 32
    .hword (.LFarmHouseTilePatchAnimationResource_000_frames_end - .LFarmHouseTilePatchAnimationResource_000_frame_0) / (.LFarmHouseTilePatchAnimationResource_000_frame_1 - .LFarmHouseTilePatchAnimationResource_000_frame_0)
.LFarmHouseTilePatchAnimationResource_000_frame_0:
    .incbin "graphics/common/map/farm/tile_patch_animation_000_frame_00.4bpp"
.LFarmHouseTilePatchAnimationResource_000_frame_1:
    .incbin "graphics/common/map/farm/tile_patch_animation_000_frames_01_onward.4bpp"
.LFarmHouseTilePatchAnimationResource_000_frames_end:
    .global gUnk_FarmHouseVisualResource_022
gUnk_FarmHouseVisualResource_022:
    .incbin "graphics/common/map/farmhouse/farmhouse_fixture_tiles_03.4bpp.lz"
    .global gUnk_FarmHouseVisualResource_023
gUnk_FarmHouseVisualResource_023:
    .incbin "graphics/common/map/farmhouse/palette_03_buffer_0.gbapal"
    .global gUnk_FarmHouseVisualResource_018
gUnk_FarmHouseVisualResource_018:
    .incbin "graphics/common/map/farmhouse/patch_03_buffer_0.map"
    .global gUnk_FarmHouseVisualResource_019
gUnk_FarmHouseVisualResource_019:
    .incbin "graphics/common/map/farmhouse/patch_03_buffer_1.map"
    .global gUnk_FarmHouseVisualResource_028
gUnk_FarmHouseVisualResource_028:
    .incbin "graphics/common/map/farmhouse/farmhouse_fixture_tiles_04.4bpp.lz"
    .global gUnk_FarmHouseVisualResource_029
gUnk_FarmHouseVisualResource_029:
    .incbin "graphics/common/map/farmhouse/palette_04_buffer_0.gbapal"
    .global gUnk_FarmHouseVisualResource_024
gUnk_FarmHouseVisualResource_024:
    .incbin "graphics/common/map/farmhouse/patch_04_buffer_0.map"
    .global gUnk_FarmHouseVisualResource_025
gUnk_FarmHouseVisualResource_025:
    .incbin "graphics/common/map/farmhouse/patch_04_buffer_1.map"
    .global gUnk_FarmHouseVisualResource_015
gUnk_FarmHouseVisualResource_015:
    .incbin "graphics/common/map/farmhouse/farmhouse_fixture_tiles_02.4bpp.lz"
    .global gUnk_FarmHouseVisualResource_016
gUnk_FarmHouseVisualResource_016:
    .incbin "graphics/common/map/farmhouse/palette_02_buffer_0.gbapal"
    .global gUnk_FarmHouseVisualResource_013
gUnk_FarmHouseVisualResource_013:
    .incbin "graphics/common/map/farmhouse/patch_02_buffer_0.map"
    .align 2, 0
    .global gUnk_FarmHouseVisualResource_014
gUnk_FarmHouseVisualResource_014:
    .incbin "graphics/common/map/farmhouse/patch_02_buffer_1.map"
    .align 2, 0
    .global gUnk_FarmHouseVisualResource_017
gUnk_FarmHouseVisualResource_017:
    .incbin "graphics/common/map/farmhouse/palette_02_buffer_1.gbapal"
    .global gWorldBeachHouseSpriteArchive
gWorldBeachHouseSpriteArchive:
    .include "graphics/common/beach_house_sprites/archive.inc"
    .global gUnk_FieldRenderResource_114
gUnk_FieldRenderResource_114:
    .hword 0x306F, 0x3070
    .hword 0x3071, 0x3012, 0x300F, 0x3010, 0x808C, 0x808D, 0x808E, 0x809F
    .hword 0x80A0, 0x80A1, 0x80B1, 0x80B2, 0x80B3
    .align 2, 0
    .global gUnk_FieldRenderResource_115
gUnk_FieldRenderResource_115:
    .hword 0x501B, 0x501C
    .hword 0x501D, 0x5029, 0x502A, 0x502B, 0x503D, 0x503E, 0x503F, 0x5050
    .hword 0x5051, 0x5052, 0x03FF, 0x03FF, 0x03FF
    .align 2, 0
    .global gBarnFeedTroughTilemapLayer1
gBarnFeedTroughTilemapLayer1:
    .incbin "graphics/common/map/barn/feed_trough_layer_1.map"
    .global gUnk_FieldRenderResource_110
gUnk_FieldRenderResource_110:
    .hword 0x306F, 0x3070, 0x3071, 0x3012, 0x300F, 0x3010
    .hword 0x808C, 0x808D, 0x808E, 0x809F, 0x80A0, 0x80A1, 0x80B1, 0x80B2
    .hword 0x80B3
    .align 2, 0
    .global gUnk_FieldRenderResource_111
gUnk_FieldRenderResource_111:
    .hword 0x601B, 0x601C, 0x601D, 0x6029, 0x602A, 0x602B
    .hword 0x603D, 0x603E, 0x603F, 0x6050, 0x6051, 0x6052, 0x03FF, 0x03FF
    .hword 0x03FF
    .align 2, 0
    .global gUnk_FieldRenderResource_215
gUnk_FieldRenderResource_215:
    .hword 0x5000, 0x5001, 0x5002, 0x5003, 0x5004, 0x5005
    .hword 0x5006, 0x5007, 0x5008, 0x5009, 0x500A, 0x500B, 0x500C, 0x500D
    .hword 0x500E
    .align 2, 0
    .global gUnk_FieldRenderResource_218
gUnk_FieldRenderResource_218:
    .hword 0x500F, 0x5010, 0x5011, 0x5012, 0x53FF, 0x5013
    .hword 0x5014, 0x53FF, 0x5015, 0x5016, 0x53FF, 0x5017, 0x5018, 0x5019
    .hword 0x501A
    .align 2, 0
    .global gSouthTownRiverAnimationFrames
gSouthTownRiverAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_014_frame_1 - .LFarmHouseTilePatchResource_014_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_014_frames_end - .LFarmHouseTilePatchResource_014_frame_0) / (.LFarmHouseTilePatchResource_014_frame_1 - .LFarmHouseTilePatchResource_014_frame_0)
.LFarmHouseTilePatchResource_014_frame_0:
    .incbin "graphics/common/map/south_side_town/river_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_014_frame_1:
    .incbin "graphics/common/map/south_side_town/river_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_014_frames_end:
    .global gUnk_FieldRenderResource_122
gUnk_FieldRenderResource_122:
    .hword 0x13BD, 0x1359, 0x135A, 0x135A
    .hword 0x135B, 0x135C, 0x1359, 0x135A, 0x135B, 0x135C, 0x1359, 0x135A
    .hword 0x135B, 0x135C, 0x13BE, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D
    .hword 0x179D, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D, 0x179D
    .hword 0x725F, 0x7263, 0x1BB5, 0x1FB5, 0x1BB5, 0x1FB5, 0x1BB5, 0x1BB6
    .hword 0x1BB7, 0x135B, 0x135C, 0x1359, 0x725F, 0x7263, 0x729D, 0x72A1
    .hword 0x13B3, 0x13B0, 0x13B3, 0x13B3, 0x13B0, 0x13B1, 0x13B2, 0x1377
    .hword 0x1378, 0x1375, 0x729D, 0x72A1, 0x72BD, 0x72C1, 0x1B9A, 0x1378
    .hword 0x1391, 0x1392, 0x1393, 0x1390, 0x1391, 0x135A, 0x135B, 0x135C
    .hword 0x72BD, 0x72C1, 0x725F, 0x7263, 0x1B59, 0x1378, 0x13B1, 0x13B2
    .hword 0x13B3, 0x13B0, 0x13B1, 0x1376, 0x1377, 0x1378, 0x725F, 0x7263
    .hword 0x729D, 0x72A1, 0x1780, 0x1378, 0x1390, 0x1391, 0x1392, 0x1393
    .hword 0x1390, 0x1391, 0x1777, 0x127F, 0x729D, 0x72A1, 0x72BD, 0x72C1
    .hword 0x179B, 0x135C, 0x13B0, 0x13B1, 0x13B2, 0x13B3, 0x13B0, 0x13B1
    .hword 0x175B, 0x127F, 0x72BD, 0x72C1, 0x725F, 0x7263, 0x179B, 0x1378
    .hword 0x1393, 0x1393, 0x1391, 0x1392, 0x1393, 0x1390, 0x1777, 0x127F
    .hword 0x725F, 0x7263, 0x729D, 0x72A1, 0x1780, 0x1B78, 0x13B3, 0x13B3
    .hword 0x13B1, 0x13B2, 0x1B78, 0x1B78, 0x1F77, 0x127F, 0x729D, 0x72A1
    .hword 0x72BD, 0x72C1, 0x1388, 0x1388, 0x137F, 0x139E, 0x139E, 0x139E
    .hword 0x13BE, 0x139E, 0x1388, 0x1388, 0x72BD, 0x72C1, 0x1350, 0x1351
    .hword 0x1375, 0x1B5C, 0x1F5C, 0x1B5C, 0x1777, 0x1798, 0x235D, 0x1398
    .hword 0x1B5C, 0x1B5C, 0x1350, 0x1351, 0x137C, 0x1BB5, 0x1395, 0x1395
    .hword 0x1796, 0x1396, 0x1FB5, 0x1701, 0x1390, 0x1301, 0x1BB5, 0x1BB7
    .hword 0x1BB5, 0x1359, 0x1798, 0x13B2, 0x13B3, 0x13B0, 0x13B1, 0x1BB2
    .hword 0x1BB3, 0x1BB0, 0x1BB1, 0x13B2, 0x13B3, 0x13B0, 0x1BB3, 0x1B9A
    .hword 0x17B8, 0x1391, 0x1392, 0x1393, 0x1390, 0x1391, 0x1392, 0x1393
    .hword 0x1390, 0x1391, 0x1392, 0x1B01, 0x13B5, 0x139E, 0x13D0, 0x13D1
    .hword 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D, 0x2B5D
    .hword 0x2B5D, 0x137D, 0x1B77, 0x135A
    .global gUnk_FieldRenderResource_123
gUnk_FieldRenderResource_123:
    .hword 0x731D, 0x731E, 0xA594, 0xA593
    .hword 0xA592, 0xA192, 0xA192, 0xA193, 0xA192, 0xA192, 0xA193, 0xA194
    .hword 0x731D, 0x731E, 0x7342, 0x7343, 0xA5B2, 0xA5B1, 0xA5B0, 0xA1B0
    .hword 0xA1B0, 0xA1B1, 0xA1B0, 0xA1B0, 0xA1B1, 0xA1B2, 0x7342, 0x7343
    .hword 0xC3E0, 0xC3E1, 0xA5D1, 0xA5D0, 0xA5CF, 0xA1CF, 0xA1CF, 0xA1D0
    .hword 0xA1CF, 0xA1CF, 0xA1D0, 0xA1D1, 0xC3E0, 0xC3E1, 0xC3E2, 0xC3E3
    .hword 0xA5F1, 0xA5F0, 0xA5EF, 0xA1EF, 0xA1EF, 0xA1F0, 0xA1EF, 0xA1EF
    .hword 0x6338, 0xA1F1, 0xC3E2, 0xC3E3, 0x03FF, 0x03FF, 0xA611, 0xA610
    .hword 0xA60F, 0xA20F, 0xA20F, 0xA210, 0xA20F, 0xA20F, 0x6358, 0xA211
    .hword 0x03FF, 0x03FF, 0xC3E0, 0xC3E1, 0xA630, 0xA62F, 0xA62E, 0xA22E
    .hword 0xA22E, 0xA22F, 0xA22E, 0xA22E, 0xA22F, 0xA230, 0xC3E0, 0xC3E1
    .hword 0xC3E2, 0xC3E3, 0xA231, 0xA235, 0xA236, 0xA232, 0xA633, 0xA067
    .hword 0xA068, 0xA069, 0xA233, 0xA234, 0xC3E2, 0xC3E3, 0x03FF, 0x03FF
    .hword 0xA250, 0xA237, 0xA238, 0xA251, 0xA652, 0xA06A, 0xA06B, 0xA06C
    .hword 0xA252, 0xA253, 0x03FF, 0x03FF, 0xC3E0, 0xC3E1, 0xA26F, 0xA239
    .hword 0xA23A, 0xA270, 0xA671, 0xA06D, 0xA06E, 0xA06F, 0xA271, 0xA272
    .hword 0xC3E0, 0xC3E1, 0xC3E2, 0xC3E3, 0xA28E, 0xA65A, 0xA25A, 0xA28F
    .hword 0xA690, 0xA070, 0xA071, 0xA072, 0xA290, 0xA291, 0xC3E2, 0xC3E3
    .hword 0x03FF, 0x03FF, 0xA2AE, 0xA659, 0xA259, 0xA2AF, 0xA6B0, 0xA23B
    .hword 0xA23C, 0xA63B, 0xA2B0, 0xA2B1, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0xA25B, 0xA25C, 0xA65B
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x2336, 0x2337, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x2356, 0x2357, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .global gSouthTownRiversidePlatformAnimationFrames
gSouthTownRiversidePlatformAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_015_frame_1 - .LFarmHouseTilePatchResource_015_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_015_frames_end - .LFarmHouseTilePatchResource_015_frame_0) / (.LFarmHouseTilePatchResource_015_frame_1 - .LFarmHouseTilePatchResource_015_frame_0)
.LFarmHouseTilePatchResource_015_frame_0:
    .incbin "graphics/common/map/south_side_town/riverside_platform_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_015_frame_1:
    .incbin "graphics/common/map/south_side_town/riverside_platform_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_015_frames_end:
    .global gSouthTownRiverWinterAnimationFrames
gSouthTownRiverWinterAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_016_frame_1 - .LFarmHouseTilePatchResource_016_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_016_frames_end - .LFarmHouseTilePatchResource_016_frame_0) / (.LFarmHouseTilePatchResource_016_frame_1 - .LFarmHouseTilePatchResource_016_frame_0)
.LFarmHouseTilePatchResource_016_frame_0:
    .incbin "graphics/common/map/south_side_town_winter/river_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_016_frame_1:
    .incbin "graphics/common/map/south_side_town_winter/river_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_016_frames_end:
    .global gUnk_FieldRenderResource_126
gUnk_FieldRenderResource_126:
    .hword 0x13BB, 0x1357, 0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356
    .hword 0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358, 0x13BC, 0x139D
    .hword 0x139D, 0x139D, 0x1374, 0x1375, 0x1372, 0x1373, 0x1374, 0x1375
    .hword 0x1372, 0x1373, 0x139D, 0x139D, 0x13BB, 0x1356, 0x1358, 0x1355
    .hword 0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358, 0x1355
    .hword 0x1356, 0x1357, 0x13BC, 0x139E, 0x1375, 0x1372, 0x1373, 0x1374
    .hword 0x1375, 0x1372, 0x1373, 0x1374, 0x1375, 0x1372, 0x1373, 0x1374
    .hword 0x13BB, 0x1355, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358
    .hword 0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x13BC, 0x139E
    .hword 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1
    .hword 0x15E1, 0x15E1, 0x177D, 0x1373, 0x13BB, 0x1358, 0x15E1, 0x15E1
    .hword 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1
    .hword 0x177D, 0x1357, 0x13BC, 0x139E, 0x15E1, 0x15E1, 0x15E1, 0x15E1
    .hword 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x177D, 0x1374
    .hword 0x13BB, 0x1357, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1
    .hword 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x177D, 0x1358, 0x13BC, 0x139E
    .hword 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1, 0x15E1
    .hword 0x15E1, 0x15E1, 0x177D, 0x1375, 0x13BB, 0x1356, 0x1379, 0x13BA
    .hword 0x13BA, 0x13BA, 0x1779, 0x15E1, 0x15E1, 0x15E1, 0x1379, 0x17BA
    .hword 0x17B9, 0x1357, 0x130F, 0x1310, 0x1358, 0x1372, 0x1373, 0x1374
    .hword 0x1798, 0x13B6, 0x13B6, 0x13B6, 0x1398, 0x1372, 0x13B6, 0x13B6
    .hword 0x13BB, 0x1355, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357, 0x1358
    .hword 0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x13BC, 0x139E
    .hword 0x1374, 0x1375, 0x1372, 0x1373, 0x1374, 0x1375, 0x1372, 0x1373
    .hword 0x1374, 0x1375, 0x1372, 0x1373, 0x13BB, 0x1358, 0x1356, 0x1357
    .hword 0x1358, 0x1355, 0x1356, 0x1357, 0x1358, 0x1355, 0x1356, 0x1357
    .hword 0x139C, 0x139D, 0x13BC, 0x139E, 0x1374, 0x1374, 0x1375, 0x1372
    .hword 0x1373, 0x1374, 0x1375, 0x1372, 0x1373, 0x1374, 0x1375, 0x1372
    .global gUnk_FieldRenderResource_127
gUnk_FieldRenderResource_127:
    .hword 0xC31A, 0xC31B, 0xA599, 0xA598, 0xA598, 0xA198, 0xA198, 0xA198
    .hword 0xA198, 0xA198, 0xA198, 0xA199, 0xC31A, 0xC31B, 0xC322, 0xC323
    .hword 0xA5B6, 0xA5B5, 0xA5B4, 0xA1B4, 0xA1B4, 0xA1B5, 0xA1B4, 0xA1B4
    .hword 0xA1B5, 0xA1B6, 0xC339, 0xC33A, 0xC263, 0xC267, 0xA5D5, 0xA5D4
    .hword 0xA5D3, 0xA1D3, 0xA1D3, 0xA1D4, 0xA1D3, 0xA1D3, 0xA1D4, 0xA1D5
    .hword 0xC263, 0xC267, 0xC2A0, 0xC2A4, 0xA5F5, 0xA5F4, 0xA5F3, 0xA1F3
    .hword 0xA1F3, 0xA1F4, 0xA1F3, 0xA1F3, 0xC337, 0xA1F5, 0xC2A0, 0xC2A4
    .hword 0xC2C0, 0xC2C4, 0xA615, 0xA614, 0xA613, 0xA213, 0xA213, 0xA214
    .hword 0xA213, 0xA213, 0xC354, 0xA215, 0xC2C0, 0xC2C4, 0xC263, 0xC267
    .hword 0xA635, 0xA634, 0xA633, 0xA233, 0xA233, 0xA234, 0xA233, 0xA233
    .hword 0xA234, 0xA235, 0xC263, 0xC267, 0xC2A0, 0xC2A4, 0xA274, 0xA236
    .hword 0xA237, 0xA275, 0xA676, 0xA075, 0xA076, 0xA077, 0xA276, 0xA277
    .hword 0xC2A0, 0xC2A4, 0xC2C0, 0xC2C4, 0xA291, 0xA256, 0xA257, 0xA292
    .hword 0xA693, 0xA078, 0xA079, 0xA07A, 0xA293, 0xA294, 0xC2C0, 0xC2C4
    .hword 0xC263, 0xC267, 0xA2B1, 0xA238, 0xA239, 0xA2B2, 0xA6B3, 0xA07B
    .hword 0xA07C, 0xA07D, 0xA2B3, 0xA2B4, 0xC263, 0xC267, 0xC2A0, 0xC2A4
    .hword 0xA2D0, 0xA659, 0xA259, 0xA2D1, 0xA6D2, 0xA07E, 0xA07F, 0xA080
    .hword 0xA2D2, 0xA2D3, 0xC2A0, 0xC2A4, 0xC2C0, 0xC2C4, 0xA2EF, 0xA658
    .hword 0xA258, 0xA2F0, 0xA6F1, 0xA241, 0xA242, 0xA641, 0xA2F1, 0xA2F2
    .hword 0xC2C0, 0xC2C4, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0xA25F, 0xA260, 0xA65F, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x2335, 0x2336, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x2352
    .hword 0x2353, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .hword 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF
    .global gSouthTownRiversidePlatformWinterAnimationFrames
gSouthTownRiversidePlatformWinterAnimationFrames:
    .hword (.LFarmHouseTilePatchResource_017_frame_1 - .LFarmHouseTilePatchResource_017_frame_0) / 32
    .hword (.LFarmHouseTilePatchResource_017_frames_end - .LFarmHouseTilePatchResource_017_frame_0) / (.LFarmHouseTilePatchResource_017_frame_1 - .LFarmHouseTilePatchResource_017_frame_0)
.LFarmHouseTilePatchResource_017_frame_0:
    .incbin "graphics/common/map/south_side_town_winter/riverside_platform_animation_frame_00.4bpp"
.LFarmHouseTilePatchResource_017_frame_1:
    .incbin "graphics/common/map/south_side_town_winter/riverside_platform_animation_frames_01_onward.4bpp"
.LFarmHouseTilePatchResource_017_frames_end:
    .global gWorldFireplaceSpriteArchive
gWorldFireplaceSpriteArchive:
    .include "graphics/common/fireplace/archive.inc"

    .global gFarmOutdoorTilesLz
    .global gMapRoseSquareTilesLz
gFarmOutdoorTilesLz:
gMapRoseSquareTilesLz:
    .incbin "graphics/common/map/rose_square/rose_square_tiles.4bpp.lz"

    .global gFarmOutdoorPaletteLz
    .global gMapRoseSquareDayPaletteLz
gFarmOutdoorPaletteLz:
gMapRoseSquareDayPaletteLz:
    .incbin "graphics/common/map/rose_square/rose_square_day_palette.gbapal.lz"

    .global gFarmOutdoorBaseTilemapLz
    .global gMapRoseSquareTilemapLayer0Lz
gFarmOutdoorBaseTilemapLz:
gMapRoseSquareTilemapLayer0Lz:
    .incbin "graphics/common/map/rose_square/rose_square_layer_0.map.lz"

    .global gMapRoseSquareTilemapLayer1Lz
gMapRoseSquareTilemapLayer1Lz:
    .incbin "graphics/common/map/rose_square/rose_square_layer_1.map.lz"
    .global gMapRoseSquareTilemapLayer2Lz
gMapRoseSquareTilemapLayer2Lz:
    .incbin "graphics/common/map/rose_square/rose_square_layer_2.map.lz"
    .global gMapRoseSquareNightPaletteLz
gMapRoseSquareNightPaletteLz:
    .incbin "graphics/common/map/rose_square/rose_square_night_palette.gbapal.lz"
    .global gMapRoseSquareWinterTilesLz
gMapRoseSquareWinterTilesLz:
    .incbin "graphics/common/map/rose_square_winter/rose_square_winter_tiles.4bpp.lz"
    .global gMapRoseSquareWinterDayPaletteLz
gMapRoseSquareWinterDayPaletteLz:
    .incbin "graphics/common/map/rose_square_winter/rose_square_winter_day_palette.gbapal.lz"
    .global gMapRoseSquareWinterTilemapLayer0Lz
gMapRoseSquareWinterTilemapLayer0Lz:
    .incbin "graphics/common/map/rose_square_winter/rose_square_winter_layer_0.map.lz"
    .global gMapRoseSquareWinterTilemapLayer1Lz
gMapRoseSquareWinterTilemapLayer1Lz:
    .incbin "graphics/common/map/rose_square_winter/rose_square_winter_layer_1.map.lz"
    .global gMapRoseSquareWinterTilemapLayer2Lz
gMapRoseSquareWinterTilemapLayer2Lz:
    .incbin "graphics/common/map/rose_square_winter/rose_square_winter_layer_2.map.lz"
    .global gMapRoseSquareWinterNightPaletteLz
gMapRoseSquareWinterNightPaletteLz:
    .incbin "graphics/common/map/rose_square_winter/rose_square_winter_night_palette.gbapal.lz"
    .global gMapAjaWineryStorage1FTilemapLayer0Lz
gMapAjaWineryStorage1FTilemapLayer0Lz:
    .incbin "graphics/common/map/aja_winery_storage_1f/aja_winery_storage_1f_layer_0.map.lz"
    .global gMapAjaWineryStorage1FTilemapLayer1Lz
gMapAjaWineryStorage1FTilemapLayer1Lz:
    .incbin "graphics/common/map/aja_winery_storage_1f/aja_winery_storage_1f_layer_1.map.lz"
    .global gMapAjaWineryStorage1FTilemapLayer2Lz
gMapAjaWineryStorage1FTilemapLayer2Lz:
    .incbin "graphics/common/map/aja_winery_storage_1f/aja_winery_storage_1f_layer_2.map.lz"
    .global gMapAjaWineryStorageB1FTilemapLayer0Lz
gMapAjaWineryStorageB1FTilemapLayer0Lz:
    .incbin "graphics/common/map/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_0.map.lz"
    .global gMapAjaWineryStorageB1FTilemapLayer1Lz
gMapAjaWineryStorageB1FTilemapLayer1Lz:
    .incbin "graphics/common/map/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_1.map.lz"
    .global gMapAjaWineryStorageB1FTilemapLayer2Lz
gMapAjaWineryStorageB1FTilemapLayer2Lz:
    .incbin "graphics/common/map/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_2.map.lz"
    .global gMapBeachHouseTilemapLayer0Lz
gMapBeachHouseTilemapLayer0Lz:
    .incbin "graphics/common/map/beach_house/beach_house_layer_0.map.lz"
    .global gMapBeachHouseTilemapLayer1Lz
gMapBeachHouseTilemapLayer1Lz:
    .incbin "graphics/common/map/beach_house/beach_house_layer_1.map.lz"
    .global gMapBeachHouseTilemapLayer2Lz
gMapBeachHouseTilemapLayer2Lz:
    .incbin "graphics/common/map/beach_house/beach_house_layer_2.map.lz"
    .global gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz
gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz:
    .incbin "graphics/common/map/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_tiles.4bpp.lz"
    .global gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz
gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz:
    .incbin "graphics/common/map/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_palette.gbapal.lz"
    .global gMapKaiRestaurantTilemapLayer0Lz
gMapKaiRestaurantTilemapLayer0Lz:
    .incbin "graphics/common/map/kai_restaurant/kai_restaurant_layer_0.map.lz"
    .global gMapKaiRestaurantTilemapLayer1Lz
gMapKaiRestaurantTilemapLayer1Lz:
    .incbin "graphics/common/map/kai_restaurant/kai_restaurant_layer_1.map.lz"
    .global gMapKaiRestaurantTilemapLayer2Lz
gMapKaiRestaurantTilemapLayer2Lz:
    .incbin "graphics/common/map/kai_restaurant/kai_restaurant_layer_2.map.lz"
    .global gMapBarnUpgrade1TilemapLayer0Lz
gMapBarnUpgrade1TilemapLayer0Lz:
    .incbin "graphics/common/map/barn_upgrade_1/barn_upgrade1_layer_0.map.lz"
    .global gMapBarnUpgrade1TilemapLayer1Lz
gMapBarnUpgrade1TilemapLayer1Lz:
    .incbin "graphics/common/map/barn_upgrade_1/barn_upgrade1_layer_1.map.lz"
    .global gMapBarnUpgrade1TilemapLayer2Lz
gMapBarnUpgrade1TilemapLayer2Lz:
    .incbin "graphics/common/map/barn_upgrade_1/barn_upgrade1_layer_2.map.lz"
    .global gMapBarnTilemapLayer0Lz
gMapBarnTilemapLayer0Lz:
    .incbin "graphics/common/map/barn/barn_layer_0.map.lz"
    .global gMapBarnTilemapLayer1Lz
gMapBarnTilemapLayer1Lz:
    .incbin "graphics/common/map/barn/barn_layer_1.map.lz"
    .global gMapBarnTilemapLayer2Lz
gMapBarnTilemapLayer2Lz:
    .incbin "graphics/common/map/barn/barn_layer_2.map.lz"
    .global gMapBlacksmithTilemapLayer0Lz
gMapBlacksmithTilemapLayer0Lz:
    .incbin "graphics/common/map/blacksmith/blacksmith_layer_0.map.lz"
    .global gMapBlacksmithTilemapLayer1Lz
gMapBlacksmithTilemapLayer1Lz:
    .incbin "graphics/common/map/blacksmith/blacksmith_layer_1.map.lz"
    .global gMapBlacksmithTilemapLayer2Lz
gMapBlacksmithTilemapLayer2Lz:
    .incbin "graphics/common/map/blacksmith/blacksmith_layer_2.map.lz"
    .global gMapSouthSideTownTilesLz
gMapSouthSideTownTilesLz:
    .incbin "graphics/common/map/south_side_town/south_side_town_tiles.4bpp.lz"
    .global gMapSouthSideTownDayPaletteLz
gMapSouthSideTownDayPaletteLz:
    .incbin "graphics/common/map/south_side_town/south_side_town_day_palette.gbapal.lz"
    .global gMapSouthSideTownTilemapLayer0Lz
gMapSouthSideTownTilemapLayer0Lz:
    .incbin "graphics/common/map/south_side_town/south_side_town_layer_0.map.lz"
    .global gMapSouthSideTownTilemapLayer1Lz
gMapSouthSideTownTilemapLayer1Lz:
    .incbin "graphics/common/map/south_side_town/south_side_town_layer_1.map.lz"
    .global gMapSouthSideTownTilemapLayer2Lz
gMapSouthSideTownTilemapLayer2Lz:
    .incbin "graphics/common/map/south_side_town/south_side_town_layer_2.map.lz"
    .global gMapSouthSideTownNightPaletteLz
gMapSouthSideTownNightPaletteLz:
    .incbin "graphics/common/map/south_side_town/south_side_town_night_palette.gbapal.lz"
    .global gMapSouthSideTownWinterTilesLz
gMapSouthSideTownWinterTilesLz:
    .incbin "graphics/common/map/south_side_town_winter/south_side_town_winter_tiles.4bpp.lz"
    .global gMapSouthSideTownWinterDayPaletteLz
gMapSouthSideTownWinterDayPaletteLz:
    .incbin "graphics/common/map/south_side_town_winter/south_side_town_winter_day_palette.gbapal.lz"
    .global gMapSouthSideTownWinterTilemapLayer0Lz
gMapSouthSideTownWinterTilemapLayer0Lz:
    .incbin "graphics/common/map/south_side_town_winter/south_side_town_winter_layer_0.map.lz"
    .global gMapSouthSideTownWinterTilemapLayer1Lz
gMapSouthSideTownWinterTilemapLayer1Lz:
    .incbin "graphics/common/map/south_side_town_winter/south_side_town_winter_layer_1.map.lz"
    .global gMapSouthSideTownWinterTilemapLayer2Lz
gMapSouthSideTownWinterTilemapLayer2Lz:
    .incbin "graphics/common/map/south_side_town_winter/south_side_town_winter_layer_2.map.lz"
    .global gMapSouthSideTownWinterNightPaletteLz
gMapSouthSideTownWinterNightPaletteLz:
    .incbin "graphics/common/map/south_side_town_winter/south_side_town_winter_night_palette.gbapal.lz"
    .global gMapMothersHillSummitTilesLz
gMapMothersHillSummitTilesLz:
    .incbin "graphics/common/map/mothers_hill_summit/mothers_hill_summit_tiles.4bpp.lz"
    .global gMapMothersHillSummitDayPaletteLz
gMapMothersHillSummitDayPaletteLz:
    .incbin "graphics/common/map/mothers_hill_summit/mothers_hill_summit_day_palette.gbapal.lz"
    .global gMapMothersHillSummitTilemapLayer0Lz
gMapMothersHillSummitTilemapLayer0Lz:
    .incbin "graphics/common/map/mothers_hill_summit/mothers_hill_summit_layer_0.map.lz"
    .global gMapMothersHillSummitTilemapLayer1Lz
gMapMothersHillSummitTilemapLayer1Lz:
    .incbin "graphics/common/map/mothers_hill_summit/mothers_hill_summit_layer_1.map.lz"
    .global gMapMothersHillSummitTilemapLayer2Lz
gMapMothersHillSummitTilemapLayer2Lz:
    .incbin "graphics/common/map/mothers_hill_summit/mothers_hill_summit_layer_2.map.lz"
    .global gSummitBadWeatherDayPaletteLz
gSummitBadWeatherDayPaletteLz:
	.incbin "graphics/common/map/state_palettes/fallback_00.gbapal.lz"
    .global gMapMothersHillSummitNightPaletteLz
gMapMothersHillSummitNightPaletteLz:
    .incbin "graphics/common/map/mothers_hill_summit/mothers_hill_summit_night_palette.gbapal.lz"
    .global gSummitBadWeatherNightPaletteLz
gSummitBadWeatherNightPaletteLz:
	.incbin "graphics/common/map/state_palettes/fallback_01.gbapal.lz"
    .global gSummitNewYearSunrisePaletteLz
gSummitNewYearSunrisePaletteLz:
	.incbin "graphics/common/map/state_palettes/fallback_02.gbapal.lz"
    .global gMapMothersHillSummitWinterTilesLz
gMapMothersHillSummitWinterTilesLz:
    .incbin "graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_tiles.4bpp.lz"
    .global gMapMothersHillSummitWinterDayPaletteLz
gMapMothersHillSummitWinterDayPaletteLz:
    .incbin "graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_day_palette.gbapal.lz"
    .global gMapMothersHillSummitWinterTilemapLayer0Lz
gMapMothersHillSummitWinterTilemapLayer0Lz:
    .incbin "graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_0.map.lz"
    .global gMapMothersHillSummitWinterTilemapLayer1Lz
gMapMothersHillSummitWinterTilemapLayer1Lz:
    .incbin "graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_1.map.lz"
    .global gMapMothersHillSummitWinterTilemapLayer2Lz
gMapMothersHillSummitWinterTilemapLayer2Lz:
    .incbin "graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_2.map.lz"
    .global gSummitWinterBadWeatherDayPaletteLz
gSummitWinterBadWeatherDayPaletteLz:
	.incbin "graphics/common/map/state_palettes/fallback_03.gbapal.lz"
    .global gMapMothersHillSummitWinterNightPaletteLz
gMapMothersHillSummitWinterNightPaletteLz:
    .incbin "graphics/common/map/mothers_hill_summit_winter/mothers_hill_summit_winter_night_palette.gbapal.lz"
    .global gSummitWinterBadWeatherNightPaletteLz
gSummitWinterBadWeatherNightPaletteLz:
	.incbin "graphics/common/map/state_palettes/fallback_04.gbapal.lz"
    .global gMapTownCottageTilemapLayer0Lz
gMapTownCottageTilemapLayer0Lz:
    .incbin "graphics/common/map/town_cottage/town_cottage_layer_0.map.lz"
    .global gMapTownCottageTilemapLayer1Lz
gMapTownCottageTilemapLayer1Lz:
    .incbin "graphics/common/map/town_cottage/town_cottage_layer_1.map.lz"
    .global gMapTownCottageTilemapLayer2Lz
gMapTownCottageTilemapLayer2Lz:
    .incbin "graphics/common/map/town_cottage/town_cottage_layer_2.map.lz"
    .global gMapTutorialAnimalFieldTilemapLayer0Lz
gMapTutorialAnimalFieldTilemapLayer0Lz:
    .incbin "graphics/common/map/tutorial_animal_field/tutorial_animal_field_layer_0.map.lz"
    .global gMapTutorialAnimalFieldTilemapLayer1Lz
gMapTutorialAnimalFieldTilemapLayer1Lz:
    .incbin "graphics/common/map/tutorial_animal_field/tutorial_animal_field_layer_1.map.lz"
    .global gMapTutorialChickenCoopTilemapLayer0Lz
gMapTutorialChickenCoopTilemapLayer0Lz:
    .incbin "graphics/common/map/tutorial_chicken_coop/tutorial_chicken_coop_layer_0.map.lz"
    .global gMapTutorialChickenCoopTilemapLayer1Lz
gMapTutorialChickenCoopTilemapLayer1Lz:
    .incbin "graphics/common/map/tutorial_chicken_coop/tutorial_chicken_coop_layer_1.map.lz"
    .global gMapTutorialBarnTilemapLayer0Lz
gMapTutorialBarnTilemapLayer0Lz:
    .incbin "graphics/common/map/tutorial_barn/tutorial_barn_layer_0.map.lz"
    .global gMapTutorialBarnTilemapLayer1Lz
gMapTutorialBarnTilemapLayer1Lz:
    .incbin "graphics/common/map/tutorial_barn/tutorial_barn_layer_1.map.lz"
    .global gMapSpringMineEntranceTilemapLayer0Lz
gMapSpringMineEntranceTilemapLayer0Lz:
    .incbin "graphics/common/map/spring_mine_entrance/spring_mine_entrance_layer_0.map.lz"
    .global gMapSpringMineEntranceTilemapLayer1Lz
gMapSpringMineEntranceTilemapLayer1Lz:
    .incbin "graphics/common/map/spring_mine_entrance/spring_mine_entrance_layer_1.map.lz"
    .global gMapGotzHouseTilemapLayer0Lz
gMapGotzHouseTilemapLayer0Lz:
    .incbin "graphics/common/map/gotz_house/gotz_house_layer_0.map.lz"
    .global gMapGotzHouseTilemapLayer1Lz
gMapGotzHouseTilemapLayer1Lz:
    .incbin "graphics/common/map/gotz_house/gotz_house_layer_1.map.lz"
    .global gMapGotzHouseTilemapLayer2Lz
gMapGotzHouseTilemapLayer2Lz:
    .incbin "graphics/common/map/gotz_house/gotz_house_layer_2.map.lz"
    .global gMapBlacksmithAndGotzHouseTilesLz
gMapBlacksmithAndGotzHouseTilesLz:
    .incbin "graphics/common/map/blacksmith/blacksmith_and_gotz_house_tiles.4bpp.lz"
    .global gMapBlacksmithAndGotzHousePaletteLz
gMapBlacksmithAndGotzHousePaletteLz:
    .incbin "graphics/common/map/blacksmith/blacksmith_and_gotz_house_palette.gbapal.lz"
    .global gMapYodelRanchHouse1FTilemapLayer0Lz
gMapYodelRanchHouse1FTilemapLayer0Lz:
    .incbin "graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_0.map.lz"
    .global gMapYodelRanchHouse1FTilemapLayer1Lz
gMapYodelRanchHouse1FTilemapLayer1Lz:
    .incbin "graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_1.map.lz"
    .global gMapYodelRanchHouse1FTilemapLayer2Lz
gMapYodelRanchHouse1FTilemapLayer2Lz:
    .incbin "graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_2.map.lz"
    .global gMapYodelRanchHouse2FTilemapLayer0Lz
gMapYodelRanchHouse2FTilemapLayer0Lz:
    .incbin "graphics/common/map/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_0.map.lz"
    .global gMapYodelRanchHouse2FTilemapLayer1Lz
gMapYodelRanchHouse2FTilemapLayer1Lz:
    .incbin "graphics/common/map/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_1.map.lz"
    .global gMapYodelRanchHouse2FTilemapLayer2Lz
gMapYodelRanchHouse2FTilemapLayer2Lz:
    .incbin "graphics/common/map/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_2.map.lz"
    .global gMapYodelRanchHouseTilesLz
gMapYodelRanchHouseTilesLz:
    .incbin "graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_tiles.4bpp.lz"
    .global gMapYodelRanchHousePaletteLz
gMapYodelRanchHousePaletteLz:
    .incbin "graphics/common/map/yodel_ranch_house_1f/yodel_ranch_house_palette.gbapal.lz"
    .global gCharacterEmotionBubbleArchive
gCharacterEmotionBubbleArchive:

    .ifdef REGION_JP
    .word (.L084A3678_selections_end - .L084A3678_selections) / 4
.L084A3678_selections:
    .hword 0x0001, 0x0000
    .hword 0x0004, 0x0001
    .hword 0x0003, 0x0005
    .hword 0x0004, 0x0008
    .hword 0x0003, 0x000C
    .hword 0x0008, 0x000F
    .hword 0x0004, 0x0017
    .hword 0x0001, 0x001B
    .hword 0x0006, 0x001C
    .hword 0x0006, 0x0022
    .hword 0x0006, 0x0028
.L084A3678_selections_end:
    .word (.L084A3678_groups_end - .L084A3678_groups) / 16
.L084A3678_groups:
    .hword 0x0001, 0x0000, 0x0004, 0x0000, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0004, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0008, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x000C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0010, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0014, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0018, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x001C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0020, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0024, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0028, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x002C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0030, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0034, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0038, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x003C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0040, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0044, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0048, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x004C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0050, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0054, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0058, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x005C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0060, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0064, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0068, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x006C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0070, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0074, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0078, 0x0001, 0x0000, 0x0000, 0x0000
.L084A3678_groups_end:
    .word (.L084A3678_sprites_end - .L084A3678_sprites) / 8
.L084A3678_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.L084A3678_sprites_end:
    .word (.L084A3678_tiles_end - .L084A3678_tiles) / 32
.L084A3678_tiles:
    .incbin "graphics/jp/emotion_bubbles/emotion_bubbles_tiles.4bpp"
.L084A3678_tiles_end:
    .word (.L084A3678_palettes_end - .L084A3678_palettes) / 32
.L084A3678_palettes:
    .incbin "graphics/jp/emotion_bubbles/emotion_bubbles_palettes.gbapal"
.L084A3678_palettes_end:
    .word (.L084A3678_sixth_end - .L084A3678_sixth) / 8
.L084A3678_sixth:
.L084A3678_sixth_end:
    .word (.L084A3678_entries_end - .L084A3678_entries) / 4
.L084A3678_entries:
    .hword 0x0000, 0x003B
    .hword 0x0001, 0x000F
    .hword 0x0002, 0x000F
    .hword 0x0003, 0x000F
    .hword 0x0002, 0x000E
    .hword 0x0004, 0x0004
    .hword 0x0005, 0x0004
    .hword 0x0006, 0x0033
    .hword 0x0007, 0x0024
    .hword 0x0008, 0x0008
    .hword 0x0009, 0x0008
    .hword 0x0008, 0x0007
    .hword 0x000A, 0x0014
    .hword 0x000B, 0x0010
    .hword 0x000C, 0x0017
    .hword 0x000D, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000F, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000D, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000F, 0x0008
    .hword 0x000E, 0x0006
    .hword 0x0017, 0x0004
    .hword 0x0010, 0x0008
    .hword 0x0011, 0x0008
    .hword 0x0012, 0x0027
    .hword 0x0013, 0x003B
    .hword 0x0017, 0x000A
    .hword 0x0014, 0x000F
    .hword 0x0015, 0x000F
    .hword 0x0016, 0x0014
    .hword 0x0015, 0x0014
    .hword 0x0014, 0x0009
    .hword 0x0017, 0x0008
    .hword 0x0018, 0x0028
    .hword 0x0019, 0x0028
    .hword 0x001A, 0x0028
    .hword 0x001B, 0x0028
    .hword 0x001C, 0x003B
    .hword 0x0017, 0x0008
    .hword 0x0019, 0x0028
    .hword 0x001D, 0x0028
    .hword 0x001A, 0x0028
    .hword 0x001B, 0x0028
    .hword 0x001C, 0x003B
.L084A3678_entries_end:
    .else
    .ifdef REGION_DE
    .word (.L0871D51C_selections_end - .L0871D51C_selections) / 4
.L0871D51C_selections:
    .hword 0x0001, 0x0000
    .hword 0x0004, 0x0001
    .hword 0x0003, 0x0005
    .hword 0x0004, 0x0008
    .hword 0x0003, 0x000C
    .hword 0x0008, 0x000F
    .hword 0x0004, 0x0017
    .hword 0x0001, 0x001B
    .hword 0x0006, 0x001C
    .hword 0x0004, 0x0022
    .hword 0x0009, 0x0026
.L0871D51C_selections_end:
    .word (.L0871D51C_groups_end - .L0871D51C_groups) / 16
.L0871D51C_groups:
    .hword 0x0001, 0x0000, 0x0004, 0x0000, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0004, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0008, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x000C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0010, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0014, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0018, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x001C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0020, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0024, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0028, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x002C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0030, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0034, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0038, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x003C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0040, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0044, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0048, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x004C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0050, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0054, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0058, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x005C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0060, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0064, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0068, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x006C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0070, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0074, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0078, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x007C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0080, 0x0001, 0x0000, 0x0000, 0x0000
.L0871D51C_groups_end:
    .word (.L0871D51C_sprites_end - .L0871D51C_sprites) / 8
.L0871D51C_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.L0871D51C_sprites_end:
    .word (.L0871D51C_tiles_end - .L0871D51C_tiles) / 32
.L0871D51C_tiles:
	.incbin "graphics/de/emotion_bubbles/emotion_bubbles_tiles.4bpp"
.L0871D51C_tiles_end:
    .word (.L0871D51C_palettes_end - .L0871D51C_palettes) / 32
.L0871D51C_palettes:
	.incbin "graphics/de/emotion_bubbles/emotion_bubbles_palettes.gbapal"
.L0871D51C_palettes_end:
    .word (.L0871D51C_sixth_end - .L0871D51C_sixth) / 8
.L0871D51C_sixth:
.L0871D51C_sixth_end:
    .word (.L0871D51C_entries_end - .L0871D51C_entries) / 4
.L0871D51C_entries:
    .hword 0x0000, 0x003B
    .hword 0x0001, 0x000F
    .hword 0x0002, 0x000F
    .hword 0x0003, 0x000F
    .hword 0x0002, 0x000E
    .hword 0x0004, 0x0004
    .hword 0x0005, 0x0004
    .hword 0x0006, 0x0033
    .hword 0x0007, 0x0024
    .hword 0x0008, 0x0008
    .hword 0x0009, 0x0008
    .hword 0x0008, 0x0007
    .hword 0x000A, 0x0014
    .hword 0x000B, 0x0010
    .hword 0x000C, 0x0017
    .hword 0x000D, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000F, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000D, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000F, 0x0008
    .hword 0x000E, 0x0006
    .hword 0x0017, 0x0004
    .hword 0x0010, 0x0008
    .hword 0x0011, 0x0008
    .hword 0x0012, 0x0027
    .hword 0x0013, 0x003B
    .hword 0x0017, 0x000A
    .hword 0x0014, 0x000F
    .hword 0x0015, 0x000F
    .hword 0x0016, 0x0014
    .hword 0x0015, 0x0014
    .hword 0x0014, 0x0009
    .hword 0x0018, 0x0028
    .hword 0x0019, 0x0028
    .hword 0x001A, 0x0028
    .hword 0x0020, 0x0028
    .hword 0x001B, 0x0028
    .hword 0x001C, 0x0028
    .hword 0x001D, 0x0028
    .hword 0x001E, 0x0028
    .hword 0x001F, 0x0028
    .hword 0x001C, 0x0028
    .hword 0x001D, 0x0028
    .hword 0x001A, 0x0028
    .hword 0x0020, 0x0028
.L0871D51C_entries_end:
    .else
    .word (.L0871D51C_selections_end - .L0871D51C_selections) / 4
.L0871D51C_selections:
    .hword 0x0001, 0x0000
    .hword 0x0004, 0x0001
    .hword 0x0003, 0x0005
    .hword 0x0004, 0x0008
    .hword 0x0003, 0x000C
    .hword 0x0008, 0x000F
    .hword 0x0004, 0x0017
    .hword 0x0001, 0x001B
    .hword 0x0006, 0x001C
    .hword 0x0005, 0x0022
    .hword 0x0004, 0x0027
.L0871D51C_selections_end:
    .word (.L0871D51C_groups_end - .L0871D51C_groups) / 16
.L0871D51C_groups:
    .hword 0x0001, 0x0000, 0x0004, 0x0000, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0004, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0008, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x000C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0010, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0014, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0018, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x001C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0020, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0024, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0028, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x002C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0030, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0034, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0038, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x003C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0040, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0044, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0048, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x004C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0050, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0054, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0058, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x005C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0060, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0064, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0068, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x006C, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0070, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0074, 0x0001, 0x0000, 0x0000, 0x0000
    .hword 0x0001, 0x0000, 0x0004, 0x0078, 0x0001, 0x0000, 0x0000, 0x0000
.L0871D51C_groups_end:
    .word (.L0871D51C_sprites_end - .L0871D51C_sprites) / 8
.L0871D51C_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.L0871D51C_sprites_end:
    .word (.L0871D51C_tiles_end - .L0871D51C_tiles) / 32
.L0871D51C_tiles:
    .ifdef REGION_EU
	    .incbin "graphics/eu/emotion_bubbles/emotion_bubbles_tiles.4bpp"
    .else
	    .incbin "graphics/us/emotion_bubbles/emotion_bubbles_tiles.4bpp"
    .endif
.L0871D51C_tiles_end:
    .word (.L0871D51C_palettes_end - .L0871D51C_palettes) / 32
.L0871D51C_palettes:
    .ifdef REGION_EU
	    .incbin "graphics/eu/emotion_bubbles/emotion_bubbles_palettes.gbapal"
    .else
	    .incbin "graphics/us/emotion_bubbles/emotion_bubbles_palettes.gbapal"
    .endif
.L0871D51C_palettes_end:
    .word (.L0871D51C_sixth_end - .L0871D51C_sixth) / 8
.L0871D51C_sixth:
.L0871D51C_sixth_end:
    .word (.L0871D51C_entries_end - .L0871D51C_entries) / 4
.L0871D51C_entries:
    .hword 0x0000, 0x003B
    .hword 0x0001, 0x000F
    .hword 0x0002, 0x000F
    .hword 0x0003, 0x000F
    .hword 0x0002, 0x000E
    .hword 0x0004, 0x0004
    .hword 0x0005, 0x0004
    .hword 0x0006, 0x0033
    .hword 0x0007, 0x0024
    .hword 0x0008, 0x0008
    .hword 0x0009, 0x0008
    .hword 0x0008, 0x0007
    .hword 0x000A, 0x0014
    .hword 0x000B, 0x0010
    .hword 0x000C, 0x0017
    .hword 0x000D, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000F, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000D, 0x0008
    .hword 0x000E, 0x0007
    .hword 0x000F, 0x0008
    .hword 0x000E, 0x0006
    .hword 0x0017, 0x0004
    .hword 0x0010, 0x0008
    .hword 0x0011, 0x0008
    .hword 0x0012, 0x0027
    .hword 0x0013, 0x003B
    .hword 0x0017, 0x000A
    .hword 0x0014, 0x000F
    .hword 0x0015, 0x000F
    .hword 0x0016, 0x0014
    .hword 0x0015, 0x0014
    .hword 0x0014, 0x0009
    .hword 0x0018, 0x0028
    .hword 0x0019, 0x0028
    .hword 0x001A, 0x0028
    .hword 0x001B, 0x0028
    .hword 0x001E, 0x0028
    .hword 0x001C, 0x0028
    .hword 0x001D, 0x0028
    .hword 0x001B, 0x0028
    .hword 0x001E, 0x0028
.L0871D51C_entries_end:
    .endif
    .endif

    .global gMainMenuSpriteResourceArchive
gMainMenuSpriteResourceArchive:
    .include "graphics/common/main_menu/archive.inc"
    .global gWorldRainSpriteArchive
gWorldRainSpriteArchive:
	.include "graphics/common/weather_rain/archive.inc"
    .global gWorldSnowSpriteArchive
gWorldSnowSpriteArchive:
	.include "graphics/common/weather_snow/archive.inc"

    .global gWorldTelevisionProgramArchive
gWorldTelevisionProgramArchive:
    .include "graphics/common/television/archive.inc"
    .global gEventScrollingSpriteArchive
gEventScrollingSpriteArchive:
    .include "graphics/common/event_scrolling_sprites/archive.inc"
    .global gMoonViewingSpriteArchive
gMoonViewingSpriteArchive:
    .include "graphics/common/festival_moon_viewing/archive.inc"
    .global gEventStarSparkleSpriteArchive
gEventStarSparkleSpriteArchive:
    .include "graphics/common/event_star_sparkle/archive.inc"
    .global gNewYearSunriseSpriteArchive
gNewYearSunriseSpriteArchive:
    .include "graphics/common/festival_new_year_sunrise/archive.inc"

    @ Native UI archive records, each labeled at byte zero for relocations.
    @ The hand cursor uses source-owned tables and editable PNG/PAL assets;
    @ other records below retain their current documented decoding boundaries.
    .global gUiHandCursorArchive
gUiHandCursorArchive:
    .include "graphics/common/hand_cursor/archive.inc"
    .global gUiHeartIndicatorArchive
gUiHeartIndicatorArchive:
    .include "graphics/common/heart_indicator/archive.inc"
    .global gDialogueChoiceCursorArchive
gDialogueChoiceCursorArchive:
    .include "graphics/common/dialogue_choice_cursor/archive.inc"
    .global gChickenFestivalMatchBackdropArchive
gChickenFestivalMatchBackdropArchive:
    .include "graphics/common/festival_chicken_match_backdrop/archive.inc"
    .global gMinigameClearBannerArchive
gMinigameClearBannerArchive:
    .include "graphics/common/minigame_clear_banner/archive.inc"
    .global gUiLayeredSceneAuxMap0
gUiLayeredSceneAuxMap0:
    .incbin "graphics/common/festival_chicken_overlay/festival_chicken_overlay_layer_0.map.lz"
    .global gUiLayeredSceneAuxMap1
gUiLayeredSceneAuxMap1:
    .incbin "graphics/common/festival_chicken_overlay/festival_chicken_overlay_layer_1.map.lz"
    .global gUiLayeredSceneAuxTiles
gUiLayeredSceneAuxTiles:
    .incbin "graphics/common/festival_chicken_overlay/festival_chicken_overlay_tiles.4bpp.lz"

    .global gChickenFestivalArenaPaletteBank7
gChickenFestivalArenaPaletteBank7:
    .incbin "graphics/common/festival_chicken/chicken_arena_bank_7.gbapal"
    .global gUiTwoLayerBackgroundMap0
gUiTwoLayerBackgroundMap0:
    .incbin "graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_layer_0.map.lz"
    .global gUiTwoLayerBackgroundMap1
gUiTwoLayerBackgroundMap1:
    .incbin "graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_layer_1.map.lz"
    .global gUiTwoLayerBackgroundTiles
gUiTwoLayerBackgroundTiles:
    .incbin "graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_tiles.4bpp.lz"
    .global gChickenFestivalNameEntryBackgroundPalette
gChickenFestivalNameEntryBackgroundPalette:
    @ Three palette banks end at the archive start, 0x60 bytes later.
    .incbin "graphics/common/festival_chicken_name_entry_background/festival_chicken_name_entry_background_palettes.gbapal"
    .global gFrisbeeInterfaceSpriteArchive
gFrisbeeInterfaceSpriteArchive:
    .include "graphics/common/minigame_frisbee_interface/archive.inc"
    .global gHorseRaceLaneMarkerArchive
gHorseRaceLaneMarkerArchive:
    .include "graphics/common/festival_horse_race_lane_marker/archive.inc"
    .global gUiThreeLayerBackgroundTilemap0
gUiThreeLayerBackgroundTilemap0:
    .incbin "graphics/common/festival_horse_race_background/layout_0.map.lz"

    .global gUiThreeLayerBackgroundTilemap1
gUiThreeLayerBackgroundTilemap1:
    .incbin "graphics/common/festival_horse_race_background/layout_1.map.lz"

    .global gUiThreeLayerBackgroundTilemap2
gUiThreeLayerBackgroundTilemap2:
    .incbin "graphics/common/festival_horse_race_background/layout_2.map.lz"

    .global gUiThreeLayerBackgroundTiles
gUiThreeLayerBackgroundTiles:
    .incbin "graphics/common/festival_horse_race_background/festival_horse_race_background_tiles.4bpp.lz"
    .global gUiThreeLayerBackgroundPalette
gUiThreeLayerBackgroundPalette:
    .incbin "graphics/common/festival_horse_race_background/festival_horse_race_background_palettes.gbapal"

    .global gUiThreeLayerBackgroundTilemap3
gUiThreeLayerBackgroundTilemap3:
    .incbin "graphics/common/festival_horse_race_background/layout_3.map.lz"

	.global gUiResourcePageMap0
gUiResourcePageMap0:
	.incbin "graphics/common/minigame_animal_care_background/minigame_animal_care_background_layer_0.map.lz"
	.global gUiResourcePageMap1
gUiResourcePageMap1:
	.incbin "graphics/common/minigame_animal_care_background/minigame_animal_care_background_layer_1.map.lz"
	.global gUiResourcePageTiles
gUiResourcePageTiles:
	.incbin "graphics/common/minigame_animal_care_background/minigame_animal_care_background_tiles.4bpp.lz"
	.global gUiResourcePagePalette
gUiResourcePagePalette:
	.incbin "graphics/common/minigame_animal_care_background/palette_banks.gbapal"

    .global gChickenFestivalLeftFacingPortraitsArchive
gChickenFestivalLeftFacingPortraitsArchive:
    .include "graphics/common/festival_chicken_left_portraits/archive.inc"
    .global gChickenFestivalRoundLabelArchive
gChickenFestivalRoundLabelArchive:
    .include "graphics/common/festival_chicken_round_label/archive.inc"
    .global gFrisbeeBackgroundTilemap
gFrisbeeBackgroundTilemap:
    .incbin "graphics/common/minigame_frisbee_background/background.map.lz"

    .global gFrisbeeOverlayTilemap
gFrisbeeOverlayTilemap:
    .incbin "graphics/common/minigame_frisbee_background/overlay.map.lz"

    .global gFrisbeeOverlayTopTilemap
gFrisbeeOverlayTopTilemap:
    .incbin "graphics/common/minigame_frisbee_background/overlay_top.map.lz"

    .global gBeachBackgroundTiles
gBeachBackgroundTiles:
    .incbin "graphics/common/minigame_frisbee_background/frisbee_beach_tiles.4bpp.lz"

    .global gFrisbeeBackgroundPalettes
gFrisbeeBackgroundPalettes:
    @ Five BG palette banks. The native 512-byte copy also reads the first
    @ 352 bytes of the following packed animation; preserve this adjacency.
    .incbin "graphics/common/minigame_frisbee_background/frisbee_beach_palettes.gbapal"

    .global gFrisbeeBackgroundAnimationTiles
gFrisbeeBackgroundAnimationTiles:
    @ Four 48-tile frames; each update copies one frame to BG character block 0.
    .incbin "graphics/common/minigame_frisbee_background/animation.4bpp.lz"

    .global gFrisbeeGoodBannerArchive
gFrisbeeGoodBannerArchive:
    .include "graphics/common/minigame_frisbee_good_banner/archive.inc"
    .global gAnimalCareFeedSpriteArchive
gAnimalCareFeedSpriteArchive:

    .ifdef REGION_JP
    .word (.LgUnk_084C0FBC_selections_end - .LgUnk_084C0FBC_selections) / 4
.LgUnk_084C0FBC_selections:
    .hword 1, 0
    .hword 1, 1
.LgUnk_084C0FBC_selections_end:
    .word (.LgUnk_084C0FBC_groups_end - .LgUnk_084C0FBC_groups) / 16
.LgUnk_084C0FBC_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
    .hword 1, 0, 4, 4, 1, 0, 0, 0
.LgUnk_084C0FBC_groups_end:
    .word (.LgUnk_084C0FBC_sprites_end - .LgUnk_084C0FBC_sprites) / 8
.LgUnk_084C0FBC_sprites:
    .hword 0x00F8, 0x41F8, 0x0000, 0x0000
.LgUnk_084C0FBC_sprites_end:
    .word (.LgUnk_084C0FBC_tiles_end - .LgUnk_084C0FBC_tiles) / 32
.LgUnk_084C0FBC_tiles:
    .incbin "graphics/common/minigame_animal_care_feed/minigame_animal_care_feed_000.4bpp"
    .incbin "graphics/common/minigame_animal_care_feed/minigame_animal_care_feed_001.4bpp"
.LgUnk_084C0FBC_tiles_end:
    .word (.LgUnk_084C0FBC_palettes_end - .LgUnk_084C0FBC_palettes) / 32
.LgUnk_084C0FBC_palettes:
    .incbin "graphics/common/minigame_animal_care_feed/minigame_animal_care_feed_000.gbapal"
.LgUnk_084C0FBC_palettes_end:
    .word (.LgUnk_084C0FBC_sixth_end - .LgUnk_084C0FBC_sixth) / 8
.LgUnk_084C0FBC_sixth:
.LgUnk_084C0FBC_sixth_end:
    .word (.LgUnk_084C0FBC_entries_end - .LgUnk_084C0FBC_entries) / 4
.LgUnk_084C0FBC_entries:
    .hword 0, 0
    .hword 1, 0
.LgUnk_084C0FBC_entries_end:
    .else
    .word (.LgUnk_0873AE54_selections_end - .LgUnk_0873AE54_selections) / 4
.LgUnk_0873AE54_selections:
    .hword 1, 0
    .hword 1, 1
.LgUnk_0873AE54_selections_end:
    .word (.LgUnk_0873AE54_groups_end - .LgUnk_0873AE54_groups) / 16
.LgUnk_0873AE54_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
    .hword 1, 0, 4, 4, 1, 0, 0, 0
.LgUnk_0873AE54_groups_end:
    .word (.LgUnk_0873AE54_sprites_end - .LgUnk_0873AE54_sprites) / 8
.LgUnk_0873AE54_sprites:
    .hword 0x00F8, 0x41F8, 0x0000, 0x0000
.LgUnk_0873AE54_sprites_end:
    .word (.LgUnk_0873AE54_tiles_end - .LgUnk_0873AE54_tiles) / 32
.LgUnk_0873AE54_tiles:
	.incbin "graphics/common/minigame_animal_care_feed/minigame_animal_care_feed_000.4bpp"
	.incbin "graphics/common/minigame_animal_care_feed/minigame_animal_care_feed_001.4bpp"
.LgUnk_0873AE54_tiles_end:
    .word (.LgUnk_0873AE54_palettes_end - .LgUnk_0873AE54_palettes) / 32
.LgUnk_0873AE54_palettes:
	.incbin "graphics/common/minigame_animal_care_feed/minigame_animal_care_feed_000.gbapal"
.LgUnk_0873AE54_palettes_end:
    .word (.LgUnk_0873AE54_sixth_end - .LgUnk_0873AE54_sixth) / 8
.LgUnk_0873AE54_sixth:
.LgUnk_0873AE54_sixth_end:
    .word (.LgUnk_0873AE54_entries_end - .LgUnk_0873AE54_entries) / 4
.LgUnk_0873AE54_entries:
    .hword 0, 0
    .hword 1, 0
.LgUnk_0873AE54_entries_end:
    .endif

    .global gChickenFestivalRightFacingPortraitArchive
gChickenFestivalRightFacingPortraitArchive:
    .include "graphics/common/festival_chicken_right_portraits/archive.inc"
    .global gHarvestingMinigameBg2TilemapLz
gHarvestingMinigameBg2TilemapLz:
    .incbin "graphics/common/minigame_harvesting_background/minigame_harvesting_background_layer_0.map.lz"
    .global gHarvestingMinigameBg1TilemapLz
gHarvestingMinigameBg1TilemapLz:
    .incbin "graphics/common/minigame_harvesting_background/minigame_harvesting_background_layer_1.map.lz"
    .global gHarvestingMinigameBgTilesLz
gHarvestingMinigameBgTilesLz:
    .incbin "graphics/common/minigame_harvesting_background/minigame_harvesting_background_tiles.4bpp.lz"
    .global gHarvestingMinigameBgPalettes
gHarvestingMinigameBgPalettes:
    .incbin "graphics/common/minigame_harvesting_background/minigame_harvesting_background_palettes.gbapal"
    .global gHorseRaceTrackDustArchive
gHorseRaceTrackDustArchive:
    .include "graphics/common/festival_horse_race_track_dust/archive.inc"
    .global gChickenFestivalChickenIconArchive
gChickenFestivalChickenIconArchive:
    .include "graphics/common/festival_chicken_chicken_icon/archive.inc"
    .global gHorseRaceTicketEntryMarkerArchive
gHorseRaceTicketEntryMarkerArchive:
    .include "graphics/common/festival_horse_race_ticket_marker/archive.inc"
    .global gHorseRaceStaminaIndicatorArchive
gHorseRaceStaminaIndicatorArchive:
    .include "graphics/common/festival_horse_race_stamina_indicator/archive.inc"
    .global gWateringMinigameSoilTileArchive
gWateringMinigameSoilTileArchive:

    .ifdef REGION_JP
    .word (.LgUnk_084C3764_selections_end - .LgUnk_084C3764_selections) / 4
.LgUnk_084C3764_selections:
    .hword 1, 0
.LgUnk_084C3764_selections_end:
    .word (.LgUnk_084C3764_groups_end - .LgUnk_084C3764_groups) / 16
.LgUnk_084C3764_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
.LgUnk_084C3764_groups_end:
    .word (.LgUnk_084C3764_sprites_end - .LgUnk_084C3764_sprites) / 8
.LgUnk_084C3764_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.LgUnk_084C3764_sprites_end:
    .word (.LgUnk_084C3764_tiles_end - .LgUnk_084C3764_tiles) / 32
.LgUnk_084C3764_tiles:
    .incbin "graphics/common/minigame_watering_soil/minigame_watering_soil.4bpp"
.LgUnk_084C3764_tiles_end:
    .word (.LgUnk_084C3764_palettes_end - .LgUnk_084C3764_palettes) / 32
.LgUnk_084C3764_palettes:
    .incbin "graphics/common/minigame_watering_soil/minigame_watering_soil.gbapal"
.LgUnk_084C3764_palettes_end:
    .word (.LgUnk_084C3764_sixth_end - .LgUnk_084C3764_sixth) / 8
.LgUnk_084C3764_sixth:
.LgUnk_084C3764_sixth_end:
    .word (.LgUnk_084C3764_entries_end - .LgUnk_084C3764_entries) / 4
.LgUnk_084C3764_entries:
    .hword 0, 0
.LgUnk_084C3764_entries_end:
    .else
    .word (.LgUnk_0873D5FC_selections_end - .LgUnk_0873D5FC_selections) / 4
.LgUnk_0873D5FC_selections:
    .hword 1, 0
.LgUnk_0873D5FC_selections_end:
    .word (.LgUnk_0873D5FC_groups_end - .LgUnk_0873D5FC_groups) / 16
.LgUnk_0873D5FC_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
.LgUnk_0873D5FC_groups_end:
    .word (.LgUnk_0873D5FC_sprites_end - .LgUnk_0873D5FC_sprites) / 8
.LgUnk_0873D5FC_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.LgUnk_0873D5FC_sprites_end:
    .word (.LgUnk_0873D5FC_tiles_end - .LgUnk_0873D5FC_tiles) / 32
.LgUnk_0873D5FC_tiles:
	.incbin "graphics/common/minigame_watering_soil/minigame_watering_soil.4bpp"
.LgUnk_0873D5FC_tiles_end:
    .word (.LgUnk_0873D5FC_palettes_end - .LgUnk_0873D5FC_palettes) / 32
.LgUnk_0873D5FC_palettes:
	.incbin "graphics/common/minigame_watering_soil/minigame_watering_soil.gbapal"
.LgUnk_0873D5FC_palettes_end:
    .word (.LgUnk_0873D5FC_sixth_end - .LgUnk_0873D5FC_sixth) / 8
.LgUnk_0873D5FC_sixth:
.LgUnk_0873D5FC_sixth_end:
    .word (.LgUnk_0873D5FC_entries_end - .LgUnk_0873D5FC_entries) / 4
.LgUnk_0873D5FC_entries:
    .hword 0, 0
.LgUnk_0873D5FC_entries_end:
    .endif

    .global gMinigameMissBannerArchive
gMinigameMissBannerArchive:
    .include "graphics/common/minigame_miss_banner/archive.inc"
    .global gMinigamePauseBannerArchive
gMinigamePauseBannerArchive:
    .include "graphics/common/minigame_pause_banner/archive.inc"
    .global gMinigameStartBannerArchive
gMinigameStartBannerArchive:
    .include "graphics/common/minigame_start_banner/archive.inc"
    .global gMinigameDustPuffArchive
gMinigameDustPuffArchive:
    .include "graphics/common/dust_puff/archive.inc"
    .global gWateringMinigameBg2TilemapLz
gWateringMinigameBg2TilemapLz:
    .incbin "graphics/common/minigame_watering_background/minigame_watering_background_layer_0.map.lz"
    .global gWateringMinigameBg1TilemapLz
gWateringMinigameBg1TilemapLz:
    .incbin "graphics/common/minigame_watering_background/minigame_watering_background_layer_1.map.lz"
    .global gWateringMinigameBgTilesLz
gWateringMinigameBgTilesLz:
    .incbin "graphics/common/minigame_watering_background/minigame_watering_background_tiles.4bpp.lz"
    .global gWateringMinigameBgPalettes
gWateringMinigameBgPalettes:
    .incbin "graphics/common/minigame_watering_background/minigame_watering_background_palettes.gbapal"
    .global gHorseRaceBoostOverlayArchive
gHorseRaceBoostOverlayArchive:
    .include "graphics/common/festival_horse_race_boost/archive.inc"
    .global gFrisbeeDirectionArrowArchive
gFrisbeeDirectionArrowArchive:
    .include "graphics/common/minigame_frisbee_direction_arrow/archive.inc"
    .global gMinigameGoldenSwirlArchive
gMinigameGoldenSwirlArchive:
    .include "graphics/common/golden_swirl/archive.inc"
    .global gWateringMinigameSeedlingArchive
gWateringMinigameSeedlingArchive:

    .word (.Lwatering_seedling_selections_end - .Lwatering_seedling_selections) / 4
.Lwatering_seedling_selections:
    .hword 1, 0
.Lwatering_seedling_selections_end:
    .word (.Lwatering_seedling_groups_end - .Lwatering_seedling_groups) / 16
.Lwatering_seedling_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
.Lwatering_seedling_groups_end:
    .word (.Lwatering_seedling_sprites_end - .Lwatering_seedling_sprites) / 8
.Lwatering_seedling_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.Lwatering_seedling_sprites_end:
    .word (.Lwatering_seedling_tiles_end - .Lwatering_seedling_tiles) / 32
.Lwatering_seedling_tiles:
    .incbin "graphics/common/minigame_watering_seedling/minigame_watering_seedling.4bpp"
.Lwatering_seedling_tiles_end:
    .word (.Lwatering_seedling_palettes_end - .Lwatering_seedling_palettes) / 32
.Lwatering_seedling_palettes:
    .incbin "graphics/common/minigame_watering_seedling/minigame_watering_seedling.gbapal"
.Lwatering_seedling_palettes_end:
    .word (.Lwatering_seedling_sixth_end - .Lwatering_seedling_sixth) / 8
.Lwatering_seedling_sixth:
.Lwatering_seedling_sixth_end:
    .word (.Lwatering_seedling_entries_end - .Lwatering_seedling_entries) / 4
.Lwatering_seedling_entries:
    .hword 0, 0
.Lwatering_seedling_entries_end:

    .global gChickenFestivalVersusBadgeArchive
gChickenFestivalVersusBadgeArchive:
    .include "graphics/common/festival_chicken_versus_badge/archive.inc"

    @ Twenty 32x20 BG tilemaps, loaded in BG3/BG2 frame pairs by
    @ InitializeIntroStoryGraphics; the main loop queues them to VRAM screen blocks.
    .global gIntroStoryFrame00Bg3Tilemap
gIntroStoryFrame00Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_00_bg3.map.lz"
    .global gIntroStoryFrame00Bg2Tilemap
gIntroStoryFrame00Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_00_bg2.map.lz"
    .global gIntroStoryFrame01Bg3Tilemap
gIntroStoryFrame01Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_01_bg3.map.lz"
    .global gIntroStoryFrame01Bg2Tilemap
gIntroStoryFrame01Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_01_bg2.map.lz"
    .global gIntroStoryFrame02Bg3Tilemap
gIntroStoryFrame02Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_02_bg3.map.lz"
    .global gIntroStoryFrame02Bg2Tilemap
gIntroStoryFrame02Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_02_bg2.map.lz"
    .global gIntroStoryFrame03Bg3Tilemap
gIntroStoryFrame03Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_03_bg3.map.lz"
    .global gIntroStoryFrame03Bg2Tilemap
gIntroStoryFrame03Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_03_bg2.map.lz"
    .global gIntroStoryFrame04Bg3Tilemap
gIntroStoryFrame04Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_04_bg3.map.lz"
    .global gIntroStoryFrame04Bg2Tilemap
gIntroStoryFrame04Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_04_bg2.map.lz"
    .global gIntroStoryFrame05Bg3Tilemap
gIntroStoryFrame05Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_05_bg3.map.lz"
    .global gIntroStoryFrame05Bg2Tilemap
gIntroStoryFrame05Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_05_bg2.map.lz"
    .global gIntroStoryFrame06Bg3Tilemap
gIntroStoryFrame06Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_06_bg3.map.lz"
    .global gIntroStoryFrame06Bg2Tilemap
gIntroStoryFrame06Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_06_bg2.map.lz"
    .global gIntroStoryFrame07Bg3Tilemap
gIntroStoryFrame07Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_07_bg3.map.lz"
    .global gIntroStoryFrame07Bg2Tilemap
gIntroStoryFrame07Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_07_bg2.map.lz"
    .global gIntroStoryFrame08Bg3Tilemap
gIntroStoryFrame08Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_08_bg3.map.lz"
    .global gIntroStoryFrame08Bg2Tilemap
gIntroStoryFrame08Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_08_bg2.map.lz"
    .global gIntroStoryFrame09Bg3Tilemap
gIntroStoryFrame09Bg3Tilemap:
    .incbin "graphics/common/intro_story/frame_09_bg3.map.lz"
    .global gIntroStoryFrame09Bg2Tilemap
gIntroStoryFrame09Bg2Tilemap:
    .incbin "graphics/common/intro_story/frame_09_bg2.map.lz"
    .global gIntroStoryBackgroundTiles
gIntroStoryBackgroundTiles:
    .incbin "graphics/common/intro_story/background_tiles.4bpp.lz"
    .global gIntroStoryBackgroundPalettes
gIntroStoryBackgroundPalettes:
    .incbin "graphics/common/intro_story/background_palettes.gbapal"
    .global gIntroSceneIndexedArchiveCompressed
gIntroSceneIndexedArchiveCompressed:

    .ifdef REGION_JP
    .incbin "graphics/jp/intro_title_screen/archive.bin.lz"
    .else
    .ifdef REGION_DE
	.incbin "graphics/de/intro_title_screen/archive.bin.lz"
    .else
	.incbin "graphics/us/intro_title_screen/archive.bin.lz"
    .endif
    .endif

    .global gIntroSceneStartupBg0Tilemap
    .type gIntroSceneStartupBg0Tilemap, %object
gIntroSceneStartupBg0Tilemap:
    .incbin "graphics/common/intro_startup/bg0.map.lz"
    .size gIntroSceneStartupBg0Tilemap, . - gIntroSceneStartupBg0Tilemap
    .global gIntroSceneStartupBg1Tilemap
    .type gIntroSceneStartupBg1Tilemap, %object
gIntroSceneStartupBg1Tilemap:
    .incbin "graphics/common/intro_startup/bg1.map.lz"
    .size gIntroSceneStartupBg1Tilemap, . - gIntroSceneStartupBg1Tilemap
    .global gIntroSceneStartupBg2Tilemap
    .type gIntroSceneStartupBg2Tilemap, %object
gIntroSceneStartupBg2Tilemap:
    .incbin "graphics/common/intro_startup/bg2.map.lz"
    .size gIntroSceneStartupBg2Tilemap, . - gIntroSceneStartupBg2Tilemap
    .global gIntroSceneStartupBg3Tilemap
    .type gIntroSceneStartupBg3Tilemap, %object
gIntroSceneStartupBg3Tilemap:
    .incbin "graphics/common/intro_startup/bg3.map.lz"
    .size gIntroSceneStartupBg3Tilemap, . - gIntroSceneStartupBg3Tilemap
    .global gIntroSceneStartupTiles
    .type gIntroSceneStartupTiles, %object
gIntroSceneStartupTiles:
    .incbin "graphics/common/intro_startup/startup_tiles.4bpp.lz"
    .size gIntroSceneStartupTiles, . - gIntroSceneStartupTiles
    .global gIntroSceneStartupPaletteBanks
    .type gIntroSceneStartupPaletteBanks, %object
gIntroSceneStartupPaletteBanks:
    .incbin "graphics/common/intro_startup/startup_palette_banks.gbapal"
    .size gIntroSceneStartupPaletteBanks, . - gIntroSceneStartupPaletteBanks
    .global gIntroSceneSmallIndexedArchive
gIntroSceneSmallIndexedArchive:
    .word (.LgIntroSceneSmallIndexedArchive_selections_end - .LgIntroSceneSmallIndexedArchive_selections) / 4
.LgIntroSceneSmallIndexedArchive_selections:
    .hword 4, 0
.LgIntroSceneSmallIndexedArchive_selections_end:
    .word (.LgIntroSceneSmallIndexedArchive_groups_end - .LgIntroSceneSmallIndexedArchive_groups) / 16
.LgIntroSceneSmallIndexedArchive_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
    .hword 1, 1, 4, 0, 1, 0, 0, 0
    .hword 1, 2, 4, 0, 1, 0, 0, 0
.LgIntroSceneSmallIndexedArchive_groups_end:
    .word (.LgIntroSceneSmallIndexedArchive_sprites_end - .LgIntroSceneSmallIndexedArchive_sprites) / 8
.LgIntroSceneSmallIndexedArchive_sprites:
    .hword 0x00FA, 0x41F0, 0x0000, 0x0000
    .hword 0x00FA, 0x41F1, 0x0000, 0x0000
    .hword 0x00FA, 0x41F2, 0x0000, 0x0000
.LgIntroSceneSmallIndexedArchive_sprites_end:
    .word (.LgIntroSceneSmallIndexedArchive_tiles_end - .LgIntroSceneSmallIndexedArchive_tiles) / 32
.LgIntroSceneSmallIndexedArchive_tiles:
    .incbin "graphics/common/intro_sprites/frame_0000.4bpp"
.LgIntroSceneSmallIndexedArchive_tiles_end:
    .word (.LgIntroSceneSmallIndexedArchive_palettes_end - .LgIntroSceneSmallIndexedArchive_palettes) / 32
.LgIntroSceneSmallIndexedArchive_palettes:
    .incbin "graphics/common/intro_sprites/frame_0000.gbapal"
.LgIntroSceneSmallIndexedArchive_palettes_end:
    .word (.LgIntroSceneSmallIndexedArchive_sixth_end - .LgIntroSceneSmallIndexedArchive_sixth) / 8
.LgIntroSceneSmallIndexedArchive_sixth:
.LgIntroSceneSmallIndexedArchive_sixth_end:
    .word (.LgIntroSceneSmallIndexedArchive_entries_end - .LgIntroSceneSmallIndexedArchive_entries) / 4
.LgIntroSceneSmallIndexedArchive_entries:
    .hword 0, 6
    .hword 1, 6
    .hword 2, 6
    .hword 1, 6
.LgIntroSceneSmallIndexedArchive_entries_end:
    .global gSharedSceneBackgroundTiles
gSharedSceneBackgroundTiles:

    .ifdef REGION_JP
    .incbin "graphics/jp/intro_credits_background/credits_background_tiles.4bpp.lz"
    .else
	.incbin "graphics/us/intro_credits_background/credits_background_tiles.4bpp.lz"
    .endif

    .global gSharedSceneBackgroundPalette
gSharedSceneBackgroundPalette:

    .ifdef REGION_JP
    .incbin "graphics/jp/intro_credits_background/credits_background_tiles.gbapal"
    .else
	.incbin "graphics/us/intro_credits_background/credits_background_tiles.gbapal"
    .endif

.global gSharedSceneBackgroundLayer1Tilemap
gSharedSceneBackgroundLayer1Tilemap:

    .ifdef REGION_JP
    .incbin "graphics/jp/intro_credits_background/credits_background_layer_1.map.lz"
    .else
	.incbin "graphics/us/intro_credits_background/credits_background_layer_1.map.lz"
	.global gSharedSceneBackgroundLayer0Tilemap
gSharedSceneBackgroundLayer0Tilemap:
	.incbin "graphics/us/intro_credits_background/credits_background_layer_0.map.lz"
    .endif

    .global gBlacksmithCheeseMakerArchive
gBlacksmithCheeseMakerArchive:
    .word (.LgBlacksmithCheeseMakerArchive_selections_end - .LgBlacksmithCheeseMakerArchive_selections) / 4
.LgBlacksmithCheeseMakerArchive_selections:
    .hword 1, 0
.LgBlacksmithCheeseMakerArchive_selections_end:
    .word (.LgBlacksmithCheeseMakerArchive_groups_end - .LgBlacksmithCheeseMakerArchive_groups) / 16
.LgBlacksmithCheeseMakerArchive_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
.LgBlacksmithCheeseMakerArchive_groups_end:
    .word (.LgBlacksmithCheeseMakerArchive_sprites_end - .LgBlacksmithCheeseMakerArchive_sprites) / 8
.LgBlacksmithCheeseMakerArchive_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.LgBlacksmithCheeseMakerArchive_sprites_end:
    .word (.LgBlacksmithCheeseMakerArchive_tiles_end - .LgBlacksmithCheeseMakerArchive_tiles) / 32
.LgBlacksmithCheeseMakerArchive_tiles:
    .incbin "graphics/common/blacksmith_cheese_maker/blacksmith_cheese_maker.4bpp"
.LgBlacksmithCheeseMakerArchive_tiles_end:
    .word (.LgBlacksmithCheeseMakerArchive_palettes_end - .LgBlacksmithCheeseMakerArchive_palettes) / 32
.LgBlacksmithCheeseMakerArchive_palettes:
    .incbin "graphics/common/blacksmith_cheese_maker/blacksmith_cheese_maker.gbapal"
.LgBlacksmithCheeseMakerArchive_palettes_end:
    .word (.LgBlacksmithCheeseMakerArchive_sixth_end - .LgBlacksmithCheeseMakerArchive_sixth) / 8
.LgBlacksmithCheeseMakerArchive_sixth:
.LgBlacksmithCheeseMakerArchive_sixth_end:
    .word (.LgBlacksmithCheeseMakerArchive_entries_end - .LgBlacksmithCheeseMakerArchive_entries) / 4
.LgBlacksmithCheeseMakerArchive_entries:
    .hword 0, 0
.LgBlacksmithCheeseMakerArchive_entries_end:
    .global gUiSceneBackgroundLayer0Tilemap
gUiSceneBackgroundLayer0Tilemap:
    .incbin "graphics/common/calendar_background/calendar_background_layer_0.map.lz"
    .global gUiSceneBackgroundLayer1Tilemap
gUiSceneBackgroundLayer1Tilemap:
    .incbin "graphics/common/calendar_background/calendar_background_layer_1.map.lz"
    .global gUiSceneBackgroundLayer2Tilemap
gUiSceneBackgroundLayer2Tilemap:
    .incbin "graphics/common/calendar_background/calendar_background_layer_2.map.lz"
    .global gUiSceneBackgroundTiles
gUiSceneBackgroundTiles:
    .incbin "graphics/common/calendar_background/calendar_background_tiles.4bpp.lz"
    .global gCalendarBackgroundPalette
gCalendarBackgroundPalette:
    .incbin "graphics/common/calendar/background.gbapal"
    .global gCalendarUiIndexedResourceArchive
gCalendarUiIndexedResourceArchive:
    .include "graphics/common/calendar_interface/archive.inc"
    .global gCalendarMarkerIndexedResourceArchive
gCalendarMarkerIndexedResourceArchive:
    .include "graphics/common/calendar_markers/archive.inc"
    .global gFarmStatusHarvestSpriteTaskIconTiles
gFarmStatusHarvestSpriteTaskIconTiles:
    .incbin "graphics/common/farm_status_harvest_sprite_task_ui_tile/harvest_sprite_task_ui_tile.4bpp"
    .global gFarmStatusHarvestSpriteTaskIconPalette
gFarmStatusHarvestSpriteTaskIconPalette:
    .incbin "graphics/common/farm_status_harvest_sprite_task_ui_tile/harvest_sprite_task_ui_tile.gbapal"
    .global gUiNumberGlyphTiles
    .type gUiNumberGlyphTiles, %object
gUiNumberGlyphTiles:
    .incbin "graphics/common/number_glyphs/number_glyphs_tiles.4bpp"
    .size gUiNumberGlyphTiles, . - gUiNumberGlyphTiles
    .global gFarmStatusHarvestSpritesTiles0AE
gFarmStatusHarvestSpritesTiles0AE:
    .incbin "graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_0_ae.4bpp"
    .global gFarmStatusHarvestSpritesPagePalette
gFarmStatusHarvestSpritesPagePalette:
    .incbin "graphics/common/farm_status_harvest_sprites/page_palette.gbapal"
    .global gFarmStatusHarvestSpritesTiles0A5
gFarmStatusHarvestSpritesTiles0A5:
    .incbin "graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_0_a_5.4bpp"
    .global gFarmStatusEarningsTiles0A5
gFarmStatusEarningsTiles0A5:
    .incbin "graphics/common/farm_status_earnings/earnings_tiles_0_a_5.4bpp"
    .global gFarmStatusToolsTiles09C
gFarmStatusToolsTiles09C:
    .incbin "graphics/common/farm_status_tools/tools_tiles_09_c.4bpp"
    .global gFarmStatusToolsPagePalette
gFarmStatusToolsPagePalette:
    .incbin "graphics/common/farm_status_tools/page_palette.gbapal"
    .global gFarmStatusToolsTiles0AE
gFarmStatusToolsTiles0AE:
    .incbin "graphics/common/farm_status_tools/tools_tiles_0_ae.4bpp"
    .global gFarmStatusToolsTiles0B7
gFarmStatusToolsTiles0B7:
    .incbin "graphics/common/farm_status_tools/tools_tiles_0_b_7.4bpp"
    .global gFarmStatusToolsTiles0A5
gFarmStatusToolsTiles0A5:
    .incbin "graphics/common/farm_status_tools/tools_tiles_0_a_5.4bpp"
    .global gFarmStatusEarningsTiles09C
gFarmStatusEarningsTiles09C:
    .incbin "graphics/common/farm_status_earnings/earnings_tiles_09_c.4bpp"
    .global gFarmStatusEarningsPagePalette
gFarmStatusEarningsPagePalette:
    .incbin "graphics/common/farm_status_earnings/page_palette.gbapal"
    .global gFarmStatusHarvestSpritesTiles09C
gFarmStatusHarvestSpritesTiles09C:
    .incbin "graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_09_c.4bpp"
    .global gFarmStatusFarmerPortraitTiles
gFarmStatusFarmerPortraitTiles:
    .incbin "graphics/common/festival_chicken/icon_00.4bpp"
    .global gFarmStatusFarmerPortraitPalette
gFarmStatusFarmerPortraitPalette:
    .incbin "graphics/common/festival_chicken/icon_00.gbapal"
    .global gAnimalFestivalIcon01Tiles
gAnimalFestivalIcon01Tiles:
    .incbin "graphics/common/festival_chicken/icon_01.4bpp"
    .global gAnimalFestivalIcon01Palette
gAnimalFestivalIcon01Palette:
    .incbin "graphics/common/festival_chicken/icon_01.gbapal"
    .global gFarmStatusPopuriPortraitTiles
gFarmStatusPopuriPortraitTiles:
    .incbin "graphics/common/festival_chicken/icon_02.4bpp"
    .global gFarmStatusPopuriPortraitPalette
gFarmStatusPopuriPortraitPalette:
    .incbin "graphics/common/festival_chicken/icon_02.gbapal"
    .global gFarmStatusChildPortraitTiles
gFarmStatusChildPortraitTiles:
    .incbin "graphics/common/festival_chicken/icon_03.4bpp"
    .global gFarmStatusChildPortraitPalette
gFarmStatusChildPortraitPalette:
    .incbin "graphics/common/festival_chicken/icon_03.gbapal"
    .global gAdultCowIconTiles
gAdultCowIconTiles:
    .incbin "graphics/common/festival_chicken/icon_04.4bpp"
    .global gAdultCowIconPalette
gAdultCowIconPalette:
    .incbin "graphics/common/festival_chicken/icon_04.gbapal"
    .global gYoungCowIconTiles
gYoungCowIconTiles:
    .incbin "graphics/common/festival_chicken/icon_05.4bpp"
    .global gYoungCowIconPalette
gYoungCowIconPalette:
    .incbin "graphics/common/festival_chicken/icon_05.gbapal"
    .global gPregnantCowIconTiles
gPregnantCowIconTiles:
    .incbin "graphics/common/festival_chicken/icon_06.4bpp"
    .global gPregnantCowIconPalette
gPregnantCowIconPalette:
    .incbin "graphics/common/festival_chicken/icon_06.gbapal"
    .global gCalfIconTiles
gCalfIconTiles:
    .incbin "graphics/common/festival_chicken/icon_07.4bpp"
    .global gCalfIconPalette
gCalfIconPalette:
    .incbin "graphics/common/festival_chicken/icon_07.gbapal"
    .global gMilkedCowIconTiles
gMilkedCowIconTiles:
    .incbin "graphics/common/festival_chicken/icon_08.4bpp"
    .global gMilkedCowIconPalette
gMilkedCowIconPalette:
    .incbin "graphics/common/festival_chicken/icon_08.gbapal"
    .global gAnimalFestivalIcon09Tiles
gAnimalFestivalIcon09Tiles:
    .incbin "graphics/common/festival_chicken/icon_09.4bpp"
    .global gAnimalFestivalIcon09Palette
gAnimalFestivalIcon09Palette:
    .incbin "graphics/common/festival_chicken/icon_09.gbapal"
    @ Records-screen minigame icon/palette boundaries.  The paired labels are
    @ preserved because records_screen.cc uses ordinary relocations.
    .global gRecordsMinigameTask00Tiles
gRecordsMinigameTask00Tiles:
    .incbin "graphics/common/records_minigame_icons/task_00.4bpp"
    .global gRecordsMinigameTask00Palette
gRecordsMinigameTask00Palette:
    .incbin "graphics/common/records_minigame_icons/task_00.gbapal"
    .global gRecordsMinigameTask01Tiles
gRecordsMinigameTask01Tiles:
    .incbin "graphics/common/records_minigame_icons/task_01.4bpp"
    .global gRecordsMinigameTask01Palette
gRecordsMinigameTask01Palette:
    .incbin "graphics/common/records_minigame_icons/task_01.gbapal"
    .global gRecordsMinigameTask02Tiles
gRecordsMinigameTask02Tiles:
    .incbin "graphics/common/records_minigame_icons/task_02.4bpp"
    .global gRecordsMinigameTask02Palette
gRecordsMinigameTask02Palette:
    .incbin "graphics/common/records_minigame_icons/task_02.gbapal"
    .global gRecordsMinigameTask03Tiles
gRecordsMinigameTask03Tiles:
    .incbin "graphics/common/records_minigame_icons/task_03.4bpp"
    .global gRecordsMinigameTask03Palette
gRecordsMinigameTask03Palette:
    .incbin "graphics/common/records_minigame_icons/task_03.gbapal"
    .global gRecordsMinigameTask04Tiles
gRecordsMinigameTask04Tiles:
    .incbin "graphics/common/records_minigame_icons/task_04.4bpp"
    .global gRecordsMinigameTask04Palette
gRecordsMinigameTask04Palette:
    .incbin "graphics/common/records_minigame_icons/task_04.gbapal"
    .global gRecordsMinigameTask05Tiles
gRecordsMinigameTask05Tiles:
    .incbin "graphics/common/records_minigame_icons/task_05.4bpp"
    .global gRecordsMinigameTask05Palette
gRecordsMinigameTask05Palette:
    .incbin "graphics/common/records_minigame_icons/task_05.gbapal"
    .global gRecordsMinigameTask06Tiles
gRecordsMinigameTask06Tiles:
    .incbin "graphics/common/records_minigame_icons/task_06.4bpp"
    .global gRecordsMinigameTask06Palette
gRecordsMinigameTask06Palette:
    .incbin "graphics/common/records_minigame_icons/task_06.gbapal"
    .global gFarmStatusCowCountIconTiles
gFarmStatusCowCountIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_00.4bpp"
    .global gFarmStatusCowCountIconPalette
gFarmStatusCowCountIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_00.gbapal"
    .global gFarmStatusHarvestGoddessPortraitTiles
gFarmStatusHarvestGoddessPortraitTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_01.4bpp"
    .global gFarmStatusHarvestGoddessPortraitPalette
gFarmStatusHarvestGoddessPortraitPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_01.gbapal"
    .global gFarmStatusKarenPortraitTiles
gFarmStatusKarenPortraitTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_02.4bpp"
    .global gFarmStatusKarenPortraitPalette
gFarmStatusKarenPortraitPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_02.gbapal"
    .global gAnimalAffectionHeartIconTiles
gAnimalAffectionHeartIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_03.4bpp"
    .global gAnimalAffectionHeartIconPalette
gAnimalAffectionHeartIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_03.gbapal"
    .global gFarmStatusChickenCountIconTiles
gFarmStatusChickenCountIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_04.4bpp"
    .global gFarmStatusChickenCountIconPalette
gFarmStatusChickenCountIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_04.gbapal"
    .global gAdultChickenIconTiles
gAdultChickenIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_05.4bpp"
    .global gAdultChickenIconPalette
gAdultChickenIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_05.gbapal"
    .global gChickIconTiles
gChickIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_06.4bpp"
    .global gChickIconPalette
gChickIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_06.gbapal"
    .global gFarmStatusHorsePortraitTiles
gFarmStatusHorsePortraitTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_07.4bpp"
    .global gFarmStatusHorsePortraitPalette
gFarmStatusHorsePortraitPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_07.gbapal"
    .global gFarmStatusAnnPortraitTiles
gFarmStatusAnnPortraitTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_08.4bpp"
    .global gFarmStatusAnnPortraitPalette
gFarmStatusAnnPortraitPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_08.gbapal"
    .global gFarmStatusHarvestSpriteCakeIconTiles
gFarmStatusHarvestSpriteCakeIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_09.4bpp"
    .global gFarmStatusHarvestSpriteCakeIconPalette
gFarmStatusHarvestSpriteCakeIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_09.gbapal"
    .global gFarmStatusHarvestSpritesTile072
gFarmStatusHarvestSpritesTile072:
    .incbin "graphics/common/farm_status_harvest_sprites/tile_072.4bpp"
    .space 3 * 32, 0 @ Three blank 4bpp tile slots.
    .global gFarmStatusToolsTile058
gFarmStatusToolsTile058:
    .incbin "graphics/common/farm_status_tools/tile_058.4bpp"
    .space 3 * 32, 0 @ Three blank 4bpp tile slots.
    .global gFarmStatusToolsPaletteBank1
gFarmStatusToolsPaletteBank1:
    .incbin "graphics/common/farm_status_tools/palette_bank_1.gbapal"
    .global gFarmStatusHarvestSpritesTiles077
gFarmStatusHarvestSpritesTiles077:
    .incbin "graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_077.4bpp"
    .global gFarmStatusHarvestSpritesTile071
gFarmStatusHarvestSpritesTile071:
    .incbin "graphics/common/farm_status_harvest_sprites/tile_071.4bpp"
    .space 3 * 32, 0 @ Three blank 4bpp tile slots.
    .global gFarmStatusToolsTile05A
gFarmStatusToolsTile05A:
    .incbin "graphics/common/farm_status_tools/tile_05_a.4bpp"
    .space 3 * 32, 0 @ Three blank 4bpp tile slots.
    .global gFarmStatusToolsTile05B
gFarmStatusToolsTile05B:
    .incbin "graphics/common/farm_status_tools/tile_05_b.4bpp"
    .space 3 * 32, 0 @ Three blank 4bpp tile slots.
    .global gFarmStatusToolsTile059
gFarmStatusToolsTile059:
    .incbin "graphics/common/farm_status_tools/tile_059.4bpp"
    .space 3 * 32, 0 @ Three blank 4bpp tile slots.
    .global gFarmStatusHarvestSpritesTiles073
gFarmStatusHarvestSpritesTiles073:
    .incbin "graphics/common/farm_status_harvest_sprites/harvest_sprites_tiles_073.4bpp"
    .global gFarmStatusHarvestSpritesTile070
gFarmStatusHarvestSpritesTile070:
    .incbin "graphics/common/farm_status_harvest_sprites/tile_070.4bpp"
    .space 3 * 32, 0 @ Three blank 4bpp tile slots.
    .global gFarmStatusMaryPortraitTiles
gFarmStatusMaryPortraitTiles:
    .incbin "graphics/common/farm_status_auxiliary_icons/selector_case_09.4bpp"
    .global gFarmStatusMaryPortraitPalette
gFarmStatusMaryPortraitPalette:
    .incbin "graphics/common/farm_status_auxiliary_icons/selector_case_09.gbapal"
    .global gFarmStatusLearnedRecipeCountIconTiles
gFarmStatusLearnedRecipeCountIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_10.4bpp"
    .global gFarmStatusLearnedRecipeCountIconPalette
gFarmStatusLearnedRecipeCountIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_10.gbapal"
    .global gFarmStatusCreatureIcon11Tiles
gFarmStatusCreatureIcon11Tiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_11.4bpp"
    .global gFarmStatusCreatureIcon11Palette
gFarmStatusCreatureIcon11Palette:
    .incbin "graphics/common/farm_status_creature_icons/icon_11.gbapal"
    .global gFarmStatusElliPortraitTiles
gFarmStatusElliPortraitTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_12.4bpp"
    .global gFarmStatusElliPortraitPalette
gFarmStatusElliPortraitPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_12.gbapal"
    .global gFarmStatusPowerBerryIconTiles
gFarmStatusPowerBerryIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_13.4bpp"
    .global gFarmStatusPowerBerryIconPalette
gFarmStatusPowerBerryIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_13.gbapal"
    .global gFarmStatusSheepCountIconTiles
gFarmStatusSheepCountIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_14.4bpp"
    .global gFarmStatusSheepCountIconPalette
gFarmStatusSheepCountIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_14.gbapal"
    .global gAdultSheepIconTiles
gAdultSheepIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_15.4bpp"
    .global gAdultSheepIconPalette
gAdultSheepIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_15.gbapal"
    .global gShearedSheepIconTiles
gShearedSheepIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_16.4bpp"
    .global gShearedSheepIconPalette
gShearedSheepIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_16.gbapal"
    .global gPregnantSheepIconTiles
gPregnantSheepIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_17.4bpp"
    .global gPregnantSheepIconPalette
gPregnantSheepIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_17.gbapal"
    .global gLambIconTiles
gLambIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_18.4bpp"
    .global gLambIconPalette
gLambIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_18.gbapal"
    .global gFarmStatusMysticBerryIconTiles
gFarmStatusMysticBerryIconTiles:
    .incbin "graphics/common/farm_status_creature_icons/icon_19.4bpp"
    .global gFarmStatusMysticBerryIconPalette
gFarmStatusMysticBerryIconPalette:
    .incbin "graphics/common/farm_status_creature_icons/icon_19.gbapal"
    .global gBlacksmithMayonnaiseMakerArchive
gBlacksmithMayonnaiseMakerArchive:
    .word (.LgBlacksmithMayonnaiseMakerArchive_selections_end - .LgBlacksmithMayonnaiseMakerArchive_selections) / 4
.LgBlacksmithMayonnaiseMakerArchive_selections:
    .hword 1, 0
.LgBlacksmithMayonnaiseMakerArchive_selections_end:
    .word (.LgBlacksmithMayonnaiseMakerArchive_groups_end - .LgBlacksmithMayonnaiseMakerArchive_groups) / 16
.LgBlacksmithMayonnaiseMakerArchive_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
.LgBlacksmithMayonnaiseMakerArchive_groups_end:
    .word (.LgBlacksmithMayonnaiseMakerArchive_sprites_end - .LgBlacksmithMayonnaiseMakerArchive_sprites) / 8
.LgBlacksmithMayonnaiseMakerArchive_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.LgBlacksmithMayonnaiseMakerArchive_sprites_end:
    .word (.LgBlacksmithMayonnaiseMakerArchive_tiles_end - .LgBlacksmithMayonnaiseMakerArchive_tiles) / 32
.LgBlacksmithMayonnaiseMakerArchive_tiles:
    .incbin "graphics/common/blacksmith_mayonnaise_maker/blacksmith_mayonnaise_maker.4bpp"
.LgBlacksmithMayonnaiseMakerArchive_tiles_end:
    .word (.LgBlacksmithMayonnaiseMakerArchive_palettes_end - .LgBlacksmithMayonnaiseMakerArchive_palettes) / 32
.LgBlacksmithMayonnaiseMakerArchive_palettes:
    .incbin "graphics/common/blacksmith_mayonnaise_maker/blacksmith_mayonnaise_maker.gbapal"
.LgBlacksmithMayonnaiseMakerArchive_palettes_end:
    .word (.LgBlacksmithMayonnaiseMakerArchive_sixth_end - .LgBlacksmithMayonnaiseMakerArchive_sixth) / 8
.LgBlacksmithMayonnaiseMakerArchive_sixth:
.LgBlacksmithMayonnaiseMakerArchive_sixth_end:
    .word (.LgBlacksmithMayonnaiseMakerArchive_entries_end - .LgBlacksmithMayonnaiseMakerArchive_entries) / 4
.LgBlacksmithMayonnaiseMakerArchive_entries:
    .hword 0, 0
.LgBlacksmithMayonnaiseMakerArchive_entries_end:
    .global gSpecialMerchantRecordPlayerArchive
gSpecialMerchantRecordPlayerArchive:
    .word (.LgSpecialMerchantRecordPlayerArchive_selections_end - .LgSpecialMerchantRecordPlayerArchive_selections) / 4
.LgSpecialMerchantRecordPlayerArchive_selections:
    .hword 1, 0
.LgSpecialMerchantRecordPlayerArchive_selections_end:
    .word (.LgSpecialMerchantRecordPlayerArchive_groups_end - .LgSpecialMerchantRecordPlayerArchive_groups) / 16
.LgSpecialMerchantRecordPlayerArchive_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
.LgSpecialMerchantRecordPlayerArchive_groups_end:
    .word (.LgSpecialMerchantRecordPlayerArchive_sprites_end - .LgSpecialMerchantRecordPlayerArchive_sprites) / 8
.LgSpecialMerchantRecordPlayerArchive_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.LgSpecialMerchantRecordPlayerArchive_sprites_end:
    .word (.LgSpecialMerchantRecordPlayerArchive_tiles_end - .LgSpecialMerchantRecordPlayerArchive_tiles) / 32
.LgSpecialMerchantRecordPlayerArchive_tiles:
    .incbin "graphics/common/special_merchant_record_player/special_merchant_record_player.4bpp"
.LgSpecialMerchantRecordPlayerArchive_tiles_end:
    .word (.LgSpecialMerchantRecordPlayerArchive_palettes_end - .LgSpecialMerchantRecordPlayerArchive_palettes) / 32
.LgSpecialMerchantRecordPlayerArchive_palettes:
    .incbin "graphics/common/special_merchant_record_player/special_merchant_record_player.gbapal"
.LgSpecialMerchantRecordPlayerArchive_palettes_end:
    .word (.LgSpecialMerchantRecordPlayerArchive_sixth_end - .LgSpecialMerchantRecordPlayerArchive_sixth) / 8
.LgSpecialMerchantRecordPlayerArchive_sixth:
.LgSpecialMerchantRecordPlayerArchive_sixth_end:
    .word (.LgSpecialMerchantRecordPlayerArchive_entries_end - .LgSpecialMerchantRecordPlayerArchive_entries) / 4
.LgSpecialMerchantRecordPlayerArchive_entries:
    .hword 0, 0
.LgSpecialMerchantRecordPlayerArchive_entries_end:
    .global gShopQuantityArrowArchive
gShopQuantityArrowArchive:
    .include "graphics/common/shop_quantity_arrow/archive.inc"
    .global gFarmStatusMapIndexedResourceArchive
gFarmStatusMapIndexedResourceArchive:
    .include "graphics/common/farm_status_resource_archive/archive.inc"
    .global gCookingSeasoningMarkArchive
gCookingSeasoningMarkArchive:
    .include "graphics/common/cooking_seasoning_mark/archive.inc"
    .global gMenuSelectionHighlightArchive
gMenuSelectionHighlightArchive:
	.include "graphics/common/menu_selection_highlight/archive.inc"

    .global gBlacksmithYarnMakerArchive
gBlacksmithYarnMakerArchive:
    .word (.LgBlacksmithYarnMakerArchive_selections_end - .LgBlacksmithYarnMakerArchive_selections) / 4
.LgBlacksmithYarnMakerArchive_selections:
    .hword 1, 0
.LgBlacksmithYarnMakerArchive_selections_end:
    .word (.LgBlacksmithYarnMakerArchive_groups_end - .LgBlacksmithYarnMakerArchive_groups) / 16
.LgBlacksmithYarnMakerArchive_groups:
    .hword 1, 0, 4, 0, 1, 0, 0, 0
.LgBlacksmithYarnMakerArchive_groups_end:
    .word (.LgBlacksmithYarnMakerArchive_sprites_end - .LgBlacksmithYarnMakerArchive_sprites) / 8
.LgBlacksmithYarnMakerArchive_sprites:
    .hword 0x0000, 0x4000, 0x0000, 0x0000
.LgBlacksmithYarnMakerArchive_sprites_end:
    .word (.LgBlacksmithYarnMakerArchive_tiles_end - .LgBlacksmithYarnMakerArchive_tiles) / 32
.LgBlacksmithYarnMakerArchive_tiles:
    .incbin "graphics/common/blacksmith_yarn_maker/blacksmith_yarn_maker.4bpp"
.LgBlacksmithYarnMakerArchive_tiles_end:
    .word (.LgBlacksmithYarnMakerArchive_palettes_end - .LgBlacksmithYarnMakerArchive_palettes) / 32
.LgBlacksmithYarnMakerArchive_palettes:
    .incbin "graphics/common/blacksmith_yarn_maker/blacksmith_yarn_maker.gbapal"
.LgBlacksmithYarnMakerArchive_palettes_end:
    .word (.LgBlacksmithYarnMakerArchive_sixth_end - .LgBlacksmithYarnMakerArchive_sixth) / 8
.LgBlacksmithYarnMakerArchive_sixth:
.LgBlacksmithYarnMakerArchive_sixth_end:
    .word (.LgBlacksmithYarnMakerArchive_entries_end - .LgBlacksmithYarnMakerArchive_entries) / 4
.LgBlacksmithYarnMakerArchive_entries:
    .hword 0, 0
.LgBlacksmithYarnMakerArchive_entries_end:
    .global gTownMapNonWinterBaseTilemap
gTownMapNonWinterBaseTilemap:
    .incbin "graphics/common/town_map/bg_30.map"
    .global gTownMapNonWinterOverlayTilemap
gTownMapNonWinterOverlayTilemap:
    .incbin "graphics/common/town_map/bg_29.map"
    .global gTownMapNonWinterTiles
gTownMapNonWinterTiles:
    .incbin "graphics/common/town_map/nonwinter_tiles.4bpp.lz"
    .global gTownMapNonWinterPalette
gTownMapNonWinterPalette:
    .incbin "graphics/common/town_map/nonwinter_palette_banks.gbapal"
    .global gTownMapMountainCottageTilemap
gTownMapMountainCottageTilemap:
    .incbin "graphics/common/town_map/town_map_mountain_cottage_tilemap.map"
    .global gTownMapFallTilemapPatch
gTownMapFallTilemapPatch:
    .incbin "graphics/common/town_map/town_map_fall_tilemap_patch.map"
    .global gTownMapSummerTilemapPatch
gTownMapSummerTilemapPatch:
    .incbin "graphics/common/town_map/town_map_summer_tilemap_patch.map"
    .global gTownMapSpringTilemapPatch
gTownMapSpringTilemapPatch:
    .incbin "graphics/common/town_map/town_map_spring_tilemap_patch.map"
    .global gTownMapSeasideCottageTilemap
gTownMapSeasideCottageTilemap:
    .incbin "graphics/common/town_map/town_map_seaside_cottage_tilemap.map"
    .global gTownMapTownCottageTilemap
gTownMapTownCottageTilemap:
    .incbin "graphics/common/town_map/town_map_town_cottage_tilemap.map"
    .global gTownMapWinterBaseTilemap
gTownMapWinterBaseTilemap:
    .incbin "graphics/common/town_map/bg_30.map"
    .global gTownMapWinterOverlayTilemap
gTownMapWinterOverlayTilemap:
    .incbin "graphics/common/town_map_winter/winter_bg_29.map"
    .global gTownMapWinterTiles
gTownMapWinterTiles:
    .incbin "graphics/common/town_map_winter/winter_tiles.4bpp.lz"
    .global gTownMapWinterPalette
gTownMapWinterPalette:
    .incbin "graphics/common/town_map_winter/winter_palette_banks.gbapal"
    .global gTownMapMountainCottageWinterTilemap
gTownMapMountainCottageWinterTilemap:
    .incbin "graphics/common/town_map/town_map_mountain_cottage_winter_tilemap.map"
    .global gTownMapSeasideCottageWinterTilemap
gTownMapSeasideCottageWinterTilemap:
    .incbin "graphics/common/town_map/town_map_seaside_cottage_winter_tilemap.map"
    .global gTownMapTownCottageWinterTilemap
gTownMapTownCottageWinterTilemap:
    .incbin "graphics/common/town_map/town_map_town_cottage_winter_tilemap.map"

    .global gMapClockStatusGlyphTiles
gMapClockStatusGlyphTiles:

    .ifdef REGION_JP
    .incbin "graphics/jp/clock_font/clock_status_glyphs.4bpp"
    .else
    .ifdef REGION_DE
    .incbin "graphics/de/clock_font/clock_status_glyphs.4bpp"
    .else
    .incbin "graphics/us/clock_font/clock_status_glyphs.4bpp"
    .endif
    .incbin "graphics/common/clock_font/tail.bin"
    .endif

    .global gMapClockStatusHudSpriteArchive
gMapClockStatusHudSpriteArchive:
    .include "graphics/common/clock_indicators/archive.inc"

    @ Shared UI resource payloads.  These direct labels let the ui_state
    @ table retain ordinary relocations without a synthetic base-plus-offset
    @ alias.  The first payload is 0x120 bytes by its typed table entry.
    .global gUiSharedTileData
gUiSharedTileData:
    .incbin "graphics/common/text_window/border.4bpp"
    .global gUiSharedPaletteData
gUiSharedPaletteData:
    .incbin "graphics/common/text_window/border.gbapal"
