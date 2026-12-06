#include "prelude.h"
#include "staff_credits.hh"
#include "compression.hh"
#include <new>
#include "ui_text_commands.hh"
#include "hardware_dma_queue.hh"
#include "hardware_blend_owner.hh"

// This is intentionally not ordinary C++: fomt-text lowers the selected
// regional credit rows into aligned text fields and their shared-pointer row
// table before agbcp compiles this owner.
FOMT_STAFF_CREDITS();


StaffCreditsCore::StaffCreditsCore()
    : HardwareContext(HardwareInputRepeatParameters(30, 1)),
      music_player_0(0), music_player_1(1)
{
    text_buffer.Clear();
#if defined(REGION_JP)
    picture_scroll_y = static_cast<u16>(-96);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    picture_scroll_y = 256;
#endif
    text_scroll_y = 0;
    previous_text_row_y = 0;
    text_row_index = 0;
    phase_counter = 0;
    picture_scroll_q16 = 0;
    has_more_credit_rows = true;
    phase = 0;
    lines = gStaffCreditsLines;
}

extern "C" void LoadStaffCreditsBackground(StaffCreditsCore *);
extern "C" void ClearStaffCreditsText(StaffCreditsCore *);
extern "C" void DrawStaffCreditsText(StaffCreditsCore *);

SceneTransitionOwner StaffCreditsCore::Run()
{
    EnableHardwareForcedBlank(this);
    WriteHardwareDisplayRegister(*GetHardwareDisplayState(reinterpret_cast<void * const *>(this)),
        &HardwareDisplayState::blend_control, BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(
        GetHardwareDisplayState(reinterpret_cast<void * const *>(this))));
    LoadStaffCreditsBackground(this);
    ClearStaffCreditsText(this);
    music_player_0.Start(AUDIO_BGM_CREDITS);
    {
        HardwareBlendObject & fade = *blend.object;
        i16 step = 0x889;
        fade.blend.Begin(step, 1, 0);
    }
    GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
    i32 finished = 0;
    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(reinterpret_cast<void * const *>(this));
        switch (phase) {
        case 0:
            text_scroll_y = 0;
            previous_text_row_y = 0;
            phase_counter = text_scroll_y * 0x10000;
            phase = 1;
            break;
        case 1:
            if (!blend.IsQueued())
                phase = 2;
            break;
        case 2:
            previous_text_row_y = text_scroll_y & 0xFFF0;
            phase_counter += 0x8000;
            text_scroll_y = phase_counter >> 16;
            if (previous_text_row_y != (text_scroll_y & 0xFFF0))
                DrawStaffCreditsText(this);
#if defined(REGION_JP)
            if (text_row_index > 127) {
                picture_scroll_q16 = static_cast<u32>(picture_scroll_y) << 16;
                phase = 3;
            }
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            if (text_row_index > 138) {
                picture_scroll_q16 = static_cast<u32>(picture_scroll_y) << 16;
                {
                    HardwareBlendObject & fade = *blend.object;
                    i16 step = 0x889;
                    fade.blend.End(step, 1, 0);
                }
                GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
                phase = 7;
            }
            break;
        case 7:
            if (!blend.IsQueued()) {
                phase = 8;
                DrawStaffCreditsText(this);
                WriteHardwareDisplayRegister(
                    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->control.dispcnt,
                    DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_1D_MAP);
                {
                    HardwareBlendObject & fade = *blend.object;
                    i16 step = 0x889;
                    fade.blend.Begin(step, 1, 0);
                }
                GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
            }
            break;
        case 8:
            if (!blend.IsQueued())
                phase = 3;
#endif
            break;
        case 3:
            previous_text_row_y = text_scroll_y & 0xFFF0;
            phase_counter += 0x8000;
            text_scroll_y = phase_counter >> 16;
            if (previous_text_row_y != (text_scroll_y & 0xFFF0))
                DrawStaffCreditsText(this);
            picture_scroll_q16 += 0x8000;
            picture_scroll_y = picture_scroll_q16 >> 16;
#if defined(REGION_JP)
            if (picture_scroll_y == 0) {
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            if (picture_scroll_y == 512) {
#endif
                phase_counter = 300;
                phase = 4;
            }
            break;
        case 4:
            if (--phase_counter < 0)
                phase = 5;
            break;
        case 5:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = 0x889;
                fade.blend.End(step, 1, 0);
            }
            GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
            phase = 6;
            break;
        case 6:
            if (!blend.IsQueued())
                finished = 1;
            break;
        }
        WriteHardwareDisplayRegister(
            GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->background_scroll[1][1],
            text_scroll_y);
        WriteHardwareDisplayRegister(
            GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->background_scroll[2][1],
            picture_scroll_y);
    } while (finished != 1);
    return SceneTransitionOwner();
}

