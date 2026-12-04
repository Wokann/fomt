#include "map_terrain.hh"
#include "unknown_types.hh"
#include "data/scripts/fomt_scripts.mary.h"

extern "C" bool IsMapTerrainBoxBlocked(MapTerrainView const & map, Box const & box)
{
    i32 left = box.x1 >> 3;
    i32 right = (box.x2 + 7) >> 3;
    i32 top = box.y1 >> 3;
    i32 bottom = (box.y2 + 7) >> 3;
    FieldRenderTileAttributes const * attributes = map.attributes;
    u32 width = map.width;
    if (attributes != nullptr && left >= 0 && right <= width && top >= 0 && bottom <= map.height) {
        u8 const * indices = map.indices;
        for (i32 y = top; y < bottom; ++y) {
            for (i32 x = left; x < right; ++x) {
                FieldRenderTileAttributes const & tile = attributes[indices != nullptr
                    ? indices[x + y * width] : x + y * width];
                if (tile.fields.blocks_movement || tile.fields.water)
                    return true;
            }
        }
        return false;
    }
    return true;
}

extern "C" void ClipMapTerrainMovement(MapTerrainView const & map, Box const & box,
    i32 * down, i32 * up, i32 * left, i32 * right)
{
    i32 first_x = box.x1 >> 3;
    i32 end_x = (box.x2 + 7) >> 3;
    i32 first_y = box.y1 >> 3;
    i32 end_y = (box.y2 + 7) >> 3;
    FieldRenderTileAttributes const * attributes = map.attributes;
    i32 width = map.width;
    u8 const * indices = map.indices;

    if (down != 0) {
        i32 limit = *down;
        i32 distance = (end_y << 3) - box.y2;
        if (distance < limit) {
            i32 last_row = map.height - 1;
            for (i32 y = end_y; y <= last_row; ++y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto down_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto down_done;
            }
down_blocked:
            *down = distance;
        }
    }
down_done:

    if (up != 0) {
        i32 limit = *up;
        i32 distance = (first_y << 3) - box.y1;
        if (distance > limit) {
            for (i32 y = first_y - 1; y >= 0; --y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto up_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto up_done;
            }
up_blocked:
            *up = distance;
        }
    }
up_done:

    if (left != 0) {
        i32 limit = *left;
        i32 distance = (first_x << 3) - box.x1;
        if (distance > limit) {
            for (i32 x = first_x - 1; x >= 0; --x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto left_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto left_done;
            }
left_blocked:
            *left = distance;
        }
    }
left_done:

    if (right != 0) {
        i32 limit = *right;
        i32 distance = (end_x << 3) - box.x2;
        if (distance < limit) {
            i32 last_column = width - 1;
            for (i32 x = end_x; x <= last_column; ++x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto right_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto right_done;
            }
right_blocked:
            *right = distance;
        }
    }
right_done:
    return;
}

