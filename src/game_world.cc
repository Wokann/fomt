#include "rucksack.hh"
#include "prelude.h"
#include "game_world.hh"
#include "time_of_day.hh"
#include "calendar.hh"
#include "new_game_menu.hh"
#include <new>
#include <iterator>
#include <string.h>
#include "hardware_blend.hh"
#include "hardware_manager.hh"
#include "hardware_dma.hh"
#include "hardware_context.hh"
#include "game_state.hh"
#include "field_item_data.hh"
#include "animal_data.hh"
#include "field_render_rect_descriptors.hh"
#include "field_render_farm_house_data.hh"
#include "field_render_resource_data.hh"
#include "map_patch_flags.hh"
#include "entity_actor.hh"
#include "npc_entity.hh"
#include "entity_ui.hh"
#include "fomt_constants.hh"
#include "data/scripts/fomt_scripts.mary.h"
#include "hardware_sound.hh"
#include "script_engine.hh"
#include "game_scene_script_queue.hh"
#include "font.hh"
#include "gbasvc.h"
#include "gbaio.h"

#include "game_scene.hh"
#include "game_scene_controller.hh"
#include "game_scene_state.hh"
#include "world_sprite_effects.hh"
#include "entity_auxiliary_sprites.hh"
#include "farm_terrain.hh"
#include "fishing_area.hh"
#include "npc_collection.hh"
#include "map_data.hh"
#include "map_selection.h"
#include "world_runtime.hh"
#include "scene_sprite.hh"
#include "player_actor.hh"
#include "world_prop_entities.hh"
#include "world_ambient_entity_factory.hh"
#include "roaming_npc_actor.hh"
#include "harvest_sprite_actor.hh"
#include "wild_dog_actor.hh"
#include "animal_actor.hh"

static inline HardwareMusicPlayerSlot * FindWorldExitSoundPlayer(GameSceneSongPlayerPool const & pool)
{
    HardwareMusicPlayerSlot ** current = pool.begin;
    HardwareMusicPlayerSlot ** end = pool.end;
    for (; current != end; ++current) {
        if (!(*current)->IsUnpaused())
            return *current;
    }
    // Native callers provide a nonempty pool; saturation reuses its last slot.
    return *(end - 1);
}

EC i32 GetLargeFieldPlotQuadrant(FieldPlot const & plot)
{
    switch (plot.GetContentsType()) {
    case 0x1B:
    case 0x1F:
    case 0x23:
    default:
        return 0;
    case 0x1C:
    case 0x20:
    case 0x24:
        return 1;
    case 0x1D:
    case 0x21:
    case 0x25:
        return 2;
    case 0x1E:
    case 0x22:
    case 0x26:
        return 3;
    }
}

EC u32 GetLargeFieldPlotObstacleKind(FieldPlot const & plot)
{
    switch (plot.GetContentsType()) {
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    default:
        return 0;
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        return 1;
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
        return 2;
    }
}

EC bool ApplyToolHitToFieldItem(Farm & farm, FieldItemState & items, u32 index, i32 season,
    i32 power, bool hammer, GameSceneFieldItemToolResult & result)
{
    FieldItemInstance const & record = items.GetRecord(index);
    i32 minimum = 0;
    i32 remaining;
    if (hammer) {
        switch (record.kind) {
        case FIELD_ITEM_LARGE_STONE: minimum = 2; break;
        case FIELD_ITEM_HUGE_STONE: minimum = 7; break;
        default: goto failure;
        }
    } else {
        switch (record.kind) {
        case FIELD_ITEM_BRANCHES: break;
        case FIELD_ITEM_STUMP: minimum = 1; break;
        default: goto failure;
        }
    }

    // A valid target is accepted even if this hit does not remove it.
    result.rejected = false;
    remaining = power - minimum;
    if (remaining <= 0)
        goto failure;
    if (record.kind != FIELD_ITEM_BRANCHES)
        items.DecreaseResourceValue(index, remaining);
    if (record.kind != FIELD_ITEM_BRANCHES && items.GetResourceValue(index) != 0)
        goto failure;

    items.ClearAvailability(index, season);
    result.removed = true;
    result.x = record.x;
    result.y = record.y;
    switch (record.kind) {
    case FIELD_ITEM_STUMP:
        farm.AddStoredLumber(6);
        result.kind = GameSceneFieldItemToolResult::KIND_STUMP;
        break;
    case FIELD_ITEM_BRANCHES:
        farm.AddStoredLumber(1);
        result.kind = GameSceneFieldItemToolResult::KIND_BRANCHES;
        break;
    case FIELD_ITEM_LARGE_STONE:
        result.kind = GameSceneFieldItemToolResult::KIND_LARGE_STONE;
        break;
    case FIELD_ITEM_HUGE_STONE:
        result.kind = GameSceneFieldItemToolResult::KIND_HUGE_STONE;
        break;
    }
    return true;
failure:
    return false;
}

// Shared native constructor for JP/US/EU/DE. Keep the complete body
// while the recovered C++ temporary lifetimes remain unmatched.
// Calls, vtables and external data use real relocatable symbols.
asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "thumb_func_start __14GameSceneWorldP18GameStateSaveImageP9GameSceneG22GameSceneWorldMapOwnerb\n"
    "__14GameSceneWorldP18GameStateSaveImageP9GameSceneG22GameSceneWorldMapOwnerb:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, r9\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #48\n"
    "adds r7, r0, #0\n"
    "str r1, [sp, #24]\n"
    "mov sl, r2\n"
    "str r3, [sp, #28]\n"
    "add r0, sp, #80\n"
    "ldrb r0, [r0, #0]\n"
    "str r0, [sp, #32]\n"
    "ldr r0, .Lgame_world_ctor_280\n"
    "str r0, [r7, #0]\n"
    "ldr r1, .Lgame_world_ctor_284\n"
    "adds r0, r7, #0\n"
    "stmia r0!, {r1}\n"
    "ldr r2, [sp, #28]\n"
    "ldr r1, [r2, #0]\n"
    "movs r3, #0\n"
    "str r3, [r2, #0]\n"
    "str r1, [sp, #4]\n"
    "add r1, sp, #4\n"
    "bl __18GameSceneWorldDataG22GameSceneWorldMapOwner\n"
    "ldr r0, .Lgame_world_ctor_288\n"
    "adds r0, r0, r7\n"
    "mov r8, r0\n"
    "ldr r1, [sp, #24]\n"
    "str r1, [r0, #0]\n"
    "ldr r2, .Lgame_world_ctor_28C\n"
    "adds r0, r7, r2\n"
    "movs r3, #0\n"
    "strb r3, [r0, #0]\n"
    "movs r0, #130\n"
    "lsls r0, r0, #5\n"
    "adds r4, r7, r0\n"
    "mov r2, r8\n"
    "ldr r1, [r2, #0]\n"
    "adds r0, r1, #0\n"
    "adds r0, #16\n"
    "str r0, [r4, #0]\n"
    "strb r3, [r4, #4]\n"
    "ldr r3, .Lgame_world_ctor_290\n"
    "adds r3, r3, r7\n"
    "mov r9, r3\n"
    "ldr r1, [r1, #16]\n"
    "lsls r1, r1, #11\n"
    "lsrs r1, r1, #27\n"
    "adds r0, r7, #0\n"
    "bl GetWorldTimeOfDayPeriod\n"
    "mov r1, r9\n"
    "str r0, [r1, #0]\n"
    "ldr r0, [r4, #0]\n"
    "ldr r4, [r0, #0]\n"
    "lsls r5, r4, #11\n"
    "lsrs r5, r5, #27\n"
    "lsls r4, r4, #5\n"
    "lsrs r4, r4, #26\n"
    "mov r2, r8\n"
    "ldr r0, [r2, #0]\n"
    "adds r0, #16\n"
    "bl GetCalendarEffectiveSeason\n"
    "adds r2, r0, #0\n"
    "mov r0, r9\n"
    "ldr r3, [r0, #0]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl GetTimeOfDayTransitionValue\n"
    "ldr r2, .Lgame_world_ctor_294\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1, #0]\n"
    "ldr r3, .Lgame_world_ctor_298\n"
    "adds r4, r7, r3\n"
    "movs r0, #176\n"
    "lsls r0, r0, #8\n"
    "bl __builtin_vec_new\n"
    "str r0, [r4, #0]\n"
    "ldr r1, .Lgame_world_ctor_29C\n"
    "adds r0, r7, r1\n"
    "mov r2, sl\n"
    "str r2, [r0, #0]\n"
    "ldr r3, .Lgame_world_ctor_2A0\n"
    "adds r0, r7, r3\n"
    "movs r1, #0\n"
    "str r1, [r0, #0]\n"
    "ldr r2, .Lgame_world_ctor_2A4\n"
    "adds r0, r7, r2\n"
    "str r1, [r0, #0]\n"
    "adds r3, #12\n"
    "adds r0, r7, r3\n"
    "str r1, [r0, #0]\n"
    "ldr r1, .Lgame_world_ctor_2A8\n"
    "adds r0, r7, r1\n"
    "movs r2, #0\n"
    "str r2, [r0, #0]\n"
    "adds r3, #8\n"
    "adds r1, r7, r3\n"
    "movs r0, #1\n"
    "add r2, sp, #8\n"
    "mov r8, r2\n"
    "movs r3, #0\n"
    "movs r2, #1\n"
    "negs r2, r2\n"
    ".Lgame_world_ctor_DA:\n"
    "stmia r1!, {r3}\n"
    "subs r0, #1\n"
    "cmp r0, r2\n"
    "bne .Lgame_world_ctor_DA\n"
    "ldr r3, .Lgame_world_ctor_2AC\n"
    "adds r1, r7, r3\n"
    "movs r0, #1\n"
    "ldr r2, .Lgame_world_ctor_2B0\n"
    "adds r2, r2, r7\n"
    "mov r9, r2\n"
    "movs r3, #0\n"
    "movs r2, #1\n"
    "negs r2, r2\n"
    ".Lgame_world_ctor_F4:\n"
    "stmia r1!, {r3}\n"
    "subs r0, #1\n"
    "cmp r0, r2\n"
    "bne .Lgame_world_ctor_F4\n"
    "ldr r3, .Lgame_world_ctor_2B0\n"
    "adds r1, r7, r3\n"
    "movs r0, #0\n"
    "str r0, [r1, #0]\n"
    "movs r0, #132\n"
    "lsls r0, r0, #5\n"
    "adds r2, r7, r0\n"
    "movs r3, #3\n"
    "movs r6, #4\n"
    "negs r6, r6\n"
    "movs r5, #0\n"
    "movs r4, #1\n"
    "negs r4, r4\n"
    ".Lgame_world_ctor_116:\n"
    "ldrb r1, [r2, #1]\n"
    "adds r0, r6, #0\n"
    "ands r0, r1\n"
    "strb r0, [r2, #1]\n"
    "str r5, [r2, #8]\n"
    "adds r2, #12\n"
    "subs r3, #1\n"
    "cmp r3, r4\n"
    "bne .Lgame_world_ctor_116\n"
    "ldr r2, .Lgame_world_ctor_2B4\n"
    "adds r1, r7, r2\n"
    "movs r0, #5\n"
    "movs r3, #0\n"
    "movs r2, #1\n"
    "negs r2, r2\n"
    ".Lgame_world_ctor_134:\n"
    "stmia r1!, {r3}\n"
    "subs r0, #1\n"
    "cmp r0, r2\n"
    "bne .Lgame_world_ctor_134\n"
    "ldr r3, .Lgame_world_ctor_2B8\n"
    "adds r1, r7, r3\n"
    "movs r0, #0\n"
    "strb r0, [r1, #0]\n"
    "ldr r4, [r7, #4]\n"
    "ldr r0, .Lgame_world_ctor_288\n"
    "adds r6, r7, r0\n"
    "ldr r1, [r6, #0]\n"
    "ldr r2, .Lgame_world_ctor_2BC\n"
    "adds r1, r1, r2\n"
    "mov r0, r8\n"
    "bl GetLocation__C6Farmer\n"
    "ldr r3, .Lgame_world_ctor_290\n"
    "adds r0, r7, r3\n"
    "ldr r2, [r0, #0]\n"
    "ldr r1, .Lgame_world_ctor_294\n"
    "adds r0, r7, r1\n"
    "ldrb r3, [r0, #0]\n"
    "movs r0, #30\n"
    "subs r0, r0, r3\n"
    "str r0, [sp, #0]\n"
    "adds r0, r4, #0\n"
    "mov r1, r8\n"
    "bl SetLocation__17GameSceneWorldMapRC8LocationiUiUi\n"
    "ldr r0, [r7, #4]\n"
    "ldr r0, [r0, #0]\n"
    "cmp r0, #2\n"
    "beq .Lgame_world_ctor_19A\n"
    "ldr r2, .Lgame_world_ctor_298\n"
    "adds r0, r7, r2\n"
    "ldr r5, [r0, #0]\n"
    "ldr r0, [r6, #0]\n"
    "adds r4, r0, #0\n"
    "adds r4, #20\n"
    "adds r0, #16\n"
    "bl GetCalendarEffectiveSeason\n"
    "movs r2, #0\n"
    "cmp r0, #3\n"
    "bne .Lgame_world_ctor_192\n"
    "movs r2, #1\n"
    ".Lgame_world_ctor_192:\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl InitializeFarmTerrain\n"
    ".Lgame_world_ctor_19A:\n"
    "ldr r3, [sp, #32]\n"
    "cmp r3, #0\n"
    "beq .Lgame_world_ctor_1CA\n"
    "ldr r1, .Lgame_world_ctor_288\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0, #0]\n"
    "ldr r2, .Lgame_world_ctor_2C0\n"
    "adds r0, r0, r2\n"
    "bl HasRegisteredEvents__C14GameEventState\n"
    "lsls r0, r0, #24\n"
    "cmp r0, #0\n"
    "beq .Lgame_world_ctor_1C4\n"
    "ldr r3, .Lgame_world_ctor_29C\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0, #0]\n"
    "bl IsBackgroundMusicActive__9GameScene\n"
    "lsls r0, r0, #24\n"
    "cmp r0, #0\n"
    "bne .Lgame_world_ctor_1CA\n"
    ".Lgame_world_ctor_1C4:\n"
    "adds r0, r7, #0\n"
    "bl UpdateWorldBackgroundAudio\n"
    ".Lgame_world_ctor_1CA:\n"
    "movs r0, #160\n"
    "bl __builtin_new\n"
    "adds r1, r7, #0\n"
    "bl __22EntityAuxiliarySpritesP10GameObject\n"
    "ldr r1, .Lgame_world_ctor_2C4\n"
    "adds r5, r7, r1\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r5, #0]\n"
    "cmp r4, r0\n"
    "beq .Lgame_world_ctor_1EC\n"
    "cmp r0, #0\n"
    "beq .Lgame_world_ctor_1EC\n"
    "movs r1, #3\n"
    "bl _._22EntityAuxiliarySprites\n"
    ".Lgame_world_ctor_1EC:\n"
    "str r4, [r5, #0]\n"
    "ldr r2, .Lgame_world_ctor_2C8\n"
    "adds r4, r7, r2\n"
    "movs r5, #0\n"
    "ldr r0, [r4, #0]\n"
    "cmp r5, r0\n"
    "beq .Lgame_world_ctor_204\n"
    "cmp r0, #0\n"
    "beq .Lgame_world_ctor_204\n"
    "movs r1, #3\n"
    "bl _._18WorldSpriteEffects\n"
    ".Lgame_world_ctor_204:\n"
    "str r5, [r4, #0]\n"
    "movs r0, #4\n"
    "bl __builtin_new\n"
    "ldr r1, [r7, #4]\n"
    "ldr r2, [r1, #4]\n"
    "adds r1, r7, #0\n"
    "bl __18WorldSpriteEffectsP10GameObjecti\n"
    "ldr r3, .Lgame_world_ctor_2C8\n"
    "adds r5, r7, r3\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r5, #0]\n"
    "cmp r4, r0\n"
    "beq .Lgame_world_ctor_22C\n"
    "cmp r0, #0\n"
    "beq .Lgame_world_ctor_22C\n"
    "movs r1, #3\n"
    "bl _._18WorldSpriteEffects\n"
    ".Lgame_world_ctor_22C:\n"
    "str r4, [r5, #0]\n"
    "movs r4, #0\n"
    ".Lgame_world_ctor_230:\n"
    "adds r0, r7, #0\n"
    "adds r1, r4, #0\n"
    "bl RefreshWorldEntitySlot\n"
    "adds r4, #1\n"
    "cmp r4, #99\n"
    "bls .Lgame_world_ctor_230\n"
    "mov r4, r9\n"
    "movs r5, #0\n"
    "ldr r0, [r4, #0]\n"
    "cmp r5, r0\n"
    "beq .Lgame_world_ctor_252\n"
    "cmp r0, #0\n"
    "beq .Lgame_world_ctor_252\n"
    "movs r1, #3\n"
    "bl _._22GameSceneWeatherEffect\n"
    ".Lgame_world_ctor_252:\n"
    "str r5, [r4, #0]\n"
    "ldr r0, [r7, #4]\n"
    "ldr r0, [r0, #4]\n"
    "bl GetMapData\n"
    "adds r0, #36 @ MapData::environment\n"
    "ldrb r0, [r0, #0]\n"
    "cmp r0, #0\n"
    "bne .Lgame_world_ctor_2FA\n"
    "ldr r0, [r7, #4]\n"
    "ldr r1, [r0, #0]\n"
    "ldr r2, .Lgame_world_ctor_288\n"
    "adds r0, r7, r2\n"
    "ldr r0, [r0, #0]\n"
    "adds r0, #8\n"
    "cmp r1, #46\n"
    "beq .Lgame_world_ctor_2D4\n"
    "cmp r1, #46\n"
    "ble .Lgame_world_ctor_2CC\n"
    "cmp r1, #47\n"
    "beq .Lgame_world_ctor_2D8\n"
    "b .Lgame_world_ctor_2DC\n"
    ".align 2, 0\n"
    ".Lgame_world_ctor_280: .word __vt_10GameObject\n"
    ".Lgame_world_ctor_284: .word __vt_14GameSceneWorld\n"
    ".Lgame_world_ctor_288: .word 0x1038\n"
    ".Lgame_world_ctor_28C: .word 0x103C\n"
    ".Lgame_world_ctor_290: .word 0x1048\n"
    ".Lgame_world_ctor_294: .word 0x104C\n"
    ".Lgame_world_ctor_298: .word 0x1050\n"
    ".Lgame_world_ctor_29C: .word 0x1054\n"
    ".Lgame_world_ctor_2A0: .word 0x1058\n"
    ".Lgame_world_ctor_2A4: .word 0x105C\n"
    ".Lgame_world_ctor_2A8: .word 0x1068\n"
    ".Lgame_world_ctor_2AC: .word 0x1074\n"
    ".Lgame_world_ctor_2B0: .word 0x107C\n"
    ".Lgame_world_ctor_2B4: .word 0x10B0\n"
    ".Lgame_world_ctor_2B8: .word 0x10C8\n"
    ".Lgame_world_ctor_2BC: .word 0x1BD8\n"
    ".Lgame_world_ctor_2C0: .word 0x214C\n"
    ".Lgame_world_ctor_2C4: .word 0x1024\n"
    ".Lgame_world_ctor_2C8: .word 0x1028\n"
    ".Lgame_world_ctor_2CC:\n"
    "cmp r1, #44\n"
    "blt .Lgame_world_ctor_2DC\n"
    "movs r0, #0\n"
    "b .Lgame_world_ctor_2DE\n"
    ".Lgame_world_ctor_2D4:\n"
    "movs r0, #1\n"
    "b .Lgame_world_ctor_2DE\n"
    ".Lgame_world_ctor_2D8:\n"
    "movs r0, #2\n"
    "b .Lgame_world_ctor_2DE\n"
    ".Lgame_world_ctor_2DC:\n"
    "ldr r0, [r0, #0]\n"
    ".Lgame_world_ctor_2DE:\n"
    "cmp r0, #1\n"
    "beq .Lgame_world_ctor_2E8\n"
    "cmp r0, #2\n"
    "beq .Lgame_world_ctor_2F2\n"
    "b .Lgame_world_ctor_2FA\n"
    ".Lgame_world_ctor_2E8:\n"
    "adds r0, r7, #0\n"
    "movs r1, #1\n"
    "bl SetWorldWeatherEffect\n"
    "b .Lgame_world_ctor_2FA\n"
    ".Lgame_world_ctor_2F2:\n"
    "adds r0, r7, #0\n"
    "movs r1, #0\n"
    "bl SetWorldWeatherEffect\n"
    ".Lgame_world_ctor_2FA:\n"
    "adds r0, r7, #0\n"
    "bl RefreshWorldFireplaceSprite\n"
    "adds r0, r7, #0\n"
    "bl RefreshWorldVase\n"
    "adds r0, r7, #0\n"
    "bl RefreshWorldBeachHouseSprite\n"
    "adds r0, r7, #0\n"
    "bl RefreshWorldHillSeasonalSprites\n"
    "adds r0, r7, #0\n"
    "bl RefreshWorldWinterAndFireplaceSprites\n"
    "ldr r0, .Lgame_world_ctor_400\n"
    "ldr r0, [r0, #0]\n"
    "movs r3, #0\n"
    "str r3, [sp, #36]\n"
    "ldr r1, .Lgame_world_ctor_404\n"
    "adds r1, r7, r1\n"
    "str r1, [sp, #40]\n"
    "ldr r2, .Lgame_world_ctor_408\n"
    "adds r6, r0, r2\n"
    ".Lgame_world_ctor_32A:\n"
    "ldrb r0, [r6, #0]\n"
    "lsls r0, r0, #30\n"
    "lsrs r0, r0, #30\n"
    "mov sl, r0\n"
    "cmp r0, #1\n"
    "bne .Lgame_world_ctor_3B0\n"
    "ldrh r0, [r6, #2]\n"
    "lsls r0, r0, #22\n"
    "lsrs r0, r0, #22\n"
    "ldr r1, [r7, #4]\n"
    "ldr r1, [r1, #0]\n"
    "cmp r0, r1\n"
    "bne .Lgame_world_ctor_3B0\n"
    "ldr r3, .Lgame_world_ctor_40C\n"
    "adds r3, r3, r7\n"
    "mov r8, r3\n"
    "ldr r1, [sp, #36]\n"
    "lsls r0, r1, #2\n"
    "add r8, r0\n"
    "movs r0, #76\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "ldrh r2, [r6, #8]\n"
    "mov r9, r2\n"
    "adds r1, r7, #0\n"
    "movs r2, #2\n"
    "movs r3, #27\n"
    "bl __19GameSceneSpriteBaseP14GameObjectBaseUii\n"
    "ldr r0, .Lgame_world_ctor_410\n"
    "str r0, [r4, #36]\n"
    "adds r3, r4, #0\n"
    "adds r3, #40\n"
    "str r3, [sp, #44]\n"
    "ldr r0, [sp, #40]\n"
    "ldr r5, [r0, #0]\n"
    "add r0, sp, #16\n"
    "ldr r3, [r5, #12]\n"
    "ldr r1, [sp, #40]\n"
    "mov r2, r9\n"
    "bl _call_via_r3\n"
    "ldr r0, [sp, #16]\n"
    "ldrh r2, [r0, #0]\n"
    "ldr r0, [sp, #44]\n"
    "ldr r3, [r5, #16]\n"
    "ldr r1, [sp, #40]\n"
    "bl _call_via_r3\n"
    "adds r0, r4, #0\n"
    "adds r0, #72\n"
    "mov r1, sl\n"
    "strb r1, [r0, #0]\n"
    "mov r5, r8\n"
    "ldr r1, [r5, #0]\n"
    "cmp r4, r1\n"
    "beq .Lgame_world_ctor_3AE\n"
    "cmp r1, #0\n"
    "beq .Lgame_world_ctor_3AE\n"
    "ldr r0, [r1, #36]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lgame_world_ctor_3AE:\n"
    "str r4, [r5, #0]\n"
    ".Lgame_world_ctor_3B0:\n"
    "adds r6, #12\n"
    "ldr r2, [sp, #36]\n"
    "adds r2, #1\n"
    "str r2, [sp, #36]\n"
    "cmp r2, #6\n"
    "bcc .Lgame_world_ctor_32A\n"
    "ldr r3, [sp, #24]\n"
    "ldr r1, .Lgame_world_ctor_414\n"
    "adds r0, r3, r1\n"
    "ldrb r0, [r0, #0]\n"
    "cmp r0, #0\n"
    "beq .Lgame_world_ctor_3D4\n"
    "adds r0, r7, #0\n"
    "bl SuspendWorldUpdates\n"
    "adds r0, r7, #0\n"
    "bl ResumeWorldUpdates\n"
    ".Lgame_world_ctor_3D4:\n"
    "ldr r2, [sp, #28]\n"
    "ldr r1, [r2, #0]\n"
    "cmp r1, #0\n"
    "beq .Lgame_world_ctor_3EC\n"
    "adds r0, r1, #0\n"
    "adds r0, #144\n"
    "ldr r0, [r0, #0]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lgame_world_ctor_3EC:\n"
    "adds r0, r7, #0\n"
    "add sp, #48\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov r9, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
    ".Lgame_world_ctor_400: .word gCurrentGameSceneScriptController\n"
    ".Lgame_world_ctor_404: .word 0xDE4\n"
    ".Lgame_world_ctor_408: .word 0x4DC\n"
    ".Lgame_world_ctor_40C: .word 0x10B0\n"
    ".Lgame_world_ctor_410: .word __vt_20GameSceneGroupSprite\n"
    ".Lgame_world_ctor_414: .word 0x34C4\n"
    ".align 2, 0\n"
);

GameSceneWorld::~GameSceneWorld()
{
    if (dog_ball_removal_pending != 0) {
        save->farmer.ClearDogBallOwnership();
        Location const & location = save->ball_location;
        if (dog_ball_removal_missing_terrain == 0) {
            FindWorldExitSoundPlayer(GetSongPlayerPool())->Start(AUDIO_SFX_THROWN_ITEM_LANDS);
            if (GetFishingArea(location) != FISHING_AREA_GODDESS_POND) {
                save->npcs.ApplyDroppedItemFriendshipPenalty(location, save->event_state);
            } else {
                GameSceneScriptRequest request;
                GameSceneWorld::QueueScript(
                    request.Assign(EventScript_0571_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices, 0), 0);
            }
        }
    }
    delete[] farm_tile_attributes;
}

