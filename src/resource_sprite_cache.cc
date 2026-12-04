#include "resource_sprite_cache.hh"
#include "allocation_failure.hh"
#include <stdlib.h>
#include <new>


void RotateRedBlackTreeLeft(RedBlackTreeNode * node, RedBlackTreeNode *& root)
{
    RedBlackTreeNode * right = node->right;
    node->right = right->left;
    if (right->left != 0)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == root)
        root = right;
    else if (node == node->parent->left)
        node->parent->left = right;
    else
        node->parent->right = right;
    right->left = node;
    node->parent = right;
}

void RotateRedBlackTreeRight(RedBlackTreeNode * node, RedBlackTreeNode *& root)
{
    RedBlackTreeNode * left = node->left;
    node->left = left->right;
    if (left->right != 0)
        left->right->parent = node;
    left->parent = node->parent;
    if (node == root)
        root = left;
    else if (node == node->parent->right)
        node->parent->right = left;
    else
        node->parent->left = left;
    left->right = node;
    node->parent = left;
}

void RebalanceRedBlackTreeAfterInsert(RedBlackTreeNode * node, RedBlackTreeNode *& root)
{
    node->black = false;
    while (node != root && !node->parent->black) {
        if (node->parent == node->parent->parent->left) {
            RedBlackTreeNode * uncle = node->parent->parent->right;
            if (uncle != nullptr && !uncle->black) {
                node->parent->black = true;
                uncle->black = true;
                node->parent->parent->black = false;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    node = node->parent;
                    RotateRedBlackTreeLeft(node, root);
                }
                node->parent->black = true;
                node->parent->parent->black = false;
                RotateRedBlackTreeRight(node->parent->parent, root);
            }
        } else {
            RedBlackTreeNode * uncle = node->parent->parent->left;
            if (uncle != nullptr && !uncle->black) {
                node->parent->black = true;
                uncle->black = true;
                node->parent->parent->black = false;
                node = node->parent->parent;
            } else {
                if (node == node->parent->left) {
                    node = node->parent;
                    RotateRedBlackTreeRight(node, root);
                }
                node->parent->black = true;
                node->parent->parent->black = false;
                RotateRedBlackTreeLeft(node->parent->parent, root);
            }
        }
    }
    root->black = true;
}


template <typename Key>
static inline bool ResourceSpriteCacheKeyLess(Key const & first, Key const & second)
{
    return first < second;
}

template <typename Node, typename StoredEntry, typename Entry>
static inline Node * ConstructResourceSpriteCacheNode(Entry const & entry)
{
    Node * node = static_cast<Node *>(malloc(sizeof(Node)));
    if (node == nullptr)
        node = static_cast<Node *>(RetryMemoryAllocation(sizeof(Node)));
    new (&node->entry) StoredEntry(entry);
    return node;
}

extern "C" ResourceSpriteTileIterator InsertResourceSpriteTileNode(ResourceSpriteTileCache * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    ResourceSpriteTileEntry const & entry, RedBlackTreeNode * right_hint)
{
    ResourceSpriteTileNode * parent = static_cast<ResourceSpriteTileNode *>(parent_base);
    ResourceSpriteTileNode * node;
    if (parent == cache->header || (right_hint == nullptr
        && (position != nullptr || ResourceSpriteCacheKeyLess(entry.source, parent->entry.source)))) {
        node = ConstructResourceSpriteCacheNode<ResourceSpriteTileNode, ResourceSpriteTileStoredEntry>(entry);
        ResourceSpriteCacheLink<ResourceSpriteTileNode>(parent->left) = node;
        if (parent == cache->header) {
            ResourceSpriteCacheLink<ResourceSpriteTileNode>(parent->parent) = node;
            ResourceSpriteCacheLink<ResourceSpriteTileNode>(cache->header->right) = node;
        } else if (parent == ResourceSpriteCacheLink<ResourceSpriteTileNode>(cache->header->left)) {
            ResourceSpriteCacheLink<ResourceSpriteTileNode>(cache->header->left) = node;
        }
    } else {
        node = ConstructResourceSpriteCacheNode<ResourceSpriteTileNode, ResourceSpriteTileStoredEntry>(entry);
        ResourceSpriteCacheLink<ResourceSpriteTileNode>(parent->right) = node;
        if (parent == ResourceSpriteCacheLink<ResourceSpriteTileNode>(cache->header->right))
            ResourceSpriteCacheLink<ResourceSpriteTileNode>(cache->header->right) = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, cache->header->parent);
    ++cache->count;
    return ResourceSpriteTileIterator(node);
}


