#include "frisbee_core.hh"
#include "hardware_dma_queue.hh"
#include "hardware_display_state.hh"
#include "compression.hh"
#include "game_state_types.hh"
#include "hardware_input.hh"
#include "gbasvc.h"
#include "obj_tile_collection.hh"
#include "obj_palette_collection.hh"

// Rows are 50-point affection bands. Columns are daily throws capped at five.
extern u8 const gFrisbeePracticeRefusalChance[5][6] ALIGN(1) = {
    {   0,  50, 100, 100, 100, 100 },
    {   0,  10, 100, 100, 100, 100 },
    {   0,   0,  50, 100, 100, 100 },
    {   0,   0,   0,  50, 100, 100 },
    {   0,   0,   0,   0,  50, 100 },
};

// Rows are eight-pixel cursor bands. Columns are 25-point dog skill bands.
extern u8 const gFrisbeeThrowFailedRollOutcomes[12][11] ALIGN(1) = {
    { 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

extern u8 const gFrisbeeThrowPassedRollOutcomes[12][11] ALIGN(1) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

// Both native resource-selection readers load these IDs with LDRH.
extern u16 const gFrisbeeContestantPaletteResourceIds[] ALIGN(2) = {
    0x0635, 0x0641, 0x064D,
};

extern u8 const gAnimalFestivalRewardChanceWeights[] ALIGN(1) = {
    3, 10, 10, 15, 20, 20, 12, 10,
};

extern u32 const gAnimalFestivalRewardArticleIds[] ALIGN(4) = {
    ITEM_ARTICLE_FOSSIL_OF_FISH,
    ITEM_ARTICLE_AGATE,
    ITEM_ARTICLE_GOLD,
    ITEM_ARTICLE_SILVER,
    ITEM_ARTICLE_COPPER,
    ITEM_ARTICLE_BRANCHES,
    ITEM_ARTICLE_FISH_BONES,
    ITEM_ARTICLE_EMPTY_CAN,
};

#include FOMT_TEXT_INCLUDE(frisbee_core.cc)

extern u8 const gActorIndexedResourceArchive[];
extern u8 const gMinigamePauseBannerArchive[];
extern u8 const gMinigameDustPuffArchive[];
extern u8 const gMinigameStartBannerArchive[];
extern u8 const gCommonIndexedResourceArchive[];
extern u8 const gCharacterEmotionBubbleArchive[];
extern u8 const gMinigameMissBannerArchive[];
extern u8 const gFrisbeeInterfaceSpriteArchive[], gFrisbeeDirectionArrowArchive[];
extern u8 const gFrisbeeGoodBannerArchive[];

inline FrisbeeTextVariables::FrisbeeTextVariables() : article_id(0) {}

inline FrisbeePaletteSlot::FrisbeePaletteSlot() : ObjPaletteCollectionEntry(false) {}

inline FrisbeeSpriteState::FrisbeeSpriteState(IndexedResourceProvider * provider, u32 index)
    : resource(provider, index, 0x100), visible(0) {}

inline FrisbeeSpriteTiles::FrisbeeSpriteTiles() : tiles(4), palette(false) {}

inline FrisbeePalettePairTiles::FrisbeePalettePairTiles() : tiles(4)
{
    for (u32 i = 0; i < ARRAY_COUNT(palettes); ++i)
        palettes[i].Reset();
}

FrisbeeCore::FrisbeeCore(GameStateSaveImage * image, bool is_contest)
    : HardwareContext(HardwareInputRepeatParameters(30, 1)), save(image), unk_00C(0),
      ui_state(new UiStateOwner(0, 31, 0, unk_00C, ObjTileCollection(), ObjPaletteCollection())),
      music_player_1(1), music_player_0(0), music_player_2(2),
      actor_archive(gActorIndexedResourceArchive),
      interface_archive(gFrisbeeInterfaceSpriteArchive), direction_arrow_archive(gFrisbeeDirectionArrowArchive),
      start_banner_archive(gMinigameStartBannerArchive), pause_banner_archive(gMinigamePauseBannerArchive),
      miss_banner_archive(gMinigameMissBannerArchive),
      common_archive(gCommonIndexedResourceArchive),
      good_banner_archive(gFrisbeeGoodBannerArchive), dust_puff_archive(gMinigameDustPuffArchive),
      emotion_bubble_archive(gCharacterEmotionBubbleArchive),
      sprite_200(&actor_archive, 142), sprite_238(&actor_archive, 827),
      sprite_270(&interface_archive, 0), sprite_2A8(&direction_arrow_archive, 0),
      sprite_2E0(&actor_archive, 2330), sprite_318(&common_archive, 201),
      sprite_350(&dust_puff_archive, 1), sprite_388(&dust_puff_archive, 2),
      sprite_3C0(&actor_archive, 1601), sprite_3F8(&emotion_bubble_archive, 2),
      sprite_430(&common_archive, 167),
      tiles_468(4), palette_470(), interface_sprite_tiles(7), interface_sprite_palette(),
      tiles_488(3), palette_490(), tiles_498(6), palette_4A0(),
      tiles_4A8(2), palette_4B0(), tiles_4B8(2), palette_4C0(),
      tiles_4C8(3), tiles_4D0(3), palette_4D8(),
      tiles_4E0(3), palette_4E8(false), tiles_4F0(3), palette_4F8(false),
      contest(is_contest)
{
    dog_gauge_limit = save->dog.frisbee_gauge_limit;
    dog_affection = save->dog.GetAffection();
    round_banner = 0;
    loaded_round_banner = 0;
    background_animation_frame = 0;
    background_animation_tick = 0;
    first_throw_distance = 0;
    second_throw_distance = 0;
    last_distance = save->dog.frisbee_record;
    visible_distance_flags = 7;
    distance_flash_mask = 0;
    distance_flash_timer = 0;
    round_throw_count = 0;
    daily_throw_count = save->dog.frisbee_throws_today;
    pause_flags = 0;
    dialogue_phase = 2;
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    "    @ Physical JP callee used by Run__12FrisbeeScene; its body remains unlifted.\n"
    "    .global Run__11FrisbeeCore\n"
    "    .thumb_func\n"
    "Run__11FrisbeeCore:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x48\n"
    "    str r0, [sp, #0x2c]\n"
    "    adds r5, r1, #0\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x30]\n"
    "    adds r0, r5, #0\n"
    "    bl EnableHardwareForcedBlank\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    movs r2, #0xbf\n"
    "    strh r2, [r1]\n"
    "    adds r0, #0x50\n"
    "    strh r2, [r0]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    movs r2, #0x10\n"
    "    strh r2, [r1]\n"
    "    adds r0, #0x54\n"
    "    strh r2, [r0]\n"
    "    movs r0, #0x10\n"
    "    bl __builtin_new\n"
    "    adds r4, r0, #0\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    adds r1, r0, #0\n"
    "    ldr r2, [sp, #0x30]\n"
    "    str r2, [r4]\n"
    "    str r2, [r4, #4]\n"
    "    ldr r0, .Lraw_code_0803EE94_5166_0\n"
    "    str r0, [r4, #8]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0xc\n"
    "    bl __23HardwareBlendControllerP20HardwareDisplayState\n"
    "    str r4, [sp, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl LoadFrisbeeBackground\n"
    "    adds r0, r5, #0\n"
    "    bl InitializeFrisbeeInterfaceResources\n"
    "    ldr r3, .Lraw_code_0803EE94_5167_0\n"
    "    adds r1, r5, r3\n"
    "    ldr r0, .Lraw_code_0803EE94_5167_4\n"
    "    strh r0, [r1]\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x18\n"
    "    movs r1, #0x21\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r4, .Lraw_code_0803EE94_5167_8\n"
    "    adds r0, r5, r4\n"
    "    mov r6, sp\n"
    "    ldrh r6, [r6, #0x30]\n"
    "    strh r6, [r0]\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #0x34]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x38]\n"
    "    mov r1, sp\n"
    "    adds r1, #8\n"
    "    str r1, [sp, #0x3c]\n"
    "    mov r2, sp\n"
    "    adds r2, #0x24\n"
    "    str r2, [sp, #0x40]\n"
    ".Lraw_code_0803EE94_5131_0:\n"
    "    adds r0, r5, #0\n"
    "    bl UpdateHardwareFrame\n"
    "    adds r0, r5, #0\n"
    "    bl UpdateHardwareInput\n"
    "    bl rand\n"
    "    ldr r3, .Lraw_code_0803EE94_5168_0\n"
    "    adds r4, r5, r3\n"
    "    ldrb r1, [r4]\n"
    "    movs r0, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_08052814\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwarePressedKeys\n"
    "    movs r1, #8\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080527EC\n"
    "    ldrb r0, [r4]\n"
    "    movs r1, #1\n"
    "    eors r0, r1\n"
    "    strb r0, [r4]\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x1c\n"
    "    movs r1, #0xb8\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    .Lauto_080527EC:\n"
    "    ldrb r1, [r4]\n"
    "    movs r0, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_08052814\n"
    "    adds r0, r5, #0\n"
    "    bl DrawFrisbeeRound\n"
    "    bl .Lauto_08053370\n"
    ".Lraw_code_0803EE94_5166_0: .word __vt_19HardwareBlendObject\n"
    ".Lraw_code_0803EE94_5167_0: .word 0x0000228A\n"
    ".Lraw_code_0803EE94_5167_4: .word 0x0000033B\n"
    ".Lraw_code_0803EE94_5167_8: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5168_0: .word 0x00002321\n"
    "    .Lauto_08052814:\n"
    "    ldr r4, .Lraw_code_0803EE94_5183_2\n"
    "    adds r0, r5, r4\n"
    "    movs r6, #0\n"
    "    ldrsh r0, [r0, r6]\n"
    "    cmp r0, #0x1c\n"
    "    bls .Lauto_08052824\n"
    "    bl .Lauto_080531F2\n"
    "    .Lauto_08052824:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Lraw_code_0803EE94_5183_6\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5183_2: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5183_6: .word .Lswitch_08052838\n"
    ".Lswitch_08052838: .word .Lraw_code_0803EE94_5190_14\n"
    "    .word .Lraw_code_0803EE94_5208_6\n"
    "    .word .Lraw_code_0803EE94_5212_6\n"
    "    .word .Lraw_code_0803EE94_5217_14\n"
    "    .word .Lraw_code_0803EE94_5220_14\n"
    "    .word .Lraw_code_0803EE94_5225_6\n"
    "    .word .Lraw_code_0803EE94_5227_10\n"
    "    .word .Lraw_code_0803EE94_5231_14\n"
    "    .word .Lraw_code_0803EE94_5231_14\n"
    "    .word .Lraw_code_0803EE94_5231_14\n"
    "    .word .Lraw_code_0803EE94_5190_14\n"
    "    .word .Lraw_code_0803EE94_5236_10\n"
    "    .word .Lraw_code_0803EE94_5240_10\n"
    "    .word .Lraw_code_0803EE94_5247_2\n"
    "    .word .Lraw_code_0803EE94_5250_10\n"
    "    .word .Lauto_080531F2\n"
    "    .word .Lraw_code_0803EE94_5254_6\n"
    "    .word .Lraw_code_0803EE94_5285_14\n"
    "    .word .Lraw_code_0803EE94_5297_14\n"
    "    .word .Lraw_code_0803EE94_5301_10\n"
    "    .word .Lraw_code_0803EE94_5305_2\n"
    "    .word .Lraw_code_0803EE94_5307_14\n"
    "    .word .Lraw_code_0803EE94_5310_2\n"
    "    .word .Lraw_code_0803EE94_5316_2\n"
    "    .word .Lraw_code_0803EE94_5319_6\n"
    "    .word .Lraw_code_0803EE94_5321_6\n"
    "    .word .Lraw_code_0803EE94_5321_6\n"
    "    .word .Lraw_code_0803EE94_5323_10\n"
    "    .word .Lraw_code_0803EE94_5330_14\n"
    ".Lraw_code_0803EE94_5190_14:\n"
    "    ldr r7, .Lraw_code_0803EE94_5196_10\n"
    "    adds r1, r5, r7\n"
    "    movs r0, #0xc0\n"
    "    lsls r0, r0, #0xf\n"
    "    str r0, [r1]\n"
    "    ldr r0, .Lraw_code_0803EE94_5196_14\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #0xa0\n"
    "    lsls r0, r0, #0xf\n"
    "    str r0, [r1]\n"
    "    ldr r1, .Lraw_code_0803EE94_5197_2\n"
    "    adds r0, r5, r1\n"
    "    movs r2, #0\n"
    "    strh r2, [r0]\n"
    "    ldr r3, .Lraw_code_0803EE94_5197_6\n"
    "    adds r0, r5, r3\n"
    "    strh r2, [r0]\n"
    "    ldr r4, .Lraw_code_0803EE94_5197_10\n"
    "    adds r1, r5, r4\n"
    "    ldr r0, .Lraw_code_0803EE94_5197_14\n"
    "    strh r0, [r1]\n"
    "    ldr r6, .Lraw_code_0803EE94_5198_2\n"
    "    adds r0, r5, r6\n"
    "    strh r2, [r0]\n"
    "    adds r7, #0x70\n"
    "    adds r1, r5, r7\n"
    "    movs r0, #0x8f\n"
    "    strh r0, [r1]\n"
    "    ldr r1, .Lraw_code_0803EE94_5198_6\n"
    "    adds r0, r5, r1\n"
    "    strh r2, [r0]\n"
    "    ldr r2, [sp, #0x38]\n"
    "    cmp r2, #1\n"
    "    bne .Lraw_code_0803EE94_5198_10\n"
    "    subs r3, #0x2a\n"
    "    adds r0, r5, r3\n"
    "    movs r4, #0\n"
    "    ldrsh r1, [r0, r4]\n"
    "    adds r0, r5, #0\n"
    "    bl UpdatePowerGauge__11FrisbeeCorei\n"
    "    subs r6, #8\n"
    "    adds r1, r5, r6\n"
    "    movs r0, #0xb\n"
    "    b .Lraw_code_0803EE94_5199_8\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5196_10: .word 0x00002268\n"
    ".Lraw_code_0803EE94_5196_14: .word 0x0000226C\n"
    ".Lraw_code_0803EE94_5197_2: .word 0x00002290\n"
    ".Lraw_code_0803EE94_5197_6: .word 0x0000228E\n"
    ".Lraw_code_0803EE94_5197_10: .word 0x00002288\n"
    ".Lraw_code_0803EE94_5197_14: .word 0x0000033B\n"
    ".Lraw_code_0803EE94_5198_2: .word 0x00002330\n"
    ".Lraw_code_0803EE94_5198_6: .word 0x000022C4\n"
    ".Lraw_code_0803EE94_5198_10:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x80\n"
    "    bl UpdatePowerGauge__11FrisbeeCorei\n"
    "    ldr r7, .Lraw_code_0803EE94_5207_2\n"
    "    adds r1, r5, r7\n"
    "    movs r0, #1\n"
    ".Lraw_code_0803EE94_5199_8:\n"
    "    strh r0, [r1]\n"
    "    movs r1, #0xd3\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #0\n"
    "    strb r1, [r0]\n"
    "    ldr r2, .Lraw_code_0803EE94_5207_6\n"
    "    adds r0, r5, r2\n"
    "    strh r1, [r0]\n"
    "    ldr r3, .Lraw_code_0803EE94_5207_10\n"
    "    adds r0, r5, r3\n"
    "    strh r1, [r0]\n"
    "    movs r4, #0x8b\n"
    "    lsls r4, r4, #6\n"
    "    adds r0, r5, r4\n"
    "    strh r1, [r0]\n"
    "    ldr r6, .Lraw_code_0803EE94_5207_14\n"
    "    adds r0, r5, r6\n"
    "    strh r1, [r0]\n"
    "    ldr r0, [sp, #4]\n"
    "    ldr r1, .Lraw_code_0803EE94_5208_2\n"
    "    adds r0, #0xc\n"
    "    movs r2, #1\n"
    "    movs r3, #1\n"
    "    bl BeginHardwareBlend\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareCommandList\n"
    "    ldr r2, [r0, #8]\n"
    "    ldr r1, [sp, #4]\n"
    "    ldr r2, [r2, #0x10]\n"
    "    bl _call_via_r2\n"
    "    bl .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5207_2: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5207_6: .word 0x000022C2\n"
    ".Lraw_code_0803EE94_5207_10: .word 0x0000232A\n"
    ".Lraw_code_0803EE94_5207_14: .word 0x00002292\n"
    ".Lraw_code_0803EE94_5208_2: .word 0x00000889\n"
    ".Lraw_code_0803EE94_5208_6:\n"
    "    ldr r0, [sp, #4]\n"
    "    ldr r1, [r0]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    lsrs r1, r0, #0x1f\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_5209_8\n"
    "    bl .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5209_8:\n"
    "    ldr r7, .Lraw_code_0803EE94_5211_2\n"
    "    adds r0, r5, r7\n"
    "    strh r1, [r0]\n"
    "    ldr r0, [sp, #0x38]\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5211_10\n"
    "    ldr r2, .Lraw_code_0803EE94_5211_6\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #2\n"
    "    strh r0, [r1]\n"
    "    bl .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5211_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5211_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5211_10:\n"
    "    ldr r3, .Lraw_code_0803EE94_5212_2\n"
    "    adds r1, r5, r3\n"
    "    b .Lraw_code_0803EE94_5216_14\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5212_2: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5212_6:\n"
    "    ldr r4, .Lraw_code_0803EE94_5215_6\n"
    "    adds r0, r5, r4\n"
    "    movs r6, #0\n"
    "    ldrsh r0, [r0, r6]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5213_6\n"
    "    bl .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5213_6:\n"
    "    ldr r7, .Lraw_code_0803EE94_5215_10\n"
    "    adds r0, r5, r7\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r0, r1]\n"
    "    cmp r0, #1\n"
    "    bne .Lraw_code_0803EE94_5216_2\n"
    "    ldr r2, .Lraw_code_0803EE94_5215_14\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    movs r3, #1\n"
    "    str r3, [sp, #0x38]\n"
    "    subs r4, #4\n"
    "    adds r1, r5, r4\n"
    "    b .Lraw_code_0803EE94_5322_12\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5215_6: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5215_10: .word 0x0000232E\n"
    ".Lraw_code_0803EE94_5215_14: .word 0x00002321\n"
    ".Lraw_code_0803EE94_5216_2:\n"
    "    ldr r6, .Lraw_code_0803EE94_5217_6\n"
    "    adds r1, r5, r6\n"
    "    movs r0, #4\n"
    "    strh r0, [r1]\n"
    "    ldr r7, .Lraw_code_0803EE94_5217_10\n"
    "    adds r1, r5, r7\n"
    ".Lraw_code_0803EE94_5216_14:\n"
    "    movs r0, #3\n"
    "    strh r0, [r1]\n"
    "    bl .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5217_6: .word 0x0000232A\n"
    ".Lraw_code_0803EE94_5217_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5217_14:\n"
    "    ldr r1, .Lraw_code_0803EE94_5220_2\n"
    "    adds r0, r5, r1\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r0, r2]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5218_14\n"
    "    bl .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5218_14:\n"
    "    ldr r3, .Lraw_code_0803EE94_5220_6\n"
    "    adds r0, r5, r3\n"
    "    movs r1, #4\n"
    "    strh r1, [r0]\n"
    "    ldr r4, .Lraw_code_0803EE94_5220_10\n"
    "    adds r0, r5, r4\n"
    "    strh r1, [r0]\n"
    "    bl .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5220_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5220_6: .word 0x0000232A\n"
    ".Lraw_code_0803EE94_5220_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5220_14:\n"
    "    ldr r6, .Lraw_code_0803EE94_5224_6\n"
    "    adds r0, r5, r6\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r0, r7]\n"
    "    cmp r0, #2\n"
    "    bgt .Lraw_code_0803EE94_5221_12\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5221_12:\n"
    "    ldr r1, .Lraw_code_0803EE94_5224_10\n"
    "    adds r0, r5, r1\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r0, r2]\n"
    "    cmp r0, #0x6f\n"
    "    ble .Lraw_code_0803EE94_5222_10\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5222_10:\n"
    "    ldr r3, .Lraw_code_0803EE94_5224_14\n"
    "    adds r1, r5, r3\n"
    "    movs r2, #0\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    ldr r4, .Lraw_code_0803EE94_5225_2\n"
    "    adds r0, r5, r4\n"
    "    strh r2, [r0]\n"
    "    adds r6, #0x4a\n"
    "    adds r1, r5, r6\n"
    "    movs r0, #5\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5224_6: .word 0x000022DE\n"
    ".Lraw_code_0803EE94_5224_10: .word 0x000022D8\n"
    ".Lraw_code_0803EE94_5224_14: .word 0x00002321\n"
    ".Lraw_code_0803EE94_5225_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5225_6:\n"
    "    ldr r7, .Lraw_code_0803EE94_5227_2\n"
    "    adds r1, r5, r7\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r1, r2]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5226_4\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5226_4:\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    ldr r3, .Lraw_code_0803EE94_5227_6\n"
    "    adds r1, r5, r3\n"
    "    movs r0, #6\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5227_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5227_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5227_10:\n"
    "    ldr r4, .Lraw_code_0803EE94_5230_2\n"
    "    adds r1, r5, r4\n"
    "    movs r6, #0\n"
    "    ldrsh r0, [r1, r6]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5228_8\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5228_8:\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    ldr r7, .Lraw_code_0803EE94_5230_6\n"
    "    adds r0, r5, r7\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5230_14\n"
    "    ldr r0, .Lraw_code_0803EE94_5230_10\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #7\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5230_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5230_6: .word 0x00002324\n"
    ".Lraw_code_0803EE94_5230_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5230_14:\n"
    "    ldr r2, .Lraw_code_0803EE94_5231_10\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #8\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5231_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5231_14:\n"
    "    ldr r3, .Lraw_code_0803EE94_5233_14\n"
    "    adds r0, r5, r3\n"
    "    movs r4, #0\n"
    "    ldrsh r2, [r0, r4]\n"
    "    cmp r2, #2\n"
    "    beq .Lraw_code_0803EE94_5232_12\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5232_12:\n"
    "    ldr r6, .Lraw_code_0803EE94_5234_2\n"
    "    adds r0, r5, r6\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r0, r7]\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5234_6\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x38]\n"
    "    b .Lraw_code_0803EE94_5235_8\n"
    ".Lraw_code_0803EE94_5233_14: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5234_2: .word 0x0000232E\n"
    ".Lraw_code_0803EE94_5234_6:\n"
    "    ldr r1, .Lraw_code_0803EE94_5235_14\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #0\n"
    "    strb r1, [r0]\n"
    "    ldr r3, .Lraw_code_0803EE94_5236_2\n"
    "    adds r0, r5, r3\n"
    "    strh r2, [r0]\n"
    "    movs r4, #2\n"
    "    str r4, [sp, #0x38]\n"
    ".Lraw_code_0803EE94_5235_8:\n"
    "    ldr r6, .Lraw_code_0803EE94_5236_6\n"
    "    adds r1, r5, r6\n"
    "    b .Lraw_code_0803EE94_5322_12\n"
    ".Lraw_code_0803EE94_5235_14: .word 0x00002321\n"
    ".Lraw_code_0803EE94_5236_2: .word 0x0000232A\n"
    ".Lraw_code_0803EE94_5236_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5236_10:\n"
    "    ldr r0, [sp, #4]\n"
    "    ldr r1, [r0]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    lsrs r1, r0, #0x1f\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_5237_10\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5237_10:\n"
    "    ldr r7, .Lraw_code_0803EE94_5239_10\n"
    "    adds r0, r5, r7\n"
    "    strb r1, [r0]\n"
    "    ldr r0, .Lraw_code_0803EE94_5239_14\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #2\n"
    "    strh r0, [r1]\n"
    "    ldr r2, .Lraw_code_0803EE94_5240_2\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #0x3c\n"
    "    strh r0, [r1]\n"
    "    ldr r3, .Lraw_code_0803EE94_5240_6\n"
    "    adds r1, r5, r3\n"
    "    movs r0, #0xc\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5239_10: .word 0x00002321\n"
    ".Lraw_code_0803EE94_5239_14: .word 0x0000232A\n"
    ".Lraw_code_0803EE94_5240_2: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5240_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5240_10:\n"
    "    ldr r6, .Lraw_code_0803EE94_5246_2\n"
    "    adds r4, r5, r6\n"
    "    ldrh r0, [r4]\n"
    "    subs r0, #1\n"
    "    strh r0, [r4]\n"
    "    lsls r0, r0, #0x10\n"
    "    cmp r0, #0\n"
    "    blt .Lraw_code_0803EE94_5241_12\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5241_12:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x1c\n"
    "    movs r1, #0xbb\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r7, .Lraw_code_0803EE94_5246_6\n"
    "    adds r1, r5, r7\n"
    "    movs r0, #0x8f\n"
    "    strh r0, [r1]\n"
    "    movs r0, #0x3c\n"
    "    strh r0, [r4]\n"
    "    ldr r0, .Lraw_code_0803EE94_5246_10\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #1\n"
    "    str r0, [r1]\n"
    "    ldr r2, .Lraw_code_0803EE94_5246_14\n"
    "    adds r1, r5, r2\n"
    "    b .Lraw_code_0803EE94_5329_12\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5246_2: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5246_6: .word 0x000022D8\n"
    ".Lraw_code_0803EE94_5246_10: .word 0x0000225C\n"
    ".Lraw_code_0803EE94_5246_14: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5247_2:\n"
    "    ldr r3, .Lraw_code_0803EE94_5249_10\n"
    "    adds r1, r5, r3\n"
    "    ldrh r0, [r1]\n"
    "    subs r0, #1\n"
    "    movs r2, #0\n"
    "    strh r0, [r1]\n"
    "    lsls r0, r0, #0x10\n"
    "    cmp r0, #0\n"
    "    blt .Lraw_code_0803EE94_5248_6\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5248_6:\n"
    "    ldr r4, .Lraw_code_0803EE94_5249_14\n"
    "    adds r0, r5, r4\n"
    "    str r2, [r0]\n"
    "    ldr r6, .Lraw_code_0803EE94_5250_2\n"
    "    adds r1, r5, r6\n"
    "    movs r0, #4\n"
    "    strh r0, [r1]\n"
    "    ldr r7, .Lraw_code_0803EE94_5250_6\n"
    "    adds r1, r5, r7\n"
    "    b .Lraw_code_0803EE94_5329_12\n"
    ".Lraw_code_0803EE94_5249_10: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5249_14: .word 0x0000225C\n"
    ".Lraw_code_0803EE94_5250_2: .word 0x0000232A\n"
    ".Lraw_code_0803EE94_5250_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5250_10:\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwarePressedKeys\n"
    "    movs r1, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5252_10\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5252_10:\n"
    "    ldr r0, .Lraw_code_0803EE94_5253_14\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #0x10\n"
    "    strh r0, [r1]\n"
    "    ldr r2, .Lraw_code_0803EE94_5254_2\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #2\n"
    "    strb r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5253_14: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5254_2: .word 0x00002321\n"
    ".Lraw_code_0803EE94_5254_6:\n"
    "    ldr r3, [sp, #0x30]\n"
    "    cmp r3, #0\n"
    "    bne .Lraw_code_0803EE94_5254_14\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5254_14:\n"
    "    ldr r4, .Lraw_code_0803EE94_5257_2\n"
    "    adds r1, r5, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    ldr r6, .Lraw_code_0803EE94_5257_6\n"
    "    adds r0, r5, r6\n"
    "    ldrh r0, [r0]\n"
    "    subs r0, #1\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r0, r0, #0x10\n"
    "    cmp r0, #8\n"
    "    bls .Lraw_code_0803EE94_5256_8\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5256_8:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Lraw_code_0803EE94_5257_10\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".Lraw_code_0803EE94_5257_2: .word 0x00002321\n"
    ".Lraw_code_0803EE94_5257_6: .word 0x00002290\n"
    ".Lraw_code_0803EE94_5257_10: .word .Lswitch_08052C7C\n"
    ".Lswitch_08052C7C: .word .Lraw_code_0803EE94_5260_2\n"
    "    .word .Lraw_code_0803EE94_5260_2\n"
    "    .word .Lraw_code_0803EE94_5269_10\n"
    "    .word .Lraw_code_0803EE94_5269_10\n"
    "    .word .Lraw_code_0803EE94_5269_10\n"
    "    .word .Lraw_code_0803EE94_5277_10\n"
    "    .word .Lraw_code_0803EE94_5269_10\n"
    "    .word .Lraw_code_0803EE94_5279_6\n"
    "    .word .Lraw_code_0803EE94_5282_10\n"
    ".Lraw_code_0803EE94_5260_2:\n"
    "    ldr r7, .Lraw_code_0803EE94_5261_14\n"
    "    adds r0, r5, r7\n"
    "    movs r2, #0\n"
    "    ldrsh r1, [r0, r2]\n"
    "    ldr r3, .Lraw_code_0803EE94_5262_2\n"
    "    adds r0, r5, r3\n"
    "    ldrb r0, [r0]\n"
    "    cmp r1, r0\n"
    "    bge .Lraw_code_0803EE94_5262_10\n"
    "    ldr r4, .Lraw_code_0803EE94_5262_6\n"
    "    adds r1, r5, r4\n"
    "    ldrh r0, [r1]\n"
    "    adds r0, #2\n"
    "    b .Lraw_code_0803EE94_5263_2\n"
    ".Lraw_code_0803EE94_5261_14: .word 0x000022D8\n"
    ".Lraw_code_0803EE94_5262_2: .word 0x000022DC\n"
    ".Lraw_code_0803EE94_5262_6: .word 0x00002264\n"
    ".Lraw_code_0803EE94_5262_10:\n"
    "    ldr r6, .Lraw_code_0803EE94_5268_10\n"
    "    adds r1, r5, r6\n"
    "    ldrh r0, [r1]\n"
    "    adds r0, #1\n"
    ".Lraw_code_0803EE94_5263_2:\n"
    "    strh r0, [r1]\n"
    "    ldr r7, .Lraw_code_0803EE94_5268_10\n"
    "    adds r1, r5, r7\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r1, r2]\n"
    "    cmp r0, #0xfa\n"
    "    ble .Lraw_code_0803EE94_5264_4\n"
    "    movs r0, #0xfa\n"
    "    strh r0, [r1]\n"
    ".Lraw_code_0803EE94_5264_4:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x1c\n"
    "    movs r1, #0xbc\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r3, .Lraw_code_0803EE94_5268_14\n"
    "    adds r1, r5, r3\n"
    "    movs r0, #0x3c\n"
    "    strh r0, [r1]\n"
    "    ldr r4, .Lraw_code_0803EE94_5269_2\n"
    "    adds r1, r5, r4\n"
    "    movs r0, #3\n"
    "    str r0, [r1]\n"
    "    ldr r6, .Lraw_code_0803EE94_5269_6\n"
    "    adds r1, r5, r6\n"
    "    movs r0, #0x11\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5268_10: .word 0x00002264\n"
    ".Lraw_code_0803EE94_5268_14: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5269_2: .word 0x0000225C\n"
    ".Lraw_code_0803EE94_5269_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5269_10:\n"
    "    ldr r7, .Lraw_code_0803EE94_5272_2\n"
    "    adds r0, r5, r7\n"
    "    movs r2, #0\n"
    "    ldrsh r1, [r0, r2]\n"
    "    ldr r3, .Lraw_code_0803EE94_5272_6\n"
    "    adds r0, r5, r3\n"
    "    ldrb r0, [r0]\n"
    "    adds r0, #0x10\n"
    "    cmp r1, r0\n"
    "    bge .Lraw_code_0803EE94_5273_6\n"
    "    ldr r4, .Lraw_code_0803EE94_5272_10\n"
    "    adds r0, r5, r4\n"
    "    ldrh r1, [r0]\n"
    "    movs r6, #0\n"
    "    ldrsh r0, [r0, r6]\n"
    "    cmp r0, #0\n"
    "    ble .Lraw_code_0803EE94_5272_14\n"
    "    subs r1, #1\n"
    "    b .Lraw_code_0803EE94_5273_0\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5272_2: .word 0x000022D8\n"
    ".Lraw_code_0803EE94_5272_6: .word 0x000022DC\n"
    ".Lraw_code_0803EE94_5272_10: .word 0x00002266\n"
    ".Lraw_code_0803EE94_5272_14:\n"
    "    movs r1, #0\n"
    ".Lraw_code_0803EE94_5273_0:\n"
    "    ldr r7, .Lraw_code_0803EE94_5276_10\n"
    "    adds r0, r5, r7\n"
    "    strh r1, [r0]\n"
    ".Lraw_code_0803EE94_5273_6:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x1c\n"
    "    movs r1, #0xb7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r0, .Lraw_code_0803EE94_5276_14\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #0x3c\n"
    "    strh r0, [r1]\n"
    "    ldr r2, .Lraw_code_0803EE94_5277_2\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #2\n"
    "    str r0, [r1]\n"
    "    ldr r3, .Lraw_code_0803EE94_5277_6\n"
    "    adds r1, r5, r3\n"
    "    movs r0, #0x13\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5276_10: .word 0x00002266\n"
    ".Lraw_code_0803EE94_5276_14: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5277_2: .word 0x0000225C\n"
    ".Lraw_code_0803EE94_5277_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5277_10:\n"
    "    ldr r4, .Lraw_code_0803EE94_5278_14\n"
    "    adds r1, r5, r4\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    ldr r6, .Lraw_code_0803EE94_5279_2\n"
    "    adds r1, r5, r6\n"
    "    movs r0, #0x1a\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5278_14: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5279_2: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5279_6:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x1c\n"
    "    movs r1, #0xbc\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r7, .Lraw_code_0803EE94_5282_2\n"
    "    adds r1, r5, r7\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    ldr r0, .Lraw_code_0803EE94_5282_6\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #0x14\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5282_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5282_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5282_10:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x1c\n"
    "    movs r1, #0xb7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r2, .Lraw_code_0803EE94_5285_6\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    ldr r3, .Lraw_code_0803EE94_5285_10\n"
    "    adds r1, r5, r3\n"
    "    movs r0, #0x15\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5285_6: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5285_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5285_14:\n"
    "    ldr r4, .Lraw_code_0803EE94_5290_10\n"
    "    adds r1, r5, r4\n"
    "    ldrh r0, [r1]\n"
    "    subs r0, #1\n"
    "    movs r2, #0\n"
    "    strh r0, [r1]\n"
    "    lsls r0, r0, #0x10\n"
    "    cmp r0, #0\n"
    "    blt .Lraw_code_0803EE94_5287_2\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5287_2:\n"
    "    ldr r6, .Lraw_code_0803EE94_5290_14\n"
    "    adds r0, r5, r6\n"
    "    str r2, [r0]\n"
    "    movs r0, #0x80\n"
    "    strh r0, [r1]\n"
    "    ldr r7, .Lraw_code_0803EE94_5291_2\n"
    "    adds r4, r5, r7\n"
    "    ldr r0, .Lraw_code_0803EE94_5291_6\n"
    "    adds r2, r5, r0\n"
    "    ldrh r3, [r4]\n"
    "    movs r6, #0\n"
    "    ldrsh r1, [r4, r6]\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r2, r7]\n"
    "    cmp r1, r0\n"
    "    ble .Lraw_code_0803EE94_5289_4\n"
    "    strh r3, [r2]\n"
    ".Lraw_code_0803EE94_5289_4:\n"
    "    ldr r1, .Lraw_code_0803EE94_5291_10\n"
    "    adds r0, r5, r1\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5292_2\n"
    "    ldr r2, .Lraw_code_0803EE94_5291_14\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    b .Lraw_code_0803EE94_5295_10\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5290_10: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5290_14: .word 0x0000225C\n"
    ".Lraw_code_0803EE94_5291_2: .word 0x000022C4\n"
    ".Lraw_code_0803EE94_5291_6: .word 0x000022C6\n"
    ".Lraw_code_0803EE94_5291_10: .word 0x00002324\n"
    ".Lraw_code_0803EE94_5291_14: .word 0x000022CD\n"
    ".Lraw_code_0803EE94_5292_2:\n"
    "    ldr r3, .Lraw_code_0803EE94_5293_14\n"
    "    adds r0, r5, r3\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5294_10\n"
    "    ldr r6, .Lraw_code_0803EE94_5294_2\n"
    "    adds r1, r5, r6\n"
    "    movs r0, #2\n"
    "    strb r0, [r1]\n"
    "    ldrh r1, [r4]\n"
    "    ldr r7, .Lraw_code_0803EE94_5294_6\n"
    "    adds r0, r5, r7\n"
    "    b .Lraw_code_0803EE94_5295_8\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5293_14: .word 0x00002325\n"
    ".Lraw_code_0803EE94_5294_2: .word 0x000022CD\n"
    ".Lraw_code_0803EE94_5294_6: .word 0x000022C8\n"
    ".Lraw_code_0803EE94_5294_10:\n"
    "    ldr r0, .Lraw_code_0803EE94_5296_14\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #4\n"
    "    strb r0, [r1]\n"
    "    ldrh r1, [r4]\n"
    "    ldr r2, .Lraw_code_0803EE94_5297_2\n"
    "    adds r0, r5, r2\n"
    ".Lraw_code_0803EE94_5295_8:\n"
    "    strh r1, [r0]\n"
    ".Lraw_code_0803EE94_5295_10:\n"
    "    ldr r3, .Lraw_code_0803EE94_5297_6\n"
    "    adds r1, r5, r3\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    ldr r4, .Lraw_code_0803EE94_5297_10\n"
    "    adds r1, r5, r4\n"
    "    movs r0, #0x12\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5296_14: .word 0x000022CD\n"
    ".Lraw_code_0803EE94_5297_2: .word 0x000022CA\n"
    ".Lraw_code_0803EE94_5297_6: .word 0x000022CE\n"
    ".Lraw_code_0803EE94_5297_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5297_14:\n"
    "    ldr r6, .Lraw_code_0803EE94_5300_10\n"
    "    adds r1, r5, r6\n"
    "    ldrh r0, [r1]\n"
    "    subs r0, #1\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    strh r0, [r1]\n"
    "    lsls r0, r0, #0x10\n"
    "    cmp r0, #0\n"
    "    blt .Lraw_code_0803EE94_5299_4\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5299_4:\n"
    "    ldr r7, .Lraw_code_0803EE94_5300_14\n"
    "    adds r1, r5, r7\n"
    "    movs r0, #7\n"
    "    strb r0, [r1]\n"
    "    ldr r1, .Lraw_code_0803EE94_5301_2\n"
    "    adds r0, r5, r1\n"
    "    strb r2, [r0]\n"
    "    ldr r2, .Lraw_code_0803EE94_5301_6\n"
    "    adds r0, r5, r2\n"
    "    strh r3, [r0]\n"
    "    b .Lraw_code_0803EE94_5309_0\n"
    ".Lraw_code_0803EE94_5300_10: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5300_14: .word 0x000022CC\n"
    ".Lraw_code_0803EE94_5301_2: .word 0x000022CD\n"
    ".Lraw_code_0803EE94_5301_6: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5301_10:\n"
    "    ldr r4, .Lraw_code_0803EE94_5304_2\n"
    "    adds r1, r5, r4\n"
    "    ldrh r0, [r1]\n"
    "    subs r0, #1\n"
    "    movs r2, #0\n"
    "    strh r0, [r1]\n"
    "    lsls r0, r0, #0x10\n"
    "    cmp r0, #0\n"
    "    blt .Lraw_code_0803EE94_5302_14\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5302_14:\n"
    "    ldr r6, .Lraw_code_0803EE94_5304_6\n"
    "    adds r0, r5, r6\n"
    "    str r2, [r0]\n"
    "    ldr r7, .Lraw_code_0803EE94_5304_10\n"
    "    adds r0, r5, r7\n"
    "    strh r2, [r0]\n"
    "    ldr r0, .Lraw_code_0803EE94_5304_14\n"
    "    adds r1, r5, r0\n"
    "    b .Lraw_code_0803EE94_5309_4\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5304_2: .word 0x00002322\n"
    ".Lraw_code_0803EE94_5304_6: .word 0x0000225C\n"
    ".Lraw_code_0803EE94_5304_10: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5304_14: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5305_2:\n"
    "    ldr r1, .Lraw_code_0803EE94_5307_2\n"
    "    adds r2, r5, r1\n"
    "    movs r3, #0\n"
    "    ldrsh r0, [r2, r3]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5306_0\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5306_0:\n"
    "    ldr r4, .Lraw_code_0803EE94_5307_6\n"
    "    adds r1, r5, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    strh r0, [r2]\n"
    "    ldr r6, .Lraw_code_0803EE94_5307_10\n"
    "    adds r1, r5, r6\n"
    "    b .Lraw_code_0803EE94_5309_4\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5307_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5307_6: .word 0x00000464\n"
    ".Lraw_code_0803EE94_5307_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5307_14:\n"
    "    ldr r7, .Lraw_code_0803EE94_5309_10\n"
    "    adds r1, r5, r7\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r1, r2]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5308_12\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5308_12:\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    ".Lraw_code_0803EE94_5309_0:\n"
    "    ldr r3, .Lraw_code_0803EE94_5309_14\n"
    "    adds r1, r5, r3\n"
    ".Lraw_code_0803EE94_5309_4:\n"
    "    movs r0, #0x16\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5309_10: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5309_14: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5310_2:\n"
    "    ldr r4, .Lraw_code_0803EE94_5312_10\n"
    "    adds r1, r5, r4\n"
    "    ldrb r0, [r1]\n"
    "    adds r0, #1\n"
    "    strb r0, [r1]\n"
    "    ldr r6, .Lraw_code_0803EE94_5312_14\n"
    "    adds r1, r5, r6\n"
    "    ldrb r0, [r1]\n"
    "    adds r2, r0, #1\n"
    "    strb r2, [r1]\n"
    "    ldr r7, .Lraw_code_0803EE94_5313_2\n"
    "    adds r0, r5, r7\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5313_10\n"
    "    ldr r0, .Lraw_code_0803EE94_5313_6\n"
    "    adds r1, r5, r0\n"
    "    movs r0, #0x17\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5312_10: .word 0x00002326\n"
    ".Lraw_code_0803EE94_5312_14: .word 0x00002325\n"
    ".Lraw_code_0803EE94_5313_2: .word 0x00002324\n"
    ".Lraw_code_0803EE94_5313_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5313_10:\n"
    "    lsls r0, r2, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    cmp r0, #1\n"
    "    bne .Lraw_code_0803EE94_5315_2\n"
    "    ldr r2, .Lraw_code_0803EE94_5314_14\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #0x18\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5314_14: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5315_2:\n"
    "    ldr r3, .Lraw_code_0803EE94_5315_14\n"
    "    adds r1, r5, r3\n"
    "    movs r0, #0x19\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5315_14: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5316_2:\n"
    "    ldr r4, .Lraw_code_0803EE94_5318_10\n"
    "    adds r0, r5, r4\n"
    "    movs r6, #0\n"
    "    ldrsh r0, [r0, r6]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5317_0\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5317_0:\n"
    "    ldr r7, .Lraw_code_0803EE94_5318_14\n"
    "    adds r0, r5, r7\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r0, r1]\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x38]\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5318_4\n"
    "    movs r3, #1\n"
    "    str r3, [sp, #0x38]\n"
    ".Lraw_code_0803EE94_5318_4:\n"
    "    ldr r4, .Lraw_code_0803EE94_5319_2\n"
    "    adds r1, r5, r4\n"
    "    b .Lraw_code_0803EE94_5322_12\n"
    ".Lraw_code_0803EE94_5318_10: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5318_14: .word 0x0000232E\n"
    ".Lraw_code_0803EE94_5319_2: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5319_6:\n"
    "    ldr r6, .Lraw_code_0803EE94_5320_14\n"
    "    adds r0, r5, r6\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r0, r7]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5320_4\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5320_4:\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x38]\n"
    "    ldr r2, .Lraw_code_0803EE94_5321_2\n"
    "    adds r1, r5, r2\n"
    "    b .Lraw_code_0803EE94_5322_12\n"
    ".Lraw_code_0803EE94_5320_14: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5321_2: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5321_6:\n"
    "    ldr r3, .Lraw_code_0803EE94_5323_2\n"
    "    adds r0, r5, r3\n"
    "    movs r4, #0\n"
    "    ldrsh r0, [r0, r4]\n"
    "    cmp r0, #2\n"
    "    beq .Lraw_code_0803EE94_5322_4\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5322_4:\n"
    "    movs r6, #0\n"
    "    str r6, [sp, #0x38]\n"
    "    ldr r7, .Lraw_code_0803EE94_5323_6\n"
    "    adds r1, r5, r7\n"
    ".Lraw_code_0803EE94_5322_12:\n"
    "    movs r0, #0x1b\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5323_2: .word 0x0000232C\n"
    ".Lraw_code_0803EE94_5323_6: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5323_10:\n"
    "    ldr r0, [sp, #4]\n"
    "    ldr r1, .Lraw_code_0803EE94_5330_6\n"
    "    adds r0, #0xc\n"
    "    movs r2, #1\n"
    "    movs r3, #1\n"
    "    bl EndHardwareBlend\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareCommandList\n"
    "    ldr r2, [r0, #8]\n"
    "    ldr r1, [sp, #4]\n"
    "    ldr r2, [r2, #0x10]\n"
    "    bl _call_via_r2\n"
    "    ldr r0, .Lraw_code_0803EE94_5330_10\n"
    "    adds r1, r5, r0\n"
    ".Lraw_code_0803EE94_5329_12:\n"
    "    ldrh r0, [r1]\n"
    "    adds r0, #1\n"
    "    strh r0, [r1]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5330_6: .word 0x00000889\n"
    ".Lraw_code_0803EE94_5330_10: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5330_14:\n"
    "    ldr r0, [sp, #4]\n"
    "    ldr r1, [r0]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    lsrs r1, r0, #0x1f\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_5331_14\n"
    "    b .Lauto_080531F2\n"
    ".Lraw_code_0803EE94_5331_14:\n"
    "    ldr r2, [sp, #0x38]\n"
    "    cmp r2, #0\n"
    "    beq .Lraw_code_0803EE94_5333_2\n"
    "    ldr r3, .Lraw_code_0803EE94_5332_14\n"
    "    adds r0, r5, r3\n"
    "    strh r1, [r0]\n"
    "    b .Lauto_080531F2\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5332_14: .word 0x00002328\n"
    ".Lraw_code_0803EE94_5333_2:\n"
    "    ldr r3, [r5, #8]\n"
    "    ldr r4, .Lraw_code_0803EE94_5342_14\n"
    "    adds r0, r5, r4\n"
    "    ldr r4, .Lraw_code_0803EE94_5343_2\n"
    "    adds r3, r3, r4\n"
    "    ldrb r2, [r0]\n"
    "    lsls r2, r2, #0xd\n"
    "    ldr r0, [r3]\n"
    "    ldr r1, .Lraw_code_0803EE94_5343_6\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    str r0, [r3]\n"
    "    ldr r3, [r5, #8]\n"
    "    ldr r6, .Lraw_code_0803EE94_5343_10\n"
    "    adds r1, r5, r6\n"
    "    ldrb r0, [r1]\n"
    "    movs r2, #7\n"
    "    cmp r0, #6\n"
    "    bhi .Lraw_code_0803EE94_5335_10\n"
    "    adds r2, r0, #0\n"
    ".Lraw_code_0803EE94_5335_10:\n"
    "    ldr r7, .Lraw_code_0803EE94_5343_14\n"
    "    adds r3, r3, r7\n"
    "    movs r0, #7\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r1, [r3]\n"
    "    movs r0, #0x1d\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r3]\n"
    "    ldr r3, [r5, #8]\n"
    "    ldr r1, .Lraw_code_0803EE94_5344_2\n"
    "    adds r0, r5, r1\n"
    "    movs r6, #0\n"
    "    ldrsh r2, [r0, r6]\n"
    "    adds r3, r3, r4\n"
    "    ldr r7, .Lraw_code_0803EE94_5344_6\n"
    "    adds r0, r7, #0\n"
    "    ands r2, r0\n"
    "    ldrh r1, [r3]\n"
    "    ldr r0, .Lraw_code_0803EE94_5344_10\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strh r0, [r3]\n"
    "    ldr r1, .Lraw_code_0803EE94_5344_14\n"
    "    adds r0, r5, r1\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .Lraw_code_0803EE94_5354_0\n"
    "    add r1, sp, #0x18\n"
    "    add r2, sp, #0x38\n"
    "    ldrb r2, [r2]\n"
    "    strb r2, [r1]\n"
    "    mov r3, sp\n"
    "    ldrh r3, [r3, #0x38]\n"
    "    strh r3, [r1, #2]\n"
    "    movs r4, #0xa\n"
    "    mov sb, r4\n"
    "    ldr r6, .Lraw_code_0803EE94_5345_2\n"
    "    adds r3, r5, r6\n"
    "    ldr r7, .Lraw_code_0803EE94_5345_6\n"
    "    adds r0, r5, r7\n"
    "    movs r4, #0\n"
    "    ldrsh r2, [r3, r4]\n"
    "    ldrh r4, [r0]\n"
    "    movs r6, #0\n"
    "    ldrsh r0, [r0, r6]\n"
    "    mov sl, r1\n"
    "    cmp r2, r0\n"
    "    bge .Lraw_code_0803EE94_5342_2\n"
    "    strh r4, [r3]\n"
    ".Lraw_code_0803EE94_5342_2:\n"
    "    movs r4, #0\n"
    "    mov r6, sl\n"
    "    ldr r0, .Lraw_code_0803EE94_5345_2\n"
    "    adds r7, r5, r0\n"
    "    b .Lraw_code_0803EE94_5345_12\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_5342_14: .word 0x00002264\n"
    ".Lraw_code_0803EE94_5343_2: .word 0x00001C9C\n"
    ".Lraw_code_0803EE94_5343_6: .word 0xFFE01FFF\n"
    ".Lraw_code_0803EE94_5343_10: .word 0x00002326\n"
    ".Lraw_code_0803EE94_5343_14: .word 0x00001C9D\n"
    ".Lraw_code_0803EE94_5344_2: .word 0x000022C6\n"
    ".Lraw_code_0803EE94_5344_6: .word 0x000003FF\n"
    ".Lraw_code_0803EE94_5344_10: .word 0xFFFFFC00\n"
    ".Lraw_code_0803EE94_5344_14: .word 0x00002324\n"
    ".Lraw_code_0803EE94_5345_2: .word 0x000022C8\n"
    ".Lraw_code_0803EE94_5345_6: .word 0x000022CA\n"
    ".Lraw_code_0803EE94_5345_10:\n"
    "    adds r4, #1\n"
    ".Lraw_code_0803EE94_5345_12:\n"
    "    cmp r4, #9\n"
    "    bgt .Lraw_code_0803EE94_5347_14\n"
    "    ldr r0, [r5, #8]\n"
    "    ldr r1, .Lraw_code_0803EE94_5359_14\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r4, #0\n"
    "    bl CopyAnimalFestivalRankingEntry\n"
    "    ldrh r0, [r6, #2]\n"
    "    lsls r0, r0, #0x10\n"
    "    asrs r0, r0, #0x10\n"
    "    movs r2, #0\n"
    "    ldrsh r1, [r7, r2]\n"
    "    cmp r0, r1\n"
    "    bgt .Lraw_code_0803EE94_5345_10\n"
    "    mov sb, r4\n"
    ".Lraw_code_0803EE94_5347_14:\n"
    "    mov r3, sb\n"
    "    cmp r3, #9\n"
    "    bgt .Lraw_code_0803EE94_5354_0\n"
    "    cmp r3, #8\n"
    "    bgt .Lraw_code_0803EE94_5351_4\n"
    "    movs r6, #9\n"
    "    cmp r6, sb\n"
    "    ble .Lraw_code_0803EE94_5351_4\n"
    "    ldr r4, .Lraw_code_0803EE94_5359_14\n"
    "    mov r8, r4\n"
    "    mov r7, sl\n"
    ".Lraw_code_0803EE94_5349_4:\n"
    "    ldr r0, [r5, #8]\n"
    "    add r0, r8\n"
    "    subs r4, r6, #1\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r4, #0\n"
    "    bl CopyAnimalFestivalRankingEntry\n"
    "    ldr r0, [r5, #8]\n"
    "    add r0, r8\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r6, #0\n"
    "    bl SetAnimalFestivalRankingEntry\n"
    "    adds r6, r4, #0\n"
    "    cmp r6, sb\n"
    "    bgt .Lraw_code_0803EE94_5349_4\n"
    ".Lraw_code_0803EE94_5351_4:\n"
    "    movs r0, #0\n"
    "    mov r6, sl\n"
    "    strb r0, [r6]\n"
    "    ldr r7, .Lraw_code_0803EE94_5360_2\n"
    "    adds r0, r5, r7\n"
    "    ldrh r0, [r0]\n"
    "    add r1, sp, #0x18\n"
    "    strh r0, [r1, #2]\n"
    "    ldr r0, [r5, #8]\n"
    "    ldr r2, .Lraw_code_0803EE94_5359_14\n"
    "    adds r0, r0, r2\n"
    "    mov r2, sb\n"
    "    bl SetAnimalFestivalRankingEntry\n"
    "    mov r3, sb\n"
    "    cmp r3, #0\n"
    "    bne .Lraw_code_0803EE94_5354_0\n"
    "    ldr r0, [r5, #8]\n"
    "    ldr r4, .Lraw_code_0803EE94_5360_6\n"
    "    adds r0, r0, r4\n"
    "    bl SetFestivalWinner__6Animal\n"
    ".Lraw_code_0803EE94_5354_0:\n"
    "    movs r6, #1\n"
    "    str r6, [sp, #0x34]\n"
    "    .Lauto_080531F2:\n"
    "    adds r0, r5, #0\n"
    "    bl UpdateFrisbeeRound\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    str r0, [sp, #0x30]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
    "    ldr r7, .Lraw_code_0803EE94_5360_10\n"
    "    adds r1, r5, r7\n"
    "    ldrh r1, [r1]\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0, #0x1c]\n"
    "    ldr r0, .Lraw_code_0803EE94_5360_14\n"
    "    adds r1, r5, r0\n"
    "    ldrb r0, [r1]\n"
    "    cmp r0, #0x13\n"
    "    bhi .Lraw_code_0803EE94_5361_2\n"
    "    adds r0, #1\n"
    "    strb r0, [r1]\n"
    "    b .Lraw_code_0803EE94_5384_2\n"
    ".Lraw_code_0803EE94_5359_14: .word 0x00002C4C\n"
    ".Lraw_code_0803EE94_5360_2: .word 0x000022C8\n"
    ".Lraw_code_0803EE94_5360_6: .word 0x00001C70\n"
    ".Lraw_code_0803EE94_5360_10: .word 0x00002330\n"
    ".Lraw_code_0803EE94_5360_14: .word 0x00001D59\n"
    ".Lraw_code_0803EE94_5361_2:\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    "    ldr r1, .Lraw_code_0803EE94_5370_14\n"
    "    adds r4, r5, r1\n"
    "    ldrb r0, [r4]\n"
    "    adds r0, #1\n"
    "    movs r1, #3\n"
    "    ands r0, r1\n"
    "    strb r0, [r4]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    ldrb r2, [r4]\n"
    "    adds r6, r0, #0\n"
    "    lsls r1, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    lsls r1, r1, #9\n"
    "    adds r1, r1, r5\n"
    "    movs r2, #0xab\n"
    "    lsls r2, r2, #3\n"
    "    adds r1, r1, r2\n"
    "    add r0, sp, #8\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #0x13\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r3, [sp, #0x3c]\n"
    "    mov sl, r3\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .Lraw_code_0803EE94_5371_2\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_5370_6\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    ldm r1!, {r2, r4, r7}\n"
    "    stm r0!, {r2, r4, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Lraw_code_0803EE94_5370_6:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .Lraw_code_0803EE94_5384_2\n"
    ".Lraw_code_0803EE94_5370_14: .word 0x00001D58\n"
    ".Lraw_code_0803EE94_5371_2:\n"
    "    str r1, [sp, #0x44]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x20]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x1c]\n"
    "    add r1, sp, #0x20\n"
    "    add r0, sp, #0x1c\n"
    "    cmp r4, #1\n"
    "    bhs .Lraw_code_0803EE94_5372_12\n"
    "    adds r0, r1, #0\n"
    ".Lraw_code_0803EE94_5372_12:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_5374_10\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sb, r4\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_5374_14\n"
    "    mov r0, sb\n"
    "    bl RetryMemoryAllocation\n"
    "    b .Lraw_code_0803EE94_5374_14\n"
    ".Lraw_code_0803EE94_5374_10:\n"
    "    movs r0, #0\n"
    "    mov sb, r0\n"
    ".Lraw_code_0803EE94_5374_14:\n"
    "    adds r4, r0, #0\n"
    "    mov r8, r4\n"
    "    ldr r2, [r6]\n"
    "    mov ip, r8\n"
    "    ldr r4, [sp, #0x44]\n"
    "    cmp r2, r4\n"
    "    beq .Lraw_code_0803EE94_5377_10\n"
    ".Lraw_code_0803EE94_5375_12:\n"
    "    mov r7, ip\n"
    "    cmp r7, #0\n"
    "    beq .Lraw_code_0803EE94_5376_14\n"
    "    mov r0, ip\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r3, r4, r7}\n"
    "    stm r0!, {r3, r4, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Lraw_code_0803EE94_5376_14:\n"
    "    adds r2, #0x10\n"
    "    movs r0, #0x10\n"
    "    add ip, r0\n"
    "    ldr r1, [sp, #0x44]\n"
    "    cmp r2, r1\n"
    "    bne .Lraw_code_0803EE94_5375_12\n"
    ".Lraw_code_0803EE94_5377_10:\n"
    "    mov r4, ip\n"
    "    ldr r0, [sp, #0x20]\n"
    "    cmp r0, #1\n"
    "    bne .Lraw_code_0803EE94_5379_6\n"
    "    cmp r4, #0\n"
    "    beq .Lraw_code_0803EE94_5379_2\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Lraw_code_0803EE94_5379_2:\n"
    "    adds r4, #0x10\n"
    "    b .Lraw_code_0803EE94_5381_14\n"
    ".Lraw_code_0803EE94_5379_6:\n"
    "    mov ip, r0\n"
    "    adds r2, r4, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_5381_12\n"
    ".Lraw_code_0803EE94_5379_14:\n"
    "    cmp r2, #0\n"
    "    beq .Lraw_code_0803EE94_5380_14\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r3, r4, r7}\n"
    "    stm r0!, {r3, r4, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Lraw_code_0803EE94_5380_14:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add ip, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, ip\n"
    "    cmp r1, #0\n"
    "    bne .Lraw_code_0803EE94_5379_14\n"
    ".Lraw_code_0803EE94_5381_12:\n"
    "    adds r4, r2, #0\n"
    ".Lraw_code_0803EE94_5381_14:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .Lraw_code_0803EE94_5382_14\n"
    ".Lraw_code_0803EE94_5382_8:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .Lraw_code_0803EE94_5382_8\n"
    ".Lraw_code_0803EE94_5382_14:\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_5383_6\n"
    "    bl free\n"
    ".Lraw_code_0803EE94_5383_6:\n"
    "    mov r0, sb\n"
    "    add r0, r8\n"
    "    mov r2, r8\n"
    "    str r2, [r6]\n"
    "    str r4, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".Lraw_code_0803EE94_5384_2:\n"
    "    adds r0, r5, #0\n"
    "    bl UpdateFrisbeeDialogue\n"
    "    adds r0, r5, #0\n"
    "    bl DrawFrisbeeRound\n"
    "    .Lauto_08053370:\n"
    "    ldr r3, [sp, #0x34]\n"
    "    cmp r3, #0\n"
    "    bne .Lraw_code_0803EE94_5386_10\n"
    "    bl .Lraw_code_0803EE94_5131_0\n"
    ".Lraw_code_0803EE94_5386_10:\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #8]\n"
    "    ldr r4, [sp, #0x3c]\n"
    "    str r4, [sp, #0x24]\n"
    "    ldr r6, [sp, #0x40]\n"
    "    str r0, [r6, #4]\n"
    "    str r0, [r4]\n"
    "    ldr r7, [sp, #0x2c]\n"
    "    str r0, [r7]\n"
    "    ldr r1, [sp, #8]\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_5388_14\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Lraw_code_0803EE94_5388_14:\n"
    "    ldr r1, [sp, #4]\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_5390_0\n"
    "    ldr r0, [r1, #8]\n"
    "    ldr r2, [r0, #0xc]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".Lraw_code_0803EE94_5390_0:\n"
    "    ldr r0, [sp, #0x2c]\n"
    "    add sp, #0x48\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
);

enum FrisbeeRoundDialogue {
    ROUND_ASK_FOR_EXPLANATION = 2,
    ROUND_DESCRIBE_TIMING = 3,
    ROUND_DESCRIBE_GREEN_ZONE = 5,
    ROUND_DESCRIBE_RED_ZONE = 6,
    ROUND_DESCRIBE_PRACTICE = 7,
    ROUND_DESCRIBE_TOURNAMENT = 8,
    ROUND_REPEAT_EXPLANATION = 9,
    ROUND_FOUND_ITEM = 20,
    ROUND_FOUND_NOTHING = 21,
    ROUND_ASK_TO_PLAY_AGAIN = 23,
    ROUND_ANNOUNCE_NEXT_THROW = 24,
    ROUND_ANNOUNCE_TOURNAMENT_END = 25,
    ROUND_ANNOUNCE_DOG_REFUSAL = 26
};

enum FrisbeeDialoguePhase {
    DIALOGUE_REQUEST_WINDOW = 0,
    DIALOGUE_CLOSE_WINDOW = 1,
    DIALOGUE_FINISHED = 2,
    DIALOGUE_QUEUE_MESSAGE = 3,
    DIALOGUE_WAIT_FOR_CHOICE = 4,
    DIALOGUE_MESSAGE_COMPLETE = 5
};

static void UpdateFrisbeeDialogue(FrisbeeCore * core) asm("UpdateFrisbeeDialogue");

void UpdateFrisbeeDialogue(FrisbeeCore * core)
{
    UiStateOwner const * window = core->ui_state.Get();
    HardwareInputState * input = &GetHardwareCoreState(&core->state)->input;
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * links = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);

    HardwareMusicPlayerSlot * const music = &core->music_player_1;
    switch (window->Update(input, sprites, display, links, interrupts, music)) {
    case 0:
        if (core->dialogue_phase == DIALOGUE_REQUEST_WINDOW) {
            OpenUiWindow(core->ui_state.Get());
            core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
        } else {
            core->dialogue_phase = DIALOGUE_FINISHED;
        }
        break;
    case 3:
        if (core->dialogue_phase == DIALOGUE_MESSAGE_COMPLETE) {
            CloseUiWindow(core->ui_state.Get());
            core->dialogue_phase = DIALOGUE_CLOSE_WINDOW;
        } else if (core->dialogue_phase == DIALOGUE_WAIT_FOR_CHOICE) {
            u32 choice = core->ui_state->GetChoiceResult();
            i16 first_option = 0;
            core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
            switch (core->round_phase) {
            case ROUND_ASK_FOR_EXPLANATION:
                if (choice == 1) {
                    core->dialogue_choice = first_option;
                    core->round_phase = ROUND_DESCRIBE_TIMING;
                } else if (choice == 2) {
                    core->dialogue_choice = 1;
                    core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
                }
                break;
            case ROUND_REPEAT_EXPLANATION:
                if (choice == 1)
                    core->dialogue_choice = first_option;
                else if (choice == 2)
                    core->dialogue_choice = 1;
                core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
                break;
            case ROUND_ASK_TO_PLAY_AGAIN:
                if (choice == 1)
                    core->dialogue_choice = first_option;
                else if (choice == 2)
                    core->dialogue_choice = 1;
                core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
                break;
            }
        } else if (core->dialogue_phase == DIALOGUE_QUEUE_MESSAGE) {
            core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
            switch (core->round_phase) {
            case ROUND_ASK_FOR_EXPLANATION:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_ExplanationQuestion,
                    gText_Frisbee_Yes, gText_Frisbee_No, nullptr, nullptr, nullptr);
                core->dialogue_phase = DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case ROUND_DESCRIBE_TIMING:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationCursorTiming);
                break;
            case ROUND_DESCRIBE_GREEN_ZONE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationGreenZone);
                break;
            case ROUND_DESCRIBE_RED_ZONE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationRedZone);
                break;
            case ROUND_DESCRIBE_PRACTICE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationPractice);
                core->round_phase = ROUND_REPEAT_EXPLANATION;
                core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
                break;
            case ROUND_DESCRIBE_TOURNAMENT:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationTournament);
                core->round_phase = ROUND_REPEAT_EXPLANATION;
                core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
                break;
            case ROUND_REPEAT_EXPLANATION:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_ExplainAgain,
                    gText_Frisbee_No, gText_Frisbee_Yes, nullptr, nullptr, nullptr);
                core->dialogue_phase = DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case ROUND_ANNOUNCE_NEXT_THROW:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ThrowAgain);
                break;
            case ROUND_ANNOUNCE_TOURNAMENT_END:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_TournamentFinished);
                break;
            case ROUND_ASK_TO_PLAY_AGAIN:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_PlayAgain,
                    gText_Frisbee_Yes, gText_Frisbee_No, nullptr, nullptr, nullptr);
                core->dialogue_phase = DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case ROUND_ANNOUNCE_DOG_REFUSAL:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_DogNoLongerWantsToPlay);
                break;
            case ROUND_FOUND_ITEM:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_Frisbee_FoundItem, &core->text_variables);
                break;
            case ROUND_FOUND_NOTHING:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_FoundNothing);
                break;
            }
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        break;
    }
}

