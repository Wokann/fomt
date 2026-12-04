#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define INTRO_TITLE_SCREEN_TILE_FILES \
    "graphics/de/intro_title_screen/title_tiles.8bpp", \
    "graphics/de/intro_title_screen/title_frame_tiles.4bpp"
#define INTRO_TITLE_SCREEN_PALETTE_FILES \
    "graphics/de/intro_title_screen/title_logo_palette.gbapal", \
    "graphics/de/intro_title_screen/title_frame_palettes.gbapal"

const struct IntroTitleScreenArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[8];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[10];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[49];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(INTRO_TITLE_SCREEN_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(INTRO_TITLE_SCREEN_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[16];
} gIntroTitleScreenArchive ALIGN(4) = {
    .selection_count = ARRAY_COUNT(gIntroTitleScreenArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1,  0 },
        { 1,  1 },
        { 4,  2 },
        { 2,  6 },
        { 1,  8 },
        { 4,  9 },
        { 2, 13 },
        { 1, 15 },
    },
    .group_count = ARRAY_COUNT(gIntroTitleScreenArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 17,  0, 474,   0, 16,  0, 0, 0 },
        {  4, 17,  16, 474,  1, 16, 0, 0 },
        {  4, 21,  16, 474,  1, 16, 0, 0 },
        {  4, 25,  16, 474,  1, 16, 0, 0 },
        {  0,  0,   0,   0,  0,  0, 0, 0 },
        {  4, 29,  21, 490,  1, 17, 0, 0 },
        {  4, 33,  21, 490,  1, 17, 0, 0 },
        {  4, 37,  21, 490,  1, 17, 0, 0 },
        {  0,  0,   0,   0,  0,  0, 0, 0 },
        {  8, 41,  60, 511,  1, 18, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gIntroTitleScreenArchive.sprites),
    .sprites = {
        { .x = -39, .size = ST_OAM_SIZE_2, .color_mode = 1 },
        { .x = -7, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 32 },
        { .x = -79, .y = 32, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 64 },
        { .x = -47, .y = 32, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 96 },
        { .x = -15, .y = 32, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 128 },
        { .x = 17, .y = 32, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 160 },
        { .x = 25, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 192 },
        { .x = 41, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 208 },
        { .x = 49, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 216 },
        { .x = 49, .y = 32, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 248 },
        { .x = -71, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 280 },
        { .x = -79, .y = 24, .color_mode = 1, .tile_index = 312 },
        { .x = -79, .y = 64, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 314 },
        { .x = -47, .y = 64, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 346 },
        { .x = -15, .y = 64, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 378 },
        { .x = 17, .y = 64, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 410 },
        { .x = 49, .y = 64, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 442 },
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .shape = ST_OAM_V_RECTANGLE, .tile_index = 12 },
        { .y = -8, .shape = ST_OAM_H_RECTANGLE, .tile_index = 14 },
        { .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .y = 1, .shape = ST_OAM_V_RECTANGLE, .tile_index = 12 },
        { .y = -7, .shape = ST_OAM_H_RECTANGLE, .tile_index = 14 },
        { .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .y = 2, .shape = ST_OAM_V_RECTANGLE, .tile_index = 12 },
        { .y = -6, .shape = ST_OAM_H_RECTANGLE, .tile_index = 14 },
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .y = -8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 32, .y = -8, .tile_index = 20 },
        { .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .y = -7, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 32, .y = -7, .tile_index = 20 },
        { .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .y = -6, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 32, .y = -6, .tile_index = 20 },
        { .x = -120, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = -88, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = -56, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = -24, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 40, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 40 },
        { .x = 72, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 48 },
        { .x = 104, .size = ST_OAM_SIZE_1, .tile_index = 56 },
    },
    .tile_count = sizeof(gIntroTitleScreenArchive.tiles) / 32,
    .tiles = INCBIN_U32(INTRO_TITLE_SCREEN_TILE_FILES),
    .palette_count = sizeof(gIntroTitleScreenArchive.palettes) / 32,
    .palettes = INCBIN_U32(INTRO_TITLE_SCREEN_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gIntroTitleScreenArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0,  4 },
        { 1,  4 },
        { 1, 10 },
        { 2, 10 },
        { 3, 10 },
        { 2, 10 },
        { 1,  4 },
        { 4,  4 },
        { 5,  4 },
        { 5, 10 },
        { 6, 10 },
        { 7, 10 },
        { 6, 10 },
        { 5,  4 },
        { 8,  4 },
        { 9,  0 },
    },
};

#undef INTRO_TITLE_SCREEN_TILE_FILES
#undef INTRO_TITLE_SCREEN_PALETTE_FILES
