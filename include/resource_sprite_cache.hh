#ifndef RESOURCE_SPRITE_CACHE_HH
#define RESOURCE_SPRITE_CACHE_HH

#include "prelude.h"
#include <stdlib.h>
#include "resource_archive.hh"
#include "red_black_tree.hh"
#include "allocation_failure.hh"
#include "obj_tile_pool.hh"
#include "obj_palette_pool.hh"

// The cache key is the source tile/palette address. The value is the pool
// allocation handle, not a ROM pointer or a hardware tile/palette index.
struct ResourceSpriteTileEntry {
    IndexedResourceTileUnit const * source;
    u32 handle;
};

struct ResourceSpritePaletteEntry {
    IndexedResourcePaletteBank const * source;
    u32 handle;
};

// Requests may change their key. A linked node keeps that key immutable.
struct ResourceSpriteTileStoredEntry {
    IndexedResourceTileUnit const * const source;
    u32 handle;
    ResourceSpriteTileStoredEntry(ResourceSpriteTileEntry const & value)
        : source(value.source), handle(value.handle) {}
};

struct ResourceSpritePaletteStoredEntry {
    IndexedResourcePaletteBank const * const source;
    u32 handle;
    ResourceSpritePaletteStoredEntry(ResourceSpritePaletteEntry const & value)
        : source(value.source), handle(value.handle) {}
};

struct ResourceSpriteTileNode : RedBlackTreeNode {
    ResourceSpriteTileStoredEntry entry;
};

struct ResourceSpritePaletteNode : RedBlackTreeNode {
    ResourceSpritePaletteStoredEntry entry;
};

// These stores preserve the native reload of the header between link updates.
template <typename Node>
static inline Node *& ResourceSpriteCacheLink(RedBlackTreeNode *& link)
{
    return reinterpret_cast<Node *&>(link);
}

template <class T>
struct ResourceSpriteCacheAllocator {
    ResourceSpriteCacheAllocator() {}
    ResourceSpriteCacheAllocator(ResourceSpriteCacheAllocator const &) {}
    template <class U>
    ResourceSpriteCacheAllocator(ResourceSpriteCacheAllocator<U> const &) {}
};

struct ResourceSpriteTileIterator;
struct ResourceSpritePaletteIterator;

// Each tree owns its sentinel through a stateless node allocator.
// The final initialized word still has an unknown role.
struct ResourceSpriteTileCache {
    typedef ResourceSpriteCacheAllocator<ResourceSpriteTileStoredEntry> Allocator;
    typedef ResourceSpriteCacheAllocator<ResourceSpriteTileNode> NodeAllocator;
    inline ResourceSpriteTileCache(Allocator const & input = Allocator());
    inline ~ResourceSpriteTileCache();
    inline ResourceSpriteTileIterator Begin();
    inline ResourceSpriteTileIterator End();
    NodeAllocator allocator;
    ResourceSpriteTileNode * header;
    u32 count;
    u32 unk_0C;
    ResourceSpriteTileIterator InsertWithHint(ResourceSpriteTileIterator hint,
        ResourceSpriteTileEntry const & entry) asm("InsertResourceSpriteTileWithHint");
};

struct ResourceSpritePaletteCache {
    typedef ResourceSpriteCacheAllocator<ResourceSpritePaletteStoredEntry> Allocator;
    typedef ResourceSpriteCacheAllocator<ResourceSpritePaletteNode> NodeAllocator;
    inline ResourceSpritePaletteCache(Allocator const & input = Allocator());
    inline ~ResourceSpritePaletteCache();
    inline ResourceSpritePaletteIterator Begin();
    inline ResourceSpritePaletteIterator End();
    NodeAllocator allocator;
    ResourceSpritePaletteNode * header;
    u32 count;
    u32 unk_0C;
    ResourceSpritePaletteIterator InsertWithHint(ResourceSpritePaletteIterator hint,
        ResourceSpritePaletteEntry const & entry) asm("InsertResourceSpritePaletteWithHint");
};

