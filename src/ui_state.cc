#pragma implementation "ui_state.cc"
#include "obj_palette_collection.hh"
#include "gbaio.h"
#include "prelude.h"
#include "ui_state.hh"
#include "ui_graphics_sizes.hh"
#include "ui_text_window.hh"
#include "font.hh"
#include "font_draw.hh"
#include "resource_handle.hh"
#include "gbasvc.h"
#include <string.h>
#include <algorithm>
#include <new>

inline UiDmaTransferCommand::UiDmaTransferCommand(UiDmaTransferQueue & value) : queue(&value)
{
}

inline UiTextOutputUploadCommand::UiTextOutputUploadCommand(UnkUiSelectionData * const & value) : output(value)
{
}


static inline void SetUiChoiceOutputPosition(UnkUiSelectionData * object, u32 column, u32 row)
{
    u32 second_index = row;
    if (second_index > 2)
        second_index %= 3;
    object->unk_16 = second_index;

    u32 first_index = column;
    if (first_index > 27)
        first_index %= 28;
    object->unk_14 = first_index;
    object->unk_19 = 0;
}


static inline void AppendUiTextRowSprite(HardwareSpriteBufferState * buffer,
    HardwareSpriteOamRecord attributes, i32 const & x, u32 const & y, u32 palette)
{
    attributes.y = y;
    // attr1 is a real 16-bit register view; a whole-word bitfield assignment
    // would also rewrite attr0 with this old compiler.
    reinterpret_cast<HardwareSpriteOamAttributes *>(&attributes)->horizontal.x = x;
    u8 & palette_attribute = reinterpret_cast<u8 *>(&attributes)[5];
    palette_attribute = (palette_attribute & 15) | (palette << 4);
    u32 count = buffer->sprite_count;
    if (count < ARRAY_COUNT(buffer->sprites)) {
        HardwareSpriteOamRecord & destination = buffer->sprites[count];
        reinterpret_cast<u32 *>(&destination)[0] = reinterpret_cast<u32 const &>(attributes);
        reinterpret_cast<u16 *>(&destination)[2] = reinterpret_cast<u16 const *>(&attributes)[2];
        buffer->sprite_count = count + 1;
    }
}


static inline void ClearUiNameplateBuffer(UnkUiSelectionTileBuffer * buffer)
{
    UnkUiSelectionDimensions size(4, 2);
    Clear2DGfxBuffer(reinterpret_cast<u32 const &>(size), buffer->tiles, 0);
}

static inline void DrawUiNameplateBuffer(UnkUiSelectionTileBuffer * buffer, char const * text)
{
    UnkUiSelectionDimensions size(4, 2);
    DrawStringTo2DGfxBuffer(reinterpret_cast<u32 const &>(size), buffer->tiles,
        0, 0, reinterpret_cast<u8 const *>(text));
}

// These inline bodies must be visible to UiStatePayload. The original
// frontend emits their independent entries in reverse definition order.
#pragma interface "ui_state.cc"

inline UiTextTileCopyCommand::UiTextTileCopyCommand(u32 const * source, u32 * destination,
    u32 tile_count, bool alternate_nibbles)
    : HardwareLinkBase(), source(source), destination(destination), tile_count(tile_count),
      nibble_phase(0), alternate_nibbles(alternate_nibbles)
{
}

EC inline UnkUiSelectionRow * func_080512D0(UnkUiSelectionData const * object, u32 index)
{
    return object->rows[index].Get();
}

EC inline UnkUiSelectionRow * func_080512C8(UnkUiSelectionData const * object, u32 index)
{
    return object->rows[index].Get();
}

EC inline int func_080512B8(UnkUiSelectionData const * object, int index)
{
    int result = index + object->unk_18;
    if (result > 2)
        result -= 3;
    return result;
}

inline UnkUiSelectionData::UnkUiSelectionData(ObjPaletteCollectionEntry * palette,
    ObjTileCollection const & state)
    : palette(palette), unk_14(0), unk_16(0), unk_18(0), unk_19(0), unk_1a(0), unk_1b(0)
{
    for (int row = 0; row <= 2; ++row)
    {
        rows[row] = new UnkUiSelectionRow;
        for (int column = 0; column <= 6; ++column)
        {
            UnkUiSelectionEntry * entry = &GetUiTextEntry(*this, row, column);
            entry->state = state.Get(3);
            bool available = HasUiSelectionState(entry->state);
            if (available)
            {
                UnkUiSelectionTileBuffer * const buffer = entry->pixels.value;
                UnkUiSelectionDimensions dimensions(4, 2);
                Clear2DGfxBuffer(reinterpret_cast<u32 const &>(dimensions), buffer->tiles, 0);
                available = true;
            }
            entry->changed = available;
        }
    }
    unk_1a = 1;
}

EC inline void func_080510E8(UnkUiSelectionData * object)
{
    UploadUiTextOutput(object);
}

inline void DrawUiTextRows(UnkUiSelectionData * object, HardwareSpriteBufferState * sprites)
{
    i32 palette = GetObjPaletteBank(object->palette, object->palette->handle);
    if (palette >= 0) {
        for (int row = 0, y = 107; row <= 2; ++row, y += 17) {
            int index = row + object->unk_18;
            if (index > 2) index -= 3;
            UnkUiSelectionRow * line = object->rows[index].Get();
            for (int column = 0, x = 8; column <= 6; ++column, x += 32) {
                UnkUiSelectionEntry & entry = line->Entry(column);
                HardwareSpriteOamRecord attributes = {};
                attributes.mosaic = 1;
                attributes.shape = 1;
                attributes.size = 2;
                if (HasUiSelectionState(entry.state))
                    attributes.tile_index = GetObjTileIndex(&entry.state, entry.state.handle);
                else
                    attributes.affine_mode = 2;
                AppendUiTextRowSprite(sprites, attributes, x, y, palette);
            }
        }
    }
}

EC inline void func_08050F74(UnkUiSelectionData * object, u32 const arg_1,
    u32 const arg_2)
{
    SetUiChoiceOutputPosition(object, arg_1, arg_2);
}

EC inline u8 func_08050F70(UnkUiSelectionData const * object)
{
    return object->unk_1a;
}

inline UiTextInputAdapter::UiTextInputAdapter(u32 const & pressed, u8 allow_resume)
    : pressed(pressed), allow_resume(allow_resume)
{
}

EC inline bool func_08050F4C(u8 const * object)
{
    return HasUiTextAdvanceKeys(object[4]);
}

inline UiTextWindowSetupCommand::UiTextWindowSetupCommand(u32 screen, u32 tile, u32 background, u32 cursor)
    : HardwareLinkBase(), screen_block(screen), first_tile(tile),
      background_palette(background), cursor_palette(cursor)
{
}



UiStatePayload::UiStatePayload(u32 background, u32 screen, u32 palette_bank,
    u32 mode, ObjTileCollection const & shared, ObjPaletteCollection const & resources)
    : background(background), screen_block(screen), character_block(screen >> 3),
      first_tile((screen & 7) * 64 + 20), background_palette(palette_bank),
      mode(mode), state(0), unk_0c(0), allow_resume(1),
      palette(resources.Get()), background_state(shared.Get(2)),
      commands(), records(), records_command(records), output(&palette, shared),
      text(), output_command(&output),
      tile_copy(reinterpret_cast<u32 const *>(gUiSharedTiles),
          &reinterpret_cast<u32 (*)[BG_CHAR_SIZE / TILE_SIZE_4BPP][TILE_SIZE_4BPP / sizeof(u32)]>(BG_VRAM)[character_block][first_tile][0],
          gUiSharedTileByteCount / TILE_SIZE_4BPP, mode == 1),
      window(screen_block, first_tile, background_palette,
          palette.GetIndex()),
      choice_index(0), hand_cursor(gUiHandCursorArchive),
#if defined(REGION_JP)
      choice_cursor(gUnk_084AF4E4),
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
      choice_cursor(gUnk_0872937C),
#endif
      choice_handle(&choice_cursor, 0, 256), choice_state(shared.Get(7)),
      portrait_flags(), portrait(), portrait_palette(resources.Get()), nameplate_flags(),
      nameplate_tiles(), heart_indicator_visible(0),
      heart_indicator_archive(gUiHeartIndicatorArchive),
      heart_indicator_handle(&heart_indicator_archive, 0, 256),
      heart_indicator_palette(resources.Get()), low_flags()
{
}

