#ifndef SCENE_HARVESTING_MINIGAME_HH
#define SCENE_HARVESTING_MINIGAME_HH

#include "hardware_blend_owner.hh"
#include "scene.hh"
#include "ui_state.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "hardware_blend.hh"
#include "resource_handle.hh"
#include "new_game_ui.hh"
#include "sprite_oam.h"

struct HarvestSpriteHarvestingSetup {
    HarvestSpriteHarvestingSetup() : sprite_variant(4), experience(18) {}
    u32 sprite_variant;
    u8 experience;
};

struct HarvestingMinigameHandleOwner {
    HarvestingMinigameHandleOwner() : value(nullptr) {}
    ~HarvestingMinigameHandleOwner() { delete value; }
    IndexedResourceHandle * operator->() const { return value; }
    void Reset(IndexedResourceHandle * replacement)
    {
        if (replacement != value)
            delete value;
        value = replacement;
    }
    IndexedResourceHandle * value;
};

struct HarvestingMinigameParametersOwner {
    HarvestingMinigameParametersOwner() : value(nullptr) {}
    ~HarvestingMinigameParametersOwner() { delete value; }
    void Reset(IndexedResourceSpriteParameters * replacement)
    {
        if (replacement != value)
            delete value;
        value = replacement;
    }
    IndexedResourceSpriteParameters * value;
};

struct HarvestingMinigameArchiveOwner {
    explicit HarvestingMinigameArchiveOwner(IndexedResourceArchive * input) : value(input) {}
    IndexedResourceArchive * value;
    ~HarvestingMinigameArchiveOwner() { delete value; }
};

// These are nine individually constructed handles. Their native cleanup
// releases them from +0x40 back to +0x00; they are not a counted container.
struct HarvestingMinigameTileHandles {
    ~HarvestingMinigameTileHandles();
    ObjTileCollectionEntry unk_00;
    ObjTileCollectionEntry unk_08;
    ObjTileCollectionEntry unk_10;
    ObjTileCollectionEntry unk_18;
    ObjTileCollectionEntry unk_20;
    ObjTileCollectionEntry unk_28;
    ObjTileCollectionEntry unk_30;
    ObjTileCollectionEntry unk_38;
    ObjTileCollectionEntry unk_40;
};

#pragma interface "scene_harvesting_minigame.hh"
// The core owns its UI, archives and sprite allocations. Unrecovered fields
// keep their physical names; member order follows the native cleanup.
struct HarvestSpriteHarvestingCore;

struct HarvestSpriteHarvestingUiScene : AScene {
    HarvestSpriteHarvestingUiScene(HarvestSpriteHarvestingSetup const & setup);
    virtual ~HarvestSpriteHarvestingUiScene();
    virtual SceneTransitionOwner Run();
    bool Succeeded();
    u32 GetScore();
    HarvestSpriteHarvestingCore * core;
};

struct HarvestSpriteHarvestingCore : HardwareContext {
    HarvestSpriteHarvestingCore(HarvestSpriteHarvestingSetup const & setup);
    bool Succeeded();
    SceneTransitionOwner Run();
    void PrepareDisplay();
    void WaitForStart();
    void TogglePause();
    void UpdateHarvestCompletion();
    void UpdateHarvestInput();
    void ResetState();
    void ConfigureDifficulty();

