#ifndef WORLD_RUNTIME_HH
#define WORLD_RUNTIME_HH

#include "prelude.h"
#include "scene_sprite.hh"
#include "obj_palette_collection.hh"
#include "obj_tile_collection.hh"
#include "resource_archive.hh"
#include "world_map.hh"
#include <string.h>
#include "smart_ptr.hh"


struct AEntity;
struct GameObject;
struct GameSceneWorld;
struct EntityAuxiliarySprites;
struct WorldSpriteEffects;
struct GameSceneIndexedSprite;
struct GameObjectBase;

// The native palette cache has 22 resource records and 13 retained banks.
struct GameScenePaletteResource {
    GameScenePaletteResource()
        : palette_slot(-1), claimed(0), palette_dirty(false), apply_environment_tint(1) {}

    IndexedResourcePaletteBank base_palette;
    IndexedResourcePaletteBank transition_palettes[2];
    IndexedResourcePaletteBank blended_palette;
    i8 palette_slot : 8;
    u8 claimed; // Dynamic resource ID ownership, independent of hardware banks.
    bool palette_dirty;
    u8 apply_environment_tint;
};

struct GameScenePaletteSlot {
    GameScenePaletteSlot()
        : palette_bank(allocation.GetIndex()), resource_index(-1), uploaded(false) {}

    ObjPaletteCollectionEntry allocation;
    u8 palette_bank;
    i8 resource_index;
    bool uploaded;
    u8 unk_0B;
};

// Retained entries own their hardware handles independently of the cache counters.
// Entries release their hardware handles in reverse order on destruction.
struct GameScenePaletteSlotPool {
    GameScenePaletteSlot entries[13];
};

struct GameScenePaletteCache {
    GameScenePaletteCache() : used_slots(0), previous_slots(0) {}

    u8 encoded_palette_banks[32];
    GameScenePaletteResource resources[22];
    GameScenePaletteSlotPool slot_pool;
    u8 used_slots;
    u8 previous_slots;

    // Returns a retained or newly assigned OBJ bank, or -1 when the pool is full.
    i32 AcquirePaletteBank(u32 index);

    u32 ResourceCount() const { return ARRAY_COUNT(resources); }
};


// This one-word owner is passed by value to the native data constructor.
// Transfer clears the source slot; destruction uses the map's real virtual ABI.
struct GameSceneWorldMapOwner {
    GameSceneWorldMap * value;

    explicit GameSceneWorldMapOwner(GameSceneWorldMap * input) : value(input) {}
    GameSceneWorldMap * operator->() const { return value; }
    GameSceneWorldMap * Release()
    {
        GameSceneWorldMap * result = value;
        value = nullptr;
        return result;
    }
    GameSceneWorldMapOwner(GameSceneWorldMapOwner & source) : value(source.Release()) {}
    ~GameSceneWorldMapOwner() { delete value; }

private:
    GameSceneWorldMapOwner & operator=(GameSceneWorldMapOwner const &);
};

// A landed item either blinks until its timer expires or plays a splash once.
struct WorldItemLandingGraphic {
    WorldItemLandingGraphic();

    void Reset(IndexedResourceProvider * resource, u32 index,
        GameObject * world, Vec2 const & position);
    inline u32 Reset(IndexedResourceProvider * resource, u32 index,
        GameObjectBase * world, Vec2 const & position, bool timed);
    bool HasSprite() const { return sprite.Get() != nullptr; }

    SmartPtr<GameSceneIndexedSprite> sprite;
    Vec2 position;
    bool timed;
    u8 remaining_frames;
    u8 flicker_phase;
};


// The native constructor receives this member at world+4, not the complete
// world object. Each archive has its own source and reverse-order destruction.
// Construction takes the map owner and initializes the retained resources.
// Destruction releases entities first, then the owned members in reverse order.
struct GameSceneWorldData {
    GameSceneWorldMapOwner map;
    AEntity * entities[100];
    u32 unk_194;
    GameScenePaletteCache palette_cache;
    IndexedResourceArchive actor_archive;
    IndexedResourceArchive unk_DE0;
    IndexedResourceArchive unk_E10;
    IndexedResourceArchive unk_E40;
    IndexedResourceArchive unk_E70;
    IndexedResourceArchive snow_archive;
    IndexedResourceArchive rain_archive;
    IndexedResourceArchive unk_F00;
    IndexedResourceArchive unk_F30;
    IndexedResourceArchive unk_F60;
    IndexedResourceArchive unk_F90;
    IndexedResourceArchive unk_FC0;
    IndexedResourceArchive unk_FF0;
    SmartPtr<EntityAuxiliarySprites> entity_auxiliary_sprites;
    SmartPtr<WorldSpriteEffects> sprite_effects;
    WorldItemLandingGraphic item_landing_graphic;

    AEntity ** EntitiesEnd() { return entities + ARRAY_COUNT(entities); }

    IndexedResourceArchive * GetMapSpriteArchive() { return &unk_F00; }

    GameSceneWorldData(GameSceneWorldMapOwner source);
    ~GameSceneWorldData();

private:
    GameSceneWorldData(GameSceneWorldData const &);
    GameSceneWorldData & operator=(GameSceneWorldData const &);
};




EXTERN_C
extern u8 const gActorIndexedResourceArchive[];
extern u8 const gUnk_083ED9FC[];
extern u8 const gUnk_086678A0[];
extern u8 const gUnk_084A5068[];
extern u8 const gUnk_0871EF00[];
extern u8 const gUnk_08480BDC[];
extern u8 const gUnk_086FAA80[];
extern u8 const gUnk_084A3678[];
extern u8 const gUnk_0871D51C[];
extern u8 const gUnk_084A4F3C[];
extern u8 const gUnk_0871EDD4[];
extern u8 const gUnk_084A4E14[];
extern u8 const gUnk_0871ECAC[];
extern u8 const gUnk_083ED1BC[];
extern u8 const gUnk_08667060[];
extern u8 const gUnk_084ADBDC[];
extern u8 const gUnk_08727A74[];
extern u8 const gUnk_084ACE34[];
extern u8 const gUnk_08726CCC[];
extern u8 const gUnk_084AD4D0[];
extern u8 const gUnk_08727368[];
extern u8 const gUnk_084ABF08[];
extern u8 const gUnk_08725DA0[];
extern u8 const gUnk_08479108[];
extern u8 const gUnk_086F2FAC[];
EXTERN_C_END

#endif // WORLD_RUNTIME_HH
