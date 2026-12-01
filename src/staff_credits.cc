#include "prelude.h"
#include "staff_credits.hh"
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

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
#if defined(REGION_JP)
    "    .align 2, 0\n"
    "\n"
    "\t.global LoadStaffCreditsBackground\n"
    "\t.thumb_func\n"
    "LoadStaffCreditsBackground: @ 0x080773A8\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tldr r4, .Ljp_08077504\n"
    "\tadd sp, r4\n"
    "\tadds r5, r0, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tmovs r4, #0\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x14]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x16]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x18]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x1a]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x1c]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x1e]\n"
    "\tldr r1, .Ljp_08077508\n"
    "\tmovs r0, #0\n"
    "\tmovs r2, #0x20\n"
    "\tbl FillHardwareDma3\n"
    "\tmovs r6, #1\n"
    "\trsbs r6, r6, #0\n"
    "\tldr r0, .Ljp_0807750C\n"
    "\tmov sb, r0\n"
    "\tmovs r1, #0x80\n"
    "\tlsls r1, r1, #4\n"
    "\tmov r8, r1\n"
    "\tadds r0, r6, #0\n"
    "\tmov r1, sb\n"
    "\tmov r2, r8\n"
    "\tbl FillHardwareDma3\n"
    "\tldr r1, .Ljp_08077510\n"
    "\tadds r0, r6, #0\n"
    "\tmov r2, r8\n"
    "\tbl FillHardwareDma3\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tmovs r3, #0xc8\n"
    "\tlsls r3, r3, #3\n"
    "\tadds r2, r3, #0\n"
    "\tstrh r2, [r1]\n"
    "\tmovs r7, #0\n"
    "\tmov sl, r7\n"
    "\tstrh r2, [r0]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r2, sp\n"
    "\tldr r3, .Ljp_08077514\n"
    "\tadds r1, r3, #0\n"
    "\tstrh r1, [r2]\n"
    "\tstrh r1, [r0, #0xc]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r2, sp\n"
    "\tldr r7, .Ljp_08077518\n"
    "\tadds r1, r7, #0\n"
    "\tstrh r1, [r2]\n"
    "\tstrh r1, [r0, #0xa]\n"
    "\tldr r0, .Ljp_0807751C\n"
    "\tmovs r1, #0xc0\n"
    "\tlsls r1, r1, #0x13\n"
    "\tbl Unpack\n"
    "\tldr r0, .Ljp_08077520\n"
    "\tmovs r4, #0xa0\n"
    "\tlsls r4, r4, #0x13\n"
    "\tadds r1, r4, #0\n"
    "\tmovs r2, #0x20\n"
    "\tbl CopyHardwareDma3\n"
    "\tldr r0, .Ljp_08077524\n"
    "\tmov r1, sb\n"
    "\tbl Unpack\n"
    "\tmov r0, sl\n"
    "\tstrh r0, [r4]\n"
    "\tldr r1, .Ljp_08077528\n"
    "\tldr r2, .Ljp_0807752C\n"
    "\tadds r0, r2, #0\n"
    "\tstrh r0, [r1]\n"
    "\tadds r1, #2\n"
    "\tldr r3, .Ljp_08077530\n"
    "\tadds r0, r3, #0\n"
    "\tstrh r0, [r1]\n"
    "\tadd r4, sp, #4\n"
    "\tadds r0, r6, #0\n"
    "\tadds r1, r4, #0\n"
    "\tmov r2, r8\n"
    "\tbl FillHardwareDma3\n"
    "\tldr r6, .Ljp_08077534\n"
    "\tmovs r2, #0\n"
    "\tmov sb, r4\n"
    "\tmovs r7, #6\n"
    "\tadd r7, sp\n"
    "\tmov r8, r7\n"
    ".Ljp_080774AE:\n"
    "\tmovs r5, #0\n"
    "\tlsls r1, r2, #7\n"
    "\tlsls r0, r2, #1\n"
    "\tadds r4, r6, #0\n"
    "\tadds r4, #0x38\n"
    "\tadds r2, #1\n"
    "\tmov sl, r2\n"
    "\tadds r0, #1\n"
    "\tlsls r0, r0, #6\n"
    "\tadds r3, r6, #0\n"
    "\tadds r3, #0x1c\n"
    "\tmov r7, r8\n"
    "\tadds r2, r0, r7\n"
    "\tadd r1, r8\n"
    ".Ljp_080774CA:\n"
    "\tadds r0, r6, r5\n"
    "\tstrh r0, [r1]\n"
    "\tstrh r3, [r2]\n"
    "\tadds r3, #1\n"
    "\tadds r2, #2\n"
    "\tadds r1, #2\n"
    "\tadds r5, #1\n"
    "\tcmp r5, #0x1b\n"
    "\tble .Ljp_080774CA\n"
    "\tlsls r0, r4, #0x10\n"
    "\tlsrs r6, r0, #0x10\n"
    "\tmov r2, sl\n"
    "\tcmp r2, #0xf\n"
    "\tble .Ljp_080774AE\n"
    "\tldr r1, .Ljp_08077510\n"
    "\tmovs r2, #0x80\n"
    "\tlsls r2, r2, #4\n"
    "\tmov r0, sb\n"
    "\tbl CopyHardwareDma3\n"
    "\tldr r3, .Ljp_08077538\n"
    "\tadd sp, r3\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r0}\n"
    "\tbx r0\n"
    ".Ljp_08077504: .word 0xFFFFF7FC\n"
    ".Ljp_08077508: .word 0x06007FE0\n"
    ".Ljp_0807750C: .word 0x0600E800\n"
    ".Ljp_08077510: .word 0x0600F000\n"
    ".Ljp_08077514: .word 0x00001D42\n"
    ".Ljp_08077518: .word 0x00001E42\n"
    ".Ljp_0807751C: .word gSharedSceneBackgroundTiles\n"
    ".Ljp_08077520: .word gSharedSceneBackgroundPalette\n"
    ".Ljp_08077524: .word gSharedSceneBackgroundLayer1Tilemap\n"
    ".Ljp_08077528: .word BG_PLTT + 2 * PLTT_SIZE_4BPP + 2\n"
    ".Ljp_0807752C: .word 0x00007BDE\n"
    ".Ljp_08077530: .word 0x00003DEF\n"
    ".Ljp_08077534: .word 0x00002060\n"
    ".Ljp_08077538: .word 0x00000804\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "    .align 2, 0\n"
    "\n"
    "\tthumb_func_start LoadStaffCreditsBackground\n"
    "LoadStaffCreditsBackground: @ 0x08077810\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tldr r4, .L08077974 @ =0xFFFFF7FC\n"
    "\tadd sp, r4\n"
    "\tadds r5, r0, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tmovs r4, #0\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x14]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x16]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x18]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x1a]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x1c]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tstrh r4, [r1]\n"
    "\tstrh r4, [r0, #0x1e]\n"
    "\tldr r1, .L08077978 @ =0x06007FE0\n"
    "\tmovs r0, #0\n"
    "\tmovs r2, #0x20\n"
    "\tbl FillHardwareDma3\n"
    "\tldr r1, .L0807797C @ =0x0600FFE0\n"
    "\tmovs r0, #0\n"
    "\tmovs r2, #0x20\n"
    "\tbl FillHardwareDma3\n"
    "\tmovs r6, #1\n"
    "\trsbs r6, r6, #0\n"
    "\tldr r0, .L08077980 @ =0x0600C800\n"
    "\tmov sb, r0\n"
    "\tmovs r1, #0x80\n"
    "\tlsls r1, r1, #4\n"
    "\tmov r8, r1\n"
    "\tadds r0, r6, #0\n"
    "\tmov r1, sb\n"
    "\tmov r2, r8\n"
    "\tbl FillHardwareDma3\n"
    "\tldr r1, .L08077984 @ =0x0600F000\n"
    "\tadds r0, r6, #0\n"
    "\tmov r2, r8\n"
    "\tbl FillHardwareDma3\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r1, sp\n"
    "\tmovs r3, #0x90\n"
    "\tlsls r3, r3, #2\n"
    "\tadds r2, r3, #0\n"
    "\tstrh r2, [r1]\n"
    "\tmovs r7, #0\n"
    "\tmov sl, r7\n"
    "\tstrh r2, [r0]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r2, sp\n"
    "\tldr r3, .L08077988 @ =0x0000994A\n"
    "\tadds r1, r3, #0\n"
    "\tstrh r1, [r2]\n"
    "\tstrh r1, [r0, #0xc]\n"
    "\tadds r0, r5, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "\tmov r2, sp\n"
    "\tldr r7, .L0807798C @ =0x00001E42\n"
    "\tadds r1, r7, #0\n"
    "\tstrh r1, [r2]\n"
    "\tstrh r1, [r0, #0xa]\n"
    "\tldr r0, .L08077990 @ =gSharedSceneBackgroundTiles\n"
    "\tldr r1, .L08077994 @ =0x06008000\n"
    "\tbl Unpack\n"
    "\tldr r0, .L08077998 @ =gSharedSceneBackgroundPalette\n"
    "\tmovs r4, #0xa0\n"
    "\tlsls r4, r4, #0x13\n"
    "\tadds r1, r4, #0\n"
    "\tmovs r2, #0x20\n"
    "\tbl CopyHardwareDma3\n"
    "\tldr r0, .L0807799C @ =gSharedSceneBackgroundLayer0Tilemap\n"
    "\tmov r1, sb\n"
    "\tbl Unpack\n"
    "\tmov r0, sl\n"
    "\tstrh r0, [r4]\n"
    "\tldr r1, .L080779A0\n"
    "\tldr r2, .L080779A4 @ =0x00007BDE\n"
    "\tadds r0, r2, #0\n"
    "\tstrh r0, [r1]\n"
    "\tadds r1, #2\n"
    "\tldr r3, .L080779A8 @ =0x00003DEF\n"
    "\tadds r0, r3, #0\n"
    "\tstrh r0, [r1]\n"
    "\tadd r4, sp, #4\n"
    "\tadds r0, r6, #0\n"
    "\tadds r1, r4, #0\n"
    "\tmov r2, r8\n"
    "\tbl FillHardwareDma3\n"
    "\tldr r6, .L080779AC @ =0x00002060\n"
    "\tmovs r2, #0\n"
    "\tmov sb, r4\n"
    "\tmovs r7, #6\n"
    "\tadd r7, sp\n"
    "\tmov r8, r7\n"
    ".L0807791E:\n"
    "\tmovs r5, #0\n"
    "\tlsls r1, r2, #7\n"
    "\tlsls r0, r2, #1\n"
    "\tadds r4, r6, #0\n"
    "\tadds r4, #0x38\n"
    "\tadds r2, #1\n"
    "\tmov sl, r2\n"
    "\tadds r0, #1\n"
    "\tlsls r0, r0, #6\n"
    "\tadds r3, r6, #0\n"
    "\tadds r3, #0x1c\n"
    "\tmov r7, r8\n"
    "\tadds r2, r0, r7\n"
    "\tadd r1, r8\n"
    ".L0807793A:\n"
    "\tadds r0, r6, r5\n"
    "\tstrh r0, [r1]\n"
    "\tstrh r3, [r2]\n"
    "\tadds r3, #1\n"
    "\tadds r2, #2\n"
    "\tadds r1, #2\n"
    "\tadds r5, #1\n"
    "\tcmp r5, #0x1b\n"
    "\tble .L0807793A\n"
    "\tlsls r0, r4, #0x10\n"
    "\tlsrs r6, r0, #0x10\n"
    "\tmov r2, sl\n"
    "\tcmp r2, #0xf\n"
    "\tble .L0807791E\n"
    "\tldr r1, .L08077984 @ =0x0600F000\n"
    "\tmovs r2, #0x80\n"
    "\tlsls r2, r2, #4\n"
    "\tmov r0, sb\n"
    "\tbl CopyHardwareDma3\n"
    "\tldr r3, .L080779B0 @ =0x00000804\n"
    "\tadd sp, r3\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r0}\n"
    "\tbx r0\n"
    "\t.align 2, 0\n"
    ".L08077974: .word 0xFFFFF7FC\n"
    ".L08077978: .word 0x06007FE0\n"
    ".L0807797C: .word 0x0600FFE0\n"
    ".L08077980: .word 0x0600C800\n"
    ".L08077984: .word 0x0600F000\n"
    ".L08077988: .word 0x0000994A\n"
    ".L0807798C: .word 0x00001E42\n"
    ".L08077990: .word gSharedSceneBackgroundTiles\n"
    ".L08077994: .word 0x06008000\n"
    ".L08077998: .word gSharedSceneBackgroundPalette\n"
    ".L0807799C: .word gSharedSceneBackgroundLayer0Tilemap\n"
    ".L080779A0: .word BG_PLTT + 2 * PLTT_SIZE_4BPP + 2\n"
    ".L080779A4: .word 0x00007BDE\n"
    ".L080779A8: .word 0x00003DEF\n"
    ".L080779AC: .word 0x00002060\n"
    ".L080779B0: .word 0x00000804\n"
    "\n"