static inline u32 const * LargerDmaQueueCount(u32 const * first, u32 const * second)
{
    if (*first < *second)
        return second;
    return first;
}

static inline void * AllocateFrisbeeDmaStorage(u32 bytes)
{
    void * storage = malloc(bytes);
    if (storage == nullptr)
        storage = RetryMemoryAllocation(bytes);
    return storage;
}

static inline DmaTransferDescriptor * AllocateFrisbeeDmaDescriptors(u32 count)
{
    return count != 0 ? static_cast<DmaTransferDescriptor *>(AllocateFrisbeeDmaStorage(count * sizeof(DmaTransferDescriptor))) : nullptr;
}

static inline DmaTransferDescriptor * CopyFrisbeeDmaDescriptors(DmaTransferDescriptor * first, DmaTransferDescriptor * last, DmaTransferDescriptor * result)
{
    for (; first != last; first++, result++)
    {
        std::construct(result, *first);
    }
    return result;
}

static inline DmaTransferDescriptor * FillFrisbeeDmaDescriptors(u32 count, DmaTransferDescriptor * first, DmaTransferDescriptor const * transfer)
{
    for (; count != 0; count--, first++)
    {
        std::construct(first, *transfer);
    }
    return first;
}

static inline void FreeFrisbeeDmaStorage(DmaTransferDescriptor * storage)
{
    if (storage != nullptr)
        free(storage);
}

