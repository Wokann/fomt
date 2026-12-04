#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
#define MINIGAME_MISS_BANNER_TILE_FILES "graphics/archives/minigame_miss_banner/minigame_miss_banner_tiles.jp.4bpp"
#elif defined(REGION_DE)
#define MINIGAME_MISS_BANNER_TILE_FILES "graphics/archives/minigame_miss_banner/minigame_miss_banner_tiles.de.4bpp"
#endif
#define MINIGAME_MISS_BANNER_PALETTE_FILES "graphics/archives/minigame_miss_banner/minigame_miss_banner_palettes.gbapal"

const struct MinigameMissBannerArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
    struct HardwareSpriteOamRecord sprites[3];
#elif defined(REGION_DE)
    struct HardwareSpriteOamRecord sprites[4];
#endif
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MINIGAME_MISS_BANNER_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MINIGAME_MISS_BANNER_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gMinigameMissBannerArchive = {
    .selection_count = ARRAY_COUNT(gMinigameMissBannerArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gMinigameMissBannerArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
        { 3, 0, 56, 0, 1, 0, 0, 0 },
#elif defined(REGION_DE)
        { 4, 0, 64, 0, 1, 0, 0, 0 },
#endif
    },
    .sprite_count = ARRAY_COUNT(gMinigameMissBannerArchive.sprites),
    .sprites = {
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_3 },
        { .x = 64, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 96, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 48 },
#if defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
#elif defined(REGION_DE)
        { .x = 112, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 56 },
#endif
    },
    .tile_count = sizeof(gMinigameMissBannerArchive.tiles) / 32,
    .tiles = INCBIN_U32(MINIGAME_MISS_BANNER_TILE_FILES),
    .palette_count = sizeof(gMinigameMissBannerArchive.palettes) / 32,
    .palettes = INCBIN_U32(MINIGAME_MISS_BANNER_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMinigameMissBannerArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef MINIGAME_MISS_BANNER_TILE_FILES
#undef MINIGAME_MISS_BANNER_PALETTE_FILES