    // Four-by-two tile buffers: one timer and the result rows.
    // Drawing starts at +4 in each 0x104-byte buffer; the prefix stays unk.
    NewGameTextTileBuffer<4> timer_tiles;
    UiTextTileBuffer4x2 result_tiles[3];
    GameSceneTalkWindowOwner ui_state;
    HarvestingMinigameArchiveOwner archive_41C;
    HarvestingMinigameArchiveOwner archive_420;
    HarvestingMinigameArchiveOwner archive_424;
    HarvestingMinigameArchiveOwner archive_428;
    HarvestingMinigameArchiveOwner archive_42C;
    HarvestingMinigameArchiveOwner archive_430;
    HarvestingMinigameArchiveOwner archive_434;
    HarvestingMinigameArchiveOwner archive_438;
    HardwareBlendOwner blend;
    HardwareSpriteOamEntry timer_sprite;
    HardwareSpriteOamEntry result_sprites[3];
    // Resource handles and drawing parameters own separate allocations. Groups borrow archive data.
    HarvestingMinigameHandleOwner sprite_460_handle;
    HarvestingMinigameParametersOwner sprite_460_parameters;
    IndexedResourceGroupResult sprite_460_group;
    HarvestingMinigameHandleOwner sprite_488_handle;
    HarvestingMinigameParametersOwner sprite_488_parameters;
    IndexedResourceGroupResult sprite_488_group;
    HarvestingMinigameHandleOwner sprite_4B0_handle;
    HarvestingMinigameParametersOwner sprite_4B0_parameters;
    IndexedResourceGroupResult sprite_4B0_group;
    HarvestingMinigameHandleOwner sprite_4D8_handle;
    HarvestingMinigameParametersOwner sprite_4D8_parameters;
    IndexedResourceGroupResult sprite_4D8_group;
    HarvestingMinigameHandleOwner sprite_500_handle;
    HarvestingMinigameParametersOwner sprite_500_parameters;
    IndexedResourceGroupResult sprite_500_group;
    HarvestingMinigameHandleOwner sprite_528_handle;
    HarvestingMinigameParametersOwner sprite_528_parameters;
    IndexedResourceGroupResult sprite_528_group;
    HarvestingMinigameHandleOwner sprite_550_handle;
    HarvestingMinigameParametersOwner sprite_550_parameters;
    IndexedResourceGroupResult sprite_550_group;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    HardwareMusicPlayerSlot music_player_3;
    HardwareSoundVSyncCommand sound_vsync;
    HardwareSoundMainCommand sound_main;
    u32 phase;
    i32 activity_state;
    u32 unk_5A8;
    i32 animation_stage;
    HarvestingMinigameTileHandles tiles;
    u8 rapid_press_count;
    u8 slow_press_count;
    u8 press_count;
    u8 press_interval_frames;
    u8 idle_input_frames;
    u8 seconds_remaining;
    u8 harvested_count;
    u8 mistake_count;
    u8 target_score;
    u8 unk_601[3];
    u32 score;
    u8 result_sprite_x;
    u8 action_active;
    u8 harvest_succeeded;
    u8 unk_60B;
    u8 unk_60C;
    u8 show_result_sprite;
    u8 animation_dirty;
    u8 force_idle_animation;
    bool succeeded;
    u8 instruction_fatigue_animation;
    u8 instruction_success_animation;
    u8 unk_613;
    u32 sprite_variant;
    u32 instruction_portrait_index;
    u8 experience;
};

// The UI methods below still have native implementations with these actual ABIs.

extern "C" void UpdateHarvestingCountdown(HarvestSpriteHarvestingCore * core, i32 frame);
extern char const gText_HarvestSpriteMiniGame_Harvest_ExplanationQuestion[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Yes[];
extern char const gText_HarvestSpriteMiniGame_Harvest_No[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Introduction[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Instructions[];
extern char const gText_HarvestSpriteMiniGame_Harvest_FatigueWarning[];
extern char const gText_HarvestSpriteMiniGame_Harvest_RestInstructions[];
extern char const gText_HarvestSpriteMiniGame_Harvest_UnderstandQuestion[];
extern char const gText_HarvestSpriteMiniGame_Harvest_UnderstandYes[];
extern char const gText_HarvestSpriteMiniGame_Harvest_UnderstandAgain[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Start[];
extern char const gText_HarvestSpriteMiniGame_Harvest_ScorePrefix[];
#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
extern char const gText_HarvestSpriteMiniGame_Harvest_ScoreResultPrefix[];
#endif
extern char const gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix[];
extern char const gText_HarvestSpriteMiniGame_Harvest_ScoreSummary[];
extern u16 const gHarvestingSpriteAnimationOffsets[11];
extern u16 const gHarvestingInstructionPortraits[7];


extern u8 const gMinigamePauseBannerArchive[];
extern u8 const gActorIndexedResourceArchive[];
extern u8 const gMinigameStartBannerArchive[];
extern u8 const gMinigameGoldenSwirlArchive[];
extern u8 const gCommonIndexedResourceArchive[];
extern u8 const gCharacterEmotionBubbleArchive[];
extern u8 const gMinigameClearBannerArchive[];
extern u8 const gMinigameMissBannerArchive[];

extern "C" void LoadHarvestingMinigameGraphics(HarvestSpriteHarvestingCore * core);
extern u8 const gHarvestingMinigameBg2TilemapLz[];
extern u8 const gHarvestingMinigameBg1TilemapLz[];
extern u8 const gHarvestingMinigameBgTilesLz[];
extern u8 const gHarvestingMinigameBgPalettes[];

#endif // SCENE_HARVESTING_MINIGAME_HH
