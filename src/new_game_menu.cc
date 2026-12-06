#include "new_game_data.hh"
#include FOMT_TEXT_INCLUDE(new_game_menu_1.cc)

// Six native rows, each with a label and its two choices. JP shares the numbered
// choices with the control row; overseas ROMs have distinct control text.
extern NewGameMenuLabelRow const gNewGameMenuLabels[6] = {
    { gText_NewGameMenu_Diary, gText_NewGameMenu_Save, gText_NewGameMenu_Load },
    { gText_NewGameMenu_Blank, gText_NewGameMenu_ChoiceNumber1, gText_NewGameMenu_ChoiceNumber2 },
    {
        gText_NewGameMenu_ControlSettings,
#if defined(REGION_JP)
        gText_NewGameMenu_ChoiceNumber1,
        gText_NewGameMenu_ChoiceNumber2,
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        gText_NewGameMenu_ControlOption1,
        gText_NewGameMenu_ControlOption2,
#endif
    },
    { gText_NewGameMenu_ClockDisplay, gText_NewGameMenu_Yes, gText_NewGameMenu_No },
    { gText_NewGameMenu_FaceDisplay, gText_NewGameMenu_Yes, gText_NewGameMenu_No },
    { gText_NewGameMenu_NameDisplay, gText_NewGameMenu_Yes, gText_NewGameMenu_No },
};

#include FOMT_TEXT_INCLUDE(new_game_menu_2.cc)

#include "obj_palette_collection.hh"
#include "prelude.h"
#include "gbaio.h"
#include "new_game_menu.hh"
#include "time_of_day.hh"
#include "ui_graphics_sizes.hh"
#include "new_game_data.hh"

#include "hardware_context.hh"
#include "intro_scene.hh"
#include "game_scene.hh"
#include "hardware_blend.hh"
#include "hardware_interrupt_guard.hh"
#include "hardware_sound.hh"
#include "sram_image.hh"
#include <string.h>

#include <new>
#include FOMT_TEXT_INCLUDE(new_game_menu_3.cc)

#pragma interface "new_game_menu.hh"
inline NewGameLoadedSaveTransition::NewGameLoadedSaveTransition(GameStateSaveImageOwner & owner)
    : state(owner.release()) {}

static inline void QueueMenuBlend(HardwareContext * core, HardwareBlendObject & blend)
{
    HardwareLinkedList * list =
        GetHardwareCommandList(reinterpret_cast<void * const *>(core));
    list->Append(&blend);
}

static inline bool MenuBlendIsQueued(HardwareBlendObject const & blend)
{
    return blend.previous_slot != nullptr;
}

static inline void AppendSaveSummaryCharacter(FixedStr<127> & text, char const & character)
{
    text.AppendByte(character);
}

static inline FixedStr<127> & AppendSaveSummaryText(FixedStr<127> & text, char const * const & source)
{
    return text += source;
}

void FormatNewGameSaveSlotSummary(NewGameMenuCore *,
    NewGameMenuSaveSlotStatus & output, GameStateSaveImage const * snapshot)
{
    // Borrow the word-sized terminator to preserve agbcp's original byte store.
    u32 const & terminator = 0;
    output.text[0] = terminator;
    GameCalendar const & calendar = snapshot->clock.calendar;
    char number[24];
#if defined(REGION_JP)
    FormatFullWidthDecimal(calendar.GetYear(200), number, 0);
    output.text += number;
    output.text += gText_NewGameStatus_YearSuffix;
    AppendSaveSummaryText(output.text, GetCalendarSeasonLabel(calendar.date.GetSeason()));
    output.text += gText_NewGameStatus_SeasonSeparator;
    FormatFullWidthDecimal(calendar.date.GetDay() + 1, number, 0);
    output.text += number;
    output.text += gText_NewGameStatus_DaySuffix;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    FormatSignedDecimal(calendar.GetYear(200), number, 0);
    ((output.text += gText_NewGameStatus_YearSuffix) += number)
        += gText_NewGameStatus_SeasonSeparator;
    AppendSaveSummaryText(output.text, GetCalendarSeasonLabel(calendar.date.GetSeason()));
    FormatSignedDecimal(calendar.date.GetDay() + 1, number, 0);
    output.text += gText_NewGameStatus_DaySuffix;
    output.text += number;
#endif
    AppendSaveSummaryText(output.text += gText_NewGameStatus_OpenParen,
        GetCalendarWeekdayLabel(calendar.GetWeekday().value))
        += gText_NewGameStatus_CloseParen;
    AppendSaveSummaryCharacter(output.text, '\r');
    AppendSaveSummaryCharacter(output.text, '\n');
    AppendSaveSummaryText(output.text, snapshot->farm.GetName());
    output.text += gText_NewGameStatus_FarmSuffix;
    AppendSaveSummaryCharacter(output.text, '\r');
    AppendSaveSummaryCharacter(output.text, '\n');
    AppendSaveSummaryText(output.text, snapshot->farmer.GetName());
}


void RunNewGameMenuOpeningBlend(HardwareContext * core)
{
    GetHardwareDisplayState(reinterpret_cast<void * const *>(core))->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(reinterpret_cast<void * const *>(core)));
    i16 step = 0x889;
    BeginHardwareBlend(&blend.blend, step, 1, 1);
    QueueMenuBlend(core, blend);
    while (MenuBlendIsQueued(blend))
        UpdateHardwareFrame(core);
}

void RunNewGameMenuClosingBlend(HardwareContext * core)
{
    GetHardwareDisplayState(reinterpret_cast<void * const *>(core))->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(reinterpret_cast<void * const *>(core)));
    i16 step = 0x889;
    EndHardwareBlend(&blend.blend, step, 1, 1);
    QueueMenuBlend(core, blend);
    while (MenuBlendIsQueued(blend))
        UpdateHardwareFrame(core);
}

void UpdateNewGameMenuUi(NewGameMenuCore * core)
{
    void * const * hardware = reinterpret_cast<void * const *>(core);
    HardwareCoreState * state = static_cast<HardwareCoreState *>(GetHardwareCoreState(hardware));
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(hardware);
    HardwareDisplayState * display = GetHardwareDisplayState(hardware);
    HardwareLinkedList * links = GetHardwareCommandList(hardware);
    HardwareInterruptList * manager = GetHardwareInterruptList(hardware);
    UiStateOwner const * owner = &core->ui_state;
    HardwareMusicPlayerSlot * music = &core->music_player_1;
    owner->Update(&state->input, sprites, display, links, manager, music);
}

static inline void StoreMenuSpriteAttributes(HardwareSpriteBufferState * buffer,
    u32 index, NewGameMenuSpriteAttributes const & attributes)
{
    HardwareSpriteOamRecord * destination = &buffer->sprites[index & 0x7F];
    memcpy(destination, &attributes,
        offsetof(HardwareSpriteOamRecord, affine_coefficient));
}