UiStatePayload::~UiStatePayload()
{
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    "    .align 2, 0\n"
    "    .global Update__14UiStatePayloadP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "    .thumb_func\n"
    "Update__14UiStatePayloadP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot: @ 0x0804F530\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0xb8\n"
    "    adds r7, r0, #0\n"
    "    str r2, [sp, #0x78]\n"
    "    str r3, [sp, #0x7c]\n"
    "    ldr r0, [sp, #0xe0]\n"
    "    mov sl, r0\n"
    "    ldrh r3, [r1, #4]\n"
    "    ldrh r6, [r1, #8]\n"
    "    ldrb r2, [r7, #0xd]\n"
    "    mov r1, sp\n"
    "    ldr r0, .Ljp_0804F568 @ =__vt_18UiTextInputAdapter\n"
    "    str r0, [sp]\n"
    "    str r3, [sp, #4]\n"
    "    strb r2, [r1, #8]\n"
    "    ldr r0, [r7, #8]\n"
    "    cmp r0, #6\n"
    "    bls .Ljp_0804F55E\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F55E:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Ljp_0804F56C @ =.Ljp_0804F570\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_0804F568: .word __vt_18UiTextInputAdapter\n"
    ".Ljp_0804F56C: .word .Ljp_0804F570\n"
    ".Ljp_0804F570: @ jump table\n"
    "    .word .Ljp_0804F728 @ case 0\n"
    "    .word .Ljp_0804F58C @ case 1\n"
    "    .word .Ljp_0804F60C @ case 2\n"
    "    .word .Ljp_0804F728 @ case 3\n"
    "    .word .Ljp_0804F61E @ case 4\n"
    "    .word .Ljp_0804F61E @ case 5\n"
    "    .word .Ljp_0804F696 @ case 6\n"
    ".Ljp_0804F58C:\n"
    "    ldrb r0, [r7, #0xc]\n"
    "    cmp r0, #8\n"
    "    bls .Ljp_0804F5C0\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xec\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_0804F5B4\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_0804F5A8\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F5AE\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5A8:\n"
    "    cmp r1, #2\n"
    "    beq .Ljp_0804F5BA\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5AE:\n"
    "    movs r0, #3\n"
    "    str r0, [r7, #8]\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5B4:\n"
    "    movs r0, #4\n"
    "    str r0, [r7, #8]\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5BA:\n"
    "    movs r0, #5\n"
    "    str r0, [r7, #8]\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5C0:\n"
    "    adds r0, #1\n"
    "    strb r0, [r7, #0xc]\n"
    "    movs r1, #0xa4\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .Ljp_0804F5D6\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5D6:\n"
    "    movs r2, #0xaa\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r7, r2\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1a\n"
    "    lsrs r0, r0, #0x1a\n"
    "    movs r1, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804F5EC\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5EC:\n"
    "    mov r3, sl\n"
    "    cmp r3, #0\n"
    "    bne .Ljp_0804F5F4\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F5F4:\n"
    "    mov r0, sl\n"
    "    bl IsUnpaused__C23HardwareMusicPlayerSlot\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F602\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F602:\n"
    "    mov r0, sl\n"
    "    movs r1, #0xc8\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F60C:\n"
    "    ldrb r0, [r7, #0xc]\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_0804F618\n"
    "    str r1, [r7, #8]\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F618:\n"
    "    subs r0, #1\n"
    "    strb r0, [r7, #0xc]\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F61E:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xec\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xd0\n"
    "    mov r2, sp\n"
    "    bl UpdateUiTextStream\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_0804F644\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_0804F63A\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F640\n"
    "    b .Ljp_0804F664\n"
    ".Ljp_0804F63A:\n"
    "    cmp r0, #2\n"
    "    beq .Ljp_0804F648\n"
    "    b .Ljp_0804F664\n"
    ".Ljp_0804F640:\n"
    "    movs r0, #3\n"
    "    b .Ljp_0804F662\n"
    ".Ljp_0804F644:\n"
    "    movs r0, #4\n"
    "    b .Ljp_0804F662\n"
    ".Ljp_0804F648:\n"
    "    ldr r0, [r7, #8]\n"
    "    cmp r0, #5\n"
    "    beq .Ljp_0804F664\n"
    "    movs r4, #0xe0\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #0xc8\n"
    "    lsls r5, r5, #1\n"
    "    adds r1, r7, r5\n"
    "    movs r2, #0\n"
    "    bl InitializeIndexedResourceHandle\n"
    "    movs r0, #5\n"
    ".Ljp_0804F662:\n"
    "    str r0, [r7, #8]\n"
    ".Ljp_0804F664:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xeb\n"
    "    ldrb r1, [r0]\n"
    "    adds r4, r0, #0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0804F728\n"
    "    movs r6, #0xaa\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1a\n"
    "    lsrs r0, r0, #0x1a\n"
    "    movs r1, #4\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F690\n"
    "    mov r0, sl\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F690\n"
    "    movs r1, #0xc9\n"
    "    bl StartIfChangedOrPaused__23HardwareMusicPlayerSlotUs\n"
    ".Ljp_0804F690:\n"
    "    movs r0, #0\n"
    "    strb r0, [r4]\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F696:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xd0\n"
    "    ldrb r0, [r0, #0x1a]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804F728\n"
    "    movs r0, #1\n"
    "    ands r3, r0\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_0804F6D0\n"
    "    movs r0, #3\n"
    "    str r0, [r7, #8]\n"
    "    movs r1, #0xaa\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1a\n"
    "    lsrs r0, r0, #0x1a\n"
    "    movs r1, #0x20\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F728\n"
    "    mov r2, sl\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0804F728\n"
    "    mov r0, sl\n"
    "    movs r1, #0xc5\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .Ljp_0804F728\n"
    ".Ljp_0804F6D0:\n"
    "    lsls r3, r6, #0x18\n"
    "    lsrs r3, r3, #0x1f\n"
    "    lsls r2, r6, #0x19\n"
    "    lsrs r2, r2, #0x1f\n"
    "    lsls r1, r6, #0x1a\n"
    "    lsrs r1, r1, #0x1f\n"
    "    lsls r0, r6, #0x1b\n"
    "    lsrs r0, r0, #0x1f\n"
    "    eors r3, r2\n"
    "    eors r1, r0\n"
    "    cmp r3, r1\n"
    "    beq .Ljp_0804F728\n"
    "    movs r3, #0xac\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r7, r3\n"
    "    ldr r5, [r4]\n"
    "    movs r1, #0xae\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r5, #0\n"
    "    adds r2, r6, #0\n"
    "    bl MoveUiChoiceSelection\n"
    "    str r0, [r4]\n"
    "    cmp r0, r5\n"
    "    beq .Ljp_0804F728\n"
    "    movs r2, #0xaa\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r7, r2\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1a\n"
    "    lsrs r0, r0, #0x1a\n"
    "    movs r1, #0x10\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F728\n"
    "    mov r3, sl\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_0804F728\n"
    "    mov r0, sl\n"
    "    movs r1, #0xcb\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    ".Ljp_0804F728:\n"
    "    adds r3, r7, #0\n"
    "    adds r3, #0x20\n"
    "    movs r2, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x30\n"
    "    ldr r0, [r3, #0xc]\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_0804F73A\n"
    "    movs r2, #1\n"
    ".Ljp_0804F73A:\n"
    "    cmp r2, #0\n"
    "    bne .Ljp_0804F74C\n"
    "    ldr r4, [sp, #0xd8]\n"
    "    ldr r0, [r4, #8]\n"
    "    ldr r2, [r0, #0x1c]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    ".Ljp_0804F74C:\n"
    "    ldr r0, [r7, #8]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804F756\n"
    "    bl .Ljp_ui_payload_inactive_exit\n"
    ".Ljp_0804F756:\n"
    "    cmp r0, #6\n"
    "    beq .Ljp_0804F76E\n"
    "    mov r5, sp\n"
    "    adds r5, #0xc\n"
    "    str r5, [sp, #0x90]\n"
    "    cmp r0, #5\n"
    "    beq .Ljp_0804F766\n"
    "    b .Ljp_0804F916\n"
    ".Ljp_0804F766:\n"
    "    ldrb r0, [r7, #0xd]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804F76E\n"
    "    b .Ljp_0804F916\n"
    ".Ljp_0804F76E:\n"
    "    movs r6, #0xe0\n"
    "    lsls r6, r6, #1\n"
    "    adds r4, r7, r6\n"
    "    adds r0, r4, #0\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    mov r8, r0\n"
    "    add r5, sp, #0xc\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    movs r4, #0xe2\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r5, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r6, r8\n"
    "    lsls r0, r6, #0x1e\n"
    "    str r5, [sp, #0x90]\n"
    "    movs r1, #0x18\n"
    "    adds r1, r1, r7\n"
    "    mov sb, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0804F7F6\n"
    "    ldr r5, [sp, #0x14]\n"
    "    ldr r1, [r1, #4]\n"
    "    mov r0, sb\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    add r1, sp, #0x14\n"
    "    ldr r0, [sp, #0x14]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F7C2\n"
    "    ldrh r3, [r1, #4]\n"
    ".Ljp_0804F7C2:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x3c\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .Ljp_0804F854 @ =OBJ_VRAM0\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x2c\n"
    "    adds r1, r5, #0\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    add r6, sp, #0x2c\n"
    "    cmp r0, #7\n"
    "    bhi .Ljp_0804F7F6\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, #4\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F7F0\n"
    "    adds r1, r6, #0\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_0804F7F0:\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    adds r0, #1\n"
    "    str r0, [r7, #0x3c]\n"
    ".Ljp_0804F7F6:\n"
    "    ldr r0, [sp, #0xc]\n"
    "    ldr r1, [r0, #4]\n"
    "    ldr r0, [r0]\n"
    "    str r0, [sp, #0x58]\n"
    "    str r1, [sp, #0x5c]\n"
    "    ldr r0, [r7, #8]\n"
    "    cmp r0, #6\n"
    "    bne .Ljp_0804F864\n"
    "    movs r5, #0xae\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r7, r5\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xac\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r7, r6\n"
    "    ldr r1, [r1]\n"
    "    bl GetUiChoiceLayoutPosition\n"
    "    add r4, sp, #0x58\n"
    "    ldrb r3, [r4]\n"
    "    adds r3, #0x73\n"
    "    lsls r2, r0, #0x1e\n"
    "    lsrs r2, r2, #0x1e\n"
    "    lsls r1, r2, #4\n"
    "    adds r1, r1, r2\n"
    "    adds r3, r3, r1\n"
    "    lsls r3, r3, #0x18\n"
    "    lsrs r3, r3, #0x18\n"
    "    ldr r1, .Ljp_0804F858 @ =0xFFFFFF00\n"
    "    ldr r2, [sp, #0x58]\n"
    "    ands r2, r1\n"
    "    orrs r2, r3\n"
    "    lsls r1, r2, #7\n"
    "    lsrs r1, r1, #0x17\n"
    "    adds r1, #8\n"
    "    lsls r0, r0, #0x19\n"
    "    lsrs r0, r0, #0x1b\n"
    "    lsls r0, r0, #3\n"
    "    adds r1, r1, r0\n"
    "    ldr r0, .Ljp_0804F85C @ =0x000001FF\n"
    "    ands r1, r0\n"
    "    lsls r1, r1, #0x10\n"
    "    ldr r0, .Ljp_0804F860 @ =0xFE00FFFF\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    str r0, [sp, #0x58]\n"
    "    b .Ljp_0804F8BE\n"
    "    .align 2, 0\n"
    ".Ljp_0804F854: .word OBJ_VRAM0\n"
    ".Ljp_0804F858: .word 0xFFFFFF00\n"
    ".Ljp_0804F85C: .word 0x000001FF\n"
    ".Ljp_0804F860: .word 0xFE00FFFF\n"
    ".Ljp_0804F864:\n"
    "    ldr r3, [sp, #0x58]\n"
    "    lsls r0, r3, #7\n"
    "    lsrs r0, r0, #0x17\n"
    "    adds r0, #0xec\n"
    "    ldr r1, .Ljp_0804FA50 @ =0x000001FF\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #0x10\n"
    "    ldr r2, .Ljp_0804FA54 @ =0xFE00FFFF\n"
    "    ands r2, r3\n"
    "    orrs r2, r0\n"
    "    str r2, [sp, #0x58]\n"
    "    add r3, sp, #0x58\n"
    "    ldrb r0, [r3]\n"
    "    adds r0, #0xa0\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    ldr r1, .Ljp_0804FA58 @ =0xFFFFFF00\n"
    "    ands r1, r2\n"
    "    orrs r1, r0\n"
    "    str r1, [sp, #0x58]\n"
    "    mov r1, r8\n"
    "    lsls r0, r1, #0x1f\n"
    "    adds r4, r3, #0\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804F8BE\n"
    "    lsls r0, r1, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0804F8BE\n"
    "    movs r2, #0xaa\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r7, r2\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1a\n"
    "    lsrs r0, r0, #0x1a\n"
    "    movs r1, #8\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804F8BE\n"
    "    mov r3, sl\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_0804F8BE\n"
    "    mov r0, sl\n"
    "    movs r1, #0xca\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    ".Ljp_0804F8BE:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x10\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    movs r1, #0xf\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #0xc\n"
    "    ldr r2, .Ljp_0804FA5C @ =0xFFFF0FFF\n"
    "    ldr r1, [r4, #4]\n"
    "    ands r1, r2\n"
    "    orrs r1, r0\n"
    "    str r1, [r4, #4]\n"
    "    mov r5, sb\n"
    "    ldr r1, [r5, #4]\n"
    "    mov r0, sb\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x16\n"
    "    ldr r2, .Ljp_0804FA60 @ =0xFFFFFC00\n"
    "    ldr r1, [r4, #4]\n"
    "    ands r1, r2\n"
    "    orrs r1, r0\n"
    "    str r1, [r4, #4]\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #5\n"
    "    ldr r1, [sp, #0x58]\n"
    "    orrs r1, r0\n"
    "    str r1, [sp, #0x58]\n"
    "    ldr r6, [sp, #0x78]\n"
    "    ldrb r2, [r6]\n"
    "    cmp r2, #0x7f\n"
    "    bhi .Ljp_0804F916\n"
    "    lsls r0, r2, #3\n"
    "    adds r0, #4\n"
    "    adds r0, r6, r0\n"
    "    str r1, [r0]\n"
    "    ldrh r1, [r4, #4]\n"
    "    strh r1, [r0, #4]\n"
    "    adds r0, r2, #1\n"
    "    strb r0, [r6]\n"
    ".Ljp_0804F916:\n"
    "    movs r6, #0\n"
    "    ldrb r2, [r7]\n"
    "    lsls r5, r2, #0x1e\n"
    "    lsrs r5, r5, #0x1e\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #1\n"
    "    lsls r0, r5\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #7\n"
    "    adds r1, r3, #0\n"
    "    orrs r0, r1\n"
    "    ldr r4, [sp, #0x7c]\n"
    "    ldrh r1, [r4]\n"
    "    orrs r0, r1\n"
    "    strh r0, [r4]\n"
    "    lsls r3, r5, #1\n"
    "    lsls r4, r5, #2\n"
    "    adds r3, #8\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    adds r3, r0, r3\n"
    "    ldrh r1, [r3]\n"
    "    movs r0, #0x73\n"
    "    ands r1, r0\n"
    "    lsls r2, r2, #0x19\n"
    "    lsrs r2, r2, #0x1b\n"
    "    lsls r2, r2, #8\n"
    "    ldrh r0, [r7]\n"
    "    lsls r0, r0, #0x17\n"
    "    lsrs r0, r0, #0x1e\n"
    "    lsls r0, r0, #2\n"
    "    orrs r2, r0\n"
    "    orrs r1, r2\n"
    "    ldr r2, [sp, #0x90]\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r3]\n"
    "    strh r6, [r2]\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #0x10\n"
    "    ldr r3, [sp, #0x7c]\n"
    "    adds r0, r3, r0\n"
    "    strh r6, [r0]\n"
    "    ldr r6, .Ljp_0804FA64 @ =0x0000FFB0\n"
    "    adds r0, r6, #0\n"
    "    strh r0, [r2]\n"
    "    adds r4, #0x12\n"
    "    adds r4, r3, r4\n"
    "    strh r0, [r4]\n"
    "    movs r1, #0x3f\n"
    "    strh r1, [r2]\n"
    "    adds r2, r3, #0\n"
    "    adds r2, #0x48\n"
    "    strh r1, [r2]\n"
    "    movs r0, #1\n"
    "    lsls r0, r5\n"
    "    bics r1, r0\n"
    "    ldr r0, [sp, #0x90]\n"
    "    strh r1, [r0]\n"
    "    adds r0, r3, #0\n"
    "    adds r0, #0x4a\n"
    "    strh r1, [r0]\n"
    "    ldrb r6, [r7, #0xc]\n"
    "    str r2, [sp, #0xa4]\n"
    "    str r0, [sp, #0xa8]\n"
    "    cmp r6, #8\n"
    "    bhi .Ljp_0804F99A\n"
    "    b .Ljp_0804FFFC\n"
    ".Ljp_0804F99A:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xd0\n"
    "    str r1, [sp, #0x80]\n"
    "    ldr r0, [r1, #4]\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    ldr r2, [sp, #0x7c]\n"
    "    adds r2, #0x40\n"
    "    str r2, [sp, #0x94]\n"
    "    ldr r3, [sp, #0x7c]\n"
    "    adds r3, #0x44\n"
    "    str r3, [sp, #0x9c]\n"
    "    ldr r4, [sp, #0x7c]\n"
    "    adds r4, #0x42\n"
    "    str r4, [sp, #0x98]\n"
    "    ldr r5, [sp, #0x7c]\n"
    "    adds r5, #0x46\n"
    "    str r5, [sp, #0xa0]\n"
    "    adds r6, r7, #0\n"
    "    adds r6, #0xc0\n"
    "    str r6, [sp, #0xb0]\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0804F9CC\n"
    "    b .Ljp_0804FAF2\n"
    ".Ljp_0804F9CC:\n"
    "    movs r1, #0\n"
    "    movs r2, #0x6b\n"
    "    mov sl, r2\n"
    "    mov r3, sp\n"
    "    adds r3, #0x68\n"
    "    str r3, [sp, #0xac]\n"
    "    lsls r0, r0, #4\n"
    "    str r0, [sp, #0x88]\n"
    ".Ljp_0804F9DC:\n"
    "    ldr r4, [sp, #0x80]\n"
    "    ldrb r0, [r4, #0x18]\n"
    "    adds r0, r1, r0\n"
    "    cmp r0, #2\n"
    "    ble .Ljp_0804F9E8\n"
    "    subs r0, #3\n"
    ".Ljp_0804F9E8:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r5, [sp, #0x80]\n"
    "    adds r0, r0, r5\n"
    "    ldr r0, [r0, #8]\n"
    "    movs r6, #8\n"
    "    mov sb, r6\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x84]\n"
    "    mov r1, sl\n"
    "    adds r1, #0x11\n"
    "    str r1, [sp, #0x8c]\n"
    "    ldr r4, [sp, #0xac]\n"
    "    adds r6, r0, #4\n"
    "    adds r5, r0, #0\n"
    "    movs r2, #6\n"
    "    mov r8, r2\n"
    ".Ljp_0804FA08:\n"
    "    movs r0, #0\n"
    "    movs r1, #0\n"
    "    str r0, [sp, #0x60]\n"
    "    str r1, [sp, #0x64]\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, [sp, #0x60]\n"
    "    orrs r2, r0\n"
    "    ldr r0, .Ljp_0804FA68 @ =0xFFFF3FFF\n"
    "    ands r2, r0\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #7\n"
    "    orrs r2, r0\n"
    "    ldr r0, .Ljp_0804FA6C @ =0x3FFFFFFF\n"
    "    ands r2, r0\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #0x18\n"
    "    orrs r2, r0\n"
    "    str r2, [sp, #0x60]\n"
    "    ldr r1, [r5, #8]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0804FA70\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x16\n"
    "    ldr r3, .Ljp_0804FA60 @ =0xFFFFFC00\n"
    "    add r2, sp, #0x60\n"
    "    ldr r1, [r2, #4]\n"
    "    ands r1, r3\n"
    "    orrs r1, r0\n"
    "    str r1, [r2, #4]\n"
    "    b .Ljp_0804FA7C\n"
    "    .align 2, 0\n"
    ".Ljp_0804FA50: .word 0x000001FF\n"
    ".Ljp_0804FA54: .word 0xFE00FFFF\n"
    ".Ljp_0804FA58: .word 0xFFFFFF00\n"
    ".Ljp_0804FA5C: .word 0xFFFF0FFF\n"
    ".Ljp_0804FA60: .word 0xFFFFFC00\n"
    ".Ljp_0804FA64: .word 0x0000FFB0\n"
    ".Ljp_0804FA68: .word 0xFFFF3FFF\n"
    ".Ljp_0804FA6C: .word 0x3FFFFFFF\n"
    ".Ljp_0804FA70:\n"
    "    ldr r0, .Ljp_0804FDEC @ =0xFFFFFCFF\n"
    "    ands r0, r2\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #2\n"
    "    orrs r0, r1\n"
    "    str r0, [sp, #0x60]\n"
    ".Ljp_0804FA7C:\n"
    "    ldr r0, [sp, #0x60]\n"
    "    ldr r1, [sp, #0x64]\n"
    "    str r0, [sp, #0x68]\n"
    "    str r1, [sp, #0x6c]\n"
    "    mov r3, sl\n"
    "    lsls r1, r3, #0x18\n"
    "    lsrs r1, r1, #0x18\n"
    "    ldr r2, .Ljp_0804FDF0 @ =0xFFFFFF00\n"
    "    ldr r0, [sp, #0x68]\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    str r0, [sp, #0x68]\n"
    "    ldr r1, .Ljp_0804FDF4 @ =0x000001FF\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sb\n"
    "    ands r2, r0\n"
    "    ldrh r0, [r4, #2]\n"
    "    ldr r3, .Ljp_0804FDF8 @ =0xFFFFFE00\n"
    "    adds r1, r3, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strh r0, [r4, #2]\n"
    "    ldrb r1, [r4, #5]\n"
    "    movs r0, #0xf\n"
    "    ands r0, r1\n"
    "    ldr r1, [sp, #0x88]\n"
    "    orrs r0, r1\n"
    "    strb r0, [r4, #5]\n"
    "    ldr r3, [sp, #0x78]\n"
    "    ldrb r2, [r3]\n"
    "    cmp r2, #0x7f\n"
    "    bhi .Ljp_0804FAD2\n"
    "    lsls r0, r2, #3\n"
    "    adds r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r1, [sp, #0x68]\n"
    "    str r1, [r0]\n"
    "    ldr r3, [sp, #0xac]\n"
    "    ldrh r1, [r3, #4]\n"
    "    strh r1, [r0, #4]\n"
    "    adds r0, r2, #1\n"
    "    ldr r1, [sp, #0x78]\n"
    "    strb r0, [r1]\n"
    ".Ljp_0804FAD2:\n"
    "    adds r6, #0x10\n"
    "    adds r5, #0x10\n"
    "    movs r2, #1\n"
    "    rsbs r2, r2, #0\n"
    "    add r8, r2\n"
    "    movs r3, #0x20\n"
    "    add sb, r3\n"
    "    mov r0, r8\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0804FA08\n"
    "    ldr r1, [sp, #0x84]\n"
    "    ldr r2, [sp, #0x8c]\n"
    "    mov sl, r2\n"
    "    cmp r1, #2\n"
    "    bgt .Ljp_0804FAF2\n"
    "    b .Ljp_0804F9DC\n"
    ".Ljp_0804FAF2:\n"
    "    ldr r3, [sp, #0xd8]\n"
    "    ldr r0, [r3, #8]\n"
    "    movs r4, #0x90\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r7, r4\n"
    "    ldr r2, [r0, #0x10]\n"
    "    adds r0, r3, #0\n"
    "    bl _call_via_r2\n"
    "    movs r0, #0xf0\n"
    "    ldr r5, [sp, #0x90]\n"
    "    strh r0, [r5]\n"
    "    ldr r6, [sp, #0x94]\n"
    "    strh r0, [r6]\n"
    "    ldr r1, .Ljp_0804FDFC @ =0x000068A0\n"
    "    adds r0, r1, #0\n"
    "    strh r0, [r5]\n"
    "    ldr r2, [sp, #0x9c]\n"
    "    strh r0, [r2]\n"
    "    movs r3, #0xee\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1f\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804FB28\n"
    "    b .Ljp_0804FDCC\n"
    ".Ljp_0804FB28:\n"
    "    adds r4, #0xb4\n"
    "    adds r4, r4, r7\n"
    "    mov sb, r4\n"
    "    ldr r1, [r4, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .Ljp_0804FB3A\n"
    "    b .Ljp_0804FDCC\n"
    ".Ljp_0804FB3A:\n"
    "    movs r5, #0xf4\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .Ljp_0804FB4C\n"
    "    b .Ljp_0804FDCC\n"
    ".Ljp_0804FB4C:\n"
    "    movs r6, #0xa0\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldrb r0, [r0]\n"
    "    add r6, sp, #0x2c\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804FB5C\n"
    "    b .Ljp_0804FC9E\n"
    ".Ljp_0804FB5C:\n"
    "    movs r1, #0xa9\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .Ljp_0804FB6E\n"
    "    b .Ljp_0804FC9E\n"
    ".Ljp_0804FB6E:\n"
    "    ldr r2, .Ljp_0804FE00 @ =0x00000534\n"
    "    adds r4, r7, r2\n"
    "    adds r0, r4, #0\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    movs r4, #0xa7\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    ldr r0, [sp, #0x90]\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    lsls r5, r5, #0x1e\n"
    "    cmp r5, #0\n"
    "    bge .Ljp_0804FC48\n"
    "    add r0, sp, #0x14\n"
    "    ldr r5, [sp, #0x14]\n"
    "    mov r8, r5\n"
    "    movs r3, #0\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_0804FBAA\n"
    "    ldrh r3, [r0, #4]\n"
    ".Ljp_0804FBAA:\n"
    "    adds r5, r3, #0\n"
    "    movs r0, #0x80\n"
    "    lsls r0, r0, #1\n"
    "    cmp r5, r0\n"
    "    bls .Ljp_0804FBB6\n"
    "    adds r5, r0, #0\n"
    ".Ljp_0804FBB6:\n"
    "    mov r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x3c\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .Ljp_0804FE04 @ =0x06010F00\n"
    "    adds r2, r2, r1\n"
    "    adds r0, r6, #0\n"
    "    mov r1, r8\n"
    "    adds r3, r5, #0\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    cmp r0, #7\n"
    "    bhi .Ljp_0804FBF4\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, #4\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804FBEE\n"
    "    adds r1, r6, #0\n"
    "    ldm r1!, {r2, r3, r5}\n"
    "    stm r0!, {r2, r3, r5}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_0804FBEE:\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    adds r0, #1\n"
    "    str r0, [r7, #0x3c]\n"
    ".Ljp_0804FBF4:\n"
    "    add r0, sp, #0x1c\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    mov r8, r1\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0804FC02\n"
    "    ldrh r3, [r0, #4]\n"
    ".Ljp_0804FC02:\n"
    "    adds r5, r3, #0\n"
    "    cmp r5, #0x20\n"
    "    bls .Ljp_0804FC0A\n"
    "    movs r5, #0x20\n"
    ".Ljp_0804FC0A:\n"
    "    movs r2, #0xa9\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r3, .Ljp_0804FE08 @ =OBJ_PLTT\n"
    "    adds r2, r2, r3\n"
    "    add r0, sp, #0x2c\n"
    "    mov r1, r8\n"
    "    adds r3, r5, #0\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    cmp r0, #7\n"
    "    bhi .Ljp_0804FC48\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, #4\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804FC42\n"
    "    adds r1, r6, #0\n"
    "    ldm r1!, {r2, r4, r5}\n"
    "    stm r0!, {r2, r4, r5}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_0804FC42:\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    adds r0, #1\n"
    "    str r0, [r7, #0x3c]\n"
    ".Ljp_0804FC48:\n"
    "    add r4, sp, #0x3c\n"
    "    movs r1, #0\n"
    "    movs r0, #0\n"
    "    strh r0, [r4, #4]\n"
    "    strh r0, [r4, #6]\n"
    "    strh r0, [r4, #8]\n"
    "    str r0, [r4, #0xc]\n"
    "    strb r1, [r4, #0x10]\n"
    "    strb r1, [r4, #0x11]\n"
    "    str r0, [r4, #0x14]\n"
    "    strb r1, [r4, #0x18]\n"
    "    movs r0, #0x34\n"
    "    strh r0, [r4]\n"
    "    movs r0, #0x5c\n"
    "    strh r0, [r4, #2]\n"
    "    movs r3, #0xea\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r0, #0x78\n"
    "    strh r0, [r4, #6]\n"
    "    movs r5, #0xa9\n"
    "    lsls r5, r5, #3\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    strh r0, [r4, #4]\n"
    "    movs r0, #1\n"
    "    strb r0, [r4, #0x18]\n"
    "    ldr r0, [sp, #0xc]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0804FC96\n"
    "    ldr r0, [sp, #0x90]\n"
    "    ldrh r2, [r0, #4]\n"
    ".Ljp_0804FC96:\n"
    "    ldr r0, [sp, #0x78]\n"
    "    adds r3, r4, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    ".Ljp_0804FC9E:\n"
    "    movs r2, #0xf2\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    ldr r0, [sp, #0x90]\n"
    "    bl Get__C20UiPortraitGroupOwner\n"
    "    movs r3, #0xee\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0804FD78\n"
    "    add r0, sp, #0x14\n"
    "    ldr r4, [sp, #0x14]\n"
    "    mov r8, r4\n"
    "    movs r3, #0\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_0804FCC6\n"
    "    ldrh r3, [r0, #4]\n"
    ".Ljp_0804FCC6:\n"
    "    adds r5, r3, #0\n"
    "    movs r0, #0xc0\n"
    "    lsls r0, r0, #4\n"
    "    cmp r5, r0\n"
    "    bls .Ljp_0804FCD2\n"
    "    adds r5, r0, #0\n"
    ".Ljp_0804FCD2:\n"
    "    movs r1, #0xea\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x3c\n"
    "    lsls r2, r2, #5\n"
    "    ldr r3, .Ljp_0804FE0C @ =OBJ_VRAM0\n"
    "    adds r2, r2, r3\n"
    "    add r0, sp, #0x2c\n"
    "    mov r1, r8\n"
    "    adds r3, r5, #0\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    cmp r0, #7\n"
    "    bhi .Ljp_0804FD14\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, #4\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804FD0E\n"
    "    adds r1, r6, #0\n"
    "    ldm r1!, {r2, r3, r5}\n"
    "    stm r0!, {r2, r3, r5}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_0804FD0E:\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    adds r0, #1\n"
    "    str r0, [r7, #0x3c]\n"
    ".Ljp_0804FD14:\n"
    "    add r0, sp, #0x1c\n"
    "    ldr r5, [sp, #0x1c]\n"
    "    mov r8, r5\n"
    "    movs r3, #0\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_0804FD22\n"
    "    ldrh r3, [r0, #4]\n"
    ".Ljp_0804FD22:\n"
    "    adds r5, r3, #0\n"
    "    cmp r5, #0x20\n"
    "    bls .Ljp_0804FD2A\n"
    "    movs r5, #0x20\n"
    ".Ljp_0804FD2A:\n"
    "    movs r1, #0xf4\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r3, .Ljp_0804FE08 @ =OBJ_PLTT\n"
    "    adds r2, r2, r3\n"
    "    add r0, sp, #0x2c\n"
    "    mov r1, r8\n"
    "    adds r3, r5, #0\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    cmp r0, #7\n"
    "    bhi .Ljp_0804FD68\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, #4\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804FD62\n"
    "    adds r1, r6, #0\n"
    "    ldm r1!, {r2, r4, r5}\n"
    "    stm r0!, {r2, r4, r5}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_0804FD62:\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    adds r0, #1\n"
    "    str r0, [r7, #0x3c]\n"
    ".Ljp_0804FD68:\n"
    "    movs r3, #0xee\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r7, r3\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #3\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    strb r0, [r2]\n"
    ".Ljp_0804FD78:\n"
    "    adds r4, r6, #0\n"
    "    movs r1, #0\n"
    "    movs r0, #0\n"
    "    strh r0, [r4, #4]\n"
    "    strh r0, [r4, #6]\n"
    "    strh r0, [r4, #8]\n"
    "    str r0, [r4, #0xc]\n"
    "    strb r1, [r4, #0x10]\n"
    "    strb r1, [r4, #0x11]\n"
    "    str r0, [r4, #0x14]\n"
    "    strb r1, [r4, #0x18]\n"
    "    movs r0, #0x28\n"
    "    strh r0, [r4]\n"
    "    movs r0, #0x68\n"
    "    strh r0, [r4, #2]\n"
    "    movs r5, #0xea\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    strh r0, [r4, #6]\n"
    "    movs r1, #0xf4\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    strh r0, [r4, #4]\n"
    "    movs r0, #1\n"
    "    strb r0, [r4, #0x18]\n"
    "    ldr r0, [sp, #0xc]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0804FDC4\n"
    "    ldr r3, [sp, #0x90]\n"
    "    ldrh r2, [r3, #4]\n"
    ".Ljp_0804FDC4:\n"
    "    ldr r0, [sp, #0x78]\n"
    "    adds r3, r6, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    ".Ljp_0804FDCC:\n"
    "    movs r4, #0xf8\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r7, r4\n"
    "    ldrb r3, [r0]\n"
    "    lsls r0, r3, #0x1f\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0804FDDC\n"
    "    b .Ljp_0804FFDC\n"
    ".Ljp_0804FDDC:\n"
    "    movs r5, #0xea\n"
    "    lsls r5, r5, #1\n"
    "    adds r4, r7, r5\n"
    "    ldr r2, [r4, #4]\n"
    "    rsbs r0, r2, #0\n"
    "    orrs r0, r2\n"
    "    cmp r0, #0\n"
    "    b .Ljp_0804FE10\n"
    "    .align 2, 0\n"
    ".Ljp_0804FDEC: .word 0xFFFFFCFF\n"
    ".Ljp_0804FDF0: .word 0xFFFFFF00\n"
    ".Ljp_0804FDF4: .word 0x000001FF\n"
    ".Ljp_0804FDF8: .word 0xFFFFFE00\n"
    ".Ljp_0804FDFC: .word 0x000068A0\n"
    ".Ljp_0804FE00: .word 0x00000534\n"
    ".Ljp_0804FE04: .word 0x06010F00\n"
    ".Ljp_0804FE08: .word OBJ_PLTT\n"
    ".Ljp_0804FE0C: .word OBJ_VRAM0\n"
    ".Ljp_0804FE10:\n"
    "    blt .Ljp_0804FE14\n"
    "    b .Ljp_0804FFDC\n"
    ".Ljp_0804FE14:\n"
    "    ldr r6, [sp, #0xa4]\n"
    "    ldrh r0, [r6]\n"
    "    movs r5, #0xfc\n"
    "    lsls r5, r5, #6\n"
    "    adds r1, r5, #0\n"
    "    orrs r0, r1\n"
    "    strh r0, [r6]\n"
    "    ldrb r0, [r7]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    movs r1, #1\n"
    "    lsls r1, r0\n"
    "    movs r0, #0x3f\n"
    "    bics r0, r1\n"
    "    lsls r0, r0, #8\n"
    "    ldr r6, [sp, #0xa8]\n"
    "    ldrh r1, [r6]\n"
    "    orrs r0, r1\n"
    "    strh r0, [r6]\n"
    "    ldr r1, .Ljp_0804FFAC @ =0x000080F0\n"
    "    adds r0, r1, #0\n"
    "    ldr r5, [sp, #0x90]\n"
    "    strh r0, [r5]\n"
    "    ldr r6, [sp, #0x98]\n"
    "    strh r0, [r6]\n"
    "    ldr r1, .Ljp_0804FFB0 @ =0x00005068\n"
    "    adds r0, r1, #0\n"
    "    strh r0, [r5]\n"
    "    ldr r5, [sp, #0xa0]\n"
    "    strh r0, [r5]\n"
    "    lsls r0, r3, #0x1e\n"
    "    movs r6, #0x10\n"
    "    adds r6, r6, r7\n"
    "    mov sl, r6\n"
    "    add r1, sp, #0x70\n"
    "    mov r8, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0804FED6\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r2, #0\n"
    "    bl GetObjTileIndex\n"
    "    movs r2, #0\n"
    "    mov sb, r2\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x3c\n"
    "    lsls r0, r0, #5\n"
    "    ldr r3, .Ljp_0804FFB4 @ =0x06010C00\n"
    "    adds r3, r0, r3\n"
    "    str r3, [sp, #0xb4]\n"
    "    movs r6, #0xfc\n"
    "    lsls r6, r6, #1\n"
    "    adds r5, r7, r6\n"
    ".Ljp_0804FE7E:\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r5, #0\n"
    "    ldr r2, [sp, #0xb4]\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    cmp r0, #7\n"
    "    bhi .Ljp_0804FEAC\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, #4\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0804FEA6\n"
    "    ldr r1, [sp, #0x90]\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_0804FEA6:\n"
    "    ldr r0, [r7, #0x3c]\n"
    "    adds r0, #1\n"
    "    str r0, [r7, #0x3c]\n"
    ".Ljp_0804FEAC:\n"
    "    ldr r0, [sp, #0xb4]\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    str r0, [sp, #0xb4]\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #1\n"
    "    adds r5, r5, r2\n"
    "    movs r3, #1\n"
    "    add sb, r3\n"
    "    mov r6, sb\n"
    "    cmp r6, #2\n"
    "    bls .Ljp_0804FE7E\n"
    "    movs r0, #0xf8\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r7, r0\n"
    "    ldrb r1, [r2]\n"
    "    movs r0, #3\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    strb r0, [r2]\n"
    ".Ljp_0804FED6:\n"
    "    movs r0, #0\n"
    "    movs r1, #0\n"
    "    str r0, [sp, #0x70]\n"
    "    str r1, [sp, #0x74]\n"
    "    ldr r1, .Ljp_0804FFB8 @ =0xFFFFFF00\n"
    "    ldr r0, [sp, #0x70]\n"
    "    ands r0, r1\n"
    "    movs r1, #0x54\n"
    "    orrs r0, r1\n"
    "    ldr r1, .Ljp_0804FFBC @ =0xFE00FFFF\n"
    "    ands r0, r1\n"
    "    movs r1, #0x88\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r0, r1\n"
    "    ldr r1, .Ljp_0804FFC0 @ =0xFFFF3FFF\n"
    "    ands r0, r1\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #7\n"
    "    orrs r0, r1\n"
    "    ldr r1, .Ljp_0804FFC4 @ =0x3FFFFFFF\n"
    "    ands r0, r1\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #0x18\n"
    "    orrs r0, r1\n"
    "    str r0, [sp, #0x70]\n"
    "    movs r1, #0xea\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r0, #0x60\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x16\n"
    "    ldr r4, .Ljp_0804FFC8 @ =0xFFFFFC00\n"
    "    mov r2, r8\n"
    "    ldr r1, [r2, #4]\n"
    "    ands r1, r4\n"
    "    orrs r1, r0\n"
    "    str r1, [r2, #4]\n"
    "    mov r3, sl\n"
    "    ldr r1, [r3, #4]\n"
    "    mov r0, sl\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    movs r1, #0xf\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #0xc\n"
    "    ldr r2, .Ljp_0804FFCC @ =0xFFFF0FFF\n"
    "    mov r5, r8\n"
    "    ldr r1, [r5, #4]\n"
    "    ands r1, r2\n"
    "    orrs r1, r0\n"
    "    str r1, [r5, #4]\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #5\n"
    "    ldr r0, [sp, #0x70]\n"
    "    orrs r0, r1\n"
    "    str r0, [sp, #0x70]\n"
    "    movs r5, #0\n"
    "    mov r3, r8\n"
    "    ldr r6, .Ljp_0804FFD0 @ =0xFFFFFE00\n"
    "    mov sb, r6\n"
    ".Ljp_0804FF58:\n"
    "    ldr r0, [sp, #0x78]\n"
    "    ldrb r2, [r0]\n"
    "    cmp r2, #0x7f\n"
    "    bhi .Ljp_0804FF76\n"
    "    lsls r1, r2, #3\n"
    "    adds r1, #4\n"
    "    adds r1, r0, r1\n"
    "    ldr r0, [sp, #0x70]\n"
    "    str r0, [r1]\n"
    "    mov r6, r8\n"
    "    ldrh r0, [r6, #4]\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r2, #1\n"
    "    ldr r1, [sp, #0x78]\n"
    "    strb r0, [r1]\n"
    ".Ljp_0804FF76:\n"
    "    ldrh r2, [r3, #2]\n"
    "    lsls r1, r2, #0x17\n"
    "    lsrs r1, r1, #0x17\n"
    "    adds r1, #0x20\n"
    "    ldr r6, .Ljp_0804FFD4 @ =0x000001FF\n"
    "    adds r0, r6, #0\n"
    "    ands r1, r0\n"
    "    mov r0, sb\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r3, #2]\n"
    "    ldrh r2, [r3, #4]\n"
    "    lsls r1, r2, #0x16\n"
    "    lsrs r1, r1, #0x16\n"
    "    adds r1, #8\n"
    "    ldr r6, .Ljp_0804FFD8 @ =0x000003FF\n"
    "    adds r0, r6, #0\n"
    "    ands r1, r0\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r3, #4]\n"
    "    adds r5, #1\n"
    "    cmp r5, #2\n"
    "    bls .Ljp_0804FF58\n"
    "    b .Ljp_08050066\n"
    "    .align 2, 0\n"
    ".Ljp_0804FFAC: .word 0x000080F0\n"
    ".Ljp_0804FFB0: .word 0x00005068\n"
    ".Ljp_0804FFB4: .word 0x06010C00\n"
    ".Ljp_0804FFB8: .word 0xFFFFFF00\n"
    ".Ljp_0804FFBC: .word 0xFE00FFFF\n"
    ".Ljp_0804FFC0: .word 0xFFFF3FFF\n"
    ".Ljp_0804FFC4: .word 0x3FFFFFFF\n"
    ".Ljp_0804FFC8: .word 0xFFFFFC00\n"
    ".Ljp_0804FFCC: .word 0xFFFF0FFF\n"
    ".Ljp_0804FFD0: .word 0xFFFFFE00\n"
    ".Ljp_0804FFD4: .word 0x000001FF\n"
    ".Ljp_0804FFD8: .word 0x000003FF\n"
    ".Ljp_0804FFDC:\n"
    "    ldr r1, .Ljp_0804FFF4 @ =0x0000F0F0\n"
    "    adds r0, r1, #0\n"
    "    ldr r2, [sp, #0x90]\n"
    "    strh r0, [r2]\n"
    "    ldr r3, [sp, #0x98]\n"
    "    strh r0, [r3]\n"
    "    ldr r4, .Ljp_0804FFF8 @ =0x0000A0A0\n"
    "    adds r0, r4, #0\n"
    "    strh r0, [r2]\n"
    "    ldr r5, [sp, #0xa0]\n"
    "    strh r0, [r5]\n"
    "    b .Ljp_08050066\n"
    "    .align 2, 0\n"
    ".Ljp_0804FFF4: .word 0x0000F0F0\n"
    ".Ljp_0804FFF8: .word 0x0000A0A0\n"
    ".Ljp_0804FFFC:\n"
    "    lsls r0, r6, #3\n"
    "    subs r0, r0, r6\n"
    "    lsls r0, r0, #3\n"
    "    movs r1, #9\n"
    "    bl __udivsi3\n"
    "    adds r5, r0, #0\n"
    "    lsrs r0, r5, #0x1f\n"
    "    adds r0, r5, r0\n"
    "    asrs r0, r0, #1\n"
    "    movs r4, #0x84\n"
    "    subs r4, r4, r0\n"
    "    lsls r0, r6, #4\n"
    "    subs r0, r0, r6\n"
    "    lsls r0, r0, #4\n"
    "    movs r1, #9\n"
    "    bl __udivsi3\n"
    "    lsrs r2, r0, #0x1f\n"
    "    adds r2, r0, r2\n"
    "    asrs r2, r2, #1\n"
    "    movs r1, #0x78\n"
    "    subs r1, r1, r2\n"
    "    lsls r2, r1, #8\n"
    "    adds r1, r1, r0\n"
    "    orrs r2, r1\n"
    "    ldr r6, [sp, #0x90]\n"
    "    strh r2, [r6]\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    adds r0, #0x40\n"
    "    strh r2, [r0]\n"
    "    lsls r0, r4, #8\n"
    "    adds r4, r4, r5\n"
    "    orrs r0, r4\n"
    "    strh r0, [r6]\n"
    "    ldr r1, [sp, #0x7c]\n"
    "    adds r1, #0x44\n"
    "    strh r0, [r1]\n"
    "    ldr r1, .Ljp_0805008C @ =0x0000F0F0\n"
    "    adds r0, r1, #0\n"
    "    strh r0, [r6]\n"
    "    ldr r1, [sp, #0x7c]\n"
    "    adds r1, #0x42\n"
    "    strh r0, [r1]\n"
    "    ldr r2, .Ljp_08050090 @ =0x0000A0A0\n"
    "    adds r0, r2, #0\n"
    "    strh r0, [r6]\n"
    "    ldr r1, [sp, #0x7c]\n"
    "    adds r1, #0x46\n"
    "    strh r0, [r1]\n"
    "    adds r3, r7, #0\n"
    "    adds r3, #0xc0\n"
    "    str r3, [sp, #0xb0]\n"
    ".Ljp_08050066:\n"
    "    ldr r0, [r7, #4]\n"
    "    cmp r0, #2\n"
    "    bne .Ljp_0805009C\n"
    "    ldr r4, [sp, #0xa4]\n"
    "    ldrh r0, [r4]\n"
    "    ldr r5, .Ljp_08050094 @ =0x00002020\n"
    "    adds r1, r5, #0\n"
    "    orrs r0, r1\n"
    "    strh r0, [r4]\n"
    "    ldrb r0, [r7]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    movs r1, #1\n"
    "    lsls r1, r0\n"
    "    ldr r0, .Ljp_08050098\n"
    "    orrs r1, r0\n"
    "    ldr r6, [sp, #0x7c]\n"
    "    str r1, [r6, #0x50]\n"
    "    b .Ljp_080500BE\n"
    "    .align 2, 0\n"
    ".Ljp_0805008C: .word 0x0000F0F0\n"
    ".Ljp_08050090: .word 0x0000A0A0\n"
    ".Ljp_08050094: .word 0x00002020\n"
    ".Ljp_08050098: .hword BLD_MODE_ALPHA | BLD_TARGET2_BG0 | BLD_TARGET2_BG1 | BLD_TARGET2_BG2 | BLD_TARGET2_BG3 | BLD_TARGET2_OBJ | BLD_TARGET2_BD, 8 | (8 << 8)\n"
    ".Ljp_0805009C:\n"
    "    cmp r0, #1\n"
    "    bne .Ljp_080500BE\n"
    "    movs r0, #0x98\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r7, r0\n"
    "    ldr r1, [r3]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    blt .Ljp_080500BE\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    ldr r0, [r1, #8]\n"
    "    ldr r2, [r0, #0x10]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    ".Ljp_080500BE:\n"
    "    ldr r2, [sp, #0xd8]\n"
    "    ldr r0, [r2, #8]\n"
    "    ldr r2, [r0, #0x10]\n"
    "    ldr r0, [sp, #0xd8]\n"
    "    ldr r1, [sp, #0xb0]\n"
    "    bl _call_via_r2\n"
    "    b .Ljp_0805010E\n"
    "\n"
    "    @ A long Thumb BL enters this block with the parent's r7 and stack.\n"
    "    @ It exits through the enclosing UI update's epilogue, not back to LR.\n"
    ".Ljp_ui_payload_inactive_exit:\n"
    "    ldrb r0, [r7]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #1\n"
    "    lsls r1, r0\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #7\n"
    "    adds r0, r3, #0\n"
    "    orrs r1, r0\n"
    "    ldr r4, [sp, #0x7c]\n"
    "    ldrh r0, [r4]\n"
    "    bics r0, r1\n"
    "    strh r0, [r4]\n"
    "    ldr r0, [r7, #4]\n"
    "    cmp r0, #1\n"
    "    bne .Ljp_0805010E\n"
    "    movs r5, #0x98\n"
    "    lsls r5, r5, #1\n"
    "    adds r3, r7, r5\n"
    "    ldr r1, [r3]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .Ljp_0805010E\n"
    "    ldr r6, [sp, #0xdc]\n"
    "    ldr r0, [r6, #8]\n"
    "    ldr r2, [r0, #0x14]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r3, #0\n"
    "    bl _call_via_r2\n"
    ".Ljp_0805010E:\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r1, .Ljp_08050124 @ =__vt_11UiTextInput\n"
    "    str r1, [sp]\n"
    "    add sp, #0xb8\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
    ".Ljp_08050124: .word __vt_11UiTextInput\n"
    "\n"
);

