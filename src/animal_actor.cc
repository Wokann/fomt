#include "animal_actor.hh"
#include <stdlib.h>
#include "player_actor.hh"
#include "world_prop_entities.hh"
#include "dog.hh"
#include "cow.hh"
#include "sheep.hh"
#include "chicken.hh"
#include "game_world.hh"
#include "game_scene.hh"
#include "game_scene_actions.hh"
#include "random.hh"
#include "animal_response.hh"

static inline i32 AnimalActorDistance(i32 a, i32 b)
{
    return abs(a - b);
}

static inline u32 SelectAnimalBehaviorDuration(ActorBehaviorTiming const & timing, u32 frames_per_unit)
{
    return timing.base_duration * frames_per_unit + RandomBelow(timing.random_duration * frames_per_unit);
}

static inline u32 GetBarnAnimalBehavior(BarnAnimal const & animal)
{
    switch (static_cast<i32>(animal.state)) {
    default:
        return 0;
    case BarnAnimal::STATE_MOVEMENT:
        return animal.movement.behavior;
    case BarnAnimal::STATE_REACTION:
        return animal.reaction.bits.retreat_frames ? 6 : 1;
    case BarnAnimal::STATE_APPROACH:
    case BarnAnimal::STATE_PUSHED:
        return 1;
    }
}

AnimalActor::AnimalActor(GameObject * game_object, ActorLocation const & location, u32 animation)
    : AActorEntity(game_object, location, 2, animation), sound_requested(false)
{
}

bool AActorEntity::IsOnCurrentMap() const
{
    return game_object->vfunc_14() == location_map;
}

void AActorEntity::SetMovementSpeed(i32 speed_q16)
{
    i32 x_speed = 0;
    i32 y_speed = 0;
    if (speed_q16 != 0) {
        fu8 direction = facing;
        switch (direction) {
        case FACING_DOWN: y_speed = speed_q16; break;
        case FACING_UP: y_speed = -speed_q16; break;
        case FACING_LEFT: x_speed = -speed_q16; break;
        case FACING_RIGHT: x_speed = speed_q16; break;
        }
    }
    x_speed_q16 = x_speed;
    y_speed_q16 = y_speed;
}

void AnimalActor::RequestSound(u32 song_id)
{
    if (sound_requested || !IsOnCurrentMap())
        return;
    GameSceneSongPlayerPool & pool =
        static_cast<GameSceneWorld *>(game_object)->GetSongPlayerPool();
    FindActorSoundPlayer(pool)->Start(song_id);
    sound_requested = true;
}

bool AActorEntity::IsAnimationComplete() const
{
    EntitySpriteController * sprite = static_cast<EntitySpriteController *>(unk_10.Get());
    if (sprite != 0) {
        bool complete = false;
        IndexedResourceHandle const * animation = &sprite->sprite.handle;
        u32 active = 0;
        if (animation->metric_scaled != 0)
            active = animation->scroll_delta != 0;
        if (active == 0 || WouldIndexedResourceHandleWrap(animation))
            complete = true;
        return complete;
    }
    return true;
}

void AActorEntity::ApplyMovement(ActorMovementBounds * bounds)
{
    i32 old_x_q16 = x_q16;
    i32 old_y_q16 = y_q16;
    i32 next_x_q16 = old_x_q16 + x_speed_q16;
    i32 next_y_q16 = old_y_q16 + y_speed_q16;
    if (bounds != 0) {
        ActorMovementBounds & limits = *bounds;
        i32 old_x = old_x_q16 >> 16;
        i32 old_y = old_y_q16 >> 16;
        i32 dy = (next_y_q16 >> 16) - old_y;
        i32 dx = (next_x_q16 >> 16) - old_x;
        if (dy > 0 && dy > limits.GetDown())
            next_y_q16 = (old_y + limits.GetDown()) << 16;
        if (dy < 0 && dy < limits.GetUp())
            next_y_q16 = (old_y + limits.GetUp()) << 16;
        if (dx < 0 && dx < limits.GetLeft())
            next_x_q16 = (old_x + limits.GetLeft()) << 16;
        if (dx > 0 && dx > limits.GetRight())
            next_x_q16 = (old_x + limits.GetRight()) << 16;
    }
    x_q16 = next_x_q16;
    y_q16 = next_y_q16;
}