void RenderNewGameMenuLabelTiles(NewGameMenuCore *)
{
    u16 (*screen)[32] = reinterpret_cast<u16 (*)[32]>(BG_SCREEN_ADDR(29));
    FillHardwareDma3(0, reinterpret_cast<void *>(BG_CHAR_ADDR(2) - TILE_SIZE_4BPP),
        TILE_SIZE_4BPP);
    FillHardwareDma3(~u32(0), screen, BG_SCREEN_SIZE);
    NewGameTextTileBuffer<30, 12> buffer;
    u32 tile = 0;
    // The first tilemap row and two trailing columns keep the cleared blank tile.
    for (u32 y = 0; y < 12; ++y) {
        for (u32 x = 0; x < 30; ++x)
            screen[y + 1][x] = tile++;
    }
    buffer.Clear();
    for (u32 row = 0; row < 6; ++row) {
        NewGameMenuLabelRow const & labels = gNewGameMenuLabels[row];
        buffer.DrawString(16, row * 16, labels.label);
        buffer.DrawString(128, row * 16, labels.left_choice);
        buffer.DrawString(192, row * 16, labels.right_choice);
    }
    CopyHardwareDma3(buffer.tiles, reinterpret_cast<void *>(BG_CHAR_ADDR(0)),
        sizeof(buffer.tiles));
}

void SubmitNewGameMenuChoiceSprite(NewGameMenuCore * core, u32 row,
    NewGameMenuSpriteAttributes attributes)
{
    attributes.y += 8 + (row * 2 + 1) * 8;
    attributes.x += core->choices[row] != 0 ? 192 : 128;
    if (row == 1 && core->active_row != 1)
        attributes.affine_mode = 2;

    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
        reinterpret_cast<void * const *>(core));
    StoreMenuSpriteAttributes(buffer, row, attributes);
}

void SubmitNewGameMenuCursorSprite(NewGameMenuCore * core, u32 row,
    NewGameMenuSpriteAttributes const initial)
{
    if (row == 1)
        row = 0;
    NewGameMenuSpriteAttributes attributes = initial;
    attributes.y += 8 + (row * 2 + 1) * 8;
    attributes.x += 16;

    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
        reinterpret_cast<void * const *>(core));
    StoreMenuSpriteAttributes(buffer, 6, attributes);
}

void UpdateNewGameMenuStatusText(NewGameMenuCore * core)
{
    char const * text = nullptr;
    switch (core->active_row) {
    case 0:
        text = core->choices[0] != 0 ? gText_NewGameStatus_ReadDiary :
            gText_NewGameStatus_WriteDiary;
        break;
    case 1: {
        bool empty = core->save_slot_status[core->choices[1]].IsEmpty();
        if (!empty)
            text = core->save_slot_status[core->choices[1]].Data();
        else
            text = gText_NewGameStatus_NoSavedData;
        break;
    }
    case 2:
        text = gText_NewGameHelp_Controls;
        break;
    case 3:
        text = gText_NewGameHelp_ClockDisplay;
        break;
    case 4:
        text = gText_NewGameHelp_FaceDisplay;
        break;
    case 5:
        text = gText_NewGameHelp_NameDisplay;
        break;
    }
    UiStateOwner const * owner = &core->ui_state;
    SetUiWindowTextAtSpeedWithVariables(owner,
        text != nullptr ? text : gText_NewGameMenu_Blank,
        0, nullptr);
}

bool TrySaveNewGameMenuSlot(NewGameMenuCore * core)
{
    if (core->current_save != nullptr) {
        u32 slot = core->choices[1];
        u32 offset = GetSramSaveSlotOffset(&core->sram, slot);
        u32 attempts = 3;
        do {
            InterruptGuard guard(INTR_FLAG_KEYPAD);
            if (WriteGameStateSaveImage(core->current_save, &core->sram, offset) == 0) {
                FormatNewGameSaveSlotSummary(core, core->save_slot_status[slot],
                    core->current_save);
                SetUiWindowTextAtSpeedWithVariables(&core->ui_state,
                    core->save_slot_status[slot].Data(), 0, nullptr);
                core->phase = NEW_GAME_MENU_NOTICE;
                core->music_player_2.Start(0xC5);
                MarkSramSaveSlotPresent(&core->sram, slot);
                SetLastUsedSramSaveSlot(&core->sram, slot);
                return true;
            }
        } while (--attempts != 0);
    }
    SetUiWindowTextAtSpeedWithVariables(&core->ui_state,
        gText_NewGameSave_SaveFailed, 0, nullptr);
    core->phase = NEW_GAME_MENU_NOTICE;
    core->music_player_2.Start(0xC7);
    return false;
}

static inline SceneTransition * CreateLoadedMenuSaveTransition(GameStateSaveImageOwner & owner)
{
    return new NewGameLoadedSaveTransition(owner);
}

static inline void SetMenuContinuation(SceneTransitionOwner & owner, SceneTransition * next)
{
    if (next != owner.get())
        delete owner.get();
    owner.value = next;
}

bool TryLoadNewGameMenuSlot(NewGameMenuCore * core)
{
    u32 slot = core->choices[1];
    u32 offset = GetSramSaveSlotOffset(&core->sram, slot);
    u32 status = 0;
    u32 attempts = 3;
    do {
        InterruptGuard guard(INTR_FLAG_KEYPAD);
        GameStateSaveImageOwner loaded(new GameStateSaveImage(
            core->sram, offset, status));
        if (status == 0) {
            if (core->current_save != nullptr) {
                core->current_save->~GameStateSaveImage();
                if (core->current_save != nullptr)
                    new (core->current_save) GameStateSaveImage(*loaded.get());
            } else {
                SetMenuContinuation(core->continuation, CreateLoadedMenuSaveTransition(loaded));
            }
            core->music_player_2.Start(0xC5);
            SetLastUsedSramSaveSlot(&core->sram, slot);
            return true;
        }
        ::operator delete(loaded.release());
    } while (--attempts != 0);

    SetUiWindowTextAtSpeedWithVariables(&core->ui_state,
        gText_NewGameSave_LoadFailed, 0, nullptr);
    core->phase = NEW_GAME_MENU_NOTICE;
    core->music_player_2.Start(0xC7);
    return false;
}