bool GameSceneWorld::IsTimePaused() const
{
    GameSceneWorld const & world = *this;
    if (world.updates_suspended == 0
        && GetMapData(world.data.map.value->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES)
        return false;
    return true;
}

static inline HardwareMusicPlayerSlot * FindWorldUpdateSoundPlayer(GameSceneSongPlayerPool const & pool)
{
    HardwareMusicPlayerSlot ** current = pool.begin;
    HardwareMusicPlayerSlot ** end = pool.end;
    for (; current != end; ++current) {
        if (!(*current)->IsUnpaused())
            return *current;
    }
    return *(end - 1);
}

inline void WorldItemLandingGraphic::Reset(IndexedResourceProvider * resource, u32 index,
    GameObject * world, Vec2 const & position)
{
    this->position = position;
    sprite = nullptr;
    timed = 0;
    sprite = new GameSceneIndexedSprite(resource, index, world, 2, 3, false);
}

void GameSceneWorld::Update(GameObjectUpdateContext const & input)
{
    u32 previous_condition = GetFarmerFatigue(save->farmer);
    if (dog_ball_removal_pending != 0) {
        dog_ball_removal_pending = 0;
        RemoveEntity(ENTITY_BALL);
        save->farmer.ClearDogBallOwnership();
        Location const & location = save->ball_location;
        if (dog_ball_removal_missing_terrain == 0) {
            FindWorldUpdateSoundPlayer(GetSongPlayerPool())->Start(AUDIO_SFX_THROWN_ITEM_LANDS);
            if (GetFishingArea(location) != FISHING_AREA_GODDESS_POND) {
                save->npcs.ApplyDroppedItemFriendshipPenalty(location, save->event_state);
                Vec2 position(location.x, location.y);
                data.item_landing_graphic.Reset(GetObjectIconArchive(), 0x1A9, this, position);
            } else {
                GameSceneScriptRequest request;
                QueueScript(
                    request.Assign(EventScript_0571_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices, 0), 0);
            }
        }
    }

    PlayerActor * player = static_cast<PlayerActor *>(GetEntity(ENTITY_PLAYER));
    data.map->Update();
    u32 environment = GetMapData(data.map.value->map_data_id)->environment;
    u32 current_map = data.map.value->map;
    bool minute_advanced = false;
    if (!updates_suspended && !save->scripted_npc_control && environment == MAP_ENVIRONMENT_OUTDOOR_RULES && !player->IsClockPausedByAction()) {
        if (calendar.Tick(25)) {
            GameCalendar current = calendar.Value();
            u32 hour = current.time.clock_hour;
            u32 minute = current.time.clock_minute;
            if (hour == 6 && minute == 0) {
                if (!player->ChangeStaminaAndFatigue(0, 10)) {
                    GameSceneScriptRequest request;
                    QueueScript(
                        request.Assign(EventScript_0981_SystemEvent_ReturnHomeAndAdvanceToNextDay, 0), 2);
                }
            } else {
                UpdateWorldTimeOfDayPalettes(*this, hour, minute, 0);
                if (hour == 20 && minute == 0) {
                    scene->PlaySong(0, AUDIO_SEQUENCE_158);
                    UpdateWorldBackgroundAudio(*this);
                } else if (hour == 0 && minute == 0) {
                    player->ChangeStaminaAndFatigue(0, 3);
                } else if (hour == 2 && minute == 0) {
                    player->ChangeStaminaAndFatigue(0, 4);
                } else if (hour == 4 && minute == 0) {
                    player->ChangeStaminaAndFatigue(0, 5);
                }
            }
            minute_advanced = true;
        }
    }
    AEntity ** entity = data.entities;
    AEntity ** entity_end = data.entities + ARRAY_COUNT(data.entities);
    EntityUpdateContext context(input.input, minute_advanced);
    for (; entity != entity_end; ++entity) {
        AEntity * const value = *entity;
        if (value != nullptr) {
            if (value->IsNormalUpdateSuspended())
                value->UpdateWhileSuspended(context);
            else if (environment == MAP_ENVIRONMENT_OUTDOOR_RULES || current_map == value->GetMap())
                value->Update(context);
        }
    }
    if (weather_effect.Get() != nullptr)
        weather_effect->UpdateParticles();
    if (data.sprite_effects.Get() != nullptr)
        data.sprite_effects->Update();
    for (u32 index = 0; index < ARRAY_COUNT(hill_seasonal_sprites); ++index) {
        if (hill_seasonal_sprites[index].Get() != nullptr)
            hill_seasonal_sprites[index]->UpdateAnimation();
    }
    for (u32 index = 0; index < ARRAY_COUNT(winter_and_fireplace_sprites); ++index) {
        if (winter_and_fireplace_sprites[index].Get() != nullptr)
            winter_and_fireplace_sprites[index]->UpdateAnimation();
    }
    for (u32 index = 0; index < ARRAY_COUNT(farm_moles); ++index) {
        FarmMoleState & entry = farm_moles[index];
        if (entry.State() != 1)
            continue;
        switch (entry.phase) {
        case 0:
            if (entry.sprite->UpdateAnimation().flags.wrapped) {
                entry.phase = 1;
                GameSceneIndexedSprite * sprite = entry.sprite.Get();
                sprite->SetAnimation(0x86B);
                entry.remaining_frames = 120;
            }
            break;
        case 1:
            if (--entry.remaining_frames == 0) {
                entry.phase = 2;
                GameSceneIndexedSprite * sprite = entry.sprite.Get();
                sprite->SetAnimation(0x873);
            }
            break;
        case 2:
            if (entry.sprite->UpdateAnimation().flags.wrapped) {
                entry.state = 0;
                entry.sprite = nullptr;
            }
            break;
        }
    }
    if (!updates_suspended) {
        AEntity * player = data.entities[ENTITY_PLAYER];
        SetWorldMapCameraPosition(data.map.value, player->GetQ16X() >> 16, player->GetQ16Y() >> 16);
    }
    if (GetFarmerFatigue(save->farmer) != previous_condition && scene->IsBackgroundMusicActive()
        && !save->event_state.HasRegisteredEvents())
        UpdateWorldBackgroundAudio(*this);
}

asm_unified(
    ".text\n"
    ".include \"asm/gba.inc\"\n"
    ".align 2, 0\n"
    "\n"
    "    thumb_func_start Draw__14GameSceneWorldRC21GameObjectDrawContext\n"
    "Draw__14GameSceneWorldRC21GameObjectDrawContext: @ 0x080182C8\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    ldr r4, .L080184E4 @ =0xFFFFF320\n"
    "    add sp, r4\n"
    "    mov sb, r0\n"
    "    ldr r0, .L080184E8 @ =0x00000C6C\n"
    "    add r0, sp\n"
    "    str r1, [r0]\n"
    "    movs r0, #0\n"
    "    ldr r1, .L080184EC @ =0x00000C58\n"
    "    add r1, sp\n"
    "    str r0, [r1]\n"
    "    movs r1, #0xce\n"
    "    lsls r1, r1, #1\n"
    "    add r1, sb\n"
    "    movs r2, #0x20\n"
    "    ldr r0, .L080184EC @ =0x00000C58\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    ".L080182F4:\n"
    "    strb r0, [r1]\n"
    "    subs r2, #1\n"
    "    adds r1, #1\n"
    "    cmp r2, #0\n"
    "    bgt .L080182F4\n"
    "    ldr r0, .L080184F0 @ =0x00001024\n"
    "    add r0, sb\n"
    "    ldr r2, [r0]\n"
    "    ldr r3, .L080184E8 @ =0x00000C6C\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    ldr r1, [r3]\n"
    "    adds r4, r2, #0\n"
    "    adds r4, #0x9c\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    beq .L08018320\n"
    "    adds r0, r2, #0\n"
    "    bl PrepareResources__22EntityAuxiliarySpritesR16HardwareDmaQueue\n"
    "    movs r0, #0\n"
    "    strb r0, [r4]\n"
    ".L08018320:\n"
    "    ldr r0, .L080184F4 @ =0x0000107C\n"
    "    add r0, sb\n"
    "    ldr r2, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .L08018346\n"
    "    ldr r4, .L080184E8 @ =0x00000C6C\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r1, [r4]\n"
    "    adds r4, r2, #0\n"
    "    adds r4, #0xe5\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    beq .L08018346\n"
    "    adds r0, r2, #0\n"
    "    bl PrepareResources__22GameSceneWeatherEffectR16HardwareDmaQueue\n"
    "    movs r0, #0\n"
    "    strb r0, [r4]\n"
    ".L08018346:\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r1, r0, #0\n"
    "    adds r1, #0x90\n"
    "    ldr r4, [r1]\n"
    "    ldr r6, .L080184E8 @ =0x00000C6C\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    ldr r1, [r6]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r3, [r6, #0xc]\n"
    "    ldr r4, [r4, #0x10]\n"
    "    bl _call_via_r4\n"
    "    movs r4, #0xce\n"
    "    lsls r4, r4, #1\n"
    "    add r4, sb\n"
    "    movs r2, #0xdb\n"
    "    lsls r2, r2, #4\n"
    "    add r2, sb\n"
    "    ldrb r0, [r2]\n"
    "    ldr r1, .L080184F8 @ =0x00000DB1\n"
    "    add r1, sb\n"
    "    strb r0, [r1]\n"
    "    movs r3, #0\n"
    "    ldr r6, .L080184FC @ =0x00000CBC\n"
    "    add r6, sp\n"
    "    str r2, [r6]\n"
    "    movs r0, #0xcc\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    str r1, [r0]\n"
    "    ldrb r1, [r1]\n"
    "    cmp r3, r1\n"
    "    bhs .L080183BE\n"
    "    movs r5, #0xde\n"
    "    lsls r5, r5, #1\n"
    "    add r5, sb\n"
    "    ldr r2, .L08018500 @ =0x00000D1D\n"
    "    add r2, sb\n"
    ".L08018396:\n"
    "    ldrb r0, [r2]\n"
    "    lsrs r0, r0, #7\n"
    "    cmp r0, #0\n"
    "    bne .L080183B0\n"
    "    movs r0, #0\n"
    "    ldrsb r0, [r2, r0]\n"
    "    lsls r1, r0, #5\n"
    "    adds r1, r1, r0\n"
    "    lsls r1, r1, #2\n"
    "    adds r1, r5, r1\n"
    "    adds r1, #0x80\n"
    "    movs r0, #0xff\n"
    "    strb r0, [r1]\n"
    ".L080183B0:\n"
    "    adds r2, #0xc\n"
    "    adds r3, #1\n"
    "    ldr r6, .L08018504 @ =0x00000C15\n"
    "    adds r0, r4, r6\n"
    "    ldrb r0, [r0]\n"
    "    cmp r3, r0\n"
    "    blo .L08018396\n"
    ".L080183BE:\n"
    "    ldr r1, .L08018508 @ =0x00000C14\n"
    "    adds r0, r4, r1\n"
    "    movs r2, #0\n"
    "    strb r2, [r0]\n"
    "    ldr r3, .L080184E8 @ =0x00000C6C\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    ldr r0, [r3, #8]\n"
    "    ldrb r1, [r0]\n"
    "    movs r0, #0x7c\n"
    "    subs r0, r0, r1\n"
    "    movs r4, #0xc7\n"
    "    lsls r4, r4, #4\n"
    "    add r4, sp\n"
    "    str r0, [r4]\n"
    "    cmp r0, #0x80\n"
    "    bls .L080183E4\n"
    "    bl .L08019870\n"
    ".L080183E4:\n"
    "    add r0, sp, #0x14\n"
    "    strb r2, [r0]\n"
    "    add r0, sp, #0x18\n"
    "    movs r1, #3\n"
    "    mov r5, sb\n"
    "    ldr r4, [r5]\n"
    "    mov r6, sb\n"
    "    adds r6, #8\n"
    "    ldr r2, .L0801850C @ =0x00000C5C\n"
    "    add r2, sp\n"
    "    movs r3, #0xcb\n"
    "    lsls r3, r3, #4\n"
    "    add r3, sp\n"
    "    str r2, [r3]\n"
    "    movs r5, #0xcc\n"
    "    lsls r5, r5, #1\n"
    "    add r5, sb\n"
    "    ldr r2, .L08018510 @ =0x00000CC4\n"
    "    add r2, sp\n"
    "    str r5, [r2]\n"
    "    ldr r3, .L08018514 @ =0x00000828\n"
    "    add r3, sp\n"
    "    ldr r5, .L08018518 @ =0x00000CC8\n"
    "    add r5, sp\n"
    "    str r3, [r5]\n"
    "    movs r3, #0\n"
    "    movs r2, #1\n"
    "    rsbs r2, r2, #0\n"
    ".L0801841C:\n"
    "    str r3, [r0]\n"
    "    movs r5, #0x81\n"
    "    lsls r5, r5, #2\n"
    "    adds r0, r0, r5\n"
    "    subs r1, #1\n"
    "    cmp r1, r2\n"
    "    bne .L0801841C\n"
    "    ldr r1, [r4, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    adds r4, r0, #0\n"
    "    mov r1, sb\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    ldr r5, .L0801851C @ =0x00000C28\n"
    "    add r5, sp\n"
    "    ldr r2, .L080184E8 @ =0x00000C6C\n"
    "    add r2, sp\n"
    "    ldr r2, [r2]\n"
    "    ldr r1, [r2]\n"
    "    ldr r2, [r2, #4]\n"
    "    str r1, [r5]\n"
    "    str r2, [r5, #4]\n"
    "    add r1, sp, #0x14\n"
    "    str r1, [r5, #8]\n"
    "    strh r4, [r5, #0xc]\n"
    "    strh r0, [r5, #0xe]\n"
    "    ldr r2, .L08018520 @ =0x00000C98\n"
    "    add r2, sp\n"
    "    str r6, [r2]\n"
    "    ldr r3, .L08018524 @ =0x00000C74\n"
    "    add r3, sp\n"
    "    str r6, [r3]\n"
    "    ldr r4, [r2]\n"
    "    ldr r1, [r4]\n"
    "    cmp r1, #0\n"
    "    beq .L0801847A\n"
    "    ldr r0, [r1, #0x14]\n"
    "    ldr r2, [r0, #0x1c]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r5, #0\n"
    "    bl _call_via_r2\n"
    ".L0801847A:\n"
    "    ldr r0, .L080184F4 @ =0x0000107C\n"
    "    add r0, sb\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L0801848A\n"
    "    add r1, sp, #0x14\n"
    "    bl Draw__22GameSceneWeatherEffectP21WorldSpriteDrawBuffer\n"
    ".L0801848A:\n"
    "    ldr r0, .L08018528 @ =0x00001028\n"
    "    add r0, sb\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L0801849C\n"
    "    ldr r2, [r5]\n"
    "    add r1, sp, #0x14\n"
    "    bl Draw__18WorldSpriteEffectsP21WorldSpriteDrawBufferR16HardwareDmaQueue\n"
    ".L0801849C:\n"
    "    ldr r1, [r5]\n"
    "    ldr r2, [r5, #8]\n"
    "    ldr r0, .L0801850C @ =0x00000C5C\n"
    "    add r0, sp\n"
    "    str r1, [r0]\n"
    "    movs r5, #0xcb\n"
    "    lsls r5, r5, #4\n"
    "    add r5, sp\n"
    "    ldr r5, [r5]\n"
    "    str r2, [r5, #4]\n"
    "    ldr r0, .L0801852C @ =0x0000105C\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .L080184BC\n"
    "    b .L0801887E\n"
    ".L080184BC:\n"
    "    movs r5, #0\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3f\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .L08018530\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x28\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    adds r2, r0, #0\n"
    "    lsls r0, r2, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .L080184E0\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    ".L080184E0:\n"
    "    adds r0, r2, #0\n"
    "    b .L08018536\n"
    "    .align 2, 0\n"
    ".L080184E4: .word 0xFFFFF320\n"
    ".L080184E8: .word 0x00000C6C\n"
    ".L080184EC: .word 0x00000C58\n"
    ".L080184F0: .word 0x00001024\n"
    ".L080184F4: .word 0x0000107C\n"
    ".L080184F8: .word 0x00000DB1\n"
    ".L080184FC: .word 0x00000CBC\n"
    ".L08018500: .word 0x00000D1D\n"
    ".L08018504: .word 0x00000C15\n"
    ".L08018508: .word 0x00000C14\n"
    ".L0801850C: .word 0x00000C5C\n"
    ".L08018510: .word 0x00000CC4\n"
    ".L08018514: .word 0x00000828\n"
    ".L08018518: .word 0x00000CC8\n"
    ".L0801851C: .word 0x00000C28\n"
    ".L08018520: .word 0x00000C98\n"
    ".L08018524: .word 0x00000C74\n"
    ".L08018528: .word 0x00001028\n"
    ".L0801852C: .word 0x0000105C\n"
    ".L08018530:\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    movs r0, #2\n"
    ".L08018536:\n"
    "    lsls r0, r0, #0x1d\n"
    "    cmp r0, #0\n"
    "    bge .L0801854A\n"
    "    movs r0, #0x83\n"
    "    lsls r0, r0, #5\n"
    "    add r0, sb\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L0801854A\n"
    "    movs r5, #1\n"
    ".L0801854A:\n"
    "    cmp r5, #0\n"
    "    beq .L08018578\n"
    "    movs r0, #0x83\n"
    "    lsls r0, r0, #5\n"
    "    add r0, sb\n"
    "    movs r4, #0\n"
    "    strb r4, [r0]\n"
    "    ldr r0, .L08018598 @ =0x0000105C\n"
    "    add r0, sb\n"
    "    ldr r5, [r0]\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x28\n"
    "    movs r1, #1\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    movs r1, #1\n"
    "    strb r1, [r0]\n"
    "    adds r0, #2\n"
    "    strb r4, [r0]\n"
    "    adds r0, #1\n"
    "    strb r1, [r0]\n"
    ".L08018578:\n"
    "    mov r6, sb\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    subs r0, #0xa\n"
    "    cmp r0, #0x1d\n"
    "    bls .L0801858C\n"
    "    b .L0801887E\n"
    ".L0801858C:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .L0801859C @ =.LworldDrawMapCases\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".L08018598: .word 0x0000105C\n"
    ".L0801859C: .word .LworldDrawMapCases\n"
    ".LworldDrawMapCases: @ Map IDs 10 through 39\n"
    "    .word .L08018770 @ map 10\n"
    "    .word .L0801887E @ map 11\n"
    "    .word .L0801887E @ map 12\n"
    "    .word .L0801887E @ map 13\n"
    "    .word .L0801887E @ map 14\n"
    "    .word .L0801887E @ map 15\n"
    "    .word .L0801887E @ map 16\n"
    "    .word .L0801887E @ map 17\n"
    "    .word .L080186E2 @ map 18\n"
    "    .word .L0801887E @ map 19\n"
    "    .word .L0801887E @ map 20\n"
    "    .word .L0801887E @ map 21\n"
    "    .word .L0801887E @ map 22\n"
    "    .word .L0801887E @ map 23\n"
    "    .word .L0801887E @ map 24\n"
    "    .word .L0801887E @ map 25\n"
    "    .word .L0801887E @ map 26\n"
    "    .word .L0801878C @ map 27\n"
    "    .word .L0801887E @ map 28\n"
    "    .word .L08018618 @ map 29\n"
    "    .word .L0801887E @ map 30\n"
    "    .word .L0801887E @ map 31\n"
    "    .word .L0801887E @ map 32\n"
    "    .word .L0801887E @ map 33\n"
    "    .word .L0801887E @ map 34\n"
    "    .word .L0801887E @ map 35\n"
    "    .word .L0801887E @ map 36\n"
    "    .word .L0801887E @ map 37\n"
    "    .word .L0801887E @ map 38\n"
    "    .word .L08018754 @ map 39\n"
    ".L08018618:\n"
    "    ldr r0, .L080186A0 @ =0x0000105C\n"
    "    add r0, sb\n"
    "    ldr r5, [r0]\n"
    "    mov r1, sb\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r4, #0x30\n"
    "    subs r0, r4, r0\n"
    "    mov r8, r0\n"
    "    mov r2, sb\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    subs r7, r4, r0\n"
    "    movs r3, #0xcb\n"
    "    lsls r3, r3, #4\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    mov sl, r3\n"
    "    ldr r4, .L080186A4 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L080186B0\n"
    ".L0801867C:\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L080186A8 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0xff\n"
    "    ldr r4, .L080186AC @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L080186B2\n"
    "    .align 2, 0\n"
    ".L080186A0: .word 0x0000105C\n"
    ".L080186A4: .word 0x00000C38\n"
    ".L080186A8: .word 0x01FFFFFF\n"
    ".L080186AC: .word SubmitWorldSpriteRecords\n"
    ".L080186B0:\n"
    "    movs r0, #0\n"
    ".L080186B2:\n"
    "    cmp r0, #0\n"
    "    bne .L080186B8\n"
    "    b .L0801887E\n"
    ".L080186B8:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .L080186C6\n"
    "    b .L0801887E\n"
    ".L080186C6:\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L080186E0\n"
    "    b .L08018852\n"
    ".L080186E0:\n"
    "    b .L08018860\n"
    ".L080186E2:\n"
    "    ldr r0, .L0801874C @ =0x0000105C\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x68\n"
    ".L080186F6:\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x30\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    ldr r4, .L08018750 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .L0801867C\n"
    "    b .L080186B0\n"
    "    .align 2, 0\n"
    ".L0801874C: .word 0x0000105C\n"
    ".L08018750: .word 0x00000C38\n"
    ".L08018754:\n"
    "    ldr r0, .L0801876C @ =0x0000105C\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x18\n"
    "    b .L080186F6\n"
    "    .align 2, 0\n"
    ".L0801876C: .word 0x0000105C\n"
    ".L08018770:\n"
    "    ldr r0, .L08018788 @ =0x0000105C\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x38\n"
    "    b .L080186F6\n"
    "    .align 2, 0\n"
    ".L08018788: .word 0x0000105C\n"
    ".L0801878C:\n"
    "    ldr r0, .L08018818 @ =0x0000105C\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x68\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x30\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    ldr r4, .L0801881C @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08018828\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L08018820 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0xff\n"
    "    ldr r4, .L08018824 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L0801882A\n"
    "    .align 2, 0\n"
    ".L08018818: .word 0x0000105C\n"
    ".L0801881C: .word 0x00000C38\n"
    ".L08018820: .word 0x01FFFFFF\n"
    ".L08018824: .word SubmitWorldSpriteRecords\n"
    ".L08018828:\n"
    "    movs r0, #0\n"
    ".L0801882A:\n"
    "    cmp r0, #0\n"
    "    beq .L0801887E\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .L0801887E\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08018860\n"
    ".L08018852:\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L0801887A\n"
    ".L08018860:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L0801887A\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L0801887A:\n"
    "    movs r0, #0\n"
    "    strb r0, [r7]\n"
    ".L0801887E:\n"
    "    ldr r0, .L080188AC @ =0x00001064\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .L0801888A\n"
    "    b .L080189A6\n"
    ".L0801888A:\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3f\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .L080188B0\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x28\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .L080188B4\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #1\n"
    "    b .L080188B2\n"
    "    .align 2, 0\n"
    ".L080188AC: .word 0x00001064\n"
    ".L080188B0:\n"
    "    movs r0, #0\n"
    ".L080188B2:\n"
    "    strb r0, [r1]\n"
    ".L080188B4:\n"
    "    ldr r0, .L08018940 @ =0x00001064\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x58\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x10\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    ldr r4, .L08018944 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08018950\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L08018948 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0xaa\n"
    "    ldr r4, .L0801894C @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L08018952\n"
    "    .align 2, 0\n"
    ".L08018940: .word 0x00001064\n"
    ".L08018944: .word 0x00000C38\n"
    ".L08018948: .word 0x01FFFFFF\n"
    ".L0801894C: .word SubmitWorldSpriteRecords\n"
    ".L08018950:\n"
    "    movs r0, #0\n"
    ".L08018952:\n"
    "    cmp r0, #0\n"
    "    beq .L080189A6\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .L080189A6\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08018988\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L080189A2\n"
    ".L08018988:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L080189A2\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L080189A2:\n"
    "    movs r0, #0\n"
    "    strb r0, [r7]\n"
    ".L080189A6:\n"
    "    movs r3, #0\n"
    "    ldr r4, .L08018A5C @ =0x00000C78\n"
    "    add r4, sp\n"
    "    str r3, [r4]\n"
    "    movs r5, #0xde\n"
    "    lsls r5, r5, #2\n"
    "    movs r6, #0xcd\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    str r5, [r6]\n"
    "    ldr r0, .L08018A60 @ =0x0000106C\n"
    "    add r0, sb\n"
    "    ldr r1, .L08018A64 @ =0x00000CD4\n"
    "    add r1, sp\n"
    "    str r0, [r1]\n"
    ".L080189C4:\n"
    "    ldr r2, .L08018A64 @ =0x00000CD4\n"
    "    add r2, sp\n"
    "    ldr r2, [r2]\n"
    "    ldr r4, [r2]\n"
    "    cmp r4, #0\n"
    "    beq .L08018ACA\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r5, #0xcd\n"
    "    lsls r5, r5, #4\n"
    "    add r5, sp\n"
    "    ldr r5, [r5]\n"
    "    subs r0, r5, r0\n"
    "    mov r8, r0\n"
    "    mov r6, sb\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0xf0\n"
    "    lsls r1, r1, #1\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    ldr r4, .L08018A68 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r1, #0xcb\n"
    "    lsls r1, r1, #4\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    ldr r3, [r1, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r2}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08018A74\n"
    "    ldrh r0, [r5, #0xc]\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    ldr r4, .L08018A6C @ =0x01FFFFFF\n"
    "    str r4, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r2, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    str r1, [sp, #0x10]\n"
    "    adds r0, r3, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0x55\n"
    "    ldr r4, .L08018A70 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L08018A76\n"
    "    .align 2, 0\n"
    ".L08018A5C: .word 0x00000C78\n"
    ".L08018A60: .word 0x0000106C\n"
    ".L08018A64: .word 0x00000CD4\n"
    ".L08018A68: .word 0x00000C38\n"
    ".L08018A6C: .word 0x01FFFFFF\n"
    ".L08018A70: .word SubmitWorldSpriteRecords\n"
    ".L08018A74:\n"
    "    movs r0, #0\n"
    ".L08018A76:\n"
    "    cmp r0, #0\n"
    "    beq .L08018ACA\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .L08018ACA\n"
    "    mov r0, sl\n"
    "    ldr r1, [r0]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08018AAC\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L08018AC6\n"
    ".L08018AAC:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L08018AC6\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L08018AC6:\n"
    "    movs r0, #0\n"
    "    strb r0, [r7]\n"
    ".L08018ACA:\n"
    "    movs r2, #0xcd\n"
    "    lsls r2, r2, #4\n"
    "    add r2, sp\n"
    "    ldr r1, [r2]\n"
    "    adds r1, #0x28\n"
    "    str r1, [r2]\n"
    "    ldr r4, .L08018B1C @ =0x00000CD4\n"
    "    add r4, sp\n"
    "    ldr r3, [r4]\n"
    "    adds r3, #4\n"
    "    str r3, [r4]\n"
    "    ldr r6, .L08018B20 @ =0x00000C78\n"
    "    add r6, sp\n"
    "    ldr r5, [r6]\n"
    "    adds r5, #1\n"
    "    str r5, [r6]\n"
    "    cmp r5, #1\n"
    "    bhi .L08018AF0\n"
    "    b .L080189C4\n"
    ".L08018AF0:\n"
    "    ldr r4, .L08018B24 @ =0x00001074\n"
    "    add r4, sb\n"
    "    ldr r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L08018AFC\n"
    "    b .L08018D76\n"
    ".L08018AFC:\n"
    "    mov r1, sb\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    cmp r0, #2\n"
    "    bne .L08018B0E\n"
    "    b .L08018C8E\n"
    ".L08018B0E:\n"
    "    cmp r0, #2\n"
    "    bgt .L08018B28\n"
    "    cmp r0, #0\n"
    "    bne .L08018B18\n"
    "    b .L08018C68\n"
    ".L08018B18:\n"
    "    b .L08018D76\n"
    "    .align 2, 0\n"
    ".L08018B1C: .word 0x00000CD4\n"
    ".L08018B20: .word 0x00000C78\n"
    ".L08018B24: .word 0x00001074\n"
    ".L08018B28:\n"
    "    cmp r0, #3\n"
    "    beq .L08018BFA\n"
    "    cmp r0, #7\n"
    "    beq .L08018B32\n"
    "    b .L08018D76\n"
    ".L08018B32:\n"
    "    ldr r4, [r4]\n"
    "    mov r2, sb\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x8b\n"
    "    lsls r1, r1, #2\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x86\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r4, #0xcb\n"
    "    lsls r4, r4, #4\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    mov sl, r4\n"
    "    ldr r4, .L08018BBC @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08018BC8\n"
    ".L08018B98:\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L08018BC0 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0x55\n"
    "    ldr r4, .L08018BC4 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L08018BCA\n"
    "    .align 2, 0\n"
    ".L08018BBC: .word 0x00000C38\n"
    ".L08018BC0: .word 0x01FFFFFF\n"
    ".L08018BC4: .word SubmitWorldSpriteRecords\n"
    ".L08018BC8:\n"
    "    movs r0, #0\n"
    ".L08018BCA:\n"
    "    cmp r0, #0\n"
    "    bne .L08018BD0\n"
    "    b .L08018D76\n"
    ".L08018BD0:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .L08018BDE\n"
    "    b .L08018D76\n"
    ".L08018BDE:\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08018BF8\n"
    "    b .L08018D4A\n"
    ".L08018BF8:\n"
    "    b .L08018D58\n"
    ".L08018BFA:\n"
    "    ldr r4, [r4]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x9b\n"
    "    lsls r1, r1, #2\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x76\n"
    ".L08018C1E:\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    ldr r4, .L08018C64 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .L08018B98\n"
    "    b .L08018BC8\n"
    "    .align 2, 0\n"
    ".L08018C64: .word 0x00000C38\n"
    ".L08018C68:\n"
    "    ldr r4, [r4]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0xb0\n"
    "    lsls r1, r1, #1\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x23\n"
    "    b .L08018C1E\n"
    ".L08018C8E:\n"
    "    ldr r4, [r4]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x88\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x23\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    ldr r4, .L08018D14 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08018D20\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L08018D18 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0x55\n"
    "    ldr r4, .L08018D1C @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L08018D22\n"
    "    .align 2, 0\n"
    ".L08018D14: .word 0x00000C38\n"
    ".L08018D18: .word 0x01FFFFFF\n"
    ".L08018D1C: .word SubmitWorldSpriteRecords\n"
    ".L08018D20:\n"
    "    movs r0, #0\n"
    ".L08018D22:\n"
    "    cmp r0, #0\n"
    "    beq .L08018D76\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .L08018D76\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08018D58\n"
    ".L08018D4A:\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L08018D72\n"
    ".L08018D58:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L08018D72\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L08018D72:\n"
    "    movs r0, #0\n"
    "    strb r0, [r7]\n"
    ".L08018D76:\n"
    "    ldr r0, .L08018E04 @ =0x00001078\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .L08018E6E\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    ldr r1, .L08018E08 @ =0x00000235\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x13\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    ldr r4, .L08018E0C @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08018E18\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L08018E10 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0x55\n"
    "    ldr r4, .L08018E14 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L08018E1A\n"
    "    .align 2, 0\n"
    ".L08018E04: .word 0x00001078\n"
    ".L08018E08: .word 0x00000235\n"
    ".L08018E0C: .word 0x00000C38\n"
    ".L08018E10: .word 0x01FFFFFF\n"
    ".L08018E14: .word SubmitWorldSpriteRecords\n"
    ".L08018E18:\n"
    "    movs r0, #0\n"
    ".L08018E1A:\n"
    "    cmp r0, #0\n"
    "    beq .L08018E6E\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .L08018E6E\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08018E50\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L08018E6A\n"
    ".L08018E50:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L08018E6A\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L08018E6A:\n"
    "    movs r0, #0\n"
    "    strb r0, [r7]\n"
    ".L08018E6E:\n"
    "    ldr r0, .L08018E9C @ =0x00001058\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .L08018E7A\n"
    "    b .L080190C2\n"
    ".L08018E7A:\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3f\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .L08018EA0\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x28\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .L08018EA4\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #1\n"
    "    b .L08018EA2\n"
    "    .align 2, 0\n"
    ".L08018E9C: .word 0x00001058\n"
    ".L08018EA0:\n"
    "    movs r0, #0\n"
    ".L08018EA2:\n"
    "    strb r0, [r1]\n"
    ".L08018EA4:\n"
    "    ldr r0, .L08018ED0 @ =0x00001038\n"
    "    add r0, sb\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    bl GetUpgradeLevel__C9FarmHouse\n"
    "    adds r5, r0, #0\n"
    "    mov r4, sb\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    cmp r0, #0x1d\n"
    "    beq .L08018ED4\n"
    "    cmp r0, #0x27\n"
    "    bne .L08018ECC\n"
    "    b .L08018FCA\n"
    ".L08018ECC:\n"
    "    b .L080190C2\n"
    "    .align 2, 0\n"
    ".L08018ED0: .word 0x00001038\n"
    ".L08018ED4:\n"
    "    ldr r0, .L08018F6C @ =0x00001058\n"
    "    add r0, sb\n"
    "    ldr r6, [r0]\n"
    "    mov r1, sb\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    ldr r4, .L08018F70 @ =gFarmHouseUpgradeDrawPositions\n"
    "    lsls r5, r5, #1\n"
    "    adds r1, r5, r4\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #3\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r2, sb\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    adds r4, #1\n"
    "    adds r5, r5, r4\n"
    "    ldrb r1, [r5]\n"
    "    lsls r1, r1, #3\n"
    "    subs r7, r1, r0\n"
    "    movs r3, #0xcb\n"
    "    lsls r3, r3, #4\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    mov sl, r3\n"
    "    ldr r4, .L08018F74 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r6, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r6, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r6, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r5, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08018F80\n"
    "    ldrh r1, [r6, #0xc]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L08018F78 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r5, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0xaa\n"
    "    ldr r4, .L08018F7C @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L08018F82\n"
    "    .align 2, 0\n"
    ".L08018F6C: .word 0x00001058\n"
    ".L08018F70: .word gFarmHouseUpgradeDrawPositions\n"
    ".L08018F74: .word 0x00000C38\n"
    ".L08018F78: .word 0x01FFFFFF\n"
    ".L08018F7C: .word SubmitWorldSpriteRecords\n"
    ".L08018F80:\n"
    "    movs r0, #0\n"
    ".L08018F82:\n"
    "    cmp r0, #0\n"
    "    bne .L08018F88\n"
    "    b .L080190C2\n"
    ".L08018F88:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .L08018F96\n"
    "    b .L080190C2\n"
    ".L08018F96:\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08018FB6\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r6, #0\n"
    "    b .L0801909C\n"
    ".L08018FB6:\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    beq .L08018FC2\n"
    "    b .L080190BE\n"
    ".L08018FC2:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r6, #0\n"
    "    b .L080190B4\n"
    ".L08018FCA:\n"
    "    ldr r0, .L08019058 @ =0x00001058\n"
    "    add r0, sb\n"
    "    ldr r5, [r0]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    ldr r4, .L0801905C @ =gFarmHouseUpgradeDrawPositions\n"
    "    ldrb r1, [r4]\n"
    "    lsls r1, r1, #3\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r6, sb\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    ldrb r1, [r4, #1]\n"
    "    lsls r1, r1, #3\n"
    "    subs r7, r1, r0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    ldr r4, .L08019060 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r1, #0xcb\n"
    "    lsls r1, r1, #4\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    ldr r4, [r1, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L0801906C\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L08019064 @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0xaa\n"
    "    ldr r4, .L08019068 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L0801906E\n"
    "    .align 2, 0\n"
    ".L08019058: .word 0x00001058\n"
    ".L0801905C: .word gFarmHouseUpgradeDrawPositions\n"
    ".L08019060: .word 0x00000C38\n"
    ".L08019064: .word 0x01FFFFFF\n"
    ".L08019068: .word SubmitWorldSpriteRecords\n"
    ".L0801906C:\n"
    "    movs r0, #0\n"
    ".L0801906E:\n"
    "    cmp r0, #0\n"
    "    beq .L080190C2\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .L080190C2\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L080190A4\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    ".L0801909C:\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L080190BE\n"
    ".L080190A4:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L080190BE\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    ".L080190B4:\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L080190BE:\n"
    "    movs r0, #0\n"
    "    strb r0, [r7]\n"
    ".L080190C2:\n"
    "    ldr r4, .L08019100 @ =0x00001068\n"
    "    add r4, sb\n"
    "    ldr r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L080190CE\n"
    "    b .L08019232\n"
    ".L080190CE:\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    cmp r0, #0x1d\n"
    "    beq .L080190E0\n"
    "    b .L08019232\n"
    ".L080190E0:\n"
    "    ldr r0, .L08019104 @ =0x00001038\n"
    "    add r0, sb\n"
    "    ldr r0, [r0]\n"
    "    movs r5, #0xfa\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r0, r5\n"
    "    bl GetUpgradeLevel__C9FarmHouse\n"
    "    cmp r0, #1\n"
    "    beq .L0801914C\n"
    "    cmp r0, #1\n"
    "    blo .L08019108\n"
    "    cmp r0, #2\n"
    "    beq .L0801918C\n"
    "    b .L08019232\n"
    "    .align 2, 0\n"
    ".L08019100: .word 0x00001068\n"
    ".L08019104: .word 0x00001038\n"
    ".L08019108:\n"
    "    ldr r4, [r4]\n"
    "    mov r6, sb\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0xa0\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x30\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x28\n"
    ".L0801913A:\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .L080191DA\n"
    "    b .L08019204\n"
    ".L0801914C:\n"
    "    ldr r4, [r4]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x8c\n"
    "    lsls r1, r1, #1\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x30\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x28\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    b .L0801913A\n"
    ".L0801918C:\n"
    "    ldr r4, [r4]\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0xac\n"
    "    lsls r1, r1, #1\n"
    "    subs r1, r1, r0\n"
    "    mov r8, r1\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x30\n"
    "    subs r7, r1, r0\n"
    "    adds r5, r4, #0\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    mov sl, r6\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x28\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r3}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L08019204\n"
    ".L080191DA:\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x10\n"
    "    ldr r0, .L080191FC @ =0x01FFFFFF\n"
    "    str r0, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r7, #0\n"
    "    movs r3, #0xaa\n"
    "    ldr r4, .L08019200 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L08019206\n"
    "    .align 2, 0\n"
    ".L080191FC: .word 0x01FFFFFF\n"
    ".L08019200: .word SubmitWorldSpriteRecords\n"
    ".L08019204:\n"
    "    movs r0, #0\n"
    ".L08019206:\n"
    "    cmp r0, #0\n"
    "    beq .L08019232\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x48\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    beq .L08019232\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #0\n"
    "    strb r0, [r4]\n"
    ".L08019232:\n"
    "    ldr r1, .L08019274 @ =0x0000102C\n"
    "    add r1, sb\n"
    "    ldr r4, [r1]\n"
    "    rsbs r0, r4, #0\n"
    "    orrs r0, r4\n"
    "    cmp r0, #0\n"
    "    blt .L08019242\n"
    "    b .L08019502\n"
    ".L08019242:\n"
    "    adds r5, r1, #0\n"
    "    ldrb r2, [r5, #8]\n"
    "    cmp r2, #0\n"
    "    beq .L080192AA\n"
    "    ldrb r0, [r5, #9]\n"
    "    subs r0, #1\n"
    "    movs r2, #0\n"
    "    strb r0, [r5, #9]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .L08019278\n"
    "    ldr r1, [r5]\n"
    "    cmp r2, r1\n"
    "    beq .L0801926E\n"
    "    cmp r1, #0\n"
    "    beq .L0801926E\n"
    "    ldr r0, [r1, #0x24]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".L0801926E:\n"
    "    movs r0, #0\n"
    "    str r0, [r5]\n"
    "    b .L0801929E\n"
    "    .align 2, 0\n"
    ".L08019274: .word 0x0000102C\n"
    ".L08019278:\n"
    "    ldr r4, [r5]\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3f\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .L0801929C\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x28\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .L0801929E\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    b .L0801929E\n"
    ".L0801929C:\n"
    "    strb r2, [r1]\n"
    ".L0801929E:\n"
    "    ldrb r0, [r5, #0xa]\n"
    "    adds r0, #1\n"
    "    movs r1, #7\n"
    "    ands r0, r1\n"
    "    strb r0, [r5, #0xa]\n"
    "    b .L080192F4\n"
    ".L080192AA:\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3f\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .L080192D0\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x28\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    adds r2, r0, #0\n"
    "    lsls r0, r2, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .L080192CC\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    ".L080192CC:\n"
    "    adds r0, r2, #0\n"
    "    b .L080192D4\n"
    ".L080192D0:\n"
    "    strb r2, [r1]\n"
    "    movs r0, #2\n"
    ".L080192D4:\n"
    "    lsls r0, r0, #0x1d\n"
    "    cmp r0, #0\n"
    "    bge .L080192F4\n"
    "    movs r4, #0\n"
    "    ldr r1, [r5]\n"
    "    cmp r4, r1\n"
    "    beq .L080192F2\n"
    "    cmp r1, #0\n"
    "    beq .L080192F2\n"
    "    ldr r0, [r1, #0x24]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".L080192F2:\n"
    "    str r4, [r5]\n"
    ".L080192F4:\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    adds r4, r0, #0\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .L080193BC @ =0x0000102C\n"
    "    add r1, sb\n"
    "    movs r6, #0xcb\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    ldr r0, .L080193C0 @ =0x00000C7C\n"
    "    add r0, sp\n"
    "    str r6, [r0]\n"
    "    ldr r5, [r1]\n"
    "    rsbs r0, r5, #0\n"
    "    orrs r0, r5\n"
    "    cmp r0, #0\n"
    "    blt .L0801932E\n"
    "    b .L08019502\n"
    ".L0801932E:\n"
    "    ldrb r0, [r1, #8]\n"
    "    cmp r0, #0\n"
    "    bne .L08019336\n"
    "    b .L08019430\n"
    ".L08019336:\n"
    "    ldrb r0, [r1, #0xa]\n"
    "    cmp r0, #2\n"
    "    bhi .L0801933E\n"
    "    b .L08019502\n"
    ".L0801933E:\n"
    "    movs r3, #4\n"
    "    ldrsh r0, [r1, r3]\n"
    "    subs r0, r0, r4\n"
    "    movs r6, #0xc8\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sp\n"
    "    str r0, [r6]\n"
    "    movs r0, #6\n"
    "    ldrsh r1, [r1, r0]\n"
    "    subs r2, r1, r2\n"
    "    mov sl, r2\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #8\n"
    "    subs r0, r0, r1\n"
    "    mov r8, r0\n"
    "    adds r6, r5, #0\n"
    "    ldr r4, .L080193C4 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r7, r4, #0\n"
    "    movs r1, #0xcb\n"
    "    lsls r1, r1, #4\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    ldr r3, [r1, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r2}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L080193CC\n"
    "    ldrh r0, [r5, #0xc]\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    mov r4, r8\n"
    "    str r4, [sp]\n"
    "    str r7, [sp, #4]\n"
    "    str r2, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    str r1, [sp, #0x10]\n"
    "    adds r0, r3, #0\n"
    "    movs r5, #0xc8\n"
    "    lsls r5, r5, #4\n"
    "    add r5, sp\n"
    "    ldr r1, [r5]\n"
    "    mov r2, sl\n"
    "    movs r3, #0xaa\n"
    "    ldr r4, .L080193C8 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L080193CE\n"
    "    .align 2, 0\n"
    ".L080193BC: .word 0x0000102C\n"
    ".L080193C0: .word 0x00000C7C\n"
    ".L080193C4: .word 0x00000C38\n"
    ".L080193C8: .word SubmitWorldSpriteRecords\n"
    ".L080193CC:\n"
    "    movs r0, #0\n"
    ".L080193CE:\n"
    "    cmp r0, #0\n"
    "    bne .L080193D4\n"
    "    b .L08019502\n"
    ".L080193D4:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r5, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .L080193E2\n"
    "    b .L08019502\n"
    ".L080193E2:\n"
    "    ldr r0, .L0801940C @ =0x00000C7C\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r0]\n"
    "    adds r2, r7, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L08019410\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r6, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L0801942A\n"
    "    .align 2, 0\n"
    ".L0801940C: .word 0x00000C7C\n"
    ".L08019410:\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L0801942A\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r6, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L0801942A:\n"
    "    movs r0, #0\n"
    "    strb r0, [r5]\n"
    "    b .L08019502\n"
    ".L08019430:\n"
    "    movs r3, #4\n"
    "    ldrsh r0, [r1, r3]\n"
    "    subs r0, r0, r4\n"
    "    mov sl, r0\n"
    "    movs r4, #6\n"
    "    ldrsh r1, [r1, r4]\n"
    "    subs r2, r1, r2\n"
    "    mov r8, r2\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #8\n"
    "    subs r7, r0, r1\n"
    "    ldr r4, .L0801949C @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r5, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r5, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r6, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r2}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L080194A4\n"
    "    ldrh r0, [r5, #0xc]\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    str r7, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r2, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    str r1, [sp, #0x10]\n"
    "    adds r0, r3, #0\n"
    "    mov r1, sl\n"
    "    mov r2, r8\n"
    "    movs r3, #0xaa\n"
    "    ldr r4, .L080194A0 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L080194A6\n"
    "    .align 2, 0\n"
    ".L0801949C: .word 0x00000C38\n"
    ".L080194A0: .word SubmitWorldSpriteRecords\n"
    ".L080194A4:\n"
    "    movs r0, #0\n"
    ".L080194A6:\n"
    "    cmp r0, #0\n"
    "    beq .L08019502\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .L08019502\n"
    "    ldr r2, .L080194E0 @ =0x00000C7C\n"
    "    add r2, sp\n"
    "    ldr r2, [r2]\n"
    "    ldr r1, [r2]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L080194E4\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L080194FE\n"
    "    .align 2, 0\n"
    ".L080194E0: .word 0x00000C7C\n"
    ".L080194E4:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L080194FE\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L080194FE:\n"
    "    movs r0, #0\n"
    "    strb r0, [r7]\n"
    ".L08019502:\n"
    "    movs r3, #0\n"
    "    ldr r4, .L080195CC @ =0x00000C84\n"
    "    add r4, sp\n"
    "    str r3, [r4]\n"
    "    ldr r7, .L080195D0 @ =0x00001084\n"
    "    add r7, sb\n"
    "    ldr r5, .L080195D4 @ =0x00001081\n"
    "    add r5, sb\n"
    "    ldr r6, .L080195D8 @ =0x00000CCC\n"
    "    add r6, sp\n"
    "    str r5, [r6]\n"
    ".L08019518:\n"
    "    ldr r1, .L080195D8 @ =0x00000CCC\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    ldrb r0, [r1]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #1\n"
    "    beq .L0801952A\n"
    "    b .L0801964C\n"
    ".L0801952A:\n"
    "    ldrh r4, [r7]\n"
    "    lsls r4, r4, #3\n"
    "    adds r4, #8\n"
    "    ldrh r5, [r7, #2]\n"
    "    lsls r5, r5, #3\n"
    "    adds r5, #8\n"
    "    ldr r6, [r7, #4]\n"
    "    mov r2, sb\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    subs r4, r4, r0\n"
    "    ldr r3, .L080195DC @ =0x00000C88\n"
    "    add r3, sp\n"
    "    str r4, [r3]\n"
    "    mov r4, sb\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    subs r0, r5, r0\n"
    "    mov sl, r0\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #8\n"
    "    subs r0, r0, r5\n"
    "    mov r8, r0\n"
    "    movs r5, #0xcb\n"
    "    lsls r5, r5, #4\n"
    "    add r5, sp\n"
    "    ldr r5, [r5]\n"
    "    ldr r0, .L080195E0 @ =0x00000C8C\n"
    "    add r0, sp\n"
    "    str r5, [r0]\n"
    "    ldr r4, .L080195E4 @ =0x00000C38\n"
    "    add r4, sp\n"
    "    ldr r1, [r6, #0x28]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r6, #0x34]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r6, #0x2c]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r5, r4, #0\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, [r0, #4]\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L080195EC\n"
    "    ldrh r0, [r6, #0xc]\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    mov r4, r8\n"
    "    str r4, [sp]\n"
    "    str r5, [sp, #4]\n"
    "    str r2, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    str r1, [sp, #0x10]\n"
    "    adds r0, r3, #0\n"
    "    ldr r2, .L080195DC @ =0x00000C88\n"
    "    add r2, sp\n"
    "    ldr r1, [r2]\n"
    "    mov r2, sl\n"
    "    movs r3, #0xaa\n"
    "    ldr r4, .L080195E8 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L080195EE\n"
    "    .align 2, 0\n"
    ".L080195CC: .word 0x00000C84\n"
    ".L080195D0: .word 0x00001084\n"
    ".L080195D4: .word 0x00001081\n"
    ".L080195D8: .word 0x00000CCC\n"
    ".L080195DC: .word 0x00000C88\n"
    ".L080195E0: .word 0x00000C8C\n"
    ".L080195E4: .word 0x00000C38\n"
    ".L080195E8: .word SubmitWorldSpriteRecords\n"
    ".L080195EC:\n"
    "    movs r0, #0\n"
    ".L080195EE:\n"
    "    cmp r0, #0\n"
    "    beq .L0801964C\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .L0801964C\n"
    "    ldr r3, .L08019628 @ =0x00000C8C\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    ldr r1, [r3]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L0801962C\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r6, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L08019646\n"
    "    .align 2, 0\n"
    ".L08019628: .word 0x00000C8C\n"
    ".L0801962C:\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L08019646\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r6, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L08019646:\n"
    "    movs r0, #0\n"
    "    mov r4, r8\n"
    "    strb r0, [r4]\n"
    ".L0801964C:\n"
    "    adds r7, #0xc\n"
    "    ldr r6, .L08019758 @ =0x00000CCC\n"
    "    add r6, sp\n"
    "    ldr r5, [r6]\n"
    "    adds r5, #0xc\n"
    "    str r5, [r6]\n"
    "    ldr r1, .L0801975C @ =0x00000C84\n"
    "    add r1, sp\n"
    "    ldr r0, [r1]\n"
    "    adds r0, #1\n"
    "    str r0, [r1]\n"
    "    cmp r0, #3\n"
    "    bhi .L08019668\n"
    "    b .L08019518\n"
    ".L08019668:\n"
    "    ldr r0, .L08019760 @ =gCurrentGameSceneScriptController\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0\n"
    "    movs r3, #0xc9\n"
    "    lsls r3, r3, #4\n"
    "    add r3, sp\n"
    "    str r2, [r3]\n"
    "    ldr r4, .L08019764 @ =0x000004DC\n"
    "    adds r7, r0, r4\n"
    ".L0801967A:\n"
    "    ldrb r0, [r7]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #1\n"
    "    beq .L08019686\n"
    "    b .L080197AA\n"
    ".L08019686:\n"
    "    ldrh r4, [r7, #2]\n"
    "    lsls r4, r4, #0x16\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    cmp r4, r0\n"
    "    beq .L0801969E\n"
    "    b .L080197AA\n"
    ".L0801969E:\n"
    "    ldrb r1, [r7, #3]\n"
    "    lsrs r1, r1, #2\n"
    "    ldrh r4, [r7, #4]\n"
    "    ldr r0, .L08019768 @ =0x000003FF\n"
    "    ands r4, r0\n"
    "    lsls r4, r4, #6\n"
    "    orrs r4, r1\n"
    "    lsls r4, r4, #0x10\n"
    "    asrs r4, r4, #0x10\n"
    "    ldr r6, [r7, #4]\n"
    "    lsls r6, r6, #6\n"
    "    asrs r6, r6, #0x10\n"
    "    ldrb r5, [r7]\n"
    "    lsls r5, r5, #0x1c\n"
    "    lsrs r5, r5, #0x1e\n"
    "    ldr r0, .L0801976C @ =0x000010B0\n"
    "    add r0, sb\n"
    "    movs r2, #0xc9\n"
    "    lsls r2, r2, #4\n"
    "    add r2, sp\n"
    "    ldr r2, [r2]\n"
    "    lsls r1, r2, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x18]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    subs r4, r4, r0\n"
    "    ldr r1, .L08019770 @ =0x00000C94\n"
    "    add r1, sp\n"
    "    str r4, [r1]\n"
    "    mov r2, sb\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0, #0x1c]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    subs r0, r6, r0\n"
    "    mov ip, r0\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #8\n"
    "    subs r0, r0, r6\n"
    "    mov sl, r0\n"
    "    mov r6, r8\n"
    "    movs r3, #0xcb\n"
    "    lsls r3, r3, #4\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    mov r8, r3\n"
    "    lsls r3, r5, #2\n"
    "    orrs r3, r5\n"
    "    lsls r0, r5, #4\n"
    "    orrs r3, r0\n"
    "    lsls r5, r5, #6\n"
    "    orrs r3, r5\n"
    "    adds r5, r6, #0\n"
    "    adds r5, #0x28\n"
    "    mov r4, r8\n"
    "    ldr r4, [r4, #4]\n"
    "    ldr r0, .L08019774 @ =0x00000CD8\n"
    "    add r0, sp\n"
    "    str r4, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2}\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L0801977C\n"
    "    ldrh r0, [r6, #0xc]\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    mov r4, sl\n"
    "    str r4, [sp]\n"
    "    str r5, [sp, #4]\n"
    "    str r2, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    str r1, [sp, #0x10]\n"
    "    ldr r1, .L08019774 @ =0x00000CD8\n"
    "    add r1, sp\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, .L08019770 @ =0x00000C94\n"
    "    add r2, sp\n"
    "    ldr r1, [r2]\n"
    "    mov r2, ip\n"
    "    ldr r4, .L08019778 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L0801977E\n"
    "    .align 2, 0\n"
    ".L08019758: .word 0x00000CCC\n"
    ".L0801975C: .word 0x00000C84\n"
    ".L08019760: .word gCurrentGameSceneScriptController\n"
    ".L08019764: .word 0x000004DC\n"
    ".L08019768: .word 0x000003FF\n"
    ".L0801976C: .word 0x000010B0\n"
    ".L08019770: .word 0x00000C94\n"
    ".L08019774: .word 0x00000CD8\n"
    ".L08019778: .word SubmitWorldSpriteRecords\n"
    ".L0801977C:\n"
    "    movs r0, #0\n"
    ".L0801977E:\n"
    "    cmp r0, #0\n"
    "    beq .L080197AA\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x48\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    beq .L080197AA\n"
    "    mov r3, r8\n"
    "    ldr r1, [r3]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r6, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #0\n"
    "    strb r0, [r4]\n"
    ".L080197AA:\n"
    "    adds r7, #0xc\n"
    "    movs r5, #0xc9\n"
    "    lsls r5, r5, #4\n"
    "    add r5, sp\n"
    "    ldr r4, [r5]\n"
    "    adds r4, #1\n"
    "    str r4, [r5]\n"
    "    cmp r4, #6\n"
    "    bhs .L080197BE\n"
    "    b .L0801967A\n"
    ".L080197BE:\n"
    "    movs r0, #0xcc\n"
    "    lsls r0, r0, #1\n"
    "    add r0, sb\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0x64\n"
    "    blo .L080197CC\n"
    "    movs r5, #0\n"
    ".L080197CC:\n"
    "    lsls r0, r5, #2\n"
    "    ldr r1, .L080197F4 @ =0x00000C98\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    adds r6, r1, r0\n"
    "    ldr r2, .L080197F8 @ =0x00000CC4\n"
    "    add r2, sp\n"
    "    ldr r7, [r2]\n"
    "    adds r4, r6, #0\n"
    "    add r0, sp, #0x14\n"
    "    ldrb r0, [r0]\n"
    "    movs r3, #0xc7\n"
    "    lsls r3, r3, #4\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    cmp r0, r3\n"
    "    blo .L080197FC\n"
    "    subs r0, r4, r1\n"
    "    b .L08019842\n"
    "    .align 2, 0\n"
    ".L080197F4: .word 0x00000C98\n"
    ".L080197F8: .word 0x00000CC4\n"
    ".L080197FC:\n"
    "    ldr r0, .L08019970 @ =0x00000C74\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    cmp r4, r0\n"
    "    beq .L0801981A\n"
    "    ldr r3, [r4]\n"
    "    cmp r3, #0\n"
    "    beq .L0801981A\n"
    "    ldr r0, [r3, #0x14]\n"
    "    ldr r1, .L08019974 @ =0x00000C28\n"
    "    add r1, sp\n"
    "    ldr r2, [r0, #0x1c]\n"
    "    adds r0, r3, #0\n"
    "    bl _call_via_r2\n"
    ".L0801981A:\n"
    "    adds r4, #4\n"
    "    cmp r4, r7\n"
    "    bne .L08019826\n"
    "    ldr r1, .L08019978 @ =0x00000C98\n"
    "    add r1, sp\n"
    "    ldr r4, [r1]\n"
    ".L08019826:\n"
    "    cmp r4, r6\n"
    "    beq .L08019844\n"
    "    add r0, sp, #0x14\n"
    "    ldrb r0, [r0]\n"
    "    movs r2, #0xc7\n"
    "    lsls r2, r2, #4\n"
    "    add r2, sp\n"
    "    ldr r2, [r2]\n"
    "    cmp r0, r2\n"
    "    blo .L080197FC\n"
    "    ldr r3, .L08019978 @ =0x00000C98\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    subs r0, r4, r3\n"
    ".L08019842:\n"
    "    asrs r5, r0, #2\n"
    ".L08019844:\n"
    "    movs r0, #0xcc\n"
    "    lsls r0, r0, #1\n"
    "    add r0, sb\n"
    "    str r5, [r0]\n"
    "    ldr r4, .L0801997C @ =0x00000C6C\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r1, [r4, #8]\n"
    "    add r0, sp, #0x14\n"
    "    bl WriteSprites__21WorldSpriteDrawBufferR25HardwareSpriteBufferState\n"
    "    ldr r5, .L08019980 @ =0x00000CC8\n"
    "    add r5, sp\n"
    "    ldr r0, [r5]\n"
    "    add r6, sp, #0x18\n"
    "    cmp r6, r0\n"
    "    beq .L08019870\n"
    "    adds r1, r6, #0\n"
    ".L08019868:\n"
    "    ldr r2, .L08019984 @ =0xFFFFFDFC\n"
    "    adds r0, r0, r2\n"
    "    cmp r1, r0\n"
    "    bne .L08019868\n"
    ".L08019870:\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3, #4]\n"
    "    ldr r0, [r0, #4]\n"
    "    bl GetMapData\n"
    "    adds r0, #0x24 @ MapData::environment\n"
    "    ldrb r1, [r0]\n"
    "    movs r0, #1\n"
    "    movs r4, #0xce\n"
    "    lsls r4, r4, #1\n"
    "    add r4, sb\n"
    "    ldr r5, .L08019988 @ =0x00000C9C\n"
    "    add r5, sp\n"
    "    str r4, [r5]\n"
    "    ldr r6, .L0801997C @ =0x00000C6C\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    ldr r7, [r6]\n"
    "    adds r2, r1, #0\n"
    "    eors r2, r0\n"
    "    movs r3, #0xca\n"
    "    lsls r3, r3, #4\n"
    "    add r3, sp\n"
    "    str r2, [r3]\n"
    "    movs r4, #0\n"
    "    ldr r5, .L0801998C @ =0x00000CA4\n"
    "    add r5, sp\n"
    "    str r4, [r5]\n"
    "    ldr r6, .L08019990 @ =0x00000CBC\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    ldrb r6, [r6]\n"
    "    ldr r0, .L08019994 @ =0x00000CA8\n"
    "    add r0, sp\n"
    "    str r6, [r0]\n"
    "    cmp r4, r6\n"
    "    blo .L080198BC\n"
    "    b .L08019B10\n"
    ".L080198BC:\n"
    "    ldr r1, .L08019988 @ =0x00000C9C\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    ldr r2, .L08019998 @ =0x00000B78\n"
    "    adds r0, r1, r2\n"
    "    ldr r2, .L0801998C @ =0x00000CA4\n"
    "    add r2, sp\n"
    "    ldr r2, [r2]\n"
    "    lsls r1, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r0, r1\n"
    "    mov sl, r0\n"
    "    ldrb r0, [r0, #9]\n"
    "    lsrs r0, r0, #7\n"
    "    adds r2, #1\n"
    "    ldr r4, .L0801999C @ =0x00000CB4\n"
    "    add r4, sp\n"
    "    str r2, [r4]\n"
    "    cmp r0, #0\n"
    "    beq .L080198E8\n"
    "    b .L08019AF8\n"
    ".L080198E8:\n"
    "    mov r5, sl\n"
    "    movs r1, #9\n"
    "    ldrsb r1, [r5, r1]\n"
    "    ldr r6, .L08019988 @ =0x00000C9C\n"
    "    add r6, sp\n"
    "    ldr r2, [r6]\n"
    "    adds r2, #0x20\n"
    "    lsls r0, r1, #5\n"
    "    adds r0, r0, r1\n"
    "    lsls r0, r0, #2\n"
    "    adds r2, r2, r0\n"
    "    mov r8, r2\n"
    "    mov r4, r8\n"
    "    adds r4, #0x82\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L08019912\n"
    "    ldrb r0, [r5, #0xa]\n"
    "    cmp r0, #0\n"
    "    beq .L08019912\n"
    "    b .L08019AF8\n"
    ".L08019912:\n"
    "    mov r1, r8\n"
    "    adds r1, #0x60\n"
    "    movs r0, #0xca\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .L08019924\n"
    "    mov r1, r8\n"
    ".L08019924:\n"
    "    mov r3, sl\n"
    "    ldrb r2, [r3, #8]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r5, .L080199A0 @ =OBJ_PLTT\n"
    "    adds r2, r2, r5\n"
    "    add r0, sp, #0x14\n"
    "    movs r3, #0x20\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    mov r6, sp\n"
    "    adds r6, #0x14\n"
    "    ldr r0, .L080199A4 @ =0x00000CAC\n"
    "    add r0, sp\n"
    "    str r6, [r0]\n"
    "    ldr r1, [r7, #4]\n"
    "    ldr r0, [r7, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L080199A8\n"
    "    cmp r1, #0\n"
    "    beq .L08019958\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #0x14\n"
    "    ldm r1!, {r2, r3, r5}\n"
    "    stm r0!, {r2, r3, r5}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L08019958:\n"
    "    ldr r0, [r7, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r7, #4]\n"
    "    mov r8, r4\n"
    "    ldr r0, .L0801998C @ =0x00000CA4\n"
    "    add r0, sp\n"
    "    ldr r6, [r0]\n"
    "    adds r6, #1\n"
    "    ldr r0, .L0801999C @ =0x00000CB4\n"
    "    add r0, sp\n"
    "    str r6, [r0]\n"
    "    b .L08019ADE\n"
    "    .align 2, 0\n"
    ".L08019970: .word 0x00000C74\n"
    ".L08019974: .word 0x00000C28\n"
    ".L08019978: .word 0x00000C98\n"
    ".L0801997C: .word 0x00000C6C\n"
    ".L08019980: .word 0x00000CC8\n"
    ".L08019984: .word 0xFFFFFDFC\n"
    ".L08019988: .word 0x00000C9C\n"
    ".L0801998C: .word 0x00000CA4\n"
    ".L08019990: .word 0x00000CBC\n"
    ".L08019994: .word 0x00000CA8\n"
    ".L08019998: .word 0x00000B78\n"
    ".L0801999C: .word 0x00000CB4\n"
    ".L080199A0: .word OBJ_PLTT\n"
    ".L080199A4: .word 0x00000CAC\n"
    ".L080199A8:\n"
    "    ldr r2, .L080199EC @ =0x00000CDC\n"
    "    add r2, sp\n"
    "    str r1, [r2]\n"
    "    movs r0, #1\n"
    "    ldr r2, .L080199F0 @ =0x00000C68\n"
    "    add r2, sp\n"
    "    str r0, [r2]\n"
    "    ldr r0, [r7]\n"
    "    subs r0, r1, r0\n"
    "    asrs r4, r0, #4\n"
    "    ldr r0, .L080199F4 @ =0x00000C64\n"
    "    add r0, sp\n"
    "    str r4, [r0]\n"
    "    ldr r1, [r2]\n"
    "    cmp r4, r1\n"
    "    bhs .L080199CA\n"
    "    adds r0, r2, #0\n"
    ".L080199CA:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L080199FC\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    ldr r5, .L080199F8 @ =0x00000CB8\n"
    "    add r5, sp\n"
    "    str r4, [r5]\n"
    "    cmp r0, #0\n"
    "    bne .L08019A04\n"
    "    adds r0, r4, #0\n"
    "    bl RetryMemoryAllocation\n"
    "    b .L08019A04\n"
    "    .align 2, 0\n"
    ".L080199EC: .word 0x00000CDC\n"
    ".L080199F0: .word 0x00000C68\n"
    ".L080199F4: .word 0x00000C64\n"
    ".L080199F8: .word 0x00000CB8\n"
    ".L080199FC:\n"
    "    movs r0, #0\n"
    "    ldr r6, .L08019A70 @ =0x00000CB8\n"
    "    add r6, sp\n"
    "    str r0, [r6]\n"
    ".L08019A04:\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, .L08019A74 @ =0x00000CD8\n"
    "    add r0, sp\n"
    "    str r5, [r0]\n"
    "    ldr r2, [r7]\n"
    "    adds r3, r5, #0\n"
    "    movs r1, #0x82\n"
    "    add r8, r1\n"
    "    ldr r5, .L08019A78 @ =0x00000CA4\n"
    "    add r5, sp\n"
    "    ldr r4, [r5]\n"
    "    adds r4, #1\n"
    "    ldr r5, .L08019A7C @ =0x00000CB4\n"
    "    add r5, sp\n"
    "    str r4, [r5]\n"
    "    ldr r6, .L08019A80 @ =0x00000CDC\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    cmp r2, r6\n"
    "    beq .L08019A4A\n"
    ".L08019A2C:\n"
    "    cmp r3, #0\n"
    "    beq .L08019A3C\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L08019A3C:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, .L08019A80 @ =0x00000CDC\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    cmp r2, r0\n"
    "    bne .L08019A2C\n"
    ".L08019A4A:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, .L08019A84 @ =0x00000C68\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .L08019A8C\n"
    "    cmp r5, #0\n"
    "    beq .L08019A6A\n"
    "    adds r0, r5, #0\n"
    "    ldr r2, .L08019A88 @ =0x00000CAC\n"
    "    add r2, sp\n"
    "    ldr r1, [r2]\n"
    "    ldm r1!, {r3, r4, r6}\n"
    "    stm r0!, {r3, r4, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L08019A6A:\n"
    "    adds r5, #0x10\n"
    "    b .L08019AB2\n"
    "    .align 2, 0\n"
    ".L08019A70: .word 0x00000CB8\n"
    ".L08019A74: .word 0x00000CD8\n"
    ".L08019A78: .word 0x00000CA4\n"
    ".L08019A7C: .word 0x00000CB4\n"
    ".L08019A80: .word 0x00000CDC\n"
    ".L08019A84: .word 0x00000C68\n"
    ".L08019A88: .word 0x00000CAC\n"
    ".L08019A8C:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L08019AB0\n"
    ".L08019A94:\n"
    "    cmp r2, #0\n"
    "    beq .L08019AA8\n"
    "    adds r0, r2, #0\n"
    "    ldr r4, .L08019B6C @ =0x00000CAC\n"
    "    add r4, sp\n"
    "    ldr r1, [r4]\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L08019AA8:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L08019A94\n"
    ".L08019AB0:\n"
    "    adds r5, r2, #0\n"
    ".L08019AB2:\n"
    "    ldr r2, [r7, #4]\n"
    "    ldr r0, [r7]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .L08019AC2\n"
    ".L08019ABC:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .L08019ABC\n"
    ".L08019AC2:\n"
    "    cmp r0, #0\n"
    "    beq .L08019ACA\n"
    "    bl free\n"
    ".L08019ACA:\n"
    "    ldr r6, .L08019B70 @ =0x00000CB8\n"
    "    add r6, sp\n"
    "    ldr r6, [r6]\n"
    "    ldr r1, .L08019B74 @ =0x00000CD8\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    adds r0, r6, r1\n"
    "    str r1, [r7]\n"
    "    str r5, [r7, #4]\n"
    "    str r0, [r7, #0xc]\n"
    ".L08019ADE:\n"
    "    movs r0, #0\n"
    "    mov r3, r8\n"
    "    strb r0, [r3]\n"
    "    mov r4, sl\n"
    "    ldrb r0, [r4, #0xa]\n"
    "    cmp r0, #0\n"
    "    bne .L08019AF8\n"
    "    ldrb r0, [r4, #9]\n"
    "    lsrs r0, r0, #7\n"
    "    cmp r0, #0\n"
    "    bne .L08019AF8\n"
    "    movs r0, #1\n"
    "    strb r0, [r4, #0xa]\n"
    ".L08019AF8:\n"
    "    ldr r5, .L08019B78 @ =0x00000CB4\n"
    "    add r5, sp\n"
    "    ldr r5, [r5]\n"
    "    ldr r6, .L08019B7C @ =0x00000CA4\n"
    "    add r6, sp\n"
    "    str r5, [r6]\n"
    "    ldr r0, .L08019B80 @ =0x00000CA8\n"
    "    add r0, sp\n"
    "    ldr r6, [r0]\n"
    "    cmp r5, r6\n"
    "    bhs .L08019B10\n"
    "    b .L080198BC\n"
    ".L08019B10:\n"
    "    movs r1, #0xce\n"
    "    lsls r1, r1, #1\n"
    "    add r1, sb\n"
    "    ldr r3, .L08019B84 @ =0x00000CBC\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    ldrb r2, [r3]\n"
    "    movs r4, #0xcc\n"
    "    lsls r4, r4, #4\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldrb r4, [r4]\n"
    "    cmp r2, r4\n"
    "    bhs .L08019B56\n"
    "    movs r5, #0xff\n"
    "    lsls r0, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    lsls r0, r0, #2\n"
    "    ldr r6, .L08019B88 @ =0x00000B81\n"
    "    adds r0, r0, r6\n"
    "    adds r3, r0, r1\n"
    "    ldr r1, .L08019B8C @ =0x00000DB1\n"
    "    add r1, sb\n"
    ".L08019B3E:\n"
    "    ldrb r4, [r3]\n"
    "    lsrs r0, r4, #7\n"
    "    cmp r0, #0\n"
    "    bne .L08019B4C\n"
    "    adds r0, r4, #0\n"
    "    orrs r0, r5\n"
    "    strb r0, [r3]\n"
    ".L08019B4C:\n"
    "    adds r3, #0xc\n"
    "    adds r2, #1\n"
    "    ldrb r0, [r1]\n"
    "    cmp r2, r0\n"
    "    blo .L08019B3E\n"
    ".L08019B56:\n"
    "    movs r3, #0xce\n"
    "    lsls r3, r3, #4\n"
    "    add sp, r3\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".L08019B6C: .word 0x00000CAC\n"
    ".L08019B70: .word 0x00000CB8\n"
    ".L08019B74: .word 0x00000CD8\n"
    ".L08019B78: .word 0x00000CB4\n"
    ".L08019B7C: .word 0x00000CA4\n"
    ".L08019B80: .word 0x00000CA8\n"
    ".L08019B84: .word 0x00000CBC\n"
    ".L08019B88: .word 0x00000B81\n"
    ".L08019B8C: .word 0x00000DB1\n"
);


void GameSceneWorld::RefreshMapTimeOfDayPalette()
{
    GameSceneWorld & world = *this;
    world.data.map.value->RefreshAppearance(world.time_of_day_period,
        world.time_palette_blend, 30 - world.time_palette_blend);
    if (GetMapData(world.data.map.value->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES) {
        GameCalendar const & calendar = *world.calendar;
        UpdateWorldTimeOfDayPalettes(world, calendar.time.clock_hour,
            calendar.time.clock_minute, 1);
    }
}

asm_unified(
    ".text\n"
    "thumb_func_start ChangeMap__14GameSceneWorldRC8Locationb\n"
    "ChangeMap__14GameSceneWorldRC8Locationb:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x24\n"
    "    adds r7, r0, #0\n"
    "    mov r8, r1\n"
    "    lsls r2, r2, #0x18\n"
    "    lsrs r2, r2, #0x18\n"
    "    str r2, [sp, #0xc]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #8\n"
    "    movs r0, #0xcc\n"
    "    lsls r0, r0, #1\n"
    "    adds r5, r7, r0\n"
    "    cmp r4, r5\n"
    "    beq .L08019C26\n"
    ".L08019C10:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0\n"
    "    beq .L08019C20\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    ".L08019C20:\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .L08019C10\n"
    ".L08019C26:\n"
    "    ldr r0, .L08019DF8 @ =gCurrentGameSceneScriptController\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .L08019DFC @ =0x000004DC\n"
    "    adds r1, r1, r0\n"
    "    mov sl, r1\n"
    "    movs r5, #0\n"
    "    adds r2, r7, #0\n"
    "    adds r2, #8\n"
    "    str r2, [sp, #0x18]\n"
    "    movs r3, #0xcc\n"
    "    lsls r3, r3, #1\n"
    "    adds r3, r7, r3\n"
    "    str r3, [sp, #0x1c]\n"
    "    ldr r0, .L08019E00 @ =0x0000107C\n"
    "    adds r0, r0, r7\n"
    "    mov sb, r0\n"
    "    movs r6, #0\n"
    "    ldr r1, .L08019E04 @ =0x000010B0\n"
    "    adds r4, r7, r1\n"
    ".L08019C4C:\n"
    "    ldr r1, [r4]\n"
    "    cmp r6, r1\n"
    "    beq .L08019C62\n"
    "    cmp r1, #0\n"
    "    beq .L08019C62\n"
    "    ldr r0, [r1, #0x24]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".L08019C62:\n"
    "    stm r4!, {r6}\n"
    "    adds r5, #1\n"
    "    cmp r5, #6\n"
    "    blo .L08019C4C\n"
    "    mov r2, r8\n"
    "    ldrh r0, [r2]\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x16\n"
    "    cmp r0, #2\n"
    "    beq .L08019C92\n"
    "    ldr r2, [r7, #4]\n"
    "    ldr r0, [r2]\n"
    "    cmp r0, #2\n"
    "    bne .L08019C92\n"
    "    ldr r3, .L08019E08 @ =0x00001050\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .L08019C92\n"
    "    ldr r0, [r2, #0x2c]\n"
    "    movs r2, #0xb0\n"
    "    lsls r2, r2, #8\n"
    "    bl CopyHardwareDma3\n"
    ".L08019C92:\n"
    "    ldr r0, [r7, #4]\n"
    "    ldr r2, .L08019E0C @ =0x00001048\n"
    "    adds r1, r7, r2\n"
    "    ldr r2, [r1]\n"
    "    ldr r3, .L08019E10 @ =0x0000104C\n"
    "    adds r1, r7, r3\n"
    "    ldrb r3, [r1]\n"
    "    movs r1, #0x1e\n"
    "    subs r1, r1, r3\n"
    "    str r1, [sp]\n"
    "    mov r1, r8\n"
    "    bl SetLocation__17GameSceneWorldMapRC8LocationiUiUi\n"
    "    ldr r0, .L08019E14 @ =0x00001024\n"
    "    adds r4, r7, r0\n"
    "    movs r5, #0\n"
    "    ldr r0, [r4]\n"
    "    cmp r5, r0\n"
    "    beq .L08019CC2\n"
    "    cmp r0, #0\n"
    "    beq .L08019CC2\n"
    "    movs r1, #3\n"
    "    bl _._22EntityAuxiliarySprites\n"
    ".L08019CC2:\n"
    "    str r5, [r4]\n"
    "    mov r4, sb\n"
    "    movs r5, #0\n"
    "    ldr r0, [r4]\n"
    "    cmp r5, r0\n"
    "    beq .L08019CD8\n"
    "    cmp r0, #0\n"
    "    beq .L08019CD8\n"
    "    movs r1, #3\n"
    "    bl _._22GameSceneWeatherEffect\n"
    ".L08019CD8:\n"
    "    str r5, [r4]\n"
    "    ldr r1, .L08019E18 @ =0x00001028\n"
    "    adds r4, r7, r1\n"
    "    movs r5, #0\n"
    "    ldr r0, [r4]\n"
    "    cmp r5, r0\n"
    "    beq .L08019CF0\n"
    "    cmp r0, #0\n"
    "    beq .L08019CF0\n"
    "    movs r1, #3\n"
    "    bl _._18WorldSpriteEffects\n"
    ".L08019CF0:\n"
    "    str r5, [r4]\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x10]\n"
    "    mov r3, sl\n"
    "    str r3, [sp, #0x20]\n"
    ".L08019CFA:\n"
    "    ldr r1, [sp, #0x20]\n"
    "    ldrb r0, [r1]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    str r0, [sp, #0x14]\n"
    "    cmp r0, #1\n"
    "    bne .L08019D98\n"
    "    ldrh r4, [r1, #2]\n"
    "    lsls r4, r4, #0x16\n"
    "    lsrs r4, r4, #0x16\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    cmp r4, r0\n"
    "    bne .L08019D98\n"
    "    ldr r2, .L08019E04 @ =0x000010B0\n"
    "    adds r2, r2, r7\n"
    "    mov sb, r2\n"
    "    ldr r3, [sp, #0x10]\n"
    "    lsls r0, r3, #2\n"
    "    add sb, r0\n"
    "    movs r0, #0x4c\n"
    "    bl __builtin_new\n"
    "    adds r6, r0, #0\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0, #0x64]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    ldrh r0, [r0, #8]\n"
    "    mov sl, r0\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r7, #0\n"
    "    movs r2, #2\n"
    "    movs r3, #0x1b\n"
    "    bl __19GameSceneSpriteBaseP14GameObjectBaseUii\n"
    "    ldr r0, .L08019E1C @ =__vt_20GameSceneGroupSprite\n"
    "    str r0, [r6, #0x24]\n"
    "    movs r1, #0x28\n"
    "    adds r1, r1, r6\n"
    "    mov r8, r1\n"
    "    ldr r4, [r5]\n"
    "    add r0, sp, #4\n"
    "    ldr r3, [r4, #0xc]\n"
    "    adds r1, r5, #0\n"
    "    mov r2, sl\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #4]\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, r8\n"
    "    ldr r3, [r4, #0x10]\n"
    "    adds r1, r5, #0\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x48\n"
    "    mov r2, sp\n"
    "    ldrb r2, [r2, #0x14]\n"
    "    strb r2, [r0]\n"
    "    mov r4, sb\n"
    "    ldr r1, [r4]\n"
    "    cmp r6, r1\n"
    "    beq .L08019D96\n"
    "    cmp r1, #0\n"
    "    beq .L08019D96\n"
    "    ldr r0, [r1, #0x24]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".L08019D96:\n"
    "    str r6, [r4]\n"
    ".L08019D98:\n"
    "    ldr r3, [sp, #0x20]\n"
    "    adds r3, #0xc\n"
    "    str r3, [sp, #0x20]\n"
    "    ldr r0, [sp, #0x10]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x10]\n"
    "    cmp r0, #6\n"
    "    blo .L08019CFA\n"
    "    movs r0, #0xa0\n"
    "    bl __builtin_new\n"
    "    adds r1, r7, #0\n"
    "    bl __22EntityAuxiliarySpritesP10GameObject\n"
    "    ldr r1, .L08019E14 @ =0x00001024\n"
    "    adds r5, r7, r1\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, [r5]\n"
    "    cmp r4, r0\n"
    "    beq .L08019DCA\n"
    "    cmp r0, #0\n"
    "    beq .L08019DCA\n"
    "    movs r1, #3\n"
    "    bl _._22EntityAuxiliarySprites\n"
    ".L08019DCA:\n"
    "    str r4, [r5]\n"
    "    ldr r0, [r7, #4]\n"
    "    ldr r0, [r0, #4]\n"
    "    bl GetMapData\n"
    "    adds r0, #0x24 @ MapData::environment\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .L08019E52\n"
    "    ldr r0, [r7, #4]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, .L08019E20 @ =0x00001038\n"
    "    adds r0, r7, r2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #8\n"
    "    cmp r1, #0x2e\n"
    "    beq .L08019E2C\n"
    "    cmp r1, #0x2e\n"
    "    ble .L08019E24\n"
    "    cmp r1, #0x2f\n"
    "    beq .L08019E30\n"
    "    b .L08019E34\n"
    "    .align 2, 0\n"
    ".L08019DF8: .word gCurrentGameSceneScriptController\n"
    ".L08019DFC: .word 0x000004DC\n"
    ".L08019E00: .word 0x0000107C\n"
    ".L08019E04: .word 0x000010B0\n"
    ".L08019E08: .word 0x00001050\n"
    ".L08019E0C: .word 0x00001048\n"
    ".L08019E10: .word 0x0000104C\n"
    ".L08019E14: .word 0x00001024\n"
    ".L08019E18: .word 0x00001028\n"
    ".L08019E1C: .word __vt_20GameSceneGroupSprite\n"
    ".L08019E20: .word 0x00001038\n"
    ".L08019E24:\n"
    "    cmp r1, #0x2c\n"
    "    blt .L08019E34\n"
    "    movs r0, #0\n"
    "    b .L08019E36\n"
    ".L08019E2C:\n"
    "    movs r0, #1\n"
    "    b .L08019E36\n"
    ".L08019E30:\n"
    "    movs r0, #2\n"
    "    b .L08019E36\n"
    ".L08019E34:\n"
    "    ldr r0, [r0]\n"
    ".L08019E36:\n"
    "    cmp r0, #1\n"
    "    beq .L08019E40\n"
    "    cmp r0, #2\n"
    "    beq .L08019E4A\n"
    "    b .L08019E52\n"
    ".L08019E40:\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #1\n"
    "    bl SetWorldWeatherEffect\n"
    "    b .L08019E52\n"
    ".L08019E4A:\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #0\n"
    "    bl SetWorldWeatherEffect\n"
    ".L08019E52:\n"
    "    movs r0, #4\n"
    "    bl __builtin_new\n"
    "    ldr r1, [r7, #4]\n"
    "    ldr r2, [r1, #4]\n"
    "    adds r1, r7, #0\n"
    "    bl __18WorldSpriteEffectsP10GameObjecti\n"
    "    ldr r3, .L08019F28 @ =0x00001028\n"
    "    adds r5, r7, r3\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, [r5]\n"
    "    cmp r4, r0\n"
    "    beq .L08019E78\n"
    "    cmp r0, #0\n"
    "    beq .L08019E78\n"
    "    movs r1, #3\n"
    "    bl _._18WorldSpriteEffects\n"
    ".L08019E78:\n"
    "    str r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    bl RefreshWorldFireplaceSprite\n"
    "    adds r0, r7, #0\n"
    "    bl RefreshWorldVase\n"
    "    adds r0, r7, #0\n"
    "    bl RefreshWorldBeachHouseSprite\n"
    "    adds r0, r7, #0\n"
    "    bl RefreshWorldHillSeasonalSprites\n"
    "    adds r0, r7, #0\n"
    "    bl RefreshWorldWinterAndFireplaceSprites\n"
    "    adds r0, r7, #0\n"
    "    bl RepositionBlockedFarmHouseEntities\n"
    "    ldr r4, [sp, #0x18]\n"
    "    ldr r5, [sp, #0x1c]\n"
    "    cmp r4, r5\n"
    "    beq .L08019EBC\n"
    ".L08019EA6:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0\n"
    "    beq .L08019EB6\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x10]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    ".L08019EB6:\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .L08019EA6\n"
    ".L08019EBC:\n"
    "    ldr r0, [sp, #0xc]\n"
    "    cmp r0, #0\n"
    "    beq .L08019EEC\n"
    "    ldr r1, .L08019F2C @ =0x00001038\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .L08019F30 @ =0x0000214C\n"
    "    adds r0, r0, r2\n"
    "    bl HasRegisteredEvents__C14GameEventState\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .L08019EE6\n"
    "    ldr r3, .L08019F34 @ =0x00001054\n"
    "    adds r0, r7, r3\n"
    "    ldr r0, [r0]\n"
    "    bl IsBackgroundMusicActive__9GameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .L08019EEC\n"
    ".L08019EE6:\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateWorldBackgroundAudio\n"
    ".L08019EEC:\n"
    "    ldr r0, [r7, #4]\n"
    "    ldr r0, [r0, #4]\n"
    "    bl GetMapData\n"
    "    adds r0, #0x24 @ MapData::environment\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .L08019F16\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #5\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, [r0]\n"
    "    lsls r1, r2, #0xb\n"
    "    lsrs r1, r1, #0x1b\n"
    "    lsls r2, r2, #5\n"
    "    lsrs r2, r2, #0x1a\n"
    "    adds r0, r7, #0\n"
    "    movs r3, #1\n"
    "    bl UpdateWorldTimeOfDayPalettes\n"
    ".L08019F16:\n"
    "    add sp, #0x24\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".L08019F28: .word 0x00001028\n"
    ".L08019F2C: .word 0x00001038\n"
    ".L08019F30: .word 0x0000214C\n"
    ".L08019F34: .word 0x00001054\n"
);


bool GameSceneWorld::CanLeaveFootprints(Location const & location)
{
    GameSceneWorld & world = *this;
    if (GetMapData(world.data.map.value->map_data_id)->environment != MAP_ENVIRONMENT_OUTDOOR_RULES
        || (GetCalendarEffectiveSeason(world.save->clock.calendar) != SEASON_WINTER
            && !CanLeaveBeachFootprints(world.data.map.value, location)))
        return false;
    return true;
}

i32 GameSceneWorld::GetMapPixelWidth(u32 map)
{
    GameSceneWorld & world = *this;
    u32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    u32 house = world.save->farm.farm_house.GetUpgradeLevel();
    u32 coop = world.save->farm.coop.GetUpgradeLevel();
    u32 barn = world.save->farm.barn.GetUpgradeLevel();
    u32 data_id = SelectMapDataId(map, season, house, coop, barn);
    return GetMapData(data_id)->width * 8;
}

i32 GameSceneWorld::GetMapPixelHeight(u32 map)
{
    GameSceneWorld & world = *this;
    u32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    u32 house = world.save->farm.farm_house.GetUpgradeLevel();
    u32 coop = world.save->farm.coop.GetUpgradeLevel();
    u32 barn = world.save->farm.barn.GetUpgradeLevel();
    u32 data_id = SelectMapDataId(map, season, house, coop, barn);
    return GetMapData(data_id)->height * 8;
}

MapTerrainView GameSceneWorld::GetMapTerrain(u32 map_id)
{
    if (map_id > MAP_LAKE_MINE_FLOOR_255)
        return MapTerrainView(nullptr, 0, 0);
    GameSceneWorldMap * current = this->data.map.value;
    u32 current_map = current->map;
    if (map_id == MAP_FARM && current_map != MAP_FARM)
        return MapTerrainView(this->farm_tile_attributes, 128, 88);

    u32 data_id;
    if (current_map == map_id) {
        data_id = current->map_data_id;
    } else {
        u32 season = GetCalendarEffectiveSeason(this->save->clock.calendar);
        u32 house = this->save->farm.farm_house.GetUpgradeLevel();
        u32 coop = this->save->farm.coop.GetUpgradeLevel();
        u32 barn = this->save->farm.barn.GetUpgradeLevel();
        data_id = SelectMapDataId(map_id, season, house, coop, barn);
    }
    MapData const * data = GetMapData(data_id);
    u32 width = data->width;
    u32 height = data->height;
    FieldRenderTileAttributes const * attributes;
    u8 const * indices;
    if (current_map == map_id) {
        GameSceneWorldMap * active = this->data.map.value;
        // The native branch performs this lookup even though its result is unused.
        GetMapData(active->map_data_id);
        indices = nullptr;
        attributes = active->tile_attributes;
    } else {
        indices = data->GetTerrainIndices();
        attributes = data->terrain_attributes;
    }
    return MapTerrainView(attributes, indices, width, height);
}

asm_unified(
    ".text\n"
    "thumb_func_start UpdateWorldTimeOfDayPalettes\n"
    "UpdateWorldTimeOfDayPalettes:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0xc4\n"
    "    str r0, [sp, #0x90]\n"
    "    adds r4, r1, #0\n"
    "    adds r7, r2, #0\n"
    "    lsls r3, r3, #0x18\n"
    "    lsrs r6, r3, #0x18\n"
    "    bl GetWorldTimeOfDayPeriod\n"
    "    adds r1, r0, #0\n"
    "    ldr r0, [sp, #0x90]\n"
    "    ldr r3, .L0801A198 @ =0x00001048\n"
    "    adds r2, r0, r3\n"
    "    ldr r0, [r2]\n"
    "    cmp r0, r1\n"
    "    bne .L0801A172\n"
    "    lsls r0, r4, #0x18\n"
    "    str r0, [sp, #0xa8]\n"
    "    lsls r3, r7, #0x18\n"
    "    str r3, [sp, #0xac]\n"
    "    cmp r6, #0\n"
    "    bne .L0801A172\n"
    "    b .L0801A7B0\n"
    ".L0801A172:\n"
    "    str r1, [r2]\n"
    "    ldr r6, [sp, #0x90]\n"
    "    ldr r0, [r6, #4]\n"
    "    bl SetWorldMapTimeOfDayPalette\n"
    "    ldr r0, [r6, #4]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, .L0801A19C @ =0x00001038\n"
    "    adds r0, r6, r2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #8\n"
    "    cmp r1, #0x2e\n"
    "    beq .L0801A1A8\n"
    "    cmp r1, #0x2e\n"
    "    ble .L0801A1A0\n"
    "    cmp r1, #0x2f\n"
    "    beq .L0801A1AC\n"
    "    b .L0801A1B0\n"
    "    .align 2, 0\n"
    ".L0801A198: .word 0x00001048\n"
    ".L0801A19C: .word 0x00001038\n"
    ".L0801A1A0:\n"
    "    cmp r1, #0x2c\n"
    "    blt .L0801A1B0\n"
    "    movs r1, #0\n"
    "    b .L0801A1B2\n"
    ".L0801A1A8:\n"
    "    movs r1, #1\n"
    "    b .L0801A1B2\n"
    ".L0801A1AC:\n"
    "    movs r1, #2\n"
    "    b .L0801A1B2\n"
    ".L0801A1B0:\n"
    "    ldr r1, [r0]\n"
    ".L0801A1B2:\n"
    "    movs r6, #0xce\n"
    "    lsls r6, r6, #1\n"
    "    ldr r3, [sp, #0x90]\n"
    "    adds r6, r3, r6\n"
    "    str r6, [sp, #0x94]\n"
    "    ldr r2, .L0801A21C @ =0x00001048\n"
    "    adds r0, r3, r2\n"
    "    ldr r0, [r0]\n"
    "    str r0, [sp, #0x98]\n"
    "    str r1, [sp, #0x9c]\n"
    "    movs r3, #0\n"
    "    mov r8, r3\n"
    "    lsls r4, r4, #0x18\n"
    "    str r4, [sp, #0xa8]\n"
    "    lsls r4, r7, #0x18\n"
    "    str r4, [sp, #0xac]\n"
    ".L0801A1D2:\n"
    "    ldr r0, [sp, #0x94]\n"
    "    adds r0, #0x20\n"
    "    mov r6, r8\n"
    "    lsls r1, r6, #5\n"
    "    add r1, r8\n"
    "    lsls r1, r1, #2\n"
    "    adds r5, r0, r1\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x83\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .L0801A220\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x20\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r4, r6}\n"
    "    stm r1!, {r4, r6}\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x40\n"
    "    adds r0, r5, #0\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r4, r6}\n"
    "    stm r1!, {r4, r6}\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x82\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    add r0, r8\n"
    "    mov sb, r0\n"
    "    b .L0801A7A4\n"
    "    .align 2, 0\n"
    ".L0801A21C: .word 0x00001048\n"
    ".L0801A220:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x82\n"
    "    str r1, [sp, #0xc0]\n"
    "    movs r2, #1\n"
    "    add r2, r8\n"
    "    mov sb, r2\n"
    "    ldr r3, [sp, #0x9c]\n"
    "    cmp r3, #(.LblendClearWeatherPalette - .LweatherPaletteCases) / 4 - 1\n"
    "    bls .L0801A234\n"
    "    b .L0801A79E\n"
    ".L0801A234:\n"
    "    lsls r0, r3, #2\n"
    "    ldr r1, .L0801A240 @ =.LweatherPaletteCases\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".L0801A240: .word .LweatherPaletteCases\n"
    ".LweatherPaletteCases:\n"
    "    .word .LblendClearWeatherPalette @ WEATHER_SUNNY\n"
    "    .word .L0801A4BC @ WEATHER_RAIN\n"
    "    .word .L0801A4BC @ WEATHER_SNOW\n"
    "    .word .LblendClearWeatherPalette @ WEATHER_TYPHOON\n"
    "    .word .LblendClearWeatherPalette @ WEATHER_SNOWSTORM\n"
    ".LblendClearWeatherPalette:\n"
    "    ldr r4, [sp, #0x98]\n"
    "    cmp r4, #1\n"
    "    bne .L0801A260\n"
    "    b .L0801A3A0\n"
    ".L0801A260:\n"
    "    cmp r4, #1\n"
    "    bgt .L0801A274\n"
    "    cmp r4, #0\n"
    "    beq .L0801A330\n"
    "    adds r5, #0x82\n"
    "    str r5, [sp, #0xc0]\n"
    "    movs r6, #1\n"
    "    add r6, r8\n"
    "    mov sb, r6\n"
    "    b .L0801A79E\n"
    ".L0801A274:\n"
    "    ldr r0, [sp, #0x98]\n"
    "    cmp r0, #2\n"
    "    bne .L0801A27C\n"
    "    b .L0801A404\n"
    ".L0801A27C:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x82\n"
    "    str r1, [sp, #0xc0]\n"
    "    movs r2, #1\n"
    "    add r2, r8\n"
    "    mov sb, r2\n"
    "    cmp r0, #3\n"
    "    beq .L0801A28E\n"
    "    b .L0801A79E\n"
    ".L0801A28E:\n"
    "    add r2, sp, #0x20\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A320 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x20\n"
    "    ldr r3, .L0801A324 @ =0x00002529\n"
    "    str r3, [sp, #0x24]\n"
    "    mov r1, sp\n"
    "    adds r6, r2, #0\n"
    "    adds r7, r0, #0\n"
    "    add r4, sp, #0x28\n"
    "    mov r8, r4\n"
    "    add r4, sp, #0x2c\n"
    "    mov sl, r4\n"
    "    adds r4, r2, #0\n"
    "    cmp sp, r4\n"
    "    beq .L0801A2D2\n"
    "    adds r4, r3, #0\n"
    ".L0801A2CA:\n"
    "    strh r4, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r6\n"
    "    bne .L0801A2CA\n"
    ".L0801A2D2:\n"
    "    ldr r3, [r2]\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A328 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    movs r3, #9\n"
    "    add r2, sp, #0x28\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A320 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x20\n"
    "    mov r3, r8\n"
    "    ldr r0, .L0801A32C @ =0x00001BAA\n"
    "    str r0, [sp, #0x2c]\n"
    "    mov r0, sp\n"
    "    add r2, sp, #0x20\n"
    "    cmp sp, r2\n"
    "    bne .L0801A310\n"
    "    b .L0801A6D8\n"
    ".L0801A310:\n"
    "    mov r6, sl\n"
    "    ldr r1, [r6]\n"
    ".L0801A314:\n"
    "    strh r1, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r2\n"
    "    bne .L0801A314\n"
    "    b .L0801A6D8\n"
    "    .align 2, 0\n"
    ".L0801A320: .word 0xFFFFFC1F\n"
    ".L0801A324: .word 0x00002529\n"
    ".L0801A328: .word BlendRgb5PaletteBank\n"
    ".L0801A32C: .word 0x00001BAA\n"
    ".L0801A330:\n"
    "    add r2, sp, #0x30\n"
    "    movs r3, #9\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A394 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x20\n"
    "    ldr r0, .L0801A398 @ =0x00001BAA\n"
    "    str r0, [sp, #0x34]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    adds r7, r6, #0\n"
    "    ldr r3, .L0801A39C @ =BlendRgb5PaletteBank\n"
    "    mov ip, r3\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xc0]\n"
    "    movs r3, #1\n"
    "    add r3, r8\n"
    "    mov sb, r3\n"
    "    cmp sp, r4\n"
    "    beq .L0801A378\n"
    ".L0801A370:\n"
    "    strh r0, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .L0801A370\n"
    ".L0801A378:\n"
    "    ldr r3, [r2]\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    bl _call_via_ip\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x20\n"
    "    adds r1, r5, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    b .L0801A79E\n"
    "    .align 2, 0\n"
    ".L0801A394: .word 0xFFFFFC1F\n"
    ".L0801A398: .word 0x00001BAA\n"
    ".L0801A39C: .word BlendRgb5PaletteBank\n"
    ".L0801A3A0:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x20\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r5, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r2, sp, #0x38\n"
    "    movs r3, #3\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xd8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A400 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, #0x20\n"
    "    adds r3, r2, #0\n"
    "    movs r1, #8\n"
    "    lsls r2, r1, #5\n"
    "    movs r0, #0x20\n"
    "    orrs r2, r0\n"
    "    lsls r1, r1, #0xa\n"
    "    orrs r2, r1\n"
    "    str r2, [sp, #0x3c]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x82\n"
    "    str r6, [sp, #0xc0]\n"
    "    movs r6, #1\n"
    "    add r6, r8\n"
    "    mov sb, r6\n"
    "    cmp sp, r1\n"
    "    bne .L0801A3F4\n"
    "    b .L0801A6D8\n"
    ".L0801A3F4:\n"
    "    strh r2, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .L0801A3F4\n"
    "    b .L0801A6D8\n"
    "    .align 2, 0\n"
    ".L0801A400: .word 0xFFFFFC1F\n"
    ".L0801A404:\n"
    "    add r2, sp, #0x40\n"
    "    movs r3, #3\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xd8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A4B0 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x20\n"
    "    adds r3, r2, #0\n"
    "    movs r1, #8\n"
    "    lsls r2, r1, #5\n"
    "    movs r0, #0x20\n"
    "    orrs r2, r0\n"
    "    lsls r1, r1, #0xa\n"
    "    orrs r2, r1\n"
    "    str r2, [sp, #0x44]\n"
    "    mov r4, sp\n"
    "    add r0, sp, #0x20\n"
    "    adds r7, r6, #0\n"
    "    add r1, sp, #0x48\n"
    "    mov sl, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #0x4c\n"
    "    str r1, [sp, #0xb0]\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x82\n"
    "    str r1, [sp, #0xc0]\n"
    "    movs r1, #1\n"
    "    add r1, r8\n"
    "    mov sb, r1\n"
    "    cmp sp, r0\n"
    "    beq .L0801A460\n"
    "    adds r1, r2, #0\n"
    ".L0801A458:\n"
    "    strh r1, [r4]\n"
    "    adds r4, #2\n"
    "    cmp r4, r0\n"
    "    bne .L0801A458\n"
    ".L0801A460:\n"
    "    ldr r3, [r3]\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A4B4 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x48\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A4B0 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x20\n"
    "    mov r3, sl\n"
    "    ldr r0, .L0801A4B8 @ =0x00002529\n"
    "    str r0, [sp, #0x4c]\n"
    "    mov r0, sp\n"
    "    add r2, sp, #0x20\n"
    "    cmp sp, r2\n"
    "    bne .L0801A4A0\n"
    "    b .L0801A6D8\n"
    ".L0801A4A0:\n"
    "    ldr r6, [sp, #0xb0]\n"
    "    ldr r1, [r6]\n"
    ".L0801A4A4:\n"
    "    strh r1, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r2\n"
    "    bne .L0801A4A4\n"
    "    b .L0801A6D8\n"
    "    .align 2, 0\n"
    ".L0801A4B0: .word 0xFFFFFC1F\n"
    ".L0801A4B4: .word BlendRgb5PaletteBank\n"
    ".L0801A4B8: .word 0x00002529\n"
    ".L0801A4BC:\n"
    "    ldr r0, [sp, #0x98]\n"
    "    cmp r0, #1\n"
    "    bne .L0801A4C4\n"
    "    b .L0801A63C\n"
    ".L0801A4C4:\n"
    "    cmp r0, #1\n"
    "    bgt .L0801A4D8\n"
    "    cmp r0, #0\n"
    "    beq .L0801A590\n"
    "    adds r5, #0x82\n"
    "    str r5, [sp, #0xc0]\n"
    "    movs r1, #1\n"
    "    add r1, r8\n"
    "    mov sb, r1\n"
    "    b .L0801A79E\n"
    ".L0801A4D8:\n"
    "    ldr r2, [sp, #0x98]\n"
    "    cmp r2, #2\n"
    "    bne .L0801A4E0\n"
    "    b .L0801A6F4\n"
    ".L0801A4E0:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xc0]\n"
    "    movs r4, #1\n"
    "    add r4, r8\n"
    "    mov sb, r4\n"
    "    cmp r2, #3\n"
    "    beq .L0801A4F2\n"
    "    b .L0801A79E\n"
    ".L0801A4F2:\n"
    "    add r2, sp, #0x50\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A580 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x20\n"
    "    ldr r0, .L0801A584 @ =0x00002529\n"
    "    str r0, [sp, #0x54]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    adds r7, r6, #0\n"
    "    add r3, sp, #0x58\n"
    "    mov r8, r3\n"
    "    add r3, sp, #0x5c\n"
    "    mov sl, r3\n"
    "    cmp sp, r4\n"
    "    beq .L0801A532\n"
    ".L0801A52A:\n"
    "    strh r0, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .L0801A52A\n"
    ".L0801A532:\n"
    "    ldr r3, [r2]\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A588 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x58\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A580 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x20\n"
    "    mov r3, r8\n"
    "    ldr r0, .L0801A58C @ =0x00006A32\n"
    "    str r0, [sp, #0x5c]\n"
    "    mov r0, sp\n"
    "    add r2, sp, #0x20\n"
    "    cmp sp, r2\n"
    "    bne .L0801A572\n"
    "    b .L0801A6D8\n"
    ".L0801A572:\n"
    "    mov r6, sl\n"
    "    ldr r1, [r6]\n"
    ".L0801A576:\n"
    "    strh r1, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r2\n"
    "    bne .L0801A576\n"
    "    b .L0801A6D8\n"
    "    .align 2, 0\n"
    ".L0801A580: .word 0xFFFFFC1F\n"
    ".L0801A584: .word 0x00002529\n"
    ".L0801A588: .word BlendRgb5PaletteBank\n"
    ".L0801A58C: .word 0x00006A32\n"
    ".L0801A590:\n"
    "    add r2, sp, #0x60\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A630 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    movs r0, #0x20\n"
    "    adds r0, r0, r5\n"
    "    mov ip, r0\n"
    "    ldr r6, .L0801A634 @ =0x00006A32\n"
    "    str r6, [sp, #0x64]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    mov r7, ip\n"
    "    add r3, sp, #0x68\n"
    "    mov sl, r3\n"
    "    mov r0, sp\n"
    "    adds r0, #0x6c\n"
    "    str r0, [sp, #0xb4]\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xc0]\n"
    "    movs r0, #1\n"
    "    add r0, r8\n"
    "    mov sb, r0\n"
    "    cmp sp, r4\n"
    "    beq .L0801A5E2\n"
    "    adds r0, r6, #0\n"
    ".L0801A5DA:\n"
    "    strh r0, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .L0801A5DA\n"
    ".L0801A5E2:\n"
    "    ldr r3, [r2]\n"
    "    mov r0, ip\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A638 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x68\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A630 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x20\n"
    "    mov r3, sl\n"
    "    ldr r0, .L0801A634 @ =0x00006A32\n"
    "    str r0, [sp, #0x6c]\n"
    "    mov r0, sp\n"
    "    add r2, sp, #0x20\n"
    "    cmp sp, r2\n"
    "    beq .L0801A6D8\n"
    "    ldr r6, [sp, #0xb4]\n"
    "    ldr r1, [r6]\n"
    ".L0801A624:\n"
    "    strh r1, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r2\n"
    "    bne .L0801A624\n"
    "    b .L0801A6D8\n"
    "    .align 2, 0\n"
    ".L0801A630: .word 0xFFFFFC1F\n"
    ".L0801A634: .word 0x00006A32\n"
    ".L0801A638: .word BlendRgb5PaletteBank\n"
    ".L0801A63C:\n"
    "    add r2, sp, #0x70\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A6E8 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    movs r0, #0x20\n"
    "    adds r0, r0, r5\n"
    "    mov ip, r0\n"
    "    ldr r6, .L0801A6EC @ =0x00006A32\n"
    "    str r6, [sp, #0x74]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    mov r7, ip\n"
    "    add r3, sp, #0x78\n"
    "    mov sl, r3\n"
    "    mov r0, sp\n"
    "    adds r0, #0x7c\n"
    "    str r0, [sp, #0xb8]\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xc0]\n"
    "    movs r0, #1\n"
    "    add r0, r8\n"
    "    mov sb, r0\n"
    "    cmp sp, r4\n"
    "    beq .L0801A68E\n"
    "    adds r0, r6, #0\n"
    ".L0801A686:\n"
    "    strh r0, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .L0801A686\n"
    ".L0801A68E:\n"
    "    ldr r3, [r2]\n"
    "    mov r0, ip\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A6F0 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x78\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A6E8 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x20\n"
    "    mov r3, sl\n"
    "    ldr r0, .L0801A6EC @ =0x00006A32\n"
    "    str r0, [sp, #0x7c]\n"
    "    mov r0, sp\n"
    "    add r2, sp, #0x20\n"
    "    cmp sp, r2\n"
    "    beq .L0801A6D8\n"
    "    ldr r6, [sp, #0xb8]\n"
    "    ldr r1, [r6]\n"
    ".L0801A6D0:\n"
    "    strh r1, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r2\n"
    "    bne .L0801A6D0\n"
    ".L0801A6D8:\n"
    "    ldr r3, [r3]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A6F0 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    b .L0801A79E\n"
    "    .align 2, 0\n"
    ".L0801A6E8: .word 0xFFFFFC1F\n"
    ".L0801A6EC: .word 0x00006A32\n"
    ".L0801A6F0: .word BlendRgb5PaletteBank\n"
    ".L0801A6F4:\n"
    "    add r2, sp, #0x80\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A898 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x20\n"
    "    ldr r4, .L0801A89C @ =0x00006A32\n"
    "    add r0, sp, #0x84\n"
    "    str r4, [r0]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    adds r7, r6, #0\n"
    "    add r3, sp, #0x88\n"
    "    mov sl, r3\n"
    "    mov r3, sp\n"
    "    adds r3, #0x8c\n"
    "    str r3, [sp, #0xbc]\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xc0]\n"
    "    movs r3, #1\n"
    "    add r3, r8\n"
    "    mov sb, r3\n"
    "    cmp sp, r1\n"
    "    beq .L0801A744\n"
    ".L0801A73C:\n"
    "    strh r4, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .L0801A73C\n"
    ".L0801A744:\n"
    "    ldr r3, [r2]\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A8A0 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x88\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .L0801A898 @ =0xFFFFFC1F\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x20\n"
    "    mov r3, sl\n"
    "    ldr r0, .L0801A8A4 @ =0x00002529\n"
    "    ldr r6, [sp, #0xbc]\n"
    "    str r0, [r6]\n"
    "    mov r0, sp\n"
    "    add r2, sp, #0x20\n"
    "    add r1, sp, #0x8c\n"
    "    cmp sp, r2\n"
    "    beq .L0801A790\n"
    "    ldr r1, [r1]\n"
    ".L0801A788:\n"
    "    strh r1, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r2\n"
    "    bne .L0801A788\n"
    ".L0801A790:\n"
    "    ldr r3, [r3]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    adds r2, r5, #0\n"
    "    ldr r4, .L0801A8A0 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    ".L0801A79E:\n"
    "    movs r0, #1\n"
    "    ldr r1, [sp, #0xc0]\n"
    "    strb r0, [r1]\n"
    ".L0801A7A4:\n"
    "    mov r8, sb\n"
    "    mov r2, r8\n"
    "    cmp r2, #0x16\n"
    "    bhs .L0801A7AE\n"
    "    b .L0801A1D2\n"
    ".L0801A7AE:\n"
    "    movs r6, #1\n"
    ".L0801A7B0:\n"
    "    ldr r3, [sp, #0xa8]\n"
    "    lsrs r4, r3, #0x18\n"
    "    ldr r0, [sp, #0xac]\n"
    "    lsrs r5, r0, #0x18\n"
    "    ldr r1, [sp, #0x90]\n"
    "    ldr r2, .L0801A8A8 @ =0x00001038\n"
    "    adds r0, r1, r2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x10\n"
    "    bl GetCalendarEffectiveSeason\n"
    "    adds r2, r0, #0\n"
    "    ldr r3, [sp, #0x90]\n"
    "    ldr r1, .L0801A8AC @ =0x00001048\n"
    "    adds r0, r3, r1\n"
    "    ldr r3, [r0]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r5, #0\n"
    "    bl GetTimeOfDayTransitionValue\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r1, r0, #0x18\n"
    "    ldr r2, [sp, #0x90]\n"
    "    ldr r3, .L0801A8B0 @ =0x0000104C\n"
    "    adds r5, r2, r3\n"
    "    ldrb r0, [r5]\n"
    "    cmp r0, r1\n"
    "    bne .L0801A7EC\n"
    "    cmp r6, #0\n"
    "    beq .L0801A886\n"
    ".L0801A7EC:\n"
    "    strb r1, [r5]\n"
    "    ldr r4, [sp, #0x90]\n"
    "    ldr r0, [r4, #4]\n"
    "    ldrb r1, [r5]\n"
    "    movs r4, #0x1e\n"
    "    subs r2, r4, r1\n"
    "    bl BlendTimeOfDayPalettes__17GameSceneWorldMapUiUi\n"
    "    ldrb r1, [r5]\n"
    "    subs r4, r4, r1\n"
    "    movs r6, #0\n"
    "    mov sb, r6\n"
    "    movs r0, #0x1f\n"
    "    ands r1, r0\n"
    "    str r1, [sp, #0xa4]\n"
    "    ldr r0, [sp, #0x90]\n"
    "    ldr r1, .L0801A8B4 @ =0x0000023E\n"
    "    adds r0, r0, r1\n"
    "    mov r8, r0\n"
    "    ldr r2, [sp, #0x90]\n"
    "    movs r3, #0xfe\n"
    "    lsls r3, r3, #1\n"
    "    adds r7, r2, r3\n"
    "    movs r0, #0xee\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r2, r0\n"
    "    subs r1, #0x22\n"
    "    adds r5, r2, r1\n"
    "    movs r0, #0x1f\n"
    "    ands r4, r0\n"
    "    lsls r4, r4, #5\n"
    "    mov sl, r4\n"
    ".L0801A82C:\n"
    "    movs r2, #0x20\n"
    "    rsbs r2, r2, #0\n"
    "    adds r1, r2, #0\n"
    "    ldr r0, [sp, #0xa0]\n"
    "    ands r0, r1\n"
    "    ldr r3, [sp, #0xa4]\n"
    "    orrs r0, r3\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    ldr r1, .L0801A8B8 @ =0xFFFFFF00\n"
    "    ldr r4, [sp, #0xa0]\n"
    "    ands r4, r1\n"
    "    orrs r4, r0\n"
    "    str r4, [sp, #0xa0]\n"
    "    ldr r0, .L0801A898 @ =0xFFFFFC1F\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r1\n"
    "    mov r1, sl\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    ldr r1, .L0801A8BC @ =0xFFFF0000\n"
    "    ands r4, r1\n"
    "    orrs r4, r0\n"
    "    str r4, [sp, #0xa0]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    adds r3, r4, #0\n"
    "    ldr r4, .L0801A8A0 @ =BlendRgb5PaletteBank\n"
    "    bl _call_via_r4\n"
    "    movs r0, #1\n"
    "    mov r2, r8\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0x84\n"
    "    add r8, r3\n"
    "    adds r7, #0x84\n"
    "    adds r6, #0x84\n"
    "    adds r5, #0x84\n"
    "    add sb, r0\n"
    "    mov r4, sb\n"
    "    cmp r4, #0x16\n"
    "    blo .L0801A82C\n"
    ".L0801A886:\n"
    "    add sp, #0xc4\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".L0801A898: .word 0xFFFFFC1F\n"
    ".L0801A89C: .word 0x00006A32\n"
    ".L0801A8A0: .word BlendRgb5PaletteBank\n"
    ".L0801A8A4: .word 0x00002529\n"
    ".L0801A8A8: .word 0x00001038\n"
    ".L0801A8AC: .word 0x00001048\n"
    ".L0801A8B0: .word 0x0000104C\n"
    ".L0801A8B4: .word 0x0000023E\n"
    ".L0801A8B8: .word 0xFFFFFF00\n"
    ".L0801A8BC: .word 0xFFFF0000\n"
);


EC TimeOfDayPeriod GetWorldTimeOfDayPeriod(GameSceneWorld &, u32 hour)
{
    if (hour <= 5)
        return TIME_OF_DAY_PERIOD_NIGHT;
    else if (hour <= 11)
        return TIME_OF_DAY_PERIOD_MORNING;
    else if (hour > 17)
        return TIME_OF_DAY_PERIOD_EVENING;
    else
        return TIME_OF_DAY_PERIOD_AFTERNOON;
}

extern "C" PlayerActor * CreateWorldPlayerEntity(GameObject *, GameStateSaveImage *);

void GameSceneWorld::vfunc_38(u32 entity_id)
{
    // Slots 76-93 are native IDs not yet represented in MaryEntityId.
    // The retail object factory uses 45 for the wild dog, not the Frisbee.
    enum {
        WildDogSlot = 45, FirstEggSlot = 76, LastEggSlot = 83, AmbientSlot = 84,
        FirstSouthTownSlot = 85, LastSouthTownSlot = 87, SecondSouthTownSlot = 88,
        LastSecondSouthTownSlot = 90, YodelRanchVisitorSlot = 91, InnVisitorSlot = 92,
        EventEffectSlot = 93
    };
    AEntity ** const slots = data.entities;
    AEntity ** const slot = slots + entity_id;
    if (AEntity * old_entity = *slot) {
        delete old_entity;
        *slot = 0;
    }

    AEntity * entity = 0;

    switch (entity_id) {
        case ENTITY_PLAYER:
            entity = CreateWorldPlayerEntity(this, save);
            break;
        case ENTITY_FARM_DOG:
        {
            if (save->event_state.frisbee_tournament_player_dog_entry_selected)
                break;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HeldItem::KIND_DOG)
                break;
            entity = new DogActor(this, &save->dog, &save->ball_location);
            break;
        }
        case ENTITY_FARM_HORSE:
            if (!save->event_state.festival_horse_race_player_entry_selected &&
                !save->event_state.fall_festival_horse_race_player_entry_selected)
                if (Horse * horse = save->farm.GetHorse())
                    entity = new HorseActor(this, horse);
            break;
        case ENTITY_ANIMAL_CHICKEN_SLOT_1:
        case ENTITY_ANIMAL_CHICKEN_SLOT_2:
        case ENTITY_ANIMAL_CHICKEN_SLOT_3:
        case ENTITY_ANIMAL_CHICKEN_SLOT_4:
        case ENTITY_ANIMAL_CHICKEN_SLOT_5:
        case ENTITY_ANIMAL_CHICKEN_SLOT_6:
        case ENTITY_ANIMAL_CHICKEN_SLOT_7:
        case ENTITY_ANIMAL_CHICKEN_SLOT_8:
        {
            u32 const index = entity_id - ENTITY_ANIMAL_CHICKEN_SLOT_1;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HeldItem::KIND_CHICKEN &&
                GetHeldChickenSlot(&hand) == index)
                break;
            if (index == static_cast<u32>(save->farm.coop.GetContestAnimalIndex()))
                break;
            if (index >= save->farm.coop.GetCapacity())
                break;
            Chicken * chicken = save->farm.coop.GetChicken(index);
            if (chicken)
                entity = new ChickenActor(this, chicken);
        }
            break;
        case ENTITY_BARN_ANIMAL_SLOT_1:
        case ENTITY_BARN_ANIMAL_SLOT_2:
        case ENTITY_BARN_ANIMAL_SLOT_3:
        case ENTITY_BARN_ANIMAL_SLOT_4:
        case ENTITY_BARN_ANIMAL_SLOT_5:
        case ENTITY_BARN_ANIMAL_SLOT_6:
        case ENTITY_BARN_ANIMAL_SLOT_7:
        case ENTITY_BARN_ANIMAL_SLOT_8:
        case ENTITY_BARN_ANIMAL_SLOT_9:
        case ENTITY_BARN_ANIMAL_SLOT_10:
        case ENTITY_BARN_ANIMAL_SLOT_11:
        case ENTITY_BARN_ANIMAL_SLOT_12:
        case ENTITY_BARN_ANIMAL_SLOT_13:
        case ENTITY_BARN_ANIMAL_SLOT_14:
        case ENTITY_BARN_ANIMAL_SLOT_15:
        case ENTITY_BARN_ANIMAL_SLOT_16:
        {
            u32 const index = entity_id - ENTITY_BARN_ANIMAL_SLOT_1;
            if (index == static_cast<u32>(save->farm.barn.GetContestAnimalIndex()))
                break;
            if (index >= save->farm.barn.GetCapacity())
                break;
            if (Cow * cow = save->farm.barn.GetCow(index))
                entity = new CowActor(this, cow);
            else if (Sheep * sheep = save->farm.barn.GetSheep(index))
                entity = new SheepActor(this, sheep);
        }
            break;
        case FirstEggSlot:
        case 77:
        case 78:
        case 79:
        case 80:
        case 81:
        case 82:
        case LastEggSlot:
        {
            u32 const index = entity_id - FirstEggSlot;
            if (index < save->farm.coop.GetCapacity())
                if (Coop::Egg const * egg = save->farm.coop.GetEgg(index))
                    entity = new CoopEggEntity(this, egg->location);
        }
            break;
        case ENTITY_BALL:
        {
            if (!save->farmer.HasDogBall())
                break;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HeldItem::KIND_ARTICLE &&
                hand.GetArticle().GetId() == ITEM_ARTICLE_BALL)
                break;
            i32 missing = save->farmer.rucksack.GetFirstSlotWithArticle(ITEM_ARTICLE_BALL);
            if (missing != -1)
                break;
            if (Shelf * shelf = save->farm.farm_house.GetShelf())
                if (shelf->GetFirstSlotWith(ITEM_ARTICLE_BALL) != missing)
                    break;
            entity = new DogBallEntity(this, &save->ball_location);
            break;
        }
        case ENTITY_BASKET:
        {
            if (!save->farmer.HasShippingBasket())
                break;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HeldItem::KIND_BASKET)
                break;
            entity = new ShippingBasketEntity(this, &save->shipping_basket);
            break;
        }
        case ENTITY_STAID:
            entity = new HarvestSpriteActor(this, ENTITY_STAID - ENTITY_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_NAPPY:
            entity = new HarvestSpriteActor(this, ENTITY_NAPPY - ENTITY_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_BOLD:
            entity = new HarvestSpriteActor(this, ENTITY_BOLD - ENTITY_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_CHEF:
            entity = new HarvestSpriteActor(this, ENTITY_CHEF - ENTITY_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_AQUA:
            entity = new HarvestSpriteActor(this, ENTITY_AQUA - ENTITY_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_HOGGY:
            entity = new HarvestSpriteActor(this, ENTITY_HOGGY - ENTITY_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_TIMID:
            entity = new HarvestSpriteActor(this, ENTITY_TIMID - ENTITY_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_LILLIA:
            entity = new LilliaNpcActor(this, &save->npcs.lillia, save);
            break;
        case ENTITY_RICK:
            entity = new RickNpcActor(this, &save->npcs.rick, save);
            break;
        case ENTITY_POPURI:
            entity = new PopuriNpcActor(this, &save->npcs.popuri, save);
            break;
        case ENTITY_BARLEY:
            entity = new BarleyNpcActor(this, &save->npcs.barley, save);
            break;
        case ENTITY_MAY:
            entity = new MayNpcActor(this, &save->npcs.may, save);
            break;
        case ENTITY_SAIBARA:
            entity = new SaibaraNpcActor(this, &save->npcs.saibara, save);
            break;
        case ENTITY_GRAY:
            entity = new GrayNpcActor(this, &save->npcs.gray, save);
            break;
        case ENTITY_DUKE:
            entity = new DukeNpcActor(this, &save->npcs.duke, save);
            break;
        case ENTITY_MANNA:
            entity = new MannaNpcActor(this, &save->npcs.manna, save);
            break;
        case ENTITY_BASIL:
            entity = new BasilNpcActor(this, &save->npcs.basil, save);
            break;
        case ENTITY_ANNA:
            entity = new AnnaNpcActor(this, &save->npcs.anna, save);
            break;
        case ENTITY_MARY:
            entity = new MaryNpcActor(this, &save->npcs.mary, save);
            break;
        case ENTITY_THOMAS:
            entity = new ThomasNpcActor(this, &save->npcs.thomas, save);
            break;
        case ENTITY_HARRIS:
            entity = new HarrisNpcActor(this, &save->npcs.harris, save);
            break;
        case ENTITY_ELLEN:
            entity = new EllenNpcActor(this, &save->npcs.ellen, save);
            break;
        case ENTITY_STU:
            entity = new StuNpcActor(this, &save->npcs.stu, save);
            break;
        case ENTITY_JEFF:
            entity = new JeffNpcActor(this, &save->npcs.jeff, save);
            break;
        case ENTITY_SASHA:
            entity = new SashaNpcActor(this, &save->npcs.sasha, save);
            break;
        case ENTITY_KAREN:
            entity = new KarenNpcActor(this, &save->npcs.karen, save);
            break;
        case ENTITY_DOCTOR:
            entity = new DoctorNpcActor(this, &save->npcs.doctor, save);
            break;
        case ENTITY_ELLI:
            entity = new ElliNpcActor(this, &save->npcs.elli, save);
            break;
        case ENTITY_CARTER:
            entity = new CarterNpcActor(this, &save->npcs.carter, save);
            break;
        case ENTITY_CLIFF:
            entity = new CliffNpcActor(this, &save->npcs.cliff, save);
            break;
        case ENTITY_DOUG:
            entity = new DougNpcActor(this, &save->npcs.doug, save);
            break;
        case ENTITY_ANN:
            entity = new AnnNpcActor(this, &save->npcs.ann, save);
            break;
        case ENTITY_KAI:
            entity = new KaiNpcActor(this, &save->npcs.kai, save);
            break;
        case ENTITY_GOTZ:
            entity = new GotzNpcActor(this, &save->npcs.gotz, save);
            break;
        case ENTITY_ZACK:
            entity = new ZackNpcActor(this, &save->npcs.zack, save);
            break;
        case ENTITY_WON:
            entity = new WonNpcActor(this, &save->npcs.won, save);
            break;
        case ENTITY_GOURMET:
            entity = new GourmetNpcActor(this, &save->npcs.gourmet, save);
            break;
        case ENTITY_HARVEST_GODDESS:
            entity = new HarvestGoddessNpcActor(this, &save->npcs.harvest_goddess, save);
            break;
        case ENTITY_KAPPA:
            entity = new KappaNpcActor(this, &save->npcs.kappa, save);
            break;
        case ENTITY_VAN:
            entity = new VanNpcActor(this, &save->npcs.van, save);
            break;
        case ENTITY_LOU_OR_RUBY:
            entity = new LouOrRubyNpcActor(this, &save->npcs.lou, save);
            break;
        case ENTITY_CHILD:
            if (Child * child = save->npcs.GetChild())
                entity = new ChildNpcActor(this, child, save);
            break;
        case AmbientSlot:
            entity = CreateWorldAmbientEntity(this, &save->ambient_records);
            break;
        case WildDogSlot:
            entity = new WildDogActor(this, &save->wild_dog);
            break;
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0:
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1:
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2:
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3:
        {
            u32 const index = entity_id - ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0;
            GameSceneControllerActorRecord * records = gCurrentGameSceneScriptController->actor_records;
            entity = new ScriptVisualEffectActor(this, records + index);
        }
            break;
        case FirstSouthTownSlot:
        case 86:
        case LastSouthTownSlot:
        {
            u32 const index = entity_id - FirstSouthTownSlot;
            entity = CreateSouthTownRoamingNpc1(this, save->npcs.GetSouthTownNpcLocation1(index), index);
        }
            break;
        case SecondSouthTownSlot:
        case 89:
        case LastSecondSouthTownSlot:
        {
            u32 const index = entity_id - SecondSouthTownSlot;
            entity = CreateSouthTownRoamingNpc2(this, save->npcs.GetSouthTownNpcLocation2(index), index);
        }
            break;
        case YodelRanchVisitorSlot:
            entity = CreateYodelRanchHouseRoamingNpc(this, save->npcs.GetYodelRanchHouseNpcLocation());
            break;
        case InnVisitorSlot:
            entity = CreateInnSecondFloorRoamingNpc(this, save->npcs.GetInnSecondFloorNpcLocation());
            break;
        case EventEffectSlot:
            entity = new EntityEventEffectHost(this, &save->event_state);
            break;
    }

    if (!entity)
        return;
    AEntity ** finish = data.entities;
    std::advance(finish, entity_id);
    *finish = entity;
    entity->vfunc_10();
}


u32 GameSceneWorld::FindNearestOverlappingEntitySlot(Location const & location, Box const & bounds)
{
    u32 nearest = ARRAY_COUNT(data.entities);
    u32 id = 1;
    AEntity ** entities = data.entities;
    // Reuse the same return storage for every entity box.
    Box result;
    Box const & box = result;
    AEntity ** slot = entities;
    std::advance(slot, id);
    do {
        AEntity * entity = *slot;
        if (entity == nullptr || location.GetMap() != entity->GetMap())
            continue;
        new (&result) Box(entity->GetBox());
        if (((bounds.x1 - box.x2) & (box.x1 - bounds.x2)
            & (bounds.y1 - box.y2) & (box.y1 - bounds.y2)) >= 0)
            continue;
        if (nearest != ARRAY_COUNT(data.entities)) {
            AEntity ** previous_slot = entities;
            std::advance(previous_slot, nearest);
            AEntity * previous = *previous_slot;
            i32 previous_x = previous->GetQ16X() >> 16;
            i32 x = location.GetX();
            i32 dx = abs(previous_x - x);
            i32 previous_y = previous->GetQ16Y() >> 16;
            i32 y = location.GetY();
            i32 dy = abs(previous_y - y);
            i32 previous_distance = dx * dx + dy * dy;
            dx = abs((entity->GetQ16X() >> 16) - x);
            dy = abs((entity->GetQ16Y() >> 16) - y);
            if (previous_distance < dx * dx + dy * dy)
                continue;
        }
        nearest = id;
    } while (++slot, ++id < ARRAY_COUNT(data.entities));
    return nearest;
}


u32 GameSceneWorld::ClaimSpritePaletteResource(i32 kind)
{
    switch (kind) {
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

    u32 first = 6;
    switch (this->vfunc_14()) {
    case MAP_FARM:
        switch (kind) {
        case 9:
        case 10:
        case 11: return 6;
        case 12: return 10;
        case 13: return 11;
        case 19:
        case 21:
        case 22: return 7;
        case 20:
        case 23:
        case 25: return 8;
        case 24: return 9;
        default: first = 12;
        }
        break;
    case MAP_HARVEST_SPRITES_HUT:
        switch (kind) {
        case 19:
        case 21:
        case 22: return 6;
        case 20:
        case 23:
        case 25: return 7;
        case 24: return 8;
        default: first = 9;
        }
        break;
    case MAP_BARN:
        switch (kind) {
        case 9:
        case 10:
        case 11: return 6;
        case 12: return 10;
        case 19:
        case 21:
        case 22: return 7;
        case 20:
        case 23:
        case 25: return 8;
        case 24: return 9;
        default: first = 11;
        }
        break;
    case MAP_CHICKEN_COOP:
        switch (kind) {
        case 9:
        case 10:
        case 11: return 6;
        case 19:
        case 21:
        case 22: return 7;
        case 20:
        case 23:
        case 25: return 8;
        case 24: return 9;
        default: first = 10;
        }
        break;
    case MAP_HORSE_STABLE:
        switch (kind) {
        case 9:
        case 10:
        case 11: return 6;
        case 13: return 7;
        default: first = 8;
        }
        break;
    case MAP_FARMHOUSE:
        switch (kind) {
        case 9:
        case 10:
        case 11: return 6;
        default: first = 7;
        }
        break;
    case MAP_SOUTH_SIDE_TOWN:
        switch (kind) {
        case 9:
        case 10:
        case 11: return 6;
        case 12: return 7;
        case 31: return 8;
        default: first = 9;
        }
        break;
    case MAP_MOTHERS_HILL_SUMMIT: {
        if (kind == 29)
            return 6;
        first = 7;
        u32 wish_state = this->save->event_state.shooting_star_wish_event_state;
        if (wish_state == 1) {
            if (kind == 28)
                return 7;
            first = 8;
        }
        break;
    }
    case MAP_CHURCH:
        if (this->save->event_state.IsActiveRomanceEvent(VAR_HARVEST_GODDESS_WEDDING_AND_NICKNAME_EVENT_STATE)) {
            switch (kind) {
            case 19:
            case 21:
            case 22: return 6;
            case 20:
            case 23:
            case 25: return 7;
            case 24: return 8;
            default: first = 9;
            }
        }
        break;
    case MAP_MOTHERS_HILL_MIDDLE:
        if (kind == 30)
            return 6;
        first = 7;
        break;
    case MAP_KAI_RESTAURANT: {
        GameEventState const & events = this->save->event_state;
        u32 cafe_state = events.popuri_brings_customers_to_kais_beach_cafe_event_state;
        if (cafe_state == 1) {
            switch (kind) {
            case 19:
            case 21:
            case 22: return 6;
            case 20:
            case 23:
            case 25: return 7;
            case 24: return 8;
            default: first = 9;
            }
        }
        break;
    }
    case MAP_ROSE_SQUARE:
        if (kind == 32)
            return 6;
        first = 7;
        break;
    case MAP_MINERAL_BEACH:
    case MAP_FOREST:
    case MAP_BEHIND_CHURCH:
    case MAP_NORTH_SIDE_TOWN:
    case MAP_POULTRY_FARM_HOUSE_1F:
    case MAP_POULTRY_FARM_HOUSE_2F:
    case MAP_ZACK_HOUSE:
    case MAP_ELLEN_HOUSE:
    case MAP_SUPERMARKET:
    case MAP_SUPERMARKET_BACK_ROOM:
    case MAP_MOUNTAIN_COTTAGE:
    case MAP_MINERAL_CLINIC_1F:
    case MAP_MINERAL_CLINIC_2F:
    case MAP_INN_1F:
    case MAP_INN_BACK_ROOM:
    case MAP_INN_2F:
    case MAP_LIBRARY_1F:
    case MAP_LIBRARY_2F:
    case MAP_BASIL_HOUSE_1F:
    case MAP_BASIL_HOUSE_2F:
    case MAP_MAYOR_HOUSE:
    case MAP_AJA_WINERY_1F:
    case MAP_AJA_WINERY_2F:
    case MAP_AJA_WINERY_STORAGE_1F:
    case MAP_AJA_WINERY_STORAGE_B1F:
    case MAP_BEACH_HOUSE:
    case MAP_BLACKSMITH:
    case MAP_TOWN_COTTAGE:
    case MAP_GOTZ_HOUSE:
    case MAP_YODEL_RANCH_HOUSE_1F:
    case MAP_YODEL_RANCH_HOUSE_2F:
    case MAP_LAKE_MINE_ENTRANCE:
    case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
    case MAP_MOTHERS_HILL_SUMMIT_RAIN:
    case MAP_MOTHERS_HILL_SUMMIT_SNOW:
    case MAP_MOTHERS_HILL_SUMMIT_WINTER:
        break;
    }
    GameScenePaletteCache & cache = this->data.palette_cache;
    for (u32 index = first; index < cache.ResourceCount(); ++index) {
        GameScenePaletteResource & resource = cache.resources[index];
        if (resource.claimed == 0) {
            resource.claimed = 1;
            return index;
        }
    }
    return ARRAY_COUNT(cache.resources) - 1;
}

asm_unified(
    ".text\n"
    "    .align 2, 0\n"
    "\n"
    "    .global SetWorldSpritePaletteColors\n"
    "    .thumb_func\n"
    "SetWorldSpritePaletteColors:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0xc0\n"
    "    adds r7, r0, #0\n"
    "    mov r8, r1\n"
    "    str r2, [sp, #0x90]\n"
    "    lsls r3, r3, #0x18\n"
    "    lsrs r3, r3, #0x18\n"
    "    mov sl, r3\n"
    "    ldr r0, [r7, #4]\n"
    "    ldr r0, [r0, #4]\n"
    "    bl GetMapData\n"
    "    adds r0, #0x24 @ MapData::environment\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_game_state_2129_2\n"
    "    movs r0, #0xde\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r7, r0\n"
    "    ldr r1, [sp, #0x90]\n"
    "    lsls r0, r1, #5\n"
    "    adds r0, r0, r1\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r4, r0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    adds r1, r4, #0\n"
    "    adds r1, #0x82\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r4, #0x83\n"
    "    mov r2, sl\n"
    "    strb r2, [r4]\n"
    "    b .Lraw_game_state_2242_14\n"
    ".Lraw_game_state_2129_2:\n"
    "    ldr r0, [r7, #4]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, .Lraw_game_state_2130_12\n"
    "    adds r0, r7, r3\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #8\n"
    "    cmp r1, #0x2e\n"
    "    beq .Lraw_game_state_2131_8\n"
    "    cmp r1, #0x2e\n"
    "    ble .Lraw_game_state_2131_0\n"
    "    cmp r1, #0x2f\n"
    "    beq .Lraw_game_state_2131_12\n"
    "    b .Lraw_game_state_2132_0\n"
    ".Lraw_game_state_2130_12: .word 0x00001038\n"
    ".Lraw_game_state_2131_0:\n"
    "    cmp r1, #0x2c\n"
    "    blt .Lraw_game_state_2132_0\n"
    "    movs r3, #0\n"
    "    b .Lraw_game_state_2132_2\n"
    ".Lraw_game_state_2131_8:\n"
    "    movs r3, #1\n"
    "    b .Lraw_game_state_2132_2\n"
    ".Lraw_game_state_2131_12:\n"
    "    movs r3, #2\n"
    "    b .Lraw_game_state_2132_2\n"
    ".Lraw_game_state_2132_0:\n"
    "    ldr r3, [r0]\n"
    ".Lraw_game_state_2132_2:\n"
    "    ldr r4, .Lraw_game_state_2140_12\n"
    "    adds r0, r7, r4\n"
    "    ldrb r1, [r0]\n"
    "    movs r2, #0x1e\n"
    "    movs r5, #0xce\n"
    "    lsls r5, r5, #1\n"
    "    adds r5, r5, r7\n"
    "    mov sb, r5\n"
    "    ldr r6, .Lraw_game_state_2141_0\n"
    "    adds r0, r7, r6\n"
    "    ldr r6, [r0]\n"
    "    str r1, [sp, #0x94]\n"
    "    subs r2, r2, r1\n"
    "    str r2, [sp, #0x98]\n"
    "    movs r0, #0xde\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r7, r0\n"
    "    ldr r1, [sp, #0x90]\n"
    "    lsls r5, r1, #5\n"
    "    adds r0, r5, r1\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r4, r0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    movs r2, #0x20\n"
    "    str r3, [sp, #0xbc]\n"
    "    bl memcpy\n"
    "    adds r2, r4, #0\n"
    "    adds r2, #0x82\n"
    "    movs r0, #1\n"
    "    mov ip, r0\n"
    "    mov r1, ip\n"
    "    strb r1, [r2]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x83\n"
    "    mov r1, sl\n"
    "    strb r1, [r0]\n"
    "    mov r8, r4\n"
    "    str r5, [sp, #0xa0]\n"
    "    ldr r3, [sp, #0xbc]\n"
    "    mov r4, sl\n"
    "    cmp r4, #0\n"
    "    bne .Lraw_game_state_2141_4\n"
    "    mov r1, r8\n"
    "    adds r1, #0x20\n"
    "    mov r0, r8\n"
    "    ldm r0!, {r3, r5, r6}\n"
    "    stm r1!, {r3, r5, r6}\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    mov r1, r8\n"
    "    adds r1, #0x40\n"
    "    mov r0, r8\n"
    "    ldm r0!, {r3, r5, r6}\n"
    "    stm r1!, {r3, r5, r6}\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    mov r5, ip\n"
    "    strb r5, [r2]\n"
    "    movs r6, #0xde\n"
    "    lsls r6, r6, #1\n"
    "    adds r6, r6, r7\n"
    "    mov sl, r6\n"
    "    b .Lraw_game_state_2237_2\n"
    ".Lraw_game_state_2140_12: .word 0x0000104C\n"
    ".Lraw_game_state_2141_0: .word 0x00001048\n"
    ".Lraw_game_state_2141_4:\n"
    "    str r2, [sp, #0xb8]\n"
    "    movs r0, #0xde\n"
    "    lsls r0, r0, #1\n"
    "    adds r0, r0, r7\n"
    "    mov sl, r0\n"
    "    cmp r3, #4\n"
    "    bls .Lraw_game_state_2142_4\n"
    "    b .Lraw_game_state_2236_12\n"
    ".Lraw_game_state_2142_4:\n"
    "    lsls r0, r3, #2\n"
    "    ldr r1, .Lraw_game_state_2143_0\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_2143_0: .word .Lswitch_0801B8B0\n"
    ".Lswitch_0801B8B0: .word .Lraw_game_state_2144_8\n"
    "    .word .Lraw_game_state_2188_0\n"
    "    .word .Lraw_game_state_2188_0\n"
    "    .word .Lraw_game_state_2144_8\n"
    "    .word .Lraw_game_state_2144_8\n"
    ".Lraw_game_state_2144_8:\n"
    "    cmp r6, #1\n"
    "    bne .Lraw_game_state_2144_14\n"
    "    b .Lraw_game_state_2168_0\n"
    ".Lraw_game_state_2144_14:\n"
    "    cmp r6, #1\n"
    "    bgt .Lraw_game_state_2146_4\n"
    "    cmp r6, #0\n"
    "    beq .Lraw_game_state_2159_4\n"
    "    mov r1, r8\n"
    "    adds r1, #0x82\n"
    "    str r1, [sp, #0xb8]\n"
    "    movs r2, #0x20\n"
    "    add r2, sb\n"
    "    mov sl, r2\n"
    "    b .Lraw_game_state_2236_12\n"
    ".Lraw_game_state_2146_4:\n"
    "    cmp r6, #2\n"
    "    bne .Lraw_game_state_2146_10\n"
    "    b .Lraw_game_state_2174_8\n"
    ".Lraw_game_state_2146_10:\n"
    "    mov r3, r8\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xb8]\n"
    "    movs r4, #0x20\n"
    "    add r4, sb\n"
    "    mov sl, r4\n"
    "    cmp r6, #3\n"
    "    beq .Lraw_game_state_2147_12\n"
    "    b .Lraw_game_state_2236_12\n"
    ".Lraw_game_state_2147_12:\n"
    "    add r2, sp, #0x20\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2156_12\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    mov r0, r8\n"
    "    adds r0, #0x20\n"
    "    ldr r3, .Lraw_game_state_2157_0\n"
    "    str r3, [sp, #0x24]\n"
    "    mov r1, sp\n"
    "    adds r6, r2, #0\n"
    "    adds r5, r0, #0\n"
    "    add r7, sp, #0x28\n"
    "    add r4, sp, #0x2c\n"
    "    mov sb, r4\n"
    "    adds r4, r2, #0\n"
    "    cmp sp, r4\n"
    "    beq .Lraw_game_state_2151_14\n"
    "    adds r4, r3, #0\n"
    ".Lraw_game_state_2151_6:\n"
    "    strh r4, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r6\n"
    "    bne .Lraw_game_state_2151_6\n"
    ".Lraw_game_state_2151_14:\n"
    "    ldr r3, [r2]\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2158_0\n"
    "    bl _call_via_r4\n"
    "    movs r3, #9\n"
    "    add r2, sp, #0x28\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2156_12\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x20\n"
    "    adds r3, r7, #0\n"
    "    ldr r0, .Lraw_game_state_2159_0\n"
    "    str r0, [sp, #0x2c]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    cmp sp, r1\n"
    "    bne .Lraw_game_state_2155_12\n"
    "    b .Lraw_game_state_2223_8\n"
    ".Lraw_game_state_2155_12:\n"
    "    mov r5, sb\n"
    "    ldr r2, [r5]\n"
    ".Lraw_game_state_2156_0:\n"
    "    strh r2, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2156_0\n"
    "    b .Lraw_game_state_2223_8\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_2156_12: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2157_0: .word 0x00002529\n"
    ".Lraw_game_state_2158_0: .word BlendRgb5PaletteBank\n"
    ".Lraw_game_state_2159_0: .word 0x00001BAA\n"
    ".Lraw_game_state_2159_4:\n"
    "    add r2, sp, #0x30\n"
    "    movs r3, #9\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2165_12\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    mov r0, r8\n"
    "    adds r0, #0x20\n"
    "    ldr r6, .Lraw_game_state_2166_0\n"
    "    str r6, [sp, #0x34]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    adds r5, r0, #0\n"
    "    mov r3, r8\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xb8]\n"
    "    movs r3, #0x20\n"
    "    add r3, sb\n"
    "    mov sl, r3\n"
    "    cmp sp, r4\n"
    "    beq .Lraw_game_state_2164_0\n"
    ".Lraw_game_state_2163_8:\n"
    "    strh r6, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .Lraw_game_state_2163_8\n"
    ".Lraw_game_state_2164_0:\n"
    "    ldr r3, [r2]\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2167_0\n"
    "    bl _call_via_r4\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x20\n"
    "    mov r1, r8\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    b .Lraw_game_state_2236_12\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_2165_12: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2166_0: .word 0x00001BAA\n"
    ".Lraw_game_state_2167_0: .word BlendRgb5PaletteBank\n"
    ".Lraw_game_state_2168_0:\n"
    "    mov r4, r8\n"
    "    adds r4, #0x20\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r2, sp, #0x38\n"
    "    movs r3, #3\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xd8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2174_4\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, #0x20\n"
    "    movs r0, #8\n"
    "    lsls r6, r0, #5\n"
    "    movs r1, #0x20\n"
    "    orrs r6, r1\n"
    "    lsls r0, r0, #0xa\n"
    "    orrs r6, r0\n"
    "    str r6, [sp, #0x3c]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    mov r5, r8\n"
    "    adds r5, #0x82\n"
    "    str r5, [sp, #0xb8]\n"
    "    movs r3, #0x20\n"
    "    add r3, sb\n"
    "    mov sl, r3\n"
    "    cmp sp, r1\n"
    "    beq .Lraw_game_state_2174_0\n"
    ".Lraw_game_state_2173_8:\n"
    "    strh r6, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2173_8\n"
    ".Lraw_game_state_2174_0:\n"
    "    ldr r3, [r2]\n"
    "    b .Lraw_game_state_2223_10\n"
    ".Lraw_game_state_2174_4: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2174_8:\n"
    "    add r2, sp, #0x40\n"
    "    movs r3, #3\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xd8\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2185_4\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    mov r7, r8\n"
    "    adds r7, #0x20\n"
    "    adds r3, r2, #0\n"
    "    movs r0, #8\n"
    "    lsls r2, r0, #5\n"
    "    movs r1, #0x20\n"
    "    orrs r2, r1\n"
    "    lsls r0, r0, #0xa\n"
    "    orrs r2, r0\n"
    "    str r2, [sp, #0x44]\n"
    "    mov r4, sp\n"
    "    add r6, sp, #0x20\n"
    "    adds r5, r7, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x48\n"
    "    str r0, [sp, #0xa4]\n"
    "    mov r1, sp\n"
    "    adds r1, #0x4c\n"
    "    str r1, [sp, #0xa8]\n"
    "    mov r0, r8\n"
    "    adds r0, #0x82\n"
    "    str r0, [sp, #0xb8]\n"
    "    movs r1, #0x20\n"
    "    add r1, sb\n"
    "    mov sl, r1\n"
    "    cmp sp, r6\n"
    "    beq .Lraw_game_state_2180_6\n"
    "    adds r0, r2, #0\n"
    ".Lraw_game_state_2179_14:\n"
    "    strh r0, [r4]\n"
    "    adds r4, #2\n"
    "    cmp r4, r6\n"
    "    bne .Lraw_game_state_2179_14\n"
    ".Lraw_game_state_2180_6:\n"
    "    ldr r3, [r3]\n"
    "    adds r0, r7, #0\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2186_0\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x48\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2185_4\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x20\n"
    "    ldr r3, [sp, #0xa4]\n"
    "    ldr r0, .Lraw_game_state_2187_0\n"
    "    str r0, [sp, #0x4c]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    cmp sp, r1\n"
    "    bne .Lraw_game_state_2184_6\n"
    "    b .Lraw_game_state_2223_8\n"
    ".Lraw_game_state_2184_6:\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    ldr r2, [r5]\n"
    ".Lraw_game_state_2184_10:\n"
    "    strh r2, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2184_10\n"
    "    b .Lraw_game_state_2223_8\n"
    ".Lraw_game_state_2185_4: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2186_0: .word BlendRgb5PaletteBank\n"
    ".Lraw_game_state_2187_0: .word 0x00002529\n"
    ".Lraw_game_state_2188_0:\n"
    "    cmp r6, #1\n"
    "    bne .Lraw_game_state_2188_6\n"
    "    b .Lraw_game_state_2214_0\n"
    ".Lraw_game_state_2188_6:\n"
    "    cmp r6, #1\n"
    "    bgt .Lraw_game_state_2189_12\n"
    "    cmp r6, #0\n"
    "    beq .Lraw_game_state_2203_0\n"
    "    mov r6, r8\n"
    "    adds r6, #0x82\n"
    "    str r6, [sp, #0xb8]\n"
    "    movs r0, #0x20\n"
    "    add r0, sb\n"
    "    mov sl, r0\n"
    "    b .Lraw_game_state_2236_12\n"
    ".Lraw_game_state_2189_12:\n"
    "    cmp r6, #2\n"
    "    bne .Lraw_game_state_2190_2\n"
    "    b .Lraw_game_state_2226_0\n"
    ".Lraw_game_state_2190_2:\n"
    "    mov r1, r8\n"
    "    adds r1, #0x82\n"
    "    str r1, [sp, #0xb8]\n"
    "    movs r2, #0x20\n"
    "    add r2, sb\n"
    "    mov sl, r2\n"
    "    cmp r6, #3\n"
    "    beq .Lraw_game_state_2191_4\n"
    "    b .Lraw_game_state_2236_12\n"
    ".Lraw_game_state_2191_4:\n"
    "    add r2, sp, #0x50\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2200_0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    mov r0, r8\n"
    "    adds r0, #0x20\n"
    "    ldr r6, .Lraw_game_state_2200_4\n"
    "    str r6, [sp, #0x54]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    adds r5, r0, #0\n"
    "    add r7, sp, #0x58\n"
    "    add r3, sp, #0x5c\n"
    "    mov sb, r3\n"
    "    cmp sp, r4\n"
    "    beq .Lraw_game_state_2195_2\n"
    ".Lraw_game_state_2194_10:\n"
    "    strh r6, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .Lraw_game_state_2194_10\n"
    ".Lraw_game_state_2195_2:\n"
    "    ldr r3, [r2]\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2201_0\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x58\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2200_0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x20\n"
    "    adds r3, r7, #0\n"
    "    ldr r0, .Lraw_game_state_2202_0\n"
    "    str r0, [sp, #0x5c]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    cmp sp, r1\n"
    "    bne .Lraw_game_state_2199_0\n"
    "    b .Lraw_game_state_2223_8\n"
    ".Lraw_game_state_2199_0:\n"
    "    mov r5, sb\n"
    "    ldr r2, [r5]\n"
    ".Lraw_game_state_2199_4:\n"
    "    strh r2, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2199_4\n"
    "    b .Lraw_game_state_2223_8\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_2200_0: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2200_4: .word 0x00002529\n"
    ".Lraw_game_state_2201_0: .word BlendRgb5PaletteBank\n"
    ".Lraw_game_state_2202_0: .word 0x00006A32\n"
    ".Lraw_game_state_2203_0:\n"
    "    add r2, sp, #0x60\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2212_8\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    mov r0, r8\n"
    "    adds r0, #0x20\n"
    "    ldr r6, .Lraw_game_state_2212_12\n"
    "    str r6, [sp, #0x64]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    adds r5, r0, #0\n"
    "    add r7, sp, #0x68\n"
    "    mov r3, sp\n"
    "    adds r3, #0x6c\n"
    "    str r3, [sp, #0xac]\n"
    "    mov r3, r8\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xb8]\n"
    "    movs r3, #0x20\n"
    "    add r3, sb\n"
    "    mov sl, r3\n"
    "    cmp sp, r4\n"
    "    beq .Lraw_game_state_2207_12\n"
    ".Lraw_game_state_2207_4:\n"
    "    strh r6, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .Lraw_game_state_2207_4\n"
    ".Lraw_game_state_2207_12:\n"
    "    ldr r3, [r2]\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2213_0\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x68\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2212_8\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x20\n"
    "    adds r3, r7, #0\n"
    "    ldr r0, .Lraw_game_state_2212_12\n"
    "    str r0, [sp, #0x6c]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    cmp sp, r1\n"
    "    beq .Lraw_game_state_2223_8\n"
    "    ldr r5, [sp, #0xac]\n"
    "    ldr r2, [r5]\n"
    ".Lraw_game_state_2211_12:\n"
    "    strh r2, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2211_12\n"
    "    b .Lraw_game_state_2223_8\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_2212_8: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2212_12: .word 0x00006A32\n"
    ".Lraw_game_state_2213_0: .word BlendRgb5PaletteBank\n"
    ".Lraw_game_state_2214_0:\n"
    "    add r2, sp, #0x70\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2224_8\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    mov r0, r8\n"
    "    adds r0, #0x20\n"
    "    ldr r6, .Lraw_game_state_2224_12\n"
    "    str r6, [sp, #0x74]\n"
    "    mov r1, sp\n"
    "    add r4, sp, #0x20\n"
    "    adds r5, r0, #0\n"
    "    add r7, sp, #0x78\n"
    "    mov r3, sp\n"
    "    adds r3, #0x7c\n"
    "    str r3, [sp, #0xb0]\n"
    "    mov r3, r8\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xb8]\n"
    "    movs r3, #0x20\n"
    "    add r3, sb\n"
    "    mov sl, r3\n"
    "    cmp sp, r4\n"
    "    beq .Lraw_game_state_2219_0\n"
    ".Lraw_game_state_2218_8:\n"
    "    strh r6, [r1]\n"
    "    adds r1, #2\n"
    "    cmp r1, r4\n"
    "    bne .Lraw_game_state_2218_8\n"
    ".Lraw_game_state_2219_0:\n"
    "    ldr r3, [r2]\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2225_0\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x78\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2224_8\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x20\n"
    "    adds r3, r7, #0\n"
    "    ldr r0, .Lraw_game_state_2224_12\n"
    "    str r0, [sp, #0x7c]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    cmp sp, r1\n"
    "    beq .Lraw_game_state_2223_8\n"
    "    ldr r5, [sp, #0xb0]\n"
    "    ldr r2, [r5]\n"
    ".Lraw_game_state_2223_0:\n"
    "    strh r2, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2223_0\n"
    ".Lraw_game_state_2223_8:\n"
    "    ldr r3, [r3]\n"
    ".Lraw_game_state_2223_10:\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2225_0\n"
    "    bl _call_via_r4\n"
    "    b .Lraw_game_state_2236_12\n"
    ".Lraw_game_state_2224_8: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2224_12: .word 0x00006A32\n"
    ".Lraw_game_state_2225_0: .word BlendRgb5PaletteBank\n"
    ".Lraw_game_state_2226_0:\n"
    "    add r2, sp, #0x80\n"
    "    movs r3, #0xa\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2244_0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    mov r6, r8\n"
    "    adds r6, #0x20\n"
    "    ldr r4, .Lraw_game_state_2244_4\n"
    "    add r0, sp, #0x84\n"
    "    str r4, [r0]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    adds r5, r6, #0\n"
    "    add r7, sp, #0x88\n"
    "    mov r3, sp\n"
    "    adds r3, #0x8c\n"
    "    str r3, [sp, #0xb4]\n"
    "    mov r3, r8\n"
    "    adds r3, #0x82\n"
    "    str r3, [sp, #0xb8]\n"
    "    movs r3, #0x20\n"
    "    add r3, sb\n"
    "    mov sl, r3\n"
    "    cmp sp, r1\n"
    "    beq .Lraw_game_state_2231_2\n"
    ".Lraw_game_state_2230_10:\n"
    "    strh r4, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2230_10\n"
    ".Lraw_game_state_2231_2:\n"
    "    ldr r3, [r2]\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2245_0\n"
    "    bl _call_via_r4\n"
    "    movs r3, #0xa\n"
    "    add r2, sp, #0x88\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #0x20\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #2\n"
    "    ldrh r1, [r2]\n"
    "    ldr r0, .Lraw_game_state_2244_0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r2]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x20\n"
    "    adds r3, r7, #0\n"
    "    ldr r0, .Lraw_game_state_2246_0\n"
    "    ldr r5, [sp, #0xb4]\n"
    "    str r0, [r5]\n"
    "    mov r0, sp\n"
    "    add r1, sp, #0x20\n"
    "    add r2, sp, #0x8c\n"
    "    cmp sp, r1\n"
    "    beq .Lraw_game_state_2235_14\n"
    "    ldr r2, [r2]\n"
    ".Lraw_game_state_2235_6:\n"
    "    strh r2, [r0]\n"
    "    adds r0, #2\n"
    "    cmp r0, r1\n"
    "    bne .Lraw_game_state_2235_6\n"
    ".Lraw_game_state_2235_14:\n"
    "    ldr r3, [r3]\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    mov r2, r8\n"
    "    ldr r4, .Lraw_game_state_2245_0\n"
    "    bl _call_via_r4\n"
    ".Lraw_game_state_2236_12:\n"
    "    movs r0, #1\n"
    "    ldr r6, [sp, #0xb8]\n"
    "    strb r0, [r6]\n"
    ".Lraw_game_state_2237_2:\n"
    "    ldr r1, [sp, #0xa0]\n"
    "    ldr r2, [sp, #0x90]\n"
    "    adds r0, r1, r2\n"
    "    lsls r0, r0, #2\n"
    "    mov r3, sl\n"
    "    adds r5, r3, r0\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x60\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x20\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x40\n"
    "    movs r3, #0x1f\n"
    "    ldr r4, [sp, #0x94]\n"
    "    ands r4, r3\n"
    "    movs r3, #0x20\n"
    "    rsbs r3, r3, #0\n"
    "    ldr r6, [sp, #0x9c]\n"
    "    ands r3, r6\n"
    "    orrs r3, r4\n"
    "    lsls r3, r3, #0x18\n"
    "    lsrs r3, r3, #0x18\n"
    "    ldr r4, .Lraw_game_state_2247_0\n"
    "    ands r6, r4\n"
    "    orrs r6, r3\n"
    "    movs r3, #0x1f\n"
    "    ldr r4, [sp, #0x98]\n"
    "    ands r4, r3\n"
    "    lsls r4, r4, #5\n"
    "    ldr r3, .Lraw_game_state_2244_0\n"
    "    ands r3, r6\n"
    "    orrs r3, r4\n"
    "    lsls r3, r3, #0x10\n"
    "    lsrs r3, r3, #0x10\n"
    "    ldr r4, .Lraw_game_state_2247_4\n"
    "    ands r6, r4\n"
    "    orrs r6, r3\n"
    "    str r6, [sp, #0x9c]\n"
    "    adds r3, r6, #0\n"
    "    ldr r4, .Lraw_game_state_2245_0\n"
    "    bl _call_via_r4\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x82\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    ".Lraw_game_state_2242_14:\n"
    "    add sp, #0xc0\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_2244_0: .word 0xFFFFFC1F\n"
    ".Lraw_game_state_2244_4: .word 0x00006A32\n"
    ".Lraw_game_state_2245_0: .word BlendRgb5PaletteBank\n"
    ".Lraw_game_state_2246_0: .word 0x00002529\n"
    ".Lraw_game_state_2247_0: .word 0xFFFFFF00\n"
    ".Lraw_game_state_2247_4: .word 0xFFFF0000\n"
);


void GameSceneWorld::QueueDogBallRemoval(u8 missing_terrain)
{
    GameSceneWorld & world = *this;
    world.dog_ball_removal_pending = 1;
    world.dog_ball_removal_missing_terrain = missing_terrain;
}

EC bool TryGetFarmPlotAtLocation(GameSceneWorld & world, Location const & location,
    GameSceneFarmPlotLocation & output)
{
    // Each farm plot spans two 8-pixel tiles from the field origin.
    u32 first_x = 34;
    u32 first_y = 22;
    bool found = false;
    if (location.GetMap() == MAP_FARM) {
        u32 x = location.GetX() / 8;
        u32 y = location.GetY() / 8;
        if (x >= first_x && y >= first_y &&
            x <= first_x + Farm::FIELD_WIDTH * 2 - 1 &&
            y <= first_y + Farm::FIELD_HEIGHT * 2 - 1) {
            u32 column = (x - first_x) / 2;
            u32 row = (y - first_y) / 2;
            output.plot = &world.save->farm.field.PlotAt(column, row);
            output.tile_x = column * 2 + first_x;
            output.tile_y = row * 2 + first_y;
            output.column = column;
            output.row = row;
            found = true;
        }
    }
    return found;
}

EC bool TryGetMineCellAtLocation(GameSceneWorld & world, Location const & location,
    GameSceneMineCellLocation & output)
{
    bool found = false;
    if (location.GetMap() - MAP_SPRING_MINE_FLOOR_0 <= MAP_LAKE_MINE_FLOOR_255 - MAP_SPRING_MINE_FLOOR_0) {
        MineFloorState & floor = world.save->mine_floor;
        u32 x = location.GetX() / 8;
        u32 y = location.GetY() / 8;
        u32 first_x;
        u32 first_y;
        // Every native layout currently uses this same tile origin.
        switch (floor.GetLayoutKind()) {
        case 0:
            first_x = 2;
            first_y = 7;
            break;
        case 1:
            first_x = 2;
            first_y = 7;
            break;
        case 2:
            first_x = 2;
            first_y = 7;
            break;
        case 3:
            first_x = 2;
            first_y = 7;
            break;
        case 4:
        default:
            first_x = 2;
            first_y = 7;
            break;
        }
        if (x >= first_x && y >= first_y && floor.GetWidth() * 2 + first_x > x
            && first_y + floor.GetHeight() * 2 > y) {
            u32 column = (x - first_x) / 2;
            u32 row = (y - first_y) / 2;
            output.tile_x = column * 2 + first_x;
            output.tile_y = first_y + row * 2;
            output.column = column;
            output.row = row;
            found = true;
        }
    }
    return found;
}


u32 GameSceneWorld::DigFarmSoil(Location const & location)
{
    u32 result = 0;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        result = hit.plot->TillSoil(this->save->clock.weather_today == WEATHER_SUNNY);
        if (this->vfunc_14() == location.GetMap()) {
            GameSceneWorldMap * map = this->data.map.value;
            FieldPlotRenderData const * render_data =
                this->save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
        if (result == 3) {
            for (u32 index = 0; index < ARRAY_COUNT(this->farm_moles); ++index) {
                if (this->farm_moles[index].state == 0) {
                    this->farm_moles[index].state = 2;
                    this->farm_moles[index].tile_x = hit.tile_x;
                    this->farm_moles[index].tile_y = hit.tile_y;
                    break;
                }
            }
        }
    }
    return result;
}

extern "C" void func_0801C3DC(void * self)
{
}

void GameSceneWorld::SpawnPendingFarmMoles()
{
    bool created = false;
    for (u32 index = 0; index < ARRAY_COUNT(farm_moles); ++index) {
        FarmMoleState & entry = farm_moles[index];
        if (entry.State() == 2) {
            entry.state = 1;
            entry.phase = 0;
            entry.sprite = new GameSceneIndexedSprite(GetActorAnimationArchive(),
                ANIMATION_ID_2159, this, 3, 26, false);
            created = true;
        }
    }
    if (created)
        StartActorSpriteEffect(*static_cast<AActorEntity *>(data.entities[ENTITY_PLAYER]), 2, false);
}

bool GameSceneWorld::DigMineSoil(Location const & location, u32 & item_code)
{
    item_code = 0;
    GameSceneMineCellLocation hit;
    if (TryGetMineCellAtLocation(*this, location, hit)) {
        MineFloorState & mine = save->mine_floor;
        u32 type = mine.GetCellType(hit.column, hit.row);
        bool was_soil = false;
        if (type == MINE_CELL_SOIL)
            was_soil = true;
        item_code = mine.DigSoil(hit.column, hit.row, *save);
        if (vfunc_14() == location.GetMap()) {
            GameSceneWorldMap * map = data.map.value;
            u32 type = mine.GetCellType(hit.column, hit.row);
            u16 const * tilemap = mine.GetCellTilemap(hit.column, hit.row);
            RefreshMineCellTiles(map, hit.tile_x, hit.tile_y, type, tilemap);
        }
        return was_soil;
    }
    return false;
}

static inline GameSceneEventIconRecord * GetWorldEventIconRecordData()
{
    return gCurrentGameSceneScriptController->event_icon_records;
}

static inline GameSceneEventIconRecord & GetWorldEventIconRecord(MaryEventIconSlot slot)
{
    return GetWorldEventIconRecordData()[slot];
}

void GameSceneWorld::CreateEventIcon(MaryEventIconSlot slot, MaryMapSpaceX x,
    MaryMapSpaceY y, MaryEventIconLayer layer, u16 icon_id)
{
    GameSceneEventIconRecord & record = GetWorldEventIconRecord(slot);
    record.state = 1;
    record.location.map = static_cast<MaryMapId>(vfunc_14());
    record.location.x = x;
    record.location.y = y;
    record.layer = layer;
    record.icon_id = icon_id;
    event_icon_sprites[slot] = new GameSceneGroupSprite(GetObjectIconArchive(), icon_id, this, 2, 0x1B);
}

void GameSceneWorld::RemoveEventIcon(MaryEventIconSlot slot)
{
    GetWorldEventIconRecord(slot).state = 0;
    event_icon_sprites[slot] = nullptr;
}

EC u32 ApplyHammerToFarmPlot(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    u32 result = 0;
    if (world.vfunc_14() == MAP_FARM) {
        u32 tile_x = column * 2 + 34;
        u32 tile_y = row * 2 + 22;
        bool handled = false;
        for (u32 index = 0; index < ARRAY_COUNT(world.farm_moles); ++index) {
            FarmMoleState & entry = world.farm_moles[index];
            if (entry.State() == 1 && tile_x == entry.tile_x && tile_y == entry.tile_y) {
                if (entry.Phase() != 2) {
                    world.scene->PlaySong(0, 192);
                    entry.phase = 2;
                    entry.sprite->SetAnimation(ANIMATION_ID_2163);
                    func_0800EEF8(world.save->farmer);
                }
                handled = true;
                break;
            }
        }
        if (!handled) {
            FieldPlot & plot = world.save->farm.field.PlotAt(column, row);
            result = plot.HitWithHammer(power);
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(column, row);
            RefreshFieldPlotTiles(map, tile_x, tile_y, &plot, render_data);
        }
    }
    return result;
}

EC bool HitFarmPlotWithHammer(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    FieldPlot const & plot = world.save->farm.field.PlotAt(column, row);
    i32 left = column;
    i32 top = row;
    i32 result;
    if (plot.HasLargeObstacle()) {
        switch (GetLargeFieldPlotQuadrant(plot)) {
        case 1:
            --left;
            break;
        case 2:
            --top;
            break;
        case 3:
            --left;
            --top;
            break;
        case 0:
        default:
            break;
        }
        result = ApplyHammerToFarmPlot(world, left, top, power);
        ApplyHammerToFarmPlot(world, left + 1, top, power);
        ApplyHammerToFarmPlot(world, left, top + 1, power);
        ApplyHammerToFarmPlot(world, left + 1, top + 1, power);
    } else {
        result = ApplyHammerToFarmPlot(world, left, top, power);
    }
    if (world.vfunc_14() == MAP_FARM) {
        switch (result) {
        case 3:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * 16 + 280, top * 16 + 192, WORLD_SPRITE_EFFECT_BREAK_SMALL_STONE);
            break;
        case 4:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * 16 + 280, top * 16 + 192, WORLD_SPRITE_EFFECT_BREAK_GOLDEN_LUMBER);
            break;
        case 5:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * 16 + 280, top * 16 + 192, WORLD_SPRITE_EFFECT_BREAK_LUMBER);
            break;
        case 7:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * 16 + 288, top * 16 + 208, WORLD_SPRITE_EFFECT_BREAK_LARGE_PLOT_STONE);
            break;
        case 8:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * 16 + 288, top * 16 + 208, WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE);
            break;
        case 0:
        case 1:
        case 2:
        case 6:
        default:
            break;
        }
    }
    return false;
}



bool GameSceneWorld::UseHammerAtLocation(Location const & location, u32 level)
{
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        bool accepted = HitFarmPlotWithHammer(*this, hit.column, hit.row, gHammerPowerByChargeLevel[level]);
        return accepted;
    }

    GameSceneFieldItemToolResult result;
    ApplyFieldItemToolAtLocation(*this, location, gHammerPowerByChargeLevel[level], true, result);
    if (result.removed) {
        switch (result.kind) {
        case GameSceneFieldItemToolResult::KIND_LARGE_STONE:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 16, result.y + 32, WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE);
            break;
        case GameSceneFieldItemToolResult::KIND_HUGE_STONE:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 24, result.y + 32, WORLD_SPRITE_EFFECT_BREAK_HUGE_STONE);
            break;
        default:
            return false;
        }
    }
    return !result.rejected;
}