struct ResourceSpriteTileIterator {
    inline ResourceSpriteTileIterator & operator++();
    ResourceSpriteTileIterator() {}
    explicit ResourceSpriteTileIterator(ResourceSpriteTileNode * value) : node(value) {}
    ResourceSpriteTileIterator(ResourceSpriteTileIterator const & other) : node(other.node) {}
    RedBlackTreeNode * node;
};
struct ResourceSpritePaletteIterator {
    inline ResourceSpritePaletteIterator & operator++();
    ResourceSpritePaletteIterator() {}
    explicit ResourceSpritePaletteIterator(ResourceSpritePaletteNode * value) : node(value) {}
    ResourceSpritePaletteIterator(ResourceSpritePaletteIterator const & other) : node(other.node) {}
    RedBlackTreeNode * node;
};
inline bool operator==(ResourceSpriteTileIterator const & first, ResourceSpriteTileIterator const & second)
{
    return first.node == second.node;
}
inline bool operator!=(ResourceSpriteTileIterator const & first, ResourceSpriteTileIterator const & second)
{
    return first.node != second.node;
}
struct ResourceSpriteTileInsertResult {
    ResourceSpriteTileInsertResult(ResourceSpriteTileIterator const & position, bool success)
        : iterator(position), inserted(success) {}
    ResourceSpriteTileIterator iterator;
    bool inserted;
};
inline bool operator==(ResourceSpritePaletteIterator const & first, ResourceSpritePaletteIterator const & second)
{
    return first.node == second.node;
}
inline bool operator!=(ResourceSpritePaletteIterator const & first, ResourceSpritePaletteIterator const & second)
{
    return first.node != second.node;
}
struct ResourceSpritePaletteInsertResult {
    ResourceSpritePaletteInsertResult(ResourceSpritePaletteIterator const & position, bool success)
        : iterator(position), inserted(success) {}
    ResourceSpritePaletteIterator iterator;
    bool inserted;
};

// Read-only lookup results borrow the existing tree nodes.
struct ResourceSpriteTileConstIterator {
    explicit ResourceSpriteTileConstIterator(ResourceSpriteTileNode const * value) : node(value) {}
    ResourceSpriteTileNode const * node;
};
inline bool operator==(ResourceSpriteTileConstIterator const & first,
    ResourceSpriteTileConstIterator const & second)
{
    return first.node == second.node;
}
inline bool operator!=(ResourceSpriteTileConstIterator const & first,
    ResourceSpriteTileConstIterator const & second)
{
    return first.node != second.node;
}
struct ResourceSpritePaletteConstIterator {
    explicit ResourceSpritePaletteConstIterator(ResourceSpritePaletteNode const * value) : node(value) {}
    ResourceSpritePaletteNode const * node;
};
inline bool operator==(ResourceSpritePaletteConstIterator const & first,
    ResourceSpritePaletteConstIterator const & second)
{
    return first.node == second.node;
}
inline bool operator!=(ResourceSpritePaletteConstIterator const & first,
    ResourceSpritePaletteConstIterator const & second)
{
    return first.node != second.node;
}

struct ResourceSpriteRendererStorage {
    ResourceSpriteRendererStorage() asm("ConstructResourceSpriteRendererStorage");
    inline ~ResourceSpriteRendererStorage();
    ObjTilePoolOwner tiles;
    ResourceSpriteTileCache tile_cache;
    ObjPalettePoolOwner palettes;
    ResourceSpritePaletteCache palette_cache;
};

EXTERN_C

// These shared tree operations are emitted in the cache runtime's continuous
// native range. Other map containers use the same node prefix and entry points.
void RotateRedBlackTreeLeft(RedBlackTreeNode * node, RedBlackTreeNode *& root);
void RotateRedBlackTreeRight(RedBlackTreeNode * node, RedBlackTreeNode *& root);
void RebalanceRedBlackTreeAfterInsert(RedBlackTreeNode * node, RedBlackTreeNode *& root);
RedBlackTreeNode * PreviousRedBlackTreeNode(RedBlackTreeNode * node);
RedBlackTreeNode * NextRedBlackTreeNode(RedBlackTreeNode * node);
// Returns the detached node; callers release its allocation separately.
RedBlackTreeNode * EraseRedBlackTreeNode(RedBlackTreeNode * node, RedBlackTreeNode *& root,
    RedBlackTreeNode *& first, RedBlackTreeNode *& last);

