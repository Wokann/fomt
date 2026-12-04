#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#if defined(REGION_JP)
#define INTRO_TITLE_SCREEN_TILE_FILES \
    "graphics/archives/intro_title_screen/title_tiles.jp.8bpp", \
    "graphics/archives/intro_title_screen/title_frame_tiles.jp.4bpp"
#define INTRO_TITLE_SCREEN_PALETTE_FILES \
    "graphics/archives/intro_title_screen/title_logo_palette.jp.gbapal", \
    "graphics/archives/intro_title_screen/title_frame_palettes.jp.gbapal"
#elif defined(REGION_US) || defined(REGION_EU)
#define INTRO_TITLE_SCREEN_TILE_FILES \
    "graphics/archives/intro_title_screen/title_tiles.us.8bpp", \
    "graphics/archives/intro_title_screen/title_frame_tiles.us.4bpp"
#define INTRO_TITLE_SCREEN_PALETTE_FILES \
    "graphics/archives/intro_title_screen/title_logo_palette.us.gbapal", \
    "graphics/archives/intro_title_screen/title_frame_palettes.us.gbapal"
#elif defined(REGION_DE)
#define INTRO_TITLE_SCREEN_TILE_FILES \
    "graphics/archives/intro_title_screen/title_tiles.us.8bpp", \
    "graphics/archives/intro_title_screen/title_frame_tiles.de.4bpp"
#define INTRO_TITLE_SCREEN_PALETTE_FILES \
    "graphics/archives/intro_title_screen/title_logo_palette.us.gbapal", \
    "graphics/archives/intro_title_screen/title_frame_palettes.us.gbapal"
#endif