bool GameSceneWorld::BreakMineRock(Location const & location, u32 & item_code)
{
    item_code = 0;
    GameSceneMineCellLocation hit;
    if (TryGetMineCellAtLocation(*this, location, hit)) {
        MineFloorState & mine = save->mine_floor;
        bool was_rock = mine.GetCellType(hit.column, hit.row) == MINE_CELL_ROCK;
        item_code = mine.BreakRock(hit.column, hit.row, *save);
        if (vfunc_14() == location.GetMap()) {
            GameSceneWorldMap * map = data.map.value;
            u32 type = mine.GetCellType(hit.column, hit.row);
            u16 const * tilemap = mine.GetCellTilemap(hit.column, hit.row);
            RefreshMineCellTiles(map, hit.tile_x, hit.tile_y, type, tilemap);
            if (was_rock)
                SpawnWorldSpriteEffect(data.sprite_effects.Get(),
                    hit.tile_x * 8 + 8, hit.tile_y * 8 + 16, WORLD_SPRITE_EFFECT_BREAK_MINE_ROCK);
        }
        return was_rock;
    }
    return false;
}

bool GameSceneWorld::vfunc_EC(u32 map_id, u32 level)
{
    bool hit = false;
    if (map_id == MAP_FARM) {
        u32 row = 0;
        u8 const & power = gHammerPowerByChargeLevel[level];
        for (; row < Farm::FIELD_HEIGHT; ++row) {
            for (u32 column = 0; column < Farm::FIELD_WIDTH; ++column) {
                u32 effect = save->farm.field.PlotAt(column, row).HitWithHammer(power);
                hit |= effect != 0;
            }
        }
    } else {
        i32 season = GetCalendarEffectiveSeason(save->clock.calendar);
        FieldItemState & items = save->field_items;
        for (u32 index = FIELD_ITEM_RECORD_SHARED_BEGIN; index < FIELD_ITEM_RECORD_SHARED_END; ++index) {
            if (items.IsAvailable(index, season)) {
                FieldItemInstance item = items.GetRecord(index);
                if (item.map == map_id) {
                    GameSceneFieldItemToolResult result;
                    ApplyToolHitToFieldItem(save->farm, save->field_items, index, season,
                        gHammerPowerByChargeLevel[level], true, result);
                    hit |= !result.rejected;
                }
            }
        }
    }
    if (hit) {
        GameSceneScriptRequest request;
        QueueScript(
            request.Assign(0x3DD, 0), 0);
    }
    return hit;
}

