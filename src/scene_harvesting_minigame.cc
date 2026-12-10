#include "prelude.h"
#include "hardware_input.hh"
struct HarvestSpriteHarvestingCore;
extern "C" void DrawHarvestingMinigameFrame(HarvestSpriteHarvestingCore *);
extern "C" void HandleHarvestingRoundInput(HarvestSpriteHarvestingCore *);
#include <iterator>
#include "scene_minigames.hh"
#include "obj_palette_collection.hh"
#include "prelude.h"
#include "scene_harvesting_minigame.hh"
// The UI scene allocates its concrete minigame core.
#include <new>
#include "hardware_display_state.hh"
#include "gbaio.h"
#include "fomt_constants.hh"
#include "compression.hh"
#include "hardware_dma.hh"
#include "decimal_text.hh"
#include "hardware_dma_queue.hh"

extern "C" void DrawHarvestingMinigameFrame(HarvestSpriteHarvestingCore *);

extern HarvestSpriteInstructionPortraitOrder const gHarvestingInstructionPortraitOrder;

asm_unified(
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

HarvestSpriteHarvestingCore::HarvestSpriteHarvestingCore(HarvestSpriteHarvestingSetup const & setup)
    : HardwareContext(),
      ui_state(new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection())),
      start_banner_archive(new IndexedResourceArchive(gMinigameStartBannerArchive)),
      pause_banner_archive(new IndexedResourceArchive(gMinigamePauseBannerArchive)),
      common_sprite_archive(new IndexedResourceArchive(gCommonIndexedResourceArchive)),
      golden_swirl_archive(new IndexedResourceArchive(gMinigameGoldenSwirlArchive)),
      actor_archive(new IndexedResourceArchive(gActorIndexedResourceArchive)),
      emotion_bubble_archive(new IndexedResourceArchive(gCharacterEmotionBubbleArchive)),
      clear_banner_archive(new IndexedResourceArchive(gMinigameClearBannerArchive)),
      miss_banner_archive(new IndexedResourceArchive(gMinigameMissBannerArchive)),
      blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state))),
      start_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      score_summary_decoration_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      golden_swirl_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      harvesting_sprite_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      actor_shadow_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      emotion_bubble_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      result_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      music_player_0(0), music_player_1(1), music_player_2(2), music_player_3(3),
      score(0), sprite_variant(setup.sprite_variant), experience(setup.experience)
{
}

bool HarvestSpriteHarvestingCore::Succeeded()
{
    return succeeded;
}

extern "C" void LoadHarvestingMinigameGraphics(HarvestSpriteHarvestingCore * core);
extern "C" void InitializeHarvestingMinigameDisplay(HarvestSpriteHarvestingCore * core);
extern "C" void RunHarvestingMinigameInstructions(HarvestSpriteHarvestingCore * core);
extern "C" void ShowHarvestingMinigameTargetScore(HarvestSpriteHarvestingCore * core);
extern "C" void RunHarvestingMinigameRound(HarvestSpriteHarvestingCore * core);
extern "C" void ShowHarvestingMinigameResults(HarvestSpriteHarvestingCore * core);

SceneTransitionOwner HarvestSpriteHarvestingCore::Run()
{
    PrepareDisplay();
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
    display->SetBlendControl(control);
    blend.object->Begin(0x889, 1, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    ConfigureDifficulty();
    ResetState();
    LoadHarvestingMinigameGraphics(this);
    InitializeHarvestingMinigameDisplay(this);
    music_player_0.Start(AUDIO_BGM_HARVEST_SPRITE_MINIGAME);
    while (phase != 5) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case 0:
            RunHarvestingMinigameInstructions(this);
            break;
        case 1:
            ShowHarvestingMinigameTargetScore(this);
            break;
        case 2:
            WaitForStart();
            break;
        case 3:
            RunHarvestingMinigameRound(this);
            break;
        case 4:
            ShowHarvestingMinigameResults(this);
            break;
        }
    }
    if (!blend.object->IsLinked()) {
        {
            HardwareBlendObject & fade = *blend.object;
            i16 step = 0x889;
            fade.blend.End(step, 1, 1);
        }
        GetHardwareCommandList(&this->state)->Append(blend.object);
    }
    while (blend.IsQueued()) {
        GameSceneTalkWindowOwner const & window_owner = ui_state;
        HardwareMusicPlayerSlot & music = music_player_1;
        UpdateHardwareFrame(this);
        UiStateOwner * window = window_owner.Get();
        HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
        window->Update(input, sprites, display, commands, interrupts, &music);
        DrawHarvestingMinigameFrame(this);
    }
    return SceneTransitionOwner();
}

void HarvestSpriteHarvestingCore::PrepareDisplay()
{
    EnableHardwareForcedBlank(this);
}

EC void ResetHarvestingMinigameTiles(HarvestSpriteHarvestingCore * core)
{
    core->tiles.timer.Reset(3);
    core->tiles.start_banner.Reset(6);
    core->tiles.pause_banner.Reset(2);
    core->tiles.score_summary_decoration.Reset(5);
    core->tiles.golden_swirl.Reset(5);
    core->tiles.emotion_bubble.Reset(2);
    core->tiles.harvesting_sprite.Reset(4);
    core->tiles.actor_shadow.Reset(2);
    core->tiles.result_banner.Reset(6);
}


extern "C" void LoadHarvestingMinigameGraphics(HarvestSpriteHarvestingCore * core)
{
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    Unpack(gHarvestingMinigameBg2TilemapLz, BG_SCREEN_BLOCKS[31]);
    Unpack(gHarvestingMinigameBg1TilemapLz, BG_SCREEN_BLOCKS[30]);
    Unpack(gHarvestingMinigameBgTilesLz, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gHarvestingMinigameBgPalettes, BG_PLTT_BANKS[0], BG_PLTT_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
}

extern "C" void InitializeHarvestingMinigameDisplay(HarvestSpriteHarvestingCore * core)
{
    CopyHardwareDma3(gUiSharedPalette, OBJ_PLTT_BANKS[9],
        PLTT_SIZE_4BPP);
    ResetHarvestingMinigameTiles(core);

    volatile u16 * timer_palette = &OBJ_PLTT_BANKS[2][5];
    volatile u16 const * const ui_palette = OBJ_PLTT_BANKS[9];
    *timer_palette++ = ui_palette[1];
    *timer_palette++ = ui_palette[2];
    *timer_palette++ = RGB(31, 0, 0);
    *timer_palette = RGB(30, 26, 25);
    FillHardwareDma3(0, &core->timer_sprite, sizeof(core->timer_sprite));

#if defined(REGION_JP)
    char countdown_text[7];
    FormatFullWidthDecimal(core->seconds_remaining, countdown_text, 0);
    const u32 timer_x = 200;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    char countdown_text[4];
    FormatSignedDecimal(core->seconds_remaining, countdown_text, 0);
    const u32 timer_x = 208;
#endif
    timer_palette = OBJ_PLTT_BANKS[2];
    *timer_palette++ = RGB(0, 31, 0);
    *timer_palette++ = RGB(3, 24, 0);
    *timer_palette++ = RGB(21, 24, 19);
    *timer_palette++ = RGB(31, 31, 31);
    *timer_palette = RGB(24, 23, 20);

    core->timer_tiles.Clear();
    core->timer_tiles.DrawStringExt(0, 0, countdown_text, 0, 1);
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->timer_tiles.TileData(),
        core->tiles.timer.GetTileIndex(), 0, core->timer_tiles.TileBytes());
    core->timer_sprite = InitializeMosaicSpriteOam(timer_x, 8,
        core->tiles.timer.GetTileIndex(), 2, 0, ST_OAM_SIZE_2, ST_OAM_H_RECTANGLE);

    core->start_banner_handle.Reset(new IndexedResourceHandle(core->start_banner_archive.value, 0, 256));
    core->start_banner_parameters.Reset(new IndexedResourceSpriteParameters);
    ResolveIndexedResourceHandle(core->start_banner_handle.value, 0);
    core->start_banner_parameters.value->x = 64;
    core->start_banner_parameters.value->y = 64;
    IndexedResourceSpriteParameters * const start_banner_parameters = core->start_banner_parameters.value;
    start_banner_parameters->tile_offset = core->tiles.start_banner.GetTileIndex();
    core->start_banner_parameters.value->palette_offset = 3;
    core->start_banner_group = core->start_banner_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->start_banner_group.tiles.GetData(),
        core->tiles.start_banner.GetTileIndex(), 0, core->start_banner_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), core->start_banner_group.palettes.GetData(),
        OBJ_PLTT_BANKS[3], core->start_banner_group.palettes.GetByteCount());

    core->golden_swirl_handle.Reset(new IndexedResourceHandle(core->golden_swirl_archive.value, 0, 256));
    core->golden_swirl_parameters.Reset(new IndexedResourceSpriteParameters);
    ResolveIndexedResourceHandle(core->golden_swirl_handle.value, 0);
    core->golden_swirl_parameters.value->x = 192;
    core->golden_swirl_parameters.value->y = 0;
    IndexedResourceSpriteParameters * const swirl_parameters = core->golden_swirl_parameters.value;
    swirl_parameters->tile_offset = core->tiles.golden_swirl.GetTileIndex();
    core->golden_swirl_parameters.value->palette_offset = 5;
    core->golden_swirl_parameters.value->priority = 1;
    core->golden_swirl_parameters.value->mosaic = 1;
    core->golden_swirl_group = core->golden_swirl_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->golden_swirl_group.tiles.GetData(),
        core->tiles.golden_swirl.GetTileIndex(), 0, core->golden_swirl_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), core->golden_swirl_group.palettes.GetData(),
        OBJ_PLTT_BANKS[5], core->golden_swirl_group.palettes.GetByteCount());

    core->emotion_bubble_handle.Reset(new IndexedResourceHandle(core->emotion_bubble_archive.value, 0, 256));
    core->emotion_bubble_parameters.Reset(new IndexedResourceSpriteParameters);
    ResolveIndexedResourceHandle(core->emotion_bubble_handle.value, 0);
    core->emotion_bubble_parameters.value->x = 128;
    core->emotion_bubble_parameters.value->y = 48;
    IndexedResourceSpriteParameters * const emotion_parameters = core->emotion_bubble_parameters.value;
    emotion_parameters->tile_offset = core->tiles.emotion_bubble.GetTileIndex();
    core->emotion_bubble_parameters.value->palette_offset = 6;
    core->emotion_bubble_group = core->emotion_bubble_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->emotion_bubble_group.tiles.GetData(),
        core->tiles.emotion_bubble.GetTileIndex(), 0, core->emotion_bubble_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), core->emotion_bubble_group.palettes.GetData(),
        OBJ_PLTT_BANKS[6], core->emotion_bubble_group.palettes.GetByteCount());

    core->harvesting_sprite_handle.Reset(new IndexedResourceHandle(core->actor_archive.value, 0, 256));
    IndexedResourceSpriteParameters * actor = new IndexedResourceSpriteParameters;
    core->harvesting_sprite_parameters.Reset(actor);
    actor->x = 133;
    actor->y = 80;
    actor->tile_offset = core->tiles.harvesting_sprite.GetTileIndex();
    core->harvesting_sprite_parameters.value->palette_offset = 10;
    core->harvesting_sprite_parameters.value->priority = 1;
    core->harvesting_sprite_parameters.value->mosaic = 1;

    core->actor_shadow_handle.Reset(new IndexedResourceHandle(core->actor_archive.value, 0, 256));
    core->actor_shadow_parameters.Reset(new IndexedResourceSpriteParameters);
    ResolveIndexedResourceHandle(core->actor_shadow_handle.value, ANIMATION_ID_2330);
    IndexedResourceSpriteParameters * const actor_shadow_parameters = core->actor_shadow_parameters.value;
    actor_shadow_parameters->tile_offset = core->tiles.actor_shadow.GetTileIndex();
    core->actor_shadow_parameters.value->palette_offset = 8;
    core->actor_shadow_parameters.value->priority = 1;
    core->actor_shadow_parameters.value->mosaic = 1;
    core->actor_shadow_group = core->actor_shadow_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->actor_shadow_group.tiles.GetData(),
        core->tiles.actor_shadow.GetTileIndex(), 0, core->actor_shadow_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), core->actor_shadow_group.palettes.GetData(),
        OBJ_PLTT_BANKS[8], core->actor_shadow_group.palettes.GetByteCount());
}

asm_unified(
    "thumb_func_start DrawHarvestingMinigameFrame\n"
    "DrawHarvestingMinigameFrame:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x48\n"
    "adds r5, r0, #0\n"
    "ldr r1, .Lharvesting_07_01bc\n"
    "adds r0, r5, r1\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0048\n"
    "movs r2, #0x89\n"
    "lsls r2, r2, #3\n"
    "adds r4, r5, r2\n"
    "movs r6, #2\n"
    ".Lharvesting_07_0020:\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r3, r0, #0\n"
    "ldrb r2, [r3]\n"
    "cmp r2, #0x7f\n"
    "bhi .Lharvesting_07_0040\n"
    "lsls r1, r2, #3\n"
    "adds r1, #4\n"
    "adds r1, r3, r1\n"
    "ldr r0, [r4]\n"
    "str r0, [r1]\n"
    "ldrh r0, [r4, #4]\n"
    "strh r0, [r1, #4]\n"
    "adds r0, r2, #1\n"
    "strb r0, [r3]\n"
    ".Lharvesting_07_0040:\n"
    "adds r4, #8\n"
    "subs r6, #1\n"
    "cmp r6, #0\n"
    "bge .Lharvesting_07_0020\n"
    ".Lharvesting_07_0048:\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r3, r0, #0\n"
    "movs r4, #0x88\n"
    "lsls r4, r4, #3\n"
    "adds r1, r5, r4\n"
    "ldrb r2, [r3]\n"
    "cmp r2, #0x7f\n"
    "bhi .Lharvesting_07_0072\n"
    "lsls r0, r2, #3\n"
    "adds r0, #4\n"
    "adds r0, r3, r0\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    "ldr r6, .Lharvesting_07_01c0\n"
    "adds r1, r5, r6\n"
    "ldrh r1, [r1]\n"
    "strh r1, [r0, #4]\n"
    "adds r0, r2, #1\n"
    "strb r0, [r3]\n"
    ".Lharvesting_07_0072:\n"
    "ldr r7, .Lharvesting_07_01c4\n"
    "adds r0, r5, r7\n"
    "ldr r0, [r0]\n"
    "subs r0, #2\n"
    "cmp r0, #1\n"
    "bls .Lharvesting_07_008a\n"
    "movs r1, #0xb4\n"
    "lsls r1, r1, #3\n"
    "adds r0, r5, r1\n"
    "ldr r0, [r0]\n"
    "cmp r0, #2\n"
    "bne .Lharvesting_07_00ae\n"
    ".Lharvesting_07_008a:\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r2, #0x8d\n"
    "lsls r2, r2, #3\n"
    "adds r0, r5, r2\n"
    "ldr r1, [r0]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_00a2\n"
    "ldrh r2, [r0, #4]\n"
    ".Lharvesting_07_00a2:\n"
    "ldr r3, .Lharvesting_07_01c8\n"
    "adds r0, r5, r3\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lharvesting_07_00ae:\n"
    "ldr r4, .Lharvesting_07_01bc\n"
    "adds r0, r5, r4\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_00de\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r6, #0x92\n"
    "lsls r6, r6, #3\n"
    "adds r3, r5, r6\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_00d2\n"
    "ldrh r2, [r3, #4]\n"
    ".Lharvesting_07_00d2:\n"
    "ldr r7, .Lharvesting_07_01cc\n"
    "adds r0, r5, r7\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lharvesting_07_00de:\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r0, #0x97\n"
    "lsls r0, r0, #3\n"
    "adds r3, r5, r0\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_00f8\n"
    "ldrh r2, [r3, #4]\n"
    ".Lharvesting_07_00f8:\n"
    "ldr r3, .Lharvesting_07_01d0\n"
    "adds r0, r5, r3\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "movs r4, #0xb4\n"
    "lsls r4, r4, #3\n"
    "adds r0, r5, r4\n"
    "ldr r0, [r0]\n"
    "subs r0, #4\n"
    "cmp r0, #1\n"
    "bhi .Lharvesting_07_0114\n"
    "b .Lharvesting_07_0404\n"
    ".Lharvesting_07_0114:\n"
    "movs r7, #0xa5\n"
    "lsls r7, r7, #3\n"
    "adds r6, r5, r7\n"
    "ldr r0, [r6]\n"
    "bl UpdateIndexedResourceHandle\n"
    "lsls r0, r0, #0x1e\n"
    "cmp r0, #0\n"
    "blt .Lharvesting_07_0128\n"
    "b .Lharvesting_07_03c8\n"
    ".Lharvesting_07_0128:\n"
    "movs r0, #0xa6\n"
    "lsls r0, r0, #3\n"
    "adds r4, r5, r0\n"
    "ldr r0, [r6]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "mov r0, sp\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "mov r0, sp\n"
    "mov r1, sp\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "mov r0, sp\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "ldm r0!, {r1, r6, r7}\n"
    "stm r4!, {r1, r6, r7}\n"
    "ldm r0!, {r2, r3}\n"
    "stm r4!, {r2, r3}\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r7, #0xa7\n"
    "lsls r7, r7, #3\n"
    "adds r4, r5, r7\n"
    "ldr r7, [r4]\n"
    "movs r1, #0xbb\n"
    "lsls r1, r1, #3\n"
    "adds r0, r5, r1\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0186\n"
    "ldrh r3, [r4, #4]\n"
    ".Lharvesting_07_0186:\n"
    "str r6, [sp, #0x40]\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lharvesting_07_01d4\n"
    "adds r2, r2, r4\n"
    "mov r0, sp\n"
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_07_01d8\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_01b0\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r6, r7}\n"
    "stm r0!, {r2, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_01b0:\n"
    "ldr r3, [sp, #0x40]\n"
    "ldr r0, [r3, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r3, #4]\n"
    "b .Lharvesting_07_02a8\n"
    ".align 2, 0\n"
    ".Lharvesting_07_01bc: .word 0x60b\n"
    ".Lharvesting_07_01c0: .word 0x444\n"
    ".Lharvesting_07_01c4: .word 0x5a4\n"
    ".Lharvesting_07_01c8: .word 0x464\n"
    ".Lharvesting_07_01cc: .word 0x48c\n"
    ".Lharvesting_07_01d0: .word 0x4b4\n"
