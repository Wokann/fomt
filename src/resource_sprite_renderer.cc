#include "resource_sprite_renderer.hh"
#include "hardware_dma.hh"
#include "gbaio.h"

#include <new>
#include <functional>

static inline ResourceSpriteTileConstIterator FindResourceTileCacheEntry(
    ResourceSpriteTileCache const & cache, IndexedResourceTileUnit const * const & source)
{
    RedBlackTreeNode const * candidate = cache.header;
    ResourceSpriteTileNode const * node = static_cast<ResourceSpriteTileNode const *>(candidate->parent);
    std::less<IndexedResourceTileUnit const *> less;
    while (node != nullptr) {
        if (!less(node->entry.source, source)) {
            candidate = node;
            node = static_cast<ResourceSpriteTileNode const *>(node->left);
        } else {
            node = static_cast<ResourceSpriteTileNode const *>(node->right);
        }
    }
    if (candidate == cache.header || less(source, static_cast<ResourceSpriteTileNode const *>(candidate)->entry.source))
        candidate = cache.header;
    return ResourceSpriteTileConstIterator(candidate);
}

static inline ResourceSpritePaletteConstIterator FindResourcePaletteCacheEntry(
    ResourceSpritePaletteCache const & cache, IndexedResourcePaletteBank const * const & source)
{
    RedBlackTreeNode const * candidate = cache.header;
    ResourceSpritePaletteNode const * node = static_cast<ResourceSpritePaletteNode const *>(candidate->parent);
    std::less<IndexedResourcePaletteBank const *> less;
    while (node != nullptr) {
        if (!less(node->entry.source, source)) {
            candidate = node;
            node = static_cast<ResourceSpritePaletteNode const *>(node->left);
        } else {
            node = static_cast<ResourceSpritePaletteNode const *>(node->right);
        }
    }
    if (candidate == cache.header || less(source, static_cast<ResourceSpritePaletteNode const *>(candidate)->entry.source))
        candidate = cache.header;
    return ResourceSpritePaletteConstIterator(candidate);
}

ResourceSpriteRenderer::ResourceSpriteRenderer()
    : storage(new ResourceSpriteRendererStorage)
{
}

ResourceSpriteRenderer::~ResourceSpriteRenderer()
{
}

struct ResourceSpriteCachePosition {
    RedBlackTreeNode * node;
};

// The native insertion ABI passes the hint and returned position by address.
void InsertLoadedSpriteTile(RedBlackTreeNode ** result, ResourceSpriteTileCache * cache,
    ResourceSpriteCachePosition const * hint, ResourceSpriteTileEntry const * entry) asm("InsertResourceSpriteTileWithHint");
void InsertLoadedSpritePalette(RedBlackTreeNode ** result, ResourceSpritePaletteCache * cache,
    ResourceSpriteCachePosition const * hint, ResourceSpritePaletteEntry const * entry) asm("InsertResourceSpritePaletteWithHint");