EC u32 ApplyAxeToFarmPlot(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    FieldPlot & plot = world.save->farm.field.PlotAt(column, row);
    u32 result = plot.HitWithAxe(power);
    if (world.vfunc_14() == MAP_FARM) {
        GameSceneWorldMap * map = world.data.map.value;
        FieldPlotRenderData const * render_data =
            world.save->farm.field.PlotRenderDataAt(column, row);
        RefreshFieldPlotTiles(map, column * 2 + 34, row * 2 + 22, &plot, render_data);
    }
    return result;
}

EC bool HitFarmPlotWithAxe(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    FieldPlot const & plot = world.save->farm.field.PlotAt(column, row);
    i32 left = column;
    i32 top = row;
    i32 result;
    if (plot.HasLargeObstacle()) {
        switch (GetLargeFieldPlotQuadrant(plot)) {
        case 1:
            --left;
            break;
        case 2:
            --top;
            break;
        case 3:
            --left;
            --top;
            break;
        case 0:
        default:
            break;
        }
        result = ApplyAxeToFarmPlot(world, left, top, power);
        ApplyAxeToFarmPlot(world, left + 1, top, power);
        ApplyAxeToFarmPlot(world, left, top + 1, power);
        ApplyAxeToFarmPlot(world, left + 1, top + 1, power);
    } else {
        result = ApplyAxeToFarmPlot(world, left, top, power);
    }
    if (world.vfunc_14() == MAP_FARM) {
        switch (result) {
        case 1:
            world.save->farm.AddStoredLumber(1);
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * 16 + 280, top * 16 + 187, WORLD_SPRITE_EFFECT_BREAK_BRANCH);
            break;
        case 2:
            world.save->farm.AddStoredLumber(6);
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * 16 + 288, top * 16 + 208, WORLD_SPRITE_EFFECT_BREAK_STUMP);
            break;
        case 0:
        default:
            break;
        }
    }
    return false;
}