void UiStatePayload::Open()
{
    if (state == 0) {
        output.NextPage();
        if (mode != 1)
            commands.HardwareLinkedList::Append(&tile_copy);
        commands.HardwareLinkedList::Append(&window);
        unk_0c = 0;
    }
    if (state < 0)
        return;
    if (state > 2)
        return;
    state = 1;
}

void UiStatePayload::OpenImmediately()
{
    Open();
    state = 3;
    unk_0c = 9;
}

extern "C" void SetUiObjectStateTwoIfNonzero(void * object)
{
    UiObjectState * state = (UiObjectState *)object;

    if (state->state != 0)
    {
        state->state = 2;
    }
}

extern "C" void ClearUiObjectStateIfNonzero(void * object)
{
    UiObjectState * state = (UiObjectState *)object;

    if (state->state != 0)
    {
        state->state = 0;
    }
}

void UiStatePayload::SetText(char const * message, u16 speed,
    ScriptTextVariableStore * variables)
{
    if (state >= 0) {
        if (state <= 2)
            OpenImmediately();
        else if (state <= 6)
            output.NextPage();
    }
    SetUiTextStreamText(&text, message, variables);
    SetUiTextStreamSpeed(&text, speed);
    state = 4;
}

void UiStatePayload::SetChoices(char const * first, char const * second,
    char const * third, char const * fourth, char const * fifth, char const * sixth,
    ScriptTextVariableStore * variables)
{
    if (state >= 0) {
        if (state <= 2)
            OpenImmediately();
        else if (state <= 6)
            output.NextPage();
    }
    // Layouts 0..4 hold two through six choices. Four or more use two columns
    // and the shorter encoded-byte limit. Missing inner slots stay selectable.
    int layout = 4;
    u32 limit = 12;
    if (sixth == nullptr) {
        layout = 3;
        if (fifth == nullptr) {
            layout = 2;
            if (fourth == nullptr) {
                limit = 26;
                layout = 0;
                if (third != nullptr)
                    ++layout;
            }
        }
    }
    switch (layout) {
    default: layout = 0;
    case 4:
        if (sixth == nullptr || strlen(sixth) > limit)
            sixth = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
        // Fall through to validate every earlier optional slot.
    case 3:
        if (fifth == nullptr || strlen(fifth) > limit)
            fifth = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    case 2:
        if (fourth == nullptr || strlen(fourth) > limit)
            fourth = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    case 1:
        if (third == nullptr || strlen(third) > limit)
            third = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    case 0:
        break;
    }
    if (second == nullptr || strlen(second) > limit)
        second = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    if (first == nullptr || strlen(first) > limit)
        first = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    switch (layout) {
    case 4:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 6), sixth, variables);
    case 3:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 5), fifth, variables);
    case 2:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 4), fourth, variables);
    case 1:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 3), third, variables);
    case 0:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 2), second, variables);
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 1), first, variables);
        break;
    default:
        layout = 0;
    }
    choice_layout = layout;
    choice_index = 1;
    state = 6;
    InitializeIndexedResourceHandle(&choice_handle,
        &hand_cursor, 0);
}

