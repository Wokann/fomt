#include "field_render_rect_descriptors.hh"
#include "field_render_resource_data.hh"
#include "map_terrain.hh"

// Field initialization and rendering paths consume these fixed-size records.
// Resource payload formats remain raw until their individual assets are decoded.
extern u8 const gFarmHouseLevel0PatchTilemapLayer0[];
extern u8 const gFarmHouseLevel0PatchTilemapLayer1[];
extern u8 const gFarmHouseLevel0WinterPatchTilemapLayer0[];
extern u8 const gFarmHouseLevel0WinterPatchTilemapLayer1[];
extern u8 const gFarmHouseLevel1PatchTilemapLayer0[];
extern u8 const gFarmHouseLevel1PatchTilemapLayer1[];
extern u8 const gFarmHouseLevel1WinterPatchTilemapLayer0[];
extern u8 const gFarmHouseLevel1WinterPatchTilemapLayer1[];
extern u8 const gFarmHouseLevel2PatchTilemapLayer0[];
extern u8 const gFarmHouseLevel2PatchTilemapLayer1[];
extern u8 const gFarmHouseLevel2WinterPatchTilemapLayer0[];
extern u8 const gFarmHouseLevel2WinterPatchTilemapLayer1[];
extern u8 const gBarnLevel0PatchTilemapLayer0[];
extern u8 const gBarnLevel0PatchTilemapLayer1[];
extern u8 const gBarnLevel0WinterPatchTilemapLayer0[];
extern u8 const gBarnLevel0WinterPatchTilemapLayer1[];
extern u8 const gBarnLevel1PatchTilemapLayer0[];
extern u8 const gBarnLevel1PatchTilemapLayer1[];
extern u8 const gBarnLevel1WinterPatchTilemapLayer0[];
extern u8 const gBarnLevel1WinterPatchTilemapLayer1[];
extern u8 const gCoopLevel0PatchTilemapLayer0[];
extern u8 const gCoopLevel0PatchTilemapLayer1[];
extern u8 const gCoopLevel0PatchTilemapLayer2[];
extern u8 const gCoopLevel0WinterPatchTilemapLayer0[];
extern u8 const gCoopLevel0WinterPatchTilemapLayer1[];
extern u8 const gCoopLevel0WinterPatchTilemapLayer2[];
extern u8 const gCoopLevel1PatchTilemapLayer0[];
extern u8 const gCoopLevel1PatchTilemapLayer1[];
extern u8 const gCoopLevel1PatchTilemapLayer2[];
extern u8 const gCoopLevel1WinterPatchTilemapLayer0[];
extern u8 const gCoopLevel1WinterPatchTilemapLayer1[];
extern u8 const gCoopLevel1WinterPatchTilemapLayer2[];
extern u8 const gFarmhouseClockMenuTilemapLayer1[];
extern u8 const gFarmhouseClockMenuTilemapLayer2[];
extern u8 const gFarmhouseClockRestoreTilemapLayer1[];
extern u8 const gFarmhouseClockRestoreTilemapLayer2[];
extern u8 const gFarmhouseCookingMenuTilemapLayer0[];
extern u8 const gFarmhouseCookingMenuTilemapLayer1[];
extern u8 const gFarmhouseCookingRestoreTilemapLayer0[];
extern u8 const gFarmhouseCookingRestoreTilemapLayer1[];
extern u8 const gFarmhouseRecipeMenuTilemapLayer0[];
extern u8 const gFarmhouseRecipeMenuTilemapLayer1[];
extern u8 const gFarmhouseRecipeRestoreTilemapLayer0[];
extern u8 const gFarmhouseRecipeRestoreTilemapLayer1[];
extern u8 const gUnk_FieldRenderResource_070[];
extern u8 const gUnk_FieldRenderResource_071[];
extern u8 const gFarmhouseRecordPlayerWithAlbumTilemapLayer1[];
extern u8 const gFarmhouseRecordPlayerWithAlbumTilemapLayer2[];
extern u8 const gFarmhouseRecordPlayerEmptyTilemapLayer1[];
extern u8 const gFarmhouseRecordPlayerEmptyTilemapLayer2[];
extern u8 const gUnk_FieldRenderResource_082[];
extern u8 const gUnk_FieldRenderResource_083[];
extern u8 const gUnk_FieldRenderResource_086[];
extern u8 const gUnk_FieldRenderResource_089[];
extern u8 const gUnk_FieldRenderResource_092[];
extern u8 const gUnk_FieldRenderResource_093[];
extern u8 const gUnk_FieldRenderResource_096[];
extern u8 const gUnk_FieldRenderResource_099[];
extern u16 const gMapFarmhouseBathroomDoorOpenTilemap[];
extern u16 const gMapFarmhouseBathroomDoorClosedTilemap[];
extern u8 const gUnk_FieldRenderResource_106[];
extern u8 const gUnk_FieldRenderResource_107[];
extern u8 const gUnk_FieldRenderResource_110[];
extern u8 const gUnk_FieldRenderResource_111[];
extern u8 const gUnk_FieldRenderResource_114[];
extern u8 const gUnk_FieldRenderResource_115[];
extern u8 const gBarnFeedTroughTilemapLayer1[];
extern u8 const gCoopFeedTroughTilemapLayer1[];
extern u8 const gUnk_FieldRenderResource_122[];
extern u8 const gUnk_FieldRenderResource_123[];
extern u8 const gUnk_FieldRenderResource_126[];
extern u8 const gUnk_FieldRenderResource_127[];
extern u8 const gUnk_FieldRenderResource_128[];
extern u8 const gUnk_FieldRenderResource_129[];
extern u8 const gUnk_FieldRenderResource_132[];
extern u8 const gUnk_FieldRenderResource_133[];
extern u8 const gUnk_FieldRenderResource_134[];
extern u8 const gUnk_FieldRenderResource_135[];
extern u8 const gUnk_FieldRenderResource_136[];
extern u8 const gUnk_FieldRenderResource_139[];
extern u8 const gUnk_FieldRenderResource_140[];
extern u8 const gUnk_FieldRenderResource_143[];
extern u8 const gUnk_FieldRenderResource_144[];
extern u8 const gUnk_FieldRenderResource_145[];
extern u8 const gUnk_FieldRenderResource_148[];
extern u8 const gUnk_FieldRenderResource_149[];
extern u8 const gUnk_FieldRenderResource_150[];
extern u8 const gUnk_FieldRenderResource_151[];
extern u8 const gUnk_FieldRenderResource_154[];
extern u16 const gSupermarketEmptyItemDisplayTilemap[];
extern u8 const gUnk_FieldRenderResource_160[];
extern u8 const gUnk_FieldRenderResource_163[];
extern u8 const gUnk_FieldRenderResource_166[];
extern u8 const gUnk_FieldRenderResource_169[];
extern u8 const gUnk_FieldRenderResource_170[];
extern u16 const gMapAjaWineryMannaRoomDoorClosedTilemap[];
extern u16 const gMapAjaWineryMannaRoomDoorOpenTilemap[];
extern u16 const gMapInnBackRoomDoorClosedTilemap[];
extern u16 const gMapInnBackRoomDoorOpenTilemap[];
extern u16 const gMapInnDougRoomDoorClosedTilemap[];
extern u16 const gMapInnDougRoomDoorOpenTilemap[];
extern u16 const gMapInnAnnRoomDoorClosedTilemap[];
extern u16 const gMapInnAnnRoomDoorOpenTilemap[];
extern u16 const gMapInn2FEastDoorClosedTilemap[];
extern u16 const gMapInn2FEastDoorOpenTilemap[];
extern u16 const gMapInn2FWestDoorClosedTilemap[];
extern u16 const gMapInn2FWestDoorOpenTilemap[];
extern u16 const gMapClinicElliRoomDoorClosedTilemap[];
extern u16 const gMapClinicElliRoomDoorOpenTilemap[];
extern u16 const gMapClinicDoctorRoomDoorClosedTilemap[];
extern u16 const gMapClinicDoctorRoomDoorOpenTilemap[];
extern u16 const gMapChurchBackDoorClosedTilemap[];
extern u16 const gMapChurchBackDoorOpenTilemap[];
extern u16 const gMapChurchConfessionalDoorClosedTilemap[];
extern u16 const gMapChurchConfessionalDoorOpenTilemap[];
extern u16 const gMapSaibaraPrivateRoomDoorClosedTilemap[];
extern u16 const gMapSaibaraPrivateRoomDoorOpenTilemap[];
extern u16 const gMapSupermarketBackRoomDoorClosedTilemap[];
extern u16 const gMapSupermarketBackRoomDoorOpenTilemap[];
extern u16 const gMapHotSpringEntranceDoorClosedTilemap[];
extern u16 const gMapHotSpringEntranceDoorOpenTilemap[];
extern u16 const gMapHotSpringEntranceDoorWinterClosedTilemap[];
extern u16 const gMapHotSpringEntranceDoorWinterOpenTilemap[];
extern u8 const gCoopIncubatorTilemapLayer1[];