extern "C" void ClipMapTerrainMovementIgnoringWater(MapTerrainView const & map, Box const & box,
    i32 * down, i32 * up, i32 * left, i32 * right)
{
    i32 first_x = box.x1 >> 3;
    i32 end_x = (box.x2 + 7) >> 3;
    i32 first_y = box.y1 >> 3;
    i32 end_y = (box.y2 + 7) >> 3;
    FieldRenderTileAttributes const * attributes = map.attributes;
    i32 width = map.width;
    u8 const * indices = map.indices;

    if (down != 0) {
        i32 limit = *down;
        i32 distance = (end_y << 3) - box.y2;
        if (distance < limit) {
            i32 last_row = map.height - 1;
            for (i32 y = end_y; y <= last_row; ++y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto down_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto down_done;
            }
down_blocked:
            *down = distance;
        }
    }
down_done:

    if (up != 0) {
        i32 limit = *up;
        i32 distance = (first_y << 3) - box.y1;
        if (distance > limit) {
            for (i32 y = first_y - 1; y >= 0; --y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto up_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto up_done;
            }
up_blocked:
            *up = distance;
        }
    }
up_done:

    if (left != 0) {
        i32 limit = *left;
        i32 distance = (first_x << 3) - box.x1;
        if (distance > limit) {
            for (i32 x = first_x - 1; x >= 0; --x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto left_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto left_done;
            }
left_blocked:
            *left = distance;
        }
    }
left_done:

    if (right != 0) {
        i32 limit = *right;
        i32 distance = (end_x << 3) - box.x2;
        if (distance < limit) {
            i32 last_column = width - 1;
            for (i32 x = end_x; x <= last_column; ++x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto right_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto right_done;
            }
right_blocked:
            *right = distance;
        }
    }
right_done:
    return;
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "    .align 2, 0\n"
    "\n"
    "    @ All tiles intersecting [x-6,x+5] x [y-8,y+3] must be water.\n"
    "    @ The invalid/null-view paths return false. C++ matching is pending.\n"
    "\n"
    "\n"
    "\tthumb_func_start IsMapTerrainFootprintOnWater\n"
    "IsMapTerrainFootprintOnWater:\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tadds r4, r0, #0\n"
    "\tadds r0, r2, #0\n"
    "\tsubs r0, #8\n"
    "\tasrs r3, r0, #3\n"
    "\tsubs r0, r1, #6\n"
    "\tasrs r0, r0, #3\n"
    "\tmov sl, r0\n"
    "\tadds r2, #3\n"
    "\tasrs r2, r2, #3\n"
    "\tmov r8, r2\n"
    "\tadds r1, #5\n"
    "\tasrs r7, r1, #3\n"
    "\tcmp r3, r8\n"
    "\tbgt .Lwater_footprint_fail\n"
    "\tcmp sl, r7\n"
    "\tbgt .Lwater_footprint_fail\n"
    "\tldrh r0, [r4, #8]\n"
    "\tmov sb, r0\n"
    "\tcmp r3, #0\n"
    "\tblt .Lwater_footprint_fail\n"
    "\tmov r1, sl\n"
    "\tcmp r1, #0\n"
    "\tblt .Lwater_footprint_fail\n"
    "\tldrh r0, [r4, #0xa]\n"
    "\tcmp r8, r0\n"
    "\tbhs .Lwater_footprint_fail\n"
    "\tcmp r7, sb\n"
    "\tbhs .Lwater_footprint_fail\n"
    "\tldr r6, [r4]\n"
    "\tcmp r6, #0\n"
    "\tbne .Lwater_footprint_scan\n"
    ".Lwater_footprint_fail:\n"
    "\tmovs r0, #0\n"
    "\tb .Lwater_footprint_return\n"
    ".Lwater_footprint_scan:\n"
    "\tldr r4, [r4, #4]\n"
    "\tmov ip, r4\n"
    "\tadds r5, r3, #0\n"
    "\tcmp r5, r8\n"
    "\tbgt .Lwater_footprint_success\n"
    "\tmov r4, sb\n"
    "\tmuls r4, r5, r4\n"
    ".Lwater_footprint_row:\n"
    "\tmov r3, sl\n"
    "\tcmp r3, r7\n"
    "\tbgt .Lwater_footprint_next_row\n"
    "\tadds r0, r3, r4\n"
    "\tlsls r2, r0, #2\n"
    "\tmov r1, ip\n"
    "\tadds r0, r4, r1\n"
    "\tadds r1, r3, r0\n"
    ".Lwater_footprint_column:\n"
    "\tmov r0, ip\n"
    "\tcmp r0, #0\n"
    "\tbeq .Lwater_footprint_direct\n"
    "\tldrb r0, [r1]\n"
    "\tlsls r0, r0, #2\n"
    "\tadds r0, r6, r0\n"
    "\tb .Lwater_footprint_test\n"
    ".Lwater_footprint_direct:\n"
    "\tadds r0, r6, r2\n"
    ".Lwater_footprint_test:\n"
    "\tldr r0, [r0]\n"
    "\tlsls r0, r0, #0x1e\n"
    "\tcmp r0, #0\n"
    "\tbge .Lwater_footprint_fail\n"
    "\tadds r2, #4\n"
    "\tadds r1, #1\n"
    "\tadds r3, #1\n"
    "\tcmp r3, r7\n"
    "\tble .Lwater_footprint_column\n"
    ".Lwater_footprint_next_row:\n"
    "\tadd r4, sb\n"
    "\tadds r5, #1\n"
    "\tcmp r5, r8\n"
    "\tble .Lwater_footprint_row\n"
    ".Lwater_footprint_success:\n"
    "\tmovs r0, #1\n"
    ".Lwater_footprint_return:\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r1}\n"
    "\tbx r1\n"
);