template <class Node, class Cache, class Key>
static inline void LocateCacheKey(ResourceSpriteCachePosition * out, Cache * tree,
    Key const * const * key)
{
    RedBlackTreeNode * candidate = tree->header;
    RedBlackTreeNode * node = candidate->parent;
    ResourceSpriteCachePosition result;
    while (node) {
        i32 less = 0;
        if (reinterpret_cast<u32>(static_cast<Node *>(node)->entry.source) < reinterpret_cast<u32>(*key))
            less = 1;
        if (!less) {
            candidate = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    result.node = candidate;
    *out = result;
}

template <class Node, class Cache, class Key>
static inline i32 CacheKeyAbsent(ResourceSpriteCachePosition * entry, ResourceSpriteCachePosition * end,
    Cache * tree, Key const * const * key)
{
    i32 missing = 0;
    end->node = tree->header;
    i32 same = 0;
    if (entry->node == end->node)
        same = 1;
    if (same || static_cast<Node *>(entry->node)->entry.source != *key)
        missing = 1;
    return missing;
}

static inline void EraseTileEntry(ResourceSpriteTileCache * tree, ResourceSpriteCachePosition * entry,
    ResourceSpriteCachePosition * position, RedBlackTreeNode ** result)
{
    // Stage the position in the same workspace used for insertion.
    *result = entry->node;
    *position = *entry;
    RedBlackTreeNode * header = tree->header;
    RedBlackTreeNode * removed = EraseRedBlackTreeNode(entry->node, header->parent, header->left, header->right);
    if (removed)
        free(removed);
    --tree->count;
}

void LoadResourceSprite(ResourceSpriteRenderer * renderer, IndexedResourceGroupResult const * group)
{
    // The tile and palette passes reuse the lookup and insertion slots.
    struct {
        ResourceSpriteCachePosition position;
        ResourceSpriteCachePosition end;
        RedBlackTreeNode * inserted;
        ResourceSpriteCachePosition saved_position;
        union {
            ResourceSpriteTileEntry tile;
            ResourceSpritePaletteEntry palette;
        } request;
        ResourceSpriteCachePosition hint;
        IndexedResourceTileUnit const * tile_source;
        IndexedResourcePaletteBank const * palette_source;
    } work;
    ResourceSpriteRendererStorage * storage = renderer->storage.value;
    IndexedResourceTileUnit const * tiles = group->tiles.GetData();
    IndexedResourcePaletteBank const * palettes = group->palettes.GetData();
    HardwareSpriteOamRecord const * sprite = group->sprites.Data();
    HardwareSpriteOamRecord const * end = sprite + group->sprites.Count();

    while (sprite != end)
    {
        // The size field selects a power-of-two count of 32-byte OBJ tiles.
        u32 const rectangular_shifts = (1 << 0) | (2 << 4) | (3 << 8) | (5 << 12);
        u32 const square_shifts = (0 << 0) | (2 << 4) | (4 << 8) | (6 << 12);
        u32 size_shifts = (rectangular_shifts << 16) | square_shifts;
        // Read shape from the high byte of attr0 as in the native loader.
        if (reinterpret_cast<u8 const *>(sprite)[1] >> 6)
            size_shifts = rectangular_shifts;
        u32 size_shift = (size_shifts >> (sprite->size * 4)) & 15;
        work.tile_source = tiles + sprite->tile_index;
        LocateCacheKey<ResourceSpriteTileNode>(&work.position, &storage->tile_cache, &work.tile_source);
        if (CacheKeyAbsent<ResourceSpriteTileNode>(&work.position, &work.end,
                &storage->tile_cache, &work.tile_source))
        {
            u32 handle = AllocateObjTileHandle(&storage->tiles, size_shift);
            if (handle)
            {
                work.saved_position = work.position;
                work.request.tile.source = work.tile_source;
                work.request.tile.handle = handle;
                work.hint = work.position;
                InsertLoadedSpriteTile(&work.inserted, &storage->tile_cache, &work.hint, &work.request.tile);
                CopyHardwareDma3(work.tile_source,
                    OBJ_VRAM_TILES[GetObjTileIndex(&storage->tiles, handle)], TILE_SIZE_4BPP << size_shift);
            }
        }
        else if (GetObjTileSizeShift(&storage->tiles,
                     static_cast<ResourceSpriteTileNode *>(work.position.node)->entry.handle) < size_shift)
        {
            ReleaseObjTileHandle(&storage->tiles, static_cast<ResourceSpriteTileNode *>(work.position.node)->entry.handle);
            u32 replacement = AllocateObjTileHandle(&storage->tiles, size_shift);
            if (replacement)
            {
                CopyHardwareDma3(work.tile_source,
                    OBJ_VRAM_TILES[GetObjTileIndex(&storage->tiles, replacement)], TILE_SIZE_4BPP << size_shift);
            }
            else
            {
                EraseTileEntry(&storage->tile_cache, &work.position, &work.saved_position, &work.inserted);
            }
        }

        work.palette_source = palettes + sprite->palette_bank;
        LocateCacheKey<ResourceSpritePaletteNode>(&work.position, &storage->palette_cache, &work.palette_source);
        if (CacheKeyAbsent<ResourceSpritePaletteNode>(&work.position, &work.end,
                &storage->palette_cache, &work.palette_source))
        {
            ObjPalettePoolOwner * palette_pool = &storage->palettes;
            u32 handle = AllocateObjPaletteHandle(palette_pool);
            if (handle)
            {
                work.saved_position = work.position;
                work.request.palette.source = work.palette_source;
                work.request.palette.handle = handle;
                work.hint = work.position;
                InsertLoadedSpritePalette(&work.inserted, &storage->palette_cache, &work.hint, &work.request.palette);
                CopyHardwareDma3(work.palette_source,
                    OBJ_PLTT_BANKS[GetObjPaletteBank(palette_pool, handle)], PLTT_SIZE_4BPP);
            }
        }
        ++sprite;
    }
}

i32 FindResourceSpriteTileIndex(ResourceSpriteRenderer const * renderer,
    IndexedResourceTileUnit const * source)
{
    ResourceSpriteRendererStorage * storage = renderer->storage.value;
    IndexedResourceTileUnit const * const key = source;
    ResourceSpriteTileConstIterator entry = FindResourceTileCacheEntry(storage->tile_cache, key);
    ResourceSpriteTileConstIterator end(storage->tile_cache.header);
    return entry != end
        ? static_cast<i32>(GetObjTileIndex(&storage->tiles,
            static_cast<ResourceSpriteTileNode const *>(entry.node)->entry.handle)) : -1;
}

i32 FindResourceSpritePaletteBank(ResourceSpriteRenderer const * renderer,
    IndexedResourcePaletteBank const * source)
{
    ResourceSpriteRendererStorage * storage = renderer->storage.value;
    IndexedResourcePaletteBank const * const key = source;
    ResourceSpritePaletteConstIterator entry = FindResourcePaletteCacheEntry(storage->palette_cache, key);
    ResourceSpritePaletteConstIterator end(storage->palette_cache.header);
    return entry != end
        ? static_cast<i32>(GetObjPaletteBank(&storage->palettes,
            static_cast<ResourceSpritePaletteNode const *>(entry.node)->entry.handle)) : -1;
}

void DrawResourceSprite(ResourceSpriteRenderer * renderer, HardwareSpriteBufferState * buffer,
    IndexedResourceGroupResult const & group, i32 x, i32 y)
{
    DrawCachedResourceSprites(renderer->storage.value, buffer, &group, x, y);
}

// Each cell stores the width and height as shifts from eight pixels.
#define PACK_SPRITE_CELL_PAIR(width0, height0, width1, height1) \
    ((width0) | ((height0) << 2) | ((width1) << 4) | ((height1) << 6))

u8 const gResourceSpritePackedCellSizes[] = {
    // Square
    PACK_SPRITE_CELL_PAIR(0, 0, 1, 1), PACK_SPRITE_CELL_PAIR(2, 2, 3, 3),
    // Horizontal
    PACK_SPRITE_CELL_PAIR(1, 0, 2, 0), PACK_SPRITE_CELL_PAIR(2, 1, 3, 2),
    // Vertical
    PACK_SPRITE_CELL_PAIR(0, 1, 0, 2), PACK_SPRITE_CELL_PAIR(1, 2, 2, 3),
};

#undef PACK_SPRITE_CELL_PAIR