RedBlackTreeNode * PreviousRedBlackTreeNode(RedBlackTreeNode * node)
{
    if (!node->black && node->parent->parent == node)
    {
        node = node->right;
    }
    else if (node->left != 0)
    {
        RedBlackTreeNode * child = node->left;
        while (child->right != 0)
            child = child->right;
        node = child;
    }
    else
    {
        RedBlackTreeNode * parent = node->parent;
        while (node == parent->left)
        {
            node = parent;
            parent = parent->parent;
        }
        node = parent;
    }
    return node;
}


extern "C" ResourceSpriteTileInsertResult InsertResourceSpriteTile(ResourceSpriteTileCache * cache,
    ResourceSpriteTileEntry const * entry)
{
    ResourceSpriteTileNode * parent = cache->header;
    ResourceSpriteTileNode * position = ResourceSpriteCacheLink<ResourceSpriteTileNode>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = ResourceSpriteCacheKeyLess(entry->source, position->entry.source);
        position = less ? ResourceSpriteCacheLink<ResourceSpriteTileNode>(position->left)
            : ResourceSpriteCacheLink<ResourceSpriteTileNode>(position->right);
    }
    ResourceSpriteTileIterator previous(parent);
    if (less) {
        ResourceSpriteTileIterator begin(ResourceSpriteCacheLink<ResourceSpriteTileNode>(cache->header->left));
        if (previous == begin)
            return ResourceSpriteTileInsertResult(InsertResourceSpriteTileNode(cache, position, parent, *entry, nullptr), true);
        previous.node = static_cast<ResourceSpriteTileNode *>(PreviousRedBlackTreeNode(previous.node));
    }
    if (ResourceSpriteCacheKeyLess(static_cast<ResourceSpriteTileNode *>(previous.node)->entry.source, entry->source))
        return ResourceSpriteTileInsertResult(InsertResourceSpriteTileNode(cache, position, parent, *entry, nullptr), true);
    return ResourceSpriteTileInsertResult(previous, false);
}

struct ResourceSpriteTileKeyOfValue {
    IndexedResourceTileUnit const * const & operator()(ResourceSpriteTileEntry const & value) const
    {
        return value.source;
    }
    IndexedResourceTileUnit const * const & operator()(ResourceSpriteTileStoredEntry const & value) const
    {
        return value.source;
    }
};

static inline ResourceSpriteTileStoredEntry & ResourceSpriteTileValue(RedBlackTreeNode * node)
{
    return static_cast<ResourceSpriteTileNode *>(node)->entry;
}

static inline IndexedResourceTileUnit const * const & ResourceSpriteTileKey(RedBlackTreeNode * node)
{
    return ResourceSpriteTileKeyOfValue()(ResourceSpriteTileValue(node));
}

ResourceSpriteTileIterator ResourceSpriteTileCache::InsertWithHint(
    ResourceSpriteTileIterator hint, ResourceSpriteTileEntry const & entry)
{
    if (hint.node == ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->left)) {
        if (count == 0)
            return InsertResourceSpriteTile(this, &entry).iterator;
        if (ResourceSpriteCacheKeyLess(ResourceSpriteTileKeyOfValue()(entry), ResourceSpriteTileKey(hint.node))) {
            return InsertResourceSpriteTileNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = ResourceSpriteCacheKeyLess(ResourceSpriteTileKey(hint.node), ResourceSpriteTileKeyOfValue()(entry));
            if (!after_position)
                return hint;
            ResourceSpriteTileIterator after(hint);
            after.node = static_cast<ResourceSpriteTileNode *>(NextRedBlackTreeNode(after.node));
            if (after.node == header)
                return InsertResourceSpriteTileNode(this, nullptr, hint.node, entry, hint.node);
            if (ResourceSpriteCacheKeyLess(ResourceSpriteTileKeyOfValue()(entry), ResourceSpriteTileKey(after.node))) {
                if (ResourceSpriteCacheLink<ResourceSpriteTileNode>(hint.node->right) == nullptr)
                    return InsertResourceSpriteTileNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpriteTileNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertResourceSpriteTile(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (ResourceSpriteCacheKeyLess(ResourceSpriteTileKey(ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->right)), ResourceSpriteTileKeyOfValue()(entry)))
            return InsertResourceSpriteTileNode(this, nullptr, ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->right), entry, header);
        else
            return InsertResourceSpriteTile(this, &entry).iterator;
    } else {
        ResourceSpriteTileIterator before(hint);
        before.node = static_cast<ResourceSpriteTileNode *>(PreviousRedBlackTreeNode(before.node));
        bool before_position = ResourceSpriteCacheKeyLess(ResourceSpriteTileKeyOfValue()(entry), ResourceSpriteTileKey(hint.node));
        if (before_position && ResourceSpriteCacheKeyLess(ResourceSpriteTileKey(before.node), ResourceSpriteTileKeyOfValue()(entry))) {
            if (ResourceSpriteCacheLink<ResourceSpriteTileNode>(before.node->right) == nullptr)
                return InsertResourceSpriteTileNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertResourceSpriteTileNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            ResourceSpriteTileIterator after(hint);
            after.node = static_cast<ResourceSpriteTileNode *>(NextRedBlackTreeNode(after.node));
            bool after_position = !before_position;
            if (!before_position)
                after_position = ResourceSpriteCacheKeyLess(ResourceSpriteTileKey(hint.node), ResourceSpriteTileKeyOfValue()(entry));
            if (!before_position && after_position && (after.node == header
                || ResourceSpriteCacheKeyLess(ResourceSpriteTileKeyOfValue()(entry), ResourceSpriteTileKey(after.node)))) {
                if (ResourceSpriteCacheLink<ResourceSpriteTileNode>(hint.node->right) == nullptr)
                    return InsertResourceSpriteTileNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpriteTileNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertResourceSpriteTile(this, &entry).iterator;
            }
        }
    }
}