#if defined(REGION_JP)
    ".Lharvesting_07_01d4: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_07_01d4: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_07_01d8:\n"
    "str r1, [sp, #0x44]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x24]\n"
    "ldr r4, [sp, #0x40]\n"
    "ldr r0, [r4]\n"
    "adds r6, r1, #0\n"
    "subs r0, r6, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x20]\n"
    "add r1, sp, #0x24\n"
    "add r0, sp, #0x20\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_07_01f4\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_07_01f4:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0212\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_07_0216\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_07_0216\n"
    ".Lharvesting_07_0212:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lharvesting_07_0216:\n"
    "adds r4, r0, #0\n"
    "mov r8, r4\n"
    "ldr r7, [sp, #0x40]\n"
    "ldr r2, [r7]\n"
    "mov r3, r8\n"
    "b .Lharvesting_07_0236\n"
    ".Lharvesting_07_0222:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_07_0232\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_0232:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lharvesting_07_0236:\n"
    "ldr r0, [sp, #0x44]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_07_0222\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x24]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_07_0258\n"
    "cmp r4, #0\n"
    "beq .Lharvesting_07_0254\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_0254:\n"
    "adds r4, #0x10\n"
    "b .Lharvesting_07_0280\n"
    ".Lharvesting_07_0258:\n"
    "mov ip, r0\n"
    "adds r2, r4, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_027e\n"
    ".Lharvesting_07_0260:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_07_0270\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r3, r4, r7}\n"
    "stm r0!, {r3, r4, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_0270:\n"
    "movs r6, #1\n"
    "rsbs r6, r6, #0\n"
    "add ip, r6\n"
    "adds r2, #0x10\n"
    "mov r7, ip\n"
    "cmp r7, #0\n"
    "bne .Lharvesting_07_0260\n"
    ".Lharvesting_07_027e:\n"
    "adds r4, r2, #0\n"
    ".Lharvesting_07_0280:\n"
    "ldr r0, [sp, #0x40]\n"
    "ldr r2, [r0, #4]\n"
    "ldr r0, [r0]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_07_0292\n"
    ".Lharvesting_07_028c:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_07_028c\n"
    ".Lharvesting_07_0292:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_029a\n"
    "bl free\n"
    ".Lharvesting_07_029a:\n"
    "mov r0, sb\n"
    "add r0, r8\n"
    "mov r1, r8\n"
    "ldr r2, [sp, #0x40]\n"
    "str r1, [r2]\n"
    "str r4, [r2, #4]\n"
    "str r0, [r2, #0xc]\n"
    ".Lharvesting_07_02a8:\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xa8\n"
    "lsls r3, r3, #3\n"
    "adds r2, r5, r3\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_02c2\n"
    "ldrh r3, [r2, #4]\n"
    ".Lharvesting_07_02c2:\n"
    "str r4, [sp, #0x40]\n"
    "mov r0, sp\n"
    "ldr r2, .Lharvesting_07_02f0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r4, #4]\n"
    "ldr r0, [r4, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_07_02f4\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_02e6\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_02e6:\n"
    "ldr r1, [sp, #0x40]\n"
    "ldr r0, [r1, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r1, #4]\n"
    "b .Lharvesting_07_03c8\n"
#if defined(REGION_JP)
    ".Lharvesting_07_02f0: .word 0x50002c0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lharvesting_07_02f0: .word OBJ_PLTT + 6 * PLTT_SIZE_4BPP\n"
#endif
    ".Lharvesting_07_02f4:\n"
    "str r1, [sp, #0x44]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x2c]\n"
    "ldr r2, [sp, #0x40]\n"
    "ldr r0, [r2]\n"
    "adds r3, r1, #0\n"
    "subs r0, r3, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x28]\n"
    "add r1, sp, #0x2c\n"
    "add r0, sp, #0x28\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_07_0310\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_07_0310:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_032e\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_07_0332\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_07_0332\n"
    ".Lharvesting_07_032e:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lharvesting_07_0332:\n"
    "adds r4, r0, #0\n"
    "mov r8, r4\n"
    "ldr r4, [sp, #0x40]\n"
    "ldr r2, [r4]\n"
    "mov r3, r8\n"
    "ldr r6, [sp, #0x44]\n"
    "cmp r2, r6\n"
    "beq .Lharvesting_07_035c\n"
    ".Lharvesting_07_0342:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_07_0352\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_0352:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r7, [sp, #0x44]\n"
    "cmp r2, r7\n"
    "bne .Lharvesting_07_0342\n"
    ".Lharvesting_07_035c:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x2c]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_07_0378\n"
    "cmp r4, #0\n"
    "beq .Lharvesting_07_0374\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_0374:\n"
    "adds r4, #0x10\n"
    "b .Lharvesting_07_03a0\n"
    ".Lharvesting_07_0378:\n"
    "mov ip, r0\n"
    "adds r2, r4, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_039e\n"
    ".Lharvesting_07_0380:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_07_0390\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r3, r4, r7}\n"
    "stm r0!, {r3, r4, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_0390:\n"
    "movs r6, #1\n"
    "rsbs r6, r6, #0\n"
    "add ip, r6\n"
    "adds r2, #0x10\n"
    "mov r7, ip\n"
    "cmp r7, #0\n"
    "bne .Lharvesting_07_0380\n"
    ".Lharvesting_07_039e:\n"
    "adds r4, r2, #0\n"
    ".Lharvesting_07_03a0:\n"
    "ldr r0, [sp, #0x40]\n"
    "ldr r2, [r0, #4]\n"
    "ldr r0, [r0]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_07_03b2\n"
    ".Lharvesting_07_03ac:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_07_03ac\n"
    ".Lharvesting_07_03b2:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_03ba\n"
    "bl free\n"
    ".Lharvesting_07_03ba:\n"
    "mov r0, sb\n"
    "add r0, r8\n"
    "mov r1, r8\n"
    "ldr r2, [sp, #0x40]\n"
    "str r1, [r2]\n"
    "str r4, [r2, #4]\n"
    "str r0, [r2, #0xc]\n"
    ".Lharvesting_07_03c8:\n"
    "ldr r3, .Lharvesting_07_03fc\n"
    "adds r0, r5, r3\n"
    "ldr r0, [r0]\n"
    "cmp r0, #3\n"
    "bne .Lharvesting_07_0432\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r6, #0xa6\n"
    "lsls r6, r6, #3\n"
    "adds r3, r5, r6\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_03ec\n"
    "ldrh r2, [r3, #4]\n"
    ".Lharvesting_07_03ec:\n"
    "ldr r7, .Lharvesting_07_0400\n"
    "adds r0, r5, r7\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "b .Lharvesting_07_0432\n"
    ".align 2, 0\n"
    ".Lharvesting_07_03fc: .word 0x5ac\n"
    ".Lharvesting_07_0400: .word 0x52c\n"
    ".Lharvesting_07_0404:\n"
    "ldr r1, .Lharvesting_07_0460\n"
    "adds r0, r5, r1\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0432\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xa6\n"
    "lsls r2, r2, #3\n"
    "adds r0, r5, r2\n"
    "ldr r1, [r0]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_0426\n"
    "ldrh r2, [r0, #4]\n"
    ".Lharvesting_07_0426:\n"
    "ldr r3, .Lharvesting_07_0464\n"
    "adds r0, r5, r3\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lharvesting_07_0432:\n"
    "movs r4, #0xb4\n"
    "lsls r4, r4, #3\n"
    "adds r0, r5, r4\n"
    "ldr r0, [r0]\n"
    "cmp r0, #3\n"
    "beq .Lharvesting_07_0468\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0468\n"
    "movs r6, #0x9b\n"
    "lsls r6, r6, #3\n"
    "adds r0, r5, r6\n"
    "ldr r4, [r0]\n"
    "adds r0, r5, #0\n"
    "bl SelectHarvestingSpriteAnimation\n"
    "adds r1, r0, #0\n"
    "lsls r1, r1, #0x10\n"
    "lsrs r1, r1, #0x10\n"
    "adds r0, r4, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "b .Lharvesting_07_0490\n"
    ".align 2, 0\n"
    ".Lharvesting_07_0460: .word 0x60b\n"
    ".Lharvesting_07_0464: .word 0x52c\n"
    ".Lharvesting_07_0468:\n"
    "ldr r7, .Lharvesting_07_0538\n"
    "adds r6, r5, r7\n"
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0490\n"
    "movs r1, #0x9b\n"
    "lsls r1, r1, #3\n"
    "adds r0, r5, r1\n"
    "ldr r4, [r0]\n"
    "adds r0, r5, #0\n"
    "bl SelectHarvestingSpriteAnimation\n"
    "adds r1, r0, #0\n"
    "lsls r1, r1, #0x10\n"
    "lsrs r1, r1, #0x10\n"
    "adds r0, r4, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "movs r0, #0\n"
    "strb r0, [r6]\n"
    ".Lharvesting_07_0490:\n"
    "movs r2, #0x9b\n"
    "lsls r2, r2, #3\n"
    "adds r6, r5, r2\n"
    "ldr r0, [r6]\n"
    "bl UpdateIndexedResourceHandle\n"
    "lsls r0, r0, #0x1e\n"
    "cmp r0, #0\n"
    "blt .Lharvesting_07_04a4\n"
    "b .Lharvesting_07_0730\n"
    ".Lharvesting_07_04a4:\n"
    "movs r3, #0x9c\n"
    "lsls r3, r3, #3\n"
    "adds r4, r5, r3\n"
    "ldr r0, [r6]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "mov r0, sp\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "mov r0, sp\n"
    "mov r1, sp\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "mov r0, sp\n"
    "ldm r0!, {r1, r6, r7}\n"
    "stm r4!, {r1, r6, r7}\n"
    "ldm r0!, {r2, r3, r6}\n"
    "stm r4!, {r2, r3, r6}\n"
    "ldm r0!, {r1, r7}\n"
    "stm r4!, {r1, r7}\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r2, #0x9d\n"
    "lsls r2, r2, #3\n"
    "adds r4, r5, r2\n"
    "ldr r7, [r4]\n"
    "movs r3, #0xbe\n"
    "lsls r3, r3, #3\n"
    "adds r0, r5, r3\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0502\n"
    "ldrh r3, [r4, #4]\n"
    ".Lharvesting_07_0502:\n"
    "str r6, [sp, #0x40]\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lharvesting_07_053c\n"
    "adds r2, r2, r4\n"
    "mov r0, sp\n"
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_07_0540\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_052c\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r6, r7}\n"
    "stm r0!, {r2, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_052c:\n"
    "ldr r3, [sp, #0x40]\n"
    "ldr r0, [r3, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r3, #4]\n"
    "b .Lharvesting_07_0610\n"
    ".align 2, 0\n"
    ".Lharvesting_07_0538: .word 0x60e\n"
#if defined(REGION_JP)
    ".Lharvesting_07_053c: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_07_053c: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_07_0540:\n"
    "str r1, [sp, #0x44]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x34]\n"
    "ldr r4, [sp, #0x40]\n"
    "ldr r0, [r4]\n"
    "adds r6, r1, #0\n"
    "subs r0, r6, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x30]\n"
    "add r1, sp, #0x34\n"
    "add r0, sp, #0x30\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_07_055c\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_07_055c:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_057a\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_07_057e\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_07_057e\n"
    ".Lharvesting_07_057a:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lharvesting_07_057e:\n"
    "adds r4, r0, #0\n"
    "mov r8, r4\n"
    "ldr r7, [sp, #0x40]\n"
    "ldr r2, [r7]\n"
    "mov r3, r8\n"
    "b .Lharvesting_07_059e\n"
    ".Lharvesting_07_058a:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_07_059a\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_059a:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lharvesting_07_059e:\n"
    "ldr r0, [sp, #0x44]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_07_058a\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x34]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_07_05c0\n"
    "cmp r4, #0\n"
    "beq .Lharvesting_07_05bc\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_05bc:\n"
    "adds r4, #0x10\n"
    "b .Lharvesting_07_05e8\n"
    ".Lharvesting_07_05c0:\n"
    "mov ip, r0\n"
    "adds r2, r4, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_05e6\n"
    ".Lharvesting_07_05c8:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_07_05d8\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r3, r4, r7}\n"
    "stm r0!, {r3, r4, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_05d8:\n"
    "movs r6, #1\n"
    "rsbs r6, r6, #0\n"
    "add ip, r6\n"
    "adds r2, #0x10\n"
    "mov r7, ip\n"
    "cmp r7, #0\n"
    "bne .Lharvesting_07_05c8\n"
    ".Lharvesting_07_05e6:\n"
    "adds r4, r2, #0\n"
    ".Lharvesting_07_05e8:\n"
    "ldr r0, [sp, #0x40]\n"
    "ldr r2, [r0, #4]\n"
    "ldr r0, [r0]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_07_05fa\n"
    ".Lharvesting_07_05f4:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_07_05f4\n"
    ".Lharvesting_07_05fa:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0602\n"
    "bl free\n"
    ".Lharvesting_07_0602:\n"
    "mov r0, sb\n"
    "add r0, r8\n"
    "mov r1, r8\n"
    "ldr r2, [sp, #0x40]\n"
    "str r1, [r2]\n"
    "str r4, [r2, #4]\n"
    "str r0, [r2, #0xc]\n"
    ".Lharvesting_07_0610:\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r3, #0x9e\n"
    "lsls r3, r3, #3\n"
    "adds r2, r5, r3\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_062a\n"
    "ldrh r3, [r2, #4]\n"
    ".Lharvesting_07_062a:\n"
    "str r4, [sp, #0x40]\n"
    "mov r0, sp\n"
    "ldr r2, .Lharvesting_07_0658\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r4, #4]\n"
    "ldr r0, [r4, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_07_065c\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_064e\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_064e:\n"
    "ldr r1, [sp, #0x40]\n"
    "ldr r0, [r1, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r1, #4]\n"
    "b .Lharvesting_07_0730\n"