// Shared native constructor for JP/US/EU/DE. Keep the complete body
// while the recovered C++ temporary lifetimes remain unmatched.
// Calls, vtables and external data use real relocatable symbols.
asm_unified(
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    "thumb_func_start InitializeNewGameMenuCore\n"
    "InitializeNewGameMenuCore:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, r9\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #112\n"
    "adds r7, r0, #0\n"
    "adds r4, r1, #0\n"
    "str r2, [sp, #64]\n"
    "add r1, sp, #56\n"
    "movs r0, #7\n"
    "movs r5, #0\n"
    "strb r0, [r1, #0]\n"
    "strb r5, [r1, #1]\n"
    "adds r0, r7, #0\n"
    "bl __15HardwareContextRC30HardwareSpriteBufferParameters\n"
    "ldr r0, .Lnew_game_menu_ctor_1D4\n"
    "str r0, [r7, #4]\n"
    "str r4, [r7, #8]\n"
    "ldr r1, [sp, #64]\n"
    "ldr r0, [r1, #0]\n"
    "str r5, [r1, #0]\n"
    "str r0, [r7, #12]\n"
    "add r0, sp, #12\n"
    "bl __17ObjTileCollection\n"
    "add r4, sp, #16\n"
    "adds r0, r4, #0\n"
    "bl __20ObjPaletteCollection\n"
    "adds r0, r7, #0\n"
    "adds r0, #16\n"
    "str r5, [sp, #0]\n"
    "add r2, sp, #12\n"
    "str r2, [sp, #4]\n"
    "str r4, [sp, #8]\n"
    "movs r1, #0\n"
    "movs r2, #31\n"
    "movs r3, #15\n"
    "bl __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection\n"
    "adds r0, r4, #0\n"
    "movs r1, #2\n"
    "bl _._20ObjPaletteCollection\n"
    "add r0, sp, #12\n"
    "movs r1, #2\n"
    "bl _._17ObjTileCollection\n"
    "adds r0, r7, #0\n"
    "adds r0, #20\n"
    "movs r1, #1\n"
    "bl __23HardwareMusicPlayerSlotUc\n"
    "adds r0, r7, #0\n"
    "adds r0, #24\n"
    "movs r1, #2\n"
    "bl __23HardwareMusicPlayerSlotUc\n"
    "adds r6, r7, #0\n"
    "adds r6, #28\n"
    "ldr r1, .Lnew_game_menu_ctor_1D8\n"
    "adds r0, r6, #0\n"
    "bl __22IndexedResourceArchivePCUc\n"
    "adds r4, r7, #0\n"
    "adds r4, #76\n"
    "adds r0, r4, #0\n"
    "bl InitializeObjTilePoolOwner\n"
    "adds r0, r4, #0\n"
    "movs r1, #2\n"
    "bl AllocateObjTileHandle\n"
    "str r0, [r4, #4]\n"
    "adds r4, #8\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "adds r0, r4, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r4, #4]\n"
    "movs r0, #0\n"
    "movs r1, #0\n"
    "str r0, [r7, #92]\n"
    "str r1, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "adds r0, #100\n"
    "movs r3, #128\n"
    "lsls r3, r3, #1\n"
    "adds r1, r6, #0\n"
    "movs r2, #0\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r0, r7, #0\n"
    "adds r0, #128\n"
    "str r5, [r0, #0]\n"
    "adds r0, #12\n"
    "str r5, [r0, #0]\n"
    "adds r0, #4\n"
    "bl __10SramAccess\n"
    "adds r0, r7, #0\n"
    "adds r0, #152\n"
    "movs r1, #1\n"
    "mov r3, sp\n"
    "adds r3, #20\n"
    "str r3, [sp, #108]\n"
    "movs r3, #0\n"
    "movs r2, #1\n"
    "negs r2, r2\n"
    ".Lnew_game_menu_ctor_E2:\n"
    "strb r3, [r0, #0]\n"
    "adds r0, #128\n"
    "subs r1, #1\n"
    "cmp r1, r2\n"
    "bne .Lnew_game_menu_ctor_E2\n"
    "movs r0, #204\n"
    "lsls r0, r0, #1\n"
    "adds r4, r7, r0\n"
    "movs r5, #1\n"
    "movs r1, #28\n"
    "adds r1, r1, r7\n"
    "mov sl, r1\n"
    "movs r2, #76\n"
    "adds r2, r2, r7\n"
    "mov r8, r2\n"
    "adds r3, r7, #0\n"
    "adds r3, #84\n"
    "str r3, [sp, #68]\n"
    "movs r0, #144\n"
    "adds r0, r0, r7\n"
    "mov r9, r0\n"
    "adds r1, r7, #0\n"
    "adds r1, #96\n"
    "str r1, [sp, #76]\n"
    "adds r2, r7, #0\n"
    "adds r2, #97\n"
    "str r2, [sp, #80]\n"
    "adds r3, #9\n"
    "str r3, [sp, #72]\n"
    "adds r0, r7, #0\n"
    "adds r0, #132\n"
    "str r0, [sp, #84]\n"
    "adds r1, #37\n"
    "str r1, [sp, #88]\n"
    "adds r2, #37\n"
    "str r2, [sp, #92]\n"
    "adds r3, #42\n"
    "str r3, [sp, #96]\n"
    "adds r0, #4\n"
    "str r0, [sp, #100]\n"
    "adds r1, #4\n"
    "str r1, [sp, #104]\n"
    "movs r6, #1\n"
    "negs r6, r6\n"
    ".Lnew_game_menu_ctor_13A:\n"
    "adds r0, r4, #0\n"
    "bl InitializeGameDisplayOptions\n"
    "adds r4, #4\n"
    "subs r5, #1\n"
    "cmp r5, r6\n"
    "bne .Lnew_game_menu_ctor_13A\n"
    "ldr r0, [sp, #108]\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "ldr r0, [sp, #20]\n"
    "ldr r1, [r0, #4]\n"
    "ldr r0, [r0, #0]\n"
    "str r0, [r7, #92]\n"
    "str r1, [r7, #96]\n"
    "mov r2, r8\n"
    "ldr r1, [r2, #4]\n"
    "mov r0, r8\n"
    "bl GetObjTileIndex\n"
    "ldr r3, .Lnew_game_menu_ctor_1DC\n"
    "adds r1, r3, #0\n"
    "ands r0, r1\n"
    "ldr r1, [sp, #76]\n"
    "ldrh r2, [r1, #0]\n"
    "ldr r1, .Lnew_game_menu_ctor_1E0\n"
    "ands r1, r2\n"
    "orrs r1, r0\n"
    "ldr r2, [sp, #76]\n"
    "strh r1, [r2, #0]\n"
    "ldr r3, [sp, #68]\n"
    "ldr r1, [r3, #4]\n"
    "adds r0, r3, #0\n"
    "bl GetObjPaletteBank\n"
    "lsls r0, r0, #4\n"
    "ldr r1, [sp, #80]\n"
    "ldrb r2, [r1, #0]\n"
    "movs r1, #15\n"
    "ands r1, r2\n"
    "orrs r1, r0\n"
    "ldr r2, [sp, #80]\n"
    "strb r1, [r2, #0]\n"
    "ldr r3, [sp, #72]\n"
    "ldrb r0, [r3, #0]\n"
    "movs r1, #16\n"
    "orrs r0, r1\n"
    "strb r0, [r3, #0]\n"
    "ldr r0, [r7, #92]\n"
    "ldr r1, [r7, #96]\n"
    "str r0, [r7, #120]\n"
    "str r1, [r7, #124]\n"
    "movs r4, #0\n"
    ".Lnew_game_menu_ctor_1A8:\n"
    "mov r0, r9\n"
    "bl GetSramSaveSlotMask\n"
    "movs r1, #1\n"
    "lsls r1, r4\n"
    "ands r1, r0\n"
    "negs r0, r1\n"
    "orrs r0, r1\n"
    "adds r1, r4, #1\n"
    "mov sl, r1\n"
    "cmp r0, #0\n"
    "bge .Lnew_game_menu_ctor_24A\n"
    "mov r0, r9\n"
    "adds r1, r4, #0\n"
    "bl GetSramSaveSlotOffset\n"
    "mov r8, r0\n"
    "movs r0, #0\n"
    "str r0, [sp, #60]\n"
    "movs r5, #3\n"
    "add r6, sp, #60\n"
    "b .Lnew_game_menu_ctor_204\n"
    ".Lnew_game_menu_ctor_1D4: .word __vt_15NewGameMenuCore\n"
    ".Lnew_game_menu_ctor_1D8: .word gUiHandCursorArchive\n"
    ".Lnew_game_menu_ctor_1DC: .word 0x3FF\n"
    ".Lnew_game_menu_ctor_1E0: .word 0xFFFFFC00\n"
    ".Lnew_game_menu_ctor_1E4:\n"
    "movs r0, #0\n"
    "str r0, [sp, #52]\n"
    "adds r0, r2, #0\n"
    "bl __builtin_delete\n"
    "ldr r0, [sp, #52]\n"
    "cmp r0, #0\n"
    "beq .Lnew_game_menu_ctor_1FA\n"
    "movs r1, #3\n"
    "bl _._18GameStateSaveImage\n"
    ".Lnew_game_menu_ctor_1FA:\n"
    "subs r5, #1\n"
    "movs r0, #1\n"
    "negs r0, r0\n"
    "cmp r5, r0\n"
    "beq .Lnew_game_menu_ctor_24A\n"
    ".Lnew_game_menu_ctor_204:\n"
    "ldr r0, .Lnew_game_menu_ctor_2DC\n"
    "bl __builtin_new\n"
    "mov r1, r9\n"
    "mov r2, r8\n"
    "adds r3, r6, #0\n"
    "bl __18GameStateSaveImageR10SramAccessUiRUi\n"
    "adds r2, r0, #0\n"
    "str r2, [sp, #52]\n"
    "ldr r0, [sp, #60]\n"
    "cmp r0, #0\n"
    "bne .Lnew_game_menu_ctor_1E4\n"
    "lsls r1, r4, #7\n"
    "adds r1, #152\n"
    "adds r1, r7, r1\n"
    "adds r0, r7, #0\n"
    "bl FormatNewGameSaveSlotSummary\n"
    "ldr r2, [sp, #52]\n"
    "lsls r0, r4, #2\n"
    "adds r0, r0, r7\n"
    "movs r3, #204\n"
    "lsls r3, r3, #1\n"
    "adds r0, r0, r3\n"
    "ldr r3, .Lnew_game_menu_ctor_2E0\n"
    "adds r1, r2, r3\n"
    "ldr r1, [r1, #0]\n"
    "str r1, [r0, #0]\n"
    "cmp r2, #0\n"
    "beq .Lnew_game_menu_ctor_24A\n"
    "adds r0, r2, #0\n"
    "movs r1, #3\n"
    "bl _._18GameStateSaveImage\n"
    ".Lnew_game_menu_ctor_24A:\n"
    "mov r4, sl\n"
    "cmp r4, #1\n"
    "bls .Lnew_game_menu_ctor_1A8\n"
    "mov r0, r9\n"
    "bl GetLastUsedSramSaveSlot\n"
    "adds r2, r0, #0\n"
    "ldr r0, [r7, #8]\n"
    "cmp r0, #0\n"
    "beq .Lnew_game_menu_ctor_2E4\n"
    "movs r0, #0\n"
    "ldr r1, [sp, #84]\n"
    "strb r0, [r1, #0]\n"
    "negs r0, r2\n"
    "orrs r0, r2\n"
    "lsrs r0, r0, #31\n"
    "ldr r2, [sp, #88]\n"
    "strb r0, [r2, #0]\n"
    "ldr r0, [r7, #8]\n"
    "ldr r3, .Lnew_game_menu_ctor_2E0\n"
    "adds r5, r0, r3\n"
    "movs r1, #0\n"
    "ldr r0, [r5, #0]\n"
    "lsls r0, r0, #31\n"
    "cmp r0, #0\n"
    "beq .Lnew_game_menu_ctor_280\n"
    "movs r1, #1\n"
    ".Lnew_game_menu_ctor_280:\n"
    "ldr r0, [sp, #92]\n"
    "strb r1, [r0, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #2\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    "ldrb r0, [r5, #0]\n"
    "lsrs r0, r0, #1\n"
    "movs r4, #1\n"
    "eors r0, r4\n"
    "ands r0, r4\n"
    "ldr r1, [sp, #96]\n"
    "strb r0, [r1, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #3\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    "ldrb r0, [r5, #0]\n"
    "lsrs r0, r0, #2\n"
    "eors r0, r4\n"
    "ands r0, r4\n"
    "ldr r2, [sp, #100]\n"
    "strb r0, [r2, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #4\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    "ldrb r0, [r5, #0]\n"
    "lsrs r0, r0, #3\n"
    "eors r0, r4\n"
    "ands r0, r4\n"
    "ldr r3, [sp, #104]\n"
    "strb r0, [r3, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #5\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    "b .Lnew_game_menu_ctor_36C\n"
    ".Lnew_game_menu_ctor_2DC: .word 0x34F4\n"
    ".Lnew_game_menu_ctor_2E0: .word 0x2210\n"
    ".Lnew_game_menu_ctor_2E4:\n"
    "adds r0, r7, #0\n"
    "adds r0, #128\n"
    "movs r1, #1\n"
    "str r1, [r0, #0]\n"
    "movs r5, #1\n"
    "ldr r0, [sp, #84]\n"
    "strb r1, [r0, #0]\n"
    "negs r0, r2\n"
    "orrs r0, r2\n"
    "lsrs r0, r0, #31\n"
    "ldr r1, [sp, #88]\n"
    "strb r0, [r1, #0]\n"
    "ldrb r0, [r1, #0]\n"
    "lsls r0, r0, #2\n"
    "adds r4, r0, r7\n"
    "movs r2, #204\n"
    "lsls r2, r2, #1\n"
    "adds r4, r4, r2\n"
    "movs r1, #0\n"
    "ldr r0, [r4, #0]\n"
    "lsls r0, r0, #31\n"
    "cmp r0, #0\n"
    "beq .Lnew_game_menu_ctor_314\n"
    "movs r1, #1\n"
    ".Lnew_game_menu_ctor_314:\n"
    "ldr r3, [sp, #92]\n"
    "strb r1, [r3, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #2\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    "ldrb r0, [r4, #0]\n"
    "lsrs r0, r0, #1\n"
    "eors r0, r5\n"
    "ands r0, r5\n"
    "ldr r1, [sp, #96]\n"
    "strb r0, [r1, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #3\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    "ldrb r0, [r4, #0]\n"
    "lsrs r0, r0, #2\n"
    "eors r0, r5\n"
    "ands r0, r5\n"
    "ldr r2, [sp, #100]\n"
    "strb r0, [r2, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #4\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    "ldrb r0, [r4, #0]\n"
    "lsrs r0, r0, #3\n"
    "eors r0, r5\n"
    "ands r0, r5\n"
    "ldr r3, [sp, #104]\n"
    "strb r0, [r3, #0]\n"
    "ldr r2, [r7, #92]\n"
    "ldr r3, [r7, #96]\n"
    "adds r0, r7, #0\n"
    "movs r1, #5\n"
    "bl SubmitNewGameMenuChoiceSprite\n"
    ".Lnew_game_menu_ctor_36C:\n"
    "ldr r0, [sp, #64]\n"
    "ldr r1, [r0, #0]\n"
    "cmp r1, #0\n"
    "beq .Lnew_game_menu_ctor_380\n"
    "ldr r0, [r1, #0]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lnew_game_menu_ctor_380:\n"
    "adds r0, r7, #0\n"
    "add sp, #112\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov r9, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
);

asm_unified(
    ".text\n"
    ".thumb\n"
    "thumb_func_start RunNewGameMenuCore\n"
    "RunNewGameMenuCore: @ 0x08004570\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x5c\n"
    "    str r0, [sp, #0x58]\n"
    "    adds r6, r1, #0\n"
    "    adds r0, r6, #0\n"
    "    bl EnableHardwareForcedBlank\n"
    "    adds r0, r6, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    adds r5, r0, #0\n"
    "    add r0, sp, #0xc\n"
    "    movs r2, #((DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON) >> 5)\n"
    "    lsls r2, r2, #5\n"
    "    adds r1, r2, #0\n"
    "    strh r1, [r0]\n"
    "    movs r4, #0\n"
    "    strh r1, [r5]\n"
    "    ldr r0, .L080046A4 @ =gUiSharedPalette\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #(BG_PLTT >> 19)\n"
    "    lsls r1, r1, #0x13\n"
    "    ldr r2, .L080046A8 @ =gUiSharedPaletteByteCount\n"
    "    ldr r2, [r2]\n"
    "    bl CopyHardwareDma3\n"
    "    add r1, sp, #0xc\n"
    "    ldr r2, .L080046AC @ =(BG_PRIO_0 | (3 << BF_BG_GFX_BASE_OFFSET) | BGCNT_MOSAIC | (30 << BF_BG_MAP_BASE_OFFSET) | BG_SIZE_256x256)\n"
    "    adds r0, r2, #0\n"
    "    strh r0, [r1]\n"
    "    strh r0, [r5, #0xe]\n"
    "    ldr r0, .L080046B0 @ =gUiSharedTiles\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .L080046B4 @ =(VRAM + 3 * BG_CHAR_SIZE)\n"
    "    ldr r2, .L080046B8 @ =gUiSharedTileByteCount\n"
    "    ldr r2, [r2]\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r0, .L080046BC @ =(VRAM + 30 * BG_SCREEN_SIZE)\n"
    "    movs r1, #0x14\n"
    "    str r1, [sp]\n"
    "    str r4, [sp, #4]\n"
    "    str r4, [sp, #8]\n"
    "    movs r1, #0\n"
    "    movs r2, #0\n"
    "    movs r3, #0x1e\n"
    "    bl DrawUiTextWindowBorder\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #((BG_PRIO_0 | BGCNT_MOSAIC | (29 << BF_BG_MAP_BASE_OFFSET) | BG_SIZE_256x256) >> 5)\n"
    "    lsls r2, r2, #5\n"
    "    adds r0, r2, #0\n"
    "    strh r0, [r1]\n"
    "    strh r0, [r5, #0xc]\n"
    "    adds r0, r6, #0\n"
    "    bl RenderNewGameMenuLabelTiles\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x10\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x2c\n"
    "    bl ClearUiStateLowFlags\n"
    "    adds r0, r4, #0\n"
    "    bl OpenUiWindowImmediately\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuUi\n"
    "    ldrh r0, [r5, #8]\n"
    "    movs r1, #BGCNT_MOSAIC\n"
    "    orrs r0, r1\n"
    "    strh r0, [r5, #8]\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    "    add r0, sp, #0x10\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x1c\n"
    "    movs r2, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    ldr r4, [sp, #0x18]\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x4c\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #5\n"
    "    ldr r0, .L080046C0 @ =OBJ_VRAM0\n"
    "    adds r1, r1, r0\n"
    "    adds r0, r4, #0\n"
#if UI_HAND_CURSOR_TILE_BYTES <= 255
    "    movs r2, #" STRINGIFY(UI_HAND_CURSOR_TILE_BYTES) "\n"
#else
    "    ldr r2, .Lmenu_cursor_tile_bytes\n"
#endif
    "    bl CopyHardwareDma3\n"
    "    ldr r4, [sp, #0x20]\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x54\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #5\n"
    "    ldr r2, .L080046C4 @ =OBJ_PLTT\n"
    "    adds r1, r1, r2\n"
    "    adds r0, r4, #0\n"
    "    movs r2, #PLTT_SIZE_4BPP\n"
    "    bl CopyHardwareDma3\n"
    "    movs r4, #0\n"
    ".L08004656:\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    adds r4, #1\n"
    "    cmp r4, #5\n"
    "    bls .L08004656\n"
    "    adds r0, r6, #0\n"
    "    bl RunNewGameMenuOpeningBlend\n"
    "    movs r0, #0x8c\n"
    "    adds r0, r0, r6\n"
    "    mov sl, r0\n"
    ".L08004674:\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateHardwareFrame\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateHardwareInput\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuUi\n"
    "    adds r0, r6, #0\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    adds r7, r0, #0\n"
    "    mov r5, sl\n"
    "    ldr r0, [r5]\n"
    "    cmp r0, #1\n"
    "    bne .L08004698\n"
    "    b .L08004A9E\n"
    ".L08004698:\n"
    "    cmp r0, #1\n"
    "    bgt .L080046C8\n"
    "    cmp r0, #0\n"
    "    beq .L080046D6\n"
    "    b .L08004674\n"
    "    .align 2, 0\n"
    ".L080046A4: .word gUiSharedPalette\n"
    ".L080046A8: .word gUiSharedPaletteByteCount\n"
    ".L080046AC: .word (BG_PRIO_0 | (3 << BF_BG_GFX_BASE_OFFSET) | BGCNT_MOSAIC | (30 << BF_BG_MAP_BASE_OFFSET) | BG_SIZE_256x256)\n"
    ".L080046B0: .word gUiSharedTiles\n"
    ".L080046B4: .word (VRAM + 3 * BG_CHAR_SIZE)\n"
    ".L080046B8: .word gUiSharedTileByteCount\n"
    ".L080046BC: .word (VRAM + 30 * BG_SCREEN_SIZE)\n"
    ".L080046C0: .word OBJ_VRAM0\n"
    ".L080046C4: .word OBJ_PLTT\n"
#if UI_HAND_CURSOR_TILE_BYTES > 255
    ".Lmenu_cursor_tile_bytes: .word " STRINGIFY(UI_HAND_CURSOR_TILE_BYTES) "\n"
#endif
    ".L080046C8:\n"
    "    cmp r0, #2\n"
    "    bne .L080046CE\n"
    "    b .L08004AC4\n"
    ".L080046CE:\n"
    "    cmp r0, #3\n"
    "    bne .L080046D4\n"
    "    b .L08004B1A\n"
    ".L080046D4:\n"
    "    b .L08004674\n"
    ".L080046D6:\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x64\n"
    "    adds r0, r4, #0\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .L0800474A\n"
    "    ldr r1, [r6, #0x64]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r6, #0x68]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x30\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    add r1, sp, #0x30\n"
    "    adds r0, r1, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    ldr r1, [sp, #0x30]\n"
    "    ldrb r0, [r1]\n"
    "    adds r5, r6, #0\n"
    "    adds r5, #0x78\n"
    "    strb r0, [r5]\n"
    "    ldrh r1, [r1, #2]\n"
    "    lsls r1, r1, #0x17\n"
    "    adds r3, r6, #0\n"
    "    adds r3, #0x7a\n"
    "    lsrs r1, r1, #0x17\n"
    "    ldrh r2, [r3]\n"
    "    ldr r0, .L0800479C @ =0xFFFFFE00\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r3]\n"
    "    adds r4, #0x1c\n"
    "    ldr r1, [r4]\n"
    "    ldr r2, [r6, #0x78]\n"
    "    ldr r3, [r6, #0x7c]\n"
    "    adds r0, r6, #0\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldr r1, [r4]\n"
    "    ldr r0, [r6, #8]\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #0x5c\n"
    "    cmp r0, #0\n"
    "    beq .L08004740\n"
    "    adds r2, r5, #0\n"
    ".L08004740:\n"
    "    ldr r3, [r2, #4]\n"
    "    ldr r2, [r2]\n"
    "    adds r0, r6, #0\n"
    "    bl SubmitNewGameMenuCursorSprite\n"
    ".L0800474A:\n"
    "    movs r1, #2\n"
    "    mov sb, r1\n"
    "    adds r0, r7, #0\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r5, r0, #0x18\n"
    "    cmp r5, #0\n"
    "    beq .L080047AE\n"
    "    ldr r0, [r6, #8]\n"
    "    cmp r0, #0\n"
    "    beq .L080047A0\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r0, [r4]\n"
    "    cmp r0, #1\n"
    "    beq .L0800476C\n"
    "    b .L08004B36\n"
    ".L0800476C:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x18\n"
    "    movs r1, #0xc6\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0\n"
    "    str r0, [r4]\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #1\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldr r2, [r6, #0x78]\n"
    "    ldr r3, [r6, #0x7c]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    b .L08004674\n"
    "    .align 2, 0\n"
    ".L0800479C: .word 0xFFFFFE00\n"
    ".L080047A0:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x18\n"
    "    movs r1, #0xc6\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    add r4, sp, #0x50\n"
    "    b .L08004AF2\n"
    ".L080047AE:\n"
    "    movs r2, #1\n"
    "    mov r8, r2\n"
    "    movs r1, #1\n"
    "    adds r0, r7, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .L080048A0\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x80\n"
    "    ldr r7, [r0]\n"
    "    cmp r7, #0\n"
    "    bne .L080047F2\n"
    "    str r1, [r0]\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #0\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldr r2, [r6, #0x78]\n"
    "    ldr r3, [r6, #0x7c]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #1\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x18\n"
    "    movs r1, #0xc5\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .L08004674\n"
    ".L080047F2:\n"
    "    cmp r7, #1\n"
    "    beq .L080047F8\n"
    "    b .L08004674\n"
    ".L080047F8:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x85\n"
    "    ldrb r1, [r0]\n"
    "    subs r0, #1\n"
    "    ldrb r4, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .L08004864\n"
    "    lsls r0, r1, #7\n"
    "    adds r0, r0, r6\n"
    "    adds r0, #0x98\n"
    "    movs r1, #0\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .L08004816\n"
    "    movs r1, #1\n"
    ".L08004816:\n"
    "    cmp r1, r8\n"
    "    beq .L08004840\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x10\n"
    "    ldr r1, .L08004834 @ =gText_NewGameSave_LoadPrompt\n"
    "    ldr r2, .L08004838\n"
    "    ldr r3, .L0800483C\n"
    "    str r5, [sp]\n"
    "    str r5, [sp, #4]\n"
    "    str r5, [sp, #8]\n"
    "    bl SetUiWindowPromptChoices\n"
    "    mov r0, sb\n"
    "    b .L08004B30\n"
    "    .align 2, 0\n"
    ".L08004834: .word gText_NewGameSave_LoadPrompt\n"
#if defined(REGION_JP)
    ".L08004838: .word gText_NewGameMenu_Yes_2\n"
    ".L0800483C: .word gText_NewGameMenu_No_2\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".L08004838: .word gText_NewGameMenu_Yes\n"
    ".L0800483C: .word gText_NewGameMenu_No\n"
#endif
    ".L08004840:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x10\n"
    "    ldr r1, .L08004860 @ =gText_NewGameStatus_NoSavedData\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    bl SetUiWindowTextAtSpeedWithVariables\n"
    "    movs r0, #3\n"
    "    mov r2, sl\n"
    "    str r0, [r2]\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x18\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .L08004674\n"
    "    .align 2, 0\n"
    ".L08004860: .word gText_NewGameStatus_NoSavedData\n"
    ".L08004864:\n"
    "    lsls r0, r1, #7\n"
    "    adds r0, r0, r6\n"
    "    adds r0, #0x98\n"
    "    movs r1, #0\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .L08004874\n"
    "    movs r1, #1\n"
    ".L08004874:\n"
    "    cmp r1, r8\n"
    "    bne .L0800487A\n"
    "    b .L08004ABC\n"
    ".L0800487A:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x10\n"
    "    ldr r1, .L08004894 @ =gText_NewGameSave_OverwritePrompt\n"
    "    ldr r2, .L08004898\n"
    "    ldr r3, .L0800489C\n"
    "    str r4, [sp]\n"
    "    str r4, [sp, #4]\n"
    "    str r4, [sp, #8]\n"
    "    bl SetUiWindowPromptChoices\n"
    "    mov r0, sl\n"
    "    str r7, [r0]\n"
    "    b .L08004674\n"
    "    .align 2, 0\n"
    ".L08004894: .word gText_NewGameSave_OverwritePrompt\n"
#if defined(REGION_JP)
    ".L08004898: .word gText_NewGameMenu_Yes_2\n"
    ".L0800489C: .word gText_NewGameMenu_No_2\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".L08004898: .word gText_NewGameMenu_Yes\n"
    ".L0800489C: .word gText_NewGameMenu_No\n"
#endif
    ".L080048A0:\n"
    "    adds r0, r7, #0\n"
    "    lsls r1, r0, #(31 - KEY_INDEX_RIGHT)\n"
    "    lsls r0, r0, #(31 - KEY_INDEX_LEFT)\n"
    "    lsrs r1, r1, #0x1f\n"
    "    lsrs r0, r0, #0x1f\n"
    "    cmp r1, r0\n"
    "    bne .L080048B0\n"
    "    b .L08004A16\n"
    ".L080048B0:\n"
    "    adds r2, r6, #0\n"
    "    adds r2, #0x80\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x84\n"
    "    ldr r0, [r2]\n"
    "    adds r1, r1, r0\n"
    "    ldrb r4, [r1]\n"
    "    mov r0, r8\n"
    "    eors r4, r0\n"
    "    strb r4, [r1]\n"
    "    ldr r0, [r6, #8]\n"
    "    adds r5, r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .L08004980\n"
    "    ldr r0, [r5]\n"
    "    cmp r0, #5\n"
    "    bls .L080048D4\n"
    "    b .L08004A08\n"
    ".L080048D4:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .L080048E0 @ =.L080048E4\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".L080048E0: .word .L080048E4\n"
    ".L080048E4: @ jump table\n"
    "    .word .L080048FC @ case 0\n"
    "    .word .L080048FC @ case 1\n"
    "    .word .L08004904 @ case 2\n"
    "    .word .L08004924 @ case 3\n"
    "    .word .L08004940 @ case 4\n"
    "    .word .L0800495C @ case 5\n"
    ".L080048FC:\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    "    b .L08004A08\n"
    ".L08004904:\n"
    "    ldr r3, [r6, #8]\n"
    "    rsbs r1, r4, #0\n"
    "    orrs r1, r4\n"
    "    ldr r2, .L08004920 @ =0x00002210\n"
    "    adds r3, r3, r2\n"
    "    lsrs r1, r1, #0x1f\n"
    "    ldrb r2, [r3]\n"
    "    movs r0, #2\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strb r0, [r3]\n"
    "    b .L08004A08\n"
    "    .align 2, 0\n"
    ".L08004920: .word 0x00002210\n"
    ".L08004924:\n"
    "    ldr r2, [r6, #8]\n"
    "    movs r3, #1\n"
    "    cmp r4, #0\n"
    "    beq .L0800492E\n"
    "    movs r3, #0\n"
    ".L0800492E:\n"
    "    ldr r0, .L0800493C @ =0x00002210\n"
    "    adds r2, r2, r0\n"
    "    lsls r3, r3, #1\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #3\n"
    "    rsbs r0, r0, #0\n"
    "    b .L08004972\n"
    "    .align 2, 0\n"
    ".L0800493C: .word 0x00002210\n"
    ".L08004940:\n"
    "    ldr r2, [r6, #8]\n"
    "    movs r3, #1\n"
    "    cmp r4, #0\n"
    "    beq .L0800494A\n"
    "    movs r3, #0\n"
    ".L0800494A:\n"
    "    ldr r1, .L08004958 @ =0x00002210\n"
    "    adds r2, r2, r1\n"
    "    lsls r3, r3, #2\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #5\n"
    "    rsbs r0, r0, #0\n"
    "    b .L08004972\n"
    "    .align 2, 0\n"
    ".L08004958: .word 0x00002210\n"
    ".L0800495C:\n"
    "    ldr r2, [r6, #8]\n"
    "    movs r3, #1\n"
    "    cmp r4, #0\n"
    "    beq .L08004966\n"
    "    movs r3, #0\n"
    ".L08004966:\n"
    "    ldr r0, .L0800497C @ =0x00002210\n"
    "    adds r2, r2, r0\n"
    "    lsls r3, r3, #3\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #9\n"
    "    rsbs r0, r0, #0\n"
    ".L08004972:\n"
    "    ands r0, r1\n"
    "    orrs r0, r3\n"
    "    strb r0, [r2]\n"
    "    b .L08004A08\n"
    "    .align 2, 0\n"
    ".L0800497C: .word 0x00002210\n"
    ".L08004980:\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x85\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r0, r6\n"
    "    movs r1, #0xcc\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r4, r1\n"
    "    movs r1, #0\n"
    "    ldr r0, [r4]\n"
    "    lsls r0, r0, #0x1f\n"
    "    cmp r0, #0\n"
    "    beq .L080049A2\n"
    "    movs r1, #1\n"
    ".L080049A2:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x86\n"
    "    strb r1, [r0]\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #2\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldrb r0, [r4]\n"
    "    lsrs r0, r0, #1\n"
    "    mov r2, r8\n"
    "    eors r0, r2\n"
    "    ands r0, r2\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x87\n"
    "    strb r0, [r1]\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #3\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldrb r0, [r4]\n"
    "    lsrs r0, r0, #2\n"
    "    mov r1, r8\n"
    "    eors r0, r1\n"
    "    ands r0, r1\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x88\n"
    "    strb r0, [r1]\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #4\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldrb r0, [r4]\n"
    "    lsrs r0, r0, #3\n"
    "    mov r2, r8\n"
    "    eors r0, r2\n"
    "    ands r0, r2\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x89\n"
    "    strb r0, [r1]\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    movs r1, #5\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    ".L08004A08:\n"
    "    ldr r1, [r5]\n"
    "    ldr r2, [r6, #0x78]\n"
    "    ldr r3, [r6, #0x7c]\n"
    "    adds r0, r6, #0\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    b .L08004A92\n"
    ".L08004A16:\n"
    "    ldr r0, [r6, #8]\n"
    "    cmp r0, #0\n"
    "    bne .L08004A1E\n"
    "    b .L08004674\n"
    ".L08004A1E:\n"
    "    lsls r1, r7, #(31 - KEY_INDEX_DOWN)\n"
    "    lsls r0, r7, #(31 - KEY_INDEX_UP)\n"
    "    lsrs r1, r1, #0x1f\n"
    "    lsrs r0, r0, #0x1f\n"
    "    cmp r1, r0\n"
    "    bne .L08004A2C\n"
    "    b .L08004674\n"
    ".L08004A2C:\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x80\n"
    "    ldr r4, [r1]\n"
    "    movs r0, #DPAD_DOWN\n"
    "    ands r0, r7\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    adds r5, r1, #0\n"
    "    cmp r0, #0\n"
    "    beq .L08004A52\n"
    "    cmp r4, #0\n"
    "    bne .L08004A48\n"
    "    mov r0, sb\n"
    "    b .L08004A66\n"
    ".L08004A48:\n"
    "    movs r0, #0\n"
    "    cmp r4, #5\n"
    "    beq .L08004A66\n"
    "    adds r0, r4, #1\n"
    "    b .L08004A66\n"
    ".L08004A52:\n"
    "    cmp r4, #2\n"
    "    beq .L08004A66\n"
    "    cmp r4, #1\n"
    "    bne .L08004A5E\n"
    "    movs r0, #5\n"
    "    b .L08004A66\n"
    ".L08004A5E:\n"
    "    movs r0, #5\n"
    "    cmp r4, #0\n"
    "    beq .L08004A66\n"
    "    subs r0, r4, #1\n"
    ".L08004A66:\n"
    "    str r0, [r5]\n"
    "    ldr r2, [r6, #0x5c]\n"
    "    ldr r3, [r6, #0x60]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldr r1, [r5]\n"
    "    ldr r2, [r6, #0x78]\n"
    "    ldr r3, [r6, #0x7c]\n"
    "    adds r0, r6, #0\n"
    "    bl SubmitNewGameMenuChoiceSprite\n"
    "    ldr r1, [r5]\n"
    "    ldr r2, [r6, #0x78]\n"
    "    ldr r3, [r6, #0x7c]\n"
    "    adds r0, r6, #0\n"
    "    bl SubmitNewGameMenuCursorSprite\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    ".L08004A92:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x18\n"
    "    movs r1, #0xcb\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .L08004674\n"
    ".L08004A9E:\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl GetState__C12UiStateOwner\n"
    "    cmp r0, #3\n"
    "    beq .L08004AB2\n"
    "    cmp r0, #6\n"
    "    bne .L08004AB2\n"
    "    b .L08004674\n"
    ".L08004AB2:\n"
    "    adds r0, r4, #0\n"
    "    bl GetChoiceResult__C12UiStateOwner\n"
    "    cmp r0, #1\n"
    "    bne .L08004B04\n"
    ".L08004ABC:\n"
    "    adds r0, r6, #0\n"
    "    bl TrySaveNewGameMenuSlot\n"
    "    b .L08004674\n"
    ".L08004AC4:\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl GetState__C12UiStateOwner\n"
    "    cmp r0, #3\n"
    "    beq .L08004AD8\n"
    "    cmp r0, #6\n"
    "    bne .L08004AD8\n"
    "    b .L08004674\n"
    ".L08004AD8:\n"
    "    adds r0, r4, #0\n"
    "    bl GetChoiceResult__C12UiStateOwner\n"
    "    cmp r0, #1\n"
    "    bne .L08004B04\n"
    "    adds r0, r6, #0\n"
    "    bl TryLoadNewGameMenuSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .L08004AF0\n"
    "    b .L08004674\n"
    ".L08004AF0:\n"
    "    add r4, sp, #0x54\n"
    ".L08004AF2:\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0\n"
    "    bl __23HardwareMusicPlayerSlotUc\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl FadeOut__23HardwareMusicPlayerSlotUs\n"
    "    b .L08004B36\n"
    ".L08004B04:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x18\n"
    "    movs r1, #0xc5\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    "    movs r0, #0\n"
    "    str r0, [r5]\n"
    "    b .L08004674\n"
    ".L08004B1A:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x10\n"
    "    bl GetState__C12UiStateOwner\n"
    "    cmp r0, #5\n"
    "    bne .L08004B28\n"
    "    b .L08004674\n"
    ".L08004B28:\n"
    "    adds r0, r6, #0\n"
    "    bl UpdateNewGameMenuStatusText\n"
    "    movs r0, #0\n"
    ".L08004B30:\n"
    "    mov r1, sl\n"
    "    str r0, [r1]\n"
    "    b .L08004674\n"
    ".L08004B36:\n"
    "    adds r0, r6, #0\n"
    "    bl RunNewGameMenuClosingBlend\n"
    "    ldr r1, [r6, #0xc]\n"
    "    movs r0, #0\n"
    "    str r0, [r6, #0xc]\n"
    "    ldr r2, [sp, #0x58]\n"
    "    str r1, [r2]\n"
    "    ldr r0, [sp, #0x58]\n"
    "    add sp, #0x5c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
);

NewGameMenuScene::NewGameMenuScene()
{
    SceneTransition * continuation = new MenuIntroTransition;
    core = InitializeNewGameMenuCore(
        static_cast<NewGameMenuCore *>(::operator new(sizeof(NewGameMenuCore))),
        nullptr, continuation);
}

// Move out of the native input slot before constructing the menu core.
static inline SceneTransition * TakeMenuContinuation(SceneTransition *& source)
{
    SceneTransition * value = source;
    source = nullptr;
    return value;
}

NewGameMenuScene::NewGameMenuScene(GameStateSaveImage * save, SceneTransition *& continuation)
{
    SceneTransition * next = TakeMenuContinuation(continuation);
    core = InitializeNewGameMenuCore(
        static_cast<NewGameMenuCore *>(::operator new(sizeof(NewGameMenuCore))),
        save, next);
    delete continuation;
}

NewGameMenuScene::~NewGameMenuScene()
{
    delete core;
}

SceneTransitionOwner NewGameMenuScene::Run()
{
    return RunNewGameMenuCore(core);
}