extern "C" {
extern u8 const gSharedSceneBackgroundTiles[];
extern u8 const gSharedSceneBackgroundPalette[];
extern u8 const gSharedSceneBackgroundLayer0Tilemap[];
extern u8 const gSharedSceneBackgroundLayer1Tilemap[];
}

enum
{
    CREDITS_TEXT_COLUMNS = 28,
    CREDITS_TEXT_LINES = 16,
    CREDITS_TEXT_TILE_BASE = (2 << 12) | 96,
};

extern "C" void LoadStaffCreditsBackground(StaffCreditsCore * core)
{
    void * const * const state_slot = reinterpret_cast<void * const *>(core);
    // Keep the display halfword beside the screen map in the work buffer.
    struct
    {
        u16 display_value;
        u16 tilemap[32][32] ALIGN(4);
    } work;
    u16 *destination;
    u16 *display_value;
    u16 tile;
    u16 black;

#define RESET_CREDITS_SCROLL(layer, axis)                                                  \
    do                                                                             \
    {                                                                              \
        u16 *offset =                                                              \
            &GetHardwareDisplayState(state_slot)->background_scroll[layer][axis]; \
        u16 *value = &work.display_value;                                          \
        *value = 0;                                                                \
        *offset = *value;                                                          \
    } while (0)

    RESET_CREDITS_SCROLL(1, 0);
    RESET_CREDITS_SCROLL(1, 1);
    RESET_CREDITS_SCROLL(2, 0);
    RESET_CREDITS_SCROLL(2, 1);
    RESET_CREDITS_SCROLL(3, 0);
    RESET_CREDITS_SCROLL(3, 1);

#undef RESET_CREDITS_SCROLL

    FillHardwareDma3(0, reinterpret_cast<void *>(BG_CHAR_ADDR(1) + BG_CHAR_SIZE - TILE_SIZE_4BPP), TILE_SIZE_4BPP);
#if defined(REGION_JP)
    FillHardwareDma3(~0u, reinterpret_cast<void *>(BG_SCREEN_ADDR(29)), BG_SCREEN_SIZE);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    FillHardwareDma3(0, reinterpret_cast<void *>(BG_CHAR_ADDR(3) + BG_CHAR_SIZE - TILE_SIZE_4BPP), TILE_SIZE_4BPP);
    FillHardwareDma3(~0u, reinterpret_cast<void *>(BG_SCREEN_ADDR(25)), BG_SCREEN_SIZE);
#endif
    FillHardwareDma3(~0u, reinterpret_cast<void *>(BG_SCREEN_ADDR(30)), BG_SCREEN_SIZE);

    destination = &GetHardwareDisplayState(state_slot)->control.dispcnt;
    {
        u16 *value = &work.display_value;
#if defined(REGION_JP)
        *value = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        *value = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON;
#endif
        black = RGB(0, 0, 0);
        *destination = *value;
    }
    destination = &GetHardwareDisplayState(state_slot)->background_control[2];
    display_value = &work.display_value;
#if defined(REGION_JP)
    *display_value = BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    *display_value = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(25) | BGCNT_SIZE(2);
#endif
    *destination = *display_value;

    destination = &GetHardwareDisplayState(state_slot)->background_control[1];
    display_value = &work.display_value;
    *display_value = BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30);
    *destination = *display_value;

