#include "scene_minigames.hh"
#include "obj_palette_collection.hh"
#include "prelude.h"
#include "scene_watering_minigame.hh"
#include "hardware_input.hh"
// The UI scene allocates its concrete minigame core.
#include <new>
#include <string.h>
#include <stddef.h>
#include "gbaio.h"
#include "compression.hh"
#include "hardware_dma.hh"
#include "decimal_text.hh"
#include "hardware_dma_queue.hh"
#include "hardware_display_state.hh"
#include "hardware_context.hh"
#include "thumb_register_scope.h"

extern u8 const gActorIndexedResourceArchive[];
extern HarvestSpriteInstructionPortraitOrder const gWateringInstructionPortraitOrder;

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
);

HarvestSpriteWateringCore::HarvestSpriteWateringCore(HarvestSpriteWateringSetup const & setup)
    : HardwareContext(),
      ui_state(new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection())),
      start_banner_archive(new IndexedResourceArchive(gMinigameStartBannerArchive)),
      pause_banner_archive(new IndexedResourceArchive(gMinigamePauseBannerArchive)),
      golden_swirl_archive(new IndexedResourceArchive(gMinigameGoldenSwirlArchive)),
      actor_archive(new IndexedResourceArchive(gActorIndexedResourceArchive)),
      soil_tile_archive(new IndexedResourceArchive(gWateringMinigameSoilTileArchive)),
      seedling_archive(new IndexedResourceArchive(gWateringMinigameSeedlingArchive)),
      emotion_bubble_archive(new IndexedResourceArchive(gCharacterEmotionBubbleArchive)),
      clear_banner_archive(new IndexedResourceArchive(gMinigameClearBannerArchive)),
      miss_banner_archive(new IndexedResourceArchive(gMinigameMissBannerArchive)),
      blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state))),
      sprite_550_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprite_578_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprite_5A0_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      actor_shadow_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprite_5F0_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprites_618_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprites_6A0_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprite_728_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      result_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprite_798_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprite_7C0_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      sprite_7E8_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      music_player_0(0),
      music_player_1(1),
      music_player_2(2),
      music_player_3(3),
      music_player_4(4),
      score(0),
      sprite_variant(setup.sprite_variant),
      experience(setup.experience)
{
}


asm_unified(
    ".text\n"
    ".include \"asm/gba.inc\"\n"
);

bool HarvestSpriteWateringCore::Succeeded()
{
    return succeeded;
}

extern "C" void LoadWateringMinigameGraphics(HarvestSpriteWateringCore * core);
extern "C" void InitializeWateringMinigameDisplay(HarvestSpriteWateringCore * core);
extern "C" void DrawWateringMinigameFrame(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameInstructions(HarvestSpriteWateringCore * core);
extern "C" void ShowWateringMinigameTargetScore(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameDemonstration(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameRound(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameTimeUp(HarvestSpriteWateringCore * core);
extern "C" void ShowWateringMinigameResults(HarvestSpriteWateringCore * core);

SceneTransitionOwner HarvestSpriteWateringCore::Run()
{
    PrepareDisplay();
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
    display->SetBlendControl(control);
    blend.object->Begin(0x889, 1, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    ConfigureDifficulty();
    ResetState();
    LoadWateringMinigameGraphics(this);
    InitializeWateringMinigameDisplay(this);
    music_player_0.Start(AUDIO_BGM_HARVEST_SPRITE_MINIGAME);
    while (phase != 7) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case 0:
            RunWateringMinigameInstructions(this);
            break;
        case 1:
            ShowWateringMinigameTargetScore(this);
            break;
        case 2:
            RunWateringMinigameDemonstration(this);
            break;
        case 3:
            FinishRound();
            break;
        case 4:
            RunWateringMinigameRound(this);
            break;
        case 5:
            RunWateringMinigameTimeUp(this);
            break;
        case 6:
            ShowWateringMinigameResults(this);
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
        DrawWateringMinigameFrame(this);
    }
    return SceneTransitionOwner();
}

void HarvestSpriteWateringCore::PrepareDisplay()
{
    EnableHardwareForcedBlank(this);
}

EC void ResetWateringMinigameTiles(HarvestSpriteWateringCore * core)
{
    core->tiles.timer.Reset(3);
    core->tiles.round_banner.Reset(6);
    core->tiles.cell_effect.Reset(3);
    core->tiles.seedlings.Reset(2);
    core->tiles.soil.Reset(2);
    core->tiles.golden_swirl.Reset(5);
    core->tiles.emotion_bubble.Reset(2);
    core->tiles.player.Reset(3);
    core->tiles.actor_shadow.Reset(2);
    core->tiles.result_banner.Reset(6);
    core->tiles.result_score.Reset(5);
    core->tiles.result_actor.Reset(3);
}


extern "C" void LoadWateringMinigameGraphics(HarvestSpriteWateringCore * core)
{
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    Unpack(gWateringMinigameBg2TilemapLz, BG_SCREEN_BLOCKS[31]);
    Unpack(gWateringMinigameBg1TilemapLz, BG_SCREEN_BLOCKS[30]);
    Unpack(gWateringMinigameBgTilesLz, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gWateringMinigameBgPalettes, BG_PLTT_BANKS[1], BG_PLTT_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
}

asm_unified(
    "thumb_func_start InitializeWateringMinigameDisplay\n"
    "InitializeWateringMinigameDisplay:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
#if defined(REGION_JP)
    "sub sp, #0xd8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "sub sp, #0xd4\n"
#endif
    "mov sb, r0\n"
    "ldr r0, .Lwatering_06_0118\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_06_011c\n"
    "movs r2, #0x20\n"
    "bl CopyHardwareDma3\n"
    "mov r0, sb\n"
    "bl ResetWateringMinigameTiles\n"
    "ldr r1, .Lwatering_06_0120\n"
    "ldr r0, .Lwatering_06_0124\n"
    "ldrh r0, [r0]\n"
    "strh r0, [r1]\n"
    "adds r1, #2\n"
    "ldr r0, .Lwatering_06_0128\n"
    "ldrh r0, [r0]\n"
    "strh r0, [r1]\n"
    "adds r1, #2\n"
    "movs r0, #0x1f\n"
    "strh r0, [r1]\n"
    "adds r1, #2\n"
    "ldr r2, .Lwatering_06_012c\n"
    "adds r0, r2, #0\n"
    "strh r0, [r1]\n"
    "movs r1, #0xa9\n"
    "lsls r1, r1, #3\n"
    "add r1, sb\n"
    "movs r0, #0\n"
    "movs r2, #8\n"
    "bl FillHardwareDma3\n"
    "ldr r0, .Lwatering_06_0130\n"
    "add r0, sb\n"
    "ldrb r0, [r0]\n"
    "add r1, sp, #0x10\n"
    "movs r2, #0\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "ldr r1, .Lwatering_06_0134\n"
    "movs r3, #0xf8\n"
    "lsls r3, r3, #2\n"
    "adds r0, r3, #0\n"
    "strh r0, [r1]\n"
    "adds r1, #2\n"
    "ldr r4, .Lwatering_06_0138\n"
    "adds r0, r4, #0\n"
    "strh r0, [r1]\n"
    "adds r1, #2\n"
    "ldr r5, .Lwatering_06_013c\n"
    "adds r0, r5, #0\n"
    "strh r0, [r1]\n"
    "adds r1, #2\n"
    "ldr r6, .Lwatering_06_0140\n"
    "adds r0, r6, #0\n"
    "strh r0, [r1]\n"
    "adds r1, #2\n"
    "ldr r7, .Lwatering_06_0144\n"
    "adds r0, r7, #0\n"
    "strh r0, [r1]\n"
#if defined(REGION_JP)
    "add r0, sp, #0x48\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x44\n"
#endif
    "movs r5, #4\n"
    "movs r6, #2\n"
    "movs r1, #0\n"
    "mov r8, r1\n"
    "strh r5, [r0]\n"
    "strh r6, [r0, #2]\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x48]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x44]\n"
#endif
    "mov r4, sb\n"
    "adds r4, #0xc\n"
    "adds r1, r4, #0\n"
    "movs r2, #0\n"
    "bl Clear2DGfxBuffer\n"
    "movs r2, #1\n"
    "mov sl, r2\n"
#if defined(REGION_JP)
    "add r0, sp, #0x4c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x48\n"
#endif
    "strh r5, [r0]\n"
    "strh r6, [r0, #2]\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x4c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x48]\n"
#endif
    "add r3, sp, #0x10\n"
    "str r3, [sp]\n"
    "mov r5, r8\n"
    "str r5, [sp, #4]\n"
    "str r2, [sp, #8]\n"
    "adds r1, r4, #0\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl DrawStringTo2DGfxBufferExt\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "ldr r0, .Lwatering_06_0148\n"
    "add r0, sb\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "lsls r2, r2, #5\n"
    "ldr r6, .Lwatering_06_014c\n"
    "adds r2, r2, r6\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r4, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r7, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r7, sp, #0x14\n"
#endif
    "mov r8, r7\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0150\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0102\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0102:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "mov r5, sp\n"
#if defined(REGION_JP)
    "adds r5, #0x58\n"
    "str r5, [sp, #0xc4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r5, #0x54\n"
    "str r5, [sp, #0xc0]\n"
#endif
    "mov r6, sp\n"
#if defined(REGION_JP)
    "adds r6, #0x28\n"
    "str r6, [sp, #0xcc]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r6, #0x24\n"
    "str r6, [sp, #0xc8]\n"
#endif
    "b .Lwatering_06_0220\n"
    ".align 2, 0\n"
    ".Lwatering_06_0118: .word gUiSharedPalette\n"
#if defined(REGION_JP)
    ".Lwatering_06_011c: .word 0x5000360\n"
    ".Lwatering_06_0120: .word 0x500024a\n"
    ".Lwatering_06_0124: .word 0x5000362\n"
    ".Lwatering_06_0128: .word 0x5000364\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_011c: .word OBJ_PLTT + 11 * PLTT_SIZE_4BPP\n"
    ".Lwatering_06_0120: .word OBJ_PLTT + 2 * PLTT_SIZE_4BPP + 5 * 2\n"
    ".Lwatering_06_0124: .word OBJ_PLTT + 11 * PLTT_SIZE_4BPP + 2\n"
    ".Lwatering_06_0128: .word OBJ_PLTT + 11 * PLTT_SIZE_4BPP + 2 * 2\n"
#endif
    ".Lwatering_06_012c: .word 0x675e\n"
    ".Lwatering_06_0130: .word 0x97b\n"
#if defined(REGION_JP)
    ".Lwatering_06_0134: .word 0x5000240\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_0134: .word OBJ_PLTT + 2 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_06_0138: .word 0x303\n"
    ".Lwatering_06_013c: .word 0x4f15\n"
    ".Lwatering_06_0140: .word 0x7fff\n"
    ".Lwatering_06_0144: .word 0x52f8\n"
    ".Lwatering_06_0148: .word 0x83c\n"
#if defined(REGION_JP)
    ".Lwatering_06_014c: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_014c: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_06_0150:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "mov r7, sl\n"
#if defined(REGION_JP)
    "str r7, [sp, #0x54]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r7, [sp, #0x50]\n"
#endif
    "ldr r0, [r5]\n"
    "subs r0, r1, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x50]\n"
    "add r1, sp, #0x54\n"
    "add r0, sp, #0x50\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x4c]\n"
    "add r1, sp, #0x50\n"
    "add r0, sp, #0x4c\n"
#endif
    "cmp r4, #1\n"
    "bhs .Lwatering_06_0168\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_0168:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0186\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sl, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_018a\n"
    "mov r0, sl\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_018a\n"
    ".Lwatering_06_0186:\n"
    "movs r0, #0\n"
    "mov sl, r0\n"
    ".Lwatering_06_018a:\n"
    "adds r6, r0, #0\n"
#if defined(REGION_JP)
    "str r6, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r6, [sp, #0xd0]\n"
#endif
    "ldr r2, [r5]\n"
    "adds r3, r6, #0\n"
    "mov r4, sp\n"
#if defined(REGION_JP)
    "adds r4, #0x58\n"
    "str r4, [sp, #0xc4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r4, #0x54\n"
    "str r4, [sp, #0xc0]\n"
#endif
    "mov r6, sp\n"
#if defined(REGION_JP)
    "adds r6, #0x28\n"
    "str r6, [sp, #0xcc]\n"
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r6, #0x24\n"
    "str r6, [sp, #0xc8]\n"
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_01be\n"
    ".Lwatering_06_01a4:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_01b4\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_01b4:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_01a4\n"
    ".Lwatering_06_01be:\n"
    "adds r6, r3, #0\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x54]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x50]\n"
#endif
    "cmp r0, #1\n"
    "bne .Lwatering_06_01da\n"
    "cmp r6, #0\n"
    "beq .Lwatering_06_01d6\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_01d6:\n"
    "adds r6, #0x10\n"
    "b .Lwatering_06_01fc\n"
    ".Lwatering_06_01da:\n"
    "adds r3, r0, #0\n"
    "adds r2, r6, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_01fa\n"
    ".Lwatering_06_01e2:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_01f2\n"
    "adds r0, r2, #0\n"
    "mov r1, r8\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_01f2:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_01e2\n"
    ".Lwatering_06_01fa:\n"
    "adds r6, r2, #0\n"
    ".Lwatering_06_01fc:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_020c\n"
    ".Lwatering_06_0206:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0206\n"
    ".Lwatering_06_020c:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0214\n"
    "bl free\n"
    ".Lwatering_06_0214:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, sl\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r5]\n"
    "str r6, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lwatering_06_0220:\n"
    "movs r4, #0xa9\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r0, .Lwatering_06_0368\n"
    "add r0, sb\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r3, r0, #0\n"
    "movs r0, #2\n"
    "str r0, [sp]\n"
    "movs r5, #0\n"
    "str r5, [sp, #4]\n"
    "str r0, [sp, #8]\n"
    "movs r0, #1\n"
    "mov r8, r0\n"
    "str r0, [sp, #0xc]\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xc4]\n"
    "movs r1, #0xc8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xc0]\n"
    "movs r1, #0xd0\n"
#endif
    "movs r2, #8\n"
    "bl InitializeMosaicSpriteOam\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x58]\n"
    "ldr r1, [sp, #0x5c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x54]\n"
    "ldr r1, [sp, #0x58]\n"
#endif
    "str r0, [r4]\n"
    "str r1, [r4, #4]\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "movs r1, #0xa4\n"
    "lsls r1, r1, #3\n"
    "add r1, sb\n"
    "ldr r1, [r1]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r7, #0xaa\n"
    "lsls r7, r7, #3\n"
    "add r7, sb\n"
    "ldr r0, [r7]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_027e\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_027e:\n"
    "str r4, [r7]\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "movs r0, #0\n"
    "strh r5, [r4]\n"
    "strh r5, [r4, #2]\n"
    "strh r5, [r4, #4]\n"
    "strh r5, [r4, #6]\n"
    "strh r5, [r4, #8]\n"
    "str r5, [r4, #0xc]\n"
    "strb r0, [r4, #0x10]\n"
    "strb r0, [r4, #0x11]\n"
    "str r5, [r4, #0x14]\n"
    "strb r0, [r4, #0x18]\n"
    "ldr r6, .Lwatering_06_036c\n"
    "add r6, sb\n"
    "ldr r0, [r6]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_02ac\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_02ac:\n"
    "str r4, [r6]\n"
    "ldr r0, [r7]\n"
    "movs r1, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "ldr r0, [r6]\n"
    "movs r1, #0x40\n"
    "strh r1, [r0]\n"
    "ldr r0, [r6]\n"
    "strh r1, [r0, #2]\n"
    "ldr r4, [r6]\n"
    "ldr r5, .Lwatering_06_0370\n"
    "add r5, sb\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r6]\n"
    "movs r0, #3\n"
    "strh r0, [r1, #4]\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "strb r1, [r0, #0x18]\n"
    "movs r4, #0xab\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r0, [r7]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
#if defined(REGION_JP)
    "add r0, sp, #0x28\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x24\n"
#endif
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xcc]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xc8]\n"
#endif
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xcc]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xc8]\n"
#endif
    "ldm r0!, {r2, r3, r6}\n"
    "stm r4!, {r2, r3, r6}\n"
    "ldm r0!, {r1, r2, r7}\n"
    "stm r4!, {r1, r2, r7}\n"
    "ldm r0!, {r3, r6}\n"
    "stm r4!, {r3, r6}\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r4, #0xac\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0336\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_06_0336:\n"
    "lsls r2, r2, #5\n"
    "ldr r0, .Lwatering_06_0374\n"
    "adds r2, r2, r0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "mov sl, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0378\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0360\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0360:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_043a\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_06_0368: .word 0x83c\n"
    ".Lwatering_06_036c: .word 0x554\n"
    ".Lwatering_06_0370: .word 0x844\n"
#if defined(REGION_JP)
    ".Lwatering_06_0374: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_0374: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_06_0378:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "mov r5, r8\n"
#if defined(REGION_JP)
    "str r5, [sp, #0x64]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0x60]\n"
#endif
    "ldr r0, [r6]\n"
    "adds r7, r1, #0\n"
    "subs r0, r7, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x60]\n"
    "add r1, sp, #0x64\n"
    "add r0, sp, #0x60\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x5c]\n"
    "add r1, sp, #0x60\n"
    "add r0, sp, #0x5c\n"
#endif
    "cmp r4, #1\n"
    "bhs .Lwatering_06_0392\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_0392:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_03b0\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_03b4\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_03b4\n"
    ".Lwatering_06_03b0:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_03b4:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "b .Lwatering_06_03d2\n"
    ".Lwatering_06_03be:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_03ce\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_03ce:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lwatering_06_03d2:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_03be\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x64]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x60]\n"
#endif
    "cmp r0, #1\n"
    "bne .Lwatering_06_03f4\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_03f0\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_03f0:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_0416\n"
    ".Lwatering_06_03f4:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0414\n"
    ".Lwatering_06_03fc:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_040c\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_040c:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_03fc\n"
    ".Lwatering_06_0414:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_0416:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_0426\n"
    ".Lwatering_06_0420:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0420\n"
    ".Lwatering_06_0426:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_042e\n"
    "bl free\n"
    ".Lwatering_06_042e:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_043a:\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xad\n"
    "lsls r2, r2, #3\n"
    "add r2, sb\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0454\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_06_0454:\n"
    "adds r6, r4, #0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r2, .Lwatering_06_0484\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "mov sl, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0488\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_047a\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_047a:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_054e\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lwatering_06_0484: .word 0x5000260\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_0484: .word OBJ_PLTT + 3 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_06_0488:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "movs r0, #1\n"
#if defined(REGION_JP)
    "str r0, [sp, #0x6c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r0, [sp, #0x68]\n"
#endif
    "ldr r0, [r6]\n"
    "adds r5, r1, #0\n"
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x68]\n"
    "add r1, sp, #0x6c\n"
    "add r0, sp, #0x68\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x64]\n"
    "add r1, sp, #0x68\n"
    "add r0, sp, #0x64\n"
#endif
    "cmp r4, #1\n"
    "bhs .Lwatering_06_04a2\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_04a2:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_04c0\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_04c4\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_04c4\n"
    ".Lwatering_06_04c0:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_04c4:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_04ec\n"
    ".Lwatering_06_04d2:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_04e2\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_04e2:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_04d2\n"
    ".Lwatering_06_04ec:\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x6c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x68]\n"
#endif
    "cmp r0, #1\n"
    "bne .Lwatering_06_0508\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_0504\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0504:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_052a\n"
    ".Lwatering_06_0508:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0528\n"
    ".Lwatering_06_0510:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_0520\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0520:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_0510\n"
    ".Lwatering_06_0528:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_052a:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_053a\n"
    ".Lwatering_06_0534:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0534\n"
    ".Lwatering_06_053a:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0542\n"
    "bl free\n"
    ".Lwatering_06_0542:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_054e:\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "movs r1, #0xa5\n"
    "lsls r1, r1, #3\n"
    "add r1, sb\n"
    "ldr r1, [r1]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r7, #0xaf\n"
    "lsls r7, r7, #3\n"
    "add r7, sb\n"
    "ldr r0, [r7]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0578\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0578:\n"
    "str r4, [r7]\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "movs r0, #0\n"
    "movs r5, #0\n"
    "strh r5, [r4]\n"
    "strh r5, [r4, #2]\n"
    "strh r5, [r4, #4]\n"
    "strh r5, [r4, #6]\n"
    "strh r5, [r4, #8]\n"
    "str r5, [r4, #0xc]\n"
    "strb r0, [r4, #0x10]\n"
    "strb r0, [r4, #0x11]\n"
    "str r5, [r4, #0x14]\n"
    "strb r0, [r4, #0x18]\n"
    "ldr r6, .Lwatering_06_0670\n"
    "add r6, sb\n"
    "ldr r0, [r6]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_05a8\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_05a8:\n"
    "str r4, [r6]\n"
    "ldr r0, [r7]\n"
    "movs r1, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "ldr r1, [r6]\n"
    "movs r0, #0xc0\n"
    "strh r0, [r1]\n"
    "ldr r0, [r6]\n"
    "strh r5, [r0, #2]\n"
    "ldr r4, [r6]\n"
    "ldr r5, .Lwatering_06_0674\n"
    "add r5, sb\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r6]\n"
    "movs r0, #7\n"
    "strh r0, [r1, #4]\n"
    "ldr r0, [r6]\n"
    "movs r1, #1\n"
    "movs r2, #1\n"
    "mov r8, r2\n"
    "mov r3, r8\n"
    "strh r3, [r0, #8]\n"
    "ldr r0, [r6]\n"
    "strb r1, [r0, #0x18]\n"
    "movs r4, #0xb0\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r0, [r7]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldm r0!, {r1, r6, r7}\n"
    "stm r4!, {r1, r6, r7}\n"
    "ldm r0!, {r2, r3, r6}\n"
    "stm r4!, {r2, r3, r6}\n"
    "ldm r0!, {r1, r7}\n"
    "stm r4!, {r1, r7}\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r4, #0xb1\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_063c\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_06_063c:\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lwatering_06_0678\n"
    "adds r2, r2, r4\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r5, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r5, sp, #0x14\n"
#endif
    "mov sl, r5\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_067c\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0666\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0666:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_0742\n"
    ".align 2, 0\n"
    ".Lwatering_06_0670: .word 0x57c\n"
    ".Lwatering_06_0674: .word 0x864\n"
#if defined(REGION_JP)
    ".Lwatering_06_0678: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_0678: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_06_067c:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "mov r4, r8\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x74]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x70]\n"
#endif
    "ldr r0, [r6]\n"
    "adds r5, r1, #0\n"
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x70]\n"
    "add r1, sp, #0x74\n"
    "add r0, sp, #0x70\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x6c]\n"
    "add r1, sp, #0x70\n"
    "add r0, sp, #0x6c\n"
#endif
    "cmp r4, #1\n"
    "bhs .Lwatering_06_0696\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_0696:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_06b4\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_06b8\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_06b8\n"
    ".Lwatering_06_06b4:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_06b8:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_06e0\n"
    ".Lwatering_06_06c6:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_06d6\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_06d6:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_06c6\n"
    ".Lwatering_06_06e0:\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x74]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x70]\n"
#endif
    "cmp r0, #1\n"
    "bne .Lwatering_06_06fc\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_06f8\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_06f8:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_071e\n"
    ".Lwatering_06_06fc:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_071c\n"
    ".Lwatering_06_0704:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_0714\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0714:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_0704\n"
    ".Lwatering_06_071c:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_071e:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_072e\n"
    ".Lwatering_06_0728:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0728\n"
    ".Lwatering_06_072e:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0736\n"
    "bl free\n"
    ".Lwatering_06_0736:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_0742:\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xb2\n"
    "lsls r2, r2, #3\n"
    "add r2, sb\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_075c\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_06_075c:\n"
    "adds r6, r4, #0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r2, .Lwatering_06_078c\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "mov sl, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0790\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0782\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0782:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_0856\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lwatering_06_078c: .word 0x50002e0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_078c: .word OBJ_PLTT + 7 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_06_0790:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "movs r0, #1\n"
#if defined(REGION_JP)
    "str r0, [sp, #0x7c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r0, [sp, #0x78]\n"
#endif
    "ldr r0, [r6]\n"
    "adds r5, r1, #0\n"
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x78]\n"
    "add r1, sp, #0x7c\n"
    "add r0, sp, #0x78\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x74]\n"
    "add r1, sp, #0x78\n"
    "add r0, sp, #0x74\n"
#endif
    "cmp r4, #1\n"
    "bhs .Lwatering_06_07aa\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_07aa:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_07c8\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_07cc\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_07cc\n"
    ".Lwatering_06_07c8:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_07cc:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_07f4\n"
    ".Lwatering_06_07da:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_07ea\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_07ea:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_07da\n"
    ".Lwatering_06_07f4:\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x7c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x78]\n"
#endif
    "cmp r0, #1\n"
    "bne .Lwatering_06_0810\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_080c\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_080c:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_0832\n"
    ".Lwatering_06_0810:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0830\n"
    ".Lwatering_06_0818:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_0828\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0828:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_0818\n"
    ".Lwatering_06_0830:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_0832:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_0842\n"
    ".Lwatering_06_083c:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_083c\n"
    ".Lwatering_06_0842:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_084a\n"
    "bl free\n"
    ".Lwatering_06_084a:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_0856:\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "movs r1, #0xa7\n"
    "lsls r1, r1, #3\n"
    "add r1, sb\n"
    "ldr r1, [r1]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r7, #0xe5\n"
    "lsls r7, r7, #3\n"
    "add r7, sb\n"
    "ldr r0, [r7]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0880\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0880:\n"
    "str r4, [r7]\n"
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
    "ldr r6, .Lwatering_06_0968\n"
    "add r6, sb\n"
    "ldr r0, [r6]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_08b0\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_08b0:\n"
    "str r4, [r6]\n"
    "ldr r0, [r7]\n"
    "movs r1, #6\n"
    "bl ResolveIndexedResourceHandle\n"
    "ldr r4, [r6]\n"
    "ldr r5, .Lwatering_06_096c\n"
    "add r5, sb\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r6]\n"
    "movs r0, #8\n"
    "strh r0, [r1, #4]\n"
    "ldr r0, [r6]\n"
    "movs r1, #1\n"
    "mov r8, r1\n"
    "mov r2, r8\n"
    "strb r2, [r0, #0x18]\n"
    "movs r4, #0xe6\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r0, [r7]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldm r0!, {r3, r6, r7}\n"
    "stm r4!, {r3, r6, r7}\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "ldm r0!, {r6, r7}\n"
    "stm r4!, {r6, r7}\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r4, #0xe7\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0934\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_06_0934:\n"
    "lsls r2, r2, #5\n"
    "ldr r0, .Lwatering_06_0970\n"
    "adds r2, r2, r0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "mov sl, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0974\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_095e\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_095e:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_0a36\n"
    ".align 2, 0\n"
    ".Lwatering_06_0968: .word 0x72c\n"
    ".Lwatering_06_096c: .word 0x86c\n"
#if defined(REGION_JP)
    ".Lwatering_06_0970: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_0970: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_06_0974:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "mov r5, r8\n"
#if defined(REGION_JP)
    "str r5, [sp, #0x84]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0x80]\n"
#endif
    "ldr r0, [r6]\n"
    "adds r7, r1, #0\n"
    "subs r0, r7, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x80]\n"
    "add r1, sp, #0x84\n"
    "add r0, sp, #0x80\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x7c]\n"
    "add r1, sp, #0x80\n"
    "add r0, sp, #0x7c\n"
#endif
    "cmp r4, #1\n"
    "bhs .Lwatering_06_098e\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_098e:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_09ac\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_09b0\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_09b0\n"
    ".Lwatering_06_09ac:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_09b0:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "b .Lwatering_06_09ce\n"
    ".Lwatering_06_09ba:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_09ca\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_09ca:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lwatering_06_09ce:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_09ba\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x84]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x80]\n"
