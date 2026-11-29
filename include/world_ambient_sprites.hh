#ifndef WORLD_AMBIENT_SPRITES_HH
#define WORLD_AMBIENT_SPRITES_HH

#include "prelude.h"
#include "entity.hh"
#include "scene_sprite_indexed.hh"
#include "scene_sprite_group.hh"
#include "smart_ptr.hh"
#include "world_ambient_types.hh"
#include "random.hh"
#include "actor_movement.hh"
#include <stdlib.h>
#include "world_ambient_entity_factory.hh"
#include "world_ambient_animation.hh"

#pragma interface "world_ambient_sprites.hh"

struct GameObject;


struct WorldSpriteDrawBuffer;
struct HardwareDmaQueue;

struct WorldAmbientSpriteController : EntityVisualController {
    typedef WorldAmbientSpriteOwners::Owner SpriteOwner;

    inline WorldAmbientSpriteController(WorldAmbientEntity * owner);
    inline WorldAmbientSpriteController(WorldAmbientEntity * owner, GameStateActorRecord * saved);
    virtual ~WorldAmbientSpriteController();
    virtual void Update();
    virtual void Draw(EntityDrawContext const & context);

    inline SpriteOwner * Data();
    inline SpriteOwner * End();

    /* +08 */ WorldAmbientSpriteOwners sprites;
};

// The base owns the indexed animation and an optional secondary group.
// The three pure virtual slots are supplied by the concrete ambient kinds.
struct WorldAmbientSprite {
    WorldAmbientSprite(GameObject * world, u32 animation, u32 secondary_sprite_flag);
    /* vt+08 */ virtual ~WorldAmbientSprite();
    /* vt+0C */ virtual void Update() = 0;
    /* vt+10 */ virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue) = 0;
    /* vt+14 */ virtual void SaveState(GameStateActorRecord & record) const = 0;

    /* +00 */ GameObject * world;
    /* +04 */ u16 animation;
    /* +08 */ GameSceneIndexedSprite sprite;
    /* +48 */ SmartPtr<GameSceneGroupSprite> secondary_sprite;
    /* +4C */ // vtable
};


EXTERN_C

void DrawWorldAmbientSprite(WorldAmbientSprite * self, GameObject * world,
    WorldSpriteDrawBuffer * buffer, HardwareDmaQueue * queue,
    i32 x, i32 y, i32 vertical_offset, u32 flags);
u32 SelectWorldAmbientSpawnPosition(WorldAmbientSprite * self,
    WorldAmbientMotion * motion, i8 position_index);
// Native callers test the complete r0 result, not a byte-sized bool.
u32 UpdateWorldAmbientMotion(WorldAmbientSprite * self,
    WorldAmbientMotion * motion, i32 speed_q16);
i32 GetWorldAmbientSpriteSine(WorldAmbientSprite const * self, i16 phase);
i32 GetWorldAmbientSpriteCosine(WorldAmbientSprite const * self, i16 phase);
void PlayWorldAmbientSpriteSound(WorldAmbientSprite * self, u32 song_id);
void PopulateWorldAmbientSprites(WorldAmbientSpriteController * controller,
    GameObject * world, u32 season, u8 nighttime);

EXTERN_C_END

// Shared by the standalone animation entry and the inlined kind updates.
static inline void ApplyWorldAmbientSpriteAnimation(WorldAmbientSprite * self, u32 index)
{
    if (self->animation != index) {
        self->sprite.SetAnimation(index);
        self->animation = index;
    }
}