void UiStatePayload::SetPromptChoices(char const * prompt, char const * first,
    char const * second, char const * third, char const * fourth,
    ScriptTextVariableStore * variables)
{
    if (prompt == nullptr || strlen(prompt) > 28)
        prompt = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    // Layouts 5..7 reserve the first row for the prompt and hold 2..4 choices.
    int layout = 7;
    u32 limit = 12;
    if (fourth == nullptr) {
        layout = 6;
        if (third == nullptr) {
            limit = 26;
            layout = 5;
        }
    }
    switch (layout) {
    default: layout = 5;
    case 7:
        if (fourth == nullptr || strlen(fourth) > limit)
            fourth = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    case 6:
        if (third == nullptr || strlen(third) > limit)
            third = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    case 5:
        break;
    }
    if (second == nullptr || strlen(second) > limit)
        second = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    if (first == nullptr || strlen(first) > limit)
        first = reinterpret_cast<char const *>(&gUiTextLayoutPositionTable);
    output.NextPage();
    UiTextLayoutPosition prompt_position = {0, 0, 0};
    RenderUiChoiceLabel(this, prompt_position, prompt, variables);
    switch (layout) {
    case 7:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 4), fourth, variables);
    case 6:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 3), third, variables);
    case 5:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 2), second, variables);
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, 1), first, variables);
        break;
    default:
        layout = 5;
    }
    choice_layout = layout;
    choice_index = 1;
    state = 6;
    InitializeIndexedResourceHandle(&choice_handle,
        &hand_cursor, 0);
}