bool GameSceneWorld::UseAxeAtLocation(Location const & location, u32 level)
{
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        bool accepted = HitFarmPlotWithAxe(*this, hit.column, hit.row, gAxePowerByChargeLevel[level]);
        return accepted;
    }

    GameSceneFieldItemToolResult result;
    ApplyFieldItemToolAtLocation(*this, location, gAxePowerByChargeLevel[level], false, result);
    if (result.removed) {
        switch (result.kind) {
        default:
            return false;
        case GameSceneFieldItemToolResult::KIND_STUMP:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 16, result.y + 32, WORLD_SPRITE_EFFECT_BREAK_STUMP);
            break;
        case GameSceneFieldItemToolResult::KIND_BRANCHES:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 8, result.y + 11, WORLD_SPRITE_EFFECT_BREAK_BRANCH);
            break;
        }
    }
    return !result.rejected;
}

bool GameSceneWorld::vfunc_F0(u32 map_id, u32 level)
{
    bool hit = false;
    if (map_id == MAP_FARM) {
        u32 row = 0;
        GameStateSaveImage * const & saveData = save;
        u8 const & power = gAxePowerByChargeLevel[level];
        for (; row < Farm::FIELD_HEIGHT; ++row) {
            for (u32 column = 0; column < Farm::FIELD_WIDTH; ++column) {
                u32 effect = saveData->farm.field.PlotAt(column, row).HitWithAxe(power);
                if (effect == 1 || effect == 2)
                    saveData->farm.AddStoredLumber(1);
                hit |= effect != 0;
            }
        }
    } else {
        i32 season = GetCalendarEffectiveSeason(save->clock.calendar);
        FieldItemState & items = save->field_items;
        for (u32 index = FIELD_ITEM_RECORD_SHARED_BEGIN; index < FIELD_ITEM_RECORD_SHARED_END; ++index) {
            if (items.IsAvailable(index, season)) {
                FieldItemInstance item = items.GetRecord(index);
                if (item.map == map_id) {
                    GameSceneFieldItemToolResult result;
                    ApplyToolHitToFieldItem(save->farm, save->field_items, index, season,
                        gAxePowerByChargeLevel[level], false, result);
                    hit |= !result.rejected;
                }
            }
        }
    }
    if (hit) {
        GameSceneScriptRequest request;
        QueueScript(
            request.Assign(0x3CF, 0), 0);
    }
    return hit;
}