Box AnimalActor::GetBox() const
{
    return Box(-7, -9, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

// Trivial virtual stubs. Both regions keep them as one-instruction entries; the
// shared base class reports "no" for every capability and does nothing on the
// behaviour hooks, so the C++ forms reproduce those bytes exactly in all regions.
void AnimalActor::RespondToBell(Location const & origin)
{
}

void AnimalActor::vfunc_40()
{
}

bool AnimalActor::CanBeHit() const
{
    return false;
}

bool AnimalActor::CanReceiveCowMiraclePotion() const
{
    return false;
}

bool AnimalActor::CanReceiveSheepMiraclePotion() const
{
    return false;
}

bool AnimalActor::CanBeBrushed() const
{
    return false;
}

bool AnimalActor::CanBeMilked() const
{
    return false;
}

bool AnimalActor::CanBeSheared() const
{
    return false;
}

bool AnimalActor::IsSick() const
{
    return false;
}

bool AnimalActor::CanBeAttackedByWildDog() const
{
    return false;
}

void AnimalActor::ReactToToolHit()
{
}

void AnimalActor::StartCowPregnancy()
{
}

void AnimalActor::StartSheepPregnancy()
{
}

void AnimalActor::Brush()
{
}

Livestock::ProductRank AnimalActor::Milk()
{
    return (Livestock::ProductRank)5;
}

Livestock::ProductRank AnimalActor::Shear()
{
    return (Livestock::ProductRank)5;
}

void AnimalActor::CureSickness()
{
}

void AnimalActor::ReactToDogAttack()
{
}

void AnimalActor::RespondToPush(u32 facing, u32 frames)
{
}

asm_unified(
    ".include \"asm/macro.inc\"\n"
);
static inline void UpdateAnimalActorVisual(AnimalActor & actor)
{
    actor.sound_requested = false;
    if (actor.animation_countdown != 0)
        --actor.animation_countdown;
    else
        actor.animation_countdown = actor.animation_reload;
    EntityVisualController * visual = actor.unk_10.Get();
    if (visual != nullptr)
        visual->Update();
}

#if defined(REGION_JP)
asm_unified(
    "    .thumb_func\n"
    "\n"
    "    .align 2, 0\n"
    "\n"
);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#endif

DogActor::DogActor(GameObject * world, Dog * saved, Location * ball_location)
    : AnimalActor(world, saved->GetLocation(), ANIMATION_ID_0832),
      dog(saved), ball_location(ball_location), jump_in_progress(false)
{
    if (saved->state == Dog::STATE_RETURN_BALL) {
        DogBallEntity * ball = static_cast<DogBallEntity *>(world->GetEntity(ENTITY_BALL));
        if (ball != 0) {
            if (ball->GetMap() == GetMap())
                ball->SetCarriedPosition(GetQ16X(), GetQ16Y(), GetAnim(), facing);
            else
                PauseMovement(0);
        }
    }
    SetBehavior(GetBehavior(), facing);
}


DogActor::~DogActor()
{
    if (jump_in_progress) {
        x_q16 = jump_target_x * 65536;
        y_q16 = jump_target_y * 65536;
    }
    dog->SetLocation(GetLocation());
}


void DogActor::PauseMovement(u32 frames)
{
    if (dog->state == Dog::STATE_RETURN_BALL)
        DropBall();
    DogMovementState command;
    command.frames_remaining = frames;
    command.behavior = 0;
    dog->SetMovementState(&command);
    SetBehavior(0, facing);
}

bool IsDogActorCarryingBall(DogActor const * actor)
{
    return actor->dog->state == Dog::STATE_RETURN_BALL;
}

void DogActor::Update(EntityUpdateContext const & context)
{
    UpdateBehavior();
    UpdateAnimalActorVisual(*this);
}

void DogActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    if (IsActorAxisMotionComplete(*this))
        UpdateBehavior();
    AActorEntity::UpdateWhileSuspended(context);
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start UpdateBehavior__8DogActor\n"
    "UpdateBehavior__8DogActor:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0xfc\n"
    "    adds r6, r0, #0\n"
    "    ldr r0, [r6]\n"
    "    str r0, [sp, #0xd8]\n"
    "    ldr r1, [r6, #0x34]\n"
    "    mov sl, r1\n"
    "    mov r0, sl\n"
    "    bl GetGrowthStage__C3Dog\n"
    "    adds r5, r0, #0\n"
    "    ldrh r2, [r6, #4]\n"
    "    str r2, [sp, #0xdc]\n"
    "    ldr r3, [sp, #0xd8]\n"
    "    ldr r1, [r3]\n"
    "    add r0, sp, #8\n"
    "    ldr r3, [r1, #0x34]\n"
    "    ldr r1, [sp, #0xd8]\n"
    "    bl _call_via_r3\n"
    "    ldr r1, [r6, #0x14]\n"
    "    add r4, sp, #0x7c\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    movs r1, #0\n"
    "    movs r0, #0\n"
    "    mov r8, r4\n"
    "    ldr r4, [sp, #0xdc]\n"
    "    cmp r4, #8\n"
    "    bgt .Ljp_080202AC\n"
    "    movs r0, #1\n"
    ".Ljp_080202AC:\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080202B6\n"
    "    cmp r5, #1\n"
    "    bne .Ljp_080202B6\n"
    "    movs r1, #1\n"
    ".Ljp_080202B6:\n"
    "    adds r2, r1, #0\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_080202D0\n"
    "    mov r7, r8\n"
    "    movs r1, #4\n"
    "    ldrsh r0, [r7, r1]\n"
    "    add r1, sp, #0x7c\n"
    "    movs r3, #0\n"
    "    ldrsh r1, [r1, r3]\n"
    "    subs r0, r0, r1\n"
    "    adds r0, #0x10\n"
    "    str r0, [sp, #0xe0]\n"
    "    b .Ljp_080202D4\n"
    ".Ljp_080202D0:\n"
    "    movs r4, #0\n"
    "    str r4, [sp, #0xe0]\n"
    ".Ljp_080202D4:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_080202EA\n"
    "    mov r7, r8\n"
    "    movs r1, #6\n"
    "    ldrsh r0, [r7, r1]\n"
    "    movs r2, #2\n"
    "    ldrsh r1, [r7, r2]\n"
    "    subs r0, r0, r1\n"
    "    adds r0, #0x10\n"
    "    str r0, [sp, #0xe4]\n"
    "    b .Ljp_080202EE\n"
    ".Ljp_080202EA:\n"
    "    movs r3, #0\n"
    "    str r3, [sp, #0xe4]\n"
    ".Ljp_080202EE:\n"
    "    add r4, sp, #0x14\n"
    "    movs r7, #0x21\n"
    "    str r7, [sp, #0x14]\n"
    "    movs r0, #0x21\n"
    "    rsbs r0, r0, #0\n"
    "    str r0, [r4, #4]\n"
    "    str r0, [r4, #8]\n"
    "    str r7, [r4, #0xc]\n"
    "    add r1, sp, #0x28\n"
    "    add r0, sp, #8\n"
    "    ldm r0!, {r2, r3, r7}\n"
    "    stm r1!, {r2, r3, r7}\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    ldr r1, [sp, #0x80]\n"
    "    str r0, [sp, #0x34]\n"
    "    str r1, [sp, #0x38]\n"
    "    movs r0, #0x20\n"
    "    str r0, [r4, #0x28]\n"
    "    ldr r1, [sp, #0xe0]\n"
    "    str r1, [sp, #0x40]\n"
    "    ldr r2, [sp, #0xe4]\n"
    "    str r2, [sp, #0x44]\n"
    "    ldr r3, [sp, #0xd8]\n"
    "    ldr r0, [r3]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r3, #0\n"
    "    movs r1, #0\n"
    "    bl _call_via_r2\n"
    "    mov sb, r0\n"
    "    ldr r7, [sp, #0xd8]\n"
    "    ldr r0, [r7]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #0x4a\n"
    "    bl _call_via_r2\n"
    "    adds r7, r0, #0\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0xe8]\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x40\n"
    "    ldrb r1, [r0]\n"
    "    str r0, [sp, #0xf8]\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_0802034C\n"
    "    b .Ljp_08020482\n"
    ".Ljp_0802034C:\n"
    "    movs r1, #0\n"
    "    ldrh r0, [r6, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08020356\n"
    "    movs r1, #1\n"
    ".Ljp_08020356:\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_0802035C\n"
    "    b .Ljp_08020482\n"
    ".Ljp_0802035C:\n"
    "    add r1, sp, #0xe8\n"
    "    ldrb r2, [r1]\n"
    "    ldr r1, [sp, #0xf8]\n"
    "    strb r2, [r1]\n"
    "    movs r2, #0x3c\n"
    "    ldrsh r0, [r6, r2]\n"
    "    lsls r0, r0, #0x10\n"
    "    str r0, [r6, #8]\n"
    "    movs r3, #0x3e\n"
    "    ldrsh r0, [r6, r3]\n"
    "    lsls r0, r0, #0x10\n"
    "    str r0, [r6, #0xc]\n"
    "    ldr r1, [r6, #0x14]\n"
    "    add r4, sp, #0x84\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, [r4, #4]\n"
    "    str r0, [sp, #0x7c]\n"
    "    str r1, [sp, #0x80]\n"
    "    mov r4, r8\n"
    "    movs r0, #4\n"
    "    ldrsh r5, [r4, r0]\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r4, r1]\n"
    "    subs r5, r5, r0\n"
    "    adds r5, #0x10\n"
    "    mov ip, r5\n"
    "    movs r2, #6\n"
    "    ldrsh r4, [r4, r2]\n"
    "    mov r3, r8\n"
    "    movs r5, #2\n"
    "    ldrsh r0, [r3, r5]\n"
    "    subs r4, r4, r0\n"
    "    adds r4, #0x10\n"
    "    mov r8, r4\n"
    "    add r1, sp, #0x48\n"
    "    movs r0, #0x21\n"
    "    str r0, [sp, #0x48]\n"
    "    movs r2, #0x21\n"
    "    rsbs r2, r2, #0\n"
    "    str r2, [r1, #4]\n"
    "    str r2, [r1, #8]\n"
    "    str r0, [r1, #0xc]\n"
    "    add r2, sp, #0x5c\n"
    "    add r0, sp, #8\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r2!, {r3, r4, r5}\n"
    "    ldr r2, [sp, #0x7c]\n"
    "    ldr r3, [sp, #0x80]\n"
    "    str r2, [sp, #0x68]\n"
    "    str r3, [sp, #0x6c]\n"
    "    movs r0, #0x20\n"
    "    str r0, [r1, #0x28]\n"
    "    mov r2, ip\n"
    "    str r2, [sp, #0x74]\n"
    "    mov r3, r8\n"
    "    str r3, [sp, #0x78]\n"
    "    add r0, sp, #0x14\n"
    "    movs r2, #0x34\n"
    "    bl memcpy\n"
    "    mov r4, sb\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08020404\n"
    "    ldrh r0, [r4, #4]\n"
    "    ldr r5, [sp, #0xdc]\n"
    "    cmp r0, r5\n"
    "    bne .Ljp_08020404\n"
    "    ldr r1, [r4, #0x14]\n"
    "    add r4, sp, #0x8c\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    mov r1, sb\n"
    "    bl _call_via_r2\n"
    "    add r0, sp, #0x14\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #1\n"
    "    bl ClipAgainstBox__19ActorMovementBoundsRC3BoxUi\n"
    ".Ljp_08020404:\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_08020428\n"
    "    ldrh r0, [r7, #4]\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_08020428\n"
    "    ldr r1, [r7, #0x14]\n"
    "    add r4, sp, #0x94\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r7, #0\n"
    "    bl _call_via_r2\n"
    "    add r0, sp, #0x14\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0\n"
    "    bl ClipAgainstBox__19ActorMovementBoundsRC3BoxUi\n"
    ".Ljp_08020428:\n"
    "    adds r0, r6, #0\n"
    "    bl GetBehavior__C8DogActor\n"
    "    adds r1, r0, #0\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x20\n"
    "    ldrb r2, [r4]\n"
    "    adds r0, r6, #0\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #0x20]\n"
    "    cmp r0, #5\n"
    "    beq .Ljp_08020448\n"
    "    bl .Ljp_08020E34\n"
    ".Ljp_08020448:\n"
    "    ldr r3, [sp, #0xe8]\n"
    "    cmp r3, #0\n"
    "    bne .Ljp_08020466\n"
    "    ldr r5, [sp, #0xd8]\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    str r0, [sp, #0xe8]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08020466\n"
    "    bl .Ljp_08020E34\n"
    ".Ljp_08020466:\n"
    "    ldr r7, [sp, #0xe8]\n"
    "    ldrh r0, [r7, #4]\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    cmp r0, r1\n"
    "    beq .Ljp_08020474\n"
    "    bl .Ljp_08020E34\n"
    ".Ljp_08020474:\n"
    "    ldrh r1, [r6, #0x22]\n"
    "    ldrb r2, [r4]\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateCarriedAnimation__13DogBallEntityUiUi\n"
    "    bl .Ljp_08020E34\n"
    ".Ljp_08020482:\n"
    "    mov r2, sb\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_080204A8\n"
    "    ldrh r0, [r2, #4]\n"
    "    ldr r3, [sp, #0xdc]\n"
    "    cmp r0, r3\n"
    "    bne .Ljp_080204A8\n"
    "    ldr r1, [r2, #0x14]\n"
    "    add r4, sp, #0x9c\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    mov r1, sb\n"
    "    bl _call_via_r2\n"
    "    add r0, sp, #0x14\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #1\n"
    "    bl ClipAgainstBox__19ActorMovementBoundsRC3BoxUi\n"
    ".Ljp_080204A8:\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_080204CC\n"
    "    ldrh r0, [r7, #4]\n"
    "    ldr r4, [sp, #0xdc]\n"
    "    cmp r0, r4\n"
    "    bne .Ljp_080204CC\n"
    "    ldr r1, [r7, #0x14]\n"
    "    add r4, sp, #0xa4\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r7, #0\n"
    "    bl _call_via_r2\n"
    "    add r0, sp, #0x14\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0\n"
    "    bl ClipAgainstBox__19ActorMovementBoundsRC3BoxUi\n"
    ".Ljp_080204CC:\n"
    "    ldr r7, [sp, #0xf8]\n"
    "    ldrb r0, [r7]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080204D6\n"
    "    b .Ljp_0802062E\n"
    ".Ljp_080204D6:\n"
    "    cmp r5, #1\n"
    "    beq .Ljp_080204DC\n"
    "    b .Ljp_0802062E\n"
    ".Ljp_080204DC:\n"
    "    movs r1, #0xa\n"
    "    ldrsh r0, [r6, r1]\n"
    "    str r0, [sp, #0xec]\n"
    "    movs r3, #0xe\n"
    "    ldrsh r2, [r6, r3]\n"
    "    str r2, [sp, #0xf0]\n"
    "    ldr r4, [r6, #0x18]\n"
    "    mov r8, r4\n"
    "    ldr r7, [r6, #0x1c]\n"
    "    adds r4, r0, #0\n"
    "    adds r5, r2, #0\n"
    "    cmp r7, #0\n"
    "    ble .Ljp_08020528\n"
    "    ldr r1, [sp, #0x14]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r1, r0\n"
    "    ble .Ljp_08020508\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshDown__19ActorMovementBounds\n"
    "    ldr r0, [sp, #0x14]\n"
    "    b .Ljp_0802050A\n"
    ".Ljp_08020508:\n"
    "    adds r0, r1, #0\n"
    ".Ljp_0802050A:\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08020528\n"
    "    ldr r1, [sp, #0x14]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r1, r0\n"
    "    ble .Ljp_0802051C\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshDown__19ActorMovementBounds\n"
    ".Ljp_0802051C:\n"
    "    add r1, sp, #0x24\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020528\n"
    "    ldr r2, [sp, #0xe4]\n"
    "    adds r5, r5, r2\n"
    ".Ljp_08020528:\n"
    "    cmp r7, #0\n"
    "    bge .Ljp_08020560\n"
    "    ldr r1, [sp, #0x18]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmn r1, r0\n"
    "    bge .Ljp_0802053E\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshUp__19ActorMovementBounds\n"
    "    ldr r0, [sp, #0x18]\n"
    "    b .Ljp_08020540\n"
    ".Ljp_0802053E:\n"
    "    adds r0, r1, #0\n"
    ".Ljp_08020540:\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08020560\n"
    "    ldr r1, [sp, #0x3c]\n"
    "    ldr r0, [sp, #0x18]\n"
    "    cmn r0, r1\n"
    "    bge .Ljp_08020552\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshUp__19ActorMovementBounds\n"
    ".Ljp_08020552:\n"
    "    movs r3, #0x25\n"
    "    add r3, sp\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020560\n"
    "    ldr r7, [sp, #0xe4]\n"
    "    subs r5, r5, r7\n"
    ".Ljp_08020560:\n"
    "    mov r0, r8\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0802059A\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmn r1, r0\n"
    "    bge .Ljp_08020578\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshLeft__19ActorMovementBounds\n"
    "    ldr r0, [sp, #0x1c]\n"
    "    b .Ljp_0802057A\n"
    ".Ljp_08020578:\n"
    "    adds r0, r1, #0\n"
    ".Ljp_0802057A:\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802059A\n"
    "    ldr r1, [sp, #0x3c]\n"
    "    ldr r0, [sp, #0x1c]\n"
    "    cmn r0, r1\n"
    "    bge .Ljp_0802058C\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshLeft__19ActorMovementBounds\n"
    ".Ljp_0802058C:\n"
    "    movs r1, #0x26\n"
    "    add r1, sp\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802059A\n"
    "    ldr r2, [sp, #0xe0]\n"
    "    subs r4, r4, r2\n"
    ".Ljp_0802059A:\n"
    "    mov r3, r8\n"
    "    cmp r3, #0\n"
    "    ble .Ljp_080205D4\n"
    "    ldr r1, [sp, #0x20]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r1, r0\n"
    "    ble .Ljp_080205B2\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshRight__19ActorMovementBounds\n"
    "    ldr r0, [sp, #0x20]\n"
    "    b .Ljp_080205B4\n"
    ".Ljp_080205B2:\n"
    "    adds r0, r1, #0\n"
    ".Ljp_080205B4:\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_080205D4\n"
    "    ldr r1, [sp, #0x20]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r1, r0\n"
    "    ble .Ljp_080205C6\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshRight__19ActorMovementBounds\n"
    ".Ljp_080205C6:\n"
    "    movs r7, #0x27\n"
    "    add r7, sp\n"
    "    ldrb r0, [r7]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080205D4\n"
    "    ldr r0, [sp, #0xe0]\n"
    "    adds r4, r4, r0\n"
    ".Ljp_080205D4:\n"
    "    ldr r1, [sp, #0xec]\n"
    "    cmp r4, r1\n"
    "    bne .Ljp_080205E0\n"
    "    ldr r2, [sp, #0xf0]\n"
    "    cmp r5, r2\n"
    "    beq .Ljp_0802062E\n"
    ".Ljp_080205E0:\n"
    "    strh r4, [r6, #0x3c]\n"
    "    strh r5, [r6, #0x3e]\n"
    "    movs r0, #1\n"
    "    ldr r3, [sp, #0xf8]\n"
    "    strb r0, [r3]\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x20\n"
    "    ldrb r2, [r4]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xc\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x20]\n"
    "    cmp r0, #5\n"
    "    bne .Ljp_0802062E\n"
    "    ldr r7, [sp, #0xe8]\n"
    "    cmp r7, #0\n"
    "    bne .Ljp_0802061A\n"
    "    ldr r1, [sp, #0xd8]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    str r0, [sp, #0xe8]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802062E\n"
    ".Ljp_0802061A:\n"
    "    ldr r2, [sp, #0xe8]\n"
    "    ldrh r0, [r2, #4]\n"
    "    ldr r3, [sp, #0xdc]\n"
    "    cmp r0, r3\n"
    "    bne .Ljp_0802062E\n"
    "    ldrh r1, [r6, #0x22]\n"
    "    ldrb r2, [r4]\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    bl UpdateCarriedAnimation__13DogBallEntityUiUi\n"
    ".Ljp_0802062E:\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x20]\n"
    "    cmp r0, #6\n"
    "    bls .Ljp_0802063A\n"
    "    bl .Ljp_08020E34\n"
    ".Ljp_0802063A:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Ljp_08020644 @ =.Ljp_08020648\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_08020644: .word .Ljp_08020648\n"
    ".Ljp_08020648: @ jump table\n"
    "    .word .Ljp_08020664 @ case 0\n"
    "    .word .Ljp_080207E8 @ case 1\n"
    "    .word .Ljp_080208CC @ case 2\n"
    "    .word .Ljp_080209A8 @ case 3\n"
    "    .word .Ljp_08020ACC @ case 4\n"
    "    .word .Ljp_08020B78 @ case 5\n"
    "    .word .Ljp_08020CA0 @ case 6\n"
    ".Ljp_08020664:\n"
    "    movs r5, #0x24\n"
    "    add r5, sl\n"
    "    mov sb, r5\n"
    "    mov r7, sl\n"
    "    ldrh r4, [r7, #0x24]\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_080206FC\n"
    "    ldr r5, [r6, #0x18]\n"
    "    ldr r7, [r6, #0x1c]\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    "    cmp r5, #0\n"
    "    bge .Ljp_08020696\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmn r1, r0\n"
    "    bge .Ljp_0802068E\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshLeft__19ActorMovementBounds\n"
    "    ldr r1, [sp, #0x1c]\n"
    ".Ljp_0802068E:\n"
    "    movs r0, #0x10\n"
    "    rsbs r0, r0, #0\n"
    "    cmp r1, r0\n"
    "    bgt .Ljp_080206EA\n"
    ".Ljp_08020696:\n"
    "    cmp r5, #0\n"
    "    ble .Ljp_080206B2\n"
    "    ldr r1, [sp, #0x20]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r1, r0\n"
    "    ble .Ljp_080206AC\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshRight__19ActorMovementBounds\n"
    "    ldr r0, [sp, #0x20]\n"
    "    b .Ljp_080206AE\n"
    ".Ljp_080206AC:\n"
    "    adds r0, r1, #0\n"
    ".Ljp_080206AE:\n"
    "    cmp r0, #0xf\n"
    "    ble .Ljp_080206EA\n"
    ".Ljp_080206B2:\n"
    "    cmp r7, #0\n"
    "    bge .Ljp_080206CE\n"
    "    ldr r1, [sp, #0x18]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmn r1, r0\n"
    "    bge .Ljp_080206C6\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshUp__19ActorMovementBounds\n"
    "    ldr r1, [sp, #0x18]\n"
    ".Ljp_080206C6:\n"
    "    movs r0, #0x10\n"
    "    rsbs r0, r0, #0\n"
    "    cmp r1, r0\n"
    "    bgt .Ljp_080206EA\n"
    ".Ljp_080206CE:\n"
    "    cmp r7, #0\n"
    "    ble .Ljp_080206EE\n"
    "    ldr r1, [sp, #0x14]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r1, r0\n"
    "    ble .Ljp_080206E4\n"
    "    add r0, sp, #0x14\n"
    "    bl RefreshDown__19ActorMovementBounds\n"
    "    ldr r0, [sp, #0x14]\n"
    "    b .Ljp_080206E6\n"
    ".Ljp_080206E4:\n"
    "    adds r0, r1, #0\n"
    ".Ljp_080206E6:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_080206EE\n"
    ".Ljp_080206EA:\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    ".Ljp_080206EE:\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_080206F8\n"
    "    movs r4, #0\n"
    "    b .Ljp_080207DC\n"
    ".Ljp_080206F8:\n"
    "    subs r4, #1\n"
    "    b .Ljp_080207DC\n"
    ".Ljp_080206FC:\n"
    "    ldr r3, [sp, #0xf8]\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_080207DC\n"
    "    adds r0, r6, #0\n"
    "    bl IsAnimationComplete__C12AActorEntity\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080207DC\n"
    "    mov r0, sl\n"
    "    bl GetGrowthStage__C3Dog\n"
    "    cmp r0, #1\n"
    "    bne .Ljp_0802075C\n"
    "    ldr r4, [sp, #0xd8]\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x2d\n"
    "    bl _call_via_r2\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802075C\n"
    "    ldrh r0, [r0, #4]\n"
    "    ldr r5, [sp, #0xdc]\n"
    "    cmp r0, r5\n"
    "    bne .Ljp_0802075C\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xa9\n"
    "    bl RequestSound__11AnimalActorUi\n"
    "    ldr r2, .Ljp_08020754 @ =0xFFFF0000\n"
    "    add r1, sp, #0xac\n"
    "    ldr r0, [r1]\n"
    "    ands r0, r2\n"
    "    ldr r2, .Ljp_08020758 @ =0xFF00FFFF\n"
    "    ands r0, r2\n"
    "    str r0, [r1]\n"
    "    mov r0, sl\n"
    "    bl SetAttackState__3DogPC14DogAttackState\n"
    "    b .Ljp_08020D6A\n"
    "    .align 2, 0\n"
    ".Ljp_08020754: .word 0xFFFF0000\n"
    ".Ljp_08020758: .word 0xFF00FFFF\n"
    ".Ljp_0802075C:\n"
    "    ldr r7, [sp, #0xd8]\n"
    "    ldr r0, [r7]\n"
    "    movs r1, #0xa2\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    ldrb r0, [r0, #0xa]\n"
    "    lsls r0, r0, #0x1b\n"
    "    lsrs r0, r0, #0x1b\n"
    "    movs r4, #0\n"
    "    subs r0, #6\n"
    "    cmp r0, #0xe\n"
    "    bls .Ljp_0802077E\n"
    "    movs r4, #1\n"
    ".Ljp_0802077E:\n"
    "    mov r0, sl\n"
    "    bl GetGrowthStage__C3Dog\n"
    "    movs r1, #0x68\n"
    "    muls r4, r1, r4\n"
    "    movs r1, #0x34\n"
    "    muls r0, r1, r0\n"
    "    ldr r1, .Ljp_080207E4 @ =gDogBehaviorTimings\n"
    "    adds r0, r0, r1\n"
    "    adds r4, r4, r0\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xd\n"
    "    bl SelectActorBehaviorTimingIndex\n"
    "    adds r7, r0, #0\n"
    "    lsls r0, r7, #2\n"
    "    adds r4, r4, r0\n"
    "    movs r5, #0x3c\n"
    "    ldrb r0, [r4, #2]\n"
    "    muls r0, r5, r0\n"
    "    bl RandomBelow\n"
    "    ldrb r1, [r4, #1]\n"
    "    muls r1, r5, r1\n"
    "    adds r4, r1, r0\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r5, [r0]\n"
    "    movs r0, #4\n"
    "    bl RandomBelow\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_080207CE\n"
    "    cmp r1, #3\n"
    "    beq .Ljp_080207CE\n"
    "    adds r0, r5, #0\n"
    "    bl GetRelativeFacing\n"
    "    adds r5, r0, #0\n"
    ".Ljp_080207CE:\n"
    "    mov r2, sb\n"
    "    strb r7, [r2, #2]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r5, #0\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    ".Ljp_080207DC:\n"
    "    mov r3, sb\n"
    "    strh r4, [r3]\n"
    "    b .Ljp_08020E34\n"
    "    .align 2, 0\n"
    ".Ljp_080207E4: .word gDogBehaviorTimings\n"
    ".Ljp_080207E8:\n"
    "    mov r4, sl\n"
    "    adds r4, #0x24\n"
    "    mov r7, sl\n"
    "    ldrh r5, [r7, #0x24]\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_080207F6\n"
    "    subs r5, #1\n"
    ".Ljp_080207F6:\n"
    "    ldrh r2, [r4, #2]\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_080207FE\n"
    "    subs r2, #1\n"
    ".Ljp_080207FE:\n"
    "    ldr r1, [sp, #0xf8]\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802080E\n"
    "    mov r3, sl\n"
    "    strh r5, [r3, #0x24]\n"
    "    strh r2, [r4, #2]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_0802080E:\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_080208AE\n"
    "    mov r7, sb\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_080208AE\n"
    "    ldrh r0, [r7, #4]\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_080208AE\n"
    "    movs r7, #0xa\n"
    "    ldrsh r3, [r6, r7]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r1, [r6, r0]\n"
    "    mov r7, sb\n"
    "    movs r0, #0xa\n"
    "    ldrsh r7, [r7, r0]\n"
    "    mov r8, r7\n"
    "    mov r7, sb\n"
    "    movs r0, #0xe\n"
    "    ldrsh r7, [r7, r0]\n"
    "    mov sb, r7\n"
    "    mov r7, r8\n"
    "    subs r0, r7, r3\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020842\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020842:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_08020854\n"
    "    mov r7, sb\n"
    "    subs r0, r7, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020850\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020850:\n"
    "    cmp r0, #0xf\n"
    "    ble .Ljp_080208AE\n"
    ".Ljp_08020854:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08020878\n"
    "    movs r7, #4\n"
    "    ldrsh r0, [r4, r7]\n"
    "    subs r0, r0, r3\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020864\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020864:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_080208A8\n"
    "    movs r7, #6\n"
    "    ldrsh r0, [r4, r7]\n"
    "    subs r0, r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020874\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020874:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_080208A8\n"
    ".Ljp_08020878:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    add r2, sp, #0x14\n"
    "    str r2, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    adds r0, r3, #0\n"
    "    mov r2, r8\n"
    "    mov r3, sb\n"
    "    bl SelectApproachFacing\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #2\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    movs r0, #0x1e\n"
    "    bl RandomBelow\n"
    "    adds r2, r0, #1\n"
    "    mov r3, r8\n"
    "    strh r3, [r4, #4]\n"
    "    mov r7, sb\n"
    "    strh r7, [r4, #6]\n"
    ".Ljp_080208A8:\n"
    "    strh r5, [r4]\n"
    "    strh r2, [r4, #2]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_080208AE:\n"
    "    ldr r2, .Ljp_080208C4 @ =0xFFFF0000\n"
    "    add r1, sp, #0xb0\n"
    "    ldr r0, [r1]\n"
    "    ands r0, r2\n"
    "    movs r2, #0xb4\n"
    "    orrs r0, r2\n"
    "    ldr r2, .Ljp_080208C8 @ =0xFF00FFFF\n"
    "    ands r0, r2\n"
    "    str r0, [r1]\n"
    "    b .Ljp_08020D64\n"
    "    .align 2, 0\n"
    ".Ljp_080208C4: .word 0xFFFF0000\n"
    ".Ljp_080208C8: .word 0xFF00FFFF\n"
    ".Ljp_080208CC:\n"
    "    mov r7, sl\n"
    "    adds r7, #0x24\n"
    "    mov r0, sl\n"
    "    ldrh r0, [r0, #0x24]\n"
    "    mov r8, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080208E0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    add r8, r1\n"
    ".Ljp_080208E0:\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2, #0x24]\n"
    "    lsls r0, r1, #9\n"
    "    lsrs r5, r0, #0x19\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_080208EE\n"
    "    subs r5, #1\n"
    ".Ljp_080208EE:\n"
    "    ldrb r4, [r7, #3]\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_080208F6\n"
    "    subs r4, #1\n"
    ".Ljp_080208F6:\n"
    "    ldr r3, [sp, #0xf8]\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020906\n"
    "    mov r1, r8\n"
    "    mov r0, sl\n"
    "    strh r1, [r0, #0x24]\n"
    "    b .Ljp_08020970\n"
    ".Ljp_08020906:\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08020984\n"
    "    lsls r0, r1, #8\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020924\n"
    "    ldr r3, [sp, #0xd8]\n"
    "    ldr r0, [r3]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r3, #0\n"
    "    movs r1, #0x2d\n"
    "    bl _call_via_r2\n"
    "    adds r3, r0, #0\n"
    "    b .Ljp_08020926\n"
    ".Ljp_08020924:\n"
    "    mov r3, sb\n"
    ".Ljp_08020926:\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08020984\n"
    "    ldrh r0, [r3, #4]\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_08020984\n"
    "    cmp r4, #0\n"
    "    bne .Ljp_0802096C\n"
    "    movs r2, #0xa\n"
    "    ldrsh r0, [r6, r2]\n"
    "    movs r4, #0xe\n"
    "    ldrsh r1, [r6, r4]\n"
    "    movs r4, #0xa\n"
    "    ldrsh r2, [r3, r4]\n"
    "    movs r4, #0xe\n"
    "    ldrsh r3, [r3, r4]\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x20\n"
    "    ldrb r4, [r4]\n"
    "    mov sb, r4\n"
    "    add r4, sp, #0x14\n"
    "    str r4, [sp]\n"
    "    mov r4, sb\n"
    "    str r4, [sp, #4]\n"
    "    bl SelectRetreatFacing\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #2\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    movs r0, #0x1e\n"
    "    bl RandomBelow\n"
    "    adds r4, r0, #1\n"
    ".Ljp_0802096C:\n"
    "    mov r0, r8\n"
    "    strh r0, [r7]\n"
    ".Ljp_08020970:\n"
    "    movs r0, #0x7f\n"
    "    ands r5, r0\n"
    "    ldrb r1, [r7, #2]\n"
    "    movs r0, #0x80\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r5\n"
    "    strb r0, [r7, #2]\n"
    "    strb r4, [r7, #3]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020984:\n"
    "    adds r0, r6, #0\n"
    "    bl StopActorSpriteEffect\n"
    "    ldr r2, .Ljp_080209A0 @ =0xFFFF0000\n"
    "    add r1, sp, #0xb4\n"
    "    ldr r0, [r1]\n"
    "    ands r0, r2\n"
    "    movs r2, #0xb4\n"
    "    orrs r0, r2\n"
    "    ldr r2, .Ljp_080209A4 @ =0xFF00FFFF\n"
    "    ands r0, r2\n"
    "    str r0, [r1]\n"
    "    b .Ljp_08020D64\n"
    "    .align 2, 0\n"
    ".Ljp_080209A0: .word 0xFFFF0000\n"
    ".Ljp_080209A4: .word 0xFF00FFFF\n"
    ".Ljp_080209A8:\n"
    "    mov r5, sl\n"
    "    adds r5, #0x24\n"
    "    mov r1, sl\n"
    "    ldrh r7, [r1, #0x24]\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_080209B6\n"
    "    subs r7, #1\n"
    ".Ljp_080209B6:\n"
    "    ldrh r4, [r5, #2]\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_080209BE\n"
    "    subs r4, #1\n"
    ".Ljp_080209BE:\n"
    "    ldr r2, [sp, #0xf8]\n"
    "    ldrb r0, [r2]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080209CE\n"
    "    mov r3, sl\n"
    "    strh r7, [r3, #0x24]\n"
    "    strh r4, [r5, #2]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_080209CE:\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_08020AAE\n"
    "    ldr r1, [sp, #0xd8]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    str r0, [sp, #0xe8]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020A9C\n"
    "    ldrh r0, [r0, #4]\n"
    "    ldr r2, [sp, #0xdc]\n"
    "    cmp r0, r2\n"
    "    bne .Ljp_08020A9C\n"
    "    movs r3, #0xa\n"
    "    ldrsh r2, [r6, r3]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r1, [r6, r0]\n"
    "    ldr r3, [sp, #0xe8]\n"
    "    movs r0, #0xa\n"
    "    ldrsh r3, [r3, r0]\n"
    "    mov sb, r3\n"
    "    ldr r3, [sp, #0xe8]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r3, [r3, r0]\n"
    "    mov r8, r3\n"
    "    mov r3, sb\n"
    "    subs r0, r3, r2\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020A10\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020A10:\n"
    "    cmp r0, #7\n"
    "    bgt .Ljp_08020A22\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020A1E\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020A1E:\n"
    "    cmp r0, #7\n"
    "    ble .Ljp_08020A78\n"
    ".Ljp_08020A22:\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08020A46\n"
    "    movs r3, #4\n"
    "    ldrsh r0, [r5, r3]\n"
    "    subs r0, r0, r2\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020A32\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020A32:\n"
    "    cmp r0, #7\n"
    "    bgt .Ljp_08020AA0\n"
    "    movs r3, #6\n"
    "    ldrsh r0, [r5, r3]\n"
    "    subs r0, r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020A42\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020A42:\n"
    "    cmp r0, #7\n"
    "    bgt .Ljp_08020AA0\n"
    ".Ljp_08020A46:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    add r4, sp, #0x14\n"
    "    str r4, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    adds r0, r2, #0\n"
    "    mov r2, sb\n"
    "    mov r3, r8\n"
    "    bl SelectApproachFacing\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #2\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    movs r0, #0x1e\n"
    "    bl RandomBelow\n"
    "    adds r4, r0, #1\n"
    "    mov r0, sb\n"
    "    strh r0, [r5, #4]\n"
    "    mov r1, r8\n"
    "    strh r1, [r5, #6]\n"
    "    b .Ljp_08020AA0\n"
    ".Ljp_08020A78:\n"
    "    movs r0, #0x78\n"
    "    bl RandomBelow\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    ldr r3, .Ljp_08020A98 @ =0xFFFF0000\n"
    "    add r1, sp, #0xb8\n"
    "    ldr r2, [r1]\n"
    "    ands r2, r3\n"
    "    orrs r2, r0\n"
    "    str r2, [r1]\n"
    "    mov r0, sl\n"
    "    bl SetBallPickupState__3DogPC18DogBallPickupState\n"
    "    b .Ljp_08020D6A\n"
    "    .align 2, 0\n"
    ".Ljp_08020A98: .word 0xFFFF0000\n"
    ".Ljp_08020A9C:\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08020AA6\n"
    ".Ljp_08020AA0:\n"
    "    strh r7, [r5]\n"
    "    strh r4, [r5, #2]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020AA6:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xaa\n"
    "    bl RequestSound__11AnimalActorUi\n"
    ".Ljp_08020AAE:\n"
    "    ldr r2, .Ljp_08020AC4 @ =0xFFFF0000\n"
    "    add r1, sp, #0xbc\n"
    "    ldr r0, [r1]\n"
    "    ands r0, r2\n"
    "    movs r2, #0xb4\n"
    "    orrs r0, r2\n"
    "    ldr r2, .Ljp_08020AC8 @ =0xFF00FFFF\n"
    "    ands r0, r2\n"
    "    str r0, [r1]\n"
    "    b .Ljp_08020D64\n"
    "    .align 2, 0\n"
    ".Ljp_08020AC4: .word 0xFFFF0000\n"
    ".Ljp_08020AC8: .word 0xFF00FFFF\n"
    ".Ljp_08020ACC:\n"
    "    ldr r2, [sp, #0xd8]\n"
    "    ldr r0, [r2]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    ldr r0, [sp, #0xd8]\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    str r0, [sp, #0xe8]\n"
    "    mov r3, sl\n"
    "    ldrh r1, [r3, #0x24]\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08020AE6\n"
    "    subs r1, #1\n"
    ".Ljp_08020AE6:\n"
    "    ldr r4, [sp, #0xe8]\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08020B54\n"
    "    ldrh r0, [r4, #4]\n"
    "    ldr r5, [sp, #0xdc]\n"
    "    cmp r0, r5\n"
    "    bne .Ljp_08020B54\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_08020B4E\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xa9\n"
    "    bl RequestSound__11AnimalActorUi\n"
    "    mov r0, sl\n"
    "    bl GetAffection__C6Animal\n"
    "    adds r1, r0, #0\n"
    "    lsls r0, r1, #4\n"
    "    subs r0, r0, r1\n"
    "    lsls r0, r0, #6\n"
    "    movs r1, #0xfb\n"
    "    bl __udivsi3\n"
    "    movs r7, #0xf0\n"
    "    lsls r7, r7, #1\n"
    "    adds r0, r0, r7\n"
    "    lsls r0, r0, #0x10\n"
    "    add r1, sp, #0xc0\n"
    "    lsrs r0, r0, #0x10\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6, #0x34]\n"
    "    bl SetBallReturnState__3DogPC21AnimalApproachPayload\n"
    "    adds r0, r6, #0\n"
    "    bl GetBehavior__C8DogActor\n"
    "    adds r1, r0, #0\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x20\n"
    "    ldrb r2, [r4]\n"
    "    adds r0, r6, #0\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    ldr r1, [r6, #8]\n"
    "    ldr r2, [r6, #0xc]\n"
    "    ldrh r3, [r6, #0x22]\n"
    "    ldrb r0, [r4]\n"
    "    str r0, [sp]\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    bl SetCarriedPosition__13DogBallEntityiiUiUi\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020B4E:\n"
    "    mov r0, sl\n"
    "    strh r1, [r0, #0x24]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020B54:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xaa\n"
    "    bl RequestSound__11AnimalActorUi\n"
    "    ldr r2, .Ljp_08020B70 @ =0xFFFF0000\n"
    "    add r1, sp, #0xc8\n"
    "    ldr r0, [r1]\n"
    "    ands r0, r2\n"
    "    movs r2, #0xb4\n"
    "    orrs r0, r2\n"
    "    ldr r2, .Ljp_08020B74 @ =0xFF00FFFF\n"
    "    ands r0, r2\n"
    "    str r0, [r1]\n"
    "    b .Ljp_08020D64\n"
    "    .align 2, 0\n"
    ".Ljp_08020B70: .word 0xFFFF0000\n"
    ".Ljp_08020B74: .word 0xFF00FFFF\n"
    ".Ljp_08020B78:\n"
    "    mov r5, sl\n"
    "    adds r5, #0x24\n"
    "    ldr r1, [sp, #0xd8]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    str r0, [sp, #0xe8]\n"
    "    mov r2, sl\n"
    "    ldrh r7, [r2, #0x24]\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_08020B96\n"
    "    subs r7, #1\n"
    ".Ljp_08020B96:\n"
    "    ldrh r2, [r5, #2]\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08020B9E\n"
    "    subs r2, #1\n"
    ".Ljp_08020B9E:\n"
    "    ldr r3, [sp, #0xf8]\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020BAE\n"
    "    mov r4, sl\n"
    "    strh r7, [r4, #0x24]\n"
    "    strh r2, [r5, #2]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020BAE:\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020C6C\n"
    "    ldrh r0, [r0, #4]\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_08020C6C\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_08020C7E\n"
    "    mov r3, sb\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08020C7E\n"
    "    ldrh r0, [r3, #4]\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_08020C7E\n"
    "    movs r4, #0xa\n"
    "    ldrsh r3, [r6, r4]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r1, [r6, r0]\n"
    "    mov r4, sb\n"
    "    movs r0, #0xa\n"
    "    ldrsh r4, [r4, r0]\n"
    "    str r4, [sp, #0xf4]\n"
    "    mov r4, sb\n"
    "    movs r0, #0xe\n"
    "    ldrsh r4, [r4, r0]\n"
    "    mov r8, r4\n"
    "    ldr r4, [sp, #0xf4]\n"
    "    subs r0, r4, r3\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020BEE\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020BEE:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_08020C00\n"
    "    mov r4, r8\n"
    "    subs r0, r4, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020BFC\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020BFC:\n"
    "    cmp r0, #0xf\n"
    "    ble .Ljp_08020C62\n"
    ".Ljp_08020C00:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08020C24\n"
    "    movs r4, #4\n"
    "    ldrsh r0, [r5, r4]\n"
    "    subs r0, r0, r3\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020C10\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020C10:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_08020C70\n"
    "    movs r4, #6\n"
    "    ldrsh r0, [r5, r4]\n"
    "    subs r0, r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020C20\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020C20:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_08020C70\n"
    ".Ljp_08020C24:\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x20\n"
    "    ldrb r0, [r4]\n"
    "    add r2, sp, #0x14\n"
    "    str r2, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    adds r0, r3, #0\n"
    "    ldr r2, [sp, #0xf4]\n"
    "    mov r3, r8\n"
    "    bl SelectApproachFacing\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #2\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    ldrh r1, [r6, #0x22]\n"
    "    ldrb r2, [r4]\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    bl UpdateCarriedAnimation__13DogBallEntityUiUi\n"
    "    movs r0, #0x1e\n"
    "    bl RandomBelow\n"
    "    adds r2, r0, #1\n"
    "    add r3, sp, #0xf4\n"
    "    ldrh r3, [r3]\n"
    "    strh r3, [r5, #4]\n"
    "    mov r4, r8\n"
    "    strh r4, [r5, #6]\n"
    "    b .Ljp_08020C70\n"
    ".Ljp_08020C62:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xa9\n"
    "    bl RequestSound__11AnimalActorUi\n"
    "    b .Ljp_08020C7E\n"
    ".Ljp_08020C6C:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08020C76\n"
    ".Ljp_08020C70:\n"
    "    strh r7, [r5]\n"
    "    strh r2, [r5, #2]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020C76:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xaa\n"
    "    bl RequestSound__11AnimalActorUi\n"
    ".Ljp_08020C7E:\n"
    "    adds r0, r6, #0\n"
    "    bl DropBall__8DogActor\n"
    "    ldr r2, .Ljp_08020C98 @ =0xFFFF0000\n"
    "    add r1, sp, #0xcc\n"
    "    ldr r0, [r1]\n"
    "    ands r0, r2\n"
    "    movs r2, #0xb4\n"
    "    orrs r0, r2\n"
    "    ldr r2, .Ljp_08020C9C @ =0xFF00FFFF\n"
    "    ands r0, r2\n"
    "    str r0, [r1]\n"
    "    b .Ljp_08020D64\n"
    "    .align 2, 0\n"
    ".Ljp_08020C98: .word 0xFFFF0000\n"
    ".Ljp_08020C9C: .word 0xFF00FFFF\n"
    ".Ljp_08020CA0:\n"
    "    movs r5, #0x24\n"
    "    add r5, sl\n"
    "    mov r8, r5\n"
    "    mov sb, r8\n"
    "    mov r7, sl\n"
    "    ldrh r4, [r7, #0x24]\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08020CB2\n"
    "    subs r4, #1\n"
    ".Ljp_08020CB2:\n"
    "    ldr r1, [sp, #0xf8]\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020CC0\n"
    "    mov r2, sl\n"
    "    strh r4, [r2, #0x24]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020CC0:\n"
    "    ldr r3, [sp, #0xd8]\n"
    "    ldr r0, [r3]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r3, #0\n"
    "    movs r1, #0x2d\n"
    "    bl _call_via_r2\n"
    "    adds r5, r0, #0\n"
    "    cmp r5, #0\n"
    "    bne .Ljp_08020CD6\n"
    "    b .Ljp_08020E08\n"
    ".Ljp_08020CD6:\n"
    "    ldrh r0, [r5, #4]\n"
    "    ldr r7, [sp, #0xdc]\n"
    "    cmp r0, r7\n"
    "    beq .Ljp_08020CE0\n"
    "    b .Ljp_08020E08\n"
    ".Ljp_08020CE0:\n"
    "    movs r1, #0xa\n"
    "    ldrsh r0, [r6, r1]\n"
    "    mov ip, r0\n"
    "    movs r2, #0xe\n"
    "    ldrsh r1, [r6, r2]\n"
    "    movs r3, #0xa\n"
    "    ldrsh r2, [r5, r3]\n"
    "    movs r7, #0xe\n"
    "    ldrsh r3, [r5, r7]\n"
    "    mov r7, r8\n"
    "    ldrb r0, [r7, #2]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020D9C\n"
    "    cmp r4, #0\n"
    "    bne .Ljp_08020D96\n"
    "    mov r4, ip\n"
    "    subs r0, r2, r4\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020D08\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020D08:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_08020D34\n"
    "    subs r1, r3, r1\n"
    "    cmp r1, #0\n"
    "    bge .Ljp_08020D14\n"
    "    rsbs r1, r1, #0\n"
    ".Ljp_08020D14:\n"
    "    cmp r1, #0xf\n"
    "    bgt .Ljp_08020D34\n"
    "    ldr r0, [r5, #0x14]\n"
    "    ldr r1, [r0, #0x44]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020D34\n"
    "    ldr r0, [r5, #0x14]\n"
    "    adds r0, #0x80\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    ".Ljp_08020D34:\n"
    "    movs r0, #0xfb\n"
    "    bl RandomBelow\n"
    "    adds r4, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GetAdequacy__C3Pet\n"
    "    movs r1, #0xfb\n"
    "    subs r1, r1, r0\n"
    "    cmp r4, r1\n"
    "    bhs .Ljp_08020D88\n"
    "    movs r0, #0xb4\n"
    "    bl RandomBelow\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    ldr r3, .Ljp_08020D80 @ =0xFFFF0000\n"
    "    add r1, sp, #0xd0\n"
    "    ldr r2, [r1]\n"
    "    ands r2, r3\n"
    "    orrs r2, r0\n"
    "    ldr r0, .Ljp_08020D84 @ =0xFF00FFFF\n"
    "    ands r2, r0\n"
    "    str r2, [r1]\n"
    ".Ljp_08020D64:\n"
    "    mov r0, sl\n"
    "    bl SetMovementState__3DogPC16DogMovementState\n"
    ".Ljp_08020D6A:\n"
    "    adds r0, r6, #0\n"
    "    bl GetBehavior__C8DogActor\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    b .Ljp_08020E34\n"
    "    .align 2, 0\n"
    ".Ljp_08020D80: .word 0xFFFF0000\n"
    ".Ljp_08020D84: .word 0xFF00FFFF\n"
    ".Ljp_08020D88:\n"
    "    movs r0, #0\n"
    "    mov r5, sb\n"
    "    strb r0, [r5, #2]\n"
    "    movs r0, #0x1e\n"
    "    bl RandomBelow\n"
    "    adds r4, r0, #1\n"
    ".Ljp_08020D96:\n"
    "    mov r7, sb\n"
    "    strh r4, [r7]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020D9C:\n"
    "    mov r5, ip\n"
    "    subs r0, r2, r5\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020DA6\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020DA6:\n"
    "    cmp r0, #0xf\n"
    "    bgt .Ljp_08020DB6\n"
    "    subs r0, r3, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_08020DB2\n"
    "    rsbs r0, r0, #0\n"
    ".Ljp_08020DB2:\n"
    "    cmp r0, #0xf\n"
    "    ble .Ljp_08020DE4\n"
    ".Ljp_08020DB6:\n"
    "    cmp r4, #0\n"
    "    bne .Ljp_08020DDE\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    add r7, sp, #0x14\n"
    "    str r7, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    mov r0, ip\n"
    "    bl SelectApproachFacing\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #2\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    movs r0, #0x1e\n"
    "    bl RandomBelow\n"
    "    adds r4, r0, #1\n"
    ".Ljp_08020DDE:\n"
    "    mov r0, sb\n"
    "    strh r4, [r0]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020DE4:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xd2\n"
    "    bl RequestSound__11AnimalActorUi\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0xb\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    "    movs r0, #1\n"
    "    mov r1, sb\n"
    "    strb r0, [r1, #2]\n"
    "    movs r0, #0x24\n"
    "    mov r2, sl\n"
    "    strh r0, [r2, #0x24]\n"
    "    b .Ljp_08020E34\n"
    ".Ljp_08020E08:\n"
    "    ldr r2, .Ljp_08020E98 @ =0xFFFF0000\n"
    "    add r1, sp, #0xd4\n"
    "    ldr r0, [r1]\n"
    "    ands r0, r2\n"
    "    movs r2, #0xb4\n"
    "    orrs r0, r2\n"
    "    ldr r2, .Ljp_08020E9C @ =0xFF00FFFF\n"
    "    ands r0, r2\n"
    "    str r0, [r1]\n"
    "    mov r0, sl\n"
    "    bl SetMovementState__3DogPC16DogMovementState\n"
    "    adds r0, r6, #0\n"
    "    bl GetBehavior__C8DogActor\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    bl SetBehavior__8DogActorUiUi\n"
    ".Ljp_08020E34:\n"
    "    ldr r0, [r6, #0x18]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08020E40\n"
    "    ldr r0, [r6, #0x1c]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020E6A\n"
    ".Ljp_08020E40:\n"
    "    ldr r3, [sp, #0xdc]\n"
    "    cmp r3, #2\n"
    "    beq .Ljp_08020E58\n"
    "    ldr r4, [sp, #0xd8]\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, [r0, #0x14]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    ldr r5, [sp, #0xdc]\n"
    "    cmp r5, r0\n"
    "    bne .Ljp_08020E6A\n"
    ".Ljp_08020E58:\n"
    "    ldr r7, [sp, #0xf8]\n"
    "    ldrb r0, [r7]\n"
    "    add r1, sp, #0x14\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08020E64\n"
    "    movs r1, #0\n"
    ".Ljp_08020E64:\n"
    "    adds r0, r6, #0\n"
    "    bl ApplyMovement__12AActorEntityP19ActorMovementBounds\n"
    ".Ljp_08020E6A:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x20]\n"
    "    cmp r0, #5\n"
    "    bne .Ljp_08020E88\n"
    "    ldr r2, [sp, #0xe8]\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08020E88\n"
    "    ldrh r0, [r2, #4]\n"
    "    ldr r3, [sp, #0xdc]\n"
    "    cmp r0, r3\n"
    "    bne .Ljp_08020E88\n"
    "    ldr r0, [r6, #8]\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    str r0, [r2, #0xc]\n"
    ".Ljp_08020E88:\n"
    "    add sp, #0xfc\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Ljp_08020E98: .word 0xFFFF0000\n"
    ".Ljp_08020E9C: .word 0xFF00FFFF\n"
    "\n"
);

u32 DogActor::GetBehaviorAnimation(u32 behavior) const
{
    return gDogBehaviorAnimations[dog->GetGrowthStage() == Dog::STAGE_1 ? 1 : 0][behavior];
}


i32 DogActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    default:
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        return 0;
    case 1:
        return 0x8000;
    case 2:
        return 0x10000;
    case 12: {
        Box const & box = GetBox();
        i32 distance = 16;
        switch (static_cast<i32>(facing)) {
        default:
            break;
        case FACING_DOWN:
        case FACING_UP:
            distance += box.y2 - box.y1;
            break;
        case FACING_LEFT:
        case FACING_RIGHT:
            distance += box.x2 - box.x1;
            break;
        }
        return (distance << 16) / 30;
    }
    }
}