static inline void GrowFrisbeeDmaQueue(HardwareDmaQueue * queue, DmaTransferDescriptor * old_end, u32 count, const DmaTransferDescriptor * transfer)
{
    u32 old_size = queue->last - queue->first;
    u32 new_size = old_size + *LargerDmaQueueCount(&old_size, &count);
    DmaTransferDescriptor * replacement = AllocateFrisbeeDmaDescriptors(new_size);
    DmaTransferDescriptor * replacement_end;
    // Keep the new array cursor separate during the legacy allocator copy.
    do
    {
        replacement_end = replacement;
    } while (0);
    do
    {
        do
        {
            replacement_end = CopyFrisbeeDmaDescriptors(queue->first, old_end, replacement_end);
        } while (0);
    } while (0);
    if (count == 1)
    {
        std::construct(replacement_end, *transfer);
        replacement_end++;
    }
    else
    {
        // Preserve the fill cursor when the grow operation inserts several entries.
        do
        {
            replacement_end = FillFrisbeeDmaDescriptors(count, replacement_end, transfer);
        } while (0);
    }
    {
        DmaTransferDescriptor * previous_end = queue->last;
        std::destroy(queue->first, previous_end);
    }
    FreeFrisbeeDmaStorage(queue->first);
    {
        DmaTransferDescriptor * capacity_end;
        // Calculate the allocation end before replacing the queue pointers.
        do
        {
            capacity_end = replacement + new_size;
        } while (0);
        queue->first = replacement;
        queue->last = replacement_end;
        queue->allocation.end = capacity_end;
    }
}

