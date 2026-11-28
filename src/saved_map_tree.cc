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
        SavedMapTreeLink(parent->left) = node;
        if (parent == state->header) {
            SavedMapTreeLink(parent->parent) = node;
            SavedMapTreeLink(state->header->right) = node;
        } else if (parent == SavedMapTreeLink(state->header->left)) {
            SavedMapTreeLink(state->header->left) = node;
        }
    } else {
        node = ConstructSavedMapTreeNode(entry);
        SavedMapTreeLink(parent->right) = node;
        if (parent == SavedMapTreeLink(state->header->right))
            SavedMapTreeLink(state->header->right) = node;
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
    SavedMapTreeNode * parent = state->header;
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
        SavedMapTreeLink(state->header->left) = state->header;
        SavedMapTreeLink(state->header->parent) = nullptr;
        SavedMapTreeLink(state->header->right) = state->header;
        state->node_count = 0;
    }
    if (state->header != nullptr)
        free(state->header);
    DestroyWorldMapBase(map, flags);
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "thumb_func_start __12SavedMapTree\n"
    "__12SavedMapTree:\n"
    "    push {r4, r5, r6, lr}\n"
    "    sub sp, #8\n"
    "    adds r6, r0, #0\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #8\n"
    "    movs r5, #0\n"
    "    str r5, [r4, #4]\n"
    "    movs r0, #24\n"
    "    bl malloc\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_2_0\n"
    "    movs r0, #24\n"
    "    bl RetryMemoryAllocation\n"
    ".Lscalar_2_0:\n"
    "    str r0, [r4, #4]\n"
    "    str r5, [r4, #8]\n"
    "    str r5, [r4, #12]\n"
    "    strb r5, [r0, #0]\n"
    "    str r5, [r0, #4]\n"
    "    ldr r0, [r4, #4]\n"
    "    str r0, [r0, #8]\n"
    "    ldr r0, [r4, #4]\n"
    "    str r0, [r0, #12]\n"
    "    adds r0, r6, #0\n"
    "    add sp, #8\n"
    "    pop {r4, r5, r6}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
);