#endif
    "cmp r0, #1\n"
    "bne .Lwatering_06_09f0\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_09ec\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_09ec:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_0a12\n"
    ".Lwatering_06_09f0:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0a10\n"
    ".Lwatering_06_09f8:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_0a08\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0a08:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_09f8\n"
    ".Lwatering_06_0a10:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_0a12:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_0a22\n"
    ".Lwatering_06_0a1c:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0a1c\n"
    ".Lwatering_06_0a22:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0a2a\n"
    "bl free\n"
    ".Lwatering_06_0a2a:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_0a36:\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xe8\n"
    "lsls r2, r2, #3\n"
    "add r2, sb\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0a50\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_06_0a50:\n"
    "adds r6, r4, #0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r2, .Lwatering_06_0a80\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "mov sl, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0a84\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0a76\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0a76:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_0b4a\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lwatering_06_0a80: .word 0x5000300\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_0a80: .word OBJ_PLTT + 8 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_06_0a84:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "movs r0, #1\n"
#if defined(REGION_JP)
    "str r0, [sp, #0x8c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r0, [sp, #0x88]\n"
#endif
    "ldr r0, [r6]\n"
    "adds r5, r1, #0\n"
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "str r4, [sp, #0x88]\n"
    "add r1, sp, #0x8c\n"
    "add r0, sp, #0x88\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0x84]\n"
    "add r1, sp, #0x88\n"
    "add r0, sp, #0x84\n"
#endif
    "cmp r4, #1\n"
    "bhs .Lwatering_06_0a9e\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_0a9e:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0abc\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_0ac0\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_0ac0\n"
    ".Lwatering_06_0abc:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_0ac0:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_0ae8\n"
    ".Lwatering_06_0ace:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0ade\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0ade:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_0ace\n"
    ".Lwatering_06_0ae8:\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0x8c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x88]\n"
#endif
    "cmp r0, #1\n"
    "bne .Lwatering_06_0b04\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_0b00\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0b00:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_0b26\n"
    ".Lwatering_06_0b04:\n"
    "adds r3, r0, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0b24\n"
    ".Lwatering_06_0b0c:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_0b1c\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0b1c:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_0b0c\n"
    ".Lwatering_06_0b24:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_0b26:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_0b36\n"
    ".Lwatering_06_0b30:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0b30\n"
    ".Lwatering_06_0b36:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0b3e\n"
    "bl free\n"
    ".Lwatering_06_0b3e:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_0b4a:\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "ldr r7, .Lwatering_06_0ce4\n"
    "add r7, sb\n"
    "ldr r1, [r7]\n"
    "movs r2, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r5, r0, #0\n"
    "movs r4, #0xb4\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r0, [r4]\n"
    "cmp r5, r0\n"
    "beq .Lwatering_06_0b72\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0b72:\n"
    "str r5, [r4]\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    "movs r6, #0\n"
    "strh r6, [r4]\n"
    "strh r6, [r4, #2]\n"
    "strh r6, [r4, #4]\n"
    "strh r6, [r4, #6]\n"
    "strh r6, [r4, #8]\n"
    "str r6, [r4, #0xc]\n"
    "mov r1, r8\n"
    "strb r1, [r4, #0x10]\n"
    "strb r1, [r4, #0x11]\n"
    "str r6, [r4, #0x14]\n"
    "strb r1, [r4, #0x18]\n"
    "ldr r5, .Lwatering_06_0ce8\n"
    "add r5, sb\n"
    "ldr r0, [r5]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0ba6\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0ba6:\n"
    "str r4, [r5]\n"
    "ldr r0, .Lwatering_06_0cec\n"
    "add r0, sb\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r4]\n"
    "ldr r0, .Lwatering_06_0cf0\n"
    "add r0, sb\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r4, #2]\n"
    "ldr r0, .Lwatering_06_0cf4\n"
    "add r0, sb\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r5]\n"
    "movs r0, #0xc\n"
    "strh r0, [r1, #4]\n"
    "ldr r0, [r5]\n"
    "movs r2, #1\n"
    "mov sl, r2\n"
    "strh r2, [r0, #8]\n"
    "ldr r0, [r5]\n"
    "mov r3, sl\n"
    "strb r3, [r0, #0x18]\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "ldr r1, [r7]\n"
    "movs r2, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r7, #0xb9\n"
    "lsls r7, r7, #3\n"
    "add r7, sb\n"
    "ldr r0, [r7]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0bfc\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0bfc:\n"
    "str r4, [r7]\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "strh r6, [r4]\n"
    "strh r6, [r4, #2]\n"
    "strh r6, [r4, #4]\n"
    "strh r6, [r4, #6]\n"
    "strh r6, [r4, #8]\n"
    "str r6, [r4, #0xc]\n"
    "mov r5, r8\n"
    "strb r5, [r4, #0x10]\n"
    "strb r5, [r4, #0x11]\n"
    "str r6, [r4, #0x14]\n"
    "strb r5, [r4, #0x18]\n"
    "ldr r6, .Lwatering_06_0cf8\n"
    "add r6, sb\n"
    "ldr r0, [r6]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0c2a\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0c2a:\n"
    "str r4, [r6]\n"
    "ldr r0, [r7]\n"
    "ldr r1, .Lwatering_06_0cfc\n"
    "bl ResolveIndexedResourceHandle\n"
    "ldr r4, [r6]\n"
    "ldr r5, .Lwatering_06_0d00\n"
    "add r5, sb\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r6]\n"
    "movs r0, #0xa\n"
    "strh r0, [r1, #4]\n"
    "ldr r0, [r6]\n"
    "movs r1, #1\n"
    "strh r1, [r0, #8]\n"
    "ldr r0, [r6]\n"
    "mov r2, sl\n"
    "strb r2, [r0, #0x18]\n"
    "movs r4, #0xba\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r0, [r7]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldm r0!, {r3, r6, r7}\n"
    "stm r4!, {r3, r6, r7}\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "ldm r0!, {r6, r7}\n"
    "stm r4!, {r6, r7}\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r4, #0xbb\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0cb0\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_06_0cb0:\n"
    "lsls r2, r2, #5\n"
    "ldr r0, .Lwatering_06_0d04\n"
    "adds r2, r2, r0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "mov sl, r1\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0d08\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0cda\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0cda:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_0dcc\n"
    ".align 2, 0\n"
    ".Lwatering_06_0ce4: .word 0x52c\n"
    ".Lwatering_06_0ce8: .word 0x5a4\n"
    ".Lwatering_06_0cec: .word 0x8b4\n"
    ".Lwatering_06_0cf0: .word 0x8b5\n"
    ".Lwatering_06_0cf4: .word 0x87c\n"
    ".Lwatering_06_0cf8: .word 0x5cc\n"
    ".Lwatering_06_0cfc: .word 0x91a\n"
    ".Lwatering_06_0d00: .word 0x884\n"
#if defined(REGION_JP)
    ".Lwatering_06_0d04: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_0d04: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_06_0d08:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
    "add r1, sp, #0x94\n"
    "movs r5, #1\n"
    "str r5, [r1]\n"
    "ldr r0, [r6]\n"
    "ldr r7, [sp, #0xd0]\n"
    "subs r0, r7, r0\n"
    "asrs r4, r0, #4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "add r0, sp, #0x90\n"
#if defined(REGION_JP)
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "movs r5, #1\n"
    "str r5, [r0]\n"
    "ldr r1, [r6]\n"
    "ldr r7, [sp, #0xcc]\n"
    "subs r1, r7, r1\n"
    "asrs r4, r1, #4\n"
    "str r4, [sp, #0x8c]\n"
    "ldr r1, [r0]\n"
    "add r2, sp, #0x8c\n"
    "cmp r4, r1\n"
#endif
    "bhs .Lwatering_06_0d24\n"
#if defined(REGION_JP)
    "adds r0, r1, #0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r2, r0, #0\n"
#endif
    ".Lwatering_06_0d24:\n"
#if defined(REGION_JP)
    "ldr r0, [r0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [r2]\n"