asm_unified(
    ".text\n"
);

extern "C" bool ApplyFieldItemToolAtLocation(GameSceneWorld & world, Location const & location,
    i32 power, bool hammer, GameSceneFieldItemToolResult & result)
{
    FieldItemState & items = world.save->field_items;
    i32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    Box area(location.GetX(), location.GetY(), 1, 1);
    i32 index = items.Find(location.GetMap(), area, season);
    if (index != -1) {
        FieldItemInstance record = items.GetRecord(index);
        FieldItemInstance * record_data = &record;
        GameStateSaveImage * current = world.save;
        ApplyToolHitToFieldItem(current->farm, current->field_items, index, season, power, hammer, result);

        if (result.removed) {
            u32 requested_map = location.GetMap();
            GameSceneWorld * current_world = &world;
            GameSceneWorldMap * current_map = current_world->data.map.value;
            u32 actual_map = current_map->map;
            GameSceneWorldMap * map = current_map;
            if (requested_map == actual_map) {
                i32 width, height;
                switch (result.kind) {
                case GameSceneFieldItemToolResult::KIND_BRANCHES:
                    width = 2;
                    height = 2;
                    break;
                case GameSceneFieldItemToolResult::KIND_STUMP:
                    width = 4;
                    height = 4;
                    break;
                case GameSceneFieldItemToolResult::KIND_LARGE_STONE:
                    width = 4;
                    height = 4;
                    break;
                case GameSceneFieldItemToolResult::KIND_HUGE_STONE:
                    width = 6;
                    height = 4;
                    break;
                default:
                    goto failure;
                }
                Vec2 tile(record_data->x / 8, record_data->y / 8);
                ClearWorldMapTileRectangle(map, 1, tile, width, height);
            }
        }
        return true;
    }
failure:
    return false;
}


bool GameSceneWorld::UseSickleAtLocation(Location const & location)
{
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        i32 result = hit.plot->CutWithSickle();
        switch (result) {
        case 1:
            save->farm.barn.AddStoredBushels(1);
        case 2:
            if (vfunc_14() == MAP_FARM)
                SpawnWorldSpriteEffect(data.sprite_effects.Get(), hit.tile_x * 8 + 8, hit.tile_y * 8 + 16, WORLD_SPRITE_EFFECT_CUT_VEGETATION);
            if (vfunc_14() == location.GetMap()) {
                Farm & farm = save->farm;
                i32 column = hit.column;
                i32 row = hit.row;
                u32 tile_x = hit.tile_x;
                u32 tile_y = hit.tile_y;
                for (i32 offset = -1; offset <= 1; ++offset) {
                    if (FieldPlot const * plot = farm.field.TryPlotAt(column, row + offset)) {
                        GameSceneWorldMap * map = data.map.value;
                        FieldPlotRenderData const * render_data = farm.field.PlotRenderDataAt(column, row + offset);
                        RefreshFieldPlotTiles(map, tile_x, tile_y + offset * 2, plot, render_data);
                    }
                }
            }
            break;
        case 0:
        default:
            break;
        }
        return result != 0;
    }
    return false;
}



u32 GameSceneWorld::vfunc_D8(Location const & location)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        u32 result = hit.plot->WaterSoil();
        if (world.vfunc_14() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
        if (result == 1)
            return 1;
    }
    return 0;
}

void GameSceneWorld::vfunc_DC(Location const & location, i32 id)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        hit.plot->PlantSeeds(id);
        if (world.vfunc_14() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
    }
}

void GameSceneWorld::vfunc_E0(Location const & location, RucksackItem & output)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        output = hit.plot->PickUpContents();
        if (world.vfunc_14() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
    } else {
        output = PickUpFieldItemAtLocation(world, location);
    }
}

EC RucksackItem PickUpFieldItemAtLocation(GameSceneWorld & world, Location const & location)
{
    FieldItemState & items = world.save->field_items;
    i32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    Box area(location.GetX(), location.GetY(), 1, 1);
    i32 index = items.Find(location.GetMap(), area, season);
    RucksackItem item;
    if (index != -1) {
        item = items.PickUp(location.GetMap(), area, season);
        if (!item.IsEmpty() && location.GetMap() == world.data.map.value->map) {
            FieldItemInstance record = items.GetRecord(index);
            GameSceneWorldMap * map = world.data.map.value;
            Vec2 position(record.x / 8, record.y / 8);
            ClearWorldMapTileRectangle(map, 1, position, 2, 2);
        }
    }
    return item;
}

void GameSceneWorld::PlaceFarmPlotArticle(Location const & location, Article const & article)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        hit.plot->PlaceArticle(article);
        if (world.vfunc_14() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
    }
}

FarmPlotArticlePlacement GameSceneWorld::CheckFarmPlotArticlePlacement(Location const & location, Article const & article)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        if (hit.plot->CanPlaceArticle(article))
            return FARM_PLOT_ARTICLE_CAN_PLACE;
        return FARM_PLOT_ARTICLE_BLOCKED;
    }
    return FARM_PLOT_ARTICLE_OUTSIDE_PLOT;
}

void GameSceneWorld::SuspendUpdates()
{
    GameSceneWorld & world = *this;
    world.updates_suspended = 1;
    if (world.save->scripted_npc_control) {
        // The original control path still notifies every actor here.
        AEntity ** it = world.data.entities;
        AEntity ** end = world.data.entities + ARRAY_COUNT(world.data.entities);
        for (; it != end; ++it) {
            if (*it != nullptr)
                (*it)->SuspendNormalUpdates();
        }
    } else {
        AEntity ** it = world.data.entities;
        AEntity ** end = world.data.entities + ARRAY_COUNT(world.data.entities);
        for (; it != end; ++it) {
            if (*it != nullptr)
                (*it)->SuspendNormalUpdates();
        }
    }
}

void GameSceneWorld::ResumeUpdates()
{
    GameSceneWorld & world = *this;
    world.updates_suspended = 0;
    if (world.save->scripted_npc_control) {
        world.data.entities[0]->ResumeNormalUpdates();
    } else {
        AEntity ** it = world.data.entities;
        AEntity ** end = world.data.entities + ARRAY_COUNT(world.data.entities);
        for (; it != end; ++it) {
            if (*it != nullptr)
                (*it)->ResumeNormalUpdates();
        }
    }
}

void GameSceneWorld::QueueScript(GameSceneScriptRequest const & request, i32 queue_kind)
{
    GameSceneWorld & world = *this;
    world.scene->QueueScript(request, queue_kind);
}

u32 GameSceneWorld::GetDefaultAudioSequence()
{
    GameSceneWorld & world = *this;
    GameStateClock const & clock = world.save->clock;
    if (clock.weather_today == WEATHER_RAIN)
        return AUDIO_AMBIENCE_RAIN;
    if (clock.weather_today == WEATHER_TYPHOON || clock.weather_today == WEATHER_SNOWSTORM)
        return AUDIO_AMBIENCE_STORM;

    RecordPlayer * record_player = world.save->farm.farm_house.GetRecordPlayer();
    u32 map = world.vfunc_14();
    if (map >= MAP_SPRING_MINE_FLOOR_0 && map <= MAP_LAKE_MINE_FLOOR_255)
        map = MAP_FARM;
    switch (map) {
    case MAP_MOTHERS_HILL_MIDDLE:
    case MAP_FARM:
    case MAP_FOREST:
    case MAP_MOTHERS_HILL_SUMMIT:
    case MAP_HORSE_STABLE:
    case MAP_CHICKEN_COOP:
    case MAP_MOUNTAIN_COTTAGE:
    case MAP_FARMHOUSE:
    case MAP_BARN:
    case MAP_LAKE_MINE_ENTRANCE:
    {
        u8 hour = clock.calendar.time.clock_hour;
        if (static_cast<u8>(hour - 6) <= 13) {
            if (record_player != nullptr && record_player->HasAlbum())
                return record_player->GetAudioSequenceId();
            switch (static_cast<i32>(GetCalendarEffectiveSeason(clock.calendar))) {
            case SEASON_SPRING:
            default:
                return AUDIO_BGM_SPRING;
            case SEASON_SUMMER:
                return AUDIO_BGM_SUMMER;
            case SEASON_FALL:
                return AUDIO_BGM_AUTUMN;
            case SEASON_WINTER:
                return AUDIO_BGM_WINTER;
            }
        }
        goto night;
    }
    case MAP_MINERAL_BEACH:
    case MAP_ZACK_HOUSE:
    case MAP_BEACH_HOUSE:
    case MAP_KAI_RESTAURANT:
        return AUDIO_AMBIENCE_BEACH;
    }
    {
        u8 hour = clock.calendar.time.clock_hour;
        if (static_cast<u8>(hour - 6) <= 13)
            return AUDIO_BGM_MINERAL_TOWN;
    }
night:
    return AUDIO_AMBIENCE_NIGHT;
}

GameSceneSongPlayerPool & GameSceneWorld::GetSongPlayerPool()
{
    return GetSceneSongPlayerPool(*scene);
}

EC void UpdateWorldBackgroundAudio(GameSceneWorld & world)
{
    GameSceneBgmSettings settings;
    i32 map = world.vfunc_14();
    if ((map >= MAP_SPRING_MINE_FLOOR_0 && map <= MAP_LAKE_MINE_FLOOR_255)
        || map == MAP_LAKE_MINE_ENTRANCE) {
        i32 floor;
        if (map != MAP_LAKE_MINE_ENTRANCE) {
            if (map > MAP_SPRING_MINE_FLOOR_255)
                floor = map - MAP_LAKE_MINE_FLOOR_0;
            else
                floor = map - MAP_SPRING_MINE_FLOOR_0;
        } else {
            floor = 9;
        }
        i32 pitch = settings.pitch;
        settings.pitch = pitch + (-0xA00 - pitch) * (floor + 1) / 0x100;
    }
    i32 fatigue = GetFarmerFatigue(world.save->farmer);
    if (fatigue > 79) {
        settings.modulation_depth = fatigue - 79;
        settings.lfo_speed = 3;
    }
    GameScene * scene = world.scene;
    u32 sequence = world.GetDefaultAudioSequence();
    scene->PlayBGM(AUDIO_START_WEAK, sequence, settings);
}

void GameSceneWorld::SetTelevisionProgram(MaryTelevisionProgramId index)
{
    GameSceneWorld & world = *this;
    GameSceneIndexedSprite * sprite = world.television_sprite.Get();
    if (sprite != nullptr) {
        sprite->SetAnimation(index);
    } else {
        world.television_sprite = new GameSceneIndexedSprite(
            world.GetTelevisionProgramArchive(),
            index, &world, 3, 0x1B, true);
    }
}

void GameSceneWorld::EndTelevisionProgram()
{
    GameSceneWorld & world = *this;
    world.television_sprite = nullptr;
}

void GameSceneWorld::vfunc_114()
{
    GameSceneWorld & world = *this;
    i32 value = world.save->farm.shipping_bin.GetValueShipped();
    world.save->CollectShippingRevenue();
    GameSceneScriptRequest request;
    world.QueueScript(
        request.Assign(EventScript_0987_FarmEvent_Zack_DailyShippingPickup, value), 1);
}

void GameSceneWorld::PrepareClockMenuTransition()
{
    GameSceneWorld & world = *this;
    PrepareWorldMapClockMenu(world.data.map.value);
}

void GameSceneWorld::RestoreAfterClockMenu()
{
    GameSceneWorld & world = *this;
    RestoreWorldMapAfterClockMenu(world.data.map.value);
}

void GameSceneWorld::PrepareCookingMenuTransition()
{
    GameSceneWorld & world = *this;
    PrepareWorldMapCookingMenu(world.data.map.value);
}

void GameSceneWorld::RestoreAfterCookingMenu()
{
    GameSceneWorld & world = *this;
    RestoreWorldMapAfterCookingMenu(world.data.map.value);
}

void GameSceneWorld::PrepareRecipeMenuTransition()
{
    GameSceneWorld & world = *this;
    PrepareWorldMapRecipeMenu(world.data.map.value);
}

void GameSceneWorld::RestoreAfterRecipeMenu()
{
    GameSceneWorld & world = *this;
    RestoreWorldMapAfterRecipeMenu(world.data.map.value);
}

void GameSceneWorld::RefreshBarnFeedTrough(MaryBarnFeedTroughIndex index)
{
    GameSceneWorld & world = *this;
    ::RefreshBarnFeedTrough(world.data.map.value, index);
}

void GameSceneWorld::RefreshChickenFeedTrough(MaryChickenCoopFeedTroughIndex index)
{
    GameSceneWorld & world = *this;
    RefreshCoopFeedTrough(world.data.map.value, index);
}

void GameSceneWorld::StartShipmentBoxDepositAnimation()
{
    GameSceneWorld & world = *this;
    StartWorldMapShipmentBoxAnimation(world.data.map.value);
}

MaryItemArticleId GameSceneWorld::RemoveRecordPlayerAlbum()
{
    GameSceneWorld & world = *this;
    RecordPlayer * record_player = world.save->farm.farm_house.GetRecordPlayer();
    ShowWorldMapEmptyRecordPlayer(world.data.map.value);
    ArticleStack album = record_player->RemoveAlbum();
    UpdateWorldBackgroundAudio(world);
    return static_cast<MaryItemArticleId>(album.GetArticle().GetId());
}

void GameSceneWorld::OpenDoor(MaryDoorIndex index)
{
    GameSceneWorld & world = *this;
    world.save->map_patch_flags.Set(index);
    RefreshWorldDoorPatch(static_cast<GameSceneSavedMap *>(world.data.map.value), index);
}

void GameSceneWorld::CloseDoor(MaryDoorIndex index)
{
    GameSceneWorld & world = *this;
    world.save->map_patch_flags.Clear(index);
    RefreshWorldDoorPatch(static_cast<GameSceneSavedMap *>(world.data.map.value), index);
}

void GameSceneWorld::RefreshChickenCoopIncubator(MaryChickenCoopIncubatorIndex incubator)
{
    GameSceneWorld & world = *this;
    RefreshWorldMapCoopIncubator(world.data.map.value, incubator);
}

void GameSceneWorld::RedrawRucksackShelfAfterPurchase()
{
    GameSceneWorld & world = *this;
    ClearSupermarketRucksackDisplay(world.data.map.value);
}

void GameSceneWorld::RedrawBlueFeatherShelfAfterPurchase()
{
    GameSceneWorld & world = *this;
    ClearSupermarketBlueFeatherDisplay(world.data.map.value);
}

void GameSceneWorld::vfunc_104()
{
    GameSceneWorld & world = *this;
    QueueFarmhouseStockingTileRefresh(static_cast<GameSceneSavedMap *>(world.data.map.value));
}

MaryItemArticleId GameSceneWorld::SwapRecordPlayerAlbum(MaryItemArticleId article_id)
{
    GameSceneWorld & world = *this;
    RecordPlayer * record_player = world.save->farm.farm_house.GetRecordPlayer();
    ShowWorldMapRecordPlayerWithAlbum(world.data.map.value);
    ArticleStack album = record_player->SetAlbum(Article(article_id));
    UpdateWorldBackgroundAudio(world);
    return static_cast<MaryItemArticleId>(album.GetArticle().GetId());
}