UiTextLayoutPosition GetUiChoiceLayoutPosition(u32 layout, u32 selection)
{
    if (layout >= UI_TEXT_LAYOUT_VARIANT_COUNT)
        layout = 0;
    if (selection - 1 >= UI_TEXT_LAYOUT_SLOT_COUNT)
        selection = 1;
    // The leading table byte is also the parser's empty-string fallback.
    // A one-based choice index addresses the actual packed position bytes.
    return reinterpret_cast<UiTextLayoutPosition const *>(&gUiTextLayoutPositionTable)
        [layout * UI_TEXT_LAYOUT_SLOT_COUNT + selection];
}

void RenderUiChoiceLabel(UiStatePayload * payload, UiTextLayoutPosition const & position,
    char const * text, ScriptTextVariableStore * variables)
{
    SetUiChoiceOutputPosition(&payload->output, position.column, position.row);
    SetUiTextStreamText(&payload->text, text, variables);
    u32 phase;
    do {
        UiTextInput input;
        phase = UpdateUiTextStream(&payload->text, &payload->output, &input);
    } while (phase == 1);
}

i32 MoveUiChoiceSelection(u32 layout, i32 selection, UiChoiceKeyState keys)
{
    switch (layout) {
    case 0:
    case 5:
        if (keys.value & (UiChoiceKeyState::UP | UiChoiceKeyState::DOWN)) {
            switch (selection) {
            case 1: return 2;
            case 2: return 1;
            }
        } else if (keys.value & (UiChoiceKeyState::LEFT | UiChoiceKeyState::RIGHT)) {
            return selection;
        }
        break;
    case 1:
        if (keys.value & UiChoiceKeyState::DOWN) {
            switch (selection) {
            case 1: return 2;
            case 2: return 3;
            case 3: return 1;
            }
        } else if (keys.value & UiChoiceKeyState::UP) {
            switch (selection) {
            case 1: return 3;
            case 2: return 1;
            case 3: return 2;
            }
        } else if (keys.value & (UiChoiceKeyState::LEFT | UiChoiceKeyState::RIGHT)) {
            return selection;
        }
        break;
    case 6:
        if (keys.value & UiChoiceKeyState::DOWN) {
            switch (selection) {
            case 1: return 2;
            case 2: return 1;
            case 3: return 2;
            }
        } else if (keys.value & UiChoiceKeyState::UP) {
            switch (selection) {
            case 1: return 2;
            case 2: return 1;
            case 3: return 2;
            }
        } else if (keys.value & (UiChoiceKeyState::LEFT | UiChoiceKeyState::RIGHT)) {
            switch (selection) {
            case 1: return 3;
            case 2: return 3;
            case 3: return 1;
            }
        }
        break;
    case 2:
    case 7:
        if (keys.value & UiChoiceKeyState::DOWN) {
            switch (selection) {
            case 1: return 2;
            case 2: return 1;
            case 3: return 4;
            case 4: return 3;
            }
        } else if (keys.value & UiChoiceKeyState::UP) {
            switch (selection) {
            case 1: return 2;
            case 2: return 1;
            case 3: return 4;
            case 4: return 3;
            }
        } else if (keys.value & (UiChoiceKeyState::LEFT | UiChoiceKeyState::RIGHT)) {
            switch (selection) {
            case 1: return 3;
            case 2: return 4;
            case 3: return 1;
            case 4: return 2;
            }
        }
        break;
    case 3:
        if (keys.value & UiChoiceKeyState::DOWN) {
            switch (selection) {
            case 1: return 2;
            case 2: return 3;
            case 3: return 1;
            case 4: return 5;
            case 5: return 4;
            }
        } else if (keys.value & UiChoiceKeyState::UP) {
            switch (selection) {
            case 1: return 3;
            case 2: return 1;
            case 3: return 2;
            case 4: return 5;
            case 5: return 4;
            }
        } else if (keys.value & (UiChoiceKeyState::LEFT | UiChoiceKeyState::RIGHT)) {
            switch (selection) {
            case 1: return 4;
            case 2: return 5;
            case 3: return 5;
            case 4: return 1;
            case 5: return 2;
            }
        }
        break;
    case 4:
        if (keys.value & UiChoiceKeyState::DOWN) {
            switch (selection) {
            case 1: return 2;
            case 2: return 3;
            case 3: return 1;
            case 4: return 5;
            case 5: return 6;
            case 6: return 4;
            }
        } else if (keys.value & UiChoiceKeyState::UP) {
            switch (selection) {
            case 1: return 3;
            case 2: return 1;
            case 3: return 2;
            case 4: return 6;
            case 5: return 4;
            case 6: return 5;
            }
        } else if (keys.value & (UiChoiceKeyState::LEFT | UiChoiceKeyState::RIGHT)) {
            switch (selection) {
            case 1: return 4;
            case 2: return 5;
            case 3: return 6;
            case 4: return 1;
            case 5: return 2;
            case 6: return 3;
            }
        }
        break;
    }
    return 1;
}

