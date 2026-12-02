#ifndef FIELD_RENDER_RECT_DESCRIPTORS_HH
#define FIELD_RENDER_RECT_DESCRIPTORS_HH

#include "map_data.hh"

union FieldRenderTileAttributes;

struct FieldRenderRectDescriptor
{
    u8 width;
    u8 height;
    void const * source_buffers[3];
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