RedBlackTreeNode * EraseRedBlackTreeNode(RedBlackTreeNode * node, RedBlackTreeNode *& root,
    RedBlackTreeNode *& first, RedBlackTreeNode *& last)
{
    RedBlackTreeNode * removed = node;
    RedBlackTreeNode * child;
    RedBlackTreeNode * parent;
    if (removed->left == nullptr)
        child = removed->right;
    else if (removed->right == nullptr)
        child = removed->left;
    else {
        removed = removed->right;
        while (removed->left != nullptr)
            removed = removed->left;
        child = removed->right;
    }
    if (removed != node) {
        node->left->parent = removed;
        removed->left = node->left;
        if (removed != node->right) {
            parent = removed->parent;
            if (child != nullptr)
                child->parent = removed->parent;
            removed->parent->left = child;
            removed->right = node->right;
            node->right->parent = removed;
        } else {
            parent = removed;
        }
        if (root == node)
            root = removed;
        else if (node->parent->left == node)
            node->parent->left = removed;
        else
            node->parent->right = removed;
        removed->parent = node->parent;
        bool black = removed->black;
        removed->black = node->black;
        node->black = black;
        removed = node;
    } else {
        parent = removed->parent;
        if (child != nullptr)
            child->parent = removed->parent;
        if (root == node)
            root = child;
        else if (node->parent->left == node)
            node->parent->left = child;
        else
            node->parent->right = child;
        if (first == node) {
            if (node->right == nullptr)
                first = node->parent;
            else {
                RedBlackTreeNode * minimum = child;
                while (minimum->left != nullptr)
                    minimum = minimum->left;
                first = minimum;
            }
        }
        if (last == node) {
            if (node->left == nullptr)
                last = node->parent;
            else {
                RedBlackTreeNode * maximum = child;
                while (maximum->right != nullptr)
                    maximum = maximum->right;
                last = maximum;
            }
        }
    }
    if (removed->black != false) {
        while (child != root && (child == nullptr || child->black == true)) {
            if (child == parent->left) {
                RedBlackTreeNode * sibling = parent->right;
                if (sibling->black == false) {
                    sibling->black = true;
                    parent->black = false;
                    RotateRedBlackTreeLeft(parent, root);
                    sibling = parent->right;
                }
                if ((sibling->left == nullptr || sibling->left->black == true)
                    && (sibling->right == nullptr || sibling->right->black == true)) {
                    sibling->black = false;
                    child = parent;
                    parent = parent->parent;
                } else {
                    if (sibling->right == nullptr || sibling->right->black == true) {
                        if (sibling->left != nullptr)
                            sibling->left->black = true;
                        sibling->black = false;
                        RotateRedBlackTreeRight(sibling, root);
                        sibling = parent->right;
                    }
                    sibling->black = parent->black;
                    parent->black = true;
                    if (sibling->right != nullptr)
                        sibling->right->black = true;
                    RotateRedBlackTreeLeft(parent, root);
                    break;
                }
            } else {
                RedBlackTreeNode * sibling = parent->left;
                if (sibling->black == false) {
                    sibling->black = true;
                    parent->black = false;
                    RotateRedBlackTreeRight(parent, root);
                    sibling = parent->left;
                }
                if ((sibling->right == nullptr || sibling->right->black == true)
                    && (sibling->left == nullptr || sibling->left->black == true)) {
                    sibling->black = false;
                    child = parent;
                    parent = parent->parent;
                } else {
                    if (sibling->left == nullptr || sibling->left->black == true) {
                        if (sibling->right != nullptr)
                            sibling->right->black = true;
                        sibling->black = false;
                        RotateRedBlackTreeLeft(sibling, root);
                        sibling = parent->left;
                    }
                    sibling->black = parent->black;
                    parent->black = true;
                    if (sibling->left != nullptr)
                        sibling->left->black = true;
                    RotateRedBlackTreeRight(parent, root);
                    break;
                }
            }
        }
        if (child != nullptr)
            child->black = true;
    }
    return removed;
}


