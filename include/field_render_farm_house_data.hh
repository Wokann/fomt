#ifndef FIELD_RENDER_FARM_HOUSE_DATA_HH
#define FIELD_RENDER_FARM_HOUSE_DATA_HH

#include "field_render_rect_descriptors.hh"

// QueueMapTilePatch reads the destination tile and source pointer from these
// records.  The two bytes after destination_tile are compiler alignment for
// the pointer, not an independently meaningful ROM field.
struct FarmHouseTilePatchDescriptor
{
    u16 destination_tile;
    u8 const * frame_data;
};


// The native frame stream begins with two halfwords; tile bytes follow.
struct MapTilePatchFrameHeader {
    u16 tiles_per_frame;
    u16 frame_count;
};


// Native timers compare elapsed updates against frame_duration at +0x08.
// The animation frame count is read from frame_data, not from this field.
// Pointer alignment and tail alignment are natural structure padding.
struct FarmHouseTilePatchAnimationDescriptor
{
    FarmHouseTilePatchDescriptor patch;
    u16 frame_duration;
};


// Each native consumer addresses these records independently. Numbered
// names preserve physical order without guessing their visual roles.
extern FarmHouseTilePatchDescriptor const gMapTilePatch0;
extern FarmHouseTilePatchDescriptor const gMapTilePatch1;
extern FarmHouseTilePatchDescriptor const gMapTilePatch2;
extern FarmHouseTilePatchDescriptor const gMapTilePatch3;
extern FarmHouseTilePatchDescriptor const gMapTilePatch4;
extern FarmHouseTilePatchDescriptor const gMapTilePatch5;
extern FarmHouseTilePatchDescriptor const gFarmhouseStockingTilePatch;
extern FarmHouseTilePatchAnimationDescriptor const gFarmRiverTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gFarmRiverWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankWinterTileAnimation;
extern FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositWinterTilePatch;
extern FarmHouseTilePatchDescriptor const gIndoorShipmentBoxDepositTilePatch;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gChurchSideWallTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gLakeMineEntranceWaterTileAnimation;

// These contiguous records follow gFarmHouseVisualDescriptors in ROM.
// Native drawing and timer updates address them independently, not through
// an indexed table. Keep neutral names until their visual roles are known.
extern FarmHouseTilePatchAnimationDescriptor const gMapTilePatchAnimation0;
extern FarmHouseTilePatchAnimationDescriptor const gMapTilePatchAnimation1;

// These records start with the exact 0x18-byte tile-patch layout consumed by
// func_080A5BD8.  Native setup also passes unk_18 to Unpack and derives a VRAM
// destination from unk_1C.  The remaining resource fields are preserved with
// deliberately neutral names until their higher-level roles are recovered.
struct FarmHouseVisualDescriptor
{
    FieldRenderRectDescriptor tile_patch;
    u8 const * unk_18;
    u32 unk_1C;
    u8 const * unk_20[2];
    u8 unk_28;
    u8 unk_29;
};

extern FarmHouseVisualDescriptor const gFarmHouseVisualDescriptors[7];

#endif // FIELD_RENDER_FARM_HOUSE_DATA_HH
