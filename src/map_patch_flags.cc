#include <bitset>
#include "map_patch_flags.hh"
#include "field_render_rect_descriptors.hh"


MapDoorPatch const gMapDoorPatches[MapPatchFlags::DOOR_COUNT] = {
    /* DOOR_AJA_WINERY_MANNA_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_AJA_WINERY_MANNA_ROOM_DOOR_OPEN], 0x15, 0x0C,
    },
    /* DOOR_INN_BACK_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_BACK_ROOM_DOOR_OPEN], 0x0A, 0x02,
    },
    /* DOOR_INN_DOUG_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_DOUG_ROOM_DOOR_OPEN], 0x24, 0x1B,
    },
    /* DOOR_INN_ANN_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_ANN_ROOM_DOOR_OPEN], 0x15, 0x1B,
    },
    /* DOOR_INN_2F_EAST */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_2F_EAST_DOOR_OPEN], 0x21, 0x19,
    },
    /* DOOR_INN_2F_WEST */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_INN_2F_WEST_DOOR_OPEN], 0x0B, 0x19,
    },
    /* DOOR_CLINIC_ELLI_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CLINIC_ELLI_ROOM_DOOR_OPEN], 0x1F, 0x10,
    },
    /* DOOR_CLINIC_DOCTOR_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CLINIC_DOCTOR_ROOM_DOOR_OPEN], 0x05, 0x10,
    },
    /* DOOR_SAIBARA_PRIVATE_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_SAIBARA_PRIVATE_ROOM_DOOR_OPEN], 0x15, 0x0E,
    },
    /* DOOR_SUPERMARKET_BACK_ROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_SUPERMARKET_BACK_ROOM_DOOR_OPEN], 0x0B, 0x02,
    },
    /* DOOR_CHURCH_BACK */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CHURCH_BACK_DOOR_OPEN], 0x25, 0x02,
    },
    /* DOOR_CHURCH_CONFESSIONAL */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_CHURCH_CONFESSIONAL_DOOR_OPEN], 0x06, 0x02,
    },
    /* DOOR_FARMHOUSE_BATHROOM */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_FARMHOUSE_BATHROOM_DOOR_OPEN], 0x01, 0x02,
    },
    /* DOOR_HOT_SPRING_ENTRANCE */ {
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_CLOSED],
        &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_OPEN], 0x69, 0x3E,
    },
};


MapPatchFlags::MapPatchFlags()
{
}

static inline bool IsDoorOpen(MapPatchFlags const & flags, u32 index)
{
    return index < MapPatchFlags::DOOR_COUNT && flags.value.test(index);
}

bool MapPatchFlags::IsClear(u32 index) const
{
    return !IsDoorOpen(*this, index);
}

EC FieldRenderPatchPlacement SelectMapDoorPatch(MapPatchFlags const & flags, u32 index, bool winter)
{
    bool open = IsDoorOpen(flags, index);

    if (open) {
        if (index == DOOR_HOT_SPRING_ENTRANCE && winter) {
            return FieldRenderPatchPlacement(
                &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_OPEN],
                gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
        }
        return FieldRenderPatchPlacement(gMapDoorPatches[index].open_patch,
            gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
    }
    if (index == DOOR_HOT_SPRING_ENTRANCE && winter) {
        return FieldRenderPatchPlacement(
            &gFieldRenderRectDescriptors[FIELD_RENDER_PATCH_HOT_SPRING_ENTRANCE_DOOR_WINTER_CLOSED],
            gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
    }
    return FieldRenderPatchPlacement(gMapDoorPatches[index].closed_patch,
        gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
}

void MapPatchFlags::Set(u32 index)
{
    if (index < MapPatchFlags::DOOR_COUNT)
        value.set(index);
}

void MapPatchFlags::Clear(u32 index)
{
    if (index < MapPatchFlags::DOOR_COUNT)
        value.reset(index);
}

void MapPatchFlags::ClearAll()
{
    value.reset();
}