#if defined(REGION_JP)
    Unpack(gSharedSceneBackgroundTiles, reinterpret_cast<void *>(BG_CHAR_ADDR(0)));
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    Unpack(gSharedSceneBackgroundTiles, reinterpret_cast<void *>(BG_CHAR_ADDR(2)));
#endif
    CopyHardwareDma3(gSharedSceneBackgroundPalette, reinterpret_cast<void *>(BG_PLTT), PLTT_SIZE_4BPP);
#if defined(REGION_JP)
    Unpack(gSharedSceneBackgroundLayer1Tilemap, reinterpret_cast<void *>(BG_SCREEN_ADDR(29)));
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    Unpack(gSharedSceneBackgroundLayer0Tilemap, reinterpret_cast<void *>(BG_SCREEN_ADDR(25)));
#endif
    *reinterpret_cast<volatile u16 *>(BG_PLTT) = black;
    reinterpret_cast<volatile u16 *>(BG_PLTT)[2 * PLTT_SIZE_4BPP / sizeof(u16) + 1] = RGB(30, 30, 30);
    reinterpret_cast<volatile u16 *>(BG_PLTT)[2 * PLTT_SIZE_4BPP / sizeof(u16) + 2] = RGB(15, 15, 15);

    FillHardwareDma3(~0u, work.tilemap, sizeof(work.tilemap));
    tile = CREDITS_TEXT_TILE_BASE;
    for (i32 row = 0; row < CREDITS_TEXT_LINES; ++row)
    {
        for (i32 column = 0; column < CREDITS_TEXT_COLUMNS; ++column)
        {
            work.tilemap[2 * row][column + 1] = tile + column;
            work.tilemap[2 * row + 1][column + 1] = tile + CREDITS_TEXT_COLUMNS + column;
        }
        tile += 2 * CREDITS_TEXT_COLUMNS;
    }
    CopyHardwareDma3(work.tilemap, reinterpret_cast<void *>(BG_SCREEN_ADDR(30)), sizeof(work.tilemap));
}

extern "C" void ClearStaffCreditsText(StaffCreditsCore * core)
{
    typedef NewGameTextTileBuffer<28> TextBuffer;
    typedef u32 TextTileRow[TextBuffer::TileCount * (TILE_SIZE_4BPP / sizeof(u32))];
    FillHardwareDma3(0, reinterpret_cast<void *>(BG_CHAR_ADDR(0) + 96 * TILE_SIZE_4BPP),
        2 * sizeof(TextTileRow));
    TextTileRow * rows = reinterpret_cast<TextTileRow *>(
        BG_CHAR_ADDR(0) + 208 * TILE_SIZE_4BPP);
    for (i32 row = 0; row < 9; ++row) {
        core->text_buffer.Clear();
        CopyHardwareDma3(core->text_buffer.TileData(), rows[row], sizeof(rows[row]));
    }
}

extern "C" void DrawStaffCreditsText(StaffCreditsCore * core)
{
    u32 tile_row = (core->text_row_index + 11) & 15;
    u8 centered[33];
    core->text_buffer.Clear();
    if (core->has_more_credit_rows) {
        if (core->lines[core->text_row_index]) {
            for (i32 i = 0; i < 31; ++i)
                centered[i] = ' ';
            centered[32] = 0;
            i32 length = 0;
            while (core->lines[core->text_row_index][length])
                ++length;
            if (length > 0) {
                i32 start = (28 - length) >> 1;
                for (i32 i = 0; i < length; ++i)
                    centered[start + i] = core->lines[core->text_row_index][i];
            }
            core->text_buffer.DrawStringExt(0, 0, reinterpret_cast<char const *>(centered), 0, 1);
        } else {
            core->has_more_credit_rows = false;
        }
    }
    ++core->text_row_index;
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(core)),
        core->text_buffer.TileData(),
        reinterpret_cast<void *>(VRAM + 0xC00 + tile_row * sizeof(core->text_buffer.tiles)),
        sizeof(core->text_buffer.tiles));
}



StaffCreditsScene::StaffCreditsScene(SceneTransitionOwner next)
    : core(new StaffCreditsCore), continuation(next)
{
}

StaffCreditsScene::~StaffCreditsScene()
{
}

SceneTransitionOwner StaffCreditsScene::Run()
{
    core->Run();
    return continuation;
}