static inline void AppendFrisbeeDmaTransfer(HardwareDmaQueue * queue, const DmaTransferDescriptor * transfer)
{
    const DmaTransferDescriptor * descriptor = transfer;
    if (queue->last != queue->allocation.end)
    {
        // Keep the appended descriptor live until placement construction completes.
        do
        {
            do
            {
                std::construct(queue->last, *descriptor);
            } while (0);
        } while (0);
        queue->last++;
    }
    else
    {
        GrowFrisbeeDmaQueue(queue, queue->last, 1, descriptor);
    }
}

static inline i32 ReadFrisbeeUpdatePaletteIndex(u8 * storage)
{
    return GetObjPaletteBank(reinterpret_cast<ObjPaletteCollectionEntry *>(storage),
        *reinterpret_cast<u32 *>(storage + offsetof(ObjPaletteCollectionEntry, handle)));
}

static inline i32 ReadFrisbeeUpdateTileIndex(u8 * storage)
{
    return GetObjTileIndex(reinterpret_cast<ObjTileCollectionEntry *>(storage),
        *reinterpret_cast<u32 *>(storage + offsetof(ObjTileCollectionEntry, handle)));
}

static inline void SetFrisbeeAnimationId(i16 * animation_id, i32 value)
{
    *animation_id = value;
}

static inline void SetFrisbeeFlightDistance(i32 * destination, i32 * distance, i32 margin)
{
    *destination = *distance + margin;
}

static inline void SetFrisbeeDogPoseAndSpeed(u8 * state_bytes, i16 * animation_id, i32 speed, i32 pose)
{
    *animation_id = pose;
    *reinterpret_cast<i32 *>(state_bytes + offsetof(FrisbeeCore, dog_speed)) = speed;
}

static inline void SetFrisbeeDogPoseAndMovement(u8 * state_bytes, i16 * animation_id, u16 flags, i32 pose)
{
    *animation_id = pose;
    *reinterpret_cast<i16 *>(state_bytes + offsetof(FrisbeeCore, dog_movement_flags)) = flags;
}

static inline void AdvanceFrisbeeAnimation(i32 * flags, void * resource)
{
    *flags = UpdateIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(resource)).value;
}

typedef void (*FrisbeeRewardGroupEntry)(IndexedResourceGroupResult *, void *, i32);
extern "C" void ReadFrisbeeRewardGroupViaR3(IndexedResourceGroupResult *, void *, i32, FrisbeeRewardGroupEntry) asm("_call_via_r3");
static inline void ReadFrisbeeRewardGroup(IndexedResourceGroupResult * out, void * provider, i32 index, FrisbeeRewardGroupEntry const * target)
{
    // Set the return address before reading the virtual method entry.
    register IndexedResourceGroupResult * destination asm("r0") = out;
    register FrisbeeRewardGroupEntry entry asm("r3");
    asm("ldr %0, %2" : "=l"(entry) : "l"(destination), "m"(*target));
    ReadFrisbeeRewardGroupViaR3(destination, provider, index, entry);
}

extern "C" Article * ConstructFrisbeeRewardArticle(Article *, u32) asm("__7ArticleUi");
extern "C" i32 SelectFrisbeeThrowResult(FrisbeeCore *);

// Loading through byte-based member addresses preserves the legacy compiler's
// Thumb addressing and access widths. The offsets follow the actual scene layout.
#define FRISBEE_ROUND_FIELD(type, member) \
    (*reinterpret_cast<type *>(state_bytes + offsetof(FrisbeeCore, member)))

#define FRISBEE_ROUND_SPRITE_FIELD(type, sprite, member) \
    (*reinterpret_cast<type *>(state_bytes + offsetof(FrisbeeCore, sprite) + offsetof(FrisbeeSpriteState, member)))