asm_unified(
    ".text\n"
    "    .align 2, 0\n"
    "\n"
    "    .global ShowPortrait__14UiStatePayloadUi\n"
    "    .thumb_func\n"
    "ShowPortrait__14UiStatePayloadUi: @ 0x08050864\n"
    "    push {r4, r5, lr}\n"
    "    adds r4, r0, #0\n"
    "    adds r5, r1, #0\n"
    "    cmp r5, #0\n"
    "    blo .Ljp_08050876\n"
    "    bl GetUiPortraitCount\n"
    "    cmp r5, r0\n"
    "    blo .Ljp_0805087E\n"
    ".Ljp_08050876:\n"
    "    adds r0, r4, #0\n"
    "    bl ClearUiActionStateFlag01DC\n"
    "    b .Ljp_080508C2\n"
    ".Ljp_0805087E:\n"
    "    movs r0, #0xee\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r4, r0\n"
    "    ldrb r1, [r2]\n"
    "    lsls r0, r1, #0x1f\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0805089A\n"
    "    movs r1, #0xf0\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, r5\n"
    "    beq .Ljp_080508C2\n"
    "    b .Ljp_080508A0\n"
    ".Ljp_0805089A:\n"
    "    movs r0, #1\n"
    "    orrs r0, r1\n"
    "    strb r0, [r2]\n"
    ".Ljp_080508A0:\n"
    "    movs r1, #0xf2\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, r1\n"
    "    adds r1, r5, #0\n"
    "    bl Set__20UiPortraitGroupOwnerUi\n"
    "    movs r1, #0xf0\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, r1\n"
    "    str r5, [r0]\n"
    "    movs r0, #0xee\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r4, r0\n"
    "    ldrb r0, [r2]\n"
    "    movs r1, #2\n"
    "    orrs r0, r1\n"
    "    strb r0, [r2]\n"
    ".Ljp_080508C2:\n"
    "    pop {r4, r5}\n"
    "    pop {r0}\n"
    "    bx r0\n"
);

