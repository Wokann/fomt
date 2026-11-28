#pragma implementation "town_map.hh"
#include "town_map.hh"


void EraseTownMapMarkerNodes(TownMapMarkerCounts * counts, TownMapMarkerNode * node)
{
    while (node != nullptr) {
        EraseTownMapMarkerNodes(counts, static_cast<TownMapMarkerNode *>(node->right));
        TownMapMarkerNode * left = static_cast<TownMapMarkerNode *>(node->left);
        if (node != nullptr)
            free(node);
        node = left;
    }
}

static inline TownMapMarkerNode *& TownMapMarkerLink(RedBlackTreeNode *& link)
{
    return reinterpret_cast<TownMapMarkerNode *&>(link);
}

static inline TownMapMarkerNode * ConstructTownMapMarkerNode(TownMapMarkerCountEntry const & entry)
{
    TownMapMarkerNode * node = static_cast<TownMapMarkerNode *>(malloc(sizeof(TownMapMarkerNode)));
    if (node == nullptr)
        node = static_cast<TownMapMarkerNode *>(RetryMemoryAllocation(sizeof(TownMapMarkerNode)));
    new (&node->entry) TownMapMarkerStoredEntry(entry);
    return node;
}

extern "C" TownMapMarkerIterator InsertTownMapMarkerNode(TownMapMarkerCounts * counts,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    TownMapMarkerCountEntry const & entry, RedBlackTreeNode * right_hint)
{
    TownMapMarkerNode * parent = static_cast<TownMapMarkerNode *>(parent_base);
    TownMapMarkerNode * node;
    if (parent == counts->header || (right_hint == nullptr
        && (position != nullptr || entry.position < parent->entry.position))) {
        node = ConstructTownMapMarkerNode(entry);
        TownMapMarkerLink(parent->left) = node;
        if (parent == counts->header) {
            TownMapMarkerLink(parent->parent) = node;
            TownMapMarkerLink(counts->header->right) = node;
        } else if (parent == TownMapMarkerLink(counts->header->left)) {
            TownMapMarkerLink(counts->header->left) = node;
        }
    } else {
        node = ConstructTownMapMarkerNode(entry);
        TownMapMarkerLink(parent->right) = node;
        if (parent == TownMapMarkerLink(counts->header->right))
            TownMapMarkerLink(counts->header->right) = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, counts->header->parent);
    ++counts->node_count;
    return TownMapMarkerIterator(node);
}

extern "C" TownMapMarkerInsertResult InsertTownMapMarkerCount(TownMapMarkerCounts * counts,
    TownMapMarkerCountEntry const * entry)
{
    TownMapMarkerNode * parent = counts->header;
    TownMapMarkerNode * position = static_cast<TownMapMarkerNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = entry->position < position->entry.position;
        position = less ? static_cast<TownMapMarkerNode *>(position->left)
            : static_cast<TownMapMarkerNode *>(position->right);
    }
    TownMapMarkerIterator previous(parent);
    if (less) {
        TownMapMarkerIterator begin(static_cast<TownMapMarkerNode *>(counts->header->left));
        if (previous == begin)
            return TownMapMarkerInsertResult(InsertTownMapMarkerNode(counts, position, parent, *entry, nullptr), true);
        previous.node = static_cast<TownMapMarkerNode *>(PreviousRedBlackTreeNode(previous.node));
    }
    if (previous.node->entry.position < entry->position)
        return TownMapMarkerInsertResult(InsertTownMapMarkerNode(counts, position, parent, *entry, nullptr), true);
    return TownMapMarkerInsertResult(previous, false);
}

static inline bool TownMapMarkerKeyLess(TownMapMarkerPosition const & first,
    TownMapMarkerPosition const & second)
{
    return first < second;
}

struct TownMapMarkerKeyOfValue {
    TownMapMarkerPosition const & operator()(TownMapMarkerCountEntry const & value) const
    {
        return value.position;
    }
    TownMapMarkerPosition const & operator()(TownMapMarkerStoredEntry const & value) const
    {
        return value.position;
    }
};

static inline TownMapMarkerStoredEntry & TownMapMarkerValue(RedBlackTreeNode * node)
{
    return static_cast<TownMapMarkerNode *>(node)->entry;
}

static inline TownMapMarkerPosition const & TownMapMarkerKey(RedBlackTreeNode * node)
{
    return TownMapMarkerKeyOfValue()(TownMapMarkerValue(node));
}

