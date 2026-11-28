#include "shop_resource_slots.hh"

#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#include "resource_sprite_cache.hh"
#include "allocation_failure.hh"
#include <stdlib.h>
#include <new>

// A typed tree exposes its base-node links as references to its node type.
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
        ShopResourceSlotLink<ShopResourceSlotNode>(parent->left) = node;
        if (parent == cache->header) {
            ShopResourceSlotLink<ShopResourceSlotNode>(parent->parent) = node;
            ShopResourceSlotLink<ShopResourceSlotNode>(cache->header->right) = node;
        } else if (parent == ShopResourceSlotLink<ShopResourceSlotNode>(cache->header->left)) {
            ShopResourceSlotLink<ShopResourceSlotNode>(cache->header->left) = node;
        }
    } else {
        node = ConstructShopResourceSlotNode<ShopResourceSlotNode, ShopResourceSlotStoredEntry>(entry);
        ShopResourceSlotLink<ShopResourceSlotNode>(parent->right) = node;
        if (parent == ShopResourceSlotLink<ShopResourceSlotNode>(cache->header->right))
            ShopResourceSlotLink<ShopResourceSlotNode>(cache->header->right) = node;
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
    ShopResourceSlotNode * position = ShopResourceSlotLink<ShopResourceSlotNode>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = ShopResourceSlotKeyLess(entry->source, position->entry.source);
        position = less ? ShopResourceSlotLink<ShopResourceSlotNode>(position->left)
            : ShopResourceSlotLink<ShopResourceSlotNode>(position->right);
    }
    ShopResourceSlotIterator previous(parent);
    if (less) {
        ShopResourceSlotIterator begin(ShopResourceSlotLink<ShopResourceSlotNode>(cache->header->left));
        if (previous == begin)
            return ShopResourceSlotInsertResult(InsertShopResourceSlotNode(cache, position, parent, *entry, nullptr), true);
        previous.node = static_cast<ShopResourceSlotNode *>(PreviousRedBlackTreeNode(previous.node));
    }
    if (ShopResourceSlotKeyLess(previous.node->entry.source, entry->source))
        return ShopResourceSlotInsertResult(InsertShopResourceSlotNode(cache, position, parent, *entry, nullptr), true);
    return ShopResourceSlotInsertResult(previous, false);
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".thumb\n"
    ".align 2, 0\n"
    "\tthumb_func_start InsertShopResourceSlotWithHint\n"
    "InsertShopResourceSlotWithHint: @ 0x080E5664\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sb\n"
    "\tmov r6, r8\n"
    "\tpush {r6, r7}\n"
    "\tsub sp, #0x18\n"
    "\tadds r7, r0, #0\n"
    "\tadds r6, r1, #0\n"
    "\tmov r8, r2\n"
    "\tadds r4, r3, #0\n"
    "\tldr r1, [r6, #4]\n"
    "\tldr r2, [r2]\n"
    "\tldr r0, [r1, #8]\n"
    "\tcmp r2, r0\n"
    "\tbne .L080E56F4\n"
    "\tldr r0, [r6, #8]\n"
    "\tcmp r0, #0\n"
    "\tbne .L080E5694\n"
    "\tadd r0, sp, #8\n"
    "\tadds r1, r6, #0\n"
    "\tadds r2, r4, #0\n"
    "\tbl InsertShopResourceSlot\n"
    "\tldr r0, [sp, #8]\n"
    "\tb .L080E5808\n"
    ".L080E5694:\n"
    "\tmovs r0, #0\n"
    "\tldr r1, [r2, #0x10]\n"
    "\tadds r3, r2, #0\n"
    "\tldr r2, [r4]\n"
    "\tcmp r2, r1\n"
    "\tbhs .L080E56A2\n"
    "\tmovs r0, #1\n"
    ".L080E56A2:\n"
    "\tmov sb, r0\n"
    "\tcmp r0, #0\n"
    "\tbne .L080E5768\n"
    "\tmovs r0, #0\n"
    "\tcmp r1, r2\n"
    "\tbhs .L080E56B0\n"
    "\tmovs r0, #1\n"
    ".L080E56B0:\n"
    "\tcmp r0, #0\n"
    "\tbne .L080E56B8\n"
    "\tstr r3, [r7]\n"
    "\tb .L080E580A\n"
    ".L080E56B8:\n"
    "\tstr r3, [sp, #8]\n"
    "\tadds r0, r3, #0\n"
    "\tbl NextRedBlackTreeNode\n"
    "\tadds r2, r0, #0\n"
    "\tstr r2, [sp, #8]\n"
    "\tldr r0, [r6, #4]\n"
    "\tcmp r2, r0\n"
    "\tbne .L080E56D0\n"
    "\tmov r0, r8\n"
    "\tldr r3, [r0]\n"
    "\tb .L080E57CE\n"
    ".L080E56D0:\n"
    "\tmovs r3, #0\n"
    "\tldr r1, [r4]\n"
    "\tldr r0, [r2, #0x10]\n"
    "\tadds r5, r2, #0\n"
    "\tcmp r1, r0\n"
    "\tbhs .L080E56DE\n"
    "\tmovs r3, #1\n"
    ".L080E56DE:\n"
    "\tcmp r3, #0\n"
    "\tbne .L080E56E4\n"
    "\tb .L080E57FC\n"
    ".L080E56E4:\n"
    "\tmov r1, r8\n"
    "\tldr r3, [r1]\n"
    "\tldr r0, [r3, #0xc]\n"
    "\tcmp r0, #0\n"
    "\tbeq .L080E57CE\n"
    "\tstr r4, [sp]\n"
    "\tmov r0, sb\n"
    "\tb .L080E57E2\n"
    ".L080E56F4:\n"
    "\tcmp r2, r1\n"
    "\tbne .L080E571E\n"
    "\tldr r3, [r2, #0xc]\n"
    "\tmovs r5, #0\n"
    "\tldr r1, [r3, #0x10]\n"
    "\tldr r0, [r4]\n"
    "\tcmp r1, r0\n"
    "\tbhs .L080E5706\n"
    "\tmovs r5, #1\n"
    ".L080E5706:\n"
    "\tcmp r5, #0\n"
    "\tbeq .L080E5710\n"
    "\tstr r4, [sp]\n"
    "\tstr r2, [sp, #4]\n"
    "\tb .L080E57D2\n"
    ".L080E5710:\n"
    "\tadd r0, sp, #8\n"
    "\tadds r1, r6, #0\n"
    "\tadds r2, r4, #0\n"
    "\tbl InsertShopResourceSlot\n"
    "\tldr r0, [sp, #8]\n"
    "\tb .L080E5808\n"
    ".L080E571E:\n"
    "\tstr r2, [sp, #8]\n"
    "\tadds r0, r2, #0\n"
    "\tbl PreviousRedBlackTreeNode\n"
    "\tadds r2, r0, #0\n"
    "\tstr r2, [sp, #8]\n"
    "\tmov r1, r8\n"
    "\tldr r3, [r1]\n"
    "\tmovs r5, #0\n"
    "\tldr r1, [r4]\n"
    "\tldr r0, [r3, #0x10]\n"
    "\tcmp r1, r0\n"
    "\tbhs .L080E573A\n"
    "\tmovs r5, #1\n"
    ".L080E573A:\n"
    "\tmov sb, r5\n"
    "\tcmp r5, #0\n"
    "\tbeq .L080E577A\n"
    "\tmovs r0, #0\n"
    "\tmov ip, r0\n"
    "\tldr r0, [r2, #0x10]\n"
    "\tadds r5, r2, #0\n"
    "\tcmp r0, r1\n"
    "\tbhs .L080E5750\n"
    "\tmovs r1, #1\n"
    "\tmov ip, r1\n"
    ".L080E5750:\n"
    "\tmov r0, ip\n"
    "\tcmp r0, #0\n"
    "\tbeq .L080E577A\n"
    "\tldr r0, [r5, #0xc]\n"
    "\tcmp r0, #0\n"
    "\tbne .L080E5768\n"
    "\tstr r4, [sp]\n"
    "\tstr r5, [sp, #4]\n"
    "\tadds r0, r7, #0\n"
    "\tadds r1, r6, #0\n"
    "\tmovs r2, #0\n"
    "\tb .L080E57EA\n"
    ".L080E5768:\n"
    "\tstr r4, [sp]\n"
    "\tmovs r0, #0\n"
    "\tstr r0, [sp, #4]\n"
    "\tadds r0, r7, #0\n"
    "\tadds r1, r6, #0\n"
    "\tadds r2, r3, #0\n"
    "\tbl InsertShopResourceSlotNode\n"
    "\tb .L080E580A\n"
    ".L080E577A:\n"
    "\tmov r1, r8\n"
    "\tldr r0, [r1]\n"
    "\tstr r0, [sp, #0xc]\n"
    "\tbl NextRedBlackTreeNode\n"
    "\tmov ip, r0\n"
    "\tstr r0, [sp, #0xc]\n"
    "\tmovs r0, #1\n"
    "\tmov r1, sb\n"
    "\teors r1, r0\n"
    "\tmov r0, sb\n"
    "\tcmp r0, #0\n"
    "\tbne .L080E57F2\n"
    "\tmov r1, r8\n"
    "\tldr r0, [r1]\n"
    "\tmovs r5, #0\n"
    "\tldr r1, [r0, #0x10]\n"
    "\tadds r3, r0, #0\n"
    "\tldr r2, [r4]\n"
    "\tcmp r1, r2\n"
    "\tbhs .L080E57A6\n"
    "\tmovs r5, #1\n"
    ".L080E57A6:\n"
    "\tadds r1, r5, #0\n"
    "\tcmp r1, #0\n"
    "\tbeq .L080E57F2\n"
    "\tldr r0, [r6, #4]\n"
    "\tmov r5, ip\n"
    "\tcmp r5, r0\n"
    "\tbeq .L080E57C8\n"
    "\tmovs r0, #0\n"
    "\tmov ip, r0\n"
    "\tldr r0, [r5, #0x10]\n"
    "\tcmp r2, r0\n"
    "\tbhs .L080E57C2\n"
    "\tmovs r0, #1\n"
    "\tmov ip, r0\n"
    ".L080E57C2:\n"
    "\tmov r0, ip\n"
    "\tcmp r0, #0\n"
    "\tbeq .L080E57F2\n"
    ".L080E57C8:\n"
    "\tldr r0, [r3, #0xc]\n"
    "\tcmp r0, #0\n"
    "\tbne .L080E57DE\n"
    ".L080E57CE:\n"
    "\tstr r4, [sp]\n"
    "\tstr r3, [sp, #4]\n"
    ".L080E57D2:\n"
    "\tadds r0, r7, #0\n"
    "\tadds r1, r6, #0\n"
    "\tmovs r2, #0\n"
    "\tbl InsertShopResourceSlotNode\n"
    "\tb .L080E580A\n"
    ".L080E57DE:\n"
    "\tstr r4, [sp]\n"
    "\tmovs r0, #0\n"
    ".L080E57E2:\n"
    "\tstr r0, [sp, #4]\n"
    "\tadds r0, r7, #0\n"
    "\tadds r1, r6, #0\n"
    "\tadds r2, r5, #0\n"
    ".L080E57EA:\n"
    "\tadds r3, r5, #0\n"
    "\tbl InsertShopResourceSlotNode\n"
    "\tb .L080E580A\n"
    ".L080E57F2:\n"
    "\tcmp sb, r1\n"
    "\tbne .L080E57FC\n"
    "\tmov r1, r8\n"
    "\tldr r0, [r1]\n"
    "\tb .L080E5808\n"
    ".L080E57FC:\n"
    "\tadd r0, sp, #0x10\n"
    "\tadds r1, r6, #0\n"
    "\tadds r2, r4, #0\n"
    "\tbl InsertShopResourceSlot\n"
    "\tldr r0, [sp, #0x10]\n"
    ".L080E5808:\n"
    "\tstr r0, [r7]\n"
    ".L080E580A:\n"
    "\tadds r0, r7, #0\n"
    "\tadd sp, #0x18\n"
    "\tpop {r3, r4}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r1}\n"
    "\tbx r1\n"
    "\t.align 2, 0\n"
);
#endif