// Building variants are independent objects, not indexed runtime IDs.
FieldRenderRectDescriptor const gFarmHouseLevel0Patch = {
    0x08, 0x0D,
    { gFarmHouseLevel0PatchTilemapLayer0, gFarmHouseLevel0PatchTilemapLayer1, nullptr },
    gFarmHouseLevel0PatchTerrainAttributes,
    gFarmHouseLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel0WinterPatch = {
    0x08, 0x0C,
    { gFarmHouseLevel0WinterPatchTilemapLayer0, gFarmHouseLevel0WinterPatchTilemapLayer1, nullptr },
    gFarmHouseLevel0PatchTerrainAttributes,
    gFarmHouseLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel1Patch = {
    0x10, 0x0D,
    { gFarmHouseLevel1PatchTilemapLayer0, gFarmHouseLevel1PatchTilemapLayer1, nullptr },
    gFarmHouseLevel1PatchTerrainAttributes,
    gFarmHouseLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel1WinterPatch = {
    0x10, 0x0C,
    { gFarmHouseLevel1WinterPatchTilemapLayer0, gFarmHouseLevel1WinterPatchTilemapLayer1, nullptr },
    gFarmHouseLevel1PatchTerrainAttributes,
    gFarmHouseLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel2Patch = {
    0x18, 0x0D,
    { gFarmHouseLevel2PatchTilemapLayer0, gFarmHouseLevel2PatchTilemapLayer1, nullptr },
    gFarmHouseLevel2PatchTerrainAttributes,
    gFarmHouseLevel2PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel2WinterPatch = {
    0x18, 0x0D,
    { gFarmHouseLevel2WinterPatchTilemapLayer0, gFarmHouseLevel2WinterPatchTilemapLayer1, nullptr },
    gFarmHouseLevel2PatchTerrainAttributes,
    gFarmHouseLevel2PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel0Patch = {
    0x0C, 0x0E,
    { gBarnLevel0PatchTilemapLayer0, gBarnLevel0PatchTilemapLayer1, nullptr },
    gBarnLevel0PatchTerrainAttributes,
    gBarnLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel0WinterPatch = {
    0x0C, 0x0D,
    { gBarnLevel0WinterPatchTilemapLayer0, gBarnLevel0WinterPatchTilemapLayer1, nullptr },
    gBarnLevel0PatchTerrainAttributes,
    gBarnLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel1Patch = {
    0x16, 0x0E,
    { gBarnLevel1PatchTilemapLayer0, gBarnLevel1PatchTilemapLayer1, nullptr },
    gBarnLevel1PatchTerrainAttributes,
    gBarnLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel1WinterPatch = {
    0x16, 0x0D,
    { gBarnLevel1WinterPatchTilemapLayer0, gBarnLevel1WinterPatchTilemapLayer1, nullptr },
    gBarnLevel1PatchTerrainAttributes,
    gBarnLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel0Patch = {
    0x09, 0x0E,
    { gCoopLevel0PatchTilemapLayer0, gCoopLevel0PatchTilemapLayer1, gCoopLevel0PatchTilemapLayer2 },
    gCoopLevel0PatchTerrainAttributes,
    gCoopLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel0WinterPatch = {
    0x09, 0x0D,
    { gCoopLevel0WinterPatchTilemapLayer0, gCoopLevel0WinterPatchTilemapLayer1, gCoopLevel0WinterPatchTilemapLayer2 },
    gCoopLevel0PatchTerrainAttributes,
    gCoopLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel1Patch = {
    0x11, 0x0E,
    { gCoopLevel1PatchTilemapLayer0, gCoopLevel1PatchTilemapLayer1, gCoopLevel1PatchTilemapLayer2 },
    gCoopLevel1PatchTerrainAttributes,
    gCoopLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel1WinterPatch = {
    0x11, 0x0D,
    { gCoopLevel1WinterPatchTilemapLayer0, gCoopLevel1WinterPatchTilemapLayer1, gCoopLevel1WinterPatchTilemapLayer2 },
    gCoopLevel1PatchTerrainAttributes,
    gCoopLevel1PatchTerrainGrid[0],
};

// Remaining patch records retain their relative array order.
FieldRenderRectDescriptor const gFieldRenderRectDescriptors[FIELD_RENDER_RECT_DESCRIPTOR_COUNT] = {
    /* FIELD_RENDER_PATCH_FARMHOUSE_CLOCK_MENU */ {
        0x04, 0x06,
        { nullptr, gFarmhouseClockMenuTilemapLayer1, gFarmhouseClockMenuTilemapLayer2 },
        gFarmhouseClockMenuTerrainAttributes,
        gFarmhouseClockMenuTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_CLOCK_RESTORE */ {
        0x04, 0x06,
        { nullptr, gFarmhouseClockRestoreTilemapLayer1, gFarmhouseClockRestoreTilemapLayer2 },
        gFarmhouseClockRestoreTerrainAttributes,
        gFarmhouseClockRestoreTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_COOKING_MENU */ {
        0x04, 0x06,
        { gFarmhouseCookingMenuTilemapLayer0, gFarmhouseCookingMenuTilemapLayer1, nullptr },
        gFarmhouseCookingMenuTerrainAttributes,
        gFarmhouseCookingMenuTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_COOKING_RESTORE */ {
        0x04, 0x06,
        { gFarmhouseCookingRestoreTilemapLayer0, gFarmhouseCookingRestoreTilemapLayer1, nullptr },
        gFarmhouseCookingRestoreTerrainAttributes,
        gFarmhouseCookingRestoreTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_RECIPE_MENU */ {
        0x04, 0x07,
        { gFarmhouseRecipeMenuTilemapLayer0, gFarmhouseRecipeMenuTilemapLayer1, nullptr },
        gFarmhouseRecipeMenuTerrainAttributes,
        gFarmhouseRecipeMenuTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_RECIPE_RESTORE */ {
        0x04, 0x07,
        { gFarmhouseRecipeRestoreTilemapLayer0, gFarmhouseRecipeRestoreTilemapLayer1, nullptr },
        gFarmhouseRecipeRestoreTerrainAttributes,
        gFarmhouseRecipeRestoreTerrainGrid[0],
    },
    /* 0x06 */ {
        0x04, 0x03,
        { nullptr, gUnk_FieldRenderResource_070, gUnk_FieldRenderResource_071 },
        gUnk_FieldRenderResource_072,
        gUnk_FieldRenderResource_073[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_RECORD_PLAYER_WITH_ALBUM */ {
        0x04, 0x03,
        { nullptr, gFarmhouseRecordPlayerWithAlbumTilemapLayer1, gFarmhouseRecordPlayerWithAlbumTilemapLayer2 },
        gFarmhouseRecordPlayerWithAlbumTerrainAttributes,
        gFarmhouseRecordPlayerWithAlbumTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_RECORD_PLAYER_EMPTY */ {
        0x04, 0x03,
        { nullptr, gFarmhouseRecordPlayerEmptyTilemapLayer1, gFarmhouseRecordPlayerEmptyTilemapLayer2 },
        gFarmhouseRecordPlayerEmptyTerrainAttributes,
        gFarmhouseRecordPlayerEmptyTerrainGrid[0],
    },
    /* 0x09 */ {
        0x0A, 0x0F,
        { gUnk_FieldRenderResource_082, gUnk_FieldRenderResource_083, nullptr },
        gUnk_FieldRenderResource_084,
        gUnk_FieldRenderResource_085[0],
    },
    /* 0x0A */ {
        0x06, 0x08,
        { nullptr, gUnk_FieldRenderResource_086, nullptr },
        gUnk_FieldRenderResource_087,
        gUnk_FieldRenderResource_088[0],
    },
    /* 0x0B */ {
        0x06, 0x08,
        { nullptr, gUnk_FieldRenderResource_089, nullptr },
        gUnk_FieldRenderResource_090,
        gUnk_FieldRenderResource_091[0],
    },
    /* 0x0C */ {
        0x0C, 0x0A,
        { gUnk_FieldRenderResource_092, nullptr, nullptr },
        nullptr,
        nullptr,
    },
    /* 0x0D */ {
        0x02, 0x03,
        { nullptr, gUnk_FieldRenderResource_093, nullptr },
        gUnk_FieldRenderResource_094,
        gUnk_FieldRenderResource_095[0],
    },
    /* 0x0E */ {
        0x03, 0x04,
        { gUnk_FieldRenderResource_096, nullptr, nullptr },
        gUnk_FieldRenderResource_097,
        gUnk_FieldRenderResource_098[0],
    },
    /* 0x0F */ {
        0x03, 0x06,
        { nullptr, gUnk_FieldRenderResource_099, nullptr },
        gUnk_FieldRenderResource_100,
        gUnk_FieldRenderResource_101[0],
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapFarmhouseBathroomDoorOpenTilemap, nullptr },
        nullptr,
        nullptr,
    },
    /* FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapFarmhouseBathroomDoorClosedTilemap, nullptr },
        gMapFarmhouseBathroomDoorClosedTerrainAttributes,
        gMapFarmhouseBathroomDoorClosedTerrainGrid[0],
    },
    /* 0x12 */ {
        0x03, 0x05,
        { gUnk_FieldRenderResource_106, gUnk_FieldRenderResource_107, nullptr },
        gUnk_FieldRenderResource_108,
        gUnk_FieldRenderResource_109[0],
    },
    /* 0x13 */ {
        0x03, 0x05,
        { gUnk_FieldRenderResource_110, gUnk_FieldRenderResource_111, nullptr },
        gUnk_FieldRenderResource_112,
        gUnk_FieldRenderResource_113[0],
    },
    /* 0x14 */ {
        0x03, 0x05,
        { gUnk_FieldRenderResource_114, gUnk_FieldRenderResource_115, nullptr },
        gUnk_FieldRenderResource_116,
        gUnk_FieldRenderResource_117[0],
    },
    /* FIELD_RENDER_PATCH_BARN_FEED_TROUGH */ {
        0x02, 0x02,
        { nullptr, gBarnFeedTroughTilemapLayer1, nullptr },
        nullptr,
        nullptr,
    },
    /* FIELD_RENDER_PATCH_COOP_FEED_TROUGH */ {
        0x02, 0x02,
        { nullptr, gCoopFeedTroughTilemapLayer1, nullptr },
        nullptr,
        nullptr,
    },
    /* 0x17 */ {
        0x2A, 0x28,
        { nullptr, nullptr, nullptr },
        gUnk_FieldRenderResource_120,
        gUnk_FieldRenderResource_121[0],
    },
    /* 0x18 */ {
        0x0E, 0x10,
        { gUnk_FieldRenderResource_122, gUnk_FieldRenderResource_123, nullptr },
        gUnk_FieldRenderResource_124,
        gUnk_FieldRenderResource_125[0],
    },
    /* 0x19 */ {
        0x0E, 0x10,
        { gUnk_FieldRenderResource_126, gUnk_FieldRenderResource_127, nullptr },
        gUnk_FieldRenderResource_124,
        gUnk_FieldRenderResource_125[0],
    },
    /* 0x1A */ {
        0x11, 0x14,
        { gUnk_FieldRenderResource_128, gUnk_FieldRenderResource_129, nullptr },
        gUnk_FieldRenderResource_130,
        gUnk_FieldRenderResource_131[0],
    },
    /* 0x1B */ {
        0x11, 0x14,
        { gUnk_FieldRenderResource_132, gUnk_FieldRenderResource_133, nullptr },
        gUnk_FieldRenderResource_130,
        gUnk_FieldRenderResource_131[0],
    },
    /* 0x1C */ {
        0x16, 0x24,
        { gUnk_FieldRenderResource_134, gUnk_FieldRenderResource_135, gUnk_FieldRenderResource_136 },
        gUnk_FieldRenderResource_137,
        gUnk_FieldRenderResource_138[0],
    },
    /* 0x1D */ {
        0x06, 0x04,
        { gUnk_FieldRenderResource_139, gUnk_FieldRenderResource_140, nullptr },
        gUnk_FieldRenderResource_141,
        gUnk_FieldRenderResource_142[0],
    },
    /* 0x1E */ {
        0x11, 0x0F,
        { gUnk_FieldRenderResource_143, gUnk_FieldRenderResource_144, gUnk_FieldRenderResource_145 },
        gUnk_FieldRenderResource_146,
        gUnk_FieldRenderResource_147[0],
    },
    /* 0x1F */ {
        0x11, 0x0F,
        { gUnk_FieldRenderResource_148, gUnk_FieldRenderResource_149, gUnk_FieldRenderResource_150 },
        gUnk_FieldRenderResource_146,
        gUnk_FieldRenderResource_147[0],
    },
    /* 0x20 */ {
        0x02, 0x03,
        { nullptr, gUnk_FieldRenderResource_151, nullptr },
        gUnk_FieldRenderResource_152,
        gUnk_FieldRenderResource_153[0],
    },
    /* 0x21 */ {
        0x02, 0x03,
        { nullptr, gUnk_FieldRenderResource_154, nullptr },
        gUnk_FieldRenderResource_155,
        gUnk_FieldRenderResource_156[0],
    },
    /* FIELD_RENDER_PATCH_SUPERMARKET_EMPTY_ITEM_DISPLAY */ {
        0x02, 0x03,
        { nullptr, gSupermarketEmptyItemDisplayTilemap, nullptr },
        gFieldRenderBlockedTileAttributes,
        gFieldRenderBlockedPatchIndices[0],
    },
    /* 0x23 */ {
        0x09, 0x05,
        { nullptr, gUnk_FieldRenderResource_160, nullptr },
        gUnk_FieldRenderResource_161,
        gUnk_FieldRenderResource_162[0],
    },
    /* 0x24 */ {
        0x09, 0x05,
        { nullptr, gUnk_FieldRenderResource_163, nullptr },
        gUnk_FieldRenderResource_164,
        gUnk_FieldRenderResource_165[0],
    },
    /* 0x25 */ {
        0x09, 0x05,
        { nullptr, gUnk_FieldRenderResource_166, nullptr },
        gUnk_FieldRenderResource_167,
        gUnk_FieldRenderResource_168[0],
    },
    /* 0x26 */ {
        0x03, 0x04,
        { gUnk_FieldRenderResource_169, gUnk_FieldRenderResource_170, nullptr },
        gUnk_FieldRenderResource_171,
        gUnk_FieldRenderResource_172[0],
    },
    /* FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapAjaWineryMannaRoomDoorClosedTilemap, nullptr },
        gMapAjaWineryMannaRoomDoorClosedTerrainAttributes,
        gMapAjaWineryMannaRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapAjaWineryMannaRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapInnBackRoomDoorClosedTilemap, nullptr },
        gMapInnBackRoomDoorClosedTerrainAttributes,
        gMapInnBackRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapInnBackRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapInnDougRoomDoorClosedTilemap, nullptr },
        gMapInnDougRoomDoorClosedTerrainAttributes,
        gMapInnDougRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapInnDougRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapInnAnnRoomDoorClosedTilemap, nullptr },
        gMapInnAnnRoomDoorClosedTerrainAttributes,
        gMapInnAnnRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapInnAnnRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapInn2FEastDoorClosedTilemap, nullptr },
        gMapInn2FEastDoorClosedTerrainAttributes,
        gMapInn2FEastDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapInn2FEastDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapInn2FWestDoorClosedTilemap, nullptr },
        gMapInn2FWestDoorClosedTerrainAttributes,
        gMapInn2FWestDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapInn2FWestDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapClinicElliRoomDoorClosedTilemap, nullptr },
        gMapClinicElliRoomDoorClosedTerrainAttributes,
        gMapClinicElliRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapClinicElliRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapClinicDoctorRoomDoorClosedTilemap, nullptr },
        gMapClinicDoctorRoomDoorClosedTerrainAttributes,
        gMapClinicDoctorRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapClinicDoctorRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapChurchBackDoorClosedTilemap, nullptr },
        gMapChurchBackDoorClosedTerrainAttributes,
        gMapChurchBackDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapChurchBackDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapChurchConfessionalDoorClosedTilemap, nullptr },
        gMapChurchConfessionalDoorClosedTerrainAttributes,
        gMapChurchConfessionalDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapChurchConfessionalDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapSaibaraPrivateRoomDoorClosedTilemap, nullptr },
        gMapSaibaraPrivateRoomDoorClosedTerrainAttributes,
        gMapSaibaraPrivateRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapSaibaraPrivateRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_CLOSED */ {
        0x03, 0x05,
        { nullptr, gMapSupermarketBackRoomDoorClosedTilemap, nullptr },
        gMapSupermarketBackRoomDoorClosedTerrainAttributes,
        gMapSupermarketBackRoomDoorClosedTerrainGrid[0],
    },
    /* FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_OPEN */ {
        0x03, 0x05,
        { nullptr, gMapSupermarketBackRoomDoorOpenTilemap, nullptr },
        gFieldRenderClearTileAttributes,
        gFieldRenderClearPatchIndices[0],
    },
    /* FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_CLOSED */ {
        0x04, 0x04,
        { nullptr, gMapHotSpringEntranceDoorClosedTilemap, nullptr },
        nullptr,
        nullptr,
    },
    /* FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_OPEN */ {
        0x04, 0x04,
        { nullptr, gMapHotSpringEntranceDoorOpenTilemap, nullptr },
        nullptr,
        nullptr,
    },
    /* FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_CLOSED */ {
        0x04, 0x04,
        { nullptr, gMapHotSpringEntranceDoorWinterClosedTilemap, nullptr },
        nullptr,
        nullptr,
    },
    /* FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_OPEN */ {
        0x04, 0x04,
        { nullptr, gMapHotSpringEntranceDoorWinterOpenTilemap, nullptr },
        nullptr,
        nullptr,
    },
    /* FIELD_RENDER_PATCH_COOP_INCUBATOR */ {
        0x02, 0x02,
        { nullptr, gCoopIncubatorTilemapLayer1, nullptr },
        nullptr,
        nullptr,
    },
};
