#include "shop_resource_slots.hh"

#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#include "resource_sprite_cache.hh"
#include "allocation_failure.hh"
#include <stdlib.h>
#include <new>

// Preserve the original header reload after installing the root.
template <typename Node>
static inline Node *& ShopResourceSlotLink(RedBlackTreeNode *& link)
{
    return reinterpret_cast<Node *&>(link);
}

template <typename Key>
static inline bool ShopResourceSlotKeyLess(Key const & first, Key const & second)
{
    return first < second;
}

template <typename Node, typename StoredEntry, typename Entry>
static inline Node * ConstructShopResourceSlotNode(Entry const & entry)
{
    Node * node = static_cast<Node *>(malloc(sizeof(Node)));
    if (node == nullptr)
        node = static_cast<Node *>(RetryMemoryAllocation(sizeof(Node)));
    new (&node->entry) StoredEntry(entry);
    return node;
}

void EraseShopResourceSlotNodes(ShopResourceSlotMap * cache, ShopResourceSlotNode * node)
{
    while (node)
    {
        EraseShopResourceSlotNodes(cache, (ShopResourceSlotNode *)node->right);
        ShopResourceSlotNode * left = (ShopResourceSlotNode *)node->left;
        if (node) free(node);
        node = left;
    }
}

extern "C" ShopResourceSlotIterator InsertShopResourceSlotNode(ShopResourceSlotMap * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    ShopResourceSlotEntry const & entry, RedBlackTreeNode * right_hint)
{
    ShopResourceSlotNode * parent = static_cast<ShopResourceSlotNode *>(parent_base);
    ShopResourceSlotNode * node;
    if (parent == cache->header || (right_hint == nullptr
        && (position != nullptr || ShopResourceSlotKeyLess(entry.source, parent->entry.source)))) {
        node = ConstructShopResourceSlotNode<ShopResourceSlotNode, ShopResourceSlotStoredEntry>(entry);
        parent->left = node;
        if (parent == cache->header) {
            ShopResourceSlotLink<ShopResourceSlotNode>(parent->parent) = node;
            cache->header->right = node;
        } else if (parent == cache->header->left) {
            cache->header->left = node;
        }
    } else {
        node = ConstructShopResourceSlotNode<ShopResourceSlotNode, ShopResourceSlotStoredEntry>(entry);
        parent->right = node;
        if (parent == cache->header->right)
            cache->header->right = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, cache->header->parent);
    ++cache->count;
    return ShopResourceSlotIterator(node);
}

extern "C" ShopResourceSlotInsertResult InsertShopResourceSlot(ShopResourceSlotMap * cache,
    ShopResourceSlotEntry const * entry)
{
    ShopResourceSlotNode * parent = cache->header;
    ShopResourceSlotNode * position = static_cast<ShopResourceSlotNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = ShopResourceSlotKeyLess(entry->source, position->entry.source);
        position = less ? static_cast<ShopResourceSlotNode *>(position->left)
            : static_cast<ShopResourceSlotNode *>(position->right);
    }
    ShopResourceSlotIterator previous(parent);
    if (less) {
        ShopResourceSlotIterator begin(static_cast<ShopResourceSlotNode *>(cache->header->left));
        if (previous == begin)
            return ShopResourceSlotInsertResult(InsertShopResourceSlotNode(cache, position, parent, *entry, nullptr), true);
        previous.node = static_cast<ShopResourceSlotNode *>(PreviousRedBlackTreeNode(previous.node));
    }
    if (ShopResourceSlotKeyLess(previous.node->entry.source, entry->source))
        return ShopResourceSlotInsertResult(InsertShopResourceSlotNode(cache, position, parent, *entry, nullptr), true);
    return ShopResourceSlotInsertResult(previous, false);
}

struct ShopResourceSlotKeyOfValue {
    void const * const & operator()(ShopResourceSlotEntry const & value) const
    {
        return value.source;
    }
    void const * const & operator()(ShopResourceSlotStoredEntry const & value) const
    {
        return value.source;
    }
};

static inline ShopResourceSlotStoredEntry & ShopResourceSlotValue(RedBlackTreeNode * node)
{
    return static_cast<ShopResourceSlotNode *>(node)->entry;
}

static inline void const * const & ShopResourceSlotKey(RedBlackTreeNode * node)
{
    return ShopResourceSlotKeyOfValue()(ShopResourceSlotValue(node));
}

ShopResourceSlotIterator ShopResourceSlotMap::InsertWithHint(
    ShopResourceSlotIterator hint, ShopResourceSlotEntry const & entry)
{
    if (hint.node == header->left) {
        if (count == 0)
            return InsertShopResourceSlot(this, &entry).iterator;
        if (ShopResourceSlotKeyLess(ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(hint.node))) {
            return InsertShopResourceSlotNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = ShopResourceSlotKeyLess(ShopResourceSlotKey(hint.node), ShopResourceSlotKeyOfValue()(entry));
            if (!after_position)
                return hint;
            ShopResourceSlotIterator after(hint);
            after.node = static_cast<ShopResourceSlotNode *>(NextRedBlackTreeNode(after.node));
            if (after.node == header)
                return InsertShopResourceSlotNode(this, nullptr, hint.node, entry, hint.node);
            if (ShopResourceSlotKeyLess(ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(after.node))) {
                if (hint.node->right == nullptr)
                    return InsertShopResourceSlotNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertShopResourceSlotNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertShopResourceSlot(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (ShopResourceSlotKeyLess(ShopResourceSlotKey(header->right), ShopResourceSlotKeyOfValue()(entry)))
            return InsertShopResourceSlotNode(this, nullptr, header->right, entry, header);
        else
            return InsertShopResourceSlot(this, &entry).iterator;
    } else {
        ShopResourceSlotIterator before(hint);
        before.node = static_cast<ShopResourceSlotNode *>(PreviousRedBlackTreeNode(before.node));
        bool before_position = ShopResourceSlotKeyLess(ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(hint.node));
        if (before_position && ShopResourceSlotKeyLess(ShopResourceSlotKey(before.node), ShopResourceSlotKeyOfValue()(entry))) {
            if (before.node->right == nullptr)
                return InsertShopResourceSlotNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertShopResourceSlotNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            ShopResourceSlotIterator after(hint);
            after.node = static_cast<ShopResourceSlotNode *>(NextRedBlackTreeNode(after.node));
            bool after_position = !before_position;
            if (!before_position)
                after_position = ShopResourceSlotKeyLess(ShopResourceSlotKey(hint.node), ShopResourceSlotKeyOfValue()(entry));
            if (!before_position && after_position && (after.node == header
                || ShopResourceSlotKeyLess(ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(after.node)))) {
                if (hint.node->right == nullptr)
                    return InsertShopResourceSlotNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertShopResourceSlotNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertShopResourceSlot(this, &entry).iterator;
            }
        }
    }
}

#endif
