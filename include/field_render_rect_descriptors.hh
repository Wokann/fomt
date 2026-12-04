#ifndef FIELD_RENDER_RECT_DESCRIPTORS_HH
#define FIELD_RENDER_RECT_DESCRIPTORS_HH

#include "map_data.hh"

union FieldRenderTileAttributes;

struct FieldRenderRectDescriptor
{
    u8 width;
    u8 height;
    void const * tilemap_layers[3];
    FieldRenderTileAttributes const * terrain_attributes;
    u8 const * terrain_indices;
};

struct FieldRenderPatchPlacement
{
    FieldRenderPatchPlacement(FieldRenderRectDescriptor const * patch, u32 x, u32 y)
        : patch(patch), x(x), y(y) {}

    FieldRenderRectDescriptor const * patch;
    u32 x;
    u32 y;
};


enum FieldRenderPatchIndex
{
    FIELD_RENDER_PATCH_FARMHOUSE_CLOCK_MENU          = 0x00,
    FIELD_RENDER_PATCH_FARMHOUSE_CLOCK_RESTORE       = 0x01,
    FIELD_RENDER_PATCH_FARMHOUSE_COOKING_MENU        = 0x02,
    FIELD_RENDER_PATCH_FARMHOUSE_COOKING_RESTORE     = 0x03,
    FIELD_RENDER_PATCH_FARMHOUSE_RECIPE_MENU         = 0x04,
    FIELD_RENDER_PATCH_FARMHOUSE_RECIPE_RESTORE      = 0x05,
    FIELD_RENDER_PATCH_FARMHOUSE_RECORD_PLAYER_WITH_ALBUM = 0x07,
    FIELD_RENDER_PATCH_FARMHOUSE_RECORD_PLAYER_EMPTY = 0x08,
    FIELD_RENDER_PATCH_BARN_FEED_TROUGH              = 0x15,
    FIELD_RENDER_PATCH_COOP_FEED_TROUGH              = 0x16,
    FIELD_RENDER_PATCH_COOP_INCUBATOR                = 0x43,
};

enum
{
    // Fourteen named building variants precede this remaining array.
    FIELD_RENDER_RECT_DESCRIPTOR_COUNT = 68,
};

extern FieldRenderRectDescriptor const gFarmHouseLevel0Patch;
extern FieldRenderRectDescriptor const gFarmHouseLevel0WinterPatch;
extern FieldRenderRectDescriptor const gFarmHouseLevel1Patch;
extern FieldRenderRectDescriptor const gFarmHouseLevel1WinterPatch;
extern FieldRenderRectDescriptor const gFarmHouseLevel2Patch;
extern FieldRenderRectDescriptor const gFarmHouseLevel2WinterPatch;
extern FieldRenderRectDescriptor const gBarnLevel0Patch;
extern FieldRenderRectDescriptor const gBarnLevel0WinterPatch;
extern FieldRenderRectDescriptor const gBarnLevel1Patch;
extern FieldRenderRectDescriptor const gBarnLevel1WinterPatch;
extern FieldRenderRectDescriptor const gCoopLevel0Patch;
extern FieldRenderRectDescriptor const gCoopLevel0WinterPatch;
extern FieldRenderRectDescriptor const gCoopLevel1Patch;
extern FieldRenderRectDescriptor const gCoopLevel1WinterPatch;

extern FieldRenderRectDescriptor const gFieldRenderRectDescriptors[FIELD_RENDER_RECT_DESCRIPTOR_COUNT];

#endif // FIELD_RENDER_RECT_DESCRIPTORS_HH
