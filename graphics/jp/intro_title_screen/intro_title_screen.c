#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define INTRO_TITLE_SCREEN_TILE_FILES \
    "graphics/jp/intro_title_screen/title_tiles.8bpp", \
    "graphics/jp/intro_title_screen/title_frame_tiles.4bpp"
#define INTRO_TITLE_SCREEN_PALETTE_FILES \
    "graphics/jp/intro_title_screen/title_logo_palette.gbapal", \
    "graphics/jp/intro_title_screen/title_frame_palettes.gbapal"

const struct IntroTitleScreenArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[9];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[11];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[38];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(INTRO_TITLE_SCREEN_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(INTRO_TITLE_SCREEN_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[17];
} gIntroTitleScreenArchive ALIGN(4) = {
    .selection_count = ARRAY_COUNT(gIntroTitleScreenArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1,  0 },
        { 1,  1 },
        { 1,  2 },
        { 4,  3 },
        { 2,  7 },
        { 1,  9 },
        { 4, 10 },
        { 2, 14 },
        { 1, 16 },
    },
    .group_count = ARRAY_COUNT(gIntroTitleScreenArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 13,  0, 270,   0, 16,  0, 0, 0 },
        { 10, 13, 452, 270, 16,  0, 0, 0 },
        {  3, 23,  20, 722,  1, 16, 0, 0 },
        {  3, 26,  20, 722,  1, 16, 0, 0 },
        {  3, 29,  20, 722,  1, 16, 0, 0 },
        {  0,  0,   0,   0,  0,  0, 0, 0 },
        {  3, 23,  20, 742,  1, 16, 0, 0 },
        {  3, 26,  20, 742,  1, 16, 0, 0 },
        {  3, 29,  20, 742,  1, 16, 0, 0 },
        {  0,  0,   0,   0,  0,  0, 0, 0 },
        {  6, 32,  48, 762,  1, 17, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gIntroTitleScreenArchive.sprites),
    .sprites = {
        { .x = -84, .y = 10, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_3, .color_mode = 1 },
        { .x = -20, .y = 10, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_3, .color_mode = 1, .tile_index = 64 },
        { .x = -84, .y = 42, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 128 },
        { .x = -52, .y = 42, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 144 },
        { .x = -20, .y = 42, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 160 },
        { .x = 12, .y = 42, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 176 },
        { .x = 44, .y = 10, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 192 },
        { .x = 76, .y = 10, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 224 },
        { .x = 44, .y = 42, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 232 },
        { .x = 76, .y = 42, .shape = ST_OAM_V_RECTANGLE, .color_mode = 1, .tile_index = 248 },
        { .x = -36, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 252 },
        { .x = -4, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 260 },
        { .x = 28, .y = 2, .color_mode = 1, .tile_index = 268 },
        { .x = -32, .y = -32, .size = ST_OAM_SIZE_3, .color_mode = 1 },
        { .x = 32, .y = -32, .size = ST_OAM_SIZE_3, .color_mode = 1, .tile_index = 128 },
        { .x = -96, .y = -32, .size = ST_OAM_SIZE_3, .color_mode = 1, .tile_index = 256 },
        { .x = 96, .y = -32, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 384 },
        { .x = 96, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 400 },
        { .x = 112, .y = -24, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 408 },
        { .x = -112, .y = -32, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 416 },
        { .x = -120, .y = -24, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 432 },
        { .x = -112, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 440 },
        { .x = -112, .y = 16, .shape = ST_OAM_H_RECTANGLE, .color_mode = 1, .tile_index = 448 },
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 1, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 2, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = -96, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = -64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = -32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 40 },
    },
    .tile_count = sizeof(gIntroTitleScreenArchive.tiles) / 32,
    .tiles = INCBIN_U32(INTRO_TITLE_SCREEN_TILE_FILES),
    .palette_count = sizeof(gIntroTitleScreenArchive.palettes) / 32,
    .palettes = INCBIN_U32(INTRO_TITLE_SCREEN_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gIntroTitleScreenArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0,  4 },
        {  1,  4 },
        {  2,  4 },
        {  2, 10 },
        {  3, 10 },
        {  4, 10 },
        {  3, 10 },
        {  2,  4 },
        {  5,  4 },
        {  6,  0 },
        {  6, 10 },
        {  7, 10 },
        {  8, 10 },
        {  7, 10 },
        {  6,  4 },
        {  9,  4 },
        { 10,  0 },
    },
};

#undef INTRO_TITLE_SCREEN_TILE_FILES
#undef INTRO_TITLE_SCREEN_PALETTE_FILES