// Iterator copy construction uses the native hidden return storage in r0.
// Hinted insertion is declared on its owning cache above.
ResourceSpriteTileIterator InsertResourceSpriteTileNode(
    ResourceSpriteTileCache * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent,
    ResourceSpriteTileEntry const & entry, RedBlackTreeNode * right_hint);
ResourceSpriteTileInsertResult InsertResourceSpriteTile(ResourceSpriteTileCache * cache,
    ResourceSpriteTileEntry const * entry);
ResourceSpritePaletteIterator InsertResourceSpritePaletteNode(
    ResourceSpritePaletteCache * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent,
    ResourceSpritePaletteEntry const & entry, RedBlackTreeNode * right_hint);
ResourceSpritePaletteInsertResult InsertResourceSpritePalette(ResourceSpritePaletteCache * cache,
    ResourceSpritePaletteEntry const * entry);
void EraseResourceSpriteTileNodes(ResourceSpriteTileCache * cache, ResourceSpriteTileNode * node);
void EraseResourceSpritePaletteNodes(ResourceSpritePaletteCache * cache, ResourceSpritePaletteNode * node);
void DrawCachedResourceSprites(ResourceSpriteRendererStorage * storage, HardwareSpriteBufferState * buffer,
    IndexedResourceGroupResult const * group, i32 x, i32 y);
ResourceSpriteRendererStorage * ConstructResourceSpriteRendererStorage(ResourceSpriteRendererStorage * storage);

EXTERN_C_END


inline ResourceSpriteTileCache::~ResourceSpriteTileCache()
{
    if (count != 0) {
        EraseResourceSpriteTileNodes(this, static_cast<ResourceSpriteTileNode *>(header->parent));
        ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->left) = header;
        ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->parent) = nullptr;
        ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->right) = header;
        count = 0;
    }
    if (header != nullptr)
        free(header);
}

inline ResourceSpriteTileIterator ResourceSpriteTileCache::Begin()
{
    return ResourceSpriteTileIterator(static_cast<ResourceSpriteTileNode *>(header->left));
}

inline ResourceSpriteTileIterator ResourceSpriteTileCache::End()
{
    return ResourceSpriteTileIterator(header);
}

inline ResourceSpriteTileIterator & ResourceSpriteTileIterator::operator++()
{
    node = NextRedBlackTreeNode(node);
    return *this;
}


inline ResourceSpritePaletteCache::~ResourceSpritePaletteCache()
{
    if (count != 0) {
        EraseResourceSpritePaletteNodes(this, static_cast<ResourceSpritePaletteNode *>(header->parent));
        ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->left) = header;
        ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->parent) = nullptr;
        ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->right) = header;
        count = 0;
    }
    if (header != nullptr)
        free(header);
}

inline ResourceSpritePaletteIterator ResourceSpritePaletteCache::Begin()
{
    return ResourceSpritePaletteIterator(static_cast<ResourceSpritePaletteNode *>(header->left));
}

inline ResourceSpritePaletteIterator ResourceSpritePaletteCache::End()
{
    return ResourceSpritePaletteIterator(header);
}

inline ResourceSpritePaletteIterator & ResourceSpritePaletteIterator::operator++()
{
    node = NextRedBlackTreeNode(node);
    return *this;
}

inline ResourceSpriteRendererStorage::~ResourceSpriteRendererStorage()
{
    ResourceSpriteTileIterator tile = tile_cache.Begin();
    ResourceSpriteTileIterator tile_end = tile_cache.End();
    for (; tile != tile_end; ++tile)
        ReleaseObjTileHandle(&tiles, static_cast<ResourceSpriteTileNode *>(tile.node)->entry.handle);
    ResourceSpritePaletteIterator palette = palette_cache.Begin();
    ResourceSpritePaletteIterator palette_end = palette_cache.End();
    for (; palette != palette_end; ++palette)
        ReleaseObjPaletteHandle(&palettes, static_cast<ResourceSpritePaletteNode *>(palette.node)->entry.handle);
}

#endif // RESOURCE_SPRITE_CACHE_HH
