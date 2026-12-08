#include "resource_sprite_renderer.hh"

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

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    "    thumb_func_start LoadResourceSprite\n"
    "LoadResourceSprite:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x38\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    ldr r0, [r1, #8]\n"
    "    str r0, [sp, #0x24]\n"
    "    ldr r2, [r1, #0x10]\n"
    "    str r2, [sp, #0x28]\n"
    "    ldr r7, [r1]\n"
    "    movs r0, #0\n"
    "    cmp r7, #0\n"
    "    beq .Lauto_08075466\n"
    "    ldrh r0, [r1, #4]\n"
    "    .Lauto_08075466:\n"
    "    lsls r0, r0, #3\n"
    "    adds r0, r7, r0\n"
    "    str r0, [sp, #0x2c]\n"
    "    cmp r7, r0\n"
    "    bne .Lauto_08075472\n"
    "    b .Lauto_0807565A\n"
    "    .Lauto_08075472:\n"
    "    ldr r1, .Lraw_code_0803EE94_61542_12\n"
    "    ldrb r0, [r7, #1]\n"
    "    lsrs r0, r0, #6\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_61537_10\n"
    "    ldr r1, .Lraw_code_0803EE94_61543_0\n"
    ".Lraw_code_0803EE94_61537_10:\n"
    "    ldrb r0, [r7, #3]\n"
    "    lsrs r0, r0, #6\n"
    "    lsls r0, r0, #2\n"
    "    adds r6, r1, #0\n"
    "    lsrs r6, r0\n"
    "    movs r0, #0xf\n"
    "    ands r6, r0\n"
    "    ldrh r0, [r7, #4]\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x11\n"
    "    ldr r2, [sp, #0x24]\n"
    "    adds r1, r2, r0\n"
    "    str r1, [sp, #0x1c]\n"
    "    mov r5, sp\n"
    "    mov r0, sb\n"
    "    adds r0, #4\n"
    "    ldr r3, [r0, #4]\n"
    "    ldr r2, [r3, #4]\n"
    "    mov r8, r0\n"
    "    movs r0, #0x18\n"
    "    add r0, sb\n"
    "    mov sl, r0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x20\n"
    "    str r0, [sp, #0x30]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #8\n"
    "    str r0, [sp, #0x34]\n"
    "    cmp r2, #0\n"
    "    beq .Lraw_code_0803EE94_61543_10\n"
    "    adds r4, r1, #0\n"
    ".Lraw_code_0803EE94_61541_8:\n"
    "    movs r1, #0\n"
    "    ldr r0, [r2, #0x10]\n"
    "    cmp r0, r4\n"
    "    bhs .Lraw_code_0803EE94_61542_2\n"
    "    movs r1, #1\n"
    ".Lraw_code_0803EE94_61542_2:\n"
    "    cmp r1, #0\n"
    "    bne .Lraw_code_0803EE94_61543_4\n"
    "    adds r3, r2, #0\n"
    "    ldr r2, [r3, #8]\n"
    "    b .Lraw_code_0803EE94_61543_6\n"
    ".Lraw_code_0803EE94_61542_12: .word 0x53216420\n"
    ".Lraw_code_0803EE94_61543_0: .word 0x00005321\n"
    ".Lraw_code_0803EE94_61543_4:\n"
    "    ldr r2, [r2, #0xc]\n"
    ".Lraw_code_0803EE94_61543_6:\n"
    "    cmp r2, #0\n"
    "    bne .Lraw_code_0803EE94_61541_8\n"
    ".Lraw_code_0803EE94_61543_10:\n"
    "    str r3, [r5]\n"
    "    movs r3, #0\n"
    "    mov r1, r8\n"
    "    ldr r0, [r1, #4]\n"
    "    str r0, [sp, #4]\n"
    "    movs r2, #0\n"
    "    ldr r1, [sp]\n"
    "    cmp r1, r0\n"
    "    bne .Lraw_code_0803EE94_61544_14\n"
    "    movs r2, #1\n"
    ".Lraw_code_0803EE94_61544_14:\n"
    "    cmp r2, #0\n"
    "    bne .Lraw_code_0803EE94_61545_10\n"
    "    ldr r1, [r1, #0x10]\n"
    "    ldr r0, [sp, #0x1c]\n"
    "    cmp r1, r0\n"
    "    beq .Lraw_code_0803EE94_61545_12\n"
    ".Lraw_code_0803EE94_61545_10:\n"
    "    movs r3, #1\n"
    ".Lraw_code_0803EE94_61545_12:\n"
    "    cmp r3, #0\n"
    "    beq .Lraw_code_0803EE94_61553_0\n"
    "    mov r0, sb\n"
    "    adds r1, r6, #0\n"
    "    bl AllocateObjTileHandle\n"
    "    adds r5, r0, #0\n"
    "    cmp r5, #0\n"
    "    beq .Lraw_code_0803EE94_61567_14\n"
    "    ldr r1, [sp]\n"
    "    str r1, [sp, #0xc]\n"
    "    ldr r0, [sp, #0x1c]\n"
    "    str r0, [sp, #0x10]\n"
    "    str r5, [sp, #0x14]\n"
    "    str r1, [sp, #0x18]\n"
    "    add r0, sp, #8\n"
    "    mov r1, r8\n"
    "    add r2, sp, #0x18\n"
    "    add r3, sp, #0x10\n"
    "    bl InsertResourceSpriteTileWithHint\n"
    "    ldr r4, [sp, #0x1c]\n"
    "    mov r0, sb\n"
    "    adds r1, r5, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_61552_12\n"
    "    adds r1, r1, r2\n"
    "    b .Lraw_code_0803EE94_61563_6\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_61552_12: .word OBJ_VRAM0\n"
    ".Lraw_code_0803EE94_61553_0:\n"
    "    ldr r0, [sp]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sb\n"
    "    bl GetObjTileSizeShift\n"
    "    cmp r0, r6\n"
    "    bhs .Lraw_code_0803EE94_61567_14\n"
    "    ldr r0, [sp]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sb\n"
    "    bl ReleaseObjTileHandle\n"
    "    mov r0, sb\n"
    "    adds r1, r6, #0\n"
    "    bl AllocateObjTileHandle\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_61565_8\n"
    "    ldr r4, [sp, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl GetObjTileIndex\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #5\n"
    "    ldr r0, .Lraw_code_0803EE94_61565_4\n"
    "    adds r1, r1, r0\n"
    ".Lraw_code_0803EE94_61563_6:\n"
    "    movs r2, #0x20\n"
    "    lsls r2, r6\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    b .Lraw_code_0803EE94_61567_14\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_61565_4: .word OBJ_VRAM0\n"
    ".Lraw_code_0803EE94_61565_8:\n"
    "    ldr r0, [sp]\n"
    "    str r0, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    mov r1, r8\n"
    "    ldr r3, [r1, #4]\n"
    "    adds r1, r3, #4\n"
    "    adds r2, r3, #0\n"
    "    adds r2, #8\n"
    "    adds r3, #0xc\n"
    "    bl EraseRedBlackTreeNode\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_61567_6\n"
    "    bl free\n"
    ".Lraw_code_0803EE94_61567_6:\n"
    "    mov r2, r8\n"
    "    ldr r0, [r2, #8]\n"
    "    subs r0, #1\n"
    "    str r0, [r2, #8]\n"
    ".Lraw_code_0803EE94_61567_14:\n"
    "    ldrb r0, [r7, #5]\n"
    "    lsrs r0, r0, #4\n"
    "    lsls r0, r0, #5\n"
    "    ldr r1, [sp, #0x28]\n"
    "    adds r0, r1, r0\n"
    "    str r0, [sp, #0x20]\n"
    "    mov r5, sp\n"
    "    mov r2, sl\n"
    "    ldr r3, [r2, #4]\n"
    "    ldr r1, [r3, #4]\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_61571_4\n"
    "    ldr r0, [sp, #0x30]\n"
    "    ldr r4, [r0]\n"
    ".Lraw_code_0803EE94_61569_10:\n"
    "    movs r2, #0\n"
    "    ldr r0, [r1, #0x10]\n"
    "    cmp r0, r4\n"
    "    bhs .Lraw_code_0803EE94_61570_4\n"
    "    movs r2, #1\n"
    ".Lraw_code_0803EE94_61570_4:\n"
    "    cmp r2, #0\n"
    "    bne .Lraw_code_0803EE94_61570_14\n"
    "    adds r3, r1, #0\n"
    "    ldr r1, [r3, #8]\n"
    "    b .Lraw_code_0803EE94_61571_0\n"
    ".Lraw_code_0803EE94_61570_14:\n"
    "    ldr r1, [r1, #0xc]\n"
    ".Lraw_code_0803EE94_61571_0:\n"
    "    cmp r1, #0\n"
    "    bne .Lraw_code_0803EE94_61569_10\n"
    ".Lraw_code_0803EE94_61571_4:\n"
    "    str r3, [r5]\n"
    "    movs r3, #0\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #4]\n"
    "    str r0, [sp, #4]\n"
    "    movs r2, #0\n"
    "    ldr r1, [sp]\n"
    "    cmp r1, r0\n"
    "    bne .Lraw_code_0803EE94_61572_8\n"
    "    movs r2, #1\n"
    ".Lraw_code_0803EE94_61572_8:\n"
    "    cmp r2, #0\n"
    "    bne .Lraw_code_0803EE94_61573_4\n"
    "    ldr r1, [r1, #0x10]\n"
    "    ldr r0, [sp, #0x20]\n"
    "    cmp r1, r0\n"
    "    beq .Lraw_code_0803EE94_61573_6\n"
    ".Lraw_code_0803EE94_61573_4:\n"
    "    movs r3, #1\n"
    ".Lraw_code_0803EE94_61573_6:\n"
    "    cmp r3, #0\n"
    "    beq .Lraw_code_0803EE94_61582_0\n"
    "    mov r6, sb\n"
    "    adds r6, #0x14\n"
    "    adds r0, r6, #0\n"
    "    bl AllocateObjPaletteHandle\n"
    "    adds r5, r0, #0\n"
    "    cmp r5, #0\n"
    "    beq .Lraw_code_0803EE94_61582_0\n"
    "    ldr r1, [sp]\n"
    "    str r1, [sp, #0xc]\n"
    "    ldr r0, [sp, #0x20]\n"
    "    str r0, [sp, #0x10]\n"
    "    str r5, [sp, #0x14]\n"
    "    str r1, [sp, #0x18]\n"
    "    add r0, sp, #8\n"
    "    mov r1, sl\n"
    "    add r2, sp, #0x18\n"
    "    add r3, sp, #0x10\n"
    "    bl InsertResourceSpritePaletteWithHint\n"
    "    ldr r4, [sp, #0x20]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r5, #0\n"
    "    bl GetObjPaletteBank\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_61593_2\n"
    "    adds r1, r1, r2\n"
    "    adds r0, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl CopyHardwareDma3\n"
    ".Lraw_code_0803EE94_61582_0:\n"
    "    ldr r7, [sp, #0x34]\n"
    "    ldr r0, [sp, #0x2c]\n"
    "    cmp r7, r0\n"
    "    beq .Lauto_0807565A\n"
    "    b .Lauto_08075472\n"
    "    .Lauto_0807565A:\n"
    "    add sp, #0x38\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_61593_2: .word OBJ_PLTT\n"

);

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

// Original runtime emission remains to be recovered.