// Terrain attribute dictionaries and index grids follow their physical ROM order.
// Byte-grid tail alignment is not an extra row or an attribute record.

FieldRenderTileAttributes const gUnk_FieldRenderResource_146[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0091_LocationTransition_EnterMountainCottage } },
};

u8 const gUnk_FieldRenderResource_147[][17] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 0, 0, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/mothers_hill_middle/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_120[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { false, false, EventScript_0092_LocationTransition_EnterLakeMineWithFloorGeneration, 0x0000 } },
    { { false, true, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0087_CollectibleEvent_CollectPowerBerry } },
};

u8 const gUnk_FieldRenderResource_121[][42] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2 },
    { 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2 },
    { 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2 },
    { 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3 },
    { 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 2, 2, 2, 3, 3, 3, 3, 3, 3 },
    { 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3 },
    { 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3 },
    { 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 4, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3 },
    { 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3 },
    { 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 1, 1, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3 },
    { 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 1, 1, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3 },
    { 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 1, 1, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3 },
    { 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3 },
    { 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3 },
    { 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/horse_stable/terrain.inc"

#include "data/maps/mineral_beach/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_137[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0101_LocationInteraction_InspectParasol } },
    { { true, true, 0x0000, 0x0000 } },
};

u8 const gUnk_FieldRenderResource_138[][22] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_130[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { false, true, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0102_LocationInteraction_InspectSnowman } },
    { { true, false, 0x0000, EventScript_0107_LocationTransition_EnterBeachCottageWithFestivalExitGuardAndEventStateCleanup } },
};

u8 const gUnk_FieldRenderResource_131[][17] ALIGN(4) = {
    { 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1 },
    { 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1 },
    { 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1 },
    { 0, 0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 1 },
    { 0, 0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 1 },
    { 0, 0, 1, 1, 1, 2, 2, 2, 4, 4, 4, 2, 2, 2, 2, 0, 1 },
    { 0, 0, 1, 1, 1, 2, 2, 2, 4, 4, 4, 2, 2, 2, 2, 0, 1 },
    { 0, 0, 1, 1, 1, 3, 3, 2, 4, 4, 4, 2, 2, 3, 3, 0, 1 },
    { 0, 0, 1, 1, 1, 3, 3, 0, 0, 0, 0, 0, 0, 3, 3, 0, 1 },
    { 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_141[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0104_FestivalEvent_FrisbeeTournament_StartChoice } },
};

u8 const gUnk_FieldRenderResource_142[][6] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/poultry_farm_house_1f/terrain.inc"

#include "data/maps/poultry_farm_house_2f/terrain.inc"

FieldRenderTileAttributes const gMapChurchConfessionalDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0139_LocationInteraction_ChurchConfessional } },
};

u8 const gMapChurchConfessionalDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapChurchBackDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0136_LocationTransition_EnterBehindChurchWithAccessGuard } },
};

u8 const gMapChurchBackDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/church/terrain.inc"

#include "data/maps/zack_house/terrain.inc"

FieldRenderTileAttributes const gCoopLevel1PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0167_LocationTransition_EnterChickenCoopWithHorseRestriction } },
};

u8 const gCoopLevel1PatchTerrainGrid[][17] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gCoopLevel0PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0167_LocationTransition_EnterChickenCoopWithHorseRestriction } },
};