extern "C" ResourceSpritePaletteIterator InsertResourceSpritePaletteNode(ResourceSpritePaletteCache * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    ResourceSpritePaletteEntry const & entry, RedBlackTreeNode * right_hint)
{
    ResourceSpritePaletteNode * parent = static_cast<ResourceSpritePaletteNode *>(parent_base);
    ResourceSpritePaletteNode * node;
    if (parent == cache->header || (right_hint == nullptr
        && (position != nullptr || ResourceSpriteCacheKeyLess(entry.source, parent->entry.source)))) {
        node = ConstructResourceSpriteCacheNode<ResourceSpritePaletteNode, ResourceSpritePaletteStoredEntry>(entry);
        ResourceSpriteCacheLink<ResourceSpritePaletteNode>(parent->left) = node;
        if (parent == cache->header) {
            ResourceSpriteCacheLink<ResourceSpritePaletteNode>(parent->parent) = node;
            ResourceSpriteCacheLink<ResourceSpritePaletteNode>(cache->header->right) = node;
        } else if (parent == ResourceSpriteCacheLink<ResourceSpritePaletteNode>(cache->header->left)) {
            ResourceSpriteCacheLink<ResourceSpritePaletteNode>(cache->header->left) = node;
        }
    } else {
        node = ConstructResourceSpriteCacheNode<ResourceSpritePaletteNode, ResourceSpritePaletteStoredEntry>(entry);
        ResourceSpriteCacheLink<ResourceSpritePaletteNode>(parent->right) = node;
        if (parent == ResourceSpriteCacheLink<ResourceSpritePaletteNode>(cache->header->right))
            ResourceSpriteCacheLink<ResourceSpritePaletteNode>(cache->header->right) = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, cache->header->parent);
    ++cache->count;
    return ResourceSpritePaletteIterator(node);
}


extern "C" ResourceSpritePaletteInsertResult InsertResourceSpritePalette(ResourceSpritePaletteCache * cache,
    ResourceSpritePaletteEntry const * entry)
{
    ResourceSpritePaletteNode * parent = cache->header;
    ResourceSpritePaletteNode * position = ResourceSpriteCacheLink<ResourceSpritePaletteNode>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = ResourceSpriteCacheKeyLess(entry->source, position->entry.source);
        position = less ? ResourceSpriteCacheLink<ResourceSpritePaletteNode>(position->left)
            : ResourceSpriteCacheLink<ResourceSpritePaletteNode>(position->right);
    }
    ResourceSpritePaletteIterator previous(parent);
    if (less) {
        ResourceSpritePaletteIterator begin(ResourceSpriteCacheLink<ResourceSpritePaletteNode>(cache->header->left));
        if (previous == begin)
            return ResourceSpritePaletteInsertResult(InsertResourceSpritePaletteNode(cache, position, parent, *entry, nullptr), true);
        previous.node = static_cast<ResourceSpritePaletteNode *>(PreviousRedBlackTreeNode(previous.node));
    }
    if (ResourceSpriteCacheKeyLess(static_cast<ResourceSpritePaletteNode *>(previous.node)->entry.source, entry->source))
        return ResourceSpritePaletteInsertResult(InsertResourceSpritePaletteNode(cache, position, parent, *entry, nullptr), true);
    return ResourceSpritePaletteInsertResult(previous, false);
}

struct ResourceSpritePaletteKeyOfValue {
    IndexedResourcePaletteBank const * const & operator()(ResourceSpritePaletteEntry const & value) const
    {
        return value.source;
    }
    IndexedResourcePaletteBank const * const & operator()(ResourceSpritePaletteStoredEntry const & value) const
    {
        return value.source;
    }
};

static inline ResourceSpritePaletteStoredEntry & ResourceSpritePaletteValue(RedBlackTreeNode * node)
{
    return static_cast<ResourceSpritePaletteNode *>(node)->entry;
}

static inline IndexedResourcePaletteBank const * const & ResourceSpritePaletteKey(RedBlackTreeNode * node)
{
    return ResourceSpritePaletteKeyOfValue()(ResourceSpritePaletteValue(node));
}