void DogActor::SetBehavior(u32 behavior, u32 direction)
{
    if (behavior != 12 && jump_in_progress)
        behavior = 12;
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        if (behavior == 8)
            effect = 8;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 DogActor::GetBehavior() const
{
    switch (dog->state) {
    default:
    case Dog::STATE_PICK_UP_BALL:
        return 3;
    case Dog::STATE_MOVEMENT:
        return dog->state_data.movement.behavior;
    case Dog::STATE_APPROACH:
    case Dog::STATE_REACTION:
    case Dog::STATE_CHASE_BALL:
    case Dog::STATE_RETURN_BALL:
        return 2;
    case Dog::STATE_ATTACK: {
        return dog->state_data.attack.attack_animation_active ? 11 : 2;
    }
    }
}


void DogActor::DropBall()
{
    DogBallEntity * ball = static_cast<DogBallEntity *>(game_object->GetEntity(ENTITY_BALL));
    if (ball != 0 && ball->carried) {
        i32 x = GetQ16X();
        i32 y = GetQ16Y();
        i32 distance = 8;
        u32 map = GetMap();
        GameObject * world = GetGameWorld(*this);
        if (map != world->vfunc_14() && map != MAP_FARM)
            distance = 0;
        MapTerrainView const & terrain = world->GetMapTerrain(map);
        do {
            i32 offset = distance << 16;
            fu8 direction = facing;
            switch (direction) {
            case FACING_DOWN:
                ball->SetQ16X(x);
                ball->SetQ16Y(y + offset);
                break;
            case FACING_UP:
                ball->SetQ16X(x);
                ball->SetQ16Y(y - offset);
                break;
            case FACING_LEFT:
                ball->SetQ16X(x - offset);
                ball->SetQ16Y(y);
                break;
            case FACING_RIGHT:
                ball->SetQ16X(x + offset);
                ball->SetQ16Y(y);
                break;
            }
            --distance;
        } while (distance >= 0 && IsMapTerrainBoxBlocked(terrain, ball->GetBox()));
        ball->StopBeingCarried();
    }
}


bool DogActor::CanBeHit() const
{
    return !jump_in_progress;
}


void DogActor::ReactToToolHit()
{
    if (jump_in_progress)
        return;
    if (dog->state == Dog::STATE_RETURN_BALL)
        DropBall();
    AnimalReactionPayload command;
    command.bits.frames_remaining = 240 + RandomBelow(120);
    command.bits.retreat_frames = 60;
    command.bits.target_is_dog = 0;
    command.bits.retarget_frames = 0;
    dog->SetReaction(&command);
    SetBehavior(GetBehavior(), facing);
    dog->SubtractAffection(10);
    StartActorSpriteEffect(*this, 2, false);
    RequestSound(0xAA);
}


void DogActor::RespondToCall(Location const & origin)
{
    if (origin.GetMap() == GetMap() && dog->state != Dog::STATE_RETURN_BALL) {
        u32 affection = dog->GetAffection();
        i32 radius = CalculateAnimalResponseRadius(affection);
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            if (dog->state == Dog::STATE_RETURN_BALL)
                DropBall();
            AnimalApproachPayload command;
            command.frames_remaining = static_cast<u16>(480 + affection * 960 / 251);
            command.retarget_frames = 0;
            dog->SetApproachState(&command);
            if (!jump_in_progress)
                SetBehavior(GetBehavior(), facing);
            dog->SetHasTalkedToday();
        }
    }
}


