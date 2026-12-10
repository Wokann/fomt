
#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "map_terrain.hh"
#include "player_actor.hh"
#include "animal_actor.hh"
#include "hardware_input.hh"
#include "farming_tutorial_player.hh"
#include "farming_tutorial_world.hh"
#include "entity_actor.hh"
#include "fomt_constants.hh"
#include "map_data.hh"
#include "item.hh"
#include "mine_item_codes.h"
#include <stdlib.h>
#include "game_state.hh"
#include "entity_ui.hh"
#include <string.h>
#include "game_scene.hh"
#include "game_scene_actions.hh"
#include "game_scene_script_queue.hh"
#include "farmer.hh"
#include <new>

#include "data/scripts/fomt_scripts.mary.h"

inline void PlayerSpriteSlots::Push(PlayerSpriteSlot const & slot)
{
        if (count < CAPACITY) {
            new (End()) PlayerSpriteSlot(slot);
            ++count;
        }
    }

#include FOMT_TEXT_INCLUDE(player_actor.cc)



// This contiguous block immediately precedes the existing Entity-UI data.
// Native callers establish the widths and offsets below; unresolved fields keep
// their original gUnk names instead of receiving speculative game meanings.

extern "C" u32 const gPlayerCollisionEntitySlots[] ALIGN(4) = {
    0x00000001, 0x00000002, 0x00000003, 0x00000004, 0x00000005,
    0x00000006, 0x00000007, 0x00000008, 0x00000009, 0x0000000A,
    0x0000000B, 0x0000000C, 0x0000000D, 0x0000000E, 0x0000000F,
    0x00000010, 0x00000011, 0x00000012, 0x00000013, 0x00000014,
    0x00000015, 0x00000016, 0x00000017, 0x00000018, 0x00000019,
    0x0000001A, 0x0000001B, 0x0000001C, 0x0000001D, 0x0000001E,
    0x0000001F, 0x00000020, 0x00000021, 0x00000022, 0x00000023,
    0x0000002C, 0x00000036, 0x00000037, 0x00000038, 0x00000039,
    0x0000003A, 0x0000003B, 0x0000003C, 0x0000003D, 0x0000003E,
    0x0000003F, 0x00000040, 0x00000041, 0x00000042, 0x00000043,
    0x00000044, 0x00000045, 0x00000046, 0x00000047, 0x00000048,
    0x00000049, 0x0000004A, 0x00000058, 0x00000059, 0x0000005A,
};

extern "C" u32 const gRunningPlayerCollisionEntitySlots[] ALIGN(1) = {
    0x0000002C, 0x00000036, 0x00000037, 0x00000038, 0x00000039,
    0x0000003A, 0x0000003B, 0x0000003C, 0x0000003D, 0x0000003E,
    0x0000003F, 0x00000040, 0x00000041, 0x00000042, 0x00000043,
    0x00000044, 0x00000045, 0x0000004A, 0x00000058, 0x00000059,
    0x0000005A,
};

extern "C" u16 const gPlayerToolChargeAnimations[6][7] ALIGN(1) = {
    { 0x0166, 0x016A, 0x016E, 0x0172, 0x0176, 0x017A, 0x017E },
    { 0x001A, 0x001E, 0x0022, 0x0026, 0x002A, 0x002E, 0x0032 },
    { 0x01CE, 0x01D2, 0x01D6, 0x01DA, 0x01DE, 0x01E2, 0x01E6 },
    { 0x00C2, 0x00C6, 0x00CA, 0x00CE, 0x00D2, 0x00D6, 0x00DA },
    { 0x009E, 0x00A2, 0x00A6, 0x00AA, 0x00AE, 0x00B2, 0x00B6 },
    { 0x0052, 0x0056, 0x005A, 0x005E, 0x0062, 0x0066, 0x006A },
};

extern "C" PlayerToolActionParameters const gPlayerToolActionParameters[6][7] ALIGN(1) = {
    {
        { 0x018A, 0x006F, -2, -10, 0x00, 0x00 },
        { 0x018A, 0x0070, -3, -15, 0x00, 0x00 },
        { 0x018A, 0x0071, -5, -25, 0x00, 0x00 },
        { 0x0186, 0x0072, -7, -35, 0x00, 0x00 },
        { 0x0182, 0x0073, -10, -50, 0x00, 0x00 },
        { 0x0182, 0x0074, -20, -100, 0x00, 0x00 },
        { 0x0182, 0x0075, -35, 0, 0x00, 0x00 },
    },
    {
        { 0x0036, 0x0084, -2, -10, 0x00, 0x00 },
        { 0x0036, 0x0085, -4, -20, 0x00, 0x00 },
        { 0x0036, 0x0086, -5, -25, 0x00, 0x00 },
        { 0x003A, 0x0087, -8, -40, 0x00, 0x00 },
        { 0x003A, 0x0088, -10, -50, 0x00, 0x00 },
        { 0x003A, 0x0089, -20, -100, 0x00, 0x00 },
        { 0x003A, 0x008A, -10, 0, 0x00, 0x00 },
    },
    {
        { 0x01EE, 0x008B, -2, -10, 0x00, 0x00 },
        { 0x01F6, 0x008C, -4, -20, 0x00, 0x00 },
        { 0x01F6, 0x008D, -6, -30, 0x00, 0x00 },
        { 0x01F6, 0x008E, -8, -40, 0x00, 0x00 },
        { 0x01F6, 0x008F, -10, -50, 0x00, 0x00 },
        { 0x01F2, 0x0090, -20, -100, 0x00, 0x00 },
        { 0x01F2, 0x0091, -30, 0, 0x00, 0x00 },
    },
    {
        { 0x00DE, 0x0076, -2, -10, 0x00, 0x00 },
        { 0x00DE, 0x0077, -3, -15, 0x00, 0x00 },
        { 0x00DE, 0x0078, -4, -20, 0x00, 0x00 },
        { 0x00DE, 0x0079, -5, -25, 0x00, 0x00 },
        { 0x00DE, 0x007A, -7, -35, 0x00, 0x00 },
        { 0x00DE, 0x007B, -10, -100, 0x00, 0x00 },
        { 0x00DE, 0x007C, -40, 0, 0x00, 0x00 },
    },
    {
        { 0x00BA, 0x007D, -2, -10, 0x00, 0x00 },
        { 0x00BA, 0x007E, -4, -20, 0x00, 0x00 },
        { 0x00BA, 0x007F, -5, -25, 0x00, 0x00 },
        { 0x00BE, 0x0080, -8, -40, 0x00, 0x00 },
        { 0x00BE, 0x0081, -10, -50, 0x00, 0x00 },
        { 0x00BE, 0x0082, -15, -100, 0x00, 0x00 },
        { 0x00BE, 0x0083, -20, 0, 0x00, 0x00 },
    },
    {
        { 0x007A, 0x0095, -2, -2, 0x00, 0x00 },
        { 0x007A, 0x0096, -2, -2, 0x00, 0x00 },
        { 0x007A, 0x0097, -2, -2, 0x00, 0x00 },
        { 0x007A, 0x0098, -2, -2, 0x00, 0x00 },
        { 0x007A, 0x0099, -2, -2, 0x00, 0x00 },
        { 0x007A, 0x009A, -2, -2, 0x00, 0x00 },
        { 0x007A, 0x009B, -2, -2, 0x00, 0x00 },
    },
};

extern "C" AnimalInteractionPredicate const gAnimalToolHitPredicate =
    &AnimalActor::CanBeHit;

extern "C" u8 const gPlayerToolEffectReachByChargeLevel[] ALIGN(1) = {
    0x01, 0x02, 0x03, 0x04, 0x06, 0x0C, 0x12,
};

extern "C" u8 const gPlayerFootstepIntervalsByMovementMode[] ALIGN(1) = {
    0x00, 0x18, 0x12, 0x00, 0x00,
};

extern "C" AnimalInteractionPredicate const gCowMiraclePotionPredicate =
    &AnimalActor::CanReceiveCowMiraclePotion;

extern "C" AnimalInteractionPredicate const gSheepMiraclePotionPredicate =
    &AnimalActor::CanReceiveSheepMiraclePotion;

extern "C" AnimalInteractionPredicate const gAnimalBrushPredicate =
    &AnimalActor::CanBeBrushed;

extern "C" AnimalInteractionPredicate const gAnimalMilkPredicate =
    &AnimalActor::CanBeMilked;

extern "C" AnimalInteractionPredicate const gAnimalShearPredicate =
    &AnimalActor::CanBeSheared;

extern "C" AnimalInteractionPredicate const gAnimalMedicinePredicate =
    &AnimalActor::IsSick;

extern "C" u8 const gWateringCanCapacityByTier[] ALIGN(1) = {
    30, 45, 60, 90, 150, 255, 255,
};

extern "C" u32 const gSpringMineCollectionProducts[] ALIGN(1) = {
    PRODUCT_BLACK_GRASS,
    PRODUCT_JUNK_ORE,
    PRODUCT_COPPER,
    PRODUCT_SILVER,
    PRODUCT_GOLD,
    PRODUCT_MYSTRILE,
    PRODUCT_ORICHALC,
    PRODUCT_ADAMANTITE,
    PRODUCT_MYTHIC_STONE,
};

extern "C" u32 const gLakeMineCollectionProducts[] ALIGN(1) = {
    PRODUCT_BLACK_GRASS,
    PRODUCT_JUNK_ORE,
    PRODUCT_PINK_DIAMOND,
    PRODUCT_ALEXANDRITE,
    PRODUCT_MOON_STONE,
    PRODUCT_SAND_ROSE,
    PRODUCT_DIAMOND,
    PRODUCT_EMERALD,
    PRODUCT_RUBY,
    PRODUCT_TOPAZ,
    PRODUCT_PERIDOT,
    PRODUCT_FLUORITE,
    PRODUCT_AGATE,
    PRODUCT_AMETHYST,
};

extern "C" i32 const gPlayerSpritePaletteKinds[] ALIGN(1) = {
    0x00000000, 0x00000002, 0x00000005,
};

extern "C" i32 const gFarmingTutorialPlayerSpritePaletteKinds[] ALIGN(1) = {
    0x00000000, 0x00000002, 0x00000005,
};

// Rank of each tile in the tool action spiral, centered at [7][7].
// Native lookup searches 225 bytes and decodes coordinates with stride 15.
extern "C" u8 const gPlayerToolSpiralRanks[][15] ALIGN(1) = {
    { 0xE0, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6 },
    { 0xDF, 0xA8, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83, 0x84, 0xB7 },
    { 0xDE, 0xA7, 0x78, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x85, 0xB8 },
    { 0xDD, 0xA6, 0x77, 0x50, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x5B, 0x86, 0xB9 },
    { 0xDC, 0xA5, 0x76, 0x4F, 0x30, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x39, 0x5C, 0x87, 0xBA },
    { 0xDB, 0xA4, 0x75, 0x4E, 0x2F, 0x18, 0x09, 0x0A, 0x0B, 0x0C, 0x1F, 0x3A, 0x5D, 0x88, 0xBB },
    { 0xDA, 0xA3, 0x74, 0x4D, 0x2E, 0x17, 0x08, 0x01, 0x02, 0x0D, 0x20, 0x3B, 0x5E, 0x89, 0xBC },
    { 0xD9, 0xA2, 0x73, 0x4C, 0x2D, 0x16, 0x07, 0x00, 0x03, 0x0E, 0x21, 0x3C, 0x5F, 0x8A, 0xBD },
    { 0xD8, 0xA1, 0x72, 0x4B, 0x2C, 0x15, 0x06, 0x05, 0x04, 0x0F, 0x22, 0x3D, 0x60, 0x8B, 0xBE },
    { 0xD7, 0xA0, 0x71, 0x4A, 0x2B, 0x14, 0x13, 0x12, 0x11, 0x10, 0x23, 0x3E, 0x61, 0x8C, 0xBF },
    { 0xD6, 0x9F, 0x70, 0x49, 0x2A, 0x29, 0x28, 0x27, 0x26, 0x25, 0x24, 0x3F, 0x62, 0x8D, 0xC0 },
    { 0xD5, 0x9E, 0x6F, 0x48, 0x47, 0x46, 0x45, 0x44, 0x43, 0x42, 0x41, 0x40, 0x63, 0x8E, 0xC1 },
    { 0xD4, 0x9D, 0x6E, 0x6D, 0x6C, 0x6B, 0x6A, 0x69, 0x68, 0x67, 0x66, 0x65, 0x64, 0x8F, 0xC2 },
    { 0xD3, 0x9C, 0x9B, 0x9A, 0x99, 0x98, 0x97, 0x96, 0x95, 0x94, 0x93, 0x92, 0x91, 0x90, 0xC3 },
    { 0xD2, 0xD1, 0xD0, 0xCF, 0xCE, 0xCD, 0xCC, 0xCB, 0xCA, 0xC9, 0xC8, 0xC7, 0xC6, 0xC5, 0xC4 },
};

// Native action-state values, independent of sprite-animation resource IDs.
static inline bool IsActionInRange(i32 state, i32 first, i32 last)
{
    if (state > last || state < first)
        return false;
    return true;
}

SeedCropId GetCropForSeed(int tool_id)
{
    switch (tool_id) {
    case ITEM_TOOL_SEEDS_TURNIP: return SEED_CROP_TURNIP;
    case ITEM_TOOL_SEEDS_POTATO: return SEED_CROP_POTATO;
    case ITEM_TOOL_SEEDS_CUCUMBER: return SEED_CROP_CUCUMBER;
    case ITEM_TOOL_SEEDS_STRAWBERRY: return SEED_CROP_STRAWBERRY;
    case ITEM_TOOL_SEEDS_CABBAGE: return SEED_CROP_CABBAGE;
    case ITEM_TOOL_SEEDS_TOMATO: return SEED_CROP_TOMATO;
    case ITEM_TOOL_SEEDS_CORN: return SEED_CROP_CORN;
    case ITEM_TOOL_SEEDS_ONION: return SEED_CROP_ONION;
    case ITEM_TOOL_SEEDS_PUMPKIN: return SEED_CROP_PUMPKIN;
    case ITEM_TOOL_SEEDS_PINEAPPLE: return SEED_CROP_PINEAPPLE;
    case ITEM_TOOL_SEEDS_EGGPLANT: return SEED_CROP_EGGPLANT;
    case ITEM_TOOL_SEEDS_CARROT: return SEED_CROP_CARROT;
    case ITEM_TOOL_SEEDS_SWEET_POTATO: return SEED_CROP_SWEET_POTATO;
    case ITEM_TOOL_SEEDS_SPINACH: return SEED_CROP_SPINACH;
    case ITEM_TOOL_SEEDS_GREEN_PEPPER: return SEED_CROP_GREEN_PEPPER;
    case ITEM_TOOL_SEEDS_GRASS: return SEED_CROP_GRASS;
    case ITEM_TOOL_SEEDS_MOON_DROP: return SEED_CROP_MOON_DROP;
    case ITEM_TOOL_SEEDS_PINK_CAT: return SEED_CROP_PINK_CAT;
    case ITEM_TOOL_SEEDS_MAGIC:
    {
        // Preserve the original random arithmetic and byte-sized choice.
        u8 choice = rand() % 1000 / 10;
        if (choice <= 4)
            return SEED_CROP_MAGIC_RED;
        return SEED_CROP_MAGIC_BLUE;
    }
    case ITEM_TOOL_SEEDS_TOY_FLOWER: return SEED_CROP_TOY_FLOWER;
    default: return SEED_CROP_WEEDS;
    }
}

u32 AccumulateMaxWateringCanTier(u32 max_tier, Tool const & tool)
{
    u32 tier;
    switch (tool.GetId()) {
    case ITEM_TOOL_WATERING_CAN_IRON: tier = 0; break;
    case ITEM_TOOL_WATERING_CAN_COPPER: tier = 1; break;
    case ITEM_TOOL_WATERING_CAN_SILVER: tier = 2; break;
    case ITEM_TOOL_WATERING_CAN_GOLD: tier = 3; break;
    case ITEM_TOOL_WATERING_CAN_MYSTRILE: tier = 4; break;
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_WATERING_CAN_BLESSED: tier = 5; break;
    case ITEM_TOOL_WATERING_CAN_MYTHIC: tier = 6; break;
    default: return max_tier;
    }
    if (tier > max_tier)
        max_tier = tier;
    return max_tier;
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "    .align 2, 0\n"
);

extern "C" Vec2 GetTerrainEscapeOffset(MapTerrainView const & map, Box const & box)
{
    bool probe_result = IsMapTerrainBoxBlocked(map, box);
    if (probe_result) {
        enum { TILE_PIXELS = 8 };
        i32 const up = ~((box.y2 - 1) & (TILE_PIXELS - 1));
        i32 const down = TILE_PIXELS - (box.y1 & (TILE_PIXELS - 1));
        i32 const left = ~((box.x2 - 1) & (TILE_PIXELS - 1));
        i32 const right = TILE_PIXELS - (box.x1 & (TILE_PIXELS - 1));

        if (!IsMapTerrainBoxBlocked(map, box.Moved(0, up)))
            return Vec2(0, up);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(0, down)))
            return Vec2(0, down);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(left, 0)))
            return Vec2(left, 0);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(right, 0)))
            return Vec2(right, 0);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(left, up)))
            return Vec2(left, up);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(right, up)))
            return Vec2(right, up);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(left, down)))
            return Vec2(left, down);
        probe_result = !IsMapTerrainBoxBlocked(map, box.Moved(right, down));
        if (probe_result)
            return Vec2(right, down);
    }
    // The original-box check or the last escape probe yielded zero.
    return Vec2(probe_result, probe_result);
}


extern "C" void PlayerActorConstructionHook(PlayerActor * self);

enum { NO_SELECTED_ANIMAL = 100 };

PlayerActor::PlayerActor(GameObject * world, GameStateSaveImage * save)
    : PlayerActorBase(world, save), save_image(save), farmer(&save->farmer),
      action_state(0), action_timer(0), movement_mode(0), tool_action_kind(PLAYER_TOOL_ACTION_NONE),
      tool_charge_level(0), tool_charge_count(0), tool_charge_frames(0), tool_action_animation(0),
      caught_fish(gText_NotAvailable), action_had_effect(0), whistle_targets(0), holding_tool(false),
      tool_icon_override(0xFFFF), action_move_speed_q16(0), held_graphic(),
      unk_A4(1), empty_handed_idle_frames(0), presented_item_kind(HELD_ITEM_KIND_NONE),
      presented_item_id(-1), presented_item_wrapped(false), interacting_animal_index(0),
      selected_animal_entity_id(NO_SELECTED_ANIMAL), animal_push_timeout(0), animal_push_duration(0),
      action_active(0), unk_C1(0),
      update_suspended(false), condition_action(0), footstep_frames(0), item_landing_input_delay(0)
{
    PlayerActorConstructionHook(this);
    SetAnimIfChanged(static_cast<u16>(SelectActionAnimation()));
}

PlayerActor::~PlayerActor()
{
    SetFarmerLocation(*farmer, GetLocation());

    HeldItem const & held = farmer->held_item;
    if (!IsHeldItemEmpty(&held)) {
        switch (held.GetKind()) {
        case HeldItem::KIND_FOOD:
        case HeldItem::KIND_ACTOR_GRAPHIC:
            break;
        case HeldItem::KIND_ARTICLE:
            if (held.GetArticle().GetId() == ITEM_ARTICLE_BALL)
                save_image->ball_location = AEntity::GetLocation();
            break;
        case HeldItem::KIND_DOG:
            save_image->dog.SetLocation(GetLocation());
            break;
        case HeldItem::KIND_CHICKEN: {
            Chicken * chicken = save_image->farm.coop.GetChicken(GetHeldChickenSlot(&held));
            if (chicken != nullptr)
                chicken->SetLocation(GetLocation());
            break;
        }
        case HeldItem::KIND_BASKET:
            save_image->shipping_basket.SetLocation(AEntity::GetLocation());
            break;
        }
    }
}

EntityVisualController * PlayerActor::CreateVisualController()
{
    u32 priority = 2;
    if (location_map == MAP_MINERAL_CLINIC_1F) {
        u32 collapse_state = save_image->event_state.player_collapse_recovery_event_state;
        if (collapse_state == EVENT_LIFECYCLE_IN_PROGRESS
            || save_image->event_state.IsActiveRomanceEvent(VAR_KAREN_YELLOW_HEART_EVENT_STATE))
            priority = 1;
    }
    unk_21 = priority;
    return new PlayerSpriteController(this);
}

void PlayerActor::vfunc_10()
{
    AEntity::vfunc_10();
    RefreshHeldItemGraphic();
}

Box PlayerActor::GetBox() const
{
    if (IsRidingHorse())
    {
        Box bounds(-7, -9, 7, 5, x_q16 >> 16, y_q16 >> 16);
        return bounds;
    }
    else
    {
        Box bounds = AActorEntity::GetBox();
        return bounds;
    }
}

void PlayerActor::SuspendNormalUpdates()
{
    normal_update_suspended = true;
    StopActorSpriteEffect(*this);
}

void PlayerActor::ResumeNormalUpdates()
{
    normal_update_suspended = false;
    StopActorSpriteEffect(*this);
}

void PlayerActor::vfunc_A4()
{
    action_state = 0;
    movement_mode = 0;
    empty_handed_idle_frames = 0;
}

void PlayerActor::EnterHotSpringBathingState()
{
    action_state = 8;
    action_timer = 0xFF;
}

void PlayerActor::ExitHotSpringBathingState()
{
    action_state = 0;
}

bool PlayerActor::IsClockPausedByAction()
{
    if (!IsNormalUpdateSuspended())
        return IsActionInRange(action_state, 0x24, 0x2A);
    return false;
}

asm_unified(
    ".text\n"
);
static inline void MoveTerrainProbeBoxX(Box & box, i32 step)
{
    box.x1 += step;
    box.x2 += step;
}

static inline void MoveTerrainProbeBoxY(Box & box, i32 step)
{
    box.y1 += step;
    box.y2 += step;
}

asm_unified(
    "    .align 2, 0\n"
    "\n"
    "    thumb_func_start Update__11PlayerActorRC19EntityUpdateContext\n"
    "Update__11PlayerActorRC19EntityUpdateContext:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x60\n"
    "    adds r5, r0, #0\n"
    "    mov sl, r1\n"
    "    ldr r1, [r1]\n"
    "    mov r0, sl\n"
    "    ldrb r2, [r0, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl UpdateAction__11PlayerActorP18HardwareInputStateb\n"
    "    adds r0, r5, #0\n"
    "    bl UpdatePlayerMovementAndCollision\n"
    "    adds r0, r5, #0\n"
    "    bl SelectActionAnimation__11PlayerActor\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r1, r0, #0x10\n"
    "    ldrh r0, [r5, #0x22]\n"
    "    cmp r0, r1\n"
    "    beq .Ljp_08024A9C\n"
    "    adds r0, r5, #0\n"
    "    bl SetAnim__12AActorEntityUi\n"
    ".Ljp_08024A9C:\n"
    "    ldrh r0, [r5, #0x24]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08024AA6\n"
    "    subs r0, #1\n"
    "    b .Ljp_08024AA8\n"
    ".Ljp_08024AA6:\n"
    "    ldrh r0, [r5, #0x26]\n"
    ".Ljp_08024AA8:\n"
    "    strh r0, [r5, #0x24]\n"
    "    ldr r2, [r5, #0x10]\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08024ABA\n"
    "    ldr r0, [r2, #4]\n"
    "    ldr r1, [r0, #0xc]\n"
    "    adds r0, r2, #0\n"
    "    @ 08024D22 bl [Update__22PlayerSpriteController]\n"
    "    bl _call_via_r1\n"
    ".Ljp_08024ABA:\n"
    "    ldr r0, [r5, #0x18]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08024AC8\n"
    "    ldr r0, [r5, #0x1c]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08024AC8\n"
    "    b .Ljp_08024D12\n"
    ".Ljp_08024AC8:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0x35\n"
    "    bne .Ljp_08024AD4\n"
    "    b .Ljp_08024D12\n"
    ".Ljp_08024AD4:\n"
    "    ldr r1, [r5, #0x14]\n"
    "    add r0, sp, #0x20\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r5, #0\n"
    "    @ 08024D48 bl [func_08024BFC]\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [sp, #0x20]\n"
    "    ldr r1, [sp, #0x24]\n"
    "    str r0, [sp, #0x28]\n"
    "    str r1, [sp, #0x2c]\n"
    "    add r3, sp, #0x28\n"
    "    movs r0, #0\n"
    "    str r0, [sp]\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_08024B66\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_08024B02\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08024B0E\n"
    "    b .Ljp_08024C82\n"
    ".Ljp_08024B02:\n"
    "    cmp r0, #2\n"
    "    beq .Ljp_08024BB6\n"
    "    cmp r0, #3\n"
    "    bne .Ljp_08024B0C\n"
    "    b .Ljp_08024C28\n"
    ".Ljp_08024B0C:\n"
    "    b .Ljp_08024C82\n"
    ".Ljp_08024B0E:\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r3, r1]\n"
    "    movs r2, #6\n"
    "    ldrsh r1, [r3, r2]\n"
    "    add r2, sp, #0x30\n"
    "    subs r1, #1\n"
    "    strh r0, [r2]\n"
    "    strh r1, [r2, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bhi .Ljp_08024B3A\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r7, sp\n"
    "    adds r1, r7, r0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024B34\n"
    "    ldr r0, [sp, #0x30]\n"
    "    str r0, [r1]\n"
    ".Ljp_08024B34:\n"
    "    ldr r0, [sp]\n"
    "    adds r0, #1\n"
    "    str r0, [sp]\n"
    ".Ljp_08024B3A:\n"
    "    movs r1, #4\n"
    "    ldrsh r0, [r3, r1]\n"
    "    movs r2, #6\n"
    "    ldrsh r1, [r3, r2]\n"
    "    add r2, sp, #0x34\n"
    "    subs r0, #1\n"
    "    subs r1, #1\n"
    "    strh r0, [r2]\n"
    "    strh r1, [r2, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bls .Ljp_08024B54\n"
    "    b .Ljp_08024C82\n"
    ".Ljp_08024B54:\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r7, sp\n"
    "    adds r1, r7, r0\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_08024B62\n"
    "    b .Ljp_08024C7C\n"
    ".Ljp_08024B62:\n"
    "    ldr r0, [sp, #0x34]\n"
    "    b .Ljp_08024C7A\n"
    ".Ljp_08024B66:\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r3, r1]\n"
    "    movs r7, #2\n"
    "    ldrsh r2, [r3, r7]\n"
    "    add r1, sp, #0x38\n"
    "    strh r0, [r1]\n"
    "    strh r2, [r1, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bhi .Ljp_08024B90\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r2, sp\n"
    "    adds r1, r2, r0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024B8A\n"
    "    ldr r0, [sp, #0x38]\n"
    "    str r0, [r1]\n"
    ".Ljp_08024B8A:\n"
    "    ldr r0, [sp]\n"
    "    adds r0, #1\n"
    "    str r0, [sp]\n"
    ".Ljp_08024B90:\n"
    "    movs r7, #4\n"
    "    ldrsh r0, [r3, r7]\n"
    "    movs r1, #2\n"
    "    ldrsh r2, [r3, r1]\n"
    "    add r1, sp, #0x3c\n"
    "    subs r0, #1\n"
    "    strh r0, [r1]\n"
    "    strh r2, [r1, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bhi .Ljp_08024C82\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r2, sp\n"
    "    adds r1, r2, r0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024C7C\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    b .Ljp_08024C7A\n"
    ".Ljp_08024BB6:\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r3, r7]\n"
    "    movs r1, #2\n"
    "    ldrsh r2, [r3, r1]\n"
    "    add r1, sp, #0x40\n"
    "    strh r0, [r1]\n"
    "    strh r2, [r1, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bhi .Ljp_08024BE0\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r2, sp\n"
    "    adds r1, r2, r0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024BDA\n"
    "    ldr r0, [sp, #0x40]\n"
    "    str r0, [r1]\n"
    ".Ljp_08024BDA:\n"
    "    ldr r0, [sp]\n"
    "    adds r0, #1\n"
    "    str r0, [sp]\n"
    ".Ljp_08024BE0:\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r3, r7]\n"
    "    movs r2, #6\n"
    "    ldrsh r1, [r3, r2]\n"
    "    add r2, sp, #0x44\n"
    "    subs r1, #1\n"
    "    strh r0, [r2]\n"
    "    strh r1, [r2, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bhi .Ljp_08024C82\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r7, sp\n"
    "    adds r1, r7, r0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024C7C\n"
    "    ldr r0, [sp, #0x44]\n"
    "    b .Ljp_08024C7A\n"
    ".Ljp_08024C06:\n"
    "    mov r0, r8\n"
    "    ldr r2, [r0]\n"
    "    movs r7, #0xa0\n"
    "    lsls r7, r7, #1\n"
    "    adds r2, r2, r7\n"
    "    lsls r0, r1, #0xf\n"
    "    lsrs r0, r0, #0x11\n"
    "    add r1, sp, #0x50\n"
    "    movs r3, #0\n"
    "    str r0, [sp, #0x50]\n"
    "    str r3, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    mov r0, r8\n"
    "    movs r2, #0\n"
    "    @ 08024E8E bl [QueueWorldScript]\n"
    "    bl _call_via_r3\n"
    "    b .Ljp_08024CFC\n"
    ".Ljp_08024C28:\n"
    "    movs r1, #4\n"
    "    ldrsh r0, [r3, r1]\n"
    "    movs r7, #2\n"
    "    ldrsh r2, [r3, r7]\n"
    "    add r1, sp, #0x48\n"
    "    subs r0, #1\n"
    "    strh r0, [r1]\n"
    "    strh r2, [r1, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bhi .Ljp_08024C54\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r2, sp\n"
    "    adds r1, r2, r0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024C4E\n"
    "    ldr r0, [sp, #0x48]\n"
    "    str r0, [r1]\n"
    ".Ljp_08024C4E:\n"
    "    ldr r0, [sp]\n"
    "    adds r0, #1\n"
    "    str r0, [sp]\n"
    ".Ljp_08024C54:\n"
    "    movs r7, #4\n"
    "    ldrsh r0, [r3, r7]\n"
    "    movs r2, #6\n"
    "    ldrsh r1, [r3, r2]\n"
    "    add r2, sp, #0x4c\n"
    "    subs r0, #1\n"
    "    subs r1, #1\n"
    "    strh r0, [r2]\n"
    "    strh r1, [r2, #2]\n"
    "    ldr r0, [sp]\n"
    "    cmp r0, #3\n"
    "    bhi .Ljp_08024C82\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r7, sp\n"
    "    adds r1, r7, r0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024C7C\n"
    "    ldr r0, [sp, #0x4c]\n"
    ".Ljp_08024C7A:\n"
    "    str r0, [r1]\n"
    ".Ljp_08024C7C:\n"
    "    ldr r0, [sp]\n"
    "    adds r0, #1\n"
    "    str r0, [sp]\n"
    ".Ljp_08024C82:\n"
    "    ldrh r2, [r5, #4]\n"
    "    ldr r0, [r5]\n"
    "    mov r8, r0\n"
    "    add r4, sp, #0x14\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r1, #0x34]\n"
    "    mov r1, r8\n"
    "    @ 08024EFE bl [GetWorldMapTerrain]\n"
    "    bl _call_via_r3\n"
    "    mov ip, r4\n"
    "    movs r6, #0\n"
    "    ldr r0, [sp]\n"
    "    add r1, sp, #4\n"
    "    mov sb, r1\n"
    "    cmp r6, r0\n"
    "    bhs .Ljp_08024CFC\n"
    "    ldr r3, [sp, #0x14]\n"
    "    ldrh r2, [r4, #8]\n"
    "    str r2, [sp, #0x5c]\n"
    "    mov r4, sb\n"
    ".Ljp_08024CAC:\n"
    "    ldrh r0, [r4]\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r2, r0, #0x13\n"
    "    ldrh r0, [r4, #2]\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r0, r0, #0x13\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08024CE2\n"
    "    ldr r7, [sp, #0x5c]\n"
    "    cmp r2, r7\n"
    "    bhi .Ljp_08024CE2\n"
    "    mov r1, ip\n"
    "    ldrh r1, [r1, #0xa]\n"
    "    cmp r0, r1\n"
    "    bhi .Ljp_08024CE2\n"
    "    mov r7, ip\n"
    "    ldr r1, [r7, #4]\n"
    "    ldr r7, [sp, #0x5c]\n"
    "    muls r0, r7, r0\n"
    "    adds r0, r0, r2\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08024CDC\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    ".Ljp_08024CDC:\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r3, r0\n"
    "    b .Ljp_08024CE4\n"
    ".Ljp_08024CE2:\n"
    "    movs r0, #0\n"
    ".Ljp_08024CE4:\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08024CF2\n"
    "    ldr r1, [r0]\n"
    "    ldr r0, .Ljp_08024DA0 @ =0x0001FFFC\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08024C06\n"
    ".Ljp_08024CF2:\n"
    "    adds r4, #4\n"
    "    adds r6, #1\n"
    "    ldr r0, [sp]\n"
    "    cmp r6, r0\n"
    "    blo .Ljp_08024CAC\n"
    ".Ljp_08024CFC:\n"
    "    ldr r0, [sp]\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, #4\n"
    "    mov r2, sp\n"
    "    adds r1, r2, r0\n"
    "    mov r0, sb\n"
    "    cmp r0, r1\n"
    "    beq .Ljp_08024D12\n"
    ".Ljp_08024D0C:\n"
    "    adds r0, #4\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_08024D0C\n"
    ".Ljp_08024D12:\n"
    "    mov r7, sl\n"
    "    ldrb r0, [r7, #4]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08024D90\n"
    "    ldr r0, [r5, #0x34]\n"
    "    ldr r1, .Ljp_08024DA4 @ =0x00001C34\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08024D4E\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x58\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x4e\n"
    "    bne .Ljp_08024D4E\n"
    "    ldr r0, [r5, #0x14]\n"
    "    ldr r3, [r0, #0x64]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #1\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    ".Ljp_08024D4E:\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08024D90\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x59\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x4f\n"
    "    bne .Ljp_08024D90\n"
    "    ldr r0, [r5, #0x34]\n"
    "    ldr r2, .Ljp_08024DA8 @ =0x00001BD8\n"
    "    adds r0, r0, r2\n"
    "    bl func_0800EE2C\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08024D90\n"
    "    ldr r0, [r5, #0x14]\n"
    "    movs r2, #1\n"
    "    rsbs r2, r2, #0\n"
    "    ldr r3, [r0, #0x64]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0\n"
    "    bl _call_via_r3\n"
    ".Ljp_08024D90:\n"
    "    add sp, #0x60\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Ljp_08024DA0: .word 0x0001FFFC\n"
    ".Ljp_08024DA4: .word 0x00001C34\n"
    ".Ljp_08024DA8: .word 0x00001BD8\n"
    "\n"
);

void PlayerActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    unk_C1 = 0;
    if (!update_suspended) {
        if (action_active) {
            UpdateAction(nullptr, false);
            u16 animation = static_cast<u16>(SelectActionAnimation());
            if (anim_id != animation)
                SetAnim(animation);
        }
        AActorEntity::UpdateWhileSuspended(context);
    }
}

bool PlayerActor::ChangeStaminaAndFatigue(MaryStaminaDelta stamina_delta,
    MaryFatigueDelta fatigue_delta)
{
    if (save_image->scripted_npc_control != 0)
        return false;
    PlayerSpriteController * visual = static_cast<PlayerSpriteController *>(unk_10.Get());
    if (visual != nullptr)
        visual->palette_refresh_requested = 1;
    u32 stamina_before = GetFarmerStamina(*farmer);
    u32 maximum_stamina = GetFarmerMaxStamina(*farmer);
    AdjustFarmerStamina(*farmer, stamina_delta);
    u32 stamina = GetFarmerStamina(*farmer);
    u32 fatigue_before = GetFarmerFatigue(*farmer);
    AdjustFarmerFatigue(*farmer, fatigue_delta);
    u32 fatigue = GetFarmerFatigue(*farmer);
    if (stamina_delta > 0 || fatigue_delta < 0) {
        switch (condition_action) {
        case PLAYER_CONDITION_STAMINA_HALF:
            if (stamina > maximum_stamina / 2)
                condition_action = 0;
            break;
        case PLAYER_CONDITION_STAMINA_FIFTH:
            if (stamina > maximum_stamina / 5)
                condition_action = 0;
            break;
        case PLAYER_CONDITION_STAMINA_TWENTIETH:
            if (stamina > maximum_stamina / 20)
                condition_action = 0;
            break;
        case PLAYER_CONDITION_STAMINA_EMPTY:
            if (stamina != 0)
                condition_action = 0;
            break;
        case PLAYER_CONDITION_FATIGUE_HALF:
            if (fatigue <= 49)
                condition_action = 0;
            break;
        case PLAYER_CONDITION_FATIGUE_HIGH:
            if (fatigue <= 79)
                condition_action = 0;
            break;
        case PLAYER_CONDITION_FATIGUE_MAX:
            if (fatigue != 100)
                condition_action = 0;
            break;
        }
    }
    if (fatigue_before != 100 && fatigue == 100) {
        condition_action = PLAYER_CONDITION_FATIGUE_MAX;
        return true;
    }
    if (fatigue_before <= 79 && fatigue > 79)
        condition_action = PLAYER_CONDITION_FATIGUE_HIGH;
    else if (fatigue_before <= 49 && fatigue > 49)
        condition_action = PLAYER_CONDITION_FATIGUE_HALF;
    else if (stamina_before != 0 && stamina == 0)
        condition_action = PLAYER_CONDITION_STAMINA_EMPTY;
    else if (stamina_before > maximum_stamina / 20 && stamina <= maximum_stamina / 20)
        condition_action = PLAYER_CONDITION_STAMINA_TWENTIETH;
    else if (stamina_before > maximum_stamina / 5 && stamina <= maximum_stamina / 5)
        condition_action = PLAYER_CONDITION_STAMINA_FIFTH;
    else if (stamina_before > maximum_stamina / 2 && stamina <= maximum_stamina / 2)
        condition_action = PLAYER_CONDITION_STAMINA_HALF;
    return false;
}

u32 PlayerActor::FindUnblockedTerrainStepX(MapTerrainView const & map, Box const & bounds,
    i32 step, u32 max_steps)
{
    Box moved = bounds;
    u32 count;
    for (count = 1; count <= max_steps; ++count) {
        MoveTerrainProbeBoxX(moved, step);
        if (!IsMapTerrainBoxBlocked(map, moved))
            break;
    }
    return count;
}

u32 PlayerActor::FindUnblockedTerrainStepY(MapTerrainView const & map, Box const & bounds,
    i32 step, u32 max_steps)
{
    Box moved = bounds;
    u32 count;
    for (count = 1; count <= max_steps; ++count) {
        MoveTerrainProbeBoxY(moved, step);
        if (!IsMapTerrainBoxBlocked(map, moved))
            break;
    }
    return count;
}

extern "C" bool CanPlayerLeapFromFarmField(PlayerActor const *,
    MapTerrainView const & terrain, i32 direction, Box const & bounds)
{
    Box field(272, 176, Farm::FIELD_WIDTH * 16, Farm::FIELD_HEIGHT * 16, 1);
    if (((field.x1 - bounds.x2) & (bounds.x1 - field.x2)
        & (field.y1 - bounds.y2) & (bounds.y1 - field.y2)) < 0) {
        switch (direction) {
        case FACING_DOWN:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(0, bounds.y2 - bounds.y1 + 16)))
                return true;
            break;
        case FACING_UP:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(0, -(bounds.y2 - bounds.y1 + 16))))
                return true;
            break;
        case FACING_LEFT:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(-(bounds.x2 - bounds.x1 + 16), 0)))
                return true;
            break;
        case FACING_RIGHT:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(bounds.x2 - bounds.x1 + 16, 0)))
                return true;
            break;
        }
    }
    return false;
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start ResolvePlayerTerrainMovement\n"
    "ResolvePlayerTerrainMovement:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x5c\n"
    "    mov sb, r0\n"
    "    mov r8, r1\n"
    "    str r2, [sp, #0x4c]\n"
    "    ldrh r0, [r0, #4]\n"
    "    str r0, [sp, #0x50]\n"
    "    mov r2, sb\n"
    "    ldr r1, [r2]\n"
    "    ldr r2, [r1]\n"
    "    add r0, sp, #8\n"
    "    ldr r3, [r2, #0x34]\n"
    "    ldr r2, [sp, #0x50]\n"
    "    bl _call_via_r3\n"
    "    add r5, sp, #8\n"
    "    mov sl, r5\n"
    "    mov r0, sb\n"
    "    movs r1, #0xa\n"
    "    ldrsh r0, [r0, r1]\n"
    "    str r0, [sp, #0x54]\n"
    "    mov r2, sb\n"
    "    movs r5, #0xe\n"
    "    ldrsh r2, [r2, r5]\n"
    "    str r2, [sp, #0x58]\n"
    "    mov r0, sb\n"
    "    ldr r1, [r0, #0x14]\n"
    "    add r4, sp, #0x14\n"
    "    adds r0, r4, #0\n"
    "    ldr r2, [r1, #0xc]\n"
    "    mov r1, sb\n"
    "    bl _call_via_r2\n"
    "    adds r6, r4, #0\n"
    "    mov r1, r8\n"
    "    cmp r1, #1\n"
    "    beq .Ljp_08025198\n"
    "    cmp r1, #1\n"
    "    bgt .Ljp_0802515C\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08025168\n"
    "    b .Ljp_08025554\n"
    ".Ljp_0802515C:\n"
    "    mov r2, r8\n"
    "    cmp r2, #2\n"
    "    beq .Ljp_080251CA\n"
    "    cmp r2, #3\n"
    "    beq .Ljp_080251F2\n"
    "    b .Ljp_08025554\n"
    ".Ljp_08025168:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    str r0, [sp, #0x1c]\n"
    "    add r2, sp, #0x1c\n"
    "    mov r5, r8\n"
    "    str r5, [sp]\n"
    "    str r5, [sp, #4]\n"
    "    add r0, sp, #8\n"
    "    adds r1, r6, #0\n"
    "    movs r3, #0\n"
    "    bl ClipMapTerrainMovement\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08025230\n"
    "    ldr r0, [sp, #0x58]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [sp, #0x58]\n"
    "    ldrh r0, [r6, #2]\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r6, #2]\n"
    "    ldrh r0, [r6, #6]\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r6, #6]\n"
    "    b .Ljp_08025222\n"
    ".Ljp_08025198:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    rsbs r0, r0, #0\n"
    "    str r0, [sp, #0x1c]\n"
    "    add r3, sp, #0x1c\n"
    "    movs r0, #0\n"
    "    str r0, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    add r0, sp, #8\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl ClipMapTerrainMovement\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08025230\n"
    "    ldr r2, [sp, #0x58]\n"
    "    adds r2, r2, r1\n"
    "    str r2, [sp, #0x58]\n"
    "    ldrh r0, [r6, #2]\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r6, #2]\n"
    "    ldrh r0, [r6, #6]\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r6, #6]\n"
    "    b .Ljp_08025222\n"
    ".Ljp_080251CA:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    rsbs r0, r0, #0\n"
    "    str r0, [sp, #0x1c]\n"
    "    add r0, sp, #0x1c\n"
    "    str r0, [sp]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #4]\n"
    "    add r0, sp, #8\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    bl ClipMapTerrainMovement\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08025230\n"
    "    ldr r5, [sp, #0x54]\n"
    "    adds r5, r5, r1\n"
    "    str r5, [sp, #0x54]\n"
    "    b .Ljp_08025216\n"
    ".Ljp_080251F2:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    str r0, [sp, #0x1c]\n"
    "    movs r0, #0\n"
    "    str r0, [sp]\n"
    "    add r0, sp, #0x1c\n"
    "    str r0, [sp, #4]\n"
    "    add r0, sp, #8\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    bl ClipMapTerrainMovement\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08025230\n"
    "    ldr r0, [sp, #0x54]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [sp, #0x54]\n"
    ".Ljp_08025216:\n"
    "    ldrh r0, [r6]\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r6]\n"
    "    ldrh r0, [r6, #4]\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r6, #4]\n"
    ".Ljp_08025222:\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    cmp r1, #0\n"
    "    bge .Ljp_0802522A\n"
    "    rsbs r1, r1, #0\n"
    ".Ljp_0802522A:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    subs r0, r0, r1\n"
    "    str r0, [sp, #0x4c]\n"
    ".Ljp_08025230:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08025238\n"
    "    b .Ljp_08025546\n"
    ".Ljp_08025238:\n"
    "    mov r7, r8\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x48]\n"
    "    ldr r0, [sp, #0x14]\n"
    "    ldr r1, [sp, #0x18]\n"
    "    str r0, [sp, #0x20]\n"
    "    str r1, [sp, #0x24]\n"
    "    cmp r7, #1\n"
    "    beq .Ljp_0802526E\n"
    "    cmp r7, #1\n"
    "    bgt .Ljp_08025254\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_0802525E\n"
    "    b .Ljp_0802529E\n"
    ".Ljp_08025254:\n"
    "    cmp r7, #2\n"
    "    beq .Ljp_0802527E\n"
    "    cmp r7, #3\n"
    "    beq .Ljp_08025290\n"
    "    b .Ljp_0802529E\n"
    ".Ljp_0802525E:\n"
    "    add r1, sp, #0x20\n"
    "    ldrh r0, [r1, #2]\n"
    "    adds r0, #1\n"
    "    strh r0, [r1, #2]\n"
    "    ldrh r0, [r1, #6]\n"
    "    adds r0, #1\n"
    "    strh r0, [r1, #6]\n"
    "    b .Ljp_0802529E\n"
    ".Ljp_0802526E:\n"
    "    add r1, sp, #0x20\n"
    "    ldrh r0, [r1, #2]\n"
    "    subs r0, #1\n"
    "    strh r0, [r1, #2]\n"
    "    ldrh r0, [r1, #6]\n"
    "    subs r0, #1\n"
    "    strh r0, [r1, #6]\n"
    "    b .Ljp_0802529E\n"
    ".Ljp_0802527E:\n"
    "    add r1, sp, #0x20\n"
    "    movs r2, #1\n"
    "    rsbs r2, r2, #0\n"
    "    ldrh r0, [r1]\n"
    "    adds r0, r0, r2\n"
    "    strh r0, [r1]\n"
    "    ldrh r0, [r1, #4]\n"
    "    adds r0, r0, r2\n"
    "    b .Ljp_0802529C\n"
    ".Ljp_08025290:\n"
    "    add r1, sp, #0x20\n"
    "    ldrh r0, [r1]\n"
    "    adds r0, #1\n"
    "    strh r0, [r1]\n"
    "    ldrh r0, [r1, #4]\n"
    "    adds r0, #1\n"
    ".Ljp_0802529C:\n"
    "    strh r0, [r1, #4]\n"
    ".Ljp_0802529E:\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bge .Ljp_080252A6\n"
    "    b .Ljp_080253F8\n"
    ".Ljp_080252A6:\n"
    "    cmp r1, #1\n"
    "    ble .Ljp_080252FE\n"
    "    cmp r1, #3\n"
    "    ble .Ljp_080252B0\n"
    "    b .Ljp_080253F8\n"
    ".Ljp_080252B0:\n"
    "    add r4, sp, #0x20\n"
    "    movs r3, #1\n"
    "    rsbs r3, r3, #0\n"
    "    movs r0, #8\n"
    "    str r0, [sp]\n"
    "    mov r0, sb\n"
    "    mov r1, sl\n"
    "    adds r2, r4, #0\n"
    "    bl FindUnblockedTerrainStepY__11PlayerActorRC14MapTerrainViewRC3BoxiUi\n"
    "    str r0, [sp, #0x48]\n"
    "    cmp r0, #8\n"
    "    bhi .Ljp_080253AA\n"
    "    rsbs r2, r0, #0\n"
    "    add r0, sp, #0x14\n"
    "    movs r5, #0\n"
    "    ldrsh r3, [r0, r5]\n"
    "    movs r1, #2\n"
    "    ldrsh r0, [r6, r1]\n"
    "    movs r5, #4\n"
    "    ldrsh r4, [r6, r5]\n"
    "    movs r1, #6\n"
    "    ldrsh r5, [r6, r1]\n"
    "    add r1, sp, #0x28\n"
    "    strh r3, [r1]\n"
    "    adds r0, r2, r0\n"
    "    strh r0, [r1, #2]\n"
    "    strh r4, [r1, #4]\n"
    "    adds r2, r2, r5\n"
    "    strh r2, [r1, #6]\n"
    "    mov r0, sl\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080253AA\n"
    "    b .Ljp_080253A2\n"
    ".Ljp_080252FE:\n"
    "    add r4, sp, #0x20\n"
    "    movs r3, #1\n"
    "    rsbs r3, r3, #0\n"
    "    movs r0, #8\n"
    "    str r0, [sp]\n"
    "    mov r0, sb\n"
    "    mov r1, sl\n"
    "    adds r2, r4, #0\n"
    "    bl FindUnblockedTerrainStepX__11PlayerActorRC14MapTerrainViewRC3BoxiUi\n"
    "    str r0, [sp, #0x48]\n"
    "    cmp r0, #8\n"
    "    bhi .Ljp_0802534E\n"
    "    rsbs r2, r0, #0\n"
    "    add r0, sp, #0x14\n"
    "    movs r5, #0\n"
    "    ldrsh r0, [r0, r5]\n"
    "    movs r1, #2\n"
    "    ldrsh r3, [r6, r1]\n"
    "    movs r5, #4\n"
    "    ldrsh r4, [r6, r5]\n"
    "    movs r1, #6\n"
    "    ldrsh r5, [r6, r1]\n"
    "    add r1, sp, #0x30\n"
    "    adds r0, r2, r0\n"
    "    strh r0, [r1]\n"
    "    strh r3, [r1, #2]\n"
    "    adds r2, r2, r4\n"
    "    strh r2, [r1, #4]\n"
    "    strh r5, [r1, #6]\n"
    "    mov r0, sl\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802534E\n"
    "    movs r7, #2\n"
    "    b .Ljp_080253F8\n"
    ".Ljp_0802534E:\n"
    "    movs r0, #8\n"
    "    str r0, [sp]\n"
    "    mov r0, sb\n"
    "    mov r1, sl\n"
    "    add r2, sp, #0x20\n"
    "    movs r3, #1\n"
    "    bl FindUnblockedTerrainStepX__11PlayerActorRC14MapTerrainViewRC3BoxiUi\n"
    "    str r0, [sp, #0x48]\n"
    "    cmp r0, #8\n"
    "    bhi .Ljp_080253F8\n"
    "    add r0, sp, #0x14\n"
    "    movs r2, #2\n"
    "    ldrsh r3, [r6, r2]\n"
    "    movs r5, #4\n"
    "    ldrsh r4, [r6, r5]\n"
    "    movs r2, #6\n"
    "    ldrsh r1, [r6, r2]\n"
    "    mov ip, r1\n"
    "    add r1, sp, #0x38\n"
    "    add r2, sp, #0x48\n"
    "    movs r5, #0\n"
    "    ldrsh r0, [r0, r5]\n"
    "    ldrh r5, [r2]\n"
    "    adds r0, r0, r5\n"
    "    strh r0, [r1]\n"
    "    strh r3, [r1, #2]\n"
    "    ldrh r0, [r2]\n"
    "    adds r0, r0, r4\n"
    "    strh r0, [r1, #4]\n"
    "    mov r0, ip\n"
    "    strh r0, [r1, #6]\n"
    "    mov r0, sl\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080253F8\n"
    "    movs r7, #3\n"
    "    b .Ljp_080253F8\n"
    ".Ljp_080253A2:\n"
    "    movs r7, #1\n"
    "    b .Ljp_080253F8\n"
    ".Ljp_080253A6:\n"
    "    ldr r0, [r4]\n"
    "    b .Ljp_08025458\n"
    ".Ljp_080253AA:\n"
    "    movs r0, #8\n"
    "    str r0, [sp]\n"
    "    mov r0, sb\n"
    "    mov r1, sl\n"
    "    add r2, sp, #0x20\n"
    "    movs r3, #1\n"
    "    bl FindUnblockedTerrainStepY__11PlayerActorRC14MapTerrainViewRC3BoxiUi\n"
    "    str r0, [sp, #0x48]\n"
    "    cmp r0, #8\n"
    "    bhi .Ljp_080253F8\n"
    "    add r0, sp, #0x14\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r0, r1]\n"
    "    movs r2, #2\n"
    "    ldrsh r3, [r6, r2]\n"
    "    movs r5, #4\n"
    "    ldrsh r4, [r6, r5]\n"
    "    movs r1, #6\n"
    "    ldrsh r5, [r6, r1]\n"
    "    add r1, sp, #0x40\n"
    "    strh r0, [r1]\n"
    "    add r2, sp, #0x48\n"
    "    ldrh r0, [r2]\n"
    "    adds r0, r0, r3\n"
    "    strh r0, [r1, #2]\n"
    "    strh r4, [r1, #4]\n"
    "    ldrh r0, [r2]\n"
    "    adds r0, r0, r5\n"
    "    strh r0, [r1, #6]\n"
    "    mov r0, sl\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080253F8\n"
    "    movs r7, #0\n"
    ".Ljp_080253F8:\n"
    "    cmp r7, r8\n"
    "    beq .Ljp_08025402\n"
    "    ldr r0, [sp, #0x48]\n"
    "    cmp r0, #3\n"
    "    bls .Ljp_080254FC\n"
    ".Ljp_08025402:\n"
    "    ldr r2, [sp, #0x50]\n"
    "    cmp r2, #2\n"
    "    bne .Ljp_080254FC\n"
    "    mov r0, sb\n"
    "    adds r0, #0x3e\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #2\n"
    "    bne .Ljp_080254FC\n"
    "    mov r0, sb\n"
    "    mov r1, sl\n"
    "    mov r2, r8\n"
    "    adds r3, r6, #0\n"
    "    bl CanPlayerLeapFromFarmField\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080254FC\n"
    "    mov r5, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    mov r7, sb\n"
    "    adds r7, #0x3c\n"
    "    cmp r4, r5\n"
    "    beq .Ljp_08025454\n"
    ".Ljp_08025442:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_080253A6\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .Ljp_08025442\n"
    ".Ljp_08025454:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".Ljp_08025458:\n"
    "    movs r1, #0x69\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r3, #0\n"
    "    movs r5, #0\n"
    "    mov r0, r8\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_08025490\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_08025472\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802547E\n"
    "    b .Ljp_080254C8\n"
    ".Ljp_08025472:\n"
    "    mov r1, r8\n"
    "    cmp r1, #2\n"
    "    beq .Ljp_080254A2\n"
    "    cmp r1, #3\n"
    "    beq .Ljp_080254B4\n"
    "    b .Ljp_080254C8\n"
    ".Ljp_0802547E:\n"
    "    movs r2, #6\n"
    "    ldrsh r0, [r6, r2]\n"
    "    movs r5, #2\n"
    "    ldrsh r1, [r6, r5]\n"
    "    subs r0, r0, r1\n"
    "    adds r3, r0, #0\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x58]\n"
    "    b .Ljp_080254C6\n"
    ".Ljp_08025490:\n"
    "    movs r1, #6\n"
    "    ldrsh r0, [r6, r1]\n"
    "    movs r2, #2\n"
    "    ldrsh r1, [r6, r2]\n"
    "    subs r0, r0, r1\n"
    "    adds r0, #0x10\n"
    "    rsbs r3, r0, #0\n"
    "    ldr r0, [sp, #0x58]\n"
    "    b .Ljp_080254C6\n"
    ".Ljp_080254A2:\n"
    "    movs r1, #4\n"
    "    ldrsh r0, [r6, r1]\n"
    "    add r1, sp, #0x14\n"
    "    movs r2, #0\n"
    "    ldrsh r1, [r1, r2]\n"
    "    subs r0, r0, r1\n"
    "    adds r0, #0x10\n"
    "    rsbs r3, r0, #0\n"
    "    b .Ljp_080254C4\n"
    ".Ljp_080254B4:\n"
    "    movs r1, #4\n"
    "    ldrsh r0, [r6, r1]\n"
    "    add r1, sp, #0x14\n"
    "    movs r2, #0\n"
    "    ldrsh r1, [r1, r2]\n"
    "    subs r0, r0, r1\n"
    "    adds r3, r0, #0\n"
    "    adds r3, #0x10\n"
    ".Ljp_080254C4:\n"
    "    ldr r0, [sp, #0x54]\n"
    ".Ljp_080254C6:\n"
    "    adds r5, r0, r3\n"
    ".Ljp_080254C8:\n"
    "    adds r1, r7, #0\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_080254DE\n"
    "    movs r0, #0x2c\n"
    "    strb r0, [r1]\n"
    "    mov r1, sb\n"
    "    adds r1, #0x80\n"
    "    lsls r0, r3, #0xc\n"
    "    str r0, [r1]\n"
    "    b .Ljp_080254F4\n"
    ".Ljp_080254DE:\n"
    "    cmp r0, #7\n"
    "    bne .Ljp_08025546\n"
    "    movs r0, #0x2d\n"
    "    strb r0, [r7]\n"
    "    mov r4, sb\n"
    "    adds r4, #0x80\n"
    "    lsls r0, r3, #0x10\n"
    "    movs r1, #0xc\n"
    "    bl __divsi3\n"
    "    str r0, [r4]\n"
    ".Ljp_080254F4:\n"
    "    mov r0, sb\n"
    "    adds r0, #0x84\n"
    "    strh r5, [r0]\n"
    "    b .Ljp_08025546\n"
    ".Ljp_080254FC:\n"
    "    cmp r7, r8\n"
    "    beq .Ljp_08025546\n"
    "    add r3, sp, #0x4c\n"
    "    ldr r1, [sp, #0x48]\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    add r2, sp, #0x48\n"
    "    cmp r1, r0\n"
    "    bls .Ljp_0802550E\n"
    "    adds r2, r3, #0\n"
    ".Ljp_0802550E:\n"
    "    ldr r0, [r2]\n"
    "    cmp r7, #1\n"
    "    beq .Ljp_08025530\n"
    "    cmp r7, #1\n"
    "    bgt .Ljp_0802551E\n"
    "    cmp r7, #0\n"
    "    beq .Ljp_08025528\n"
    "    b .Ljp_08025546\n"
    ".Ljp_0802551E:\n"
    "    cmp r7, #2\n"
    "    beq .Ljp_08025538\n"
    "    cmp r7, #3\n"
    "    beq .Ljp_08025540\n"
    "    b .Ljp_08025546\n"
    ".Ljp_08025528:\n"
    "    ldr r1, [sp, #0x58]\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #0x58]\n"
    "    b .Ljp_08025546\n"
    ".Ljp_08025530:\n"
    "    ldr r2, [sp, #0x58]\n"
    "    subs r2, r2, r0\n"
    "    str r2, [sp, #0x58]\n"
    "    b .Ljp_08025546\n"
    ".Ljp_08025538:\n"
    "    ldr r5, [sp, #0x54]\n"
    "    subs r5, r5, r0\n"
    "    str r5, [sp, #0x54]\n"
    "    b .Ljp_08025546\n"
    ".Ljp_08025540:\n"
    "    ldr r1, [sp, #0x54]\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #0x54]\n"
    ".Ljp_08025546:\n"
    "    ldr r2, [sp, #0x54]\n"
    "    lsls r0, r2, #0x10\n"
    "    mov r5, sb\n"
    "    str r0, [r5, #8]\n"
    "    ldr r1, [sp, #0x58]\n"
    "    lsls r0, r1, #0x10\n"
    "    str r0, [r5, #0xc]\n"
    ".Ljp_08025554:\n"
    "    add sp, #0x5c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "\n"
);

void PlayerActor::CycleRucksackWhileHolding(bool front)
{
    u32 cycles;
    if (!front)
        cycles = CycleFarmerItemBackward(*farmer);
    else
        cycles = CycleFarmerItemForward(*farmer);
    if (cycles != 0) {
        action_state = 0x13;
        HideHeldGraphic();
        FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
    }
}

void PlayerActor::CycleRucksackWhileEmptyHanded(bool front)
{
    u32 cycles;
    if (!front)
        cycles = CycleFarmerItemBackward(*farmer);
    else
        cycles = CycleFarmerItemForward(*farmer);
    if (cycles != 0) {
        RefreshHeldItemGraphic();
        action_state = 0x14;
        FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
    }
}

void PlayerActor::StoreHeldItemInRucksack()
{
    RucksackItem item = MakeRucksackItemFromHeldItem(&farmer->held_item);
    if (!item.IsEmpty()) {
        u32 slot = farmer->rucksack.GetFirstFreeItemSlot();
        if (slot != static_cast<u32>(-1)) {
            farmer->rucksack.GetItemAt(slot) = item;
            ::ClearHeldItem(&farmer->held_item);
            action_state = 0x12;
            HideHeldGraphic();
            FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
        } else {
            action_state = 4;
        }
    } else {
        action_state = 0;
    }
}

bool PlayerActor::IsSelectedToolCursed() const
{
    ToolStack const & selected = farmer->held_tool;
    if (!selected.IsEmpty()) {
        Tool tool = farmer->GetUpgradedTool(selected.GetTool());
        switch (tool.GetId()) {
        case ITEM_TOOL_SICKLE_CURSED:
        case ITEM_TOOL_HOE_CURSED:
        case ITEM_TOOL_AXE_CURSED:
        case ITEM_TOOL_HAMMER_CURSED:
        case ITEM_TOOL_WATERING_CAN_CURSED:
        case ITEM_TOOL_FISHING_ROD_CURSED:
            return true;
        }
    }
    return false;
}

void PlayerActor::CycleSelectedTool(bool front)
{
    if (IsSelectedToolCursed()) {
        FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_INCORRECT_ANSWER);
        action_state = 0;
    } else {
        u32 cycles;
        if (!front)
            cycles = CycleFarmerToolBackward(*farmer);
        else
            cycles = CycleFarmerToolForward(*farmer);
        if (cycles != 0) {
            action_state = 0x15;
            action_timer = 20;
            ShowSelectedToolGraphic();
            FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_STAR_SPARKLE);
        }
    }
}

bool PlayerActor::IsOnOverworld() const
{
    i32 map = GetMap();
    if (map <= static_cast<i32>(MAP_MOTHERS_HILL_SUMMIT))
        return true;
    return false;
}


u32 PlayerActor::GetToolFatiguePenalty() const
{
    u32 penalty = 0;
    if (IsOnOverworld()) {
        u32 weather = save_image->clock.weather_today;
        if (weather == WEATHER_RAIN || weather == WEATHER_SNOW)
            penalty = 1;
    }
    GameTime time = save_image->clock.calendar.time;
    if (time.clock_hour > 21)
        ++penalty;
    if (time.clock_hour <= 5)
        penalty += 2;
    if (GetFarmerStamina(*farmer) == 0)
        penalty += 2;
    if (IsSelectedToolCursed())
        penalty += 10;
    return penalty;
}

extern "C" bool GivePlayerTool(PlayerActor *, Tool const &);
extern "C" void GivePlayerMoney(PlayerActor *, u32 amount);

extern "C" void GivePlayerMineItem(PlayerActor * player, u32 item_code)
{
    switch (item_code) {
    case MINE_ITEM_NONE:
    case MINE_ITEM_DOWN_LADDER:
    default:
        player->action_state = 0;
        break;
    case MINE_ITEM_POWER_BERRY:
        player->ObtainPowerBerry();
        break;
    case MINE_ITEM_SICKLE_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_SICKLE_CURSED));
        break;
    case MINE_ITEM_HOE_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_HOE_CURSED));
        break;
    case MINE_ITEM_AXE_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_AXE_CURSED));
        break;
    case MINE_ITEM_HAMMER_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_HAMMER_CURSED));
        break;
    case MINE_ITEM_WATERING_CAN_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_WATERING_CAN_CURSED));
        break;
    case MINE_ITEM_FISHING_ROD_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_FISHING_ROD_CURSED));
        break;
    case MINE_ITEM_TELEPORT_STONE:
        GivePlayerTool(player, Tool(ITEM_TOOL_TELEPORT_STONE));
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_ITEM_OBTAINED);
        break;
    case MINE_ITEM_MONEY:
        GivePlayerMoney(player, rand() % 16 + 5);
        break;
    case MINE_ITEM_BLACK_GRASS:
        player->SetHeldItem(RucksackItem(Food(ITEM_FOOD_BLACK_GRASS)), false);
        break;
    case MINE_ITEM_JUNK_ORE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_JUNK_ORE)), false);
        break;
    case MINE_ITEM_COPPER:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_COPPER)), false);
        break;
    case MINE_ITEM_SILVER:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_SILVER)), false);
        break;
    case MINE_ITEM_GOLD:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_GOLD)), false);
        break;
    case MINE_ITEM_MYSTRILE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_MYSTRILE)), false);
        break;
    case MINE_ITEM_ORICHALC:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_ORICHALC)), false);
        break;
    case MINE_ITEM_ADAMANTITE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_ADAMANTITE)), false);
        break;
    case MINE_ITEM_MOON_STONE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_MOON_STONE)), false);
        break;
    case MINE_ITEM_SAND_ROSE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_SAND_ROSE)), false);
        break;
    case MINE_ITEM_PINK_DIAMOND:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_PINK_DIAMOND)), false);
        break;
    case MINE_ITEM_ALEXANDRITE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_ALEXANDRITE)), false);
        break;
    case MINE_ITEM_MYTHIC_STONE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_MYTHIC_STONE)), false);
        break;
    case MINE_ITEM_DIAMOND:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_DIAMOND)), false);
        break;
    case MINE_ITEM_EMERALD:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_EMERALD)), false);
        break;
    case MINE_ITEM_RUBY:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_RUBY)), false);
        break;
    case MINE_ITEM_TOPAZ:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_TOPAZ)), false);
        break;
    case MINE_ITEM_PERIDOT:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_PERIDOT)), false);
        break;
    case MINE_ITEM_FLUORITE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_FLUORITE)), false);
        break;
    case MINE_ITEM_AGATE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_AGATE)), false);
        break;
    case MINE_ITEM_AMETHYST:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_AMETHYST)), false);
        break;
    case MINE_ITEM_HARVEST_GODDESS_JEWEL:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_HARVEST_GODDESS_JEWEL)), false);
        break;
    case MINE_ITEM_KAPPA_JEWEL:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_KAPPA_JEWEL)), false);
        break;
    case MINE_ITEM_LITHOGRAPH:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_LITHOGRAPH)), false);
        break;
    }
}

void PlayerActor::PickUpDog()
{
    SetHeldDog(&farmer->held_item);
    RefreshHeldItemGraphic();
    action_state = 0x11;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpChicken(u8 slot)
{
    SetHeldChickenSlot(&farmer->held_item, slot);
    RefreshHeldItemGraphic();
    action_state = 0x11;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpBasket()
{
    SetHeldBasket(&farmer->held_item);
    RefreshHeldItemGraphic();
    action_state = 0x11;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpActorGraphic(u16 graphic_index)
{
    SetHeldActorGraphicIndex(&farmer->held_item, graphic_index);
    RefreshHeldItemGraphic();
    action_state = 0x11;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpRucksackItem(RucksackItem const & item, bool wrapped)
{
    Product product;
    switch (item.GetKind()) {
    case RucksackItem::KIND_FOOD:
        product = Product(item.GetFood());
        break;
    case RucksackItem::KIND_ARTICLE:
        product = Product(item.GetArticle());
        break;
    }
    ShippingBin & shipping = save_image->farm.shipping_bin;
    if (product.GetPrice() && !shipping.IsDisplayEnabled(product.GetId()))
        shipping.ForceEnableDisplay(product.GetId());
    SetHeldItemFromRucksack(&farmer->held_item, item);
    if (wrapped)
        TryWrapHeldItem(&farmer->held_item);
    RefreshHeldItemGraphic();
    action_state = 0x11;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_PICK_UP_ITEM);
}


Product PlayerActor::GetHeldProduct() const
{
    HeldItem const & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && !IsHeldItemWrapped(&held)) {
        switch (held.GetKind()) {
        case HeldItem::KIND_FOOD:
            return Product(GetHeldFood(&held));
        case HeldItem::KIND_ARTICLE:
            return Product(held.GetArticle());
        }
    }
    return Product();
}

static inline u32 SelectPlayerActionAnimation(PlayerActor & player)
{
    // Animation indices are group bases; actor facing is applied separately.
    const u32 idle = 402;
    const u32 carrying = 338;
    u32 result = idle;
    player.tool_icon_override = 0xFFFF;
    switch (player.action_state) {
    case 0:
        if (!IsHeldItemEmpty(&player.farmer->held_item)) {
            switch (player.movement_mode) {
            case 0:
                result = carrying;
                break;
            case 1:
                result = 342;
                break;
            case 2:
                result = 334;
                break;
            }
        } else {
            switch (player.movement_mode) {
            case 0:
                result = idle;
                break;
            case 1: {
                u8 pushing = player.animal_push_timeout;
                i32 movement_animation = 306;
                if (!pushing)
                    movement_animation += 148;
                result = movement_animation;
                break;
            }
            case 2: {
                u8 pushing = player.animal_push_timeout;
                i32 movement_animation = 306;
                if (!pushing)
                    movement_animation += 44;
                result = movement_animation;
                break;
            }
            }
        }
        break;
    case 2:
        if (!IsHeldItemEmpty(&player.farmer->held_item)) {
            goto holding;
        } else {
            i32 tool = player.tool_action_kind;
            if (tool <= PLAYER_TOOL_ACTION_FISHING_ROD) {
                if (tool < PLAYER_TOOL_ACTION_SICKLE)
                    goto standing;
                result = gPlayerToolChargeAnimations[tool][player.tool_charge_level];
                player.tool_icon_override =
                    player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
            } else {
                result = idle;
            }
        }
        break;
    case 4: {
        bool empty = IsHeldItemEmpty(&player.farmer->held_item);
        result = idle;
        if (!empty) {
            // Keep the original branch into the shared holding animation.
            asm volatile("");
            goto holding;
        }
        break;
    }
    case 1:
    case 3:
    case 5: {
        bool empty = IsHeldItemEmpty(&player.farmer->held_item);
        result = idle;
        // Preserve the relative animation offset instead of folding it to a shared constant.
        asm("" : "+l"(result));
        if (!empty)
            result -= 64;
        break;
    }
    case 13:
        result = 310;
        break;
    case 11:
    case 12:
    case 14:
        result = 414;
        break;
    case 15:
        result = 78;
        break;
    case 16:
        result = 70;
        break;
    case 19:
        result = 318;
        break;
    case 20:
        result = 322;
        break;
    case 9: {
        result = player.tool_action_animation;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case 27: {
        result = 490;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case 28:
    case 29:
        if (player.tool_target.spiral.swing_step == player.tool_target.spiral.swing_limit) {
        standing:
            result = idle;
        } else {
            i32 remaining = player.tool_target.spiral.swing_limit - player.tool_target.spiral.swing_step;
            result = 386;
            if (remaining == 1)
                result += 4;
            player.tool_icon_override =
                player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        }
        break;
    case 25:
    case 26:
        goto standing;
    case 30: {
        result = 118;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case 31: {
        result = 110;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case 32: {
        result = 114;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case 22:
        result = 506;
        break;
    case 23:
        result = 406;
        break;
    case 6:
        result = 274;
        break;
    case 24:
        result = 278;
        break;
    case 7: {
        AActorEntity * companion = static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE));
        switch (player.movement_mode) {
        case 0:
            result = 234;
            companion->SetAnimIfChanged(1914);
            break;
        case 1:
            result = 238;
            companion->SetAnimIfChanged(1918);
            break;
        case 2:
            result = 230;
            companion->SetAnimIfChanged(1922);
            break;
        }
        break;
    }
    case 34:
        result = 346;
        static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE))->SetAnimIfChanged(1914);
        break;
    case 35:
        result = 154;
        static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE))->SetAnimIfChanged(1914);
        break;
    case PLAYER_CONDITION_STAMINA_HALF:
        result = 262;
        break;
    case PLAYER_CONDITION_STAMINA_FIFTH:
        result = 258;
        break;
    case PLAYER_CONDITION_STAMINA_TWENTIETH:
        result = 254;
        break;
    case PLAYER_CONDITION_STAMINA_EMPTY:
        result = 250;
        break;
    case PLAYER_CONDITION_FATIGUE_HALF:
        result = 290;
        break;
    case PLAYER_CONDITION_FATIGUE_HIGH:
        result = 286;
        break;
    case PLAYER_CONDITION_FATIGUE_MAX:
    case 43:
        result = 282;
        break;
    case 44: {
        bool empty = IsHeldItemEmpty(&player.farmer->held_item);
        result = 330;
        if (empty)
            result -= 64;
        break;
    }
    case 45:
        result = 226;
        static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE))->SetAnimIfChanged(1938);
        break;
    case 46:
        result = 62;
        break;
    case 17:
    case 33:
    case 49:
    case 54:
    case 55:
        result = 326;
        break;
    case 48:
    case 50:
    case 56:
    case 57:
    holding:
        result = carrying;
        break;
    case 18:
    case 51:
        result = 314;
        break;
    case 10:
    case 21:
    case 47:
    case 52:
        result = 66;
        break;
    case 53: {
        bool empty = IsHeldItemEmpty(&player.farmer->held_item);
        result = 454;
        if (empty)
            break;
    }
        result = 342;
        break;
    case 8:
        result = player.action_timer ? 242 : 246;
        break;
    }
    return result;
}

static inline void ShowObtainedBerry(PlayerActor & player, u32 resource_index)
{
    PlayerHeldGraphic & graphic = player.held_graphic;
    graphic.state = 1;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);

    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(player.unk_10.Get());
    if (controller != 0) {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), resource_index);
    }

    player.action_state = 47;
    player.action_timer = 120;
    player.SetAnim(static_cast<u16>(SelectPlayerActionAnimation(player)));
    FindActorSoundPlayer(GetGameWorld(player)->GetSongPlayerPool())->Start(AUDIO_SFX_ITEM_OBTAINED);
    player.action_active = 1;
}

void PlayerActor::ObtainMysticBerry()
{
    MarkFarmerMysticBerryObtained(*farmer);
    ShowObtainedBerry(*this, ANIMATION_ID_0477);
}

void PlayerActor::ObtainPowerBerry()
{
    AddFarmerPowerBerry(*farmer);
    ShowObtainedBerry(*this, ANIMATION_ID_0351);
}

asm_unified(
    ".text\n"
    "    .align 2, 0\n"
);

void PlayerActor::BeginHoldingActorGraphic(u16 animation_id)
{
    action_state = 17;
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.state = 1;
    graphic.shadow_visible = false;
    switch (facing) {
    case FACING_LEFT:
        graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(unk_10.Get());
    if (controller != 0) {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetActorAnimationArchive(), animation_id);
    }
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    action_active = 1;
}

extern "C" bool GivePlayerTool(PlayerActor * player, Tool const & tool)
{
    PlayerHeldGraphic & graphic = player->held_graphic;
    graphic.state = 1;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(player->unk_10.Get());
    if (controller != 0) {
        u16 icon = tool.GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon);
    }
    Rucksack & rucksack = player->farmer->rucksack;
    rucksack.AddAmountOfTool(tool.GetId(), 1);
    player->action_state = 52;
    player->action_timer = 120;
    player->SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*player)));
    FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_STAR_SPARKLE);
    player->action_active = 1;
    return true;
}

extern "C" void GivePlayerMoney(PlayerActor * player, u32 amount)
{
    AddMoneyToAccount(&player->save_image->money_account, amount);
    PlayerHeldGraphic & graphic = player->held_graphic;
    graphic.state = 1;
    graphic.shadow_visible = false;
    graphic.SetPosition(0, 0, 21 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(player->unk_10.Get());
    if (controller != 0) {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), 106);
    }
    player->action_state = 49;
    player->SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*player)));
    FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_PICK_UP_ITEM);
    player->action_active = 1;
}

asm_unified(
    ".text\n"
    "    .align 2, 0\n"
);

typedef char ShippingBasketProductSizeCheck[(sizeof(Product) == 1) ? 1 : -1];

bool PlayerActor::TryShipHeldItem()
{
    HardwareMusicPlayerSlot * sound;
    u16 sequence;
    HeldItem const & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HeldItem::KIND_BASKET) {
        if (save_image->shipping_basket.GetSize() == 0)
            return false;
        u8 * first = save_image->shipping_basket.Begin();
        u8 * last = save_image->shipping_basket.End();
        // The basket stores the native one-byte packed representation of Product.
        for (; first != last; ++first)
            GetGameWorld(*this)->ShipProduct(*reinterpret_cast<Product const *>(first));
        save_image->shipping_basket.Clear();
        held_graphic.SetPosition(0, 0, 0);
        PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(unk_10.Get());
        if (controller != 0) {
            u32 sprite_index = facing + 54;
            controller->held_actor_sprite.SetResource(
                controller->entity->GetGameObject()->GetObjectIconArchive(), sprite_index);
        }
        action_state = 46;
        action_active = 1;
        SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
        sound = FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool());
        sequence = AUDIO_SFX_SHIPMENT_DEPOSIT;
    } else {
        Product product = GetHeldProduct();
        if (product.GetPrice() == 0)
            return false;
        GetGameWorld(*this)->ShipProduct(product);
        action_active = 1;
        action_state = 14;
        SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
        sound = FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool());
        sequence = AUDIO_SFX_THROW_ITEM;
    }
    sound->Start(sequence);
    return true;
}

asm_unified(".text\n.align 2, 0\n");


void PlayerActor::ThrowHeldItem()
{
    if (IsHeldItemEmpty(&save_image->farmer.held_item))
        return;
    action_active = 1;
    action_state = 11;
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.SetPosition(0, 0, 21 << 16);
    const i32 speed = (5 << 16) / 3;
    switch (facing) {
    case FACING_LEFT:
        graphic.SetVelocity(-speed, 0, 0);
        break;
    case FACING_RIGHT:
        graphic.SetVelocity(speed, 0, 0);
        break;
    case FACING_UP:
        graphic.SetVelocity(0, -speed, 0);
        break;
    case FACING_DOWN:
        graphic.SetVelocity(0, speed, 0);
        break;
    }
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_THROW_ITEM);
}

asm_unified(".text\n.align 2, 0\n");

void PlayerActor::UseHeldItem()
{
    action_state = 14;
    action_active = 1;
    HeldItem const & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held)) {
        switch (held.GetKind()) {
        case HeldItem::KIND_DOG:
        case HeldItem::KIND_CHICKEN:
            action_state = 13;
            switch (facing) {
            case FACING_LEFT:
                held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
                break;
            case FACING_RIGHT:
                held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
                break;
            case FACING_UP:
                held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
                break;
            case FACING_DOWN:
                held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
                break;
            }
            break;
        default:
            break;
        }
    }
    // Keep the native register allocation across the inlined animation selector.
    asm volatile("" : : : "r5");
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_THROW_ITEM);
}

asm_unified(".text\n.align 2, 0\n");


void PlayerActor::ClearHeldItem()
{
    HeldItem & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held)) {
        if (held.GetKind() == HeldItem::KIND_ARTICLE
            && held.GetArticle().GetId() == ITEM_ARTICLE_BALL)
            farmer->ClearDogBallOwnership();
        ::ClearHeldItem(&farmer->held_item);
        HideHeldGraphic();
    }
}

bool PlayerActor::SetHeldItem(RucksackItem const & item, bool wrapped)
{
    unk_A4 = 1;
    if (!IsHeldItemEmpty(&save_image->farmer.held_item))
        return false;
    action_active = 1;
    PickUpRucksackItem(item, wrapped);
    // Keep the native register allocation across the inlined animation selector.
    asm volatile("" : : : "r5");
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    return true;
}

bool PlayerActor::GiveBasket()
{
    unk_A4 = 1;
    if (!IsHeldItemEmpty(&save_image->farmer.held_item))
        return false;
    action_active = 1;
    PickUpBasket();
    // Keep the native register allocation across the inlined animation selector.
    asm volatile("" : : : "r5");
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    return true;
}


extern "C" void PlayerPrepareForScriptedAnimation(PlayerActor * player)
{
    player->unk_A4 = 0;
    player->held_graphic.state = 0;
    player->SetAnim(0x192);
}

asm_unified(
    "    .align 2, 0\n"
);

void PlayerActor::RestoreAfterScriptedAnimation()
{
    unk_A4 = 1;
    RefreshHeldItemGraphic();
    if (!IsHeldItemEmpty(&farmer->held_item)) {
        FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_PICK_UP_ITEM);
        action_state = 17;
        switch (facing) {
        case FACING_LEFT:
            held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
            break;
        case FACING_RIGHT:
            held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
            break;
        case FACING_UP:
            held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
            break;
        case FACING_DOWN:
            held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
            break;
        }
    } else {
        action_state = 0;
    }
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    action_active = 1;
}

asm_unified(".text\n.align 2, 0\n");

extern "C" void PlayerShowHoldingTool(PlayerActor & player, MaryItemToolId tool_id)
{
    player.unk_A4 = 1;
    PlayerHeldGraphic & graphic = player.held_graphic;
    graphic.state = 1;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(player.unk_10.Get());
    if (controller != 0) {
        u16 icon = Tool(tool_id).GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon);
    }
    player.action_state = 52;
    player.action_timer = 120;
    player.SetAnim(static_cast<u16>(SelectPlayerActionAnimation(player)));
    player.action_active = 1;
}


void PlayerActor::EatFood(Food const & food)
{
    unk_A4 = 1;
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.state = 1;
    graphic.shadow_visible = false;
    graphic.SetPosition(0, 0, 21 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(unk_10.Get());
    if (controller != nullptr) {
        u16 icon_index = food.GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
    }
    ChangeStaminaAndFatigue(food.GetStaminaGain(), food.GetFatigueGain());
    if (!food.IsDrink())
        action_state = 54;
    else
        action_state = 55;
    action_active = 1;
    SetAnim(ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
}

void PlayerActor::SetHeldGraphic(u32 resource_index, i32 shadow)
{
    PlayerHeldGraphic * graphic = &held_graphic;
    graphic->state = 1;
    if (shadow == 1)
        goto set_shadow;
    if (shadow != 0)
        goto update_sprite;

set_shadow:
    graphic->shadow_visible = shadow;

update_sprite:
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(unk_10.Get());
    if (controller != nullptr)
    {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), resource_index);
    }
}

void PlayerActor::ShowSelectedToolGraphic()
{
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.state = 1;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(unk_10.Get());
    if (controller != 0)
    {
        Farmer const * source = farmer;
        u16 icon_index = source->GetUpgradedTool(source->held_tool.GetTool()).GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
    }
}

void PlayerActor::RefreshHeldItemGraphic()
{
    enum
    {
        ICON_ALEXANDRITE_INSIDE = 3,
        ICON_ALEXANDRITE_OUTSIDE = 4,
        ICON_BASKET = 53,
        ICON_WRAPPED_GIFT = 352,
    };
    HeldItem const & held = farmer->held_item;
    if (!IsHeldItemEmpty(&held))
    {
        PlayerHeldGraphic & graphic = held_graphic;
        graphic.state = 1;
        graphic.shadow_visible = false;
        graphic.SetPosition(0, 0, 21 << 16);
        if (unk_10.Get() != 0)
        {
            PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(unk_10.Get());
            if (IsHeldItemWrapped(&held))
                controller->held_actor_sprite.SetResource(
                    controller->entity->GetGameObject()->GetObjectIconArchive(), ICON_WRAPPED_GIFT);
            else
            {
                switch (held.GetKind())
                {
                case HeldItem::KIND_FOOD:
                {
                    u16 icon_index = GetHeldFood(&held).GetIconId();
                    controller->held_actor_sprite.SetResource(
                        controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
                    break;
                }
                case HeldItem::KIND_ARTICLE:
                    if (held.GetArticle().GetId() == ITEM_ARTICLE_ALEXANDRITE)
                    {
                        if (IsOnOverworld())
                            controller->held_actor_sprite.SetResource(
                                controller->entity->GetGameObject()->GetObjectIconArchive(),
                                ICON_ALEXANDRITE_OUTSIDE);
                        else
                            controller->held_actor_sprite.SetResource(
                                controller->entity->GetGameObject()->GetObjectIconArchive(),
                                ICON_ALEXANDRITE_INSIDE);
                    }
                    else
                    {
                        u16 icon_index = held.GetArticle().GetIconId();
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
                    }
                    break;
                case HeldItem::KIND_DOG:
                    if (save_image->dog.GetGrowthStage() == Dog::STAGE_0)
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(), ANIMATION_ID_0986);
                    else
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(), ANIMATION_ID_0884);
                    break;
                case HeldItem::KIND_CHICKEN:
                {
                    int slot = GetHeldChickenSlot(&held);
                    if (save_image->farm.coop.GetChicken(slot)->GetGrowthStage() == Chicken::STAGE_0)
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(), ANIMATION_ID_1853);
                    else
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(),
                            ANIMATION_CHICKEN_HELD);
                    break;
                }
                case HeldItem::KIND_BASKET:
                    controller->held_actor_sprite.SetResource(
                        controller->entity->GetGameObject()->GetObjectIconArchive(), ICON_BASKET);
                    break;
                case HeldItem::KIND_ACTOR_GRAPHIC:
                {
                    int icon_index = GetHeldActorGraphicIndex(&held);
                    controller->held_actor_sprite.SetResource(
                        controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
                    break;
                }
                }
            }
        }
    }
    else
        held_graphic.state = 0;
}

void PlayerActor::HideHeldGraphic()
{
    held_graphic.state = 0;
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start CheckHeldItemPlacement\n"
    "CheckHeldItemPlacement: @ 0x0802A574\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x34\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [r5, #0x38]\n"
    "    adds r0, #0x54\n"
    "    mov r8, r0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802A594\n"
    "    b .Ljp_0802A806\n"
    ".Ljp_0802A594:\n"
    "    mov r0, r8\n"
    "    bl IsHeldItemWrapped\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802A5A2\n"
    "    b .Ljp_0802A7D4\n"
    ".Ljp_0802A5A2:\n"
    "    movs r1, #0xa\n"
    "    ldrsh r0, [r5, r1]\n"
    "    mov sb, r0\n"
    "    movs r0, #0xe\n"
    "    ldrsh r4, [r5, r0]\n"
    "    mov sl, r4\n"
    "    mov r4, sb\n"
    "    mov r7, sl\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_0802A5D0\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_0802A5C6\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802A5DC\n"
    "    b .Ljp_0802A5FA\n"
    ".Ljp_0802A5C6:\n"
    "    cmp r0, #2\n"
    "    beq .Ljp_0802A5E6\n"
    "    cmp r0, #3\n"
    "    beq .Ljp_0802A5F2\n"
    "    b .Ljp_0802A5FA\n"
    ".Ljp_0802A5D0:\n"
    "    movs r1, #0x14\n"
    "    rsbs r1, r1, #0\n"
    "    adds r1, r1, r7\n"
    "    mov sl, r1\n"
    "    subs r7, #0x10\n"
    "    b .Ljp_0802A5FA\n"
    ".Ljp_0802A5DC:\n"
    "    movs r0, #0x14\n"
    "    adds r0, r0, r7\n"
    "    mov sl, r0\n"
    "    adds r7, #0x10\n"
    "    b .Ljp_0802A5FA\n"
    ".Ljp_0802A5E6:\n"
    "    movs r1, #0x14\n"
    "    rsbs r1, r1, #0\n"
    "    adds r1, r1, r4\n"
    "    mov sb, r1\n"
    "    subs r4, #0x10\n"
    "    b .Ljp_0802A5FA\n"
    ".Ljp_0802A5F2:\n"
    "    movs r0, #0x14\n"
    "    adds r0, r0, r4\n"
    "    mov sb, r0\n"
    "    adds r4, #0x10\n"
    ".Ljp_0802A5FA:\n"
    "    ldr r1, [r5]\n"
    "    str r1, [sp, #0x30]\n"
    "    ldrh r6, [r5, #4]\n"
    "    ldr r1, [r1]\n"
    "    mov r0, sp\n"
    "    ldr r3, [r1, #0x34]\n"
    "    ldr r1, [sp, #0x30]\n"
    "    adds r2, r6, #0\n"
    "    bl _call_via_r3\n"
    "    mov r5, sp\n"
    "    mov r0, r8\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #5\n"
    "    bls .Ljp_0802A61C\n"
    "    b .Ljp_0802A806\n"
    ".Ljp_0802A61C:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Ljp_0802A628 @ =.Ljp_0802A62C\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_0802A628: .word .Ljp_0802A62C\n"
    ".Ljp_0802A62C: @ jump table\n"
    "    .word .Ljp_0802A7D4 @ case 0\n"
    "    .word .Ljp_0802A644 @ case 1\n"
    "    .word .Ljp_0802A7D8 @ case 2\n"
    "    .word .Ljp_0802A7DC @ case 3\n"
    "    .word .Ljp_0802A7E0 @ case 4\n"
    "    .word .Ljp_0802A806 @ case 5\n"
    ".Ljp_0802A644:\n"
    "    mov r0, r8\n"
    "    bl GetArticle__C8HeldItem\n"
    "    add r1, sp, #0x14\n"
    "    strb r0, [r1]\n"
    "    adds r0, r1, #0\n"
    "    bl CanBeDiscarded__C7Article\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802A65C\n"
    "    b .Ljp_0802A806\n"
    ".Ljp_0802A65C:\n"
    "    add r0, sp, #0x14\n"
    "    bl GetId__C7Article\n"
    "    subs r0, #0x31\n"
    "    cmp r0, #0x29\n"
    "    bls .Ljp_0802A66A\n"
    "    b .Ljp_0802A7D4\n"
    ".Ljp_0802A66A:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Ljp_0802A674 @ =.Ljp_0802A678\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_0802A674: .word .Ljp_0802A678\n"
    ".Ljp_0802A678: @ jump table\n"
    "    .word .Ljp_0802A720 @ case 0\n"
    "    .word .Ljp_0802A736 @ case 1\n"
    "    .word .Ljp_0802A7D4 @ case 2\n"
    "    .word .Ljp_0802A7D4 @ case 3\n"
    "    .word .Ljp_0802A732 @ case 4\n"
    "    .word .Ljp_0802A7D4 @ case 5\n"
    "    .word .Ljp_0802A7D4 @ case 6\n"
    "    .word .Ljp_0802A7D4 @ case 7\n"
    "    .word .Ljp_0802A7D4 @ case 8\n"
    "    .word .Ljp_0802A7D4 @ case 9\n"
    "    .word .Ljp_0802A7D4 @ case 10\n"
    "    .word .Ljp_0802A7D4 @ case 11\n"
    "    .word .Ljp_0802A7D4 @ case 12\n"
    "    .word .Ljp_0802A7D4 @ case 13\n"
    "    .word .Ljp_0802A7D4 @ case 14\n"
    "    .word .Ljp_0802A7D4 @ case 15\n"
    "    .word .Ljp_0802A7D4 @ case 16\n"
    "    .word .Ljp_0802A7D4 @ case 17\n"
    "    .word .Ljp_0802A7D4 @ case 18\n"
    "    .word .Ljp_0802A7D4 @ case 19\n"
    "    .word .Ljp_0802A7D4 @ case 20\n"
    "    .word .Ljp_0802A7D4 @ case 21\n"
    "    .word .Ljp_0802A7D4 @ case 22\n"
    "    .word .Ljp_0802A7D4 @ case 23\n"
    "    .word .Ljp_0802A7D4 @ case 24\n"
    "    .word .Ljp_0802A7D4 @ case 25\n"
    "    .word .Ljp_0802A7D4 @ case 26\n"
    "    .word .Ljp_0802A7D4 @ case 27\n"
    "    .word .Ljp_0802A7D4 @ case 28\n"
    "    .word .Ljp_0802A7D4 @ case 29\n"
    "    .word .Ljp_0802A7D4 @ case 30\n"
    "    .word .Ljp_0802A7D4 @ case 31\n"
    "    .word .Ljp_0802A7D4 @ case 32\n"
    "    .word .Ljp_0802A7D4 @ case 33\n"
    "    .word .Ljp_0802A7D4 @ case 34\n"
    "    .word .Ljp_0802A7D4 @ case 35\n"
    "    .word .Ljp_0802A7D4 @ case 36\n"
    "    .word .Ljp_0802A7D4 @ case 37\n"
    "    .word .Ljp_0802A7D4 @ case 38\n"
    "    .word .Ljp_0802A7D4 @ case 39\n"
    "    .word .Ljp_0802A736 @ case 40\n"
    "    .word .Ljp_0802A736 @ case 41\n"
    ".Ljp_0802A720:\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sb\n"
    "    mov r2, sl\n"
    "    bl IsMapTerrainFootprintOnWater\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802A736\n"
    "    b .Ljp_0802A7D4\n"
    ".Ljp_0802A732:\n"
    "    movs r0, #3\n"
    "    b .Ljp_0802A808\n"
    ".Ljp_0802A736:\n"
    "    ldr r0, [sp, #0x30]\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    movs r1, #0xe8\n"
    "    add sb, r1\n"
    "    add r1, sp, #0xc\n"
    "    ldr r0, .Ljp_0802A7B8 @ =0x000003FF\n"
    "    mov r8, r0\n"
    "    mov r0, r8\n"
    "    ands r6, r0\n"
    "    ldrh r2, [r1]\n"
    "    ldr r5, .Ljp_0802A7BC @ =0xFFFFFC00\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r6\n"
    "    strh r0, [r1]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r0, #0x3f\n"
    "    mov sl, r0\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r6, [r1, #1]\n"
    "    movs r3, #3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r6\n"
    "    orrs r0, r2\n"
    "    strb r0, [r1, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r0, r8\n"
    "    ands r4, r0\n"
    "    ldrh r2, [r1, #2]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r4\n"
    "    strh r0, [r1, #2]\n"
    "    lsls r2, r7, #0x10\n"
    "    lsrs r0, r2, #0x10\n"
    "    mov r4, sl\n"
    "    ands r0, r4\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r4, [r1, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r0\n"
    "    strb r3, [r1, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r0, r8\n"
    "    ands r2, r0\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r5, r0\n"
    "    orrs r5, r2\n"
    "    strh r5, [r1, #4]\n"
    "    mov r4, sb\n"
    "    ldr r3, [r4]\n"
    "    ldr r0, [sp, #0x30]\n"
    "    add r2, sp, #0x14\n"
    "    bl _call_via_r3\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_0802A806\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_0802A7C0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802A7C6\n"
    "    b .Ljp_0802A806\n"
    "    .align 2, 0\n"
    ".Ljp_0802A7B8: .word 0x000003FF\n"
    ".Ljp_0802A7BC: .word 0xFFFFFC00\n"
    ".Ljp_0802A7C0:\n"
    "    cmp r0, #2\n"
    "    beq .Ljp_0802A7CA\n"
    "    b .Ljp_0802A806\n"
    ".Ljp_0802A7C6:\n"
    "    movs r0, #1\n"
    "    b .Ljp_0802A808\n"
    ".Ljp_0802A7CA:\n"
    "    add r0, sp, #0x14\n"
    "    bl GetId__C7Article\n"
    "    cmp r0, #0x31\n"
    "    beq .Ljp_0802A806\n"
    ".Ljp_0802A7D4:\n"
    "    movs r0, #0\n"
    "    b .Ljp_0802A808\n"
    ".Ljp_0802A7D8:\n"
    "    add r1, sp, #0x18\n"
    "    b .Ljp_0802A7E2\n"
    ".Ljp_0802A7DC:\n"
    "    add r1, sp, #0x20\n"
    "    b .Ljp_0802A7E2\n"
    ".Ljp_0802A7E0:\n"
    "    add r1, sp, #0x28\n"
    ".Ljp_0802A7E2:\n"
    "    subs r0, r4, #7\n"
    "    strh r0, [r1]\n"
    "    subs r0, r7, #4\n"
    "    strh r0, [r1, #2]\n"
    "    adds r0, r4, #7\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r7, #5\n"
    "    strh r0, [r1, #6]\n"
    "    adds r0, r5, #0\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    lsls r0, r0, #0x18\n"
    "    movs r1, #1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802A802\n"
    "    movs r1, #2\n"
    ".Ljp_0802A802:\n"
    "    adds r0, r1, #0\n"
    "    b .Ljp_0802A808\n"
    ".Ljp_0802A806:\n"
    "    movs r0, #2\n"
    ".Ljp_0802A808:\n"
    "    add sp, #0x34\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "\n"
);


u32 PlayerActor::GetMaxWateringCanCapacity() const
{
    u32 max_tier = 0;
    ToolStack const & held = save_image->farmer.held_tool;
    if (!held.IsEmpty()) {
        Tool tool = save_image->farmer.GetUpgradedTool(held.GetTool());
        max_tier = AccumulateMaxWateringCanTier(0, tool);
    }

    Rucksack const & rucksack = save_image->farmer.rucksack;
    for (u32 index = 0; index < rucksack.GetSize(); ++index) {
        ToolStack const & stack = rucksack.GetToolAt(index);
        if (!stack.IsEmpty()) {
            Tool tool = save_image->farmer.GetUpgradedTool(stack.GetTool());
            max_tier = AccumulateMaxWateringCanTier(max_tier, tool);
        }
    }

    ToolChest const & chest = save_image->farm.farm_house.tool_chest;
    for (u32 index = 0; index < ToolChest::CAPACITY; ++index) {
        ToolStack const & stack = *chest.GetToolStackAt(index);
        if (!stack.IsEmpty()) {
            Tool tool = save_image->farmer.GetUpgradedTool(stack.GetTool());
            max_tier = AccumulateMaxWateringCanTier(max_tier, tool);
        }
    }

    u8 capacities[7];
    memcpy(capacities, gWateringCanCapacityByTier, sizeof(capacities));
    return capacities[max_tier];
}

extern "C" Box GetActorInteractionBounds(AActorEntity const & actor, i32 facing)
{
    switch (facing) {
    case FACING_UP:
        return Box(-4, -20, 4, 2, actor.x_q16 >> 16, actor.y_q16 >> 16);
    case FACING_DOWN:
        return Box(-4, -6, 4, 18, actor.x_q16 >> 16, actor.y_q16 >> 16);
    case FACING_LEFT:
        return Box(-20, -14, 4, 2, actor.x_q16 >> 16, actor.y_q16 >> 16);
    case FACING_RIGHT:
        return Box(-4, -14, 20, 2, actor.x_q16 >> 16, actor.y_q16 >> 16);
    default:
        return Box(0, 0);
    }
}

static inline bool BoxesOverlap(Box const & a, Box const & b)
{
    return ((a.x1 - b.x2) & (b.x1 - a.x2) & (a.y1 - b.y2) & (b.y1 - a.y2)) < 0;
}

static inline bool IsAnimalInteractionCandidate(AnimalActor const * animal, u32 map,
    Box const & bounds, AnimalInteractionPredicate predicate)
{
    return animal != nullptr && animal->location_map == map
        && BoxesOverlap(bounds, animal->GetBox())
        && (predicate == nullptr || (animal->*predicate)());
}

static inline i32 SquaredPixelDistance(AEntity const & entity, i32 x, i32 y)
{
    i32 dx = (entity.GetQ16X() >> 16) - x;
    i32 dy = (entity.GetQ16Y() >> 16) - y;
    return dx * dx + dy * dy;
}

void PlayerActor::SelectNearestAnimal(AnimalInteractionPredicate predicate)
{
    GameObjectBase * world = game_object;
    u32 map = location_map;
    i32 x = x_q16 >> 16;
    i32 y = y_q16 >> 16;
    Box bounds_value = UnkMapBox(GetActorInteractionBounds(*this, facing));
    Box & bounds = bounds_value;
    u32 nearest = NO_SELECTED_ANIMAL;
    i32 nearest_distance = 0;
    for (u32 id = ENTITY_FARM_DOG; id <= ENTITY_BARN_ANIMAL_SLOT_16; ++id) {
        u32 candidate_id = id;
        AnimalActor * animal = static_cast<AnimalActor *>(world->GetEntity(id));
        if (IsAnimalInteractionCandidate(animal, map, bounds, predicate)) {
            i32 distance = SquaredPixelDistance(*animal, x, y);
            if (nearest == NO_SELECTED_ANIMAL || nearest_distance > distance) {
                nearest = candidate_id;
                nearest_distance = distance;
            }
        }
    }
    selected_animal_entity_id = nearest;
}

void UpdatePlayerPedometer(PlayerActor const & player)
{
    u32 previous = player.farmer->GetStepCount();
    player.farmer->RecordPedometerStep();
    if (previous != player.farmer->GetStepCount()) {
        switch (player.farmer->GetStepCount()) {
        case 10000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0822_AchievementEvent_Pedometer_10000Steps, 0), 1);
            break;
        }
        case 100000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0823_AchievementEvent_Pedometer_100000Steps, 0), 1);
            break;
        }
        case 1000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0824_AchievementEvent_Pedometer_1000000Steps, 0), 1);
            break;
        }
        case 10000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0825_AchievementEvent_Pedometer_10000000Steps, 0), 1);
            break;
        }
        case 100000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0826_AchievementEvent_Pedometer_100000000Steps, 0), 1);
            break;
        }
        case 1000000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0827_AchievementEvent_Pedometer_1000000000Steps, 0), 1);
            break;
        }
        }
    }
}

static inline FieldRenderTileAttributes const * GetTerrainTile(
    MapTerrainView const & terrain, u32 x, u32 y)
{
    FieldRenderTileAttributes const * attributes = terrain.attributes;
    u32 width = terrain.width;
    if (attributes != nullptr && x <= width && y <= terrain.height) {
        u8 const * indices = terrain.indices;
        u32 index = y * width + x;
        if (indices != nullptr)
            return attributes + indices[index];
        return attributes + index;
    }
    return nullptr;
}

bool IsActorTerrainBlocked(AActorEntity const & actor)
{
    GameObject * world = GetGameWorld(actor);
    u32 map = actor.location_map;
    MapTerrainView const & terrain = world->GetMapTerrain(map);
    Box box_value = UnkMapBox(actor.GetBox());
    Box & box = box_value;
    if (IsMapTerrainBoxBlocked(terrain, box))
        return true;
    // Mine collision also rejects tiles with a step script.
    if (map >= MAP_SPRING_MINE_FLOOR_0 && map <= MAP_LAKE_MINE_FLOOR_255) {
        FieldRenderTileAttributes const * tile = GetTerrainTile(terrain, box.x1 / 8, box.y1 / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
        tile = GetTerrainTile(terrain, box.x1 / 8, (box.y2 - 1) / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
        tile = GetTerrainTile(terrain, (box.x2 - 1) / 8, box.y1 / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
        tile = GetTerrainTile(terrain, (box.x2 - 1) / 8, (box.y2 - 1) / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
    }
    return false;
}

void CheckPlayerCollectionEvents(PlayerActor const & player)
{
    if (player.save_image->mine_floor.CountHarvestGoddessJewels() == 9
        && player.save_image->event_state.harvest_goddess_jewel_exchange_state == EVENT_LIFECYCLE_NOT_STARTED
        && player.farmer->held_item.GetKind() == HeldItem::KIND_ARTICLE
        && player.farmer->held_item.GetArticle().GetId() == ITEM_ARTICLE_HARVEST_GODDESS_JEWEL) {
        GameSceneScriptRequest request;
        GetGameWorld(player)->QueueScript(
            request.Assign(EventScript_0816_AchievementEvent_Collection_HarvestGoddessJewelsExchange, 0), 0);
    }
    if (player.save_image->mine_floor.CountKappaJewels() == 9
        && player.save_image->event_state.kappa_jewel_exchange_state == EVENT_LIFECYCLE_NOT_STARTED
        && player.farmer->held_item.GetKind() == HeldItem::KIND_ARTICLE
        && player.farmer->held_item.GetArticle().GetId() == ITEM_ARTICLE_KAPPA_JEWEL) {
        GameSceneScriptRequest request;
        GetGameWorld(player)->QueueScript(
            request.Assign(EventScript_0818_AchievementEvent_Collection_KappaJewelsExchange, 0), 0);
    }
    if (player.save_image->event_state.achievement_collected_every_spring_mine_item_state
        == ACHIEVEMENT_EVENT_NOT_REACHED) {
        bool all_shipped = true;
        for (u32 i = 0; i < ARRAY_COUNT(gSpringMineCollectionProducts); ++i) {
            if (!player.save_image->farm.shipping_bin.IsDisplayEnabled(gSpringMineCollectionProducts[i])) {
                all_shipped = false;
                break;
            }
        }
        if (all_shipped
            && player.save_image->mine_floor.HasFoundSpringMinePowerBerry()
            && player.save_image->mine_floor.HasFoundLithograph()
            && player.save_image->mine_floor.CountHarvestGoddessJewels()
            && player.save_image->mine_floor.HasFoundTeleportStone()) {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0845_AchievementEvent_SpringMine_CollectedEveryItem, 0), 0);
        }
    }
    if (player.save_image->event_state.achievement_collected_every_lake_mine_item_state
        == ACHIEVEMENT_EVENT_NOT_REACHED) {
        bool all_shipped = true;
        for (u32 i = 0; i < ARRAY_COUNT(gLakeMineCollectionProducts); ++i) {
            if (!player.save_image->farm.shipping_bin.IsDisplayEnabled(gLakeMineCollectionProducts[i])) {
                all_shipped = false;
                break;
            }
        }
        if (all_shipped
            && player.save_image->cursed_tools.HaveFoundAllTools()
            && player.save_image->mine_floor.HasFoundLakeMinePowerBerry()
            && player.save_image->mine_floor.CountKappaJewels()) {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0846_AchievementEvent_LakeMine_CollectedEveryItem, 0), 0);
        }
    }
}

PlayerSpriteController::PlayerSpriteController(PlayerActor * player)
    : EntitySpriteController(player, 6, gPlayerSpritePaletteKinds, 3,
          ENTITY_AUX_RENDER_DEFAULT, 0, 1, true),
      held_actor_sprite(player->game_object->GetObjectIconArchive(), 0, player->GetGameObject(), 2, 1, false),
      footprints(), palette_refresh_requested(0)
{
    for (u32 i = 0; i < PlayerSpriteSlots::CAPACITY; ++i)
        footprints.Push(PlayerSpriteSlot(player->game_object->GetActorAnimationArchive(), GetGameWorld(*player)));
    next_footprint = 0;
}

inline bool PlayerActor::IsHoldingActorGraphic() const
{
    u8 const & state = held_graphic.state;
    bool holding = false;
    if (state == 1)
        holding = true;
    return holding;
}

void PlayerSpriteController::Update()
{
    EntitySpriteController::Update();
    PlayerActor * player = static_cast<PlayerActor *>(entity);
    u8 frame_changed = sprite.tiles_pending_upload;
    if (player->tool_icon_override != 0xFFFF && frame_changed == 0)
        player->tool_icon_override = 0xFFFF;
    if (player->IsHoldingActorGraphic())
        held_actor_sprite.UpdateAnimation();
    for (u32 i = 0; i < PlayerSpriteSlots::CAPACITY; ++i)
        footprints[i].Update();
}

extern "C" void UpdatePlayerFootstepEffect(PlayerSpriteController & controller)
{
    AActorEntity const & actor = *static_cast<AActorEntity *>(controller.entity);
    u32 index = controller.next_footprint;
    PlayerSpriteSlots & footprints = controller.footprints;
    u8 * storage = reinterpret_cast<u8 *>(&footprints);
    u32 offset = index * sizeof(PlayerSpriteSlot) + sizeof(footprints.count);
    i32 x = actor.GetQ16X() >> 16;
    i32 y = actor.GetQ16Y() >> 16;

    // Keep the facing and alternating frame in the native register order.
    register i32 facing asm("r6") = actor.GetFacing();
    register i32 variant asm("r5") = index & 1;
    asm("" : "+l"(variant), "+l"(facing));

    PlayerSpriteSlot & slot = *reinterpret_cast<PlayerSpriteSlot *>(storage + offset);
    slot.active = true;
    Vec2 position(x, y);
    slot.position = position;

    i32 animation;
    // The empty constraints keep the down and left additions in their cases.
    switch (facing) {
    case FACING_DOWN:
    default:
        animation = variant + 0x650;
        asm volatile("" : : "l"(animation));
        break;
    case FACING_UP:
        animation = variant + 0x652;
        break;
    case FACING_LEFT:
        animation = variant + 0x654;
        asm volatile("" : : "l"(animation));
        break;
    case FACING_RIGHT:
        animation = variant + 0x656;
        break;
    }
    slot.sprite.SetAnimation(animation);
    u32 following = index + 1;
    u32 next = 0;
    if (following < PlayerSpriteSlots::CAPACITY)
        next = following;
    controller.next_footprint = next;
}

asm_unified(
    ".text\n"
    "    thumb_func_start Draw__22PlayerSpriteControllerRC17EntityDrawContext\n"
    "Draw__22PlayerSpriteControllerRC17EntityDrawContext:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #120\n"
    "    str\tr0, [sp, #76]\n"
    "    str\tr1, [sp, #80]\n"
    "    ldr\tr0, [r0, #0]\n"
    "    str\tr0, [sp, #84]\n"
    "    ldrh\tr1, [r0, #4]\n"
    "    mov\tr9, r1\n"
    "    ldr\tr2, [r0, #0]\n"
    "    mov\tsl, r2\n"
    "    ldr\tr0, [sp, #76]\n"
    "    adds\tr0, #68\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    str\tr0, [sp, #88]\n"
    "    ldr\tr3, [sp, #84]\n"
    "    ldr\tr6, [r3, #8]\n"
    "    asrs\tr1, r6, #16\n"
    "    ldr\tr0, [r3, #12]\n"
    "    adds\tr7, r0, #0\n"
    "    asrs\tr2, r7, #16\n"
    "    add\tr4, sp, #52\n"
    "    ldr\tr5, [sp, #80]\n"
    "    ldr\tr0, [r5, #0]\n"
    "    ldr\tr3, [r5, #8]\n"
    "    str\tr0, [sp, #52]\n"
    "    str\tr3, [r4, #4]\n"
    "    mov\tr0, r9\n"
    "    bl GetActorSpritePriorityMode\n"
    "    mov\tr8, r0\n"
    "    ldr\tr0, [sp, #76]\n"
    "    adds\tr0, #139\n"
    "    mov\tr1, r8\n"
    "    strb\tr1, [r0, #0]\n"
    "    ldr\tr5, [sp, #84]\n"
    "    adds\tr5, #136\n"
    "    movs\tr1, #0\n"
    "    ldrb\tr0, [r5, #0]\n"
    "    cmp\tr0, #1\n"
    "    bne .Ljp_0802B30A\n"
    "    movs\tr1, #1\n"
    ".Ljp_0802B30A:\n"
    "    cmp\tr1, #0\n"
    "    bne .Ljp_0802B310\n"
    "    b .Ljp_0802B456\n"
    ".Ljp_0802B310:\n"
    "    ldr\tr0, [sp, #84]\n"
    "    adds\tr0, #164\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_0802B31C\n"
    "    b .Ljp_0802B456\n"
    ".Ljp_0802B31C:\n"
    "    ldr\tr0, [r5, #4]\n"
    "    adds\tr0, r6, r0\n"
    "    asrs\tr0, r0, #16\n"
    "    ldr\tr2, [sp, #80]\n"
    "    movs\tr3, #12\n"
    "    ldrsh\tr1, [r2, r3]\n"
    "    subs\tr0, r0, r1\n"
    "    str\tr0, [sp, #92]\n"
    "    ldr\tr0, [r5, #8]\n"
    "    adds\tr4, r7, r0\n"
    "    asrs\tr1, r4, #16\n"
    "    movs\tr7, #14\n"
    "    ldrsh\tr0, [r2, r7]\n"
    "    subs\tr6, r1, r0\n"
    "    movs\tr0, #128\n"
    "    lsls\tr0, r0, #8\n"
    "    subs\tr0, r0, r1\n"
    "    str\tr0, [sp, #96]\n"
    "    movs\tr1, #0\n"
    "    ldrb\tr0, [r5, #1]\n"
    "    cmp\tr0, #1\n"
    "    bne .Ljp_0802B34A\n"
    "    movs\tr1, #1\n"
    ".Ljp_0802B34A:\n"
    "    cmp\tr1, #0\n"
    "    beq .Ljp_0802B36A\n"
    "    mov\tr1, sl\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr1, [r0, #88]\n"
    "    mov\tr0, sl\n"
    "    bl _call_via_r1\n"
    "    ldr\tr2, [sp, #80]\n"
    "    ldr\tr1, [r2, #8]\n"
    "    movs\tr2, #0\n"
    "    str\tr2, [sp, #0]\n"
    "    ldr\tr2, [sp, #92]\n"
    "    adds\tr3, r6, #0\n"
    "    bl Draw__C22EntityAuxiliarySpritesP21WorldSpriteDrawBufferiiUi\n"
    ".Ljp_0802B36A:\n"
    "    ldr\tr0, [r5, #20]\n"
    "    subs\tr1, r4, r0\n"
    "    asrs\tr1, r1, #16\n"
    "    ldr\tr3, [sp, #80]\n"
    "    movs\tr4, #14\n"
    "    ldrsh\tr2, [r3, r4]\n"
    "    subs\tr1, r1, r2\n"
    "    str\tr1, [sp, #116]\n"
    "    movs\tr1, #2\n"
    "    asrs\tr0, r0, #16\n"
    "    cmp\tr0, #15\n"
    "    ble .Ljp_0802B390\n"
    "    mov\tr5, r9\n"
    "    cmp\tr5, #8\n"
    "    bgt .Ljp_0802B38E\n"
    "    mov\tr7, r8\n"
    "    cmp\tr7, #1\n"
    "    bne .Ljp_0802B390\n"
    ".Ljp_0802B38E:\n"
    "    movs\tr1, #1\n"
    ".Ljp_0802B390:\n"
    "    ldr\tr5, [sp, #76]\n"
    "    adds\tr5, #140\n"
    "    add\tr0, sp, #52\n"
    "    mov\tr8, r0\n"
    "    adds\tr0, r1, #0\n"
    "    lsls\tr4, r0, #2\n"
    "    orrs\tr4, r0\n"
    "    lsls\tr1, r0, #4\n"
    "    orrs\tr4, r1\n"
    "    lsls\tr0, r0, #6\n"
    "    orrs\tr4, r0\n"
    "    ldr\tr0, [sp, #76]\n"
    "    adds\tr0, #180\n"
    "    ldr\tr1, [r0, #0]\n"
    "    ldr\tr3, [r1, #0]\n"
    "    ldrh\tr2, [r0, #12]\n"
    "    ldr\tr0, [sp, #76]\n"
    "    adds\tr0, #184\n"
    "    lsls\tr2, r2, #2\n"
    "    ldr\tr0, [r0, #0]\n"
    "    adds\tr0, r0, r2\n"
    "    ldrh\tr2, [r0, #0]\n"
    "    add\tr0, sp, #20\n"
    "    ldr\tr3, [r3, #16]\n"
    "    bl _call_via_r3\n"
    "    add\tr6, sp, #20\n"
    "    ldr\tr3, [sp, #56]\n"
    "    ldr\tr2, [r5, #0]\n"
    "    ldr\tr0, [sp, #76]\n"
    "    adds\tr0, #144\n"
    "    ldr\tr1, [r0, #4]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Ljp_0802B400\n"
    "    ldrh\tr0, [r5, #12]\n"
    "    ldr\tr1, [sp, #76]\n"
    "    adds\tr1, #156\n"
    "    ldr\tr7, [sp, #96]\n"
    "    str\tr7, [sp, #0]\n"
    "    str\tr6, [sp, #4]\n"
    "    str\tr2, [sp, #8]\n"
    "    str\tr0, [sp, #12]\n"
    "    str\tr1, [sp, #16]\n"
    "    adds\tr0, r3, #0\n"
    "    ldr\tr1, [sp, #92]\n"
    "    ldr\tr2, [sp, #116]\n"
    "    adds\tr3, r4, #0\n"
    "    ldr r4, .Ljp_0802B3FC\n"
    "    bl _call_via_r4\n"
    "    b .Ljp_0802B402\n"
    "    .align 2, 0\n"
    ".Ljp_0802B3FC: .word SubmitWorldSpriteRecords\n"
    ".Ljp_0802B400:\n"
    "    movs\tr0, #0\n"
    ".Ljp_0802B402:\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0802B456\n"
    "    adds\tr0, r5, #0\n"
    "    adds\tr0, #60\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    adds\tr7, r0, #0\n"
    "    cmp\tr1, #0\n"
    "    beq .Ljp_0802B456\n"
    "    mov\tr0, r8\n"
    "    ldr\tr1, [r0, #0]\n"
    "    adds\tr2, r6, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds\tr0, r5, #0\n"
    "    adds\tr0, #61\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0802B438\n"
    "    adds\tr1, r6, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r5, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .Ljp_0802B452\n"
    ".Ljp_0802B438:\n"
    "    adds\tr4, r5, #0\n"
    "    adds\tr4, #62\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_0802B452\n"
    "    adds\tr1, r6, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r5, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r4, #0]\n"
    ".Ljp_0802B452:\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r7, #0]\n"
    ".Ljp_0802B456:\n"
    "    movs\tr1, #0\n"
    "    str\tr1, [sp, #100]\n"
    "    mov\tr2, sp\n"
    "    adds\tr2, #52\n"
    "    str\tr2, [sp, #104]\n"
    "    ldr\tr3, [sp, #76]\n"
    "    adds\tr3, #228\n"
    "    str\tr3, [sp, #108]\n"
    "    ldr\tr5, [sp, #76]\n"
    "    adds\tr5, #216\n"
    "    ldr\tr4, [sp, #76]\n"
    "    adds\tr4, #212\n"
    "    mov\tr8, r4\n"
    "    ldr\tr7, [sp, #76]\n"
    "    adds\tr7, #208\n"
    "    str\tr7, [sp, #112]\n"
    ".Ljp_0802B476:\n"
    "    ldr\tr0, [sp, #80]\n"
    "    movs\tr2, #12\n"
    "    ldrsh\tr1, [r0, r2]\n"
    "    movs\tr3, #14\n"
    "    ldrsh\tr2, [r0, r3]\n"
    "    ldr\tr4, [sp, #112]\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0802B540\n"
    "    movs\tr7, #60\n"
    "    ldrsh\tr0, [r5, r7]\n"
    "    subs\tr0, r0, r1\n"
    "    mov\tr9, r0\n"
    "    movs\tr1, #62\n"
    "    ldrsh\tr0, [r5, r1]\n"
    "    subs\tr4, r0, r2\n"
    "    mov\tr6, r8\n"
    "    ldr\tr1, [r5, #36]\n"
    "    ldr\tr3, [r1, #0]\n"
    "    ldrh\tr2, [r5, #48]\n"
    "    lsls\tr2, r2, #2\n"
    "    ldr\tr0, [r5, #40]\n"
    "    adds\tr0, r0, r2\n"
    "    ldrh\tr2, [r0, #0]\n"
    "    add\tr0, sp, #20\n"
    "    ldr\tr3, [r3, #16]\n"
    "    bl _call_via_r3\n"
    "    add\tr7, sp, #20\n"
    "    ldr\tr3, [sp, #56]\n"
    "    ldr\tr2, [r6, #0]\n"
    "    ldr\tr1, [r5, #4]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Ljp_0802B4E8\n"
    "    ldrh\tr0, [r5, #8]\n"
    "    movs\tr1, #128\n"
    "    lsls\tr1, r1, #8\n"
    "    str\tr1, [sp, #0]\n"
    "    adds\tr1, r7, #0\n"
    "    str\tr1, [sp, #4]\n"
    "    str\tr2, [sp, #8]\n"
    "    str\tr0, [sp, #12]\n"
    "    ldr\tr2, [sp, #108]\n"
    "    str\tr2, [sp, #16]\n"
    "    adds\tr0, r3, #0\n"
    "    mov\tr1, r9\n"
    "    adds\tr2, r4, #0\n"
    "    movs\tr3, #170\n"
    "    ldr r4, .Ljp_0802B4E4\n"
    "    bl _call_via_r4\n"
    "    b .Ljp_0802B4EA\n"
    "    .align 2, 0\n"
    ".Ljp_0802B4E4: .word SubmitWorldSpriteRecords\n"
    ".Ljp_0802B4E8:\n"
    "    movs\tr0, #0\n"
    ".Ljp_0802B4EA:\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0802B540\n"
    "    adds\tr0, r6, #0\n"
    "    adds\tr0, #60\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    mov\tr9, r0\n"
    "    cmp\tr1, #0\n"
    "    beq .Ljp_0802B540\n"
    "    ldr\tr3, [sp, #104]\n"
    "    ldr\tr1, [r3, #0]\n"
    "    adds\tr2, r7, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds\tr0, r6, #0\n"
    "    adds\tr0, #61\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0802B520\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .Ljp_0802B53A\n"
    ".Ljp_0802B520:\n"
    "    adds\tr4, r6, #0\n"
    "    adds\tr4, #62\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_0802B53A\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r4, #0]\n"
    ".Ljp_0802B53A:\n"
    "    movs\tr0, #0\n"
    "    mov\tr4, r9\n"
    "    strb\tr0, [r4, #0]\n"
    ".Ljp_0802B540:\n"
    "    ldr\tr7, [sp, #108]\n"
    "    adds\tr7, #72\n"
    "    str\tr7, [sp, #108]\n"
    "    adds\tr5, #72\n"
    "    movs\tr0, #72\n"
    "    add\tr8, r0\n"
    "    ldr\tr1, [sp, #112]\n"
    "    adds\tr1, #72\n"
    "    str\tr1, [sp, #112]\n"
    "    ldr\tr2, [sp, #100]\n"
    "    adds\tr2, #1\n"
    "    str\tr2, [sp, #100]\n"
    "    cmp\tr2, #5\n"
    "    bls .Ljp_0802B476\n"
    "    ldr\tr0, [sp, #76]\n"
    "    ldr\tr1, [sp, #80]\n"
    "    bl Draw__22EntitySpriteControllerRC17EntityDrawContext\n"
    "    ldr\tr3, [sp, #88]\n"
    "    cmp\tr3, #0\n"
    "    bne .Ljp_0802B576\n"
    "    ldr\tr4, [sp, #76]\n"
    "    ldr r5, .Ljp_0802B5A4\n"
    "    adds\tr0, r4, r5\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0802B666\n"
    ".Ljp_0802B576:\n"
    "    ldr\tr7, [sp, #84]\n"
    "    ldr\tr0, [r7, #56]\n"
    "    bl GetFarmerFatigue\n"
    "    cmp\tr0, #79\n"
    "    bls .Ljp_0802B5AC\n"
    "    mov\tr1, sl\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr2, [r0, #72]\n"
    "    mov\tr0, sl\n"
    "    movs\tr1, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr2, r0, #0\n"
    "    mov\tr3, sl\n"
    "    ldr\tr0, [r3, #0]\n"
    "    ldr r1, .Ljp_0802B5A8\n"
    "    ldr\tr4, [r0, #84]\n"
    "    mov\tr0, sl\n"
    "    movs\tr3, #1\n"
    "    bl _call_via_r4\n"
    "    b .Ljp_0802B606\n"
    ".Ljp_0802B5A4: .word 0x00000281\n"
    ".Ljp_0802B5A8: .word gPortraitArchivePaletteTrailer\n"
    ".Ljp_0802B5AC:\n"
    "    ldr\tr4, [sp, #76]\n"
    "    ldr r5, .Ljp_0802B678\n"
    "    adds\tr0, r4, r5\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0802B606\n"
    "    mov\tr7, sl\n"
    "    ldr\tr0, [r7, #0]\n"
    "    ldr\tr1, [r0, #104]\n"
    "    mov\tr0, sl\n"
    "    bl _call_via_r1\n"
    "    adds\tr4, r0, #0\n"
    "    ldr\tr0, [sp, #84]\n"
    "    ldrh\tr2, [r0, #34]\n"
    "    adds\tr0, #32\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    adds\tr2, r2, r0\n"
    "    ldr\tr5, [r4, #0]\n"
    "    add\tr0, sp, #60\n"
    "    ldr\tr3, [r5, #12]\n"
    "    adds\tr1, r4, #0\n"
    "    bl _call_via_r3\n"
    "    ldr\tr0, [sp, #60]\n"
    "    ldrh\tr2, [r0, #0]\n"
    "    add\tr0, sp, #20\n"
    "    ldr\tr3, [r5, #16]\n"
    "    adds\tr1, r4, #0\n"
    "    bl _call_via_r3\n"
    "    ldr\tr0, [r7, #0]\n"
    "    ldr\tr2, [r0, #72]\n"
    "    mov\tr0, sl\n"
    "    movs\tr1, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr2, r0, #0\n"
    "    ldr\tr0, [r7, #0]\n"
    "    ldr\tr1, [sp, #36]\n"
    "    ldr\tr4, [r0, #84]\n"
    "    mov\tr0, sl\n"
    "    movs\tr3, #1\n"
    "    bl _call_via_r4\n"
    ".Ljp_0802B606:\n"
    "    ldr\tr5, [sp, #84]\n"
    "    adds\tr5, #124\n"
    "    ldrh\tr1, [r5, #0]\n"
    "    ldr r0, .Ljp_0802B67C\n"
    "    cmp\tr1, r0\n"
    "    beq .Ljp_0802B65C\n"
    "    mov\tr1, sl\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr1, [r0, #100]\n"
    "    mov\tr0, sl\n"
    "    bl _call_via_r1\n"
    "    adds\tr4, r0, #0\n"
    "    ldrh\tr2, [r5, #0]\n"
    "    ldr\tr5, [r4, #0]\n"
    "    add\tr0, sp, #68\n"
    "    ldr\tr3, [r5, #12]\n"
    "    adds\tr1, r4, #0\n"
    "    bl _call_via_r3\n"
    "    ldr\tr0, [sp, #68]\n"
    "    ldrh\tr2, [r0, #0]\n"
    "    add\tr0, sp, #20\n"
    "    ldr\tr3, [r5, #16]\n"
    "    adds\tr1, r4, #0\n"
    "    bl _call_via_r3\n"
    "    mov\tr2, sl\n"
    "    ldr\tr0, [r2, #0]\n"
    "    ldr\tr2, [r0, #72]\n"
    "    mov\tr0, sl\n"
    "    movs\tr1, #2\n"
    "    bl _call_via_r2\n"
    "    adds\tr2, r0, #0\n"
    "    mov\tr3, sl\n"
    "    ldr\tr0, [r3, #0]\n"
    "    ldr\tr1, [sp, #36]\n"
    "    ldr\tr4, [r0, #84]\n"
    "    mov\tr0, sl\n"
    "    movs\tr3, #1\n"
    "    bl _call_via_r4\n"
    ".Ljp_0802B65C:\n"
    "    ldr\tr4, [sp, #76]\n"
    "    ldr r5, .Ljp_0802B678\n"
    "    adds\tr1, r4, r5\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r1, #0]\n"
    ".Ljp_0802B666:\n"
    "    add\tsp, #120\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r0}\n"
    "    bx\tr0\n"
    "    .align 2, 0\n"
    ".Ljp_0802B678: .word 0x00000281\n"
    ".Ljp_0802B67C: .word 0x0000FFFF\n"
    "\n"
);

extern "C" PlayerActor * CreateWorldPlayerEntity(GameObject * world, GameStateSaveImage * save)
{
    return new PlayerActor(world, save);
}

PlayerActorBase::PlayerActorBase(GameObject * world, GameStateSaveImage * save)
    : AActorEntity(world, save->farmer.GetLocation(), 2, 0x192)
{
}

FarmingTutorialPlayerBase::FarmingTutorialPlayerBase(FarmingTutorialWorldBase * world)
    : AActorEntity(world, ActorLocation(Location(MAP_NONE, 0, 0), FACING_DOWN), 2, 0)
{
}

FarmingTutorialPlayer::FarmingTutorialPlayer(FarmingTutorialWorldBase * world)
    : FarmingTutorialPlayerBase(world), action(0), show_tool_countdown(0),
      graphic(), action_active(false), held_graphic_id(0),
      skip_action_update(false), holding_item(false)
{
    AEntity::vfunc_10();
}

EntityVisualController * FarmingTutorialPlayer::CreateVisualController()
{
    return new FarmingTutorialPlayerSpriteController(this);
}

asm_unified(
    ".text\n"
);

void FarmingTutorialPlayer::UpdateWhileSuspended(
    EntityUpdateContext const & context)
{
    if (!skip_action_update)
    {
        if (action_active)
        {
            UpdateAction();

            u16 animation = (u16)GetActionAnimation();

            if (anim_id != animation)
                SetAnim(animation);
        }
    }
    else
    {
        skip_action_update = false;
    }

    AActorEntity::UpdateWhileSuspended(context);
}

void FarmingTutorialPlayer::UpdateAction()
{
    switch (action) {
    case 0:
        action_active = false;
        break;
    case 1: {
        graphic.UpdateMotion();
        if (IsAnimationCountdownZero()) {
            action = 0;
            i32 x = GetQ16X() >> 16;
            i32 y = GetQ16Y() >> 16;
            switch (static_cast<i32>(GetFacing())) {
            case FACING_DOWN:
                y += 20;
                break;
            case FACING_UP:
                y -= 20;
                break;
            case FACING_LEFT:
                x -= 20;
                break;
            case FACING_RIGHT:
                x += 20;
                break;
            }
            Location location(GetMap(), x, y);
            // Tutorial entities use the tutorial world's extended operations.
            FarmingTutorialWorldBase * world = static_cast<FarmingTutorialWorldBase *>(game_object);
            world->ShowItemLanding(location, held_graphic_id);
            graphic.visible = 0;
            holding_item = false;
        }
        break;
    }
    case 2:
        if (IsAnimationCountdownZero()) {
            action = 0;
            graphic.visible = 0;
            holding_item = false;
        }
        break;
    case 3:
        if (IsAnimationCountdownZero()) {
            graphic.SetPosition(0, 0, 21 << 16);
            action = 0;
            holding_item = true;
        }
        break;
    case 4:
        if (--show_tool_countdown == 0) {
            action = 0;
            graphic.visible = 0;
        }
        break;
    }
}

u32 FarmingTutorialPlayer::GetActionAnimation() const
{
    u32 animation = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;

    switch (action)
    {
    case 0:
        animation = !holding_item ? ANIMATION_PLAYER_IDLE_EMPTY_HANDED
                                  : ANIMATION_PLAYER_IDLE_HOLDING_ITEM;
        break;
    case 1:
    case 2:
        animation = ANIMATION_PLAYER_PUT_AWAY_PRESENTED_ITEM;
        break;
    case 3:
        animation = ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM;
        break;
    case 4:
        animation = ANIMATION_PLAYER_RAISE_ARMS;
        break;
    }

    return animation;
}

void FarmingTutorialPlayer::ShowHoldingTool(MaryItemToolId tool_id)
{
    FarmingTutorialHeldGraphic & held = graphic;
    held.visible = 1;
    held.shadow_visible = 0;
    held.SetPosition(-(8 << 16), 0, 17 << 16);
    FarmingTutorialPlayerSpriteController * controller =
        static_cast<FarmingTutorialPlayerSpriteController *>(unk_10.Get());
    if (controller != 0) {
        Tool tool(tool_id);
        u16 index = tool.GetIconId();
        controller->resource_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), index);
        controller->resource_index = index;
    }
    action = 4;
    show_tool_countdown = 20;
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

void FarmingTutorialPlayer::BeginHoldingGraphic(u16 resource_index, bool alternate_archive)
{
    held_graphic_id = resource_index;
    {
        FarmingTutorialHeldGraphic & held = graphic;
        held.visible = 1;
        held.shadow_visible = 0;
        held.SetPosition(0, 0, 21 << 16);
    }
    FarmingTutorialPlayerSpriteController * controller =
        static_cast<FarmingTutorialPlayerSpriteController *>(unk_10.Get());
    if (controller != 0) {
        if (!alternate_archive)
            controller->resource_sprite.SetResource(
                controller->entity->GetGameObject()->GetObjectIconArchive(), resource_index);
        else
            controller->resource_sprite.SetResource(
                controller->entity->GetGameObject()->GetActorAnimationArchive(), resource_index);
    }
    action = 3;
    switch (static_cast<i32>(GetFacing())) {
    case FACING_LEFT:
        graphic.SetPosition(-(10 << 16), 0, 12 << 16);
        break;
    case FACING_RIGHT:
        graphic.SetPosition(10 << 16, 0, 12 << 16);
        break;
    case FACING_UP:
        graphic.SetPosition(0, -(10 << 16), 12 << 16);
        break;
    case FACING_DOWN:
        graphic.SetPosition(0, 10 << 16, 12 << 16);
        break;
    }
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

void FarmingTutorialPlayer::ThrowHeldItem()
{
    switch (static_cast<i32>(GetFacing())) {
    case FACING_LEFT:
        graphic.SetVelocity(-0x1AAAA, 0, 0);
        break;
    case FACING_RIGHT:
        graphic.SetVelocity(0x1AAAA, 0, 0);
        break;
    case FACING_UP:
        graphic.SetVelocity(0, -0x1AAAA, 0);
        break;
    case FACING_DOWN:
        graphic.SetVelocity(0, 0x1AAAA, 0);
        break;
    }
    action = 1;
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

void FarmingTutorialPlayer::UseHeldItem()
{
    action = 2;
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

FarmingTutorialPlayerSpriteController::FarmingTutorialPlayerSpriteController(AActorEntity * entity)
    : EntitySpriteController(entity, 6, gFarmingTutorialPlayerSpritePaletteKinds,
          3, ENTITY_AUX_RENDER_DEFAULT, 0, 0, true),
      resource_sprite(entity->game_object->GetObjectIconArchive(), 0, entity->GetGameObject(),
          2, 1, false),
      resource_index(0xFFFF)
{
}

void FarmingTutorialPlayerSpriteController::Update()
{
    EntitySpriteController::Update();
    FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(entity);
    if (player->graphic.IsVisible()) {
        if (resource_sprite.first_frame_pending == 0) {
            IndexedResourceUpdateResult result = UpdateIndexedResourceHandle(&resource_sprite.handle);
            if (result.flags.group_changed)
                resource_sprite.tiles_pending_upload = 1;
        } else {
            resource_sprite.first_frame_pending = 0;
        }
    }
}

asm_unified(
    "    thumb_func_start Draw__37FarmingTutorialPlayerSpriteControllerRC17EntityDrawContext\n"
    "Draw__37FarmingTutorialPlayerSpriteControllerRC17EntityDrawContext: @ 0x0802BFE4\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x6c\n"
    "    adds r6, r0, #0\n"
    "    mov r8, r1\n"
    "    ldr r4, [r6]\n"
    "    ldrh r0, [r4, #4]\n"
    "    str r0, [sp, #0x44]\n"
    "    ldr r1, [r4]\n"
    "    mov sb, r1\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x44\n"
    "    ldrb r0, [r0]\n"
    "    str r0, [sp, #0x48]\n"
    "    ldr r2, [r4, #8]\n"
    "    str r2, [sp, #0x68]\n"
    "    asrs r1, r2, #0x10\n"
    "    ldr r0, [r4, #0xc]\n"
    "    str r0, [sp, #0x4c]\n"
    "    asrs r2, r0, #0x10\n"
    "    add r5, sp, #0x34\n"
    "    mov r3, r8\n"
    "    ldr r0, [r3]\n"
    "    ldr r3, [r3, #8]\n"
    "    str r0, [sp, #0x34]\n"
    "    str r3, [r5, #4]\n"
    "    ldr r0, [sp, #0x44]\n"
    "    bl GetActorSpritePriorityMode\n"
    "    str r0, [sp, #0x50]\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x8b\n"
    "    add r7, sp, #0x50\n"
    "    ldrb r7, [r7]\n"
    "    strb r7, [r0]\n"
    "    adds r4, #0x38\n"
    "    mov sl, r4\n"
    "    movs r1, #0\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #1\n"
    "    bne .L0802C03E\n"
    "    movs r1, #1\n"
    ".L0802C03E:\n"
    "    cmp r1, #0\n"
    "    bne .L0802C044\n"
    "    b .L0802C18C\n"
    ".L0802C044:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #4]\n"
    "    ldr r2, [sp, #0x68]\n"
    "    adds r0, r2, r0\n"
    "    asrs r0, r0, #0x10\n"
    "    mov r3, r8\n"
    "    movs r7, #0xc\n"
    "    ldrsh r1, [r3, r7]\n"
    "    subs r0, r0, r1\n"
    "    str r0, [sp, #0x54]\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #8]\n"
    "    ldr r2, [sp, #0x4c]\n"
    "    adds r4, r2, r0\n"
    "    asrs r1, r4, #0x10\n"
    "    movs r7, #0xe\n"
    "    ldrsh r0, [r3, r7]\n"
    "    subs r7, r1, r0\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #8\n"
    "    subs r0, r0, r1\n"
    "    str r0, [sp, #0x58]\n"
    "    movs r1, #0\n"
    "    mov r2, sl\n"
    "    ldrb r0, [r2, #1]\n"
    "    cmp r0, #1\n"
    "    bne .L0802C07C\n"
    "    movs r1, #1\n"
    ".L0802C07C:\n"
    "    cmp r1, #0\n"
    "    beq .L0802C09C\n"
    "    mov r3, sb\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0, #0x58]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    mov r2, r8\n"
    "    ldr r1, [r2, #8]\n"
    "    movs r2, #0\n"
    "    str r2, [sp]\n"
    "    ldr r2, [sp, #0x54]\n"
    "    adds r3, r7, #0\n"
    "    bl Draw__C22EntityAuxiliarySpritesP21WorldSpriteDrawBufferiiUi\n"
    ".L0802C09C:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x14]\n"
    "    subs r0, r4, r0\n"
    "    asrs r0, r0, #0x10\n"
    "    mov r7, r8\n"
    "    movs r2, #0xe\n"
    "    ldrsh r1, [r7, r2]\n"
    "    subs r0, r0, r1\n"
    "    str r0, [sp, #0x5c]\n"
    "    ldr r3, [sp, #0x44]\n"
    "    cmp r3, #8\n"
    "    bgt .L0802C0C0\n"
    "    movs r0, #1\n"
    "    ldr r7, [sp, #0x50]\n"
    "    cmp r7, #1\n"
    "    beq .L0802C0C2\n"
    "    movs r0, #2\n"
    "    b .L0802C0C2\n"
    ".L0802C0C0:\n"
    "    movs r0, #1\n"
    ".L0802C0C2:\n"
    "    adds r5, r6, #0\n"
    "    adds r5, #0x8c\n"
    "    mov r1, sp\n"
    "    adds r1, #0x34\n"
    "    str r1, [sp, #0x60]\n"
    "    lsls r4, r0, #2\n"
    "    orrs r4, r0\n"
    "    lsls r1, r0, #4\n"
    "    orrs r4, r1\n"
    "    lsls r0, r0, #6\n"
    "    orrs r4, r0\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0xb4\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    adds r0, #4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x14\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    add r7, sp, #0x14\n"
    "    ldr r2, [sp, #0x60]\n"
    "    ldr r2, [r2, #4]\n"
    "    mov ip, r2\n"
    "    ldr r2, [r5]\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x90\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .L0802C134\n"
    "    ldrh r0, [r5, #0xc]\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x9c\n"
    "    ldr r3, [sp, #0x58]\n"
    "    str r3, [sp]\n"
    "    adds r3, r7, #0\n"
    "    str r3, [sp, #4]\n"
    "    str r2, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    str r1, [sp, #0x10]\n"
    "    mov r0, ip\n"
    "    ldr r1, [sp, #0x54]\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    adds r3, r4, #0\n"
    "    ldr r4, .L0802C130 @ =SubmitWorldSpriteRecords\n"
    "    bl _call_via_r4\n"
    "    b .L0802C136\n"
    "    .align 2, 0\n"
    ".L0802C130: .word SubmitWorldSpriteRecords\n"
    ".L0802C134:\n"
    "    movs r0, #0\n"
    ".L0802C136:\n"
    "    cmp r0, #0\n"
    "    beq .L0802C18C\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r1, [r0]\n"
    "    str r0, [sp, #0x64]\n"
    "    cmp r1, #0\n"
    "    beq .L0802C18C\n"
    "    ldr r0, [sp, #0x60]\n"
    "    ldr r1, [r0]\n"
    "    adds r2, r7, #0\n"
    "    adds r2, #8\n"
    "    adds r0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x3d\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .L0802C16C\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .L0802C186\n"
    ".L0802C16C:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x3e\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .L0802C186\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x10\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    ".L0802C186:\n"
    "    movs r0, #0\n"
    "    ldr r1, [sp, #0x64]\n"
    "    strb r0, [r1]\n"
    ".L0802C18C:\n"
    "    adds r0, r6, #0\n"
    "    mov r1, r8\n"
    "    bl Draw__22EntitySpriteControllerRC17EntityDrawContext\n"
    "    ldr r2, [sp, #0x48]\n"
    "    cmp r2, #0\n"
    "    beq .L0802C1FC\n"
    "    movs r1, #0\n"
    "    mov r3, sl\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #1\n"
    "    bne .L0802C1A6\n"
    "    movs r1, #1\n"
    ".L0802C1A6:\n"
    "    cmp r1, #0\n"
    "    bne .L0802C1FC\n"
    "    adds r5, r6, #0\n"
    "    adds r5, #0xcc\n"
    "    ldrh r1, [r5]\n"
    "    ldr r0, .L0802C20C @ =0x0000FFFF\n"
    "    cmp r1, r0\n"
    "    beq .L0802C1FC\n"
    "    mov r7, sb\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0, #0x64]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    adds r4, r0, #0\n"
    "    ldrh r2, [r5]\n"
    "    ldr r5, [r4]\n"
    "    add r0, sp, #0x3c\n"
    "    ldr r3, [r5, #0xc]\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x14\n"
    "    ldr r3, [r5, #0x10]\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [r7]\n"
    "    ldr r2, [r0, #0x48]\n"
    "    mov r0, sb\n"
    "    movs r1, #2\n"
    "    bl _call_via_r2\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [sp, #0x24]\n"
    "    ldr r4, [r0, #0x54]\n"
    "    mov r0, sb\n"
    "    movs r3, #1\n"
    "    bl _call_via_r4\n"
    ".L0802C1FC:\n"
    "    add sp, #0x6c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".L0802C20C: .word 0x0000FFFF\n"
);

extern "C" FarmingTutorialPlayer * CreateFarmingTutorialPlayer(FarmingTutorialWorldBase * world)
{
    return new FarmingTutorialPlayer(world);
}

void FarmingTutorialPlayerSpriteController::SetItemResourceAndIndex(u32 index)
{
    resource_sprite.SetResource(entity->GetGameObject()->GetObjectIconArchive(), index);
    resource_index = index;
}

void FarmingTutorialPlayerSpriteController::SetActorResource(u32 index)
{
    resource_sprite.SetResource(entity->GetGameObject()->GetActorAnimationArchive(), index);
}

void FarmingTutorialPlayerSpriteController::SetItemResource(u32 index)
{
    resource_sprite.SetResource(entity->GetGameObject()->GetObjectIconArchive(), index);
}

bool FarmingTutorialPlayer::IsActionActive() const
{
    return action_active;
}

extern "C" void PlayerActorConstructionHook(PlayerActor * self)
{
}


static inline u8 IsAnimalEntitySlot(u32 entity_id)
{
    return entity_id - ENTITY_FARM_DOG <= ENTITY_BARN_ANIMAL_SLOT_16 - ENTITY_FARM_DOG;
}

static inline void SelectAndPauseToolTarget(PlayerActor & player, AnimalInteractionPredicate predicate)
{
    player.SelectNearestAnimal(predicate);
    u32 entity_id = player.selected_animal_entity_id;
    AnimalActor * target = IsAnimalEntitySlot(entity_id)
        ? static_cast<AnimalActor *>(player.GetGameObject()->GetEntity(entity_id))
        : nullptr;
    if (target != nullptr)
        target->PauseMovement(60);
}

extern "C" void ExecuteSelectedPlayerTool(PlayerActor * player)
{
    player->action_state = 9;
    MaryStaminaDelta stamina_delta = 0;

    switch (player->tool_action_kind) {
    case PLAYER_TOOL_ACTION_FISHING_ROD: {
        player->SetHeldGraphic(162, 1);
        PlayerHeldGraphic & graphic = player->held_graphic;
        graphic.SetPosition(0, 0, 16 << 16);
        const i32 cast_speed = 0x1B6DB;
        const i32 rise_speed = 0x28000;
        switch (static_cast<i32>(player->GetFacing())) {
        case FACING_LEFT:
            graphic.SetVelocity(-cast_speed, 0, rise_speed);
            break;
        case FACING_RIGHT:
            graphic.SetVelocity(cast_speed, 0, rise_speed);
            break;
        case FACING_UP:
            graphic.SetVelocity(0, -cast_speed, rise_speed);
            break;
        case FACING_DOWN:
            graphic.SetVelocity(0, cast_speed, rise_speed);
            break;
        }
    }
    // Casting also uses the charge table to select the animation and sound.
    case PLAYER_TOOL_ACTION_SICKLE:
    case PLAYER_TOOL_ACTION_AXE:
    case PLAYER_TOOL_ACTION_HOE:
    case PLAYER_TOOL_ACTION_HAMMER:
        player->tool_action_animation =
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].animation;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].sound);
        if (!player->IsSelectedToolCursed())
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].stamina_delta;
        else
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind]
                    [player->tool_charge_level].cursed_stamina_delta;
        break;

    case PLAYER_TOOL_ACTION_WATERING_CAN:
        player->tool_action_animation =
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].animation;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].sound);
        if (!player->IsSelectedToolCursed())
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].stamina_delta;
        else
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind]
                    [player->tool_charge_level].cursed_stamina_delta;
        break;

    case PLAYER_TOOL_ACTION_COW_POTION:
        player->tool_action_animation = ANIMATION_PLAYER_USE_COW_MIRACLE_POTION;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_HEAL_OR_PURIFY);
        SelectAndPauseToolTarget(*player, gCowMiraclePotionPredicate);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_SHEEP_POTION:
        player->tool_action_animation = ANIMATION_PLAYER_USE_SHEEP_MIRACLE_POTION;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_HEAL_OR_PURIFY);
        SelectAndPauseToolTarget(*player, gSheepMiraclePotionPredicate);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_SEEDS:
        player->tool_action_animation = ANIMATION_PLAYER_SOW_SEEDS;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_SOW_SEEDS);
        stamina_delta = -2;
        break;
    case PLAYER_TOOL_ACTION_BRUSH:
        player->tool_action_animation = ANIMATION_PLAYER_BRUSH_LIVESTOCK;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_BRUSH_LIVESTOCK);
        SelectAndPauseToolTarget(*player, gAnimalBrushPredicate);
        stamina_delta = -2;
        break;
    case PLAYER_TOOL_ACTION_MILKER:
        player->tool_action_animation = ANIMATION_PLAYER_USE_MILKER;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_MILK_COW);
        SelectAndPauseToolTarget(*player, gAnimalMilkPredicate);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_CLIPPERS:
        player->tool_action_animation = ANIMATION_PLAYER_USE_CLIPPERS;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_SHEAR_SHEEP);
        SelectAndPauseToolTarget(*player, gAnimalShearPredicate);
        stamina_delta = -8;
        break;
    case PLAYER_TOOL_ACTION_BELL:
        player->tool_action_animation = ANIMATION_ID_0422;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SEQUENCE_158);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_MEDICINE:
        player->tool_action_animation = ANIMATION_PLAYER_USE_ANIMAL_MEDICINE;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_HEAL_OR_PURIFY);
        SelectAndPauseToolTarget(*player, gAnimalMedicinePredicate);
        stamina_delta = -4;
        break;
    }

    player->ChangeStaminaAndFatigue(stamina_delta, player->GetToolFatiguePenalty());
}

void PlayerActor::BeginToolUse()
{
    action_state = 0x0A;
    action_timer = 20;
    ShowSelectedToolGraphic();
    FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_STAR_SPARKLE);
    Farmer & owner = *farmer;
    Tool tool = owner.GetUpgradedTool(owner.held_tool.GetTool());
    if (tool.GetId() == ITEM_TOOL_TELEPORT_STONE)
        ChangeStaminaAndFatigue(-2, GetToolFatiguePenalty());
    else
        ChangeStaminaAndFatigue(0, GetToolFatiguePenalty());
}

void PlayerActor::AdvanceToolCharge()
{
    if (tool_charge_count != 0 && tool_charge_level < tool_charge_count - 1) {
        ++tool_charge_frames;
        if (tool_charge_frames == 20) {
            tool_charge_frames = 0;
            ++tool_charge_level;
            if (tool_charge_level == 5)
                FindActorSoundPlayer(GetGameWorld(*this)->GetSongPlayerPool())->Start(AUDIO_SFX_ATTENTION_CHIME);
        }
    }
}

asm_unified(
    "    .align 2, 0\n"
);

void PlayerActor::InitializeToolCharge()
{
    tool_charge_level = 0;
    tool_charge_frames = 0;
    if (farmer->held_tool.IsEmpty()) {
        tool_action_kind = PLAYER_TOOL_ACTION_NONE;
        return;
    }
    switch (farmer->GetUpgradedTool(farmer->held_tool.GetTool()).GetId()) {
    case ITEM_TOOL_SICKLE_IRON:
    case ITEM_TOOL_SICKLE_COPPER:
    case ITEM_TOOL_SICKLE_SILVER:
    case ITEM_TOOL_SICKLE_GOLD:
    case ITEM_TOOL_SICKLE_MYSTRILE:
    case ITEM_TOOL_SICKLE_CURSED:
    case ITEM_TOOL_SICKLE_BLESSED:
    case ITEM_TOOL_SICKLE_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_SICKLE;
        break;
    case ITEM_TOOL_HOE_IRON:
    case ITEM_TOOL_HOE_COPPER:
    case ITEM_TOOL_HOE_SILVER:
    case ITEM_TOOL_HOE_GOLD:
    case ITEM_TOOL_HOE_MYSTRILE:
    case ITEM_TOOL_HOE_CURSED:
    case ITEM_TOOL_HOE_BLESSED:
    case ITEM_TOOL_HOE_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_HOE;
        break;
    case ITEM_TOOL_AXE_IRON:
    case ITEM_TOOL_AXE_COPPER:
    case ITEM_TOOL_AXE_SILVER:
    case ITEM_TOOL_AXE_GOLD:
    case ITEM_TOOL_AXE_MYSTRILE:
    case ITEM_TOOL_AXE_CURSED:
    case ITEM_TOOL_AXE_BLESSED:
    case ITEM_TOOL_AXE_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_AXE;
        break;
    case ITEM_TOOL_HAMMER_IRON:
    case ITEM_TOOL_HAMMER_COPPER:
    case ITEM_TOOL_HAMMER_SILVER:
    case ITEM_TOOL_HAMMER_GOLD:
    case ITEM_TOOL_HAMMER_MYSTRILE:
    case ITEM_TOOL_HAMMER_CURSED:
    case ITEM_TOOL_HAMMER_BLESSED:
    case ITEM_TOOL_HAMMER_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_HAMMER;
        break;
    case ITEM_TOOL_WATERING_CAN_IRON:
    case ITEM_TOOL_WATERING_CAN_COPPER:
    case ITEM_TOOL_WATERING_CAN_SILVER:
    case ITEM_TOOL_WATERING_CAN_GOLD:
    case ITEM_TOOL_WATERING_CAN_MYSTRILE:
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_WATERING_CAN_BLESSED:
    case ITEM_TOOL_WATERING_CAN_MYTHIC:
    {
        i32 x = GetQ16X() >> 16;
        i32 y = GetQ16Y() >> 16;
        fu8 direction = facing;
        switch (direction) {
        case FACING_UP:
            y -= 16;
            break;
        case FACING_DOWN:
            y += 16;
            break;
        case FACING_LEFT:
            x -= 16;
            break;
        case FACING_RIGHT:
            x += 16;
            break;
        }
        u32 map = location_map;
        GameObject * world = GetGameWorld(*this);
        MapTerrainView const & terrain = world->GetMapTerrain(map);
        FieldRenderTileAttributes const * tile = GetTerrainTile(terrain, x >> 3, y >> 3);
        if (tile != nullptr && tile->fields.water) {
            action_state = 0x1B;
            tool_action_kind = PLAYER_TOOL_ACTION_NONE;
            ChangeStaminaAndFatigue(-2, GetToolFatiguePenalty());
            FindActorSoundPlayer(world->GetSongPlayerPool())->Start(AUDIO_SFX_WATER_SPLASH);
            return;
        }
        if (func_0800E94C(*farmer) != 0) {
            tool_action_kind = PLAYER_TOOL_ACTION_WATERING_CAN;
        } else {
            tool_action_kind = PLAYER_TOOL_ACTION_NONE;
            return;
        }
        break;
    }
    case ITEM_TOOL_FISHING_ROD_IRON:
    case ITEM_TOOL_FISHING_ROD_COPPER:
    case ITEM_TOOL_FISHING_ROD_SILVER:
    case ITEM_TOOL_FISHING_ROD_GOLD:
    case ITEM_TOOL_FISHING_ROD_MYSTRILE:
    case ITEM_TOOL_FISHING_ROD_CURSED:
    case ITEM_TOOL_FISHING_ROD_BLESSED:
    case ITEM_TOOL_FISHING_ROD_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_FISHING_ROD;
        break;
    case ITEM_TOOL_MIRACLE_POTION_COW:
        tool_action_kind = PLAYER_TOOL_ACTION_COW_POTION;
        break;
    case ITEM_TOOL_MIRACLE_POTION_SHEEP:
        tool_action_kind = PLAYER_TOOL_ACTION_SHEEP_POTION;
        break;
    case ITEM_TOOL_SEEDS_TURNIP:
    case ITEM_TOOL_SEEDS_POTATO:
    case ITEM_TOOL_SEEDS_CUCUMBER:
    case ITEM_TOOL_SEEDS_STRAWBERRY:
    case ITEM_TOOL_SEEDS_CABBAGE:
    case ITEM_TOOL_SEEDS_TOMATO:
    case ITEM_TOOL_SEEDS_CORN:
    case ITEM_TOOL_SEEDS_ONION:
    case ITEM_TOOL_SEEDS_PUMPKIN:
    case ITEM_TOOL_SEEDS_PINEAPPLE:
    case ITEM_TOOL_SEEDS_EGGPLANT:
    case ITEM_TOOL_SEEDS_CARROT:
    case ITEM_TOOL_SEEDS_SWEET_POTATO:
    case ITEM_TOOL_SEEDS_SPINACH:
    case ITEM_TOOL_SEEDS_GREEN_PEPPER:
    case ITEM_TOOL_SEEDS_GRASS:
    case ITEM_TOOL_SEEDS_MOON_DROP:
    case ITEM_TOOL_SEEDS_PINK_CAT:
    case ITEM_TOOL_SEEDS_MAGIC:
    case ITEM_TOOL_SEEDS_TOY_FLOWER:
        tool_action_kind = PLAYER_TOOL_ACTION_SEEDS;
        break;
    case ITEM_TOOL_BRUSH:
        tool_action_kind = PLAYER_TOOL_ACTION_BRUSH;
        break;
    case ITEM_TOOL_MILKER:
        tool_action_kind = PLAYER_TOOL_ACTION_MILKER;
        break;
    case ITEM_TOOL_CLIPPER_OR_CLIPPERS:
        tool_action_kind = PLAYER_TOOL_ACTION_CLIPPERS;
        break;
    case ITEM_TOOL_BELL:
        tool_action_kind = PLAYER_TOOL_ACTION_BELL;
        break;
    case ITEM_TOOL_ANIMAL_MEDICINE:
        tool_action_kind = PLAYER_TOOL_ACTION_MEDICINE;
        break;
    case ITEM_TOOL_BLUE_FEATHER:
    case ITEM_TOOL_PEDOMETER:
    case ITEM_TOOL_TELEPORT_STONE:
    case ITEM_TOOL_GEM_GODDESS:
    case ITEM_TOOL_GEM_KAPPA:
    case ITEM_TOOL_GEM_TRUTH:
        tool_action_kind = PLAYER_TOOL_ACTION_SPECIAL;
        break;
    default:
        tool_action_kind = PLAYER_TOOL_ACTION_NONE;
        break;
    }
    switch (farmer->GetUpgradedTool(farmer->held_tool.GetTool()).GetId()) {
    case ITEM_TOOL_SICKLE_IRON:
    case ITEM_TOOL_HOE_IRON:
    case ITEM_TOOL_AXE_IRON:
    case ITEM_TOOL_HAMMER_IRON:
    case ITEM_TOOL_WATERING_CAN_IRON:
    case ITEM_TOOL_FISHING_ROD_IRON:
        tool_charge_count = 1;
        break;
    case ITEM_TOOL_SICKLE_COPPER:
    case ITEM_TOOL_HOE_COPPER:
    case ITEM_TOOL_AXE_COPPER:
    case ITEM_TOOL_HAMMER_COPPER:
    case ITEM_TOOL_WATERING_CAN_COPPER:
    case ITEM_TOOL_FISHING_ROD_COPPER:
        tool_charge_count = 2;
        break;
    case ITEM_TOOL_SICKLE_SILVER:
    case ITEM_TOOL_HOE_SILVER:
    case ITEM_TOOL_AXE_SILVER:
    case ITEM_TOOL_HAMMER_SILVER:
    case ITEM_TOOL_WATERING_CAN_SILVER:
    case ITEM_TOOL_FISHING_ROD_SILVER:
        tool_charge_count = 3;
        break;
    case ITEM_TOOL_SICKLE_GOLD:
    case ITEM_TOOL_HOE_GOLD:
    case ITEM_TOOL_AXE_GOLD:
    case ITEM_TOOL_HAMMER_GOLD:
    case ITEM_TOOL_WATERING_CAN_GOLD:
    case ITEM_TOOL_FISHING_ROD_GOLD:
        tool_charge_count = 4;
        break;
    case ITEM_TOOL_SICKLE_MYSTRILE:
    case ITEM_TOOL_HOE_MYSTRILE:
    case ITEM_TOOL_AXE_MYSTRILE:
    case ITEM_TOOL_HAMMER_MYSTRILE:
    case ITEM_TOOL_WATERING_CAN_MYSTRILE:
    case ITEM_TOOL_FISHING_ROD_MYSTRILE:
        tool_charge_count = 5;
        break;
    case ITEM_TOOL_SICKLE_CURSED:
    case ITEM_TOOL_SICKLE_BLESSED:
    case ITEM_TOOL_HOE_CURSED:
    case ITEM_TOOL_HOE_BLESSED:
    case ITEM_TOOL_AXE_CURSED:
    case ITEM_TOOL_AXE_BLESSED:
    case ITEM_TOOL_HAMMER_CURSED:
    case ITEM_TOOL_HAMMER_BLESSED:
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_WATERING_CAN_BLESSED:
    case ITEM_TOOL_FISHING_ROD_CURSED:
    case ITEM_TOOL_FISHING_ROD_BLESSED:
        tool_charge_count = 6;
        break;
    case ITEM_TOOL_SICKLE_MYTHIC:
    case ITEM_TOOL_HOE_MYTHIC:
    case ITEM_TOOL_AXE_MYTHIC:
    case ITEM_TOOL_HAMMER_MYTHIC:
    case ITEM_TOOL_WATERING_CAN_MYTHIC:
    case ITEM_TOOL_FISHING_ROD_MYTHIC:
        tool_charge_count = 7;
        break;
    default:
        tool_charge_count = 0;
        break;
    }
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start UpdatePlayerMovementAndCollision\n"
    "UpdatePlayerMovementAndCollision:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x80\n"
    "    adds r7, r0, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xb3\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802CBB6\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802CBA8\n"
    "    movs r4, #0x2b\n"
    ".Ljp_0802CB84:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0802CBA0\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x40]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    ".Ljp_0802CBA0:\n"
    "    adds r4, #1\n"
    "    cmp r4, #0x45\n"
    "    bls .Ljp_0802CB84\n"
    "    b .Ljp_0802CBC4\n"
    ".Ljp_0802CBA8:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xb4\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0x59\n"
    "    bhi .Ljp_0802CBC4\n"
    "    adds r0, #1\n"
    "    b .Ljp_0802CBC2\n"
    ".Ljp_0802CBB6:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xb4\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802CBC4\n"
    "    subs r0, #1\n"
    ".Ljp_0802CBC2:\n"
    "    strb r0, [r1]\n"
    ".Ljp_0802CBC4:\n"
    "    ldr r0, [r7]\n"
    "    str r0, [sp, #0x54]\n"
    "    ldrh r1, [r7, #4]\n"
    "    str r1, [sp, #0x58]\n"
    "    ldr r0, [r7, #0x18]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802CBDA\n"
    "    ldr r1, [r7, #0x1c]\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_0802CBDA\n"
    "    b .Ljp_0802CD7E\n"
    ".Ljp_0802CBDA:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0x2c\n"
    "    bne .Ljp_0802CBE6\n"
    "    b .Ljp_0802CD7E\n"
    ".Ljp_0802CBE6:\n"
    "    cmp r0, #0x35\n"
    "    bne .Ljp_0802CBEC\n"
    "    b .Ljp_0802CD7E\n"
    ".Ljp_0802CBEC:\n"
    "    ldr r1, [r7, #0x14]\n"
    "    add r0, sp, #0xc\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r7, #0\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [sp, #0xc]\n"
    "    ldr r1, [sp, #0x10]\n"
    "    str r0, [sp, #0x14]\n"
    "    str r1, [sp, #0x18]\n"
    "    add r2, sp, #0x14\n"
    "    mov sb, r2\n"
    "    ldr r0, [r7, #0x14]\n"
    "    ldr r1, [r0, #0x40]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    str r0, [sp, #0x5c]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    str r0, [sp, #0x60]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xb4\n"
    "    ldrb r0, [r0]\n"
    "    str r0, [sp, #0x64]\n"
    "    movs r4, #0x1a\n"
    "    ldrsh r3, [r7, r4]\n"
    "    movs r5, #0x1e\n"
    "    ldrsh r4, [r7, r5]\n"
    "    mov r6, sb\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r6, r1]\n"
    "    movs r5, #2\n"
    "    ldrsh r2, [r6, r5]\n"
    "    movs r1, #4\n"
    "    ldrsh r5, [r6, r1]\n"
    "    movs r1, #6\n"
    "    ldrsh r6, [r6, r1]\n"
    "    mov r8, r6\n"
    "    add r1, sp, #0x1c\n"
    "    adds r0, r3, r0\n"
    "    strh r0, [r1]\n"
    "    adds r2, r4, r2\n"
    "    strh r2, [r1, #2]\n"
    "    adds r3, r3, r5\n"
    "    strh r3, [r1, #4]\n"
    "    add r4, r8\n"
    "    strh r4, [r1, #6]\n"
    "    ldr r0, [sp, #0x1c]\n"
    "    ldr r1, [sp, #0x20]\n"
    "    str r0, [sp, #0x24]\n"
    "    str r1, [sp, #0x28]\n"
    "    add r2, sp, #0x24\n"
    "    mov sl, r2\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3e\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #2\n"
    "    beq .Ljp_0802CC7C\n"
    "    movs r3, #0x3c\n"
    "    str r3, [sp, #0x68]\n"
    "    ldr r4, .Ljp_0802CC78 @ =gPlayerCollisionEntitySlots\n"
    "    str r4, [sp, #0x6c]\n"
    "    b .Ljp_0802CC84\n"
    "    .align 2, 0\n"
    ".Ljp_0802CC78: .word gPlayerCollisionEntitySlots\n"
    ".Ljp_0802CC7C:\n"
    "    movs r5, #0x15\n"
    "    str r5, [sp, #0x68]\n"
    "    ldr r6, .Ljp_0802CDA4 @ =gRunningPlayerCollisionEntitySlots\n"
    "    str r6, [sp, #0x6c]\n"
    ".Ljp_0802CC84:\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x70]\n"
    "    ldr r1, [sp, #0x68]\n"
    "    cmp r0, r1\n"
    "    bhs .Ljp_0802CD7E\n"
    "    add r2, sp, #0x34\n"
    "    mov r8, r2\n"
    ".Ljp_0802CC92:\n"
    "    ldr r3, [sp, #0x70]\n"
    "    lsls r0, r3, #2\n"
    "    ldr r4, [sp, #0x6c]\n"
    "    adds r0, r0, r4\n"
    "    ldr r0, [r0]\n"
    "    str r0, [sp, #0x74]\n"
    "    ldr r5, [sp, #0x54]\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x74]\n"
    "    bl _call_via_r2\n"
    "    adds r3, r0, #0\n"
    "    str r3, [sp, #0x78]\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_0802CD72\n"
    "    ldrh r0, [r3, #4]\n"
    "    ldr r6, [sp, #0x58]\n"
    "    cmp r0, r6\n"
    "    bne .Ljp_0802CD72\n"
    "    ldr r1, [r3, #0x14]\n"
    "    add r0, sp, #0x2c\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [sp, #0x2c]\n"
    "    ldr r1, [sp, #0x30]\n"
    "    str r0, [sp, #0x34]\n"
    "    str r1, [sp, #0x38]\n"
    "    mov r0, r8\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r0, r1]\n"
    "    mov ip, r0\n"
    "    mov r2, sb\n"
    "    movs r3, #4\n"
    "    ldrsh r1, [r2, r3]\n"
    "    subs r1, r0, r1\n"
    "    movs r4, #0\n"
    "    ldrsh r0, [r2, r4]\n"
    "    mov r5, r8\n"
    "    movs r6, #4\n"
    "    ldrsh r4, [r5, r6]\n"
    "    subs r0, r0, r4\n"
    "    ands r1, r0\n"
    "    movs r2, #2\n"
    "    ldrsh r0, [r5, r2]\n"
    "    str r0, [sp, #0x7c]\n"
    "    mov r3, sb\n"
    "    movs r5, #6\n"
    "    ldrsh r0, [r3, r5]\n"
    "    ldr r6, [sp, #0x7c]\n"
    "    subs r0, r6, r0\n"
    "    ands r1, r0\n"
    "    movs r2, #2\n"
    "    ldrsh r0, [r3, r2]\n"
    "    mov r5, r8\n"
    "    movs r6, #6\n"
    "    ldrsh r3, [r5, r6]\n"
    "    subs r0, r0, r3\n"
    "    ands r1, r0\n"
    "    lsrs r2, r1, #0x1f\n"
    "    cmp r2, #0\n"
    "    bne .Ljp_0802CD72\n"
    "    mov r0, sl\n"
    "    movs r5, #4\n"
    "    ldrsh r1, [r0, r5]\n"
    "    mov r6, ip\n"
    "    subs r1, r6, r1\n"
    "    movs r5, #0\n"
    "    ldrsh r0, [r0, r5]\n"
    "    subs r0, r0, r4\n"
    "    ands r1, r0\n"
    "    mov r6, sl\n"
    "    movs r4, #6\n"
    "    ldrsh r0, [r6, r4]\n"
    "    ldr r5, [sp, #0x7c]\n"
    "    subs r0, r5, r0\n"
    "    ands r1, r0\n"
    "    movs r4, #2\n"
    "    ldrsh r0, [r6, r4]\n"
    "    subs r0, r0, r3\n"
    "    ands r1, r0\n"
    "    cmp r1, #0\n"
    "    bge .Ljp_0802CD72\n"
    "    str r2, [r7, #0x18]\n"
    "    str r2, [r7, #0x1c]\n"
    "    ldr r5, [sp, #0x5c]\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_0802CD72\n"
    "    movs r1, #0\n"
    "    ldr r0, [sp, #0x74]\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x1a\n"
    "    bhi .Ljp_0802CD54\n"
    "    movs r1, #1\n"
    ".Ljp_0802CD54:\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0802CD72\n"
    "    ldr r6, [sp, #0x78]\n"
    "    ldr r0, [r6, #0x14]\n"
    "    adds r0, #0x84\n"
    "    ldr r3, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r1, [sp, #0x60]\n"
    "    ldr r2, [sp, #0x64]\n"
    "    bl _call_via_r3\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xb3\n"
    "    movs r0, #8\n"
    "    strb r0, [r1]\n"
    ".Ljp_0802CD72:\n"
    "    ldr r0, [sp, #0x70]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x70]\n"
    "    ldr r1, [sp, #0x68]\n"
    "    cmp r0, r1\n"
    "    blo .Ljp_0802CC92\n"
    ".Ljp_0802CD7E:\n"
    "    ldr r0, [r7, #0x18]\n"
    "    ldr r1, [r7, #0x1c]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802CD8C\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_0802CD8C\n"
    "    b .Ljp_0802CEDC\n"
    ".Ljp_0802CD8C:\n"
    "    ldr r5, [r7, #8]\n"
    "    ldr r6, [r7, #0xc]\n"
    "    adds r0, r0, r5\n"
    "    mov r8, r0\n"
    "    adds r1, r1, r6\n"
    "    mov sb, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0802CDA8\n"
    "    movs r2, #0\n"
    "    mov r8, r2\n"
    "    b .Ljp_0802CDBE\n"
    "    .align 2, 0\n"
    ".Ljp_0802CDA4: .word gRunningPlayerCollisionEntitySlots\n"
    ".Ljp_0802CDA8:\n"
    "    ldr r3, [sp, #0x54]\n"
    "    ldr r0, [r3]\n"
    "    ldr r2, [r0, #0x2c]\n"
    "    adds r0, r3, #0\n"
    "    ldr r1, [sp, #0x58]\n"
    "    bl _call_via_r2\n"
    "    lsls r0, r0, #0x10\n"
    "    cmp r8, r0\n"
    "    ble .Ljp_0802CDBE\n"
    "    mov r8, r0\n"
    ".Ljp_0802CDBE:\n"
    "    mov r4, sb\n"
    "    cmp r4, #0\n"
    "    bge .Ljp_0802CDC8\n"
    "    movs r0, #0\n"
    "    b .Ljp_0802CDDC\n"
    ".Ljp_0802CDC8:\n"
    "    ldr r1, [sp, #0x54]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #0x30]\n"
    "    adds r0, r1, #0\n"
    "    ldr r1, [sp, #0x58]\n"
    "    bl _call_via_r2\n"
    "    lsls r0, r0, #0x10\n"
    "    cmp sb, r0\n"
    "    ble .Ljp_0802CDDE\n"
    ".Ljp_0802CDDC:\n"
    "    mov sb, r0\n"
    ".Ljp_0802CDDE:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r0, [r0]\n"
    "    subs r0, #0x2c\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    cmp r0, #1\n"
    "    bls .Ljp_0802CE6E\n"
    "    ldr r4, [sp, #0x54]\n"
    "    ldr r1, [r4]\n"
    "    mov r0, sp\n"
    "    ldr r3, [r1, #0x34]\n"
    "    adds r1, r4, #0\n"
    "    ldr r2, [sp, #0x58]\n"
    "    bl _call_via_r3\n"
    "    ldr r1, [r7, #0x14]\n"
    "    add r0, sp, #0x3c\n"
    "    ldr r2, [r1, #0xc]\n"
    "    adds r1, r7, #0\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    ldr r1, [sp, #0x40]\n"
    "    str r0, [sp, #0x44]\n"
    "    str r1, [sp, #0x48]\n"
    "    add r4, sp, #0x44\n"
    "    mov r0, sp\n"
    "    adds r1, r4, #0\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802CE2C\n"
    "    mov r5, r8\n"
    "    str r5, [r7, #8]\n"
    "    mov r6, sb\n"
    "    str r6, [r7, #0xc]\n"
    "    b .Ljp_0802CEB6\n"
    ".Ljp_0802CE2C:\n"
    "    mov r0, r8\n"
    "    asrs r1, r0, #0x10\n"
    "    asrs r0, r5, #0x10\n"
    "    subs r5, r1, r0\n"
    "    mov r2, sb\n"
    "    asrs r1, r2, #0x10\n"
    "    asrs r0, r6, #0x10\n"
    "    subs r6, r1, r0\n"
    "    movs r3, #0\n"
    "    ldrsh r0, [r4, r3]\n"
    "    movs r1, #2\n"
    "    ldrsh r2, [r4, r1]\n"
    "    movs r1, #4\n"
    "    ldrsh r3, [r4, r1]\n"
    "    movs r1, #6\n"
    "    ldrsh r4, [r4, r1]\n"
    "    add r1, sp, #0x4c\n"
    "    adds r0, r5, r0\n"
    "    strh r0, [r1]\n"
    "    adds r2, r6, r2\n"
    "    strh r2, [r1, #2]\n"
    "    adds r3, r5, r3\n"
    "    strh r3, [r1, #4]\n"
    "    adds r4, r6, r4\n"
    "    strh r4, [r1, #6]\n"
    "    mov r0, sp\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802CE78\n"
    ".Ljp_0802CE6E:\n"
    "    mov r2, r8\n"
    "    str r2, [r7, #8]\n"
    "    mov r3, sb\n"
    "    str r3, [r7, #0xc]\n"
    "    b .Ljp_0802CEB6\n"
    ".Ljp_0802CE78:\n"
    "    cmp r5, #0\n"
    "    ble .Ljp_0802CE88\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #3\n"
    "    adds r2, r5, #0\n"
    "    bl ResolvePlayerTerrainMovement\n"
    "    b .Ljp_0802CEB6\n"
    ".Ljp_0802CE88:\n"
    "    cmp r5, #0\n"
    "    bge .Ljp_0802CE98\n"
    "    rsbs r2, r5, #0\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #2\n"
    "    bl ResolvePlayerTerrainMovement\n"
    "    b .Ljp_0802CEB6\n"
    ".Ljp_0802CE98:\n"
    "    cmp r6, #0\n"
    "    ble .Ljp_0802CEA8\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #0\n"
    "    adds r2, r6, #0\n"
    "    bl ResolvePlayerTerrainMovement\n"
    "    b .Ljp_0802CEB6\n"
    ".Ljp_0802CEA8:\n"
    "    cmp r6, #0\n"
    "    bge .Ljp_0802CEB6\n"
    "    rsbs r2, r6, #0\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #1\n"
    "    bl ResolvePlayerTerrainMovement\n"
    ".Ljp_0802CEB6:\n"
    "    ldr r0, [r7, #0x14]\n"
    "    ldr r1, [r0, #0x40]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802CEDC\n"
    "    ldr r4, [sp, #0x54]\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x2c\n"
    "    bl _call_via_r2\n"
    "    ldr r1, [r7, #8]\n"
    "    str r1, [r0, #8]\n"
    "    ldr r1, [r7, #0xc]\n"
    "    str r1, [r0, #0xc]\n"
    ".Ljp_0802CEDC:\n"
    "    add sp, #0x80\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "\n"
);

u32 PlayerActor::SelectActionAnimation()
{
    return SelectPlayerActionAnimation(*this);
}

asm_unified(
    ".text\n"
    "    .align 2, 0\n"
    "    thumb_func_start UpdateMountedPlayerInput\n"
    "UpdateMountedPlayerInput:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x20\n"
    "    adds r6, r0, #0\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x1c]\n"
    "    mov r8, r2\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0802D350\n"
    "    ldrh r0, [r1]\n"
    "    str r0, [sp, #0x1c]\n"
    "    ldrh r1, [r1, #4]\n"
    "    mov r8, r1\n"
    ".Ljp_0802D350:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3e\n"
    "    strb r2, [r0]\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0xc3\n"
    "    ldrb r2, [r1]\n"
    "    adds r7, r0, #0\n"
    "    mov sl, r1\n"
    "    movs r0, #0x20\n"
    "    adds r0, r0, r6\n"
    "    mov sb, r0\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0802D36C\n"
    "    b .Ljp_0802D4B0\n"
    ".Ljp_0802D36C:\n"
    "    movs r0, #1\n"
    "    mov r1, r8\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802D378\n"
    "    b .Ljp_0802D4B0\n"
    ".Ljp_0802D378:\n"
    "    mov r0, sp\n"
    "    adds r1, r6, #0\n"
    "    bl GetLocation__C7AEntity\n"
    "    mov r2, sb\n"
    "    ldrb r0, [r2]\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_0802D39C\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_0802D392\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802D3C0\n"
    "    b .Ljp_0802D422\n"
    ".Ljp_0802D392:\n"
    "    cmp r0, #2\n"
    "    beq .Ljp_0802D404\n"
    "    cmp r0, #3\n"
    "    beq .Ljp_0802D40E\n"
    "    b .Ljp_0802D422\n"
    ".Ljp_0802D39C:\n"
    "    mov r3, sp\n"
    "    mov r0, sp\n"
    "    ldrb r4, [r0, #3]\n"
    "    lsrs r2, r4, #2\n"
    "    ldrh r1, [r0, #4]\n"
    "    ldr r5, .Ljp_0802D3B8 @ =0x000003FF\n"
    "    ands r1, r5\n"
    "    lsls r1, r1, #6\n"
    "    orrs r1, r2\n"
    "    lsls r1, r1, #0x10\n"
    "    ldr r0, .Ljp_0802D3BC @ =0xFFF00000\n"
    "    adds r1, r1, r0\n"
    "    b .Ljp_0802D3DA\n"
    "    .align 2, 0\n"
    ".Ljp_0802D3B8: .word 0x000003FF\n"
    ".Ljp_0802D3BC: .word 0xFFF00000\n"
    ".Ljp_0802D3C0:\n"
    "    mov r3, sp\n"
    "    mov r0, sp\n"
    "    ldrb r4, [r0, #3]\n"
    "    lsrs r2, r4, #2\n"
    "    ldrh r1, [r0, #4]\n"
    "    ldr r5, .Ljp_0802D3FC @ =0x000003FF\n"
    "    ands r1, r5\n"
    "    lsls r1, r1, #6\n"
    "    orrs r1, r2\n"
    "    lsls r1, r1, #0x10\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #0xd\n"
    "    adds r1, r1, r2\n"
    ".Ljp_0802D3DA:\n"
    "    lsrs r2, r1, #0x10\n"
    "    movs r0, #0x3f\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    movs r0, #3\n"
    "    ands r0, r4\n"
    "    orrs r0, r2\n"
    "    strb r0, [r3, #3]\n"
    "    lsrs r1, r1, #0x16\n"
    "    ands r1, r5\n"
    "    ldrh r2, [r3, #4]\n"
    "    ldr r0, .Ljp_0802D400 @ =0xFFFFFC00\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r3, #4]\n"
    "    b .Ljp_0802D422\n"
    "    .align 2, 0\n"
    ".Ljp_0802D3FC: .word 0x000003FF\n"
    ".Ljp_0802D400: .word 0xFFFFFC00\n"
    ".Ljp_0802D404:\n"
    "    ldr r0, [sp]\n"
    "    lsls r1, r0, #6\n"
    "    asrs r1, r1, #0x10\n"
    "    subs r1, #0x10\n"
    "    b .Ljp_0802D416\n"
    ".Ljp_0802D40E:\n"
    "    ldr r0, [sp]\n"
    "    lsls r1, r0, #6\n"
    "    asrs r1, r1, #0x10\n"
    "    adds r1, #0x10\n"
    ".Ljp_0802D416:\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #6\n"
    "    ldr r2, .Ljp_0802D474 @ =0xFC0003FF\n"
    "    ands r2, r0\n"
    "    orrs r2, r1\n"
    "    str r2, [sp]\n"
    ".Ljp_0802D422:\n"
    "    ldrh r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    add r4, sp, #8\n"
    "    ldr r3, [r1]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x34]\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp]\n"
    "    lsls r0, r0, #6\n"
    "    asrs r5, r0, #0x13\n"
    "    mov r0, sp\n"
    "    ldrb r2, [r0, #3]\n"
    "    lsrs r2, r2, #2\n"
    "    ldrh r0, [r0, #4]\n"
    "    ldr r1, .Ljp_0802D478 @ =0x000003FF\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #6\n"
    "    orrs r0, r2\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r3, r0, #0x13\n"
    "    ldr r2, [sp, #8]\n"
    "    ldrh r0, [r4, #8]\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0802D47C\n"
    "    cmp r5, r0\n"
    "    bhi .Ljp_0802D47C\n"
    "    ldrh r1, [r4, #0xa]\n"
    "    cmp r3, r1\n"
    "    bhi .Ljp_0802D47C\n"
    "    ldr r1, [r4, #4]\n"
    "    muls r0, r3, r0\n"
    "    adds r0, r0, r5\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0802D46C\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    ".Ljp_0802D46C:\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r2, r0\n"
    "    adds r2, r0, #0\n"
    "    b .Ljp_0802D47E\n"
    "    .align 2, 0\n"
    ".Ljp_0802D474: .word 0xFC0003FF\n"
    ".Ljp_0802D478: .word 0x000003FF\n"
    ".Ljp_0802D47C:\n"
    "    movs r2, #0\n"
    ".Ljp_0802D47E:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0802D4B0\n"
    "    ldrh r1, [r2, #2]\n"
    "    ldr r0, .Ljp_0802D4AC @ =0x0000FFFE\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802D4B0\n"
    "    ldr r0, [r6]\n"
    "    ldr r3, [r0]\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r3, r1\n"
    "    ldr r2, [r2]\n"
    "    lsrs r2, r2, #0x11\n"
    "    add r1, sp, #0x14\n"
    "    movs r4, #0\n"
    "    str r2, [sp, #0x14]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r3]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    b .Ljp_0802D5C6\n"
    "    .align 2, 0\n"
    ".Ljp_0802D4AC: .word 0x0000FFFE\n"
    ".Ljp_0802D4B0:\n"
    "    movs r3, #0\n"
    "    movs r5, #0\n"
    "    mov r2, sb\n"
    "    ldrb r4, [r2]\n"
    "    mov r1, sl\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802D4CA\n"
    "    movs r0, #3\n"
    "    mov r2, r8\n"
    "    ands r2, r0\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0802D4D4\n"
    ".Ljp_0802D4CA:\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #0x23\n"
    "    strb r0, [r1]\n"
    "    b .Ljp_0802D58C\n"
    ".Ljp_0802D4D4:\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    lsls r2, r1, #0x19\n"
    "    lsrs r2, r2, #0x1f\n"
    "    lsls r0, r1, #0x18\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r2, r0\n"
    "    lsls r0, r1, #0x1a\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r0, r2\n"
    "    lsls r2, r1, #0x1b\n"
    "    lsrs r2, r2, #0x1f\n"
    "    orrs r2, r0\n"
    "    lsls r1, r1, #0x17\n"
    "    lsrs r1, r1, #0x1f\n"
    "    orrs r1, r2\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0802D58C\n"
    "    add r1, sp, #0x1c\n"
    "    ldrb r2, [r1]\n"
    "    movs r0, #0x20\n"
    "    ands r0, r2\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802D506\n"
    "    movs r4, #2\n"
    "    b .Ljp_0802D528\n"
    ".Ljp_0802D506:\n"
    "    movs r0, #0x10\n"
    "    ands r0, r2\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802D512\n"
    "    movs r4, #3\n"
    "    b .Ljp_0802D528\n"
    ".Ljp_0802D512:\n"
    "    movs r0, #0x40\n"
    "    ands r0, r2\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802D51E\n"
    "    movs r4, #1\n"
    "    b .Ljp_0802D528\n"
    ".Ljp_0802D51E:\n"
    "    movs r0, #0x80\n"
    "    ands r0, r2\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802D528\n"
    "    movs r4, #0\n"
    ".Ljp_0802D528:\n"
    "    cmp r4, #1\n"
    "    beq .Ljp_0802D548\n"
    "    cmp r4, #1\n"
    "    bgt .Ljp_0802D536\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_0802D54C\n"
    "    b .Ljp_0802D54E\n"
    ".Ljp_0802D536:\n"
    "    cmp r4, #2\n"
    "    beq .Ljp_0802D540\n"
    "    cmp r4, #3\n"
    "    beq .Ljp_0802D544\n"
    "    b .Ljp_0802D54E\n"
    ".Ljp_0802D540:\n"
    "    movs r3, #0xfe\n"
    "    b .Ljp_0802D54E\n"
    ".Ljp_0802D544:\n"
    "    movs r3, #2\n"
    "    b .Ljp_0802D54E\n"
    ".Ljp_0802D548:\n"
    "    movs r5, #0xfe\n"
    "    b .Ljp_0802D54E\n"
    ".Ljp_0802D54C:\n"
    "    movs r5, #2\n"
    ".Ljp_0802D54E:\n"
    "    ldr r0, [r6, #0x34]\n"
    "    ldr r2, .Ljp_0802D56C @ =0x00002210\n"
    "    adds r0, r0, r2\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1f\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802D570\n"
    "    ldrb r1, [r1, #1]\n"
    "    movs r2, #1\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0802D58A\n"
    "    b .Ljp_0802D57C\n"
    "    .align 2, 0\n"
    ".Ljp_0802D56C: .word 0x00002210\n"
    ".Ljp_0802D570:\n"
    "    ldrb r1, [r1, #1]\n"
    "    movs r2, #1\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0802D58A\n"
    ".Ljp_0802D57C:\n"
    "    movs r0, #2\n"
    "    strb r0, [r7]\n"
    "    lsls r0, r3, #0x19\n"
    "    lsrs r3, r0, #0x18\n"
    "    lsls r0, r5, #0x19\n"
    "    lsrs r5, r0, #0x18\n"
    "    b .Ljp_0802D58C\n"
    ".Ljp_0802D58A:\n"
    "    strb r2, [r7]\n"
    ".Ljp_0802D58C:\n"
    "    lsls r0, r3, #0x18\n"
    "    asrs r0, r0, #8\n"
    "    str r0, [r6, #0x18]\n"
    "    lsls r0, r5, #0x18\n"
    "    asrs r0, r0, #8\n"
    "    str r0, [r6, #0x1c]\n"
    "    mov r1, sb\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, r4\n"
    "    beq .Ljp_0802D5A8\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    ".Ljp_0802D5A8:\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    movs r1, #0x2c\n"
    "    bl _call_via_r2\n"
    "    adds r1, r0, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, r4\n"
    "    beq .Ljp_0802D5C6\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r4, #0\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    ".Ljp_0802D5C6:\n"
    "    add sp, #0x20\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    "\n"
);

void PlayerActor::UpdateEmoteInput(HardwareInputState * input)
{
    u32 pressed = 0;
    if (input != nullptr)
        pressed = input->pressed;
    if (condition_action || (pressed & (A_BUTTON | B_BUTTON | DPAD_RIGHT | DPAD_LEFT
        | DPAD_UP | DPAD_DOWN | R_BUTTON | L_BUTTON))) {
        StopActorSpriteEffect(*this);
        action_state = 0x18;
        if (pressed & DPAD_LEFT) {
            if (facing != FACING_LEFT)
                SetAnimFacing(FACING_LEFT);
        } else if (pressed & DPAD_RIGHT) {
            if (facing != FACING_RIGHT)
                SetAnimFacing(FACING_RIGHT);
        } else if (pressed & DPAD_UP) {
            if (facing != FACING_UP)
                SetAnimFacing(FACING_UP);
        } else if (pressed & DPAD_DOWN) {
            if (facing != FACING_DOWN)
                SetAnimFacing(FACING_DOWN);
        }
    }
}

void PlayerActor::UpdateToolSelectionInput(HardwareInputState * input)
{
    GameSceneScriptRequest keyboard_request;
    GameSceneScriptRequest & request = keyboard_request;
    HardwareKeySnapshot held = { 0 };
    HardwareKeySnapshot pressed;
    pressed.value = 0;
    HardwareKeySnapshot repeated = { 0 };
    if (input) {
        held.value = input->held;
        pressed.value = input->pressed;
        repeated.value = input->repeated;
    }

    if (condition_action) {
        action_state = 0;
    } else if (held.buttons.b | held.buttons.l) {
        if (repeated.buttons.up | repeated.buttons.left) {
            CycleSelectedTool(true);
        } else {
            bool reverse_direction = repeated.buttons.down | repeated.buttons.right;
            bool reverse_request = pressed.buttons.b | reverse_direction;
            if (pressed.buttons.l | reverse_request) {
                CycleSelectedTool(false);
                return;
            }
            u8 const * const pressed_bytes = pressed.bytes;
            if (pressed_bytes[0] & A_BUTTON) {
                GetGameWorld(*this)->QueueScript(
                    request.Assign(EventScript_0974_SystemMenu_OpenNameEntryKeyboard, 0), 0);
                action_state = 0;
            } else if (pressed_bytes[1] & (R_BUTTON >> 8)) {
                action_state = 0;
            }
        }
    } else {
        action_state = 0;
    }
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start UpdatePlayerRucksackInput\n"
    "UpdatePlayerRucksackInput:\n"
    "    push {r4, r5, r6, lr}\n"
    "    sub sp, #0x1c\n"
    "    adds r6, r0, #0\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x14]\n"
    "    str r2, [sp, #0x18]\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2D75C\n"
    "    ldrh r0, [r1]\n"
    "    str r0, [sp, #0x14]\n"
    "    ldrh r0, [r1, #4]\n"
    "    str r0, [sp, #0x18]\n"
    "    ldrh r3, [r1, #8]\n"
    ".LPlayerAction_2D75C:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0xc3\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2D76E\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r2, [r0]\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D76E:\n"
    "    ldr r0, [sp, #0x14]\n"
    "    lsls r1, r0, #0x1f\n"
    "    lsrs r1, r1, #0x1f\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r1, r0\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2D780\n"
    "    b .LPlayerAction_2D974\n"
    ".LPlayerAction_2D780:\n"
    "    lsls r1, r3, #0x19\n"
    "    lsrs r1, r1, #0x1f\n"
    "    lsls r0, r3, #0x1a\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r1, r0\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2D7B0\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2D7A6\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #1\n"
    "    bl CycleRucksackWhileHolding__11PlayerActorb\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D7A6:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #1\n"
    "    bl CycleRucksackWhileEmptyHanded__11PlayerActorb\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D7B0:\n"
    "    lsls r2, r3, #0x18\n"
    "    lsrs r2, r2, #0x1f\n"
    "    lsls r0, r3, #0x1b\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r2, r0\n"
    "    ldr r1, [sp, #0x18]\n"
    "    lsls r0, r1, #0x1f\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r0, r2\n"
    "    lsls r1, r1, #0x16\n"
    "    lsrs r4, r1, #0x1f\n"
    "    orrs r4, r0\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2D7EE\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2D7E4\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0\n"
    "    bl CycleRucksackWhileHolding__11PlayerActorb\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D7E4:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0\n"
    "    bl CycleRucksackWhileEmptyHanded__11PlayerActorb\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D7EE:\n"
    "    add r2, sp, #0x18\n"
    "    ldrb r1, [r2]\n"
    "    movs r5, #2\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r3, r0, #0x18\n"
    "    cmp r3, #0\n"
    "    bne .LPlayerAction_2D802\n"
    "    b .LPlayerAction_2D962\n"
    ".LPlayerAction_2D802:\n"
    "    add r3, sp, #0x14\n"
    "    ldrh r2, [r3]\n"
    "    ldr r1, .LPlayerAction_2D820\n"
    "    adds r0, r1, #0\n"
    "    ands r0, r2\n"
    "    cmp r0, r1\n"
    "    bne .LPlayerAction_2D828\n"
    "    ldr r0, [r6]\n"
    "    ldr r3, [r0]\n"
    "    subs r1, #0xc1\n"
    "    adds r3, r3, r1\n"
    "    add r1, sp, #4\n"
    "    ldr r2, .LPlayerAction_2D824\n"
    "    str r2, [sp, #4]\n"
    "    b .LPlayerAction_2D842\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2D820: .word 0x00000201\n"
    ".LPlayerAction_2D824: .word 0x000003CE\n"
    ".LPlayerAction_2D828:\n"
    "    ldrb r1, [r3]\n"
    "    movs r0, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2D85C\n"
    "    ldr r0, [r6]\n"
    "    ldr r3, [r0]\n"
    "    movs r2, #0xa0\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r3, r2\n"
    "    add r1, sp, #0xc\n"
    "    ldr r2, .LPlayerAction_2D854\n"
    "    str r2, [sp, #0xc]\n"
    ".LPlayerAction_2D842:\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r3]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r4, [r0]\n"
    "    b .LPlayerAction_2D97A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2D854: .word 0x000003CE\n"
    ".LPlayerAction_2D858:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2D8F6\n"
    ".LPlayerAction_2D85C:\n"
    "    ldrb r1, [r3, #1]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2D868\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D868:\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2D958\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemWrapped\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2D94E\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2D94E\n"
    "    ldr r1, [r6, #0x38]\n"
    "    adds r1, #0x54\n"
    "    mov r0, sp\n"
    "    bl GetHeldFood\n"
    "    ldr r5, [r6, #0x14]\n"
    "    mov r0, sp\n"
    "    bl GetStaminaGain__C4Food\n"
    "    adds r4, r0, #0\n"
    "    mov r0, sp\n"
    "    bl GetFatigueGain__C4Food\n"
    "    adds r2, r0, #0\n"
    "    ldr r3, [r5, #0x64]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r3\n"
    "    mov r0, sp\n"
    "    bl IsDrink__C4Food\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2D902\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #0xf\n"
    "    strb r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2D8F2\n"
    ".LPlayerAction_2D8E0:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2D858\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2D8E0\n"
    ".LPlayerAction_2D8F2:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2D8F6:\n"
    "    movs r1, #0x65\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LPlayerAction_2D93E\n"
    ".LPlayerAction_2D8FE:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2D938\n"
    ".LPlayerAction_2D902:\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #0x10\n"
    "    strb r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2D934\n"
    ".LPlayerAction_2D922:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2D8FE\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2D922\n"
    ".LPlayerAction_2D934:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2D938:\n"
    "    movs r1, #0x66\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    ".LPlayerAction_2D93E:\n"
    "    adds r0, r6, #0\n"
    "    bl HideHeldGraphic__11PlayerActor\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D94E:\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D958:\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0\n"
    "    bl CycleSelectedTool__11PlayerActorb\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D962:\n"
    "    ldrb r1, [r2, #1]\n"
    "    movs r0, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2D97A\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r3, [r0]\n"
    "    b .LPlayerAction_2D97A\n"
    ".LPlayerAction_2D974:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r1, [r0]\n"
    ".LPlayerAction_2D97A:\n"
    "    add sp, #0x1c\n"
    "    pop {r4, r5, r6}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    "\n"
);

extern "C" void UpdatePlayerItemShortcutInput(PlayerActor * player, HardwareInputState * input)
{
    HardwareKeySnapshot held = { 0 };
    HardwareKeySnapshot pressed = { 0 };
    if (input != nullptr) {
        held.value = input->held;
        pressed.value = input->pressed;
    }

    // Keep the captured keys available as both bitfields and bytes.
    asm ("" : "+m"(held), "+m"(pressed));
    if (player->condition_action) {
        player->action_state = 0;
        return;
    }
    if (held.bytes[1] & (L_BUTTON >> 8)) {
        if (pressed.buttons.up | pressed.buttons.left) {
            if (IsHeldItemEmpty(&player->farmer->held_item)) {
                player->action_state = 0x16;
                player->whistle_targets = 1;
                FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SEQUENCE_103);
            } else {
                player->action_state = 0;
            }
            return;
        }
        if (pressed.buttons.down | pressed.buttons.right) {
            if (IsHeldItemEmpty(&player->farmer->held_item)) {
                player->action_state = 0x16;
                player->whistle_targets = 2;
                FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SEQUENCE_103);
            } else {
                player->action_state = 0;
            }
            return;
        }
        if (pressed.bytes[0] & A_BUTTON) {
            if (IsHeldItemEmpty(&player->farmer->held_item))
                player->CycleRucksackWhileEmptyHanded(true);
            else
                player->CycleRucksackWhileHolding(true);
        } else if (pressed.bytes[0] & B_BUTTON) {
            if (IsHeldItemEmpty(&player->farmer->held_item)) {
                player->CycleSelectedTool(false);
            } else if (!IsHeldItemWrapped(&player->farmer->held_item)
                && player->farmer->held_item.GetKind() == HeldItem::KIND_FOOD) {
                Food food = GetHeldFood(&player->farmer->held_item);
                player->ChangeStaminaAndFatigue(food.GetStaminaGain(), food.GetFatigueGain());
                if (!food.IsDrink()) {
                    player->action_state = 0x0F;
                    FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_EAT);
                } else {
                    player->action_state = 0x10;
                    FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_DRINK);
                }
                player->HideHeldGraphic();
                ClearHeldItem(&player->farmer->held_item);
            } else {
                player->action_state = 0;
            }
        } else if (pressed.bytes[1] & (R_BUTTON >> 8)) {
            player->action_state = 0;
        }
    } else if (IsHeldItemEmpty(&player->farmer->held_item)) {
        player->action_state = 0x16;
        player->whistle_targets = 3;
        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SEQUENCE_103);
    } else {
        player->action_state = 0;
    }
}


extern "C" void UpdatePlayerToolChargeInput(PlayerActor * player, HardwareInputState * input)
{
    HardwareKeySnapshot held = { 0 };
    HardwareKeySnapshot pressed = { 0 };
    if (input != nullptr) {
        held.value = input->held;
        pressed.value = input->pressed;
    }
    // Keep one snapshot for both bitfield and byte views.
    asm ("" : "+m"(pressed));
    if (player->condition_action) {
        player->action_state = 0;
        return;
    }
    // The held B key and the pressed L key occupy the same bit within
    // their respective bytes in a GBA key snapshot.
    register u32 tool_key_bit asm("r5") = B_BUTTON;
    asm ("" : "+l"(tool_key_bit));
    if (static_cast<u8>(held.value & tool_key_bit)) {
        if (IsHeldItemEmpty(&player->farmer->held_item))
            player->AdvanceToolCharge();

        // Check the four packed directional bits without consuming the
        // snapshot used by the following prioritized key tests.
        u32 state = pressed.value;
        u32 vertical = ((state << 25) >> 31) | ((state << 24) >> 31);
        u32 mixed = ((state << 26) >> 31) | vertical;
        u32 direction_bits = ((state << 27) >> 31) | mixed;
        if (direction_bits) {
            if (pressed.bytes[0] & DPAD_LEFT) {
                if (player->facing != FACING_LEFT)
                    player->SetAnimFacing(FACING_LEFT);
            } else if (pressed.bytes[0] & DPAD_RIGHT) {
                if (player->facing != FACING_RIGHT)
                    player->SetAnimFacing(FACING_RIGHT);
            } else if (pressed.bytes[0] & DPAD_UP) {
                if (player->facing != FACING_UP)
                    player->SetAnimFacing(FACING_UP);
            } else if (pressed.bytes[0] & DPAD_DOWN) {
                if (player->facing != FACING_DOWN)
                    player->SetAnimFacing(FACING_DOWN);
            }
            return;
        }
        register u8 const * key_bytes asm("r1") = pressed.bytes;
        register u32 shoulder_keys asm("r3") = key_bytes[1];
        register u32 primary_bit asm("r0") = A_BUTTON;
        asm ("" : "+l"(primary_bit));
        register u32 cancel_pressed asm("r4") = primary_bit & shoulder_keys;
        if (cancel_pressed) {
            // The direction path already returned, so this is the cleared state.
            player->action_state = direction_bits;
        } else if (({
            register u32 key asm("r1") = key_bytes[0];
            asm ("" : "+l"(primary_bit));
            primary_bit & key;
        })) {
            // This branch follows the R-key check; cancel_pressed is zero.
            GameSceneScriptRequest keyboard;
            GetGameWorld(*player)->QueueScript(
                keyboard.Assign(EventScript_0974_SystemMenu_OpenNameEntryKeyboard, cancel_pressed), 0);
            player->action_state = cancel_pressed;
        } else {
            register u32 switch_selected asm("r0") = tool_key_bit & shoulder_keys;
            asm ("" : : "l"(switch_selected));
            if (switch_selected) {
                if (IsHeldItemEmpty(&player->farmer->held_item)) {
                    player->CycleSelectedTool(false);
                } else if (!IsHeldItemWrapped(&player->farmer->held_item)
                    && player->farmer->held_item.GetKind() == HeldItem::KIND_FOOD) {
                    Food food = GetHeldFood(&player->farmer->held_item);
                    player->ChangeStaminaAndFatigue(food.GetStaminaGain(), food.GetFatigueGain());
                    if (!food.IsDrink()) {
                        player->action_state = 0x0F;
                        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_EAT);
                    } else {
                        player->action_state = 0x10;
                        FindActorSoundPlayer(GetGameWorld(*player)->GetSongPlayerPool())->Start(AUDIO_SFX_DRINK);
                    }
                    player->HideHeldGraphic();
                    ClearHeldItem(&player->farmer->held_item);
                } else {
                    player->action_state = 0;
                }
            }
        }
    } else {
        if (!IsHeldItemEmpty(&player->farmer->held_item)) {
            player->StoreHeldItemInRucksack();
        } else if (player->tool_action_kind == PLAYER_TOOL_ACTION_NONE) {
            player->action_state = 0;
        } else if (player->tool_action_kind == PLAYER_TOOL_ACTION_SPECIAL) {
            player->BeginToolUse();
        } else {
            ExecuteSelectedPlayerTool(player);
        }
        return;
    }
}

asm_unified(
    ".text\n"
    ".align 2, 0\n"
    "    thumb_func_start UpdatePlayerPrimaryActionInput\n"
    "UpdatePlayerPrimaryActionInput:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x84\n"
    "    adds r7, r0, #0\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x28]\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2DEAC\n"
    "    ldrh r2, [r1]\n"
    "    ldrh r0, [r1, #4]\n"
    "    str r0, [sp, #0x28]\n"
    ".LPlayerAction_2DEAC:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc3\n"
    "    ldrb r4, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2DEC2\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    bl .LPlayerAction_2E97A\n"
    ".LPlayerAction_2DEC2:\n"
    "    movs r5, #1\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2DF4E\n"
    "    add r2, sp, #0x28\n"
    "    ldrb r1, [r2]\n"
    "    movs r3, #2\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2DF04\n"
    "    ldr r0, [r7]\n"
    "    ldr r3, [r0]\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r3, r1\n"
    "    add r1, sp, #0x20\n"
    "    ldr r2, .LPlayerAction_2DF00\n"
    "    str r2, [sp, #0x20]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r3]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r4, [r0]\n"
    "    bl .LPlayerAction_2E97A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2DF00: .word 0x000003CE\n"
    ".LPlayerAction_2DF04:\n"
    "    ldrb r1, [r2, #1]\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_2DF38\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2DF2C\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #1\n"
    "    bl CycleRucksackWhileHolding__11PlayerActorb\n"
    "    bl .LPlayerAction_2E97A\n"
    ".LPlayerAction_2DF2C:\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #0\n"
    "    bl CycleRucksackWhileEmptyHanded__11PlayerActorb\n"
    "    bl .LPlayerAction_2E97A\n"
    ".LPlayerAction_2DF38:\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2DF44\n"
    "    bl .LPlayerAction_2E97A\n"
    ".LPlayerAction_2DF44:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r2, [r0]\n"
    "    bl .LPlayerAction_2E97A\n"
    ".LPlayerAction_2DF4E:\n"
    "    adds r5, r7, #0\n"
    "    adds r5, #0x3c\n"
    "    strb r0, [r5]\n"
    "    ldr r2, [r7]\n"
    "    mov sb, r2\n"
    "    mov r0, sp\n"
    "    adds r1, r7, #0\n"
    "    bl GetLocation__C7AEntity\n"
    "    mov r3, sp\n"
    "    str r3, [sp, #0x68]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x20\n"
    "    ldrb r2, [r4]\n"
    "    add r0, sp, #0x2c\n"
    "    adds r1, r7, #0\n"
    "    bl GetActorInteractionBounds\n"
    "    ldr r0, [sp, #0x2c]\n"
    "    ldr r1, [sp, #0x30]\n"
    "    str r0, [sp, #0x34]\n"
    "    str r1, [sp, #0x38]\n"
    "    add r2, sp, #0x34\n"
    "    mov r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0x9a\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    ldr r3, [r0]\n"
    "    mov r0, sb\n"
    "    mov r1, sp\n"
    "    bl _call_via_r3\n"
    "    adds r6, r0, #0\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x6c]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0x70]\n"
    "    adds r0, r6, #0\n"
    "    subs r0, #0x2b\n"
    "    str r5, [sp, #0x7c]\n"
    "    str r4, [sp, #0x78]\n"
    "    cmp r0, #0x39\n"
    "    bls .LPlayerAction_2DFA8\n"
    "    b .LPlayerAction_2E526\n"
    ".LPlayerAction_2DFA8:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_2DFB4\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2DFB4: .word .LPlayerAction_2DFB8\n"
    ".LPlayerAction_2DFB8: @ jump table\n"
    "    .word .LPlayerAction_2E2AA @ case 0\n"
    "    .word .LPlayerAction_2E0A0 @ case 1\n"
    "    .word .LPlayerAction_2E526 @ case 2\n"
    "    .word .LPlayerAction_2E3A0 @ case 3\n"
    "    .word .LPlayerAction_2E3A0 @ case 4\n"
    "    .word .LPlayerAction_2E3A0 @ case 5\n"
    "    .word .LPlayerAction_2E3A0 @ case 6\n"
    "    .word .LPlayerAction_2E3A0 @ case 7\n"
    "    .word .LPlayerAction_2E3A0 @ case 8\n"
    "    .word .LPlayerAction_2E3A0 @ case 9\n"
    "    .word .LPlayerAction_2E3A0 @ case 10\n"
    "    .word .LPlayerAction_2E3EE @ case 11\n"
    "    .word .LPlayerAction_2E3EE @ case 12\n"
    "    .word .LPlayerAction_2E3EE @ case 13\n"
    "    .word .LPlayerAction_2E3EE @ case 14\n"
    "    .word .LPlayerAction_2E3EE @ case 15\n"
    "    .word .LPlayerAction_2E3EE @ case 16\n"
    "    .word .LPlayerAction_2E3EE @ case 17\n"
    "    .word .LPlayerAction_2E3EE @ case 18\n"
    "    .word .LPlayerAction_2E3EE @ case 19\n"
    "    .word .LPlayerAction_2E3EE @ case 20\n"
    "    .word .LPlayerAction_2E3EE @ case 21\n"
    "    .word .LPlayerAction_2E3EE @ case 22\n"
    "    .word .LPlayerAction_2E3EE @ case 23\n"
    "    .word .LPlayerAction_2E3EE @ case 24\n"
    "    .word .LPlayerAction_2E3EE @ case 25\n"
    "    .word .LPlayerAction_2E3EE @ case 26\n"
    "    .word .LPlayerAction_2E526 @ case 27\n"
    "    .word .LPlayerAction_2E526 @ case 28\n"
    "    .word .LPlayerAction_2E526 @ case 29\n"
    "    .word .LPlayerAction_2E526 @ case 30\n"
    "    .word .LPlayerAction_2E2F0 @ case 31\n"
    "    .word .LPlayerAction_2E4D4 @ case 32\n"
    "    .word .LPlayerAction_2E414 @ case 33\n"
    "    .word .LPlayerAction_2E414 @ case 34\n"
    "    .word .LPlayerAction_2E414 @ case 35\n"
    "    .word .LPlayerAction_2E414 @ case 36\n"
    "    .word .LPlayerAction_2E414 @ case 37\n"
    "    .word .LPlayerAction_2E414 @ case 38\n"
    "    .word .LPlayerAction_2E414 @ case 39\n"
    "    .word .LPlayerAction_2E414 @ case 40\n"
    "    .word .LPlayerAction_2E526 @ case 41\n"
    "    .word .LPlayerAction_2E526 @ case 42\n"
    "    .word .LPlayerAction_2E526 @ case 43\n"
    "    .word .LPlayerAction_2E526 @ case 44\n"
    "    .word .LPlayerAction_2E526 @ case 45\n"
    "    .word .LPlayerAction_2E526 @ case 46\n"
    "    .word .LPlayerAction_2E526 @ case 47\n"
    "    .word .LPlayerAction_2E526 @ case 48\n"
    "    .word .LPlayerAction_2E526 @ case 49\n"
    "    .word .LPlayerAction_2E526 @ case 50\n"
    "    .word .LPlayerAction_2E526 @ case 51\n"
    "    .word .LPlayerAction_2E526 @ case 52\n"
    "    .word .LPlayerAction_2E526 @ case 53\n"
    "    .word .LPlayerAction_2E526 @ case 54\n"
    "    .word .LPlayerAction_2E526 @ case 55\n"
    "    .word .LPlayerAction_2E526 @ case 56\n"
    "    .word .LPlayerAction_2E54E @ case 57\n"
    ".LPlayerAction_2E0A0:\n"
    "    ldr r0, [r7, #0x34]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    bl GetGrowthStage__C5Horse\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2E0B2\n"
    "    b .LPlayerAction_2E2A4\n"
    ".LPlayerAction_2E0B2:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E0C2\n"
    "    b .LPlayerAction_2E21A\n"
    ".LPlayerAction_2E0C2:\n"
    "    ldrh r2, [r7, #4]\n"
    "    add r3, sp, #8\n"
    "    mov r8, r3\n"
    "    mov r5, sb\n"
    "    ldr r1, [r5]\n"
    "    mov r0, r8\n"
    "    ldr r3, [r1, #0x34]\n"
    "    mov r1, sb\n"
    "    bl _call_via_r3\n"
    "    movs r0, #0xa\n"
    "    ldrsh r5, [r7, r0]\n"
    "    movs r1, #0xe\n"
    "    ldrsh r4, [r7, r1]\n"
    "    add r1, sp, #0x3c\n"
    "    subs r0, r5, #7\n"
    "    strh r0, [r1]\n"
    "    adds r0, r4, #0\n"
    "    subs r0, #9\n"
    "    strh r0, [r1, #2]\n"
    "    adds r0, r5, #7\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r4, #5\n"
    "    strh r0, [r1, #6]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    ldr r1, [sp, #0x40]\n"
    "    str r0, [sp, #0x44]\n"
    "    str r1, [sp, #0x48]\n"
    "    add r6, sp, #0x44\n"
    "    mov r0, r8\n"
    "    adds r1, r6, #0\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    movs r2, #1\n"
    "    mov sl, r2\n"
    "    mov r3, sl\n"
    "    eors r0, r3\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E154\n"
    "    add r0, sp, #0x4c\n"
    "    mov r1, r8\n"
    "    adds r2, r6, #0\n"
    "    bl GetTerrainEscapeOffset\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    str r0, [sp, #0x50]\n"
    "    add r1, sp, #0x50\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r1, r2]\n"
    "    adds r5, r5, r0\n"
    "    movs r3, #2\n"
    "    ldrsh r0, [r1, r3]\n"
    "    adds r4, r4, r0\n"
    "    add r1, sp, #0x54\n"
    "    subs r0, r5, #7\n"
    "    strh r0, [r1]\n"
    "    adds r0, r4, #0\n"
    "    subs r0, #9\n"
    "    strh r0, [r1, #2]\n"
    "    adds r0, r5, #7\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r4, #5\n"
    "    strh r0, [r1, #6]\n"
    "    mov r0, r8\n"
    "    bl IsMapTerrainBoxBlocked\n"
    "    mov r1, sl\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E154\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E154:\n"
    "    lsls r6, r5, #0x10\n"
    "    lsls r4, r4, #0x10\n"
    "    mov r8, r4\n"
    "    mov r2, sb\n"
    "    ldr r0, [r2]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    mov r0, sb\n"
    "    movs r1, #0x2c\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    bl BeginRiding__10HorseActor\n"
    "    str r6, [r4, #8]\n"
    "    mov r3, r8\n"
    "    str r3, [r4, #0xc]\n"
    "    movs r5, #0\n"
    "    str r5, [r4, #0x18]\n"
    "    str r5, [r4, #0x1c]\n"
    "    ldr r1, [sp, #0x78]\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2E196\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2E18C\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E1AA\n"
    "    b .LPlayerAction_2E1E4\n"
    ".LPlayerAction_2E18C:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_2E1BE\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_2E1D2\n"
    "    b .LPlayerAction_2E1E4\n"
    ".LPlayerAction_2E196:\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_2E1E4\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #3\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    "    b .LPlayerAction_2E1E4\n"
    ".LPlayerAction_2E1AA:\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_2E1E4\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    "    b .LPlayerAction_2E1E4\n"
    ".LPlayerAction_2E1BE:\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2E1E4\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #1\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    "    b .LPlayerAction_2E1E4\n"
    ".LPlayerAction_2E1D2:\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E1E4\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    ".LPlayerAction_2E1E4:\n"
    "    ldr r0, [r7, #8]\n"
    "    adds r5, r7, #0\n"
    "    adds r5, #0xb8\n"
    "    subs r0, r6, r0\n"
    "    movs r1, #0x18\n"
    "    bl __divsi3\n"
    "    str r0, [r5]\n"
    "    ldr r0, [r7, #0xc]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0xbc\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    movs r1, #0x18\n"
    "    bl __divsi3\n"
    "    str r0, [r4]\n"
    "    ldr r0, [r5]\n"
    "    str r0, [r7, #0x18]\n"
    "    ldr r0, [r4]\n"
    "    str r0, [r7, #0x1c]\n"
    "    movs r3, #1\n"
    "    str r3, [sp, #0x70]\n"
    "    movs r0, #0x22\n"
    "    ldr r5, [sp, #0x7c]\n"
    "    strb r0, [r5]\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E21A:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHeldProduct__C11PlayerActor\n"
    "    add r4, sp, #0x5c\n"
    "    strb r0, [r4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetPrice__C7Product\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E230\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E230:\n"
    "    ldr r5, [r7]\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xae\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    movs r0, #0xe\n"
    "    ldr r2, [sp, #0x7c]\n"
    "    strb r0, [r2]\n"
    "    movs r3, #1\n"
    "    str r3, [sp, #0x70]\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x2c\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2E278\n"
    "    ldr r0, [r4, #0x14]\n"
    "    adds r0, #0x88\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x3c\n"
    "    bl _call_via_r2\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #5\n"
    "    movs r2, #0\n"
    "    bl StartActorSpriteEffect\n"
    ".LPlayerAction_2E278:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xa6\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2E38A\n"
    ".LPlayerAction_2E290:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E312\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2E290\n"
    "    b .LPlayerAction_2E38A\n"
    ".LPlayerAction_2E2A4:\n"
    "    movs r2, #9\n"
    "    str r2, [sp, #0x6c]\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E2AA:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E2BA\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E2BA:\n"
    "    ldr r4, [r7]\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2E2DC\n"
    "    ldr r0, [r1, #0x14]\n"
    "    adds r0, #0x88\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #0x3c\n"
    "    bl _call_via_r2\n"
    ".LPlayerAction_2E2DC:\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [r0, #0x3c]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    adds r0, r7, #0\n"
    "    bl PickUpDog__11PlayerActor\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E2F0:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E316\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x3c]\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    adds r0, r7, #0\n"
    "    bl PickUpBasket__11PlayerActor\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E312:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2E38E\n"
    ".LPlayerAction_2E316:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHeldProduct__C11PlayerActor\n"
    "    mov r4, sp\n"
    "    adds r4, #0x5d\n"
    "    strb r0, [r4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetPrice__C7Product\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E32E\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E32E:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    movs r1, #0x4a\n"
    "    bl _call_via_r2\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [r5, #0x18]\n"
    "    bl GetSize__C22ShippingBasketContents\n"
    "    movs r1, #0\n"
    "    cmp r0, #0x1e\n"
    "    bne .LPlayerAction_2E34A\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2E34A:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2E396\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl AppendItem__20ShippingBasketEntityRC7Product\n"
    "    movs r0, #0xe\n"
    "    ldr r3, [sp, #0x7c]\n"
    "    strb r0, [r3]\n"
    "    movs r5, #1\n"
    "    str r5, [sp, #0x70]\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2E38A\n"
    ".LPlayerAction_2E378:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E312\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2E378\n"
    ".LPlayerAction_2E38A:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2E38E:\n"
    "    movs r1, #0x6e\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E396:\n"
    "    ldr r3, .LPlayerAction_2E39C\n"
    "    str r3, [sp, #0x6c]\n"
    "    b .LPlayerAction_2E54E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E39C: .word 0x000003CD\n"
    ".LPlayerAction_2E3A0:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E3B0\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E3B0:\n"
    "    ldr r4, [r7]\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2E3D2\n"
    "    ldr r0, [r1, #0x14]\n"
    "    adds r0, #0x88\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #0x3c\n"
    "    bl _call_via_r2\n"
    ".LPlayerAction_2E3D2:\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [r0, #0x3c]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    adds r1, r6, #0\n"
    "    subs r1, #0x2e\n"
    "    lsls r1, r1, #0x18\n"
    "    lsrs r1, r1, #0x18\n"
    "    adds r0, r7, #0\n"
    "    bl PickUpChicken__11PlayerActorUc\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E3EE:\n"
    "    adds r1, r6, #0\n"
    "    subs r1, #0x36\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xb1\n"
    "    strb r1, [r0]\n"
    "    ldr r0, [r7, #0x34]\n"
    "    movs r5, #0xbe\n"
    "    lsls r5, r5, #3\n"
    "    adds r0, r0, r5\n"
    "    bl GetCow__4BarnUi\n"
    "    movs r1, #0xd\n"
    "    str r1, [sp, #0x6c]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E40E\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E40E:\n"
    "    movs r2, #8\n"
    "    str r2, [sp, #0x6c]\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E414:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E424\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E424:\n"
    "    adds r4, r6, #0\n"
    "    subs r4, #0x4c\n"
    "    ldr r0, [r7, #0x34]\n"
    "    movs r3, #0x82\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    adds r1, r4, #0\n"
    "    bl GetEgg__C4CoopUi\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E43C\n"
    "    b .LPlayerAction_2E54E\n"
    ".LPlayerAction_2E43C:\n"
    "    ldrb r0, [r0, #6]\n"
    "    lsls r0, r0, #0x1d\n"
    "    lsrs r0, r0, #0x1d\n"
    "    movs r5, #0xf\n"
    "    mov r8, r5\n"
    "    cmp r0, #5\n"
    "    bhi .LPlayerAction_2E490\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_2E454\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E454: .word .LPlayerAction_2E458\n"
    ".LPlayerAction_2E458: @ jump table\n"
    "    .word .LPlayerAction_2E470 @ case 0\n"
    "    .word .LPlayerAction_2E474 @ case 1\n"
    "    .word .LPlayerAction_2E47A @ case 2\n"
    "    .word .LPlayerAction_2E480 @ case 3\n"
    "    .word .LPlayerAction_2E486 @ case 4\n"
    "    .word .LPlayerAction_2E48C @ case 5\n"
    ".LPlayerAction_2E470:\n"
    "    movs r0, #0xf\n"
    "    b .LPlayerAction_2E48E\n"
    ".LPlayerAction_2E474:\n"
    "    movs r1, #0x10\n"
    "    mov r8, r1\n"
    "    b .LPlayerAction_2E490\n"
    ".LPlayerAction_2E47A:\n"
    "    movs r2, #0x11\n"
    "    mov r8, r2\n"
    "    b .LPlayerAction_2E490\n"
    ".LPlayerAction_2E480:\n"
    "    movs r3, #0x12\n"
    "    mov r8, r3\n"
    "    b .LPlayerAction_2E490\n"
    ".LPlayerAction_2E486:\n"
    "    movs r5, #0x13\n"
    "    mov r8, r5\n"
    "    b .LPlayerAction_2E490\n"
    ".LPlayerAction_2E48C:\n"
    "    movs r0, #0x14\n"
    ".LPlayerAction_2E48E:\n"
    "    mov r8, r0\n"
    ".LPlayerAction_2E490:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x3c]\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [r7, #0x34]\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl method_0800C9B8__4CoopUi\n"
    "    add r5, sp, #8\n"
    "    add r4, sp, #0xc\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl __4FoodUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    adds r0, #0xd\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r0, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #0xe\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r1, r0\n"
    "    adds r0, r5, #0\n"
    "    bl __12RucksackItemG4Food\n"
    "    b .LPlayerAction_2E51A\n"
    ".LPlayerAction_2E4D4:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E54E\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    bl IsInFlight__C13DogBallEntity\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E54E\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x3c]\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    add r5, sp, #8\n"
    "    mov r4, sp\n"
    "    adds r4, #0x5e\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x35\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    adds r0, r5, #0\n"
    "    bl __12RucksackItemG7Article\n"
    ".LPlayerAction_2E51A:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r5, #0\n"
    "    movs r2, #0\n"
    "    bl PickUpRucksackItem__11PlayerActorRC12RucksackItemb\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E526:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0x96\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r2, [r1]\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_2E54E\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x34]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    str r0, [sp, #0x6c]\n"
    ".LPlayerAction_2E54E:\n"
    "    ldr r3, [sp, #0x70]\n"
    "    cmp r3, #0\n"
    "    beq .LPlayerAction_2E556\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E556:\n"
    "    ldr r5, [sp, #0x6c]\n"
    "    cmp r5, #0\n"
    "    beq .LPlayerAction_2E55E\n"
    "    b .LPlayerAction_2E69A\n"
    ".LPlayerAction_2E55E:\n"
    "    add r4, sp, #8\n"
    "    adds r0, r4, #0\n"
    "    ldr r1, [sp, #0x68]\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldr r1, [sp, #0x78]\n"
    "    ldrb r0, [r1]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2E588\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2E57E\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E5D0\n"
    "    b .LPlayerAction_2E62E\n"
    ".LPlayerAction_2E57E:\n"
    "    cmp r1, #2\n"
    "    beq .LPlayerAction_2E610\n"
    "    cmp r1, #3\n"
    "    beq .LPlayerAction_2E61A\n"
    "    b .LPlayerAction_2E62E\n"
    ".LPlayerAction_2E588:\n"
    "    mov r2, sp\n"
    "    ldrb r3, [r2, #0xb]\n"
    "    lsrs r0, r3, #2\n"
    "    ldrh r1, [r2, #0xc]\n"
    "    ldr r4, .LPlayerAction_2E5C4\n"
    "    ands r1, r4\n"
    "    lsls r1, r1, #6\n"
    "    orrs r1, r0\n"
    "    lsls r1, r1, #0x10\n"
    "    ldr r5, .LPlayerAction_2E5C8\n"
    "    adds r1, r1, r5\n"
    "    lsrs r2, r1, #0x10\n"
    "    movs r0, #0x3f\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    movs r0, #3\n"
    "    ands r0, r3\n"
    "    orrs r0, r2\n"
    "    mov r2, sp\n"
    "    strb r0, [r2, #0xb]\n"
    "    lsrs r1, r1, #0x16\n"
    "    ands r1, r4\n"
    "    ldrh r2, [r2, #0xc]\n"
    "    ldr r0, .LPlayerAction_2E5CC\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    mov r3, sp\n"
    "    strh r0, [r3, #0xc]\n"
    "    b .LPlayerAction_2E62E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E5C4: .word 0x000003FF\n"
    ".LPlayerAction_2E5C8: .word 0xFFF00000\n"
    ".LPlayerAction_2E5CC: .word 0xFFFFFC00\n"
    ".LPlayerAction_2E5D0:\n"
    "    mov r5, sp\n"
    "    ldrb r3, [r5, #0xb]\n"
    "    lsrs r0, r3, #2\n"
    "    ldrh r1, [r5, #0xc]\n"
    "    ldr r4, .LPlayerAction_2E608\n"
    "    ands r1, r4\n"
    "    lsls r1, r1, #6\n"
    "    orrs r1, r0\n"
    "    lsls r1, r1, #0x10\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #0xd\n"
    "    adds r1, r1, r0\n"
    "    lsrs r2, r1, #0x10\n"
    "    movs r0, #0x3f\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    movs r0, #3\n"
    "    ands r0, r3\n"
    "    orrs r0, r2\n"
    "    strb r0, [r5, #0xb]\n"
    "    lsrs r1, r1, #0x16\n"
    "    ands r1, r4\n"
    "    ldrh r2, [r5, #0xc]\n"
    "    ldr r0, .LPlayerAction_2E60C\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r5, #0xc]\n"
    "    b .LPlayerAction_2E62E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E608: .word 0x000003FF\n"
    ".LPlayerAction_2E60C: .word 0xFFFFFC00\n"
    ".LPlayerAction_2E610:\n"
    "    ldr r0, [sp, #8]\n"
    "    lsls r1, r0, #6\n"
    "    asrs r1, r1, #0x10\n"
    "    subs r1, #0x10\n"
    "    b .LPlayerAction_2E622\n"
    ".LPlayerAction_2E61A:\n"
    "    ldr r0, [sp, #8]\n"
    "    lsls r1, r0, #6\n"
    "    asrs r1, r1, #0x10\n"
    "    adds r1, #0x10\n"
    ".LPlayerAction_2E622:\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #6\n"
    "    ldr r2, .LPlayerAction_2E680\n"
    "    ands r2, r0\n"
    "    orrs r2, r1\n"
    "    str r2, [sp, #8]\n"
    ".LPlayerAction_2E62E:\n"
    "    ldrh r2, [r7, #4]\n"
    "    ldr r1, [r7]\n"
    "    add r4, sp, #0x14\n"
    "    ldr r3, [r1]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x34]\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #8]\n"
    "    lsls r0, r0, #6\n"
    "    asrs r5, r0, #0x13\n"
    "    mov r1, sp\n"
    "    ldrb r2, [r1, #0xb]\n"
    "    lsrs r2, r2, #2\n"
    "    ldrh r0, [r1, #0xc]\n"
    "    ldr r1, .LPlayerAction_2E684\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #6\n"
    "    orrs r0, r2\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r3, r0, #0x13\n"
    "    ldr r2, [sp, #0x14]\n"
    "    ldrh r0, [r4, #8]\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_2E688\n"
    "    cmp r5, r0\n"
    "    bhi .LPlayerAction_2E688\n"
    "    ldrh r1, [r4, #0xa]\n"
    "    cmp r3, r1\n"
    "    bhi .LPlayerAction_2E688\n"
    "    ldr r1, [r4, #4]\n"
    "    muls r0, r3, r0\n"
    "    adds r0, r0, r5\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2E678\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    ".LPlayerAction_2E678:\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r2, r0\n"
    "    b .LPlayerAction_2E68A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E680: .word 0xFC0003FF\n"
    ".LPlayerAction_2E684: .word 0x000003FF\n"
    ".LPlayerAction_2E688:\n"
    "    movs r0, #0\n"
    ".LPlayerAction_2E68A:\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E694\n"
    "    ldr r0, [r0]\n"
    "    lsrs r0, r0, #0x11\n"
    "    str r0, [sp, #0x6c]\n"
    ".LPlayerAction_2E694:\n"
    "    ldr r2, [sp, #0x6c]\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_2E6BC\n"
    ".LPlayerAction_2E69A:\n"
    "    ldr r0, [r7]\n"
    "    ldr r2, [r0]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r2, r3\n"
    "    add r1, sp, #0x60\n"
    "    movs r4, #0\n"
    "    ldr r5, [sp, #0x6c]\n"
    "    str r5, [sp, #0x60]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    strb r4, [r0]\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E6BC:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r5, r0, #0x18\n"
    "    cmp r5, #0\n"
    "    beq .LPlayerAction_2E6CE\n"
    "    b .LPlayerAction_2E8A8\n"
    ".LPlayerAction_2E6CE:\n"
    "    adds r0, r7, #0\n"
    "    bl CheckHeldItemPlacement\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2E77C\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2E6E2\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E6F0\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E6E2:\n"
    "    cmp r0, #2\n"
    "    bne .LPlayerAction_2E6E8\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E6E8:\n"
    "    cmp r0, #3\n"
    "    bne .LPlayerAction_2E6EE\n"
    "    b .LPlayerAction_2E81A\n"
    ".LPlayerAction_2E6EE:\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E6F0:\n"
    "    movs r0, #0xb\n"
    "    ldr r1, [sp, #0x7c]\n"
    "    strb r0, [r1]\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x88\n"
    "    movs r0, #0xa8\n"
    "    lsls r0, r0, #0xd\n"
    "    str r5, [r1, #4]\n"
    "    str r5, [r1, #8]\n"
    "    str r0, [r1, #0x14]\n"
    "    ldr r2, [sp, #0x78]\n"
    "    ldrb r4, [r2]\n"
    "    cmp r4, #1\n"
    "    beq .LPlayerAction_2E738\n"
    "    cmp r4, #1\n"
    "    bgt .LPlayerAction_2E716\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2E740\n"
    "    b .LPlayerAction_2E748\n"
    ".LPlayerAction_2E716:\n"
    "    cmp r4, #2\n"
    "    beq .LPlayerAction_2E720\n"
    "    cmp r4, #3\n"
    "    beq .LPlayerAction_2E72C\n"
    "    b .LPlayerAction_2E748\n"
    ".LPlayerAction_2E720:\n"
    "    ldr r0, .LPlayerAction_2E728\n"
    "    str r0, [r1, #0xc]\n"
    "    str r5, [r1, #0x10]\n"
    "    b .LPlayerAction_2E746\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E728: .word 0xFFFE5556\n"
    ".LPlayerAction_2E72C:\n"
    "    ldr r0, .LPlayerAction_2E734\n"
    "    str r0, [r1, #0xc]\n"
    "    str r5, [r1, #0x10]\n"
    "    b .LPlayerAction_2E746\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E734: .word 0x0001AAAA\n"
    ".LPlayerAction_2E738:\n"
    "    ldr r0, .LPlayerAction_2E73C\n"
    "    b .LPlayerAction_2E742\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E73C: .word 0xFFFE5556\n"
    ".LPlayerAction_2E740:\n"
    "    ldr r0, .LPlayerAction_2E778\n"
    ".LPlayerAction_2E742:\n"
    "    str r5, [r1, #0xc]\n"
    "    str r0, [r1, #0x10]\n"
    ".LPlayerAction_2E746:\n"
    "    str r5, [r1, #0x18]\n"
    ".LPlayerAction_2E748:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r3, #0xa6\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2E762\n"
    "    b .LPlayerAction_2E896\n"
    ".LPlayerAction_2E762:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E816\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2E762\n"
    "    b .LPlayerAction_2E896\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E778: .word 0x0001AAAA\n"
    ".LPlayerAction_2E77C:\n"
    "    movs r0, #0xd\n"
    "    ldr r1, [sp, #0x7c]\n"
    "    strb r0, [r1]\n"
    "    ldr r2, [sp, #0x78]\n"
    "    ldrb r4, [r2]\n"
    "    cmp r4, #1\n"
    "    beq .LPlayerAction_2E7C6\n"
    "    cmp r4, #1\n"
    "    bgt .LPlayerAction_2E794\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2E7D8\n"
    "    b .LPlayerAction_2E7EA\n"
    ".LPlayerAction_2E794:\n"
    "    cmp r4, #2\n"
    "    beq .LPlayerAction_2E79E\n"
    "    cmp r4, #3\n"
    "    beq .LPlayerAction_2E7B4\n"
    "    b .LPlayerAction_2E7EA\n"
    ".LPlayerAction_2E79E:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    ldr r1, .LPlayerAction_2E7B0\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r1, [r0, #4]\n"
    "    str r5, [r0, #8]\n"
    "    b .LPlayerAction_2E7E8\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E7B0: .word 0xFFF60000\n"
    ".LPlayerAction_2E7B4:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #0xc\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r1, [r0, #4]\n"
    "    str r5, [r0, #8]\n"
    "    b .LPlayerAction_2E7E8\n"
    ".LPlayerAction_2E7C6:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    ldr r1, .LPlayerAction_2E7D4\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r5, [r0, #4]\n"
    "    b .LPlayerAction_2E7E6\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E7D4: .word 0xFFF60000\n"
    ".LPlayerAction_2E7D8:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #0xc\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r4, [r0, #4]\n"
    ".LPlayerAction_2E7E6:\n"
    "    str r1, [r0, #8]\n"
    ".LPlayerAction_2E7E8:\n"
    "    str r2, [r0, #0x14]\n"
    ".LPlayerAction_2E7EA:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r3, #0xa6\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2E896\n"
    ".LPlayerAction_2E802:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E816\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2E802\n"
    "    b .LPlayerAction_2E896\n"
    ".LPlayerAction_2E816:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2E89A\n"
    ".LPlayerAction_2E81A:\n"
    "    movs r0, #0xc\n"
    "    ldr r5, [sp, #0x7c]\n"
    "    strb r0, [r5]\n"
    "    adds r0, r7, #0\n"
    "    bl HideHeldGraphic__11PlayerActor\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    ldr r4, [r7, #0x34]\n"
    "    ldr r0, .LPlayerAction_2E8A4\n"
    "    adds r4, r4, r0\n"
    "    add r0, sp, #8\n"
    "    adds r1, r7, #0\n"
    "    bl GetLocation__C7AEntity\n"
    "    adds r0, r4, #0\n"
    "    add r1, sp, #8\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x38]\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    movs r1, #0x4b\n"
    "    bl _call_via_r2\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E864\n"
    "    b .LPlayerAction_2E97A\n"
    ".LPlayerAction_2E864:\n"
    "    ldr r2, [sp, #0x78]\n"
    "    ldrb r1, [r2]\n"
    "    bl Throw__13DogBallEntityUi\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r3, #0xa6\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2E896\n"
    ".LPlayerAction_2E884:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E816\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2E884\n"
    ".LPlayerAction_2E896:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2E89A:\n"
    "    movs r1, #0x6c\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LPlayerAction_2E97A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E8A4: .word 0x00001CCC\n"
    ".LPlayerAction_2E8A8:\n"
    "    movs r0, #0xa\n"
    "    ldrsh r5, [r7, r0]\n"
    "    movs r2, #0xe\n"
    "    ldrsh r1, [r7, r2]\n"
    "    mov sl, r1\n"
    "    ldr r3, [sp, #0x78]\n"
    "    ldrb r4, [r3]\n"
    "    cmp r4, #1\n"
    "    beq .LPlayerAction_2E8CE\n"
    "    cmp r4, #1\n"
    "    bgt .LPlayerAction_2E8C4\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2E8D6\n"
    "    b .LPlayerAction_2E8E2\n"
    ".LPlayerAction_2E8C4:\n"
    "    cmp r4, #2\n"
    "    beq .LPlayerAction_2E8DC\n"
    "    cmp r4, #3\n"
    "    beq .LPlayerAction_2E8E0\n"
    "    b .LPlayerAction_2E8E2\n"
    ".LPlayerAction_2E8CE:\n"
    "    movs r0, #0x10\n"
    "    rsbs r0, r0, #0\n"
    "    add sl, r0\n"
    "    b .LPlayerAction_2E8E2\n"
    ".LPlayerAction_2E8D6:\n"
    "    movs r1, #0x10\n"
    "    add sl, r1\n"
    "    b .LPlayerAction_2E8E2\n"
    ".LPlayerAction_2E8DC:\n"
    "    subs r5, #0x10\n"
    "    b .LPlayerAction_2E8E2\n"
    ".LPlayerAction_2E8E0:\n"
    "    adds r5, #0x10\n"
    ".LPlayerAction_2E8E2:\n"
    "    add r0, sp, #8\n"
    "    bl __12RucksackItem\n"
    "    ldr r0, [r7]\n"
    "    ldr r2, [r0]\n"
    "    adds r2, #0xe0\n"
    "    str r2, [sp, #0x74]\n"
    "    ldrh r3, [r7, #4]\n"
    "    add r1, sp, #0xc\n"
    "    ldr r2, .LPlayerAction_2E98C\n"
    "    mov sb, r2\n"
    "    mov r2, sb\n"
    "    ands r3, r2\n"
    "    ldrh r4, [r1]\n"
    "    ldr r6, .LPlayerAction_2E990\n"
    "    adds r2, r6, #0\n"
    "    ands r2, r4\n"
    "    orrs r2, r3\n"
    "    strh r2, [r1]\n"
    "    lsls r5, r5, #0x10\n"
    "    lsrs r3, r5, #0x10\n"
    "    movs r2, #0x3f\n"
    "    mov ip, r2\n"
    "    ands r3, r2\n"
    "    lsls r3, r3, #2\n"
    "    str r3, [sp, #0x80]\n"
    "    ldrb r3, [r1, #1]\n"
    "    mov r8, r3\n"
    "    movs r4, #3\n"
    "    adds r2, r4, #0\n"
    "    mov r3, r8\n"
    "    ands r2, r3\n"
    "    ldr r3, [sp, #0x80]\n"
    "    orrs r2, r3\n"
    "    strb r2, [r1, #1]\n"
    "    lsrs r5, r5, #0x16\n"
    "    mov r2, sb\n"
    "    ands r5, r2\n"
    "    ldrh r3, [r1, #2]\n"
    "    adds r2, r6, #0\n"
    "    ands r2, r3\n"
    "    orrs r2, r5\n"
    "    strh r2, [r1, #2]\n"
    "    mov r5, sl\n"
    "    lsls r3, r5, #0x10\n"
    "    lsrs r2, r3, #0x10\n"
    "    mov r5, ip\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r5, [r1, #3]\n"
    "    ands r4, r5\n"
    "    orrs r4, r2\n"
    "    strb r4, [r1, #3]\n"
    "    lsrs r3, r3, #0x16\n"
    "    mov r2, sb\n"
    "    ands r3, r2\n"
    "    ldrh r2, [r1, #4]\n"
    "    ands r6, r2\n"
    "    orrs r6, r3\n"
    "    strh r6, [r1, #4]\n"
    "    ldr r5, [sp, #0x74]\n"
    "    ldr r3, [r5]\n"
    "    add r2, sp, #8\n"
    "    bl _call_via_r3\n"
    "    add r0, sp, #8\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2E97A\n"
    "    adds r0, r7, #0\n"
    "    add r1, sp, #8\n"
    "    movs r2, #0\n"
    "    bl PickUpRucksackItem__11PlayerActorRC12RucksackItemb\n"
    ".LPlayerAction_2E97A:\n"
    "    add sp, #0x84\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2E98C: .word 0x000003FF\n"
    ".LPlayerAction_2E990: .word 0xFFFFFC00\n"
    "\n"
    "    thumb_func_start UpdateIdlePlayerInput\n"
    "UpdateIdlePlayerInput:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x14\n"
    "    adds r7, r0, #0\n"
    "    mov sb, r1\n"
    "    adds r0, #0xc0\n"
    "    movs r2, #0\n"
    "    strb r2, [r0]\n"
    "    subs r0, #0x46\n"
    "    strb r2, [r0]\n"
    "    adds r3, r7, #0\n"
    "    adds r3, #0xc3\n"
    "    ldrb r1, [r3]\n"
    "    adds r4, r1, #0\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2E9D4\n"
    "    subs r0, #0x3e\n"
    "    strb r1, [r0]\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xa6\n"
    "    movs r0, #0\n"
    "    strh r2, [r1]\n"
    "    strb r0, [r3]\n"
    "    ldr r0, [r7, #0x14]\n"
    "    ldr r1, [r0, #0x6c]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    b .LPlayerAction_2EE70\n"
    ".LPlayerAction_2E9D4:\n"
    "    adds r0, r7, #0\n"
    "    bl IsActorTerrainBlocked\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2E9EE\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3c\n"
    "    movs r1, #0x35\n"
    "    strb r1, [r0]\n"
    "    adds r0, #0x6a\n"
    "    strh r4, [r0]\n"
    "    b .LPlayerAction_2EE70\n"
    ".LPlayerAction_2E9EE:\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r4, r0, #0\n"
    "    adds r4, #0x54\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EA02\n"
    "    b .LPlayerAction_2EB36\n"
    ".LPlayerAction_2EA02:\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #5\n"
    "    beq .LPlayerAction_2EA0E\n"
    "    b .LPlayerAction_2EB36\n"
    ".LPlayerAction_2EA0E:\n"
    "    adds r0, r4, #0\n"
    "    bl GetHeldActorGraphicIndex\n"
    "    adds r1, r0, #0\n"
    "    ldr r0, .LPlayerAction_2EA34\n"
    "    cmp r1, r0\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    cmp r1, r0\n"
    "    bgt .LPlayerAction_2EA4C\n"
    "    cmp r1, #0x6b\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    cmp r1, #0x6b\n"
    "    bgt .LPlayerAction_2EA38\n"
    "    cmp r1, #0xb\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    cmp r1, #0x62\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    b .LPlayerAction_2EB36\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2EA34: .word 0x00000155\n"
    ".LPlayerAction_2EA38:\n"
    "    cmp r1, #0xf7\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    cmp r1, #0xf7\n"
    "    bgt .LPlayerAction_2EA46\n"
    "    cmp r1, #0xd6\n"
    "    beq .LPlayerAction_2EB16\n"
    "    b .LPlayerAction_2EB36\n"
    ".LPlayerAction_2EA46:\n"
    "    movs r0, #0x91\n"
    "    lsls r0, r0, #1\n"
    "    b .LPlayerAction_2EA86\n"
    ".LPlayerAction_2EA4C:\n"
    "    movs r0, #0xc6\n"
    "    lsls r0, r0, #1\n"
    "    cmp r1, r0\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    cmp r1, r0\n"
    "    bgt .LPlayerAction_2EA70\n"
    "    subs r0, #0x25\n"
    "    cmp r1, r0\n"
    "    beq .LPlayerAction_2EB16\n"
    "    cmp r1, r0\n"
    "    bgt .LPlayerAction_2EA6A\n"
    "    subs r0, #8\n"
    "    cmp r1, r0\n"
    "    beq .LPlayerAction_2EA94\n"
    "    b .LPlayerAction_2EB36\n"
    ".LPlayerAction_2EA6A:\n"
    "    movs r0, #0xc0\n"
    "    lsls r0, r0, #1\n"
    "    b .LPlayerAction_2EA7E\n"
    ".LPlayerAction_2EA70:\n"
    "    movs r0, #0xd3\n"
    "    lsls r0, r0, #1\n"
    "    cmp r1, r0\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    cmp r1, r0\n"
    "    bgt .LPlayerAction_2EA84\n"
    "    subs r0, #0x15\n"
    ".LPlayerAction_2EA7E:\n"
    "    cmp r1, r0\n"
    "    beq .LPlayerAction_2EB0C\n"
    "    b .LPlayerAction_2EB36\n"
    ".LPlayerAction_2EA84:\n"
    "    ldr r0, .LPlayerAction_2EA8C\n"
    ".LPlayerAction_2EA86:\n"
    "    cmp r1, r0\n"
    "    beq .LPlayerAction_2EB16\n"
    "    b .LPlayerAction_2EB36\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2EA8C: .word 0x000001CD\n"
    ".LPlayerAction_2EA90:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2EAD8\n"
    ".LPlayerAction_2EA94:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    movs r3, #0x3c\n"
    "    adds r3, r3, r7\n"
    "    mov sb, r3\n"
    "    adds r6, r7, #0\n"
    "    adds r6, #0xa6\n"
    "    movs r0, #0x88\n"
    "    adds r0, r0, r7\n"
    "    mov r8, r0\n"
    "    movs r1, #0x3d\n"
    "    adds r1, r1, r7\n"
    "    mov sl, r1\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2EAD4\n"
    ".LPlayerAction_2EAC2:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EA90\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2EAC2\n"
    ".LPlayerAction_2EAD4:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2EAD8:\n"
    "    movs r1, #0xb6\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    ldr r0, .LPlayerAction_2EB08\n"
    "    movs r2, #0\n"
    "    movs r1, #0x88\n"
    "    lsls r1, r1, #0xd\n"
    "    mov r3, r8\n"
    "    str r0, [r3, #4]\n"
    "    str r2, [r3, #8]\n"
    "    str r1, [r3, #0x14]\n"
    "    movs r0, #0x2f\n"
    "    mov r1, sb\n"
    "    strb r0, [r1]\n"
    "    strh r2, [r6]\n"
    "    movs r0, #0x78\n"
    "    mov r2, sl\n"
    "    strb r0, [r2]\n"
    "    b .LPlayerAction_2EE70\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2EB08: .word 0xFFF80000\n"
    ".LPlayerAction_2EB0C:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r2, #0\n"
    "    movs r0, #0x38\n"
    "    b .LPlayerAction_2EB1E\n"
    ".LPlayerAction_2EB16:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r2, #0\n"
    "    movs r0, #0x39\n"
    ".LPlayerAction_2EB1E:\n"
    "    strb r0, [r1]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xa6\n"
    "    strh r2, [r0]\n"
    "    adds r1, #1\n"
    "    movs r0, #0x1e\n"
    "    strb r0, [r1]\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    b .LPlayerAction_2EE70\n"
    ".LPlayerAction_2EB36:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3e\n"
    "    ldrb r5, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r5, #0\n"
    "    bne .LPlayerAction_2EB70\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EB70\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xa6\n"
    "    ldrh r2, [r0]\n"
    "    movs r1, #0x96\n"
    "    lsls r1, r1, #2\n"
    "    adds r6, r0, #0\n"
    "    cmp r2, r1\n"
    "    bls .LPlayerAction_2EB6A\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #0x17\n"
    "    strb r0, [r1]\n"
    "    strh r5, [r6]\n"
    "    b .LPlayerAction_2EE70\n"
    ".LPlayerAction_2EB6A:\n"
    "    adds r0, r2, #1\n"
    "    strh r0, [r6]\n"
    "    b .LPlayerAction_2EB7A\n"
    ".LPlayerAction_2EB70:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xa6\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    adds r6, r1, #0\n"
    ".LPlayerAction_2EB7A:\n"
    "    mov r3, r8\n"
    "    ldrb r1, [r3]\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2EB8A\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc4\n"
    "    strb r1, [r0]\n"
    "    b .LPlayerAction_2EB9C\n"
    ".LPlayerAction_2EB8A:\n"
    "    cmp r1, #0\n"
    "    blt .LPlayerAction_2EB9C\n"
    "    cmp r1, #2\n"
    "    bgt .LPlayerAction_2EB9C\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xc4\n"
    "    ldrb r0, [r1]\n"
    "    adds r0, #1\n"
    "    strb r0, [r1]\n"
    ".LPlayerAction_2EB9C:\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x10]\n"
    "    str r2, [sp, #0xc]\n"
    "    mov r0, sb\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EBB2\n"
    "    ldrh r0, [r0]\n"
    "    str r0, [sp, #0x10]\n"
    "    mov r1, sb\n"
    "    ldrh r0, [r1, #4]\n"
    "    str r0, [sp, #0xc]\n"
    ".LPlayerAction_2EBB2:\n"
    "    mov r3, r8\n"
    "    strb r2, [r3]\n"
    "    add r4, sp, #0xc\n"
    "    ldrb r3, [r4]\n"
    "    movs r5, #1\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r3\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2EBCE\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r5, [r0]\n"
    "    strh r2, [r6]\n"
    "    b .LPlayerAction_2ED36\n"
    ".LPlayerAction_2EBCE:\n"
    "    movs r2, #2\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r3\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r3, r0, #0x18\n"
    "    cmp r3, #0\n"
    "    beq .LPlayerAction_2EBFC\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x3c\n"
    "    strb r2, [r0]\n"
    "    strh r1, [r6]\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2EBF4\n"
    "    b .LPlayerAction_2ED36\n"
    ".LPlayerAction_2EBF4:\n"
    "    adds r0, r7, #0\n"
    "    bl InitializeToolCharge__11PlayerActor\n"
    "    b .LPlayerAction_2ED36\n"
    ".LPlayerAction_2EBFC:\n"
    "    ldrb r1, [r4, #1]\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EC12\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x3c\n"
    "    movs r0, #3\n"
    "    strb r0, [r1]\n"
    "    strh r3, [r6]\n"
    "    b .LPlayerAction_2ED36\n"
    ".LPlayerAction_2EC12:\n"
    "    ldr r1, [sp, #0x10]\n"
    "    lsls r2, r1, #0x19\n"
    "    lsrs r2, r2, #0x1f\n"
    "    lsls r0, r1, #0x18\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r2, r0\n"
    "    lsls r0, r1, #0x1a\n"
    "    lsrs r0, r0, #0x1f\n"
    "    orrs r0, r2\n"
    "    lsls r2, r1, #0x1b\n"
    "    lsrs r2, r2, #0x1f\n"
    "    orrs r2, r0\n"
    "    lsls r1, r1, #0x17\n"
    "    lsrs r1, r1, #0x1f\n"
    "    orrs r1, r2\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2EC36\n"
    "    b .LPlayerAction_2ED36\n"
    ".LPlayerAction_2EC36:\n"
    "    adds r2, r7, #0\n"
    "    adds r2, #0x20\n"
    "    ldrb r5, [r2]\n"
    "    adds r4, r5, #0\n"
    "    add r1, sp, #0x10\n"
    "    ldrb r3, [r1]\n"
    "    movs r0, #0x20\n"
    "    ands r0, r3\n"
    "    adds r6, r2, #0\n"
    "    mov sb, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EC52\n"
    "    movs r5, #2\n"
    "    b .LPlayerAction_2EC74\n"
    ".LPlayerAction_2EC52:\n"
    "    movs r0, #0x10\n"
    "    ands r0, r3\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EC5E\n"
    "    movs r5, #3\n"
    "    b .LPlayerAction_2EC74\n"
    ".LPlayerAction_2EC5E:\n"
    "    movs r0, #0x40\n"
    "    ands r0, r3\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EC6A\n"
    "    movs r5, #1\n"
    "    b .LPlayerAction_2EC74\n"
    ".LPlayerAction_2EC6A:\n"
    "    movs r0, #0x80\n"
    "    ands r0, r3\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EC74\n"
    "    movs r5, #0\n"
    ".LPlayerAction_2EC74:\n"
    "    cmp r5, r4\n"
    "    beq .LPlayerAction_2ECA4\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xb3\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    movs r4, #0x2b\n"
    ".LPlayerAction_2EC82:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_2EC9E\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x40]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    ".LPlayerAction_2EC9E:\n"
    "    adds r4, #1\n"
    "    cmp r4, #0x45\n"
    "    bls .LPlayerAction_2EC82\n"
    ".LPlayerAction_2ECA4:\n"
    "    ldrb r0, [r6]\n"
    "    cmp r0, r5\n"
    "    beq .LPlayerAction_2ECB2\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r5, #0\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    ".LPlayerAction_2ECB2:\n"
    "    ldrb r2, [r6]\n"
    "    cmp r2, #1\n"
    "    beq .LPlayerAction_2ECD6\n"
    "    cmp r2, #1\n"
    "    bgt .LPlayerAction_2ECC2\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_2ECDC\n"
    "    b .LPlayerAction_2ECCA\n"
    ".LPlayerAction_2ECC2:\n"
    "    cmp r2, #2\n"
    "    beq .LPlayerAction_2ECCA\n"
    "    cmp r2, #3\n"
    "    beq .LPlayerAction_2ECD0\n"
    ".LPlayerAction_2ECCA:\n"
    "    movs r2, #0xff\n"
    "    movs r4, #0\n"
    "    b .LPlayerAction_2ECE0\n"
    ".LPlayerAction_2ECD0:\n"
    "    movs r2, #1\n"
    "    movs r4, #0\n"
    "    b .LPlayerAction_2ECE0\n"
    ".LPlayerAction_2ECD6:\n"
    "    movs r2, #0\n"
    "    movs r4, #0xff\n"
    "    b .LPlayerAction_2ECE0\n"
    ".LPlayerAction_2ECDC:\n"
    "    movs r2, #0\n"
    "    movs r4, #1\n"
    ".LPlayerAction_2ECE0:\n"
    "    ldr r0, [r7, #0x34]\n"
    "    ldr r1, .LPlayerAction_2ED00\n"
    "    adds r0, r0, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1f\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2ED04\n"
    "    mov r3, sb\n"
    "    ldrb r1, [r3, #1]\n"
    "    movs r3, #1\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2ED26\n"
    "    b .LPlayerAction_2ED12\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2ED00: .word 0x00002210\n"
    ".LPlayerAction_2ED04:\n"
    "    mov r3, sb\n"
    "    ldrb r1, [r3, #1]\n"
    "    movs r3, #1\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2ED26\n"
    ".LPlayerAction_2ED12:\n"
    "    movs r0, #2\n"
    "    mov r1, r8\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r2, #0x19\n"
    "    lsrs r2, r0, #0x18\n"
    "    lsls r0, r4, #0x19\n"
    "    lsrs r4, r0, #0x18\n"
    "    b .LPlayerAction_2ED2A\n"
    ".LPlayerAction_2ED22:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2EDC2\n"
    ".LPlayerAction_2ED26:\n"
    "    mov r0, r8\n"
    "    strb r3, [r0]\n"
    ".LPlayerAction_2ED2A:\n"
    "    lsls r0, r2, #0x18\n"
    "    asrs r0, r0, #8\n"
    "    str r0, [r7, #0x18]\n"
    "    lsls r0, r4, #0x18\n"
    "    asrs r0, r0, #8\n"
    "    str r0, [r7, #0x1c]\n"
    ".LPlayerAction_2ED36:\n"
    "    ldr r1, .LPlayerAction_2EDCC\n"
    "    mov r0, sp\n"
    "    movs r2, #3\n"
    "    bl memcpy\n"
    "    mov r1, r8\n"
    "    ldrb r0, [r1]\n"
    "    add r0, sp\n"
    "    ldrb r1, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2EE42\n"
    "    adds r2, r7, #0\n"
    "    adds r2, #0xc4\n"
    "    ldrb r0, [r2]\n"
    "    cmp r0, r1\n"
    "    blo .LPlayerAction_2EE42\n"
    "    movs r0, #0\n"
    "    strb r0, [r2]\n"
    "    ldr r6, [r7]\n"
    "    ldr r4, [r6]\n"
    "    movs r2, #0x90 @ GameObject::CanLeaveFootprints\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r4, r2\n"
    "    add r5, sp, #4\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r7, #0\n"
    "    bl GetLocation__C7AEntity\n"
    "    ldr r2, [r4]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r5, #0\n"
    "    bl _call_via_r2\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EE0E\n"
    "    ldr r0, [r7, #0x10]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2ED88\n"
    "    bl UpdatePlayerFootstepEffect\n"
    ".LPlayerAction_2ED88:\n"
    "    ldr r0, [r7, #0x34]\n"
    "    adds r0, #0x10\n"
    "    bl GetCalendarEffectiveSeason\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_2EDD4\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r3, #0xa6\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2EDBE\n"
    ".LPlayerAction_2EDAC:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2ED22\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2EDAC\n"
    ".LPlayerAction_2EDBE:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2EDC2:\n"
    "    movs r1, #0xd0\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LPlayerAction_2EE42\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2EDCC: .word gPlayerFootstepIntervalsByMovementMode\n"
    ".LPlayerAction_2EDD0:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2EE02\n"
    ".LPlayerAction_2EDD4:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2EDFE\n"
    ".LPlayerAction_2EDEC:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EDD0\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2EDEC\n"
    ".LPlayerAction_2EDFE:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2EE02:\n"
    "    movs r1, #0xd1\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LPlayerAction_2EE42\n"
    ".LPlayerAction_2EE0A:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2EE3C\n"
    ".LPlayerAction_2EE0E:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r3, #0xa6\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2EE38\n"
    ".LPlayerAction_2EE26:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EE0A\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2EE26\n"
    ".LPlayerAction_2EE38:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2EE3C:\n"
    "    movs r1, #0xd0\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    ".LPlayerAction_2EE42:\n"
    "    movs r1, #0\n"
    "    ldrh r0, [r7, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2EE4C\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2EE4C:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2EE70\n"
    "    mov r1, r8\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #1\n"
    "    bne .LPlayerAction_2EE60\n"
    "    adds r0, r7, #0\n"
    "    bl UpdatePlayerPedometer\n"
    "    b .LPlayerAction_2EE70\n"
    ".LPlayerAction_2EE60:\n"
    "    cmp r0, #2\n"
    "    bne .LPlayerAction_2EE70\n"
    "    adds r0, r7, #0\n"
    "    bl UpdatePlayerPedometer\n"
    "    adds r0, r7, #0\n"
    "    bl UpdatePlayerPedometer\n"
    ".LPlayerAction_2EE70:\n"
    "    add sp, #0x14\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "\n"
    "    thumb_func_start UpdateAction__11PlayerActorP18HardwareInputStateb\n"
    "UpdateAction__11PlayerActorP18HardwareInputStateb: @ 0x0802EE80\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x18c\n"
    "    mov sl, r0\n"
    "    adds r4, r1, #0\n"
    "    lsls r2, r2, #0x18\n"
    "    lsrs r2, r2, #0x18\n"
    "    movs r3, #0\n"
    "    str r3, [r0, #0x18]\n"
    "    str r3, [r0, #0x1c]\n"
    "    mov r1, sl\n"
    "    adds r1, #0xc5\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2EEAA\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    movs r4, #0\n"
    ".LPlayerAction_2EEAA:\n"
    "    mov r1, sl\n"
    "    adds r1, #0xc1\n"
    "    strb r3, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x3c\n"
    "    ldrb r3, [r0]\n"
    "    adds r5, r1, #0\n"
    "    str r0, [sp, #0x13c]\n"
    "    cmp r3, #0x39\n"
    "    bls .LPlayerAction_2EEC2\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2EEC2:\n"
    "    lsls r0, r3, #2\n"
    "    ldr r1, .LPlayerAction_2EECC\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2EECC: .word .LPlayerAction_2EED0\n"
    ".LPlayerAction_2EED0: @ jump table\n"
    "    .word .LPlayerAction_2EFB8 @ case 0\n"
    "    .word .LPlayerAction_2EFCC @ case 1\n"
    "    .word .LPlayerAction_2EFD8 @ case 2\n"
    "    .word .LPlayerAction_2EFE4 @ case 3\n"
    "    .word .LPlayerAction_2EFF8 @ case 4\n"
    "    .word .LPlayerAction_2F004 @ case 5\n"
    "    .word .LPlayerAction_2F010 @ case 6\n"
    "    .word .LPlayerAction_2F02A @ case 7\n"
    "    .word .LPlayerAction_2F036 @ case 8\n"
    "    .word .LPlayerAction_2F9A8 @ case 9\n"
    "    .word .LPlayerAction_2F7C4 @ case 10\n"
    "    .word .LPlayerAction_2F618 @ case 11\n"
    "    .word .LPlayerAction_2F12A @ case 12\n"
    "    .word .LPlayerAction_2F15C @ case 13\n"
    "    .word .LPlayerAction_2F0C6 @ case 14\n"
    "    .word .LPlayerAction_31826 @ case 15\n"
    "    .word .LPlayerAction_31826 @ case 16\n"
    "    .word .LPlayerAction_317F8 @ case 17\n"
    "    .word .LPlayerAction_316CA @ case 18\n"
    "    .word .LPlayerAction_316E4 @ case 19\n"
    "    .word .LPlayerAction_3173A @ case 20\n"
    "    .word .LPlayerAction_3161A @ case 21\n"
    "    .word .LPlayerAction_31634 @ case 22\n"
    "    .word .LPlayerAction_31750 @ case 23\n"
    "    .word .LPlayerAction_31826 @ case 24\n"
    "    .word .LPlayerAction_30FD2 @ case 25\n"
    "    .word .LPlayerAction_3145A @ case 26\n"
    "    .word .LPlayerAction_3142C @ case 27\n"
    "    .word .LPlayerAction_3127A @ case 28\n"
    "    .word .LPlayerAction_31416 @ case 29\n"
    "    .word .LPlayerAction_30BE4 @ case 30\n"
    "    .word .LPlayerAction_30C76 @ case 31\n"
    "    .word .LPlayerAction_30CEE @ case 32\n"
    "    .word .LPlayerAction_30F88 @ case 33\n"
    "    .word .LPlayerAction_31774 @ case 34\n"
    "    .word .LPlayerAction_317CC @ case 35\n"
    "    .word .LPlayerAction_3183C @ case 36\n"
    "    .word .LPlayerAction_3183C @ case 37\n"
    "    .word .LPlayerAction_3183C @ case 38\n"
    "    .word .LPlayerAction_3183C @ case 39\n"
    "    .word .LPlayerAction_3183C @ case 40\n"
    "    .word .LPlayerAction_3183C @ case 41\n"
    "    .word .LPlayerAction_31854 @ case 42\n"
    "    .word .LPlayerAction_31CA2 @ case 43\n"
    "    .word .LPlayerAction_31916 @ case 44\n"
    "    .word .LPlayerAction_31890 @ case 45\n"
    "    .word .LPlayerAction_319F8 @ case 46\n"
    "    .word .LPlayerAction_31A18 @ case 47\n"
    "    .word .LPlayerAction_31A4A @ case 48\n"
    "    .word .LPlayerAction_31AA0 @ case 49\n"
    "    .word .LPlayerAction_31ABE @ case 50\n"
    "    .word .LPlayerAction_31B14 @ case 51\n"
    "    .word .LPlayerAction_31C1E @ case 52\n"
    "    .word .LPlayerAction_31C42 @ case 53\n"
    "    .word .LPlayerAction_31B2E @ case 54\n"
    "    .word .LPlayerAction_31BA4 @ case 55\n"
    "    .word .LPlayerAction_31B4C @ case 56\n"
    "    .word .LPlayerAction_31BC8 @ case 57\n"
    ".LPlayerAction_2EFB8:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdateIdlePlayerInput\n"
    "    movs r1, #0\n"
    "    ldr r2, [sp, #0x13c]\n"
    "    ldrb r0, [r2]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2F024\n"
    "    b .LPlayerAction_2F022\n"
    ".LPlayerAction_2EFCC:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdatePlayerPrimaryActionInput\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2EFD8:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdatePlayerToolChargeInput\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2EFE4:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdatePlayerItemShortcutInput\n"
    "    movs r1, #0\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #3\n"
    "    bne .LPlayerAction_2F024\n"
    "    b .LPlayerAction_2F022\n"
    ".LPlayerAction_2EFF8:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdatePlayerRucksackInput\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F004:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdateToolSelectionInput__11PlayerActorP18HardwareInputState\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F010:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdateEmoteInput__11PlayerActorP18HardwareInputState\n"
    "    movs r1, #0\n"
    "    ldr r4, [sp, #0x13c]\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #6\n"
    "    bne .LPlayerAction_2F024\n"
    ".LPlayerAction_2F022:\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2F024:\n"
    "    strb r1, [r5]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F02A:\n"
    "    mov r0, sl\n"
    "    adds r1, r4, #0\n"
    "    bl UpdateMountedPlayerInput\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F036:\n"
    "    mov r5, sl\n"
    "    adds r5, #0xc3\n"
    "    ldrb r0, [r5]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F074\n"
    "    cmp r0, #0x2a\n"
    "    bne .LPlayerAction_2F070\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r2, [r0]\n"
    "    movs r7, #0xa0\n"
    "    lsls r7, r7, #1\n"
    "    adds r2, r2, r7\n"
    "    add r1, sp, #0x30\n"
    "    ldr r3, .LPlayerAction_2F06C\n"
    "    movs r4, #0\n"
    "    str r3, [sp, #0x30]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #2\n"
    "    bl _call_via_r3\n"
    "    strb r4, [r5]\n"
    "    ldr r0, [r6, #0x14]\n"
    "    ldr r1, [r0, #0x6c]\n"
    "    bl .LPlayerAction_31C3A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F06C: .word 0x000002B6\n"
    ".LPlayerAction_2F070:\n"
    "    movs r0, #0\n"
    "    strb r0, [r5]\n"
    ".LPlayerAction_2F074:\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2F09A\n"
    "    ldrh r0, [r4, #8]\n"
    "    movs r1, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F09A\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r2, r3\n"
    "    add r1, sp, #0x38\n"
    "    movs r3, #0x56\n"
    "    movs r4, #0\n"
    "    str r3, [sp, #0x38]\n"
    "    bl .LPlayerAction_2F990\n"
    ".LPlayerAction_2F09A:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F0A8\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    ".LPlayerAction_2F0A8:\n"
    "    cmp r2, #0\n"
    "    bne .LPlayerAction_2F0B0\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F0B0:\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x14]\n"
    "    movs r2, #1\n"
    "    rsbs r2, r2, #0\n"
    "    ldr r3, [r0, #0x64]\n"
    "    mov r0, sl\n"
    "    movs r1, #1\n"
    "    bl _call_via_r3\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F0C6:\n"
    "    movs r1, #0\n"
    "    mov r5, sl\n"
    "    ldrh r0, [r5, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2F0D2\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2F0D2:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2F0DA\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F0DA:\n"
    "    movs r0, #0\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r0, [r6]\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r4, r0, #0\n"
    "    adds r4, #0x54\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F0F8\n"
    "    bl .LPlayerAction_31B0C\n"
    ".LPlayerAction_2F0F8:\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #1\n"
    "    bne .LPlayerAction_2F11C\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x40\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C7Article\n"
    "    cmp r0, #0x35\n"
    "    bne .LPlayerAction_2F11C\n"
    "    ldr r0, [r7, #0x38]\n"
    "    bl ClearDogBallOwnership__6Farmer\n"
    ".LPlayerAction_2F11C:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    bl .LPlayerAction_31B0C\n"
    ".LPlayerAction_2F12A:\n"
    "    movs r1, #0\n"
    "    mov r2, sl\n"
    "    ldrh r0, [r2, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2F136\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2F136:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2F13E\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F13E:\n"
    "    movs r2, #0\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    strb r2, [r3]\n"
    "    mov r1, sl\n"
    "    adds r1, #0xa8\n"
    "    movs r0, #1\n"
    "    str r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb0\n"
    "    strb r2, [r0]\n"
    "    adds r1, #4\n"
    "    movs r0, #0x35\n"
    "    str r0, [r1]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F15C:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2F168\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2F168:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2F170\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F170:\n"
    "    movs r0, #0\n"
    "    ldr r5, [sp, #0x13c]\n"
    "    strb r0, [r5]\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r4, r0, #0\n"
    "    adds r4, #0x54\n"
    "    movs r0, #0xa\n"
    "    ldrsh r7, [r6, r0]\n"
    "    movs r2, #0xe\n"
    "    ldrsh r1, [r6, r2]\n"
    "    str r1, [sp, #0xec]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2F1A6\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2F19C\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F1AE\n"
    "    b .LPlayerAction_2F1BC\n"
    ".LPlayerAction_2F19C:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_2F1B6\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_2F1BA\n"
    "    b .LPlayerAction_2F1BC\n"
    ".LPlayerAction_2F1A6:\n"
    "    ldr r3, [sp, #0xec]\n"
    "    subs r3, #0x10\n"
    "    str r3, [sp, #0xec]\n"
    "    b .LPlayerAction_2F1BC\n"
    ".LPlayerAction_2F1AE:\n"
    "    ldr r5, [sp, #0xec]\n"
    "    adds r5, #0x10\n"
    "    str r5, [sp, #0xec]\n"
    "    b .LPlayerAction_2F1BC\n"
    ".LPlayerAction_2F1B6:\n"
    "    subs r7, #0x10\n"
    "    b .LPlayerAction_2F1BC\n"
    ".LPlayerAction_2F1BA:\n"
    "    adds r7, #0x10\n"
    ".LPlayerAction_2F1BC:\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #5\n"
    "    bls .LPlayerAction_2F1CA\n"
    "    bl .LPlayerAction_31B0C\n"
    ".LPlayerAction_2F1CA:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_2F1D4\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F1D4: .word .LPlayerAction_2F1D8\n"
    ".LPlayerAction_2F1D8: @ jump table\n"
    "    .word .LPlayerAction_31B0C @ case 0\n"
    "    .word .LPlayerAction_2F1F0 @ case 1\n"
    "    .word .LPlayerAction_2F294 @ case 2\n"
    "    .word .LPlayerAction_2F3DC @ case 3\n"
    "    .word .LPlayerAction_2F57A @ case 4\n"
    "    .word .LPlayerAction_31B0C @ case 5\n"
    ".LPlayerAction_2F1F0:\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    mov r6, sp\n"
    "    adds r6, #0x41\n"
    "    str r6, [sp, #0x128]\n"
    "    strb r0, [r6]\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0]\n"
    "    adds r1, #0xe4\n"
    "    str r1, [sp, #0xf0]\n"
    "    ldrh r2, [r2, #4]\n"
    "    mov r6, sp\n"
    "    ldr r3, .LPlayerAction_2F28C\n"
    "    mov sb, r3\n"
    "    mov r4, sb\n"
    "    ands r2, r4\n"
    "    ldrh r3, [r6]\n"
    "    ldr r5, .LPlayerAction_2F290\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strh r1, [r6]\n"
    "    lsls r4, r7, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r7, #0x3f\n"
    "    mov ip, r7\n"
    "    mov r1, ip\n"
    "    ands r2, r1\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r3, [r6, #1]\n"
    "    mov r8, r3\n"
    "    movs r3, #3\n"
    "    adds r1, r3, #0\n"
    "    mov r7, r8\n"
    "    ands r1, r7\n"
    "    orrs r1, r2\n"
    "    strb r1, [r6, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r1, sb\n"
    "    ands r4, r1\n"
    "    ldrh r2, [r6, #2]\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r6, #2]\n"
    "    ldr r4, [sp, #0xec]\n"
    "    lsls r2, r4, #0x10\n"
    "    lsrs r1, r2, #0x10\n"
    "    mov r7, ip\n"
    "    ands r1, r7\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r4, [r6, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r1\n"
    "    strb r3, [r6, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r1, sb\n"
    "    ands r2, r1\n"
    "    ldrh r1, [r6, #4]\n"
    "    ands r5, r1\n"
    "    orrs r5, r2\n"
    "    strh r5, [r6, #4]\n"
    "    ldr r2, [sp, #0xf0]\n"
    "    ldr r3, [r2]\n"
    "    mov r1, sp\n"
    "    ldr r2, [sp, #0x128]\n"
    "    bl _call_via_r3\n"
    "    bl .LPlayerAction_31B0C\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F28C: .word 0x000003FF\n"
    ".LPlayerAction_2F290: .word 0xFFFFFC00\n"
    ".LPlayerAction_2F294:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x34]\n"
    "    ldr r5, .LPlayerAction_2F37C\n"
    "    adds r5, r0, r5\n"
    "    str r5, [sp, #0xf4]\n"
    "    ldrh r1, [r4, #4]\n"
    "    mov r5, sp\n"
    "    ldr r6, .LPlayerAction_2F380\n"
    "    mov r8, r6\n"
    "    mov r0, r8\n"
    "    ands r1, r0\n"
    "    ldrh r2, [r5]\n"
    "    ldr r4, .LPlayerAction_2F384\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r5]\n"
    "    lsls r3, r7, #0x10\n"
    "    lsrs r1, r3, #0x10\n"
    "    movs r2, #0x3f\n"
    "    mov sb, r2\n"
    "    ands r1, r2\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r6, [r5, #1]\n"
    "    movs r2, #3\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r6\n"
    "    orrs r0, r1\n"
    "    strb r0, [r5, #1]\n"
    "    lsrs r3, r3, #0x16\n"
    "    mov r6, r8\n"
    "    ands r3, r6\n"
    "    ldrh r1, [r5, #2]\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r5, #2]\n"
    "    ldr r7, [sp, #0xec]\n"
    "    lsls r1, r7, #0x10\n"
    "    lsrs r0, r1, #0x10\n"
    "    mov r3, sb\n"
    "    ands r0, r3\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r3, [r5, #3]\n"
    "    ands r2, r3\n"
    "    orrs r2, r0\n"
    "    strb r2, [r5, #3]\n"
    "    lsrs r1, r1, #0x16\n"
    "    ands r1, r6\n"
    "    ldrh r0, [r5, #4]\n"
    "    ands r4, r0\n"
    "    orrs r4, r1\n"
    "    strh r4, [r5, #4]\n"
    "    add r4, sp, #8\n"
    "    movs r5, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    strb r5, [r4, #6]\n"
    "    ldr r0, [sp, #0xf4]\n"
    "    adds r1, r4, #0\n"
    "    bl SetLocation__5ActorRC13ActorLocation\n"
    "    ldr r0, [sp, #0xf4]\n"
    "    bl HasBeenTalkedTo__C6Animal\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r6, r0, #0x18\n"
    "    cmp r6, #0\n"
    "    beq .LPlayerAction_2F340\n"
    "    ldr r0, [sp, #0xf4]\n"
    "    bl SetTalkedTo__6Animal\n"
    "    ldr r0, [sp, #0xf4]\n"
    "    movs r1, #1\n"
    "    bl AddAffection__6Animali\n"
    ".LPlayerAction_2F340:\n"
    "    mov r4, sl\n"
    "    ldr r5, [r4]\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x38]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x2b\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x2b\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #0\n"
    "    bne .LPlayerAction_2F366\n"
    "    bl .LPlayerAction_31B0C\n"
    ".LPlayerAction_2F366:\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x14]\n"
    "    ldr r1, [r0, #0x28]\n"
    "    mov r0, sl\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F38C\n"
    "    b .LPlayerAction_2F4D6\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F37C: .word 0x00001C70\n"
    ".LPlayerAction_2F380: .word 0x000003FF\n"
    ".LPlayerAction_2F384: .word 0xFFFFFC00\n"
    ".LPlayerAction_2F388:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_2F3D6\n"
    ".LPlayerAction_2F38C:\n"
    "    ldr r0, [r4, #0x14]\n"
    "    adds r0, #0x88\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x3c\n"
    "    bl _call_via_r2\n"
    "    cmp r6, #0\n"
    "    beq .LPlayerAction_2F3A8\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #1\n"
    "    movs r2, #0\n"
    "    bl StartActorSpriteEffect\n"
    ".LPlayerAction_2F3A8:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xa6\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2F3D2\n"
    ".LPlayerAction_2F3C0:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F388\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2F3C0\n"
    ".LPlayerAction_2F3D2:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_2F3D6:\n"
    "    movs r1, #0xd2\n"
    "    bl .LPlayerAction_31B08\n"
    ".LPlayerAction_2F3DC:\n"
    "    adds r0, r4, #0\n"
    "    bl GetHeldChickenSlot\n"
    "    str r0, [sp, #0xfc]\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #0x34]\n"
    "    movs r3, #0x82\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    ldr r1, [sp, #0xfc]\n"
    "    bl GetChicken__4CoopUi\n"
    "    str r0, [sp, #0xf8]\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    ldrh r2, [r4, #4]\n"
    "    add r1, sp, #8\n"
    "    ldr r5, .LPlayerAction_2F4E4\n"
    "    mov r8, r5\n"
    "    mov r6, r8\n"
    "    ands r2, r6\n"
    "    ldrh r3, [r1]\n"
    "    ldr r5, .LPlayerAction_2F4E8\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r2\n"
    "    strh r0, [r1]\n"
    "    lsls r4, r7, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r7, #0x3f\n"
    "    mov sb, r7\n"
    "    mov r0, sb\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r6, [r1, #1]\n"
    "    movs r3, #3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r6\n"
    "    orrs r0, r2\n"
    "    strb r0, [r1, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r2, r8\n"
    "    ands r4, r2\n"
    "    ldrh r2, [r1, #2]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r4\n"
    "    strh r0, [r1, #2]\n"
    "    ldr r4, [sp, #0xec]\n"
    "    lsls r2, r4, #0x10\n"
    "    lsrs r0, r2, #0x10\n"
    "    mov r6, sb\n"
    "    ands r0, r6\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r4, [r1, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r0\n"
    "    strb r3, [r1, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r7, r8\n"
    "    ands r2, r7\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r5, r0\n"
    "    orrs r5, r2\n"
    "    strh r5, [r1, #4]\n"
    "    mov r5, sp\n"
    "    movs r4, #0\n"
    "    mov r0, sp\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    strb r4, [r5, #6]\n"
    "    ldr r0, [sp, #0xf8]\n"
    "    mov r1, sp\n"
    "    bl SetLocation__5ActorRC13ActorLocation\n"
    "    ldr r0, [sp, #0xf8]\n"
    "    bl HasBeenTalkedTo__C6Animal\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r6, r0, #0x18\n"
    "    cmp r6, #0\n"
    "    beq .LPlayerAction_2F49A\n"
    "    ldr r0, [sp, #0xf8]\n"
    "    bl SetTalkedTo__6Animal\n"
    "    ldr r0, [sp, #0xf8]\n"
    "    movs r1, #1\n"
    "    bl AddAffection__6Animali\n"
    ".LPlayerAction_2F49A:\n"
    "    mov r0, sl\n"
    "    ldr r5, [r0]\n"
    "    ldr r4, [sp, #0xfc]\n"
    "    adds r4, #0x2e\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x38]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #0\n"
    "    bne .LPlayerAction_2F4C4\n"
    "    bl .LPlayerAction_31B0C\n"
    ".LPlayerAction_2F4C4:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x14]\n"
    "    ldr r1, [r0, #0x28]\n"
    "    mov r0, sl\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F4EC\n"
    ".LPlayerAction_2F4D6:\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x20]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    bl .LPlayerAction_31B0C\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F4E4: .word 0x000003FF\n"
    ".LPlayerAction_2F4E8: .word 0xFFFFFC00\n"
    ".LPlayerAction_2F4EC:\n"
    "    ldr r0, [r4, #0x14]\n"
    "    adds r0, #0x88\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x3c\n"
    "    bl _call_via_r2\n"
    "    ldr r0, [sp, #0xf8]\n"
    "    bl IsSick__C9Livestock\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F50C\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #7\n"
    "    b .LPlayerAction_2F51C\n"
    ".LPlayerAction_2F50C:\n"
    "    ldr r0, [sp, #0xf8]\n"
    "    bl IsUnhappy__C9Livestock\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F52A\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #6\n"
    ".LPlayerAction_2F51C:\n"
    "    movs r2, #0\n"
    "    bl StartActorSpriteEffect\n"
    "    bl .LPlayerAction_31B0C\n"
    ".LPlayerAction_2F526:\n"
    "    ldr r4, [r4]\n"
    "    b .LPlayerAction_2F566\n"
    ".LPlayerAction_2F52A:\n"
    "    cmp r6, #0\n"
    "    beq .LPlayerAction_2F538\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #1\n"
    "    movs r2, #0\n"
    "    bl StartActorSpriteEffect\n"
    ".LPlayerAction_2F538:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_2F562\n"
    ".LPlayerAction_2F550:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F526\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_2F550\n"
    ".LPlayerAction_2F562:\n"
    "    subs r0, r5, #4\n"
    "    ldr r4, [r0]\n"
    ".LPlayerAction_2F566:\n"
    "    ldr r0, [sp, #0xf8]\n"
    "    bl GetGrowthStage__C7Chicken\n"
    "    movs r1, #0xa5\n"
    "    cmp r0, #1\n"
    "    bne .LPlayerAction_2F574\n"
    "    movs r1, #0xcc\n"
    ".LPlayerAction_2F574:\n"
    "    adds r0, r4, #0\n"
    "    bl .LPlayerAction_31B08\n"
    ".LPlayerAction_2F57A:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x34]\n"
    "    movs r5, #0xe5\n"
    "    lsls r5, r5, #5\n"
    "    adds r0, r0, r5\n"
    "    ldrh r2, [r4, #4]\n"
    "    mov r6, sp\n"
    "    ldr r1, .LPlayerAction_2F610\n"
    "    mov sb, r1\n"
    "    mov r3, sb\n"
    "    ands r2, r3\n"
    "    ldrh r3, [r6]\n"
    "    ldr r5, .LPlayerAction_2F614\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strh r1, [r6]\n"
    "    lsls r4, r7, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r7, #0x3f\n"
    "    mov ip, r7\n"
    "    mov r1, ip\n"
    "    ands r2, r1\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r3, [r6, #1]\n"
    "    mov r8, r3\n"
    "    movs r3, #3\n"
    "    adds r1, r3, #0\n"
    "    mov r7, r8\n"
    "    ands r1, r7\n"
    "    orrs r1, r2\n"
    "    strb r1, [r6, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r1, sb\n"
    "    ands r4, r1\n"
    "    ldrh r2, [r6, #2]\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r6, #2]\n"
    "    ldr r4, [sp, #0xec]\n"
    "    lsls r2, r4, #0x10\n"
    "    lsrs r1, r2, #0x10\n"
    "    mov r7, ip\n"
    "    ands r1, r7\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r4, [r6, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r1\n"
    "    strb r3, [r6, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r1, sb\n"
    "    ands r2, r1\n"
    "    ldrh r1, [r6, #4]\n"
    "    ands r5, r1\n"
    "    orrs r5, r2\n"
    "    strh r5, [r6, #4]\n"
    "    mov r1, sp\n"
    "    bl SetLocation__22ShippingBasketContentsRC8Location\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x38]\n"
    "    movs r1, #0x4a\n"
    "    bl _call_via_r2\n"
    "    bl .LPlayerAction_31B0C\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F610: .word 0x000003FF\n"
    ".LPlayerAction_2F614: .word 0xFFFFFC00\n"
    ".LPlayerAction_2F618:\n"
    "    mov r2, sl\n"
    "    adds r2, #0x88\n"
    "    ldr r0, [r2, #4]\n"
    "    ldr r1, [r2, #0xc]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [r2, #4]\n"
    "    ldr r0, [r2, #8]\n"
    "    ldr r1, [r2, #0x10]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, [r2, #0x18]\n"
    "    ldr r3, .LPlayerAction_2F640\n"
    "    adds r0, r0, r3\n"
    "    str r0, [r2, #0x18]\n"
    "    ldr r1, [r2, #0x14]\n"
    "    adds r1, r1, r0\n"
    "    cmp r1, #0\n"
    "    ble .LPlayerAction_2F644\n"
    "    str r1, [r2, #0x14]\n"
    "    b .LPlayerAction_2F64A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F640: .word 0xFFFFB556\n"
    ".LPlayerAction_2F644:\n"
    "    movs r0, #0\n"
    "    str r0, [r2, #0x14]\n"
    "    str r0, [r2, #0x18]\n"
    ".LPlayerAction_2F64A:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2F656\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2F656:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_2F65E\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F65E:\n"
    "    movs r0, #0\n"
    "    ldr r5, [sp, #0x13c]\n"
    "    strb r0, [r5]\n"
    "    mov r6, sl\n"
    "    ldr r1, [r6, #0x38]\n"
    "    adds r1, #0x54\n"
    "    mov r0, sp\n"
    "    bl MakeRucksackItemFromHeldItem\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl GetKind__C8HeldItem\n"
    "    mov r4, sl\n"
    "    adds r4, #0xa8\n"
    "    str r0, [r4]\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl IsHeldItemWrapped\n"
    "    mov r1, sl\n"
    "    adds r1, #0xb0\n"
    "    strb r0, [r1]\n"
    "    ldr r0, [r4]\n"
    "    adds r5, r4, #0\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F69A\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2F6B8\n"
    "    b .LPlayerAction_2F6D4\n"
    ".LPlayerAction_2F69A:\n"
    "    mov r7, sl\n"
    "    ldr r1, [r7, #0x38]\n"
    "    adds r1, #0x54\n"
    "    add r4, sp, #4\n"
    "    adds r0, r4, #0\n"
    "    bl GetHeldFood\n"
    "    adds r0, r4, #0\n"
    "    bl GetId__C4Food\n"
    "    mov r1, sl\n"
    "    adds r1, #0xac\n"
    "    str r0, [r1]\n"
    "    adds r7, r4, #0\n"
    "    b .LPlayerAction_2F6D6\n"
    ".LPlayerAction_2F6B8:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x42\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C7Article\n"
    "    mov r1, sl\n"
    "    adds r1, #0xac\n"
    "    str r0, [r1]\n"
    ".LPlayerAction_2F6D4:\n"
    "    add r7, sp, #4\n"
    ".LPlayerAction_2F6D6:\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #0x38]\n"
    "    adds r0, #0x54\n"
    "    bl ClearHeldItem\n"
    "    ldr r0, [r5]\n"
    "    cmp r0, #1\n"
    "    bne .LPlayerAction_2F6F8\n"
    "    mov r0, sl\n"
    "    adds r0, #0xac\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0x35\n"
    "    bne .LPlayerAction_2F6F8\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x38]\n"
    "    bl ClearDogBallOwnership__6Farmer\n"
    ".LPlayerAction_2F6F8:\n"
    "    mov r0, sl\n"
    "    bl HideHeldGraphic__11PlayerActor\n"
    "    mov r4, sl\n"
    "    movs r5, #0xa\n"
    "    ldrsh r3, [r4, r5]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r6, [r4, r0]\n"
    "    mov sb, r6\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2F730\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2F720\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F72A\n"
    "    b .LPlayerAction_2F73E\n"
    ".LPlayerAction_2F720:\n"
    "    cmp r1, #2\n"
    "    beq .LPlayerAction_2F738\n"
    "    cmp r1, #3\n"
    "    beq .LPlayerAction_2F73C\n"
    "    b .LPlayerAction_2F73E\n"
    ".LPlayerAction_2F72A:\n"
    "    movs r1, #0x14\n"
    "    add sb, r1\n"
    "    b .LPlayerAction_2F73E\n"
    ".LPlayerAction_2F730:\n"
    "    movs r2, #0x14\n"
    "    rsbs r2, r2, #0\n"
    "    add sb, r2\n"
    "    b .LPlayerAction_2F73E\n"
    ".LPlayerAction_2F738:\n"
    "    subs r3, #0x14\n"
    "    b .LPlayerAction_2F73E\n"
    ".LPlayerAction_2F73C:\n"
    "    adds r3, #0x14\n"
    ".LPlayerAction_2F73E:\n"
    "    mov r4, sl\n"
    "    ldrh r1, [r4, #4]\n"
    "    ldr r5, .LPlayerAction_2F7BC\n"
    "    adds r6, r5, #0\n"
    "    ands r1, r6\n"
    "    ldrh r2, [r7]\n"
    "    ldr r4, .LPlayerAction_2F7C0\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r7]\n"
    "    lsls r3, r3, #0x10\n"
    "    lsrs r1, r3, #0x10\n"
    "    movs r0, #0x3f\n"
    "    mov r8, r0\n"
    "    ands r1, r0\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r5, [r7, #1]\n"
    "    movs r2, #3\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r5\n"
    "    orrs r0, r1\n"
    "    strb r0, [r7, #1]\n"
    "    lsrs r3, r3, #0x16\n"
    "    ands r3, r6\n"
    "    ldrh r1, [r7, #2]\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r7, #2]\n"
    "    mov r3, sb\n"
    "    lsls r1, r3, #0x10\n"
    "    lsrs r0, r1, #0x10\n"
    "    mov r5, r8\n"
    "    ands r0, r5\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r3, [r7, #3]\n"
    "    ands r2, r3\n"
    "    orrs r2, r0\n"
    "    strb r2, [r7, #3]\n"
    "    lsrs r1, r1, #0x16\n"
    "    ands r1, r6\n"
    "    ldrh r0, [r7, #4]\n"
    "    ands r4, r0\n"
    "    orrs r4, r1\n"
    "    strh r4, [r7, #4]\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xac\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r3, [r1]\n"
    "    adds r1, r7, #0\n"
    "    mov r2, sp\n"
    "    bl _call_via_r3\n"
    "    mov r1, sl\n"
    "    adds r1, #0xc5\n"
    "    strb r0, [r1]\n"
    "    bl .LPlayerAction_31CA2\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F7BC: .word 0x000003FF\n"
    ".LPlayerAction_2F7C0: .word 0xFFFFFC00\n"
    ".LPlayerAction_2F7C4:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r5, r0, #0x18\n"
    "    cmp r5, #0\n"
    "    beq .LPlayerAction_2F7DA\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F7DA:\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    strb r5, [r3]\n"
    "    adds r1, #0x3d\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    bl HideHeldGraphic__11PlayerActor\n"
    "    mov r6, sl\n"
    "    ldr r4, [r6, #0x38]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x5c\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradedTool__C6FarmerG4Tool\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x43\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x4c\n"
    "    bne .LPlayerAction_2F812\n"
    "    bl .LPlayerAction_31982\n"
    ".LPlayerAction_2F812:\n"
    "    cmp r0, #0x4c\n"
    "    bgt .LPlayerAction_2F81E\n"
    "    cmp r0, #0x4b\n"
    "    beq .LPlayerAction_2F850\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F81E:\n"
    "    cmp r0, #0x4d\n"
    "    beq .LPlayerAction_2F826\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F826:\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x38]\n"
    "    bl GetFarmerFatigue\n"
    "    cmp r0, #0x64\n"
    "    bne .LPlayerAction_2F836\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F836:\n"
    "    ldr r0, [r7]\n"
    "    ldr r3, [r0]\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r3, r1\n"
    "    add r1, sp, #0x44\n"
    "    ldr r2, .LPlayerAction_2F84C\n"
    "    str r2, [sp, #0x44]\n"
    "    str r5, [r1, #4]\n"
    "    ldr r3, [r3]\n"
    "    b .LPlayerAction_2F994\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F84C: .word 0x000003DF\n"
    ".LPlayerAction_2F850:\n"
    "    mov r0, sp\n"
    "    mov r1, sl\n"
    "    bl GetLocation__C7AEntity\n"
    "    mov r4, sl\n"
    "    adds r4, #0x20\n"
    "    ldrb r2, [r4]\n"
    "    add r0, sp, #0x4c\n"
    "    mov r1, sl\n"
    "    bl GetActorInteractionBounds\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    ldr r1, [sp, #0x50]\n"
    "    str r0, [sp, #0x54]\n"
    "    str r1, [sp, #0x58]\n"
    "    add r2, sp, #0x54\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0]\n"
    "    movs r6, #0x9a\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r1, r6\n"
    "    ldr r3, [r1]\n"
    "    mov r1, sp\n"
    "    bl _call_via_r3\n"
    "    adds r3, r0, #0\n"
    "    subs r0, r3, #1\n"
    "    cmp r0, #0x29\n"
    "    bhi .LPlayerAction_2F8D0\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0x96\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r2, [r1]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LPlayerAction_2F8AA\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F8AA:\n"
    "    ldr r0, [r2, #0x14]\n"
    "    ldr r1, [r0, #0x34]\n"
    "    adds r0, r2, #0\n"
    "    bl _call_via_r1\n"
    "    adds r3, r0, #0\n"
    "    cmp r3, #0\n"
    "    bne .LPlayerAction_2F8BE\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F8BE:\n"
    "    ldr r0, [r7]\n"
    "    ldr r2, [r0]\n"
    "    movs r4, #0xa0\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r2, r4\n"
    "    add r1, sp, #0x5c\n"
    "    str r3, [sp, #0x5c]\n"
    "    str r5, [r1, #4]\n"
    "    b .LPlayerAction_2F992\n"
    ".LPlayerAction_2F8D0:\n"
    "    ldrb r0, [r4]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2F8EA\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2F8E0\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2F90C\n"
    "    b .LPlayerAction_2F96E\n"
    ".LPlayerAction_2F8E0:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_2F950\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_2F95A\n"
    "    b .LPlayerAction_2F96E\n"
    ".LPlayerAction_2F8EA:\n"
    "    mov r3, sp\n"
    "    mov r0, sp\n"
    "    ldrb r4, [r0, #3]\n"
    "    lsrs r2, r4, #2\n"
    "    ldrh r1, [r0, #4]\n"
    "    ldr r5, .LPlayerAction_2F904\n"
    "    ands r1, r5\n"
    "    lsls r1, r1, #6\n"
    "    orrs r1, r2\n"
    "    lsls r1, r1, #0x10\n"
    "    ldr r6, .LPlayerAction_2F908\n"
    "    adds r1, r1, r6\n"
    "    b .LPlayerAction_2F926\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F904: .word 0x000003FF\n"
    ".LPlayerAction_2F908: .word 0xFFF00000\n"
    ".LPlayerAction_2F90C:\n"
    "    mov r3, sp\n"
    "    mov r0, sp\n"
    "    ldrb r4, [r0, #3]\n"
    "    lsrs r2, r4, #2\n"
    "    ldrh r1, [r0, #4]\n"
    "    ldr r5, .LPlayerAction_2F948\n"
    "    ands r1, r5\n"
    "    lsls r1, r1, #6\n"
    "    orrs r1, r2\n"
    "    lsls r1, r1, #0x10\n"
    "    movs r7, #0x80\n"
    "    lsls r7, r7, #0xd\n"
    "    adds r1, r1, r7\n"
    ".LPlayerAction_2F926:\n"
    "    lsrs r2, r1, #0x10\n"
    "    movs r0, #0x3f\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    movs r0, #3\n"
    "    ands r0, r4\n"
    "    orrs r0, r2\n"
    "    strb r0, [r3, #3]\n"
    "    lsrs r1, r1, #0x16\n"
    "    ands r1, r5\n"
    "    ldrh r2, [r3, #4]\n"
    "    ldr r0, .LPlayerAction_2F94C\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r3, #4]\n"
    "    b .LPlayerAction_2F96E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F948: .word 0x000003FF\n"
    ".LPlayerAction_2F94C: .word 0xFFFFFC00\n"
    ".LPlayerAction_2F950:\n"
    "    ldr r0, [sp]\n"
    "    lsls r1, r0, #6\n"
    "    asrs r1, r1, #0x10\n"
    "    subs r1, #0x10\n"
    "    b .LPlayerAction_2F962\n"
    ".LPlayerAction_2F95A:\n"
    "    ldr r0, [sp]\n"
    "    lsls r1, r0, #6\n"
    "    asrs r1, r1, #0x10\n"
    "    adds r1, #0x10\n"
    ".LPlayerAction_2F962:\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #6\n"
    "    ldr r2, .LPlayerAction_2F9A0\n"
    "    ands r2, r0\n"
    "    orrs r2, r1\n"
    "    str r2, [sp]\n"
    ".LPlayerAction_2F96E:\n"
    "    mov r0, sp\n"
    "    bl GetFishingArea\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_2F97C\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_2F97C:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r2, r3\n"
    "    add r1, sp, #0x64\n"
    "    ldr r3, .LPlayerAction_2F9A4\n"
    "    movs r4, #0\n"
    "    str r3, [sp, #0x64]\n"
    "\n"
    ".LPlayerAction_2F990: @ 0x0802F990\n"
    "    str r4, [r1, #4]\n"
    ".LPlayerAction_2F992:\n"
    "    ldr r3, [r2]\n"
    ".LPlayerAction_2F994:\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    bl .LPlayerAction_31CA2\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2F9A0: .word 0xFC0003FF\n"
    ".LPlayerAction_2F9A4: .word 0x0000034F\n"
    ".LPlayerAction_2F9A8:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2F9B4\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2F9B4:\n"
    "    adds r3, r1, #0\n"
    "    cmp r3, #0\n"
    "    bne .LPlayerAction_2F9BE\n"
    "    bl .LPlayerAction_30B9E\n"
    ".LPlayerAction_2F9BE:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x78\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    movs r3, #0\n"
    "    mov r5, sl\n"
    "    ldrh r2, [r5, #4]\n"
    "    str r1, [sp, #0x160]\n"
    "    cmp r2, #0x33\n"
    "    ble .LPlayerAction_2F9DA\n"
    "    ldr r0, .LPlayerAction_2FA28\n"
    "    cmp r2, r0\n"
    "    bgt .LPlayerAction_2F9DA\n"
    "    movs r3, #1\n"
    ".LPlayerAction_2F9DA:\n"
    "    adds r6, r3, #0\n"
    "    mov r0, sl\n"
    "    adds r0, #0x3f\n"
    "    ldrb r1, [r0]\n"
    "    adds r7, r0, #0\n"
    "    cmp r1, #0\n"
    "    blt .LPlayerAction_2FA50\n"
    "    cmp r1, #1\n"
    "    ble .LPlayerAction_2F9F4\n"
    "    cmp r1, #4\n"
    "    bgt .LPlayerAction_2FA50\n"
    "    cmp r1, #3\n"
    "    blt .LPlayerAction_2FA50\n"
    ".LPlayerAction_2F9F4:\n"
    "    ldr r0, .LPlayerAction_2FA2C\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r0, #4]\n"
    "    mov r0, sl\n"
    "    bl SelectNearestAnimal__11PlayerActorPM11AnimalActorCFPC11AnimalActor_b\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb2\n"
    "    ldrb r3, [r0]\n"
    "    movs r1, #0\n"
    "    adds r0, r3, #0\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x1a\n"
    "    bhi .LPlayerAction_2FA12\n"
    "    movs r1, #1\n"
    ".LPlayerAction_2FA12:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_2FA30\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    b .LPlayerAction_2FA32\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FA28: .word 0x00000233\n"
    ".LPlayerAction_2FA2C: .word gAnimalToolHitPredicate\n"
    ".LPlayerAction_2FA30:\n"
    "    movs r4, #0\n"
    ".LPlayerAction_2FA32:\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_2FA50\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x44]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2FA50\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x64]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    ".LPlayerAction_2FA50:\n"
    "    mov r2, sl\n"
    "    ldr r4, [r2, #0x38]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x5c\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradedTool__C6FarmerG4Tool\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x6c\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x15\n"
    "    beq .LPlayerAction_2FA78\n"
    "    cmp r0, #0x2d\n"
    "    beq .LPlayerAction_2FAD8\n"
    "    b .LPlayerAction_2FB2E\n"
    ".LPlayerAction_2FA78:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x34]\n"
    "    movs r4, #0xd2\n"
    "    lsls r4, r4, #6\n"
    "    adds r0, r0, r4\n"
    "    movs r1, #0x15\n"
    "    bl AdvanceToolUses__15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2FB2E\n"
    "    mov r0, sl\n"
    "    ldr r5, [r0, #0x38]\n"
    "    mov r4, sp\n"
    "    adds r4, #0x6d\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x16\n"
    "    bl __4ToolUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    movs r2, #1\n"
    "    bl __9ToolStackG4ToolUi\n"
    "    adds r5, #0x5c\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sp\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r2, r3\n"
    "    add r1, sp, #0x70\n"
    "    ldr r3, .LPlayerAction_2FAD4\n"
    "    movs r4, #0\n"
    "    str r3, [sp, #0x70]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    b .LPlayerAction_2FB2E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FAD4: .word 0x000003DE\n"
    ".LPlayerAction_2FAD8:\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x34]\n"
    "    movs r5, #0xd2\n"
    "    lsls r5, r5, #6\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x2d\n"
    "    bl AdvanceToolUses__15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2FB2E\n"
    "    ldr r5, [r4, #0x38]\n"
    "    add r4, sp, #0x78\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x2e\n"
    "    bl __4ToolUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    movs r2, #1\n"
    "    bl __9ToolStackG4ToolUi\n"
    "    adds r5, #0x5c\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sp\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r2, r3\n"
    "    add r1, sp, #0x7c\n"
    "    ldr r3, .LPlayerAction_2FB44\n"
    "    movs r4, #0\n"
    "    str r3, [sp, #0x7c]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    ".LPlayerAction_2FB2E:\n"
    "    ldrb r0, [r7]\n"
    "    cmp r0, #0xd\n"
    "    bls .LPlayerAction_2FB38\n"
    "    bl .LPlayerAction_31A10\n"
    ".LPlayerAction_2FB38:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_2FB48\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FB44: .word 0x000003DE\n"
    ".LPlayerAction_2FB48: .word .LPlayerAction_2FB4C\n"
    ".LPlayerAction_2FB4C: @ jump table\n"
    "    .word .LPlayerAction_2FB84 @ case 0\n"
    "    .word .LPlayerAction_2FC5E @ case 1\n"
    "    .word .LPlayerAction_2FD7C @ case 2\n"
    "    .word .LPlayerAction_2FE76 @ case 3\n"
    "    .word .LPlayerAction_2FFF4 @ case 4\n"
    "    .word .LPlayerAction_30320 @ case 5\n"
    "    .word .LPlayerAction_30784 @ case 6\n"
    "    .word .LPlayerAction_3083A @ case 7\n"
    "    .word .LPlayerAction_305A0 @ case 8\n"
    "    .word .LPlayerAction_3096A @ case 9\n"
    "    .word .LPlayerAction_309BE @ case 10\n"
    "    .word .LPlayerAction_30A9C @ case 11\n"
    "    .word .LPlayerAction_30B68 @ case 12\n"
    "    .word .LPlayerAction_308EE @ case 13\n"
    ".LPlayerAction_2FB84:\n"
    "    ldr r0, .LPlayerAction_2FBA8\n"
    "    mov r4, sl\n"
    "    str r0, [r4, #0x48]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4e\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x40\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #6\n"
    "    bhi .LPlayerAction_2FC58\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_2FBAC\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FBA8: .word gPlayerToolSpiralRanks\n"
    ".LPlayerAction_2FBAC: .word .LPlayerAction_2FBB0\n"
    ".LPlayerAction_2FBB0: @ jump table\n"
    "    .word .LPlayerAction_2FBCC @ case 0\n"
    "    .word .LPlayerAction_2FBE0 @ case 1\n"
    "    .word .LPlayerAction_2FBF4 @ case 2\n"
    "    .word .LPlayerAction_2FC08 @ case 3\n"
    "    .word .LPlayerAction_2FC1C @ case 4\n"
    "    .word .LPlayerAction_2FC30 @ case 5\n"
    "    .word .LPlayerAction_2FC44 @ case 6\n"
    ".LPlayerAction_2FBCC:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4c\n"
    "    movs r1, #3\n"
    "    strb r1, [r0]\n"
    "    adds r0, #1\n"
    "    strb r1, [r0]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4f\n"
    "    movs r0, #1\n"
    "    b .LPlayerAction_2FC56\n"
    ".LPlayerAction_2FBE0:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4c\n"
    "    movs r0, #2\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #4\n"
    "    strb r0, [r1]\n"
    "    adds r1, #2\n"
    "    movs r0, #1\n"
    "    b .LPlayerAction_2FC56\n"
    ".LPlayerAction_2FBF4:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4c\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #5\n"
    "    strb r0, [r1]\n"
    "    adds r1, #2\n"
    "    movs r0, #1\n"
    "    b .LPlayerAction_2FC56\n"
    ".LPlayerAction_2FC08:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4c\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #8\n"
    "    strb r0, [r1]\n"
    "    adds r1, #2\n"
    "    movs r0, #1\n"
    "    b .LPlayerAction_2FC56\n"
    ".LPlayerAction_2FC1C:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4c\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0x18\n"
    "    strb r0, [r1]\n"
    "    adds r1, #2\n"
    "    movs r0, #2\n"
    "    b .LPlayerAction_2FC56\n"
    ".LPlayerAction_2FC30:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4c\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0x50\n"
    "    strb r0, [r1]\n"
    "    adds r1, #2\n"
    "    movs r0, #3\n"
    "    b .LPlayerAction_2FC56\n"
    ".LPlayerAction_2FC44:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4c\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0xe0\n"
    "    strb r0, [r1]\n"
    "    adds r1, #2\n"
    "    movs r0, #4\n"
    ".LPlayerAction_2FC56:\n"
    "    strb r0, [r1]\n"
    ".LPlayerAction_2FC58:\n"
    "    movs r0, #0x1c\n"
    "    bl .LPlayerAction_317F2\n"
    ".LPlayerAction_2FC5E:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x40\n"
    "    ldrb r1, [r0]\n"
    "    str r0, [sp, #0x140]\n"
    "    cmp r1, #4\n"
    "    bls .LPlayerAction_2FC84\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r3, [r0]\n"
    "    adds r3, #0xf0\n"
    "    ldrh r1, [r6, #4]\n"
    "    ldr r7, [sp, #0x140]\n"
    "    ldrb r2, [r7]\n"
    "    ldr r3, [r3]\n"
    "    bl _call_via_r3\n"
    "    ldr r1, [sp, #0x160]\n"
    "    strb r0, [r1]\n"
    "    b .LPlayerAction_2FD3E\n"
    ".LPlayerAction_2FC84:\n"
    "    mov r2, sl\n"
    "    movs r3, #0xa\n"
    "    ldrsh r4, [r2, r3]\n"
    "    movs r5, #0xe\n"
    "    ldrsh r7, [r2, r5]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2FCAC\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2FCA2\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2FCB0\n"
    "    b .LPlayerAction_2FCBA\n"
    ".LPlayerAction_2FCA2:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_2FCB4\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_2FCB8\n"
    "    b .LPlayerAction_2FCBA\n"
    ".LPlayerAction_2FCAC:\n"
    "    subs r7, #0x10\n"
    "    b .LPlayerAction_2FCBA\n"
    ".LPlayerAction_2FCB0:\n"
    "    adds r7, #0x10\n"
    "    b .LPlayerAction_2FCBA\n"
    ".LPlayerAction_2FCB4:\n"
    "    subs r4, #0x10\n"
    "    b .LPlayerAction_2FCBA\n"
    ".LPlayerAction_2FCB8:\n"
    "    adds r4, #0x10\n"
    ".LPlayerAction_2FCBA:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    adds r1, #0xd0\n"
    "    str r1, [sp, #0x100]\n"
    "    ldrh r2, [r6, #4]\n"
    "    mov r6, sp\n"
    "    ldr r1, .LPlayerAction_2FD70\n"
    "    mov sb, r1\n"
    "    mov r3, sb\n"
    "    ands r2, r3\n"
    "    ldrh r3, [r6]\n"
    "    ldr r5, .LPlayerAction_2FD74\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strh r1, [r6]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r1, #0x3f\n"
    "    mov ip, r1\n"
    "    ands r2, r1\n"
    "    lsls r2, r2, #2\n"
    "    str r2, [sp, #0x184]\n"
    "    ldrb r2, [r6, #1]\n"
    "    mov r8, r2\n"
    "    movs r3, #3\n"
    "    adds r1, r3, #0\n"
    "    mov r2, r8\n"
    "    ands r1, r2\n"
    "    ldr r2, [sp, #0x184]\n"
    "    orrs r1, r2\n"
    "    strb r1, [r6, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r1, sb\n"
    "    ands r4, r1\n"
    "    ldrh r2, [r6, #2]\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r6, #2]\n"
    "    lsls r2, r7, #0x10\n"
    "    lsrs r1, r2, #0x10\n"
    "    mov r4, ip\n"
    "    ands r1, r4\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r4, [r6, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r1\n"
    "    strb r3, [r6, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r7, sb\n"
    "    ands r2, r7\n"
    "    ldrh r1, [r6, #4]\n"
    "    ands r5, r1\n"
    "    orrs r5, r2\n"
    "    strh r5, [r6, #4]\n"
    "    ldr r1, [sp, #0x140]\n"
    "    ldrb r2, [r1]\n"
    "    ldr r4, [sp, #0x100]\n"
    "    ldr r3, [r4]\n"
    "    mov r1, sp\n"
    "    bl _call_via_r3\n"
    "    ldr r5, [sp, #0x160]\n"
    "    strb r0, [r5]\n"
    ".LPlayerAction_2FD3E:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6, #0x34]\n"
    "    ldr r7, .LPlayerAction_2FD78\n"
    "    adds r0, r0, r7\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_2FD68\n"
    "    ldr r0, [r6, #0x38]\n"
    "    movs r1, #2\n"
    ".LPlayerAction_2FD50:\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, [sp, #0x160]\n"
    "    ldrb r0, [r1]\n"
    "    movs r1, #0x32\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2FD62\n"
    "    movs r1, #0x64\n"
    ".LPlayerAction_2FD62:\n"
    "    adds r0, r2, #0\n"
    "    bl AddToolUpgradeExperience\n"
    ".LPlayerAction_2FD68:\n"
    "    movs r0, #0\n"
    "    bl .LPlayerAction_31C9E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FD70: .word 0x000003FF\n"
    ".LPlayerAction_2FD74: .word 0xFFFFFC00\n"
    ".LPlayerAction_2FD78: .word 0x000034C4\n"
    ".LPlayerAction_2FD7C:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4a\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x40\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #6\n"
    "    bhi .LPlayerAction_2FE70\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_2FD9C\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FD9C: .word .LPlayerAction_2FDA0\n"
    ".LPlayerAction_2FDA0: @ jump table\n"
    "    .word .LPlayerAction_2FDBC @ case 0\n"
    "    .word .LPlayerAction_2FDCE @ case 1\n"
    "    .word .LPlayerAction_2FDEC @ case 2\n"
    "    .word .LPlayerAction_2FE06 @ case 3\n"
    "    .word .LPlayerAction_2FE22 @ case 4\n"
    "    .word .LPlayerAction_2FE3C @ case 5\n"
    "    .word .LPlayerAction_2FE56 @ case 6\n"
    ".LPlayerAction_2FDBC:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x48\n"
    "    movs r2, #0\n"
    "    movs r1, #1\n"
    "    strb r1, [r0]\n"
    "    adds r0, #1\n"
    "    strb r2, [r0]\n"
    "    adds r0, #3\n"
    "    b .LPlayerAction_2FE1A\n"
    ".LPlayerAction_2FDCE:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x48\n"
    "    movs r1, #1\n"
    "    strb r1, [r0]\n"
    "    mov r2, sl\n"
    "    adds r2, #0x49\n"
    "    movs r0, #0xff\n"
    "    strb r0, [r2]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4c\n"
    "    strb r1, [r0]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4d\n"
    "    movs r0, #3\n"
    "    b .LPlayerAction_2FE6E\n"
    ".LPlayerAction_2FDEC:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x48\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0xff\n"
    "    strb r0, [r1]\n"
    "    adds r1, #3\n"
    "    movs r0, #2\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #3\n"
    "    b .LPlayerAction_2FE6E\n"
    ".LPlayerAction_2FE06:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x48\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0xff\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4c\n"
    "    movs r1, #3\n"
    ".LPlayerAction_2FE1A:\n"
    "    strb r1, [r0]\n"
    "    adds r0, #1\n"
    "    strb r1, [r0]\n"
    "    b .LPlayerAction_2FE70\n"
    ".LPlayerAction_2FE22:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x48\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0xfe\n"
    "    strb r0, [r1]\n"
    "    adds r1, #3\n"
    "    movs r0, #3\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #5\n"
    "    b .LPlayerAction_2FE6E\n"
    ".LPlayerAction_2FE3C:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x48\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0xfa\n"
    "    strb r0, [r1]\n"
    "    adds r1, #3\n"
    "    movs r0, #6\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0xd\n"
    "    b .LPlayerAction_2FE6E\n"
    ".LPlayerAction_2FE56:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x48\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0xf6\n"
    "    strb r0, [r1]\n"
    "    adds r1, #3\n"
    "    movs r0, #0xc\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    movs r0, #0x15\n"
    ".LPlayerAction_2FE6E:\n"
    "    strb r0, [r1]\n"
    ".LPlayerAction_2FE70:\n"
    "    movs r0, #0x1a\n"
    "    bl .LPlayerAction_31C18\n"
    ".LPlayerAction_2FE76:\n"
    "    cmp r6, #0\n"
    "    beq .LPlayerAction_2FF5C\n"
    "    mov r5, sl\n"
    "    movs r6, #0xa\n"
    "    ldrsh r4, [r5, r6]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r7, [r5, r0]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_2FEA4\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_2FE9A\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2FEA8\n"
    "    b .LPlayerAction_2FEB2\n"
    ".LPlayerAction_2FE9A:\n"
    "    cmp r1, #2\n"
    "    beq .LPlayerAction_2FEAC\n"
    "    cmp r1, #3\n"
    "    beq .LPlayerAction_2FEB0\n"
    "    b .LPlayerAction_2FEB2\n"
    ".LPlayerAction_2FEA4:\n"
    "    subs r7, #0x10\n"
    "    b .LPlayerAction_2FEB2\n"
    ".LPlayerAction_2FEA8:\n"
    "    adds r7, #0x10\n"
    "    b .LPlayerAction_2FEB2\n"
    ".LPlayerAction_2FEAC:\n"
    "    subs r4, #0x10\n"
    "    b .LPlayerAction_2FEB2\n"
    ".LPlayerAction_2FEB0:\n"
    "    adds r4, #0x10\n"
    ".LPlayerAction_2FEB2:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0]\n"
    "    adds r1, #0xc8\n"
    "    str r1, [sp, #0x104]\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    "    mov r6, sp\n"
    "    ldr r5, .LPlayerAction_2FF50\n"
    "    mov sb, r5\n"
    "    mov r1, sb\n"
    "    ands r2, r1\n"
    "    ldrh r3, [r6]\n"
    "    ldr r5, .LPlayerAction_2FF54\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strh r1, [r6]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r3, #0x3f\n"
    "    mov ip, r3\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #2\n"
    "    str r2, [sp, #0x184]\n"
    "    ldrb r1, [r6, #1]\n"
    "    mov r8, r1\n"
    "    movs r3, #3\n"
    "    adds r1, r3, #0\n"
    "    mov r2, r8\n"
    "    ands r1, r2\n"
    "    ldr r2, [sp, #0x184]\n"
    "    orrs r1, r2\n"
    "    strb r1, [r6, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r1, sb\n"
    "    ands r4, r1\n"
    "    ldrh r2, [r6, #2]\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r6, #2]\n"
    "    lsls r2, r7, #0x10\n"
    "    lsrs r1, r2, #0x10\n"
    "    mov r4, ip\n"
    "    ands r1, r4\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r4, [r6, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r1\n"
    "    strb r3, [r6, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r7, sb\n"
    "    ands r2, r7\n"
    "    ldrh r1, [r6, #4]\n"
    "    ands r5, r1\n"
    "    orrs r5, r2\n"
    "    strh r5, [r6, #4]\n"
    "    add r4, sp, #0x84\n"
    "    ldr r1, [sp, #0x104]\n"
    "    ldr r3, [r1]\n"
    "    mov r1, sp\n"
    "    adds r2, r4, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r2, [sp, #0x160]\n"
    "    strb r0, [r2]\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x34]\n"
    "    ldr r5, .LPlayerAction_2FF58\n"
    "    adds r0, r0, r5\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_2FF48\n"
    "    b .LPlayerAction_300E0\n"
    ".LPlayerAction_2FF48:\n"
    "    ldr r0, [r3, #0x38]\n"
    "    movs r1, #0\n"
    "    b .LPlayerAction_300C8\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FF50: .word 0x000003FF\n"
    ".LPlayerAction_2FF54: .word 0xFFFFFC00\n"
    ".LPlayerAction_2FF58: .word 0x000034C4\n"
    ".LPlayerAction_2FF5C:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x48\n"
    "    strb r6, [r0]\n"
    "    adds r0, #8\n"
    "    movs r4, #0\n"
    "    strh r6, [r0]\n"
    "    adds r0, #2\n"
    "    strb r4, [r0]\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    adds r1, #0xf4\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r1, .LPlayerAction_2FFAC\n"
    "    mov r2, sl\n"
    "    adds r2, #0x40\n"
    "    ldrb r0, [r2]\n"
    "    adds r0, r0, r1\n"
    "    ldrb r0, [r0]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x49\n"
    "    strb r0, [r1]\n"
    "    ldrb r0, [r2]\n"
    "    cmp r0, #4\n"
    "    bhi .LPlayerAction_2FFB0\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4a\n"
    "    strb r4, [r0]\n"
    "    adds r0, #1\n"
    "    strb r4, [r0]\n"
    "    adds r0, #1\n"
    "    movs r1, #1\n"
    "    strb r1, [r0]\n"
    "    adds r0, #1\n"
    "    strb r4, [r0]\n"
    "    adds r0, #1\n"
    "    strb r4, [r0]\n"
    "    b .LPlayerAction_2FFEE\n"
    "    .align 2, 0\n"
    ".LPlayerAction_2FFAC: .word gPlayerToolEffectReachByChargeLevel\n"
    ".LPlayerAction_2FFB0:\n"
    "    cmp r0, #5\n"
    "    bhi .LPlayerAction_2FFD2\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4a\n"
    "    strb r4, [r0]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4b\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4e\n"
    "    strb r4, [r0]\n"
    "    b .LPlayerAction_2FFEE\n"
    ".LPlayerAction_2FFD2:\n"
    "    cmp r0, #6\n"
    "    bhi .LPlayerAction_2FFEE\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4a\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    strb r0, [r1]\n"
    "    adds r1, #1\n"
    "    strb r0, [r1]\n"
    ".LPlayerAction_2FFEE:\n"
    "    movs r0, #0x19\n"
    "    bl .LPlayerAction_31A12\n"
    ".LPlayerAction_2FFF4:\n"
    "    cmp r6, #0\n"
    "    bne .LPlayerAction_2FFFA\n"
    "    b .LPlayerAction_300F8\n"
    ".LPlayerAction_2FFFA:\n"
    "    mov r2, sl\n"
    "    movs r3, #0xa\n"
    "    ldrsh r4, [r2, r3]\n"
    "    movs r5, #0xe\n"
    "    ldrsh r7, [r2, r5]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_30024\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_3001A\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30028\n"
    "    b .LPlayerAction_30032\n"
    ".LPlayerAction_3001A:\n"
    "    cmp r1, #2\n"
    "    beq .LPlayerAction_3002C\n"
    "    cmp r1, #3\n"
    "    beq .LPlayerAction_30030\n"
    "    b .LPlayerAction_30032\n"
    ".LPlayerAction_30024:\n"
    "    subs r7, #0x10\n"
    "    b .LPlayerAction_30032\n"
    ".LPlayerAction_30028:\n"
    "    adds r7, #0x10\n"
    "    b .LPlayerAction_30032\n"
    ".LPlayerAction_3002C:\n"
    "    subs r4, #0x10\n"
    "    b .LPlayerAction_30032\n"
    ".LPlayerAction_30030:\n"
    "    adds r4, #0x10\n"
    ".LPlayerAction_30032:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    adds r1, #0xcc\n"
    "    str r1, [sp, #0x108]\n"
    "    ldrh r2, [r6, #4]\n"
    "    mov r6, sp\n"
    "    ldr r1, .LPlayerAction_300EC\n"
    "    mov sb, r1\n"
    "    mov r3, sb\n"
    "    ands r2, r3\n"
    "    ldrh r3, [r6]\n"
    "    ldr r5, .LPlayerAction_300F0\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strh r1, [r6]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r1, #0x3f\n"
    "    mov ip, r1\n"
    "    ands r2, r1\n"
    "    lsls r2, r2, #2\n"
    "    str r2, [sp, #0x184]\n"
    "    ldrb r2, [r6, #1]\n"
    "    mov r8, r2\n"
    "    movs r3, #3\n"
    "    adds r1, r3, #0\n"
    "    mov r2, r8\n"
    "    ands r1, r2\n"
    "    ldr r2, [sp, #0x184]\n"
    "    orrs r1, r2\n"
    "    strb r1, [r6, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r1, sb\n"
    "    ands r4, r1\n"
    "    ldrh r2, [r6, #2]\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r6, #2]\n"
    "    lsls r2, r7, #0x10\n"
    "    lsrs r1, r2, #0x10\n"
    "    mov r4, ip\n"
    "    ands r1, r4\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r4, [r6, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r1\n"
    "    strb r3, [r6, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r7, sb\n"
    "    ands r2, r7\n"
    "    ldrh r1, [r6, #4]\n"
    "    ands r5, r1\n"
    "    orrs r5, r2\n"
    "    strh r5, [r6, #4]\n"
    "    add r4, sp, #0x88\n"
    "    ldr r1, [sp, #0x108]\n"
    "    ldr r3, [r1]\n"
    "    mov r1, sp\n"
    "    adds r2, r4, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r2, [sp, #0x160]\n"
    "    strb r0, [r2]\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x34]\n"
    "    ldr r5, .LPlayerAction_300F4\n"
    "    adds r0, r0, r5\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_300E0\n"
    "    ldr r0, [r3, #0x38]\n"
    "    movs r1, #3\n"
    ".LPlayerAction_300C8:\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    adds r2, r0, #0\n"
    "    ldr r6, [sp, #0x160]\n"
    "    ldrb r0, [r6]\n"
    "    movs r1, #0x32\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_300DA\n"
    "    movs r1, #0x64\n"
    ".LPlayerAction_300DA:\n"
    "    adds r0, r2, #0\n"
    "    bl AddToolUpgradeExperience\n"
    ".LPlayerAction_300E0:\n"
    "    ldr r1, [r4]\n"
    "    mov r0, sl\n"
    "    bl GivePlayerMineItem\n"
    "    bl .LPlayerAction_31CA2\n"
    "    .align 2, 0\n"
    ".LPlayerAction_300EC: .word 0x000003FF\n"
    ".LPlayerAction_300F0: .word 0xFFFFFC00\n"
    ".LPlayerAction_300F4: .word 0x000034C4\n"
    ".LPlayerAction_300F8:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x40\n"
    "    ldrb r1, [r0]\n"
    "    str r0, [sp, #0x140]\n"
    "    cmp r1, #6\n"
    "    bne .LPlayerAction_30116\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r3, [r0]\n"
    "    adds r3, #0xec\n"
    "    ldrh r1, [r7, #4]\n"
    "    ldr r4, [sp, #0x140]\n"
    "    ldrb r2, [r4]\n"
    "    ldr r3, [r3]\n"
    "    b .LPlayerAction_302F4\n"
    ".LPlayerAction_30116:\n"
    "    cmp r1, #5\n"
    "    beq .LPlayerAction_3011C\n"
    "    b .LPlayerAction_30240\n"
    ".LPlayerAction_3011C:\n"
    "    movs r1, #0\n"
    "    mov r6, sl\n"
    "    adds r6, #0x20\n"
    "    str r6, [sp, #0x138]\n"
    "    add r7, sp, #0x8c\n"
    "    mov r8, r7\n"
    "    mov r7, sp\n"
    "    mov sb, r8\n"
    ".LPlayerAction_3012C:\n"
    "    movs r0, #0\n"
    "    subs r2, r1, #4\n"
    "    str r2, [sp, #0x12c]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x130]\n"
    "    str r2, [sp, #0x10c]\n"
    ".LPlayerAction_30138:\n"
    "    adds r0, #1\n"
    "    mov r3, r8\n"
    "    str r0, [r3]\n"
    "    ldr r4, [sp, #0x10c]\n"
    "    mov r5, sb\n"
    "    str r4, [r5, #4]\n"
    "    ldr r6, [sp, #0x138]\n"
    "    ldrb r1, [r6]\n"
    "    str r0, [sp, #0x134]\n"
    "    cmp r1, #1\n"
    "    beq .LPlayerAction_3016C\n"
    "    cmp r1, #1\n"
    "    bgt .LPlayerAction_30158\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_3015E\n"
    "    b .LPlayerAction_30188\n"
    ".LPlayerAction_30158:\n"
    "    cmp r1, #2\n"
    "    beq .LPlayerAction_3017E\n"
    "    b .LPlayerAction_30188\n"
    ".LPlayerAction_3015E:\n"
    "    mov r0, r8\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [sp, #0x10c]\n"
    "    mov r3, sb\n"
    "    str r2, [r3]\n"
    "    str r1, [r3, #4]\n"
    "    b .LPlayerAction_30188\n"
    ".LPlayerAction_3016C:\n"
    "    mov r4, r8\n"
    "    ldr r1, [r4]\n"
    "    ldr r5, [sp, #0x12c]\n"
    "    rsbs r0, r5, #0\n"
    "    mov r6, sb\n"
    "    str r0, [r6]\n"
    "    rsbs r0, r1, #0\n"
    "    str r0, [r6, #4]\n"
    "    b .LPlayerAction_30188\n"
    ".LPlayerAction_3017E:\n"
    "    mov r1, r8\n"
    "    ldr r0, [r1]\n"
    "    rsbs r0, r0, #0\n"
    "    mov r2, sb\n"
    "    str r0, [r2]\n"
    ".LPlayerAction_30188:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3]\n"
    "    ldr r6, [r0]\n"
    "    adds r6, #0xc4\n"
    "    mov ip, r6\n"
    "    ldrh r4, [r3, #4]\n"
    "    movs r5, #0xa\n"
    "    ldrsh r1, [r3, r5]\n"
    "    mov r6, r8\n"
    "    ldr r3, [r6]\n"
    "    mov r5, sl\n"
    "    movs r6, #0xe\n"
    "    ldrsh r2, [r5, r6]\n"
    "    mov r6, sb\n"
    "    ldr r5, [r6, #4]\n"
    "    lsls r3, r3, #4\n"
    "    adds r3, r3, r1\n"
    "    lsls r5, r5, #4\n"
    "    adds r5, r5, r2\n"
    "    ldr r1, .LPlayerAction_30238\n"
    "    ands r4, r1\n"
    "    ldrh r2, [r7]\n"
    "    ldr r1, .LPlayerAction_3023C\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r7]\n"
    "    lsls r3, r3, #0x10\n"
    "    lsrs r2, r3, #0x10\n"
    "    movs r4, #0x3f\n"
    "    ands r2, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r4, [r7, #1]\n"
    "    movs r1, #3\n"
    "    ands r1, r4\n"
    "    orrs r1, r2\n"
    "    strb r1, [r7, #1]\n"
    "    lsrs r3, r3, #0x16\n"
    "    ldr r6, .LPlayerAction_30238\n"
    "    ands r3, r6\n"
    "    ldrh r2, [r7, #2]\n"
    "    ldr r1, .LPlayerAction_3023C\n"
    "    ands r1, r2\n"
    "    orrs r1, r3\n"
    "    strh r1, [r7, #2]\n"
    "    lsls r5, r5, #0x10\n"
    "    lsrs r2, r5, #0x10\n"
    "    movs r1, #0x3f\n"
    "    ands r2, r1\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r3, [r7, #3]\n"
    "    movs r1, #3\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strb r1, [r7, #3]\n"
    "    lsrs r5, r5, #0x16\n"
    "    ands r5, r6\n"
    "    ldrh r2, [r7, #4]\n"
    "    ldr r1, .LPlayerAction_3023C\n"
    "    ands r1, r2\n"
    "    orrs r1, r5\n"
    "    strh r1, [r7, #4]\n"
    "    ldr r3, [sp, #0x140]\n"
    "    ldrb r2, [r3]\n"
    "    mov r4, ip\n"
    "    ldr r3, [r4]\n"
    "    mov r1, sp\n"
    "    bl _call_via_r3\n"
    "    ldr r5, [sp, #0x160]\n"
    "    ldrb r1, [r5]\n"
    "    rsbs r2, r1, #0\n"
    "    orrs r2, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    orrs r1, r2\n"
    "    lsrs r1, r1, #0x1f\n"
    "    strb r1, [r5]\n"
    "    ldr r0, [sp, #0x134]\n"
    "    cmp r0, #8\n"
    "    ble .LPlayerAction_30138\n"
    "    ldr r1, [sp, #0x130]\n"
    "    cmp r1, #8\n"
    "    bgt .LPlayerAction_30234\n"
    "    b .LPlayerAction_3012C\n"
    ".LPlayerAction_30234:\n"
    "    b .LPlayerAction_302FC\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30238: .word 0x000003FF\n"
    ".LPlayerAction_3023C: .word 0xFFFFFC00\n"
    ".LPlayerAction_30240:\n"
    "    mov r6, sl\n"
    "    movs r7, #0xa\n"
    "    ldrsh r4, [r6, r7]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r7, [r6, r0]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_30268\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_3025E\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_3026C\n"
    "    b .LPlayerAction_30276\n"
    ".LPlayerAction_3025E:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_30270\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_30274\n"
    "    b .LPlayerAction_30276\n"
    ".LPlayerAction_30268:\n"
    "    subs r7, #0x10\n"
    "    b .LPlayerAction_30276\n"
    ".LPlayerAction_3026C:\n"
    "    adds r7, #0x10\n"
    "    b .LPlayerAction_30276\n"
    ".LPlayerAction_30270:\n"
    "    subs r4, #0x10\n"
    "    b .LPlayerAction_30276\n"
    ".LPlayerAction_30274:\n"
    "    adds r4, #0x10\n"
    ".LPlayerAction_30276:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0]\n"
    "    adds r1, #0xc4\n"
    "    str r1, [sp, #0x110]\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    "    mov r6, sp\n"
    "    ldr r5, .LPlayerAction_30314\n"
    "    mov sb, r5\n"
    "    mov r1, sb\n"
    "    ands r2, r1\n"
    "    ldrh r3, [r6]\n"
    "    ldr r5, .LPlayerAction_30318\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strh r1, [r6]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r3, #0x3f\n"
    "    mov ip, r3\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #2\n"
    "    str r2, [sp, #0x184]\n"
    "    ldrb r1, [r6, #1]\n"
    "    mov r8, r1\n"
    "    movs r3, #3\n"
    "    adds r1, r3, #0\n"
    "    mov r2, r8\n"
    "    ands r1, r2\n"
    "    ldr r2, [sp, #0x184]\n"
    "    orrs r1, r2\n"
    "    strb r1, [r6, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r1, sb\n"
    "    ands r4, r1\n"
    "    ldrh r2, [r6, #2]\n"
    "    adds r1, r5, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r6, #2]\n"
    "    lsls r2, r7, #0x10\n"
    "    lsrs r1, r2, #0x10\n"
    "    mov r4, ip\n"
    "    ands r1, r4\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r4, [r6, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r1\n"
    "    strb r3, [r6, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r7, sb\n"
    "    ands r2, r7\n"
    "    ldrh r1, [r6, #4]\n"
    "    ands r5, r1\n"
    "    orrs r5, r2\n"
    "    strh r5, [r6, #4]\n"
    "    ldr r1, [sp, #0x140]\n"
    "    ldrb r2, [r1]\n"
    "    ldr r4, [sp, #0x110]\n"
    "    ldr r3, [r4]\n"
    "    mov r1, sp\n"
    ".LPlayerAction_302F4:\n"
    "    bl _call_via_r3\n"
    "    ldr r5, [sp, #0x160]\n"
    "    strb r0, [r5]\n"
    ".LPlayerAction_302FC:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6, #0x34]\n"
    "    ldr r7, .LPlayerAction_3031C\n"
    "    adds r0, r0, r7\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_3030C\n"
    "    b .LPlayerAction_2FD68\n"
    ".LPlayerAction_3030C:\n"
    "    ldr r0, [r6, #0x38]\n"
    "    movs r1, #3\n"
    "    b .LPlayerAction_2FD50\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30314: .word 0x000003FF\n"
    ".LPlayerAction_30318: .word 0xFFFFFC00\n"
    ".LPlayerAction_3031C: .word 0x000034C4\n"
    ".LPlayerAction_30320:\n"
    "    mov r2, sl\n"
    "    adds r2, #0x88\n"
    "    ldr r0, [r2, #4]\n"
    "    ldr r1, [r2, #0xc]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [r2, #4]\n"
    "    ldr r0, [r2, #8]\n"
    "    ldr r1, [r2, #0x10]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, [r2, #0x18]\n"
    "    ldr r3, .LPlayerAction_30348\n"
    "    adds r0, r0, r3\n"
    "    str r0, [r2, #0x18]\n"
    "    ldr r1, [r2, #0x14]\n"
    "    adds r1, r1, r0\n"
    "    cmp r1, #0\n"
    "    ble .LPlayerAction_3034C\n"
    "    str r1, [r2, #0x14]\n"
    "    b .LPlayerAction_30352\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30348: .word 0xFFFFC7D7\n"
    ".LPlayerAction_3034C:\n"
    "    movs r0, #0\n"
    "    str r0, [r2, #0x14]\n"
    "    str r0, [r2, #0x18]\n"
    ".LPlayerAction_30352:\n"
    "    mov r4, sl\n"
    "    ldrh r4, [r4, #4]\n"
    "    str r4, [sp, #0x114]\n"
    "    mov r5, sl\n"
    "    movs r6, #0xa\n"
    "    ldrsh r5, [r5, r6]\n"
    "    mov r8, r5\n"
    "    mov r7, sl\n"
    "    movs r0, #0xe\n"
    "    ldrsh r6, [r7, r0]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_3038A\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_3037C\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30386\n"
    "    b .LPlayerAction_3039A\n"
    ".LPlayerAction_3037C:\n"
    "    cmp r1, #2\n"
    "    beq .LPlayerAction_3038E\n"
    "    cmp r1, #3\n"
    "    beq .LPlayerAction_30396\n"
    "    b .LPlayerAction_3039A\n"
    ".LPlayerAction_30386:\n"
    "    adds r6, #0x30\n"
    "    b .LPlayerAction_3039A\n"
    ".LPlayerAction_3038A:\n"
    "    subs r6, #0x30\n"
    "    b .LPlayerAction_3039A\n"
    ".LPlayerAction_3038E:\n"
    "    movs r1, #0x30\n"
    "    rsbs r1, r1, #0\n"
    "    add r8, r1\n"
    "    b .LPlayerAction_3039A\n"
    ".LPlayerAction_30396:\n"
    "    movs r2, #0x30\n"
    "    add r8, r2\n"
    ".LPlayerAction_3039A:\n"
    "    mov r3, sl\n"
    "    ldr r3, [r3]\n"
    "    mov sb, r3\n"
    "    ldr r1, [r3]\n"
    "    mov r0, sp\n"
    "    ldr r3, [r1, #0x34]\n"
    "    mov r1, sb\n"
    "    ldr r2, [sp, #0x114]\n"
    "    bl _call_via_r3\n"
    "    mov r1, sp\n"
    "    mov r5, r8\n"
    "    asrs r4, r5, #3\n"
    "    asrs r3, r6, #3\n"
    "    ldr r2, [sp]\n"
    "    ldrh r0, [r1, #8]\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_303E0\n"
    "    cmp r4, r0\n"
    "    bhi .LPlayerAction_303E0\n"
    "    ldrh r1, [r1, #0xa]\n"
    "    cmp r3, r1\n"
    "    bhi .LPlayerAction_303E0\n"
    "    ldr r1, [sp, #4]\n"
    "    muls r0, r3, r0\n"
    "    adds r0, r0, r4\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_303D6\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    ".LPlayerAction_303D6:\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r2, r0\n"
    "    b .LPlayerAction_303E2\n"
    ".LPlayerAction_303DC:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_30444\n"
    ".LPlayerAction_303E0:\n"
    "    movs r0, #0\n"
    ".LPlayerAction_303E2:\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_303E8\n"
    "    b .LPlayerAction_3056C\n"
    ".LPlayerAction_303E8:\n"
    "    ldr r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LPlayerAction_303F2\n"
    "    b .LPlayerAction_3056C\n"
    ".LPlayerAction_303F2:\n"
    "    mov r7, sb\n"
    "    ldr r0, [r7]\n"
    "    movs r1, #0xa6\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    mov r2, sl\n"
    "    adds r2, #0x54\n"
    "    str r2, [sp, #0x158]\n"
    "    add r7, sp, #0x10\n"
    "    mov r3, r8\n"
    "    lsls r3, r3, #0x10\n"
    "    str r3, [sp, #0x16c]\n"
    "    lsls r6, r6, #0x10\n"
    "    str r6, [sp, #0x170]\n"
    "    mov r6, sp\n"
    "    adds r6, #0x94\n"
    "    str r6, [sp, #0x164]\n"
    "    add r0, sp, #0x18\n"
    "    mov r8, r0\n"
    "    mov r1, sl\n"
    "    adds r1, #0x60\n"
    "    str r1, [sp, #0x15c]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_30440\n"
    ".LPlayerAction_3042E:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_303DC\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_3042E\n"
    ".LPlayerAction_30440:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_30444:\n"
    "    movs r1, #0x6d\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r6, #0\n"
    "    ldr r2, [sp, #0x158]\n"
    "    strh r6, [r2]\n"
    "    ldr r3, .LPlayerAction_30544\n"
    "    adds r4, r3, #0\n"
    "    ldr r5, [sp, #0x114]\n"
    "    ands r5, r4\n"
    "    ldrh r1, [r7]\n"
    "    ldr r3, .LPlayerAction_30548\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r5\n"
    "    strh r0, [r7]\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    lsrs r1, r0, #0x10\n"
    "    movs r5, #0x3f\n"
    "    ands r1, r5\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r2, [r7, #1]\n"
    "    movs r0, #3\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strb r0, [r7, #1]\n"
    "    ldr r2, [sp, #0x16c]\n"
    "    lsrs r1, r2, #0x16\n"
    "    ands r1, r4\n"
    "    ldrh r2, [r7, #2]\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r7, #2]\n"
    "    ldr r0, [sp, #0x170]\n"
    "    lsrs r1, r0, #0x10\n"
    "    ands r1, r5\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r2, [r7, #3]\n"
    "    movs r0, #3\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strb r0, [r7, #3]\n"
    "    ldr r1, [sp, #0x170]\n"
    "    lsrs r0, r1, #0x16\n"
    "    ands r0, r4\n"
    "    ldrh r1, [r7, #4]\n"
    "    ands r3, r1\n"
    "    orrs r3, r0\n"
    "    strh r3, [r7, #4]\n"
    "    mov r2, sb\n"
    "    ldr r0, [r2]\n"
    "    movs r3, #0xa2\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    ldr r1, [r0]\n"
    "    mov r0, sb\n"
    "    bl _call_via_r1\n"
    "    adds r2, r0, #0\n"
    "    adds r2, #0xa\n"
    "    ldr r0, [sp, #0x164]\n"
    "    adds r1, r7, #0\n"
    "    bl GetFishingAttemptParameters\n"
    "    add r0, sp, #0x94\n"
    "    ldr r1, [r0, #4]\n"
    "    ldr r0, [r0]\n"
    "    mov r4, sl\n"
    "    str r0, [r4, #0x58]\n"
    "    str r1, [r4, #0x5c]\n"
    "    ldr r0, .LPlayerAction_3054C\n"
    "    str r0, [sp, #0x18]\n"
    "    mov r5, r8\n"
    "    strh r6, [r5, #4]\n"
    "    add r0, sp, #0x20\n"
    "    bl __12RucksackItem\n"
    "    strb r6, [r5, #0xc]\n"
    "    strb r6, [r5, #0xd]\n"
    "    movs r0, #0x3b\n"
    "    str r0, [r5, #0x10]\n"
    "    strb r6, [r5, #0x14]\n"
    "    ldr r1, [sp, #0x15c]\n"
    "    mov r0, r8\n"
    "    ldm r0!, {r2, r3, r7}\n"
    "    stm r1!, {r2, r3, r7}\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x5c]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30558\n"
    "    ldr r0, [r7, #0x34]\n"
    "    ldr r1, .LPlayerAction_30550\n"
    "    adds r0, r0, r1\n"
    "    ldrb r0, [r0]\n"
    "    movs r4, #3\n"
    "    ands r4, r0\n"
    "    cmp r4, #0\n"
    "    bne .LPlayerAction_30558\n"
    "    bl rand\n"
    "    asrs r0, r0, #4\n"
    "    movs r1, #0xff\n"
    "    ands r0, r1\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_30558\n"
    "    mov r3, sb\n"
    "    ldr r2, [r3]\n"
    "    movs r5, #0xa0\n"
    "    lsls r5, r5, #1\n"
    "    adds r2, r2, r5\n"
    "    add r1, sp, #0x9c\n"
    "    ldr r0, .LPlayerAction_30554\n"
    "    str r0, [r1]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    mov r0, sb\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    movs r7, #0\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r7, [r6]\n"
    "    bl .LPlayerAction_31B0C\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30544: .word 0x000003FF\n"
    ".LPlayerAction_30548: .word 0xFFFFFC00\n"
    ".LPlayerAction_3054C: .word gText_NotAvailable\n"
    ".LPlayerAction_30550: .word 0x0000218B\n"
    ".LPlayerAction_30554: .word 0x00000331\n"
    ".LPlayerAction_30558:\n"
    "    movs r0, #0x1e\n"
    "    ldr r1, [sp, #0x13c]\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    movs r1, #0xa0\n"
    "    movs r2, #0\n"
    "    bl SetHeldGraphic__11PlayerActorUii\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_3056C:\n"
    "    add r4, sp, #0x10\n"
    "    ldr r0, .LPlayerAction_3059C\n"
    "    str r0, [sp, #0x10]\n"
    "    movs r5, #0\n"
    "    movs r0, #0\n"
    "    strh r0, [r4, #4]\n"
    "    add r0, sp, #0x18\n"
    "    bl __12RucksackItem\n"
    "    strb r5, [r4, #0xc]\n"
    "    strb r5, [r4, #0xd]\n"
    "    movs r0, #0x3b\n"
    "    str r0, [r4, #0x10]\n"
    "    strb r5, [r4, #0x14]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x60\n"
    "    ldm r4!, {r2, r3, r5}\n"
    "    stm r0!, {r2, r3, r5}\n"
    "    ldm r4!, {r1, r6, r7}\n"
    "    stm r0!, {r1, r6, r7}\n"
    "    movs r0, #0x20\n"
    "    ldr r2, [sp, #0x13c]\n"
    "    strb r0, [r2]\n"
    "    b .LPlayerAction_30CE0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_3059C: .word gText_NotAvailable\n"
    ".LPlayerAction_305A0:\n"
    "    mov r3, sl\n"
    "    ldr r4, [r3, #0x38]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x5c\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradedTool__C6FarmerG4Tool\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0xa4\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x44\n"
    "    bne .LPlayerAction_3069C\n"
    "    movs r0, #0\n"
    "    mov r4, sp\n"
    "    adds r4, #0xa5\n"
    "    str r4, [sp, #0x168]\n"
    "    mov r7, sp\n"
    ".LPlayerAction_305CC:\n"
    "    movs r5, #0\n"
    "    mov sb, r5\n"
    "    lsls r6, r0, #4\n"
    "    str r6, [sp, #0x178]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x174]\n"
    ".LPlayerAction_305D8:\n"
    "    mov r0, sl\n"
    "    ldr r4, [r0, #0x38]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x5c\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradedTool__C6FarmerG4Tool\n"
    "    ldr r1, [sp, #0x168]\n"
    "    strb r0, [r1]\n"
    "    mov r0, sp\n"
    "    adds r0, #0xa5\n"
    "    bl GetId__C4Tool\n"
    "    bl GetCropForSeed\n"
    "    adds r2, r0, #0\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3]\n"
    "    ldr r4, [r0]\n"
    "    mov r8, r4\n"
    "    movs r5, #0xdc\n"
    "    add r8, r5\n"
    "    ldrh r5, [r3, #4]\n"
    "    movs r6, #0xa\n"
    "    ldrsh r1, [r3, r6]\n"
    "    movs r4, #0xe\n"
    "    ldrsh r6, [r3, r4]\n"
    "    mov r3, sb\n"
    "    lsls r4, r3, #4\n"
    "    adds r4, r4, r1\n"
    "    subs r4, #0x10\n"
    "    ldr r1, [sp, #0x178]\n"
    "    adds r6, r1, r6\n"
    "    subs r6, #0x10\n"
    "    ldr r3, .LPlayerAction_30694\n"
    "    ands r5, r3\n"
    "    ldrh r3, [r7]\n"
    "    ldr r1, .LPlayerAction_30698\n"
    "    ands r1, r3\n"
    "    orrs r1, r5\n"
    "    strh r1, [r7]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r3, r4, #0x10\n"
    "    movs r5, #0x3f\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #2\n"
    "    ldrb r5, [r7, #1]\n"
    "    movs r1, #3\n"
    "    ands r1, r5\n"
    "    orrs r1, r3\n"
    "    strb r1, [r7, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    ldr r1, .LPlayerAction_30694\n"
    "    ands r4, r1\n"
    "    ldrh r3, [r7, #2]\n"
    "    ldr r1, .LPlayerAction_30698\n"
    "    ands r1, r3\n"
    "    orrs r1, r4\n"
    "    strh r1, [r7, #2]\n"
    "    lsls r6, r6, #0x10\n"
    "    lsrs r3, r6, #0x10\n"
    "    movs r4, #0x3f\n"
    "    ands r3, r4\n"
    "    lsls r3, r3, #2\n"
    "    ldrb r4, [r7, #3]\n"
    "    movs r1, #3\n"
    "    ands r1, r4\n"
    "    orrs r1, r3\n"
    "    strb r1, [r7, #3]\n"
    "    lsrs r6, r6, #0x16\n"
    "    ldr r5, .LPlayerAction_30694\n"
    "    ands r6, r5\n"
    "    ldrh r3, [r7, #4]\n"
    "    ldr r1, .LPlayerAction_30698\n"
    "    ands r1, r3\n"
    "    orrs r1, r6\n"
    "    strh r1, [r7, #4]\n"
    "    mov r6, r8\n"
    "    ldr r3, [r6]\n"
    "    mov r1, sp\n"
    "    bl _call_via_r3\n"
    "    movs r0, #1\n"
    "    add sb, r0\n"
    "    mov r1, sb\n"
    "    cmp r1, #2\n"
    "    ble .LPlayerAction_305D8\n"
    "    ldr r0, [sp, #0x174]\n"
    "    cmp r0, #2\n"
    "    ble .LPlayerAction_305CC\n"
    "    b .LPlayerAction_3076A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30694: .word 0x000003FF\n"
    ".LPlayerAction_30698: .word 0xFFFFFC00\n"
    ".LPlayerAction_3069C:\n"
    "    mov r2, sl\n"
    "    ldr r4, [r2, #0x38]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x5c\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradedTool__C6FarmerG4Tool\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0xa6\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    bl GetCropForSeed\n"
    "    str r0, [sp, #0x118]\n"
    "    movs r0, #0\n"
    "    mov r7, sp\n"
    "    ldr r3, .LPlayerAction_3077C\n"
    "    mov sb, r3\n"
    ".LPlayerAction_306CA:\n"
    "    movs r4, #0\n"
    "    mov r8, r4\n"
    "    lsls r5, r0, #4\n"
    "    str r5, [sp, #0x180]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x17c]\n"
    ".LPlayerAction_306D6:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r6, [r0]\n"
    "    adds r6, #0xdc\n"
    "    mov r1, sl\n"
    "    ldrh r4, [r1, #4]\n"
    "    movs r2, #0xa\n"
    "    ldrsh r1, [r1, r2]\n"
    "    mov r3, sl\n"
    "    movs r2, #0xe\n"
    "    ldrsh r5, [r3, r2]\n"
    "    mov r2, r8\n"
    "    lsls r3, r2, #4\n"
    "    adds r3, r3, r1\n"
    "    subs r3, #0x10\n"
    "    ldr r1, [sp, #0x180]\n"
    "    adds r5, r1, r5\n"
    "    subs r5, #0x10\n"
    "    mov r2, sb\n"
    "    ands r4, r2\n"
    "    ldrh r2, [r7]\n"
    "    ldr r1, .LPlayerAction_30780\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    strh r1, [r7]\n"
    "    lsls r3, r3, #0x10\n"
    "    lsrs r2, r3, #0x10\n"
    "    movs r4, #0x3f\n"
    "    ands r2, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r4, [r7, #1]\n"
    "    movs r1, #3\n"
    "    ands r1, r4\n"
    "    orrs r1, r2\n"
    "    strb r1, [r7, #1]\n"
    "    lsrs r3, r3, #0x16\n"
    "    mov r1, sb\n"
    "    ands r3, r1\n"
    "    ldrh r2, [r7, #2]\n"
    "    ldr r1, .LPlayerAction_30780\n"
    "    ands r1, r2\n"
    "    orrs r1, r3\n"
    "    strh r1, [r7, #2]\n"
    "    lsls r5, r5, #0x10\n"
    "    lsrs r2, r5, #0x10\n"
    "    movs r3, #0x3f\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r3, [r7, #3]\n"
    "    movs r1, #3\n"
    "    ands r1, r3\n"
    "    orrs r1, r2\n"
    "    strb r1, [r7, #3]\n"
    "    lsrs r5, r5, #0x16\n"
    "    mov r4, sb\n"
    "    ands r5, r4\n"
    "    ldrh r2, [r7, #4]\n"
    "    ldr r1, .LPlayerAction_30780\n"
    "    ands r1, r2\n"
    "    orrs r1, r5\n"
    "    strh r1, [r7, #4]\n"
    "    ldr r3, [r6]\n"
    "    mov r1, sp\n"
    "    ldr r2, [sp, #0x118]\n"
    "    bl _call_via_r3\n"
    "    movs r5, #1\n"
    "    add r8, r5\n"
    "    mov r6, r8\n"
    "    cmp r6, #2\n"
    "    ble .LPlayerAction_306D6\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    cmp r0, #2\n"
    "    ble .LPlayerAction_306CA\n"
    ".LPlayerAction_3076A:\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x5c\n"
    "    movs r1, #1\n"
    "    bl SubtractAmount__9ToolStackUi\n"
    "    bl .LPlayerAction_31A10\n"
    "    .align 2, 0\n"
    ".LPlayerAction_3077C: .word 0x000003FF\n"
    ".LPlayerAction_30780: .word 0xFFFFFC00\n"
    ".LPlayerAction_30784:\n"
    "    movs r2, #3\n"
    "    mov r8, r2\n"
    "    mov r1, sl\n"
    "    adds r1, #0xb2\n"
    "    ldrb r3, [r1]\n"
    "    movs r2, #0\n"
    "    adds r0, r3, #0\n"
    "    subs r0, #0x2b\n"
    "    adds r4, r1, #0\n"
    "    cmp r0, #0x1a\n"
    "    bhi .LPlayerAction_3079C\n"
    "    movs r2, #1\n"
    ".LPlayerAction_3079C:\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_307B2\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r5, r0, #0\n"
    "    b .LPlayerAction_307B4\n"
    ".LPlayerAction_307B2:\n"
    "    movs r5, #0\n"
    ".LPlayerAction_307B4:\n"
    "    cmp r5, #0\n"
    "    beq .LPlayerAction_30808\n"
    "    ldr r0, [r5, #0x14]\n"
    "    ldr r1, [r0, #0x48]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30808\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6, #0x34]\n"
    "    movs r7, #0xbe\n"
    "    lsls r7, r7, #3\n"
    "    adds r0, r0, r7\n"
    "    bl GetFreePregnancyStall__C4Barn\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, #0\n"
    "    blt .LPlayerAction_30808\n"
    "    ldrb r0, [r4]\n"
    "    adds r4, r0, #0\n"
    "    subs r4, #0x36\n"
    "    cmp r4, #0xf\n"
    "    bhi .LPlayerAction_30808\n"
    "    ldr r0, [r5, #0x14]\n"
    "    ldr r1, [r0, #0x68]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x34]\n"
    "    adds r0, r0, r7\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r4, #0\n"
    "    bl MoveToPregnancyStall__4BarnUiUi\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb1\n"
    "    strb r4, [r0]\n"
    "    movs r2, #1\n"
    "    mov r8, r2\n"
    ".LPlayerAction_30808:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3]\n"
    "    ldr r2, [r0]\n"
    "    movs r4, #0xa0\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r2, r4\n"
    "    add r1, sp, #0xa8\n"
    "    movs r4, #0\n"
    "    mov r5, r8\n"
    "    str r5, [r1]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x5c\n"
    "    movs r1, #1\n"
    "    bl SubtractAmount__9ToolStackUi\n"
    "    ldr r7, [sp, #0x13c]\n"
    "    strb r4, [r7]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_3083A:\n"
    "    movs r0, #3\n"
    "    mov r8, r0\n"
    "    mov r1, sl\n"
    "    adds r1, #0xb2\n"
    "    ldrb r3, [r1]\n"
    "    movs r2, #0\n"
    "    adds r0, r3, #0\n"
    "    subs r0, #0x2b\n"
    "    adds r4, r1, #0\n"
    "    cmp r0, #0x1a\n"
    "    bhi .LPlayerAction_30852\n"
    "    movs r2, #1\n"
    ".LPlayerAction_30852:\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_30868\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r5, r0, #0\n"
    "    b .LPlayerAction_3086A\n"
    ".LPlayerAction_30868:\n"
    "    movs r5, #0\n"
    ".LPlayerAction_3086A:\n"
    "    cmp r5, #0\n"
    "    beq .LPlayerAction_308BE\n"
    "    ldr r0, [r5, #0x14]\n"
    "    ldr r1, [r0, #0x4c]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_308BE\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #0x34]\n"
    "    movs r7, #0xbe\n"
    "    lsls r7, r7, #3\n"
    "    adds r0, r0, r7\n"
    "    bl GetFreePregnancyStall__C4Barn\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, #0\n"
    "    blt .LPlayerAction_308BE\n"
    "    ldrb r0, [r4]\n"
    "    adds r4, r0, #0\n"
    "    subs r4, #0x36\n"
    "    cmp r4, #0xf\n"
    "    bhi .LPlayerAction_308BE\n"
    "    ldr r0, [r5, #0x14]\n"
    "    ldr r1, [r0, #0x6c]\n"
    "    adds r0, r5, #0\n"
    "    bl _call_via_r1\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x34]\n"
    "    adds r0, r0, r7\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r4, #0\n"
    "    bl MoveToPregnancyStall__4BarnUiUi\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb1\n"
    "    strb r4, [r0]\n"
    "    movs r4, #1\n"
    "    mov r8, r4\n"
    ".LPlayerAction_308BE:\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0]\n"
    "    movs r6, #0xa0\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r2, r6\n"
    "    add r1, sp, #0xb0\n"
    "    movs r4, #0\n"
    "    mov r7, r8\n"
    "    str r7, [r1]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [r5, #0x38]\n"
    "    adds r0, #0x5c\n"
    "    movs r1, #1\n"
    "    bl SubtractAmount__9ToolStackUi\n"
    "    ldr r0, [sp, #0x13c]\n"
    "    strb r4, [r0]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_308EE:\n"
    "    movs r5, #3\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb2\n"
    "    ldrb r3, [r0]\n"
    "    movs r1, #0\n"
    "    adds r0, r3, #0\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x1a\n"
    "    bhi .LPlayerAction_30902\n"
    "    movs r1, #1\n"
    ".LPlayerAction_30902:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_30918\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    b .LPlayerAction_3091A\n"
    ".LPlayerAction_30918:\n"
    "    movs r4, #0\n"
    ".LPlayerAction_3091A:\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_3093A\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x5c]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_3093A\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x7c]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    movs r5, #2\n"
    ".LPlayerAction_3093A:\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    ldr r2, [r0]\n"
    "    movs r3, #0xa0\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r2, r3\n"
    "    add r1, sp, #0xb8\n"
    "    movs r4, #0\n"
    "    str r5, [r1]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x38]\n"
    "    adds r0, #0x5c\n"
    "    movs r1, #1\n"
    "    bl SubtractAmount__9ToolStackUi\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r4, [r6]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_3096A:\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb2\n"
    "    ldrb r3, [r0]\n"
    "    movs r1, #0\n"
    "    adds r0, r3, #0\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x1a\n"
    "    bhi .LPlayerAction_3097C\n"
    "    movs r1, #1\n"
    ".LPlayerAction_3097C:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_30992\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    b .LPlayerAction_30994\n"
    ".LPlayerAction_30992:\n"
    "    movs r4, #0\n"
    ".LPlayerAction_30994:\n"
    "    cmp r4, #0\n"
    "    bne .LPlayerAction_3099C\n"
    "    bl .LPlayerAction_31A10\n"
    ".LPlayerAction_3099C:\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x50]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_309B0\n"
    "    bl .LPlayerAction_31A10\n"
    ".LPlayerAction_309B0:\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x70]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    bl .LPlayerAction_31A10\n"
    ".LPlayerAction_309BE:\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb2\n"
    "    ldrb r3, [r0]\n"
    "    movs r1, #0\n"
    "    adds r0, r3, #0\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x1a\n"
    "    bhi .LPlayerAction_309D0\n"
    "    movs r1, #1\n"
    ".LPlayerAction_309D0:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_309E6\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    b .LPlayerAction_309E8\n"
    ".LPlayerAction_309E6:\n"
    "    movs r4, #0\n"
    ".LPlayerAction_309E8:\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_30A7E\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x54]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30A7E\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x74]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    movs r1, #0x1c\n"
    "    cmp r0, #5\n"
    "    bhi .LPlayerAction_30A4A\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_30A18\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30A18: .word .LPlayerAction_30A1C\n"
    ".LPlayerAction_30A1C: @ jump table\n"
    "    .word .LPlayerAction_30A34 @ case 0\n"
    "    .word .LPlayerAction_30A38 @ case 1\n"
    "    .word .LPlayerAction_30A3C @ case 2\n"
    "    .word .LPlayerAction_30A40 @ case 3\n"
    "    .word .LPlayerAction_30A44 @ case 4\n"
    "    .word .LPlayerAction_30A48 @ case 5\n"
    ".LPlayerAction_30A34:\n"
    "    movs r1, #0x1c\n"
    "    b .LPlayerAction_30A4A\n"
    ".LPlayerAction_30A38:\n"
    "    movs r1, #0x1d\n"
    "    b .LPlayerAction_30A4A\n"
    ".LPlayerAction_30A3C:\n"
    "    movs r1, #0x1e\n"
    "    b .LPlayerAction_30A4A\n"
    ".LPlayerAction_30A40:\n"
    "    movs r1, #0x1f\n"
    "    b .LPlayerAction_30A4A\n"
    ".LPlayerAction_30A44:\n"
    "    movs r1, #0x20\n"
    "    b .LPlayerAction_30A4A\n"
    ".LPlayerAction_30A48:\n"
    "    movs r1, #0x21\n"
    ".LPlayerAction_30A4A:\n"
    "    mov r3, sl\n"
    "    ldr r5, [r3, #0x14]\n"
    "    add r4, sp, #4\n"
    "    adds r0, r4, #0\n"
    "    bl __4FoodUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    adds r0, #5\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r0, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #6\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r1, r0\n"
    "    mov r0, sp\n"
    "    bl __12RucksackItemG4Food\n"
    "    ldr r3, [r5, #0x5c]\n"
    "    mov r0, sl\n"
    "    mov r1, sp\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    ".LPlayerAction_30A7E:\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x34]\n"
    "    ldr r5, .LPlayerAction_30A98\n"
    "    adds r0, r0, r5\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30A94\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30A94:\n"
    "    bl .LPlayerAction_31B26\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30A98: .word 0x00001C2C\n"
    ".LPlayerAction_30A9C:\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb2\n"
    "    ldrb r3, [r0]\n"
    "    movs r1, #0\n"
    "    adds r0, r3, #0\n"
    "    subs r0, #0x2b\n"
    "    cmp r0, #0x1a\n"
    "    bhi .LPlayerAction_30AAE\n"
    "    movs r1, #1\n"
    ".LPlayerAction_30AAE:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_30AC4\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    b .LPlayerAction_30AC6\n"
    ".LPlayerAction_30AC4:\n"
    "    movs r4, #0\n"
    ".LPlayerAction_30AC6:\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_30B46\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x58]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30B46\n"
    "    ldr r0, [r4, #0x14]\n"
    "    ldr r1, [r0, #0x78]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    movs r1, #5\n"
    "    cmp r0, #5\n"
    "    bhi .LPlayerAction_30B26\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_30AF4\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30AF4: .word .LPlayerAction_30AF8\n"
    ".LPlayerAction_30AF8: @ jump table\n"
    "    .word .LPlayerAction_30B10 @ case 0\n"
    "    .word .LPlayerAction_30B14 @ case 1\n"
    "    .word .LPlayerAction_30B18 @ case 2\n"
    "    .word .LPlayerAction_30B1C @ case 3\n"
    "    .word .LPlayerAction_30B20 @ case 4\n"
    "    .word .LPlayerAction_30B24 @ case 5\n"
    ".LPlayerAction_30B10:\n"
    "    movs r1, #5\n"
    "    b .LPlayerAction_30B26\n"
    ".LPlayerAction_30B14:\n"
    "    movs r1, #6\n"
    "    b .LPlayerAction_30B26\n"
    ".LPlayerAction_30B18:\n"
    "    movs r1, #7\n"
    "    b .LPlayerAction_30B26\n"
    ".LPlayerAction_30B1C:\n"
    "    movs r1, #8\n"
    "    b .LPlayerAction_30B26\n"
    ".LPlayerAction_30B20:\n"
    "    movs r1, #9\n"
    "    b .LPlayerAction_30B26\n"
    ".LPlayerAction_30B24:\n"
    "    movs r1, #0xa\n"
    ".LPlayerAction_30B26:\n"
    "    mov r0, sl\n"
    "    ldr r5, [r0, #0x14]\n"
    "    add r4, sp, #0xc0\n"
    "    adds r0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    bl __12RucksackItemG7Article\n"
    "    ldr r3, [r5, #0x5c]\n"
    "    mov r0, sl\n"
    "    mov r1, sp\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    ".LPlayerAction_30B46:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x34]\n"
    "    ldr r2, .LPlayerAction_30B64\n"
    "    adds r0, r0, r2\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30B5C\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30B5C:\n"
    "    movs r0, #0\n"
    "    bl .LPlayerAction_31C18\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30B64: .word 0x00001C2C\n"
    ".LPlayerAction_30B68:\n"
    "    mov r0, sp\n"
    "    mov r1, sl\n"
    "    bl GetLocation__C7AEntity\n"
    "    mov r5, sp\n"
    "    movs r4, #0x2b\n"
    ".LPlayerAction_30B74:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_30B94\n"
    "    ldr r0, [r1, #0x14]\n"
    "    ldr r2, [r0, #0x3c]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r5, #0\n"
    "    bl _call_via_r2\n"
    ".LPlayerAction_30B94:\n"
    "    adds r4, #1\n"
    "    cmp r4, #0x45\n"
    "    bls .LPlayerAction_30B74\n"
    "    bl .LPlayerAction_316C2\n"
    "\n"
    ".LPlayerAction_30B9E: @ 0x08030B9E\n"
    "    mov r0, sl\n"
    "    adds r0, #0x3f\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #5\n"
    "    beq .LPlayerAction_30BAC\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30BAC:\n"
    "    mov r2, sl\n"
    "    adds r2, #0x88\n"
    "    ldr r0, [r2, #4]\n"
    "    ldr r1, [r2, #0xc]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [r2, #4]\n"
    "    ldr r0, [r2, #8]\n"
    "    ldr r1, [r2, #0x10]\n"
    "    adds r0, r0, r1\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, [r2, #0x18]\n"
    "    ldr r4, .LPlayerAction_30BD8\n"
    "    adds r0, r0, r4\n"
    "    str r0, [r2, #0x18]\n"
    "    ldr r1, [r2, #0x14]\n"
    "    adds r1, r1, r0\n"
    "    cmp r1, #0\n"
    "    ble .LPlayerAction_30BDC\n"
    "    str r1, [r2, #0x14]\n"
    "    bl .LPlayerAction_31CA2\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30BD8: .word 0xFFFFC7D7\n"
    ".LPlayerAction_30BDC:\n"
    "    str r3, [r2, #0x14]\n"
    "    str r3, [r2, #0x18]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30BE4:\n"
    "    mov r0, sl\n"
    "    adds r0, #0xc3\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30CDA\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_30C04\n"
    "    ldrh r0, [r4, #4]\n"
    "    movs r1, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30C04\n"
    "    movs r0, #0x20\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r0, [r6]\n"
    "    b .LPlayerAction_30CE0\n"
    ".LPlayerAction_30C04:\n"
    "    mov r2, sl\n"
    "    adds r2, #0x58\n"
    "    ldrh r0, [r2]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30C12\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30C12:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x54\n"
    "    ldrh r0, [r1]\n"
    "    adds r0, #1\n"
    "    strh r0, [r1]\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    ldrh r2, [r2]\n"
    "    cmp r0, r2\n"
    "    beq .LPlayerAction_30C2A\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30C2A:\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x40\n"
    "    ldrb r0, [r0]\n"
    "    movs r4, #0x1e\n"
    "    cmp r0, #6\n"
    "    bne .LPlayerAction_30C3C\n"
    "    movs r4, #0x3c\n"
    ".LPlayerAction_30C3C:\n"
    "    bl rand\n"
    "    asrs r0, r0, #2\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    cmp r0, r4\n"
    "    ble .LPlayerAction_30C50\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30C50:\n"
    "    movs r0, #0x1f\n"
    "    ldr r7, [sp, #0x13c]\n"
    "    strb r0, [r7]\n"
    "    mov r0, sl\n"
    "    movs r1, #0xa1\n"
    "    movs r2, #0\n"
    "    bl SetHeldGraphic__11PlayerActorUii\n"
    "    mov r0, sl\n"
    "    movs r1, #2\n"
    "    movs r2, #0\n"
    "    bl StartActorSpriteEffect\n"
    "    mov r1, sl\n"
    "    adds r1, #0x78\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30C76:\n"
    "    mov r2, sl\n"
    "    adds r2, #0x54\n"
    "    ldrh r0, [r2]\n"
    "    adds r0, #1\n"
    "    strh r0, [r2]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x5a\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    ldrh r1, [r1]\n"
    "    cmp r0, r1\n"
    "    bne .LPlayerAction_30CA2\n"
    "    movs r0, #0\n"
    "    strh r0, [r2]\n"
    "    movs r0, #0x1e\n"
    "    ldr r1, [sp, #0x13c]\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    movs r1, #0xa0\n"
    "    movs r2, #0\n"
    "    bl SetHeldGraphic__11PlayerActorUii\n"
    ".LPlayerAction_30CA2:\n"
    "    cmp r4, #0\n"
    "    bne .LPlayerAction_30CAA\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30CAA:\n"
    "    ldrh r0, [r4, #4]\n"
    "    movs r1, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30CB8\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30CB8:\n"
    "    mov r2, sl\n"
    "    ldr r1, [r2, #0x5c]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x40\n"
    "    ldrb r2, [r0]\n"
    "    mov r4, sl\n"
    "    ldr r3, [r4, #0x34]\n"
    "    mov r0, sp\n"
    "    bl SelectFishingCatch\n"
    "    mov r1, sl\n"
    "    adds r1, #0x60\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r5, r6, r7}\n"
    "    stm r1!, {r5, r6, r7}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    ".LPlayerAction_30CDA:\n"
    "    movs r0, #0x20\n"
    "    ldr r5, [sp, #0x13c]\n"
    "    strb r0, [r5]\n"
    ".LPlayerAction_30CE0:\n"
    "    mov r0, sl\n"
    "    movs r1, #0xa2\n"
    "    movs r2, #1\n"
    "    bl SetHeldGraphic__11PlayerActorUii\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30CEE:\n"
    "    movs r1, #0\n"
    "    mov r6, sl\n"
    "    ldrh r0, [r6, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30CFA\n"
    "    movs r1, #1\n"
    ".LPlayerAction_30CFA:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_30D02\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30D02:\n"
    "    mov r0, sl\n"
    "    bl HideHeldGraphic__11PlayerActor\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x34]\n"
    "    ldr r1, .LPlayerAction_30D50\n"
    "    adds r0, r0, r1\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30D34\n"
    "    ldr r0, [r7, #0x38]\n"
    "    movs r1, #5\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    adds r2, r0, #0\n"
    "    mov r0, sl\n"
    "    adds r0, #0x78\n"
    "    ldrb r0, [r0]\n"
    "    movs r1, #0x32\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30D2E\n"
    "    movs r1, #0x64\n"
    ".LPlayerAction_30D2E:\n"
    "    adds r0, r2, #0\n"
    "    bl AddToolUpgradeExperience\n"
    ".LPlayerAction_30D34:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x60\n"
    "    ldrb r0, [r0, #0xc]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30D4C\n"
    "    mov r0, sl\n"
    "    adds r0, #0x68\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30D54\n"
    ".LPlayerAction_30D4C:\n"
    "    movs r0, #1\n"
    "    b .LPlayerAction_30D56\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30D50: .word 0x000034C4\n"
    ".LPlayerAction_30D54:\n"
    "    movs r0, #0\n"
    ".LPlayerAction_30D56:\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30D5E\n"
    "    bl .LPlayerAction_31B9E\n"
    ".LPlayerAction_30D5E:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x6c\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30D74\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #0x14]\n"
    "    adds r0, #0x80\n"
    "    ldr r1, [r0]\n"
    "    bl .LPlayerAction_31C3A\n"
    ".LPlayerAction_30D74:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x6d\n"
    "    ldrb r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .LPlayerAction_30D80\n"
    "    b .LPlayerAction_30EB4\n"
    ".LPlayerAction_30D80:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x70]\n"
    "    subs r0, #0x35\n"
    "    cmp r0, #5\n"
    "    bhi .LPlayerAction_30DB0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LPlayerAction_30D94\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30D94: .word .LPlayerAction_30D98\n"
    ".LPlayerAction_30D98: @ jump table\n"
    "    .word .LPlayerAction_30DB0 @ case 0\n"
    "    .word .LPlayerAction_30DC4 @ case 1\n"
    "    .word .LPlayerAction_30DD2 @ case 2\n"
    "    .word .LPlayerAction_30DE4 @ case 3\n"
    "    .word .LPlayerAction_30DF4 @ case 4\n"
    "    .word .LPlayerAction_30E02 @ case 5\n"
    ".LPlayerAction_30DB0:\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x38]\n"
    "    adds r0, #0x54\n"
    "    ldr r1, .LPlayerAction_30DC0\n"
    "    bl SetHeldActorGraphicIndex\n"
    "    b .LPlayerAction_30E0E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30DC0: .word 0x00000103\n"
    ".LPlayerAction_30DC4:\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x38]\n"
    "    adds r0, #0x54\n"
    "    movs r1, #7\n"
    "    bl SetHeldActorGraphicIndex\n"
    "    b .LPlayerAction_30E0E\n"
    ".LPlayerAction_30DD2:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    ldr r1, .LPlayerAction_30DE0\n"
    "    bl SetHeldActorGraphicIndex\n"
    "    b .LPlayerAction_30E0E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30DE0: .word 0x00000141\n"
    ".LPlayerAction_30DE4:\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x38]\n"
    "    adds r0, #0x54\n"
    "    movs r1, #0x85\n"
    "    lsls r1, r1, #1\n"
    "    bl SetHeldActorGraphicIndex\n"
    "    b .LPlayerAction_30E0E\n"
    ".LPlayerAction_30DF4:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1, #0x38]\n"
    "    adds r0, #0x54\n"
    "    movs r1, #0x69\n"
    "    bl SetHeldActorGraphicIndex\n"
    "    b .LPlayerAction_30E0E\n"
    ".LPlayerAction_30E02:\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #0x38]\n"
    "    adds r0, #0x54\n"
    "    movs r1, #0xff\n"
    "    bl SetHeldActorGraphicIndex\n"
    ".LPlayerAction_30E0E:\n"
    "    mov r0, sl\n"
    "    bl RefreshHeldItemGraphic__11PlayerActor\n"
    "    movs r4, #0\n"
    "    movs r0, #0x21\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    strb r0, [r3]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r3, [r0]\n"
    "    cmp r3, #1\n"
    "    beq .LPlayerAction_30E62\n"
    "    cmp r3, #1\n"
    "    bgt .LPlayerAction_30E30\n"
    "    cmp r3, #0\n"
    "    beq .LPlayerAction_30E74\n"
    "    b .LPlayerAction_30E86\n"
    ".LPlayerAction_30E30:\n"
    "    cmp r3, #2\n"
    "    beq .LPlayerAction_30E3A\n"
    "    cmp r3, #3\n"
    "    beq .LPlayerAction_30E50\n"
    "    b .LPlayerAction_30E86\n"
    ".LPlayerAction_30E3A:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    ldr r1, .LPlayerAction_30E4C\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r1, [r0, #4]\n"
    "    str r4, [r0, #8]\n"
    "    b .LPlayerAction_30E84\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30E4C: .word 0xFFF60000\n"
    ".LPlayerAction_30E50:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #0xc\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r1, [r0, #4]\n"
    "    str r4, [r0, #8]\n"
    "    b .LPlayerAction_30E84\n"
    ".LPlayerAction_30E62:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    ldr r1, .LPlayerAction_30E70\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r4, [r0, #4]\n"
    "    b .LPlayerAction_30E82\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30E70: .word 0xFFF60000\n"
    ".LPlayerAction_30E74:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #0xc\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r3, [r0, #4]\n"
    ".LPlayerAction_30E82:\n"
    "    str r1, [r0, #8]\n"
    ".LPlayerAction_30E84:\n"
    "    str r2, [r0, #0x14]\n"
    ".LPlayerAction_30E86:\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, [r0]\n"
    "    movs r5, #0xa6\n"
    "    lsls r5, r5, #1\n"
    "    adds r1, r1, r5\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_30F72\n"
    ".LPlayerAction_30EA0:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30F30\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_30EA0\n"
    "    b .LPlayerAction_30F72\n"
    ".LPlayerAction_30EB4:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x68\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30F80\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6, #0x38]\n"
    "    adds r0, #0x54\n"
    "    ldr r1, [r6, #0x68]\n"
    "    str r1, [sp]\n"
    "    bl SetHeldItemFromRucksack\n"
    "    mov r0, sl\n"
    "    bl RefreshHeldItemGraphic__11PlayerActor\n"
    "    movs r0, #0x21\n"
    "    ldr r7, [sp, #0x13c]\n"
    "    strb r0, [r7]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_30F22\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_30EF0\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30F34\n"
    "    b .LPlayerAction_30F46\n"
    ".LPlayerAction_30EF0:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_30EFA\n"
    "    cmp r0, #3\n"
    "    beq .LPlayerAction_30F10\n"
    "    b .LPlayerAction_30F46\n"
    ".LPlayerAction_30EFA:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    ldr r1, .LPlayerAction_30F0C\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r1, [r0, #4]\n"
    "    str r4, [r0, #8]\n"
    "    b .LPlayerAction_30F44\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30F0C: .word 0xFFF60000\n"
    ".LPlayerAction_30F10:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #0xc\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r1, [r0, #4]\n"
    "    str r4, [r0, #8]\n"
    "    b .LPlayerAction_30F44\n"
    ".LPlayerAction_30F22:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    ldr r1, .LPlayerAction_30F2C\n"
    "    b .LPlayerAction_30F3C\n"
    "    .align 2, 0\n"
    ".LPlayerAction_30F2C: .word 0xFFF60000\n"
    ".LPlayerAction_30F30:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_30F76\n"
    ".LPlayerAction_30F34:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #0xc\n"
    ".LPlayerAction_30F3C:\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0xc\n"
    "    str r4, [r0, #4]\n"
    "    str r1, [r0, #8]\n"
    ".LPlayerAction_30F44:\n"
    "    str r2, [r0, #0x14]\n"
    ".LPlayerAction_30F46:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_30F72\n"
    ".LPlayerAction_30F60:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_30F30\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_30F60\n"
    ".LPlayerAction_30F72:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_30F76:\n"
    "    movs r1, #0x6a\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30F80:\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    strb r4, [r3]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30F88:\n"
    "    movs r1, #0\n"
    "    mov r5, sl\n"
    "    ldrh r0, [r5, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30F94\n"
    "    movs r1, #1\n"
    ".LPlayerAction_30F94:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_30F9C\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30F9C:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r2, [r0]\n"
    "    movs r7, #0xa0\n"
    "    lsls r7, r7, #1\n"
    "    adds r2, r2, r7\n"
    "    add r1, sp, #0xc4\n"
    "    movs r3, #0xf4\n"
    "    lsls r3, r3, #2\n"
    "    movs r4, #0\n"
    "    str r3, [r1]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r2]\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x13c]\n"
    "    strb r4, [r0]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa8\n"
    "    lsls r1, r1, #0xd\n"
    "    str r4, [r0, #4]\n"
    "    str r4, [r0, #8]\n"
    "    str r1, [r0, #0x14]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_30FD2:\n"
    "    mov r1, sl\n"
    "    ldr r1, [r1]\n"
    "    str r1, [sp, #0x11c]\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x120]\n"
    "    mov r3, sl\n"
    "    adds r3, #0x4a\n"
    "    str r3, [sp, #0x14c]\n"
    "    mov r4, sl\n"
    "    adds r4, #0x48\n"
    "    str r4, [sp, #0x144]\n"
    "    mov r5, sl\n"
    "    adds r5, #0x49\n"
    "    str r5, [sp, #0x148]\n"
    ".LPlayerAction_30FEE:\n"
    "    ldr r6, [sp, #0x14c]\n"
    "    ldr r7, [sp, #0x120]\n"
    "    adds r0, r6, r7\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_30FFC\n"
    "    b .LPlayerAction_311E2\n"
    ".LPlayerAction_30FFC:\n"
    "    ldr r1, [sp, #0x144]\n"
    "    ldrb r0, [r1]\n"
    "    adds r3, r0, #1\n"
    "    add r1, sp, #0xcc\n"
    "    str r3, [r1]\n"
    "    adds r2, r7, #0\n"
    "    subs r2, #2\n"
    "    str r2, [r1, #4]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    adds r4, r1, #0\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_31030\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_31022\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31028\n"
    "    b .LPlayerAction_3103E\n"
    ".LPlayerAction_31022:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_3103A\n"
    "    b .LPlayerAction_3103E\n"
    ".LPlayerAction_31028:\n"
    "    ldr r0, [r4]\n"
    "    str r2, [r4]\n"
    "    str r0, [r4, #4]\n"
    "    b .LPlayerAction_3103E\n"
    ".LPlayerAction_31030:\n"
    "    rsbs r0, r2, #0\n"
    "    str r0, [r4]\n"
    "    rsbs r0, r3, #0\n"
    "    str r0, [r4, #4]\n"
    "    b .LPlayerAction_3103E\n"
    ".LPlayerAction_3103A:\n"
    "    rsbs r0, r3, #0\n"
    "    str r0, [r4]\n"
    ".LPlayerAction_3103E:\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    "    movs r5, #0xa\n"
    "    ldrsh r1, [r3, r5]\n"
    "    ldr r4, [r4]\n"
    "    movs r6, #0xe\n"
    "    ldrsh r3, [r3, r6]\n"
    "    add r0, sp, #0xcc\n"
    "    ldr r6, [r0, #4]\n"
    "    mov sb, sp\n"
    "    lsls r4, r4, #4\n"
    "    adds r4, r4, r1\n"
    "    lsls r6, r6, #4\n"
    "    adds r6, r6, r3\n"
    "    ldr r7, .LPlayerAction_31120\n"
    "    mov ip, r7\n"
    "    adds r1, r2, #0\n"
    "    mov r0, ip\n"
    "    ands r1, r0\n"
    "    mov r5, sb\n"
    "    ldrh r3, [r5]\n"
    "    ldr r7, .LPlayerAction_31124\n"
    "    mov r8, r7\n"
    "    mov r0, r8\n"
    "    ands r0, r3\n"
    "    orrs r0, r1\n"
    "    strh r0, [r5]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r1, r4, #0x10\n"
    "    movs r7, #0x3f\n"
    "    ands r1, r7\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r5, [r5, #1]\n"
    "    movs r3, #3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r5\n"
    "    orrs r0, r1\n"
    "    mov r1, sb\n"
    "    strb r0, [r1, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r5, ip\n"
    "    ands r4, r5\n"
    "    ldrh r1, [r1, #2]\n"
    "    mov r0, r8\n"
    "    ands r0, r1\n"
    "    orrs r0, r4\n"
    "    mov r1, sb\n"
    "    strh r0, [r1, #2]\n"
    "    lsls r6, r6, #0x10\n"
    "    lsrs r0, r6, #0x10\n"
    "    ands r0, r7\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r1, [r1, #3]\n"
    "    ands r3, r1\n"
    "    orrs r3, r0\n"
    "    mov r4, sb\n"
    "    strb r3, [r4, #3]\n"
    "    lsrs r6, r6, #0x16\n"
    "    ands r6, r5\n"
    "    ldrh r0, [r4, #4]\n"
    "    mov r5, r8\n"
    "    ands r5, r0\n"
    "    orrs r5, r6\n"
    "    strh r5, [r4, #4]\n"
    "    add r4, sp, #8\n"
    "    ldr r6, [sp, #0x11c]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r1, #0x34]\n"
    "    adds r1, r6, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp]\n"
    "    lsls r0, r0, #6\n"
    "    asrs r0, r0, #0x10\n"
    "    cmp r0, #0\n"
    "    bge .LPlayerAction_310DA\n"
    "    adds r0, #7\n"
    ".LPlayerAction_310DA:\n"
    "    asrs r5, r0, #3\n"
    "    mov r0, sp\n"
    "    ldrb r2, [r0, #3]\n"
    "    lsrs r2, r2, #2\n"
    "    ldrh r0, [r0, #4]\n"
    "    ldr r1, .LPlayerAction_31120\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #6\n"
    "    orrs r0, r2\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r0, r0, #0x10\n"
    "    cmp r0, #0\n"
    "    bge .LPlayerAction_310F6\n"
    "    adds r0, #7\n"
    ".LPlayerAction_310F6:\n"
    "    asrs r3, r0, #3\n"
    "    ldr r2, [sp, #8]\n"
    "    ldrh r0, [r4, #8]\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_31128\n"
    "    cmp r5, r0\n"
    "    bhi .LPlayerAction_31128\n"
    "    ldrh r7, [r4, #0xa]\n"
    "    cmp r3, r7\n"
    "    bhi .LPlayerAction_31128\n"
    "    ldr r1, [r4, #4]\n"
    "    muls r0, r3, r0\n"
    "    adds r0, r0, r5\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_31118\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    ".LPlayerAction_31118:\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r2, r0\n"
    "    b .LPlayerAction_3112A\n"
    "    .align 2, 0\n"
    ".LPlayerAction_31120: .word 0x000003FF\n"
    ".LPlayerAction_31124: .word 0xFFFFFC00\n"
    ".LPlayerAction_31128:\n"
    "    movs r0, #0\n"
    ".LPlayerAction_3112A:\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_311E2\n"
    "    ldr r1, [r0]\n"
    "    lsls r0, r1, #0x1f\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_3113C\n"
    "    lsls r0, r1, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .LPlayerAction_31148\n"
    ".LPlayerAction_3113C:\n"
    "    ldr r0, [sp, #0x14c]\n"
    "    ldr r2, [sp, #0x120]\n"
    "    adds r1, r0, r2\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    b .LPlayerAction_311E2\n"
    ".LPlayerAction_31148:\n"
    "    ldr r3, [sp, #0x11c]\n"
    "    ldr r0, [r3]\n"
    "    adds r0, #0xc0\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r3, #0\n"
    "    mov r1, sp\n"
    "    bl _call_via_r2\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #4\n"
    "    bne .LPlayerAction_31170\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x34]\n"
    "    adds r0, #0x14\n"
    "    bl GetUnkFlag12__C4Farm\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31170\n"
    "    movs r4, #1\n"
    ".LPlayerAction_31170:\n"
    "    cmp r4, #4\n"
    "    bhi .LPlayerAction_311CA\n"
    "    lsls r0, r4, #2\n"
    "    ldr r1, .LPlayerAction_31180\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LPlayerAction_31180: .word .LPlayerAction_31184\n"
    ".LPlayerAction_31184: @ jump table\n"
    "    .word .LPlayerAction_311CA @ case 0\n"
    "    .word .LPlayerAction_311CA @ case 1\n"
    "    .word .LPlayerAction_31198 @ case 2\n"
    "    .word .LPlayerAction_311CA @ case 3\n"
    "    .word .LPlayerAction_311B8 @ case 4\n"
    ".LPlayerAction_31198:\n"
    "    bl rand\n"
    "    adds r1, r0, #0\n"
    "    mov r2, sl\n"
    "    adds r2, #0x50\n"
    "    cmp r1, #0\n"
    "    bge .LPlayerAction_311A8\n"
    "    adds r0, #0xf\n"
    ".LPlayerAction_311A8:\n"
    "    asrs r0, r0, #4\n"
    "    lsls r0, r0, #4\n"
    "    subs r0, r1, r0\n"
    "    adds r0, #5\n"
    "    ldrh r6, [r2]\n"
    "    adds r0, r0, r6\n"
    "    strh r0, [r2]\n"
    "    b .LPlayerAction_311CA\n"
    ".LPlayerAction_311B8:\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7, #0x34]\n"
    "    adds r0, #0x14\n"
    "    bl method_08009F80__4Farm\n"
    "    mov r1, sl\n"
    "    adds r1, #0x52\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    ".LPlayerAction_311CA:\n"
    "    movs r3, #0\n"
    "    mov r2, sl\n"
    "    adds r2, #0x78\n"
    "    ldrb r1, [r2]\n"
    "    cmp r4, #0\n"
    "    beq .LPlayerAction_311DA\n"
    "    movs r0, #1\n"
    "    orrs r1, r0\n"
    ".LPlayerAction_311DA:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_311E0\n"
    "    movs r3, #1\n"
    ".LPlayerAction_311E0:\n"
    "    strb r3, [r2]\n"
    ".LPlayerAction_311E2:\n"
    "    ldr r0, [sp, #0x120]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x120]\n"
    "    cmp r0, #4\n"
    "    bhi .LPlayerAction_311EE\n"
    "    b .LPlayerAction_30FEE\n"
    ".LPlayerAction_311EE:\n"
    "    ldr r1, [sp, #0x144]\n"
    "    ldrb r0, [r1]\n"
    "    adds r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    ldr r2, [sp, #0x148]\n"
    "    ldrb r2, [r2]\n"
    "    cmp r0, r2\n"
    "    beq .LPlayerAction_31206\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_31206:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x34]\n"
    "    ldr r4, .LPlayerAction_3124C\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31232\n"
    "    ldr r0, [r3, #0x38]\n"
    "    movs r1, #0\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    adds r2, r0, #0\n"
    "    mov r0, sl\n"
    "    adds r0, #0x78\n"
    "    ldrb r0, [r0]\n"
    "    movs r1, #0x32\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_3122C\n"
    "    movs r1, #0x64\n"
    ".LPlayerAction_3122C:\n"
    "    adds r0, r2, #0\n"
    "    bl AddToolUpgradeExperience\n"
    ".LPlayerAction_31232:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x52\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31250\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x14]\n"
    "    adds r0, #0x80\n"
    "    ldr r1, [r0]\n"
    "    mov r0, sl\n"
    "    bl _call_via_r1\n"
    "    b .LPlayerAction_31268\n"
    "    .align 2, 0\n"
    ".LPlayerAction_3124C: .word 0x000034C4\n"
    ".LPlayerAction_31250:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x50\n"
    "    ldrh r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31264\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GivePlayerMoney\n"
    "    b .LPlayerAction_31268\n"
    ".LPlayerAction_31264:\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r0, [r6]\n"
    ".LPlayerAction_31268:\n"
    "    ldr r7, [sp, #0x11c]\n"
    "    ldr r0, [r7]\n"
    "    adds r0, #0xf8\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_3127A:\n"
    "    mov r3, sl\n"
    "    adds r3, #0x4e\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4f\n"
    "    ldrb r2, [r3]\n"
    "    ldrb r0, [r0]\n"
    "    cmp r2, r0\n"
    "    beq .LPlayerAction_3129E\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31296\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31296:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_3129E\n"
    "    adds r0, r2, #1\n"
    "    strb r0, [r3]\n"
    ".LPlayerAction_3129E:\n"
    "    mov r5, sl\n"
    "    ldr r6, [r5, #0x48]\n"
    "    adds r5, r6, #0\n"
    "    adds r5, #0xe1\n"
    "    mov r4, sl\n"
    "    adds r4, #0x4c\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r5, #0\n"
    "    adds r2, r4, #0\n"
    "    bl find__H2ZPUcZUc_X01T0RCX11G26random_access_iterator_tag_X01\n"
    "    str r4, [sp, #0x154]\n"
    "    cmp r0, r5\n"
    "    beq .LPlayerAction_313AC\n"
    "    subs r5, r0, r6\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0xf\n"
    "    bl __umodsi3\n"
    "    subs r6, r0, #7\n"
    "    add r4, sp, #0xd4\n"
    "    str r6, [r4]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0xf\n"
    "    bl __udivsi3\n"
    "    subs r1, r0, #7\n"
    "    str r1, [r4, #4]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_312F8\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_312EA\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_312F0\n"
    "    b .LPlayerAction_31306\n"
    ".LPlayerAction_312EA:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_31302\n"
    "    b .LPlayerAction_31306\n"
    ".LPlayerAction_312F0:\n"
    "    ldr r0, [r4]\n"
    "    str r1, [r4]\n"
    "    str r0, [r4, #4]\n"
    "    b .LPlayerAction_31306\n"
    ".LPlayerAction_312F8:\n"
    "    rsbs r0, r1, #0\n"
    "    str r0, [r4]\n"
    "    rsbs r0, r6, #0\n"
    "    str r0, [r4, #4]\n"
    "    b .LPlayerAction_31306\n"
    ".LPlayerAction_31302:\n"
    "    rsbs r0, r6, #0\n"
    "    str r0, [r4]\n"
    ".LPlayerAction_31306:\n"
    "    mov r6, sl\n"
    "    ldrh r2, [r6, #4]\n"
    "    movs r7, #0xa\n"
    "    ldrsh r1, [r6, r7]\n"
    "    ldr r3, [r4]\n"
    "    movs r0, #0xe\n"
    "    ldrsh r5, [r6, r0]\n"
    "    add r0, sp, #0xd4\n"
    "    ldr r4, [r0, #4]\n"
    "    mov r6, sp\n"
    "    lsls r3, r3, #4\n"
    "    adds r3, r3, r1\n"
    "    lsls r4, r4, #4\n"
    "    adds r4, r4, r5\n"
    "    ldr r1, .LPlayerAction_31400\n"
    "    mov sb, r1\n"
    "    mov r5, sb\n"
    "    ands r2, r5\n"
    "    ldrh r1, [r6]\n"
    "    ldr r5, .LPlayerAction_31404\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strh r0, [r6]\n"
    "    lsls r3, r3, #0x10\n"
    "    lsrs r1, r3, #0x10\n"
    "    movs r7, #0x3f\n"
    "    mov ip, r7\n"
    "    mov r0, ip\n"
    "    ands r1, r0\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r2, [r6, #1]\n"
    "    mov r8, r2\n"
    "    movs r2, #3\n"
    "    adds r0, r2, #0\n"
    "    mov r7, r8\n"
    "    ands r0, r7\n"
    "    orrs r0, r1\n"
    "    strb r0, [r6, #1]\n"
    "    lsrs r3, r3, #0x16\n"
    "    mov r0, sb\n"
    "    ands r3, r0\n"
    "    ldrh r1, [r6, #2]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strh r0, [r6, #2]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r0, r4, #0x10\n"
    "    mov r1, ip\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r1, [r6, #3]\n"
    "    ands r2, r1\n"
    "    orrs r2, r0\n"
    "    strb r2, [r6, #3]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r2, sb\n"
    "    ands r4, r2\n"
    "    ldrh r0, [r6, #4]\n"
    "    ands r5, r0\n"
    "    orrs r5, r4\n"
    "    strh r5, [r6, #4]\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0]\n"
    "    adds r1, #0xd4\n"
    "    ldr r2, [r1]\n"
    "    mov r1, sp\n"
    "    bl _call_via_r2\n"
    "    mov r3, sl\n"
    "    adds r3, #0x78\n"
    "    ldrb r1, [r3]\n"
    "    rsbs r2, r1, #0\n"
    "    orrs r2, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    orrs r1, r2\n"
    "    lsrs r1, r1, #0x1f\n"
    "    strb r1, [r3]\n"
    ".LPlayerAction_313AC:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4d\n"
    "    ldr r4, [sp, #0x154]\n"
    "    ldrb r1, [r4]\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, r1\n"
    "    bhi .LPlayerAction_3140C\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x34]\n"
    "    ldr r6, .LPlayerAction_31408\n"
    "    adds r0, r0, r6\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_313E6\n"
    "    ldr r0, [r5, #0x38]\n"
    "    movs r1, #1\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    adds r2, r0, #0\n"
    "    mov r0, sl\n"
    "    adds r0, #0x78\n"
    "    ldrb r0, [r0]\n"
    "    movs r1, #0x32\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_313E0\n"
    "    movs r1, #0x64\n"
    ".LPlayerAction_313E0:\n"
    "    adds r0, r2, #0\n"
    "    bl AddToolUpgradeExperience\n"
    ".LPlayerAction_313E6:\n"
    "    movs r1, #0\n"
    "    mov r7, sl\n"
    "    ldrh r0, [r7, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_313F2\n"
    "    movs r1, #1\n"
    ".LPlayerAction_313F2:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_313F8\n"
    "    b .LPlayerAction_31A10\n"
    ".LPlayerAction_313F8:\n"
    "    movs r0, #0x1d\n"
    "    bl .LPlayerAction_31C9E\n"
    "    .align 2, 0\n"
    ".LPlayerAction_31400: .word 0x000003FF\n"
    ".LPlayerAction_31404: .word 0xFFFFFC00\n"
    ".LPlayerAction_31408: .word 0x000034C4\n"
    ".LPlayerAction_3140C:\n"
    "    adds r0, r1, #1\n"
    "    ldr r3, [sp, #0x154]\n"
    "    strb r0, [r3]\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_31416:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31422\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31422:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_3142A\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_3142A:\n"
    "    b .LPlayerAction_317F0\n"
    ".LPlayerAction_3142C:\n"
    "    movs r1, #0\n"
    "    mov r6, sl\n"
    "    ldrh r0, [r6, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31438\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31438:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31440\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_31440:\n"
    "    movs r0, #0\n"
    "    ldr r7, [sp, #0x13c]\n"
    "    strb r0, [r7]\n"
    "    mov r0, sl\n"
    "    bl GetMaxWateringCanCapacity__C11PlayerActor\n"
    "    adds r1, r0, #0\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #0x38]\n"
    "    bl func_0800ED3C\n"
    "    bl .LPlayerAction_31CA2\n"
    ".LPlayerAction_3145A:\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3, #0x38]\n"
    "    bl func_0800E94C\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_3149C\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x34]\n"
    "    ldr r5, .LPlayerAction_31498\n"
    "    adds r0, r0, r5\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31476\n"
    "    b .LPlayerAction_31B26\n"
    ".LPlayerAction_31476:\n"
    "    ldr r0, [r4, #0x38]\n"
    "    movs r1, #4\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    adds r2, r0, #0\n"
    "    mov r0, sl\n"
    "    adds r0, #0x78\n"
    "    ldrb r0, [r0]\n"
    "    movs r1, #0x32\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_3148E\n"
    "    movs r1, #0x64\n"
    ".LPlayerAction_3148E:\n"
    "    adds r0, r2, #0\n"
    "    bl AddToolUpgradeExperience\n"
    "    b .LPlayerAction_31B26\n"
    "    .align 2, 0\n"
    ".LPlayerAction_31498: .word 0x000034C4\n"
    ".LPlayerAction_3149C:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x48\n"
    "    mov r3, sl\n"
    "    adds r3, #0x4a\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x18\n"
    "    asrs r0, r0, #0x18\n"
    "    ldrb r7, [r3]\n"
    "    adds r6, r0, r7\n"
    "    add r1, sp, #0xdc\n"
    "    str r6, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x49\n"
    "    mov r2, sl\n"
    "    adds r2, #0x4b\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x18\n"
    "    asrs r0, r0, #0x18\n"
    "    ldrb r4, [r2]\n"
    "    adds r5, r0, r4\n"
    "    str r5, [r1, #4]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    str r3, [sp, #0x14c]\n"
    "    str r2, [sp, #0x150]\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_314EC\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_314DE\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_314E4\n"
    "    b .LPlayerAction_314FA\n"
    ".LPlayerAction_314DE:\n"
    "    cmp r0, #2\n"
    "    beq .LPlayerAction_314F6\n"
    "    b .LPlayerAction_314FA\n"
    ".LPlayerAction_314E4:\n"
    "    ldr r0, [r1]\n"
    "    str r5, [r1]\n"
    "    str r0, [r1, #4]\n"
    "    b .LPlayerAction_314FA\n"
    ".LPlayerAction_314EC:\n"
    "    rsbs r0, r5, #0\n"
    "    str r0, [r1]\n"
    "    rsbs r0, r6, #0\n"
    "    str r0, [r1, #4]\n"
    "    b .LPlayerAction_314FA\n"
    ".LPlayerAction_314F6:\n"
    "    rsbs r0, r6, #0\n"
    "    str r0, [r1]\n"
    ".LPlayerAction_314FA:\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0]\n"
    "    adds r2, #0xd8\n"
    "    str r2, [sp, #0x124]\n"
    "    ldrh r3, [r5, #4]\n"
    "    movs r6, #0xa\n"
    "    ldrsh r2, [r5, r6]\n"
    "    ldr r4, [r1]\n"
    "    movs r7, #0xe\n"
    "    ldrsh r6, [r5, r7]\n"
    "    add r1, sp, #0xdc\n"
    "    ldr r5, [r1, #4]\n"
    "    mov r8, sp\n"
    "    lsls r4, r4, #4\n"
    "    adds r4, r4, r2\n"
    "    lsls r5, r5, #4\n"
    "    adds r5, r5, r6\n"
    "    str r5, [sp, #0x188]\n"
    "    ldr r1, .LPlayerAction_31608\n"
    "    adds r7, r1, #0\n"
    "    ands r3, r7\n"
    "    mov r5, r8\n"
    "    ldrh r2, [r5]\n"
    "    ldr r6, .LPlayerAction_3160C\n"
    "    adds r1, r6, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r3\n"
    "    strh r1, [r5]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r1, #0x3f\n"
    "    mov ip, r1\n"
    "    ands r2, r1\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r3, [r5, #1]\n"
    "    mov sb, r3\n"
    "    movs r3, #3\n"
    "    adds r1, r3, #0\n"
    "    mov r5, sb\n"
    "    ands r1, r5\n"
    "    orrs r1, r2\n"
    "    mov r2, r8\n"
    "    strb r1, [r2, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    ands r4, r7\n"
    "    ldrh r2, [r2, #2]\n"
    "    adds r1, r6, #0\n"
    "    ands r1, r2\n"
    "    orrs r1, r4\n"
    "    mov r4, r8\n"
    "    strh r1, [r4, #2]\n"
    "    ldr r1, [sp, #0x188]\n"
    "    lsls r5, r1, #0x10\n"
    "    lsrs r1, r5, #0x10\n"
    "    mov r2, ip\n"
    "    ands r1, r2\n"
    "    lsls r1, r1, #2\n"
    "    ldrb r2, [r4, #3]\n"
    "    ands r3, r2\n"
    "    orrs r3, r1\n"
    "    strb r3, [r4, #3]\n"
    "    lsrs r5, r5, #0x16\n"
    "    ands r5, r7\n"
    "    ldrh r1, [r4, #4]\n"
    "    ands r6, r1\n"
    "    orrs r6, r5\n"
    "    strh r6, [r4, #4]\n"
    "    ldr r3, [sp, #0x124]\n"
    "    ldr r2, [r3]\n"
    "    mov r1, sp\n"
    "    bl _call_via_r2\n"
    "    mov r4, sl\n"
    "    adds r4, #0x78\n"
    "    ldrb r1, [r4]\n"
    "    rsbs r2, r1, #0\n"
    "    orrs r2, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    orrs r1, r2\n"
    "    lsrs r1, r1, #0x1f\n"
    "    strb r1, [r4]\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x38]\n"
    "    movs r1, #1\n"
    "    bl func_0800ED54\n"
    "    ldr r1, [sp, #0x150]\n"
    "    ldrb r0, [r1]\n"
    "    adds r0, #1\n"
    "    strb r0, [r1]\n"
    "    movs r2, #0xff\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4d\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    ldrb r1, [r1]\n"
    "    cmp r0, r1\n"
    "    beq .LPlayerAction_315C8\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_315C8:\n"
    "    ldr r6, [sp, #0x14c]\n"
    "    ldrb r0, [r6]\n"
    "    adds r0, #1\n"
    "    strb r0, [r6]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x4c\n"
    "    ands r0, r2\n"
    "    ldrb r1, [r1]\n"
    "    cmp r0, r1\n"
    "    bne .LPlayerAction_31614\n"
    "    ldr r0, [r5, #0x34]\n"
    "    ldr r7, .LPlayerAction_31610\n"
    "    adds r0, r0, r7\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_315EA\n"
    "    b .LPlayerAction_31A10\n"
    ".LPlayerAction_315EA:\n"
    "    ldr r0, [r5, #0x38]\n"
    "    movs r1, #4\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    adds r2, r0, #0\n"
    "    ldrb r0, [r4]\n"
    "    movs r1, #0x32\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_315FE\n"
    "    movs r1, #0x64\n"
    ".LPlayerAction_315FE:\n"
    "    adds r0, r2, #0\n"
    "    bl AddToolUpgradeExperience\n"
    "    b .LPlayerAction_31A10\n"
    "    .align 2, 0\n"
    ".LPlayerAction_31608: .word 0x000003FF\n"
    ".LPlayerAction_3160C: .word 0xFFFFFC00\n"
    ".LPlayerAction_31610: .word 0x000034C4\n"
    ".LPlayerAction_31614:\n"
    "    movs r0, #0\n"
    "    ldr r2, [sp, #0x150]\n"
    "    b .LPlayerAction_31CA0\n"
    ".LPlayerAction_3161A:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_3162C\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_3162C:\n"
    "    movs r0, #5\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    strb r0, [r3]\n"
    "    b .LPlayerAction_31B0C\n"
    ".LPlayerAction_31634:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31640\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31640:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31646\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31646:\n"
    "    mov r6, sl\n"
    "    ldr r5, [r6]\n"
    "    add r4, sp, #8\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sl\n"
    "    bl GetLocation__C12AActorEntity\n"
    "    mov r0, sp\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    mov r2, sl\n"
    "    adds r2, #0x79\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #1\n"
    "    ands r0, r1\n"
    "    adds r4, r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31684\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x2b\n"
    "    bl _call_via_r2\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31684\n"
    "    mov r1, sp\n"
    "    bl RespondToCall__8DogActorRC8Location\n"
    ".LPlayerAction_31684:\n"
    "    ldrb r1, [r4]\n"
    "    movs r0, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_316A4\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x2c\n"
    "    bl _call_via_r2\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_316A4\n"
    "    mov r1, sp\n"
    "    bl RespondToCall__10HorseActorRC8Location\n"
    ".LPlayerAction_316A4:\n"
    "    movs r4, #1\n"
    ".LPlayerAction_316A6:\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [r0, #0x40]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_316BC\n"
    "    mov r1, sp\n"
    "    bl PauseNpcNearLocation\n"
    ".LPlayerAction_316BC:\n"
    "    adds r4, #1\n"
    "    cmp r4, #0x23\n"
    "    ble .LPlayerAction_316A6\n"
    "\n"
    ".LPlayerAction_316C2: @ 0x080316C2\n"
    "    movs r0, #0\n"
    "    ldr r7, [sp, #0x13c]\n"
    "    strb r0, [r7]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_316CA:\n"
    "    movs r1, #0\n"
    "    mov r2, sl\n"
    "    ldrh r0, [r2, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_316D6\n"
    "    movs r1, #1\n"
    ".LPlayerAction_316D6:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_316DC\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_316DC:\n"
    "    movs r0, #4\n"
    "    b .LPlayerAction_31C18\n"
    ".LPlayerAction_316E0:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_31732\n"
    ".LPlayerAction_316E4:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_316F0\n"
    "    movs r1, #1\n"
    ".LPlayerAction_316F0:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_316F6\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_316F6:\n"
    "    mov r0, sl\n"
    "    bl RefreshHeldItemGraphic__11PlayerActor\n"
    "    movs r0, #0x14\n"
    "    ldr r5, [sp, #0x13c]\n"
    "    strb r0, [r5]\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    movs r7, #0xa6\n"
    "    lsls r7, r7, #1\n"
    "    adds r1, r1, r7\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_3172E\n"
    ".LPlayerAction_3171C:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_316E0\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_3171C\n"
    ".LPlayerAction_3172E:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_31732:\n"
    "    movs r1, #0x6b\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_3173A:\n"
    "    movs r1, #0\n"
    "    mov r2, sl\n"
    "    ldrh r0, [r2, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31746\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31746:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_3174C\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_3174C:\n"
    "    movs r0, #4\n"
    "    b .LPlayerAction_31C18\n"
    ".LPlayerAction_31750:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_3175C\n"
    "    movs r1, #1\n"
    ".LPlayerAction_3175C:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31762\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31762:\n"
    "    movs r0, #6\n"
    "    ldr r5, [sp, #0x13c]\n"
    "    strb r0, [r5]\n"
    "    mov r0, sl\n"
    "    movs r1, #8\n"
    "    movs r2, #1\n"
    "    bl StartActorSpriteEffect\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31774:\n"
    "    movs r1, #0\n"
    "    mov r6, sl\n"
    "    ldrh r0, [r6, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31780\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31780:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_317B8\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    movs r1, #0x2c\n"
    "    bl _call_via_r2\n"
    "    ldr r1, [r0, #8]\n"
    "    str r1, [r7, #8]\n"
    "    ldr r1, [r0, #0xc]\n"
    "    str r1, [r7, #0xc]\n"
    "    movs r1, #0\n"
    "    str r1, [r7, #0x18]\n"
    "    str r1, [r7, #0x1c]\n"
    "    adds r0, #0x20\n"
    "    ldrb r1, [r0]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, r1\n"
    "    beq .LPlayerAction_317B4\n"
    "    mov r0, sl\n"
    "    bl SetAnimFacing__12AActorEntityUi\n"
    ".LPlayerAction_317B4:\n"
    "    movs r0, #7\n"
    "    b .LPlayerAction_31A12\n"
    ".LPlayerAction_317B8:\n"
    "    mov r0, sl\n"
    "    adds r0, #0xb8\n"
    "    ldr r0, [r0]\n"
    "    mov r2, sl\n"
    "    str r0, [r2, #0x18]\n"
    "    mov r0, sl\n"
    "    adds r0, #0xbc\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r2, #0x1c]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_317CC:\n"
    "    movs r1, #0\n"
    "    mov r3, sl\n"
    "    ldrh r0, [r3, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_317D8\n"
    "    movs r1, #1\n"
    ".LPlayerAction_317D8:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_317DE\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_317DE:\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    movs r1, #0x2c\n"
    "    bl _call_via_r2\n"
    "    bl EndRiding__10HorseActor\n"
    ".LPlayerAction_317F0:\n"
    "    movs r0, #0\n"
    "\n"
    ".LPlayerAction_317F2: @ 0x080317F2\n"
    "    ldr r5, [sp, #0x13c]\n"
    "    strb r0, [r5]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_317F8:\n"
    "    movs r1, #0\n"
    "    mov r6, sl\n"
    "    ldrh r0, [r6, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31804\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31804:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_3180A\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_3180A:\n"
    "    movs r0, #0\n"
    "    ldr r7, [sp, #0x13c]\n"
    "    strb r0, [r7]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x88\n"
    "    movs r2, #0xa8\n"
    "    lsls r2, r2, #0xd\n"
    "    str r0, [r1, #4]\n"
    "    str r0, [r1, #8]\n"
    "    str r2, [r1, #0x14]\n"
    "    mov r0, sl\n"
    "    bl CheckPlayerCollectionEvents\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31826:\n"
    "    movs r1, #0\n"
    "    mov r2, sl\n"
    "    ldrh r0, [r2, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31832\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31832:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31838\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31838:\n"
    "    movs r0, #0\n"
    "    b .LPlayerAction_31C18\n"
    ".LPlayerAction_3183C:\n"
    "    movs r1, #0\n"
    "    mov r4, sl\n"
    "    ldrh r0, [r4, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31848\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31848:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_3184E\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_3184E:\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5, #0x14]\n"
    "    b .LPlayerAction_31C38\n"
    ".LPlayerAction_31854:\n"
    "    movs r1, #0\n"
    "    mov r6, sl\n"
    "    ldrh r0, [r6, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31860\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31860:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31866\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31866:\n"
    "    movs r4, #0\n"
    "    movs r0, #0x2b\n"
    "    ldr r7, [sp, #0x13c]\n"
    "    strb r0, [r7]\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    ldr r3, [r0]\n"
    "    movs r2, #0xa0\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r3, r2\n"
    "    add r1, sp, #0xe4\n"
    "    ldr r2, .LPlayerAction_3188C\n"
    "    str r2, [r1]\n"
    "    str r4, [r1, #4]\n"
    "    ldr r3, [r3]\n"
    "    movs r2, #2\n"
    "    bl _call_via_r3\n"
    "    b .LPlayerAction_31CA2\n"
    "    .align 2, 0\n"
    ".LPlayerAction_3188C: .word 0x000002B6\n"
    ".LPlayerAction_31890:\n"
    "    movs r1, #0\n"
    "    mov r3, sl\n"
    "    ldrh r0, [r3, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_3189C\n"
    "    movs r1, #1\n"
    ".LPlayerAction_3189C:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_318E8\n"
    "    movs r0, #0\n"
    "    movs r1, #7\n"
    "    ldr r4, [sp, #0x13c]\n"
    "    strb r1, [r4]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3e\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    blt .LPlayerAction_31982\n"
    "    cmp r0, #1\n"
    "    ble .LPlayerAction_318D4\n"
    "    cmp r0, #3\n"
    "    bgt .LPlayerAction_31982\n"
    "    mov r5, sl\n"
    "    ldr r1, [r5, #8]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x84\n"
    "    movs r6, #0\n"
    "    ldrsh r0, [r0, r6]\n"
    "    lsls r0, r0, #0x10\n"
    "    subs r0, r0, r1\n"
    "    str r0, [r5, #0x18]\n"
    "    b .LPlayerAction_31982\n"
    ".LPlayerAction_318D4:\n"
    "    mov r7, sl\n"
    "    ldr r1, [r7, #0xc]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x84\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r0, r2]\n"
    "    lsls r0, r0, #0x10\n"
    "    subs r0, r0, r1\n"
    "    str r0, [r7, #0x1c]\n"
    "    b .LPlayerAction_31982\n"
    ".LPlayerAction_318E8:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bge .LPlayerAction_318F4\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_318F4:\n"
    "    cmp r0, #1\n"
    "    ble .LPlayerAction_3190A\n"
    "    cmp r0, #3\n"
    "    ble .LPlayerAction_318FE\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_318FE:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x80\n"
    "    ldr r0, [r0]\n"
    "    mov r3, sl\n"
    "    str r0, [r3, #0x18]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_3190A:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x80\n"
    "    ldr r0, [r0]\n"
    "    mov r4, sl\n"
    "    str r0, [r4, #0x1c]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31916:\n"
    "    movs r1, #0\n"
    "    mov r5, sl\n"
    "    ldrh r0, [r5, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31922\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31922:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_3198A\n"
    "    movs r0, #0\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r0, [r6]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3e\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    blt .LPlayerAction_3196A\n"
    "    cmp r0, #1\n"
    "    ble .LPlayerAction_31958\n"
    "    cmp r0, #3\n"
    "    bgt .LPlayerAction_3196A\n"
    "    mov r7, sl\n"
    "    ldr r1, [r7, #8]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x84\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r0, r2]\n"
    "    lsls r0, r0, #0x10\n"
    "    subs r0, r0, r1\n"
    "    str r0, [r7, #0x18]\n"
    "    b .LPlayerAction_3196A\n"
    ".LPlayerAction_31958:\n"
    "    mov r3, sl\n"
    "    ldr r1, [r3, #0xc]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x84\n"
    "    movs r4, #0\n"
    "    ldrsh r0, [r0, r4]\n"
    "    lsls r0, r0, #0x10\n"
    "    subs r0, r0, r1\n"
    "    str r0, [r3, #0x1c]\n"
    ".LPlayerAction_3196A:\n"
    "    mov r3, sl\n"
    "    adds r3, #0x88\n"
    "    movs r1, #0\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #1\n"
    "    bne .LPlayerAction_31978\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31978:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_31982\n"
    "    movs r2, #0xa8\n"
    "    lsls r2, r2, #0xd\n"
    "    str r2, [r3, #0x14]\n"
    ".LPlayerAction_31982:\n"
    "    mov r0, sl\n"
    "    bl UpdatePlayerPedometer\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_3198A:\n"
    "    mov r5, sl\n"
    "    ldrh r3, [r5, #0x24]\n"
    "    cmp r3, #0x10\n"
    "    bhi .LPlayerAction_319B8\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    blt .LPlayerAction_319B8\n"
    "    cmp r0, #1\n"
    "    ble .LPlayerAction_319AE\n"
    "    cmp r0, #3\n"
    "    bgt .LPlayerAction_319B8\n"
    "    mov r0, sl\n"
    "    adds r0, #0x80\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r5, #0x18]\n"
    "    b .LPlayerAction_319B8\n"
    ".LPlayerAction_319AE:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x80\n"
    "    ldr r0, [r0]\n"
    "    mov r6, sl\n"
    "    str r0, [r6, #0x1c]\n"
    ".LPlayerAction_319B8:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    movs r2, #0\n"
    "    ldrb r1, [r0]\n"
    "    adds r4, r0, #0\n"
    "    cmp r1, #1\n"
    "    bne .LPlayerAction_319C8\n"
    "    movs r2, #1\n"
    ".LPlayerAction_319C8:\n"
    "    cmp r2, #0\n"
    "    bne .LPlayerAction_319CE\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_319CE:\n"
    "    ldr r2, [r4, #0x14]\n"
    "    adds r0, r2, #0\n"
    "    cmp r3, #0xc\n"
    "    beq .LPlayerAction_319EA\n"
    "    cmp r3, #0xc\n"
    "    bhi .LPlayerAction_319E0\n"
    "    cmp r3, #4\n"
    "    beq .LPlayerAction_319E4\n"
    "    b .LPlayerAction_319EE\n"
    ".LPlayerAction_319E0:\n"
    "    cmp r3, #0x10\n"
    "    bne .LPlayerAction_319EE\n"
    ".LPlayerAction_319E4:\n"
    "    movs r2, #0xe8\n"
    "    lsls r2, r2, #0xd\n"
    "    b .LPlayerAction_319EE\n"
    ".LPlayerAction_319EA:\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #0xe\n"
    ".LPlayerAction_319EE:\n"
    "    cmp r2, r0\n"
    "    bne .LPlayerAction_319F4\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_319F4:\n"
    "    str r2, [r4, #0x14]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_319F8:\n"
    "    movs r1, #0\n"
    "    mov r7, sl\n"
    "    ldrh r0, [r7, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31A04\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31A04:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31A0A\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31A0A:\n"
    "    mov r0, sl\n"
    "    bl RefreshHeldItemGraphic__11PlayerActor\n"
    ".LPlayerAction_31A10:\n"
    "    movs r0, #0\n"
    ".LPlayerAction_31A12:\n"
    "    ldr r1, [sp, #0x13c]\n"
    "    strb r0, [r1]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31A18:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    cmp r2, #0\n"
    "    beq .LPlayerAction_31A2C\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31A2C:\n"
    "    movs r0, #0x30\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    strb r0, [r3]\n"
    "    movs r0, #0x1e\n"
    "    strb r0, [r1]\n"
    "    mov r0, sl\n"
    "    adds r0, #0x88\n"
    "    movs r1, #0xa8\n"
    "    lsls r1, r1, #0xd\n"
    "    str r2, [r0, #4]\n"
    "    str r2, [r0, #8]\n"
    "    str r1, [r0, #0x14]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31A46:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_31A98\n"
    ".LPlayerAction_31A4A:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31A5C\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31A5C:\n"
    "    movs r0, #0xf\n"
    "    ldr r4, [sp, #0x13c]\n"
    "    strb r0, [r4]\n"
    "    mov r0, sl\n"
    "    bl HideHeldGraphic__11PlayerActor\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0]\n"
    "    movs r6, #0xa6\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r1, r6\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_31A94\n"
    ".LPlayerAction_31A82:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31A46\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_31A82\n"
    ".LPlayerAction_31A94:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_31A98:\n"
    "    movs r1, #0x65\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31AA0:\n"
    "    movs r1, #0\n"
    "    mov r7, sl\n"
    "    ldrh r0, [r7, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31AAC\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31AAC:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31AB2\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31AB2:\n"
    "    movs r0, #0x32\n"
    "    ldr r1, [sp, #0x13c]\n"
    "    strb r0, [r1]\n"
    "    b .LPlayerAction_31BBA\n"
    ".LPlayerAction_31ABA:\n"
    "    ldr r0, [r4]\n"
    "    b .LPlayerAction_31B06\n"
    ".LPlayerAction_31ABE:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31AD0\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31AD0:\n"
    "    movs r0, #0x33\n"
    "    ldr r2, [sp, #0x13c]\n"
    "    strb r0, [r2]\n"
    "    mov r3, sl\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, [r0]\n"
    "    movs r4, #0xa6\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r1, r4\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .LPlayerAction_31B02\n"
    ".LPlayerAction_31AF0:\n"
    "    ldr r0, [r4]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31ABA\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    bne .LPlayerAction_31AF0\n"
    ".LPlayerAction_31B02:\n"
    "    subs r0, r5, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_31B06:\n"
    "    movs r1, #0x6b\n"
    "\n"
    ".LPlayerAction_31B08: @ 0x08031B08\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    ".LPlayerAction_31B0C:\n"
    "    mov r0, sl\n"
    "    bl HideHeldGraphic__11PlayerActor\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31B14:\n"
    "    movs r1, #0\n"
    "    mov r5, sl\n"
    "    ldrh r0, [r5, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31B20\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31B20:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31B26\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31B26:\n"
    "    movs r0, #0\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r0, [r6]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31B2E:\n"
    "    movs r1, #0\n"
    "    mov r7, sl\n"
    "    ldrh r0, [r7, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31B3A\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31B3A:\n"
    "    cmp r1, #0\n"
    "    bne .LPlayerAction_31B40\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31B40:\n"
    "    movs r0, #0x38\n"
    "    ldr r1, [sp, #0x13c]\n"
    "    strb r0, [r1]\n"
    "    b .LPlayerAction_31BBA\n"
    ".LPlayerAction_31B48:\n"
    "    ldr r0, [r5]\n"
    "    b .LPlayerAction_31B92\n"
    ".LPlayerAction_31B4C:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31B5E\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31B5E:\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    ldr r1, [r0]\n"
    "    movs r3, #0xa6\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r5, [r0]\n"
    "    ldr r6, [r0, #4]\n"
    "    mov r4, sl\n"
    "    adds r4, #0x88\n"
    "    cmp r5, r6\n"
    "    beq .LPlayerAction_31B8E\n"
    ".LPlayerAction_31B7C:\n"
    "    ldr r0, [r5]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31B48\n"
    "    adds r5, #4\n"
    "    cmp r5, r6\n"
    "    bne .LPlayerAction_31B7C\n"
    ".LPlayerAction_31B8E:\n"
    "    subs r0, r6, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_31B92:\n"
    "    movs r1, #0x65\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0\n"
    "    strb r0, [r4]\n"
    "    movs r0, #0xf\n"
    "\n"
    ".LPlayerAction_31B9E: @ 0x08031B9E\n"
    "    ldr r4, [sp, #0x13c]\n"
    "    strb r0, [r4]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31BA4:\n"
    "    movs r1, #0\n"
    "    mov r5, sl\n"
    "    ldrh r0, [r5, #0x24]\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31BB0\n"
    "    movs r1, #1\n"
    ".LPlayerAction_31BB0:\n"
    "    cmp r1, #0\n"
    "    beq .LPlayerAction_31CA2\n"
    "    movs r0, #0x39\n"
    "    ldr r6, [sp, #0x13c]\n"
    "    strb r0, [r6]\n"
    ".LPlayerAction_31BBA:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    movs r0, #0x1e\n"
    "    strb r0, [r1]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31BC4:\n"
    "    ldr r0, [r5]\n"
    "    b .LPlayerAction_31C0C\n"
    ".LPlayerAction_31BC8:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31CA2\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    movs r2, #0xa6\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    ldr r1, [r1]\n"
    "    bl _call_via_r1\n"
    "    ldr r5, [r0]\n"
    "    ldr r6, [r0, #4]\n"
    "    mov r4, sl\n"
    "    adds r4, #0x88\n"
    "    cmp r5, r6\n"
    "    beq .LPlayerAction_31C08\n"
    ".LPlayerAction_31BF6:\n"
    "    ldr r0, [r5]\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31BC4\n"
    "    adds r5, #4\n"
    "    cmp r5, r6\n"
    "    bne .LPlayerAction_31BF6\n"
    ".LPlayerAction_31C08:\n"
    "    subs r0, r6, #4\n"
    "    ldr r0, [r0]\n"
    ".LPlayerAction_31C0C:\n"
    "    movs r1, #0x66\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0\n"
    "    strb r0, [r4]\n"
    "    movs r0, #0x10\n"
    ".LPlayerAction_31C18:\n"
    "    ldr r3, [sp, #0x13c]\n"
    "    strb r0, [r3]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31C1E:\n"
    "    mov r1, sl\n"
    "    adds r1, #0x3d\n"
    "    ldrb r0, [r1]\n"
    "    subs r0, #1\n"
    "    strb r0, [r1]\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LPlayerAction_31CA2\n"
    "    mov r0, sl\n"
    "    bl CheckPlayerCollectionEvents\n"
    "    mov r4, sl\n"
    "    ldr r0, [r4, #0x14]\n"
    ".LPlayerAction_31C38:\n"
    "    ldr r1, [r0, #0x70]\n"
    ".LPlayerAction_31C3A:\n"
    "    mov r0, sl\n"
    "    bl _call_via_r1\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31C42:\n"
    "    mov r0, sl\n"
    "    bl IsActorTerrainBlocked\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31C9E\n"
    "    mov r0, sl\n"
    "    adds r0, #0x20\n"
    "    ldrb r0, [r0]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, #1\n"
    "    beq .LPlayerAction_31C7C\n"
    "    cmp r0, #1\n"
    "    bgt .LPlayerAction_31C66\n"
    "    cmp r0, #0\n"
    "    beq .LPlayerAction_31C70\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31C66:\n"
    "    cmp r1, #2\n"
    "    beq .LPlayerAction_31C94\n"
    "    cmp r1, #3\n"
    "    beq .LPlayerAction_31C86\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31C70:\n"
    "    ldr r0, .LPlayerAction_31C78\n"
    "    mov r5, sl\n"
    "    str r0, [r5, #0x1c]\n"
    "    b .LPlayerAction_31CA2\n"
    "    .align 2, 0\n"
    ".LPlayerAction_31C78: .word 0xFFFF0000\n"
    ".LPlayerAction_31C7C:\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #9\n"
    "    mov r6, sl\n"
    "    str r0, [r6, #0x1c]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31C86:\n"
    "    ldr r0, .LPlayerAction_31C90\n"
    "    mov r7, sl\n"
    "    str r0, [r7, #0x18]\n"
    "    b .LPlayerAction_31CA2\n"
    "    .align 2, 0\n"
    ".LPlayerAction_31C90: .word 0xFFFF0000\n"
    ".LPlayerAction_31C94:\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #9\n"
    "    mov r1, sl\n"
    "    str r0, [r1, #0x18]\n"
    "    b .LPlayerAction_31CA2\n"
    ".LPlayerAction_31C9E:\n"
    "    ldr r2, [sp, #0x13c]\n"
    ".LPlayerAction_31CA0:\n"
    "    strb r0, [r2]\n"
    ".LPlayerAction_31CA2:\n"
    "    add sp, #0x18c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
);

void PlayerSpriteController::RequestPaletteRefresh()
{
    palette_refresh_requested = 1;
}

void PlayerSpriteController::SetActorResource(u32 index)
{
    held_actor_sprite.SetResource(entity->GetGameObject()->GetActorAnimationArchive(), index);
}

void PlayerSpriteController::SetItemResource(u32 index)
{
    held_actor_sprite.SetResource(entity->GetGameObject()->GetObjectIconArchive(), index);
}

AnimalActor * PlayerActor::GetSelectedAnimal() const
{
    u32 entity_id = selected_animal_entity_id;
    if (IsAnimalEntitySlot(entity_id))
        return static_cast<AnimalActor *>(GetGameObject()->GetEntity(entity_id));
    return nullptr;
}

u32 PlayerActor::IsActionTargetEntityId(u32 entity_id) const
{
    return IsAnimalEntitySlot(entity_id);
}

void PlayerActor::OrientOffset(PlayerOffset & offset, i32 facing) const
{
    i32 x;
    switch (facing) {
    case FACING_DOWN: {
        x = offset.x;
        offset.x = offset.y;
        offset.y = x;
        break;
    }
    case FACING_UP: {
        x = offset.x;
        offset.x = -offset.y;
        offset.y = -x;
        break;
    }
    case FACING_LEFT:
        offset.x = -offset.x;
        break;
    }
}

PlayerHeldGraphic * PlayerActor::GetHeldGraphic()
{
    return &held_graphic;
}

u8 PlayerActor::GetUpdateSuspended() const
{
    return update_suspended;
}

void PlayerActor::SetUpdateSuspended(u8 suspended)
{
    update_suspended = suspended;
}

FishingCatchResult const * PlayerActor::GetCaughtFish()
{
    return &caught_fish;
}

u8 PlayerActor::vfunc_94() const
{
    return unk_C1;
}

i32 PlayerActor::IsPresentedItemGiftWrapped()
{
    return presented_item_wrapped;
}

i32 PlayerActor::GetPresentedItemId()
{
    return presented_item_id;
}

MaryHeldItemKind PlayerActor::GetPresentedItemKind()
{
    return presented_item_kind;
}

MaryAnimalSlotIndex PlayerActor::GetInteractingAnimalIndex()
{
    return static_cast<MaryAnimalSlotIndex>(interacting_animal_index);
}

bool PlayerActor::IsHoldingTool()
{
    return holding_tool;
}

bool PlayerActor::IsRidingHorse() const
{
    bool riding = false;
    if (action_state == 7 || action_state == 0x2D)
        riding = true;
    return riding;
}

u8 PlayerActor::vfunc_3C() const
{
    return action_active;
}

Box GetMountedPlayerBounds(i32 x, i32 y)
{
    return Box(-7, -9, 7, 5, x, y);
}