// Kind numbers are the native saved-record discriminator, not species names.
// Species/resource identities are still unconfirmed. Each is a distinct
// concrete type with the original virtual interface and instance layout.
struct WorldAmbientKind1 : WorldAmbientSprite {
    enum { KIND = 1 };
    WorldAmbientKind1(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind1(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == 0) {
                u32 index = 0x9B6 + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = 0x9BA + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind2 : WorldAmbientSprite {
    enum { KIND = 2 };
    WorldAmbientKind2(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind2(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            u32 index = 0x10 + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 8, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind3 : WorldAmbientSprite {
    enum { KIND = 3 };
    WorldAmbientKind3(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind3(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x4000)) {
            u32 index = 0x3DB + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 8, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind4 : WorldAmbientSprite {
    enum { KIND = 4 };
    WorldAmbientKind4(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind4(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x2000)) {
            u32 index = 0x806 + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind5 : WorldAmbientSprite {
    enum { KIND = 5 };
    WorldAmbientKind5(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind5(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        switch (motion.state) {
        case 0:
            motion.state = ((rand() >> 8) & 1) + 1;
            if (motion.state == 1) {
                motion.direction_ticks = RandomBelow(4) * 256 + 256;
                phase = ((rand() >> 8) & 1) * 2048;
            } else {
                motion.direction_ticks = RandomBelow(2) * 60 + 180;
            }
            phase_step = RandomBelow(2) * 4 + 12;
            break;
        case 1:
            {
                u32 index;
                u32 direction = phase & 0xFF0;
                if (direction == 0) {
                    index = ANIMATION_ID_0517;
                    if (animation != index) {
                        sprite.SetAnimation(index);
                        animation = index;
                    }
                } else if (direction == 0x800) {
                    index = ANIMATION_ID_0516;
                    if (animation != index) {
                        sprite.SetAnimation(index);
                        animation = index;
                    }
                }
                i32 x_delta = static_cast<i16>(GetWorldAmbientSpriteSine(this, (phase >> 4) & 0xFF));
                i32 y_delta = static_cast<i16>(GetWorldAmbientSpriteCosine(this, ((phase >> 4) * 2) & 0xFF));
                phase += phase_step;
                motion.x_q16 += x_delta * 64;
                motion.y_q16 += y_delta * 64;
                motion.x = motion.x_q16 >> 16;
                motion.y = motion.y_q16 >> 16;
                if (height_q16 < 0x80000)
                    height_q16 += 0x2000;
            }
            break;
        case 2:
            if (height_q16 > 0)
                height_q16 -= 0x2000;
            break;
        }
        if (--motion.direction_ticks < 0)
            motion.state = 0;
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, height_q16 >> 16, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
    /* +64 */ i16 phase;
    /* +66 */ i16 phase_step;
    /* +68 */ i32 height_q16;
};


struct WorldAmbientKind6 : WorldAmbientSprite {
    enum { KIND = 6 };
    WorldAmbientKind6(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind6(GameObject * world);
    virtual void Update()
    {
        switch (motion.state) {
        case 0:
            motion.direction_ticks = (RandomBelow(2) + 30) * 60;
            sound_ticks = 0;
            motion.state = 1;
            break;
        case 1:
            if (--motion.direction_ticks < 0) {
                motion.state = 2;
            } else if (motion.direction_ticks > 360) {
                if (--sound_ticks <= 0) {
                    sound_ticks = 360;
                    if ((rand() >> 4) & 3)
                        PlayWorldAmbientSpriteSound(this, 206);
                }
            }
            break;
        case 2: {
            if (next_position == -1)
                next_position = (current_position + 1) & 3;
            SelectWorldAmbientSpawnPosition(this, &target, next_position);
            target.x_q16 = target.x * 65536;
            target.y_q16 = target.y * 65536;
            velocity_x_q16 = target.x_q16 - motion.x_q16;
            velocity_y_q16 = target.y_q16 - motion.y_q16;
            i32 x_velocity = velocity_x_q16;
            i32 y_velocity = velocity_y_q16;
            i32 x_steps = abs(x_velocity) >> 17;
            i32 y_steps = abs(y_velocity) >> 17;
            if (x_steps > y_steps) {
                if (x_velocity < 0)
                    motion.direction = FACING_LEFT;
                else
                    motion.direction = FACING_RIGHT;
                velocity_x_q16 /= x_steps;
                velocity_y_q16 /= x_steps;
                motion.direction_ticks = x_steps;
            } else {
                if (y_velocity < 0)
                    motion.direction = FACING_UP;
                else
                    motion.direction = FACING_DOWN;
                velocity_x_q16 /= y_steps;
                velocity_y_q16 /= y_steps;
                motion.direction_ticks = y_steps;
            }
            ApplyWorldAmbientSpriteAnimation(this, 0x2A9);
            motion.state = 3;
            vertical_offset = 8;
        }
        case 3:
            motion.x_q16 += velocity_x_q16;
            motion.y_q16 += velocity_y_q16;
            if (--motion.direction_ticks <= 0) {
                current_position = next_position;
                next_position = -1;
                motion.x_q16 = target.x_q16;
                motion.y_q16 = target.y_q16;
                motion.state = 0;
                vertical_offset = -8;
                ApplyWorldAmbientSpriteAnimation(this, 0x2A4);
            }
            break;
        }
        motion.x = motion.x_q16 >> 16;
        motion.y = motion.y_q16 >> 16;
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, vertical_offset, 1);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
        record.state.current_position = current_position;
        record.state.next_position = next_position;
    }

    /* +50 */ WorldAmbientMotion motion;
    // Only target X/Y and their Q16 copies are used by this behavior.
    /* +64 */ WorldAmbientMotion target;
    /* +78 */ i8 current_position;
    /* +79 */ i8 next_position;
    /* +7C */ i32 velocity_x_q16;
    /* +80 */ i32 velocity_y_q16;
    /* +84 */ i8 vertical_offset;
    /* +86 */ i16 sound_ticks;
};


struct WorldAmbientKind7 : WorldAmbientSprite {
    enum { KIND = 7 };
    WorldAmbientKind7(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind7(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == 0) {
                u32 index = 0x877 + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = 0x87B + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind8 : WorldAmbientSprite {
    enum { KIND = 8 };
    WorldAmbientKind8(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind8(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == 0) {
                u32 index = 0x658 + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = 0x65C + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind9 : WorldAmbientSprite {
    enum { KIND = 9 };
    WorldAmbientKind9(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind9(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        GameObject * game = world;
        AEntity * player = game->GetEntity(0);
        if (player != nullptr) {
            i32 player_x = player->GetQ16X() >> 16;
            i32 player_y = player->GetQ16Y() >> 16;
            i32 dx = player_x - motion.x;
            if (dx < 0)
                dx = -dx;
            if (dx < 16) {
                i32 dy = player_y - motion.y;
                if (dy < 0)
                    dy = -dy;
                if (dy < 16) {
                    MapTerrainView terrain = game->GetMapTerrain(0);
                    Box box(motion.x, motion.y, 16, 16);
                    ActorMovementBounds bounds(terrain, box, 32);
                    u32 old_direction = motion.direction;
                    motion.direction = SelectRetreatFacing(motion.x, motion.y,
                        player_x, player_y, bounds, old_direction);
                    if (old_direction != motion.direction || motion.state == 0) {
                        u32 index = 0x8F9 + motion.direction;
                        if (animation != index) {
                            sprite.SetAnimation(index);
                            animation = index;
                        }
                    }
                    motion.state = 1;
                    motion.direction_ticks = 60;
                }
            }
        }
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == 0) {
                u32 index = 0x8F5 + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = 0x8F9 + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind10 : WorldAmbientSprite {
    enum { KIND = 10 };
    WorldAmbientKind10(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind10(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x10000)) {
            u32 index = 0x9A9 + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind11 : WorldAmbientSprite {
    enum { KIND = 11 };
    WorldAmbientKind11(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind11(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        switch (motion.state) {
        case 0:
            if ((rand() >> 4) & 3)
                PlayWorldAmbientSpriteSound(this, 0xCF);
            motion.direction_ticks = (RandomBelow(2) + 6) * 60;
            motion.state = 1;
            break;
        case 1:
            if (--motion.direction_ticks < 0)
                motion.state = 0;
            break;
        }
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientKind12 : WorldAmbientSprite {
    enum { KIND = 12 };
    WorldAmbientKind12(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientKind12(GameObject * world);
    virtual void Update()
    {
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};



// World slot 84 saves exactly three ambient records. The flag chooses between
// restoring those records and generating a fresh set after vfunc_14.
struct WorldAmbientEntity : AEntity {
    inline WorldAmbientEntity(GameObject * world, GameStateActorRecord * records);

    virtual ~WorldAmbientEntity();
    virtual void vfunc_14();
    virtual EntityVisualController * CreateVisualController();

    /* +18 */ GameStateActorRecord * records;
    /* +1C */ bool restore_saved_records;
};




extern "C" i16 const gWorldAmbientSpawnPositions[];
extern "C" i16 const gWorldAmbientSineTable[];
extern "C" WorldAmbientSpawnWeights const gWorldAmbientDaySpawnWeights[];
extern "C" WorldAmbientSpawnWeights const gWorldAmbientNightSpawnWeights[];


#endif // WORLD_AMBIENT_SPRITES_HH