ResourceSpritePaletteIterator ResourceSpritePaletteCache::InsertWithHint(
    ResourceSpritePaletteIterator hint, ResourceSpritePaletteEntry const & entry)
{
    if (hint.node == ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->left)) {
        if (count == 0)
            return InsertResourceSpritePalette(this, &entry).iterator;
        if (ResourceSpriteCacheKeyLess(ResourceSpritePaletteKeyOfValue()(entry), ResourceSpritePaletteKey(hint.node))) {
            return InsertResourceSpritePaletteNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = ResourceSpriteCacheKeyLess(ResourceSpritePaletteKey(hint.node), ResourceSpritePaletteKeyOfValue()(entry));
            if (!after_position)
                return hint;
            ResourceSpritePaletteIterator after(hint);
            after.node = static_cast<ResourceSpritePaletteNode *>(NextRedBlackTreeNode(after.node));
            if (after.node == header)
                return InsertResourceSpritePaletteNode(this, nullptr, hint.node, entry, hint.node);
            if (ResourceSpriteCacheKeyLess(ResourceSpritePaletteKeyOfValue()(entry), ResourceSpritePaletteKey(after.node))) {
                if (ResourceSpriteCacheLink<ResourceSpritePaletteNode>(hint.node->right) == nullptr)
                    return InsertResourceSpritePaletteNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpritePaletteNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertResourceSpritePalette(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (ResourceSpriteCacheKeyLess(ResourceSpritePaletteKey(ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->right)), ResourceSpritePaletteKeyOfValue()(entry)))
            return InsertResourceSpritePaletteNode(this, nullptr, ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->right), entry, header);
        else
            return InsertResourceSpritePalette(this, &entry).iterator;
    } else {
        ResourceSpritePaletteIterator before(hint);
        before.node = static_cast<ResourceSpritePaletteNode *>(PreviousRedBlackTreeNode(before.node));
        bool before_position = ResourceSpriteCacheKeyLess(ResourceSpritePaletteKeyOfValue()(entry), ResourceSpritePaletteKey(hint.node));
        if (before_position && ResourceSpriteCacheKeyLess(ResourceSpritePaletteKey(before.node), ResourceSpritePaletteKeyOfValue()(entry))) {
            if (ResourceSpriteCacheLink<ResourceSpritePaletteNode>(before.node->right) == nullptr)
                return InsertResourceSpritePaletteNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertResourceSpritePaletteNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            ResourceSpritePaletteIterator after(hint);
            after.node = static_cast<ResourceSpritePaletteNode *>(NextRedBlackTreeNode(after.node));
            bool after_position = !before_position;
            if (!before_position)
                after_position = ResourceSpriteCacheKeyLess(ResourceSpritePaletteKey(hint.node), ResourceSpritePaletteKeyOfValue()(entry));
            if (!before_position && after_position && (after.node == header
                || ResourceSpriteCacheKeyLess(ResourceSpritePaletteKeyOfValue()(entry), ResourceSpritePaletteKey(after.node)))) {
                if (ResourceSpriteCacheLink<ResourceSpritePaletteNode>(hint.node->right) == nullptr)
                    return InsertResourceSpritePaletteNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpritePaletteNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertResourceSpritePalette(this, &entry).iterator;
            }
        }
    }
}

RedBlackTreeNode * NextRedBlackTreeNode(RedBlackTreeNode * node)
{
    if (node->right != 0)
    {
        node = node->right;
        while (node->left != 0)
            node = node->left;
    }
    else
    {
        RedBlackTreeNode * parent = node->parent;
        while (node == parent->right)
        {
            node = parent;
            parent = parent->parent;
        }
        if (node->right != parent)
            node = parent;
    }
    return node;
}

void EraseResourceSpriteTileNodes(ResourceSpriteTileCache * cache, ResourceSpriteTileNode * node)
{
    while (node)
    {
        EraseResourceSpriteTileNodes(cache, (ResourceSpriteTileNode *)node->right);
        ResourceSpriteTileNode * left = (ResourceSpriteTileNode *)node->left;
        if (node) free(node);
        node = left;
    }
}