TownMapMarkerIterator TownMapMarkerCounts::InsertWithHint(
    TownMapMarkerIterator hint, TownMapMarkerCountEntry const & entry)
{
    if (hint.node == TownMapMarkerLink(header->left)) {
        if (node_count == 0)
            return InsertTownMapMarkerCount(this, &entry).iterator;
        if (TownMapMarkerKeyLess(TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(hint.node))) {
            return InsertTownMapMarkerNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = TownMapMarkerKeyLess(TownMapMarkerKey(hint.node), TownMapMarkerKeyOfValue()(entry));
            if (!after_position)
                return hint;
            TownMapMarkerIterator after(hint);
            after.node = static_cast<TownMapMarkerNode *>(NextRedBlackTreeNode(after.node));
            if (after.node == header)
                return InsertTownMapMarkerNode(this, nullptr, hint.node, entry, hint.node);
            if (TownMapMarkerKeyLess(TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(after.node))) {
                if (TownMapMarkerLink(hint.node->right) == nullptr)
                    return InsertTownMapMarkerNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertTownMapMarkerNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertTownMapMarkerCount(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (TownMapMarkerKeyLess(TownMapMarkerKey(TownMapMarkerLink(header->right)), TownMapMarkerKeyOfValue()(entry)))
            return InsertTownMapMarkerNode(this, nullptr, TownMapMarkerLink(header->right), entry, hint.node);
        else
            return InsertTownMapMarkerCount(this, &entry).iterator;
    } else {
        TownMapMarkerIterator before(hint);
        before.node = static_cast<TownMapMarkerNode *>(PreviousRedBlackTreeNode(before.node));
        bool before_position = TownMapMarkerKeyLess(TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(hint.node));
        if (before_position && TownMapMarkerKeyLess(TownMapMarkerKey(before.node), TownMapMarkerKeyOfValue()(entry))) {
            if (TownMapMarkerLink(before.node->right) == nullptr)
                return InsertTownMapMarkerNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertTownMapMarkerNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            TownMapMarkerIterator after(hint);
            after.node = static_cast<TownMapMarkerNode *>(NextRedBlackTreeNode(after.node));
            bool after_position = !before_position;
            if (!before_position)
                after_position = TownMapMarkerKeyLess(TownMapMarkerKey(hint.node), TownMapMarkerKeyOfValue()(entry));
            if (!before_position && after_position && (after.node == header
                || TownMapMarkerKeyLess(TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(after.node)))) {
                if (TownMapMarkerLink(hint.node->right) == nullptr)
                    return InsertTownMapMarkerNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertTownMapMarkerNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertTownMapMarkerCount(this, &entry).iterator;
            }
        }
    }
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "thumb_func_start _._13TownMapUiCore\n"
    "_._13TownMapUiCore:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, r8\n"
    "    push {r7}\n"
    "    adds r5, r0, #0\n"
    "    mov r8, r1\n"
    "    movs r0, #238\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r0, [r4, #8]\n"
    "    cmp r0, #0\n"
    "    beq .Ltown_tree_3_0\n"
    "    ldr r0, [r4, #4]\n"
    "    ldr r1, [r0, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl EraseTownMapMarkerNodes\n"
    "    ldr r0, [r4, #4]\n"
    "    str r0, [r0, #8]\n"
    "    ldr r0, [r4, #4]\n"
    "    movs r1, #0\n"
    "    str r1, [r0, #4]\n"
    "    ldr r0, [r4, #4]\n"
    "    str r0, [r0, #12]\n"
    "    str r1, [r4, #8]\n"
    ".Ltown_tree_3_0:\n"
    "    ldr r0, [r4, #4]\n"
    "    cmp r0, #0\n"
    "    beq .Ltown_tree_3_1\n"
    "    bl free\n"
    ".Ltown_tree_3_1:\n"
    "    movs r1, #230\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    ldr r2, [r0, #4]\n"
    "    ldr r1, [r0, #0]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #32\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #28\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #24\n"
    "    cmp r1, r2\n"
    "    beq .Ltown_tree_3_3\n"
    ".Ltown_tree_3_2:\n"
    "    adds r1, #28\n"
    "    cmp r1, r2\n"
    "    bne .Ltown_tree_3_2\n"
    ".Ltown_tree_3_3:\n"
    "    ldr r0, [r0, #0]\n"
    "    cmp r0, #0\n"
    "    beq .Ltown_tree_3_4\n"
    "    bl free\n"
    ".Ltown_tree_3_4:\n"
    "    movs r0, #206\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r0, .Ltown_tree_3_6\n"
    "    str r0, [r1, #0]\n"
    "    str r0, [r5, #40]\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._22ResourceSpriteRenderer\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #2\n"
    "    bl _._24MapClockStatusHudContent\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #2\n"
    "    bl _._12UiStateOwner\n"
    "    ldr r1, [r5, #12]\n"
    "    cmp r1, #0\n"
    "    beq .Ltown_tree_3_5\n"
    "    ldr r0, [r1, #0]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Ltown_tree_3_5:\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    bl _._15HardwareContext\n"
    "    pop {r3}\n"
    "    mov r8, r3\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    ".Ltown_tree_3_6: .word __vt_23IndexedResourceProvider\n"
);