extern "C" void NotifyDogActorBallLanded(DogActor * actor, Location const & origin)
{
    if (actor->dog->GetGrowthStage() == Dog::STAGE_1 && origin.GetMap() == actor->GetMap()) {
        u32 adequacy = actor->dog->GetAdequacy();
        i32 radius = CalculateAnimalResponseRadius(adequacy);
        i32 pixel_x = actor->GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = actor->GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            actor->RequestSound(AUDIO_SFX_DOG_BARK);
            if (actor->dog->state == Dog::STATE_RETURN_BALL)
                actor->DropBall();
            AnimalApproachPayload command;
            command.frames_remaining = static_cast<u16>(480 + adequacy * 960 / 251);
            command.retarget_frames = 0;
            actor->dog->SetBallChaseState(&command);
            if (!actor->jump_in_progress)
                actor->SetBehavior(actor->GetBehavior(), actor->facing);
            actor->dog->SetHasPlayedToday();
        }
    }
}

Box DogActor::GetBox() const
{
    return Box(-7, -4, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

extern "C" u32 GetDogAuxRenderProfile(u32 growth_stage)
{
    return ENTITY_AUX_RENDER_SMALL_ANIMAL;
}

extern "C" u32 GetDogEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case Dog::STAGE_0:
        return 6;
    case Dog::STAGE_1:
        return 8;
    }
    return 6;
}