#endif
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0d42\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_0d46\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_0d46\n"
    ".Lwatering_06_0d42:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_0d46:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
    "b .Lwatering_06_0d64\n"
    ".Lwatering_06_0d50:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0d60\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0d60:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    ".Lwatering_06_0d64:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_0d50\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r1, [sp, #0x94]\n"
    "cmp r1, #1\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0x90]\n"
    "cmp r0, #1\n"
#endif
    "bne .Lwatering_06_0d86\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_0d82\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0d82:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_0da8\n"
    ".Lwatering_06_0d86:\n"
#if defined(REGION_JP)
    "adds r3, r1, #0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "adds r3, r0, #0\n"
#endif
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0da6\n"
    ".Lwatering_06_0d8e:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_0d9e\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0d9e:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_0d8e\n"
    ".Lwatering_06_0da6:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_0da8:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_0db8\n"
    ".Lwatering_06_0db2:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0db2\n"
    ".Lwatering_06_0db8:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0dc0\n"
    "bl free\n"
    ".Lwatering_06_0dc0:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_0dcc:\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xbc\n"
    "lsls r2, r2, #3\n"
    "add r2, sb\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0de6\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_06_0de6:\n"
    "adds r6, r4, #0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r2, .Lwatering_06_0e14\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "mov sl, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_0e18\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_0e0c\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0e0c:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_0ee0\n"
#if defined(REGION_JP)
    ".Lwatering_06_0e14: .word 0x5000340\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lwatering_06_0e14: .word OBJ_PLTT + 10 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_06_0e18:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "movs r0, #1\n"
#if defined(REGION_JP)
    "add r1, sp, #0x9c\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x98\n"
#endif
    "str r0, [r1]\n"
    "ldr r0, [r6]\n"
#if defined(REGION_JP)
    "ldr r5, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r5, [sp, #0xcc]\n"
#endif
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "add r0, sp, #0x98\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x94\n"
#endif
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
    "bhs .Lwatering_06_0e34\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_0e34:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0e52\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_0e56\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_0e56\n"
    ".Lwatering_06_0e52:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_0e56:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_0e7e\n"
    ".Lwatering_06_0e64:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0e74\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0e74:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_0e64\n"
    ".Lwatering_06_0e7e:\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r1, [sp, #0x9c]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, [sp, #0x98]\n"
#endif
    "cmp r1, #1\n"
    "bne .Lwatering_06_0e9a\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_0e96\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0e96:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_0ebc\n"
    ".Lwatering_06_0e9a:\n"
    "adds r3, r1, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_0eba\n"
    ".Lwatering_06_0ea2:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_0eb2\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_0eb2:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_0ea2\n"
    ".Lwatering_06_0eba:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_0ebc:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_0ecc\n"
    ".Lwatering_06_0ec6:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_0ec6\n"
    ".Lwatering_06_0ecc:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_0ed4\n"
    "bl free\n"
    ".Lwatering_06_0ed4:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_0ee0:\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "ldr r1, .Lwatering_06_10f0\n"
    "add r1, sb\n"
    "ldr r1, [r1]\n"
    "movs r7, #0x80\n"
    "lsls r7, r7, #1\n"
    "movs r2, #0\n"
    "adds r3, r7, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r6, #0xbe\n"
    "lsls r6, r6, #3\n"
    "add r6, sb\n"
    "ldr r0, [r6]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0f0a\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0f0a:\n"
    "str r4, [r6]\n"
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
    "ldr r5, .Lwatering_06_10f4\n"
    "add r5, sb\n"
    "ldr r0, [r5]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0f3a\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0f3a:\n"
    "str r4, [r5]\n"
    "ldr r0, [r6]\n"
    "movs r1, #0x98\n"
    "lsls r1, r1, #4\n"
    "add r1, sb\n"
    "ldr r2, [r1]\n"
    "movs r1, #0x54\n"
    "muls r1, r2, r1\n"
    "ldr r2, .Lwatering_06_10f8\n"
    "adds r1, r1, r2\n"
    "bl ResolveIndexedResourceHandle\n"
    "ldr r1, [r5]\n"
    "ldr r0, .Lwatering_06_10fc\n"
    "add r0, sb\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1]\n"
    "ldr r1, [r5]\n"
    "ldr r0, .Lwatering_06_1100\n"
    "add r0, sb\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1, #2]\n"
    "ldr r4, [r5]\n"
    "ldr r0, .Lwatering_06_1104\n"
    "add r0, sb\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "ldr r1, [r5]\n"
    "movs r0, #4\n"
    "strh r0, [r1, #4]\n"
    "ldr r1, [r5]\n"
    "movs r2, #1\n"
    "movs r0, #1\n"
    "strh r0, [r1, #8]\n"
    "ldr r0, [r5]\n"
    "strb r2, [r0, #0x18]\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "ldr r1, .Lwatering_06_1108\n"
    "add r1, sb\n"
    "ldr r1, [r1]\n"
    "movs r2, #0\n"
    "adds r3, r7, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r5, #0xd4\n"
    "lsls r5, r5, #3\n"
    "add r5, sb\n"
    "ldr r0, [r5]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_0fac\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_0fac:\n"
    "str r4, [r5]\n"
    "adds r0, r4, #0\n"
    "movs r1, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "movs r3, #0\n"
#if defined(REGION_JP)
    "str r3, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r3, [sp, #0xbc]\n"
#endif
    ".Lwatering_06_0fba:\n"
    "movs r7, #0\n"
#if defined(REGION_JP)
    "ldr r4, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r4, [sp, #0xbc]\n"
#endif
    "lsls r4, r4, #2\n"
    "mov sl, r4\n"
#if defined(REGION_JP)
    "ldr r5, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r5, [sp, #0xbc]\n"
#endif
    "lsls r5, r5, #4\n"
    "mov r8, r5\n"
    ".Lwatering_06_0fc8:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xbc]\n"
#endif
    "add r0, sl\n"
    "adds r5, r0, r7\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "movs r6, #0\n"
    "strh r6, [r4]\n"
    "strh r6, [r4, #2]\n"
    "strh r6, [r4, #4]\n"
    "strh r6, [r4, #6]\n"
    "strh r6, [r4, #8]\n"
    "movs r0, #0\n"
    "str r0, [r4, #0xc]\n"
    "movs r1, #0\n"
    "strb r1, [r4, #0x10]\n"
    "strb r1, [r4, #0x11]\n"
    "str r0, [r4, #0x14]\n"
    "strb r1, [r4, #0x18]\n"
    "lsls r6, r5, #2\n"
    "mov r2, sb\n"
    "adds r5, r6, r2\n"
    "ldr r3, .Lwatering_06_110c\n"
    "adds r5, r5, r3\n"
    "ldr r0, [r5]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_1004\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_1004:\n"
    "str r4, [r5]\n"
    "mov r4, sb\n"
    "adds r0, r6, r4\n"
    "ldr r5, .Lwatering_06_110c\n"
    "adds r0, r0, r5\n"
    "ldr r1, [r0]\n"
    "lsls r0, r7, #4\n"
    "adds r0, #0x50\n"
    "strh r0, [r1]\n"
    "adds r0, r6, r4\n"
    "adds r0, r0, r5\n"
    "ldr r1, [r0]\n"
    "mov r0, r8\n"
    "adds r0, #0x28\n"
    "strh r0, [r1, #2]\n"
    "adds r0, r6, r4\n"
    "adds r0, r0, r5\n"
    "ldr r4, [r0]\n"
    "ldr r5, .Lwatering_06_1110\n"
    "add r5, sb\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "mov r1, sb\n"
    "adds r0, r6, r1\n"
    "ldr r2, .Lwatering_06_110c\n"
    "adds r0, r0, r2\n"
    "ldr r1, [r0]\n"
    "movs r0, #5\n"
    "strh r0, [r1, #4]\n"
    "mov r3, sb\n"
    "adds r0, r6, r3\n"
    "adds r0, r0, r2\n"
    "ldr r0, [r0]\n"
    "movs r4, #1\n"
    "strh r4, [r0, #8]\n"
    "adds r0, r6, r3\n"
    "adds r0, r0, r2\n"
    "ldr r0, [r0]\n"
    "movs r6, #1\n"
    "strb r6, [r0, #0x18]\n"
    "adds r7, #1\n"
    "cmp r7, #4\n"
    "ble .Lwatering_06_0fc8\n"
    "movs r0, #0xd4\n"
    "lsls r0, r0, #3\n"
    "add r0, sb\n"
    "ldr r0, [r0]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "movs r1, #0xe1\n"
    "lsls r1, r1, #3\n"
    "add r1, sb\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldm r0!, {r2, r3, r7}\n"
    "stm r1!, {r2, r3, r7}\n"
    "ldm r0!, {r4, r6, r7}\n"
    "stm r1!, {r4, r6, r7}\n"
    "ldm r0!, {r2, r3}\n"
    "stm r1!, {r2, r3}\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r4, #0xe2\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_10c0\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_06_10c0:\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lwatering_06_1114\n"
    "adds r2, r2, r4\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_1118\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_10e6\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r5, r7}\n"
    "stm r0!, {r2, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_10e6:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_11e4\n"
    ".align 2, 0\n"
    ".Lwatering_06_10f0: .word 0x52c\n"
    ".Lwatering_06_10f4: .word 0x5f4\n"
    ".Lwatering_06_10f8: .word 0x42c\n"
    ".Lwatering_06_10fc: .word 0x8b4\n"
    ".Lwatering_06_1100: .word 0x8b5\n"
    ".Lwatering_06_1104: .word 0x84c\n"
    ".Lwatering_06_1108: .word 0x534\n"
    ".Lwatering_06_110c: .word 0x6a4\n"
    ".Lwatering_06_1110: .word 0x854\n"
#if defined(REGION_JP)
    ".Lwatering_06_1114: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_1114: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_06_1118:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
    "add r1, sp, #0xa4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
    "add r1, sp, #0xa0\n"
#endif
    "movs r3, #1\n"
    "str r3, [r1]\n"
    "ldr r0, [r6]\n"
#if defined(REGION_JP)
    "ldr r4, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r4, [sp, #0xcc]\n"
#endif
    "subs r0, r4, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "add r0, sp, #0xa0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x9c\n"
#endif
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "mov sl, r1\n"
    "cmp r4, r2\n"
    "bhs .Lwatering_06_1136\n"
    "mov r0, sl\n"
    ".Lwatering_06_1136:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_1154\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_1158\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_1158\n"
    ".Lwatering_06_1154:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_1158:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r5, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r5, [sp, #0xcc]\n"
#endif
    "cmp r2, r5\n"
    "beq .Lwatering_06_1180\n"
    ".Lwatering_06_1166:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_1176\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_1176:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "bne .Lwatering_06_1166\n"
    ".Lwatering_06_1180:\n"
    "adds r5, r3, #0\n"
    "mov r0, sl\n"
    "ldr r1, [r0]\n"
    "cmp r1, #1\n"
    "bne .Lwatering_06_119e\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_119a\n"
    "adds r0, r5, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_119a:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_11c0\n"
    ".Lwatering_06_119e:\n"
    "adds r3, r1, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_11be\n"
    ".Lwatering_06_11a6:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_11b6\n"
    "adds r0, r2, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_11b6:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_11a6\n"
    ".Lwatering_06_11be:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_11c0:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_11d0\n"
    ".Lwatering_06_11ca:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_11ca\n"
    ".Lwatering_06_11d0:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_11d8\n"
    "bl free\n"
    ".Lwatering_06_11d8:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_11e4:\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xe3\n"
    "lsls r2, r2, #3\n"
    "add r2, sb\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_11fe\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_06_11fe:\n"
    "adds r6, r4, #0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r2, .Lwatering_06_122c\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "mov sl, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_1230\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_1224\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_1224:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_12f8\n"
#if defined(REGION_JP)
    ".Lwatering_06_122c: .word 0x50002a0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lwatering_06_122c: .word OBJ_PLTT + 5 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_06_1230:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "movs r0, #1\n"
#if defined(REGION_JP)
    "add r1, sp, #0xac\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0xa8\n"
#endif
    "str r0, [r1]\n"
    "ldr r0, [r6]\n"
#if defined(REGION_JP)
    "ldr r5, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r5, [sp, #0xcc]\n"
#endif
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "add r0, sp, #0xa8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0xa4\n"
#endif
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
    "bhs .Lwatering_06_124c\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_124c:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_126a\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_126e\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_126e\n"
    ".Lwatering_06_126a:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_126e:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_1296\n"
    ".Lwatering_06_127c:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_128c\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_128c:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_127c\n"
    ".Lwatering_06_1296:\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r1, [sp, #0xac]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, [sp, #0xa8]\n"
#endif
    "cmp r1, #1\n"
    "bne .Lwatering_06_12b2\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_12ae\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_12ae:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_12d4\n"
    ".Lwatering_06_12b2:\n"
    "adds r3, r1, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_12d2\n"
    ".Lwatering_06_12ba:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_12ca\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_12ca:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_12ba\n"
    ".Lwatering_06_12d2:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_12d4:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_12e4\n"
    ".Lwatering_06_12de:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_12de\n"
    ".Lwatering_06_12e4:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_12ec\n"
    "bl free\n"
    ".Lwatering_06_12ec:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_12f8:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xbc]\n"
#endif
    "adds r0, #1\n"
#if defined(REGION_JP)
    "str r0, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r0, [sp, #0xbc]\n"
#endif
    "cmp r0, #4\n"
    "bgt .Lwatering_06_1304\n"
    "b .Lwatering_06_0fba\n"
    ".Lwatering_06_1304:\n"
    "movs r0, #0x14\n"
    "bl __builtin_new\n"
    "movs r1, #0xa6\n"
    "lsls r1, r1, #3\n"
    "add r1, sb\n"
    "ldr r1, [r1]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r4, r0, #0\n"
    "movs r5, #0xc3\n"
    "lsls r5, r5, #3\n"
    "add r5, sb\n"
    "ldr r0, [r5]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_132e\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_132e:\n"
    "str r4, [r5]\n"
    "adds r0, r4, #0\n"
    "movs r1, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "movs r1, #0\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xbc]\n"
#endif
    ".Lwatering_06_133c:\n"
    "movs r7, #0\n"
#if defined(REGION_JP)
    "ldr r2, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r2, [sp, #0xbc]\n"
#endif
    "lsls r2, r2, #2\n"
    "mov sl, r2\n"
#if defined(REGION_JP)
    "ldr r3, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r3, [sp, #0xbc]\n"
#endif
    "lsls r3, r3, #4\n"
    "mov r8, r3\n"
#if defined(REGION_JP)
    "ldr r4, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r4, [sp, #0xbc]\n"
#endif
    "adds r4, #1\n"
#if defined(REGION_JP)
    "str r4, [sp, #0xc8]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r4, [sp, #0xc4]\n"
#endif
    ".Lwatering_06_1350:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xbc]\n"
#endif
    "add r0, sl\n"
    "adds r5, r0, r7\n"
    "movs r0, #0x1c\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "movs r6, #0\n"
    "strh r6, [r4]\n"
    "strh r6, [r4, #2]\n"
    "strh r6, [r4, #4]\n"
    "strh r6, [r4, #6]\n"
    "strh r6, [r4, #8]\n"
    "movs r0, #0\n"
    "str r0, [r4, #0xc]\n"
    "movs r1, #0\n"
    "strb r1, [r4, #0x10]\n"
    "strb r1, [r4, #0x11]\n"
    "str r0, [r4, #0x14]\n"
    "strb r1, [r4, #0x18]\n"
    "lsls r6, r5, #2\n"
    "mov r2, sb\n"
    "adds r5, r6, r2\n"
    "ldr r3, .Lwatering_06_1478\n"
    "adds r5, r5, r3\n"
    "ldr r0, [r5]\n"
    "cmp r4, r0\n"
    "beq .Lwatering_06_138c\n"
    "bl __builtin_delete\n"
    ".Lwatering_06_138c:\n"
    "str r4, [r5]\n"
    "mov r4, sb\n"
    "adds r0, r6, r4\n"
    "ldr r5, .Lwatering_06_1478\n"
    "adds r0, r0, r5\n"
    "ldr r1, [r0]\n"
    "lsls r0, r7, #4\n"
    "adds r0, #0x50\n"
    "strh r0, [r1]\n"
    "adds r0, r6, r4\n"
    "adds r0, r0, r5\n"
    "ldr r1, [r0]\n"
    "mov r0, r8\n"
    "adds r0, #0x28\n"
    "strh r0, [r1, #2]\n"
    "adds r0, r6, r4\n"
    "adds r0, r0, r5\n"
    "ldr r4, [r0]\n"
    "ldr r5, .Lwatering_06_147c\n"
    "add r5, sb\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "strh r0, [r4, #6]\n"
    "mov r1, sb\n"
    "adds r0, r6, r1\n"
    "ldr r2, .Lwatering_06_1478\n"
    "adds r0, r0, r2\n"
    "ldr r1, [r0]\n"
    "movs r0, #6\n"
    "strh r0, [r1, #4]\n"
    "mov r3, sb\n"
    "adds r0, r6, r3\n"
    "adds r0, r0, r2\n"
    "ldr r0, [r0]\n"
    "movs r4, #1\n"
    "strh r4, [r0, #8]\n"
    "adds r0, r6, r3\n"
    "adds r0, r0, r2\n"
    "ldr r0, [r0]\n"
    "movs r6, #1\n"
    "strb r6, [r0, #0x18]\n"
    "adds r7, #1\n"
    "cmp r7, #4\n"
    "ble .Lwatering_06_1350\n"
    "movs r0, #0xc3\n"
    "lsls r0, r0, #3\n"
    "add r0, sb\n"
    "ldr r0, [r0]\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0, #4]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r0, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "movs r1, #0xd0\n"
    "lsls r1, r1, #3\n"
    "add r1, sb\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldm r0!, {r2, r3, r7}\n"
    "stm r1!, {r2, r3, r7}\n"
    "ldm r0!, {r4, r6, r7}\n"
    "stm r1!, {r4, r6, r7}\n"
    "ldm r0!, {r2, r3}\n"
    "stm r1!, {r2, r3}\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r6, r0, #0\n"
    "movs r4, #0xd1\n"
    "lsls r4, r4, #3\n"
    "add r4, sb\n"
    "ldr r7, [r4]\n"
    "ldr r1, [r5, #4]\n"
    "adds r0, r5, #0\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_1448\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_06_1448:\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lwatering_06_1480\n"
    "adds r2, r2, r4\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "adds r1, r7, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_1484\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_146e\n"
    "adds r0, r1, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r5, r7}\n"
    "stm r0!, {r2, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_146e:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_1550\n"
    ".align 2, 0\n"
    ".Lwatering_06_1478: .word 0x61c\n"
    ".Lwatering_06_147c: .word 0x85c\n"
#if defined(REGION_JP)
    ".Lwatering_06_1480: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_06_1480: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_06_1484:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
    "add r1, sp, #0xb4\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
    "add r1, sp, #0xb0\n"
#endif
    "movs r3, #1\n"
    "str r3, [r1]\n"
    "ldr r0, [r6]\n"
#if defined(REGION_JP)
    "ldr r4, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r4, [sp, #0xcc]\n"
#endif
    "subs r0, r4, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "add r0, sp, #0xb0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0xac\n"
#endif
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "mov sl, r1\n"
    "cmp r4, r2\n"
    "bhs .Lwatering_06_14a2\n"
    "mov r0, sl\n"
    ".Lwatering_06_14a2:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_14c0\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_14c4\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_14c4\n"
    ".Lwatering_06_14c0:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_14c4:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r5, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r5, [sp, #0xcc]\n"
#endif
    "cmp r2, r5\n"
    "beq .Lwatering_06_14ec\n"
    ".Lwatering_06_14d2:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_14e2\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_14e2:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "bne .Lwatering_06_14d2\n"
    ".Lwatering_06_14ec:\n"
    "adds r5, r3, #0\n"
    "mov r0, sl\n"
    "ldr r1, [r0]\n"
    "cmp r1, #1\n"
    "bne .Lwatering_06_150a\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_1506\n"
    "adds r0, r5, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_1506:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_152c\n"
    ".Lwatering_06_150a:\n"
    "adds r3, r1, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_152a\n"
    ".Lwatering_06_1512:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_1522\n"
    "adds r0, r2, #0\n"
#if defined(REGION_JP)
    "add r1, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0x14\n"
#endif
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_1522:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_1512\n"
    ".Lwatering_06_152a:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_152c:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_153c\n"
    ".Lwatering_06_1536:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_1536\n"
    ".Lwatering_06_153c:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_1544\n"
    "bl free\n"
    ".Lwatering_06_1544:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_1550:\n"
    "mov r0, sb\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xd2\n"
    "lsls r2, r2, #3\n"
    "add r2, sb\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_156a\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_06_156a:\n"
    "adds r6, r4, #0\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "ldr r2, .Lwatering_06_1598\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
#if defined(REGION_JP)
    "add r0, sp, #0x18\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0x14\n"
#endif
    "mov sl, r0\n"
    "ldr r1, [r6, #4]\n"
    "ldr r0, [r6, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_06_159c\n"
    "cmp r1, #0\n"
    "beq .Lwatering_06_1590\n"
    "adds r0, r1, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_1590:\n"
    "ldr r0, [r6, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r6, #4]\n"
    "b .Lwatering_06_1664\n"
#if defined(REGION_JP)
    ".Lwatering_06_1598: .word 0x50002c0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lwatering_06_1598: .word OBJ_PLTT + 6 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_06_159c:\n"
#if defined(REGION_JP)
    "str r1, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r1, [sp, #0xcc]\n"
#endif
    "movs r0, #1\n"
#if defined(REGION_JP)
    "add r1, sp, #0xbc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r1, sp, #0xb8\n"
#endif
    "str r0, [r1]\n"
    "ldr r0, [r6]\n"
#if defined(REGION_JP)
    "ldr r5, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r5, [sp, #0xcc]\n"
#endif
    "subs r0, r5, r0\n"
    "asrs r4, r0, #4\n"
#if defined(REGION_JP)
    "add r0, sp, #0xb8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add r0, sp, #0xb4\n"
#endif
    "str r4, [r0]\n"
    "ldr r2, [r1]\n"
    "cmp r4, r2\n"
    "bhs .Lwatering_06_15b8\n"
    "adds r0, r1, #0\n"
    ".Lwatering_06_15b8:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_15d6\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_06_15da\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_06_15da\n"
    ".Lwatering_06_15d6:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lwatering_06_15da:\n"
    "adds r5, r0, #0\n"
#if defined(REGION_JP)
    "str r5, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "str r5, [sp, #0xd0]\n"
#endif
    "ldr r2, [r6]\n"
    "adds r3, r5, #0\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xcc]\n"
#endif
    "cmp r2, r7\n"
    "beq .Lwatering_06_1602\n"
    ".Lwatering_06_15e8:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_15f8\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_15f8:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xcc]\n"
#endif
    "cmp r2, r0\n"
    "bne .Lwatering_06_15e8\n"
    ".Lwatering_06_1602:\n"
    "adds r5, r3, #0\n"
#if defined(REGION_JP)
    "ldr r1, [sp, #0xbc]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r1, [sp, #0xb8]\n"
#endif
    "cmp r1, #1\n"
    "bne .Lwatering_06_161e\n"
    "cmp r5, #0\n"
    "beq .Lwatering_06_161a\n"
    "adds r0, r5, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_161a:\n"
    "adds r5, #0x10\n"
    "b .Lwatering_06_1640\n"
    ".Lwatering_06_161e:\n"
    "adds r3, r1, #0\n"
    "adds r2, r5, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_06_163e\n"
    ".Lwatering_06_1626:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_06_1636\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r5, r7}\n"
    "stm r0!, {r4, r5, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_06_1636:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_06_1626\n"
    ".Lwatering_06_163e:\n"
    "adds r5, r2, #0\n"
    ".Lwatering_06_1640:\n"
    "ldr r2, [r6, #4]\n"
    "ldr r0, [r6]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_06_1650\n"
    ".Lwatering_06_164a:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_06_164a\n"
    ".Lwatering_06_1650:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_06_1658\n"
    "bl free\n"
    ".Lwatering_06_1658:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xd0]\n"
#endif
    "add r0, r8\n"
#if defined(REGION_JP)
    "ldr r7, [sp, #0xd4]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r7, [sp, #0xd0]\n"
#endif
    "str r7, [r6]\n"
    "str r5, [r6, #4]\n"
    "str r0, [r6, #0xc]\n"
    ".Lwatering_06_1664:\n"
#if defined(REGION_JP)
    "ldr r0, [sp, #0xc8]\n"
    "str r0, [sp, #0xc0]\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "ldr r0, [sp, #0xc4]\n"
    "str r0, [sp, #0xbc]\n"
#endif
    "cmp r0, #4\n"
    "bgt .Lwatering_06_166e\n"
    "b .Lwatering_06_133c\n"
    ".Lwatering_06_166e:\n"
#if defined(REGION_JP)
    "add sp, #0xd8\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "add sp, #0xd4\n"
#endif
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    "\n"
    "thumb_func_start DrawWateringMinigameFrame\n"
    "DrawWateringMinigameFrame:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x58\n"
    "mov r8, r0\n"
    "ldr r0, .Lwatering_07_0254\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_00b6\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xf4\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0032\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_0032:\n"
    "ldr r0, .Lwatering_07_0258\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r0, #0xf9\n"
    "lsls r0, r0, #3\n"
    "add r0, r8\n"
    "ldr r1, [r0]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0056\n"
    "ldrh r2, [r0, #4]\n"
    ".Lwatering_07_0056:\n"
    "ldr r0, .Lwatering_07_025c\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r0, #0xfe\n"
    "lsls r0, r0, #3\n"
    "add r0, r8\n"
    "ldr r1, [r0]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_007a\n"
    "ldrh r2, [r0, #4]\n"
    ".Lwatering_07_007a:\n"
    "ldr r0, .Lwatering_07_0260\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "movs r4, #0xef\n"
    "lsls r4, r4, #3\n"
    "add r4, r8\n"
    "movs r5, #3\n"
    ".Lwatering_07_008e:\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r3, r0, #0\n"
    "ldrb r2, [r3]\n"
    "cmp r2, #0x7f\n"
    "bhi .Lwatering_07_00ae\n"
    "lsls r1, r2, #3\n"
    "adds r1, #4\n"
    "adds r1, r3, r1\n"
    "ldr r0, [r4]\n"
    "str r0, [r1]\n"
    "ldrh r0, [r4, #4]\n"
    "strh r0, [r1, #4]\n"
    "adds r0, r2, #1\n"
    "strb r0, [r3]\n"
    ".Lwatering_07_00ae:\n"
    "adds r4, #8\n"
    "subs r5, #1\n"
    "cmp r5, #0\n"
    "bge .Lwatering_07_008e\n"
    ".Lwatering_07_00b6:\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r3, r0, #0\n"
    "movs r1, #0xa9\n"
    "lsls r1, r1, #3\n"
    "add r1, r8\n"
    "ldrb r2, [r3]\n"
    "cmp r2, #0x7f\n"
    "bhi .Lwatering_07_00e0\n"
    "lsls r0, r2, #3\n"
    "adds r0, #4\n"
    "adds r0, r3, r0\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    "ldr r1, .Lwatering_07_0264\n"
    "add r1, r8\n"
    "ldrh r1, [r1]\n"
    "strh r1, [r0, #4]\n"
    "adds r0, r2, #1\n"
    "strb r0, [r3]\n"
    ".Lwatering_07_00e0:\n"
    "ldr r0, .Lwatering_07_0268\n"
    "add r0, r8\n"
    "ldr r1, [r0]\n"
    "cmp r1, #4\n"
    "bne .Lwatering_07_00f4\n"
    "ldr r0, .Lwatering_07_026c\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r0, #1\n"
    "beq .Lwatering_07_0104\n"
    ".Lwatering_07_00f4:\n"
    "cmp r1, #3\n"
    "bne .Lwatering_07_012a\n"
    "movs r0, #0x8a\n"
    "lsls r0, r0, #4\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r0, #2\n"
    "beq .Lwatering_07_012a\n"
    ".Lwatering_07_0104:\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xab\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_011e\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_011e:\n"
    "ldr r0, .Lwatering_07_0270\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lwatering_07_012a:\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xb0\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0144\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_0144:\n"
    "ldr r0, .Lwatering_07_0274\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "ldr r0, .Lwatering_07_0278\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_017e\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r0, #0xeb\n"
    "lsls r0, r0, #3\n"
    "add r0, r8\n"
    "ldr r1, [r0]\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0172\n"
    "ldrh r2, [r0, #4]\n"
    ".Lwatering_07_0172:\n"
    "ldr r0, .Lwatering_07_027c\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lwatering_07_017e:\n"
    "ldr r0, .Lwatering_07_0280\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r0, #9\n"
    "beq .Lwatering_07_018a\n"
    "b .Lwatering_07_0494\n"
    ".Lwatering_07_018a:\n"
    "ldr r1, .Lwatering_07_0284\n"
    "add r1, r8\n"
    "ldr r2, [r1]\n"
    "ldr r0, .Lwatering_07_0288\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "subs r0, #8\n"
    "strh r0, [r2]\n"
    "ldr r1, [r1]\n"
    "ldr r0, .Lwatering_07_028c\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "subs r0, #0x20\n"
    "strh r0, [r1, #2]\n"
    "movs r5, #0xe5\n"
    "lsls r5, r5, #3\n"
    "add r5, r8\n"
    "ldr r0, [r5]\n"
    "bl UpdateIndexedResourceHandle\n"
    "adds r1, r0, #0\n"
    "lsls r0, r1, #0x1e\n"
    "cmp r0, #0\n"
    "blt .Lwatering_07_01bc\n"
    "b .Lwatering_07_046e\n"
    ".Lwatering_07_01bc:\n"
    "lsls r0, r1, #0x1d\n"
    "cmp r0, #0\n"
    "bge .Lwatering_07_01c8\n"
    "ldr r1, [r5]\n"
    "movs r0, #0\n"
    "strh r0, [r1, #0x10]\n"
    ".Lwatering_07_01c8:\n"
    "movs r4, #0xe6\n"
    "lsls r4, r4, #3\n"
    "add r4, r8\n"
    "ldr r0, [r5]\n"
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
    "mov r0, r8\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "movs r4, #0xe7\n"
    "lsls r4, r4, #3\n"
    "add r4, r8\n"
    "ldr r6, [r4]\n"
    "ldr r0, .Lwatering_07_0290\n"
    "add r0, r8\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0224\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_07_0224:\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lwatering_07_0294\n"
    "adds r2, r2, r4\n"
    "mov r0, sp\n"
    "adds r1, r6, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_07_0298\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_024c\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r6, r7}\n"
    "stm r0!, {r2, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_024c:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lwatering_07_035e\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_07_0254: .word 0x96b\n"
    ".Lwatering_07_0258: .word 0x79c\n"
    ".Lwatering_07_025c: .word 0x7c4\n"
    ".Lwatering_07_0260: .word 0x7ec\n"
    ".Lwatering_07_0264: .word 0x54c\n"
    ".Lwatering_07_0268: .word 0x89c\n"
    ".Lwatering_07_026c: .word 0x8a4\n"
    ".Lwatering_07_0270: .word 0x554\n"
    ".Lwatering_07_0274: .word 0x57c\n"
    ".Lwatering_07_0278: .word 0x96d\n"
    ".Lwatering_07_027c: .word 0x754\n"
    ".Lwatering_07_0280: .word 0x8bc\n"
    ".Lwatering_07_0284: .word 0x72c\n"
    ".Lwatering_07_0288: .word 0x8b4\n"
    ".Lwatering_07_028c: .word 0x8b5\n"
    ".Lwatering_07_0290: .word 0x86c\n"
#if defined(REGION_JP)
    ".Lwatering_07_0294: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_07_0294: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_07_0298:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x24]\n"
    "ldr r0, [r5]\n"
    "adds r3, r1, #0\n"
    "subs r0, r3, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x20]\n"
    "add r1, sp, #0x24\n"
    "add r0, sp, #0x20\n"
    "cmp r4, #1\n"
    "bhs .Lwatering_07_02b2\n"
    "adds r0, r1, #0\n"
    ".Lwatering_07_02b2:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_02d0\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_07_02d4\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_07_02d4\n"
    ".Lwatering_07_02d0:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lwatering_07_02d4:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x54]\n"
    "ldr r2, [r5]\n"
    "adds r3, r4, #0\n"
    "ldr r4, [sp, #0x50]\n"
    "cmp r2, r4\n"
    "beq .Lwatering_07_02fc\n"
    ".Lwatering_07_02e2:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_02f2\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_02f2:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r6, [sp, #0x50]\n"
    "cmp r2, r6\n"
    "bne .Lwatering_07_02e2\n"
    ".Lwatering_07_02fc:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x24]\n"
    "cmp r0, #1\n"
    "bne .Lwatering_07_0318\n"
    "cmp r4, #0\n"
    "beq .Lwatering_07_0314\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0314:\n"
    "adds r4, #0x10\n"
    "b .Lwatering_07_033a\n"
    ".Lwatering_07_0318:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0338\n"
    ".Lwatering_07_0320:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_07_0330\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0330:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_07_0320\n"
    ".Lwatering_07_0338:\n"
    "adds r4, r2, #0\n"
    ".Lwatering_07_033a:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_07_034a\n"
    ".Lwatering_07_0344:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_07_0344\n"
    ".Lwatering_07_034a:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0352\n"
    "bl free\n"
    ".Lwatering_07_0352:\n"
    "ldr r0, [sp, #0x54]\n"
    "add r0, sb\n"
    "ldr r1, [sp, #0x54]\n"
    "str r1, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lwatering_07_035e:\n"
    "mov r0, r8\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xe8\n"
    "lsls r2, r2, #3\n"
    "add r2, r8\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0378\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_07_0378:\n"
    "adds r5, r4, #0\n"
    "mov r0, sp\n"
    "ldr r2, .Lwatering_07_03a4\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_07_03a8\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_039c\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_039c:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lwatering_07_046e\n"
#if defined(REGION_JP)
    ".Lwatering_07_03a4: .word 0x5000300\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lwatering_07_03a4: .word OBJ_PLTT + 8 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_07_03a8:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x2c]\n"
    "ldr r0, [r5]\n"
    "adds r6, r1, #0\n"
    "subs r0, r6, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x28]\n"
    "add r1, sp, #0x2c\n"
    "add r0, sp, #0x28\n"
    "cmp r4, #1\n"
    "bhs .Lwatering_07_03c2\n"
    "adds r0, r1, #0\n"
    ".Lwatering_07_03c2:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_03e0\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_07_03e4\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_07_03e4\n"
    ".Lwatering_07_03e0:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lwatering_07_03e4:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x54]\n"
    "ldr r2, [r5]\n"
    "adds r3, r4, #0\n"
    "ldr r7, [sp, #0x50]\n"
    "cmp r2, r7\n"
    "beq .Lwatering_07_040c\n"
    ".Lwatering_07_03f2:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0402\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0402:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x50]\n"
    "cmp r2, r0\n"
    "bne .Lwatering_07_03f2\n"
    ".Lwatering_07_040c:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x2c]\n"
    "cmp r0, #1\n"
    "bne .Lwatering_07_0428\n"
    "cmp r4, #0\n"
    "beq .Lwatering_07_0424\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0424:\n"
    "adds r4, #0x10\n"
    "b .Lwatering_07_044a\n"
    ".Lwatering_07_0428:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0448\n"
    ".Lwatering_07_0430:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_07_0440\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0440:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_07_0430\n"
    ".Lwatering_07_0448:\n"
    "adds r4, r2, #0\n"
    ".Lwatering_07_044a:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_07_045a\n"
    ".Lwatering_07_0454:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_07_0454\n"
    ".Lwatering_07_045a:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0462\n"
    "bl free\n"
    ".Lwatering_07_0462:\n"
    "ldr r0, [sp, #0x54]\n"
    "add r0, sb\n"
    "ldr r7, [sp, #0x54]\n"
    "str r7, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lwatering_07_046e:\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xe6\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0488\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_0488:\n"
    "ldr r0, .Lwatering_07_04c8\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lwatering_07_0494:\n"
    "ldr r0, .Lwatering_07_04cc\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lwatering_07_04a0\n"
    "b .Lwatering_07_07a8\n"
    ".Lwatering_07_04a0:\n"
    "ldr r0, .Lwatering_07_04d0\n"
    "add r0, r8\n"
    "ldr r0, [r0]\n"
    "cmp r0, #2\n"
    "beq .Lwatering_07_04e0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_04e0\n"
    "ldr r2, .Lwatering_07_04d4\n"
    "add r2, r8\n"
    "ldr r1, [r2]\n"
    "ldr r0, .Lwatering_07_04d8\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1]\n"
    "ldr r1, [r2]\n"
    "ldr r0, .Lwatering_07_04dc\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "adds r0, #0xf\n"
    "b .Lwatering_07_04f6\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_07_04c8: .word 0x72c\n"
    ".Lwatering_07_04cc: .word 0x8c5\n"
    ".Lwatering_07_04d0: .word 0x89c\n"
    ".Lwatering_07_04d4: .word 0x5f4\n"
    ".Lwatering_07_04d8: .word 0x8b4\n"
    ".Lwatering_07_04dc: .word 0x8b5\n"
    ".Lwatering_07_04e0:\n"
    "ldr r2, .Lwatering_07_0598\n"
    "add r2, r8\n"
    "ldr r1, [r2]\n"
    "ldr r0, .Lwatering_07_059c\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1]\n"
    "ldr r1, [r2]\n"
    "ldr r0, .Lwatering_07_05a0\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    ".Lwatering_07_04f6:\n"
    "strh r0, [r1, #2]\n"
    "movs r5, #0xbe\n"
    "lsls r5, r5, #3\n"
    "add r5, r8\n"
    "ldr r0, [r5]\n"
    "bl UpdateIndexedResourceHandle\n"
    "lsls r0, r0, #0x1e\n"
    "cmp r0, #0\n"
    "blt .Lwatering_07_050c\n"
    "b .Lwatering_07_0782\n"
    ".Lwatering_07_050c:\n"
    "movs r4, #0xbf\n"
    "lsls r4, r4, #3\n"
    "add r4, r8\n"
    "ldr r0, [r5]\n"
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
    "mov r0, r8\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "movs r4, #0xc0\n"
    "lsls r4, r4, #3\n"
    "add r4, r8\n"
    "ldr r6, [r4]\n"
    "ldr r0, .Lwatering_07_05a4\n"
    "add r0, r8\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0568\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_07_0568:\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lwatering_07_05a8\n"
    "adds r2, r2, r4\n"
    "mov r0, sp\n"
    "adds r1, r6, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_07_05ac\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0590\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r6, r7}\n"
    "stm r0!, {r2, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0590:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lwatering_07_0672\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_07_0598: .word 0x5f4\n"
    ".Lwatering_07_059c: .word 0x97d\n"
    ".Lwatering_07_05a0: .word 0x97e\n"
    ".Lwatering_07_05a4: .word 0x84c\n"
#if defined(REGION_JP)
    ".Lwatering_07_05a8: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_07_05a8: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_07_05ac:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x34]\n"
    "ldr r0, [r5]\n"
    "adds r3, r1, #0\n"
    "subs r0, r3, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x30]\n"
    "add r1, sp, #0x34\n"
    "add r0, sp, #0x30\n"
    "cmp r4, #1\n"
    "bhs .Lwatering_07_05c6\n"
    "adds r0, r1, #0\n"
    ".Lwatering_07_05c6:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_05e4\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_07_05e8\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_07_05e8\n"
    ".Lwatering_07_05e4:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lwatering_07_05e8:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x54]\n"
    "ldr r2, [r5]\n"
    "adds r3, r4, #0\n"
    "ldr r4, [sp, #0x50]\n"
    "cmp r2, r4\n"
    "beq .Lwatering_07_0610\n"
    ".Lwatering_07_05f6:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0606\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0606:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r6, [sp, #0x50]\n"
    "cmp r2, r6\n"
    "bne .Lwatering_07_05f6\n"
    ".Lwatering_07_0610:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x34]\n"
    "cmp r0, #1\n"
    "bne .Lwatering_07_062c\n"
    "cmp r4, #0\n"
    "beq .Lwatering_07_0628\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0628:\n"
    "adds r4, #0x10\n"
    "b .Lwatering_07_064e\n"
    ".Lwatering_07_062c:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_064c\n"
    ".Lwatering_07_0634:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_07_0644\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0644:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_07_0634\n"
    ".Lwatering_07_064c:\n"
    "adds r4, r2, #0\n"
    ".Lwatering_07_064e:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_07_065e\n"
    ".Lwatering_07_0658:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_07_0658\n"
    ".Lwatering_07_065e:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0666\n"
    "bl free\n"
    ".Lwatering_07_0666:\n"
    "ldr r0, [sp, #0x54]\n"
    "add r0, sb\n"
    "ldr r1, [sp, #0x54]\n"
    "str r1, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lwatering_07_0672:\n"
    "mov r0, r8\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xc1\n"
    "lsls r2, r2, #3\n"
    "add r2, r8\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_068c\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_07_068c:\n"
    "adds r5, r4, #0\n"
    "mov r0, sp\n"
    "ldr r2, .Lwatering_07_06b8\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_07_06bc\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_06b0\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_06b0:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lwatering_07_0782\n"
#if defined(REGION_JP)
    ".Lwatering_07_06b8: .word 0x5000280\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lwatering_07_06b8: .word OBJ_PLTT + 4 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_07_06bc:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x3c]\n"
    "ldr r0, [r5]\n"
    "adds r6, r1, #0\n"
    "subs r0, r6, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x38]\n"
    "add r1, sp, #0x3c\n"
    "add r0, sp, #0x38\n"
    "cmp r4, #1\n"
    "bhs .Lwatering_07_06d6\n"
    "adds r0, r1, #0\n"
    ".Lwatering_07_06d6:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_06f4\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_07_06f8\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_07_06f8\n"
    ".Lwatering_07_06f4:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lwatering_07_06f8:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x54]\n"
    "ldr r2, [r5]\n"
    "adds r3, r4, #0\n"
    "ldr r7, [sp, #0x50]\n"
    "cmp r2, r7\n"
    "beq .Lwatering_07_0720\n"
    ".Lwatering_07_0706:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0716\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0716:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x50]\n"
    "cmp r2, r0\n"
    "bne .Lwatering_07_0706\n"
    ".Lwatering_07_0720:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x3c]\n"
    "cmp r0, #1\n"
    "bne .Lwatering_07_073c\n"
    "cmp r4, #0\n"
    "beq .Lwatering_07_0738\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0738:\n"
    "adds r4, #0x10\n"
    "b .Lwatering_07_075e\n"
    ".Lwatering_07_073c:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_075c\n"
    ".Lwatering_07_0744:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_07_0754\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0754:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_07_0744\n"
    ".Lwatering_07_075c:\n"
    "adds r4, r2, #0\n"
    ".Lwatering_07_075e:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_07_076e\n"
    ".Lwatering_07_0768:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_07_0768\n"
    ".Lwatering_07_076e:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0776\n"
    "bl free\n"
    ".Lwatering_07_0776:\n"
    "ldr r0, [sp, #0x54]\n"
    "add r0, sb\n"
    "ldr r7, [sp, #0x54]\n"
    "str r7, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lwatering_07_0782:\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xbf\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_079c\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_079c:\n"
    "ldr r0, .Lwatering_07_0888\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lwatering_07_07a8:\n"
    "ldr r2, .Lwatering_07_088c\n"
    "add r2, r8\n"
    "ldr r1, [r2]\n"
    "ldr r0, .Lwatering_07_0890\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1]\n"
    "ldr r1, [r2]\n"
    "ldr r0, .Lwatering_07_0894\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1, #2]\n"
    "ldr r5, .Lwatering_07_0898\n"
    "add r5, r8\n"
    "ldrb r0, [r5]\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_07e8\n"
    "movs r0, #0xb4\n"
    "lsls r0, r0, #3\n"
    "add r0, r8\n"
    "ldr r4, [r0]\n"
    "mov r0, r8\n"
    "bl GetWateringSpriteResourceIndex\n"
    "adds r1, r0, #0\n"
    "lsls r1, r1, #0x10\n"
    "lsrs r1, r1, #0x10\n"
    "adds r0, r4, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "movs r0, #0\n"
    "strb r0, [r5]\n"
    ".Lwatering_07_07e8:\n"
    "movs r5, #0xb4\n"
    "lsls r5, r5, #3\n"
    "add r5, r8\n"
    "ldr r0, [r5]\n"
    "bl UpdateIndexedResourceHandle\n"
    "lsls r0, r0, #0x1e\n"
    "cmp r0, #0\n"
    "blt .Lwatering_07_07fc\n"
    "b .Lwatering_07_0a7a\n"
    ".Lwatering_07_07fc:\n"
    "movs r4, #0xb5\n"
    "lsls r4, r4, #3\n"
    "add r4, r8\n"
    "ldr r0, [r5]\n"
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
    "mov r0, r8\n"
    "bl GetHardwareDmaQueue\n"
    "adds r5, r0, #0\n"
    "movs r4, #0xb6\n"
    "lsls r4, r4, #3\n"
    "add r4, r8\n"
    "ldr r6, [r4]\n"
    "ldr r0, .Lwatering_07_089c\n"
    "add r0, r8\n"
    "ldr r1, [r0, #4]\n"
    "bl GetObjTileIndex\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r4]\n"
    "movs r3, #0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0858\n"
    "ldrh r3, [r4, #4]\n"
    ".Lwatering_07_0858:\n"
    "lsls r2, r2, #5\n"
    "ldr r4, .Lwatering_07_08a0\n"
    "adds r2, r2, r4\n"
    "mov r0, sp\n"
    "adds r1, r6, #0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_07_08a4\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0880\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r6, r7}\n"
    "stm r0!, {r2, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0880:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lwatering_07_096a\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_07_0888: .word 0x5f4\n"
    ".Lwatering_07_088c: .word 0x5a4\n"
    ".Lwatering_07_0890: .word 0x8b4\n"
    ".Lwatering_07_0894: .word 0x8b5\n"
    ".Lwatering_07_0898: .word 0x8c4\n"
    ".Lwatering_07_089c: .word 0x87c\n"
#if defined(REGION_JP)
    ".Lwatering_07_08a0: .word 0x6010000\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_07_08a0: .word OBJ_VRAM0\n"
#endif
    ".Lwatering_07_08a4:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x44]\n"
    "ldr r0, [r5]\n"
    "adds r3, r1, #0\n"
    "subs r0, r3, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x40]\n"
    "add r1, sp, #0x44\n"
    "add r0, sp, #0x40\n"
    "cmp r4, #1\n"
    "bhs .Lwatering_07_08be\n"
    "adds r0, r1, #0\n"
    ".Lwatering_07_08be:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_08dc\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_07_08e0\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_07_08e0\n"
    ".Lwatering_07_08dc:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lwatering_07_08e0:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x54]\n"
    "ldr r2, [r5]\n"
    "adds r3, r4, #0\n"
    "ldr r4, [sp, #0x50]\n"
    "cmp r2, r4\n"
    "beq .Lwatering_07_0908\n"
    ".Lwatering_07_08ee:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_08fe\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_08fe:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r6, [sp, #0x50]\n"
    "cmp r2, r6\n"
    "bne .Lwatering_07_08ee\n"
    ".Lwatering_07_0908:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x44]\n"
    "cmp r0, #1\n"
    "bne .Lwatering_07_0924\n"
    "cmp r4, #0\n"
    "beq .Lwatering_07_0920\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0920:\n"
    "adds r4, #0x10\n"
    "b .Lwatering_07_0946\n"
    ".Lwatering_07_0924:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0944\n"
    ".Lwatering_07_092c:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_07_093c\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_093c:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_07_092c\n"
    ".Lwatering_07_0944:\n"
    "adds r4, r2, #0\n"
    ".Lwatering_07_0946:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_07_0956\n"
    ".Lwatering_07_0950:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_07_0950\n"
    ".Lwatering_07_0956:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_095e\n"
    "bl free\n"
    ".Lwatering_07_095e:\n"
    "ldr r0, [sp, #0x54]\n"
    "add r0, sb\n"
    "ldr r1, [sp, #0x54]\n"
    "str r1, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lwatering_07_096a:\n"
    "mov r0, r8\n"
    "bl GetHardwareDmaQueue\n"
    "adds r4, r0, #0\n"
    "movs r2, #0xb7\n"
    "lsls r2, r2, #3\n"
    "add r2, r8\n"
    "ldr r0, [r2]\n"
    "adds r1, r0, #0\n"
    "movs r3, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0984\n"
    "ldrh r3, [r2, #4]\n"
    ".Lwatering_07_0984:\n"
    "adds r5, r4, #0\n"
    "mov r0, sp\n"
    "ldr r2, .Lwatering_07_09b0\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sl, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lwatering_07_09b4\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_09a8\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_09a8:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lwatering_07_0a7a\n"
#if defined(REGION_JP)
    ".Lwatering_07_09b0: .word 0x5000380\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
    ".Lwatering_07_09b0: .word OBJ_PLTT + 12 * PLTT_SIZE_4BPP\n"
#endif
    ".Lwatering_07_09b4:\n"
    "str r1, [sp, #0x50]\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x4c]\n"
    "ldr r0, [r5]\n"
    "adds r6, r1, #0\n"
    "subs r0, r6, r0\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x48]\n"
    "add r1, sp, #0x4c\n"
    "add r0, sp, #0x48\n"
    "cmp r4, #1\n"
    "bhs .Lwatering_07_09ce\n"
    "adds r0, r1, #0\n"
    ".Lwatering_07_09ce:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_09ec\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov sb, r4\n"
    "cmp r0, #0\n"
    "bne .Lwatering_07_09f0\n"
    "mov r0, sb\n"
    "bl RetryMemoryAllocation\n"
    "b .Lwatering_07_09f0\n"
    ".Lwatering_07_09ec:\n"
    "movs r0, #0\n"
    "mov sb, r0\n"
    ".Lwatering_07_09f0:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x54]\n"
    "ldr r2, [r5]\n"
    "adds r3, r4, #0\n"
    "ldr r7, [sp, #0x50]\n"
    "cmp r2, r7\n"
    "beq .Lwatering_07_0a18\n"
    ".Lwatering_07_09fe:\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0a0e\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0a0e:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "ldr r0, [sp, #0x50]\n"
    "cmp r2, r0\n"
    "bne .Lwatering_07_09fe\n"
    ".Lwatering_07_0a18:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x4c]\n"
    "cmp r0, #1\n"
    "bne .Lwatering_07_0a34\n"
    "cmp r4, #0\n"
    "beq .Lwatering_07_0a30\n"
    "adds r0, r4, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r2, r3, r6}\n"
    "stm r0!, {r2, r3, r6}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0a30:\n"
    "adds r4, #0x10\n"
    "b .Lwatering_07_0a56\n"
    ".Lwatering_07_0a34:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lwatering_07_0a54\n"
    ".Lwatering_07_0a3c:\n"
    "cmp r2, #0\n"
    "beq .Lwatering_07_0a4c\n"
    "adds r0, r2, #0\n"
    "mov r1, sl\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lwatering_07_0a4c:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lwatering_07_0a3c\n"
    ".Lwatering_07_0a54:\n"
    "adds r4, r2, #0\n"
    ".Lwatering_07_0a56:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r0, [r5]\n"
    "adds r1, r0, #0\n"
    "cmp r0, r2\n"
    "beq .Lwatering_07_0a66\n"
    ".Lwatering_07_0a60:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lwatering_07_0a60\n"
    ".Lwatering_07_0a66:\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0a6e\n"
    "bl free\n"
    ".Lwatering_07_0a6e:\n"
    "ldr r0, [sp, #0x54]\n"
    "add r0, sb\n"
    "ldr r7, [sp, #0x54]\n"
    "str r7, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lwatering_07_0a7a:\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xb5\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0a94\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_0a94:\n"
    "ldr r0, .Lwatering_07_0b6c\n"
    "add r0, r8\n"
    "ldr r3, [r0]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    "ldr r7, .Lwatering_07_0b70\n"
    "add r7, r8\n"
    "ldr r6, .Lwatering_07_0b74\n"
    "add r6, r8\n"
    "movs r5, #0x18\n"
    ".Lwatering_07_0aaa:\n"
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0ad2\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xe1\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0aca\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_0aca:\n"
    "ldr r3, [r7]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lwatering_07_0ad2:\n"
    "adds r7, #4\n"
    "adds r6, #4\n"
    "subs r5, #1\n"
    "cmp r5, #0\n"
    "bge .Lwatering_07_0aaa\n"
    "ldr r0, .Lwatering_07_0b78\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0b20\n"
    "ldr r4, .Lwatering_07_0b7c\n"
    "add r4, r8\n"
    "ldr r1, [r4]\n"
    "ldr r0, .Lwatering_07_0b80\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1]\n"
    "ldr r1, [r4]\n"
    "ldr r0, .Lwatering_07_0b84\n"
    "add r0, r8\n"
    "ldrb r0, [r0]\n"
    "strh r0, [r1, #2]\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r5, r0, #0\n"
    "movs r3, #0xba\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0b18\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_0b18:\n"
    "ldr r3, [r4]\n"
    "adds r0, r5, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lwatering_07_0b20:\n"
    "ldr r7, .Lwatering_07_0b88\n"
    "add r7, r8\n"
    "ldr r6, .Lwatering_07_0b8c\n"
    "add r6, r8\n"
    "movs r5, #0x18\n"
    ".Lwatering_07_0b2a:\n"
    "ldrb r0, [r6]\n"
    "cmp r0, #0\n"
    "beq .Lwatering_07_0b52\n"
    "mov r0, r8\n"
    "bl GetHardwareSpriteBuffer\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xd0\n"
    "lsls r3, r3, #3\n"
    "add r3, r8\n"
    "ldr r0, [r3]\n"
    "adds r1, r0, #0\n"
    "movs r2, #0\n"
    "cmp r1, #0\n"
    "beq .Lwatering_07_0b4a\n"
    "ldrh r2, [r3, #4]\n"
    ".Lwatering_07_0b4a:\n"
    "ldr r3, [r7]\n"
    "adds r0, r4, #0\n"
    "bl DrawIndexedResourceSprites\n"
    ".Lwatering_07_0b52:\n"
    "adds r7, #4\n"
    "adds r6, #4\n"
    "subs r5, #1\n"
    "cmp r5, #0\n"
    "bge .Lwatering_07_0b2a\n"
    "add sp, #0x58\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_07_0b6c: .word 0x5a4\n"
    ".Lwatering_07_0b70: .word 0x6a4\n"
    ".Lwatering_07_0b74: .word 0x905\n"
    ".Lwatering_07_0b78: .word 0x96c\n"
    ".Lwatering_07_0b7c: .word 0x5cc\n"
    ".Lwatering_07_0b80: .word 0x8b4\n"
    ".Lwatering_07_0b84: .word 0x8b5\n"
    ".Lwatering_07_0b88: .word 0x61c\n"
    ".Lwatering_07_0b8c: .word 0x904\n"
    "\n"
);

WateringMinigameDifficulty const gWateringMinigameDifficulties[8] ALIGN(4) = {
    { 60,  3, 120 },
    { 60,  4, 120 },
    { 50,  5,  90 },
    { 50,  6,  90 },
    { 40,  7,  60 },
    { 40,  8,  60 },
    { 30,  9,  30 },
    { 30, 10,  30 },
};

extern "C" void UpdateWateringCountdown(HarvestSpriteWateringCore * core, i32 frame)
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
            core->watered_count = 0;
            core->phase = 5;
            core->music_player_0.SetTempo(256);
            core->music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
        }
    }
}


void HarvestSpriteWateringCore::ConfigureDifficulty()
{
    HarvestSpriteInstructionPortraitOrder order = gWateringInstructionPortraitOrder;
    instruction_portrait_index = order.by_sprite_variant[sprite_variant];
    if (experience <= 2)
        difficulty_index = 0;
    else if (experience >= 3 && experience <= 5)
        difficulty_index = 1;
    else if (experience >= 6 && experience <= 8)
        difficulty_index = 2;
    else if (experience >= 9 && experience <= 10)
        difficulty_index = 3;
    else if (experience >= 11 && experience <= 13)
        difficulty_index = 4;
    else if (experience >= 14 && experience <= 16)
        difficulty_index = 5;
    else if (experience >= 17 && experience <= 19)
        difficulty_index = 6;
    else
        difficulty_index = 7;
    target_score = gWateringMinigameDifficulties[difficulty_index].plant_count * 3;
}


void HarvestSpriteWateringCore::ResetState()
{
    motion_state = 2;
    direction_changed = 1;
    unk_8C5 = 0;
    phase = 0;
    animations_paused = 0;
    unk_8A0 = 0;
    result_phase = 0;
    unk_8AC = 0;
    input_enabled = 1;
    watering_order_broken = 0;
    succeeded = 0;
    show_score_summary = 0;
    unk_96C = 1;
    show_result_banner = 0;
    ordered_watering_count = 0;
    watering_attempt_count = 0;
    total_watering_attempt_count = 0;
    mistake_count = 0;
    miss_frame = 0;
    watering_frame = 0;
    sprite_x = 120;
    sprite_y = 152;
    cursor_row = 0;
    cursor_column = 0;
    cell_offset_y = 0;
    cell_offset_x = 0;
    seconds_remaining = 25;
    cell_effect_y = 0;
    cell_effect_x = 0;
    watered_count = 0;
}

asm_unified(
    "thumb_func_start RunWateringMinigameInstructions\n"
    "RunWateringMinigameInstructions:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0xa8\n"
    "adds r7, r0, #0\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x80]\n"
    "movs r1, #0\n"
    "str r1, [sp, #0x84]\n"
    "movs r2, #0\n"
    "str r2, [sp, #0x88]\n"
    "movs r3, #0\n"
    "str r3, [sp, #0x8c]\n"
    "movs r4, #0\n"
    "str r4, [sp, #0x90]\n"
    "movs r6, #0\n"
    "str r6, [sp, #0x94]\n"
    "str r0, [sp, #0x98]\n"
    "str r1, [sp, #0x9c]\n"
    "str r2, [sp, #0xa0]\n"
    "ldr r3, .Lwatering_11_00b0\n"
    "adds r0, r7, r3\n"
    "movs r1, #0x18\n"
    ".Lwatering_11_0032:\n"
    "strb r2, [r0]\n"
    "strb r2, [r0, #1]\n"
    "adds r0, #4\n"
    "subs r1, #1\n"
    "cmp r1, #0\n"
    "bge .Lwatering_11_0032\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "add r2, sp, #0xc\n"
    "movs r4, #0xba\n"
    "lsls r4, r4, #5\n"
    "adds r1, r4, #0\n"
    "strh r1, [r2]\n"
    "strh r1, [r0]\n"
    "ldr r6, .Lwatering_11_00b4\n"
    "ldr r0, [r6, r7]\n"
    "mov sl, r0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCoreState\n"
    "mov sb, r0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "str r0, [sp, #0xa4]\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "adds r5, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "adds r4, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareInterruptList\n"
    "ldr r2, .Lwatering_11_00b8\n"
    "adds r1, r7, r2\n"
    "str r4, [sp]\n"
    "str r0, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "mov r0, sl\n"
    "mov r1, sb\n"
    "ldr r2, [sp, #0xa4]\n"
    "adds r3, r5, #0\n"
    "bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "ldr r4, [r6, r7]\n"
    "adds r0, r7, #0\n"
    "bl GetWateringInstructionPortrait\n"
    "adds r1, r0, #0\n"
    "lsls r1, r1, #0x10\n"
    "lsrs r1, r1, #0x10\n"
    "adds r0, r4, #0\n"
    "bl ShowPortrait__C12UiStateOwnerUi\n"
    "ldr r3, .Lwatering_11_00bc\n"
    "adds r0, r7, r3\n"
    "bl .Lwatering_11_1440\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_00b0: .word 0x904\n"
    ".Lwatering_11_00b4: .word 0x51c\n"
    ".Lwatering_11_00b8: .word 0x814\n"
    ".Lwatering_11_00bc: .word 0x89c\n"
    ".Lwatering_11_00c0:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareInput\n"
    "ldr r6, .Lwatering_11_0128\n"
    "adds r4, r7, r6\n"
    "ldr r0, [r4]\n"
    "bl GetState__C12UiStateOwner\n"
    "adds r6, r0, #0\n"
    "ldr r4, [r4]\n"
    "mov sb, r4\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCoreState\n"
    "mov r8, r0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareSpriteBuffer\n"
    "mov sl, r0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "adds r5, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "adds r4, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareInterruptList\n"
    "ldr r2, .Lwatering_11_012c\n"
    "adds r1, r7, r2\n"
    "str r4, [sp]\n"
    "str r0, [sp, #4]\n"
    "str r1, [sp, #8]\n"
    "mov r0, sb\n"
    "mov r1, r8\n"
    "mov r2, sl\n"
    "adds r3, r5, #0\n"
    "bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "cmp r0, #6\n"
    "bls .Lwatering_11_011e\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_011e:\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lwatering_11_0130\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0128: .word 0x51c\n"
    ".Lwatering_11_012c: .word 0x814\n"
    ".Lwatering_11_0130: .word .Lwatering_11_0134\n"
#if defined(REGION_JP)
    ".Lwatering_11_0134: .word .Lwatering_11_0150\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_11_0134:\n"
    ".word .Lwatering_11_0150\n"
#endif
    ".word .Lwatering_11_0424\n"
    ".word .Lwatering_11_0424\n"
    ".word .Lwatering_11_029c\n"
    ".word .Lwatering_11_0424\n"
    ".word .Lwatering_11_0424\n"
    ".word .Lwatering_11_0424\n"
    ".Lwatering_11_0150:\n"
    "ldr r3, [sp, #0x80]\n"
    "cmp r3, #8\n"
    "bne .Lwatering_11_0164\n"
    "ldr r4, .Lwatering_11_0160\n"
    "adds r1, r7, r4\n"
    "movs r0, #1\n"
    "str r0, [r1]\n"
    "b .Lwatering_11_0424\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0160: .word 0x89c\n"
    ".Lwatering_11_0164:\n"
    "ldr r6, [sp, #0x80]\n"
    "cmp r6, #5\n"
    "bne .Lwatering_11_0228\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x9c]\n"
    "ldr r1, [sp, #0xa0]\n"
    "cmp r1, #0\n"
    "bne .Lwatering_11_0176\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_0176:\n"
    "ldr r2, .Lwatering_11_0218\n"
    "adds r0, r7, r2\n"
    "ldr r0, [r0]\n"
    "bl OpenUiWindow\n"
    "movs r3, #6\n"
    "str r3, [sp, #0x80]\n"
    "movs r4, #0\n"
    "str r4, [sp, #0x84]\n"
    "adds r0, r7, #0\n"
    "bl ResetState__25HarvestSpriteWateringCore\n"
    "movs r2, #0\n"
    "ldr r6, .Lwatering_11_021c\n"
    "adds r0, r7, r6\n"
    "movs r1, #0x18\n"
    ".Lwatering_11_0196:\n"
    "strb r2, [r0]\n"
    "strb r2, [r0, #1]\n"
    "adds r0, #4\n"
    "subs r1, #1\n"
    "cmp r1, #0\n"
    "bge .Lwatering_11_0196\n"
    "ldr r0, .Lwatering_11_0220\n"
    "adds r4, r7, r0\n"
    "ldr r2, [r4]\n"
    "ldr r1, [r2]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "blt .Lwatering_11_01d0\n"
    "ldr r1, .Lwatering_11_0224\n"
    "adds r0, r2, #0\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl EndHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    ".Lwatering_11_01d0:\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "cmp r2, #0\n"
    "bge .Lwatering_11_01f2\n"
    "ldr r1, .Lwatering_11_0220\n"
    "adds r4, r7, r1\n"
    ".Lwatering_11_01e0:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "cmp r2, #0\n"
    "blt .Lwatering_11_01e0\n"
    ".Lwatering_11_01f2:\n"
    "ldr r2, .Lwatering_11_0220\n"
    "adds r4, r7, r2\n"
    "ldr r0, [r4]\n"
    "ldr r1, .Lwatering_11_0224\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl BeginHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_0218: .word 0x51c\n"
    ".Lwatering_11_021c: .word 0x904\n"
    ".Lwatering_11_0220: .word 0x544\n"
    ".Lwatering_11_0224: .word 0x889\n"
    ".Lwatering_11_0228:\n"
    "ldr r3, [sp, #0x80]\n"
    "cmp r3, #4\n"
    "bne .Lwatering_11_024c\n"
    "movs r4, #1\n"
    "str r4, [sp, #0x94]\n"
    "ldr r6, [sp, #0x98]\n"
    "cmp r6, #0\n"
    "bne .Lwatering_11_023a\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_023a:\n"
    "ldr r1, .Lwatering_11_0248\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "bl OpenUiWindow\n"
    "movs r2, #5\n"
    "b .Lwatering_11_026a\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0248: .word 0x51c\n"
    ".Lwatering_11_024c:\n"
    "ldr r4, [sp, #0x80]\n"
    "cmp r4, #3\n"
    "bne .Lwatering_11_0278\n"
    "movs r6, #1\n"
    "str r6, [sp, #0x8c]\n"
    "ldr r0, [sp, #0x90]\n"
    "cmp r0, #0\n"
    "bne .Lwatering_11_025e\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_025e:\n"
    "ldr r1, .Lwatering_11_0274\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "bl OpenUiWindow\n"
    "movs r2, #4\n"
    ".Lwatering_11_026a:\n"
    "str r2, [sp, #0x80]\n"
    "movs r3, #0\n"
    "str r3, [sp, #0x84]\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_0274: .word 0x51c\n"
    ".Lwatering_11_0278:\n"
    "ldr r4, .Lwatering_11_0298\n"
    "adds r0, r7, r4\n"
    "ldr r0, [r0]\n"
    "bl OpenUiWindow\n"
    "ldr r6, [sp, #0x80]\n"
    "cmp r6, #0\n"
    "bne .Lwatering_11_028a\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_028a:\n"
    "cmp r6, #6\n"
    "bne .Lwatering_11_0290\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_0290:\n"
    "adds r6, #1\n"
    "str r6, [sp, #0x80]\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_0298: .word 0x51c\n"
    ".Lwatering_11_029c:\n"
    "cmp r6, #5\n"
    "bgt .Lwatering_11_02ac\n"
    "cmp r6, #4\n"
    "blt .Lwatering_11_02a6\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_02a6:\n"
    "cmp r6, #1\n"
    "beq .Lwatering_11_02c4\n"
    "b .Lwatering_11_02b2\n"
    ".Lwatering_11_02ac:\n"
    "cmp r6, #6\n"
    "bne .Lwatering_11_02b2\n"
    "b .Lwatering_11_03c4\n"
    ".Lwatering_11_02b2:\n"
    "ldr r1, .Lwatering_11_02c0\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "bl CloseUiWindow\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_02c0: .word 0x51c\n"
    ".Lwatering_11_02c4:\n"
    "ldr r2, [sp, #0x80]\n"
    "cmp r2, #8\n"
    "bls .Lwatering_11_02cc\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_02cc:\n"
    "lsls r0, r2, #2\n"
    "ldr r1, .Lwatering_11_02d8\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lwatering_11_02d8: .word .Lwatering_11_02dc\n"
#if defined(REGION_JP)
    ".Lwatering_11_02dc: .word .Lwatering_11_0300\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_11_02dc:\n"
    ".word .Lwatering_11_0300\n"
#endif
    ".word .Lwatering_11_0424\n"
    ".word .Lwatering_11_0320\n"
    ".word .Lwatering_11_0338\n"
    ".word .Lwatering_11_0350\n"
    ".word .Lwatering_11_0368\n"
    ".word .Lwatering_11_0380\n"
    ".word .Lwatering_11_0424\n"
    ".word .Lwatering_11_03ac\n"
    ".Lwatering_11_0300:\n"
    "ldr r3, .Lwatering_11_0310\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_11_0314\n"
    "ldr r2, .Lwatering_11_0318\n"
    "ldr r3, .Lwatering_11_031c\n"
    "b .Lwatering_11_038c\n"
    ".align 2, 0\n"
    ".Lwatering_11_0310: .word 0x51c\n"
    ".Lwatering_11_0314: .word gText_HarvestSpriteMiniGame_Watering_ExplanationQuestion\n"
    ".Lwatering_11_0318: .word gText_HarvestSpriteMiniGame_Watering_Yes\n"
    ".Lwatering_11_031c: .word gText_HarvestSpriteMiniGame_Watering_No\n"
    ".Lwatering_11_0320:\n"
    "ldr r4, .Lwatering_11_0330\n"
    "adds r0, r7, r4\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_11_0334\n"
    "bl SetUiWindowText\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_0330: .word 0x51c\n"
    ".Lwatering_11_0334: .word gText_HarvestSpriteMiniGame_Watering_Introduction\n"
    ".Lwatering_11_0338:\n"
    "ldr r6, .Lwatering_11_0348\n"
    "adds r0, r7, r6\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_11_034c\n"
    "bl SetUiWindowText\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_0348: .word 0x51c\n"
    ".Lwatering_11_034c: .word gText_HarvestSpriteMiniGame_Watering_Instructions\n"
    ".Lwatering_11_0350:\n"
    "ldr r1, .Lwatering_11_0360\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_11_0364\n"
    "bl SetUiWindowText\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_0360: .word 0x51c\n"
    ".Lwatering_11_0364: .word gText_HarvestSpriteMiniGame_Watering_SuccessInstructions\n"
    ".Lwatering_11_0368:\n"
    "ldr r2, .Lwatering_11_0378\n"
    "adds r0, r7, r2\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_11_037c\n"
    "bl SetUiWindowText\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_0378: .word 0x51c\n"
    ".Lwatering_11_037c: .word gText_HarvestSpriteMiniGame_Watering_MistakeWarning\n"
    ".Lwatering_11_0380:\n"
    "ldr r3, .Lwatering_11_039c\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_11_03a0\n"
    "ldr r2, .Lwatering_11_03a4\n"
    "ldr r3, .Lwatering_11_03a8\n"
    ".Lwatering_11_038c:\n"
    "movs r4, #0\n"
    "str r4, [sp]\n"
    "str r4, [sp, #4]\n"
    "str r4, [sp, #8]\n"
    "bl SetUiWindowPromptChoices\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_039c: .word 0x51c\n"
    ".Lwatering_11_03a0: .word gText_HarvestSpriteMiniGame_Watering_UnderstandQuestion\n"
    ".Lwatering_11_03a4: .word gText_HarvestSpriteMiniGame_Watering_UnderstandYes\n"
    ".Lwatering_11_03a8: .word gText_HarvestSpriteMiniGame_Watering_UnderstandAgain\n"
    ".Lwatering_11_03ac:\n"
    "ldr r4, .Lwatering_11_03bc\n"
    "adds r0, r7, r4\n"
    "ldr r0, [r0]\n"
    "ldr r1, .Lwatering_11_03c0\n"
    "bl SetUiWindowText\n"
    "b .Lwatering_11_0424\n"
    ".align 2, 0\n"
    ".Lwatering_11_03bc: .word 0x51c\n"
    ".Lwatering_11_03c0: .word gText_HarvestSpriteMiniGame_Watering_Start\n"
    ".Lwatering_11_03c4:\n"
    "ldr r6, .Lwatering_11_03d8\n"
    "adds r0, r7, r6\n"
    "ldr r0, [r0]\n"
    "bl GetChoiceResult__C12UiStateOwner\n"
    "cmp r0, #1\n"
    "beq .Lwatering_11_03dc\n"
    "cmp r0, #2\n"
    "beq .Lwatering_11_03f4\n"
    "b .Lwatering_11_0424\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_03d8: .word 0x51c\n"
    ".Lwatering_11_03dc:\n"
    "ldr r0, [sp, #0x80]\n"
    "cmp r0, #0\n"
    "bne .Lwatering_11_03e8\n"
    "movs r1, #1\n"
    "str r1, [sp, #0x80]\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_03e8:\n"
    "ldr r2, [sp, #0x80]\n"
    "cmp r2, #6\n"
    "bne .Lwatering_11_0424\n"
    "movs r3, #7\n"
    "str r3, [sp, #0x80]\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_03f4:\n"
    "ldr r4, [sp, #0x80]\n"
    "cmp r4, #0\n"
    "bne .Lwatering_11_0400\n"
    "movs r6, #7\n"
    "str r6, [sp, #0x80]\n"
    "b .Lwatering_11_0424\n"
    ".Lwatering_11_0400:\n"
    "ldr r0, [sp, #0x80]\n"
    "cmp r0, #6\n"
    "bne .Lwatering_11_0424\n"
    "movs r1, #1\n"
    "str r1, [sp, #0x80]\n"
    "movs r2, #0\n"
    "str r2, [sp, #0x84]\n"
    "movs r3, #0\n"
    "str r3, [sp, #0x8c]\n"
    "movs r4, #0\n"
    "str r4, [sp, #0x90]\n"
    "movs r6, #0\n"
    "str r6, [sp, #0x94]\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x98]\n"
    "movs r1, #0\n"
    "str r1, [sp, #0x9c]\n"
    "str r2, [sp, #0xa0]\n"
    ".Lwatering_11_0424:\n"
    "ldr r3, [sp, #0x80]\n"
    "cmp r3, #4\n"
    "bne .Lwatering_11_042c\n"
    "b .Lwatering_11_08e8\n"
    ".Lwatering_11_042c:\n"
    "cmp r3, #4\n"
    "bgt .Lwatering_11_0438\n"
    "cmp r3, #3\n"
    "beq .Lwatering_11_0446\n"
    "bl .Lwatering_11_1436\n"
    ".Lwatering_11_0438:\n"
    "ldr r4, [sp, #0x80]\n"
    "cmp r4, #5\n"
    "bne .Lwatering_11_0442\n"
    "bl .Lwatering_11_0ddc\n"
    ".Lwatering_11_0442:\n"
    "bl .Lwatering_11_1436\n"
    ".Lwatering_11_0446:\n"
    "ldr r6, [sp, #0x8c]\n"
    "cmp r6, #0\n"
    "bne .Lwatering_11_0450\n"
    "bl .Lwatering_11_1436\n"
    ".Lwatering_11_0450:\n"
    "ldr r0, [sp, #0x84]\n"
    "cmp r0, #0\n"
    "bne .Lwatering_11_04a4\n"
    "ldr r2, .Lwatering_11_0494\n"
    "adds r1, r7, r2\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "ldr r3, .Lwatering_11_0498\n"
    "adds r0, r7, r3\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "add r0, sp, #0x10\n"
    "adds r1, r7, #0\n"
    "movs r2, #1\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x10]\n"
    "adds r0, #8\n"
    "ldr r4, .Lwatering_11_049c\n"
    "adds r1, r7, r4\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x14\n"
    "adds r1, r7, #0\n"
    "movs r2, #1\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x14]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r6, .Lwatering_11_04a0\n"
    "adds r1, r7, r6\n"
    "bl .Lwatering_11_0e24\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0494: .word 0x8c5\n"
    ".Lwatering_11_0498: .word 0x818\n"
    ".Lwatering_11_049c: .word 0x97d\n"
    ".Lwatering_11_04a0: .word 0x97e\n"
    ".Lwatering_11_04a4:\n"
    "ldr r0, [sp, #0x84]\n"
    "cmp r0, #0x14\n"
    "bne .Lwatering_11_04b8\n"
    "ldr r2, .Lwatering_11_04b4\n"
    "adds r1, r7, r2\n"
    "bl .Lwatering_11_0e46\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_04b4: .word 0x908\n"
    ".Lwatering_11_04b8:\n"
    "ldr r3, [sp, #0x84]\n"
    "cmp r3, #0x1e\n"
    "bne .Lwatering_11_0510\n"
    "ldr r4, .Lwatering_11_0500\n"
    "adds r1, r7, r4\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x18\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x18]\n"
    "adds r0, #8\n"
    "ldr r6, .Lwatering_11_0504\n"
    "adds r1, r7, r6\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x1c\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x1c]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r2, .Lwatering_11_0508\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "ldr r3, .Lwatering_11_050c\n"
    "adds r0, r7, r3\n"
    ".Lwatering_11_04f4:\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "movs r5, #0x1f\n"
    "bl .Lwatering_11_1434\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0500: .word 0x8c5\n"
    ".Lwatering_11_0504: .word 0x97d\n"
    ".Lwatering_11_0508: .word 0x97e\n"
    ".Lwatering_11_050c: .word 0x818\n"
    ".Lwatering_11_0510:\n"
    "ldr r4, [sp, #0x84]\n"
    "cmp r4, #0x32\n"
    "bne .Lwatering_11_0520\n"
    "movs r6, #0x96\n"
    "lsls r6, r6, #4\n"
    "adds r1, r7, r6\n"
    "bl .Lwatering_11_0eb8\n"
    ".Lwatering_11_0520:\n"
    "ldr r0, [sp, #0x84]\n"
    "cmp r0, #0x3c\n"
    "bne .Lwatering_11_0610\n"
    "ldr r1, .Lwatering_11_05f8\n"
    "adds r0, r7, r1\n"
    "movs r1, #0\n"
    "strb r1, [r0]\n"
    "ldr r2, .Lwatering_11_05fc\n"
    "adds r0, r7, r2\n"
    "strb r1, [r0]\n"
    "movs r3, #0x96\n"
    "lsls r3, r3, #4\n"
    "adds r0, r7, r3\n"
    "strb r1, [r0]\n"
    "ldr r6, .Lwatering_11_0600\n"
    "adds r4, r7, r6\n"
    "ldr r2, [r4]\n"
    "ldr r1, [r2]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "blt .Lwatering_11_056a\n"
    "ldr r1, .Lwatering_11_0604\n"
    "adds r0, r2, #0\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl EndHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    ".Lwatering_11_056a:\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "movs r5, #0x3d\n"
    "cmp r2, #0\n"
    "bge .Lwatering_11_0594\n"
    ".Lwatering_11_0578:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl DrawWateringMinigameFrame\n"
    "ldr r1, .Lwatering_11_0600\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "cmp r2, #0\n"
    "blt .Lwatering_11_0578\n"
    ".Lwatering_11_0594:\n"
    "ldr r2, .Lwatering_11_0600\n"
    "adds r4, r7, r2\n"
    "ldr r0, [r4]\n"
    "ldr r1, .Lwatering_11_0604\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl BeginHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    "ldr r3, .Lwatering_11_0608\n"
    "adds r1, r7, r3\n"
    "movs r0, #0x78\n"
    "strb r0, [r1]\n"
    "ldr r6, .Lwatering_11_060c\n"
    "adds r1, r7, r6\n"
    "movs r0, #0x51\n"
    "strb r0, [r1]\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "blt .Lwatering_11_05d6\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_05d6:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl DrawWateringMinigameFrame\n"
    "ldr r1, .Lwatering_11_0600\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "ldr r0, [r0]\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "blt .Lwatering_11_05d6\n"
    "bl .Lwatering_11_1434\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_05f8: .word 0x8c5\n"
    ".Lwatering_11_05fc: .word 0x908\n"
    ".Lwatering_11_0600: .word 0x544\n"
    ".Lwatering_11_0604: .word 0x889\n"
    ".Lwatering_11_0608: .word 0x8b4\n"
    ".Lwatering_11_060c: .word 0x8b5\n"
    ".Lwatering_11_0610:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "ldr r2, [sp, #0x84]\n"
    "cmp r2, #0x3c\n"
    "bgt .Lwatering_11_061e\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_061e:\n"
    "ldr r3, .Lwatering_11_0638\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "cmp r0, #8\n"
    "bls .Lwatering_11_062c\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_062c:\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lwatering_11_063c\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lwatering_11_0638: .word 0x8bc\n"
    ".Lwatering_11_063c: .word .Lwatering_11_0640\n"
#if defined(REGION_JP)
    ".Lwatering_11_0640: .word .Lwatering_11_0664\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_11_0640:\n"
    ".word .Lwatering_11_0664\n"
#endif
    ".word .Lwatering_11_1434\n"
    ".word .Lwatering_11_06d8\n"
    ".word .Lwatering_11_06f0\n"
    ".word .Lwatering_11_076c\n"
    ".word .Lwatering_11_07a4\n"
    ".word .Lwatering_11_07d8\n"
    ".word .Lwatering_11_0810\n"
    ".word .Lwatering_11_0848\n"
    ".Lwatering_11_0664:\n"
    "movs r4, #0x8c\n"
    "lsls r4, r4, #4\n"
    "adds r1, r7, r4\n"
    "movs r0, #2\n"
    "str r0, [r1]\n"
    "ldr r6, .Lwatering_11_06c4\n"
    "adds r1, r7, r6\n"
    "movs r0, #8\n"
    "str r0, [r1]\n"
    "ldr r1, .Lwatering_11_06c8\n"
    "adds r0, r7, r1\n"
    "movs r2, #1\n"
    "strb r2, [r0]\n"
    "ldr r3, .Lwatering_11_06cc\n"
    "adds r1, r7, r3\n"
    "ldrb r0, [r1]\n"
    "subs r0, #0xa\n"
    "strb r0, [r1]\n"
    "adds r4, #5\n"
    "adds r0, r7, r4\n"
    "strb r2, [r0]\n"
    "subs r6, #0xa4\n"
    "adds r0, r7, r6\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "add r0, sp, #0x20\n"
    "adds r1, r7, #0\n"
    "movs r2, #1\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x20]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_06d0\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x24\n"
    "adds r1, r7, #0\n"
    "movs r2, #1\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x24]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_06d4\n"
    "adds r1, r7, r3\n"
    "bl .Lwatering_11_1322\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_06c4: .word 0x8bc\n"
    ".Lwatering_11_06c8: .word 0x8c4\n"
    ".Lwatering_11_06cc: .word 0x8b5\n"
    ".Lwatering_11_06d0: .word 0x97d\n"
    ".Lwatering_11_06d4: .word 0x97e\n"
    ".Lwatering_11_06d8:\n"
    "ldr r4, .Lwatering_11_06e8\n"
    "adds r1, r7, r4\n"
    "movs r0, #5\n"
    "str r0, [r1]\n"
    "ldr r6, .Lwatering_11_06ec\n"
    "adds r1, r7, r6\n"
    "bl .Lwatering_11_1320\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_06e8: .word 0x8bc\n"
    ".Lwatering_11_06ec: .word 0x8c4\n"
    ".Lwatering_11_06f0:\n"
    "movs r0, #0x8c\n"
    "lsls r0, r0, #4\n"
    "adds r1, r7, r0\n"
    "movs r0, #6\n"
    "str r0, [r1]\n"
    "ldr r2, .Lwatering_11_0750\n"
    "adds r1, r7, r2\n"
    "movs r0, #8\n"
    "str r0, [r1]\n"
    "ldr r3, .Lwatering_11_0754\n"
    "adds r0, r7, r3\n"
    "movs r2, #1\n"
    "strb r2, [r0]\n"
    "ldr r4, .Lwatering_11_0758\n"
    "adds r1, r7, r4\n"
    "ldrb r0, [r1]\n"
    "subs r0, #0xa\n"
    "strb r0, [r1]\n"
    "ldr r6, .Lwatering_11_075c\n"
    "adds r0, r7, r6\n"
    "strb r2, [r0]\n"
    "ldr r1, .Lwatering_11_0760\n"
    "adds r0, r7, r1\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "add r0, sp, #0x28\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x28]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_0764\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x2c\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x2c]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_0768\n"
    "adds r1, r7, r3\n"
    "bl .Lwatering_11_1322\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0750: .word 0x8bc\n"
    ".Lwatering_11_0754: .word 0x8c4\n"
    ".Lwatering_11_0758: .word 0x8b5\n"
    ".Lwatering_11_075c: .word 0x8c5\n"
    ".Lwatering_11_0760: .word 0x818\n"
    ".Lwatering_11_0764: .word 0x97d\n"
    ".Lwatering_11_0768: .word 0x97e\n"
    ".Lwatering_11_076c:\n"
    "ldr r4, .Lwatering_11_0798\n"
    "adds r1, r7, r4\n"
    "ldrb r0, [r1]\n"
    "subs r0, #1\n"
    "movs r2, #0\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x68\n"
    "beq .Lwatering_11_0788\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_0788:\n"
    "ldr r6, .Lwatering_11_079c\n"
    "adds r0, r7, r6\n"
    "str r2, [r0]\n"
    "ldr r0, .Lwatering_11_07a0\n"
    "adds r1, r7, r0\n"
    "bl .Lwatering_11_1340\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0798: .word 0x8b4\n"
    ".Lwatering_11_079c: .word 0x8bc\n"
    ".Lwatering_11_07a0: .word 0x8c4\n"
    ".Lwatering_11_07a4:\n"
    "ldr r2, .Lwatering_11_07cc\n"
    "adds r1, r7, r2\n"
    "ldrb r0, [r1]\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x88\n"
    "beq .Lwatering_11_07be\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_07be:\n"
    "ldr r3, .Lwatering_11_07d0\n"
    "adds r1, r7, r3\n"
    "movs r0, #7\n"
    "str r0, [r1]\n"
    "ldr r4, .Lwatering_11_07d4\n"
    "bl .Lwatering_11_133e\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_07cc: .word 0x8b4\n"
    ".Lwatering_11_07d0: .word 0x8bc\n"
    ".Lwatering_11_07d4: .word 0x8c4\n"
    ".Lwatering_11_07d8:\n"
    "ldr r6, .Lwatering_11_0804\n"
    "adds r1, r7, r6\n"
    "ldrb r0, [r1]\n"
    "subs r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x31\n"
    "beq .Lwatering_11_07f2\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_07f2:\n"
    "ldr r0, .Lwatering_11_0808\n"
    "adds r1, r7, r0\n"
    "movs r0, #4\n"
    "str r0, [r1]\n"
    "ldr r2, .Lwatering_11_080c\n"
    "adds r1, r7, r2\n"
    "bl .Lwatering_11_1340\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0804: .word 0x8b5\n"
    ".Lwatering_11_0808: .word 0x8bc\n"
    ".Lwatering_11_080c: .word 0x8c4\n"
    ".Lwatering_11_0810:\n"
    "ldr r3, .Lwatering_11_083c\n"
    "adds r1, r7, r3\n"
    "ldrb r0, [r1]\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x71\n"
    "beq .Lwatering_11_082a\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_082a:\n"
    "ldr r4, .Lwatering_11_0840\n"
    "adds r1, r7, r4\n"
    "movs r0, #3\n"
    "str r0, [r1]\n"
    "ldr r6, .Lwatering_11_0844\n"
    "adds r1, r7, r6\n"
    "bl .Lwatering_11_1340\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_083c: .word 0x8b5\n"
    ".Lwatering_11_0840: .word 0x8bc\n"
    ".Lwatering_11_0844: .word 0x8c4\n"
    ".Lwatering_11_0848:\n"
    "ldr r0, [sp, #0x88]\n"
    "adds r0, #1\n"
    "str r0, [sp, #0x88]\n"
    "cmp r0, #0x14\n"
    "bne .Lwatering_11_0880\n"
    "movs r1, #0x8c\n"
    "lsls r1, r1, #4\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "cmp r0, #6\n"
    "bne .Lwatering_11_0868\n"
    "movs r2, #0x96\n"
    "lsls r2, r2, #4\n"
    "adds r1, r7, r2\n"
    "bl .Lwatering_11_1320\n"
    ".Lwatering_11_0868:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #2\n"
    "beq .Lwatering_11_0874\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_0874:\n"
    "ldr r3, .Lwatering_11_087c\n"
    "adds r1, r7, r3\n"
    "bl .Lwatering_11_1340\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_087c: .word 0x908\n"
    ".Lwatering_11_0880:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "ldr r4, [sp, #0x88]\n"
    "cmp r4, #0x3c\n"
    "beq .Lwatering_11_088e\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_088e:\n"
    "movs r6, #0\n"
    "str r6, [sp, #0x88]\n"
    "ldr r1, .Lwatering_11_08dc\n"
    "adds r0, r7, r1\n"
    "strb r6, [r0]\n"
    "ldr r3, .Lwatering_11_08e0\n"
    "adds r4, r7, r3\n"
    "movs r6, #0x8c\n"
    "lsls r6, r6, #4\n"
    "adds r1, r7, r6\n"
    "ldr r0, [r1]\n"
    "str r0, [r4]\n"
    "ldr r0, .Lwatering_11_08e4\n"
    "adds r3, r7, r0\n"
    "movs r0, #1\n"
    "strb r0, [r3]\n"
    "subs r6, #0xb\n"
    "adds r2, r7, r6\n"
    "ldrb r0, [r2]\n"
    "adds r0, #0xa\n"
    "strb r0, [r2]\n"
    "ldr r1, [r1]\n"
    "cmp r1, #2\n"
    "beq .Lwatering_11_08c2\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_08c2:\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x90]\n"
    "adds r6, #0x53\n"
    "add r0, sp, #0x88\n"
    "ldrb r0, [r0]\n"
    "strb r0, [r6, r7]\n"
    "adds r6, #0x58\n"
    "add r0, sp, #0x88\n"
    "ldrb r0, [r0]\n"
    "strb r0, [r6, r7]\n"
    "str r1, [r4]\n"
    "add r1, sp, #0x90\n"
    "b .Lwatering_11_0dbe\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_08dc: .word 0x8c5\n"
    ".Lwatering_11_08e0: .word 0x8bc\n"
    ".Lwatering_11_08e4: .word 0x8c4\n"
    ".Lwatering_11_08e8:\n"
    "ldr r4, [sp, #0x94]\n"
    "cmp r4, #0\n"
    "bne .Lwatering_11_08f2\n"
    "bl .Lwatering_11_1436\n"
    ".Lwatering_11_08f2:\n"
    "ldr r6, [sp, #0x84]\n"
    "cmp r6, #0\n"
    "bne .Lwatering_11_094c\n"
    "ldr r0, .Lwatering_11_093c\n"
    "adds r1, r7, r0\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x30\n"
    "adds r1, r7, #0\n"
    "movs r2, #3\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x30]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_0940\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x34\n"
    "adds r1, r7, #0\n"
    "movs r2, #3\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x34]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_0944\n"
    "adds r1, r7, r3\n"
    "strb r0, [r1]\n"
    "ldr r4, .Lwatering_11_0948\n"
    "adds r0, r7, r4\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "movs r5, #1\n"
    "bl .Lwatering_11_1434\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_093c: .word 0x8c5\n"
    ".Lwatering_11_0940: .word 0x97d\n"
    ".Lwatering_11_0944: .word 0x97e\n"
    ".Lwatering_11_0948: .word 0x818\n"
    ".Lwatering_11_094c:\n"
    "ldr r6, [sp, #0x84]\n"
    "cmp r6, #0x14\n"
    "bne .Lwatering_11_095a\n"
    "movs r0, #0x91\n"
    "lsls r0, r0, #4\n"
    "adds r1, r7, r0\n"
    "b .Lwatering_11_0e46\n"
    ".Lwatering_11_095a:\n"
    "ldr r1, [sp, #0x84]\n"
    "cmp r1, #0x1e\n"
    "bne .Lwatering_11_09a8\n"
    "ldr r2, .Lwatering_11_0998\n"
    "adds r1, r7, r2\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x38\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x14\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x38]\n"
    "adds r0, #8\n"
    "ldr r3, .Lwatering_11_099c\n"
    "adds r1, r7, r3\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x3c\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x14\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x3c]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r4, .Lwatering_11_09a0\n"
    "adds r1, r7, r4\n"
    "strb r0, [r1]\n"
    "ldr r6, .Lwatering_11_09a4\n"
    "adds r0, r7, r6\n"
    "b .Lwatering_11_04f4\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0998: .word 0x8c5\n"
    ".Lwatering_11_099c: .word 0x97d\n"
    ".Lwatering_11_09a0: .word 0x97e\n"
    ".Lwatering_11_09a4: .word 0x818\n"
    ".Lwatering_11_09a8:\n"
    "ldr r0, [sp, #0x84]\n"
    "cmp r0, #0x32\n"
    "bne .Lwatering_11_09b8\n"
    "ldr r2, .Lwatering_11_09b4\n"
    "b .Lwatering_11_0eb6\n"
    ".align 2, 0\n"
    ".Lwatering_11_09b4: .word 0x954\n"
    ".Lwatering_11_09b8:\n"
    "ldr r3, [sp, #0x84]\n"
    "cmp r3, #0x3c\n"
    "bne .Lwatering_11_0aa8\n"
    "ldr r4, .Lwatering_11_0a90\n"
    "adds r0, r7, r4\n"
    "movs r1, #0\n"
    "strb r1, [r0]\n"
    "movs r6, #0x91\n"
    "lsls r6, r6, #4\n"
    "adds r0, r7, r6\n"
    "strb r1, [r0]\n"
    "ldr r2, .Lwatering_11_0a94\n"
    "adds r0, r7, r2\n"
    "strb r1, [r0]\n"
    "ldr r3, .Lwatering_11_0a98\n"
    "adds r4, r7, r3\n"
    "ldr r2, [r4]\n"
    "ldr r1, [r2]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "blt .Lwatering_11_0a02\n"
    "ldr r1, .Lwatering_11_0a9c\n"
    "adds r0, r2, #0\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl EndHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    ".Lwatering_11_0a02:\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "movs r5, #0x3d\n"
    "cmp r2, #0\n"
    "bge .Lwatering_11_0a2c\n"
    ".Lwatering_11_0a10:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl DrawWateringMinigameFrame\n"
    "ldr r4, .Lwatering_11_0a98\n"
    "adds r0, r7, r4\n"
    "ldr r0, [r0]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "cmp r2, #0\n"
    "blt .Lwatering_11_0a10\n"
    ".Lwatering_11_0a2c:\n"
    "ldr r6, .Lwatering_11_0a98\n"
    "adds r4, r7, r6\n"
    "ldr r0, [r4]\n"
    "ldr r1, .Lwatering_11_0a9c\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl BeginHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    "ldr r0, .Lwatering_11_0aa0\n"
    "adds r1, r7, r0\n"
    "movs r0, #0x78\n"
    "strb r0, [r1]\n"
    "ldr r2, .Lwatering_11_0aa4\n"
    "adds r1, r7, r2\n"
    "movs r0, #0x51\n"
    "strb r0, [r1]\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "blt .Lwatering_11_0a6e\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_0a6e:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl DrawWateringMinigameFrame\n"
    "ldr r3, .Lwatering_11_0a98\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "ldr r0, [r0]\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "blt .Lwatering_11_0a6e\n"
    "bl .Lwatering_11_1434\n"
#if defined(REGION_JP)
    "movs r0, r0\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0a90: .word 0x8c5\n"
    ".Lwatering_11_0a94: .word 0x954\n"
    ".Lwatering_11_0a98: .word 0x544\n"
    ".Lwatering_11_0a9c: .word 0x889\n"
    ".Lwatering_11_0aa0: .word 0x8b4\n"
    ".Lwatering_11_0aa4: .word 0x8b5\n"
    ".Lwatering_11_0aa8:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "ldr r4, [sp, #0x84]\n"
    "cmp r4, #0x3c\n"
    "bgt .Lwatering_11_0ab6\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_0ab6:\n"
    "ldr r6, .Lwatering_11_0ad0\n"
    "adds r0, r7, r6\n"
    "ldr r0, [r0]\n"
    "cmp r0, #8\n"
    "bls .Lwatering_11_0ac4\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_0ac4:\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lwatering_11_0ad4\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lwatering_11_0ad0: .word 0x8bc\n"
    ".Lwatering_11_0ad4: .word .Lwatering_11_0ad8\n"
#if defined(REGION_JP)
    ".Lwatering_11_0ad8: .word .Lwatering_11_0afc\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_11_0ad8:\n"
    ".word .Lwatering_11_0afc\n"
#endif
    ".word .Lwatering_11_1434\n"
    ".word .Lwatering_11_0b80\n"
    ".word .Lwatering_11_0b98\n"
    ".word .Lwatering_11_0c1c\n"
    ".word .Lwatering_11_0c50\n"
    ".word .Lwatering_11_0c84\n"
    ".word .Lwatering_11_0cb4\n"
    ".word .Lwatering_11_0ce8\n"
    ".Lwatering_11_0afc:\n"
    "movs r0, #0x8c\n"
    "lsls r0, r0, #4\n"
    "adds r1, r7, r0\n"
    "movs r0, #4\n"
    "str r0, [r1]\n"
    "ldr r2, .Lwatering_11_0b68\n"
    "adds r1, r7, r2\n"
    "movs r0, #8\n"
    "str r0, [r1]\n"
    "ldr r3, .Lwatering_11_0b6c\n"
    "adds r0, r7, r3\n"
    "movs r2, #1\n"
    "strb r2, [r0]\n"
    "ldr r4, .Lwatering_11_0b70\n"
    "adds r1, r7, r4\n"
    "ldrb r0, [r1]\n"
    "subs r0, #0xa\n"
    "strb r0, [r1]\n"
    "ldr r6, .Lwatering_11_0b74\n"
    "adds r0, r7, r6\n"
    "strb r2, [r0]\n"
    "add r0, sp, #0x40\n"
    "adds r1, r7, #0\n"
    "movs r2, #3\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x40]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_0b78\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x44\n"
    "adds r1, r7, #0\n"
    "movs r2, #3\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x44]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_0b7c\n"
    "adds r1, r7, r3\n"
    "strb r0, [r1]\n"
    "subs r4, #0x95\n"
    "adds r0, r7, r4\n"
    "movs r1, #0xbc\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "subs r6, #0xad\n"
    "adds r0, r7, r6\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "bl .Lwatering_11_1324\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0b68: .word 0x8bc\n"
    ".Lwatering_11_0b6c: .word 0x8c4\n"
    ".Lwatering_11_0b70: .word 0x8b5\n"
    ".Lwatering_11_0b74: .word 0x8c5\n"
    ".Lwatering_11_0b78: .word 0x97d\n"
    ".Lwatering_11_0b7c: .word 0x97e\n"
    ".Lwatering_11_0b80:\n"
    "ldr r0, .Lwatering_11_0b90\n"
    "adds r1, r7, r0\n"
    "movs r0, #5\n"
    "str r0, [r1]\n"
    "ldr r2, .Lwatering_11_0b94\n"
    "adds r1, r7, r2\n"
    "b .Lwatering_11_1320\n"
    ".align 2, 0\n"
    ".Lwatering_11_0b90: .word 0x8bc\n"
    ".Lwatering_11_0b94: .word 0x8c4\n"
    ".Lwatering_11_0b98:\n"
    "movs r3, #0x8c\n"
    "lsls r3, r3, #4\n"
    "adds r1, r7, r3\n"
    "movs r0, #2\n"
    "str r0, [r1]\n"
    "ldr r4, .Lwatering_11_0c04\n"
    "adds r1, r7, r4\n"
    "movs r0, #8\n"
    "str r0, [r1]\n"
    "ldr r6, .Lwatering_11_0c08\n"
    "adds r0, r7, r6\n"
    "movs r2, #1\n"
    "strb r2, [r0]\n"
    "ldr r0, .Lwatering_11_0c0c\n"
    "adds r1, r7, r0\n"
    "ldrb r0, [r1]\n"
    "subs r0, #0xa\n"
    "strb r0, [r1]\n"
    "ldr r1, .Lwatering_11_0c10\n"
    "adds r0, r7, r1\n"
    "strb r2, [r0]\n"
    "add r0, sp, #0x48\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x14\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x48]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_0c14\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x4c\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x14\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x4c]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_0c18\n"
    "adds r1, r7, r3\n"
    "strb r0, [r1]\n"
    "subs r4, #0x9c\n"
    "adds r0, r7, r4\n"
    "movs r1, #0xbc\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "subs r6, #0xac\n"
    "adds r0, r7, r6\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "b .Lwatering_11_1324\n"
    ".align 2, 0\n"
    ".Lwatering_11_0c04: .word 0x8bc\n"
    ".Lwatering_11_0c08: .word 0x8c4\n"
    ".Lwatering_11_0c0c: .word 0x8b5\n"
    ".Lwatering_11_0c10: .word 0x8c5\n"
    ".Lwatering_11_0c14: .word 0x97d\n"
    ".Lwatering_11_0c18: .word 0x97e\n"
    ".Lwatering_11_0c1c:\n"
    "ldr r0, .Lwatering_11_0c44\n"
    "adds r1, r7, r0\n"
    "ldrb r0, [r1]\n"
    "subs r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x58\n"
    "beq .Lwatering_11_0c36\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_0c36:\n"
    "ldr r2, .Lwatering_11_0c48\n"
    "adds r1, r7, r2\n"
    "movs r0, #7\n"
    "str r0, [r1]\n"
    "ldr r3, .Lwatering_11_0c4c\n"
    "adds r1, r7, r3\n"
    "b .Lwatering_11_1340\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0c44: .word 0x8b4\n"
    ".Lwatering_11_0c48: .word 0x8bc\n"
    ".Lwatering_11_0c4c: .word 0x8c4\n"
    ".Lwatering_11_0c50:\n"
    "ldr r4, .Lwatering_11_0c78\n"
    "adds r1, r7, r4\n"
    "ldrb r0, [r1]\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x88\n"
    "beq .Lwatering_11_0c6a\n"
    "bl .Lwatering_11_1434\n"
    ".Lwatering_11_0c6a:\n"
    "ldr r6, .Lwatering_11_0c7c\n"
    "adds r1, r7, r6\n"
    "movs r0, #6\n"
    "str r0, [r1]\n"
    "ldr r0, .Lwatering_11_0c80\n"
    "adds r1, r7, r0\n"
    "b .Lwatering_11_1340\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0c78: .word 0x8b4\n"
    ".Lwatering_11_0c7c: .word 0x8bc\n"
    ".Lwatering_11_0c80: .word 0x8c4\n"
    ".Lwatering_11_0c84:\n"
    "ldr r2, .Lwatering_11_0ca8\n"
    "adds r1, r7, r2\n"
    "ldrb r0, [r1]\n"
    "subs r0, #1\n"
    "movs r2, #0\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x31\n"
    "beq .Lwatering_11_0c9e\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0c9e:\n"
    "ldr r3, .Lwatering_11_0cac\n"
    "adds r0, r7, r3\n"
    "str r2, [r0]\n"
    "ldr r4, .Lwatering_11_0cb0\n"
    "b .Lwatering_11_133e\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0ca8: .word 0x8b5\n"
    ".Lwatering_11_0cac: .word 0x8bc\n"
    ".Lwatering_11_0cb0: .word 0x8c4\n"
    ".Lwatering_11_0cb4:\n"
    "ldr r6, .Lwatering_11_0cdc\n"
    "adds r1, r7, r6\n"
    "ldrb r0, [r1]\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x71\n"
    "beq .Lwatering_11_0ccc\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0ccc:\n"
    "ldr r0, .Lwatering_11_0ce0\n"
    "adds r1, r7, r0\n"
    "movs r0, #3\n"
    "str r0, [r1]\n"
    "ldr r2, .Lwatering_11_0ce4\n"
    "adds r1, r7, r2\n"
    "b .Lwatering_11_1340\n"
    ".align 2, 0\n"
    ".Lwatering_11_0cdc: .word 0x8b5\n"
    ".Lwatering_11_0ce0: .word 0x8bc\n"
    ".Lwatering_11_0ce4: .word 0x8c4\n"
    ".Lwatering_11_0ce8:\n"
    "ldr r3, [sp, #0x88]\n"
    "adds r3, #1\n"
    "str r3, [sp, #0x88]\n"
    "cmp r3, #0x14\n"
    "bne .Lwatering_11_0d1c\n"
    "movs r4, #0x8c\n"
    "lsls r4, r4, #4\n"
    "adds r0, r7, r4\n"
    "ldr r0, [r0]\n"
    "cmp r0, #4\n"
    "bne .Lwatering_11_0d06\n"
    "movs r6, #0x91\n"
    "lsls r6, r6, #4\n"
    "adds r1, r7, r6\n"
    "b .Lwatering_11_1320\n"
    ".Lwatering_11_0d06:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #2\n"
    "beq .Lwatering_11_0d10\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0d10:\n"
    "ldr r0, .Lwatering_11_0d18\n"
    "adds r1, r7, r0\n"
    "b .Lwatering_11_1340\n"
    ".align 2, 0\n"
    ".Lwatering_11_0d18: .word 0x954\n"
    ".Lwatering_11_0d1c:\n"
    "ldr r1, [sp, #0x88]\n"
    "cmp r1, #0x32\n"
    "bne .Lwatering_11_0d58\n"
    "movs r2, #0x82\n"
    "lsls r2, r2, #4\n"
    "adds r0, r7, r2\n"
    "movs r1, #0x6c\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "movs r3, #0x8c\n"
    "lsls r3, r3, #4\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "cmp r0, #4\n"
    "bne .Lwatering_11_0d44\n"
    "ldr r4, .Lwatering_11_0d40\n"
    "adds r1, r7, r4\n"
    "b .Lwatering_11_1320\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0d40: .word 0x911\n"
    ".Lwatering_11_0d44:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #2\n"
    "beq .Lwatering_11_0d4e\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0d4e:\n"
    "ldr r6, .Lwatering_11_0d54\n"
    "adds r1, r7, r6\n"
    "b .Lwatering_11_1340\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0d54: .word 0x955\n"
    ".Lwatering_11_0d58:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "ldr r0, [sp, #0x88]\n"
    "cmp r0, #0x3c\n"
    "beq .Lwatering_11_0d64\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0d64:\n"
    "movs r1, #0\n"
    "str r1, [sp, #0x88]\n"
    "ldr r2, .Lwatering_11_0dd0\n"
    "adds r0, r7, r2\n"
    "strb r1, [r0]\n"
    "ldr r6, .Lwatering_11_0dd4\n"
    "adds r4, r7, r6\n"
    "movs r0, #0x8c\n"
    "lsls r0, r0, #4\n"
    "adds r1, r7, r0\n"
    "ldr r0, [r1]\n"
    "str r0, [r4]\n"
    "subs r2, #1\n"
    "adds r3, r7, r2\n"
    "movs r0, #1\n"
    "strb r0, [r3]\n"
    "subs r6, #7\n"
    "adds r2, r7, r6\n"
    "ldrb r0, [r2]\n"
    "adds r0, #0xa\n"
    "strb r0, [r2]\n"
    "ldr r1, [r1]\n"
    "cmp r1, #2\n"
    "beq .Lwatering_11_0d96\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0d96:\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x98]\n"
    "adds r6, #0x5b\n"
    "add r0, sp, #0x88\n"
    "ldrb r0, [r0]\n"
    "strb r0, [r6, r7]\n"
    "adds r6, #0x44\n"
    "add r0, sp, #0x88\n"
    "ldrb r0, [r0]\n"
    "strb r0, [r6, r7]\n"
    "subs r6, #0x43\n"
    "add r0, sp, #0x88\n"
    "ldrb r0, [r0]\n"
    "strb r0, [r6, r7]\n"
    "adds r6, #0x44\n"
    "add r0, sp, #0x88\n"
    "ldrb r0, [r0]\n"
    "strb r0, [r6, r7]\n"
    "str r1, [r4]\n"
    "add r1, sp, #0x98\n"
    ".Lwatering_11_0dbe:\n"
    "ldrb r1, [r1]\n"
    "strb r1, [r3]\n"
    ".Lwatering_11_0dc2:\n"
    "ldr r3, .Lwatering_11_0dd8\n"
    "adds r1, r7, r3\n"
    "movs r0, #0x78\n"
    "strb r0, [r1]\n"
    "movs r0, #0x98\n"
    "strb r0, [r2]\n"
    "b .Lwatering_11_1434\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_0dd0: .word 0x8c5\n"
    ".Lwatering_11_0dd4: .word 0x8bc\n"
    ".Lwatering_11_0dd8: .word 0x8b4\n"
    ".Lwatering_11_0ddc:\n"
    "ldr r4, [sp, #0x9c]\n"
    "cmp r4, #0\n"
    "bne .Lwatering_11_0de4\n"
    "b .Lwatering_11_1436\n"
    ".Lwatering_11_0de4:\n"
    "ldr r6, [sp, #0x84]\n"
    "cmp r6, #0\n"
    "bne .Lwatering_11_0e3c\n"
    "ldr r0, .Lwatering_11_0e2c\n"
    "adds r1, r7, r0\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "ldr r1, .Lwatering_11_0e30\n"
    "adds r0, r7, r1\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "add r0, sp, #0x50\n"
    "adds r1, r7, #0\n"
    "movs r2, #5\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x50]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_0e34\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x54\n"
    "adds r1, r7, #0\n"
    "movs r2, #5\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x54]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_0e38\n"
    "adds r1, r7, r3\n"
    ".Lwatering_11_0e24:\n"
    "strb r0, [r1]\n"
    "movs r5, #1\n"
    "b .Lwatering_11_1434\n"
    ".align 2, 0\n"
    ".Lwatering_11_0e2c: .word 0x8c5\n"
    ".Lwatering_11_0e30: .word 0x818\n"
    ".Lwatering_11_0e34: .word 0x97d\n"
    ".Lwatering_11_0e38: .word 0x97e\n"
    ".Lwatering_11_0e3c:\n"
    "ldr r4, [sp, #0x84]\n"
    "cmp r4, #0x14\n"
    "bne .Lwatering_11_0e54\n"
    "ldr r6, .Lwatering_11_0e50\n"
    "adds r1, r7, r6\n"
    ".Lwatering_11_0e46:\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "movs r5, #0x15\n"
    "b .Lwatering_11_1434\n"
    ".align 2, 0\n"
    ".Lwatering_11_0e50: .word 0x918\n"
    ".Lwatering_11_0e54:\n"
    "ldr r0, [sp, #0x84]\n"
    "cmp r0, #0x1e\n"
    "bne .Lwatering_11_0eac\n"
    "ldr r2, .Lwatering_11_0e9c\n"
    "adds r1, r7, r2\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "ldr r3, .Lwatering_11_0ea0\n"
    "adds r0, r7, r3\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "add r0, sp, #0x58\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x58]\n"
    "adds r0, #8\n"
    "ldr r4, .Lwatering_11_0ea4\n"
    "adds r1, r7, r4\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x5c\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x5c]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r6, .Lwatering_11_0ea8\n"
    "adds r1, r7, r6\n"
    "strb r0, [r1]\n"
    "movs r5, #0x1f\n"
    "b .Lwatering_11_1434\n"
    ".align 2, 0\n"
    ".Lwatering_11_0e9c: .word 0x8c5\n"
    ".Lwatering_11_0ea0: .word 0x818\n"
    ".Lwatering_11_0ea4: .word 0x97d\n"
    ".Lwatering_11_0ea8: .word 0x97e\n"
    ".Lwatering_11_0eac:\n"
    "ldr r0, [sp, #0x84]\n"
    "cmp r0, #0x32\n"
    "bne .Lwatering_11_0ec0\n"
    "movs r2, #0x96\n"
    "lsls r2, r2, #4\n"
    ".Lwatering_11_0eb6:\n"
    "adds r1, r7, r2\n"
    ".Lwatering_11_0eb8:\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "movs r5, #0x33\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0ec0:\n"
    "ldr r3, [sp, #0x84]\n"
    "cmp r3, #0x3c\n"
    "bne .Lwatering_11_0f18\n"
    "ldr r4, .Lwatering_11_0f08\n"
    "adds r1, r7, r4\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "ldr r6, .Lwatering_11_0f0c\n"
    "adds r0, r7, r6\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "add r0, sp, #0x60\n"
    "adds r1, r7, #0\n"
    "movs r2, #0xd\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x60]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_0f10\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x64\n"
    "adds r1, r7, #0\n"
    "movs r2, #0xd\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x64]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_0f14\n"
    "adds r1, r7, r3\n"
    "strb r0, [r1]\n"
    "movs r5, #0x3d\n"
    "b .Lwatering_11_1434\n"
    ".align 2, 0\n"
    ".Lwatering_11_0f08: .word 0x8c5\n"
    ".Lwatering_11_0f0c: .word 0x818\n"
    ".Lwatering_11_0f10: .word 0x97d\n"
    ".Lwatering_11_0f14: .word 0x97e\n"
    ".Lwatering_11_0f18:\n"
    "ldr r4, [sp, #0x84]\n"
    "cmp r4, #0x50\n"
    "bne .Lwatering_11_0f30\n"
    "ldr r6, .Lwatering_11_0f2c\n"
    "adds r1, r7, r6\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "movs r5, #0x51\n"
    "b .Lwatering_11_1434\n"
    ".align 2, 0\n"
    ".Lwatering_11_0f2c: .word 0x938\n"
    ".Lwatering_11_0f30:\n"
    "ldr r0, [sp, #0x84]\n"
    "cmp r0, #0x5a\n"
    "bne .Lwatering_11_1024\n"
    "ldr r1, .Lwatering_11_1008\n"
    "adds r0, r7, r1\n"
    "movs r1, #0\n"
    "strb r1, [r0]\n"
    "ldr r2, .Lwatering_11_100c\n"
    "adds r0, r7, r2\n"
    "strb r1, [r0]\n"
    "ldr r3, .Lwatering_11_1010\n"
    "adds r0, r7, r3\n"
    "strb r1, [r0]\n"
    "movs r4, #0x96\n"
    "lsls r4, r4, #4\n"
    "adds r0, r7, r4\n"
    "strb r1, [r0]\n"
    "ldr r6, .Lwatering_11_1014\n"
    "adds r4, r7, r6\n"
    "ldr r2, [r4]\n"
    "ldr r1, [r2]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "blt .Lwatering_11_0f80\n"
    "ldr r1, .Lwatering_11_1018\n"
    "adds r0, r2, #0\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl EndHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    ".Lwatering_11_0f80:\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "movs r5, #0x5b\n"
    "cmp r2, #0\n"
    "bge .Lwatering_11_0faa\n"
    ".Lwatering_11_0f8e:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl DrawWateringMinigameFrame\n"
    "ldr r1, .Lwatering_11_1014\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "ldr r0, [r0]\n"
    "rsbs r2, r0, #0\n"
    "orrs r2, r0\n"
    "cmp r2, #0\n"
    "blt .Lwatering_11_0f8e\n"
    ".Lwatering_11_0faa:\n"
    "ldr r2, .Lwatering_11_1014\n"
    "adds r4, r7, r2\n"
    "ldr r0, [r4]\n"
    "ldr r1, .Lwatering_11_1018\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl BeginHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [r4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    "ldr r3, .Lwatering_11_101c\n"
    "adds r1, r7, r3\n"
    "movs r0, #0x78\n"
    "strb r0, [r1]\n"
    "ldr r6, .Lwatering_11_1020\n"
    "adds r1, r7, r6\n"
    "movs r0, #0x51\n"
    "strb r0, [r1]\n"
    "ldr r0, [r4]\n"
    "ldr r0, [r0]\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "blt .Lwatering_11_0fea\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_0fea:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl DrawWateringMinigameFrame\n"
    "ldr r1, .Lwatering_11_1014\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "ldr r0, [r0]\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "blt .Lwatering_11_0fea\n"
    "b .Lwatering_11_1434\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_1008: .word 0x8c5\n"
    ".Lwatering_11_100c: .word 0x918\n"
    ".Lwatering_11_1010: .word 0x938\n"
    ".Lwatering_11_1014: .word 0x544\n"
    ".Lwatering_11_1018: .word 0x889\n"
    ".Lwatering_11_101c: .word 0x8b4\n"
    ".Lwatering_11_1020: .word 0x8b5\n"
    ".Lwatering_11_1024:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "ldr r2, [sp, #0x84]\n"
    "cmp r2, #0x5a\n"
    "bgt .Lwatering_11_1030\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_1030:\n"
    "ldr r3, .Lwatering_11_1048\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "cmp r0, #9\n"
    "bls .Lwatering_11_103c\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_103c:\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lwatering_11_104c\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lwatering_11_1048: .word 0x8bc\n"
    ".Lwatering_11_104c: .word .Lwatering_11_1050\n"
#if defined(REGION_JP)
    ".Lwatering_11_1050: .word .Lwatering_11_1434\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lwatering_11_1050:\n"
    ".word .Lwatering_11_1434\n"
#endif
    ".word .Lwatering_11_1078\n"
    ".word .Lwatering_11_10a8\n"
    ".word .Lwatering_11_1434\n"
    ".word .Lwatering_11_10bc\n"
    ".word .Lwatering_11_1150\n"
    ".word .Lwatering_11_1214\n"
    ".word .Lwatering_11_12c4\n"
    ".word .Lwatering_11_12f4\n"
    ".word .Lwatering_11_13f8\n"
    ".Lwatering_11_1078:\n"
    "movs r4, #0x8c\n"
    "lsls r4, r4, #4\n"
    "adds r1, r7, r4\n"
    "movs r0, #6\n"
    "str r0, [r1]\n"
    "ldr r6, .Lwatering_11_10a0\n"
    "adds r1, r7, r6\n"
    "movs r0, #9\n"
    "str r0, [r1]\n"
    "ldr r0, .Lwatering_11_10a4\n"
    "adds r1, r7, r0\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "movs r1, #0x82\n"
    "lsls r1, r1, #4\n"
    "adds r0, r7, r1\n"
    "movs r1, #0xc7\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "b .Lwatering_11_1324\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_10a0: .word 0x8bc\n"
    ".Lwatering_11_10a4: .word 0x8c4\n"
    ".Lwatering_11_10a8:\n"
    "ldr r2, .Lwatering_11_10b4\n"
    "adds r1, r7, r2\n"
    "movs r0, #6\n"
    "str r0, [r1]\n"
    "ldr r3, .Lwatering_11_10b8\n"
    "b .Lwatering_11_131e\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_10b4: .word 0x8bc\n"
    ".Lwatering_11_10b8: .word 0x8c4\n"
    ".Lwatering_11_10bc:\n"
    "ldr r4, .Lwatering_11_113c\n"
    "adds r1, r7, r4\n"
    "ldrb r0, [r1]\n"
    "subs r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x58\n"
    "beq .Lwatering_11_10d4\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_10d4:\n"
    "movs r6, #0x8c\n"
    "lsls r6, r6, #4\n"
    "adds r1, r7, r6\n"
    "movs r0, #7\n"
    "str r0, [r1]\n"
    "ldr r0, .Lwatering_11_1140\n"
    "adds r1, r7, r0\n"
    "movs r0, #8\n"
    "str r0, [r1]\n"
    "ldr r1, .Lwatering_11_1144\n"
    "adds r0, r7, r1\n"
    "movs r2, #1\n"
    "strb r2, [r0]\n"
    "ldr r3, .Lwatering_11_1148\n"
    "adds r1, r7, r3\n"
    "ldrb r0, [r1]\n"
    "subs r0, #0xa\n"
    "strb r0, [r1]\n"
    "adds r4, #0x11\n"
    "adds r0, r7, r4\n"
    "strb r2, [r0]\n"
    "add r0, sp, #0x68\n"
    "adds r1, r7, #0\n"
    "movs r2, #5\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x68]\n"
    "adds r0, #8\n"
    "adds r6, #0xbd\n"
    "adds r1, r7, r6\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x6c\n"
    "adds r1, r7, #0\n"
    "movs r2, #5\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x6c]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r2, .Lwatering_11_114c\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "movs r3, #0x82\n"
    "lsls r3, r3, #4\n"
    "adds r0, r7, r3\n"
    "movs r1, #0xbc\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "subs r4, #0xad\n"
    "adds r0, r7, r4\n"
    "b .Lwatering_11_12a8\n"
    ".align 2, 0\n"
    ".Lwatering_11_113c: .word 0x8b4\n"
    ".Lwatering_11_1140: .word 0x8bc\n"
    ".Lwatering_11_1144: .word 0x8c4\n"
    ".Lwatering_11_1148: .word 0x8b5\n"
    ".Lwatering_11_114c: .word 0x97e\n"
    ".Lwatering_11_1150:\n"
    "ldr r6, .Lwatering_11_1188\n"
    "adds r1, r7, r6\n"
    "ldrb r0, [r1]\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "cmp r0, #0x68\n"
    "bne .Lwatering_11_1190\n"
    "movs r0, #0x8c\n"
    "lsls r0, r0, #4\n"
    "adds r2, r7, r0\n"
    "ldr r3, .Lwatering_11_118c\n"
    "adds r1, r7, r3\n"
    "ldr r0, [r1]\n"
    "str r0, [r2]\n"
    "movs r0, #9\n"
    "str r0, [r1]\n"
    "movs r4, #0x82\n"
    "lsls r4, r4, #4\n"
    "adds r0, r7, r4\n"
    "movs r1, #0xc7\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "adds r6, #0x10\n"
    "adds r1, r7, r6\n"
    "b .Lwatering_11_1320\n"
    ".align 2, 0\n"
    ".Lwatering_11_1188: .word 0x8b4\n"
    ".Lwatering_11_118c: .word 0x8bc\n"
    ".Lwatering_11_1190:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x88\n"
    "beq .Lwatering_11_119a\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_119a:\n"
    "movs r1, #0x8c\n"
    "lsls r1, r1, #4\n"
    "adds r0, r7, r1\n"
    "movs r2, #1\n"
    "str r2, [r0]\n"
    "ldr r3, .Lwatering_11_11fc\n"
    "adds r1, r7, r3\n"
    "movs r0, #8\n"
    "str r0, [r1]\n"
    "ldr r4, .Lwatering_11_1200\n"
    "adds r0, r7, r4\n"
    "strb r2, [r0]\n"
    "ldr r6, .Lwatering_11_1204\n"
    "adds r1, r7, r6\n"
    "ldrb r0, [r1]\n"
    "subs r0, #0xa\n"
    "strb r0, [r1]\n"
    "ldr r1, .Lwatering_11_1208\n"
    "adds r0, r7, r1\n"
    "strb r2, [r0]\n"
    "add r0, sp, #0x70\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x70]\n"
    "adds r0, #8\n"
    "ldr r2, .Lwatering_11_120c\n"
    "adds r1, r7, r2\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x74\n"
    "adds r1, r7, #0\n"
    "movs r2, #0x17\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x74]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "ldr r3, .Lwatering_11_1210\n"
    "adds r1, r7, r3\n"
    "strb r0, [r1]\n"
    "subs r4, #0xa4\n"
    "adds r0, r7, r4\n"
    "movs r1, #0xbc\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "subs r6, #0x9d\n"
    "adds r0, r7, r6\n"
    "b .Lwatering_11_12a8\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_11fc: .word 0x8bc\n"
    ".Lwatering_11_1200: .word 0x8c4\n"
    ".Lwatering_11_1204: .word 0x8b5\n"
    ".Lwatering_11_1208: .word 0x8c5\n"
    ".Lwatering_11_120c: .word 0x97d\n"
    ".Lwatering_11_1210: .word 0x97e\n"
    ".Lwatering_11_1214:\n"
    "ldr r0, .Lwatering_11_1234\n"
    "adds r2, r7, r0\n"
    "ldrb r0, [r2]\n"
    "subs r0, #1\n"
    "strb r0, [r2]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "cmp r0, #0x41\n"
    "bne .Lwatering_11_1240\n"
    "ldr r2, .Lwatering_11_1238\n"
    "adds r1, r7, r2\n"
    "movs r0, #4\n"
    "str r0, [r1]\n"
    "ldr r3, .Lwatering_11_123c\n"
    "b .Lwatering_11_131e\n"
    ".align 2, 0\n"
    ".Lwatering_11_1234: .word 0x8b5\n"
    ".Lwatering_11_1238: .word 0x8bc\n"
    ".Lwatering_11_123c: .word 0x8c4\n"
    ".Lwatering_11_1240:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x51\n"
    "beq .Lwatering_11_124a\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_124a:\n"
    "movs r4, #0x8c\n"
    "lsls r4, r4, #4\n"
    "adds r1, r7, r4\n"
    "movs r0, #2\n"
    "str r0, [r1]\n"
    "ldr r6, .Lwatering_11_12b0\n"
    "adds r1, r7, r6\n"
    "movs r0, #8\n"
    "str r0, [r1]\n"
    "ldr r1, .Lwatering_11_12b4\n"
    "adds r0, r7, r1\n"
    "movs r1, #1\n"
    "strb r1, [r0]\n"
    "ldrb r0, [r2]\n"
    "subs r0, #0xa\n"
    "strb r0, [r2]\n"
    "ldr r2, .Lwatering_11_12b8\n"
    "adds r0, r7, r2\n"
    "strb r1, [r0]\n"
    "add r0, sp, #0x78\n"
    "adds r1, r7, #0\n"
    "movs r2, #0xd\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x78]\n"
    "adds r0, #8\n"
    "ldr r3, .Lwatering_11_12bc\n"
    "adds r1, r7, r3\n"
    "strb r0, [r1]\n"
    "add r0, sp, #0x7c\n"
    "adds r1, r7, #0\n"
    "movs r2, #0xd\n"
    "bl GetCellPosition__25HarvestSpriteWateringCoreUc\n"
    "ldr r0, [sp, #0x7c]\n"
    "lsrs r0, r0, #8\n"
    "adds r0, #0x18\n"
    "adds r4, #0xbe\n"
    "adds r1, r7, r4\n"
    "strb r0, [r1]\n"
    "subs r6, #0x9c\n"
    "adds r0, r7, r6\n"
    "movs r1, #0xbc\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "ldr r1, .Lwatering_11_12c0\n"
    "adds r0, r7, r1\n"
    ".Lwatering_11_12a8:\n"
    "movs r1, #0xbe\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "b .Lwatering_11_1434\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_12b0: .word 0x8bc\n"
    ".Lwatering_11_12b4: .word 0x8c4\n"
    ".Lwatering_11_12b8: .word 0x8c5\n"
    ".Lwatering_11_12bc: .word 0x97d\n"
    ".Lwatering_11_12c0: .word 0x818\n"
    ".Lwatering_11_12c4:\n"
    "ldr r2, .Lwatering_11_12e8\n"
    "adds r1, r7, r2\n"
    "ldrb r0, [r1]\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x71\n"
    "beq .Lwatering_11_12dc\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_12dc:\n"
    "ldr r3, .Lwatering_11_12ec\n"
    "adds r1, r7, r3\n"
    "movs r0, #5\n"
    "str r0, [r1]\n"
    "ldr r4, .Lwatering_11_12f0\n"
    "b .Lwatering_11_133e\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_12e8: .word 0x8b5\n"
    ".Lwatering_11_12ec: .word 0x8bc\n"
    ".Lwatering_11_12f0: .word 0x8c4\n"
    ".Lwatering_11_12f4:\n"
    "ldr r6, [sp, #0x88]\n"
    "adds r6, #1\n"
    "str r6, [sp, #0x88]\n"
    "cmp r6, #0x14\n"
    "bne .Lwatering_11_1346\n"
    "ldr r1, .Lwatering_11_1310\n"
    "adds r0, r7, r1\n"
    "ldrb r0, [r0]\n"
    "adds r0, #0xa\n"
    "cmp r0, #0x41\n"
    "bne .Lwatering_11_1318\n"
    "ldr r2, .Lwatering_11_1314\n"
    "adds r1, r7, r2\n"
    "b .Lwatering_11_1320\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_1310: .word 0x8b5\n"
    ".Lwatering_11_1314: .word 0x918\n"
    ".Lwatering_11_1318:\n"
    "cmp r0, #0x51\n"
    "bne .Lwatering_11_1330\n"
    "ldr r3, .Lwatering_11_132c\n"
    ".Lwatering_11_131e:\n"
    "adds r1, r7, r3\n"
    ".Lwatering_11_1320:\n"
    "movs r0, #1\n"
    ".Lwatering_11_1322:\n"
    "strb r0, [r1]\n"
    ".Lwatering_11_1324:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "b .Lwatering_11_1434\n"
    ".align 2, 0\n"
    ".Lwatering_11_132c: .word 0x938\n"
    ".Lwatering_11_1330:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x71\n"
    "beq .Lwatering_11_133a\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_133a:\n"
    "movs r4, #0x96\n"
    "lsls r4, r4, #4\n"
    ".Lwatering_11_133e:\n"
    "adds r1, r7, r4\n"
    ".Lwatering_11_1340:\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "b .Lwatering_11_1434\n"
    ".Lwatering_11_1346:\n"
    "ldr r6, [sp, #0x88]\n"
    "cmp r6, #0x32\n"
    "bne .Lwatering_11_1378\n"
    "ldr r1, .Lwatering_11_1370\n"
    "adds r0, r7, r1\n"
    "ldrb r0, [r0]\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r0, #0x37\n"
    "bne .Lwatering_11_1434\n"
    "ldr r2, .Lwatering_11_1374\n"
    "adds r0, r7, r2\n"
    "movs r1, #1\n"
    "strb r1, [r0]\n"
    "movs r3, #0x82\n"
    "lsls r3, r3, #4\n"
    "adds r0, r7, r3\n"
    "movs r1, #0x6c\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "b .Lwatering_11_1434\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_1370: .word 0x8b5\n"
    ".Lwatering_11_1374: .word 0x919\n"
    ".Lwatering_11_1378:\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "ldr r4, [sp, #0x88]\n"
    "cmp r4, #0x3c\n"
    "bne .Lwatering_11_1434\n"
    "movs r6, #0\n"
    "str r6, [sp, #0x88]\n"
    "ldr r1, .Lwatering_11_13ec\n"
    "adds r0, r7, r1\n"
    "strb r6, [r0]\n"
    "ldr r4, .Lwatering_11_13f0\n"
    "adds r3, r7, r4\n"
    "movs r6, #0x8c\n"
    "lsls r6, r6, #4\n"
    "adds r0, r7, r6\n"
    "ldr r0, [r0]\n"
    "str r0, [r3]\n"
    "ldr r0, .Lwatering_11_13f4\n"
    "adds r1, r7, r0\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "subs r4, #7\n"
    "adds r2, r7, r4\n"
    "ldrb r0, [r2]\n"
    "adds r0, #0xa\n"
    "strb r0, [r2]\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "cmp r0, #0x51\n"
    "bne .Lwatering_11_1434\n"
    "movs r6, #1\n"
    "str r6, [sp, #0xa0]\n"
    "adds r4, #0x63\n"
    "adds r0, r7, r4\n"
    "add r6, sp, #0x88\n"
    "ldrb r6, [r6]\n"
    "strb r6, [r0]\n"
    "adds r4, #0x20\n"
    "adds r0, r7, r4\n"
    "add r6, sp, #0x88\n"
    "ldrb r6, [r6]\n"
    "strb r6, [r0]\n"
    "adds r4, #0x28\n"
    "adds r0, r7, r4\n"
    "add r6, sp, #0x88\n"
    "ldrb r6, [r6]\n"
    "strb r6, [r0]\n"
    "subs r4, #0x27\n"
    "adds r0, r7, r4\n"
    "add r6, sp, #0x88\n"
    "ldrb r6, [r6]\n"
    "strb r6, [r0]\n"
    "movs r0, #2\n"
    "str r0, [r3]\n"
    "add r0, sp, #0xa0\n"
    "ldrb r0, [r0]\n"
    "strb r0, [r1]\n"
    "b .Lwatering_11_0dc2\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lwatering_11_13ec: .word 0x8c5\n"
    ".Lwatering_11_13f0: .word 0x8bc\n"
    ".Lwatering_11_13f4: .word 0x8c4\n"
    ".Lwatering_11_13f8:\n"
    "ldr r4, [sp, #0x88]\n"
    "adds r4, #1\n"
    "str r4, [sp, #0x88]\n"
    "ldr r5, [sp, #0x84]\n"
    "adds r5, #1\n"
    "cmp r4, #0x3c\n"
    "bne .Lwatering_11_1434\n"
    "ldr r6, .Lwatering_11_145c\n"
    "adds r1, r7, r6\n"
    "movs r2, #0x8c\n"
    "lsls r2, r2, #4\n"
    "adds r0, r7, r2\n"
    "ldr r0, [r0]\n"
    "str r0, [r1]\n"
    "ldr r3, .Lwatering_11_1460\n"
    "adds r1, r7, r3\n"
    "movs r0, #1\n"
    "strb r0, [r1]\n"
    "movs r4, #0\n"
    "str r4, [sp, #0x88]\n"
    "movs r6, #0xe5\n"
    "lsls r6, r6, #3\n"
    "adds r2, r7, r6\n"
    "ldr r1, [r2]\n"
    "adds r0, #0xff\n"
    "strh r0, [r1, #0x10]\n"
    "ldr r0, [r2]\n"
    "movs r1, #6\n"
    "bl ResolveIndexedResourceHandle\n"
    ".Lwatering_11_1434:\n"
    "str r5, [sp, #0x84]\n"
    ".Lwatering_11_1436:\n"
    "adds r0, r7, #0\n"
    "bl DrawWateringMinigameFrame\n"
    "ldr r1, .Lwatering_11_1464\n"
    "adds r0, r7, r1\n"
    ".Lwatering_11_1440:\n"
    "ldr r0, [r0]\n"
    "cmp r0, #0\n"
    "bne .Lwatering_11_144a\n"
    "bl .Lwatering_11_00c0\n"
    ".Lwatering_11_144a:\n"
    "add sp, #0xa8\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lwatering_11_145c: .word 0x8bc\n"
    ".Lwatering_11_1460: .word 0x8c4\n"
    ".Lwatering_11_1464: .word 0x89c\n"
    "\n"
    "\n"
);

extern "C" void CopyWateringScorePrefix(void *, void const *, u32) asm("memcpy");

extern "C" void ShowWateringMinigameTargetScore(HarvestSpriteWateringCore * core)
{
#if defined(REGION_JP)
    enum {
        DigitCapacity = 8,
        PrefixBytes = 10, PrefixCapacity = 12,
        SuffixBytes = 18, SuffixCapacity = 20,
    };
#elif defined(REGION_US) || defined(REGION_EU)
    enum {
        DigitCapacity = 4,
        PrefixBytes = 6, PrefixCapacity = 8,
        LeadBytes = 15, LeadCapacity = 16,
        SuffixBytes = 10, SuffixCapacity = 12,
    };
#elif defined(REGION_DE)
    enum {
        DigitCapacity = 4,
        PrefixBytes = 8, PrefixCapacity = 8,
        SuffixBytes = 16, SuffixCapacity = 16,
    };
#endif

    char digits[DigitCapacity];
    char prefix_copy[PrefixCapacity];
#if defined(REGION_US) || defined(REGION_EU)
    char lead_copy[LeadCapacity];
#endif
    char suffix_copy[SuffixCapacity];
    char message[36] ALIGN(4);
    u16 display_flags;

#if defined(REGION_JP)
    FormatFullWidthDecimal(core->target_score, digits, 0);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    FormatSignedDecimal(core->target_score, digits, 0);
#endif

#if defined(REGION_US) || defined(REGION_EU)
    // The original copies the six-byte command prefix through the library.
    CopyWateringScorePrefix(prefix_copy, gText_HarvestSpriteMiniGame_Watering_ScorePrefix, PrefixBytes);
    memcpy(lead_copy, gText_HarvestSpriteMiniGame_Watering_ScoreResultPrefix, LeadBytes);
    memcpy(suffix_copy, gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix, SuffixBytes);

    char const * score_prefix = gText_HarvestSpriteMiniGame_Watering_ScorePrefix;
    char * building_message = message;
    asm("" : "+l"(building_message));
    u32 const control = *reinterpret_cast<u32 const *>(score_prefix);
    *reinterpret_cast<volatile u32 *>(message) = control;
    u16 const tail = *reinterpret_cast<u16 const *>(score_prefix + sizeof(control));
    *reinterpret_cast<volatile u16 *>(building_message + 4) = tail;
    *reinterpret_cast<volatile u32 *>(message) = control;
    *reinterpret_cast<volatile u16 *>(building_message + 4) = tail;
    strcat(building_message, gText_HarvestSpriteMiniGame_Watering_ScoreResultPrefix);
    strcat(building_message, digits);
    strcat(building_message, gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix);
#elif defined(REGION_JP) || defined(REGION_DE)
    // The score follows the translated prefix directly in JP and DE.
    {
        // Form the stack-buffer arguments before loading the text symbols.
        register char * prefix_buffer asm("r0") = prefix_copy;
        asm("" : "+l"(prefix_buffer));
        register char const * prefix asm("r4") = gText_HarvestSpriteMiniGame_Watering_ScorePrefix;
        asm("" : : "l"(prefix));
        CopyWateringScorePrefix(prefix_buffer, prefix, PrefixBytes);
        register char * suffix_buffer asm("r0") = suffix_copy;
        asm("" : "+l"(suffix_buffer));
        char const * suffix = gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix;
        asm("" : : "l"(suffix));
        CopyWateringScorePrefix(suffix_buffer, suffix, SuffixBytes);
        // Both original copies use word pairs and a trailing halfword in JP.
        char * destination = message;
        asm(
            "add r1, %0, #0\n"
            "add r0, %1, #0\n"
            "ldmia r0!, {r2, r3}\n"
            "stmia r1!, {r2, r3}\n"
#if defined(REGION_JP)
            "ldrh r0, [r0]\n"
            "strh r0, [r1]\n"
#endif
            "add r0, %0, #0\n"
            "ldmia %1!, {r1, r2}\n"
            "stmia r0!, {r1, r2}\n"
#if defined(REGION_JP)
            "ldrh r1, [%1]\n"
            "strh r1, [r0]\n"
#endif
            : "+l"(destination), "+l"(prefix)
            :
            : "r0", "r1", "r2", "r3", "cc", "memory");
        strcat(destination, digits);
        strcat(destination, suffix);
    }
#endif

#if defined(REGION_US) || defined(REGION_EU)
    i32 elapsed_frames = 0;
#elif defined(REGION_JP) || defined(REGION_DE)
    // Keep the frame counter zero separate from the cell reset value.
    register i32 first_tick asm("r3") = 0;
    asm("" : "+l"(first_tick));
    i32 elapsed_frames = first_tick;
#endif
    u16 * flags = &display_flags;
    i32 clear = 0;
#if defined(REGION_JP) || defined(REGION_DE)
    asm("" : "+l"(clear));
#endif
    WateringMinigameCellAnimationState * cell = core->cell_animations;
    for (i32 index = ARRAY_COUNT(core->cell_animations) - 1; index >= 0; --index)
    {
        cell->watered = clear;
        cell->sparkling = clear;
        ++cell;
    }
    i32 pending_score = 1;
    {
        u16 * shadow = &GetHardwareDisplayState(&core->state)->registers.control.dispcnt;
        enum {
            DisplayFlags = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON
                         | DISPCNT_BG2_ON | DISPCNT_OBJ_ON,
        };
#if defined(REGION_US) || defined(REGION_EU)
        u16 const value = DisplayFlags;
#elif defined(REGION_JP) || defined(REGION_DE)
        // Preserve the Thumb immediate expansion used with the two halfword writes.
        register u16 value asm("r1");
        asm("mov r3, %1\n\tlsl r3, r3, #5\n\tadd %0, r3, #0"
            : "=l"(value) : "I"(DisplayFlags >> 5) : "r3", "cc");
#endif
        *flags = value;
        *shadow = value;
    }

    HideUiWindowPortrait(core->ui_state.Get());
    {
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        window->Update(&hardware->input, sprites, display, commands, interrupts, music);
    }

#if defined(REGION_US) || defined(REGION_EU)
    DrawWateringMinigameFrame(core);

    if (core->phase == 1) do
    {
        UpdateHardwareFrame(core);
        i32 previous_state = core->ui_state.Get()->GetState();
        {
            UiStateOwner * window = core->ui_state.Get();
            HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
            HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
            HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
            HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
            HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
            HardwareMusicPlayerSlot * music = &core->music_player_1;
            u32 next_state = window->Update(&hardware->input, sprites, display, commands, interrupts, music);
            switch (next_state)
            {
            case 0:
                if (pending_score == 0)
                    core->phase = 2;
                else
                    OpenUiWindow(core->ui_state.Get());
                break;
            case 3:
                if (previous_state == 1)
                {
                    SetUiWindowText(core->ui_state.Get(), message);
                    core->ui_state.Get()->DisableResume();
                    pending_score = 0;
                }
                // Fall through to the window timeout.
            case 1:
            case 2:
            case 4:
            case 5:
            case 6:
                if (++elapsed_frames > 120)
                {
                    core->ui_state.Get()->EnableResume();
                    CloseUiWindow(core->ui_state.Get());
                }
                break;
            }
        }
        DrawWateringMinigameFrame(core);
    } while (core->phase == 1);
#elif defined(REGION_JP) || defined(REGION_DE)
    i32 phase;
    // The first frame and subsequent frames share the draw and phase check.
    goto draw_frame;
    do
    {
        {
            UpdateHardwareFrame(core);
            i32 previous_state;
            GameSceneTalkWindowOwner * owner;
            {
                // Keep the owner slot address in the original register across both window calls.
                register u32 owner_offset asm("r0") = offsetof(HarvestSpriteWateringCore, ui_state);
                register GameSceneTalkWindowOwner * window_owner asm("r4");
                asm("add %0, %1, %2" : "=l"(window_owner) : "l"(core), "l"(owner_offset));
                owner = window_owner;
                previous_state = owner->Get()->GetState();
            }
            {
                UiStateOwner * window = owner->Get();
                HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
                HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
                HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
                HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
                HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
                HardwareMusicPlayerSlot * music = &core->music_player_1;
                u32 next_state = window->Update(&hardware->input, sprites, display, commands, interrupts, music);
                switch (next_state)
                {
                case 0:
                {
                    register i32 score_pending asm("r3") = pending_score;
                    asm("" : "+l"(score_pending));
                    if (score_pending == 0)
                        core->phase = 2;
                    else
                        OpenUiWindow(core->ui_state.Get());
                    break;
                }
                case 3:
                    if (previous_state == 1)
                    {
                        // Retain the same owner slot across both calls using the native scratch register.
                        register u32 owner_offset asm("r3") = offsetof(HarvestSpriteWateringCore, ui_state);
                        register GameSceneTalkWindowOwner * window_owner asm("r4");
                        asm("add %0, %1, %2" : "=l"(window_owner) : "l"(core), "l"(owner_offset));
                        SetUiWindowText(window_owner->Get(), message);
                        window_owner->Get()->DisableResume();
                        pending_score = 0;
                    }
                    // Fall through to the window timeout.
                case 1:
                case 2:
                case 4:
                case 5:
                case 6:
                {
                    // Retain the native load, increment and save of the frame count.
                    register i32 current_frame asm("r1");
                    asm("ldr %0, %1\n\tadd %0, #1\n\tstr %0, %1"
                        : "=&l"(current_frame), "+m"(elapsed_frames) : : "cc");
                    if (current_frame > 120)
                    {
                        // Use the timeout scratch register for the owner slot.
                        register u32 owner_offset asm("r2") = offsetof(HarvestSpriteWateringCore, ui_state);
                        register GameSceneTalkWindowOwner * window_owner asm("r4");
                        asm("add %0, %1, %2" : "=l"(window_owner) : "l"(core), "l"(owner_offset));
                        window_owner->Get()->EnableResume();
                        CloseUiWindow(window_owner->Get());
                    }
                    break;
                }
                }
            }
        }
draw_frame:
        DrawWateringMinigameFrame(core);
        {
            // Preserve the scratch register used for the phase field load.
            register u32 phase_offset asm("r3") = offsetof(HarvestSpriteWateringCore, phase);
            register i32 current_phase asm("r0");
            asm("add %0, %1, %2\n\tldr %0, [%0]"
                : "=l"(current_phase) : "l"(core), "l"(phase_offset) : "memory", "cc");
            phase = current_phase;
        }
    } while (phase == 1);
#endif
}

extern "C" void ReadWateringDemoCellPosition(u32 *, HarvestSpriteWateringCore *, u8)
    asm("GetCellPosition__25HarvestSpriteWateringCoreUc");

extern "C" void RunWateringMinigameDemonstration(HarvestSpriteWateringCore * core)
{
    enum {
        BOARD_CELL_COUNT = HarvestSpriteWateringCore::GRID_WIDTH * HarvestSpriteWateringCore::GRID_WIDTH,
        CELL_INDEX_OFFSET = offsetof(HarvestSpriteWateringCore, plants)
            + offsetof(WateringMinigamePlant, cell_index),
    };

    u8 reserved_cells[BOARD_CELL_COUNT];
    u16 display_flags;
    // The native ABI writes a full word for the two-byte coordinate result.
    u32 horizontal_cell, vertical_cell;

    core->sprite_x = 120;
    core->sprite_y = 152;
    core->motion_state = 2;
    core->direction_changed = 1;
    i32 reveal_frame = 0;
    i32 wait_frame = 0;
    WateringMinigameDifficulty const * difficulty;
    {
        WateringMinigameDifficulty const * difficulties = gWateringMinigameDifficulties;
        u32 difficulty_index = core->difficulty_index;
        difficulty = difficulties + difficulty_index;
    }
    i32 const reveal_interval = difficulty->unk_00;
    i32 const plant_count = difficulty->plant_count;
    i32 const finish_wait = static_cast<u8>(difficulty->unk_02);
    u16 * flags = &display_flags;

    i32 index;
    for (index = 0; index < BOARD_CELL_COUNT; ++index)
    {
        core->cell_animations[index].watered = 0;
        core->cell_animations[index].sparkling = 0;
    }
    i32 const last_plant = plant_count - 1;
    for (index = 0; index < HarvestSpriteWateringCore::NUM_PLANT_SLOTS; ++index)
    {
        core->plants[index].end_of_list = 0;
        core->plants[index].watered = 0;
    }
    for (index = 0; index < BOARD_CELL_COUNT; ++index)
        reserved_cells[index] = 0;

    {
        index = 0;
        if (index < plant_count)
        {
            // The random draw walks the cell bytes with the plant-record stride.
            u8 * cell = reinterpret_cast<u8 *>(&core->plants)
                + offsetof(WateringMinigamePlant, cell_index);
            do
            {
                u16 range = BOARD_CELL_COUNT - index;
                *cell = (static_cast<u32>(static_cast<u16>(rand())) * range) >> 16;
                cell += sizeof(WateringMinigamePlant);
                ++index;
            } while (index < plant_count);
        }
    }
    reserved_cells[core->plants[0].cell_index] = 1;
    i32 next;
    for (index = 0; index < last_plant; index = next)
    {
        // Keep the next record's index live separately through the search.
        THUMB_REGISTER_SCOPE(4, next = index + 1);
        u8 * plant = reinterpret_cast<u8 *>(core) + next * sizeof(WateringMinigamePlant);
        i32 remaining = plant[CELL_INDEX_OFFSET];
        plant[CELL_INDEX_OFFSET] = 255;
        while (remaining >= 0)
        {
            ++plant[CELL_INDEX_OFFSET];
            if (!reserved_cells[plant[CELL_INDEX_OFFSET]])
                --remaining;
        }
        {
            u8 * chosen;
            // Preserve the selected cell's separate address after the scan.
            THUMB_REGISTER_SCOPE(4, chosen = reinterpret_cast<u8 *>(core) + next * sizeof(WateringMinigamePlant));
            reserved_cells[chosen[CELL_INDEX_OFFSET]] = 1;
        }
    }
    if (plant_count < HarvestSpriteWateringCore::NUM_PLANT_SLOTS)
        core->plants[plant_count].end_of_list = 1;

    {
        u16 * shadow = &GetHardwareDisplayState(&core->state)->registers.control.dispcnt;
        u16 const visible_layers = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
        *flags = visible_layers;
        *shadow = visible_layers;
    }
    DrawWateringMinigameFrame(core);

    i32 plant_index = 0;
    while (core->phase == 2)
    {
        UpdateHardwareFrame(core);
        i32 demonstration_state = core->unk_8A0;
        switch (demonstration_state)
        {
        case 0:
            if (reveal_frame == 0)
            {
                if (core->plants[plant_index].end_of_list)
                {
                    core->unk_8A0 = 1;
                    break;
                }
                core->unk_8C5 = 1;
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                ReadWateringDemoCellPosition(&horizontal_cell, core, core->plants[plant_index].cell_index);
                {
                    u8 const x = horizontal_cell + 8;
                    core->cell_effect_x = x;
                }
                ReadWateringDemoCellPosition(&vertical_cell, core, core->plants[plant_index].cell_index);
                {
                    u8 const y = (vertical_cell >> 8) + 24;
                    core->cell_effect_y = y;
                }
            }
            else if (reveal_frame == 20)
            {
                core->cell_animations[core->plants[plant_index].cell_index].watered = 1;
            }
            else if (reveal_frame == reveal_interval)
            {
                reveal_frame = -1;
                core->unk_8C5 = demonstration_state;
                ++plant_index;
            }
            ++reveal_frame;
            break;
        case 1:
            if (wait_frame == finish_wait)
            {
                core->unk_8A0 = 2;
                HardwareBlendObject * blend = core->blend.object;
                if (!core->blend.IsQueued())
                {
                    blend->blend.End(0x889, 1, 1);
                    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
                    commands->Append(core->blend.object);
                }
            }
            ++wait_frame;
            break;
        case 2:
        {
            if (!core->blend.IsQueued())
            {
                core->unk_8A0 = 0;
                core->phase = 3;
            }
            break;
        }
        }
        DrawWateringMinigameFrame(core);
    }
}


extern "C" void DrawWateringMinigameFrame(HarvestSpriteWateringCore *);

void HarvestSpriteWateringCore::FinishRound()
{
    u32 frames = 0;
    for (i32 i = 0; i < GRID_WIDTH * GRID_WIDTH; ++i) {
        cell_animations[i].watered = 0;
        cell_animations[i].sparkling = 0;
    }
    sprite_x = 120;
    sprite_y = 81;
    cursor_row = 2;
    cursor_column = 2;
    cell_offset_y = 0;
    cell_offset_x = 0;
    blend.object->Begin(0x889, 1, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    DrawWateringMinigameFrame(this);
    music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
    while (phase == 3) {
        UpdateHardwareFrame(this);
        if (frames == 120)
            phase = 4;
        ++frames;
        DrawWateringMinigameFrame(this);
    }
}

asm_unified(
);

extern "C" void RunWateringMinigameRound(HarvestSpriteWateringCore * core)
{
    enum {
        Playing = 4,
        Running = 0,
        Paused = 1,
        FramesPerSecond = 60,
        RoundIndicatorPalette = 3,
        PlaybackDelta = 256,
    };
    i32 frame = 0;
    IndexedResourceHandle * handle = new IndexedResourceHandle(
        core->pause_banner_archive.value, 0, PlaybackDelta);
    if (handle != core->sprite_550_handle.value)
        delete core->sprite_550_handle.value;
    core->sprite_550_handle.value = handle;
    ResolveIndexedResourceHandle(handle, 0);
    core->sprite_550_group = core->sprite_550_handle.value->GetGroupData();

    DmaTransferDescriptor transfer;
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & range = core->sprite_550_group.tiles;
        IndexedResourceTileUnit const * data = range.GetData();
        u32 tile = core->tiles.round_banner.GetTileIndex();
        u32 length = range.GetByteCount();
        HardwareDmaQueue & destination = *queue;
        transfer.SetCopy(data, OBJ_VRAM_TILES[tile], length);
        destination.PushBack(transfer);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourcePaletteRange const & range = core->sprite_550_group.palettes;
        IndexedResourcePaletteBank const * data = range.GetData();
        u32 length = range.GetByteCount();
        HardwareDmaQueue & destination = *queue;
        DmaTransferDescriptor * command = &transfer;
        void * palette = OBJ_PLTT_BANKS[RoundIndicatorPalette];
        // Match the original Thumb argument order without emitting an
        // instruction or fixing either value to a particular register.
        asm ("" : "+l"(command), "+l"(palette));
        command->SetCopy(data, palette, length);
        destination.PushBack(transfer);
    }

    DrawWateringMinigameFrame(core);
    while (core->phase == Playing) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->animations_paused) {
        case Running:
            core->HandleWateringInput();
            core->UpdateDirection();
            core->UpdateMotion();
            core->TogglePause();
            ++frame;
            UpdateWateringCountdown(core, frame);
            if (frame == FramesPerSecond)
                frame = 0;
            break;
        case Paused:
            core->TogglePause();
            break;
        }
        DrawWateringMinigameFrame(core);
    }
}

// This queue path keeps the native range reload after allocation and the
// descriptor address used by the final word of the fast-path copy.
static inline DmaTransferDescriptor * CopyTimeUpDmaDescriptors(
    DmaTransferDescriptor * first, DmaTransferDescriptor * end, DmaTransferDescriptor * output)
{
    for (; first != end; ++first, ++output)
        std::construct(output, *first);
    return output;
}

static inline DmaTransferDescriptor * FillTimeUpDmaDescriptors(
    u32 count, DmaTransferDescriptor * output, DmaTransferDescriptor const * value)
{
    for (; count != 0; --count, ++output)
        std::construct(output, *value);
    return output;
}

static inline void * AllocateTimeUpDmaStorage(u32 size)
{
    void * storage = malloc(size);
    if (storage == nullptr)
        storage = RetryMemoryAllocation(size);
    return storage;
}

static inline DmaTransferDescriptor * AllocateTimeUpDmaDescriptors(u32 count)
{
    return count != 0
        ? static_cast<DmaTransferDescriptor *>(AllocateTimeUpDmaStorage(count * sizeof(DmaTransferDescriptor)))
        : nullptr;
}

static inline void GrowTimeUpDmaQueue(HardwareDmaQueue * queue,
    DmaTransferDescriptor * position, u32 count, DmaTransferDescriptor const * value)
{
    u32 old_size = queue->last - queue->first;
    u32 new_size = old_size + std::max(old_size, count);
    DmaTransferDescriptor * storage = AllocateTimeUpDmaDescriptors(new_size);
    DmaTransferDescriptor * end;
    end = storage;
    end = CopyTimeUpDmaDescriptors(static_cast<HardwareDmaQueue volatile *>(queue)->first, position, end);
    if (count == 1) {
        std::construct(end, *value);
        ++end;
    } else {
        end = FillTimeUpDmaDescriptors(count, end, value);
    }

    std::destroy(queue->first, queue->last);
    if (queue->first != nullptr)
        free(queue->first);

    u32 capacity = new_size * sizeof(DmaTransferDescriptor);
    capacity += reinterpret_cast<uptr>(storage);
    queue->first = storage;
    queue->last = end;
    queue->allocation.end = reinterpret_cast<DmaTransferDescriptor *>(capacity);
}

static inline void AppendTimeUpDmaTransfer(HardwareDmaQueue * queue, DmaTransferDescriptor * transfer)
{
    DmaTransferDescriptor * value;
    value = transfer;
    if (queue->last != queue->allocation.end) {
        if (queue->last != nullptr) {
            DmaTransferDescriptor const * source = value;
            // Keep the final control word addressed through the descriptor.
            asm ("" : "+l"(source));
            std::construct(queue->last, *source);
        }
        ++queue->last;
    } else {
        GrowTimeUpDmaQueue(queue, queue->last, 1, value);
    }
}

static inline void SetTimeUpDmaCopy(DmaTransferDescriptor * transfer, void * source,
    u32 destination, u32 size)
{
    transfer->SetCopy(source, reinterpret_cast<void *>(destination), static_cast<u16>(size));
}

static inline bool IsTimeUpBlendLinked(HarvestSpriteWateringCore * core)
{
    uptr slot;
    // Keep the link read in its own register allocation scope.
    THUMB_REGISTER_SCOPE(2, slot = reinterpret_cast<uptr>(core->blend.object->previous_slot));
    return static_cast<i32>((0 - slot) | slot) < 0;
}

extern "C" void RunWateringMinigameTimeUp(HarvestSpriteWateringCore * core)
{
    enum {
        Demonstration = 2,
        TimeUp = 5,
        Results = 6,
        TimeUpFrames = 180,
        RoundSeconds = 25,
        RoundBannerPalette = 3,
        PlaybackDelta = 256,
        BlendStep = 0x889,
    };
#if defined(REGION_JP)
    char text[7];
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    char text[4];
#endif
    i32 frame;
    u32 reset;
    frame = 0;
    reset = 0;
    core->sprite_5F0_handle.value->scroll_delta = frame;
    core->sprite_5A0_handle.value->scroll_delta = frame;
    core->sprite_728_handle.value->scroll_delta = PlaybackDelta;
    IndexedResourceHandle * volatile & animation = core->sprite_728_handle.value;
    ResolveIndexedResourceHandle(animation, 6);
    core->unk_8C5 = 0;
    core->motion_state = 3;
    core->direction_changed = 1;
    DrawWateringMinigameFrame(core);

    while (core->phase == TimeUp) {
        UpdateHardwareFrame(core);
        if (static_cast<i32>(core->unk_8AC) <= 1) {
            if (frame == TimeUpFrames) {
                ++core->unk_8AC;
                core->phase = Demonstration;
                core->watering_order_broken = 0;
                {
                    void * storage = ::operator new(sizeof(IndexedResourceHandle));
                    // Keep the scaled member offset and the constructor's archive
                    // operand in the same low registers as the native Thumb sequence.
                    register u32 archive_offset asm("r5");
                    asm ("movs %0, %1\n\tlsl %0, %0, #3"
                        : "=l"(archive_offset)
                        : "I"(offsetof(HarvestSpriteWateringCore, pause_banner_archive) / 8)
                        : "cc");
                    register WateringMinigameArchiveOwner * archive asm("r1");
                    asm ("add %0, %1, %2"
                        : "=l"(archive) : "l"(core), "l"(archive_offset) : "cc");
                    IndexedResourceHandle * handle = ConstructIndexedResourceHandle(
                        static_cast<IndexedResourceHandle *>(storage), archive->value, 0, PlaybackDelta);
                    IndexedResourceHandle ** slot = &core->sprite_550_handle.value;
                    if (handle != *slot)
                        ::operator delete(*slot);
                    *slot = handle;
                }
                ResolveIndexedResourceHandle(core->sprite_550_handle.value, 0);
                core->sprite_550_group = core->sprite_550_handle.value->GetGroupData();

                {
                    DmaTransferDescriptor transfer;
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                    IndexedResourceTileRange const & range = core->sprite_550_group.tiles;
                    IndexedResourceTileUnit * tiles = range.data;
                    i32 tile = core->tiles.round_banner.GetTileIndex();
                    u32 size = range.GetByteCount();
                    SetTimeUpDmaCopy(&transfer, tiles, OBJ_VRAM0 + tile * TILE_SIZE_4BPP, size);
                    AppendTimeUpDmaTransfer(queue, &transfer);
                }
                {
                    DmaTransferDescriptor transfer;
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                    IndexedResourcePaletteRange const & range = core->sprite_550_group.palettes;
                    IndexedResourcePaletteBank * data = range.data;
                    IndexedResourcePaletteBank * palette = data;
                    u32 size = 0;
                    if (data != nullptr)
                        size = range.byte_count;
                    {
                        HardwareDmaQueue * destination = queue;
                        SetTimeUpDmaCopy(&transfer, palette, OBJ_PLTT + RoundBannerPalette * sizeof(OBJ_PLTT_BANKS[0]), size);
                        AppendTimeUpDmaTransfer(destination, &transfer);
                    }
                }

                core->total_watering_attempt_count += core->watering_attempt_count;
                core->watering_attempt_count = reset;
                core->watering_frame = reset;
                core->miss_frame = reset;
                core->unk_8C5 = reset;
            }
            ++frame;
        } else {
            core->phase = Results;
            core->total_watering_attempt_count += core->watering_attempt_count;
        }
        DrawWateringMinigameFrame(core);
    }

    if (core->phase == Demonstration) {
        {
            HardwareBlendObject ** slot = &core->blend.object;
            HardwareBlendObject * blend = *slot;
            i32 previous_slot = reinterpret_cast<i32>(blend->previous_slot);
            if (((-previous_slot) | previous_slot) >= 0) {
                {
                    i32 step = BlendStep;
                    EndHardwareBlend(&blend->blend, step, 1, 1);
                }
                GetHardwareCommandList(&core->state)->Append(*slot);
            }
            {
                i32 previous_slot = reinterpret_cast<i32>((*slot)->previous_slot);
                if (((-previous_slot) | previous_slot) < 0) {
                    do {
                        UpdateHardwareFrame(core);
                        DrawWateringMinigameFrame(core);
                        // Keep the frame context live through the link check.
                        asm ("" : : "l"(core));
                    } while (IsTimeUpBlendLinked(core));
                }
            }
        }
        {
            HardwareBlendObject ** slot = &core->blend.object;
            HardwareBlendObject * blend = *slot;
            {
                i32 step = BlendStep;
                BeginHardwareBlend(&blend->blend, step, 1, 1);
            }
            GetHardwareCommandList(&core->state)->Append(*slot);
        }
        {
            IndexedResourceHandle * shadow = core->sprite_5F0_handle.value;
            u32 delta = PlaybackDelta;
            i32 background = 0;
            shadow->scroll_delta = delta;
            core->sprite_5A0_handle.value->scroll_delta = delta;
            core->sprite_728_handle.value->scroll_delta = delta;
            core->seconds_remaining = RoundSeconds;
#if defined(REGION_JP)
            FormatFullWidthDecimal(RoundSeconds, text, 0);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            FormatSignedDecimal(RoundSeconds, text, 0);
#endif
            core->timer_tiles.Clear();
            core->timer_tiles.DrawStringExt(0, 0, text, background, 1);
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                i32 tile = core->tiles.timer.GetTileIndex();
                {
                    DmaTransferDescriptor transfer;
                    HardwareDmaQueue * destination = queue;
                    SetTimeUpDmaCopy(&transfer, core->timer_tiles.tiles,
                        OBJ_VRAM0 + tile * TILE_SIZE_4BPP, delta);
                    AppendTimeUpDmaTransfer(destination, &transfer);
                }
            }
        }
    }
}

extern "C" void * CopyWateringResultScoreWords(void *, void const *, size_t) asm("memcpy");

struct WateringResultScores
{
    i32 values[4];

    WateringResultScores() {}

    void Clear()
    {
        i32 * row = values;
        for (i32 index = 0; index < 4; ++index)
            row[index] = 0;
    }

    WateringResultScores(i32 const & watering, u8 const & bonus, u8 const & mistakes, i32 const & total)
    {
        i32 scores[4];
        scores[0] = watering;
        scores[1] = bonus;
        scores[2] = mistakes;
        scores[3] = total;
        {
            i32 * destination = values;
            i32 * source = scores;
            // Keep both addresses in low registers across the stack copy.
        copy_score_words:
            CopyWateringResultScoreWords(destination, source, sizeof(values));
        }
    }

    WateringResultScores & operator=(WateringResultScores const & other)
    {
        i32 const * source = other.values;
        CopyWateringResultScoreWords(this, source, sizeof(values));
        return *this;
    }

    i32 & operator[](u32 index) { return values[index]; }
    i32 const & operator[](u32 index) const { return values[index]; }
};

// Storage from the ordinary allocation entry already has the required type and alignment.
inline void * operator new(size_t, IndexedResourceSpriteParameters * storage)
{
    return storage;
}

static inline IndexedResourceSpriteParameters * InitializeWateringResultsSprite(void * storage)
{
    return new (static_cast<IndexedResourceSpriteParameters *>(storage)) IndexedResourceSpriteParameters();
}

static inline void WriteWateringResultsDisplay(u16 * destination)
{
    u16 value;
    u16 * flags = &value;
    *flags = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    *destination = *flags;
}

static inline DmaTransferDescriptor * SetWateringResultsDmaCopy(DmaTransferDescriptor * transfer,
    void const * source, uptr destination, i32 size)
{
    transfer->SetCopy(source, reinterpret_cast<void *>(destination), static_cast<u16>(size));
    return transfer;
}

static inline void QueueWateringResultsTiles(HardwareDmaQueue * queue, void const * source,
    u32 tile, u32 size, uptr base)
{
    DmaTransferDescriptor transfer;
    HardwareDmaQueue * destination = queue;
    destination->PushBack(*SetWateringResultsDmaCopy(&transfer, source, (tile << 5) + base, size));
}

static inline void QueueWateringResultsPalette(HardwareDmaQueue * queue,
    IndexedResourcePaletteRange const & range, uptr address)
{
    DmaTransferDescriptor transfer;
    HardwareDmaQueue * destination;
    IndexedResourcePaletteBank const * data = range.data;
    IndexedResourcePaletteBank const * palette;
    palette = data;
    {
        u32 size = 0;
        if (palette != nullptr)
            size = range.byte_count;
        destination = queue;
        {
            DmaTransferDescriptor * descriptor = SetWateringResultsDmaCopy(&transfer, palette, address, size);
            destination->PushBack(*descriptor);
        }
    }
}

// Keep the hardware accessors and UI call in one expression scope.
#define WATERING_RESULTS_WINDOW_STEP(scene) ({ \
    UiStateOwner * dialog = (scene)->ui_state.Get(); \
    HardwareCoreState * input = GetHardwareCoreState(&(scene)->state); \
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&(scene)->state); \
    HardwareDisplayState * display = GetHardwareDisplayState(&(scene)->state); \
    HardwareLinkedList * commands = GetHardwareCommandList(&(scene)->state); \
    HardwareInterruptList * events = GetHardwareInterruptList(&(scene)->state); \
    HardwareMusicPlayerSlot * music = &(scene)->music_player_1; \
    dialog->Update(&input->input, sprites, display, commands, events, music); \
})

// Keep the computed tile handle address for the subsequent index load.
#define WATERING_RESULTS_TILE_INDEX(slot) reinterpret_cast<ObjTileCollectionEntry const *>(slot)->GetTileIndex()

#define UPLOAD_WATERING_RESULTS_GROUP(tile_range, tile_slot, palette_range, bank) \
    { \
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state); \
        IndexedResourceTileRange const & tiles = (tile_range); \
        IndexedResourceTileUnit const * pixels = tiles.data; \
        ObjTileCollectionEntry const * group_tile_slot = (tile_slot); \
        u32 index = group_tile_slot->GetTileIndex(); \
        QueueWateringResultsTiles(queue, pixels, index, tiles.GetByteCount(), OBJ_VRAM0); \
    } \
    QueueWateringResultsPalette(GetHardwareDmaQueue(&core->state), (palette_range), (bank));

static inline u8 * WateringResultRowAddress(u8 * scene, u32 row)
{
    return reinterpret_cast<u8 *>(row * sizeof(UiTextTileBuffer4x2) + reinterpret_cast<uptr>(scene));
}

static inline u8 * WateringResultRowAddress(u8 * scene, u32 row, u32 extra)
{
    return reinterpret_cast<u8 *>(row * sizeof(UiTextTileBuffer4x2) + (reinterpret_cast<uptr>(scene) + extra));
}

static inline u8 * WateringResultRowPixels(u8 * scene, u32 row)
{
    u8 * address = reinterpret_cast<u8 *>(row * sizeof(UiTextTileBuffer4x2) + reinterpret_cast<uptr>(scene));
    address += offsetof(HarvestSpriteWateringCore, result_tiles) + offsetof(UiTextTileBuffer4x2, tiles);
    return address;
}

static inline void DrawWateringResultsNumber(HarvestSpriteWateringCore * const core, u32 row, i32 value, char * text)
{
#define scene (reinterpret_cast<u8 *>(core))
    enum { RowPixels = offsetof(HarvestSpriteWateringCore, result_tiles) + offsetof(UiTextTileBuffer4x2, tiles) };
#if defined(REGION_JP)
    FormatFullWidthDecimal(value, text, 0);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    FormatSignedDecimal(value, text, 0);
#endif
    {
        u8 * pixels = WateringResultRowAddress(scene, row);
        UiTextTileDimensions size(4, 2);
        Clear2DGfxBuffer(reinterpret_cast<u32 const &>(size), pixels += RowPixels, 0);
    }
    if (row != 2) {
        u32 x = 32 - strlen(text) * 8;
        // The narrowed width preserves the row address calculation after strlen.
        u8 * pixels = WateringResultRowAddress(scene, row, static_cast<u32>(static_cast<u16>(x)) >> 16);
        i32 color = 5;
        UiTextTileDimensions size(4, 2);
        DrawStringTo2DGfxBufferExt(reinterpret_cast<u32 const &>(size), pixels += RowPixels,
            x, 0, text, 0, color);
    } else {
        u32 x = 32 - strlen(text) * 8;
        i32 color = 7;
        UiTextTileDimensions size(4, row);
        DrawStringTo2DGfxBufferExt(reinterpret_cast<u32 const &>(size),
            scene + RowPixels + 2 * sizeof(UiTextTileBuffer4x2), x, 0, text, 0, color);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        u8 * pixels = WateringResultRowPixels(scene, row);
        u32 tiles_offset = offsetof(HarvestSpriteWateringCore, tiles) + offsetof(WateringMinigameTileHandles, result_score);
        u8 * slot;
        // Retain the tile handle address in its own register allocation scope.
        THUMB_REGISTER_SCOPE(1, slot = scene + tiles_offset);
        u32 tile = row * 8 + WATERING_RESULTS_TILE_INDEX(slot);
        u32 bytes = sizeof(core->result_tiles[row].tiles);
        QueueWateringResultsTiles(queue, pixels, tile, bytes, OBJ_VRAM0);
    }
}
#undef scene

static inline void ReplaceWateringResultAnimation(WateringMinigameHandleOwner & owner,
    IndexedResourceHandle * handle)
{
    if (handle != owner.value)
        delete owner.value;
    owner.value = handle;
}

// The archive's GCC 2.95 table places the destructor before these lookups.
struct WateringArchiveDispatch
{
    uptr header[2];
    void (*destroy)(IndexedResourceArchive *, u32);
    IndexedResourceResult (*resolve)(IndexedResourceArchive const *, u32);
    IndexedResourceGroupResult (*get_group)(IndexedResourceArchive const *, u32);
};

static inline IndexedResourceGroupResult GetWateringResultArchiveGroup(
    WateringArchiveDispatch const * dispatch, IndexedResourceArchive const * archive, u32 group)
{
    return dispatch->get_group(archive, group);
}

static inline void ReplaceWateringResultSprite(WateringMinigameParametersOwner & owner,
    IndexedResourceSpriteParameters * value)
{
    if (value != owner.value)
        delete owner.value;
    owner.value = value;
}

extern "C" void ShowWateringMinigameResults(HarvestSpriteWateringCore * const core)
{
    enum {
        ResultsPhase = 6,
        ExitPhase = 7,
        BeforeSummary = 0,
        CountScores = 1,
        ShowBanner = 2,
        WaitForExit = 3,
        AcceptKeys = A_BUTTON | START_BUTTON,
        BannerPalette = 9,
        ActorPalette = 4,
        SeedlingPalette = 5,
        EmotionPalette = 8,
        PlaybackDelta = 256,
        ActorSequenceBase = 1068,
        SequencesPerVariant = 84,
    };

    i32 watering_score = core->total_watering_attempt_count - core->mistake_count;
    reinterpret_cast<i32 &>(core->score) = watering_score + core->ordered_watering_count - core->mistake_count;
    if (reinterpret_cast<i32 &>(core->score) < 0)
        reinterpret_cast<i32 &>(core->score) = 0;
    if (reinterpret_cast<i32 &>(core->score) >= core->target_score)
        core->succeeded = true;

    WateringResultScores target;
    WateringResultScores snapshot(watering_score, core->ordered_watering_count,
        core->mistake_count, reinterpret_cast<i32 &>(core->score));
    target = snapshot;
    WriteWateringResultsDisplay(&GetHardwareDisplayState(&core->state)->registers.control.dispcnt);
    core->ui_state = nullptr;
    {
        void * storage = ::operator new(sizeof(UiStateOwner));
        ObjTileCollection tiles;
        ObjPaletteCollection palettes;
        core->ui_state = ConstructUiStateOwner(storage, 0, 24, 0, 0, tiles, palettes);
    }
    WATERING_RESULTS_WINDOW_STEP(core);

    // Declare the shared row index before banner setup to preserve spill order.
    i32 row;
    if (!core->succeeded)
        ReplaceWateringResultAnimation(core->result_banner_handle, ConstructIndexedResourceHandle(
            static_cast<IndexedResourceHandle *>(::operator new(sizeof(IndexedResourceHandle))),
            core->miss_banner_archive.value, 0, PlaybackDelta));
    else
        ReplaceWateringResultAnimation(core->result_banner_handle, ConstructIndexedResourceHandle(
            static_cast<IndexedResourceHandle *>(::operator new(sizeof(IndexedResourceHandle))),
            core->clear_banner_archive.value, 0, PlaybackDelta));

    ReplaceWateringResultSprite(core->result_banner_parameters,
        InitializeWateringResultsSprite(::operator new(sizeof(IndexedResourceSpriteParameters))));
    ResolveIndexedResourceHandle(core->result_banner_handle.value, 0);
    core->result_banner_parameters.value->x = 64;
    core->result_banner_parameters.value->y = 64;
    {
        IndexedResourceSpriteParameters * banner = core->result_banner_parameters.value;
        banner->tile_offset = core->tiles.result_banner.GetTileIndex();
    }
    core->result_banner_parameters.value->palette_offset = BannerPalette;
    core->result_banner_parameters.value->mosaic = true;
    {
        core->result_banner_group = core->result_banner_handle.value->GetGroupData();
    }
    UPLOAD_WATERING_RESULTS_GROUP(core->result_banner_group.tiles, &core->tiles.result_banner,
        core->result_banner_group.palettes, OBJ_PLTT + BannerPalette * sizeof(OBJ_PLTT_BANKS[0]))

    char text[8];
    for (row = 0; row <= 3; ++row) {
        FillHardwareDma3(0, &core->result_sprites[row], sizeof(core->result_sprites[row]));
        DrawWateringResultsNumber(core, row, 0, text);
        if (row != 3) {
            ObjTileCollectionEntry const * slot = &core->tiles.result_score;
            core->result_sprites[row] = InitializeMosaicSpriteOam(
                120, 109 + row * 16, slot->GetTileIndex() + row * 8, 2, 0, 2, 1);
        } else {
            ObjTileCollectionEntry const * slot = &core->tiles.result_score;
            core->result_sprites[3] = InitializeMosaicSpriteOam(
                200, 141, slot->GetTileIndex() + row * 8, 2, 0, 2, 1);
        }
    }

    ReplaceWateringResultAnimation(core->sprite_798_handle, ConstructIndexedResourceHandle(
        static_cast<IndexedResourceHandle *>(::operator new(sizeof(IndexedResourceHandle))),
        core->actor_archive.value, 0, PlaybackDelta));
    ReplaceWateringResultSprite(core->sprite_798_parameters,
        InitializeWateringResultsSprite(::operator new(sizeof(IndexedResourceSpriteParameters))));
    ResolveIndexedResourceHandle(core->sprite_798_handle.value,
        core->sprite_variant * SequencesPerVariant + ActorSequenceBase);
    core->sprite_798_parameters.value->x = 112;
    core->sprite_798_parameters.value->y = 133;
    {
        IndexedResourceSpriteParameters * actor = core->sprite_798_parameters.value;
        actor->tile_offset = core->tiles.result_actor.GetTileIndex();
    }
    core->sprite_798_parameters.value->palette_offset = ActorPalette;
    core->sprite_798_parameters.value->mosaic = true;
    {
        core->sprite_798_group = core->sprite_798_handle.value->GetGroupData();
    }
    UPLOAD_WATERING_RESULTS_GROUP(core->sprite_798_group.tiles, &core->tiles.result_actor,
        core->sprite_798_group.palettes, OBJ_PLTT + ActorPalette * sizeof(OBJ_PLTT_BANKS[0]))

    ReplaceWateringResultAnimation(core->sprite_7C0_handle, ConstructIndexedResourceHandle(
        static_cast<IndexedResourceHandle *>(::operator new(sizeof(IndexedResourceHandle))),
        core->seedling_archive.value, 0, PlaybackDelta));
    {
        IndexedResourceSpriteParameters * seedlings =
            InitializeWateringResultsSprite(::operator new(sizeof(IndexedResourceSpriteParameters)));
        ReplaceWateringResultSprite(core->sprite_7C0_parameters, seedlings);
        seedlings->x = 104;
        seedlings->y = 125;
        {
            ObjTileCollectionEntry const * slot = &core->tiles.seedlings;
            seedlings->tile_offset = slot->GetTileIndex();
        }
    }
    core->sprite_7C0_parameters.value->palette_offset = SeedlingPalette;
    core->sprite_7C0_parameters.value->mosaic = true;
    {
        core->sprite_7C0_group = core->sprite_7C0_handle.value->GetGroupData();
    }
    UPLOAD_WATERING_RESULTS_GROUP(core->sprite_7C0_group.tiles, &core->tiles.seedlings,
        core->sprite_7C0_group.palettes, OBJ_PLTT + SeedlingPalette * sizeof(OBJ_PLTT_BANKS[0]))

    {
        IndexedResourceSpriteParameters * emotion =
            InitializeWateringResultsSprite(::operator new(sizeof(IndexedResourceSpriteParameters)));
        ReplaceWateringResultSprite(core->sprite_7E8_parameters, emotion);
        emotion->x = 104;
        emotion->y = 141;
        ObjTileCollectionEntry const * slot = &core->tiles.emotion_bubble;
        emotion->tile_offset = core->tiles.emotion_bubble.GetTileIndex();
        core->sprite_7E8_parameters.value->palette_offset = EmotionPalette;
        core->sprite_7E8_parameters.value->mosaic = true;
        {
            IndexedResourceGroupResult * group = &core->sprite_7E8_group;
            IndexedResourceArchive const * archive = core->emotion_bubble_archive.value;
            WateringArchiveDispatch const * dispatch =
                *reinterpret_cast<WateringArchiveDispatch const * const *>(archive);
            IndexedResourceResult sequence = dispatch->resolve(archive, 6);
            *group = GetWateringResultArchiveGroup(dispatch, archive, sequence[3].group_index);
        }
        UPLOAD_WATERING_RESULTS_GROUP(core->sprite_7E8_group.tiles, slot,
            core->sprite_7E8_group.palettes, OBJ_PLTT + EmotionPalette * sizeof(OBJ_PLTT_BANKS[0]))
    }

    core->music_player_0.SetVolume(205, 0xFFFF);
    DrawWateringMinigameFrame(core);
    i32 opening_frames = 0, result_frames = 0;
    WateringResultScores shown;
    shown.Clear();
    i32 current_row = 0, increment_frames = 0;
    while (core->phase == ResultsPhase) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        if (core->result_phase == BeforeSummary) {
            if (++opening_frames == 120) {
                opening_frames = 0;
                core->result_phase = CountScores;
            }
        } else {
            u32 keys = GetHardwareRepeatedKeys(&core->state);
            u32 previous_window_state = core->ui_state.Get()->GetState();
            switch (WATERING_RESULTS_WINDOW_STEP(core)) {
            case 0:
                OpenUiWindow(core->ui_state.Get());
                break;
            case 3:
                if (previous_window_state == 1) {
                    SetUiWindowText(core->ui_state.Get(), gText_HarvestSpriteMiniGame_Watering_ScoreSummary);
                    core->ui_state.Get()->DisableResume();
                    core->show_score_summary = previous_window_state;
                }
                break;
            case 1:
            case 2:
            case 4:
            case 5:
            case 6:
                break;
            }
            switch (static_cast<i32>(core->result_phase)) {
            case CountScores:
                if (core->show_score_summary) {
                    if (++increment_frames == 20) {
                        increment_frames = 0;
                        ++shown[current_row];
                        if (current_row != 2)
                            core->music_player_4.Start(AUDIO_SEQUENCE_191);
                        else
                            core->music_player_4.Start(AUDIO_SFX_QUESTION_EMOTE);
                        DrawWateringResultsNumber(core, current_row, shown[current_row], text);
                    }
                    if (shown[current_row] == target[current_row])
                        ++current_row;
                    if (keys & AcceptKeys) {
                        for (row = 0; row <= 3; ++row) {
                            shown[row] = target[row];
                            DrawWateringResultsNumber(core, row, shown[row], text);
                        }
                    }
                    {
                        i32 * scores = shown.values;
                        if (shown[0] == target[0] && scores[1] == target[1]
                            && scores[2] == target[2] && scores[3] == target[3])
                            core->result_phase = ShowBanner;
                    }
                }
                break;
            case ShowBanner:
                if (++result_frames == 60) {
                    core->show_result_banner = true;
                    if (!core->succeeded)
                        core->music_player_2.Start(AUDIO_SEQUENCE_183);
                    else
                        core->music_player_2.Start(AUDIO_SFX_ITEM_OBTAINED);
                }
                if (result_frames == 240) {
                    result_frames = 0;
                    core->result_phase = WaitForExit;
                }
                break;
            case WaitForExit:
                ++result_frames;
                if ((keys & AcceptKeys) || result_frames == 600)
                    core->phase = ExitPhase;
                break;
            }
        }
        DrawWateringMinigameFrame(core);
    }
}