#if defined(REGION_JP)
    ".Lharvesting_07_0658: .word 0x5000340\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lharvesting_07_0658: .word OBJ_PLTT + 10 * PLTT_SIZE_4BPP\n"
#endif
    ".Lharvesting_07_065c:\n"
    "str r1, [sp, #0x44]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x3c]\n"
    "ldr r2, [sp, #0x40]\n"
    "ldr r0, [r2]\n"
    "adds r3, r1, #0\n"
    "subs r0, r3, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x38]\n"
    "add r1, sp, #0x3c\n"
    "add r0, sp, #0x38\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_07_0678\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_07_0678:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0696\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_07_069a\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_07_069a\n"
    ".Lharvesting_07_0696:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lharvesting_07_069a:\n"
    "adds r4, r0, #0\n"
    "mov r8, r4\n"
    "ldr r4, [sp, #0x40]\n"
    "ldr r2, [r4]\n"
    "mov r3, r8\n"
    "ldr r6, [sp, #0x44]\n"
    "cmp r2, r6\n"
    "beq .Lharvesting_07_06c4\n"
    ".Lharvesting_07_06aa:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_07_06ba\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_06ba:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r7, [sp, #0x44]\n"
    "cmp r2, r7\n"
    "bne .Lharvesting_07_06aa\n"
    ".Lharvesting_07_06c4:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x3c]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_07_06e0\n"
    "cmp r4, #0\n"
    "beq .Lharvesting_07_06dc\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_06dc:\n"
    "adds r4, #0x10\n"
    "b .Lharvesting_07_0708\n"
    ".Lharvesting_07_06e0:\n"
    "mov ip, r0\n"
    "adds r2, r4, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0706\n"
    ".Lharvesting_07_06e8:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_07_06f8\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r3, r4, r7}\n"
    "stm r0!, {r3, r4, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_07_06f8:\n"
    "movs r6, #1\n"
    "rsbs r6, r6, #0\n"
    "add ip, r6\n"
    "adds r2, #0x10\n"
    "mov r7, ip\n"
    "cmp r7, #0\n"
    "bne .Lharvesting_07_06e8\n"
    ".Lharvesting_07_0706:\n"
    "adds r4, r2, #0\n"
    ".Lharvesting_07_0708:\n"
    "ldr r0, [sp, #0x40]\n"
    "ldr r2, [r0, #4]\n"
    "ldr r0, [r0]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_07_071a\n"
    ".Lharvesting_07_0714:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_07_0714\n"
    ".Lharvesting_07_071a:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0722\n"
    "bl free\n"
    ".Lharvesting_07_0722:\n"
    "mov r0, sb\n"
    "add r0, r8\n"
    "mov r1, r8\n"
    "ldr r2, [sp, #0x40]\n"
    "str r1, [r2]\n"
    "str r4, [r2, #4]\n"
    "str r0, [r2, #0xc]\n"
    ".Lharvesting_07_0730:\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r6, #0x9c\n"
    "lsls r6, r6, #3\n"
    "adds r3, r5, r6\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_074a\n"
    "ldrh r2, [r3, #4]\n"
    ".Lharvesting_07_074a:\n"
    "ldr r7, .Lharvesting_07_07d4\n"
    "adds r0, r5, r7\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "ldr r1, .Lharvesting_07_07d8\n"
    "adds r0, r5, r1\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_0792\n"
    "ldr r2, .Lharvesting_07_07dc\n"
    "adds r4, r5, r2\n"
    "ldr r1, [r4]\n"
    "movs r3, #0xc1\n"
    "lsls r3, r3, #3\n"
    "adds r0, r5, r3\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1]\n"
    "ldr r1, [r4]\n"
    "movs r0, #0x50\n"
    "strh r0, [r1, #2]\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "movs r6, #0xa1\n"
    "lsls r6, r6, #3\n"
    "adds r3, r5, r6\n"
    "ldr r1, [r3]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_078c\n"
    "ldrh r2, [r3, #4]\n"
    ".Lharvesting_07_078c:\n"
    "ldr r3, [r4]\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lharvesting_07_0792:\n"
    "ldr r7, .Lharvesting_07_07e0\n"
    "adds r0, r5, r7\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_07_07c2\n"
    "adds r0, r5, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r0, #0xab\n"
    "lsls r0, r0, #3\n"
    "adds r3, r5, r0\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_07_07b6\n"
    "ldrh r2, [r3, #4]\n"
    ".Lharvesting_07_07b6:\n"
    "ldr r3, .Lharvesting_07_07e4\n"
    "adds r0, r5, r3\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lharvesting_07_07c2:\n"
    "add sp, #0x48\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lharvesting_07_07d4: .word 0x4dc\n"
    ".Lharvesting_07_07d8: .word 0x60d\n"
    ".Lharvesting_07_07dc: .word 0x504\n"
    ".Lharvesting_07_07e0: .word 0x60c\n"
    ".Lharvesting_07_07e4: .word 0x554\n"
    "\n"
);

extern "C" void UpdateHarvestingCountdown(HarvestSpriteHarvestingCore * core, i32 frame)
{
    if (frame == 60) {
        --core->seconds_remaining;
        if (core->seconds_remaining == 9)
            core->music_player_0.SetTempo(384);
#if defined(REGION_JP)
        char text[7]; // Three full-width digits and a terminator cover every u8 value.
        FormatFullWidthDecimal(core->seconds_remaining, text, 0);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        char text[4];
        FormatSignedDecimal(core->seconds_remaining, text, 0);
#endif
        if (core->seconds_remaining <= 9) {
#if defined(REGION_JP)
            char const zero[] = "０";
            text[2] = text[0];
            text[3] = text[1];
            text[0] = zero[0];
            text[1] = zero[1];
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            char const zero[] = "0";
            text[1] = text[0];
            text[0] = zero[0];
#endif
        }
        core->timer_tiles.Clear();
        if (core->seconds_remaining > 9) {
            core->timer_tiles.DrawStringExt(0, 0, text, 0, 1);
        } else {
            core->timer_tiles.DrawStringExt(0, 0, text, 0, 3);
        }
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->timer_tiles.tiles, OBJ_VRAM_TILES[core->tiles.timer.GetTileIndex()],
            core->timer_tiles.TileBytes());
        if (core->seconds_remaining == 0) {
            core->phase = 4;
            core->animation_stage = 0;
            core->music_player_0.SetTempo(256);
            core->music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
        }
    }
}


void HarvestSpriteHarvestingCore::ConfigureDifficulty()
{
    HarvestSpriteInstructionPortraitOrder order = gHarvestingInstructionPortraitOrder;
    instruction_portrait_index = order.by_sprite_variant[sprite_variant];
    if (experience <= 2)
        target_score = 2;
    else if (experience >= 3 && experience <= 5)
        target_score = 3;
    else if (experience >= 6 && experience <= 8)
        target_score = 4;
    else if (experience >= 9 && experience <= 10)
        target_score = 5;
    else if (experience >= 11 && experience <= 13)
        target_score = 7;
    else if (experience >= 14 && experience <= 16)
        target_score = 9;
    else if (experience >= 17 && experience <= 19)
        target_score = 10;
    else
        target_score = 11;
}


void HarvestSpriteHarvestingCore::ResetState()
{
    phase = 0;
    activity_state = 0;
    unk_5A8 = 0;
    animation_stage = 0;
    press_interval_frames = 0;
    press_count = 0;
    slow_press_count = 0;
    rapid_press_count = 0;
    seconds_remaining = 60;
    harvested_count = 0;
    mistake_count = 0;
    result_sprite_x = 0x85;
    action_active = 0;
    harvest_succeeded = 0;
    show_score_summary = 0;
    animation_dirty = 1;
    show_result_banner = 0;
    show_result_sprite = 1;
    force_idle_animation = 0;
    succeeded = 0;
}

extern "C" u16 GetHarvestingInstructionPortrait(HarvestSpriteHarvestingCore * core);

extern "C" void RunHarvestingMinigameInstructions(HarvestSpriteHarvestingCore * core)
{
    i32 page = 0;
    i32 frame = 0;
    core->instruction_fatigue_animation = 0;
    core->instruction_success_animation = 0;
    i32 rested = 0;
    u16 result_x_q8 = 133 << 8;

    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);

    UiStateOwner * window = core->ui_state.Get();
    HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->music_player_1;
    window->Update(&hardware->input, sprites, display, commands, interrupts, music);

    window = core->ui_state.Get();
    window->ShowPortrait(GetHarvestingInstructionPortrait(core));

    while (core->phase == 0) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);

        i32 previous_state = core->ui_state.Get()->GetState();
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music)) {
        case 0:
            if (page == 8) {
                core->phase = 1;
            } else {
                OpenUiWindow(core->ui_state.Get());
                if (page == 5) {
                    if (!core->blend.IsQueued()) {
                        core->blend.End(0x889, 1, 1);
                        GetHardwareCommandList(&core->state)->Append(core->blend.object);
                    }
                    while (core->blend.IsQueued()) {
                        UpdateHardwareFrame(core);
                        DrawHarvestingMinigameFrame(core);
                    }
                    HardwareBlendObject * fade = core->blend.object;
                    i16 step = 0x889;
                    fade->Begin(step, 1, 1);
                    GetHardwareCommandList(&core->state)->Append(core->blend.object);
                }
            }
            break;
        case 3:
            switch (previous_state) {
            default:
                CloseUiWindow(core->ui_state.Get());
                break;
            case 1:
                switch (page) {
                case 0:
                    SetUiWindowPromptChoices(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_ExplanationQuestion,
                        gText_HarvestSpriteMiniGame_Harvest_Yes,
                        gText_HarvestSpriteMiniGame_Harvest_No, nullptr, nullptr, nullptr);
                    break;
                case 1:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Introduction);
                    ++page;
                    break;
                case 2:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Instructions);
                    ++page;
                    break;
                case 3:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_FatigueWarning);
                    frame = 0;
                    ++page;
                    break;
                case 4:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_RestInstructions);
                    core->ui_state.Get()->DisableResume();
                    frame = 0;
                    ++page;
                    core->instruction_fatigue_animation = 0;
                    break;
                case 5:
                    SetUiWindowPromptChoices(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_UnderstandQuestion,
                        gText_HarvestSpriteMiniGame_Harvest_UnderstandYes,
                        gText_HarvestSpriteMiniGame_Harvest_UnderstandAgain, nullptr, nullptr, nullptr);
                    core->instruction_success_animation = 0;
                    core->animation_stage = 0;
                    core->action_active = 0;
                    core->animation_dirty = 1;
                    ++page;
                    frame = 0;
                    break;
                case 7:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Start);
                    ++page;
                    frame = 0;
                    break;
                }
                break;
            case 4:
            case 5:
                break;
            case 6:
                switch (core->ui_state.Get()->GetChoiceResult()) {
                case 1:
                    if (page == 0)
                        page = 1;
                    else if (page == 6)
                        page = 7;
                    break;
                case 2:
                    if (page == 0)
                        page = 7;
                    else if (page == 6) {
                        page = 1;
                        rested = 0;
                    }
                    break;
                }
                break;
            }
            break;
        case 4:
            if (previous_state == 5 && !rested && page == 4)
                core->ui_state.Get()->DisableResume();
            break;
        case 1:
        case 2:
        case 5:
        case 6:
            break;
        }

        switch (page - 1) {
        case 2:
            if (frame == 0) {
                core->action_active = 1;
                core->animation_dirty = 1;
                frame = 1;
            }
            core->music_player_2.StartIfChangedOrPaused(AUDIO_SEQUENCE_189);
            break;
        case 3:
            if (!core->instruction_fatigue_animation)
                core->music_player_2.StartIfChangedOrPaused(AUDIO_SEQUENCE_189);
            if (frame == 30) {
                core->animation_stage = 1;
                core->animation_dirty = 1;
            } else if (frame == 60) {
                core->animation_stage = 2;
                core->animation_dirty = 1;
            } else if (frame == 90) {
                core->animation_stage = 3;
                core->animation_dirty = 1;
            } else if (frame == 120) {
                core->instruction_fatigue_animation = 1;
                core->animation_dirty = 1;
                core->music_player_2.Start(AUDIO_SFX_INCORRECT_ANSWER);
            } else if (frame >= 121 && frame < 150) {
                result_x_q8 += 32;
                core->result_sprite_x = result_x_q8 >> 8;
            } else if (frame == 150) {
                result_x_q8 = 133 << 8;
                core->result_sprite_x = 133;
                core->instruction_fatigue_animation = 0;
                core->animation_stage = 0;
                core->animation_dirty = 1;
                frame = 0;
                rested = 1;
                core->ui_state.Get()->EnableResume();
            }
            ++frame;
            break;
        case 4:
            if (!core->instruction_success_animation)
                core->music_player_2.StartIfChangedOrPaused(AUDIO_SEQUENCE_189);
            if (frame == 0) {
                core->instruction_success_animation = 0;
                core->animation_stage = 0;
                core->animation_dirty = 1;
            } else if (frame == 30) {
                core->animation_stage = 1;
                core->animation_dirty = 1;
            } else if (frame == 60) {
                core->animation_stage = 2;
                core->animation_dirty = 1;
            } else if (frame == 90) {
                core->animation_stage = 3;
                core->animation_dirty = 1;
            } else if (frame == 120) {
                core->animation_stage = 2;
                core->animation_dirty = 1;
            } else if (frame == 150) {
                core->animation_stage = 1;
                core->animation_dirty = 1;
            } else if (frame == 180) {
                core->instruction_success_animation = 1;
                core->animation_dirty = 1;
                core->music_player_2.Start(AUDIO_SFX_STAR_SPARKLE);
            } else if (frame == 210) {
                core->ui_state.Get()->EnableResume();
                frame = -1;
            }
            ++frame;
            break;
        }
        DrawHarvestingMinigameFrame(core);
    }
}

