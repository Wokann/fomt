#pragma implementation "saved_map_tree.hh"
#include "saved_map_tree.hh"
#include "world_map.hh"
#include "resource_sprite_cache.hh"

static inline bool SavedMapTreeKeyLess(i32 const & first, i32 const & second)
{
    return first < second;
}


static inline SavedMapTreeNode * ConstructSavedMapTreeNode(SavedMapTreeEntry const & entry)
{
    SavedMapTreeNode * node = static_cast<SavedMapTreeNode *>(malloc(sizeof(SavedMapTreeNode)));
    if (node == nullptr)
        node = static_cast<SavedMapTreeNode *>(RetryMemoryAllocation(sizeof(SavedMapTreeNode)));
    new (&node->entry) SavedMapTreeStoredEntry(entry);
    return node;
}

extern "C" SavedMapTreeIterator InsertSavedMapTreeNode(SavedMapTreeState * state,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    SavedMapTreeEntry const & entry, RedBlackTreeNode * right_hint)
{
    SavedMapTreeNode * parent = static_cast<SavedMapTreeNode *>(parent_base);
    SavedMapTreeNode * node;
    if (parent == state->header || (right_hint == nullptr
        && (position != nullptr || SavedMapTreeKeyLess(entry.key, parent->entry.key)))) {
        node = ConstructSavedMapTreeNode(entry);
        parent->left = node;
        if (parent == state->header) {
            parent->parent = node;
            state->header->right = node;
        } else if (parent == state->header->left) {
            state->header->left = node;
        }
    } else {
        node = ConstructSavedMapTreeNode(entry);
        parent->right = node;
        if (parent == state->header->right)
            state->header->right = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, state->header->parent);
    ++state->node_count;
    return SavedMapTreeIterator(node);
}

extern "C" SavedMapTreeInsertResult InsertSavedMapTreeEntry(SavedMapTreeState * state,
    SavedMapTreeEntry const * entry)
{
    SavedMapTreeNode * parent = static_cast<SavedMapTreeNode *>(state->header);
    SavedMapTreeNode * position = static_cast<SavedMapTreeNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = SavedMapTreeKeyLess(entry->key, position->entry.key);
        position = static_cast<SavedMapTreeNode *>(less ? position->left : position->right);
    }
    SavedMapTreeIterator previous(parent);
    if (less) {
        SavedMapTreeIterator begin(static_cast<SavedMapTreeNode *>(state->header->left));
        if (previous == begin)
            return SavedMapTreeInsertResult(InsertSavedMapTreeNode(state, position, parent, *entry, nullptr), true);
        previous.node = static_cast<SavedMapTreeNode *>(PreviousRedBlackTreeNode(previous.node));
    }
    if (SavedMapTreeKeyLess(previous.node->entry.key, entry->key))
        return SavedMapTreeInsertResult(InsertSavedMapTreeNode(state, position, parent, *entry, nullptr), true);
    return SavedMapTreeInsertResult(previous, false);
}


void DestroySavedWorldMap(GameSceneSavedMap * map, int flags)
{
    SavedMapTreeState * state = &map->saved_tree.state;
    if (state->node_count != 0) {
        EraseSavedMapTreeNodes(state, static_cast<SavedMapTreeNode *>(state->header->parent));
        state->header->left = state->header;
        state->header->parent = nullptr;
        state->header->right = state->header;
        state->node_count = 0;
    }
    if (state->header != nullptr)
        free(state->header);
    DestroyWorldMapBase(map, flags);
}

inline SavedMapTreeState::SavedMapTreeState(Allocator const & allocator)
    : SavedMapTreeAllocation(NodeAllocator(allocator))
{
    SavedMapTreeNode * node = static_cast<SavedMapTreeNode *>(malloc(sizeof(SavedMapTreeNode)));
    if (node == nullptr)
        node = static_cast<SavedMapTreeNode *>(RetryMemoryAllocation(sizeof(SavedMapTreeNode)));
    header = node;
    node_count = 0;
    unk_0C = 0;
    node->black = false;
    node->parent = nullptr;
    header->left = header;
    header->right = header;
}

SavedMapTree::SavedMapTree()
    : state()
{
}