#undef WATERING_RESULTS_WINDOW_STEP
#undef WATERING_RESULTS_TILE_INDEX
#undef UPLOAD_WATERING_RESULTS_GROUP

#undef UPLOAD_WATERING_RESULTS_GROUP
#undef WATERING_RESULTS_WINDOW_STEP
#undef WATERING_RESULTS_TILE_INDEX

void HarvestSpriteWateringCore::UpdateMotion()
{
    HardwareKeySnapshot keys;
    keys.value = GetHardwareHeldKeys(&this->state);
    switch (motion_state) {
    case MOTION_LEFT:
        if (sprite_x > 88) {
            sprite_x -= 2;
            i8 offset = (cell_offset_x -= 2);
            if (offset == -16) {
                cell_offset_x = 0;
                --cursor_column;
                if (keys.MaskedLowByte(DPAD_LEFT) == 0) {
                    motion_state = 0;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_LEFT) == 0) {
                    motion_state = 0;
                    direction_changed = 1;
                }
            }
        } else if (sprite_x == 88) {
            motion_state = 0;
            direction_changed = 1;
        }
        break;
    case MOTION_RIGHT:
        if (sprite_x < 152) {
            sprite_x += 2;
            i8 offset = (cell_offset_x += 2);
            if (offset == 16) {
                cell_offset_x = 0;
                ++cursor_column;
                if (keys.MaskedLowByte(DPAD_RIGHT) == 0) {
                    motion_state = 1;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_RIGHT) == 0) {
                    motion_state = 1;
                    direction_changed = 1;
                }
            }
        } else if (sprite_x == 152) {
            motion_state = 1;
            direction_changed = 1;
        }
        break;
    case MOTION_UP:
        if (sprite_y > 49) {
            sprite_y -= 2;
            i8 offset = (cell_offset_y -= 2);
            if (offset == -16) {
                cell_offset_y = 0;
                --cursor_row;
                if (keys.MaskedLowByte(DPAD_UP) == 0) {
                    motion_state = 2;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_UP) == 0) {
                    motion_state = 2;
                    direction_changed = 1;
                }
            }
        } else if (sprite_y == 49) {
            motion_state = 2;
            direction_changed = 1;
        }
        break;
    case MOTION_DOWN:
        if (sprite_y < 113) {
            sprite_y += 2;
            i8 offset = (cell_offset_y += 2);
            if (offset == 16) {
                cell_offset_y = 0;
                ++cursor_row;
                if (keys.MaskedLowByte(DPAD_DOWN) == 0) {
                    motion_state = 3;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_DOWN) == 0) {
                    motion_state = 3;
                    direction_changed = 1;
                }
            }
        } else if (sprite_y == 113) {
            motion_state = 3;
            direction_changed = 1;
        }
        break;
    case MOTION_WATER: {
        u32 cell = cursor_column + cursor_row * GRID_WIDTH;
        if (watering_frame == 0) {
            unk_8C5 = 1;
            sprite_y -= 10;
        } else if (watering_frame == 20) {
            cell_animations[cell].watered = 1;
        } else if (watering_frame == 50) {
            if (watering_order_broken == 0) {
                cell_animations[cell].sparkling = 1;
                music_player_4.Start(AUDIO_SFX_THROW_ITEM);
            }
        }
        if (++watering_frame == 60) {
            sprite_y += 10;
            unk_8C5 = 0;
            watering_frame = 0;
            motion_state = watering_motion_state;
            direction_changed = 1;
            if (keys.value & A_BUTTON)
                input_enabled = 0;
            if (watered_count == gWateringMinigameDifficulties[difficulty_index].plant_count) {
                watered_count = 0;
                phase = 5;
                music_player_0.SetTempo(256);
                music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
            }
        }
        break;
    }
    case MOTION_WATER_MISS:
        if (++miss_frame == 60) {
            miss_frame = 0;
            motion_state = watering_motion_state;
            direction_changed = 1;
            sprite_728_handle.value->SetScrollDelta(256);
            ResolveIndexedResourceHandle(sprite_728_handle.value, 6);
            if (keys.value & A_BUTTON)
                input_enabled = 0;
        }
        break;
    }
    if (input_enabled)
        return;
    if (keys.value & A_BUTTON)
        return;
    input_enabled = 1;
}