extern "C" i32 UpdateFrisbeeRound(FrisbeeCore * core)
{
    u8 * state_bytes = reinterpret_cast<u8 *>(core);
    // The provider constructs this resource group in the caller-supplied return slot.
    u8 group_return_storage[sizeof(IndexedResourceGroupResult)] ALIGN(4);
    DmaTransferDescriptor transfer;
    u8 article_storage[sizeof(Article)] ALIGN(4);
    i32 round_finished = 0;
    if (core->pause_flags & 1)
    {
        return 0;
    }
    switch (FRISBEE_ROUND_FIELD(i16, round_action_phase))
    {
        case 0:
            ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_200)), 0x8A);
            FRISBEE_ROUND_FIELD(i16, round_action_phase)++;
            break;
        case 2:
            ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_200)), 0x8A);
            break;
        case 4:
            FRISBEE_ROUND_FIELD(i32, power_gauge_velocity) = 0x4000;
            FRISBEE_ROUND_FIELD(i32, power_gauge_acceleration) = 0x1000;
            FRISBEE_ROUND_FIELD(i16, power_gauge_sweep_count) = 0;
            ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_200)), 0x92);
            FRISBEE_ROUND_FIELD(i16, round_action_phase)++;
            break;
        case 5:
            {
                i16 cursor_y = FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y);
                FRISBEE_ROUND_FIELD(i16, previous_power_gauge_cursor_y) = cursor_y;
            }
            FRISBEE_ROUND_FIELD(i32, power_gauge_velocity) +=
                FRISBEE_ROUND_FIELD(i32, power_gauge_acceleration);
            if (FRISBEE_ROUND_FIELD(i32, power_gauge_velocity) > 0x30000)
            {
                FRISBEE_ROUND_FIELD(i32, power_gauge_velocity) = 0x30000;
            }
            FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y) -=
                (FRISBEE_ROUND_FIELD(i32, power_gauge_velocity) >> 16);
            if (FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y) < 48)
            {
                FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y) = 143;
                FRISBEE_ROUND_FIELD(i32, power_gauge_velocity) = 0x4000;
                FRISBEE_ROUND_FIELD(i32, power_gauge_acceleration) = 0x1000;
                FRISBEE_ROUND_FIELD(i16, power_gauge_sweep_count)++;
            }
            if (FRISBEE_ROUND_FIELD(i16, round_phase) == 16)
            {
                i16 previous_y = FRISBEE_ROUND_FIELD(i16, previous_power_gauge_cursor_y);
                i16 new_y = FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y);
                i16 sweep_distance;
                if (previous_y < FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y))
                {
                    new_y = 48;
                }
                sweep_distance = previous_y - new_y;
                if (sweep_distance > 1)
                {
                    new_y = new_y + (rand() >> 8) % sweep_distance;
                    if (new_y < 48)
                    {
                        new_y = 48;
                    }
                }
                FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y) = new_y;
                FRISBEE_ROUND_FIELD(i16, round_action_phase) = 7;
            }
            break;
        case 7:
            if ((i8)(FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_200, animation_update) << 5) < 0)
            {
                ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_200)), 0x96);
                FRISBEE_ROUND_FIELD(u8, throw_animation_groups) = 0;
                FRISBEE_ROUND_FIELD(i16, round_action_phase)++;
            }
            break;
        case 8:
            if ((i8)(FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_200, animation_update) << 6) < 0)
            {
                if (++FRISBEE_ROUND_FIELD(u8, throw_animation_groups) == 3)
                {
                    FRISBEE_ROUND_FIELD(i32, disc_x) = 0x500000;
                    FRISBEE_ROUND_FIELD(i32, disc_y) = 0x440000;
                    if (FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y) == 48)
                    {
                        FRISBEE_ROUND_FIELD(i32, throw_distance) = 999;
                    }
                    else
                    {
                        FRISBEE_ROUND_FIELD(i32, throw_distance) =
                            (143 - FRISBEE_ROUND_FIELD(i16, power_gauge_cursor_y)) * 10 + (rand() >> 8) % 10;
                    }
                    FRISBEE_ROUND_FIELD(i16, throw_outcome) = static_cast<i16>(SelectFrisbeeThrowResult(reinterpret_cast<FrisbeeCore *>(state_bytes)));
                    i32 disc_travel_margin;
                    if (FRISBEE_ROUND_FIELD(i32, throw_distance) == 0)
                    {
                        disc_travel_margin = -10;
                    }
                    else if (FRISBEE_ROUND_FIELD(i32, throw_distance) <= 219)
                    {
                        disc_travel_margin = 16;
                    }
                    else if (FRISBEE_ROUND_FIELD(i32, throw_distance) <= 699)
                    {
                        disc_travel_margin = 32;
                    }
                    else
                    {
                        disc_travel_margin = 48;
                    }
                    SetFrisbeeFlightDistance(
                        &FRISBEE_ROUND_FIELD(i32, disc_flight_distance),
                        &FRISBEE_ROUND_FIELD(i32, throw_distance), disc_travel_margin + 16);
                    FRISBEE_ROUND_FIELD(i32, throw_distance) <<= 16;
                    FRISBEE_ROUND_FIELD(i32, disc_flight_distance) <<= 16;
                    FRISBEE_ROUND_FIELD(i32, disc_progress_decay) = 0x200;
                    FRISBEE_ROUND_FIELD(i32, disc_progress_step) =
                        Sqrt((FRISBEE_ROUND_FIELD(i32, disc_flight_distance) >> 8) * 4) << 8;
                    FRISBEE_ROUND_FIELD(i32, dog_target_speed) =
                        (FRISBEE_ROUND_FIELD(i32, disc_progress_step) >> 3) * 5;
                    if (FRISBEE_ROUND_FIELD(i32, dog_target_speed) < 0x10000)
                    {
                        FRISBEE_ROUND_FIELD(i32, dog_target_speed) = 0x10000;
                    }
                    FRISBEE_ROUND_FIELD(i32, dog_initial_target_speed) =
                        FRISBEE_ROUND_FIELD(i32, dog_target_speed);
                    FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress) =
                        FRISBEE_ROUND_FIELD(i32, disc_flight_distance) >> 2;
                    i32 interval_divisor;
                    if (FRISBEE_ROUND_FIELD(i32, disc_flight_distance) > 0x12C0000)
                    {
                        interval_divisor = 16;
                    }
                    else if (FRISBEE_ROUND_FIELD(i32, disc_flight_distance) > 0xC80000)
                    {
                        interval_divisor = 12;
                    }
                    else
                    {
                        interval_divisor = 8;
                    }
                    FRISBEE_ROUND_FIELD(i32, disc_descent_interval) =
                        FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress) / interval_divisor;
                    FRISBEE_ROUND_FIELD(i32, disc_next_descent_progress) =
                        FRISBEE_ROUND_FIELD(i32, disc_descent_interval);
                    FRISBEE_ROUND_FIELD(i32, disc_next_rise_progress) =
                        FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress) * 3;
                    if (FRISBEE_ROUND_FIELD(i16, throw_outcome) != 2)
                    {
                        FRISBEE_ROUND_FIELD(i32, disc_rise_interval) =
                            FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress) / (interval_divisor + 12);
                    }
                    else
                    {
                        FRISBEE_ROUND_FIELD(i32, disc_next_rise_progress) +=
                            FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress) >> 1;
                        FRISBEE_ROUND_FIELD(i32, disc_rise_interval) =
                            (FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress) -
                             (FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress) >> 1)) /
                            (interval_divisor + 12);
                    }
                    reinterpret_cast<HardwareMusicPlayerSlot *>(state_bytes + offsetof(FrisbeeCore, music_player_2))->Start(AUDIO_SFX_DOCTOR_EXAMINATION);
                    FRISBEE_ROUND_FIELD(i32, disc_flight_progress) = 0;
                    i16 * phase = &FRISBEE_ROUND_FIELD(i16, disc_phase);
                    asm("" : : "l"(phase));
                    register u8 visible asm("r2") = 1;
                    asm("" : : "l"(visible));
                    *phase = 1;
                    FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_318, visible) = visible;
                }
            }
            if ((i8)(FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_200, animation_update) << 5) < 0)
            {
                ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_200)), 0x195);
                FRISBEE_ROUND_FIELD(i16, round_action_phase)++;
            }
            break;
        case 9:
            break;
    }
    switch (FRISBEE_ROUND_FIELD(i16, disc_phase))
    {
        case 1:
            FRISBEE_ROUND_FIELD(i32, disc_flight_progress) +=
                FRISBEE_ROUND_FIELD(i32, disc_progress_step);
            FRISBEE_ROUND_FIELD(i32, disc_x) =
                FRISBEE_ROUND_FIELD(i32, disc_flight_progress) + 0x500000;
            if (FRISBEE_ROUND_FIELD(i32, disc_flight_progress) <
                FRISBEE_ROUND_FIELD(i32, disc_descent_end_progress))
            {
                if (FRISBEE_ROUND_FIELD(i32, disc_flight_progress) >
                    FRISBEE_ROUND_FIELD(i32, disc_next_descent_progress))
                {
                    FRISBEE_ROUND_FIELD(i32, disc_y) -= 0x10000;
                    FRISBEE_ROUND_FIELD(i32, disc_next_descent_progress) +=
                        FRISBEE_ROUND_FIELD(i32, disc_descent_interval);
                }
            }
            else if (
                FRISBEE_ROUND_FIELD(i32, disc_flight_progress) >=
                FRISBEE_ROUND_FIELD(i32, disc_next_rise_progress))
            {
                FRISBEE_ROUND_FIELD(i32, disc_y) += 0x10000;
                FRISBEE_ROUND_FIELD(i32, disc_next_rise_progress) +=
                    FRISBEE_ROUND_FIELD(i32, disc_rise_interval);
                if ((FRISBEE_ROUND_FIELD(i32, disc_y) >> 16) > 80)
                {
                    FRISBEE_ROUND_FIELD(i32, disc_y) = 0x500000;
                    if (FRISBEE_ROUND_FIELD(i16, disc_landing_effect_started) == 0)
                    {
                        FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_388, visible) = 1;
                        FRISBEE_ROUND_FIELD(i16, disc_landing_effect_started) = 1;
                    }
                }
            }
            FRISBEE_ROUND_FIELD(i32, disc_progress_step) -=
                FRISBEE_ROUND_FIELD(i32, disc_progress_decay);
            if (FRISBEE_ROUND_FIELD(i32, disc_progress_step) < 0)
            {
                FRISBEE_ROUND_FIELD(i32, disc_progress_step) = 0;
                FRISBEE_ROUND_FIELD(i16, disc_phase) = 0;
            }
            break;
        case 0:
            ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_318)), 0xC9);
            break;
        case 2:
        {
            i32 anim;
            FRISBEE_ROUND_FIELD(i32, disc_x) = FRISBEE_ROUND_FIELD(i32, dog_x);
            FRISBEE_ROUND_FIELD(i32, disc_y) = FRISBEE_ROUND_FIELD(i32, dog_y);
            anim = 0xB9;
            switch (FRISBEE_ROUND_FIELD(i16, dog_animation_id))
            {
                case 0x34C:
                    anim = 0xB9;
                    break;
                case 0x34F:
                    anim = 0xBC;
                    break;
                case 0x33F:
                    anim = 0xB0;
                    break;
                case 0x367:
                    anim = 0xC0;
                    break;
                case 0x36B:
                    anim = 0xC4;
                    break;
                case 0x36F:
                    anim = 0xC8;
                    break;
            }
            ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_318)), anim);
            break;
        }
    }
    if (FRISBEE_ROUND_FIELD(i16, previous_dog_animation_id) !=
        FRISBEE_ROUND_FIELD(i16, dog_animation_id))
    {
        ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_238)), FRISBEE_ROUND_FIELD(i16, dog_animation_id));
        FRISBEE_ROUND_FIELD(i16, previous_dog_animation_id) =
            FRISBEE_ROUND_FIELD(i16, dog_animation_id);
    }
    if (FRISBEE_ROUND_FIELD(u16, dog_movement_flags) & 1)
    {
        if (FRISBEE_ROUND_FIELD(i32, dog_x) >
            FRISBEE_ROUND_FIELD(i32, disc_x) - 0x100000)
        {
            FRISBEE_ROUND_FIELD(i32, dog_speed) -=
                FRISBEE_ROUND_FIELD(i32, dog_target_speed) >> 4;
            if (FRISBEE_ROUND_FIELD(i32, dog_speed) <
                FRISBEE_ROUND_FIELD(i32, dog_target_speed) >> 1)
            {
                FRISBEE_ROUND_FIELD(i32, dog_speed) =
                    FRISBEE_ROUND_FIELD(i32, dog_target_speed) >> 1;
            }
        }
        else
        {
            FRISBEE_ROUND_FIELD(i32, dog_speed) +=
                FRISBEE_ROUND_FIELD(i32, dog_target_speed) >> 4;
            if (FRISBEE_ROUND_FIELD(i32, dog_speed) >
                FRISBEE_ROUND_FIELD(i32, dog_target_speed))
            {
                FRISBEE_ROUND_FIELD(i32, dog_speed) =
                    FRISBEE_ROUND_FIELD(i32, dog_target_speed);
            }
        }
        FRISBEE_ROUND_FIELD(i32, dog_x) += FRISBEE_ROUND_FIELD(i32, dog_speed);
        {
            i16 y = (FRISBEE_ROUND_FIELD(i32, dog_x) >> 16) - 96;
            FRISBEE_ROUND_FIELD(i16, best_distance) = y;
        }
        if (FRISBEE_ROUND_FIELD(i16, best_distance) >
            (FRISBEE_ROUND_FIELD(i32, throw_distance) >> 16))
        {
            FRISBEE_ROUND_FIELD(i16, best_distance) =
                (FRISBEE_ROUND_FIELD(i32, throw_distance) >> 16);
        }
        FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_350, visible) = 1;
    }
    else
    {
        FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_350, visible) = 0;
    }
    switch (FRISBEE_ROUND_FIELD(i16, dog_action_phase))
    {
        case 0:
            switch (FRISBEE_ROUND_FIELD(i16, throw_outcome))
            {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 8:
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 1;
                    break;
                case 6:
                    SetFrisbeeDogPoseAndMovement(state_bytes, &FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0, 0x33B);
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 8;
                    break;
                case 7:
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 13;
                    break;
            }
            break;
        case 1:
            if (FRISBEE_ROUND_FIELD(i32, disc_x) - 0x100000 >
                FRISBEE_ROUND_FIELD(i32, dog_x))
            {
                SetFrisbeeDogPoseAndSpeed(state_bytes, &FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0, 0x343);
                FRISBEE_ROUND_FIELD(i16, dog_movement_flags) = 3;
                switch (FRISBEE_ROUND_FIELD(i16, throw_outcome))
                {
                    case 1:
                        FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 0;
                        FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 2;
                        break;
                    case 2:
                        FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 0;
                        FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 5;
                        break;
                    case 3:
                        if (FRISBEE_ROUND_FIELD(i32, throw_distance) <= 0xDBFFFF)
                        {
                            FRISBEE_ROUND_FIELD(i32, throw_distance) =
                                FRISBEE_ROUND_FIELD(i32, throw_distance) > 0x13FFFF
                                ? FRISBEE_ROUND_FIELD(i32, throw_distance) - 0x140000
                                : 0;
                        }
                        if (FRISBEE_ROUND_FIELD(i32, throw_distance) <= 0x13FFFF)
                        {
                            FRISBEE_ROUND_FIELD(i32, dog_target_speed) -=
                                FRISBEE_ROUND_FIELD(i32, disc_progress_step) >> 3;
                        }
                        else
                        {
                            FRISBEE_ROUND_FIELD(i32, dog_target_speed) -=
                                FRISBEE_ROUND_FIELD(i32, disc_progress_step) >> 4;
                        }
                        FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 10;
                        break;
                    case 4:
                        FRISBEE_ROUND_FIELD(i32, throw_distance) =
                            FRISBEE_ROUND_FIELD(i32, throw_distance) > 0x3BFFFF
                            ? FRISBEE_ROUND_FIELD(i32, throw_distance) - 0x1E0000
                            : 0;
                        FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 5;
                        break;
                    case 5:
                    case 8:
                        FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 7;
                        break;
                }
            }
            break;
        case 2:
            if (FRISBEE_ROUND_FIELD(i32, dog_x) - 0x600000 >=
                FRISBEE_ROUND_FIELD(i32, throw_distance))
            {
                FRISBEE_ROUND_FIELD(i32, dog_x) =
                    FRISBEE_ROUND_FIELD(i32, throw_distance) + 0x600000;
                FRISBEE_ROUND_FIELD(i32, dog_speed) =
                    FRISBEE_ROUND_FIELD(i32, dog_target_speed) >> 1;
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                FRISBEE_ROUND_FIELD(i16, dog_movement_flags) = 0;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x33F);
                FRISBEE_ROUND_FIELD(i16, disc_phase) = 2;
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 3;
            }
            else
            {
                if ((++FRISBEE_ROUND_FIELD(i32, dog_action_timer) & 0x3F) == 0 && (rand() & 1))
                {
                    reinterpret_cast<HardwareMusicPlayerSlot *>(state_bytes + offsetof(FrisbeeCore, music_player_2))->Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case 3:
            FRISBEE_ROUND_FIELD(i32, dog_x) +=
                FRISBEE_ROUND_FIELD(i32, dog_speed);
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x34F);
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 4;
            }
            break;
        case 4:
            round_finished = 1;
            break;
        case 5:
            if (FRISBEE_ROUND_FIELD(i32, dog_x) - 0x600000 >=
                FRISBEE_ROUND_FIELD(i32, throw_distance) - 0x100000)
            {
                reinterpret_cast<HardwareMusicPlayerSlot *>(state_bytes + offsetof(FrisbeeCore, music_player_2))->Start(AUDIO_SFX_DOG_BARK);
                FRISBEE_ROUND_FIELD(i32, dog_jump_velocity) = 0x10000;
                FRISBEE_ROUND_FIELD(i16, dog_action_phase)++;
            }
            else
            {
                if ((++FRISBEE_ROUND_FIELD(i32, dog_action_timer) & 0x3F) == 0 && (rand() & 1))
                {
                    reinterpret_cast<HardwareMusicPlayerSlot *>(state_bytes + offsetof(FrisbeeCore, music_player_2))->Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case 6:
        {
            i32 v;
            FRISBEE_ROUND_FIELD(i32, dog_y) -=
                FRISBEE_ROUND_FIELD(i32, dog_jump_velocity);
            v = FRISBEE_ROUND_FIELD(i32, dog_jump_velocity) - 0x1000;
            FRISBEE_ROUND_FIELD(i32, dog_jump_velocity) = v;
            if (FRISBEE_ROUND_FIELD(i32, dog_y) > 0x4FFFFF)
            {
                if (FRISBEE_ROUND_FIELD(i16, throw_outcome) == 2)
                {
                    FRISBEE_ROUND_FIELD(i32, dog_y) = 0x500000;
                    FRISBEE_ROUND_FIELD(i32, dog_jump_velocity) = 0;
                    FRISBEE_ROUND_FIELD(i32, dog_speed) =
                        FRISBEE_ROUND_FIELD(i32, dog_target_speed) >> 1;
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                    FRISBEE_ROUND_FIELD(i16, dog_movement_flags) = 0;
                    SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x33F);
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 3;
                }
                else
                {
                    SetFrisbeeDogPoseAndMovement(state_bytes, &FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0, 0x33B);
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 12;
                }
            }
            else if (v > 0x8000)
            {
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x367);
            }
            else if (v < -0x8000)
            {
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x36F);
            }
            else
            {
                FRISBEE_ROUND_FIELD(u16, dog_movement_flags) &= 0xFFFD;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x36B);
                if (FRISBEE_ROUND_FIELD(i16, throw_outcome) == 2)
                {
                    FRISBEE_ROUND_FIELD(i16, disc_phase) = 2;
                }
            }
            break;
        }
        case 7:
            if (FRISBEE_ROUND_FIELD(i32, dog_x) - 0x600000 > 0xC7FFFF)
            {
                if (FRISBEE_ROUND_FIELD(i32, dog_speed) == 0)
                {
                    SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x33B);
                    FRISBEE_ROUND_FIELD(i16, dog_movement_flags) = 0;
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 8;
                }
                else
                {
                    SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x33F);
                    FRISBEE_ROUND_FIELD(i32, dog_target_speed) -=
                        FRISBEE_ROUND_FIELD(i32, dog_initial_target_speed) >> 6;
                    if (FRISBEE_ROUND_FIELD(i32, dog_target_speed) < 0)
                    {
                        FRISBEE_ROUND_FIELD(i32, dog_target_speed) = 0;
                    }
                }
            }
            else
            {
                if ((++FRISBEE_ROUND_FIELD(i32, dog_action_timer) & 0x3F) == 0 && (rand() & 1))
                {
                    reinterpret_cast<HardwareMusicPlayerSlot *>(state_bytes + offsetof(FrisbeeCore, music_player_2))->Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case 8:
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                if (FRISBEE_ROUND_FIELD(i16, throw_outcome) != 8)
                {
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                    SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), ANIMATION_FARM_DOG_IDLE);
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 9;
                }
                else
                {
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 30;
                    SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), ANIMATION_FARM_DOG_IDLE);
                    FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 14;
                    ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(state_bytes + offsetof(FrisbeeCore, sprite_3F8)), 2);
                    FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_3F8, visible) = 1;
                }
            }
            break;
        case 9:
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 0;
                round_finished = 1;
            }
            break;
        case 10:
            if (FRISBEE_ROUND_FIELD(i32, dog_x) - 0x600000 >=
                FRISBEE_ROUND_FIELD(i32, throw_distance))
            {
                FRISBEE_ROUND_FIELD(i32, dog_speed) = 0x8000;
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 30;
                if ((FRISBEE_ROUND_FIELD(i32, throw_distance) >> 16) < 20)
                {
                    FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 15;
                }
                FRISBEE_ROUND_FIELD(i16, dog_movement_flags) = 0;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x33F);
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 11;
            }
            else
            {
                if ((++FRISBEE_ROUND_FIELD(i32, dog_action_timer) & 0x3F) == 0 && (rand() & 1))
                {
                    reinterpret_cast<HardwareMusicPlayerSlot *>(state_bytes + offsetof(FrisbeeCore, music_player_2))->Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case 11:
            FRISBEE_ROUND_FIELD(i32, dog_x) +=
                FRISBEE_ROUND_FIELD(i32, dog_speed);
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x347);
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 12;
            }
            break;
        case 12:
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), ANIMATION_FARM_DOG_IDLE);
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 13;
            }
            break;
        case 13:
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 0;
                if (FRISBEE_ROUND_FIELD(i16, disc_phase) == 0)
                {
                    round_finished = 1;
                }
            }
            break;
        case 14:
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_3F8, visible) = 0;
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 30;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), ANIMATION_FARM_DOG_IDLE);
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 15;
            }
            break;
        case 15:
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 60;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), 0x344);
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 16;
            }
            break;
        case 16:
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                if ((rand() >> 4) & 1)
                {
                    // Keep the two DMA pointers in their original stack slots through the icon load.
                    IndexedResourcePaletteRange * palette_range;
                    IndexedResourceTileRange * tile_range;
                    DmaTransferDescriptor * descriptor;
                    i32 ticket = (rand() >> 4) % 100;
                    i32 reward_index = ARRAY_COUNT(gAnimalFestivalRewardArticleIds) - 1;
                    i32 weight_index = 0;
                    u8 const * weights = gAnimalFestivalRewardChanceWeights;
                    Article * article = reinterpret_cast<Article *>(article_storage);
                    IndexedResourceResult * resolved_entries = reinterpret_cast<IndexedResourceResult *>(
                        state_bytes + offsetof(FrisbeeCore, sprite_430) + offsetof(IndexedResourceHandle, resolved_resource));
                    // Form the palette range address before the resource group call.
                    do
                    {
                        palette_range = &reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->palettes;
                    } while (0);
                    descriptor = &transfer;
                    tile_range = &reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->tiles;
                    if (ticket < weights[weight_index])
                    {
                        reward_index = weight_index;
                    }
                    else
                    {
                        // Keep the initial weight check separate from the repeat path.
                    subtract_reward_weight:
                        ticket -= gAnimalFestivalRewardChanceWeights[weight_index];
                        weight_index++;
                        if (weight_index < static_cast<i32>(ARRAY_COUNT(gAnimalFestivalRewardChanceWeights)))
                        {
                            if (ticket >= gAnimalFestivalRewardChanceWeights[weight_index])
                            {
                                goto subtract_reward_weight;
                            }
                            reward_index = weight_index;
                        }
                    }
                    i32 article_id = gAnimalFestivalRewardArticleIds[reward_index];
                    (*reinterpret_cast<i16 *>(state_bytes + offsetof(FrisbeeCore, text_variables) + offsetof(FrisbeeTextVariables, article_id))) = article_id;
                    reinterpret_cast<Rucksack *>(
                        *reinterpret_cast<u8 **>(state_bytes + offsetof(FrisbeeCore, save)) + offsetof(GameStateSaveImage, farmer) + offsetof(Farmer, rucksack))
                        ->AddAmountOfArticle(article_id, 1);
                    u8 * reward_handle = state_bytes + offsetof(FrisbeeCore, sprite_430);
                    ConstructFrisbeeRewardArticle(article, article_id);
                    ResolveIndexedResourceHandle(reinterpret_cast<IndexedResourceHandle *>(reward_handle), article->GetIconId());
                    void ** provider = *reinterpret_cast<void ***>(reward_handle);
                    FrisbeeRewardGroupEntry const * const vtable = reinterpret_cast<FrisbeeRewardGroupEntry const *>(*provider);
                    // Read the vtable before computing the resource group index.
                    asm("" : : "l"(vtable));
                    ReadFrisbeeRewardGroup(
                        reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage), provider,
                        (*resolved_entries)[*reinterpret_cast<u16 *>(
                            reward_handle + offsetof(IndexedResourceHandle, current_entry_index))].group_index,
                        &vtable[4]);
                    HardwareDmaQueue * palette_queue = GetHardwareDmaQueue(reinterpret_cast<HardwareCoreState * const *>(state_bytes));
                    void const * source = reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->palettes.data;
                    i32 slot_index = ReadFrisbeeUpdatePaletteIndex(state_bytes + offsetof(FrisbeeCore, palette_4F8));
                    u16 byte_count = reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->palettes.data != 0 ? palette_range->byte_count : 0;
                    {
                        HardwareDmaQueue * active_queue;
                        i32 destination_address;
                        // Keep the queue pointer live across the descriptor setup.
                        do
                        {
                            do
                            {
                                do
                                {
                                    active_queue = palette_queue;
                                } while (0);
                            } while (0);
                        } while (0);
                        destination_address = (slot_index * TILE_SIZE_4BPP) + OBJ_PLTT;
                        transfer.SetCopy(source, reinterpret_cast<void *>(destination_address), byte_count);
                        AppendFrisbeeDmaTransfer(active_queue, descriptor);
                    }
                    HardwareDmaQueue * tile_queue = GetHardwareDmaQueue(reinterpret_cast<HardwareCoreState * const *>(state_bytes));
                    source = reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->tiles.data;
                    slot_index = ReadFrisbeeUpdateTileIndex(state_bytes + offsetof(FrisbeeCore, tiles_4F0));
                    byte_count = reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->tiles.data != 0 ? tile_range->byte_count : 0;
                    {
                        HardwareDmaQueue * active_queue;
                        i32 destination_address;
                        // Keep the queue pointer live across the descriptor setup.
                        do
                        {
                            do
                            {
                                do
                                {
                                    active_queue = tile_queue;
                                } while (0);
                            } while (0);
                        } while (0);
                        destination_address = (slot_index * TILE_SIZE_4BPP) + OBJ_VRAM0;
                        transfer.SetCopy(source, reinterpret_cast<void *>(destination_address), byte_count);
                        AppendFrisbeeDmaTransfer(active_queue, descriptor);
                    }
                    FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_430, visible) = 1;
                }
                else
                {
                    FRISBEE_ROUND_FIELD(i16, throw_outcome) = 9;
                }
                FRISBEE_ROUND_FIELD(i16, reward_icon_rise) = 0;
                FRISBEE_ROUND_FIELD(i32, dog_action_timer) = 30;
                SetFrisbeeAnimationId(&FRISBEE_ROUND_FIELD(i16, dog_animation_id), ANIMATION_FARM_DOG_IDLE);
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 17;
            }
            break;
        case 17:
            if (FRISBEE_ROUND_FIELD(i32, dog_action_timer) & 1)
            {
                FRISBEE_ROUND_FIELD(i16, reward_icon_rise)++;
            }
            if (--FRISBEE_ROUND_FIELD(i32, dog_action_timer) < 0)
            {
                FRISBEE_ROUND_FIELD(i16, dog_action_phase) = 4;
                round_finished = 1;
            }
            break;
    }
    {
        i16 dog_position = (FRISBEE_ROUND_FIELD(i32, dog_x) >> 16);
        if (dog_position - FRISBEE_ROUND_FIELD(u16, course_scroll_x) > 127)
        {
            FRISBEE_ROUND_FIELD(i16, course_scroll_x) = dog_position - 128;
        }
    }
    AdvanceFrisbeeAnimation(
        &FRISBEE_ROUND_SPRITE_FIELD(i32, sprite_200, animation_update),
        state_bytes + offsetof(FrisbeeCore, sprite_200));
    AdvanceFrisbeeAnimation(
        &FRISBEE_ROUND_SPRITE_FIELD(i32, sprite_238, animation_update),
        state_bytes + offsetof(FrisbeeCore, sprite_238));
    if (FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_318, visible) == 1)
    {
        AdvanceFrisbeeAnimation(
            &FRISBEE_ROUND_SPRITE_FIELD(i32, sprite_318, animation_update),
            state_bytes + offsetof(FrisbeeCore, sprite_318));
    }
    if (FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_350, visible) == 1)
    {
        AdvanceFrisbeeAnimation(
            &FRISBEE_ROUND_SPRITE_FIELD(i32, sprite_350, animation_update),
            state_bytes + offsetof(FrisbeeCore, sprite_350));
    }
    if (FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_388, visible) == 1)
    {
        AdvanceFrisbeeAnimation(
            &FRISBEE_ROUND_SPRITE_FIELD(i32, sprite_388, animation_update),
            state_bytes + offsetof(FrisbeeCore, sprite_388));
        if ((i8)(FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_388, animation_update) << 5) < 0)
        {
            FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_388, visible) = 0;
        }
    }
    if (FRISBEE_ROUND_SPRITE_FIELD(u8, sprite_3F8, visible) == 1)
    {
        AdvanceFrisbeeAnimation(
            &FRISBEE_ROUND_SPRITE_FIELD(i32, sprite_3F8, animation_update),
            state_bytes + offsetof(FrisbeeCore, sprite_3F8));
    }
    return round_finished;
}

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);
#undef FRISBEE_ROUND_SPRITE_FIELD
#undef FRISBEE_ROUND_FIELD

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" int rand();
extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);

