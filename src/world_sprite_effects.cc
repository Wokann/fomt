#pragma implementation "world_sprite_effects.hh"
#include "world_sprite_effects.hh"
#include "gbaio.h"
#include "scene_sprite.hh"
#include "hardware_dma_queue.hh"

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "thumb_func_start __18WorldSpriteEffectsP10GameObjecti\n"
    "__18WorldSpriteEffectsP10GameObjecti:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0xa8\n"
    "str r0, [sp, #0x7c]\n"
    "str r1, [sp, #0x80]\n"
    "adds r4, r2, #0\n"
    "movs r0, #0xfa\n"
    "lsls r0, r0, #2\n"
    "bl __builtin_new\n"
    "mov sl, r0\n"
    "ldr r1, [sp, #0x80]\n"
    "str r1, [r0]\n"
    "cmp r4, #0xd\n"
    "beq .Lworld_sprite_effects_constructor_0036\n"
    "cmp r4, #0xd\n"
    "bgt .Lworld_sprite_effects_constructor_002e\n"
    "cmp r4, #1\n"
    "beq .Lworld_sprite_effects_constructor_0036\n"
    "b .Lworld_sprite_effects_constructor_0032\n"
    ".Lworld_sprite_effects_constructor_002e:\n"
    "cmp r4, #0xf\n"
    "beq .Lworld_sprite_effects_constructor_0036\n"
    ".Lworld_sprite_effects_constructor_0032:\n"
    "movs r1, #0\n"
    "b .Lworld_sprite_effects_constructor_0038\n"
    ".Lworld_sprite_effects_constructor_0036:\n"
    "movs r1, #1\n"
    ".Lworld_sprite_effects_constructor_0038:\n"
    "movs r0, #0\n"
    "mov r2, sl\n"
    "strb r1, [r2, #4]\n"
    "strb r0, [r2, #5]\n"
    "strb r0, [r2, #6]\n"
    "mov r0, sl\n"
    "adds r0, #8\n"
    "movs r1, #9\n"
    "movs r3, #0xd4\n"
    "lsls r3, r3, #2\n"
    "add r3, sl\n"
    "str r3, [sp, #0x9c]\n"
    "movs r4, #0xda\n"
    "lsls r4, r4, #2\n"
    "add r4, sl\n"
    "str r4, [sp, #0x88]\n"
    "mov r2, sp\n"
    "adds r2, #0x74\n"
    "str r2, [sp, #0x94]\n"
    "mov r3, sp\n"
    "adds r3, #0x54\n"
    "str r3, [sp, #0x90]\n"
    "mov r4, sp\n"
    "adds r4, #0x44\n"
    "str r4, [sp, #0x8c]\n"
    "movs r5, #0\n"
    "movs r3, #1\n"
    "rsbs r3, r3, #0\n"
    ".Lworld_sprite_effects_constructor_0070:\n"
    "strb r5, [r0]\n"
    "strb r5, [r0, #1]\n"
    "movs r2, #1\n"
    "movs r4, #0x54\n"
    "adds r4, r4, r0\n"
    "mov sb, r4\n"
    "subs r1, #1\n"
    "mov r8, r1\n"
    "adds r1, r0, #4\n"
    ".Lworld_sprite_effects_constructor_0082:\n"
    "str r5, [r1]\n"
    "strh r5, [r1, #4]\n"
    "str r5, [r1, #8]\n"
    "strh r5, [r1, #0xc]\n"
    "str r5, [r1, #0x10]\n"
    "strh r5, [r1, #0x14]\n"
    "str r5, [r1, #0x18]\n"
    "strh r5, [r1, #0x1c]\n"
    "adds r1, #0x20\n"
    "subs r2, #1\n"
    "cmp r2, r3\n"
    "bne .Lworld_sprite_effects_constructor_0082\n"
    "adds r4, r0, #0\n"
    "adds r4, #0x44\n"
    "movs r6, #1\n"
    "movs r1, #0\n"
    "movs r7, #1\n"
    "rsbs r7, r7, #0\n"
    ".Lworld_sprite_effects_constructor_00a6:\n"
    "adds r0, r4, #0\n"
    "str r1, [sp, #0xa0]\n"
    "str r3, [sp, #0xa4]\n"
    "bl InitializeObjTilePoolOwner\n"
    "ldr r1, [sp, #0xa0]\n"
    "str r1, [r4, #4]\n"
    "adds r4, #8\n"
    "subs r6, #1\n"
    "ldr r3, [sp, #0xa4]\n"
    "cmp r6, r7\n"
    "bne .Lworld_sprite_effects_constructor_00a6\n"
    "mov r0, sb\n"
    "mov r1, r8\n"
    "cmp r1, r3\n"
    "bne .Lworld_sprite_effects_constructor_0070\n"
    "movs r0, #0\n"
    "ldr r1, [sp, #0x9c]\n"
    "str r0, [r1]\n"
    "ldr r0, [sp, #0x88]\n"
    "movs r1, #0xf\n"
    "ldr r2, [sp, #0x80]\n"
    "ldr r3, [r2]\n"
    "movs r4, #0\n"
    "movs r2, #1\n"
    "rsbs r2, r2, #0\n"
    ".Lworld_sprite_effects_constructor_00da:\n"
    "strb r4, [r0, #4]\n"
    "adds r0, #8\n"
    "subs r1, #1\n"
    "cmp r1, r2\n"
    "bne .Lworld_sprite_effects_constructor_00da\n"
    "ldr r1, [r3, #0x64]\n"
    "ldr r0, [sp, #0x80]\n"
    "bl _call_via_r1\n"
    "mov r8, r0\n"
    "movs r3, #0\n"
    ".Lworld_sprite_effects_constructor_00f0:\n"
    "movs r0, #0x54\n"
    "muls r0, r3, r0\n"
    "adds r0, #8\n"
    "add r0, sl\n"
    "str r0, [sp, #0x84]\n"
    "mov r4, sp\n"
    "mov r1, sl\n"
    "ldrb r0, [r1, #4]\n"
    "cmp r0, #0\n"
    "beq .Lworld_sprite_effects_constructor_017c\n"
    "cmp r3, #9\n"
    "bls .Lworld_sprite_effects_constructor_010a\n"
    "b .Lworld_sprite_effects_constructor_01f4\n"
    ".Lworld_sprite_effects_constructor_010a:\n"
    "lsls r0, r3, #2\n"
    "ldr r1, .Lworld_sprite_effects_constructor_0114\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_0114: .word .Lworld_sprite_effects_constructor_0118\n"
    ".Lworld_sprite_effects_constructor_0118:\n"
    ".word .Lworld_sprite_effects_constructor_01b8\n"
    ".word .Lworld_sprite_effects_constructor_0148\n"
    ".word .Lworld_sprite_effects_constructor_0140\n"
    ".word .Lworld_sprite_effects_constructor_014e\n"
    ".word .Lworld_sprite_effects_constructor_0158\n"
    ".word .Lworld_sprite_effects_constructor_01d8\n"
    ".word .Lworld_sprite_effects_constructor_0160\n"
    ".word .Lworld_sprite_effects_constructor_0166\n"
    ".word .Lworld_sprite_effects_constructor_016c\n"
    ".word .Lworld_sprite_effects_constructor_0172\n"
    ".Lworld_sprite_effects_constructor_0140:\n"
    "ldr r2, .Lworld_sprite_effects_constructor_0144\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_0144: .word 0x000001A1\n"
    ".Lworld_sprite_effects_constructor_0148:\n"
    "movs r2, #0xd0\n"
    "lsls r2, r2, #1\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_014e:\n"
    "ldr r2, .Lworld_sprite_effects_constructor_0154\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_0154: .word 0x000001A3\n"
    ".Lworld_sprite_effects_constructor_0158:\n"
    "ldr r2, .Lworld_sprite_effects_constructor_015c\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_015c: .word 0x0000019F\n"
    ".Lworld_sprite_effects_constructor_0160:\n"
    "movs r2, #0xd1\n"
    "lsls r2, r2, #1\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_0166:\n"
    "movs r2, #0xd2\n"
    "lsls r2, r2, #1\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_016c:\n"
    "movs r2, #0xcf\n"
    "lsls r2, r2, #1\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_0172:\n"
    "ldr r2, .Lworld_sprite_effects_constructor_0178\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_0178: .word 0x0000019D\n"
    ".Lworld_sprite_effects_constructor_017c:\n"
    "cmp r3, #9\n"
    "bhi .Lworld_sprite_effects_constructor_01f4\n"
    "lsls r0, r3, #2\n"
    "ldr r1, .Lworld_sprite_effects_constructor_018c\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_018c: .word .Lworld_sprite_effects_constructor_0190\n"
    ".Lworld_sprite_effects_constructor_0190:\n"
    ".word .Lworld_sprite_effects_constructor_01b8\n"
    ".word .Lworld_sprite_effects_constructor_01c8\n"
    ".word .Lworld_sprite_effects_constructor_01be\n"
    ".word .Lworld_sprite_effects_constructor_01cc\n"
    ".word .Lworld_sprite_effects_constructor_01d4\n"
    ".word .Lworld_sprite_effects_constructor_01d8\n"
    ".word .Lworld_sprite_effects_constructor_01e0\n"
    ".word .Lworld_sprite_effects_constructor_01e6\n"
    ".word .Lworld_sprite_effects_constructor_01ec\n"
    ".word .Lworld_sprite_effects_constructor_01f0\n"
    ".Lworld_sprite_effects_constructor_01b8:\n"
    "movs r2, #0xeb\n"
    "lsls r2, r2, #1\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_01be:\n"
    "ldr r2, .Lworld_sprite_effects_constructor_01c4\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_01c4: .word 0x00000117\n"
    ".Lworld_sprite_effects_constructor_01c8:\n"
    "movs r2, #0xd3\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_01cc:\n"
    "ldr r2, .Lworld_sprite_effects_constructor_01d0\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_01d0: .word 0x000001AD\n"
    ".Lworld_sprite_effects_constructor_01d4:\n"
    "movs r2, #0x4d\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_01d8:\n"
    "ldr r2, .Lworld_sprite_effects_constructor_01dc\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".align 2, 0\n"
    ".Lworld_sprite_effects_constructor_01dc: .word 0x00000145\n"
    ".Lworld_sprite_effects_constructor_01e0:\n"
    "movs r2, #0xc4\n"
    "lsls r2, r2, #1\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_01e6:\n"
    "movs r2, #0xd9\n"
    "lsls r2, r2, #1\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_01ec:\n"
    "movs r2, #0x3e\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_01f0:\n"
    "movs r2, #0x3c\n"
    "b .Lworld_sprite_effects_constructor_01f6\n"
    ".Lworld_sprite_effects_constructor_01f4:\n"
    "movs r2, #0\n"
    ".Lworld_sprite_effects_constructor_01f6:\n"
    "adds r6, r4, #0\n"
    "mov sb, r2\n"
    "movs r0, #0\n"
    "strb r0, [r6]\n"
    "strb r0, [r6, #1]\n"
    "movs r2, #1\n"
    "adds r3, #1\n"
    "str r3, [sp, #0x98]\n"
    "movs r1, #0\n"
    "movs r3, #1\n"
    "rsbs r3, r3, #0\n"
    "adds r0, r6, #4\n"
    ".Lworld_sprite_effects_constructor_020e:\n"
    "str r1, [r0]\n"
    "strh r1, [r0, #4]\n"
    "str r1, [r0, #8]\n"
    "strh r1, [r0, #0xc]\n"
    "str r1, [r0, #0x10]\n"
    "strh r1, [r0, #0x14]\n"
    "str r1, [r0, #0x18]\n"
    "strh r1, [r0, #0x1c]\n"
    "adds r0, #0x20\n"
    "subs r2, #1\n"
    "cmp r2, r3\n"
    "bne .Lworld_sprite_effects_constructor_020e\n"
    "adds r4, r6, #0\n"
    "adds r4, #0x44\n"
    "movs r5, #1\n"
    "movs r1, #0\n"
    "movs r7, #1\n"
    "rsbs r7, r7, #0\n"
    ".Lworld_sprite_effects_constructor_0232:\n"
    "adds r0, r4, #0\n"
    "str r1, [sp, #0xa0]\n"
    "bl InitializeObjTilePoolOwner\n"
    "ldr r1, [sp, #0xa0]\n"
    "str r1, [r4, #4]\n"
    "adds r4, #8\n"
    "subs r5, #1\n"
    "cmp r5, r7\n"
    "bne .Lworld_sprite_effects_constructor_0232\n"
    "movs r7, #0\n"
    "adds r5, r6, #4\n"
    ".Lworld_sprite_effects_constructor_024a:\n"
    "mov r2, r8\n"
    "ldr r4, [r2]\n"
    "ldr r0, [sp, #0x94]\n"
    "ldr r3, [r4, #0xc]\n"
    "mov r1, r8\n"
    "mov r2, sb\n"
    "bl _call_via_r3\n"
    "lsls r1, r7, #2\n"
    "ldr r0, [sp, #0x74]\n"
    "adds r0, r0, r1\n"
    "ldrh r2, [r0]\n"
    "add r0, sp, #0x54\n"
    "ldr r3, [r4, #0x10]\n"
    "mov r1, r8\n"
    "bl _call_via_r3\n"
    "add r0, sp, #0x54\n"
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "adds r1, r5, #0\n"
    "ldr r0, [sp, #0x90]\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldm r0!, {r3, r4}\n"
    "stm r1!, {r3, r4}\n"
    "ldr r0, [r5, #8]\n"
    "movs r1, #0\n"
    "cmp r0, #0\n"
    "beq .Lworld_sprite_effects_constructor_0290\n"
    "ldrh r1, [r5, #0xc]\n"
    ".Lworld_sprite_effects_constructor_0290:\n"
    "cmp r1, #0\n"
    "beq .Lworld_sprite_effects_constructor_02aa\n"
    "ldr r0, [r5, #0x10]\n"
    "movs r1, #0\n"
    "cmp r0, #0\n"
    "beq .Lworld_sprite_effects_constructor_029e\n"
    "ldrh r1, [r5, #0x14]\n"
    ".Lworld_sprite_effects_constructor_029e:\n"
    "cmp r1, #0\n"
    "beq .Lworld_sprite_effects_constructor_02aa\n"
    "adds r5, #0x20\n"
    "adds r7, #1\n"
    "cmp r7, #1\n"
    "bls .Lworld_sprite_effects_constructor_024a\n"
    ".Lworld_sprite_effects_constructor_02aa:\n"
    "ldr r0, [sp, #0x84]\n"
    "mov r1, sp\n"
    "bl __as__23WorldSpriteEffectFramesRC23WorldSpriteEffectFrames\n"
    "ldr r4, [sp, #0x90]\n"
    "ldr r0, [sp, #0x8c]\n"
    "cmp r0, r4\n"
    "beq .Lworld_sprite_effects_constructor_02d2\n"
    "add r5, sp, #0x44\n"
    ".Lworld_sprite_effects_constructor_02bc:\n"
    "subs r4, #8\n"
    "ldr r1, [r4, #4]\n"
    "adds r0, r4, #0\n"
    "bl ReleaseObjTileHandle\n"
    "adds r0, r4, #0\n"
    "movs r1, #2\n"
    "bl _._16ObjTilePoolOwner\n"
    "cmp r5, r4\n"
    "bne .Lworld_sprite_effects_constructor_02bc\n"
    ".Lworld_sprite_effects_constructor_02d2:\n"
    "ldr r3, [sp, #0x98]\n"
    "cmp r3, #9\n"
    "bhi .Lworld_sprite_effects_constructor_02da\n"
    "b .Lworld_sprite_effects_constructor_00f0\n"
    ".Lworld_sprite_effects_constructor_02da:\n"
    "ldr r1, [sp, #0x80]\n"
    "ldr r0, [r1]\n"
    "ldr r2, [r0, #0x48]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    "adds r2, r0, #0\n"
    "ldr r1, [sp, #0x9c]\n"
    "ldr r0, [r1]\n"
    "cmp r0, #0xf\n"
    "bhi .Lworld_sprite_effects_constructor_0304\n"
    "adds r0, #4\n"
    "adds r0, r1, r0\n"
    "cmp r0, #0\n"
    "beq .Lworld_sprite_effects_constructor_02fc\n"
    "strb r2, [r0]\n"
    ".Lworld_sprite_effects_constructor_02fc:\n"
    "ldr r2, [sp, #0x9c]\n"
    "ldr r0, [r2]\n"
    "adds r0, #1\n"
    "str r0, [r2]\n"
    ".Lworld_sprite_effects_constructor_0304:\n"
    "mov r3, sl\n"
    "ldr r4, [sp, #0x7c]\n"
    "str r3, [r4]\n"
    "adds r0, r4, #0\n"
    "add sp, #0xa8\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
);

