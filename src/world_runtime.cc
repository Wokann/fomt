#include "prelude.h"
#include <algorithm>
#include "entity_actor.hh"
#include "world_runtime.hh"
#include "game_world.hh"
#include "entity_auxiliary_sprites.hh"
#include "world_sprite_effects.hh"
#include "scene_sprite.hh"

inline WorldItemLandingGraphic::WorldItemLandingGraphic()
    : position(0, 0), remaining_frames(0) {}

GameSceneWorldData::GameSceneWorldData(GameSceneWorldMapOwner source)
    : map(source), unk_194(0), actor_archive(gActorIndexedResourceArchive),
      unk_DE0(gCommonIndexedResourceArchive),
      unk_E10(gWorldTelevisionProgramArchive),
      unk_E40(gWorldFireplaceSpriteArchive),
      unk_E70(gCharacterEmotionBubbleArchive),
      snow_archive(gWorldSnowSpriteArchive),
      rain_archive(gWorldRainSpriteArchive),
      unk_F00(gWorldMapSpriteArchive),
      new_year_sunrise_archive(gNewYearSunriseSpriteArchive),
      moon_viewing_archive(gMoonViewingSpriteArchive),
      event_star_sparkle_archive(gEventStarSparkleSpriteArchive),
      event_scrolling_sprite_archive(gEventScrollingSpriteArchive),
      unk_FF0(gWorldBeachHouseSpriteArchive)
{
    std::fill(entities, EntitiesEnd(), static_cast<AEntity *>(nullptr));
}

GameSceneWorldData::~GameSceneWorldData()
{
    u32 index = 0;
    AEntity ** current = entities;
    for (; index < ARRAY_COUNT(entities); ++index) {
        delete *current;
        ++current;
    }
}

static inline bool HasRetainedPaletteSlot(GameScenePaletteResource const & resource)
{
    return resource.palette_slot >= 0;
}

static inline GameScenePaletteSlot & GetPaletteSlot(GameScenePaletteSlotPool & pool, u32 index)
{
    return pool.entries[index];
}

static inline u32 GetPaletteSlotCapacity(GameScenePaletteSlotPool const & pool)
{
    return ARRAY_COUNT(pool.entries);
}

i32 GameScenePaletteCache::AcquirePaletteBank(u32 index)
{
    GameScenePaletteResource * resource = resources;
    std::advance(resource, index);
    if (HasRetainedPaletteSlot(*resource))
        return GetPaletteSlot(slot_pool, resource->palette_slot).palette_bank;
    i32 occupied = used_slots;
    if (static_cast<u32>(occupied) < GetPaletteSlotCapacity(slot_pool)) {
        u8 slot_index = occupied;
        used_slots = slot_index + 1;
        GameScenePaletteSlot & slot = GetPaletteSlot(slot_pool, slot_index);
        if (slot.resource_index != index) {
            slot.resource_index = index;
            slot.uploaded = false;
        }
        if (resource->palette_slot != occupied)
            resource->palette_slot = occupied;
        return slot.palette_bank;
    }
    return -1;
}