extern "C" u16 GetWateringSpriteResourceIndex(HarvestSpriteWateringCore * core)
{
    u16 const * table = gWateringSpriteMotionResourceIndices;
    u16 value = table[core->motion_state];
    return (u16)(core->sprite_variant * 0x54 + value);
}

extern "C" u16 GetWateringInstructionPortrait(HarvestSpriteWateringCore * core)
{
    return gWateringInstructionPortraits[core->instruction_portrait_index];
}

WateringMinigameCellPosition HarvestSpriteWateringCore::GetCellPosition(u8 index)
{
    WateringMinigameCellPosition position;
    position.x = index;
    position.y = 0;
    while (position.x > 4) {
        position.x -= 5;
        ++position.y;
    }
    position.x = position.x * 16 + 80;
    position.y = position.y * 16 + 40;
    return position;
}

void HarvestSpriteWateringCore::HandleWateringInput()
{
    if ((GetHardwareHeldKeys(&this->state) & A_BUTTON) == 0)
        return;
    if (motion_state > 3)
        return;
    if (input_enabled == 0)
        return;

    watering_motion_state = motion_state;
    ++watering_attempt_count;
    u32 cell = cursor_column + cursor_row * GRID_WIDTH;
    i32 i;
    for (i = 0; i < NUM_PLANT_SLOTS; ++i) {
        if (plants[i].end_of_list != 0) {
            ++mistake_count;
            motion_state = MOTION_WATER_MISS;
            direction_changed = 1;
            watering_order_broken = 1;
            music_player_4.Start(AUDIO_SFX_INCORRECT_ANSWER);
            break;
        }
        if (plants[i].cell_index == cell) {
            if (plants[i].watered != 0) {
                motion_state = MOTION_WATER_MISS;
                direction_changed = 1;
                ++mistake_count;
                watering_order_broken = 1;
                music_player_4.Start(AUDIO_SFX_INCORRECT_ANSWER);
            } else {
                plants[i].watered = 1;
                if (i == watering_attempt_count - 1 && watering_order_broken == 0)
                    ++ordered_watering_count;
                else
                    watering_order_broken = 1;
                motion_state = MOTION_WATER;
                direction_changed = 1;
                music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                ++watered_count;
            }
            break;
        }
    }
    if (i == NUM_PLANT_SLOTS) {
        ++mistake_count;
        motion_state = MOTION_WATER_MISS;
        direction_changed = 1;
        watering_order_broken = 1;
        music_player_4.Start(AUDIO_SFX_INCORRECT_ANSWER);
    }
}


