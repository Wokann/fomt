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
#if defined(REGION_JP)
      unk_DE0(gUnk_083ED9FC),
      unk_E10(gUnk_084A5068),
      unk_E40(gUnk_08480BDC),
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
      unk_DE0(gUnk_086678A0),
      unk_E10(gUnk_0871EF00),
      unk_E40(gUnk_086FAA80),
#endif
      unk_E70(gCharacterEmotionBubbleArchive),
#if defined(REGION_JP)
      snow_archive(gUnk_084A4F3C),
      rain_archive(gUnk_084A4E14),
      unk_F00(gUnk_083ED1BC),
      unk_F30(gUnk_084ADBDC),
      unk_F60(gUnk_084ACE34),
      unk_F90(gUnk_084AD4D0),
      unk_FC0(gUnk_084ABF08),
      unk_FF0(gUnk_08479108)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
      snow_archive(gUnk_0871EDD4),
      rain_archive(gUnk_0871ECAC),
      unk_F00(gUnk_08667060),
      unk_F30(gUnk_08727A74),
      unk_F60(gUnk_08726CCC),
      unk_F90(gUnk_08727368),
      unk_FC0(gUnk_08725DA0),
      unk_FF0(gUnk_086F2FAC)
#endif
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