#endif
    "thumb_func_start ClearStaffCreditsText\n"
    "ClearStaffCreditsText:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sb\n"
    "    mov r6, r8\n"
    "    push {r6, r7}\n"
    "    sub sp, #4\n"
    "    adds r4, r0, #0\n"
    "    ldr r1, .Lcredits_clear_screen_base\n"
    "    movs r2, #0xe0\n"
    "    lsls r2, r2, #4\n"
    "    movs r0, #0\n"
    "    bl FillHardwareDma3\n"
    "    mov r5, sp\n"
    "    movs r0, #0x1c\n"
    "    mov sb, r0\n"
    "    movs r0, #2\n"
    "    mov r8, r0\n"
    "    adds r4, #0x14\n"
    "    ldr r7, .Lcredits_clear_text_base\n"
    "    movs r6, #8\n"
    ".Lcredits_clear_row:\n"
    "    mov r0, sb\n"
    "    strh r0, [r5]\n"
    "    mov r0, r8\n"
    "    strh r0, [r5, #2]\n"
    "    ldr r0, [sp]\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0\n"
    "    bl Clear2DGfxBuffer\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r7, #0\n"
    "    movs r2, #0xe0\n"
    "    lsls r2, r2, #3\n"
    "    bl CopyHardwareDma3\n"
    "    movs r0, #0xe0\n"
    "    lsls r0, r0, #3\n"
    "    adds r7, r7, r0\n"
    "    subs r6, #1\n"
    "    cmp r6, #0\n"
    "    bge .Lcredits_clear_row\n"
    "    add sp, #4\n"
    "    pop {r3, r4}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Lcredits_clear_screen_base: .word 0x06000C00\n"
    ".Lcredits_clear_text_base: .word 0x06001A00\n"
);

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