WorldSpriteEffects::~WorldSpriteEffects()
{
    delete state;
}


void WorldSpriteEffects::Update()
{
    state->Update();
}

inline void WorldSpriteEffectFrames::PrepareResources(HardwareDmaQueue & queue)
{
    for (u32 index = 0; index < ARRAY_COUNT(groups); ++index) {
        IndexedResourceTileUnit const * source = groups[index].tiles.GetData();
        u32 tile_index = tiles[index].GetTileIndex();
        u32 byte_count = groups[index].tiles.GetByteCount();
        DmaTransferDescriptor transfer(source,
            reinterpret_cast<void *>(OBJ_VRAM0 + tile_index * TILE_SIZE_4BPP), byte_count);
        queue.PushBack(transfer);
    }
    tiles_upload_pending = false;
}

inline void WorldSpriteEffectsState::Draw(WorldSpriteDrawBuffer * buffer, HardwareDmaQueue & queue)
{
    WorldSpriteEffectsState * data = this;
    GameObjectBase * world = data->world;
    if (data->tiles_upload_pending) {
        for (u32 kind = 0; kind < ARRAY_COUNT(data->frames); ++kind) {
            WorldSpriteEffectFrames & frame = data->frames[kind];
            if (frame.tiles_allocated && frame.tiles_upload_pending) {
                frame.PrepareResources(queue);
            }
        }
        data->tiles_upload_pending = false;
    }
    if (data->palette_upload_pending) {
        world->SetSpritePaletteColors(
            reinterpret_cast<u8 const *>(data->frames[data->palette_source_kind].groups[0].palettes.GetData()),
            data->palettes[0], 1);
        data->palette_upload_pending = false;
    }
    i32 camera_x = world->GetCameraX();
    i32 camera_y = world->GetCameraY();
    u32 index = 0;
    GameScenePaletteIndices const & palette_indices = data->palettes;
    for (; index < ARRAY_COUNT(data->instances); ++index) {
        WorldSpriteEffectInstance & instance = data->instances[index];
        if (instance.active) {
            WorldSpriteEffectFrames & frame = data->frames[instance.kind];
            u32 frame_index = 0;
            if (instance.lifetime <= 6)
                frame_index = 1;
            i32 world_y = instance.y;
            u32 sort_key = 0x8000 - world_y;
            i32 x = instance.x - camera_x;
            i32 y = world_y - camera_y;
            IndexedResourceGroupResult & group = frame.groups[frame_index];
            // Preserve agbcp's add order using the array's real byte extent.
            ObjTileCollectionEntry const * tile = reinterpret_cast<ObjTileCollectionEntry const *>(
                reinterpret_cast<uptr>(frame.tiles) + frame_index * sizeof(ObjTileCollectionEntry));
            u32 tile_index = tile->GetTileIndex();
            SubmitWorldSpriteRecords(buffer, x, y, 0xAA, sort_key,
                group.sprites, world, tile_index, palette_indices);
        }
    }
}