u8 const gCoopLevel0PatchTerrainGrid[][9] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/farm/terrain.inc"

FieldRenderTileAttributes const gFarmHouseLevel2PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0168_LocationTransition_EnterFarmhouseSecondExtensionWithDailyEventDispatch } },
};

u8 const gFarmHouseLevel2PatchTerrainGrid[][24] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmHouseLevel1PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0169_LocationTransition_EnterFarmhouseFirstExtensionWithHorseRestriction } },
};

u8 const gFarmHouseLevel1PatchTerrainGrid[][16] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmHouseLevel0PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0170_LocationTransition_EnterFarmhouseOriginalWithHorseRestriction } },
};

u8 const gFarmHouseLevel0PatchTerrainGrid[][8] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gBarnLevel1PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0171_LocationInteraction_BlockFarmExitWhileRidingHorse } },
};

u8 const gBarnLevel1PatchTerrainGrid[][22] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gBarnLevel0PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0171_LocationInteraction_BlockFarmExitWhileRidingHorse } },
};

u8 const gBarnLevel0PatchTerrainGrid[][12] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/forest/terrain.inc"

#include "data/maps/ellen_house/terrain.inc"

#include "data/maps/supermarket_back_room/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_155[] = {
    { { true, false, 0x0000, EventScript_0470_ShopEvent_Supermarket_BlueFeatherPurchase } },
};

u8 const gUnk_FieldRenderResource_156[][2] ALIGN(4) = {
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

FieldRenderTileAttributes const gMapSupermarketBackRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0205_LocationTransition_EnterSupermarketBackRoomWithAccessGuard } },
};

u8 const gMapSupermarketBackRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/supermarket/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_152[] = {
    { { true, false, 0x0000, EventScript_0479_ShopEvent_Rucksack_PurchaseChoice } },
};

u8 const gUnk_FieldRenderResource_153[][2] ALIGN(4) = {
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_167[] = {
    { { true, false, 0x0000, EventScript_0468_ShopEvent_Supermarket_OpenEntry01 } },
};

u8 const gUnk_FieldRenderResource_168[][9] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_161[] = {
    { { true, false, 0x0000, EventScript_0480_ShopEvent_Supermarket_OpenEntry02 } },
};

u8 const gUnk_FieldRenderResource_162[][9] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_164[] = {
    { { true, false, 0x0000, EventScript_0481_ShopEvent_Supermarket_OpenEntry03 } },
};

u8 const gUnk_FieldRenderResource_165[][9] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_108[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0220_LocationInteraction_InspectMayonnaiseMaker } },
};

u8 const gUnk_FieldRenderResource_109[][3] ALIGN(4) = {
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 0, 0, 0 },
};

#include "data/maps/chicken_coop_upgrade_1/terrain.inc"

#include "data/maps/chicken_coop/terrain.inc"

#include "data/maps/mountain_cottage/terrain.inc"

#include "data/maps/mineral_clinic_1f/terrain.inc"

FieldRenderTileAttributes const gMapClinicDoctorRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0239_LocationInteraction_ClinicDoctorRoomLocked } },
};

u8 const gMapClinicDoctorRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapClinicElliRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0240_LocationInteraction_ClinicElliRoomLocked } },
};

u8 const gMapClinicElliRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/mineral_clinic_2f/terrain.inc"

FieldRenderTileAttributes const gMapInnBackRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0271_LocationTransition_EnterInnBackRoomWithEventDispatch } },
};

u8 const gMapInnBackRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/inn_1f/terrain.inc"

FieldRenderTileAttributes const gMapInnAnnRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0258_LocationInteraction_InnAnnRoomLocked } },
};

u8 const gMapInnAnnRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapInnDougRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0259_LocationInteraction_InnDougRoomLocked } },
};

u8 const gMapInnDougRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/inn_back_room/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_171[] = {
    { { true, false, 0x0000, EventScript_0465_NPCEvent_Van_ShopCounter } },
};

u8 const gUnk_FieldRenderResource_172[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapInn2FWestDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0274_LocationInteraction_OpenInnDoorEntity05 } },
};