void HarvestSpriteWateringCore::TogglePause()
{
    if (GetHardwarePressedKeys(&this->state) & START_BUTTON) {
        music_player_3.Start(184);
        switch (animations_paused) {
        case 0:
            animations_paused = 1;
            sprite_5F0_handle.value->SetScrollDelta(0);
            sprite_5A0_handle.value->SetScrollDelta(0);
            sprite_728_handle.value->SetScrollDelta(0);
            break;
        case 1:
            animations_paused = 0;
            sprite_5F0_handle.value->SetScrollDelta(256);
            sprite_5A0_handle.value->SetScrollDelta(256);
            sprite_728_handle.value->SetScrollDelta(256);
            break;
        }
    }
}

void HarvestSpriteWateringCore::UpdateDirection()
{
    u32 keys = GetHardwareHeldKeys(&this->state);
    if (motion_state <= MOTION_DOWN) {
        if ((keys & DPAD_LEFT) && motion_state != MOTION_UP && motion_state != MOTION_DOWN && motion_state != MOTION_LEFT)
            motion_state = MOTION_LEFT;
        else if ((keys & DPAD_RIGHT) && motion_state != MOTION_UP && motion_state != MOTION_DOWN && motion_state != MOTION_RIGHT)
            motion_state = MOTION_RIGHT;
        else if ((keys & DPAD_UP) && motion_state != MOTION_LEFT && motion_state != MOTION_RIGHT && motion_state != MOTION_UP)
            motion_state = MOTION_UP;
        else if ((keys & DPAD_DOWN) && motion_state != MOTION_LEFT && motion_state != MOTION_RIGHT && motion_state != MOTION_DOWN)
            motion_state = MOTION_DOWN;
        else
            return;
        direction_changed = 1;
    }
}

HarvestSpriteWateringUiScene::HarvestSpriteWateringUiScene(HarvestSpriteWateringSetup const & setup)
{
    core = new HarvestSpriteWateringCore(setup);
}

HarvestSpriteWateringUiScene::~HarvestSpriteWateringUiScene()
{
    delete core;
}

bool HarvestSpriteWateringUiScene::Succeeded()
{
    return core->Succeeded();
}

u32 HarvestSpriteWateringUiScene::GetScore()
{
    return core->score;
}

SceneTransitionOwner HarvestSpriteWateringUiScene::Run()
{
    return core->Run();
}



HarvestSpriteInstructionPortraitOrder const gWateringInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

#include FOMT_TEXT_INCLUDE(scene_watering_minigame_2.cc)

u16 const gWateringSpriteMotionResourceIndices[10] = {
        0x03E2, 0x03E3, 0x03E1, 0x03E0, 0x03E6,
        0x03E7, 0x03E5, 0x03E4, 0x03F0, 0x03E1,
    };

u16 const gWateringInstructionPortraits[7] = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