extern "C" i32 SelectFrisbeeThrowResult(FrisbeeCore * core)
{
    u16 cursor_band;
    i32 result = 0;
    if (!core->contest) {
        u16 affection_band;
        if (core->dog_affection != 0)
            affection_band = __divsi3(core->dog_affection - 1, 50);
        else
            affection_band = 0;

        cursor_band = affection_band;
        u8 daily_throws = core->daily_throw_count;
        u32 throw_band = 5;
        if (daily_throws <= 5)
            throw_band = daily_throws;
        i32 refusal = gFrisbeePracticeRefusalChance[(i16)cursor_band][throw_band];
        if (refusal > __modsi3(rand(), 100)) {
            core->daily_throw_count = 5;
            return 6;
        }
    }

    if (core->power_gauge_cursor_y == 143)
        return 7;

    i32 cursor = core->power_gauge_cursor_y;
    i32 endpoint;
    do {
        endpoint = core->power_gauge_endpoint_y;
    } while (0);
    i16 success;
    if (cursor > endpoint)
        success = 100;
    else if (cursor > endpoint - 8)
        do {
            success = 70;
        } while (0);
    else {
        i32 short_cutoff = endpoint - 16;
        do {
            success = 0;
        } while (0);
        if (cursor > short_cutoff)
            success = 30;
    }

    cursor_band = (core->power_gauge_cursor_y - 48) / 8;
    u16 skill_band;
    if (core->dog_gauge_limit != 0)
        skill_band = __divsi3(core->dog_gauge_limit - 1, 25) + 1;
    else
        skill_band = 0;

    if (success > __modsi3(rand(), 100)) {
        switch (gFrisbeeThrowPassedRollOutcomes[(i16)cursor_band][(i16)skill_band]) {
        case 1:
            result = 1;
            break;
        case 2:
            result = 2;
            break;
        case 3: {
            i32 roll = __modsi3(rand(), 100);
            result = 2;
            if (roll < 70)
                result = 1;
            break;
        }
        }

        if (!core->contest && core->save->farmer.rucksack.GetFirstFreeItemSlot() != (u32)-1 &&
            core->throw_distance >= 300 && core->dog_gauge_limit > 100 && __modsi3(rand(), 100) < 5)
            result = 8;
    } else {
        switch (gFrisbeeThrowFailedRollOutcomes[(i16)cursor_band][(i16)skill_band]) {
        case 1:
            result = 3;
            break;
        case 2:
            result = 5;
            break;
        case 3: {
            i32 roll = __modsi3(rand(), 100);
            result = 4;
            if (roll < 70)
                result = 3;
            break;
        }
        }
    }
    return result;
}


extern "C" void LoadFrisbeeBackground(FrisbeeCore * core)
{
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[29], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    Unpack(gFrisbeeBackgroundTilemap, core->background_tilemap);
    CopyHardwareDma3(core->background_tilemap, BG_SCREEN_BLOCKS[28], sizeof(core->background_tilemap));
    CopyHardwareDma3(core->background_tilemap, BG_SCREEN_BLOCKS[29], 0xC0);
    Unpack(gFrisbeeOverlayTilemap, core->background_tilemap);
    Unpack(gFrisbeeOverlayTopTilemap, core->background_tilemap);
    Unpack(gBeachBackgroundTiles, BG_CHAR_BLOCKS[0]);
    // Retail copies all BG banks, including 352 bytes beyond this palette.
    CopyHardwareDma3(gFrisbeeBackgroundPalettes, BG_PLTT_BANKS[0], BG_PLTT_SIZE);
    Unpack(gFrisbeeBackgroundAnimationTiles, core->background_animation_tiles);
    HardwareCoreState * const * context = &core->state;
    GetHardwareDisplayState(context)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(context)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(28));
    GetHardwareDisplayState(context)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));
    GetHardwareDisplayState(context)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(context)->SetHorizontalOffset(1, 0);
    GetHardwareDisplayState(context)->SetVerticalOffset(1, 0);
    GetHardwareDisplayState(context)->SetHorizontalOffset(2, 0);
    GetHardwareDisplayState(context)->SetVerticalOffset(2, 0);
    GetHardwareDisplayState(context)->SetHorizontalOffset(3, 0);
    GetHardwareDisplayState(context)->SetVerticalOffset(3, 0);
}


void FrisbeeCore::UpdatePowerGauge(i32 power)
{
    i32 row = 17;
    while (power > 0) {
        background_tilemap[row][2] = 0x3046;
        background_tilemap[row][3] = 0x3047;
        power -= 25;
        --row;
    }
    power_gauge_endpoint_y = row * 8 + 8;
    background_tilemap[row][2] = 0x304A;
    background_tilemap[row][3] = 0x304B;
    --row;
    background_tilemap[row][2] = 0x3048;
    background_tilemap[row][3] = 0x3049;
    --row;
    for (; row > 5; --row) {
        background_tilemap[row][2] = 0x3044;
        background_tilemap[row][3] = 0x3045;
    }
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&this->state), background_tilemap,
        BG_SCREEN_BLOCKS[30], sizeof(background_tilemap));
}

asm_unified(
    "    .align 2, 0\n"
    "    .global InitializeFrisbeeInterfaceResources\n"
    "    .thumb_func\n"
    "    InitializeFrisbeeInterfaceResources:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x64\n"
    "    adds r7, r0, #0\n"
    "    mov r1, sp\n"
    "    movs r0, #0\n"
    "    str r0, [sp]\n"
    "    strh r0, [r1, #4]\n"
    "    add r1, sp, #8\n"
    "    str r0, [sp, #8]\n"
    "    strh r0, [r1, #4]\n"
    "    add r5, sp, #0x10\n"
    "    str r0, [sp, #0x10]\n"
    "    strh r0, [r5, #4]\n"
    "    add r1, sp, #0x18\n"
    "    str r0, [sp, #0x18]\n"
    "    strh r0, [r1, #4]\n"
    "    movs r2, #0x8e\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    movs r4, #0x8f\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x20\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    add r4, sp, #0x20\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r4, #0\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    ldr r3, [sp, #0x10]\n"
    "    mov r8, r3\n"
    "    movs r6, #0x8e\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r1, .Lraw_code_0803EE94_6845_0\n"
    "    mov sb, r1\n"
    "    adds r1, r0, r1\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_08055080\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0x14]\n"
    "    .Lauto_08055080:\n"
    "    mov r0, r8\n"
    "    bl CopyHardwareDma3\n"
    "    movs r4, #0x9c\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    movs r5, #0x9d\n"
    "    lsls r5, r5, #2\n"
    "    adds r4, r7, r5\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sl\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sl\n"
    "    mov r1, sl\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    mov r0, sl\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r5}\n"
    "    stm r1!, {r3, r5}\n"
    "    ldr r5, [sp, #0x10]\n"
    "    movs r6, #0x90\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    mov r2, sb\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    str r4, [sp, #0x60]\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080550E4\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0x14]\n"
    "    .Lauto_080550E4:\n"
    "    adds r0, r5, #0\n"
    "    bl CopyHardwareDma3\n"
    "    movs r6, #0\n"
    "    movs r5, #0\n"
    "    movs r4, #0xab\n"
    "    lsls r4, r4, #2\n"
    "    adds r4, r7, r4\n"
    "    str r4, [sp, #0x48]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x80\n"
    "    str r0, [sp, #0x54]\n"
    "    movs r1, #0xb9\n"
    "    lsls r1, r1, #2\n"
    "    adds r1, r7, r1\n"
    "    str r1, [sp, #0x4c]\n"
    "    movs r2, #0xc7\n"
    "    lsls r2, r2, #2\n"
    "    adds r2, r7, r2\n"
    "    str r2, [sp, #0x50]\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r3, r7, r3\n"
    "    str r3, [sp, #0x58]\n"
    "    movs r4, #0x9c\n"
    "    lsls r4, r4, #2\n"
    "    adds r4, r4, r7\n"
    "    mov r8, r4\n"
    "    mov sb, sl\n"
    "    .Lauto_0805511E:\n"
    "    mov r0, r8\n"
    "    adds r1, r5, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    mov r0, r8\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x60]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x20\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    lsls r1, r5, #2\n"
    "    ldr r4, .Lraw_code_0803EE94_6845_4\n"
    "    adds r0, r7, r4\n"
    "    adds r0, r0, r1\n"
    "    str r6, [r0]\n"
    "    ldr r4, [sp, #8]\n"
    "    movs r1, #0x8f\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r0, r0, r6\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6845_8\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_08055186\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0xc]\n"
    "    .Lauto_08055186:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r1, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_08055198\n"
    "    mov r4, sp\n"
    "    ldrh r1, [r4, #0xc]\n"
    "    .Lauto_08055198:\n"
    "    lsrs r0, r1, #5\n"
    "    adds r6, r6, r0\n"
    "    adds r5, #1\n"
    "    cmp r5, #(" STRINGIFY(FRISBEE_INTERFACE_GROUP_COUNT - 1) ")\n"
    "    ble .Lauto_0805511E\n"
    "    movs r5, #0xaa\n"
    "    lsls r5, r5, #2\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r6, [sp, #0x48]\n"
    "    ldr r0, [r6]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sb\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sl\n"
    "    mov r1, sl\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    mov r0, sl\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    movs r5, #0x92\n"
    "    lsls r5, r5, #3\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r6, .Lraw_code_0803EE94_6845_0\n"
    "    adds r1, r0, r6\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080551FA\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x14]\n"
    "    .Lauto_080551FA:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    movs r6, #0\n"
    "    movs r5, #0\n"
    "    mov sb, sl\n"
    "    mov r1, sp\n"
    "    adds r1, #8\n"
    "    str r1, [sp, #0x40]\n"
    "    movs r2, #0x91\n"
    "    lsls r2, r2, #3\n"
    "    adds r2, r2, r7\n"
    "    mov r8, r2\n"
    "    .Lauto_08055214:\n"
    "    mov r0, sb\n"
    "    ldr r1, [sp, #0x54]\n"
    "    adds r2, r5, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    mov r1, sp\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #8]\n"
    "    mov r0, r8\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r0, r0, r6\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6845_8\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_0805524C\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0xc]\n"
    "    .Lauto_0805524C:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r1, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_0805525E\n"
    "    ldr r4, [sp, #0x40]\n"
    "    ldrh r1, [r4, #4]\n"
    "    .Lauto_0805525E:\n"
    "    lsrs r0, r1, #5\n"
    "    adds r6, r6, r0\n"
    "    adds r5, #1\n"
    "    cmp r5, #2\n"
    "    ble .Lauto_08055214\n"
    "    movs r5, #0xb8\n"
    "    lsls r5, r5, #2\n"
    "    adds r6, r7, r5\n"
    "    ldr r1, .Lraw_code_0803EE94_6845_12\n"
    "    adds r0, r6, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r6]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r6, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x4c]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sb\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r4, sl\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r4, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r5}\n"
    "    stm r1!, {r2, r5}\n"
    "    mov r3, sp\n"
    "    adds r3, #0x10\n"
    "    str r3, [sp, #0x44]\n"
    "    ldr r5, [sp, #0x10]\n"
    "    movs r1, #0x96\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6845_0\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080552D0\n"
    "    ldr r3, [sp, #0x44]\n"
    "    ldrh r2, [r3, #4]\n"
    "    .Lauto_080552D0:\n"
    "    adds r0, r5, #0\n"
    "    bl CopyHardwareDma3\n"
    "    add r5, sp, #8\n"
    "    mov sb, r5\n"
    "    ldr r0, [sp, #8]\n"
    "    mov r8, r0\n"
    "    movs r1, #0x95\n"
    "    lsls r1, r1, #3\n"
    "    adds r5, r7, r1\n"
    "    ldr r1, [r5, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6845_8\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080552FE\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    "    .Lauto_080552FE:\n"
    "    mov r0, r8\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r1, .Lraw_code_0803EE94_6846_0\n"
    "    adds r0, r6, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r6]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r6, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r6, [sp, #0x4c]\n"
    "    ldr r0, [r6]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r4, #0\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r6, [sp, #8]\n"
    "    ldr r1, [r5, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r5, .Lraw_code_0803EE94_6846_4\n"
    "    adds r1, r0, r5\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_0805535A\n"
    "    mov r0, sb\n"
    "    ldrh r2, [r0, #4]\n"
    "    .Lauto_0805535A:\n"
    "    adds r0, r6, #0\n"
    "    bl CopyHardwareDma3\n"
    "    movs r1, #0xc6\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r5, [sp, #0x50]\n"
    "    ldr r0, [r5]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r4, #0\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r5}\n"
    "    stm r1!, {r3, r5}\n"
    "    ldr r5, [sp, #0x10]\n"
    "    movs r6, #0x98\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6845_0\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080553B8\n"
    "    ldr r3, [sp, #0x44]\n"
    "    ldrh r2, [r3, #4]\n"
    "    .Lauto_080553B8:\n"
    "    adds r0, r5, #0\n"
    "    bl CopyHardwareDma3\n"
    "    movs r5, #0xd3\n"
    "    lsls r5, r5, #2\n"
    "    adds r0, r7, r5\n"
    "    movs r6, #0\n"
    "    strb r6, [r0]\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r5, [sp, #0x58]\n"
    "    ldr r0, [r5]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r4, #0\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r4, r5}\n"
    "    stm r1!, {r4, r5}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    movs r1, #0x9b\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6845_0\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    b .Lauto_08055434\n"
    ".Lraw_code_0803EE94_6845_0: .word 0x05000200\n"
    ".Lraw_code_0803EE94_6845_4: .word 0x00002334\n"
    ".Lraw_code_0803EE94_6845_8: .word 0x06010000\n"
    ".Lraw_code_0803EE94_6845_12: .word 0x0000091A\n"
    ".Lraw_code_0803EE94_6846_0: .word 0x0000091B\n"
    ".Lraw_code_0803EE94_6846_4: .word 0x06010040\n"
    "    .Lauto_08055434:\n"
    "    beq .Lauto_0805543A\n"
    "    ldr r3, [sp, #0x44]\n"
    "    ldrh r2, [r3, #4]\n"
    "    .Lauto_0805543A:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .Lraw_code_0803EE94_6970_0\n"
    "    adds r0, r7, r4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .Lauto_0805544C\n"
    "    b .Lauto_08055578\n"
    "    .Lauto_0805544C:\n"
    "    movs r5, #0\n"
    "    mov sb, r5\n"
    "    movs r6, #0xf1\n"
    "    lsls r6, r6, #2\n"
    "    adds r6, r7, r6\n"
    "    str r6, [sp, #0x5c]\n"
    "    movs r0, #0xf0\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r0, r7\n"
    "    mov r8, r0\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #3\n"
    "    adds r5, r7, r1\n"
    "    movs r2, #0xa1\n"
    "    lsls r2, r2, #3\n"
    "    adds r6, r7, r2\n"
    "    .Lauto_0805546C:\n"
    "    ldr r1, [r5, #0xc]\n"
    "    adds r0, r6, #0\n"
    "    bl ReleaseObjPaletteHandle\n"
    "    adds r0, r6, #0\n"
    "    bl AllocateObjPaletteHandle\n"
    "    str r0, [r5, #0xc]\n"
    "    ldr r1, .Lraw_code_0803EE94_6971_0\n"
    "    mov r3, sb\n"
    "    lsls r0, r3, #1\n"
    "    adds r0, r0, r1\n"
    "    ldrh r1, [r0]\n"
    "    mov r0, r8\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    mov r4, r8\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x5c]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x20\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sl\n"
    "    mov r1, sl\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    mov r0, sl\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    ldr r1, [r5, #0xc]\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6972_0\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080554DC\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0x14]\n"
    "    .Lauto_080554DC:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, [sp, #8]\n"
    "    ldr r1, [r5, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_6972_4\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080554FE\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0xc]\n"
    "    .Lauto_080554FE:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    adds r5, #0x10\n"
    "    adds r6, #0x10\n"
    "    movs r4, #1\n"
    "    add sb, r4\n"
    "    mov r0, sb\n"
    "    cmp r0, #2\n"
    "    ble .Lauto_0805546C\n"
    "    movs r6, #0x28\n"
    "    movs r5, #0\n"
    "    mov r8, r4\n"
    "    ldr r1, .Lraw_code_0803EE94_6973_0\n"
    "    adds r4, r7, r1\n"
    ".Lraw_code_0803EE94_6959_0:\n"
    "    adds r0, r5, #0\n"
    "    mov r2, r8\n"
    "    ands r0, r2\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_08055548\n"
    "    bl rand\n"
    "    asrs r0, r0, #8\n"
    "    mov r3, r8\n"
    "    ands r0, r3\n"
    "    adds r0, #1\n"
    "    b .Lauto_08055554\n"
    ".Lraw_code_0803EE94_6970_0: .word 0x00002324\n"
    ".Lraw_code_0803EE94_6971_0: .word gFrisbeeContestantPaletteResourceIds\n"
    ".Lraw_code_0803EE94_6972_0: .word 0x05000200\n"
    ".Lraw_code_0803EE94_6972_4: .word 0x06010000\n"
    ".Lraw_code_0803EE94_6973_0: .word 0x000022E0\n"
    "    .Lauto_08055548:\n"
    "    bl rand\n"
    "    asrs r0, r0, #8\n"
    "    movs r1, #3\n"
    "    ands r0, r1\n"
    "    adds r0, #4\n"
    "    .Lauto_08055554:\n"
    "    lsls r1, r0, #1\n"
    "    adds r1, r1, r0\n"
    "    lsls r1, r1, #3\n"
    "    lsls r0, r6, #0x10\n"
    "    asrs r0, r0, #0x10\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r4]\n"
    "    ldrh r6, [r4]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #3\n"
    "    bl __modsi3\n"
    "    strh r0, [r4, #2]\n"
    "    adds r4, #4\n"
    "    adds r5, #1\n"
    "    cmp r5, #0xf\n"
    "    ble .Lraw_code_0803EE94_6959_0\n"
    "    b .Lraw_code_0803EE94_7072_0\n"
    "    .Lauto_08055578:\n"
    "    movs r5, #0x9d\n"
    "    lsls r5, r5, #3\n"
    "    adds r4, r7, r5\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjPaletteHandle\n"
    "    adds r0, r4, #0\n"
    "    bl AllocateObjPaletteHandle\n"
    "    str r0, [r4, #4]\n"
    "    movs r1, #0xfe\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    subs r5, #0xec\n"
    "    adds r0, r7, r5\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sl\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sl\n"
    "    mov r1, sl\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    mov r0, sl\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r5, [sp, #0x10]\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r4, .Lraw_code_0803EE94_7080_2\n"
    "    adds r1, r0, r4\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_080555E4\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x14]\n"
    "    .Lauto_080555E4:\n"
    "    adds r0, r5, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, [sp, #8]\n"
    "    movs r1, #0x9c\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .Lraw_code_0803EE94_7080_6\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .Lauto_0805560A\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0xc]\n"
    "    .Lauto_0805560A:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .Lraw_code_0803EE94_7080_10\n"
    "    adds r0, r7, r4\n"
    "    strb r6, [r0]\n"
    "    movs r5, #0x9f\n"
    "    lsls r5, r5, #3\n"
    "    adds r4, r7, r5\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjPaletteHandle\n"
    "    adds r0, r4, #0\n"
    "    bl AllocateObjPaletteHandle\n"
    "    str r0, [r4, #4]\n"
    "    ldr r1, .Lraw_code_0803EE94_7080_14\n"
    "    adds r0, r7, r1\n"
    "    strb r6, [r0]\n"
    ".Lraw_code_0803EE94_7072_0:\n"
    "    add sp, #0x64\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_7080_2: .word 0x05000200\n"
    ".Lraw_code_0803EE94_7080_6: .word 0x06010000\n"
    ".Lraw_code_0803EE94_7080_10: .word 0x0000042C\n"
    ".Lraw_code_0803EE94_7080_14: .word 0x00000464\n"
);