void WorldSpriteEffects::Draw(WorldSpriteDrawBuffer * buffer, HardwareDmaQueue & queue)
{
    state->Draw(buffer, queue);
}

static inline u32 GetWorldEffectTileSizeShift(u32 kind)
{
    u32 size_shift;
    switch (kind) {
    case WORLD_SPRITE_EFFECT_BREAK_GOLDEN_LUMBER:
    case WORLD_SPRITE_EFFECT_BREAK_LUMBER:
        size_shift = 2;
        break;
    case WORLD_SPRITE_EFFECT_CUT_VEGETATION:
    case WORLD_SPRITE_EFFECT_BREAK_SMALL_STONE:
    case WORLD_SPRITE_EFFECT_BREAK_BRANCH:
    case WORLD_SPRITE_EFFECT_BREAK_MINE_ROCK:
    default:
        size_shift = 3;
        break;
    case WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE:
    case WORLD_SPRITE_EFFECT_BREAK_STUMP:
        size_shift = 5;
        break;
    case WORLD_SPRITE_EFFECT_BREAK_LARGE_PLOT_STONE:
        size_shift = 4;
        break;
    case WORLD_SPRITE_EFFECT_BREAK_HUGE_STONE:
        size_shift = 6;
        break;
    }
    return size_shift;
}