const struct IntroTitleScreenArchive
{
    u32 selection_count;
#if defined(REGION_JP)
    struct IndexedResourceArchiveEntry selections[9];
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    struct IndexedResourceArchiveEntry selections[8];
#endif
    u32 group_count;
#if defined(REGION_JP)
    struct IndexedResourceArchiveGroupDescriptor groups[11];
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    struct IndexedResourceArchiveGroupDescriptor groups[10];
#endif
    u32 sprite_count;
#if defined(REGION_JP)
    struct HardwareSpriteOamRecord sprites[38];
#elif defined(REGION_US) || defined(REGION_EU)
    struct HardwareSpriteOamRecord sprites[46];
#elif defined(REGION_DE)
    struct HardwareSpriteOamRecord sprites[49];
#endif
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(INTRO_TITLE_SCREEN_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(INTRO_TITLE_SCREEN_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
#if defined(REGION_JP)
    struct IndexedResourceEntry frames[17];
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    struct IndexedResourceEntry frames[16];
#endif
} gIntroTitleScreenArchive ALIGN(4) = {
    .selection_count = ARRAY_COUNT(gIntroTitleScreenArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1,  0 },
        { 1,  1 },
#if defined(REGION_JP)
        { 1,  2 },
        { 4,  3 },
        { 2,  7 },
        { 1,  9 },
        { 4, 10 },
        { 2, 14 },
        { 1, 16 },
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        { 4,  2 },
        { 2,  6 },
        { 1,  8 },
        { 4,  9 },
        { 2, 13 },
        { 1, 15 },
#endif
    },
    .group_count = ARRAY_COUNT(gIntroTitleScreenArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
#if defined(REGION_JP)
        { 13,  0, 270,   0, 16,  0, 0, 0 },
        { 10, 13, 452, 270, 16,  0, 0, 0 },
        {  3, 23,  20, 722,  1, 16, 0, 0 },
        {  3, 26,  20, 722,  1, 16, 0, 0 },
        {  3, 29,  20, 722,  1, 16, 0, 0 },
#elif defined(REGION_US) || defined(REGION_EU)
        { 17,  0, 474,   0, 16,  0, 0, 0 },
        {  3, 17,  14, 474,  1, 16, 0, 0 },
        {  3, 20,  14, 474,  1, 16, 0, 0 },
        {  3, 23,  14, 474,  1, 16, 0, 0 },
#elif defined(REGION_DE)
        { 17,  0, 474,   0, 16,  0, 0, 0 },
        {  4, 17,  16, 474,  1, 16, 0, 0 },
        {  4, 21,  16, 474,  1, 16, 0, 0 },
        {  4, 25,  16, 474,  1, 16, 0, 0 },
#endif
        {  0,  0,   0,   0,  0,  0, 0, 0 },
#if defined(REGION_JP)
        {  3, 23,  20, 742,  1, 16, 0, 0 },
        {  3, 26,  20, 742,  1, 16, 0, 0 },
        {  3, 29,  20, 742,  1, 16, 0, 0 },
#elif defined(REGION_US) || defined(REGION_EU)
        {  4, 26,  21, 488,  1, 17, 0, 0 },
        {  4, 30,  21, 488,  1, 17, 0, 0 },
        {  4, 34,  21, 488,  1, 17, 0, 0 },
#elif defined(REGION_DE)
        {  4, 29,  21, 490,  1, 17, 0, 0 },
        {  4, 33,  21, 490,  1, 17, 0, 0 },
        {  4, 37,  21, 490,  1, 17, 0, 0 },
#endif
        {  0,  0,   0,   0,  0,  0, 0, 0 },
#if defined(REGION_JP)
        {  6, 32,  48, 762,  1, 17, 0, 0 },
#elif defined(REGION_US) || defined(REGION_EU)
        {  8, 38,  60, 509,  1, 18, 0, 0 },
#elif defined(REGION_DE)
        {  8, 41,  60, 511,  1, 18, 0, 0 },
#endif
    },
    .sprite_count = ARRAY_COUNT(gIntroTitleScreenArchive.sprites),
    .sprites = {
#if defined(REGION_JP)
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
#elif defined(REGION_US) || defined(REGION_EU)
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
        { .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .y = 1, .shape = ST_OAM_V_RECTANGLE, .tile_index = 12 },
        { .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .y = 2, .shape = ST_OAM_V_RECTANGLE, .tile_index = 12 },
#elif defined(REGION_DE)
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
#endif
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
#if defined(REGION_JP)
        { .x = 64, .size = ST_OAM_SIZE_1, .tile_index = 16 },
#elif defined(REGION_US) || defined(REGION_EU)
        { .x = 64, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 41, .y = -8, .tile_index = 20 },
#elif defined(REGION_DE)
        { .y = -8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 32, .y = -8, .tile_index = 20 },
#endif
        { .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
#if defined(REGION_JP)
        { .x = 64, .y = 1, .size = ST_OAM_SIZE_1, .tile_index = 16 },
#elif defined(REGION_US) || defined(REGION_EU)
        { .x = 64, .y = 1, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 41, .y = -7, .tile_index = 20 },
#elif defined(REGION_DE)
        { .y = -7, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 32, .y = -7, .tile_index = 20 },
#endif
        { .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
#if defined(REGION_JP)
        { .x = 64, .y = 2, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = -96, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = -64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = -32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 40 },
#elif defined(REGION_US) || defined(REGION_EU)
        { .x = 64, .y = 2, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 41, .y = -6, .tile_index = 20 },
        { .x = -120, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = -88, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = -56, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = -24, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 40, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 40 },
        { .x = 72, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 48 },
        { .x = 104, .size = ST_OAM_SIZE_1, .tile_index = 56 },
#elif defined(REGION_DE)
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
#endif
    },
    .tile_count = sizeof(gIntroTitleScreenArchive.tiles) / 32,
    .tiles = INCBIN_U32(INTRO_TITLE_SCREEN_TILE_FILES),
    .palette_count = sizeof(gIntroTitleScreenArchive.palettes) / 32,
    .palettes = INCBIN_U32(INTRO_TITLE_SCREEN_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gIntroTitleScreenArchive.frames),
    .frames = {
        // Resource group, entry parameter
#if defined(REGION_JP)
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
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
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
#endif
    },
};

#undef INTRO_TITLE_SCREEN_TILE_FILES
#undef INTRO_TITLE_SCREEN_PALETTE_FILES