asm_unified(
    "thumb_func_start ShowHarvestingMinigameTargetScore\n"
    "ShowHarvestingMinigameTargetScore:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x64\n"
    "adds r7, r0, #0\n"
    "movs r1, #0xc0\n"
    "lsls r1, r1, #3\n"
    "adds r0, r7, r1\n"
    "ldrb r0, [r0]\n"
    "add r1, sp, #0xc\n"
    "movs r2, #0\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
    "add r0, sp, #0x14\n"
    "ldr r4, .Lharvesting_12_00d4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
    "add r0, sp, #0x10\n"
    "ldr r4, .Lharvesting_12_00e0\n"
#endif
    "adds r1, r4, #0\n"
#if defined(REGION_JP)
    "movs r2, #0xa\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#if defined(REGION_DE)
    "movs r2, #5\n"
    "bl memcpy\n"
    "add r0, sp, #0x18\n"
    "ldr r6, .Lharvesting_12_00e4\n"
    "adds r1, r6, #0\n"
    "movs r2, #0xe\n"
    "bl memcpy\n"
    "add r0, sp, #0x28\n"
    "ldr r2, .Lharvesting_12_00e8\n"
    "mov r8, r2\n"
    "mov r1, r8\n"
    "movs r2, #0xb\n"
#elif defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
    "movs r2, #6\n"
    "bl memcpy\n"
    "add r0, sp, #0x18\n"
    "ldr r6, .Lharvesting_12_00e4\n"
    "adds r1, r6, #0\n"
    "movs r2, #0xf\n"
    "bl memcpy\n"
    "add r0, sp, #0x28\n"
    "ldr r2, .Lharvesting_12_00e8\n"
    "mov r8, r2\n"
    "mov r1, r8\n"
    "movs r2, #0xa\n"
#endif
#endif
    "bl memcpy\n"
#if defined(REGION_JP)
    "add r0, sp, #0x20\n"
    "ldr r6, .Lharvesting_12_00d8\n"
    "adds r1, r6, #0\n"
    "movs r2, #0x12\n"
    "bl memcpy\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#endif
    "add r5, sp, #0x34\n"
#if defined(REGION_JP)
    "adds r1, r5, #0\n"
    "adds r0, r4, #0\n"
    "ldm r0!, {r2, r3}\n"
    "stm r1!, {r2, r3}\n"
    "ldrh r0, [r0]\n"
    "strh r0, [r1]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#if defined(REGION_DE)
    "ldr r1, [r4]\n"
    "str r1, [sp, #0x34]\n"
    "ldrb r0, [r4, #4]\n"
    "strb r0, [r5, #4]\n"
    "str r1, [sp, #0x34]\n"
    "strb r0, [r5, #4]\n"
#elif defined(REGION_JP) || defined(REGION_US) || defined(REGION_EU)
    "ldr r1, [r4]\n"
    "str r1, [sp, #0x34]\n"
    "ldrh r0, [r4, #4]\n"
    "strh r0, [r5, #4]\n"
    "str r1, [sp, #0x34]\n"
    "strh r0, [r5, #4]\n"
#endif
#endif
    "adds r0, r5, #0\n"
#if defined(REGION_JP)
    "ldm r4!, {r1, r2}\n"
    "stm r0!, {r1, r2}\n"
    "ldrh r1, [r4]\n"
    "strh r1, [r0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r1, r6, #0\n"
    "bl strcat\n"
#endif
    "adds r0, r5, #0\n"
    "add r1, sp, #0xc\n"
    "bl strcat\n"
    "adds r0, r5, #0\n"
#if defined(REGION_JP)
    "adds r1, r6, #0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "mov r1, r8\n"
#endif
    "bl strcat\n"
    "movs r3, #1\n"
    "str r3, [sp, #0x5c]\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x60]\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "add r2, sp, #0x58\n"
    "movs r3, #0xba\n"
    "lsls r3, r3, #5\n"
    "adds r1, r3, #0\n"
    "strh r1, [r2]\n"
    "strh r1, [r0]\n"
    "movs r0, #0x83\n"
    "lsls r0, r0, #3\n"
    "adds r4, r7, r0\n"
    "ldr r0, [r4]\n"
    "bl HideUiWindowPortrait\n"
    "ldr r4, [r4]\n"
    "mov sl, r4\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCoreState\n"
    "mov sb, r0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "mov r8, r0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "adds r6, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "adds r4, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareInterruptList\n"
#if defined(REGION_JP)
    "ldr r2, .Lharvesting_12_00dc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r2, .Lharvesting_12_00ec\n"
#endif
    "adds r1, r7, r2\n"
    "str r4, [sp]\n"
    "str r0, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "mov r0, sl\n"
    "mov r1, sb\n"
    "mov r2, r8\n"
    "adds r3, r6, #0\n"
    "bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "adds r0, r7, #0\n"
    "bl DrawHarvestingMinigameFrame\n"
    "movs r3, #0xb4\n"
    "lsls r3, r3, #3\n"
    "adds r0, r7, r3\n"
#if defined(REGION_JP)
    "b .Lharvesting_12_01d8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lharvesting_12_01e8\n"
#endif
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lharvesting_12_00d4: .word gText_HarvestSpriteMiniGame_Harvest_ScorePrefix\n"
    ".Lharvesting_12_00d8: .word gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix\n"
    ".Lharvesting_12_00dc: .word 0x57c\n"
    ".Lharvesting_12_00e0:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_12_00e0: .word gText_HarvestSpriteMiniGame_Harvest_ScorePrefix\n"
    ".Lharvesting_12_00e4: .word gText_HarvestSpriteMiniGame_Harvest_ScoreResultPrefix\n"
    ".Lharvesting_12_00e8: .word gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix\n"
    ".Lharvesting_12_00ec: .word 0x57c\n"
    ".Lharvesting_12_00f0:\n"
#endif
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareInput\n"
    "movs r0, #0x83\n"
    "lsls r0, r0, #3\n"
    "adds r4, r7, r0\n"
    "ldr r0, [r4]\n"
    "bl GetState__C12UiStateOwner\n"
    "mov sl, r0\n"
    "ldr r4, [r4]\n"
    "mov sb, r4\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCoreState\n"
    "mov r8, r0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r6, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "adds r5, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "adds r4, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareInterruptList\n"
#if defined(REGION_JP)
    "ldr r2, .Lharvesting_12_0148\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r2, .Lharvesting_12_0158\n"
#endif
    "adds r1, r7, r2\n"
    "str r4, [sp]\n"
    "str r0, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "mov r0, sb\n"
    "mov r1, r8\n"
    "adds r2, r6, #0\n"
    "adds r3, r5, #0\n"
    "bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "cmp r0, #6\n"
#if defined(REGION_JP)
    "bhi .Lharvesting_12_01aa\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bhi .Lharvesting_12_01ba\n"
#endif
    "lsls r0, r0, #2\n"
#if defined(REGION_JP)
    "ldr r1, .Lharvesting_12_014c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, .Lharvesting_12_015c\n"
#endif
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
#if defined(REGION_JP)
    ".Lharvesting_12_0148: .word 0x57c\n"
    ".Lharvesting_12_014c: .word .Lharvesting_12_0150\n"
    ".Lharvesting_12_0150: .word .Lharvesting_12_016c\n"
    ".word .Lharvesting_12_01aa\n"
    ".word .Lharvesting_12_01aa\n"
    ".word .Lharvesting_12_018c\n"
    ".word .Lharvesting_12_01aa\n"
    ".word .Lharvesting_12_01aa\n"
    ".word .Lharvesting_12_01aa\n"
    ".Lharvesting_12_016c:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lharvesting_12_0158: .word 0x57c\n"
    ".Lharvesting_12_015c: .word .Lharvesting_12_0160\n"
    ".Lharvesting_12_0160:\n"
    ".word .Lharvesting_12_017c\n"
    ".word .Lharvesting_12_01ba\n"
    ".word .Lharvesting_12_01ba\n"
    ".word .Lharvesting_12_019c\n"
    ".word .Lharvesting_12_01ba\n"
    ".word .Lharvesting_12_01ba\n"
    ".word .Lharvesting_12_01ba\n"
    ".Lharvesting_12_017c:\n"
#endif
    "ldr r3, [sp, #0x5c]\n"
    "cmp r3, #0\n"
#if defined(REGION_JP)
    "bne .Lharvesting_12_017e\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lharvesting_12_018e\n"
#endif
    "movs r0, #0xb4\n"
    "lsls r0, r0, #3\n"
    "adds r1, r7, r0\n"
    "movs r0, #2\n"
    "str r0, [r1]\n"
#if defined(REGION_JP)
    "b .Lharvesting_12_01aa\n"
    ".Lharvesting_12_017e:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lharvesting_12_01ba\n"
    ".Lharvesting_12_018e:\n"
#endif
    "movs r1, #0x83\n"
    "lsls r1, r1, #3\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "bl OpenUiWindow\n"
#if defined(REGION_JP)
    "b .Lharvesting_12_01aa\n"
    ".Lharvesting_12_018c:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "b .Lharvesting_12_01ba\n"
    ".Lharvesting_12_019c:\n"
#endif
    "mov r2, sl\n"
    "cmp r2, #1\n"
#if defined(REGION_JP)
    "bne .Lharvesting_12_01aa\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lharvesting_12_01ba\n"
#endif
    "movs r3, #0x83\n"
    "lsls r3, r3, #3\n"
    "adds r4, r7, r3\n"
    "ldr r0, [r4]\n"
    "add r1, sp, #0x34\n"
    "bl SetUiWindowText\n"
    "ldr r0, [r4]\n"
    "bl DisableResume__C12UiStateOwner\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x5c]\n"
#if defined(REGION_JP)
    ".Lharvesting_12_01aa:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_12_01ba:\n"
#endif
    "ldr r1, [sp, #0x5c]\n"
    "cmp r1, #0\n"
#if defined(REGION_JP)
    "bne .Lharvesting_12_01cc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lharvesting_12_01dc\n"
#endif
    "ldr r2, [sp, #0x60]\n"
    "adds r2, #1\n"
    "str r2, [sp, #0x60]\n"
    "cmp r2, #0x78\n"
#if defined(REGION_JP)
    "ble .Lharvesting_12_01cc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ble .Lharvesting_12_01dc\n"
#endif
    "movs r3, #0x83\n"
    "lsls r3, r3, #3\n"
    "adds r4, r7, r3\n"
    "ldr r0, [r4]\n"
    "bl EnableResume__C12UiStateOwner\n"
    "ldr r0, [r4]\n"
    "bl CloseUiWindow\n"
#if defined(REGION_JP)
    ".Lharvesting_12_01cc:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_12_01dc:\n"
#endif
    "adds r0, r7, #0\n"
    "bl DrawHarvestingMinigameFrame\n"
    "movs r1, #0xb4\n"
    "lsls r1, r1, #3\n"
    "adds r0, r7, r1\n"
#if defined(REGION_JP)
    ".Lharvesting_12_01d8:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_12_01e8:\n"
#endif
    "ldr r0, [r0]\n"
    "cmp r0, #1\n"
#if defined(REGION_JP)
    "bne .Lharvesting_12_01e0\n"
    "b .Lharvesting_12_00e0\n"
    ".Lharvesting_12_01e0:\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bne .Lharvesting_12_01f0\n"
    "b .Lharvesting_12_00f0\n"
    ".Lharvesting_12_01f0:\n"
#endif
    "add sp, #0x64\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    "\n"
);

void HarvestSpriteHarvestingCore::WaitForStart()
{
    i32 frames = 0;
    GetHardwareDisplayState(&this->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    DrawHarvestingMinigameFrame(this);
    music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
    while (phase == 2) {
        UpdateHardwareFrame(this);
        DrawHarvestingMinigameFrame(this);
        if (++frames > 120)
            phase = 3;
    }
}

asm_unified(
);

extern "C" void RunHarvestingMinigameRound(HarvestSpriteHarvestingCore * core)
{
    enum {
        Playing = 3,
        Harvesting = 0,
        Recovering = 1,
        Paused = 2,
        ResultPause = 3,
        FramesPerSecond = 60,
        RoundIndicatorPalette = 3,
        PlaybackDelta = 256,
        HarvestingSound = 189,
        InitialEffectX = 0x85,
        EffectMovement = 0x20,
    };
    i32 countdown_frame;
    i32 recovery_frame;
    recovery_frame = 0;
    countdown_frame = 0;
    u16 effect_x_q8 = InitialEffectX * 256;
    IndexedResourceHandle * handle = new IndexedResourceHandle(
        core->pause_banner_archive.value, 0, PlaybackDelta);
    if (handle != core->start_banner_handle.value)
        delete core->start_banner_handle.value;
    core->start_banner_handle.value = handle;
    ResolveIndexedResourceHandle(handle, 0);
    core->start_banner_group = core->start_banner_handle.value->GetGroupData();
    DmaTransferDescriptor transfer;
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & range = core->start_banner_group.tiles;
        IndexedResourceTileUnit const * data = range.GetData();
        u32 tile = core->tiles.start_banner.GetTileIndex();
        u32 length = range.GetByteCount();
        HardwareDmaQueue & destination = *queue;
        transfer.SetCopy(data, OBJ_VRAM_TILES[tile], length);
        destination.PushBack(transfer);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourcePaletteRange const & range = core->start_banner_group.palettes;
        IndexedResourcePaletteBank const * data = range.GetData();
        u32 length = range.GetByteCount();
        HardwareDmaQueue & destination = *queue;
        DmaTransferDescriptor * command = &transfer;
        void * palette = OBJ_PLTT_BANKS[RoundIndicatorPalette];
        // Keep the Thumb argument order without emitting instructions.
        asm ("" : "+l"(command), "+l"(palette));
        command->SetCopy(data, palette, length);
        destination.PushBack(transfer);
    }

    DrawHarvestingMinigameFrame(core);
    while (core->phase == Playing) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->activity_state) {
        case Harvesting:
            HandleHarvestingRoundInput(core);
            ++core->press_interval_frames;
            ++countdown_frame;
            UpdateHarvestingCountdown(core, countdown_frame);
            if (countdown_frame == FramesPerSecond)
                countdown_frame = 0;
            if (core->action_active != 0)
                core->music_player_2.StartIfChangedOrPaused(HarvestingSound);
            break;
        case Recovering:
            core->TogglePause();
            if (!(GetHardwarePressedKeys(&core->state) & START_BUTTON)) {
                ++countdown_frame;
                UpdateHarvestingCountdown(core, countdown_frame);
                if (countdown_frame == FramesPerSecond)
                    countdown_frame = 0;
                if (core->harvest_succeeded == 0 && recovery_frame <= 32) {
                    effect_x_q8 += EffectMovement;
                    core->result_sprite_x = effect_x_q8 >> 8;
                }
                if (core->harvest_succeeded == 0 && recovery_frame == 33) {
                    core->force_idle_animation = 1;
                    core->animation_dirty = 1;
                    effect_x_q8 = InitialEffectX * 256;
                    core->result_sprite_x = InitialEffectX;
                }
                if (++recovery_frame == FramesPerSecond) {
                    recovery_frame = 0;
                    core->animation_dirty = 1;
                    core->activity_state = Harvesting;
                }
            }
            break;
        case Paused:
        case ResultPause:
            core->TogglePause();
            break;
        }
        DrawHarvestingMinigameFrame(core);
    }
}