extern "C" void ClearUiActionStateFlag01DC(void * object)
{
    UiActionState * state = (UiActionState *)object;

    state->flags_01dc.active = 0;
}

void SetUiNameplateText(UiStatePayload * payload, char const * text)
{
    u32 remaining = text != nullptr ? strlen(text) : 0;
    if (remaining - 1 > UI_NAMEPLATE_TEXT_MAX_BYTES - 1) {
        ClearUiActionStateFlag01F0(payload);
        return;
    }
    char const * cursor = text;
    for (u32 index = 0; index < UI_NAMEPLATE_TILE_BUFFER_COUNT; ++index) {
        UnkUiSelectionTileBuffer * buffer = payload->nameplate_tiles + index;
        ClearUiNameplateBuffer(buffer);
        if (remaining != 0) {
            char part[UI_NAMEPLATE_CHUNK_BYTE_COUNT + 1];
            char * output = part;
            do {
                *output++ = *cursor++;
                --remaining;
            } while (remaining != 0 && output != part + UI_NAMEPLATE_CHUNK_BYTE_COUNT);
            *output = '\0';
            DrawUiNameplateBuffer(buffer, part);
        }
    }
    payload->nameplate_flags.active = 1;
    payload->nameplate_flags.changed = 1;
}

extern "C" void ClearUiActionStateFlag01F0(void * object)
{
    UiActionState * state = (UiActionState *)object;

    state->flags_01f0.active = 0;
}