u8 const gMapInn2FWestDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapInn2FEastDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0275_LocationInteraction_OpenInnDoorEntity04 } },
};

u8 const gMapInn2FEastDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/inn_2f/terrain.inc"

#include "data/maps/basil_house_1f/terrain.inc"

#include "data/maps/basil_house_2f/terrain.inc"

#include "data/maps/library_1f/terrain.inc"

#include "data/maps/library_2f/terrain.inc"

#include "data/maps/harvest_sprites_hut/terrain.inc"

#include "data/maps/mayor_house/terrain.inc"

FieldRenderTileAttributes const gMapFarmhouseBathroomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0341_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice } },
};

u8 const gMapFarmhouseBathroomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_090[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0343_NPCEvent_Spouse_BedtimeDialogue } },
};

u8 const gUnk_FieldRenderResource_091[][6] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_100[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { false, false, 0x0000, EventScript_0354_LocationInteraction_FarmhouseStockingGiftCollection } },
    { { true, false, 0x0000, EventScript_0347_SystemMenu_CalendarDateAndTimeDisplay } },
};

u8 const gUnk_FieldRenderResource_101[][3] ALIGN(4) = {
    { 1, 2, 2 },
    { 1, 2, 2 },
    { 1, 2, 2 },
    { 1, 2, 2 },
    { 0, 2, 2 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_084[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0349_SystemMenu_Kitchen } },
};

u8 const gUnk_FieldRenderResource_085[][10] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
    { 1, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
    { 0, 2, 2, 2, 2, 2, 2, 2, 2, 0 },
    { 0, 2, 2, 2, 2, 2, 2, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/farmhouse_upgrade_2/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_097[] = {
    { { true, false, 0x0000, EventScript_0350_SystemEvent_PlayerConditionTimeAndWeatherMessages } },
};

u8 const gUnk_FieldRenderResource_098[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/farmhouse_upgrade_1/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_072[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0351_LocationInteraction_RecordPlayer } },
};

u8 const gUnk_FieldRenderResource_073[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
};

FieldRenderTileAttributes const gFarmhouseRecordPlayerEmptyTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0351_LocationInteraction_RecordPlayer } },
};

u8 const gFarmhouseRecordPlayerEmptyTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
};

FieldRenderTileAttributes const gFarmhouseRecordPlayerWithAlbumTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0351_LocationInteraction_RecordPlayer } },
};

u8 const gFarmhouseRecordPlayerWithAlbumTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
};

FieldRenderTileAttributes const gFarmhouseCookingRestoreTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0352_SystemMenu_OpenToolChest } },
};

u8 const gFarmhouseCookingRestoreTerrainGrid[][4] ALIGN(4) = {
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseCookingMenuTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
};

u8 const gFarmhouseCookingMenuTerrainGrid[][4] ALIGN(4) = {
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseRecipeRestoreTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0353_SystemMenu_OpenRefrigerator } },
};

u8 const gFarmhouseRecipeRestoreTerrainGrid[][4] ALIGN(4) = {
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseRecipeMenuTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
};

u8 const gFarmhouseRecipeMenuTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_087[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0531_LocationInteraction_Fireplace } },
};

u8 const gUnk_FieldRenderResource_088[][6] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 2, 2, 1, 1 },
    { 1, 1, 2, 2, 1, 1 },
    { 1, 1, 2, 2, 1, 1 },
    { 0, 1, 2, 2, 1, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/farmhouse/terrain.inc"

FieldRenderTileAttributes const gFarmhouseClockRestoreTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0357_SystemMenu_OpenShelfWithRareOuchMessage } },
};

u8 const gFarmhouseClockRestoreTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 1, 1, 1, 0 },
    { 1, 1, 1, 0 },
    { 1, 1, 1, 0 },
};

FieldRenderTileAttributes const gFarmhouseClockMenuTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
};

u8 const gFarmhouseClockMenuTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 1, 1, 1, 0 },
    { 1, 1, 1, 0 },
};