asm_unified(
    ".text\n"
    "    thumb_func_start GrazeNearestMatureGrass\n"
    "GrazeNearestMatureGrass:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x20\n"
    "    mov sl, r0\n"
    "    adds r7, r1, #0\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #4]\n"
    "    mov r8, r0\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #8]\n"
    "    mov ip, r1\n"
    "    movs r4, #0\n"
    "    ldr r0, .L0801DFC8 @ =0x00001038\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .L0801DFCC @ =0x000009DC\n"
    "    adds r2, r0, r2\n"
    "    str r2, [sp, #0x18]\n"
    ".L0801DEDE:\n"
    "    movs r3, #0\n"
    "    adds r6, r4, #1\n"
    "    mov sb, r6\n"
    "    movs r5, #0x8c\n"
    "    lsls r5, r5, #1\n"
    "    movs r0, #0xac\n"
    "    muls r0, r4, r0\n"
    "    ldr r1, [sp, #0x18]\n"
    "    adds r2, r0, r1\n"
    "    lsls r0, r4, #4\n"
    "    adds r0, #0xb8\n"
    "    str r0, [sp, #0x1c]\n"
    ".L0801DEF6:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #0x18\n"
    "    lsrs r0, r0, #0x1a\n"
    "    cmp r0, #0x14\n"
    "    bne .L0801DF3C\n"
    "    lsls r0, r1, #0x14\n"
    "    lsrs r0, r0, #0x1c\n"
    "    cmp r0, #5\n"
    "    bne .L0801DF3C\n"
    "    movs r6, #0\n"
    "    ldrsh r1, [r7, r6]\n"
    "    subs r1, r5, r1\n"
    "    movs r6, #2\n"
    "    ldrsh r0, [r7, r6]\n"
    "    ldr r6, [sp, #0x1c]\n"
    "    subs r0, r6, r0\n"
    "    adds r6, r1, #0\n"
    "    muls r6, r1, r6\n"
    "    adds r1, r6, #0\n"
    "    adds r6, r0, #0\n"
    "    muls r6, r0, r6\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r1, r0\n"
    "    adds r0, r1, #0\n"
    "    mov r6, ip\n"
    "    cmp r6, #0\n"
    "    beq .L0801DF32\n"
    "    ldr r6, [sp, #4]\n"
    "    cmp r1, r6\n"
    "    bge .L0801DF3C\n"
    ".L0801DF32:\n"
    "    movs r1, #1\n"
    "    mov ip, r1\n"
    "    mov r8, r3\n"
    "    str r4, [sp, #8]\n"
    "    str r0, [sp, #4]\n"
    ".L0801DF3C:\n"
    "    adds r5, #0x10\n"
    "    adds r2, #4\n"
    "    adds r3, #1\n"
    "    cmp r3, #0x2a\n"
    "    bls .L0801DEF6\n"
    "    movs r1, #0x2b\n"
    "    mov r4, sb\n"
    "    cmp r4, #0x18\n"
    "    bls .L0801DEDE\n"
    "    mov r2, ip\n"
    "    cmp r2, #0\n"
    "    bne .L0801DF56\n"
    "    b .L0801E072\n"
    ".L0801DF56:\n"
    "    ldr r0, .L0801DFC8 @ =0x00001038\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .L0801DFCC @ =0x000009DC\n"
    "    adds r0, r0, r3\n"
    "    ldr r6, [sp, #8]\n"
    "    muls r1, r6, r1\n"
    "    mov r7, r8\n"
    "    adds r4, r7, r1\n"
    "    lsls r1, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    bl CutWithSickle__9FieldPlot\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    mov r0, sl\n"
    "    bl _call_via_r1\n"
    "    cmp r0, #2\n"
    "    bne .L0801E06E\n"
    "    lsls r0, r7, #1\n"
    "    adds r0, #0x22\n"
    "    str r0, [sp, #0xc]\n"
    "    lsls r0, r6, #1\n"
    "    mov r2, sl\n"
    "    ldr r2, [r2, #4]\n"
    "    str r2, [sp, #0x10]\n"
    "    adds r0, #0x14\n"
    "    mov sb, r0\n"
    "    adds r5, r4, #0\n"
    "    subs r5, #0x2b\n"
    "    adds r4, r6, #0\n"
    "    subs r4, #1\n"
    "    movs r3, #2\n"
    "    str r3, [sp, #0x14]\n"
    ".L0801DF9E:\n"
    "    ldr r0, .L0801DFC8 @ =0x00001038\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .L0801DFCC @ =0x000009DC\n"
    "    adds r1, r0, r6\n"
    "    movs r0, #0\n"
    "    mov r7, r8\n"
    "    cmp r7, #0\n"
    "    blt .L0801DFBE\n"
    "    cmp r4, #0\n"
    "    blt .L0801DFBE\n"
    "    cmp r7, #0x2a\n"
    "    bgt .L0801DFBE\n"
    "    cmp r4, #0x18\n"
    "    bgt .L0801DFBE\n"
    "    movs r0, #1\n"
    ".L0801DFBE:\n"
    "    cmp r0, #0\n"
    "    beq .L0801DFD0\n"
    "    lsls r0, r5, #2\n"
    "    adds r3, r1, r0\n"
    "    b .L0801DFD2\n"
    "    .align 2, 0\n"
    ".L0801DFC8: .word 0x00001038\n"
    ".L0801DFCC: .word 0x000009DC\n"
    ".L0801DFD0:\n"
    "    movs r3, #0\n"
    ".L0801DFD2:\n"
    "    adds r6, r3, #0\n"
    "    cmp r6, #0\n"
    "    beq .L0801E05C\n"
    "    ldr r0, .L0801E014 @ =0x00001038\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .L0801E018 @ =0x000009DC\n"
    "    adds r2, r0, r1\n"
    "    adds r3, r4, #0\n"
    "    lsls r0, r5, #2\n"
    "    adds r0, r0, r2\n"
    "    mov ip, r0\n"
    "    adds r0, r4, #1\n"
    "    movs r1, #0\n"
    "    mov r7, r8\n"
    "    cmp r7, #0\n"
    "    blt .L0801E002\n"
    "    cmp r0, #0\n"
    "    blt .L0801E002\n"
    "    cmp r7, #0x2a\n"
    "    bgt .L0801E002\n"
    "    cmp r0, #0x18\n"
    "    bgt .L0801E002\n"
    "    movs r1, #1\n"
    ".L0801E002:\n"
    "    cmp r1, #0\n"
    "    beq .L0801E01C\n"
    "    movs r1, #0x2b\n"
    "    muls r0, r1, r0\n"
    "    add r0, r8\n"
    "    lsls r0, r0, #2\n"
    "    adds r1, r2, r0\n"
    "    b .L0801E01E\n"
    "    .align 2, 0\n"
    ".L0801E014: .word 0x00001038\n"
    ".L0801E018: .word 0x000009DC\n"
    ".L0801E01C:\n"
    "    movs r1, #0\n"
    ".L0801E01E:\n"
    "    subs r0, r3, #1\n"
    "    movs r3, #0\n"
    "    mov r7, r8\n"
    "    cmp r7, #0\n"
    "    blt .L0801E036\n"
    "    cmp r0, #0\n"
    "    blt .L0801E036\n"
    "    cmp r7, #0x2a\n"
    "    bgt .L0801E036\n"
    "    cmp r0, #0x18\n"
    "    bgt .L0801E036\n"
    "    movs r3, #1\n"
    ".L0801E036:\n"
    "    cmp r3, #0\n"
    "    beq .L0801E046\n"
    "    movs r3, #0x2b\n"
    "    muls r0, r3, r0\n"
    "    add r0, r8\n"
    "    lsls r0, r0, #2\n"
    "    adds r2, r2, r0\n"
    "    b .L0801E048\n"
    ".L0801E046:\n"
    "    movs r2, #0\n"
    ".L0801E048:\n"
    "    mov r0, ip\n"
    "    bl GetOverlayTiles__C9FieldPlotPC9FieldPlotT1\n"
    "    str r0, [sp]\n"
    "    ldr r0, [sp, #0x10]\n"
    "    ldr r1, [sp, #0xc]\n"
    "    mov r2, sb\n"
    "    adds r3, r6, #0\n"
    "    bl RefreshFieldPlotTiles\n"
    ".L0801E05C:\n"
    "    movs r6, #2\n"
    "    add sb, r6\n"
    "    adds r5, #0x2b\n"
    "    adds r4, #1\n"
    "    ldr r7, [sp, #0x14]\n"
    "    subs r7, #1\n"
    "    str r7, [sp, #0x14]\n"
    "    cmp r7, #0\n"
    "    bge .L0801DF9E\n"
    ".L0801E06E:\n"
    "    movs r0, #1\n"
    "    b .L0801E074\n"
    ".L0801E072:\n"
    "    movs r0, #0\n"
    ".L0801E074:\n"
    "    add sp, #0x20\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "\n"
    "    .global RecoverWorldEntitiesForNewDay\n"
    "    .thumb_func\n"
    "RecoverWorldEntitiesForNewDay:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x4c\n"
    "    str r0, [sp, #0x40]\n"
    "    bl ClearWeedsUnderFarmEntities\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x44]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0x48]\n"
    ".Lraw_game_state_9517_8:\n"
    "    ldr r2, [sp, #0x48]\n"
    "    mov sb, r2\n"
    "    ldr r3, [sp, #0x40]\n"
    "    ldr r0, [r3]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r3, #0\n"
    "    ldr r1, [sp, #0x48]\n"
    "    bl _call_via_r2\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    bne .Lraw_game_state_9520_8\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9520_8:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    "    ldr r0, [sp, #0x48]\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x28\n"
    "    bls .Lraw_game_state_9521_6\n"
    "    b .L0801E29C\n"
    ".Lraw_game_state_9521_6:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Lraw_game_state_9522_0\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".Lraw_game_state_9522_0: .word .L0801E0D4\n"
    ".L0801E0D4: .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E29C\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E29C\n"
    "    .word .L0801E29C\n"
    "    .word .L0801E29C\n"
    "    .word .L0801E29C\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E178\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    "    .word .L0801E18A\n"
    ".L0801E178:\n"
    "    ldr r1, [sp, #0x40]\n"
    "    ldr r2, .Lraw_game_state_9576_8\n"
    "    adds r0, r1, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r0, [r0, #8]\n"
    "    subs r0, #3\n"
    "    cmp r0, #1\n"
    "    bhi .L0801E18A\n"
    "    b .Lraw_game_state_9603_4\n"
    ".L0801E18A:\n"
    "    ldrh r2, [r7, #4]\n"
    "    movs r0, #0x8d\n"
    "    lsls r0, r0, #2\n"
    "    cmp r2, r0\n"
    "    bne .Lraw_game_state_9570_6\n"
    "    b .Lraw_game_state_9603_4\n"
    ".Lraw_game_state_9570_6:\n"
    "    ldr r3, [sp, #0x40]\n"
    "    ldr r5, [r3, #4]\n"
    "    ldr r0, [r5]\n"
    "    cmp r2, r0\n"
    "    bne .Lraw_game_state_9576_12\n"
    "    ldr r0, [r5, #4]\n"
    "    bl GetMapData\n"
    "    ldrh r5, [r0, #0x20]\n"
    "    ldrh r6, [r0, #0x22]\n"
    "    ldr r0, [sp, #0x40]\n"
    "    ldr r4, [r0, #4]\n"
    "    ldr r0, [r4, #4]\n"
    "    bl GetMapData\n"
    "    movs r2, #0\n"
    "    ldr r0, [r4, #0x2c]\n"
    "    add r1, sp, #4\n"
    "    str r0, [sp, #4]\n"
    "    str r2, [sp, #8]\n"
    "    strh r5, [r1, #8]\n"
    "    strh r6, [r1, #0xa]\n"
    "    ldr r1, [r7, #0x14]\n"
    "    add r4, sp, #0x18\n"
    "    b .Lraw_game_state_9578_12\n"
    ".Lraw_game_state_9576_8: .word 0x00001038\n"
    ".Lraw_game_state_9576_12:\n"
    "    cmp r2, #2\n"
    "    bne .Lraw_game_state_9584_12\n"
    "    add r3, sp, #4\n"
    "    ldr r1, [sp, #0x40]\n"
    "    ldr r2, .Lraw_game_state_9584_8\n"
    "    adds r0, r1, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0x80\n"
    "    movs r2, #0x58\n"
    "    str r0, [sp, #4]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #8]\n"
    "    strh r1, [r3, #8]\n"
    "    strh r2, [r3, #0xa]\n"
    "    ldr r1, [r7, #0x14]\n"
    "    add r4, sp, #0x20\n"
    ".Lraw_game_state_9578_12:\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r7, #0\n"
    "    bl _call_via_r2\n"
    "    add r0, sp, #4\n"
    "    adds r1, r4, #0\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .L0801E29C\n"
    "    b .Lraw_game_state_9603_4\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_9584_8: .word 0x00001050\n"
    ".Lraw_game_state_9584_12:\n"
    "    add r3, sp, #4\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    "    ldr r1, .Lraw_game_state_9604_8\n"
    "    adds r0, r1, #0\n"
    "    ands r2, r0\n"
    "    ldrh r1, [r3]\n"
    "    ldr r4, .Lraw_game_state_9604_12\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strh r0, [r3]\n"
    "    ldrb r1, [r3, #1]\n"
    "    movs r2, #3\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r1\n"
    "    strb r0, [r3, #1]\n"
    "    ldrh r1, [r3, #2]\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r1\n"
    "    strh r0, [r3, #2]\n"
    "    ldrb r0, [r3, #3]\n"
    "    ands r2, r0\n"
    "    strb r2, [r3, #3]\n"
    "    ldrh r0, [r3, #4]\n"
    "    ands r4, r0\n"
    "    strh r4, [r3, #4]\n"
    "    movs r0, #0x1e\n"
    "    str r0, [sp]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r3, #0\n"
    "    movs r2, #3\n"
    "    movs r3, #0\n"
    "    bl SetLocation__17GameSceneWorldMapRC8LocationiUiUi\n"
    "    movs r2, #1\n"
    "    str r2, [sp, #0x44]\n"
    "    ldr r3, [sp, #0x40]\n"
    "    ldr r0, [r3, #4]\n"
    "    ldr r0, [r0, #4]\n"
    "    bl GetMapData\n"
    "    ldrh r5, [r0, #0x20]\n"
    "    ldrh r6, [r0, #0x22]\n"
    "    ldr r0, [sp, #0x40]\n"
    "    ldr r4, [r0, #4]\n"
    "    ldr r0, [r4, #4]\n"
    "    bl GetMapData\n"
    "    ldr r0, [r4, #0x2c]\n"
    "    add r1, sp, #4\n"
    "    str r0, [sp, #4]\n"
    "    mov r2, r8\n"
    "    str r2, [sp, #8]\n"
    "    strh r5, [r1, #8]\n"
    "    strh r6, [r1, #0xa]\n"
    "    ldr r1, [r7, #0x14]\n"
    "    add r4, sp, #0x28\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r7, #0\n"
    "    bl _call_via_r2\n"
    "    add r0, sp, #4\n"
    "    adds r1, r4, #0\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .L0801E29C\n"
    "    movs r3, #1\n"
    "    mov sl, r3\n"
    ".L0801E29C:\n"
    "    mov r0, sl\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_game_state_9603_4\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9603_4:\n"
    "    mov r0, sb\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x28\n"
    "    bls .Lraw_game_state_9603_14\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9603_14:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Lraw_game_state_9605_0\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".Lraw_game_state_9604_8: .word 0x000003FF\n"
    ".Lraw_game_state_9604_12: .word 0xFFFFFC00\n"
    ".Lraw_game_state_9605_0: .word .L0801E2C4\n"
    ".L0801E2C4: .word .L0801E368\n"
    "    .word .L0801E3B0\n"
    "    .word .L0801E630\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E3DC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E4EC\n"
    "    .word .L0801E630\n"
    "    .word .L0801E630\n"
    "    .word .L0801E630\n"
    "    .word .L0801E630\n"
    "    .word .L0801E604\n"
    "    .word .L0801E612\n"
    "    .word .L0801E4BC\n"
    "    .word .L0801E4BC\n"
    "    .word .L0801E4BC\n"
    "    .word .L0801E4BC\n"
    "    .word .L0801E4BC\n"
    "    .word .L0801E4BC\n"
    "    .word .L0801E4BC\n"
    "    .word .L0801E4BC\n"
    ".L0801E368:\n"
    "    cmp r7, #0\n"
    "    bne .Lraw_game_state_9649_6\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9649_6:\n"
    "    add r1, sp, #0x10\n"
    "    movs r3, #2\n"
    "    ldrh r2, [r1]\n"
    "    ldr r4, .Lraw_game_state_9653_12\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r3\n"
    "    strh r0, [r1]\n"
    "    movs r5, #0xf8\n"
    "    ldrb r3, [r1, #1]\n"
    "    movs r2, #3\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r5\n"
    "    strb r0, [r1, #1]\n"
    "    movs r5, #5\n"
    "    ldrh r3, [r1, #2]\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r5\n"
    "    strh r0, [r1, #2]\n"
    "    ldrb r0, [r1, #3]\n"
    "    ands r2, r0\n"
    "    movs r0, #0x48\n"
    "    orrs r2, r0\n"
    "    strb r2, [r1, #3]\n"
    "    movs r2, #1\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r4, r0\n"
    "    orrs r4, r2\n"
    "    b .Lraw_game_state_9705_6\n"
    ".Lraw_game_state_9653_12: .word 0xFFFFFC00\n"
    ".L0801E3B0:\n"
    "    cmp r7, #0\n"
    "    bne .Lraw_game_state_9655_6\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9655_6:\n"
    "    add r1, sp, #0xc\n"
    "    movs r6, #2\n"
    "    ldrh r2, [r1]\n"
    "    ldr r4, .Lraw_game_state_9657_8\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r6\n"
    "    strh r0, [r1]\n"
    "    movs r5, #0xc0\n"
    "    ldrb r3, [r1, #1]\n"
    "    movs r2, #3\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r5\n"
    "    strb r0, [r1, #1]\n"
    "    movs r5, #0xb\n"
    "    b .Lraw_game_state_9703_12\n"
    ".Lraw_game_state_9657_8: .word 0xFFFFFC00\n"
    ".L0801E3DC:\n"
    "    cmp r7, #0\n"
    "    bne .Lraw_game_state_9660_2\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9660_2:\n"
    "    ldrh r1, [r7, #4]\n"
    "    cmp r1, #0x11\n"
    "    beq .Lraw_game_state_9661_0\n"
    "    movs r0, #0x8d\n"
    "    lsls r0, r0, #2\n"
    "    cmp r1, r0\n"
    "    bne .Lraw_game_state_9671_12\n"
    ".Lraw_game_state_9661_0:\n"
    "    mov r2, sb\n"
    "    subs r2, #0x2e\n"
    "    ldr r1, [sp, #0x40]\n"
    "    ldr r3, .Lraw_game_state_9671_4\n"
    "    adds r0, r1, r3\n"
    "    ldr r1, [r0]\n"
    "    movs r0, #0x82\n"
    "    lsls r0, r0, #3\n"
    "    adds r1, r1, r0\n"
    "    add r0, sp, #0x30\n"
    "    bl method_0800C6F0__C4CoopUi\n"
    "    ldr r0, [sp, #0x30]\n"
    "    str r0, [sp, #0x34]\n"
    "    add r0, sp, #0x34\n"
    "    movs r1, #0\n"
    "    ldrsh r6, [r0, r1]\n"
    "    movs r3, #2\n"
    "    ldrsh r2, [r0, r3]\n"
    "    mov r8, r2\n"
    "    add r1, sp, #0xc\n"
    "    movs r3, #0x11\n"
    "    ldrh r2, [r1]\n"
    "    ldr r5, .Lraw_game_state_9671_8\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r3\n"
    "    strh r0, [r1]\n"
    "    lsls r6, r6, #0x10\n"
    "    lsrs r2, r6, #0x10\n"
    "    movs r0, #0x3f\n"
    "    mov sb, r0\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r4, [r1, #1]\n"
    "    movs r3, #3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r4\n"
    "    orrs r0, r2\n"
    "    strb r0, [r1, #1]\n"
    "    lsrs r6, r6, #0x16\n"
    "    ldrh r2, [r1, #2]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r6\n"
    "    strh r0, [r1, #2]\n"
    "    mov r2, r8\n"
    "    lsls r2, r2, #0x10\n"
    "    mov r8, r2\n"
    "    lsrs r0, r2, #0x10\n"
    "    mov r2, sb\n"
    "    ands r0, r2\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r2, [r1, #3]\n"
    "    ands r3, r2\n"
    "    orrs r3, r0\n"
    "    strb r3, [r1, #3]\n"
    "    mov r3, r8\n"
    "    lsrs r3, r3, #0x16\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r5, r0\n"
    "    orrs r5, r3\n"
    "    strh r5, [r1, #4]\n"
    "    add r5, sp, #4\n"
    "    movs r4, #1\n"
    "    b .Lraw_game_state_9705_12\n"
    ".Lraw_game_state_9671_4: .word 0x00001038\n"
    ".Lraw_game_state_9671_8: .word 0xFFFFFC00\n"
    ".Lraw_game_state_9671_12:\n"
    "    add r1, sp, #0xc\n"
    "    movs r5, #2\n"
    "    ldrh r2, [r1]\n"
    "    ldr r4, .Lraw_game_state_9675_8\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r5\n"
    "    strh r0, [r1]\n"
    "    ldrb r2, [r1, #1]\n"
    "    movs r3, #3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r2\n"
    "    movs r2, #0x3c\n"
    "    orrs r0, r2\n"
    "    strb r0, [r1, #1]\n"
    "    ldrh r2, [r1, #2]\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r5\n"
    "    strh r0, [r1, #2]\n"
    "    ldrb r0, [r1, #3]\n"
    "    ands r3, r0\n"
    "    movs r0, #0x30\n"
    "    orrs r3, r0\n"
    "    strb r3, [r1, #3]\n"
    "    movs r2, #8\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r4, r0\n"
    "    orrs r4, r2\n"
    "    b .Lraw_game_state_9705_6\n"
    ".Lraw_game_state_9675_8: .word 0xFFFFFC00\n"
    ".L0801E4BC:\n"
    "    cmp r7, #0\n"
    "    bne .Lraw_game_state_9678_2\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9678_2:\n"
    "    ldr r1, [sp, #0x40]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #0x3c]\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    bl _call_via_r2\n"
    "    ldr r2, [sp, #0x40]\n"
    "    ldr r3, .Lraw_game_state_9683_2\n"
    "    adds r0, r2, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    mov r1, sb\n"
    "    subs r1, #0x4c\n"
    "    bl method_0800C9B8__4CoopUi\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9683_2: .word 0x00001038\n"
    ".L0801E4EC:\n"
    "    cmp r7, #0\n"
    "    bne .Lraw_game_state_9686_2\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9686_2:\n"
    "    ldrh r1, [r7, #4]\n"
    "    cmp r1, #0x25\n"
    "    beq .Lraw_game_state_9687_0\n"
    "    movs r0, #0x8d\n"
    "    lsls r0, r0, #2\n"
    "    cmp r1, r0\n"
    "    bne .Lraw_game_state_9701_12\n"
    ".Lraw_game_state_9687_0:\n"
    "    movs r2, #0x36\n"
    "    rsbs r2, r2, #0\n"
    "    add r2, sb\n"
    "    mov sl, r2\n"
    "    ldr r3, [sp, #0x40]\n"
    "    ldr r1, .Lraw_game_state_9701_4\n"
    "    adds r0, r3, r1\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xbe\n"
    "    lsls r2, r2, #3\n"
    "    adds r1, r1, r2\n"
    "    add r0, sp, #0x38\n"
    "    mov r2, sl\n"
    "    bl method_0800D074__C4BarnUi\n"
    "    ldr r0, [sp, #0x38]\n"
    "    str r0, [sp, #0x3c]\n"
    "    add r0, sp, #0x3c\n"
    "    movs r3, #0\n"
    "    ldrsh r6, [r0, r3]\n"
    "    movs r2, #2\n"
    "    ldrsh r1, [r0, r2]\n"
    "    mov r8, r1\n"
    "    add r1, sp, #0xc\n"
    "    movs r3, #0x25\n"
    "    ldrh r2, [r1]\n"
    "    ldr r5, .Lraw_game_state_9701_8\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r3\n"
    "    strh r0, [r1]\n"
    "    lsls r6, r6, #0x10\n"
    "    lsrs r2, r6, #0x10\n"
    "    movs r3, #0x3f\n"
    "    mov sb, r3\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r4, [r1, #1]\n"
    "    movs r3, #3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r4\n"
    "    orrs r0, r2\n"
    "    strb r0, [r1, #1]\n"
    "    lsrs r6, r6, #0x16\n"
    "    ldrh r2, [r1, #2]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r6\n"
    "    strh r0, [r1, #2]\n"
    "    mov r0, r8\n"
    "    lsls r0, r0, #0x10\n"
    "    mov r8, r0\n"
    "    lsrs r0, r0, #0x10\n"
    "    mov r2, sb\n"
    "    ands r0, r2\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r2, [r1, #3]\n"
    "    ands r3, r2\n"
    "    orrs r3, r0\n"
    "    strb r3, [r1, #3]\n"
    "    mov r3, r8\n"
    "    lsrs r3, r3, #0x16\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r5, r0\n"
    "    orrs r5, r3\n"
    "    strh r5, [r1, #4]\n"
    "    mov r0, sl\n"
    "    lsrs r0, r0, #2\n"
    "    mov sl, r0\n"
    "    movs r0, #1\n"
    "    mov r2, sl\n"
    "    ands r2, r0\n"
    "    mov sl, r2\n"
    "    add r4, sp, #4\n"
    "    adds r0, r4, #0\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    mov r3, sl\n"
    "    strb r3, [r4, #6]\n"
    "    b .Lraw_game_state_9707_2\n"
    "    .align 2, 0\n"
    ".Lraw_game_state_9701_4: .word 0x00001038\n"
    ".Lraw_game_state_9701_8: .word 0xFFFFFC00\n"
    ".Lraw_game_state_9701_12:\n"
    "    add r1, sp, #0xc\n"
    "    movs r6, #2\n"
    "    ldrh r2, [r1]\n"
    "    ldr r4, .Lraw_game_state_9710_0\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r6\n"
    "    strh r0, [r1]\n"
    "    movs r5, #0xe0\n"
    "    ldrb r3, [r1, #1]\n"
    "    movs r2, #3\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r5\n"
    "    strb r0, [r1, #1]\n"
    "    movs r5, #7\n"
    ".Lraw_game_state_9703_12:\n"
    "    ldrh r3, [r1, #2]\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r5\n"
    "    strh r0, [r1, #2]\n"
    "    ldrb r0, [r1, #3]\n"
    "    ands r2, r0\n"
    "    movs r0, #0x10\n"
    "    orrs r2, r0\n"
    "    strb r2, [r1, #3]\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r4, r0\n"
    "    orrs r4, r6\n"
    ".Lraw_game_state_9705_6:\n"
    "    strh r4, [r1, #4]\n"
    "    add r5, sp, #4\n"
    "    movs r4, #0\n"
    ".Lraw_game_state_9705_12:\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    strb r4, [r5, #6]\n"
    ".Lraw_game_state_9707_2:\n"
    "    adds r0, r7, #0\n"
    "    add r1, sp, #4\n"
    "    bl SetLocation__12AActorEntityRC13ActorLocation\n"
    "    b .L0801E630\n"
    ".Lraw_game_state_9710_0: .word 0xFFFFFC00\n"
    ".L0801E604:\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #2\n"
    "    movs r2, #0xe0\n"
    "    movs r3, #0xa8\n"
    "    bl SetLocation__7AEntityUiii\n"
    "    b .L0801E630\n"
    ".L0801E612:\n"
    "    ldr r1, [sp, #0x40]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #0x3c]\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    bl _call_via_r2\n"
    "    ldr r2, [sp, #0x40]\n"
    "    ldr r3, .Lraw_game_state_9728_4\n"
    "    adds r0, r2, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .Lraw_game_state_9728_8\n"
    "    adds r0, r0, r1\n"
    "    bl ClearDogBallOwnership__6Farmer\n"
    ".L0801E630:\n"
    "    ldr r2, [sp, #0x48]\n"
    "    adds r2, #1\n"
    "    str r2, [sp, #0x48]\n"
    "    cmp r2, #0x63\n"
    "    bgt .Lraw_game_state_9721_12\n"
    "    b .Lraw_game_state_9517_8\n"
    ".Lraw_game_state_9721_12:\n"
    "    ldr r3, [sp, #0x44]\n"
    "    cmp r3, #0\n"
    "    beq .Lraw_game_state_9727_0\n"
    "    ldr r0, [sp, #0x40]\n"
    "    ldr r4, [r0]\n"
    "    adds r4, #0xb4\n"
    "    ldr r1, .Lraw_game_state_9728_4\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, .Lraw_game_state_9728_8\n"
    "    adds r1, r1, r2\n"
    "    add r0, sp, #4\n"
    "    bl GetLocation__C6Farmer\n"
    "    ldr r3, [r4]\n"
    "    ldr r0, [sp, #0x40]\n"
    "    add r1, sp, #4\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    ".Lraw_game_state_9727_0:\n"
    "    add sp, #0x4c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    ".Lraw_game_state_9728_4: .word 0x00001038\n"
    ".Lraw_game_state_9728_8: .word 0x00001BD8\n"
    "\n"
);


enum CoopEggEntitySlot
{
    COOP_EGG_ENTITY_SLOT_1 = 76,
    COOP_EGG_ENTITY_SLOT_2,
    COOP_EGG_ENTITY_SLOT_3,
    COOP_EGG_ENTITY_SLOT_4,
    COOP_EGG_ENTITY_SLOT_5,
    COOP_EGG_ENTITY_SLOT_6,
    COOP_EGG_ENTITY_SLOT_7,
    COOP_EGG_ENTITY_SLOT_8,
};

static inline void RelocateFarmHouseEntity(AEntity * entity,
    FarmHouseEntityPosition const * positions, u32 position_count)
{
    if (entity != nullptr) {
        u32 index = static_cast<u32>(rand()) % position_count;
        FarmHouseEntityPosition const & position = positions[index];
        entity->SetLocation(MAP_FARMHOUSE, position.x, position.y);
    }
}

EC void RepositionBlockedFarmHouseEntities(GameSceneWorld & world)
{
    FarmHouseEntityPosition const * positions;
    u32 position_count;
    i32 map_data_id = world.data.map.value->map_data_id;
    switch (map_data_id) {
    case MAP_DATA_FARMHOUSE:
        positions = gFarmHouseOriginalRelocationPositions;
        position_count = 5;
        break;
    case MAP_DATA_FARMHOUSE_UPGRADE_1:
        positions = gFarmHouseFirstExtensionRelocationPositions;
        position_count = 6;
        break;
    case MAP_DATA_FARMHOUSE_UPGRADE_2:
        positions = gFarmHouseSecondExtensionRelocationPositions;
        position_count = 6;
        break;
    default:
        return;
    }

    MapData const * descriptor = GetMapData(map_data_id);
    u32 width = descriptor->width;
    u32 height = descriptor->height;
    GameSceneWorldMap * active = world.data.map.value;
    // The active-grid lookup is also performed during normal terrain retrieval.
    GetMapData(active->map_data_id);
    u8 const * indices = nullptr;
    FieldRenderTileAttributes const * attributes = active->tile_attributes;
    MapTerrainView terrain(attributes, indices, width, height);

    for (i32 slot = 0; slot < static_cast<i32>(ARRAY_COUNT(world.data.entities)); ++slot) {
        u32 entity_id = slot;
        AEntity * entity = world.GetEntity(entity_id);
        if (entity == nullptr)
            continue;

        bool blocked = false;
        switch (slot) {
        case ENTITY_FARM_DOG:
        case ENTITY_ANIMAL_CHICKEN_SLOT_1:
        case ENTITY_ANIMAL_CHICKEN_SLOT_2:
        case ENTITY_ANIMAL_CHICKEN_SLOT_3:
        case ENTITY_ANIMAL_CHICKEN_SLOT_4:
        case ENTITY_ANIMAL_CHICKEN_SLOT_5:
        case ENTITY_ANIMAL_CHICKEN_SLOT_6:
        case ENTITY_ANIMAL_CHICKEN_SLOT_7:
        case ENTITY_ANIMAL_CHICKEN_SLOT_8:
        case ENTITY_BASKET:
        case ENTITY_BALL:
        case COOP_EGG_ENTITY_SLOT_1:
        case COOP_EGG_ENTITY_SLOT_2:
        case COOP_EGG_ENTITY_SLOT_3:
        case COOP_EGG_ENTITY_SLOT_4:
        case COOP_EGG_ENTITY_SLOT_5:
        case COOP_EGG_ENTITY_SLOT_6:
        case COOP_EGG_ENTITY_SLOT_7:
        case COOP_EGG_ENTITY_SLOT_8:
            if (entity->GetMap() == MAP_FARMHOUSE) {
                Box bounds = entity->GetBox();
                if (IsMapTerrainBoxBlocked(terrain, bounds))
                    blocked = true;
            }
            break;
        }
        if (!blocked)
            continue;

        switch (entity_id) {
        case ENTITY_FARM_DOG:
        case ENTITY_ANIMAL_CHICKEN_SLOT_1:
        case ENTITY_ANIMAL_CHICKEN_SLOT_2:
        case ENTITY_ANIMAL_CHICKEN_SLOT_3:
        case ENTITY_ANIMAL_CHICKEN_SLOT_4:
        case ENTITY_ANIMAL_CHICKEN_SLOT_5:
        case ENTITY_ANIMAL_CHICKEN_SLOT_6:
        case ENTITY_ANIMAL_CHICKEN_SLOT_7:
        case ENTITY_ANIMAL_CHICKEN_SLOT_8:
        case ENTITY_BASKET:
        case ENTITY_BALL:
        default:
            RelocateFarmHouseEntity(entity, positions, position_count);
            break;
        case COOP_EGG_ENTITY_SLOT_1:
        case COOP_EGG_ENTITY_SLOT_2:
        case COOP_EGG_ENTITY_SLOT_3:
        case COOP_EGG_ENTITY_SLOT_4:
        case COOP_EGG_ENTITY_SLOT_5:
        case COOP_EGG_ENTITY_SLOT_6:
        case COOP_EGG_ENTITY_SLOT_7:
        case COOP_EGG_ENTITY_SLOT_8:
            if (entity != nullptr) {
                world.RemoveEntity(entity_id);
                world.save->farm.coop.method_0800C9B8(entity_id - COOP_EGG_ENTITY_SLOT_1);
            }
            break;
        }
    }
}


// Remove weeds from plots covered by farm entities, then refresh the terrain.
extern "C" void ClearWeedsUnderFarmEntities(GameSceneWorld & world)
{
    enum { WEED_PLOT_TYPE = 0x15 };
    bool changed = false;
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(world.data.entities)); ++index) {
        AEntity * entity = world.GetEntity(index);
        if (entity && entity->GetMap() == MAP_FARM) {
            Box entity_bounds = entity->GetBox();
            Box coverage;
            coverage = entity_bounds;
            Box const & bounds = coverage;
            i32 left = std::max(0, ((bounds.x1 >> 3) - 34) >> 1);
            i32 right = std::min(Farm::FIELD_WIDTH - 1, (((bounds.x2 - 1) >> 3) - 34) >> 1);
            i32 top = std::max(0, ((bounds.y1 >> 3) - 22) >> 1);
            i32 bottom = std::min(Farm::FIELD_HEIGHT - 1, (((bounds.y2 - 1) >> 3) - 22) >> 1);
            for (i32 y = top; y <= bottom; ++y) {
                for (i32 x = left; x <= right; ++x) {
                    FieldPlot & plot = world.save->farm.field.PlotAt(x, y);
                    if (plot.GetContentsType() == WEED_PLOT_TYPE) {
                        plot.PickUpContents();
                        changed = true;
                    }
                }
            }
        }
    }
    if (changed) {
        GameSceneWorldMap * map = world.data.map.value;
        if (map->map == MAP_FARM) {
            map->RefreshAppearance(world.time_of_day_period,
                world.time_palette_blend, 30 - world.time_palette_blend);
        } else {
            FieldRenderTileAttributes * attributes = world.farm_tile_attributes;
            Farm & farm = world.save->farm;
            bool winter = GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER;
            InitializeFarmTerrain(attributes, farm, winter);
        }
    }
}