void UiStatePayload::ShowHeartIndicator(u32 level)
{
    if (level >= heart_indicator_archive.GetEntryDescriptorCount()) {
        HideHeartIndicator();
        return;
    }
    heart_indicator_visible = 1;
    ResolveIndexedResourceHandle(&heart_indicator_handle, level);
}

void UiStatePayload::HideHeartIndicator()
{
    heart_indicator_visible = 0;
}

extern "C" UiStateByteParameters func_08050C70()
{
    UiStateByteParameters result;
    std::fill(result.Begin(), result.End(), static_cast<u8>(0));
    result[2] = 1;
    result[3] = 21;
    result[7] = 1;
    return result;
}

extern "C" UiStateByteValue func_08050CB0()
{
    return UiStateByteValue(3);
}


UiStateOwner::UiStateOwner(u32 arg_1, u32 arg_2, u32 arg_3, u32 arg_4,
    ObjTileCollection const & shared, ObjPaletteCollection const & resources)
{
    value = new UiStatePayload(arg_1, arg_2, arg_3, arg_4, shared, resources);
}

UiStateOwner::~UiStateOwner()
{
    delete value;
}

i32 UiStateOwner::GetState() const
{
    return value->state;
}

i32 UiStateOwner::Update(HardwareInputState * state,
    HardwareSpriteBufferState * sprites, HardwareDisplayState * display,
    HardwareLinkedList * links, HardwareInterruptList * manager, HardwareMusicPlayerSlot * music) const
{
    return value->Update(state, sprites, display, links, manager, music);
}

EC void func_08050D5C(UiStateOwner const * object)
{
    object->value->Open();
}

EC void func_08050D68(UiStateOwner const * object)
{
    object->value->OpenImmediately();
}

EC void func_08050D74(void * const * object)
{
    SetUiObjectStateTwoIfNonzero(*object);
}

EC void func_08050D80(void * const * object)
{
    ClearUiObjectStateIfNonzero(*object);
}

EC void func_08050D8C(void * const * object, char const * text)
{
    static_cast<UiStatePayload *>(*object)->SetText(
        text, 0x100, nullptr);
}

EC void func_08050DA0(UiStateOwner const * object, char const * text,
    ScriptTextVariableStore * variables)
{
    object->value->SetText(text, 0x100, variables);
}

EC void func_08050DB4(UiStateOwner const * object, char const * text, u16 speed)
{
    object->value->SetText(text, speed, nullptr);
}

EC void func_08050DC8(void * const * object, u32 arg_r1, u16 arg_r2,
    u32 arg_r3)
{
    static_cast<UiStatePayload *>(*object)->SetText(
        reinterpret_cast<char const *>(arg_r1), arg_r2,
        reinterpret_cast<ScriptTextVariableStore *>(arg_r3));
}

u8 UiStateOwner::DisableResume() const
{
    u8 const previous = value->allow_resume;
    value->allow_resume = 0;
    return previous;
}

u8 UiStateOwner::EnableResume() const
{
    u8 const previous = value->allow_resume;
    value->allow_resume = 1;
    return previous;
}

u32 UiStateOwner::GetChoiceResult() const
{
    if (value->state == 6)
        return 0;
    return value->choice_index;
}

EC void func_08050E0C(UiStateOwner const * object, char const * first, char const * second,
    char const * third, char const * fourth, char const * fifth, char const * sixth,
    ScriptTextVariableStore * variables)
{
    object->value->SetChoices(first, second, third, fourth, fifth, sixth, variables);
}

EC void func_08050E30(UiStateOwner const * object, char const * prompt, char const * first,
    char const * second, char const * third, char const * fourth,
    ScriptTextVariableStore * variables)
{
    object->value->SetPromptChoices(prompt, first, second, third, fourth, variables);
}

void UiStateOwner::ShowPortrait(u32 index) const
{
    value->ShowPortrait(index);
}

EC void func_08050E5C(void * const * object)
{
    ClearUiActionStateFlag01DC(*object);
}

EC void func_08050E68(void * const * object, char const * text)
{
    SetUiNameplateText(static_cast<UiStatePayload *>(*object), text);
}

EC void func_08050E74(void * const * object)
{
    ClearUiActionStateFlag01F0(*object);
}

void UiStateOwner::ShowHeartIndicator(u32 level) const
{
    value->ShowHeartIndicator(level);
}

void UiStateOwner::HideHeartIndicator() const
{
    value->HideHeartIndicator();
}

EC u32 ClearUiStateLowFlags(UiStateOwner const & object, u32 const flag_mask)
{
    UiStatePayload * const data = object.value;
    u32 const old_flags = data->low_flags.low;
    data->low_flags.low &= ~flag_mask;
    return old_flags;
}

EC u32 SetUiStateLowFlags(UiStateOwner const & object, u32 const flag_mask)
{
    UiStatePayload * const data = object.value;
    u32 const old_flags = data->low_flags.low;
    data->low_flags.low |= flag_mask;
    return old_flags;
}

// Keep the native text/table/pointer order. Definitions follow their consumers
// so the old compiler retains accesses through the named pointer/count objects.

UiTextLayoutPositionTable const gUiTextLayoutPositionTable = {
    0x00,
    {
        { 0x08, 0x09, 0x00, 0x00, 0x00, 0x00 },
        { 0x08, 0x09, 0x0A, 0x00, 0x00, 0x00 },
        { 0x08, 0x09, 0x40, 0x41, 0x00, 0x00 },
        { 0x08, 0x09, 0x0A, 0x40, 0x41, 0x00 },
        { 0x08, 0x09, 0x0A, 0x40, 0x41, 0x42 },
        { 0x09, 0x0A, 0x00, 0x00, 0x00, 0x00 },
        { 0x09, 0x0A, 0x41, 0x00, 0x00, 0x00 },
        { 0x09, 0x0A, 0x41, 0x42, 0x00, 0x00 },
    },
};

u8 const * const gUiSharedTiles = gUnk_UiSharedResourceData_000;
u32 const gUiSharedTileByteCount = UI_SHARED_TILE_BYTES;
u8 const * const gUiSharedPalette = gUnk_UiSharedResourceData_001;
u32 const gUiSharedPaletteByteCount = UI_SHARED_PALETTE_BYTES;