extern "C" i32 UpdateFrisbeeDrawResource(void *) asm("UpdateIndexedResourceHandle");
extern "C" void SetFrisbeeDrawAnimation(void *, i32) asm("ResolveIndexedResourceHandle");
static void DrawFrisbeePaletteMappedSprites(
    FrisbeeCore *, HardwareSpriteOamRecord const *, u32, IndexedResourceSpriteParameters const *,
    FrisbeePalettePairTiles *) asm("DrawFrisbeePaletteMappedSprites");
extern "C" void DrawFrisbeeDistanceHudAtNativeEntry(void *) asm("DrawFrisbeeDistanceInterface");
// This ABI entry preserves the copy emitted for the original virtual aggregate return.
extern "C" void * CopyFrisbeeGroupReturnSlot(void *, void const *, unsigned long) asm("memcpy");
// The result of a resource lookup is copied out before this slot is reused for DMA.
struct FrisbeeDrawWorkspace
{
    u8 storage[sizeof(IndexedResourceGroupResult)];
} ALIGN(4);
extern "C" void ReadFrisbeeArchiveGroup(FrisbeeDrawWorkspace *, void *, i32) asm("GetGroupData__C22IndexedResourceArchiveUi");
static inline DmaTransferDescriptor * SetFrisbeeDrawTransfer(DmaTransferDescriptor * transfer, void * source, i32 destination, i32 byte_count)
{
    transfer->SetCopy(source, reinterpret_cast<void *>(destination), byte_count);
    return transfer;
}
static inline void QueueFrisbeeDrawTransfer(
    DmaTransferDescriptor * transfer, HardwareDmaQueue * pending_queue, void * source, u32 slot_index, u32 byte_count, i32 base)
{
    HardwareDmaQueue * queue = pending_queue;
    queue->PushBack(*SetFrisbeeDrawTransfer(transfer, source, (slot_index * TILE_SIZE_4BPP) + base, byte_count));
}
static inline DmaTransferDescriptor * SetFrisbeePaletteHalfTransfer(DmaTransferDescriptor * transfer, void * source, u32 slot_index, i32 base, i32 byte_count)
{
    transfer->SetCopy(source, reinterpret_cast<void *>((slot_index * TILE_SIZE_4BPP) + base), byte_count);
    return transfer;
}
static inline void QueueFrisbeePaletteHalf(
    DmaTransferDescriptor * transfer, HardwareDmaQueue * pending_queue, u8 * source, u32 offset, u32 slot_index, u32 byte_count, i32 base)
{
    HardwareDmaQueue * queue = pending_queue;
    queue->PushBack(*SetFrisbeePaletteHalfTransfer(transfer, source + offset, slot_index, base, byte_count));
}
typedef void (*FrisbeeGroupEntry)(FrisbeeDrawWorkspace *, void *, u16);
extern "C" void ReadFrisbeeGroupThroughVTable(FrisbeeDrawWorkspace *, void *, u16, FrisbeeGroupEntry) asm("_call_via_r3");
// Form the return slot before fetching the virtual entry, preserving the native call sequence.
static inline void CallFrisbeeGroupEntry(FrisbeeDrawWorkspace * workspace, void * provider, u16 entry_offset, FrisbeeGroupEntry * target)
{
    register FrisbeeDrawWorkspace * destination asm("r0") = workspace;
    register FrisbeeGroupEntry entry asm("r3");
    asm("ldr %0, %2" : "=l"(entry) : "l"(destination), "m"(*target));
    ReadFrisbeeGroupThroughVTable(destination, provider, entry_offset, entry);
}
static inline void ReadFrisbeeSpriteGroupInto(FrisbeeDrawWorkspace * workspace, u8 * draw_storage, u8 * resource_storage, u32 entry_offset)
{
    void * provider = *(void **)resource_storage;
    u8 * vtable = *(u8 **)provider;
    u32 entry_index = *reinterpret_cast<u16 *>(resource_storage + offsetof(IndexedResourceHandle, current_entry_index));
    u8 ** entries = (u8 **)(draw_storage + entry_offset);
    u32 byte_offset = entry_index * sizeof(IndexedResourceEntry);
    CallFrisbeeGroupEntry(workspace, provider, *(u16 *)(*entries + byte_offset), (FrisbeeGroupEntry *)(vtable + 4 * sizeof(FrisbeeGroupEntry)));
}
static inline u32 ReadFrisbeeSpriteGroupIndex(u8 * draw_storage, u8 * resource_storage, u32 entry_offset)
{
    u32 entry_index = *reinterpret_cast<u16 *>(resource_storage + offsetof(IndexedResourceHandle, current_entry_index));
    u8 ** entries = (u8 **)(draw_storage + entry_offset);
    u32 byte_offset = entry_index * sizeof(IndexedResourceEntry);
    return *(u16 *)(*entries + byte_offset);
}
static inline u8 * FrisbeeSpriteStorage(u8 * draw_storage, u32 entry_offset)
{
    return draw_storage + entry_offset;
}
static inline i32 FrisbeePaletteIndex(u8 * resource_storage)
{
    return GetObjPaletteBank(
        reinterpret_cast<ObjPaletteCollectionEntry *>(resource_storage),
        *reinterpret_cast<u32 *>(resource_storage + offsetof(ObjPaletteCollectionEntry, handle)));
}
static inline i32 FrisbeeTileIndex(u8 * resource_storage)
{
    return GetObjTileIndex(
        reinterpret_cast<ObjTileCollectionEntry *>(resource_storage), *reinterpret_cast<u32 *>(resource_storage + offsetof(ObjTileCollectionEntry, handle)));
}
static inline IndexedResourceGroupResult const & FrisbeeReturnedGroup(FrisbeeDrawWorkspace const & workspace)
{
    return *reinterpret_cast<IndexedResourceGroupResult const *>(workspace.storage);
}

static inline HardwareCoreState * const * FrisbeeDrawStateSlot(u8 * draw_storage)
{
    // The native hardware accessors take the state pointer at the start of the context.
    return reinterpret_cast<HardwareCoreState * const *>(draw_storage);
}

static inline void DrawFrisbeeSpriteGroup(u8 * draw_storage, IndexedResourceGroupResult const & group, IndexedResourceSpriteParameters const & parameters)
{
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(FrisbeeDrawStateSlot(draw_storage));
    HardwareSpriteOamRecord * sprites = group.sprites.Data();
    u32 count = sprites ? group.sprites.count : 0;
    DrawIndexedResourceSprites(buffer, sprites, count, &parameters);
}
enum FrisbeeRoundBanner
{
    FRISBEE_ROUND_BANNER_NONE,
    FRISBEE_ROUND_BANNER_START,
    FRISBEE_ROUND_BANNER_MISS,
    FRISBEE_ROUND_BANNER_GOOD
};

