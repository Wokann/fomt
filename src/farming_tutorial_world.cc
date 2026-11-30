#include <new>
#include <iterator>
#include "hardware_dma_queue.hh"
#include "farming_tutorial_world.hh"
#include "scene_sprite_indexed.hh"
#include "world_sprite_effects.hh"
#include "entity_auxiliary_sprites.hh"
#include "map_data.hh"
#include "map_selection.h"

asm_unified(
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

FarmingTutorialWorld::FarmingTutorialWorld(GameSceneWorldMapOwner map)
    : data(map)
{
    data.map->SetLocation(Location(MAP_TUTORIAL_ANIMAL_FIELD, 0, 0), 0, 0, 30);
    data.entity_auxiliary_sprites = new EntityAuxiliarySprites(this);
    data.sprite_effects = nullptr;
    data.sprite_effects = new WorldSpriteEffects(this, data.map->map_data_id);
    for (u32 index = 0; index < ARRAY_COUNT(data.entities); ++index)
        vfunc_38(index);
}

void FarmingTutorialWorld::Update(GameObjectUpdateContext const & input)
{
    data.map->Update();
    if (data.sprite_effects.Get() != nullptr)
        data.sprite_effects->Update();
    bool has_sprite = data.item_landing_graphic.HasSprite();
    if (has_sprite) {
        WorldItemLandingGraphic & landing = data.item_landing_graphic;
        if (landing.timed) {
            if (--landing.remaining_frames == 0)
                landing.sprite = nullptr;
            else {
                GameSceneIndexedSprite * sprite = landing.sprite.Get();
                if (sprite->unk_3F == 0) {
                    if (UpdateIndexedResourceHandle(&sprite->handle).flags.group_changed)
                        sprite->unk_3C = 1;
                } else
                    sprite->unk_3F = 0;
            }
            landing.flicker_phase = (landing.flicker_phase + 1) & 7;
        } else if (landing.sprite->UpdateAnimation().flags.wrapped)
            landing.sprite = nullptr;
    }
    AEntity ** current = data.entities;
    AEntity ** end = data.EntitiesEnd();
    EntityUpdateContext context(input.input, false);
    for (; current != end; ++current) {
        AEntity * entity = *current;
        if (entity != nullptr)
            entity->UpdateWhileSuspended(context);
    }
}

asm_unified(
    "thumb_func_start Draw__20FarmingTutorialWorldRC21GameObjectDrawContext\n"
    "Draw__20FarmingTutorialWorldRC21GameObjectDrawContext:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "ldr r4, .Lfarming_tutorial_world_04b8\n"
    "add sp, r4\n"
    "ldr r2, .Lfarming_tutorial_world_04bc\n"
    "add r2, sp\n"
    "str r0, [r2]\n"
    "mov sb, r1\n"
    "movs r0, #0\n"
    "ldr r1, .Lfarming_tutorial_world_04c0\n"
    "add r1, sp\n"
    "str r0, [r1]\n"
    "ldr r3, [r2]\n"
    "movs r4, #0xce\n"
    "lsls r4, r4, #1\n"
    "adds r1, r3, r4\n"
    "movs r2, #0x20\n"
    "ldr r0, .Lfarming_tutorial_world_04c0\n"
    "add r0, sp\n"
    "ldr r0, [r0]\n"
    ".Lfarming_tutorial_world_0252:\n"
    "strb r0, [r1]\n"
    "subs r2, #1\n"
    "adds r1, #1\n"
    "cmp r2, #0\n"
    "bgt .Lfarming_tutorial_world_0252\n"
    "ldr r5, .Lfarming_tutorial_world_04bc\n"
    "add r5, sp\n"
    "ldr r5, [r5]\n"
    "ldr r0, [r5, #4]\n"
    "adds r1, r0, #0\n"
    "adds r1, #0x90\n"
    "ldr r4, [r1]\n"
    "mov r6, sb\n"
    "ldr r1, [r6]\n"
    "ldr r2, [r6, #4]\n"
    "ldr r3, [r6, #0xc]\n"
    "ldr r4, [r4, #0x10]\n"
    "bl _call_via_r4\n"
    "ldr r7, .Lfarming_tutorial_world_04c4\n"
    "adds r0, r5, r7\n"
    "ldr r2, [r0]\n"
    "ldr r1, [r6]\n"
    "adds r4, r2, #0\n"
    "adds r4, #0x9c\n"
    "ldrb r0, [r4]\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_0294\n"
    "adds r0, r2, #0\n"
    "bl PrepareResources__22EntityAuxiliarySpritesR16HardwareDmaQueue\n"
    "movs r0, #0\n"
    "strb r0, [r4]\n"
    ".Lfarming_tutorial_world_0294:\n"
    "ldr r0, .Lfarming_tutorial_world_04bc\n"
    "add r0, sp\n"
    "ldr r0, [r0]\n"
    "movs r1, #0xce\n"
    "lsls r1, r1, #1\n"
    "adds r4, r0, r1\n"
    "movs r1, #0xdb\n"
    "lsls r1, r1, #4\n"
    "adds r0, r0, r1\n"
    "ldrb r1, [r0]\n"
    "ldr r3, .Lfarming_tutorial_world_04bc\n"
    "add r3, sp\n"
    "ldr r3, [r3]\n"
    "ldr r5, .Lfarming_tutorial_world_04c8\n"
    "adds r2, r3, r5\n"
    "strb r1, [r2]\n"
    "movs r3, #0\n"
    "ldr r5, .Lfarming_tutorial_world_04cc\n"
    "add r5, sp\n"
    "str r0, [r5]\n"
    "movs r6, #0xca\n"
    "lsls r6, r6, #4\n"
    "add r6, sp\n"
    "str r2, [r6]\n"
    "ldrb r7, [r2]\n"
    "cmp r3, r7\n"
    "bhs .Lfarming_tutorial_world_0302\n"
    "ldr r0, .Lfarming_tutorial_world_04bc\n"
    "add r0, sp\n"
    "ldr r0, [r0]\n"
    "movs r1, #0xde\n"
    "lsls r1, r1, #1\n"
    "adds r5, r0, r1\n"
    "ldr r1, .Lfarming_tutorial_world_04d0\n"
    "adds r2, r0, r1\n"
    ".Lfarming_tutorial_world_02da:\n"
    "ldrb r0, [r2]\n"
    "lsrs r0, r0, #7\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_02f4\n"
    "movs r0, #0\n"
    "ldrsb r0, [r2, r0]\n"
    "lsls r1, r0, #5\n"
    "adds r1, r1, r0\n"
    "lsls r1, r1, #2\n"
    "adds r1, r5, r1\n"
    "adds r1, #0x80\n"
    "movs r0, #0xff\n"
    "strb r0, [r1]\n"
    ".Lfarming_tutorial_world_02f4:\n"
    "adds r2, #0xc\n"
    "adds r3, #1\n"
    "ldr r6, .Lfarming_tutorial_world_04d4\n"
    "adds r0, r4, r6\n"
    "ldrb r0, [r0]\n"
    "cmp r3, r0\n"
    "blo .Lfarming_tutorial_world_02da\n"
    ".Lfarming_tutorial_world_0302:\n"
    "ldr r7, .Lfarming_tutorial_world_04d8\n"
    "adds r0, r4, r7\n"
    "movs r2, #0\n"
    "strb r2, [r0]\n"
    "mov r1, sb\n"
    "ldr r0, [r1, #8]\n"
    "ldrb r1, [r0]\n"
    "movs r0, #0x7c\n"
    "subs r0, r0, r1\n"
    "movs r3, #0xc7\n"
    "lsls r3, r3, #4\n"
    "add r3, sp\n"
    "str r0, [r3]\n"
    "cmp r0, #0x80\n"
    "bls .Lfarming_tutorial_world_0322\n"
    "b .Lfarming_tutorial_world_06e2\n"
    ".Lfarming_tutorial_world_0322:\n"
    "add r0, sp, #0x14\n"
    "strb r2, [r0]\n"
    "add r0, sp, #0x18\n"
    "movs r1, #3\n"
    "ldr r5, .Lfarming_tutorial_world_04bc\n"
    "add r5, sp\n"
    "ldr r5, [r5]\n"
    "ldr r4, [r5]\n"
    "adds r6, r5, #0\n"
    "adds r6, #8\n"
    "movs r2, #0xcc\n"
    "lsls r2, r2, #1\n"
    "adds r2, r5, r2\n"
    "ldr r3, .Lfarming_tutorial_world_04dc\n"
    "add r3, sp\n"
    "str r2, [r3]\n"
    "ldr r5, .Lfarming_tutorial_world_04e0\n"
    "add r5, sp\n"
    "adds r7, #0x84\n"
    "add r7, sp\n"
    "str r5, [r7]\n"
    "movs r3, #0\n"
    "movs r2, #1\n"
    "rsbs r2, r2, #0\n"
    ".Lfarming_tutorial_world_0352:\n"
    "str r3, [r0]\n"
    "movs r5, #0x81\n"
    "lsls r5, r5, #2\n"
    "adds r0, r0, r5\n"
    "subs r1, #1\n"
    "cmp r1, r2\n"
    "bne .Lfarming_tutorial_world_0352\n"
    "ldr r1, [r4, #0x18]\n"
    "ldr r7, .Lfarming_tutorial_world_04bc\n"
    "add r7, sp\n"
    "ldr r0, [r7]\n"
    "bl _call_via_r1\n"
    "adds r4, r0, #0\n"
    "ldr r1, .Lfarming_tutorial_world_04bc\n"
    "add r1, sp\n"
    "ldr r1, [r1]\n"
    "ldr r0, [r1]\n"
    "ldr r1, [r0, #0x1c]\n"
    "ldr r2, .Lfarming_tutorial_world_04bc\n"
    "add r2, sp\n"
    "ldr r0, [r2]\n"
    "bl _call_via_r1\n"
    "ldr r5, .Lfarming_tutorial_world_04e4\n"
    "add r5, sp\n"
    "mov r3, sb\n"
    "ldr r1, [r3]\n"
    "ldr r2, [r3, #4]\n"
    "str r1, [r5]\n"
    "str r2, [r5, #4]\n"
    "add r7, sp, #0x14\n"
    "str r7, [r5, #8]\n"
    "strh r4, [r5, #0xc]\n"
    "strh r0, [r5, #0xe]\n"
    "mov r8, r6\n"
    "movs r0, #0xbc\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "ldr r1, .Lfarming_tutorial_world_04e8\n"
    "add r1, sp\n"
    "str r0, [r1]\n"
    "ldr r1, [r0]\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_03b8\n"
    "ldr r0, [r1, #0x14]\n"
    "ldr r2, [r0, #0x1c]\n"
    "adds r0, r1, #0\n"
    "adds r1, r5, #0\n"
    "bl _call_via_r2\n"
    ".Lfarming_tutorial_world_03b8:\n"
    "ldr r2, .Lfarming_tutorial_world_04bc\n"
    "add r2, sp\n"
    "ldr r2, [r2]\n"
    "ldr r3, .Lfarming_tutorial_world_04ec\n"
    "adds r0, r2, r3\n"
    "ldr r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_03d0\n"
    "ldr r2, [r5]\n"
    "add r1, sp, #0x14\n"
    "bl Draw__18WorldSpriteEffectsP21WorldSpriteDrawBufferR16HardwareDmaQueue\n"
    ".Lfarming_tutorial_world_03d0:\n"
    "ldr r3, .Lfarming_tutorial_world_04bc\n"
    "add r3, sp\n"
    "ldr r3, [r3]\n"
    "ldr r4, .Lfarming_tutorial_world_04f0\n"
    "adds r6, r3, r4\n"
    "ldr r1, [r6]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "blt .Lfarming_tutorial_world_03e6\n"
    "b .Lfarming_tutorial_world_0646\n"
    ".Lfarming_tutorial_world_03e6:\n"
    "ldr r4, .Lfarming_tutorial_world_04f4\n"
    "add r4, sp\n"
    "ldr r1, [r5]\n"
    "ldr r2, [r5, #8]\n"
    "ldr r0, .Lfarming_tutorial_world_04f4\n"
    "add r0, sp\n"
    "str r1, [r0]\n"
    "str r2, [r4, #4]\n"
    "ldr r0, [r3]\n"
    "ldr r1, [r0, #0x18]\n"
    "ldr r7, .Lfarming_tutorial_world_04bc\n"
    "add r7, sp\n"
    "ldr r0, [r7]\n"
    "bl _call_via_r1\n"
    "adds r7, r0, #0\n"
    "ldr r1, .Lfarming_tutorial_world_04bc\n"
    "add r1, sp\n"
    "ldr r1, [r1]\n"
    "ldr r0, [r1]\n"
    "ldr r1, [r0, #0x1c]\n"
    "ldr r2, .Lfarming_tutorial_world_04bc\n"
    "add r2, sp\n"
    "ldr r0, [r2]\n"
    "bl _call_via_r1\n"
    "adds r2, r0, #0\n"
    "ldr r5, [r6]\n"
    "rsbs r0, r5, #0\n"
    "orrs r0, r5\n"
    "cmp r0, #0\n"
    "blt .Lfarming_tutorial_world_0428\n"
    "b .Lfarming_tutorial_world_0646\n"
    ".Lfarming_tutorial_world_0428:\n"
    "ldrb r0, [r6, #8]\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0430\n"
    "b .Lfarming_tutorial_world_056c\n"
    ".Lfarming_tutorial_world_0430:\n"
    "ldrb r0, [r6, #0xa]\n"
    "cmp r0, #2\n"
    "bhi .Lfarming_tutorial_world_0438\n"
    "b .Lfarming_tutorial_world_0646\n"
    ".Lfarming_tutorial_world_0438:\n"
    "movs r3, #4\n"
    "ldrsh r0, [r6, r3]\n"
    "subs r0, r0, r7\n"
    "ldr r4, .Lfarming_tutorial_world_04f8\n"
    "add r4, sp\n"
    "str r0, [r4]\n"
    "movs r7, #6\n"
    "ldrsh r1, [r6, r7]\n"
    "subs r2, r1, r2\n"
    "ldr r0, .Lfarming_tutorial_world_04fc\n"
    "add r0, sp\n"
    "str r2, [r0]\n"
    "movs r0, #0x80\n"
    "lsls r0, r0, #8\n"
    "subs r0, r0, r1\n"
    "mov sl, r0\n"
    "adds r6, r5, #0\n"
    "ldr r4, .Lfarming_tutorial_world_0500\n"
    "add r4, sp\n"
    "ldr r1, [r5, #0x28]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r5, #0x34]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r5, #0x2c]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "adds r0, r4, #0\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "adds r7, r4, #0\n"
    "movs r1, #0xc6\n"
    "lsls r1, r1, #4\n"
    "add r1, sp\n"
    "ldr r3, [r1]\n"
    "adds r0, r5, #0\n"
    "ldm r0!, {r2}\n"
    "ldr r1, [r0, #4]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "bge .Lfarming_tutorial_world_0508\n"
    "ldrh r0, [r5, #0xc]\n"
    "adds r1, r5, #0\n"
    "adds r1, #0x10\n"
    "mov r4, sl\n"
    "str r4, [sp]\n"
    "str r7, [sp, #4]\n"
    "str r2, [sp, #8]\n"
    "str r0, [sp, #0xc]\n"
    "str r1, [sp, #0x10]\n"
    "adds r0, r3, #0\n"
    "ldr r5, .Lfarming_tutorial_world_04f8\n"
    "add r5, sp\n"
    "ldr r1, [r5]\n"
    "ldr r3, .Lfarming_tutorial_world_04fc\n"
    "add r3, sp\n"
    "ldr r2, [r3]\n"
    "movs r3, #0xaa\n"
    "ldr r4, .Lfarming_tutorial_world_0504\n"
    "bl _call_via_r4\n"
    "b .Lfarming_tutorial_world_050a\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_04b8: .word 0xfffff350\n"
    ".Lfarming_tutorial_world_04bc: .word 0xc6c\n"
    ".Lfarming_tutorial_world_04c0: .word 0xc58\n"
    ".Lfarming_tutorial_world_04c4: .word 0x1024\n"
    ".Lfarming_tutorial_world_04c8: .word 0xdb1\n"
    ".Lfarming_tutorial_world_04cc: .word 0xc9c\n"
    ".Lfarming_tutorial_world_04d0: .word 0xd1d\n"
    ".Lfarming_tutorial_world_04d4: .word 0xc15\n"
    ".Lfarming_tutorial_world_04d8: .word 0xc14\n"
    ".Lfarming_tutorial_world_04dc: .word 0xca4\n"
    ".Lfarming_tutorial_world_04e0: .word 0x828\n"
    ".Lfarming_tutorial_world_04e4: .word 0xc28\n"
    ".Lfarming_tutorial_world_04e8: .word 0xc74\n"
    ".Lfarming_tutorial_world_04ec: .word 0x1028\n"
    ".Lfarming_tutorial_world_04f0: .word 0x102c\n"
    ".Lfarming_tutorial_world_04f4: .word 0xc5c\n"
    ".Lfarming_tutorial_world_04f8: .word 0xc78\n"
    ".Lfarming_tutorial_world_04fc: .word 0xc7c\n"
    ".Lfarming_tutorial_world_0500: .word 0xc38\n"
    ".Lfarming_tutorial_world_0504: .word SubmitWorldSpriteRecords\n"
    ".Lfarming_tutorial_world_0508:\n"
    "movs r0, #0\n"
    ".Lfarming_tutorial_world_050a:\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0510\n"
    "b .Lfarming_tutorial_world_0646\n"
    ".Lfarming_tutorial_world_0510:\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x3c\n"
    "ldrb r1, [r0]\n"
    "adds r5, r0, #0\n"
    "cmp r1, #0\n"
    "bne .Lfarming_tutorial_world_051e\n"
    "b .Lfarming_tutorial_world_0646\n"
    ".Lfarming_tutorial_world_051e:\n"
    "ldr r4, .Lfarming_tutorial_world_0548\n"
    "add r4, sp\n"
    "ldr r1, [r4]\n"
    "adds r2, r7, #0\n"
    "adds r2, #8\n"
    "adds r0, r6, #0\n"
    "bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "adds r0, r6, #0\n"
    "adds r0, #0x3d\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_054c\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x10\n"
    "adds r0, r6, #0\n"
    "movs r2, #1\n"
    "bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "b .Lfarming_tutorial_world_0566\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0548: .word 0xc5c\n"
    ".Lfarming_tutorial_world_054c:\n"
    "adds r4, r6, #0\n"
    "adds r4, #0x3e\n"
    "ldrb r0, [r4]\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0566\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x10\n"
    "adds r0, r6, #0\n"
    "movs r2, #1\n"
    "bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "movs r0, #1\n"
    "strb r0, [r4]\n"
    ".Lfarming_tutorial_world_0566:\n"
    "movs r0, #0\n"
    "strb r0, [r5]\n"
    "b .Lfarming_tutorial_world_0646\n"
    ".Lfarming_tutorial_world_056c:\n"
    "movs r1, #4\n"
    "ldrsh r0, [r6, r1]\n"
    "subs r0, r0, r7\n"
    "movs r3, #0xc8\n"
    "lsls r3, r3, #4\n"
    "add r3, sp\n"
    "str r0, [r3]\n"
    "movs r4, #6\n"
    "ldrsh r1, [r6, r4]\n"
    "subs r2, r1, r2\n"
    "mov sl, r2\n"
    "movs r0, #0x80\n"
    "lsls r0, r0, #8\n"
    "subs r7, r0, r1\n"
    "ldr r4, .Lfarming_tutorial_world_05e0\n"
    "add r4, sp\n"
    "ldr r1, [r5, #0x28]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r5, #0x34]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r5, #0x2c]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "adds r0, r4, #0\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "adds r6, r4, #0\n"
    "movs r0, #0xc6\n"
    "lsls r0, r0, #4\n"
    "add r0, sp\n"
    "ldr r3, [r0]\n"
    "adds r0, r5, #0\n"
    "ldm r0!, {r2}\n"
    "ldr r1, [r0, #4]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "bge .Lfarming_tutorial_world_05e8\n"
    "ldrh r0, [r5, #0xc]\n"
    "adds r1, r5, #0\n"
    "adds r1, #0x10\n"
    "str r7, [sp]\n"
    "str r6, [sp, #4]\n"
    "str r2, [sp, #8]\n"
    "str r0, [sp, #0xc]\n"
    "str r1, [sp, #0x10]\n"
    "adds r0, r3, #0\n"
    "movs r2, #0xc8\n"
    "lsls r2, r2, #4\n"
    "add r2, sp\n"
    "ldr r1, [r2]\n"
    "mov r2, sl\n"
    "movs r3, #0xaa\n"
    "ldr r4, .Lfarming_tutorial_world_05e4\n"
    "bl _call_via_r4\n"
    "b .Lfarming_tutorial_world_05ea\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_05e0: .word 0xc38\n"
    ".Lfarming_tutorial_world_05e4: .word SubmitWorldSpriteRecords\n"
    ".Lfarming_tutorial_world_05e8:\n"
    "movs r0, #0\n"
    ".Lfarming_tutorial_world_05ea:\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_0646\n"
    "adds r0, r5, #0\n"
    "adds r0, #0x3c\n"
    "ldrb r1, [r0]\n"
    "adds r7, r0, #0\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_0646\n"
    "ldr r3, .Lfarming_tutorial_world_0624\n"
    "add r3, sp\n"
    "ldr r1, [r3]\n"
    "adds r2, r6, #0\n"
    "adds r2, #8\n"
    "adds r0, r5, #0\n"
    "bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "adds r0, r5, #0\n"
    "adds r0, #0x3d\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_0628\n"
    "adds r1, r6, #0\n"
    "adds r1, #0x10\n"
    "adds r0, r5, #0\n"
    "movs r2, #1\n"
    "bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "b .Lfarming_tutorial_world_0642\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0624: .word 0xc5c\n"
    ".Lfarming_tutorial_world_0628:\n"
    "adds r4, r5, #0\n"
    "adds r4, #0x3e\n"
    "ldrb r0, [r4]\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0642\n"
    "adds r1, r6, #0\n"
    "adds r1, #0x10\n"
    "adds r0, r5, #0\n"
    "movs r2, #1\n"
    "bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "movs r0, #1\n"
    "strb r0, [r4]\n"
    ".Lfarming_tutorial_world_0642:\n"
    "movs r0, #0\n"
    "strb r0, [r7]\n"
    ".Lfarming_tutorial_world_0646:\n"
    "ldr r4, .Lfarming_tutorial_world_066c\n"
    "add r4, sp\n"
    "ldr r4, [r4]\n"
    "movs r5, #0xcc\n"
    "lsls r5, r5, #1\n"
    "adds r0, r4, r5\n"
    "ldr r5, [r0]\n"
    "cmp r5, #0x64\n"
    "blo .Lfarming_tutorial_world_065a\n"
    "movs r5, #0\n"
    ".Lfarming_tutorial_world_065a:\n"
    "lsls r0, r5, #2\n"
    "mov r7, r8\n"
    "adds r6, r7, r0\n"
    "ldr r0, .Lfarming_tutorial_world_0670\n"
    "add r0, sp\n"
    "ldr r7, [r0]\n"
    "adds r4, r6, #0\n"
    "b .Lfarming_tutorial_world_069e\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_066c: .word 0xc6c\n"
    ".Lfarming_tutorial_world_0670: .word 0xca4\n"
    ".Lfarming_tutorial_world_0674:\n"
    "ldr r3, .Lfarming_tutorial_world_07c0\n"
    "add r3, sp\n"
    "ldr r3, [r3]\n"
    "cmp r4, r3\n"
    "beq .Lfarming_tutorial_world_0692\n"
    "ldr r3, [r4]\n"
    "cmp r3, #0\n"
    "beq .Lfarming_tutorial_world_0692\n"
    "ldr r0, [r3, #0x14]\n"
    "ldr r1, .Lfarming_tutorial_world_07c4\n"
    "add r1, sp\n"
    "ldr r2, [r0, #0x1c]\n"
    "adds r0, r3, #0\n"
    "bl _call_via_r2\n"
    ".Lfarming_tutorial_world_0692:\n"
    "adds r4, #4\n"
    "cmp r4, r7\n"
    "bne .Lfarming_tutorial_world_069a\n"
    "mov r4, r8\n"
    ".Lfarming_tutorial_world_069a:\n"
    "cmp r4, r6\n"
    "beq .Lfarming_tutorial_world_06b4\n"
    ".Lfarming_tutorial_world_069e:\n"
    "add r0, sp, #0x14\n"
    "ldrb r0, [r0]\n"
    "movs r1, #0xc7\n"
    "lsls r1, r1, #4\n"
    "add r1, sp\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "blo .Lfarming_tutorial_world_0674\n"
    "mov r2, r8\n"
    "subs r0, r4, r2\n"
    "asrs r5, r0, #2\n"
    ".Lfarming_tutorial_world_06b4:\n"
    "ldr r3, .Lfarming_tutorial_world_07c8\n"
    "add r3, sp\n"
    "ldr r3, [r3]\n"
    "movs r4, #0xcc\n"
    "lsls r4, r4, #1\n"
    "adds r0, r3, r4\n"
    "str r5, [r0]\n"
    "mov r4, sb\n"
    "ldr r1, [r4, #8]\n"
    "add r0, sp, #0x14\n"
    "bl WriteSprites__21WorldSpriteDrawBufferR25HardwareSpriteBufferState\n"
    "ldr r5, .Lfarming_tutorial_world_07cc\n"
    "add r5, sp\n"
    "ldr r0, [r5]\n"
    "add r6, sp, #0x18\n"
    "cmp r6, r0\n"
    "beq .Lfarming_tutorial_world_06e2\n"
    "adds r1, r6, #0\n"
    ".Lfarming_tutorial_world_06da:\n"
    "ldr r7, .Lfarming_tutorial_world_07d0\n"
    "adds r0, r0, r7\n"
    "cmp r1, r0\n"
    "bne .Lfarming_tutorial_world_06da\n"
    ".Lfarming_tutorial_world_06e2:\n"
    "movs r1, #0xce\n"
    "lsls r1, r1, #1\n"
    "ldr r0, .Lfarming_tutorial_world_07c8\n"
    "add r0, sp\n"
    "ldr r0, [r0]\n"
    "adds r1, r0, r1\n"
    "ldr r0, .Lfarming_tutorial_world_07d4\n"
    "add r0, sp\n"
    "str r1, [r0]\n"
    "mov r1, sb\n"
    "ldr r6, [r1]\n"
    "movs r2, #0\n"
    "ldr r3, .Lfarming_tutorial_world_07d8\n"
    "add r3, sp\n"
    "str r2, [r3]\n"
    "ldr r4, .Lfarming_tutorial_world_07dc\n"
    "add r4, sp\n"
    "ldr r4, [r4]\n"
    "ldrb r4, [r4]\n"
    "ldr r5, .Lfarming_tutorial_world_07e0\n"
    "add r5, sp\n"
    "str r4, [r5]\n"
    "cmp r2, r4\n"
    "blo .Lfarming_tutorial_world_0714\n"
    "b .Lfarming_tutorial_world_093e\n"
    ".Lfarming_tutorial_world_0714:\n"
    "ldr r5, .Lfarming_tutorial_world_07d4\n"
    "add r5, sp\n"
    "ldr r5, [r5]\n"
    "ldr r7, .Lfarming_tutorial_world_07e4\n"
    "adds r0, r5, r7\n"
    "ldr r7, .Lfarming_tutorial_world_07d8\n"
    "add r7, sp\n"
    "ldr r7, [r7]\n"
    "lsls r1, r7, #1\n"
    "adds r1, r1, r7\n"
    "lsls r1, r1, #2\n"
    "adds r0, r0, r1\n"
    "mov r8, r0\n"
    "ldrb r0, [r0, #9]\n"
    "lsrs r0, r0, #7\n"
    "adds r3, r7, #0\n"
    "adds r3, #1\n"
    "ldr r4, .Lfarming_tutorial_world_07e8\n"
    "add r4, sp\n"
    "str r3, [r4]\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_0742\n"
    "b .Lfarming_tutorial_world_0926\n"
    ".Lfarming_tutorial_world_0742:\n"
    "mov r5, r8\n"
    "movs r1, #9\n"
    "ldrsb r1, [r5, r1]\n"
    "ldr r7, .Lfarming_tutorial_world_07d4\n"
    "add r7, sp\n"
    "ldr r2, [r7]\n"
    "adds r2, #0x20\n"
    "lsls r0, r1, #5\n"
    "adds r0, r0, r1\n"
    "lsls r0, r0, #2\n"
    "adds r7, r2, r0\n"
    "adds r4, r7, #0\n"
    "adds r4, #0x82\n"
    "ldrb r0, [r4]\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_076a\n"
    "ldrb r0, [r5, #0xa]\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_076a\n"
    "b .Lfarming_tutorial_world_0926\n"
    ".Lfarming_tutorial_world_076a:\n"
    "mov r0, r8\n"
    "ldrb r2, [r0, #8]\n"
    "lsls r2, r2, #5\n"
    "ldr r1, .Lfarming_tutorial_world_07ec\n"
    "adds r2, r2, r1\n"
    "add r0, sp, #0x14\n"
    "adds r1, r7, #0\n"
    "movs r3, #0x20\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov r2, sp\n"
    "adds r2, #0x14\n"
    "movs r3, #0xc9\n"
    "lsls r3, r3, #4\n"
    "add r3, sp\n"
    "str r2, [r3]\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lfarming_tutorial_world_07f4\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_07a2\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0x14\n"
    "ldm r1!, {r2, r5, r7}\n"
    "stm r0!, {r2, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lfarming_tutorial_world_07a2:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "ldr r3, .Lfarming_tutorial_world_07f0\n"
    "add r3, sp\n"
    "str r4, [r3]\n"
    "ldr r5, .Lfarming_tutorial_world_07d8\n"
    "add r5, sp\n"
    "ldr r4, [r5]\n"
    "adds r4, #1\n"
    "ldr r5, .Lfarming_tutorial_world_07e8\n"
    "add r5, sp\n"
    "str r4, [r5]\n"
    "b .Lfarming_tutorial_world_0908\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_07c0: .word 0xc74\n"
    ".Lfarming_tutorial_world_07c4: .word 0xc28\n"
    ".Lfarming_tutorial_world_07c8: .word 0xc6c\n"
    ".Lfarming_tutorial_world_07cc: .word 0xc98\n"
    ".Lfarming_tutorial_world_07d0: .word 0xfffffdfc\n"
    ".Lfarming_tutorial_world_07d4: .word 0xc84\n"
    ".Lfarming_tutorial_world_07d8: .word 0xc88\n"
    ".Lfarming_tutorial_world_07dc: .word 0xc9c\n"
    ".Lfarming_tutorial_world_07e0: .word 0xc8c\n"
    ".Lfarming_tutorial_world_07e4: .word 0xb78\n"
    ".Lfarming_tutorial_world_07e8: .word 0xc94\n"
    ".Lfarming_tutorial_world_07ec: .word OBJ_PLTT\n"
    ".Lfarming_tutorial_world_07f0: .word 0xcac\n"
    ".Lfarming_tutorial_world_07f4:\n"
    "ldr r0, .Lfarming_tutorial_world_0834\n"
    "add r0, sp\n"
    "str r1, [r0]\n"
    "movs r0, #1\n"
    "ldr r2, .Lfarming_tutorial_world_0838\n"
    "add r2, sp\n"
    "str r0, [r2]\n"
    "ldr r0, [r6]\n"
    "subs r0, r1, r0\n"
    "asrs r4, r0, #4\n"
    "ldr r0, .Lfarming_tutorial_world_083c\n"
    "add r0, sp\n"
    "str r4, [r0]\n"
    "ldr r1, [r2]\n"
    "cmp r4, r1\n"
    "bhs .Lfarming_tutorial_world_0816\n"
    "adds r0, r2, #0\n"
    ".Lfarming_tutorial_world_0816:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_0840\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sl, r4\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0844\n"
    "mov r0, sl\n"
    "bl RetryMemoryAllocation\n"
    "b .Lfarming_tutorial_world_0844\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0834: .word 0xca8\n"
    ".Lfarming_tutorial_world_0838: .word 0xc68\n"
    ".Lfarming_tutorial_world_083c: .word 0xc64\n"
    ".Lfarming_tutorial_world_0840:\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    ".Lfarming_tutorial_world_0844:\n"
    "adds r4, r0, #0\n"
    "mov sb, r4\n"
    "ldr r2, [r6]\n"
    "mov r3, sb\n"
    "adds r7, #0x82\n"
    "ldr r4, .Lfarming_tutorial_world_0864\n"
    "add r4, sp\n"
    "str r7, [r4]\n"
    "ldr r7, .Lfarming_tutorial_world_0868\n"
    "add r7, sp\n"
    "ldr r5, [r7]\n"
    "adds r5, #1\n"
    "ldr r7, .Lfarming_tutorial_world_086c\n"
    "add r7, sp\n"
    "str r5, [r7]\n"
    "b .Lfarming_tutorial_world_0884\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0864: .word 0xcac\n"
    ".Lfarming_tutorial_world_0868: .word 0xc88\n"
    ".Lfarming_tutorial_world_086c: .word 0xc94\n"
    ".Lfarming_tutorial_world_0870:\n"
    "cmp r3, #0\n"
    "beq .Lfarming_tutorial_world_0880\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lfarming_tutorial_world_0880:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lfarming_tutorial_world_0884:\n"
    "ldr r0, .Lfarming_tutorial_world_08b4\n"
    "add r0, sp\n"
    "ldr r0, [r0]\n"
    "cmp r2, r0\n"
    "bne .Lfarming_tutorial_world_0870\n"
    "adds r4, r3, #0\n"
    "ldr r0, .Lfarming_tutorial_world_08b8\n"
    "add r0, sp\n"
    "ldr r0, [r0]\n"
    "cmp r0, #1\n"
    "bne .Lfarming_tutorial_world_08bc\n"
    "cmp r4, #0\n"
    "beq .Lfarming_tutorial_world_08b0\n"
    "adds r0, r4, #0\n"
    "movs r2, #0xc9\n"
    "lsls r2, r2, #4\n"
    "add r2, sp\n"
    "ldr r1, [r2]\n"
    "ldm r1!, {r3, r5, r7}\n"
    "stm r0!, {r3, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lfarming_tutorial_world_08b0:\n"
    "adds r4, #0x10\n"
    "b .Lfarming_tutorial_world_08e4\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_08b4: .word 0xca8\n"
    ".Lfarming_tutorial_world_08b8: .word 0xc68\n"
    ".Lfarming_tutorial_world_08bc:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lfarming_tutorial_world_08e2\n"
    ".Lfarming_tutorial_world_08c4:\n"
    "cmp r2, #0\n"
    "beq .Lfarming_tutorial_world_08da\n"
    "adds r0, r2, #0\n"
    "movs r4, #0xc9\n"
    "lsls r4, r4, #4\n"
    "add r4, sp\n"
    "ldr r1, [r4]\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lfarming_tutorial_world_08da:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lfarming_tutorial_world_08c4\n"
    ".Lfarming_tutorial_world_08e2:\n"
    "adds r4, r2, #0\n"
    ".Lfarming_tutorial_world_08e4:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lfarming_tutorial_world_08f4\n"
    ".Lfarming_tutorial_world_08ee:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lfarming_tutorial_world_08ee\n"
    ".Lfarming_tutorial_world_08f4:\n"
    "cmp r0, #0\n"
    "beq .Lfarming_tutorial_world_08fc\n"
    "bl free\n"
    ".Lfarming_tutorial_world_08fc:\n"
    "mov r0, sl\n"
    "add r0, sb\n"
    "mov r5, sb\n"
    "str r5, [r6]\n"
    "str r4, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lfarming_tutorial_world_0908:\n"
    "movs r0, #0\n"
    "ldr r7, .Lfarming_tutorial_world_09a4\n"
    "add r7, sp\n"
    "ldr r7, [r7]\n"
    "strb r0, [r7]\n"
    "mov r1, r8\n"
    "ldrb r0, [r1, #0xa]\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0926\n"
    "ldrb r0, [r1, #9]\n"
    "lsrs r0, r0, #7\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0926\n"
    "movs r0, #1\n"
    "strb r0, [r1, #0xa]\n"
    ".Lfarming_tutorial_world_0926:\n"
    "ldr r2, .Lfarming_tutorial_world_09a8\n"
    "add r2, sp\n"
    "ldr r2, [r2]\n"
    "ldr r3, .Lfarming_tutorial_world_09ac\n"
    "add r3, sp\n"
    "str r2, [r3]\n"
    "ldr r4, .Lfarming_tutorial_world_09b0\n"
    "add r4, sp\n"
    "ldr r3, [r4]\n"
    "cmp r2, r3\n"
    "bhs .Lfarming_tutorial_world_093e\n"
    "b .Lfarming_tutorial_world_0714\n"
    ".Lfarming_tutorial_world_093e:\n"
    "ldr r5, .Lfarming_tutorial_world_09b4\n"
    "add r5, sp\n"
    "ldr r5, [r5]\n"
    "movs r6, #0xce\n"
    "lsls r6, r6, #1\n"
    "adds r1, r5, r6\n"
    "ldr r6, .Lfarming_tutorial_world_09b8\n"
    "add r6, sp\n"
    "ldr r6, [r6]\n"
    "ldrb r4, [r6]\n"
    "movs r7, #0xca\n"
    "lsls r7, r7, #4\n"
    "add r7, sp\n"
    "ldr r7, [r7]\n"
    "ldrb r7, [r7]\n"
    "cmp r4, r7\n"
    "bhs .Lfarming_tutorial_world_0990\n"
    "movs r5, #0xff\n"
    "lsls r0, r4, #1\n"
    "adds r0, r0, r4\n"
    "lsls r0, r0, #2\n"
    "ldr r2, .Lfarming_tutorial_world_09bc\n"
    "adds r0, r0, r2\n"
    "adds r1, r0, r1\n"
    "ldr r3, .Lfarming_tutorial_world_09b4\n"
    "add r3, sp\n"
    "ldr r3, [r3]\n"
    "ldr r6, .Lfarming_tutorial_world_09c0\n"
    "adds r2, r3, r6\n"
    ".Lfarming_tutorial_world_0978:\n"
    "ldrb r3, [r1]\n"
    "lsrs r0, r3, #7\n"
    "cmp r0, #0\n"
    "bne .Lfarming_tutorial_world_0986\n"
    "adds r0, r3, #0\n"
    "orrs r0, r5\n"
    "strb r0, [r1]\n"
    ".Lfarming_tutorial_world_0986:\n"
    "adds r1, #0xc\n"
    "adds r4, #1\n"
    "ldrb r6, [r2]\n"
    "cmp r4, r6\n"
    "blo .Lfarming_tutorial_world_0978\n"
    ".Lfarming_tutorial_world_0990:\n"
    "movs r3, #0xcb\n"
    "lsls r3, r3, #4\n"
    "add sp, r3\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_09a4: .word 0xcac\n"
    ".Lfarming_tutorial_world_09a8: .word 0xc94\n"
    ".Lfarming_tutorial_world_09ac: .word 0xc88\n"
    ".Lfarming_tutorial_world_09b0: .word 0xc8c\n"
    ".Lfarming_tutorial_world_09b4: .word 0xc6c\n"
    ".Lfarming_tutorial_world_09b8: .word 0xc9c\n"
    ".Lfarming_tutorial_world_09bc: .word 0xb81\n"
    ".Lfarming_tutorial_world_09c0: .word 0xdb1\n"

);

void FarmingTutorialWorld::ChangeMap(Location const & location)
{
    AEntity ** current = data.entities;
    AEntity ** end = data.EntitiesEnd();
    for (; current != end; ++current) {
        AEntity * entity = *current;
        if (entity != nullptr)
            entity->vfunc_14();
    }
    data.entity_auxiliary_sprites = nullptr;
    data.sprite_effects = nullptr;
    data.map->SetLocation(location, 0, 0, 30);
    data.entity_auxiliary_sprites = new EntityAuxiliarySprites(this);
    data.sprite_effects = new WorldSpriteEffects(this, data.map->map_data_id);
    current = data.entities;
    end = data.EntitiesEnd();
    for (; current != end; ++current) {
        AEntity * entity = *current;
        if (entity != nullptr)
            entity->vfunc_10();
    }
}

asm_unified(
    "thumb_func_start vfunc_38__20FarmingTutorialWorldUi\n"
    "vfunc_38__20FarmingTutorialWorldUi:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sb\n"
    "mov r6, r8\n"
    "push {r6, r7}\n"
    "sub sp, #0x14\n"
    "adds r7, r0, #0\n"
    "mov sb, r1\n"
    "adds r1, r7, #0\n"
    "adds r1, #8\n"
    "mov r2, sb\n"
    "lsls r0, r2, #2\n"
    "adds r4, r1, r0\n"
    "ldr r1, [r4]\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_0ade\n"
    "ldr r0, [r1, #0x14]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    "movs r0, #0\n"
    "str r0, [r4]\n"
    ".Lfarming_tutorial_world_0ade:\n"
    "movs r5, #0\n"
    "mov r0, sb\n"
    "subs r0, #0x5e\n"
    "cmp r0, #5\n"
    "bhi .Lfarming_tutorial_world_0bbe\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lfarming_tutorial_world_0af4\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0af4: .word .Lfarming_tutorial_world_0af8\n"
    ".Lfarming_tutorial_world_0af8:\n"
    ".word .Lfarming_tutorial_world_0b10\n"
    ".word .Lfarming_tutorial_world_0b18\n"
    ".word .Lfarming_tutorial_world_0b18\n"
    ".word .Lfarming_tutorial_world_0b18\n"
    ".word .Lfarming_tutorial_world_0b80\n"
    ".word .Lfarming_tutorial_world_0b80\n"
    ".Lfarming_tutorial_world_0b10:\n"
    "adds r0, r7, #0\n"
    "bl CreateFarmingTutorialPlayer\n"
    "b .Lfarming_tutorial_world_0bbc\n"
    ".Lfarming_tutorial_world_0b18:\n"
    "movs r0, #0x30\n"
    "bl __builtin_new\n"
    "adds r5, r0, #0\n"
    "add r1, sp, #0xc\n"
    "movs r4, #0x8d\n"
    "lsls r4, r4, #2\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    "ldrh r2, [r1]\n"
    "ldr r3, .Lfarming_tutorial_world_0b78\n"
    "adds r0, r3, #0\n"
    "ands r0, r2\n"
    "orrs r0, r4\n"
    "strh r0, [r1]\n"
    "movs r6, #0\n"
    "ldrb r4, [r1, #1]\n"
    "movs r2, #3\n"
    "adds r0, r2, #0\n"
    "ands r0, r4\n"
    "strb r0, [r1, #1]\n"
    "ldrh r4, [r1, #2]\n"
    "adds r0, r3, #0\n"
    "ands r0, r4\n"
    "strh r0, [r1, #2]\n"
    "ldrb r0, [r1, #3]\n"
    "ands r2, r0\n"
    "strb r2, [r1, #3]\n"
    "ldrh r0, [r1, #4]\n"
    "ands r3, r0\n"
    "strh r3, [r1, #4]\n"
    "add r4, sp, #4\n"
    "adds r0, r4, #0\n"
    "movs r2, #6\n"
    "bl memcpy\n"
    "strb r6, [r4, #6]\n"
    "mov r2, r8\n"
    "str r2, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r7, #0\n"
    "add r2, sp, #4\n"
    "movs r3, #2\n"
    "bl __12AActorEntityP10GameObjectRC13ActorLocationUiUi\n"
    "ldr r0, .Lfarming_tutorial_world_0b7c\n"
    "str r0, [r5, #0x14]\n"
    "b .Lfarming_tutorial_world_0bbe\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0b78: .word 0xfffffc00\n"
    ".Lfarming_tutorial_world_0b7c: .word __vt_20FarmingTutorialActor\n"
    ".Lfarming_tutorial_world_0b80:\n"
    "movs r0, #0x18\n"
    "bl __builtin_new\n"
    "add r2, sp, #4\n"
    "movs r5, #0x8d\n"
    "lsls r5, r5, #2\n"
    "ldrh r3, [r2]\n"
    "ldr r4, .Lfarming_tutorial_world_0be8\n"
    "adds r1, r4, #0\n"
    "ands r1, r3\n"
    "orrs r1, r5\n"
    "strh r1, [r2]\n"
    "ldrb r5, [r2, #1]\n"
    "movs r3, #3\n"
    "adds r1, r3, #0\n"
    "ands r1, r5\n"
    "strb r1, [r2, #1]\n"
    "ldrh r5, [r2, #2]\n"
    "adds r1, r4, #0\n"
    "ands r1, r5\n"
    "strh r1, [r2, #2]\n"
    "ldrb r1, [r2, #3]\n"
    "ands r3, r1\n"
    "strb r3, [r2, #3]\n"
    "ldrh r1, [r2, #4]\n"
    "ands r4, r1\n"
    "strh r4, [r2, #4]\n"
    "adds r1, r7, #0\n"
    "bl __13CoopEggEntityP10GameObjectRC8Location\n"
    ".Lfarming_tutorial_world_0bbc:\n"
    "adds r5, r0, #0\n"
    ".Lfarming_tutorial_world_0bbe:\n"
    "cmp r5, #0\n"
    "beq .Lfarming_tutorial_world_0bd8\n"
    "adds r0, r7, #0\n"
    "adds r0, #8\n"
    "mov r2, sb\n"
    "lsls r1, r2, #2\n"
    "adds r0, r0, r1\n"
    "str r5, [r0]\n"
    "ldr r0, [r5, #0x14]\n"
    "ldr r1, [r0, #0x10]\n"
    "adds r0, r5, #0\n"
    "bl _call_via_r1\n"
    ".Lfarming_tutorial_world_0bd8:\n"
    "add sp, #0x14\n"
    "pop {r3, r4}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0be8: .word 0xfffffc00\n"
);

u32 FarmingTutorialWorld::vfunc_48(i32 kind)
{
    switch (static_cast<u32>(kind)) {
    case 0: return 0;
    case 1:
    case 2:
    case 4: return 1;
    case 3:
    case 5: return 2;
    case 14: return 3;
    case 15:
    case 16:
    case 17:
    case 18: return 4;
    case 6:
    case 7:
    case 8:
    case 26: return 5;
    }
    for (u32 index = 6; index < data.palette_cache.ResourceCount(); ++index) {
        u8 & claimed = data.palette_cache.resources[index].claimed;
        if (claimed == 0) {
            claimed = 1;
            return index;
        }
    }
    return data.palette_cache.ResourceCount() - 1;
}

MapTerrainView FarmingTutorialWorld::GetMapTerrain(u32 map_id)
{
    if (map_id > MAP_LAKE_MINE_FLOOR_255)
        return MapTerrainView(nullptr, nullptr, 0, 0);
    GameSceneWorldMap * current = data.map.value;
    u32 current_map = current->map;
    u32 data_id = current_map == map_id
        ? current->map_data_id : SelectMapDataId(map_id, 1, 0, 0, 0);
    MapData const * descriptor = GetMapData(data_id);
    u32 width = descriptor->width;
    u32 height = descriptor->height;
    if (current_map == map_id) {
        GameSceneWorldMap * active = data.map.value;
        // The native active-map path performs this lookup before reading its grid.
        GetMapData(active->map_data_id);
        u8 const * indices = nullptr;
        FieldRenderTileAttributes const * attributes = active->tile_attributes;
        return MapTerrainView(attributes, indices, width, height);
    }
    u8 const * indices = static_cast<u8 const *>(descriptor->terrain_map);
    FieldRenderTileAttributes const * attributes =
        static_cast<FieldRenderTileAttributes const *>(descriptor->terrain_data);
    return MapTerrainView(attributes, indices, width, height);
}

asm_unified(
    "thumb_func_start CreateFarmingTutorialWorld\n"
    "CreateFarmingTutorialWorld:\n"
    "push {r4, lr}\n"
    "sub sp, #0x10\n"
    "adds r4, r0, #0\n"
    "movs r0, #0xf2\n"
    "lsls r0, r0, #1\n"
    "bl __builtin_new\n"
    "bl __18FarmingTutorialMap\n"
    "str r0, [sp, #4]\n"
    "ldr r0, .Lfarming_tutorial_world_0d84\n"
    "bl __builtin_new\n"
    "add r1, sp, #4\n"
    "bl __20FarmingTutorialWorldG22GameSceneWorldMapOwner\n"
    "str r0, [sp]\n"
    "mov r1, sp\n"
    "str r1, [sp, #8]\n"
    "str r0, [sp, #0xc]\n"
    "adds r2, r1, #0\n"
    "movs r1, #0\n"
    "str r1, [r2]\n"
    "str r0, [r4]\n"
    "ldr r1, [sp]\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_0d7a\n"
    "ldr r0, [r1]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lfarming_tutorial_world_0d7a:\n"
    "adds r0, r4, #0\n"
    "add sp, #0x10\n"
    "pop {r4}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0d84: .word 0x1038\n"
);

extern "C" GameSceneWorldMap * func_080AD774(FarmingTutorialWorld * world)
{
    return world->data.map.value;
}

extern "C" GameSceneWorldMap * func_080AD778(FarmingTutorialWorld * world)
{
    return world->data.map.value;
}

asm_unified(
    "thumb_func_start vfunc_BC__20FarmingTutorialWorldRC8LocationUs\n"
    "vfunc_BC__20FarmingTutorialWorldRC8LocationUs:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sb\n"
    "mov r6, r8\n"
    "push {r6, r7}\n"
    "sub sp, #0x1c\n"
    "adds r6, r0, #0\n"
    "adds r4, r1, #0\n"
    "lsls r2, r2, #0x10\n"
    "lsrs r2, r2, #0x10\n"
    "mov sb, r2\n"
    "ldr r1, [r6]\n"
    "ldrh r2, [r4]\n"
    "lsls r2, r2, #0x16\n"
    "lsrs r2, r2, #0x16\n"
    "add r0, sp, #0xc\n"
    "ldr r3, [r1, #0x34]\n"
    "adds r1, r6, #0\n"
    "bl _call_via_r3\n"
    "ldrb r0, [r4, #1]\n"
    "lsrs r0, r0, #2\n"
    "ldrh r1, [r4, #2]\n"
    "ldr r5, .Lfarming_tutorial_world_0e84\n"
    "ands r1, r5\n"
    "lsls r1, r1, #6\n"
    "orrs r1, r0\n"
    "lsls r1, r1, #0x10\n"
    "asrs r1, r1, #0x10\n"
    "ldrb r0, [r4, #3]\n"
    "lsrs r0, r0, #2\n"
    "ldrh r2, [r4, #4]\n"
    "ands r2, r5\n"
    "lsls r2, r2, #6\n"
    "orrs r2, r0\n"
    "lsls r2, r2, #0x10\n"
    "asrs r2, r2, #0x10\n"
    "add r0, sp, #0xc\n"
    "bl IsMapTerrainFlag1Footprint\n"
    "movs r1, #1\n"
    "eors r0, r1\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "mov r8, r0\n"
    "ldrb r0, [r4, #1]\n"
    "lsrs r0, r0, #2\n"
    "ldrh r1, [r4, #2]\n"
    "ands r1, r5\n"
    "lsls r1, r1, #6\n"
    "orrs r1, r0\n"
    "ldrb r2, [r4, #3]\n"
    "lsrs r2, r2, #2\n"
    "ldrh r0, [r4, #4]\n"
    "ands r0, r5\n"
    "lsls r0, r0, #6\n"
    "orrs r0, r2\n"
    "lsls r0, r0, #0x10\n"
    "asrs r0, r0, #0x10\n"
    "add r2, sp, #0x18\n"
    "strh r1, [r2]\n"
    "strh r0, [r2, #2]\n"
    "ldr r0, [r6]\n"
    "ldr r1, [r0, #0x64]\n"
    "adds r0, r6, #0\n"
    "bl _call_via_r1\n"
    "ldr r1, .Lfarming_tutorial_world_0e88\n"
    "adds r4, r6, r1\n"
    "adds r7, r0, #0\n"
    "ldr r0, [sp, #0x18]\n"
    "str r0, [r4, #4]\n"
    "movs r5, #0\n"
    "ldr r1, [r4]\n"
    "cmp r5, r1\n"
    "beq .Lfarming_tutorial_world_0e36\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_0e36\n"
    "ldr r0, [r1, #0x24]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lfarming_tutorial_world_0e36:\n"
    "str r5, [r4]\n"
    "mov r0, r8\n"
    "strb r0, [r4, #8]\n"
    "mov r5, r8\n"
    "cmp r5, #0\n"
    "beq .Lfarming_tutorial_world_0e8c\n"
    "movs r0, #0x40\n"
    "bl __builtin_new\n"
    "movs r1, #2\n"
    "str r1, [sp]\n"
    "movs r1, #3\n"
    "str r1, [sp, #4]\n"
    "add r2, sp, #8\n"
    "movs r1, #0\n"
    "strb r1, [r2]\n"
    "adds r1, r7, #0\n"
    "mov r2, sb\n"
    "adds r3, r6, #0\n"
    "bl __22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib\n"
    "adds r5, r0, #0\n"
    "ldr r1, [r4]\n"
    "cmp r5, r1\n"
    "beq .Lfarming_tutorial_world_0e78\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_0e78\n"
    "ldr r0, [r1, #0x24]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lfarming_tutorial_world_0e78:\n"
    "str r5, [r4]\n"
    "movs r1, #0\n"
    "movs r0, #0x10\n"
    "strb r0, [r4, #9]\n"
    "strb r1, [r4, #0xa]\n"
    "b .Lfarming_tutorial_world_0ec4\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0e84: .word 0x3ff\n"
    ".Lfarming_tutorial_world_0e88: .word 0x102c\n"
    ".Lfarming_tutorial_world_0e8c:\n"
    "movs r0, #0x40\n"
    "bl __builtin_new\n"
    "movs r1, #2\n"
    "str r1, [sp]\n"
    "movs r1, #3\n"
    "str r1, [sp, #4]\n"
    "add r1, sp, #8\n"
    "strb r5, [r1]\n"
    "adds r1, r7, #0\n"
    "ldr r2, .Lfarming_tutorial_world_0ed4\n"
    "adds r3, r6, #0\n"
    "bl __22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib\n"
    "adds r5, r0, #0\n"
    "ldr r1, [r4]\n"
    "cmp r5, r1\n"
    "beq .Lfarming_tutorial_world_0ec0\n"
    "cmp r1, #0\n"
    "beq .Lfarming_tutorial_world_0ec0\n"
    "ldr r0, [r1, #0x24]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lfarming_tutorial_world_0ec0:\n"
    "str r5, [r4]\n"
    "movs r0, #0\n"
    ".Lfarming_tutorial_world_0ec4:\n"
    "add sp, #0x1c\n"
    "pop {r3, r4}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0ed4: .word 0x1a9\n"

    "thumb_func_start SpawnEffect__20FarmingTutorialWorldiiUi\n"
    "SpawnEffect__20FarmingTutorialWorldiiUi:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "adds r5, r0, #0\n"
    "adds r6, r1, #0\n"
    "adds r7, r2, #0\n"
    "adds r4, r3, #0\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "cmp r4, #8\n"
    "bhi .Lfarming_tutorial_world_0f2c\n"
    "lsls r0, r4, #2\n"
    "ldr r1, .Lfarming_tutorial_world_0ef4\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0ef4: .word .Lfarming_tutorial_world_0ef8\n"
    ".Lfarming_tutorial_world_0ef8:\n"
    ".word .Lfarming_tutorial_world_0f1c\n"
    ".word .Lfarming_tutorial_world_0f1c\n"
    ".word .Lfarming_tutorial_world_0f1c\n"
    ".word .Lfarming_tutorial_world_0f1c\n"
    ".word .Lfarming_tutorial_world_0f22\n"
    ".word .Lfarming_tutorial_world_0f2c\n"
    ".word .Lfarming_tutorial_world_0f28\n"
    ".word .Lfarming_tutorial_world_0f28\n"
    ".word .Lfarming_tutorial_world_0f28\n"
    ".Lfarming_tutorial_world_0f1c:\n"
    "movs r2, #8\n"
    "movs r3, #0x10\n"
    "b .Lfarming_tutorial_world_0f2c\n"
    ".Lfarming_tutorial_world_0f22:\n"
    "movs r2, #8\n"
    "movs r3, #0xb\n"
    "b .Lfarming_tutorial_world_0f2c\n"
    ".Lfarming_tutorial_world_0f28:\n"
    "movs r2, #0x10\n"
    "movs r3, #0x20\n"
    ".Lfarming_tutorial_world_0f2c:\n"
    "ldr r1, .Lfarming_tutorial_world_0f48\n"
    "adds r0, r5, r1\n"
    "ldr r0, [r0]\n"
    "lsls r1, r6, #4\n"
    "adds r1, r1, r2\n"
    "lsls r2, r7, #4\n"
    "adds r3, #0x38\n"
    "adds r2, r2, r3\n"
    "adds r3, r4, #0\n"
    "bl SpawnWorldSpriteEffect\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lfarming_tutorial_world_0f48: .word 0x1028\n"
);

void FarmingTutorialWorld::SetPlot(i32 x, i32 y, FieldPlot const & plot)
{
    ((FarmingTutorialMap *)data.map.value)->SetPlot(x, y, plot);
}

void FarmingTutorialWorld::RefreshChickenCoopIncubator(MaryChickenCoopIncubatorIndex incubator)
{
    func_080A63B8(data.map.value, incubator);
}

MaryItemArticleId FarmingTutorialWorld::SwapRecordPlayerAlbum(MaryItemArticleId article)
{
    func_080A635C(data.map.value);
    return (MaryItemArticleId)0;
}

MaryItemArticleId FarmingTutorialWorld::RemoveRecordPlayerAlbum()
{
    func_080A6300(data.map.value);
    return (MaryItemArticleId)0;
}

void FarmingTutorialWorld::RefreshChickenFeedTrough(MaryChickenCoopFeedTroughIndex trough)
{
    RefreshCoopFeedTrough(data.map.value, trough);
}

void FarmingTutorialWorld::RefreshBarnFeedTrough(MaryBarnFeedTroughIndex trough)
{
    ::RefreshBarnFeedTrough(data.map.value, trough);
}

void FarmingTutorialWorld::RestoreAfterRecipeMenu()
{
    func_080A62BC(data.map.value);
}

void FarmingTutorialWorld::PrepareRecipeMenuTransition()
{
    func_080A6278(data.map.value);
}

void FarmingTutorialWorld::RestoreAfterCookingMenu()
{
    func_080A6234(data.map.value);
}

void FarmingTutorialWorld::PrepareCookingMenuTransition()
{
    func_080A61F0(data.map.value);
}

void FarmingTutorialWorld::RestoreAfterClockMenu()
{
    func_080A6194(data.map.value);
}

void FarmingTutorialWorld::PrepareClockMenuTransition()
{
    func_080A6138(data.map.value);
}

void FarmingTutorialWorld::StartShipmentBoxDepositAnimation()
{
    StartWorldMapTilePatchCountdown(data.map.value);
}

extern "C" IndexedResourceArchive * func_080AD9DC(FarmingTutorialWorld * world)
{
    return &world->data.unk_FF0;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_7C()
{
    return &data.unk_FC0;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_78()
{
    return &data.unk_F90;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_74()
{
    return &data.unk_F60;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_70()
{
    return &data.unk_F30;
}

extern "C" IndexedResourceArchive * func_080ADA18(FarmingTutorialWorld * world)
{
    return &world->data.unk_F00;
}

extern "C" IndexedResourceArchive * func_080ADA24(FarmingTutorialWorld * world)
{
    return &world->data.unk_ED0;
}

extern "C" IndexedResourceArchive * func_080ADA30(FarmingTutorialWorld * world)
{
    return &world->data.unk_EA0;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_6C()
{
    return &data.unk_E70;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_60()
{
    return &data.unk_E40;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_5C()
{
    return &data.unk_E10;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_64()
{
    return &data.unk_DE0;
}

IndexedResourceArchive * FarmingTutorialWorld::vfunc_68()
{
    return &data.actor_archive;
}

EntityAuxiliarySprites * FarmingTutorialWorld::GetEntityAuxiliarySprites()
{
    return data.entity_auxiliary_sprites.Get();
}

i32 FarmingTutorialWorld::GetMapPixelHeight(u32 map_id)
{
    return GetMapData(SelectMapDataId(map_id, 1, 0, 0, 0))->height * 8;
}

i32 FarmingTutorialWorld::GetMapPixelWidth(u32 map_id)
{
    return GetMapData(SelectMapDataId(map_id, 1, 0, 0, 0))->width * 8;
}

void FarmingTutorialWorld::SetSpritePaletteColors(u8 const * colors, u32 index, u8 value)
{
    GameScenePaletteResource * resource = data.palette_cache.resources;
    resource += index;
    memcpy(resource->unk_00, colors, 0x20);
    resource->unk_82 = 1;
    resource->unk_83 = value;
}

i32 FarmingTutorialWorld::GetSpritePaletteBank(u32 index)
{
    i32 bank = data.palette_cache.encoded_palette_banks[index] - 0x10;
    if (bank < 0)
    {
        bank = data.palette_cache.AcquirePaletteBank(index);
        data.palette_cache.encoded_palette_banks[index] = bank + 0x10;
    }
    return bank;
}

void FarmingTutorialWorld::ClearSpritePaletteResourceFlag(u32 index)
{
    data.palette_cache.resources[index].claimed = 0;
}

AEntity * FarmingTutorialWorld::GetEntity(u32 id) const
{
    AEntity *const * entries = data.entities;
    entries += id;
    return *entries;
}

AEntity * FarmingTutorialWorld::GetEntity(u32 id)
{
    AEntity ** entries = data.entities;
    entries += id;
    return *entries;
}

void FarmingTutorialWorld::RemoveEntity(u32 index)
{
    AEntity ** entry = data.entities;
    std::advance(entry, index);
    if (*entry != nullptr) {
        delete *entry;
        *entry = nullptr;
    }
}


bool FarmingTutorialWorld::IsCameraMovementComplete()
{
    return IsWorldMapCameraMovementComplete(data.map.value);
}

i32 FarmingTutorialWorld::GetCameraY()
{
    return data.map->y.parts.integer;
}

i32 FarmingTutorialWorld::GetCameraX()
{
    return data.map->x.parts.integer;
}

u32 FarmingTutorialWorld::vfunc_14()
{
    return data.map->map;
}

void FarmingTutorialWorld::PanCameraTo(i32 x, i32 y, u32 speed)
{
    PanWorldMapCameraTo(data.map.value, x, y, speed);
}

void FarmingTutorialWorld::SetCameraPosition(i32 x, i32 y)
{
    SetWorldMapCameraPosition(data.map.value, x, y);
}