static inline bool ResetWorldEffectTile(ObjTileCollectionEntry * const & tile, u32 size_shift)
{
    tile->Reset(size_shift);
    return tile->HasHandle();
}

static inline void AllocateWorldEffectTiles(WorldSpriteEffectFrames & frame, u32 size_shift)
{
    u32 completed = 0;
    ObjTileCollectionEntry * tile = frame.tiles;
    do {
        if (!ResetWorldEffectTile(tile, size_shift))
            return;
        ++tile;
    } while (++completed < ARRAY_COUNT(frame.tiles));
    frame.tiles_allocated = true;
    frame.tiles_upload_pending = true;
}

static inline bool AreWorldEffectTilesAllocated(WorldSpriteEffectsState const & state, u32 kind)
{
    return (state.frames + kind)->tiles_allocated;
}

static inline u8 & PrepareWorldEffectPalette(WorldSpriteEffectsState & state, u32 kind)
{
    if (!AreWorldEffectTilesAllocated(state, kind)) {
        AllocateWorldEffectTiles(state.frames[kind], GetWorldEffectTileSizeShift(kind));
        state.tiles_upload_pending = true;
    }
    return state.palette_source_kind;
}

extern "C" void SpawnWorldSpriteEffect(WorldSpriteEffects * effects, i32 x, i32 y, u32 kind)
{
    WorldSpriteEffectsState & state = *effects->state;
    for (u32 index = 0; index < ARRAY_COUNT(state.instances); ++index) {
        WorldSpriteEffectInstance & instance = state.instances[index];
        if (instance.active)
            continue;

        instance.x = x;
        instance.y = y;
        instance.active = true;
        instance.lifetime = 12;
        instance.kind = kind;

        u8 & palette_source_kind = PrepareWorldEffectPalette(state, kind);
        state.palette_upload_pending = true;
        palette_source_kind = kind;
        break;
    }
}