void EraseResourceSpritePaletteNodes(ResourceSpritePaletteCache * cache, ResourceSpritePaletteNode * node)
{
    while (node)
    {
        EraseResourceSpritePaletteNodes(cache, (ResourceSpritePaletteNode *)node->right);
        ResourceSpritePaletteNode * left = (ResourceSpritePaletteNode *)node->left;
        if (node) free(node);
        node = left;
    }
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".thumb\n"
    "    .align 2, 0\n"
    "\tthumb_func_start DrawCachedResourceSprites\n"
    "DrawCachedResourceSprites: \n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tsub sp, #0x28\n"
    "\tmov sl, r0\n"
    "\tstr r1, [sp, #0x10]\n"
    "\tstr r3, [sp, #0x14]\n"
    "\tldr r0, [r2, #8]\n"
    "\tstr r0, [sp, #0x18]\n"
    "\tldr r1, [r2, #0x10]\n"
    "\tstr r1, [sp, #0x1c]\n"
    "\tldr r3, [r2]\n"
    "\tmovs r0, #0\n"
    "\tcmp r3, #0\n"
    "\tbeq .L080E2BD8\n"
    "\tldrh r0, [r2, #4]\n"
    ".L080E2BD8:\n"
    "\tlsls r0, r0, #3\n"
    "\tadds r0, r3, r0\n"
    "\tstr r0, [sp, #0x20]\n"
    "\tcmp r3, r0\n"
    "\tbne .L080E2BE4\n"
    "\tb .L080E2DA2\n"
    ".L080E2BE4:\n"
    "\tldm r3!, {r0, r1}\n"
    "\tstr r0, [sp]\n"
    "\tstr r1, [sp, #4]\n"
    "\tldr r2, [sp]\n"
    "\tlsls r0, r2, #7\n"
    "\tasrs r6, r0, #0x17\n"
    "\tldr r0, [sp, #0x14]\n"
    "\tadds r6, r6, r0\n"
    "\tstr r3, [sp, #0x24]\n"
    "\tcmp r6, #0xef\n"
    "\tble .L080E2BFC\n"
    "\tb .L080E2D98\n"
    ".L080E2BFC:\n"
    "\tmov r0, sp\n"
    "\tldrb r0, [r0]\n"
    "\tlsls r0, r0, #0x18\n"
    "\tasrs r0, r0, #0x18\n"
    "\tmov r8, r0\n"
    "\tldr r1, [sp, #0x48]\n"
    "\tadd r8, r1\n"
    "\tmov r0, r8\n"
    "\tcmp r0, #0x9f\n"
    "\tble .L080E2C12\n"
    "\tb .L080E2D98\n"
    ".L080E2C12:\n"
    "\tlsls r1, r2, #0x10\n"
    "\tlsrs r1, r1, #0x1e\n"
    "\tlsls r1, r1, #2\n"
    "\tlsrs r0, r2, #0x1e\n"
    "\tadds r1, r1, r0\n"
    "\tldr r2, .L080E2C84 @ =gResourceSpritePackedCellSizes\n"
    "\tlsrs r0, r1, #1\n"
    "\tadds r0, r0, r2\n"
    "\tldrb r2, [r0]\n"
    "\tmovs r0, #1\n"
    "\tands r1, r0\n"
    "\tlsls r1, r1, #2\n"
    "\tasrs r2, r1\n"
    "\tmovs r3, #3\n"
    "\tadds r1, r2, #0\n"
    "\tands r1, r3\n"
    "\tmovs r4, #8\n"
    "\tadds r0, r4, #0\n"
    "\tlsls r0, r1\n"
    "\tadds r0, r6, r0\n"
    "\tcmp r0, #0\n"
    "\tbgt .L080E2C40\n"
    "\tb .L080E2D98\n"
    ".L080E2C40:\n"
    "\tlsrs r1, r2, #2\n"
    "\tands r1, r3\n"
    "\tadds r0, r4, #0\n"
    "\tlsls r0, r1\n"
    "\tadd r0, r8\n"
    "\tcmp r0, #0\n"
    "\tbgt .L080E2C50\n"
    "\tb .L080E2D98\n"
    ".L080E2C50:\n"
    "\tldr r0, [sp, #4]\n"
    "\tlsls r0, r0, #0x16\n"
    "\tlsrs r0, r0, #0x11\n"
    "\tldr r1, [sp, #0x18]\n"
    "\tadds r0, r1, r0\n"
    "\tstr r0, [sp, #8]\n"
    "\tmov r1, sl\n"
    "\tadds r1, #4\n"
    "\tadd r7, sp, #8\n"
    "\tldr r4, [r1, #4]\n"
    "\tldr r2, [r4, #4]\n"
    "\tmov ip, r1\n"
    "\tcmp r2, #0\n"
    "\tbeq .L080E2C8E\n"
    "\tadds r5, r0, #0\n"
    ".L080E2C6E:\n"
    "\tmovs r3, #0\n"
    "\tldr r0, [r2, #0x10]\n"
    "\tcmp r0, r5\n"
    "\tbhs .L080E2C78\n"
    "\tmovs r3, #1\n"
    ".L080E2C78:\n"
    "\tcmp r3, #0\n"
    "\tbne .L080E2C88\n"
    "\tadds r4, r2, #0\n"
    "\tldr r2, [r4, #8]\n"
    "\tb .L080E2C8A\n"
    "\t.align 2, 0\n"
    ".L080E2C84: .word gResourceSpritePackedCellSizes\n"
    ".L080E2C88:\n"
    "\tldr r2, [r2, #0xc]\n"
    ".L080E2C8A:\n"
    "\tcmp r2, #0\n"
    "\tbne .L080E2C6E\n"
    ".L080E2C8E:\n"
    "\tldr r3, [r1, #4]\n"
    "\tcmp r4, r3\n"
    "\tbeq .L080E2CA4\n"
    "\tmovs r2, #0\n"
    "\tldr r1, [r7]\n"
    "\tldr r0, [r4, #0x10]\n"
    "\tcmp r1, r0\n"
    "\tbhs .L080E2CA0\n"
    "\tmovs r2, #1\n"
    ".L080E2CA0:\n"
    "\tcmp r2, #0\n"
    "\tbeq .L080E2CA6\n"
    ".L080E2CA4:\n"
    "\tadds r4, r3, #0\n"
    ".L080E2CA6:\n"
    "\tmov r0, ip\n"
    "\tldr r1, [r0, #4]\n"
    "\teors r1, r4\n"
    "\trsbs r0, r1, #0\n"
    "\torrs r0, r1\n"
    "\tcmp r0, #0\n"
    "\tbge .L080E2CBE\n"
    "\tldr r1, [r4, #0x14]\n"
    "\tmov r0, sl\n"
    "\tbl GetObjTileIndex\n"
    "\tb .L080E2CC2\n"
    ".L080E2CBE:\n"
    "\tmovs r0, #1\n"
    "\trsbs r0, r0, #0\n"
    ".L080E2CC2:\n"
    "\tmov sb, r0\n"
    "\tcmp r0, #0\n"
    "\tblt .L080E2D98\n"
    "\tldr r0, [sp, #4]\n"
    "\tlsls r0, r0, #0x10\n"
    "\tlsrs r0, r0, #0x1c\n"
    "\tlsls r0, r0, #5\n"
    "\tldr r1, [sp, #0x1c]\n"
    "\tadds r0, r1, r0\n"
    "\tstr r0, [sp, #0xc]\n"
    "\tmov r1, sl\n"
    "\tadds r1, #0x18\n"
    "\tadd r7, sp, #0xc\n"
    "\tldr r4, [r1, #4]\n"
    "\tldr r2, [r4, #4]\n"
    "\tmov ip, r1\n"
    "\tcmp r2, #0\n"
    "\tbeq .L080E2D02\n"
    "\tadds r5, r0, #0\n"
    ".L080E2CE8:\n"
    "\tmovs r3, #0\n"
    "\tldr r0, [r2, #0x10]\n"
    "\tcmp r0, r5\n"
    "\tbhs .L080E2CF2\n"
    "\tmovs r3, #1\n"
    ".L080E2CF2:\n"
    "\tcmp r3, #0\n"
    "\tbne .L080E2CFC\n"
    "\tadds r4, r2, #0\n"
    "\tldr r2, [r4, #8]\n"
    "\tb .L080E2CFE\n"
    ".L080E2CFC:\n"
    "\tldr r2, [r2, #0xc]\n"
    ".L080E2CFE:\n"
    "\tcmp r2, #0\n"
    "\tbne .L080E2CE8\n"
    ".L080E2D02:\n"
    "\tldr r3, [r1, #4]\n"
    "\tcmp r4, r3\n"
    "\tbeq .L080E2D18\n"
    "\tmovs r2, #0\n"
    "\tldr r1, [r7]\n"
    "\tldr r0, [r4, #0x10]\n"
    "\tcmp r1, r0\n"
    "\tbhs .L080E2D14\n"
    "\tmovs r2, #1\n"
    ".L080E2D14:\n"
    "\tcmp r2, #0\n"
    "\tbeq .L080E2D1A\n"
    ".L080E2D18:\n"
    "\tadds r4, r3, #0\n"
    ".L080E2D1A:\n"
    "\tmov r0, ip\n"
    "\tldr r1, [r0, #4]\n"
    "\teors r1, r4\n"
    "\trsbs r0, r1, #0\n"
    "\torrs r0, r1\n"
    "\tcmp r0, #0\n"
    "\tbge .L080E2D36\n"
    "\tldr r1, [r4, #0x14]\n"
    "\tmov r0, sl\n"
    "\tadds r0, #0x14\n"
    "\tbl GetObjPaletteBank\n"
    "\tadds r4, r0, #0\n"
    "\tb .L080E2D3A\n"
    ".L080E2D36:\n"
    "\tmovs r4, #1\n"
    "\trsbs r4, r4, #0\n"
    ".L080E2D3A:\n"
    "\tcmp r4, #0\n"
    "\tblt .L080E2D98\n"
    "\tmov r1, r8\n"
    "\tlsls r0, r1, #0x18\n"
    "\tlsrs r0, r0, #0x18\n"
    "\tldr r1, .L080E2DB4 @ =0xFFFFFF00\n"
    "\tldr r3, [sp]\n"
    "\tands r3, r1\n"
    "\torrs r3, r0\n"
    "\tldr r0, .L080E2DB8 @ =0x000001FF\n"
    "\tands r6, r0\n"
    "\tlsls r1, r6, #0x10\n"
    "\tldr r0, .L080E2DBC @ =0xFE00FFFF\n"
    "\tands r3, r0\n"
    "\torrs r3, r1\n"
    "\tstr r3, [sp]\n"
    "\tmov r1, sb\n"
    "\tlsls r0, r1, #0x16\n"
    "\tlsrs r0, r0, #0x16\n"
    "\tldr r1, .L080E2DC0 @ =0xFFFFFC00\n"
    "\tmov r5, sp\n"
    "\tldr r2, [sp, #4]\n"
    "\tands r2, r1\n"
    "\torrs r2, r0\n"
    "\tlsls r0, r4, #0x10\n"
    "\tlsrs r0, r0, #0x10\n"
    "\tmovs r1, #0xf\n"
    "\tands r0, r1\n"
    "\tlsls r0, r0, #0xc\n"
    "\tldr r1, .L080E2DC4 @ =0xFFFF0FFF\n"
    "\tands r2, r1\n"
    "\torrs r2, r0\n"
    "\tstr r2, [sp, #4]\n"
    "\tldr r0, [sp, #0x10]\n"
    "\tldrb r2, [r0]\n"
    "\tcmp r2, #0x7f\n"
    "\tbhi .L080E2D98\n"
    "\tlsls r0, r2, #3\n"
    "\tadds r0, #4\n"
    "\tldr r1, [sp, #0x10]\n"
    "\tadds r0, r1, r0\n"
    "\tstr r3, [r0]\n"
    "\tldrh r1, [r5, #4]\n"
    "\tstrh r1, [r0, #4]\n"
    "\tadds r0, r2, #1\n"
    "\tldr r1, [sp, #0x10]\n"
    "\tstrb r0, [r1]\n"
    ".L080E2D98:\n"
    "\tldr r3, [sp, #0x24]\n"
    "\tldr r0, [sp, #0x20]\n"
    "\tcmp r3, r0\n"
    "\tbeq .L080E2DA2\n"
    "\tb .L080E2BE4\n"
    ".L080E2DA2:\n"
    "\tadd sp, #0x28\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r0}\n"
    "\tbx r0\n"
    "\t.align 2, 0\n"
    ".L080E2DB4: .word 0xFFFFFF00\n"
    ".L080E2DB8: .word 0x000001FF\n"
    ".L080E2DBC: .word 0xFE00FFFF\n"
    ".L080E2DC0: .word 0xFFFFFC00\n"
    ".L080E2DC4: .word 0xFFFF0FFF\n"
    "\n"

);