FieldRenderTileAttributes const gUnk_FieldRenderResource_094[] = {
    { { true, false, 0x0000, EventScript_0359_LocationInteraction_FarmhouseVaseFlowerDiscardChoice } },
};

u8 const gUnk_FieldRenderResource_095[][2] ALIGN(4) = {
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

#include "data/maps/behind_church/terrain.inc"

#include "data/maps/north_side_town/terrain.inc"

#include "data/maps/aja_winery_1f/terrain.inc"

FieldRenderTileAttributes const gMapAjaWineryMannaRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0395_LocationInteraction_AjaWineryMannaRoomLocked } },
};

u8 const gMapAjaWineryMannaRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/aja_winery_2f/terrain.inc"

#include "data/maps/mine_starting_floor/terrain.inc"

#include "data/maps/mine_floor_multiple_of_five/terrain.inc"

#include "data/maps/mine_floor_multiple_of_three/terrain.inc"

#include "data/maps/mine_standard_floor/terrain.inc"

#include "data/maps/lake_mine_entrance/terrain.inc"

#include "data/maps/lake_mine_underground_lake/terrain.inc"

FieldRenderTileAttributes const gUnk_FarmHouseVisualResource_002[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0404_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice } },
};

u8 const gUnk_FarmHouseVisualResource_003[][6] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/rose_square/terrain.inc"

FieldRenderTileAttributes const gUnk_FarmHouseVisualResource_008[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0406_FestivalEvent_NewYearCelebration_StartChoice } },
};

u8 const gUnk_FarmHouseVisualResource_009[][21] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FarmHouseVisualResource_032[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0407_LocationInteraction_InspectPestleAndMortar } },
};

u8 const gUnk_FarmHouseVisualResource_033[][4] ALIGN(4) = {
    { 0, 1, 1, 0 },
    { 0, 1, 1, 0 },
    { 0, 1, 1, 1 },
    { 0, 1, 1, 1 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FarmHouseVisualResource_039[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
};

u8 const gUnk_FarmHouseVisualResource_040[][12] ALIGN(4) = {
    { 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FarmHouseVisualResource_020[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
};

u8 const gUnk_FarmHouseVisualResource_021[][13] ALIGN(4) = {
    { 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
    { 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gUnk_FarmHouseVisualResource_026[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
};

u8 const gUnk_FarmHouseVisualResource_027[][24] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/aja_winery_storage_1f/terrain.inc"

#include "data/maps/aja_winery_storage_b1f/terrain.inc"

#include "data/maps/beach_house/terrain.inc"

#include "data/maps/kai_restaurant/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_116[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0441_LocationInteraction_InspectCheeseMaker } },
};

u8 const gUnk_FieldRenderResource_117[][3] ALIGN(4) = {
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 0, 0, 0 },
};

#include "data/maps/barn_upgrade_1/terrain.inc"

#include "data/maps/barn/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_112[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0463_LocationInteraction_InspectYarnMakerPlaceWoolInHere } },
};

u8 const gUnk_FieldRenderResource_113[][3] ALIGN(4) = {
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapSaibaraPrivateRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0513_LocationInteraction_SaibaraPrivateRoomDoor } },
};

u8 const gMapSaibaraPrivateRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/blacksmith/terrain.inc"

#include "data/maps/south_side_town/terrain.inc"

FieldRenderTileAttributes const gUnk_FieldRenderResource_124[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0509_LocationInteraction_InspectPlayerCottageSign } },
    { { true, false, 0x0000, EventScript_0529_LocationTransition_EnterTownCottage } },
};

u8 const gUnk_FieldRenderResource_125[][14] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/mothers_hill_summit/terrain.inc"

#include "data/maps/town_cottage/terrain.inc"

#include "data/maps/tutorial_animal_field/terrain.inc"

#include "data/maps/gotz_house/terrain.inc"

#include "data/maps/yodel_ranch_house_1f/terrain.inc"

#include "data/maps/yodel_ranch_house_2f/terrain.inc"
