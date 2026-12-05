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


// The data table and the C++ and assembly callers share these indices.
#define FIELD_RENDER_PATCH_FARMHOUSE_CLOCK_MENU                   0x00
#define FIELD_RENDER_PATCH_FARMHOUSE_CLOCK_RESTORE                0x01
#define FIELD_RENDER_PATCH_FARMHOUSE_COOKING_MENU                 0x02
#define FIELD_RENDER_PATCH_FARMHOUSE_COOKING_RESTORE              0x03
#define FIELD_RENDER_PATCH_FARMHOUSE_RECIPE_MENU                  0x04
#define FIELD_RENDER_PATCH_FARMHOUSE_RECIPE_RESTORE               0x05
#define FIELD_RENDER_PATCH_FARMHOUSE_RECORD_PLAYER_ABSENT         0x06
#define FIELD_RENDER_PATCH_FARMHOUSE_RECORD_PLAYER_WITH_ALBUM     0x07
#define FIELD_RENDER_PATCH_FARMHOUSE_RECORD_PLAYER_EMPTY          0x08
#define FIELD_RENDER_PATCH_FARMHOUSE_KITCHEN                      0x09
#define FIELD_RENDER_PATCH_FARMHOUSE_FIREPLACE                    0x0A
#define FIELD_RENDER_PATCH_FARMHOUSE_LARGE_BED                    0x0B
#define FIELD_RENDER_PATCH_FARMHOUSE_CARPET                       0x0C
#define FIELD_RENDER_PATCH_FARMHOUSE_VASE                         0x0D
#define FIELD_RENDER_PATCH_FARMHOUSE_MIRROR                       0x0E
#define FIELD_RENDER_PATCH_FARMHOUSE_CLOCK                        0x0F
#define FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_OPEN           0x10
#define FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_CLOSED         0x11
#define FIELD_RENDER_PATCH_COOP_MAYONNAISE_MAKER                  0x12
#define FIELD_RENDER_PATCH_BARN_YARN_MAKER                        0x13
#define FIELD_RENDER_PATCH_BARN_CHEESE_MAKER                      0x14
#define FIELD_RENDER_PATCH_BARN_FEED_TROUGH                       0x15
#define FIELD_RENDER_PATCH_COOP_FEED_TROUGH                       0x16
#define FIELD_RENDER_PATCH_MOTHERS_HILL_FROZEN_LAKE               0x17
#define FIELD_RENDER_PATCH_TOWN_COTTAGE_EXTERIOR                  0x18
#define FIELD_RENDER_PATCH_TOWN_COTTAGE_EXTERIOR_WINTER           0x19
#define FIELD_RENDER_PATCH_BEACH_COTTAGE_EXTERIOR                 0x1A
#define FIELD_RENDER_PATCH_BEACH_COTTAGE_EXTERIOR_WINTER          0x1B
#define FIELD_RENDER_PATCH_MINERAL_BEACH_PARASOLS                 0x1C
#define FIELD_RENDER_PATCH_MINERAL_BEACH_FRISBEE_COUNTER         0x1D
#define FIELD_RENDER_PATCH_MOUNTAIN_COTTAGE_EXTERIOR              0x1E
#define FIELD_RENDER_PATCH_MOUNTAIN_COTTAGE_EXTERIOR_WINTER       0x1F
#define FIELD_RENDER_PATCH_SUPERMARKET_RUCKSACK_DISPLAY           0x20
#define FIELD_RENDER_PATCH_SUPERMARKET_BLUE_FEATHER_DISPLAY       0x21
#define FIELD_RENDER_PATCH_SUPERMARKET_EMPTY_ITEM_DISPLAY         0x22
#define FIELD_RENDER_PATCH_SUPERMARKET_SPRING_DISPLAY             0x23
#define FIELD_RENDER_PATCH_SUPERMARKET_SUMMER_DISPLAY             0x24
#define FIELD_RENDER_PATCH_SUPERMARKET_FALL_DISPLAY               0x25
#define FIELD_RENDER_PATCH_INN_2F_VAN_COUNTER                     0x26
#define FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_CLOSED      0x27
#define FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_OPEN        0x28
#define FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_CLOSED              0x29
#define FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_OPEN                0x2A
#define FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_CLOSED              0x2B
#define FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_OPEN                0x2C
#define FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_CLOSED               0x2D
#define FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_OPEN                 0x2E
#define FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_CLOSED                0x2F
#define FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_OPEN                  0x30
#define FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_CLOSED                0x31
#define FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_OPEN                  0x32
#define FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_CLOSED           0x33
#define FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_OPEN             0x34
#define FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_CLOSED         0x35
#define FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_OPEN           0x36
#define FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_CLOSED                0x37
#define FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_OPEN                  0x38
#define FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_CLOSED        0x39
#define FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_OPEN          0x3A
#define FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_CLOSED       0x3B
#define FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_OPEN         0x3C
#define FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_CLOSED      0x3D
#define FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_OPEN        0x3E
#define FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_CLOSED        0x3F
#define FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_OPEN          0x40
#define FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_CLOSED 0x41
#define FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_OPEN   0x42
#define FIELD_RENDER_PATCH_COOP_INCUBATOR                         0x43

#define FIELD_RENDER_RECT_DESCRIPTOR_COUNT (FIELD_RENDER_PATCH_COOP_INCUBATOR + 1)

// Native descriptor records contain two size bytes and five pointers.
#define FIELD_RENDER_PATCH_ASM_ADDRESS(index) \
    "gFieldRenderRectDescriptors + " STRINGIFY((index) * 24)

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