inline ResourceSpriteTileCache::ResourceSpriteTileCache(Allocator const & input)
    : allocator(NodeAllocator(input)), header(nullptr)
{
    ResourceSpriteTileNode * node = static_cast<ResourceSpriteTileNode *>(malloc(sizeof(ResourceSpriteTileNode)));
    if (node == nullptr)
        node = static_cast<ResourceSpriteTileNode *>(RetryMemoryAllocation(sizeof(ResourceSpriteTileNode)));
    header = node;
    count = 0;
    unk_0C = 0;
    node->black = false;
    node->parent = nullptr;
    ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->left) = header;
    ResourceSpriteCacheLink<ResourceSpriteTileNode>(header->right) = header;
}

inline ResourceSpritePaletteCache::ResourceSpritePaletteCache(Allocator const & input)
    : allocator(NodeAllocator(input)), header(nullptr)
{
    ResourceSpritePaletteNode * node = static_cast<ResourceSpritePaletteNode *>(malloc(sizeof(ResourceSpritePaletteNode)));
    if (node == nullptr)
        node = static_cast<ResourceSpritePaletteNode *>(RetryMemoryAllocation(sizeof(ResourceSpritePaletteNode)));
    header = node;
    count = 0;
    unk_0C = 0;
    node->black = false;
    node->parent = nullptr;
    ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->left) = header;
    ResourceSpriteCacheLink<ResourceSpritePaletteNode>(header->right) = header;
}

ResourceSpriteRendererStorage::ResourceSpriteRendererStorage()
    : tiles(), tile_cache(), palettes(), palette_cache()
{
}