EntityVisualController * DogActor::CreateVisualController()
{
    u32 growth = dog->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 2, 6,
        GetDogAuxRenderProfile(growth), GetDogEffectOffsetKind(growth), 0, false);
    EntityVisualController * visual = controller;
    if (last_behavior == 8)
        StartEntitySpriteEffect(controller, 8, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}



HorseActor::HorseActor(GameObject * world, Horse * saved)
    : AnimalActor(world, saved->GetLocation(), ANIMATION_ID_1922), horse(saved), jump_in_progress(false)
{
    PlayerActor * player = static_cast<PlayerActor *>(world->GetEntity(ENTITY_PLAYER));
    rider_mounted = player != 0 && player->IsRidingHorse();
    SetBehavior(GetBehavior(), facing);
}


HorseActor::~HorseActor()
{
    if (jump_in_progress) {
        x_q16 = jump_target_x * 65536;
        y_q16 = jump_target_y * 65536;
    }
    horse->SetLocation(GetLocation());
}


void HorseActor::PauseMovement(u32 frames)
{
    HorseMovementState command;
    command.frames_remaining = frames;
    command.behavior = 0;
    horse->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

static inline bool IsOutdoorAnimalMap(i32 map)
{
    return map < MAP_HORSE_STABLE;
}

void HorseActor::Update(EntityUpdateContext const & context)
{
    GameObject & world = *GetGameWorld(*this);
    if (!rider_mounted) {
        Horse * saved = horse;
        Horse::GrowthStage growth = saved->GetGrowthStage();
        u32 map = GetMap();
        MapTerrainView terrain = world.GetMapTerrain(map);
        Box box = GetBox();
        bool can_jump = IsOutdoorAnimalMap(map) && growth == Horse::STAGE_1;
        i32 x_probe = can_jump ? box.x2 - box.x1 + 16 : 0;
        i32 y_probe = can_jump ? box.y2 - box.y1 + 16 : 0;
        ActorMovementBounds bounds(terrain, box, 32, x_probe, y_probe);
        AEntity * player = world.GetEntity(ENTITY_PLAYER);
        AEntity * basket = world.GetEntity(ENTITY_BASKET);
        if (jump_in_progress && IsAnimationCountdownZero()) {
            jump_in_progress = false;
            x_q16 = jump_target_x * 65536;
            y_q16 = jump_target_y * 65536;
            box = GetBox();
            i32 landing_x_probe = box.x2 - box.x1 + 16;
            i32 landing_y_probe = box.y2 - box.y1 + 16;
            bounds = ActorMovementBounds(terrain, box, 32, landing_x_probe, landing_y_probe);
            if (player != nullptr && player->GetMap() == map)
                bounds.ClipAgainstBox(player->GetBox(), 1);
            if (basket != nullptr && basket->GetMap() == map)
                bounds.ClipAgainstBox(basket->GetBox(), 0);
            SetBehavior(GetBehavior(), facing);
        } else {
            if (player != nullptr && player->GetMap() == map)
                bounds.ClipAgainstBox(player->GetBox(), 1);
            if (basket != nullptr && basket->GetMap() == map)
                bounds.ClipAgainstBox(basket->GetBox(), 0);
            if (!jump_in_progress && growth == Horse::STAGE_1) {
                i32 x = GetQ16X() >> 16;
                i32 y = GetQ16Y() >> 16;
                i32 dx = x_speed_q16;
                i32 dy = y_speed_q16;
                i32 next_x = x;
                i32 next_y = y;
                if (dy > 0 && bounds.GetDown() == 0 && bounds.GetDownProbeFlag())
                    next_y += y_probe;
                if (dy < 0 && bounds.GetUp() == 0 && bounds.GetUpProbeFlag())
                    next_y -= y_probe;
                if (dx < 0 && bounds.GetLeft() == 0 && bounds.GetLeftProbeFlag())
                    next_x -= x_probe;
                if (dx > 0 && bounds.GetRight() == 0 && bounds.GetRightProbeFlag())
                    next_x += x_probe;
                if (next_x != x || next_y != y) {
                    jump_target_x = next_x;
                    jump_target_y = next_y;
                    jump_in_progress = true;
                    SetBehavior(6, facing);
                }
            }
            switch (static_cast<i32>(saved->unk_20)) {
            case 0: {
                HorseMovementState & movement = saved->movement;
                u32 remaining = movement.frames_remaining;
                if (remaining != 0) {
                    i32 dx = x_speed_q16;
                    i32 dy = y_speed_q16;
                    bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                        || (dx > 0 && bounds.GetRight() < 16)
                        || (dy < 0 && bounds.GetUp() > -16)
                        || (dy > 0 && bounds.GetDown() < 16);
                    if (blocked)
                        remaining = 0;
                    else
                        --remaining;
                } else if (!jump_in_progress && IsAnimationComplete()) {
                    u32 hour = world.GetClock()->calendar.time.clock_hour;
                    u32 night = hour - 6 > 14;
                    u32 stage = saved->GetGrowthStage();
                    ActorBehaviorTiming const * table = gHorseBehaviorTimings[night][stage];
                    u32 behavior = SelectActorBehaviorTimingIndex(table, 7);
                    ActorBehaviorTiming const & timing = table[behavior];
                    remaining = SelectAnimalBehaviorDuration(timing, 60);
                    u32 direction = facing;
                    u32 relative = RandomBelow(4);
                    if (relative != 0 && relative != 3)
                        direction = GetRelativeFacing(direction, relative);
                    movement.behavior = behavior;
                    SetBehavior(behavior, direction);
                }
                movement.frames_remaining = remaining;
                break;
            }
            case 1: {
                AnimalApproachPayload & approach = saved->approach;
                u32 remaining = approach.frames_remaining;
                if (remaining != 0)
                    --remaining;
                u32 retarget = approach.retarget_frames;
                if (retarget != 0)
                    --retarget;
                if (remaining != 0 && player != nullptr && player->GetMap() == map) {
                    i32 x = GetQ16X() >> 16;
                    i32 y = GetQ16Y() >> 16;
                    i32 target_x = player->GetQ16X() >> 16;
                    i32 target_y = player->GetQ16Y() >> 16;
                    if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                        if (!jump_in_progress) {
                            if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                                && abs(approach.last_target_y - y) < 16)) {
                                u32 direction = GetFacing();
                                direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                                SetBehavior(2, direction);
                                retarget = RandomBelow(30) + 1;
                                approach.last_target_x = target_x;
                                approach.last_target_y = target_y;
                            }
                        }
                        approach.frames_remaining = remaining;
                        approach.retarget_frames = retarget;
                        break;
                    }
                }
                HorseMovementState movement;
                movement.frames_remaining = 180;
                movement.behavior = 0;
                saved->SetMovementState(&movement);
                SetBehavior(GetBehavior(), facing);
                break;
            }
            case 2: {
                HorseMovementState & movement = saved->movement;
                u32 direction = facing;
                i32 x = GetQ16X() >> 16;
                i32 y = GetQ16Y() >> 16;
                Vec2 inside(120, 208);
                Vec2 outside(752, 132);
                if (map == MAP_HORSE_STABLE && direction == FACING_DOWN) {
                    if (AnimalActorDistance(inside.y, y - 8) < 8)
                        AEntity::SetLocation(MAP_FARM, outside.x, outside.y + 16);
                } else if (map == MAP_FARM && direction == FACING_UP) {
                    if (abs(outside.x - x) < 16
                        && AnimalActorDistance(outside.y, y + 8) < 8)
                        AEntity::SetLocation(MAP_HORSE_STABLE, inside.x, inside.y - 32);
                }
                u32 remaining = movement.frames_remaining;
                if (remaining != 0)
                    movement.frames_remaining = remaining - 1;
                else {
                    HorseMovementState next;
                    next.frames_remaining = 180;
                    next.behavior = 0;
                    saved->SetMovementState(&next);
                    SetBehavior(GetBehavior(), facing);
                }
                break;
            }
            }
        }
        u32 jumping = jump_in_progress;
        ActorMovementBounds * movement_bounds = &bounds;
        if (jumping)
            movement_bounds = nullptr;
        ApplyMovement(movement_bounds);
    }
    sound_requested = false;
    u32 countdown = animation_countdown;
    if (countdown != 0)
        --countdown;
    else
        countdown = animation_reload;
    animation_countdown = countdown;
    EntityVisualController * visual = unk_10.Get();
    if (visual != nullptr)
        visual->Update();
}


void HorseActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    if (rider_mounted != 0 && static_cast<PlayerActor *>(game_object->GetEntity(ENTITY_PLAYER))
        ->GetUpdateSuspended() != 0)
        return;
    AActorEntity::UpdateWhileSuspended(context);
}

void HorseActor::BeginRiding()
{
    Horse::GrowthStage growth = horse->GetGrowthStage();
    if (growth == Horse::STAGE_1) {
        HorseMovementState command;
        command.frames_remaining = 120;
        command.behavior = 0;
        horse->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
        rider_mounted = true;
        horse->SetHasPlayedToday();
    }
}

void HorseActor::EndRiding()
{
    rider_mounted = 0;
    HorseMovementState command;
    command.frames_remaining = 120;
    command.behavior = 0;
    horse->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}


u32 HorseActor::GetBehaviorAnimation(u32 behavior) const
{
    return gHorseBehaviorAnimations[horse->GetGrowthStage()][behavior];
}

i32 HorseActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    default:
    case 0:
    case 3:
    case 4:
    case 5:
        return 0;
    case 1:
        return 0x8000;
    case 2:
        return 0x10000;
    case 6: {
        Box const & box = GetBox();
        i32 distance = 16;
        switch (static_cast<i32>(facing)) {
        default:
            break;
        case FACING_DOWN:
        case FACING_UP:
            distance += box.y2 - box.y1;
            break;
        case FACING_LEFT:
        case FACING_RIGHT:
            distance += box.x2 - box.x1;
            break;
        }
        return (distance << 16) / 12;
    }
    }
}


void HorseActor::SetBehavior(u32 behavior, u32 direction)
{
    if (behavior != 6 && jump_in_progress)
        behavior = 6;
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior && !rider_mounted) {
        i32 effect = -1;
        if (behavior == 4)
            effect = 8;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 HorseActor::GetBehavior() const
{
    switch (static_cast<i32>(horse->unk_20)) {
    default:
        return 0;
    case 0:
        return horse->movement.behavior;
    case 1:
        return 2;
    case 2:
        return 1;
    }
}


void HorseActor::vfunc_40()
{
    if (horse->unk_20 == 2) {
        HorseMovementState command;
        command.frames_remaining = 180;
        command.behavior = 0;
        horse->SetMovementState(&command);
        if (!jump_in_progress)
            SetBehavior(GetBehavior(), facing);
    }
}

bool HorseActor::CanBeBrushed() const
{
    return !horse->HasBeenBrushedToday();
}

void HorseActor::Brush()
{
    if (!horse->HasBeenBrushedToday()) {
        horse->AddAffection(1);
        horse->SetBrushed();
    }
    StartActorSpriteEffect(*this, 1, false);
    RequestSound(AUDIO_SFX_FOAL_NEIGH);
}


void HorseActor::RespondToPush(u32 direction, u32 frames)
{
    if (frames >= 60) {
        SetFacingIfChanged(direction);
        UnkBarnAnimal2C command;
        command.unk_00 = 60;
        horse->SetPushedState(&command);
        if (!jump_in_progress)
            SetBehavior(GetBehavior(), facing);
    }
}


void HorseActor::RespondToCall(Location const & origin)
{
    if (origin.GetMap() == GetMap()) {
        i32 radius = CalculateAnimalResponseRadius(horse->GetAffection());
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            AnimalApproachPayload command;
            command.frames_remaining = static_cast<u16>(480 + horse->GetAffection() * 960 / 256);
            command.retarget_frames = 0;
            horse->SetApproachState(&command);
            if (!jump_in_progress)
                SetBehavior(GetBehavior(), facing);
            horse->SetHasTalkedToday();
        }
    }
}


extern "C" u32 GetHorseAuxRenderProfile(u32 growth_stage);
extern "C" u32 GetHorseEffectOffsetKind(u32 growth_stage);

HorseSpriteController::HorseSpriteController(AActorEntity * owner, u32 growth_stage)
    : EntitySpriteController(owner, 5, 13, GetHorseAuxRenderProfile(growth_stage),
          GetHorseEffectOffsetKind(growth_stage), 0, false)
{
}

void HorseSpriteController::Draw(EntityDrawContext const & context)
{
    priority_mode = GetActorSpritePriorityMode(entity->GetMap(), entity->GetQ16X() >> 16, entity->GetQ16Y() >> 16);
    EntitySpriteController::Draw(context);
}

extern "C" u32 GetHorseAuxRenderProfile(u32 growth_stage)
{
    switch (growth_stage) {
    case Horse::STAGE_0:
        return ENTITY_AUX_RENDER_DEFAULT;
    case Horse::STAGE_1:
        return ENTITY_AUX_RENDER_LIVESTOCK;
    default:
        return ENTITY_AUX_RENDER_DEFAULT;
    }
}

extern "C" u32 GetHorseEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage) {
    case Horse::STAGE_0:
        return 14;
    case Horse::STAGE_1:
        return 15;
    }
    return 14;
}

EntityVisualController * HorseActor::CreateVisualController()
{
    HorseSpriteController * controller = new HorseSpriteController(this, horse->GetGrowthStage());
    EntityVisualController * visual = controller;
    if (last_behavior == 4)
        StartEntitySpriteEffect(controller, 8, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}

ChickenActor::ChickenActor(GameObject * world, Chicken * saved)
    : AnimalActor(world, saved->GetLocation(), 0x720)
{
    livestock = saved;

    SetBehavior(GetBehavior(), facing);
}



ChickenActor::~ChickenActor()
{
    livestock->SetLocation(GetLocation());
}


void ChickenActor::PauseMovement(u32 frames)
{
    ChickenMovementState command;
    command.frames_remaining = frames;
    command.behavior = 0;
    livestock->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}


void ChickenActor::Update(EntityUpdateContext const & context)
{
    UpdateBehavior(context);
    UpdateAnimalActorVisual(*this);
}

void ChickenActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    if (IsActorAxisMotionComplete(*this))
        UpdateBehavior(context);
    AActorEntity::UpdateWhileSuspended(context);
}

void ChickenActor::UpdateBehavior(EntityUpdateContext const & context)
{
    Chicken * saved = livestock;
    GameObject & world = *GetGameWorld(*this);
    u32 map = GetMap();
    if (map == MAP_FARM && context.minute_advanced) {
        u32 previous = saved->GetCurrentOutdoorMinutes();
        saved->AddOutdoorMinutes(1);
        u32 current = saved->GetCurrentOutdoorMinutes();
        if (previous < 180 && current >= 180
            && world.GetClock()->weather_today != 0 && !saved->IsUnhappy())
            saved->SetUnhappy();
        if (previous < 240 && current >= 240)
            saved->SetFed();
        if (previous < 300 && current >= 300 && world.GetClock()->weather_today == 0) {
            if (saved->IsUnhappy() && RandomBelow(100) < 30)
                saved->ResetUnhappy();
            saved->AddAffection(1);
        }
    }
    MapTerrainView const & terrain = world.GetMapTerrain(map);
    Box const & box = GetBox();
    ActorMovementBounds bounds(terrain, box, 16);
    AEntity * player = world.GetEntity(ENTITY_PLAYER);
    AEntity * basket = world.GetEntity(ENTITY_BASKET);
    if (player != nullptr && player->GetMap() == map)
        bounds.ClipAgainstBox(player->GetBox(), 0);
    if (basket != nullptr && basket->GetMap() == map)
        bounds.ClipAgainstBox(basket->GetBox(), 0);
    switch (static_cast<i32>(saved->unk_24)) {
    case 0: {
        ChickenMovementState & movement = saved->movement;
        u32 remaining = movement.frames_remaining;
        if (remaining != 0) {
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                || (dx > 0 && bounds.GetRight() < 16)
                || (dy < 0 && bounds.GetUp() > -16)
                || (dy > 0 && bounds.GetDown() < 16);
            if (blocked)
                remaining = 0;
            else
                --remaining;
        } else if (IsAnimationComplete()) {
            u32 hour = world.GetClock()->calendar.time.clock_hour;
            u32 night = hour - 6 > 14;
            u32 growth = saved->GetGrowthStage();
            ActorBehaviorTiming const * table = gChickenBehaviorTimings[night][growth][saved->IsSick()];
            u32 behavior = SelectActorBehaviorTimingIndex(table, 5);
            ActorBehaviorTiming const & timing = table[behavior];
            remaining = SelectAnimalBehaviorDuration(timing, 60);
            u32 direction = facing;
            u32 relative = RandomBelow(4);
            if (relative != 0 && relative != 3)
                direction = GetRelativeFacing(direction, relative);
            SetBehavior(behavior, direction);
            movement.behavior = behavior;
        }
        movement.frames_remaining = remaining;
        break;
    }
    case 1: {
        AnimalReactionPayload & reaction = saved->reaction;
        u32 remaining = reaction.bits.frames_remaining;
        if (remaining != 0)
            --remaining;
        AnimalReactionPayload::WordBits const flags = saved->reaction.word_bits;
        u32 retreat = flags.retreat_frames;
        if (retreat != 0)
            --retreat;
        u32 retarget = reaction.bits.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0) {
            AEntity * target = flags.target_is_dog ? world.GetEntity(ENTITY_FRISBEE) : player;
            if (target != nullptr && target->GetMap() == map) {
                if (retarget == 0) {
                    i32 x = GetQ16X() >> 16;
                    i32 y = GetQ16Y() >> 16;
                    i32 target_x = target->GetQ16X() >> 16;
                    i32 target_y = target->GetQ16Y() >> 16;
                    u32 behavior = retreat ? 4 : 1;
                    u32 direction = GetFacing();
                    direction = SelectRetreatFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(behavior, direction);
                    retarget = RandomBelow(30) + 1;
                }
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
                break;
            }
        }
        ChickenMovementState command;
        command.frames_remaining = 180;
        command.behavior = 0;
        saved->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    }
    ApplyMovement(&bounds);
}



void ChickenActor::SetBehavior(u32 behavior, u32 direction)
{
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        u32 sleeping_behavior = livestock->GetGrowthStage() == Chicken::STAGE_0 ? 0 : 3;
        if (behavior == sleeping_behavior) {
            u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
            if (hour < 6 || hour > 20)
                effect = 8;
        }
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 ChickenActor::GetBehavior() const
{
    switch (livestock->unk_24) {
    case 0:
        return livestock->movement.behavior;
    case 1: {
        return (livestock->movement.behavior & 0x7F) ? 4 : 1;
    }
    default:
        return 0;
    }
}

u32 ChickenActor::GetBehaviorAnimation(u32 behavior) const
{
    return gChickenBehaviorAnimations[livestock->GetGrowthStage()][behavior];
}

i32 ChickenActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    case 1:
        return 0x8000;
    default:
        return 0;
    }
}


bool ChickenActor::CanBeHit() const
{
    return true;
}

bool ChickenActor::IsSick() const
{
    return livestock->IsSick();
}

asm_unified(
    ".text\n"
);

bool ChickenActor::CanBeAttackedByWildDog() const
{
    bool allowed = false;
    if (location_map == MAP_FARM && !livestock->IsSick() && !livestock->IsUnhappy())
        allowed = true;
    return allowed;
}


void ChickenActor::ReactToToolHit()
{
    AnimalReactionPayload command;
    command.bits.frames_remaining = 240 + RandomBelow(120);
    command.bits.retreat_frames = 60;
    command.bits.target_is_dog = 0;
    command.bits.retarget_frames = 0;
    livestock->SetReaction(&command);
    SetBehavior(GetBehavior(), facing);
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, 2, false);
    RequestSound(livestock->GetGrowthStage() == Chicken::STAGE_1 ? AUDIO_SEQUENCE_166 : AUDIO_SEQUENCE_165);
}


void ChickenActor::CureSickness()
{
    livestock->ResetSick();
    if (livestock->IsUnhappy())
        livestock->ResetUnhappy();
}

asm_unified(
    ".text\n"
);


void ChickenActor::ReactToDogAttack()
{
    AnimalReactionPayload command;
    command.bits.frames_remaining = 240 + RandomBelow(120);
    command.bits.retreat_frames = 60;
    command.bits.target_is_dog = 1;
    command.bits.retarget_frames = 0;
    livestock->SetReaction(&command);
    SetBehavior(GetBehavior(), facing);
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, 2, false);
    RequestSound(livestock->GetGrowthStage() == Chicken::STAGE_1 ? AUDIO_SEQUENCE_166 : AUDIO_SEQUENCE_165);
}

Box ChickenActor::GetBox() const
{
    return Box(-7, -4, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

extern "C" u32 GetChickenAuxRenderProfile(u32 growth_stage)
{
    return ENTITY_AUX_RENDER_SMALL_ANIMAL;
}

extern "C" u32 GetChickenEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case Chicken::STAGE_0:
        return 6;
    case Chicken::STAGE_1:
        return 7;
    }
    return 6;
}


EntityVisualController * ChickenActor::CreateVisualController()
{
    Chicken::GrowthStage growth = livestock->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 2, 9,
        GetChickenAuxRenderProfile(growth), GetChickenEffectOffsetKind(growth), 0, false);
    u32 sleeping_behavior = livestock->GetGrowthStage() == Chicken::STAGE_0 ? 0 : 3;
    if (last_behavior == sleeping_behavior) {
        u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
        if (hour < 6 || hour > 20) {
            StartEntitySpriteEffect(controller, 8, ENTITY_SPRITE_EFFECT_PERSISTENT);
        }
    }
    return controller;
}



CowActor::CowActor(GameObject * world, Cow * saved)
    : AnimalActor(world, saved->GetLocation(), 0x2B0)
{
    livestock = saved;

    SetBehavior(GetBehavior(), facing);
}

CowActor::~CowActor()
{
    livestock->SetLocation(GetLocation());
}