asm_unified(
    ".text\n"
    ".align 2, 0\n"
    "thumb_func_start ShowHarvestingMinigameResults\n"
    "ShowHarvestingMinigameResults:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x10c\n"
    "mov sl, r0\n"
    "ldr r2, .Lharvesting_15_0240\n"
    "add r2, sl\n"
    "ldr r4, .Lharvesting_15_0244\n"
    "add r4, sl\n"
    "ldrb r0, [r4]\n"
    "ldr r3, .Lharvesting_15_0248\n"
    "add r3, sl\n"
    "ldrb r1, [r3]\n"
    "subs r0, r0, r1\n"
    "str r0, [r2]\n"
    "cmp r0, #0\n"
    "bge .Lharvesting_15_002a\n"
    "movs r0, #0\n"
    "str r0, [r2]\n"
    ".Lharvesting_15_002a:\n"
    "ldrb r0, [r4]\n"
    "str r0, [sp, #0x28]\n"
    "ldrb r0, [r3]\n"
    "str r0, [sp, #0x2c]\n"
    "ldr r0, [r2]\n"
    "str r0, [sp, #0x30]\n"
    "add r5, sp, #0x1c\n"
    "add r4, sp, #0x28\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #0xc\n"
    "bl memcpy\n"
    "add r0, sp, #0x10\n"
    "adds r1, r5, #0\n"
    "movs r2, #0xc\n"
    "bl memcpy\n"
    "movs r0, #0\n"
    "str r0, [sp, #0xcc]\n"
    "mov r0, sl\n"
    "bl GetHardwareDisplayState\n"
    "movs r2, #0xba\n"
    "lsls r2, r2, #5\n"
    "adds r1, r2, #0\n"
    "strh r1, [r4]\n"
    "strh r1, [r0]\n"
    "movs r5, #0x83\n"
    "lsls r5, r5, #3\n"
    "add r5, sl\n"
    "ldr r0, [r5]\n"
    "ldr r3, [sp, #0xcc]\n"
    "cmp r3, r0\n"
    "beq .Lharvesting_15_007a\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_007a\n"
    "movs r1, #3\n"
    "bl _._12UiStateOwner\n"
    ".Lharvesting_15_007a:\n"
    "movs r0, #0\n"
    "str r0, [r5]\n"
    "movs r0, #4\n"
    "bl __builtin_new\n"
    "adds r5, r0, #0\n"
    "add r0, sp, #0x28\n"
    "bl __17ObjTileCollection\n"
    "add r4, sp, #0x2c\n"
    "adds r0, r4, #0\n"
    "bl __20ObjPaletteCollection\n"
    "movs r0, #0\n"
    "str r0, [sp]\n"
    "add r6, sp, #0x28\n"
    "str r6, [sp, #4]\n"
    "str r4, [sp, #8]\n"
    "adds r0, r5, #0\n"
    "movs r1, #0\n"
    "movs r2, #0x18\n"
    "movs r3, #0\n"
    "bl __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection\n"
    "movs r6, #0x83\n"
    "lsls r6, r6, #3\n"
    "add r6, sl\n"
    "adds r5, r0, #0\n"
    "ldr r0, [r6]\n"
    "cmp r5, r0\n"
    "beq .Lharvesting_15_00c2\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_00c2\n"
    "movs r1, #3\n"
    "bl _._12UiStateOwner\n"
    ".Lharvesting_15_00c2:\n"
    "str r5, [r6]\n"
    "adds r0, r4, #0\n"
    "movs r1, #2\n"
    "bl _._20ObjPaletteCollection\n"
    "add r0, sp, #0x28\n"
    "movs r1, #2\n"
    "bl _._17ObjTileCollection\n"
    "movs r0, #0x83\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r0, [r0]\n"
    "mov sb, r0\n"
    "mov r0, sl\n"
    "bl GetHardwareCoreState\n"
    "mov r8, r0\n"
    "mov r0, sl\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r6, r0, #0\n"
    "mov r0, sl\n"
    "bl GetHardwareDisplayState\n"
    "adds r5, r0, #0\n"
    "mov r0, sl\n"
    "bl GetHardwareCommandList\n"
    "adds r4, r0, #0\n"
    "mov r0, sl\n"
    "bl GetHardwareInterruptList\n"
    "ldr r1, .Lharvesting_15_024c\n"
    "add r1, sl\n"
    "str r4, [sp]\n"
    "str r0, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "mov r0, sb\n"
    "mov r1, r8\n"
    "adds r2, r6, #0\n"
    "adds r3, r5, #0\n"
    "bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "ldr r1, .Lharvesting_15_0250\n"
    "add r1, sl\n"
    "ldr r1, [r1]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r7, #0x91\n"
    "lsls r7, r7, #3\n"
    "add r7, sl\n"
    "ldr r0, [r7]\n"
    "cmp r4, r0\n"
    "beq .Lharvesting_15_0142\n"
    "bl __builtin_delete\n"
    ".Lharvesting_15_0142:\n"
    "str r4, [r7]\n"
    "ldr r1, .Lharvesting_15_0254\n"
    "adds r0, r4, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "movs r1, #0\n"
    "movs r0, #0\n"
    "strh r0, [r4]\n"
    "strh r0, [r4, #2]\n"
    "strh r0, [r4, #4]\n"
    "strh r0, [r4, #6]\n"
    "strh r0, [r4, #8]\n"
    "str r0, [r4, #0xc]\n"
    "strb r1, [r4, #0x10]\n"
    "strb r1, [r4, #0x11]\n"
    "str r0, [r4, #0x14]\n"
    "strb r1, [r4, #0x18]\n"
    "ldr r5, .Lharvesting_15_0258\n"
    "add r5, sl\n"
    "ldr r0, [r5]\n"
    "cmp r4, r0\n"
    "beq .Lharvesting_15_017a\n"
    "bl __builtin_delete\n"
    ".Lharvesting_15_017a:\n"
    "str r4, [r5]\n"
    "movs r0, #0x60\n"
    "strh r0, [r4]\n"
    "movs r0, #0x75\n"
    "strh r0, [r4, #2]\n"
    "movs r6, #0xb8\n"
    "lsls r6, r6, #3\n"
    "add r6, sl\n"
    "ldr r1, [r6, #4]\n"
    "adds r0, r6, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r5]\n"
    "movs r0, #4\n"
    "strh r0, [r1, #4]\n"
    "ldr r0, [r5]\n"
    "movs r1, #1\n"
    "mov r8, r1\n"
    "mov r2, r8\n"
    "strb r2, [r0, #0x18]\n"
    "movs r5, #0x92\n"
    "lsls r5, r5, #3\n"
    "add r5, sl\n"
    "ldr r0, [r7]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "add r0, sp, #0x34\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "add r4, sp, #0x34\n"
    "adds r0, r4, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "ldm r4!, {r0, r3, r7}\n"
    "stm r5!, {r0, r3, r7}\n"
    "ldm r4!, {r1, r2, r3}\n"
    "stm r5!, {r1, r2, r3}\n"
    "ldm r4!, {r0, r7}\n"
    "stm r5!, {r0, r7}\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "movs r4, #0x93\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r6, #4]\n"
    "adds r0, r6, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_01fe\n"
    "ldrh r3, [r4, #4]\n"
    ".Lharvesting_15_01fe:\n"
    "adds r6, r5, #0\n"
    "lsls r2, r2, #5\n"
    "ldr r1, .Lharvesting_15_025c\n"
    "adds r2, r2, r1\n"
    "add r0, sp, #0x28\n"
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r2, sp, #0x28\n"
    "mov sb, r2\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_0260\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_022a\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0x28\n"
    "ldm r1!, {r3, r4, r5}\n"
    "stm r0!, {r3, r4, r5}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_022a:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "mov r6, sp\n"
    "adds r6, #0x6c\n"
    "str r6, [sp, #0xf8]\n"
    "mov r7, sp\n"
    "adds r7, #0x30\n"
    "str r7, [sp, #0xe8]\n"
    "b .Lharvesting_15_0330\n"
    ".align 2, 0\n"
    ".Lharvesting_15_0240: .word 0x604\n"
    ".Lharvesting_15_0244: .word 0x5fe\n"
    ".Lharvesting_15_0248: .word 0x5ff\n"
    ".Lharvesting_15_024c: .word 0x57c\n"
    ".Lharvesting_15_0250: .word 0x424\n"
    ".Lharvesting_15_0254: .word 0x1c9\n"
    ".Lharvesting_15_0258: .word 0x48c\n"
#if defined(REGION_JP)
    ".Lharvesting_15_025c: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_15_025c: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_15_0260:\n"
    "str r1, [sp, #0x104]\n"
    "mov r0, r8\n"
    "str r0, [sp, #0x58]\n"
    "ldr r0, [r6]\n"
    "subs r0, r1, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x54]\n"
    "add r1, sp, #0x58\n"
    "add r0, sp, #0x54\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_15_0278\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_0278:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0296\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_029a\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_029a\n"
    ".Lharvesting_15_0296:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_029a:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x108]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "mov r4, sp\n"
    "adds r4, #0x6c\n"
    "str r4, [sp, #0xf8]\n"
    "mov r5, sp\n"
    "adds r5, #0x30\n"
    "str r5, [sp, #0xe8]\n"
    "ldr r7, [sp, #0x104]\n"
    "cmp r2, r7\n"
    "beq .Lharvesting_15_02ce\n"
    ".Lharvesting_15_02b4:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_02c4\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_02c4:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x104]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_02b4\n"
    ".Lharvesting_15_02ce:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x58]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_15_02ea\n"
    "cmp r5, #0\n"
    "beq .Lharvesting_15_02e6\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_02e6:\n"
    "adds r5, #0x10\n"
    "b .Lharvesting_15_030c\n"
    ".Lharvesting_15_02ea:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_030a\n"
    ".Lharvesting_15_02f2:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_0302\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0302:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_02f2\n"
    ".Lharvesting_15_030a:\n"
    "adds r5, r2, #0\n"
    ".Lharvesting_15_030c:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_031c\n"
    ".Lharvesting_15_0316:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_0316\n"
    ".Lharvesting_15_031c:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0324\n"
    "bl free\n"
    ".Lharvesting_15_0324:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x108]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lharvesting_15_0330:\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0x94\n"
    "lsls r2, r2, #3\n"
    "add r2, sl\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_034a\n"
    "ldrh r3, [r2, #4]\n"
    ".Lharvesting_15_034a:\n"
    "adds r6, r4, #0\n"
    "add r0, sp, #0x28\n"
    "ldr r2, .Lharvesting_15_0378\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r0, sp, #0x28\n"
    "mov sb, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_037c\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_0370\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0x28\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0370:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lharvesting_15_0442\n"
#if defined(REGION_JP)
    ".Lharvesting_15_0378: .word 0x5000280\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lharvesting_15_0378: .word OBJ_PLTT + 4 * PLTT_SIZE_4BPP\n"
#endif
    ".Lharvesting_15_037c:\n"
    "str r1, [sp, #0x104]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x60]\n"
    "ldr r0, [r6]\n"
    "adds r5, r1, #0\n"
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x5c]\n"
    "add r1, sp, #0x60\n"
    "add r0, sp, #0x5c\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_15_0396\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_0396:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_03b4\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_03b8\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_03b8\n"
    ".Lharvesting_15_03b4:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_03b8:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x108]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "ldr r7, [sp, #0x104]\n"
    "cmp r2, r7\n"
    "beq .Lharvesting_15_03e0\n"
    ".Lharvesting_15_03c6:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_03d6\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_03d6:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x104]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_03c6\n"
    ".Lharvesting_15_03e0:\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x60]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_15_03fc\n"
    "cmp r5, #0\n"
    "beq .Lharvesting_15_03f8\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_03f8:\n"
    "adds r5, #0x10\n"
    "b .Lharvesting_15_041e\n"
    ".Lharvesting_15_03fc:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_041c\n"
    ".Lharvesting_15_0404:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_0414\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0414:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_0404\n"
    ".Lharvesting_15_041c:\n"
    "adds r5, r2, #0\n"
    ".Lharvesting_15_041e:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_042e\n"
    ".Lharvesting_15_0428:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_0428\n"
    ".Lharvesting_15_042e:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0436\n"
    "bl free\n"
    ".Lharvesting_15_0436:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x108]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lharvesting_15_0442:\n"
    "ldr r4, .Lharvesting_15_0504\n"
    "add r4, sl\n"
    "ldr r1, [r4]\n"
    "movs r0, #0x58\n"
    "strh r0, [r1]\n"
    "ldr r1, [r4]\n"
    "movs r0, #0x7d\n"
    "strh r0, [r1, #2]\n"
    "ldr r5, [r4]\n"
    "movs r6, #0xbb\n"
    "lsls r6, r6, #3\n"
    "add r6, sl\n"
    "ldr r1, [r6, #4]\n"
    "adds r0, r6, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r5, #6]\n"
    "ldr r0, [r4]\n"
    "movs r1, #1\n"
    "mov r8, r1\n"
    "mov r2, r8\n"
    "strb r2, [r0, #0x18]\n"
    "movs r4, #0xa6\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "movs r0, #0xa5\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r0, [r0]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "add r0, sp, #0x28\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "add r0, sp, #0x28\n"
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "add r0, sp, #0x28\n"
    "ldm r0!, {r3, r5, r7}\n"
    "stm r4!, {r3, r5, r7}\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "ldm r0!, {r5, r7}\n"
    "stm r4!, {r5, r7}\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "movs r4, #0xa7\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r6, #4]\n"
    "adds r0, r6, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_04ce\n"
    "ldrh r3, [r4, #4]\n"
    ".Lharvesting_15_04ce:\n"
    "adds r6, r5, #0\n"
    "lsls r2, r2, #5\n"
    "ldr r0, .Lharvesting_15_0508\n"
    "adds r2, r2, r0\n"
    "add r0, sp, #0x28\n"
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r1, sp, #0x28\n"
    "mov sb, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_050c\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_04fa\n"
    "adds r0, r1, #0\n"
    "add r1, sp, #0x28\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_04fa:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lharvesting_15_05ce\n"
    ".align 2, 0\n"
    ".Lharvesting_15_0504: .word 0x52c\n"
#if defined(REGION_JP)
    ".Lharvesting_15_0508: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_15_0508: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_15_050c:\n"
    "str r1, [sp, #0x104]\n"
    "mov r5, r8\n"
    "str r5, [sp, #0x68]\n"
    "ldr r0, [r6]\n"
    "adds r7, r1, #0\n"
    "subs r0, r7, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x64]\n"
    "add r1, sp, #0x68\n"
    "add r0, sp, #0x64\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_15_0526\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_0526:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0544\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_0548\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_0548\n"
    ".Lharvesting_15_0544:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_0548:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x108]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "b .Lharvesting_15_0566\n"
    ".Lharvesting_15_0552:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0562\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0562:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lharvesting_15_0566:\n"
    "ldr r0, [sp, #0x104]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_0552\n"
    "adds r5, r3, #0\n"
    "ldr r0, [sp, #0x68]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_15_0588\n"
    "cmp r5, #0\n"
    "beq .Lharvesting_15_0584\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0584:\n"
    "adds r5, #0x10\n"
    "b .Lharvesting_15_05aa\n"
    ".Lharvesting_15_0588:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_05a8\n"
    ".Lharvesting_15_0590:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_05a0\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_05a0:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_0590\n"
    ".Lharvesting_15_05a8:\n"
    "adds r5, r2, #0\n"
    ".Lharvesting_15_05aa:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_05ba\n"
    ".Lharvesting_15_05b4:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_05b4\n"
    ".Lharvesting_15_05ba:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_05c2\n"
    "bl free\n"
    ".Lharvesting_15_05c2:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x108]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lharvesting_15_05ce:\n"
    "movs r0, #0\n"
    "str r0, [sp, #0xc8]\n"
    "movs r1, #0xb9\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "str r1, [sp, #0xd0]\n"
    ".Lharvesting_15_05da:\n"
    "ldr r2, [sp, #0xc8]\n"
    "lsls r5, r2, #3\n"
    "movs r3, #0x89\n"
    "lsls r3, r3, #3\n"
    "adds r1, r5, r3\n"
    "add r1, sl\n"
    "movs r0, #0\n"
    "movs r2, #8\n"
    "bl FillHardwareDma3\n"
    "movs r0, #0\n"
    "add r1, sp, #0x28\n"
    "movs r2, #0\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "ldr r6, [sp, #0xc8]\n"
    "lsls r4, r6, #6\n"
    "adds r0, r4, r6\n"
    "lsls r6, r0, #2\n"
    "mov r7, sl\n"
    "adds r1, r6, r7\n"
    "add r0, sp, #0x6c\n"
    "movs r2, #4\n"
    "strh r2, [r0]\n"
    "movs r7, #2\n"
    "ldr r3, [sp, #0xf8]\n"
    "strh r7, [r3, #2]\n"
    "ldr r0, [sp, #0x6c]\n"
    "movs r2, #0x88\n"
    "lsls r2, r2, #1\n"
    "adds r1, r1, r2\n"
    "movs r2, #0\n"
    "bl Clear2DGfxBuffer\n"
    "str r5, [sp, #0xf4]\n"
    "ldr r3, [sp, #0xc8]\n"
    "cmp r3, #1\n"
    "beq .Lharvesting_15_065a\n"
    "add r0, sp, #0x28\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x20\n"
    "subs r2, r2, r0\n"
    "mov r5, sl\n"
    "adds r1, r6, r5\n"
    "movs r3, #5\n"
    "add r0, sp, #0x70\n"
    "movs r6, #4\n"
    "strh r6, [r0]\n"
    "strh r7, [r0, #2]\n"
    "ldr r0, [sp, #0x70]\n"
    "movs r5, #0x88\n"
    "lsls r5, r5, #1\n"
    "adds r1, r1, r5\n"
    "add r6, sp, #0x28\n"
    "str r6, [sp]\n"
    "movs r7, #0\n"
    "str r7, [sp, #4]\n"
    "str r3, [sp, #8]\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    "b .Lharvesting_15_068a\n"
    ".Lharvesting_15_065a:\n"
    "add r0, sp, #0x28\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x20\n"
    "subs r2, r2, r0\n"
    "movs r1, #7\n"
    "add r0, sp, #0x74\n"
    "movs r3, #4\n"
    "strh r3, [r0]\n"
    "movs r5, #2\n"
    "strh r5, [r0, #2]\n"
    "ldr r0, [sp, #0x74]\n"
    "add r6, sp, #0x28\n"
    "str r6, [sp]\n"
    "movs r7, #0\n"
    "str r7, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "movs r1, #0x85\n"
    "lsls r1, r1, #2\n"
    "add r1, sl\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    ".Lharvesting_15_068a:\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "ldr r0, [sp, #0xc8]\n"
    "adds r4, r4, r0\n"
    "lsls r4, r4, #2\n"
    "add r4, sl\n"
    "movs r1, #0x88\n"
    "lsls r1, r1, #1\n"
    "adds r4, r4, r1\n"
    "ldr r2, [sp, #0xd0]\n"
    "ldr r1, [r2, #4]\n"
    "adds r0, r2, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r3, [sp, #0xf4]\n"
    "adds r2, r3, r2\n"
    "lsls r2, r2, #5\n"
    "ldr r6, .Lharvesting_15_06ec\n"
    "adds r2, r2, r6\n"
    "add r0, sp, #0x30\n"
    "adds r1, r4, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "ldr r7, [sp, #0xe8]\n"
    "mov sb, r7\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_06f0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_06de\n"
    "adds r0, r1, #0\n"
    "adds r1, r7, #0\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_06de:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "ldr r5, [sp, #0xc8]\n"
    "adds r5, #1\n"
    "str r5, [sp, #0xf0]\n"
    "b .Lharvesting_15_07b8\n"
#if defined(REGION_JP)
    ".Lharvesting_15_06ec: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lharvesting_15_06ec: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_15_06f0:\n"
    "str r1, [sp, #0x104]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x7c]\n"
    "ldr r0, [r5]\n"
    "adds r6, r1, #0\n"
    "subs r0, r6, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x78]\n"
    "add r1, sp, #0x7c\n"
    "add r0, sp, #0x78\n"
    "cmp r4, #1\n"
    "bhs .Lharvesting_15_070a\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_070a:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0728\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_072c\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_072c\n"
    ".Lharvesting_15_0728:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_072c:\n"
    "adds r6, r0, #0\n"
    "str r6, [sp, #0x108]\n"
    "ldr r2, [r5]\n"
    "adds r3, r6, #0\n"
    "ldr r7, [sp, #0xc8]\n"
    "adds r7, #1\n"
    "str r7, [sp, #0xf0]\n"
    "b .Lharvesting_15_0750\n"
    ".Lharvesting_15_073c:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_074c\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_074c:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lharvesting_15_0750:\n"
    "ldr r0, [sp, #0x104]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_073c\n"
    "adds r6, r3, #0\n"
    "ldr r0, [sp, #0x7c]\n"
    "cmp r0, #1\n"
    "bne .Lharvesting_15_0772\n"
    "cmp r6, #0\n"
    "beq .Lharvesting_15_076e\n"
    "adds r0, r6, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_076e:\n"
    "adds r6, #0x10\n"
    "b .Lharvesting_15_0794\n"
    ".Lharvesting_15_0772:\n"
    "adds r3, r0, #0\n"
    "adds r2, r6, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0792\n"
    ".Lharvesting_15_077a:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_078a\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_078a:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_077a\n"
    ".Lharvesting_15_0792:\n"
    "adds r6, r2, #0\n"
    ".Lharvesting_15_0794:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_07a4\n"
    ".Lharvesting_15_079e:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_079e\n"
    ".Lharvesting_15_07a4:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_07ac\n"
    "bl free\n"
    ".Lharvesting_15_07ac:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x108]\n"
    "str r7, [r5]\n"
    "str r6, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lharvesting_15_07b8:\n"
    "ldr r0, [sp, #0xc8]\n"
    "cmp r0, #2\n"
    "beq .Lharvesting_15_07fa\n"
    "ldr r4, [sp, #0xf4]\n"
    "add r4, sl\n"
    "movs r1, #0x89\n"
    "lsls r1, r1, #3\n"
    "adds r4, r4, r1\n"
    "ldr r2, [sp, #0xd0]\n"
    "ldr r1, [r2, #4]\n"
    "adds r0, r2, #0\n"
    "bl GetObjTileIndex\n"
    "adds r3, r0, #0\n"
    "ldr r5, [sp, #0xf4]\n"
    "adds r3, r3, r5\n"
    "ldr r6, [sp, #0xc8]\n"
    "lsls r2, r6, #4\n"
    "adds r2, #0x6d\n"
    "movs r7, #2\n"
    "str r7, [sp]\n"
    "movs r0, #0\n"
    "str r0, [sp, #4]\n"
    "str r7, [sp, #8]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0xc]\n"
    "add r0, sp, #0x80\n"
    "movs r1, #0x68\n"
    "bl InitializeMosaicSpriteOam\n"
    "ldr r0, [sp, #0x80]\n"
    "ldr r1, [sp, #0x84]\n"
    "b .Lharvesting_15_082a\n"
    ".Lharvesting_15_07fa:\n"
    "movs r4, #0x8b\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r2, [sp, #0xd0]\n"
    "ldr r1, [r2, #4]\n"
    "adds r0, r2, #0\n"
    "bl GetObjTileIndex\n"
    "adds r3, r0, #0\n"
    "adds r3, #0x10\n"
    "ldr r5, [sp, #0xc8]\n"
    "str r5, [sp]\n"
    "movs r6, #0\n"
    "str r6, [sp, #4]\n"
    "str r5, [sp, #8]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0xc]\n"
    "add r0, sp, #0x88\n"
    "movs r1, #0xb8\n"
    "movs r2, #0x8d\n"
    "bl InitializeMosaicSpriteOam\n"
    "ldr r0, [sp, #0x88]\n"
    "ldr r1, [sp, #0x8c]\n"
    ".Lharvesting_15_082a:\n"
    "str r0, [r4]\n"
    "str r1, [r4, #4]\n"
    "ldr r7, [sp, #0xf0]\n"
    "str r7, [sp, #0xc8]\n"
    "adds r0, r7, #0\n"
    "cmp r0, #2\n"
    "bgt .Lharvesting_15_083a\n"
    "b .Lharvesting_15_05da\n"
    ".Lharvesting_15_083a:\n"
    "ldr r0, .Lharvesting_15_087c\n"
    "add r0, sl\n"
    "movs r1, #0xc0\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "ldr r0, [r0]\n"
    "ldrb r1, [r1]\n"
    "cmp r0, r1\n"
    "bge .Lharvesting_15_0880\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "movs r1, #0x87\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "ldr r1, [r1]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r5, r0, #0\n"
    "movs r4, #0xaa\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r0, [r4]\n"
    "cmp r5, r0\n"
    "beq .Lharvesting_15_0876\n"
    "bl __builtin_delete\n"
    ".Lharvesting_15_0876:\n"
    "str r5, [r4]\n"
    "b .Lharvesting_15_08b4\n"
    ".align 2, 0\n"
    ".Lharvesting_15_087c: .word 0x604\n"
    ".Lharvesting_15_0880:\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "ldr r1, .Lharvesting_15_09ac\n"
    "add r1, sl\n"
    "ldr r1, [r1]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r5, r0, #0\n"
    "movs r4, #0xaa\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r0, [r4]\n"
    "cmp r5, r0\n"
    "beq .Lharvesting_15_08a8\n"
    "bl __builtin_delete\n"
    ".Lharvesting_15_08a8:\n"
    "str r5, [r4]\n"
    "movs r1, #0xc2\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    ".Lharvesting_15_08b4:\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "movs r1, #0\n"
    "movs r0, #0\n"
    "strh r0, [r4]\n"
    "strh r0, [r4, #2]\n"
    "strh r0, [r4, #4]\n"
    "strh r0, [r4, #6]\n"
    "strh r0, [r4, #8]\n"
    "str r0, [r4, #0xc]\n"
    "strb r1, [r4, #0x10]\n"
    "strb r1, [r4, #0x11]\n"
    "str r0, [r4, #0x14]\n"
    "strb r1, [r4, #0x18]\n"
    "ldr r7, .Lharvesting_15_09b0\n"
    "add r7, sl\n"
    "ldr r0, [r7]\n"
    "cmp r4, r0\n"
    "beq .Lharvesting_15_08e2\n"
    "bl __builtin_delete\n"
    ".Lharvesting_15_08e2:\n"
    "str r4, [r7]\n"
    "movs r6, #0xaa\n"
    "lsls r6, r6, #3\n"
    "add r6, sl\n"
    "ldr r0, [r6]\n"
    "movs r1, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "ldr r0, [r7]\n"
    "movs r1, #0x40\n"
    "strh r1, [r0]\n"
    "ldr r0, [r7]\n"
    "strh r1, [r0, #2]\n"
    "ldr r4, [r7]\n"
    "movs r5, #0xbc\n"
    "lsls r5, r5, #3\n"
    "add r5, sl\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r7]\n"
    "movs r0, #7\n"
    "strh r0, [r1, #4]\n"
    "ldr r0, [r7]\n"
    "movs r1, #1\n"
    "mov r8, r1\n"
    "mov r2, r8\n"
    "strb r2, [r0, #0x18]\n"
    "movs r4, #0xab\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r0, [r6]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "add r0, sp, #0x30\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "ldr r0, [sp, #0xe8]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "ldr r0, [sp, #0xe8]\n"
    "ldm r0!, {r3, r6, r7}\n"
    "stm r4!, {r3, r6, r7}\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "ldm r0!, {r6, r7}\n"
    "stm r4!, {r6, r7}\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r4, #0xac\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0978\n"
    "ldrh r3, [r4, #4]\n"
    ".Lharvesting_15_0978:\n"
    "lsls r2, r2, #5\n"
    "ldr r0, .Lharvesting_15_09b4\n"
    "adds r2, r2, r0\n"
    "ldr r0, [sp, #0xe8]\n"
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "ldr r1, [sp, #0xe8]\n"
    "mov sb, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_09b8\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_09a2\n"
    "adds r0, r1, #0\n"
    "ldr r1, [sp, #0xe8]\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_09a2:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lharvesting_15_0a7c\n"
    ".align 2, 0\n"
    ".Lharvesting_15_09ac: .word 0x434\n"
    ".Lharvesting_15_09b0: .word 0x554\n"
#if defined(REGION_JP)
    ".Lharvesting_15_09b4: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_15_09b4: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_15_09b8:\n"
    "str r1, [sp, #0x104]\n"
    "add r1, sp, #0x94\n"
    "mov r5, r8\n"
    "str r5, [r1]\n"
    "ldr r0, [r6]\n"
    "ldr r7, [sp, #0x104]\n"
    "subs r0, r7, r0\n"
    "asrs r4, r0, #4\n"
    "add r0, sp, #0x90\n"
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
    "bhs .Lharvesting_15_09d4\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_09d4:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_09f2\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_09f6\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_09f6\n"
    ".Lharvesting_15_09f2:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_09f6:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x108]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "b .Lharvesting_15_0a14\n"
    ".Lharvesting_15_0a00:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0a10\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0a10:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lharvesting_15_0a14:\n"
    "ldr r0, [sp, #0x104]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_0a00\n"
    "adds r5, r3, #0\n"
    "ldr r1, [sp, #0x94]\n"
    "cmp r1, #1\n"
    "bne .Lharvesting_15_0a36\n"
    "cmp r5, #0\n"
    "beq .Lharvesting_15_0a32\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0a32:\n"
    "adds r5, #0x10\n"
    "b .Lharvesting_15_0a58\n"
    ".Lharvesting_15_0a36:\n"
    "adds r3, r1, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0a56\n"
    ".Lharvesting_15_0a3e:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_0a4e\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0a4e:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_0a3e\n"
    ".Lharvesting_15_0a56:\n"
    "adds r5, r2, #0\n"
    ".Lharvesting_15_0a58:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_0a68\n"
    ".Lharvesting_15_0a62:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_0a62\n"
    ".Lharvesting_15_0a68:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0a70\n"
    "bl free\n"
    ".Lharvesting_15_0a70:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x108]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lharvesting_15_0a7c:\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xad\n"
    "lsls r2, r2, #3\n"
    "add r2, sl\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_0a96\n"
    "ldrh r3, [r2, #4]\n"
    ".Lharvesting_15_0a96:\n"
    "adds r6, r4, #0\n"
    "add r0, sp, #0x30\n"
    "ldr r2, .Lharvesting_15_0ac4\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "ldr r0, [sp, #0xe8]\n"
    "mov sb, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_0ac8\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_0abc\n"
    "adds r0, r1, #0\n"
    "ldr r1, [sp, #0xe8]\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0abc:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lharvesting_15_0b90\n"
#if defined(REGION_JP)
    ".Lharvesting_15_0ac4: .word 0x50002e0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lharvesting_15_0ac4: .word OBJ_PLTT + 7 * PLTT_SIZE_4BPP\n"
#endif
    ".Lharvesting_15_0ac8:\n"
    "str r1, [sp, #0x104]\n"
    "movs r0, #1\n"
    "add r1, sp, #0x9c\n"
    "str r0, [r1]\n"
    "ldr r0, [r6]\n"
    "ldr r5, [sp, #0x104]\n"
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
    "add r0, sp, #0x98\n"
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
    "bhs .Lharvesting_15_0ae4\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_0ae4:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0b02\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_0b06\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_0b06\n"
    ".Lharvesting_15_0b02:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_0b06:\n"
    "adds r5, r0, #0\n"
    "str r5, [sp, #0x108]\n"
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "ldr r7, [sp, #0x104]\n"
    "cmp r2, r7\n"
    "beq .Lharvesting_15_0b2e\n"
    ".Lharvesting_15_0b14:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0b24\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0b24:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x104]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_0b14\n"
    ".Lharvesting_15_0b2e:\n"
    "adds r5, r3, #0\n"
    "ldr r1, [sp, #0x9c]\n"
    "cmp r1, #1\n"
    "bne .Lharvesting_15_0b4a\n"
    "cmp r5, #0\n"
    "beq .Lharvesting_15_0b46\n"
    "adds r0, r5, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0b46:\n"
    "adds r5, #0x10\n"
    "b .Lharvesting_15_0b6c\n"
    ".Lharvesting_15_0b4a:\n"
    "adds r3, r1, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0b6a\n"
    ".Lharvesting_15_0b52:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_0b62\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0b62:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_0b52\n"
    ".Lharvesting_15_0b6a:\n"
    "adds r5, r2, #0\n"
    ".Lharvesting_15_0b6c:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_0b7c\n"
    ".Lharvesting_15_0b76:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_0b76\n"
    ".Lharvesting_15_0b7c:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0b84\n"
    "bl free\n"
    ".Lharvesting_15_0b84:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x108]\n"
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lharvesting_15_0b90:\n"
    "movs r0, #0xaf\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r2, .Lharvesting_15_0bc4\n"
    "movs r1, #0xcd\n"
    "bl SetVolume__23HardwareMusicPlayerSlotUsUs\n"
    "mov r0, sl\n"
    "bl DrawHarvestingMinigameFrame\n"
    "movs r0, #0\n"
    "str r0, [sp, #0xd4]\n"
    "movs r1, #0\n"
    "str r1, [sp, #0xd8]\n"
    "ldr r1, [sp, #0xe8]\n"
    "movs r2, #0\n"
    "adds r0, r1, #0\n"
    "adds r0, #8\n"
    ".Lharvesting_15_0bb4:\n"
    "str r2, [r0]\n"
    "subs r0, #4\n"
    "cmp r0, r1\n"
    "bge .Lharvesting_15_0bb4\n"
    "movs r2, #0\n"
    "str r2, [sp, #0xdc]\n"
    "b .Lharvesting_15_118c\n"
    ".align 2, 0\n"
    ".Lharvesting_15_0bc4: .word 0xffff\n"
    ".Lharvesting_15_0bc8:\n"
    "mov r0, sl\n"
    "bl UpdateHardwareFrame\n"
    "mov r0, sl\n"
    "bl UpdateHardwareInput\n"
    "movs r1, #0xb5\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "ldr r0, [r1]\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_0bf4\n"
    "ldr r3, [sp, #0xd4]\n"
    "adds r3, #1\n"
    "str r3, [sp, #0xd4]\n"
    "cmp r3, #0x78\n"
    "beq .Lharvesting_15_0bec\n"
    "b .Lharvesting_15_1186\n"
    ".Lharvesting_15_0bec:\n"
    "movs r4, #0\n"
    "str r4, [sp, #0xd4]\n"
    "movs r0, #1\n"
    "b .Lharvesting_15_1184\n"
    ".Lharvesting_15_0bf4:\n"
    "mov r0, sl\n"
    "bl GetHardwareRepeatedKeys\n"
    "str r0, [sp, #0xe0]\n"
    "movs r4, #0x83\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r0, [r4]\n"
    "bl GetState__C12UiStateOwner\n"
    "adds r7, r0, #0\n"
    "ldr r4, [r4]\n"
    "mov sb, r4\n"
    "mov r0, sl\n"
    "bl GetHardwareCoreState\n"
    "mov r8, r0\n"
    "mov r0, sl\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r6, r0, #0\n"
    "mov r0, sl\n"
    "bl GetHardwareDisplayState\n"
    "adds r5, r0, #0\n"
    "mov r0, sl\n"
    "bl GetHardwareCommandList\n"
    "adds r4, r0, #0\n"
    "mov r0, sl\n"
    "bl GetHardwareInterruptList\n"
    "ldr r1, .Lharvesting_15_0c58\n"
    "add r1, sl\n"
    "str r4, [sp]\n"
    "str r0, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "mov r0, sb\n"
    "mov r1, r8\n"
    "adds r2, r6, #0\n"
    "adds r3, r5, #0\n"
    "bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "cmp r0, #6\n"
    "bhi .Lharvesting_15_0ca8\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lharvesting_15_0c5c\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lharvesting_15_0c58: .word 0x57c\n"
    ".Lharvesting_15_0c5c: .word .Lharvesting_15_0c60\n"
#if defined(REGION_JP)
    ".Lharvesting_15_0c60: .word .Lharvesting_15_0c7c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_15_0c60:\n"
    ".word .Lharvesting_15_0c7c\n"
#endif
    ".word .Lharvesting_15_0ca8\n"
    ".word .Lharvesting_15_0ca8\n"
    ".word .Lharvesting_15_0c8a\n"
    ".word .Lharvesting_15_0ca8\n"
    ".word .Lharvesting_15_0ca8\n"
    ".word .Lharvesting_15_0ca8\n"
    ".Lharvesting_15_0c7c:\n"
    "movs r0, #0x83\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r0, [r0]\n"
    "bl OpenUiWindow\n"
    "b .Lharvesting_15_0ca8\n"
    ".Lharvesting_15_0c8a:\n"
    "cmp r7, #1\n"
    "bne .Lharvesting_15_0ca8\n"
    "movs r4, #0x83\n"
    "lsls r4, r4, #3\n"
    "add r4, sl\n"
    "ldr r0, [r4]\n"
    "ldr r1, .Lharvesting_15_0cc0\n"
    "bl SetUiWindowText\n"
    "ldr r0, [r4]\n"
    "bl DisableResume__C12UiStateOwner\n"
    "ldr r0, .Lharvesting_15_0cc4\n"
    "add r0, sl\n"
    "strb r7, [r0]\n"
    ".Lharvesting_15_0ca8:\n"
    "movs r0, #0xb5\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r0, [r0]\n"
    "cmp r0, #2\n"
    "bne .Lharvesting_15_0cb6\n"
    "b .Lharvesting_15_1114\n"
    ".Lharvesting_15_0cb6:\n"
    "cmp r0, #2\n"
    "bgt .Lharvesting_15_0cc8\n"
    "cmp r0, #1\n"
    "beq .Lharvesting_15_0cd0\n"
    "b .Lharvesting_15_1186\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lharvesting_15_0cc0: .word gText_HarvestSpriteMiniGame_Harvest_ScoreSummary\n"
    ".Lharvesting_15_0cc4: .word 0x60b\n"
    ".Lharvesting_15_0cc8:\n"
    "cmp r0, #3\n"
    "bne .Lharvesting_15_0cce\n"
    "b .Lharvesting_15_1164\n"
    ".Lharvesting_15_0cce:\n"
    "b .Lharvesting_15_1186\n"
    ".Lharvesting_15_0cd0:\n"
    "ldr r0, .Lharvesting_15_0d70\n"
    "add r0, sl\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_0cdc\n"
    "b .Lharvesting_15_1186\n"
    ".Lharvesting_15_0cdc:\n"
    "ldr r5, [sp, #0xcc]\n"
    "adds r5, #1\n"
    "str r5, [sp, #0xcc]\n"
    "ldr r6, [sp, #0xdc]\n"
    "lsls r6, r6, #2\n"
    "str r6, [sp, #0x100]\n"
    "cmp r5, #0x14\n"
    "beq .Lharvesting_15_0cee\n"
    "b .Lharvesting_15_0ecc\n"
    ".Lharvesting_15_0cee:\n"
    "movs r7, #0\n"
    "str r7, [sp, #0xcc]\n"
    "ldr r0, [sp, #0xe8]\n"
    "adds r4, r0, r6\n"
    "ldr r0, [r4]\n"
    "adds r0, #1\n"
    "str r0, [r4]\n"
    "movs r0, #0xb0\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "movs r1, #0x6a\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "ldr r0, [r4]\n"
    "add r1, sp, #0x28\n"
    "movs r2, #0\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "ldr r1, [sp, #0xdc]\n"
    "lsls r4, r1, #6\n"
    "adds r0, r4, r1\n"
    "lsls r5, r0, #2\n"
    "mov r2, sl\n"
    "adds r1, r5, r2\n"
    "add r0, sp, #0xa0\n"
    "movs r6, #4\n"
    "movs r7, #2\n"
    "strh r6, [r0]\n"
    "strh r7, [r0, #2]\n"
    "ldr r0, [r0]\n"
    "movs r3, #0x88\n"
    "lsls r3, r3, #1\n"
    "adds r1, r1, r3\n"
    "movs r2, #0\n"
    "bl Clear2DGfxBuffer\n"
    "ldr r0, [sp, #0xdc]\n"
    "cmp r0, #1\n"
    "beq .Lharvesting_15_0d74\n"
    "add r0, sp, #0x28\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x20\n"
    "subs r2, r2, r0\n"
    "mov r3, sl\n"
    "adds r1, r5, r3\n"
    "movs r3, #5\n"
    "add r0, sp, #0xa4\n"
    "strh r6, [r0]\n"
    "strh r7, [r0, #2]\n"
    "ldr r0, [r0]\n"
    "movs r5, #0x88\n"
    "lsls r5, r5, #1\n"
    "adds r1, r1, r5\n"
    "add r6, sp, #0x28\n"
    "str r6, [sp]\n"
    "ldr r7, [sp, #0xcc]\n"
    "str r7, [sp, #4]\n"
    "str r3, [sp, #8]\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    "b .Lharvesting_15_0da0\n"
    ".align 2, 0\n"
    ".Lharvesting_15_0d70: .word 0x60b\n"
    ".Lharvesting_15_0d74:\n"
    "add r0, sp, #0x28\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x20\n"
    "subs r2, r2, r0\n"
    "movs r3, #7\n"
    "add r0, sp, #0xa8\n"
    "strh r6, [r0]\n"
    "strh r7, [r0, #2]\n"
    "ldr r0, [r0]\n"
    "movs r1, #0x85\n"
    "lsls r1, r1, #2\n"
    "add r1, sl\n"
    "add r5, sp, #0x28\n"
    "str r5, [sp]\n"
    "ldr r6, [sp, #0xcc]\n"
    "str r6, [sp, #4]\n"
    "str r3, [sp, #8]\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    ".Lharvesting_15_0da0:\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "ldr r7, [sp, #0xdc]\n"
    "adds r4, r4, r7\n"
    "lsls r4, r4, #2\n"
    "add r4, sl\n"
    "movs r0, #0x88\n"
    "lsls r0, r0, #1\n"
    "adds r4, r4, r0\n"
    "movs r0, #0xb9\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "lsls r2, r7, #3\n"
    "adds r2, r2, r0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "lsls r2, r2, #5\n"
    "ldr r1, .Lharvesting_15_0e00\n"
    "adds r2, r2, r1\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r4, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "add r2, sp, #0x3c\n"
    "mov sb, r2\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "mov r3, sb\n"
    "str r3, [sp, #0xec]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_0e04\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_0df8\n"
    "adds r0, r1, #0\n"
    "adds r1, r3, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0df8:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lharvesting_15_0ecc\n"
#if defined(REGION_JP)
    ".Lharvesting_15_0e00: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lharvesting_15_0e00: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_15_0e04:\n"
    "str r1, [sp, #0x104]\n"
    "movs r0, #1\n"
    "add r1, sp, #0xb0\n"
    "str r0, [r1]\n"
    "ldr r0, [r5]\n"
    "ldr r2, [sp, #0x104]\n"
    "subs r0, r2, r0\n"
    "asrs r4, r0, #4\n"
    "add r0, sp, #0xac\n"
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
    "bhs .Lharvesting_15_0e20\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_0e20:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0e3e\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_0e42\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_0e42\n"
    ".Lharvesting_15_0e3e:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_0e42:\n"
    "adds r6, r0, #0\n"
    "str r6, [sp, #0x108]\n"
    "ldr r2, [r5]\n"
    "adds r3, r6, #0\n"
    "ldr r4, [sp, #0x104]\n"
    "cmp r2, r4\n"
    "beq .Lharvesting_15_0e6a\n"
    ".Lharvesting_15_0e50:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0e60\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0e60:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r6, [sp, #0x104]\n"
    "cmp r2, r6\n"
    "bne .Lharvesting_15_0e50\n"
    ".Lharvesting_15_0e6a:\n"
    "adds r6, r3, #0\n"
    "ldr r1, [sp, #0xb0]\n"
    "cmp r1, #1\n"
    "bne .Lharvesting_15_0e86\n"
    "cmp r6, #0\n"
    "beq .Lharvesting_15_0e82\n"
    "adds r0, r6, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0e82:\n"
    "adds r6, #0x10\n"
    "b .Lharvesting_15_0ea8\n"
    ".Lharvesting_15_0e86:\n"
    "adds r3, r1, #0\n"
    "adds r2, r6, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_0ea6\n"
    ".Lharvesting_15_0e8e:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_0e9e\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_0e9e:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_0e8e\n"
    ".Lharvesting_15_0ea6:\n"
    "adds r6, r2, #0\n"
    ".Lharvesting_15_0ea8:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_0eb8\n"
    ".Lharvesting_15_0eb2:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_0eb2\n"
    ".Lharvesting_15_0eb8:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_0ec0\n"
    "bl free\n"
    ".Lharvesting_15_0ec0:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r1, [sp, #0x108]\n"
    "str r1, [r5]\n"
    "str r6, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lharvesting_15_0ecc:\n"
    "ldr r2, [sp, #0xe8]\n"
    "ldr r3, [sp, #0x100]\n"
    "adds r0, r2, r3\n"
    "adds r1, r3, #0\n"
    "add r1, sp\n"
    "adds r1, #0x10\n"
    "ldr r2, [r0]\n"
    "ldr r0, [r1]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_0ee6\n"
    "ldr r4, [sp, #0xdc]\n"
    "adds r4, #1\n"
    "str r4, [sp, #0xdc]\n"
    ".Lharvesting_15_0ee6:\n"
    "movs r0, #9\n"
    "ldr r5, [sp, #0xe0]\n"
    "ands r0, r5\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_0ef2\n"
    "b .Lharvesting_15_10f0\n"
    ".Lharvesting_15_0ef2:\n"
    "movs r6, #0\n"
    "str r6, [sp, #0xc8]\n"
    "mov r7, sp\n"
    "adds r7, #0x3c\n"
    "str r7, [sp, #0xec]\n"
    "mov r0, sp\n"
    "adds r0, #0xb4\n"
    "str r0, [sp, #0xfc]\n"
    "mov r1, sp\n"
    "adds r1, #0xb8\n"
    "str r1, [sp, #0xe4]\n"
    ".Lharvesting_15_0f08:\n"
    "ldr r2, [sp, #0xc8]\n"
    "lsls r0, r2, #2\n"
    "ldr r3, [sp, #0xe8]\n"
    "adds r1, r3, r0\n"
    "add r0, sp\n"
    "adds r0, #0x10\n"
    "ldr r0, [r0]\n"
    "str r0, [r1]\n"
    "add r1, sp, #0x28\n"
    "movs r2, #0\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "ldr r5, [sp, #0xc8]\n"
    "lsls r4, r5, #6\n"
    "adds r0, r4, r5\n"
    "lsls r5, r0, #2\n"
    "mov r6, sl\n"
    "adds r1, r5, r6\n"
    "add r0, sp, #0xb4\n"
    "movs r7, #4\n"
    "strh r7, [r0]\n"
    "movs r3, #2\n"
    "ldr r2, [sp, #0xfc]\n"
    "strh r3, [r2, #2]\n"
    "ldr r0, [r0]\n"
    "movs r6, #0x88\n"
    "lsls r6, r6, #1\n"
    "adds r1, r1, r6\n"
    "movs r2, #0\n"
    "bl Clear2DGfxBuffer\n"
    "ldr r7, [sp, #0xc8]\n"
    "cmp r7, #1\n"
    "beq .Lharvesting_15_0f82\n"
    "add r0, sp, #0x28\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x20\n"
    "subs r2, r2, r0\n"
    "mov r0, sl\n"
    "adds r1, r5, r0\n"
    "movs r3, #5\n"
    "movs r6, #4\n"
    "ldr r5, [sp, #0xe4]\n"
    "strh r6, [r5]\n"
    "movs r7, #2\n"
    "strh r7, [r5, #2]\n"
    "ldr r0, [r5]\n"
    "movs r5, #0x88\n"
    "lsls r5, r5, #1\n"
    "adds r1, r1, r5\n"
    "add r6, sp, #0x28\n"
    "str r6, [sp]\n"
    "movs r7, #0\n"
    "str r7, [sp, #4]\n"
    "str r3, [sp, #8]\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    "b .Lharvesting_15_0fb2\n"
    ".Lharvesting_15_0f82:\n"
    "add r0, sp, #0x28\n"
    "bl strlen\n"
    "lsls r0, r0, #3\n"
    "movs r2, #0x20\n"
    "subs r2, r2, r0\n"
    "movs r1, #7\n"
    "add r0, sp, #0xbc\n"
    "movs r3, #4\n"
    "strh r3, [r0]\n"
    "movs r5, #2\n"
    "strh r5, [r0, #2]\n"
    "ldr r0, [r0]\n"
    "add r6, sp, #0x28\n"
    "str r6, [sp]\n"
    "movs r7, #0\n"
    "str r7, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "movs r1, #0x85\n"
    "lsls r1, r1, #2\n"
    "add r1, sl\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    ".Lharvesting_15_0fb2:\n"
    "mov r0, sl\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "ldr r0, [sp, #0xc8]\n"
    "adds r4, r4, r0\n"
    "lsls r4, r4, #2\n"
    "add r4, sl\n"
    "movs r1, #0x88\n"
    "lsls r1, r1, #1\n"
    "adds r4, r4, r1\n"
    "movs r0, #0xb9\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "ldr r3, [sp, #0xc8]\n"
    "lsls r2, r3, #3\n"
    "adds r2, r2, r0\n"
    "lsls r2, r2, #5\n"
    "ldr r6, .Lharvesting_15_1018\n"
    "adds r2, r2, r6\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r4, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "ldr r7, [sp, #0xec]\n"
    "mov sb, r7\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lharvesting_15_101c\n"
    "cmp r1, #0\n"
    "beq .Lharvesting_15_1008\n"
    "adds r0, r1, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_1008:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "ldr r5, [sp, #0xc8]\n"
    "adds r5, #1\n"
    "str r5, [sp, #0xf0]\n"
    "b .Lharvesting_15_10e6\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lharvesting_15_1018: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lharvesting_15_1018: .word OBJ_VRAM0\n"
#endif
    ".Lharvesting_15_101c:\n"
    "str r1, [sp, #0x104]\n"
    "movs r0, #1\n"
    "add r1, sp, #0xc4\n"
    "str r0, [r1]\n"
    "ldr r0, [r5]\n"
    "ldr r6, [sp, #0x104]\n"
    "subs r0, r6, r0\n"
    "asrs r4, r0, #4\n"
    "add r0, sp, #0xc0\n"
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
    "bhs .Lharvesting_15_1038\n"
    "adds r0, r1, #0\n"
    ".Lharvesting_15_1038:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_1056\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_105a\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lharvesting_15_105a\n"
    ".Lharvesting_15_1056:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lharvesting_15_105a:\n"
    "adds r6, r0, #0\n"
    "str r6, [sp, #0x108]\n"
    "ldr r2, [r5]\n"
    "adds r3, r6, #0\n"
    "ldr r7, [sp, #0xc8]\n"
    "adds r7, #1\n"
    "str r7, [sp, #0xf0]\n"
    "b .Lharvesting_15_107e\n"
    ".Lharvesting_15_106a:\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_107a\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_107a:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lharvesting_15_107e:\n"
    "ldr r0, [sp, #0x104]\n"
    "cmp r2, r0\n"
    "bne .Lharvesting_15_106a\n"
    "adds r6, r3, #0\n"
    "ldr r1, [sp, #0xc4]\n"
    "cmp r1, #1\n"
    "bne .Lharvesting_15_10a0\n"
    "cmp r6, #0\n"
    "beq .Lharvesting_15_109c\n"
    "adds r0, r6, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_109c:\n"
    "adds r6, #0x10\n"
    "b .Lharvesting_15_10c2\n"
    ".Lharvesting_15_10a0:\n"
    "adds r3, r1, #0\n"
    "adds r2, r6, #0\n"
    "cmp r3, #0\n"
    "beq .Lharvesting_15_10c0\n"
    ".Lharvesting_15_10a8:\n"
    "cmp r2, #0\n"
    "beq .Lharvesting_15_10b8\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lharvesting_15_10b8:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lharvesting_15_10a8\n"
    ".Lharvesting_15_10c0:\n"
    "adds r6, r2, #0\n"
    ".Lharvesting_15_10c2:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lharvesting_15_10d2\n"
    ".Lharvesting_15_10cc:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lharvesting_15_10cc\n"
    ".Lharvesting_15_10d2:\n"
    "cmp r0, #0\n"
    "beq .Lharvesting_15_10da\n"
    "bl free\n"
    ".Lharvesting_15_10da:\n"
    "ldr r0, [sp, #0x108]\n"
    "add r0, r8\n"
    "ldr r7, [sp, #0x108]\n"
    "str r7, [r5]\n"
    "str r6, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lharvesting_15_10e6:\n"
    "ldr r0, [sp, #0xf0]\n"
    "str r0, [sp, #0xc8]\n"
    "cmp r0, #2\n"
    "bgt .Lharvesting_15_10f0\n"
    "b .Lharvesting_15_0f08\n"
    ".Lharvesting_15_10f0:\n"
    "ldr r1, [sp, #0x30]\n"
    "ldr r0, [sp, #0x10]\n"
    "cmp r1, r0\n"
    "bne .Lharvesting_15_1186\n"
    "ldr r2, [sp, #0xe8]\n"
    "ldr r1, [r2, #4]\n"
    "ldr r0, [sp, #0x14]\n"
    "cmp r1, r0\n"
    "bne .Lharvesting_15_1186\n"
    "ldr r1, [r2, #8]\n"
    "ldr r0, [sp, #0x18]\n"
    "cmp r1, r0\n"
    "bne .Lharvesting_15_1186\n"
    "movs r1, #0xb5\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "movs r0, #2\n"
    "b .Lharvesting_15_1184\n"
    ".Lharvesting_15_1114:\n"
    "ldr r3, [sp, #0xd8]\n"
    "adds r3, #1\n"
    "str r3, [sp, #0xd8]\n"
    "cmp r3, #0x3c\n"
    "bne .Lharvesting_15_1150\n"
    "ldr r1, .Lharvesting_15_1140\n"
    "add r1, sl\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "movs r0, #0xc2\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_1144\n"
    "movs r0, #0xb0\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "movs r1, #0xb7\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "b .Lharvesting_15_1150\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lharvesting_15_1140: .word 0x60c\n"
    ".Lharvesting_15_1144:\n"
    "movs r0, #0xb0\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "movs r1, #0xb6\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    ".Lharvesting_15_1150:\n"
    "ldr r4, [sp, #0xd8]\n"
    "cmp r4, #0xf0\n"
    "bne .Lharvesting_15_1186\n"
    "movs r5, #0\n"
    "str r5, [sp, #0xd8]\n"
    "movs r1, #0xb5\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "movs r0, #3\n"
    "b .Lharvesting_15_1184\n"
    ".Lharvesting_15_1164:\n"
    "ldr r6, [sp, #0xd8]\n"
    "adds r6, #1\n"
    "str r6, [sp, #0xd8]\n"
    "movs r0, #9\n"
    "ldr r7, [sp, #0xe0]\n"
    "ands r0, r7\n"
    "cmp r0, #0\n"
    "bne .Lharvesting_15_117c\n"
    "movs r0, #0x96\n"
    "lsls r0, r0, #2\n"
    "cmp r6, r0\n"
    "bne .Lharvesting_15_1186\n"
    ".Lharvesting_15_117c:\n"
    "movs r1, #0xb4\n"
    "lsls r1, r1, #3\n"
    "add r1, sl\n"
    "movs r0, #5\n"
    ".Lharvesting_15_1184:\n"
    "str r0, [r1]\n"
    ".Lharvesting_15_1186:\n"
    "mov r0, sl\n"
    "bl DrawHarvestingMinigameFrame\n"
    ".Lharvesting_15_118c:\n"
    "movs r0, #0xb4\n"
    "lsls r0, r0, #3\n"
    "add r0, sl\n"
    "ldr r0, [r0]\n"
    "cmp r0, #4\n"
    "bne .Lharvesting_15_119a\n"
    "b .Lharvesting_15_0bc8\n"
    ".Lharvesting_15_119a:\n"
    "add sp, #0x10c\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    "\n"
);

void HarvestSpriteHarvestingCore::UpdateHarvestCompletion()
{
    if (press_count == 19) {
        if (animation_stage == 3)
            harvest_succeeded = 0;
        else
            harvest_succeeded = 1;
    } else if (press_count == 20) {
        slow_press_count = 0;
        rapid_press_count = 0;
        press_count = 0;
        action_active = 0;
        if (harvest_succeeded == 0) {
            ++mistake_count;
            music_player_2.Start(AUDIO_SFX_INCORRECT_ANSWER);
        } else {
            ++harvested_count;
            music_player_2.Start(AUDIO_SFX_STAR_SPARKLE);
        }
        animation_stage = 0;
        animation_dirty = 1;
        activity_state = 1;
    }
}

enum {
    HARVEST_SPRITE_ANIMATION_STRIDE = 84,
    HARVEST_ANIMATION_SUCCESS = 0,
    HARVEST_ANIMATION_ALTERNATE_FIRST = 1,
    HARVEST_ANIMATION_FATIGUE = 2,
    HARVEST_ANIMATION_ACTION_FIRST = 3,
    HARVEST_ANIMATION_ACTION_STAGES = 4,
};

extern "C" u16 SelectHarvestingSpriteAnimation(HarvestSpriteHarvestingCore & core)
{
    switch (core.phase) {
    case 0: {
        if (core.instruction_success_animation != 0)
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_SUCCESS]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        if (core.instruction_fatigue_animation != 0)
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_FATIGUE]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        u16 const * offset = gHarvestingSpriteAnimationOffsets;
        i32 row = core.action_active * HARVEST_ANIMATION_ACTION_STAGES;
        i32 column = core.animation_stage + HARVEST_ANIMATION_ACTION_FIRST;
        std::advance(offset, row + column);
        return *offset + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
    }
    case 3:
        switch (core.activity_state) {
        case 0: {
            u16 const * offset = gHarvestingSpriteAnimationOffsets;
            i32 row = core.action_active * HARVEST_ANIMATION_ACTION_STAGES;
            i32 column = core.animation_stage + HARVEST_ANIMATION_ACTION_FIRST;
            std::advance(offset, row + column);
            return *offset + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        }
        case 1: {
            if (core.force_idle_animation != 0) {
                core.force_idle_animation = 0;
                return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ACTION_FIRST]
                    + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
            }
            if (core.harvest_succeeded != 0)
                return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_SUCCESS]
                    + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
            u32 alternate = static_cast<u16>(rand()) >> 15;
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ALTERNATE_FIRST + alternate]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        }
        default:
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ACTION_FIRST]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        }
    default:
        return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ACTION_FIRST]
            + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
    }
}


extern "C" u16 GetHarvestingInstructionPortrait(HarvestSpriteHarvestingCore * core)
{
    return gHarvestingInstructionPortraits[core->instruction_portrait_index];
}

extern "C" void HandleHarvestingRoundInput(HarvestSpriteHarvestingCore * core)
{
    u32 keys = GetHardwarePressedKeys(&core->state);
    core->TogglePause();
    if ((keys & START_BUTTON) == 0)
        core->UpdateHarvestInput();
}

void HarvestSpriteHarvestingCore::UpdateHarvestInput()
{
    u32 keys = GetHardwarePressedKeys(&this->state);
    if ((keys & A_BUTTON) == 0) {
        if (action_active != 0) {
            ++idle_input_frames;
            if (idle_input_frames == 30) {
                action_active = 0;
                animation_dirty = 1;
                idle_input_frames = 0;
            }
        }
    } else {
        if (action_active == 0)
            animation_dirty = 1;
        action_active = 1;
        idle_input_frames = 0;
        ++press_count;
        if (press_count > 1) {
            if (press_count <= 20) {
                if (press_interval_frames <= 12) {
                    ++rapid_press_count;
                    slow_press_count = 0;
                    if (rapid_press_count > 4) {
                        rapid_press_count = 0;
                        if (animation_stage <= 2) {
                            ++animation_stage;
                            animation_dirty = 1;
                        }
                    }
                } else {
                    ++slow_press_count;
                    rapid_press_count = 0;
                    if (slow_press_count > 2) {
                        slow_press_count = 0;
                        if (animation_stage > 0) {
                            --animation_stage;
                            animation_dirty = 1;
                        }
                    }
                }
                press_interval_frames = 0;
            }
        }
        UpdateHarvestCompletion();
    }
}


void HarvestSpriteHarvestingCore::TogglePause()
{
    if (GetHardwarePressedKeys(&this->state) & START_BUTTON) {
        music_player_3.Start(184);
        switch (activity_state) {
        case 0:
            activity_state = 2;
            break;
        case 1:
            activity_state = 3;
            harvesting_sprite_handle->SetScrollDelta(0);
            break;
        case 3:
            activity_state = 1;
            harvesting_sprite_handle->SetScrollDelta(256);
            break;
        case 2:
            activity_state = 0;
            break;
        }
    }
}

HarvestSpriteHarvestingUiScene::HarvestSpriteHarvestingUiScene(HarvestSpriteHarvestingSetup const & setup)
{
    core = new HarvestSpriteHarvestingCore(setup);
}

HarvestSpriteHarvestingUiScene::~HarvestSpriteHarvestingUiScene()
{
    delete core;
}

bool HarvestSpriteHarvestingUiScene::Succeeded()
{
    return core->Succeeded();
}

u32 HarvestSpriteHarvestingUiScene::GetScore()
{
    return core->score;
}

SceneTransitionOwner HarvestSpriteHarvestingUiScene::Run()
{
    return core->Run();
}



HarvestSpriteInstructionPortraitOrder const gHarvestingInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

#include FOMT_TEXT_INCLUDE(scene_harvesting_minigame_2.cc)

// The first three entries select the success and alternate result animations.
// The remaining entries are two rows of four action stages.
// JP begins this native halfword lookup at a byte-aligned address.  Preserve
// that physical layout explicitly; the US native code is the decoded caller.
u16 const gHarvestingSpriteAnimationOffsets[11] ALIGN(1) = {
        0x03FE, 0x0402, 0x0406, 0x03F6, 0x040A, 0x040E,
        0x0412, 0x03FA, 0x0416, 0x041A, 0x041E,
    };

u16 const gHarvestingInstructionPortraits[7] ALIGN(2) = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
