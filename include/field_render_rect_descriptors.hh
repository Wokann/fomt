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
    FIELD_RENDER_PATCH_SUPERMARKET_EMPTY_ITEM_DISPLAY = 0x22,
    FIELD_RENDER_PATCH_COOP_INCUBATOR                = 0x43,

    FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_OPEN          = 0x10,
    FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_CLOSED        = 0x11,
    FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_CLOSED     = 0x27,
    FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_OPEN       = 0x28,
    FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_CLOSED             = 0x29,
    FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_OPEN               = 0x2A,
    FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_CLOSED             = 0x2B,
    FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_OPEN               = 0x2C,
    FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_CLOSED              = 0x2D,
    FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_OPEN                = 0x2E,
    FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_CLOSED               = 0x2F,
    FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_OPEN                 = 0x30,
    FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_CLOSED               = 0x31,
    FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_OPEN                 = 0x32,
    FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_CLOSED          = 0x33,
    FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_OPEN            = 0x34,
    FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_CLOSED        = 0x35,
    FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_OPEN          = 0x36,
    FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_CLOSED               = 0x37,
    FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_OPEN                 = 0x38,
    FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_CLOSED       = 0x39,
    FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_OPEN         = 0x3A,
    FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_CLOSED      = 0x3B,
    FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_OPEN        = 0x3C,
    FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_CLOSED     = 0x3D,
    FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_OPEN       = 0x3E,
    FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_CLOSED       = 0x3F,
    FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_OPEN         = 0x40,
    FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_CLOSED = 0x41,
    FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_OPEN   = 0x42,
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