void CowActor::PauseMovement(u32 frames)
{
    BarnAnimalMovementState command;
    command.frames_remaining = frames;
    command.behavior = 0;
    livestock->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

void CowActor::Update(EntityUpdateContext const & context)
{
    GameObject & world = *GetGameWorld(*this);
    Cow * saved = livestock;
    u32 map = GetMap();
    if (map == MAP_FARM && context.minute_advanced) {
        u32 previous = saved->GetCurrentOutdoorMinutes();
        saved->AddOutdoorMinutes(1);
        u32 current = saved->GetCurrentOutdoorMinutes();
        if (previous < 180 && current >= 180
            && world.GetClock()->weather_today != 0 && !saved->IsUnhappy())
            saved->SetUnhappy();
        if (previous < 240 && current >= 240) {
            if (world.GrazeNearestMatureGrass(Vec2((GetQ16X() >> 16), (GetQ16Y() >> 16))))
                saved->SetFed();
        }
        if (previous < 300 && current >= 300 && world.GetClock()->weather_today == 0) {
            if (saved->IsUnhappy() && RandomBelow(100) < 30)
                saved->ResetUnhappy();
            saved->AddAffection(1);
        }
    }
    MapTerrainView const & terrain = world.GetMapTerrain(map);
    Box const & box = GetBox();
    ActorMovementBounds bounds(terrain, box, 16);
    AEntity * player = world.GetEntity(ENTITY_PLAYER);
    AEntity * basket = world.GetEntity(ENTITY_BASKET);
    if (player != nullptr && player->GetMap() == map)
        bounds.ClipAgainstBox(player->GetBox(), 0);
    if (basket != nullptr && basket->GetMap() == map)
        bounds.ClipAgainstBox(basket->GetBox(), 0);
    switch (static_cast<i32>(saved->state)) {
    case BarnAnimal::STATE_MOVEMENT: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 remaining = movement.frames_remaining;
        if (remaining != 0) {
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                || (dx > 0 && bounds.GetRight() < 16)
                || (dy < 0 && bounds.GetUp() > -16)
                || (dy > 0 && bounds.GetDown() < 16);
            if (blocked)
                remaining = 0;
            else
                --remaining;
        } else if (IsAnimationComplete()) {
            u32 hour = world.GetClock()->calendar.time.clock_hour;
            u32 night = hour - 6 > 14;
            ActorBehaviorTiming const (*profile)[2][7] = gCowBehaviorTimings[night];
            i32 sick = saved->IsSick();
            ActorBehaviorTiming const * table = profile[saved->IsPregnant() ? 3 : saved->GetGrowthStage()][sick];
            u32 behavior = SelectActorBehaviorTimingIndex(table, 7);
            ActorBehaviorTiming const & timing = table[behavior];
            remaining = SelectAnimalBehaviorDuration(timing, 60);
            u32 direction = facing;
            u32 relative = RandomBelow(4);
            if (relative != 0 && relative != 3)
                direction = GetRelativeFacing(direction, relative);
            SetBehavior(behavior, direction);
            movement.behavior = behavior;
        }
        movement.frames_remaining = remaining;
        break;
    }
    case BarnAnimal::STATE_REACTION: {
        AnimalReactionPayload & reaction = saved->reaction;
        u32 remaining = reaction.bits.frames_remaining;
        if (remaining != 0)
            --remaining;
        AnimalReactionPayload::WordBits const flags = saved->reaction.word_bits;
        u32 retreat = flags.retreat_frames;
        if (retreat != 0)
            --retreat;
        u32 retarget = reaction.bits.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0) {
            AEntity * target = flags.target_is_dog ? world.GetEntity(ENTITY_FRISBEE) : player;
            if (target != nullptr && target->GetMap() == map) {
                if (retarget == 0) {
                    i32 x = (GetQ16X() >> 16);
                    i32 y = (GetQ16Y() >> 16);
                    i32 target_x = (target->GetQ16X() >> 16);
                    i32 target_y = (target->GetQ16Y() >> 16);
                    u32 behavior = retreat ? 6 : 1;
                    u32 direction = GetFacing();
                    direction = SelectRetreatFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(behavior, direction);
                    retarget = RandomBelow(30) + 1;
                }
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = 0;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_APPROACH: {
        AnimalApproachPayload & approach = saved->approach;
        u32 remaining = approach.frames_remaining;
        if (remaining != 0)
            --remaining;
        u32 retarget = approach.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0 && player != nullptr && player->GetMap() == map) {
            i32 x = (GetQ16X() >> 16);
            i32 y = (GetQ16Y() >> 16);
            i32 target_x = (player->GetQ16X() >> 16);
            i32 target_y = (player->GetQ16Y() >> 16);
            if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                    && abs(approach.last_target_y - y) < 16)) {
                    u32 direction = GetFacing();
                    direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(1, direction);
                    retarget = RandomBelow(30) + 1;
                    approach.last_target_x = target_x;
                    approach.last_target_y = target_y;
                }
                approach.frames_remaining = remaining;
                approach.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = 0;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_PUSHED: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 direction = facing;
        i32 x = (GetQ16X() >> 16);
        i32 y = (GetQ16Y() >> 16);
        if (map == MAP_BARN && direction == FACING_DOWN) {
            Vec2 const & inside = Barn::method_0800CE58();
            if (AnimalActorDistance(inside.y, y - 8) < 8) {
                Vec2 const & outside = Farm::GetBarnExitPosition();
                AEntity::SetLocation(MAP_FARM, outside.x, outside.y + 16);
            }
        } else if (map == MAP_FARM && direction == FACING_UP) {
            Vec2 const & outside = Farm::GetBarnExitPosition();
            if (abs(outside.x - x) < 16 && AnimalActorDistance(outside.y, y + 8) < 8) {
                Vec2 const & inside = Barn::method_0800CE58();
                AEntity::SetLocation(MAP_BARN, inside.x, inside.y - 32);
                saved->ResetCurrentOutdoorMinutes();
            }
        }
        u32 remaining = movement.frames_remaining;
        if (remaining != 0)
            movement.frames_remaining = remaining - 1;
        else {
            BarnAnimalMovementState next;
            next.frames_remaining = 180;
            next.behavior = 0;
            saved->SetMovementState(&next);
            SetBehavior(GetBehavior(), facing);
        }
        break;
    }
    }
    ApplyMovement(&bounds);
    UpdateAnimalActorVisual(*this);
}


void CowActor::SetBehavior(u32 behavior, u32 direction)
{
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        if (behavior == 4)
            effect = 8;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 CowActor::GetBehavior() const
{
    return GetBarnAnimalBehavior(*livestock);
}


u32 CowActor::GetBehaviorAnimation(u32 behavior) const
{
    bool pregnant = false;
    if (livestock->IsPregnant())
        pregnant = livestock->GetDaysPregnant() != 0;
    return gCowBehaviorAnimations[pregnant ? 3 : livestock->GetGrowthStage()][behavior];
}

i32 CowActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    case 1:
        return 0x8000;
    default:
        return 0;
    }
}


void CowActor::RespondToBell(Location const & origin)
{
    if (origin.GetMap() == GetMap() && !livestock->IsPregnant()) {
        u32 affection = livestock->GetAffection();
        i32 radius = CalculateAnimalResponseRadius(affection);
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            u32 chance;
            if (livestock->IsSick())
                chance = 30;
            else
                chance = livestock->IsUnhappy() ? 70 : 100;
            if (RandomBelow(100) < chance) {
                AnimalApproachPayload command;
                command.frames_remaining = static_cast<u16>(480 + affection * 960 / 256);
                command.retarget_frames = 0;
                livestock->SetApproachState(&command);
                SetBehavior(GetBehavior(), facing);
            }
        }
    }
}


void CowActor::vfunc_40()
{
    if (livestock->state == BarnAnimal::STATE_PUSHED) {
        BarnAnimalMovementState command;
        command.frames_remaining = 180;
        command.behavior = 0;
        livestock->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

bool CowActor::CanBeHit() const
{
    return true;
}

bool CowActor::CanReceiveCowMiraclePotion() const
{
    return !livestock->IsPregnant() && livestock->CanBeMadePregnant();
}

bool CowActor::CanBeBrushed() const
{
    return !livestock->HasBeenBrushedToday();
}

bool CowActor::CanBeMilked() const
{
    return livestock->CanBeMilked();
}


bool CowActor::IsSick() const
{
    return livestock->IsSick();
}

asm_unified(
    ".text\n"
);

bool CowActor::CanBeAttackedByWildDog() const
{
    bool allowed = false;
    if (location_map == MAP_FARM && !livestock->IsSick() && !livestock->IsUnhappy())
        allowed = true;
    return allowed;
}


void CowActor::ReactToToolHit()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 0;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, 0, false);
    RequestSound(AUDIO_SEQUENCE_162);
}

void CowActor::StartCowPregnancy()
{
    livestock->StartPregnancy();
}

void CowActor::Brush()
{
    if (!livestock->HasBeenBrushedToday()) {
        livestock->AddAffection(1);
        livestock->SetBrushed();
    }
    if (livestock->IsUnhappy() && RandomBelow(100) < 30)
        livestock->ResetUnhappy();
    if (!livestock->IsSick()) {
        StartActorSpriteEffect(*this, 1, false);
        RequestSound(AUDIO_SFX_COW_MOO);
    }
}


Livestock::ProductRank CowActor::Milk()
{
    StartActorSpriteEffect(*this, 1, false);
    RequestSound(AUDIO_SFX_COW_MOO);
    return livestock->ConsumeProduct();
}


void CowActor::CureSickness()
{
    livestock->ResetSick();
    if (livestock->IsUnhappy())
        livestock->ResetUnhappy();
}

asm_unified(
    ".text\n"
);


void CowActor::ReactToDogAttack()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 1;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, 0, false);
    RequestSound(AUDIO_SEQUENCE_162);
}


void CowActor::RespondToPush(u32 direction, u32 frames)
{
    if (!livestock->IsPregnant() && frames >= 60) {
        SetFacingIfChanged(direction);
        UnkBarnAnimal2C command;
        command.unk_00 = 60;
        livestock->SetPushedState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

extern "C" u32 GetCowAuxRenderProfile(u32 growth_stage)
{
    switch (growth_stage)
    {
    case Cow::STAGE_0:
    case Cow::STAGE_1:
        return ENTITY_AUX_RENDER_DEFAULT;
    case Cow::STAGE_2:
        return ENTITY_AUX_RENDER_LIVESTOCK;
    }
    return ENTITY_AUX_RENDER_DEFAULT;
}

extern "C" u32 GetCowEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case Cow::STAGE_0:
        return 9;
    case Cow::STAGE_1:
        return 0xB;
    case Cow::STAGE_2:
        return 0xC;
    }
    return 9;
}

EntityVisualController * CowActor::CreateVisualController()
{
    u32 growth = livestock->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 4, 12,
        GetCowAuxRenderProfile(growth), GetCowEffectOffsetKind(growth), 0, false);
    EntityVisualController * visual = controller;
    if (last_behavior == 4)
        StartEntitySpriteEffect(controller, 8, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}


SheepActor::SheepActor(GameObject * world, Sheep * saved)
    : AnimalActor(world, saved->GetLocation(), 0x921)
{
    livestock = saved;

    SetBehavior(GetBehavior(), facing);
}

SheepActor::~SheepActor()
{
    livestock->SetLocation(GetLocation());
}