extern "C" void DrawFrisbeeRound(FrisbeeCore * core)
{
    u8 * draw_storage = reinterpret_cast<u8 *>(core);
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group;
    FrisbeeDrawWorkspace workspace;
    u8 * tile_storage;
    if ((core->pause_flags & 3) == 3)
    {
        ReadFrisbeeArchiveGroup(&workspace, draw_storage + offsetof(FrisbeeCore, pause_banner_archive), 0);
        group = FrisbeeReturnedGroup(workspace);
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
            void * source_data = group.tiles.data;
            u32 slot_index = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_498));
            QueueFrisbeeDrawTransfer(
                reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
            void * source_data = group.palettes.data;
            u32 slot_index = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4A0));
            QueueFrisbeeDrawTransfer(
                reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.palettes.GetByteCount(), OBJ_PLTT);
        }
        parameters.x = 64;
        parameters.y = 64;
        parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4A0));
        parameters.tile_offset = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_498));
        parameters.priority = 2;
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
    }
    i32 banner = (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, round_banner)));
    if (banner != FRISBEE_ROUND_BANNER_NONE)
    {
        switch (banner)
        {
            case FRISBEE_ROUND_BANNER_START:
                ReadFrisbeeArchiveGroup(&workspace, draw_storage + (offsetof(FrisbeeCore, start_banner_archive)), 0);
                group = FrisbeeReturnedGroup(workspace);
                if ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, loaded_round_banner))) != FRISBEE_ROUND_BANNER_START)
                {
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                        void * source_data = group.tiles.data;
                        u32 slot_index = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_498));
                        QueueFrisbeeDrawTransfer(
                            reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(),
                            OBJ_VRAM0);
                    }
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                        void * source_data = group.palettes.data;
                        u32 slot_index = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4A0));
                        QueueFrisbeeDrawTransfer(
                            reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.palettes.GetByteCount(),
                            OBJ_PLTT);
                    }
                    (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, loaded_round_banner))) = FRISBEE_ROUND_BANNER_START;
                }
                break;
            case FRISBEE_ROUND_BANNER_MISS:
                ReadFrisbeeArchiveGroup(&workspace, draw_storage + (offsetof(FrisbeeCore, miss_banner_archive)), 0);
                group = FrisbeeReturnedGroup(workspace);
                if ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, loaded_round_banner))) != FRISBEE_ROUND_BANNER_MISS)
                {
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                        void * source_data = group.tiles.data;
                        u32 slot_index = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_498));
                        QueueFrisbeeDrawTransfer(
                            reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(),
                            OBJ_VRAM0);
                    }
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                        void * source_data = group.palettes.data;
                        u32 slot_index = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4A0));
                        QueueFrisbeeDrawTransfer(
                            reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.palettes.GetByteCount(),
                            OBJ_PLTT);
                    }
                    (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, loaded_round_banner))) = FRISBEE_ROUND_BANNER_MISS;
                }
                break;
            case FRISBEE_ROUND_BANNER_GOOD:
                ReadFrisbeeArchiveGroup(&workspace, draw_storage + (offsetof(FrisbeeCore, good_banner_archive)), 0);
                group = FrisbeeReturnedGroup(workspace);
                if ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, loaded_round_banner))) != FRISBEE_ROUND_BANNER_GOOD)
                {
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                        void * source_data = group.tiles.data;
                        u32 slot_index = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_498));
                        QueueFrisbeeDrawTransfer(
                            reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(),
                            OBJ_VRAM0);
                    }
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                        void * source_data = group.palettes.data;
                        u32 slot_index = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4A0));
                        QueueFrisbeeDrawTransfer(
                            reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.palettes.GetByteCount(),
                            OBJ_PLTT);
                    }
                    (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, loaded_round_banner))) = FRISBEE_ROUND_BANNER_GOOD;
                }
                break;
        }
        parameters.x = 64;
        parameters.y = 64;
        parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4A0));
        parameters.tile_offset = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_498));
        parameters.priority = 2;
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
    }
    DrawFrisbeeDistanceHudAtNativeEntry(draw_storage);
    {
        u32 * animation_status = (u32 *)(draw_storage + (offsetof(FrisbeeCore, sprite_2A8) + offsetof(FrisbeeSpriteState, animation_update)));
        u8 * resource_storage = draw_storage + offsetof(FrisbeeCore, sprite_2A8);
        *animation_status = UpdateFrisbeeDrawResource(resource_storage);
        ReadFrisbeeSpriteGroupInto(
            &workspace, draw_storage, resource_storage, (offsetof(FrisbeeCore, sprite_2A8) + offsetof(IndexedResourceHandle, resolved_resource)));
        CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
        group = FrisbeeReturnedGroup(workspace);
        parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_2A8) + offsetof(FrisbeeSpriteState, parameters)));
        parameters.x = 24;
        parameters.y = (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, power_gauge_cursor_y)));
        parameters.priority = 2;
        parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_490));
        parameters.tile_offset = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_488)) +
            ReadFrisbeeSpriteGroupIndex(
                draw_storage, resource_storage, (offsetof(FrisbeeCore, sprite_2A8) + offsetof(IndexedResourceHandle, resolved_resource))) *
                2;
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
    }
    if ((*(u8 *)(draw_storage + (offsetof(FrisbeeCore, contest)))) == 1)
    {
        {
            i32 marker_index;
            for (marker_index = 0; marker_index < 16; marker_index++)
            {
                FrisbeeContestMarker const * marker =
                    reinterpret_cast<FrisbeeContestMarker const *>(draw_storage + offsetof(FrisbeeCore, contest_markers)) + marker_index;
                SetFrisbeeDrawAnimation(
                    FrisbeeSpriteStorage(draw_storage, offsetof(FrisbeeCore, sprite_3C0)), gFrisbeeContestantPaletteResourceIds[marker->kind]);
                ReadFrisbeeSpriteGroupInto(
                    &workspace, draw_storage, FrisbeeSpriteStorage(draw_storage, offsetof(FrisbeeCore, sprite_3C0)),
                    (offsetof(FrisbeeCore, sprite_3C0) + offsetof(IndexedResourceHandle, resolved_resource)));
                CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
                group = FrisbeeReturnedGroup(workspace);
                parameters =
                    *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_3C0) + offsetof(FrisbeeSpriteState, parameters)));
                parameters.x = marker->position - (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
                if ((u16)(parameters.x + 24) <= 272)
                {
                    parameters.y = 144;
                    parameters.priority = 2;
                    parameters.tile_offset = FrisbeeTileIndex(draw_storage + marker->kind * sizeof(FrisbeeSpriteTiles) + offsetof(FrisbeeCore, sprite_tiles));
                    parameters.palette_offset = FrisbeePaletteIndex(
                        draw_storage + marker->kind * sizeof(FrisbeeSpriteTiles) +
                        (offsetof(FrisbeeCore, sprite_tiles) + offsetof(FrisbeeSpriteTiles, palette)));
                    parameters.mosaic = 1;
                    DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
                    SetFrisbeeDrawAnimation(draw_storage + offsetof(FrisbeeCore, sprite_2E0), ANIMATION_ID_2331);
                    ReadFrisbeeSpriteGroupInto(
                        &workspace, draw_storage, draw_storage + offsetof(FrisbeeCore, sprite_2E0),
                        (offsetof(FrisbeeCore, sprite_2E0) + offsetof(IndexedResourceHandle, resolved_resource)));
                    CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
                    group = FrisbeeReturnedGroup(workspace);
                    parameters =
                        *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_2E0) + offsetof(FrisbeeSpriteState, parameters)));
                    parameters.x = marker->position - (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
                    parameters.y = 144;
                    parameters.priority = 2;
                    parameters.tile_offset = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_4A8)) + 2;
                    parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4B0));
                    parameters.mosaic = 1;
                    DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
                }
            }
        }
    }
    if ((*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x))) <= 255)
    {
        ReadFrisbeeSpriteGroupInto(
            &workspace, draw_storage, draw_storage + offsetof(FrisbeeCore, sprite_200),
            (offsetof(FrisbeeCore, sprite_200) + offsetof(IndexedResourceHandle, resolved_resource)));
        CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
        group = FrisbeeReturnedGroup(workspace);
        parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_200) + offsetof(FrisbeeSpriteState, parameters)));
        parameters.x = 64 - (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
        parameters.y = 80;
        parameters.priority = 2;
        tile_storage = draw_storage + offsetof(FrisbeeCore, palette_pair_tiles);
        parameters.tile_offset = FrisbeeTileIndex(tile_storage);
        parameters.palette_offset =
            FrisbeePaletteIndex(draw_storage + (offsetof(FrisbeeCore, palette_pair_tiles) + offsetof(FrisbeePalettePairTiles, palettes)));
        parameters.mosaic = 1;
        if ((static_cast<u32>(*reinterpret_cast<u8 *>(draw_storage + ((offsetof(FrisbeeCore, sprite_200) + offsetof(FrisbeeSpriteState, animation_update)))))
             << 30) >>
            31)
        {
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                void * source_data = group.tiles.data;
                u32 slot_index = FrisbeeTileIndex(tile_storage);
                QueueFrisbeeDrawTransfer(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
            }
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                void * source_data = group.palettes.data;
                u32 slot_index = FrisbeePaletteIndex(draw_storage + (offsetof(FrisbeeCore, palette_pair_tiles) + offsetof(FrisbeePalettePairTiles, palettes)));
                QueueFrisbeeDrawTransfer(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.palettes.GetByteCount() >> 1, OBJ_PLTT);
            }
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                u8 * palette_source;
                u32 h;
                u32 slot_index;
                palette_source = (u8 *)group.palettes.GetData();
                h = group.palettes.GetByteCount() >> 1;
                slot_index = FrisbeePaletteIndex(
                    draw_storage + (offsetof(FrisbeeCore, palette_pair_tiles) + offsetof(FrisbeePalettePairTiles, palettes) + sizeof(FrisbeePaletteSlot)));
                QueueFrisbeePaletteHalf(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, palette_source, h, slot_index, group.palettes.GetByteCount() >> 1,
                    OBJ_PLTT);
            }
        }
        {
            void * archive_sprites = group.sprites.data;
            void * sprites = archive_sprites;
            u32 sprite_count = 0;
            if (sprites)
                sprite_count = group.sprites.count;
            DrawFrisbeePaletteMappedSprites(
                reinterpret_cast<FrisbeeCore *>(draw_storage), reinterpret_cast<HardwareSpriteOamRecord const *>(sprites), sprite_count, &parameters,
                reinterpret_cast<FrisbeePalettePairTiles *>(draw_storage + offsetof(FrisbeeCore, palette_pair_tiles)));
        }
    }
    {
        u32 visible = (*(u8 *)(draw_storage + ((offsetof(FrisbeeCore, sprite_350) + offsetof(FrisbeeSpriteState, visible)))));
        if (visible == 1)
        {
            ReadFrisbeeSpriteGroupInto(&workspace, draw_storage, draw_storage + (offsetof(FrisbeeCore, sprite_350)), (offsetof(FrisbeeCore, sprite_350)) + 4);
            CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
            group = FrisbeeReturnedGroup(workspace);
            parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_350)) + offsetof(FrisbeeSpriteState, parameters));
            parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_x))) >> 16) -
                (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
            parameters.y = (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_y))) >> 16;
            parameters.priority = 2;
            tile_storage = draw_storage + (offsetof(FrisbeeCore, tiles_4C8));
            parameters.tile_offset = FrisbeeTileIndex(tile_storage);
            parameters.palette_offset = FrisbeePaletteIndex(draw_storage + (offsetof(FrisbeeCore, palette_4D8)));
            parameters.mosaic = 1;
            if ((static_cast<u32>(
                     *reinterpret_cast<u8 *>(draw_storage + ((offsetof(FrisbeeCore, sprite_350) + offsetof(FrisbeeSpriteState, animation_update)))))
                 << 30) >>
                31)
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                void * source_data = group.tiles.data;
                u32 slot_index = FrisbeeTileIndex(tile_storage);
                QueueFrisbeeDrawTransfer(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
            }
            DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
        }
    }
    ReadFrisbeeSpriteGroupInto(
        &workspace, draw_storage, draw_storage + offsetof(FrisbeeCore, sprite_238),
        (offsetof(FrisbeeCore, sprite_238) + offsetof(IndexedResourceHandle, resolved_resource)));
    CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
    group = FrisbeeReturnedGroup(workspace);
    parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_238) + offsetof(FrisbeeSpriteState, parameters)));
    parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_x))) >> 16) -
        (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
    parameters.y = (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_y))) >> 16;
    parameters.priority = 2;
    tile_storage = draw_storage + offsetof(FrisbeeCore, tiles_468);
    parameters.tile_offset = FrisbeeTileIndex(tile_storage);
    parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_470));
    parameters.mosaic = 1;
    if ((static_cast<u32>(*reinterpret_cast<u8 *>(draw_storage + ((offsetof(FrisbeeCore, sprite_238) + offsetof(FrisbeeSpriteState, animation_update)))))
         << 30) >>
        31)
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
        void * source_data = group.tiles.data;
        u32 slot_index = FrisbeeTileIndex(tile_storage);
        QueueFrisbeeDrawTransfer(
            reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
    }
    DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
    {
        u32 visible = (*(u8 *)(draw_storage + ((offsetof(FrisbeeCore, sprite_3F8) + offsetof(FrisbeeSpriteState, visible)))));
        if (visible == 1)
        {
            ReadFrisbeeSpriteGroupInto(&workspace, draw_storage, draw_storage + (offsetof(FrisbeeCore, sprite_3F8)), (offsetof(FrisbeeCore, sprite_3F8)) + 4);
            CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
            group = FrisbeeReturnedGroup(workspace);
            parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_3F8)) + offsetof(FrisbeeSpriteState, parameters));
            parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_x))) >> 16) -
                (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x))) - 8;
            parameters.y = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_y))) >> 16) - 24;
            parameters.priority = 2;
            tile_storage = draw_storage + (offsetof(FrisbeeCore, tiles_4E0));
            parameters.tile_offset = FrisbeeTileIndex(tile_storage);
            parameters.palette_offset = FrisbeePaletteIndex(draw_storage + (offsetof(FrisbeeCore, palette_4E8)));
            parameters.mosaic = 1;
            if ((static_cast<u32>(
                     *reinterpret_cast<u8 *>(draw_storage + ((offsetof(FrisbeeCore, sprite_3F8) + offsetof(FrisbeeSpriteState, animation_update)))))
                 << 30) >>
                31)
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                void * source_data = group.tiles.data;
                u32 slot_index = FrisbeeTileIndex(tile_storage);
                QueueFrisbeeDrawTransfer(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
            }
            DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
        }
    }
    {
        u32 visible = (*(u8 *)(draw_storage + ((offsetof(FrisbeeCore, sprite_430) + offsetof(FrisbeeSpriteState, visible)))));
        if (visible == 1)
        {
            ReadFrisbeeSpriteGroupInto(&workspace, draw_storage, draw_storage + (offsetof(FrisbeeCore, sprite_430)), (offsetof(FrisbeeCore, sprite_430)) + 4);
            CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
            group = FrisbeeReturnedGroup(workspace);
            parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_430)) + offsetof(FrisbeeSpriteState, parameters));
            parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_x))) >> 16) -
                (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
            parameters.y = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_y))) >> 16) -
                ((*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, reward_icon_rise))) + 8);
            parameters.priority = 2;
            tile_storage = draw_storage + (offsetof(FrisbeeCore, tiles_4F0));
            parameters.tile_offset = FrisbeeTileIndex(tile_storage);
            parameters.palette_offset = FrisbeePaletteIndex(draw_storage + (offsetof(FrisbeeCore, palette_4F8)));
            parameters.mosaic = 1;
            if ((static_cast<u32>(
                     *reinterpret_cast<u8 *>(draw_storage + ((offsetof(FrisbeeCore, sprite_430) + offsetof(FrisbeeSpriteState, animation_update)))))
                 << 30) >>
                31)
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                void * source_data = group.tiles.data;
                u32 slot_index = FrisbeeTileIndex(tile_storage);
                QueueFrisbeeDrawTransfer(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
            }
            DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
        }
    }
    {
        u32 visible = (*(u8 *)(draw_storage + ((offsetof(FrisbeeCore, sprite_388) + offsetof(FrisbeeSpriteState, visible)))));
        if (visible == 1)
        {
            ReadFrisbeeSpriteGroupInto(&workspace, draw_storage, draw_storage + (offsetof(FrisbeeCore, sprite_388)), (offsetof(FrisbeeCore, sprite_388)) + 4);
            CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
            group = FrisbeeReturnedGroup(workspace);
            parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_388)) + offsetof(FrisbeeSpriteState, parameters));
            parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, disc_x))) >> 16) -
                (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
            parameters.y = (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, disc_y))) >> 16;
            parameters.priority = 2;
            tile_storage = draw_storage + (offsetof(FrisbeeCore, tiles_4D0));
            parameters.tile_offset = FrisbeeTileIndex(tile_storage);
            parameters.palette_offset = FrisbeePaletteIndex(draw_storage + (offsetof(FrisbeeCore, palette_4D8)));
            parameters.mosaic = 1;
            if ((static_cast<u32>(
                     *reinterpret_cast<u8 *>(draw_storage + ((offsetof(FrisbeeCore, sprite_388) + offsetof(FrisbeeSpriteState, animation_update)))))
                 << 30) >>
                31)
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                void * source_data = group.tiles.data;
                u32 slot_index = FrisbeeTileIndex(tile_storage);
                QueueFrisbeeDrawTransfer(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
            }
            DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
        }
    }
    {
        u32 visible = (*(u8 *)(draw_storage + ((offsetof(FrisbeeCore, sprite_318) + offsetof(FrisbeeSpriteState, visible)))));
        if (visible == 1)
        {
            ReadFrisbeeSpriteGroupInto(&workspace, draw_storage, draw_storage + (offsetof(FrisbeeCore, sprite_318)), (offsetof(FrisbeeCore, sprite_318)) + 4);
            CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
            group = FrisbeeReturnedGroup(workspace);
            parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_318)) + offsetof(FrisbeeSpriteState, parameters));
            parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, disc_x))) >> 16) -
                (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
            parameters.y = (*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, disc_y))) >> 16;
            parameters.priority = 2;
            tile_storage = draw_storage + (offsetof(FrisbeeCore, tiles_4B8));
            parameters.tile_offset = FrisbeeTileIndex(tile_storage);
            parameters.palette_offset = FrisbeePaletteIndex(draw_storage + (offsetof(FrisbeeCore, palette_4C0)));
            parameters.mosaic = 1;
            if ((static_cast<u32>(
                     *reinterpret_cast<u8 *>(draw_storage + ((offsetof(FrisbeeCore, sprite_318) + offsetof(FrisbeeSpriteState, animation_update)))))
                 << 30) >>
                31)
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(FrisbeeDrawStateSlot(draw_storage));
                void * source_data = group.tiles.data;
                u32 slot_index = FrisbeeTileIndex(tile_storage);
                QueueFrisbeeDrawTransfer(
                    reinterpret_cast<DmaTransferDescriptor *>(workspace.storage), queue, source_data, slot_index, group.tiles.GetByteCount(), OBJ_VRAM0);
            }
            DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
        }
    }
    if ((*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x))) <= 255)
    {
        SetFrisbeeDrawAnimation(draw_storage + offsetof(FrisbeeCore, sprite_2E0), ANIMATION_ID_2331);
        ReadFrisbeeSpriteGroupInto(
            &workspace, draw_storage, draw_storage + offsetof(FrisbeeCore, sprite_2E0),
            (offsetof(FrisbeeCore, sprite_2E0) + offsetof(IndexedResourceHandle, resolved_resource)));
        CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
        group = FrisbeeReturnedGroup(workspace);
        parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_2E0) + offsetof(FrisbeeSpriteState, parameters)));
        parameters.x = 64 - (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
        parameters.y = 80;
        parameters.priority = 2;
        parameters.tile_offset = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_4A8)) + 2;
        parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4B0));
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
    }
    SetFrisbeeDrawAnimation(draw_storage + offsetof(FrisbeeCore, sprite_2E0), ANIMATION_ID_2330);
    {
        // Retain this group's destination across the native return call.
        IndexedResourceGroupResult * group_destination = &group;
        ReadFrisbeeSpriteGroupInto(
            &workspace, draw_storage, draw_storage + offsetof(FrisbeeCore, sprite_2E0),
            offsetof(FrisbeeCore, sprite_2E0) + offsetof(IndexedResourceHandle, resolved_resource));
        CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
        *group_destination = FrisbeeReturnedGroup(workspace);
    }
    parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_2E0) + offsetof(FrisbeeSpriteState, parameters)));
    parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, dog_x))) >> 16) -
        (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
    parameters.y = 80;
    parameters.priority = 2;
    parameters.tile_offset = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_4A8));
    parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4B0));
    parameters.mosaic = 1;
    DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
    {
        u32 visible = (*(u8 *)(draw_storage + ((offsetof(FrisbeeCore, sprite_318) + offsetof(FrisbeeSpriteState, visible)))));
        if (visible == 1)
        {
            SetFrisbeeDrawAnimation(draw_storage + offsetof(FrisbeeCore, sprite_2E0), ANIMATION_ID_2330);
            ReadFrisbeeSpriteGroupInto(
                &workspace, draw_storage, draw_storage + offsetof(FrisbeeCore, sprite_2E0),
                (offsetof(FrisbeeCore, sprite_2E0) + offsetof(IndexedResourceHandle, resolved_resource)));
            CopyFrisbeeGroupReturnSlot(&workspace, &workspace, sizeof(IndexedResourceGroupResult));
            group = FrisbeeReturnedGroup(workspace);
            parameters = *(IndexedResourceSpriteParameters *)(draw_storage + (offsetof(FrisbeeCore, sprite_2E0) + offsetof(FrisbeeSpriteState, parameters)));
            parameters.x = ((*reinterpret_cast<i32 *>(draw_storage + offsetof(FrisbeeCore, disc_x))) >> 16) -
                (*reinterpret_cast<u16 *>(draw_storage + offsetof(FrisbeeCore, course_scroll_x)));
            parameters.y = 80;
            parameters.priority = 2;
            parameters.tile_offset = FrisbeeTileIndex(draw_storage + offsetof(FrisbeeCore, tiles_4A8));
            parameters.palette_offset = FrisbeePaletteIndex(draw_storage + offsetof(FrisbeeCore, palette_4B0));
            parameters.mosaic = 1;
            DrawFrisbeeSpriteGroup(draw_storage, group, parameters);
        }
    }
}

static void DrawFrisbeePaletteMappedSprites(FrisbeeCore * core, HardwareSpriteOamRecord const * sprites,
    u32 count, IndexedResourceSpriteParameters const * parameters, FrisbeePalettePairTiles * resources)
    asm("DrawFrisbeePaletteMappedSprites");

void DrawFrisbeePaletteMappedSprites(FrisbeeCore * core, HardwareSpriteOamRecord const * sprites,
    u32 count, IndexedResourceSpriteParameters const * parameters, FrisbeePalettePairTiles * resources)
{
    HardwareSpriteOamRecord const * cursor = sprites;
    HardwareSpriteOamRecord const * end = cursor + count;
    for (; cursor != end; ++cursor)
    {
        HardwareSpriteOamRecord sprite = *cursor;
        i32 x = static_cast<i16>(sprite.x);
        i32 y = static_cast<i16>(sprite.y);
        u32 const shape = sprite.shape;
        u32 const size = sprite.size;
        i32 width, height;
        if (shape == ST_OAM_SQUARE)
        {
            height = 8 << size;
            width = height;
        }
        else
        {
            u32 const long_side = 8 << (((size + 1) >> 1) + 1);
            u32 const short_side = size == ST_OAM_SIZE_1 ? 8 : long_side >> 1;
            if (shape != ST_OAM_H_RECTANGLE)
            {
                height = long_side;
                width = short_side;
            }
            else
            {
                height = short_side;
                width = long_side;
            }
        }
        if (parameters->flips & 1)
        {
            x = -(x + width);
            sprite.horizontal_flip ^= 1;
        }
        if (parameters->flips & 2)
        {
            y = -(y + height);
            sprite.vertical_flip ^= 1;
        }
        x += parameters->x;
        y += parameters->y;
        if (x + width <= 0 || x > 239 || y + height <= 0 || y > 159)
            continue;

        sprite.x = x;
        sprite.y = y;
        sprite.palette_bank = resources->palettes[sprite.palette_bank].GetIndex();
        sprite.tile_index += parameters->tile_offset;
        sprite.priority = parameters->priority;
        sprite.object_mode = parameters->object_mode;
        sprite.affine_mode = parameters->affine_mode;
        sprite.mosaic = parameters->mosaic;

        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        u32 sprite_index = buffer->sprite_count;
        if (sprite_index < ARRAY_COUNT(buffer->sprites))
        {
            HardwareSpriteOamSlot * destination = &buffer->sprites[sprite_index];
            // Leave the affine coefficient stored in the hardware slot intact.
            memcpy(destination, &sprite, offsetof(HardwareSpriteOamRecord, affine_coefficient));
            buffer->sprite_count = sprite_index + 1;
        }
    }
}

EC void DrawFrisbeeInterfaceSprite(FrisbeeCore * core, i32 x, i32 y, u32 index);
EC void DrawFrisbeeDistance(FrisbeeCore * core, i32 x, i32 y, i32 distance, u32 compact);

EC void DrawFrisbeeDistanceInterface(FrisbeeCore * core)
{
    DrawFrisbeeDistance(core, 8, 12, core->best_distance, false);
    DrawFrisbeeInterfaceSprite(core, 64, 20, 11);
    if (!core->contest) {
        if (core->visible_distance_flags & 1) {
#if defined(REGION_DE)
            DrawFrisbeeInterfaceSprite(core, 158, 16, 26);
#elif defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
            DrawFrisbeeInterfaceSprite(core, 160, 16, 26);
#endif
            DrawFrisbeeDistance(core, 192, 16, core->last_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 16, 23);
        }
    } else {
        if (core->visible_distance_flags & 2) {
            DrawFrisbeeInterfaceSprite(core, 160, 8, 24);
            DrawFrisbeeDistance(core, 192, 8, core->first_throw_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 8, 23);
        }
        if (core->visible_distance_flags & 4) {
            DrawFrisbeeInterfaceSprite(core, 160, 24, 25);
            DrawFrisbeeDistance(core, 192, 22, core->second_throw_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 22, 23);
        }
    }
    ++core->distance_flash_timer;
    if ((core->distance_flash_timer & 15) == 0)
        core->visible_distance_flags ^= core->distance_flash_mask;
}

EC void DrawFrisbeeDistance(FrisbeeCore * core, i32 x, i32 y, i32 distance, u32 compact)
{
    i32 divisor = 100;
    struct DigitLayout {
        u32 first_digit;
        i32 advance;
    };
    const DigitLayout layout = { compact ? 12 : 0, compact == 0 ? 16 : 8 };
    const u32 first_digit = layout.first_digit;
    const i32 advance = layout.advance;

    do {
        const i32 digit = distance / divisor;
        DrawFrisbeeInterfaceSprite(core, x, y, digit + first_digit);
        x += advance;
        distance -= digit * divisor;
        divisor /= 10;
        if (divisor == 1) {
            DrawFrisbeeInterfaceSprite(core, x, y + advance, first_digit + 10);
            x += 8;
        }
    } while (divisor > 0);
}

EC void DrawFrisbeeInterfaceSprite(FrisbeeCore * core, i32 x, i32 y, u32 index)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group = core->interface_archive.GetGroupData(index);
    parameters.x = x;
    parameters.y = y;
    parameters.palette_offset = core->interface_sprite_palette.GetIndex();
    parameters.tile_offset = core->interface_sprite_tiles.GetTileIndex()
        + core->interface_sprite_tile_offsets[index];
    parameters.priority = 1;
    parameters.mosaic = 1;
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
    DrawIndexedResourceSprites(buffer, group.sprites.Data(), group.sprites.Count(), &parameters);
}