asm_unified(
    ".text\n"
    "    thumb_func_start AdvanceWorldClockTo\n"
    "AdvanceWorldClockTo:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    ldr r4, .Lworld_clock_ebb0 @ =0xFFFFFCB0\n"
    "    add sp, r4\n"
    "    adds r7, r0, #0\n"
    "    str r1, [sp, #0x330]\n"
    "    ldr r1, .Lworld_clock_ebb4 @ =0x00001038\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x12\n"
    "    str r0, [sp, #0x334]\n"
    "    ldr r3, .Lworld_clock_ebb8 @ =0x0000103C\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    str r0, [sp, #0x338]\n"
    "    cmp r0, #0\n"
    "    beq .Lworld_clock_ead8\n"
    "    ldr r0, [r7]\n"
    "    movs r4, #0x94\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r0, r4\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    ".Lworld_clock_ead8:\n"
    "    adds r5, r7, #0\n"
    "    adds r5, #8\n"
    "    str r5, [sp, #0x33c]\n"
    "    movs r0, #0xcc\n"
    "    lsls r0, r0, #1\n"
    "    adds r0, r7, r0\n"
    "    str r0, [sp, #0x340]\n"
    "    adds r4, r5, #0\n"
    "    adds r6, r4, #0\n"
    "    movs r3, #0xca\n"
    "    lsls r3, r3, #2\n"
    "    add r3, sp\n"
    "    mov r8, r3\n"
    "    cmp r6, r0\n"
    "    beq .Lworld_clock_eb0e\n"
    ".Lworld_clock_eaf6:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0\n"
    "    beq .Lworld_clock_eb06\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    ".Lworld_clock_eb06:\n"
    "    adds r4, #4\n"
    "    ldr r0, [sp, #0x340]\n"
    "    cmp r4, r0\n"
    "    bne .Lworld_clock_eaf6\n"
    ".Lworld_clock_eb0e:\n"
    "    movs r0, #0\n"
    "    str r0, [sp]\n"
    "    movs r3, #0\n"
    "    adds r4, r6, #0\n"
    "    ldr r2, .Lworld_clock_ebbc @ =gWorldSubminuteTickEntitySlots\n"
    ".Lworld_clock_eb18:\n"
    "    ldr r0, [r2]\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .Lworld_clock_eb3c\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #0x63\n"
    "    bhi .Lworld_clock_eb3c\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    add r0, sp\n"
    "    cmp r0, #0\n"
    "    beq .Lworld_clock_eb36\n"
    "    str r1, [r0]\n"
    ".Lworld_clock_eb36:\n"
    "    ldr r0, [sp]\n"
    "    adds r0, #1\n"
    "    str r0, [sp]\n"
    ".Lworld_clock_eb3c:\n"
    "    adds r2, #4\n"
    "    adds r3, #1\n"
    "    cmp r3, #9\n"
    "    bls .Lworld_clock_eb18\n"
    "    ldr r0, [sp]\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    add r0, sp\n"
    "    mov sb, r0\n"
    "    movs r2, #0xca\n"
    "    lsls r2, r2, #1\n"
    "    mov r3, sp\n"
    "    adds r1, r3, r2\n"
    "    movs r0, #0\n"
    "    str r0, [r1]\n"
    "    movs r5, #0\n"
    "    ldr r4, .Lworld_clock_ebc0 @ =gWorldMinuteTickEntitySlots\n"
    ".Lworld_clock_eb5e:\n"
    "    ldr r0, [r4]\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .Lworld_clock_eb86\n"
    "    mov r0, sp\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [r1]\n"
    "    cmp r0, #0x63\n"
    "    bhi .Lworld_clock_eb86\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    adds r0, r1, r0\n"
    "    cmp r0, #0\n"
    "    beq .Lworld_clock_eb80\n"
    "    str r3, [r0]\n"
    ".Lworld_clock_eb80:\n"
    "    ldr r0, [r1]\n"
    "    adds r0, #1\n"
    "    str r0, [r1]\n"
    ".Lworld_clock_eb86:\n"
    "    adds r4, #4\n"
    "    adds r5, #1\n"
    "    cmp r5, #0x23\n"
    "    bls .Lworld_clock_eb5e\n"
    "    add r1, sp, #0x194\n"
    "    ldr r0, [r1]\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #0x344]\n"
    "    movs r1, #0\n"
    "    add r0, sp, #0x328\n"
    "    str r1, [r0]\n"
    "    mov r3, r8\n"
    "    strb r1, [r3, #4]\n"
    "    movs r4, #0x82\n"
    "    lsls r4, r4, #5\n"
    "    adds r6, r7, r4\n"
    "    movs r5, #3\n"
    "    mov sl, r5\n"
    "    b .Lworld_clock_ebe2\n"
    "    .align 2, 0\n"
    ".Lworld_clock_ebb0: .word 0xFFFFFCB0\n"
    ".Lworld_clock_ebb4: .word 0x00001038\n"
    ".Lworld_clock_ebb8: .word 0x0000103C\n"
    ".Lworld_clock_ebbc: .word gWorldSubminuteTickEntitySlots\n"
    ".Lworld_clock_ebc0: .word gWorldMinuteTickEntitySlots\n"
    ".Lworld_clock_ebc4:\n"
    "    movs r0, #0\n"
    "    mov r1, r8\n"
    "    strb r0, [r1, #4]\n"
    "    b .Lworld_clock_ebe2\n"
    ".Lworld_clock_ebcc:\n"
    "    add r4, sp, #4\n"
    "    cmp r4, sb\n"
    "    beq .Lworld_clock_ebe2\n"
    ".Lworld_clock_ebd2:\n"
    "    ldm r4!, {r0}\n"
    "    ldr r1, [r0, #0x14]\n"
    "    ldr r2, [r1, #0x18]\n"
    "    mov r1, r8\n"
    "    bl _call_via_r2\n"
    "    cmp r4, sb\n"
    "    bne .Lworld_clock_ebd2\n"
    ".Lworld_clock_ebe2:\n"
    "    ldrb r0, [r6, #4]\n"
    "    adds r0, #1\n"
    "    cmp r0, #0x19\n"
    "    bhs .Lworld_clock_ebf0\n"
    "    strb r0, [r6, #4]\n"
    "    movs r0, #0\n"
    "    b .Lworld_clock_ed06\n"
    ".Lworld_clock_ebf0:\n"
    "    movs r0, #0\n"
    "    strb r0, [r6, #4]\n"
    "    ldr r4, [r6]\n"
    "    ldr r1, [r4]\n"
    "    lsls r1, r1, #5\n"
    "    lsrs r1, r1, #0x1a\n"
    "    adds r1, #1\n"
    "    movs r2, #0x3f\n"
    "    ands r2, r1\n"
    "    lsls r2, r2, #5\n"
    "    ldrh r3, [r4, #2]\n"
    "    ldr r5, .Lworld_clock_edec @ =0xFFFFF81F\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r2\n"
    "    strh r0, [r4, #2]\n"
    "    movs r0, #0x3f\n"
    "    ands r1, r0\n"
    "    cmp r1, #0x3b\n"
    "    bls .Lworld_clock_ed04\n"
    "    ldr r1, [r6]\n"
    "    ldrh r2, [r1, #2]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    strh r0, [r1, #2]\n"
    "    ldr r3, [r6]\n"
    "    ldr r1, [r3]\n"
    "    lsls r1, r1, #0xb\n"
    "    lsrs r1, r1, #0x1b\n"
    "    adds r1, #1\n"
    "    movs r4, #0x1f\n"
    "    mov ip, r4\n"
    "    mov r5, ip\n"
    "    ands r1, r5\n"
    "    ldrb r2, [r3, #2]\n"
    "    movs r4, #0x20\n"
    "    rsbs r4, r4, #0\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strb r0, [r3, #2]\n"
    "    cmp r1, #0x17\n"
    "    bls .Lworld_clock_ed04\n"
    "    ldr r1, [r6]\n"
    "    ldrb r2, [r1, #2]\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    strb r0, [r1, #2]\n"
    "    ldr r3, [r6]\n"
    "    ldrb r2, [r3, #1]\n"
    "    lsls r0, r2, #0x19\n"
    "    lsrs r0, r0, #0x1b\n"
    "    adds r0, #1\n"
    "    cmp r0, #0x1e\n"
    "    bne .Lworld_clock_ec96\n"
    "    lsls r0, r2, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    mov r1, sl\n"
    "    ands r0, r1\n"
    "    movs r1, #4\n"
    "    rsbs r1, r1, #0\n"
    "    add r4, sp, #0x348\n"
    "    ldrb r4, [r4]\n"
    "    ands r1, r4\n"
    "    orrs r1, r0\n"
    "    adds r0, #1\n"
    "    mov r5, sl\n"
    "    ands r0, r5\n"
    "    movs r4, #4\n"
    "    rsbs r4, r4, #0\n"
    "    ands r1, r4\n"
    "    orrs r1, r0\n"
    "    add r5, sp, #0x348\n"
    "    strb r1, [r5]\n"
    "    lsls r1, r1, #0x1e\n"
    "    lsrs r1, r1, #0x1e\n"
    "    mov r0, sl\n"
    "    ands r1, r0\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strb r0, [r3, #1]\n"
    "    movs r0, #0\n"
    ".Lworld_clock_ec96:\n"
    "    mov r1, ip\n"
    "    ands r0, r1\n"
    "    lsls r2, r0, #2\n"
    "    ldrb r1, [r3, #1]\n"
    "    movs r0, #0x7d\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r3, #1]\n"
    "    add r3, sp, #0x34c\n"
    "    ldrb r0, [r3]\n"
    "    movs r3, #4\n"
    "    rsbs r3, r3, #0\n"
    "    ands r0, r3\n"
    "    movs r4, #0x7d\n"
    "    rsbs r4, r4, #0\n"
    "    ands r0, r4\n"
    "    add r5, sp, #0x34c\n"
    "    strb r0, [r5]\n"
    "    ldr r2, [r6]\n"
    "    movs r3, #0\n"
    "    ldrb r1, [r2, #1]\n"
    "    movs r0, #0x7f\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_clock_eccc\n"
    "    movs r3, #1\n"
    ".Lworld_clock_eccc:\n"
    "    cmp r3, #0\n"
    "    beq .Lworld_clock_ed04\n"
    "    adds r4, r2, #0\n"
    "    ldrb r3, [r4]\n"
    "    lsls r0, r3, #0x1d\n"
    "    lsrs r0, r0, #0x1d\n"
    "    adds r2, r0, #1\n"
    "    cmp r2, #6\n"
    "    bls .Lworld_clock_ecf2\n"
    "    movs r2, #0\n"
    "    lsrs r1, r3, #3\n"
    "    cmp r1, #0x1c\n"
    "    bhi .Lworld_clock_ecf2\n"
    "    adds r1, #1\n"
    "    lsls r1, r1, #3\n"
    "    movs r0, #7\n"
    "    ands r0, r3\n"
    "    orrs r0, r1\n"
    "    strb r0, [r4]\n"
    ".Lworld_clock_ecf2:\n"
    "    movs r0, #7\n"
    "    ands r2, r0\n"
    "    ldrb r0, [r4]\n"
    "    movs r3, #8\n"
    "    rsbs r3, r3, #0\n"
    "    adds r1, r3, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r4]\n"
    ".Lworld_clock_ed04:\n"
    "    movs r0, #1\n"
    ".Lworld_clock_ed06:\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_clock_ed0c\n"
    "    b .Lworld_clock_ebcc\n"
    ".Lworld_clock_ed0c:\n"
    "    movs r0, #1\n"
    "    mov r4, r8\n"
    "    strb r0, [r4, #4]\n"
    "    add r4, sp, #0x198\n"
    "    ldr r5, [sp, #0x344]\n"
    "    cmp r4, r5\n"
    "    beq .Lworld_clock_ed2c\n"
    ".Lworld_clock_ed1a:\n"
    "    ldm r4!, {r0}\n"
    "    ldr r1, [r0, #0x14]\n"
    "    ldr r2, [r1, #0x18]\n"
    "    mov r1, r8\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [sp, #0x344]\n"
    "    cmp r4, r0\n"
    "    bne .Lworld_clock_ed1a\n"
    ".Lworld_clock_ed2c:\n"
    "    ldr r1, [sp, #0x330]\n"
    "    ldrh r2, [r1]\n"
    "    ldr r0, .Lworld_clock_edf0 @ =0x000007FF\n"
    "    ldr r4, [sp, #0x334]\n"
    "    ldrh r3, [r4]\n"
    "    adds r1, r0, #0\n"
    "    ands r1, r2\n"
    "    ands r0, r3\n"
    "    cmp r1, r0\n"
    "    beq .Lworld_clock_ed42\n"
    "    b .Lworld_clock_ebc4\n"
    ".Lworld_clock_ed42:\n"
    "    ldr r4, [sp, #0x33c]\n"
    "    ldr r5, [sp, #0x340]\n"
    "    cmp r4, r5\n"
    "    beq .Lworld_clock_ed62\n"
    ".Lworld_clock_ed4a:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0\n"
    "    beq .Lworld_clock_ed5a\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x10]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    ".Lworld_clock_ed5a:\n"
    "    adds r4, #4\n"
    "    ldr r0, [sp, #0x340]\n"
    "    cmp r4, r0\n"
    "    bne .Lworld_clock_ed4a\n"
    ".Lworld_clock_ed62:\n"
    "    ldr r1, [sp, #0x338]\n"
    "    cmp r1, #0\n"
    "    beq .Lworld_clock_ed78\n"
    "    ldr r0, [r7]\n"
    "    movs r3, #0x92\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    ".Lworld_clock_ed78:\n"
    "    ldr r0, [r7, #4]\n"
    "    ldr r0, [r0, #4]\n"
    "    bl GetMapData\n"
    "    adds r0, #0x24 @ MapData::environment\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_clock_eda2\n"
    "    movs r4, #0x82\n"
    "    lsls r4, r4, #5\n"
    "    adds r0, r7, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, [r0]\n"
    "    lsls r1, r2, #0xb\n"
    "    lsrs r1, r1, #0x1b\n"
    "    lsls r2, r2, #5\n"
    "    lsrs r2, r2, #0x1a\n"
    "    adds r0, r7, #0\n"
    "    movs r3, #0\n"
    "    bl UpdateWorldTimeOfDayPalettes\n"
    ".Lworld_clock_eda2:\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    adds r1, #0xa4\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r5, .Lworld_clock_edf4 @ =0x00001054\n"
    "    adds r0, r7, r5\n"
    "    ldr r0, [r0]\n"
    "    bl IsBackgroundMusicActive__9GameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Lworld_clock_edd8\n"
    "    ldr r1, .Lworld_clock_edf8 @ =0x00001038\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .Lworld_clock_edfc @ =0x0000214C\n"
    "    adds r0, r0, r3\n"
    "    bl HasRegisteredEvents__C14GameEventState\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_clock_edd8\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateWorldBackgroundAudio\n"
    ".Lworld_clock_edd8:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    add sp, r3\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Lworld_clock_edec: .word 0xFFFFF81F\n"
    ".Lworld_clock_edf0: .word 0x000007FF\n"
    ".Lworld_clock_edf4: .word 0x00001054\n"
    ".Lworld_clock_edf8: .word 0x00001038\n"
    ".Lworld_clock_edfc: .word 0x0000214C\n"
    "\n"
    "    thumb_func_start ShowWorldItemLanding\n"
    "ShowWorldItemLanding:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x3c\n"
    "    mov sl, r0\n"
    "    mov sb, r1\n"
    "    adds r7, r2, #0\n"
    "    ldr r1, [r0]\n"
    "    mov r0, sb\n"
    "    ldrh r2, [r0]\n"
    "    lsls r2, r2, #0x16\n"
    "    lsrs r2, r2, #0x16\n"
    "    add r0, sp, #0xc\n"
    "    ldr r3, [r1, #0x34]\n"
    "    mov r1, sl\n"
    "    bl _call_via_r3\n"
    "    mov r1, sb\n"
    "    ldrb r0, [r1, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r1, [r1, #2]\n"
    "    ldr r3, .Lworld_item_landing_eec0 @ =0x000003FF\n"
    "    ands r1, r3\n"
    "    lsls r1, r1, #6\n"
    "    orrs r1, r0\n"
    "    lsls r1, r1, #0x10\n"
    "    asrs r1, r1, #0x10\n"
    "    mov r2, sb\n"
    "    ldrb r0, [r2, #3]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r2, #4]\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    lsls r2, r2, #0x10\n"
    "    asrs r2, r2, #0x10\n"
    "    add r0, sp, #0xc\n"
    "    bl IsMapTerrainFootprintOnWater\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    str r0, [sp, #0x2c]\n"
    "    movs r3, #0\n"
    "    str r3, [sp, #0x30]\n"
    "    movs r6, #1\n"
    "    mov r4, sp\n"
    "    adds r4, #0x28\n"
    "    str r4, [sp, #0x38]\n"
    "    mov r0, sp\n"
    "    adds r0, #8\n"
    "    str r0, [sp, #0x34]\n"
    "    ldr r1, [sp, #0x2c]\n"
    "    cmp r1, #0\n"
    "    beq .Lworld_item_landing_ee76\n"
    "    b .Lworld_item_landing_efa8\n"
    ".Lworld_item_landing_ee76:\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    movs r3, #0xa6\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    ldr r1, [r0]\n"
    "    mov r0, sl\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .Lworld_item_landing_eea2\n"
    ".Lworld_item_landing_ee90:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Lworld_item_landing_eec4\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .Lworld_item_landing_ee90\n"
    ".Lworld_item_landing_eea2:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".Lworld_item_landing_eea6:\n"
    "    movs r1, #0x6d\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    mov r0, sb\n"
    "    bl GetFishingArea\n"
    "    cmp r0, #2\n"
    "    beq .Lworld_item_landing_ef78\n"
    "    cmp r0, #2\n"
    "    bgt .Lworld_item_landing_eec8\n"
    "    cmp r0, #0\n"
    "    beq .Lworld_item_landing_ef84\n"
    "    b .Lworld_item_landing_efa8\n"
    "    .align 2, 0\n"
    ".Lworld_item_landing_eec0: .word 0x000003FF\n"
    ".Lworld_item_landing_eec4:\n"
    "    ldr r0, [r4]\n"
    "    b .Lworld_item_landing_eea6\n"
    ".Lworld_item_landing_eec8:\n"
    "    cmp r0, #4\n"
    "    beq .Lworld_item_landing_eed2\n"
    "    cmp r0, #6\n"
    "    beq .Lworld_item_landing_ef00\n"
    "    b .Lworld_item_landing_efa8\n"
    ".Lworld_item_landing_eed2:\n"
    "    adds r0, r7, #0\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_item_landing_efa8\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r7, #0\n"
    "    bl GetFood__C12RucksackItem\n"
    "    add r0, sp, #0xc\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0xa0\n"
    "    bne .Lworld_item_landing_efa8\n"
    "    ldr r0, .Lworld_item_landing_eefc @ =0x00001038\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    bl MarkSmallFishOfferedAtBeach__18GameStateSaveImage\n"
    "    b .Lworld_item_landing_efa8\n"
    "    .align 2, 0\n"
    ".Lworld_item_landing_eefc: .word 0x00001038\n"
    ".Lworld_item_landing_ef00:\n"
    "    movs r5, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_item_landing_ef34\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r7, #0\n"
    "    bl GetFood__C12RucksackItem\n"
    "    add r0, sp, #0xc\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0xe\n"
    "    ble .Lworld_item_landing_ef34\n"
    "    add r4, sp, #0x10\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r7, #0\n"
    "    bl GetFood__C12RucksackItem\n"
    "    adds r0, r4, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x14\n"
    "    bgt .Lworld_item_landing_ef34\n"
    "    movs r5, #1\n"
    ".Lworld_item_landing_ef34:\n"
    "    cmp r5, #0\n"
    "    beq .Lworld_item_landing_efa8\n"
    "    mov r4, sl\n"
    "    ldr r6, [r4, #8]\n"
    "    ldr r0, [r6, #0x14]\n"
    "    mov r8, r0\n"
    "    add r5, sp, #0x14\n"
    "    add r4, sp, #0x18\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x15\n"
    "    bl __4FoodUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    adds r0, #0x19\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r0, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #0x1a\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r1, r0\n"
    "    adds r0, r5, #0\n"
    "    bl __12RucksackItemG4Food\n"
    "    mov r1, r8\n"
    "    ldr r3, [r1, #0x5c]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r5, #0\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    b .Lworld_item_landing_efa6\n"
    ".Lworld_item_landing_ef78:\n"
    "    ldr r2, .Lworld_item_landing_ef80 @ =0x0000023B\n"
    "    str r2, [sp, #0x30]\n"
    "    b .Lworld_item_landing_efa6\n"
    "    .align 2, 0\n"
    ".Lworld_item_landing_ef80: .word 0x0000023B\n"
    ".Lworld_item_landing_ef84:\n"
    "    adds r0, r7, #0\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_item_landing_efa8\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r7, #0\n"
    "    bl GetFood__C12RucksackItem\n"
    "    add r0, sp, #0xc\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #2\n"
    "    bne .Lworld_item_landing_efa8\n"
    "    movs r3, #0x8f\n"
    "    lsls r3, r3, #2\n"
    "    str r3, [sp, #0x30]\n"
    ".Lworld_item_landing_efa6:\n"
    "    movs r6, #0\n"
    ".Lworld_item_landing_efa8:\n"
    "    ldr r4, [sp, #0x30]\n"
    "    cmp r4, #0\n"
    "    beq .Lworld_item_landing_efc8\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    movs r2, #0xa0\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    add r1, sp, #0x1c\n"
    "    movs r2, #0\n"
    "    str r4, [sp, #0x1c]\n"
    "    str r2, [r1, #4]\n"
    "    ldr r3, [r0]\n"
    "    mov r0, sl\n"
    "    bl _call_via_r3\n"
    ".Lworld_item_landing_efc8:\n"
    "    cmp r6, #0\n"
    "    beq .Lworld_item_landing_efe0\n"
    "    ldr r0, .Lworld_item_landing_f00c @ =0x00001038\n"
    "    add r0, sl\n"
    "    ldr r2, [r0]\n"
    "    ldr r3, .Lworld_item_landing_f010 @ =0x00001CD4\n"
    "    adds r0, r2, r3\n"
    "    ldr r4, .Lworld_item_landing_f014 @ =0x0000214C\n"
    "    adds r2, r2, r4\n"
    "    mov r1, sb\n"
    "    bl ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState\n"
    ".Lworld_item_landing_efe0:\n"
    "    adds r0, r7, #0\n"
    "    bl IsWrapped__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Lworld_item_landing_f04a\n"
    "    adds r0, r7, #0\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp r0, #0\n"
    "    beq .Lworld_item_landing_effa\n"
    "    cmp r0, #1\n"
    "    beq .Lworld_item_landing_f018\n"
    ".Lworld_item_landing_effa:\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r7, #0\n"
    "    bl GetFood__C12RucksackItem\n"
    "    add r0, sp, #0xc\n"
    "    bl GetIconId__C4Food\n"
    "    b .Lworld_item_landing_f032\n"
    "    .align 2, 0\n"
    ".Lworld_item_landing_f00c: .word 0x00001038\n"
    ".Lworld_item_landing_f010: .word 0x00001CD4\n"
    ".Lworld_item_landing_f014: .word 0x0000214C\n"
    ".Lworld_item_landing_f018:\n"
    "    adds r0, r7, #0\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    add r4, sp, #0x24\n"
    "    strb r0, [r4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetId__C7Article\n"
    "    cmp r0, #0x1b\n"
    "    beq .Lworld_item_landing_f038\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C7Article\n"
    ".Lworld_item_landing_f032:\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r5, r0, #0x10\n"
    "    b .Lworld_item_landing_f04e\n"
    ".Lworld_item_landing_f038:\n"
    "    mov r1, sb\n"
    "    ldrh r0, [r1]\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x16\n"
    "    movs r5, #3\n"
    "    cmp r0, #8\n"
    "    bgt .Lworld_item_landing_f04e\n"
    "    movs r5, #4\n"
    "    b .Lworld_item_landing_f04e\n"
    ".Lworld_item_landing_f04a:\n"
    "    movs r5, #0xb0\n"
    "    lsls r5, r5, #1\n"
    ".Lworld_item_landing_f04e:\n"
    "    mov r2, sb\n"
    "    ldrb r0, [r2, #1]\n"
    "    lsrs r0, r0, #2\n"
    "    ldrh r2, [r2, #2]\n"
    "    ldr r3, .Lworld_item_landing_f0f8 @ =0x000003FF\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r0\n"
    "    mov r4, sb\n"
    "    ldrb r1, [r4, #3]\n"
    "    lsrs r1, r1, #2\n"
    "    ldrh r0, [r4, #4]\n"
    "    ands r0, r3\n"
    "    lsls r0, r0, #6\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r0, r0, #0x10\n"
    "    add r1, sp, #0x28\n"
    "    strh r2, [r1]\n"
    "    ldr r1, [sp, #0x38]\n"
    "    strh r0, [r1, #2]\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0, #0x64]\n"
    "    mov r0, sl\n"
    "    bl _call_via_r1\n"
    "    ldr r4, .Lworld_item_landing_f0fc @ =0x0000102C\n"
    "    add r4, sl\n"
    "    adds r6, r0, #0\n"
    "    adds r7, r5, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    str r0, [r4, #4]\n"
    "    movs r5, #0\n"
    "    ldr r1, [r4]\n"
    "    cmp r5, r1\n"
    "    beq .Lworld_item_landing_f0a8\n"
    "    cmp r1, #0\n"
    "    beq .Lworld_item_landing_f0a8\n"
    "    ldr r0, [r1, #0x24]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Lworld_item_landing_f0a8:\n"
    "    str r5, [r4]\n"
    "    add r3, sp, #0x2c\n"
    "    ldrb r3, [r3]\n"
    "    strb r3, [r4, #8]\n"
    "    ldr r5, [sp, #0x2c]\n"
    "    cmp r5, #0\n"
    "    beq .Lworld_item_landing_f100\n"
    "    movs r0, #0x40\n"
    "    bl __builtin_new\n"
    "    movs r1, #2\n"
    "    str r1, [sp]\n"
    "    movs r1, #3\n"
    "    str r1, [sp, #4]\n"
    "    movs r1, #0\n"
    "    ldr r2, [sp, #0x34]\n"
    "    strb r1, [r2]\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    mov r3, sl\n"
    "    bl __22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, [r4]\n"
    "    cmp r5, r1\n"
    "    beq .Lworld_item_landing_f0ec\n"
    "    cmp r1, #0\n"
    "    beq .Lworld_item_landing_f0ec\n"
    "    ldr r0, [r1, #0x24]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Lworld_item_landing_f0ec:\n"
    "    str r5, [r4]\n"
    "    movs r1, #0\n"
    "    movs r0, #0x10\n"
    "    strb r0, [r4, #9]\n"
    "    strb r1, [r4, #0xa]\n"
    "    b .Lworld_item_landing_f138\n"
    "    .align 2, 0\n"
    ".Lworld_item_landing_f0f8: .word 0x000003FF\n"
    ".Lworld_item_landing_f0fc: .word 0x0000102C\n"
    ".Lworld_item_landing_f100:\n"
    "    movs r0, #0x40\n"
    "    bl __builtin_new\n"
    "    movs r1, #2\n"
    "    str r1, [sp]\n"
    "    movs r1, #3\n"
    "    str r1, [sp, #4]\n"
    "    ldr r3, [sp, #0x34]\n"
    "    strb r5, [r3]\n"
    "    adds r1, r6, #0\n"
    "    ldr r2, .Lworld_item_landing_f148 @ =0x000001A9\n"
    "    mov r3, sl\n"
    "    bl __22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, [r4]\n"
    "    cmp r5, r1\n"
    "    beq .Lworld_item_landing_f134\n"
    "    cmp r1, #0\n"
    "    beq .Lworld_item_landing_f134\n"
    "    ldr r0, [r1, #0x24]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Lworld_item_landing_f134:\n"
    "    str r5, [r4]\n"
    "    movs r0, #0\n"
    ".Lworld_item_landing_f138:\n"
    "    add sp, #0x3c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
    ".Lworld_item_landing_f148: .word 0x000001A9\n"
    "\n"
);

void RefreshWorldFireplaceSprite(GameSceneWorld & world)
{
    world.fireplace_animation_pending = 0;
    world.fireplace_sprite = nullptr;
    u32 animation = 0;
    switch (static_cast<i32>(world.vfunc_14())) {
    case MAP_FARMHOUSE:
        if (world.save->farm.farm_house.GetUpgradeLevel() != 2)
            return;
        animation = world.save->farm.farm_house.IsFireplaceLighted() ? 1 : 0;
        break;
    case MAP_MOUNTAIN_COTTAGE:
        animation = world.save->mountain_cottage_fireplace_lit;
        break;
    case MAP_TOWN_COTTAGE:
        animation = world.save->town_cottage_fireplace_lit;
        break;
    case MAP_POULTRY_FARM_HOUSE_1F:
    case MAP_BASIL_HOUSE_2F:
        animation = GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER;
        break;
    default:
        return;
    }
    world.fireplace_sprite = new GameSceneIndexedSprite(world.GetFireplaceSpriteArchive(), animation,
        &world, 2, 0x1B, false);
}

void RefreshWorldBeachHouseSprite(GameSceneWorld & world)
{
    if (world.vfunc_14() == MAP_BEACH_HOUSE) {
        u32 hour = world.save->clock.calendar.time.clock_hour;
        if (hour <= 3) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 3,
                &world, 5, 0x1B, false);
        } else if (hour <= 8) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 0,
                &world, 5, 0x1B, false);
        } else if (hour <= 15) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 1,
                &world, 5, 0x1B, false);
        } else if (hour <= 18) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 2,
                &world, 5, 0x1B, false);
        } else {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 3,
                &world, 5, 0x1B, false);
        }
    } else {
        world.beach_house_sprite = nullptr;
    }
}

static inline IndexedResourceGroupResult ReadWorldVaseResourceGroup(
    IndexedResourceProvider * resource, u32 icon_id)
{
    IndexedResourceHandle handle(resource, icon_id, 0x100);
    return handle.GetGroupData();
}

void RefreshWorldVase(GameSceneWorld & world)
{
    if (world.vfunc_14() == MAP_FARMHOUSE) {
        u32 article_id = world.save->farm.farm_house.GetVaseArticleId();
        if (article_id != ITEM_ARTICLE_NONE) {
            Article article(article_id);
            u16 icon_id = article.GetIconId();
            GameSceneGroupSprite * sprite = world.vase_sprite.Get();
            if (sprite != nullptr) {
                sprite->group = ReadWorldVaseResourceGroup(world.GetObjectIconArchive(), icon_id);
                sprite->upload_pending = 1;
            } else {
                world.vase_sprite = new GameSceneGroupSprite(world.GetObjectIconArchive(), icon_id,
                    &world, 2, 0x1B);
            }
        }
    } else {
        world.vase_sprite = nullptr;
    }
}

void GameSceneWorld::LightFireplaceAtLocation(MaryMapId map)
{
    switch (map) {
    case MAP_FARMHOUSE:
        if (!save->farm.farm_house.IsFireplaceLighted())
            save->farm.farm_house.LightFireplace();
        break;
    case MAP_MOUNTAIN_COTTAGE:
        save->mountain_cottage_fireplace_lit = true;
        break;
    case MAP_TOWN_COTTAGE:
        save->town_cottage_fireplace_lit = true;
        break;
    default:
        return;
    }
    if (vfunc_14() == map) {
        fireplace_animation_pending = 1;
        fireplace_sprite = new GameSceneIndexedSprite(GetFireplaceSpriteArchive(), 2, this,
            2, 0x1B, false);
    }
}

void GameSceneWorld::SetVaseArticleId(MaryItemArticleId article)
{
    save->farm.farm_house.SetVaseArticleId(article);
    RefreshWorldVase(*this);
}

EC void RefreshWorldHillSeasonalSprites(GameSceneWorld & world)
{
    world.hill_seasonal_sprites[0] = nullptr;
    world.hill_seasonal_sprites[1] = nullptr;
    if (world.vfunc_14() == MAP_MOTHERS_HILL_MIDDLE) {
        u32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
        if (season != SEASON_WINTER) {
            world.hill_seasonal_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 0,
                &world, 3, 0x1E, false);
            world.hill_seasonal_sprites[1] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 0,
                &world, 3, 0x1E, false);
        } else {
            world.hill_seasonal_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 1,
                &world, 3, 0x1E, false);
            world.hill_seasonal_sprites[1] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 1,
                &world, 3, 0x1E, false);
        }
    }
}

EC void RefreshWorldWinterAndFireplaceSprites(GameSceneWorld & world)
{
    world.winter_and_fireplace_sprites[0] = nullptr;
    world.winter_and_fireplace_sprites[1] = nullptr;
    switch (static_cast<i32>(world.vfunc_14())) {
    case MAP_SOUTH_SIDE_TOWN:
        if (world.save->town_cottage_fireplace_lit) {
            world.winter_and_fireplace_sprites[1] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, 0x1F, false);
        }
        if (GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, 0x1F, false);
        }
        break;
    case MAP_FOREST:
        if (GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, 0x1F, false);
        }
        break;
    case MAP_MOTHERS_HILL_MIDDLE:
        if (world.save->mountain_cottage_fireplace_lit) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, 0x1F, false);
        }
        break;
    case MAP_FARM:
        if (world.save->farm.farm_house.IsFireplaceLighted()) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, 0x1F, false);
        }
        break;
    }
}

void GameSceneWorld::ShipProduct(Product const & product)
{
    ShippingBin & shipping = save->farm.shipping_bin;
    i32 product_id = product.GetId();
    u32 previous = shipping.IsDisplayEnabled(product_id)
        ? shipping.GetAmountShipped(product_id) : 0;
    shipping.Ship(product);
    u32 count = shipping.GetAmountShipped(product_id);
    if (previous < count) {
        switch (count) {
        case 10000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0828_AchievementEvent_Shipping_10000Items, product_id), 1);
            break;
        }
        case 100000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0829_AchievementEvent_Shipping_100000Items, product_id), 1);
            break;
        }
        case 1000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0830_AchievementEvent_Shipping_1000000Items, product_id), 1);
            break;
        }
        case 10000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0831_AchievementEvent_Shipping_10000000Items, product_id), 1);
            break;
        }
        case 100000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0832_AchievementEvent_Shipping_100000000Items, product_id), 1);
            break;
        }
        case 1000000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0833_AchievementEvent_Shipping_1000000000Items, product_id), 1);
            break;
        }
        }
    }
    if (save->event_state.achievement_shipped_every_item_kind_state == 0
        && shipping.HasShippedOneOfEachProduct()) {
        GameSceneScriptRequest request;
        QueueScript(
            request.Assign(EventScript_0834_AchievementEvent_Shipping_EveryItemKind, 0), 1);
    }
}

AEntity * GameSceneWorld::vfunc_12C(u32 id)
{
    GameObject * world = this;
    return world->GetEntity(id);
}

AEntity * GameSceneWorld::vfunc_130(u32 id)
{
    GameObject const * world = this;
    return world->GetEntity(id);
}

static inline u32 CountEntitiesOnMap(GameSceneWorldData const & data, u32 map)
{
    u32 count = 0;
    AEntity * const * first = data.entities;
    AEntity * const * last = first + ARRAY_COUNT(data.entities);
    for (; first != last; ++first) {
        AEntity const * entity = *first;
        if (entity != nullptr && entity->GetMap() == map)
            ++count;
    }
    return count;
}

void SetWorldWeatherEffect(GameSceneWorld & world, GameSceneWeatherEffect::Kind kind)
{
    IndexedResourceProvider * archive = nullptr;
    switch (kind) {
    case GameSceneWeatherEffect::RAIN:
        archive = &world.data.rain_archive;
        break;
    case GameSceneWeatherEffect::SNOW:
        archive = &world.data.snow_archive;
        break;
    default:
        break;
    }
    if (archive != nullptr) {
        u32 particle_count = 32;
        u32 map = world.data.map.value->map;
        if (map == MAP_FARM) {
            u32 entities = CountEntitiesOnMap(world.data, map);
            // Keep at least ten particles as the farm fills with entities.
            if (entities + 10 > 10) {
                if (entities <= 21)
                    particle_count = 32 - entities;
                else
                    particle_count = 10;
            }
        }
        world.weather_effect = new GameSceneWeatherEffect(&world, archive, kind, particle_count);
    }
}