void SheepActor::PauseMovement(u32 frames)
{
    BarnAnimalMovementState command;
    command.frames_remaining = frames;
    command.behavior = 0;
    livestock->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

void SheepActor::Update(EntityUpdateContext const & context)
{
    GameObject & world = *GetGameWorld(*this);
    Sheep * saved = livestock;
    u32 map = GetMap();
    if (map == MAP_FARM && context.minute_advanced) {
        u32 previous = saved->GetCurrentOutdoorMinutes();
        saved->AddOutdoorMinutes(1);
        u32 current = saved->GetCurrentOutdoorMinutes();
        if (previous < 180 && current >= 180
            && world.GetClock()->weather_today != 0 && !saved->IsUnhappy())
            saved->SetUnhappy();
        if (previous < 240 && current >= 240) {
            if (world.GrazeNearestMatureGrass(Vec2((GetQ16X() >> 16), (GetQ16Y() >> 16))))
                saved->SetFed();
        }
        if (previous < 300 && current >= 300 && world.GetClock()->weather_today == 0) {
            if (saved->IsUnhappy() && RandomBelow(100) < 30)
                saved->ResetUnhappy();
            saved->AddAffection(1);
        }
    }
    MapTerrainView const & terrain = world.GetMapTerrain(map);
    Box const & box = GetBox();
    ActorMovementBounds bounds(terrain, box, 16);
    AEntity * player = world.GetEntity(ENTITY_PLAYER);
    AEntity * basket = world.GetEntity(ENTITY_BASKET);
    if (player != nullptr && player->GetMap() == map)
        bounds.ClipAgainstBox(player->GetBox(), 0);
    if (basket != nullptr && basket->GetMap() == map)
        bounds.ClipAgainstBox(basket->GetBox(), 0);
    switch (static_cast<i32>(saved->state)) {
    case BarnAnimal::STATE_MOVEMENT: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 remaining = movement.frames_remaining;
        if (remaining != 0) {
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                || (dx > 0 && bounds.GetRight() < 16)
                || (dy < 0 && bounds.GetUp() > -16)
                || (dy > 0 && bounds.GetDown() < 16);
            if (blocked)
                remaining = 0;
            else
                --remaining;
        } else if (IsAnimationComplete()) {
            u32 hour = world.GetClock()->calendar.time.clock_hour;
            u32 night = hour - 6 > 14;
            ActorBehaviorTiming const (*profile)[2][7] = gSheepBehaviorTimings[night];
            i32 sick = saved->IsSick();
            ActorBehaviorTiming const * table = profile[saved->IsPregnant() ? 3 : saved->IsSheared() ? 2 : saved->GetGrowthStage()][sick];
            u32 behavior = SelectActorBehaviorTimingIndex(table, 7);
            ActorBehaviorTiming const & timing = table[behavior];
            remaining = SelectAnimalBehaviorDuration(timing, 60);
            u32 direction = facing;
            u32 relative = RandomBelow(4);
            if (relative != 0 && relative != 3)
                direction = GetRelativeFacing(direction, relative);
            SetBehavior(behavior, direction);
            movement.behavior = behavior;
        }
        movement.frames_remaining = remaining;
        break;
    }
    case BarnAnimal::STATE_REACTION: {
        AnimalReactionPayload & reaction = saved->reaction;
        u32 remaining = reaction.bits.frames_remaining;
        if (remaining != 0)
            --remaining;
        AnimalReactionPayload::WordBits const flags = saved->reaction.word_bits;
        u32 retreat = flags.retreat_frames;
        if (retreat != 0)
            --retreat;
        u32 retarget = reaction.bits.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0) {
            AEntity * target = flags.target_is_dog ? world.GetEntity(ENTITY_FRISBEE) : player;
            if (target != nullptr && target->GetMap() == map) {
                if (retarget == 0) {
                    i32 x = (GetQ16X() >> 16);
                    i32 y = (GetQ16Y() >> 16);
                    i32 target_x = (target->GetQ16X() >> 16);
                    i32 target_y = (target->GetQ16Y() >> 16);
                    u32 behavior = retreat ? 6 : 1;
                    u32 direction = GetFacing();
                    direction = SelectRetreatFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(behavior, direction);
                    retarget = RandomBelow(30) + 1;
                }
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = 0;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_APPROACH: {
        AnimalApproachPayload & approach = saved->approach;
        u32 remaining = approach.frames_remaining;
        if (remaining != 0)
            --remaining;
        u32 retarget = approach.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0 && player != nullptr && player->GetMap() == map) {
            i32 x = (GetQ16X() >> 16);
            i32 y = (GetQ16Y() >> 16);
            i32 target_x = (player->GetQ16X() >> 16);
            i32 target_y = (player->GetQ16Y() >> 16);
            if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                    && abs(approach.last_target_y - y) < 16)) {
                    u32 direction = GetFacing();
                    direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(1, direction);
                    retarget = RandomBelow(30) + 1;
                    approach.last_target_x = target_x;
                    approach.last_target_y = target_y;
                }
                approach.frames_remaining = remaining;
                approach.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = 0;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_PUSHED: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 direction = facing;
        i32 x = (GetQ16X() >> 16);
        i32 y = (GetQ16Y() >> 16);
        if (map == MAP_BARN && direction == FACING_DOWN) {
            Vec2 const & inside = Barn::method_0800CE58();
            if (AnimalActorDistance(inside.y, y - 8) < 8) {
                Vec2 const & outside = Farm::GetBarnExitPosition();
                AEntity::SetLocation(MAP_FARM, outside.x, outside.y + 16);
            }
        } else if (map == MAP_FARM && direction == FACING_UP) {
            Vec2 const & outside = Farm::GetBarnExitPosition();
            if (abs(outside.x - x) < 16 && AnimalActorDistance(outside.y, y + 8) < 8) {
                Vec2 const & inside = Barn::method_0800CE58();
                AEntity::SetLocation(MAP_BARN, inside.x, inside.y - 32);
                saved->ResetCurrentOutdoorMinutes();
            }
        }
        u32 remaining = movement.frames_remaining;
        if (remaining != 0)
            movement.frames_remaining = remaining - 1;
        else {
            BarnAnimalMovementState next;
            next.frames_remaining = 180;
            next.behavior = 0;
            saved->SetMovementState(&next);
            SetBehavior(GetBehavior(), facing);
        }
        break;
    }
    }
    ApplyMovement(&bounds);
    UpdateAnimalActorVisual(*this);
}


void SheepActor::SetBehavior(u32 behavior, u32 direction)
{
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        if (behavior == 4)
            effect = 8;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 SheepActor::GetBehavior() const
{
    return GetBarnAnimalBehavior(*livestock);
}


u32 SheepActor::GetBehaviorAnimation(u32 behavior) const
{
    bool pregnant = false;
    if (livestock->IsPregnant())
        pregnant = livestock->GetDaysPregnant() != 0;
    return gSheepBehaviorAnimations[pregnant ? 3 : livestock->IsSheared() ? 2 : livestock->GetGrowthStage()][behavior];
}

i32 SheepActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    case 1:
        return 0x8000;
    default:
        return 0;
    }
}


void SheepActor::RespondToBell(Location const & origin)
{
    if (origin.GetMap() == GetMap() && !livestock->IsPregnant()) {
        i32 radius = CalculateAnimalResponseRadius(livestock->GetAffection());
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            u32 chance;
            if (livestock->IsSick())
                chance = 30;
            else
                chance = livestock->IsUnhappy() ? 70 : 100;
            if (RandomBelow(100) < chance) {
                AnimalApproachPayload command;
                command.frames_remaining = static_cast<u16>(480 + livestock->GetAffection() * 960 / 256);
                command.retarget_frames = 0;
                livestock->SetApproachState(&command);
                SetBehavior(GetBehavior(), facing);
            }
        }
    }
}


void SheepActor::vfunc_40()
{
    if (livestock->state == BarnAnimal::STATE_PUSHED) {
        BarnAnimalMovementState command;
        command.frames_remaining = 180;
        command.behavior = 0;
        livestock->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

bool SheepActor::CanBeHit() const
{
    return true;
}

bool SheepActor::CanReceiveSheepMiraclePotion() const
{
    return !livestock->IsPregnant() && livestock->CanBeMadePregnant();
}

bool SheepActor::CanBeBrushed() const
{
    return !livestock->HasBeenBrushedToday();
}

bool SheepActor::CanBeSheared() const
{
    return livestock->CanBeSheared();
}


bool SheepActor::IsSick() const
{
    return livestock->IsSick();
}

asm_unified(
    ".text\n"
);

bool SheepActor::CanBeAttackedByWildDog() const
{
    bool allowed = false;
    if (location_map == MAP_FARM && !livestock->IsSick() && !livestock->IsUnhappy())
        allowed = true;
    return allowed;
}


void SheepActor::ReactToToolHit()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 0;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, 0, false);
    RequestSound(AUDIO_SEQUENCE_164);
}

void SheepActor::StartSheepPregnancy()
{
    livestock->StartPregnancy();
}

void SheepActor::Brush()
{
    if (!livestock->HasBeenBrushedToday()) {
        livestock->AddAffection(1);
        livestock->SetBrushed();
    }
    if (livestock->IsUnhappy() && RandomBelow(100) < 30)
        livestock->ResetUnhappy();
    if (!livestock->IsSick()) {
        StartActorSpriteEffect(*this, 1, false);
        RequestSound(AUDIO_SFX_SHEEP_BLEAT);
    }
}


Livestock::ProductRank SheepActor::Shear()
{
    StartActorSpriteEffect(*this, 1, false);
    RequestSound(AUDIO_SFX_SHEEP_BLEAT);
    Livestock::ProductRank rank = livestock->ConsumeProduct();
    SetAnimIfChanged(GetBehaviorAnimation(last_behavior));
    return rank;
}


void SheepActor::CureSickness()
{
    livestock->ResetSick();
    if (livestock->IsUnhappy())
        livestock->ResetUnhappy();
}

asm_unified(
    ".text\n"
);


void SheepActor::ReactToDogAttack()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 1;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, 0, false);
    RequestSound(AUDIO_SEQUENCE_164);
}


void SheepActor::RespondToPush(u32 direction, u32 frames)
{
    if (!livestock->IsPregnant() && frames >= 60) {
        SetFacingIfChanged(direction);
        UnkBarnAnimal2C command;
        command.unk_00 = 60;
        livestock->SetPushedState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

extern "C" u32 GetSheepAuxRenderProfile(u32 growth_stage)
{
    switch (growth_stage)
    {
    case Sheep::STAGE_0:
        return ENTITY_AUX_RENDER_DEFAULT;
    case Sheep::STAGE_1:
        return ENTITY_AUX_RENDER_LIVESTOCK;
    default:
        return ENTITY_AUX_RENDER_DEFAULT;
    }
}

extern "C" u32 GetSheepEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case Sheep::STAGE_0:
        return 0xA;
    case Sheep::STAGE_1:
        return 0xD;
    }
    return 0xA;
}

EntityVisualController * SheepActor::CreateVisualController()
{
    u32 growth = livestock->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 4, 11,
        GetSheepAuxRenderProfile(growth), GetSheepEffectOffsetKind(growth), 0, false);
    EntityVisualController * visual = controller;
    if (last_behavior == 4)
        StartEntitySpriteEffect(controller, 8, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}


extern "C" Box func_08024308(i32 x, i32 y)
{
    return Box(-7, -4, 7, 5, x, y);
}

extern "C" Box func_0802431C(i32 x, i32 y)
{
    return Box(-7, -4, 7, 5, x, y);
}

void AnimalActor::Update(EntityUpdateContext const & context)
{
    UpdateAnimalActorVisual(*this);
}

EC Box MakeAnimalActorBounds(i32 x, i32 y)
{
    return Box(-7, -9, 7, 5, x, y);
}

#include FOMT_TEXT_INCLUDE(animal_actor.cc)

ActorBehaviorTiming const gDogBehaviorTimings[2][2][13] ALIGN(1)
    = {
    {
        {
            { 10, 1, 2, 0 }, { 30, 1, 2, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, { 10, 1, 1, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, { 10, 1, 2, 0 }, {  5, 1, 4, 0 },
            {  0, 0, 0, 0 }, {  5, 1, 1, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 },
        },
        {
            { 10, 1, 2, 0 }, { 30, 1, 2, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, {  5, 1, 1, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, { 10, 1, 2, 0 }, {  5, 1, 4, 0 },
            {  0, 0, 0, 0 }, {  5, 1, 1, 0 }, {  5, 1, 2, 0 },
            {  0, 0, 0, 0 },
        },
    },
    {
        {
            {  5, 1, 2, 0 }, { 25, 1, 2, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, { 10, 5, 3, 0 }, { 60, 8, 4, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 },
        },
        {
            {  5, 1, 2, 0 }, { 25, 1, 2, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, { 10, 5, 3, 0 }, { 60, 8, 4, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 },
        },
    },
};

u16 const gDogBehaviorAnimations[2][13] ALIGN(1) = {
    {
        0x03AE, 0x03B2, 0x03B6, 0x03BA, 0x03BE, 0x03C2, 0x03C6,
        0x03CA, 0x03CE, 0x03D2, 0x03D6, 0x0370, 0x0375,
    },
    {
        0x0338, 0x033C, 0x0340, 0x0344, 0x0348, 0x034C, 0x0350,
        0x0354, 0x0358, 0x035C, 0x0360, 0x0370, 0x0375,
    },
};

ActorBehaviorTiming const gHorseBehaviorTimings[2][2][7] ALIGN(1) = {
    {
        {
            { 20, 1, 1, 0 },
            { 30, 1, 2, 0 },
            { 20, 1, 2, 0 },
            { 10, 1, 1, 0 },
            { 10, 1, 2, 0 },
            { 10, 1, 2, 0 },
            {  0, 0, 0, 0 }
        },
        {
            { 20, 1, 1, 0 },
            { 30, 1, 2, 0 },
            { 20, 1, 2, 0 },
            { 10, 1, 1, 0 },
            { 10, 1, 2, 0 },
            { 10, 1, 2, 0 },
            {  0, 0, 0, 0 }
        }
    },
    {
        {
            { 10, 5, 3, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            { 80, 8, 4, 0 },
            { 10, 5, 3, 0 },
            {  0, 0, 0, 0 }
        },
        {
            { 10, 5, 3, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            { 80, 8, 4, 0 },
            { 10, 5, 3, 0 },
            {  0, 0, 0, 0 }
        }
    }
};

u16 const gHorseBehaviorAnimations[2][7] ALIGN(1) = {
    { 0x079A, 0x079E, 0x07A2, 0x07A6, 0x07AA, 0x07AE, 0x0792 },
    { 0x077A, 0x077E, 0x0782, 0x0786, 0x078A, 0x078E, 0x0792 },
};

ActorBehaviorTiming const gChickenBehaviorTimings[2][2][2][5] = {
    {
        {
            {
                {  40, 1, 2, 0 },
                {  60, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {  70, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
        },
        {
            {
                {  10, 1, 2, 0 },
                {  50, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {  10, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  50, 1, 2, 0 },
                {   0, 0, 0, 0 },
            },
        },
    },
    {
        {
            {
                {  70, 5, 3, 0 },
                {  30, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {  80, 5, 3, 0 },
                {  20, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
            },
        },
    },
};

u16 const gChickenBehaviorAnimations[2][5] = {
    { 0x0735, 0x0739, 0x0735, 0x0735, 0x0735 },
    { 0x071C, 0x0720, 0x0724, 0x072C, 0x0728 },
};

ActorBehaviorTiming const gCowBehaviorTimings[2][4][2][7] = {
    {
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  50, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {  30, 1, 1, 0 },
                {  10, 3, 2, 0 },
                {  20, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {  10, 1, 1, 0 },
                {  30, 3, 2, 0 },
                {  50, 5, 3, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    },
    {
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    }
};

u16 const gCowBehaviorAnimations[4][7] = {
    { 0x02FC, 0x0300, 0x0304, 0x0308, 0x030C, 0x0310, 0x0314 },
    { 0x02C8, 0x02CC, 0x02D0, 0x02D4, 0x02D8, 0x02DC, 0x02E0 },
    { 0x02AC, 0x02B0, 0x02B4, 0x02B8, 0x02BC, 0x02C0, 0x02C4 },
    { 0x02E4, 0x02B0, 0x02E8, 0x02EC, 0x02F0, 0x02F4, 0x02F8 },
};

ActorBehaviorTiming const gSheepBehaviorTimings[2][4][2][7] = {
    {
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  50, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {  30, 1, 1, 0 },
                {  10, 3, 2, 0 },
                {  20, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {  10, 1, 1, 0 },
                {  30, 3, 2, 0 },
                {  50, 5, 3, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    },
    {
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    }
};

u16 const gSheepBehaviorAnimations[4][7] = {
    { 0x096D, 0x0971, 0x0975, 0x0979, 0x097D, 0x0981, 0x0985 },
    { 0x091D, 0x0921, 0x0925, 0x0929, 0x092D, 0x0931, 0x0935 },
    { 0x0939, 0x093D, 0x0941, 0x0945, 0x0949, 0x094D, 0x0951 },
    { 0x0955, 0x0921, 0x0959, 0x095D, 0x0961, 0x0965, 0x0969 },
};
