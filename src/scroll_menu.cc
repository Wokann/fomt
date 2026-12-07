#include "hardware_blend.hh"
#include "scroll_menu.hh"
// Native menu/page drawing contains the same real descriptor queue expansion.
#include "hardware_dma_queue.hh"

#include "new_game_ui.hh"
#include "ui_state.hh"
#include "ui_text_window_border.hh"

extern u8 const gUiNavigationArrowArchive[];

inline ScrollMenuSprite::ScrollMenuSprite(IndexedResourceProvider * provider, u32 index, i16 x, i16 y)
    : x(x), y(y), handle(provider, index, 0x100), visible(0) {}

ScrollMenu::ScrollMenu(u8 select_exit)
    : HardwareContext(), page(nullptr), archive(gUiNavigationArrowArchive),
      scroll_up(&archive, 0, 232, 24), scroll_down(&archive, 1, 232, 152),
      next_page(&archive, 2, 232, 8), previous_page(&archive, 3, 0, 8),
      allow_select_exit(select_exit)
{
    EnableHardwareForcedBlank(this);
    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->SetBackgroundFlags(1, 0x1E41);
    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->SetBackgroundFlags(2, 0x1D40);
    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->SetBackgroundFlags(3, 0x3F42);
    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->SetBackgroundFlags(0, 0x1C48);
    FillHardwareDma3(~0u, reinterpret_cast<void *>(BG_SCREEN_ADDR(28)), 4 * BG_SCREEN_SIZE);
    FillHardwareDma3(0, reinterpret_cast<void *>(VRAM + 1023 * TILE_SIZE_4BPP), TILE_SIZE_4BPP);
    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->SetDisplayFlags(0x1F40);
    CopyHardwareDma3(gUiSharedTiles, reinterpret_cast<void *>(VRAM), gUiSharedTileByteCount);
    FillHardwareDma3(0x00030003, reinterpret_cast<void *>(BG_SCREEN_ADDR(31)), BG_SCREEN_SIZE);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->background_scroll[3][1], 0);
    DrawUiTextWindowBorder(reinterpret_cast<u16 *>(BG_SCREEN_ADDR(29)), 0, 29, 30, 3, 0, 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->background_scroll[2][1], 488);
    FillHardwareDma3(0, reinterpret_cast<void *>(BG_CHAR_ADDR(2)), TILE_SIZE_4BPP);
    FillHardwareDma3(0, reinterpret_cast<void *>(BG_SCREEN_ADDR(28)), BG_SCREEN_SIZE);
    Fill2DGfxTilemapRect(reinterpret_cast<u16 *>(BG_SCREEN_ADDR(28)) + 4, 1, 22, 2, 0, 32);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->background_scroll[0][1], 0xFFFC);
    u8 const * palette = gUiSharedPalette;
    CopyHardwareDma3(palette, reinterpret_cast<void *>(BG_PLTT), PLTT_SIZE_4BPP);
    CopyHardwareDma3(palette, reinterpret_cast<void *>(OBJ_PLTT), PLTT_SIZE_4BPP);

    UiSpriteGlyphBuffer glyph;
    for (i32 index = 0; index < 10; ++index) {
        glyph.DrawCharacter(0, 0, gScrollMenuDigitGlyphs[index]);
        CopyHardwareDma3(glyph.TileData(), reinterpret_cast<void *>(VRAM + 0x2400 + index * sizeof(glyph.tiles)), sizeof(glyph.tiles));
    }
    IndexedResourceGroupResult group = previous_page.handle.GetGroupData();
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        group.palettes.GetData(), reinterpret_cast<void *>(OBJ_PLTT), group.palettes.GetByteCount());
}

static inline i16 GetScrollMenuBottomOffset(ScrollState const & scroll)
{
    i32 limit = scroll.bottom_limit;
    return limit - 160;
}

void UpdateScrollMenu(ScrollMenu * menu)
{
    i32 limit = GetScrollMenuBottomOffset(*menu->page.Get()->scroll.value);
    menu->scroll_down.visible = (menu->page.Get()->scroll_position < limit);
    menu->scroll_up.visible = (menu->page.Get()->scroll_position > 0);

    IndexedResourceSpriteParameters parameters;
    UpdateIndexedResourceHandle(&menu->previous_page.handle);
    IndexedResourceGroupResult previous = menu->previous_page.handle.GetGroupData();
    parameters = menu->previous_page.parameters;
    parameters.x = menu->previous_page.x;
    parameters.y = menu->previous_page.y;
    parameters.palette_offset = 0;
    parameters.tile_offset = 0;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(menu)),
        previous.sprites.Data(), previous.sprites.Count(), &parameters);
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(menu)),
        previous.tiles.GetData(), reinterpret_cast<void *>(OBJ_VRAM0), previous.tiles.GetByteCount());

    UpdateIndexedResourceHandle(&menu->next_page.handle);
    IndexedResourceGroupResult next = menu->next_page.handle.GetGroupData();
    parameters = menu->next_page.parameters;
    parameters.x = menu->next_page.x;
    parameters.y = menu->next_page.y;
    parameters.palette_offset = 0;
    parameters.tile_offset = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(menu)),
        next.sprites.Data(), next.sprites.Count(), &parameters);
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(menu)),
        next.tiles.GetData(), reinterpret_cast<void *>(OBJ_VRAM0 + TILE_SIZE_4BPP), next.tiles.GetByteCount());

    UpdateIndexedResourceHandle(&menu->scroll_up.handle);
    if (menu->scroll_up.visible) {
        IndexedResourceGroupResult group = menu->scroll_up.handle.GetGroupData();
        parameters = menu->scroll_up.parameters;
        parameters.x = menu->scroll_up.x;
        parameters.y = menu->scroll_up.y;
        parameters.palette_offset = 0;
        parameters.tile_offset = 2;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(menu)),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(menu)),
            group.tiles.GetData(), reinterpret_cast<void *>(OBJ_VRAM0 + 2 * TILE_SIZE_4BPP), group.tiles.GetByteCount());
    }
    UpdateIndexedResourceHandle(&menu->scroll_down.handle);
    if (menu->scroll_down.visible) {
        IndexedResourceGroupResult group = menu->scroll_down.handle.GetGroupData();
        parameters = menu->scroll_down.parameters;
        parameters.x = menu->scroll_down.x;
        parameters.y = menu->scroll_down.y;
        parameters.palette_offset = 0;
        // This zero term preserves agbcp's allocation order for the arrow addresses.
        parameters.tile_offset = 3 + (((static_cast<u32>(parameters.x) & static_cast<u32>(parameters.y)) % 8u) / 8u);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(menu)),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(menu)),
            group.tiles.GetData(), reinterpret_cast<void *>(OBJ_VRAM0 + 3 * TILE_SIZE_4BPP), group.tiles.GetByteCount());
    }
    menu->page.Get()->Draw();
}

static inline u32 GetRepeatedPageDirection(u32 keys)
{
    u8 const rightward = static_cast<u8>(keys) >> 4;
    u32 direction = 1;
    direction &= ~rightward;
    return direction;
}

void RunScrollMenu(ScrollMenu * menu)
{
    GetHardwareDisplayState(reinterpret_cast<void * const *>(&menu->state))->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(reinterpret_cast<void * const *>(&menu->state)));
    blend.blend.Begin(0x889, 1, 1);
    GetHardwareCommandList(reinterpret_cast<void * const *>(&menu->state))->Append(&blend);
    u32 exiting = 0;
    i32 position = GetScrollMenuPosition(menu) << 4;
    for (;;) {
        UpdateHardwareFrame(menu);
        UpdateHardwareInput(reinterpret_cast<void * const *>(&menu->state));
        HardwareKeySnapshot held;
        held.value = GetHardwareHeldKeys(reinterpret_cast<void * const *>(&menu->state));
        u32 pressed = GetHardwarePressedKeys(reinterpret_cast<void * const *>(&menu->state));
        HardwareKeySnapshot repeated;
        repeated.value = GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(&menu->state));
        if (!blend.IsLinked()) {
            if (exiting)
                return;
            if (pressed & B_BUTTON) {
                exiting = 1;
                blend.blend.End(0x889, 1, 1);
                GetHardwareCommandList(reinterpret_cast<void * const *>(&menu->state))->Append(&blend);
            } else if (menu->allow_select_exit && (pressed & SELECT_BUTTON)) {
                exiting = 1;
                blend.blend.End(0x889, 1, 1);
                GetHardwareCommandList(reinterpret_cast<void * const *>(&menu->state))->Append(&blend);
            }
        }
        u32 const up = reinterpret_cast<u8 const *>(&held.value)[0] & DPAD_UP;
        u8 const * const held_bytes = reinterpret_cast<u8 const *>(&held.value);
        u8 const * const up_keys = held_bytes;
        if (up) {
            if (position > 0) {
                if (up_keys[1] & (R_BUTTON >> 8))
                    position -= 0x80;
                else if (up_keys[1] & (L_BUTTON >> 8))
                    position -= 8;
                else
                    position -= 0x40;
            }
            if (position < 0)
                position = 0;
            SetScrollMenuPosition(menu, position >> 4);
        } else if (held_bytes[0] & DPAD_DOWN) {
            i32 bottom = GetScrollMenuBottomOffset(*menu->page->scroll.value);
            if ((position >> 4) < bottom) {
                if (held_bytes[1] & (R_BUTTON >> 8))
                    position += 0x80;
                else if (held_bytes[1] & (L_BUTTON >> 8))
                    position += 8;
                else
                    position += 0x40;
            }
            if ((position >> 4) > bottom)
                position = bottom << 4;
            SetScrollMenuPosition(menu, position >> 4);
        } else {
            u32 right = repeated.value << 27;
            u32 left = repeated.value << 26;
            if ((right >> 31) != (left >> 31)) {
                menu->ChangePage(GetRepeatedPageDirection(repeated.value));
                position = GetScrollMenuPosition(menu) << 4;
            }
        }
        UpdateScrollMenu(menu);
    }
}

void ClearScrollMenuPage(ScrollMenu * menu)
{
    menu->page = nullptr;
}


void SetScrollMenuPage(ScrollMenu * menu, ScrollMenuPageOwner page)
{
    menu->page = page;
}

void SetScrollMenuPosition(ScrollMenu * context, i32 scroll_position)
{
    context->page->scroll_position = scroll_position;
}

i32 GetScrollMenuPosition(ScrollMenu const * context)
{
    return context->page->scroll_position;
}

ScrollMenuPage::ScrollMenuPage(ScrollMenu * owner, u32 page_context, u32 rows,
    char const * text)
    : menu(owner),
      scroll(new ScrollState(rows, GetHardwareCommandList(reinterpret_cast<void * const *>(owner)),
          GetHardwareDisplayState(reinterpret_cast<void * const *>(owner)),
          reinterpret_cast<u8 *>(BG_SCREEN_ADDR(30)))),
      context(page_context), scroll_position(0)
{
    title.Clear();
    u32 length = strlen(text);
#if defined(REGION_JP)
    title.DrawString((22 - length) * 4, 0, text);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    if ((length & 1) == 0)
        title.DrawString((22 - length) * 4, 0, text);
    else
        title.DrawString((21 - length) * 4, 0, text);
#endif
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(reinterpret_cast<void * const *>(owner)),
        title.TileData(), reinterpret_cast<void *>(BG_CHAR_ADDR(2) + TILE_SIZE_4BPP), title.TileBytes());
}

ScrollMenuPage::~ScrollMenuPage()
{
}

asm_unified(
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    ".text\n"
    "    .global Draw__14ScrollMenuPage\n"
    "    .thumb_func\n"
    "Draw__14ScrollMenuPage: @ 0x08076AE0\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x74\n"
    "    mov sl, r0\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    "    ldr r1, .Ljp_08076B10\n"
    "    add r1, sl\n"
    "    ldr r0, [r1, #4]\n"
    "    ldr r2, [r1]\n"
    "    subs r0, r0, r2\n"
    "    asrs r4, r0, #4\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08076B2C\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r2, r1]\n"
    "    adds r0, #0x30\n"
    "    movs r3, #0xb2\n"
    "    lsls r3, r3, #3\n"
    "    add r3, sl\n"
    "    b .Ljp_08076B24\n"
    "    .align 2, 0\n"
    ".Ljp_08076B10: .word 0x00000594\n"
    ".Ljp_08076B14:\n"
    "    adds r2, #0x10\n"
    "    movs r6, #1\n"
    "    add r8, r6\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08076B2C\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r2, r7]\n"
    "    adds r0, #0x30\n"
    ".Ljp_08076B24:\n"
    "    movs r5, #0\n"
    "    ldrsh r1, [r3, r5]\n"
    "    cmp r0, r1\n"
    "    blt .Ljp_08076B14\n"
    ".Ljp_08076B2C:\n"
    "    movs r6, #0\n"
    "    str r6, [sp, #0x40]\n"
    "    ldr r0, .Ljp_08076BD8\n"
    "    add r0, sl\n"
    "    ldr r1, [r0, #4]\n"
    "    ldr r0, [r0]\n"
    "    subs r1, r1, r0\n"
    "    asrs r1, r1, #4\n"
    "    cmp r8, r1\n"
    "    blo .Ljp_08076B42\n"
    "    b .Ljp_08076E36\n"
    ".Ljp_08076B42:\n"
    "    ldr r7, .Ljp_08076BD8\n"
    "    add r7, sl\n"
    "    str r7, [sp, #0x44]\n"
    ".Ljp_08076B48:\n"
    "    ldr r1, [sp, #0x44]\n"
    "    ldr r0, [r1]\n"
    "    mov r2, r8\n"
    "    lsls r1, r2, #4\n"
    "    adds r0, r0, r1\n"
    "    movs r3, #0\n"
    "    ldrsh r2, [r0, r3]\n"
    "    movs r0, #0xb2\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    movs r4, #0\n"
    "    ldrsh r0, [r0, r4]\n"
    "    adds r0, #0xa0\n"
    "    mov r5, r8\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0x5c]\n"
    "    str r1, [sp, #0x60]\n"
    "    cmp r2, r0\n"
    "    ble .Ljp_08076B70\n"
    "    b .Ljp_08076E22\n"
    ".Ljp_08076B70:\n"
    "    ldr r6, [sp, #0x40]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, #0x20\n"
    "    str r0, [sp, #0x48]\n"
    "    adds r6, #2\n"
    "    str r6, [sp, #0x4c]\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    bl GetHardwareDmaQueue\n"
    "    ldr r2, [sp, #0x44]\n"
    "    ldr r1, [r2]\n"
    "    ldr r3, [sp, #0x60]\n"
    "    adds r1, r1, r3\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, [r1, #8]\n"
    "    ldr r4, [sp, #0x48]\n"
    "    lsls r2, r4, #5\n"
    "    ldr r6, .Ljp_08076BDC\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x10\n"
    "    movs r3, #0x80\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    mov r7, sp\n"
    "    adds r7, #0x10\n"
    "    str r7, [sp, #0x50]\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .Ljp_08076BE0\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08076BBE\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #0x10\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076BBE:\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    ldr r5, [sp, #0x4c]\n"
    "    lsls r5, r5, #5\n"
    "    mov r8, r5\n"
    "    mov r6, sp\n"
    "    adds r6, #0x30\n"
    "    str r6, [sp, #0x64]\n"
    "    ldr r7, [sp, #0x40]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x68]\n"
    "    b .Ljp_08076CBC\n"
    "    .align 2, 0\n"
    ".Ljp_08076BD8: .word 0x00000594\n"
    ".Ljp_08076BDC: .word OBJ_VRAM0\n"
    ".Ljp_08076BE0:\n"
    "    str r1, [sp, #0x6c]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x24]\n"
    "    ldr r0, [r5]\n"
    "    subs r0, r1, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x20]\n"
    "    add r1, sp, #0x24\n"
    "    add r0, sp, #0x20\n"
    "    cmp r4, #1\n"
    "    bhs .Ljp_08076BF8\n"
    "    adds r0, r1, #0\n"
    ".Ljp_08076BF8:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08076C16\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sb, r4\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08076C1A\n"
    "    mov r0, sb\n"
    "    bl RetryMemoryAllocation\n"
    "    b .Ljp_08076C1A\n"
    ".Ljp_08076C16:\n"
    "    movs r0, #0\n"
    "    mov sb, r0\n"
    ".Ljp_08076C1A:\n"
    "    adds r4, r0, #0\n"
    "    str r4, [sp, #0x70]\n"
    "    ldr r2, [r5]\n"
    "    adds r3, r4, #0\n"
    "    mov r4, r8\n"
    "    adds r4, #1\n"
    "    str r4, [sp, #0x5c]\n"
    "    ldr r6, [sp, #0x4c]\n"
    "    lsls r6, r6, #5\n"
    "    mov r8, r6\n"
    "    mov r7, sp\n"
    "    adds r7, #0x30\n"
    "    str r7, [sp, #0x64]\n"
    "    ldr r0, [sp, #0x40]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x68]\n"
    "    ldr r1, [sp, #0x6c]\n"
    "    cmp r2, r1\n"
    "    beq .Ljp_08076C5A\n"
    ".Ljp_08076C40:\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08076C50\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076C50:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x6c]\n"
    "    cmp r2, r0\n"
    "    bne .Ljp_08076C40\n"
    ".Ljp_08076C5A:\n"
    "    adds r4, r3, #0\n"
    "    ldr r0, [sp, #0x24]\n"
    "    cmp r0, #1\n"
    "    bne .Ljp_08076C76\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08076C72\n"
    "    adds r0, r4, #0\n"
    "    ldr r1, [sp, #0x50]\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076C72:\n"
    "    adds r4, #0x10\n"
    "    b .Ljp_08076C98\n"
    ".Ljp_08076C76:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r4, #0\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08076C96\n"
    ".Ljp_08076C7E:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08076C8E\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x50]\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076C8E:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .Ljp_08076C7E\n"
    ".Ljp_08076C96:\n"
    "    adds r4, r2, #0\n"
    ".Ljp_08076C98:\n"
    "    ldr r2, [r5, #4]\n"
    "    ldr r0, [r5]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .Ljp_08076CA8\n"
    ".Ljp_08076CA2:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .Ljp_08076CA2\n"
    ".Ljp_08076CA8:\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08076CB0\n"
    "    bl free\n"
    ".Ljp_08076CB0:\n"
    "    ldr r0, [sp, #0x70]\n"
    "    add r0, sb\n"
    "    ldr r7, [sp, #0x70]\n"
    "    str r7, [r5]\n"
    "    str r4, [r5, #4]\n"
    "    str r0, [r5, #0xc]\n"
    ".Ljp_08076CBC:\n"
    "    mov r1, sl\n"
    "    ldr r0, [r1]\n"
    "    bl GetHardwareDmaQueue\n"
    "    ldr r2, [sp, #0x44]\n"
    "    ldr r1, [r2]\n"
    "    ldr r3, [sp, #0x60]\n"
    "    adds r1, r1, r3\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, [r1, #0xc]\n"
    "    ldr r2, .Ljp_08076D00\n"
    "    add r2, r8\n"
    "    add r0, sp, #0x10\n"
    "    movs r3, #0x20\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    add r4, sp, #0x10\n"
    "    mov sb, r4\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .Ljp_08076D04\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08076CF8\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #0x10\n"
    "    ldm r1!, {r2, r6, r7}\n"
    "    stm r0!, {r2, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076CF8:\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .Ljp_08076DCA\n"
    "    .align 2, 0\n"
    ".Ljp_08076D00: .word OBJ_PLTT\n"
    ".Ljp_08076D04:\n"
    "    str r1, [sp, #0x6c]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x2c]\n"
    "    ldr r0, [r5]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x28]\n"
    "    add r1, sp, #0x2c\n"
    "    add r0, sp, #0x28\n"
    "    cmp r4, #1\n"
    "    bhs .Ljp_08076D1E\n"
    "    adds r0, r1, #0\n"
    ".Ljp_08076D1E:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08076D3C\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08076D40\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .Ljp_08076D40\n"
    ".Ljp_08076D3C:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".Ljp_08076D40:\n"
    "    adds r4, r0, #0\n"
    "    str r4, [sp, #0x70]\n"
    "    ldr r2, [r5]\n"
    "    adds r3, r4, #0\n"
    "    ldr r4, [sp, #0x6c]\n"
    "    cmp r2, r4\n"
    "    beq .Ljp_08076D68\n"
    ".Ljp_08076D4E:\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08076D5E\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076D5E:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r6, [sp, #0x6c]\n"
    "    cmp r2, r6\n"
    "    bne .Ljp_08076D4E\n"
    ".Ljp_08076D68:\n"
    "    adds r4, r3, #0\n"
    "    ldr r0, [sp, #0x2c]\n"
    "    cmp r0, #1\n"
    "    bne .Ljp_08076D84\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08076D80\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076D80:\n"
    "    adds r4, #0x10\n"
    "    b .Ljp_08076DA6\n"
    ".Ljp_08076D84:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r4, #0\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08076DA4\n"
    ".Ljp_08076D8C:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08076D9C\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076D9C:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .Ljp_08076D8C\n"
    ".Ljp_08076DA4:\n"
    "    adds r4, r2, #0\n"
    ".Ljp_08076DA6:\n"
    "    ldr r2, [r5, #4]\n"
    "    ldr r0, [r5]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .Ljp_08076DB6\n"
    ".Ljp_08076DB0:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .Ljp_08076DB0\n"
    ".Ljp_08076DB6:\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08076DBE\n"
    "    bl free\n"
    ".Ljp_08076DBE:\n"
    "    ldr r0, [sp, #0x70]\n"
    "    add r0, r8\n"
    "    ldr r1, [sp, #0x70]\n"
    "    str r1, [r5]\n"
    "    str r4, [r5, #4]\n"
    "    str r0, [r5, #0xc]\n"
    ".Ljp_08076DCA:\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2]\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r4, r0, #0\n"
    "    ldr r3, [sp, #0x44]\n"
    "    ldr r1, [r3]\n"
    "    ldr r5, [sp, #0x60]\n"
    "    adds r1, r1, r5\n"
    "    movs r6, #0\n"
    "    ldrsh r2, [r1, r6]\n"
    "    movs r0, #0xb2\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r0, r7]\n"
    "    subs r2, r2, r0\n"
    "    ldr r1, [r1, #4]\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    str r0, [sp]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #4]\n"
    "    str r0, [sp, #8]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0xc]\n"
    "    ldr r0, [sp, #0x64]\n"
    "    ldr r3, [sp, #0x48]\n"
    "    bl InitializeMosaicSpriteOam\n"
    "    ldrb r2, [r4]\n"
    "    cmp r2, #0x7f\n"
    "    bhi .Ljp_08076E1E\n"
    "    lsls r1, r2, #3\n"
    "    adds r1, #4\n"
    "    adds r1, r4, r1\n"
    "    ldr r0, [sp, #0x30]\n"
    "    str r0, [r1]\n"
    "    ldr r3, [sp, #0x64]\n"
    "    ldrh r0, [r3, #4]\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r2, #1\n"
    "    strb r0, [r4]\n"
    ".Ljp_08076E1E:\n"
    "    ldr r4, [sp, #0x68]\n"
    "    str r4, [sp, #0x40]\n"
    ".Ljp_08076E22:\n"
    "    ldr r5, [sp, #0x5c]\n"
    "    mov r8, r5\n"
    "    ldr r6, [sp, #0x44]\n"
    "    ldr r0, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    subs r0, r0, r1\n"
    "    asrs r0, r0, #4\n"
    "    cmp r8, r0\n"
    "    bhs .Ljp_08076E36\n"
    "    b .Ljp_08076B48\n"
    ".Ljp_08076E36:\n"
    "    movs r7, #0\n"
    "    mov r8, r7\n"
    "    ldr r1, .Ljp_08076E5C\n"
    "    add r1, sl\n"
    "    ldr r0, [r1, #4]\n"
    "    ldr r2, [r1]\n"
    "    subs r0, r0, r2\n"
    "    asrs r4, r0, #4\n"
    "    cmp r8, r4\n"
    "    blo .Ljp_08076E4C\n"
    "    b .Ljp_08076FD8\n"
    ".Ljp_08076E4C:\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r2, r1]\n"
    "    adds r0, #0x30\n"
    "    movs r3, #0xb2\n"
    "    lsls r3, r3, #3\n"
    "    add r3, sl\n"
    "    b .Ljp_08076E70\n"
    "    .align 2, 0\n"
    ".Ljp_08076E5C: .word 0x000005A4\n"
    ".Ljp_08076E60:\n"
    "    adds r2, #0x10\n"
    "    movs r6, #1\n"
    "    add r8, r6\n"
    "    cmp r8, r4\n"
    "    bhs .Ljp_08076E78\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r2, r7]\n"
    "    adds r0, #0x30\n"
    ".Ljp_08076E70:\n"
    "    movs r5, #0\n"
    "    ldrsh r1, [r3, r5]\n"
    "    cmp r0, r1\n"
    "    blt .Ljp_08076E60\n"
    ".Ljp_08076E78:\n"
    "    ldr r0, .Ljp_08076EF8\n"
    "    add r0, sl\n"
    "    ldr r1, [r0, #4]\n"
    "    ldr r0, [r0]\n"
    "    subs r1, r1, r0\n"
    "    asrs r1, r1, #4\n"
    "    cmp r8, r1\n"
    "    blo .Ljp_08076E8A\n"
    "    b .Ljp_08076FD8\n"
    ".Ljp_08076E8A:\n"
    "    ldr r6, .Ljp_08076EF8\n"
    "    add r6, sl\n"
    "    str r6, [sp, #0x54]\n"
    ".Ljp_08076E90:\n"
    "    ldr r7, [sp, #0x54]\n"
    "    ldr r0, [r7]\n"
    "    mov r1, r8\n"
    "    lsls r4, r1, #4\n"
    "    adds r0, r0, r4\n"
    "    movs r2, #0\n"
    "    ldrsh r1, [r0, r2]\n"
    "    movs r0, #0xb2\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    movs r3, #0\n"
    "    ldrsh r0, [r0, r3]\n"
    "    adds r0, #0xa0\n"
    "    mov r5, r8\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0x5c]\n"
    "    cmp r1, r0\n"
    "    ble .Ljp_08076EB6\n"
    "    b .Ljp_08076FC4\n"
    ".Ljp_08076EB6:\n"
    "    mov r6, sl\n"
    "    ldr r0, [r6]\n"
    "    bl GetHardwareDmaQueue\n"
    "    ldr r3, [r7]\n"
    "    adds r3, r3, r4\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, [r3, #4]\n"
    "    ldr r2, [r3, #8]\n"
    "    ldr r3, [r3, #0xc]\n"
    "    add r0, sp, #0x10\n"
    "    bl __21DmaTransferDescriptorPCvPvUi\n"
    "    mov r7, sp\n"
    "    adds r7, #0x10\n"
    "    str r7, [sp, #0x58]\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .Ljp_08076EFC\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_08076EEE\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #0x10\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076EEE:\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .Ljp_08076FC4\n"
    "    .align 2, 0\n"
    ".Ljp_08076EF8: .word 0x000005A4\n"
    ".Ljp_08076EFC:\n"
    "    str r1, [sp, #0x6c]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x3c]\n"
    "    ldr r0, [r5]\n"
    "    adds r6, r1, #0\n"
    "    subs r0, r6, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x38]\n"
    "    add r1, sp, #0x3c\n"
    "    add r0, sp, #0x38\n"
    "    cmp r4, #1\n"
    "    bhs .Ljp_08076F16\n"
    "    adds r0, r1, #0\n"
    ".Ljp_08076F16:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08076F34\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sb, r4\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08076F38\n"
    "    mov r0, sb\n"
    "    bl RetryMemoryAllocation\n"
    "    b .Ljp_08076F38\n"
    ".Ljp_08076F34:\n"
    "    movs r0, #0\n"
    "    mov sb, r0\n"
    ".Ljp_08076F38:\n"
    "    adds r4, r0, #0\n"
    "    str r4, [sp, #0x70]\n"
    "    ldr r2, [r5]\n"
    "    adds r3, r4, #0\n"
    "    mov r7, r8\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x5c]\n"
    "    b .Ljp_08076F5C\n"
    ".Ljp_08076F48:\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08076F58\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076F58:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    ".Ljp_08076F5C:\n"
    "    ldr r0, [sp, #0x6c]\n"
    "    cmp r2, r0\n"
    "    bne .Ljp_08076F48\n"
    "    adds r4, r3, #0\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r0, #1\n"
    "    bne .Ljp_08076F7E\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_08076F7A\n"
    "    adds r0, r4, #0\n"
    "    ldr r1, [sp, #0x58]\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076F7A:\n"
    "    adds r4, #0x10\n"
    "    b .Ljp_08076FA0\n"
    ".Ljp_08076F7E:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r4, #0\n"
    "    cmp r3, #0\n"
    "    beq .Ljp_08076F9E\n"
    ".Ljp_08076F86:\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_08076F96\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x58]\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".Ljp_08076F96:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .Ljp_08076F86\n"
    ".Ljp_08076F9E:\n"
    "    adds r4, r2, #0\n"
    ".Ljp_08076FA0:\n"
    "    ldr r2, [r5, #4]\n"
    "    ldr r0, [r5]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .Ljp_08076FB0\n"
    ".Ljp_08076FAA:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .Ljp_08076FAA\n"
    ".Ljp_08076FB0:\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08076FB8\n"
    "    bl free\n"
    ".Ljp_08076FB8:\n"
    "    ldr r0, [sp, #0x70]\n"
    "    add r0, sb\n"
    "    ldr r7, [sp, #0x70]\n"
    "    str r7, [r5]\n"
    "    str r4, [r5, #4]\n"
    "    str r0, [r5, #0xc]\n"
    ".Ljp_08076FC4:\n"
    "    ldr r0, [sp, #0x5c]\n"
    "    mov r8, r0\n"
    "    ldr r1, [sp, #0x54]\n"
    "    ldr r0, [r1, #4]\n"
    "    ldr r1, [r1]\n"
    "    subs r0, r0, r1\n"
    "    asrs r0, r0, #4\n"
    "    cmp r8, r0\n"
    "    bhs .Ljp_08076FD8\n"
    "    b .Ljp_08076E90\n"
    ".Ljp_08076FD8:\n"
    "    mov r2, sl\n"
    "    ldr r0, [r2, #4]\n"
    "    movs r1, #0xb2\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    movs r3, #0\n"
    "    ldrsh r1, [r1, r3]\n"
    "    bl SetScrollPosition\n"
    "    movs r0, #1\n"
    "    add sp, #0x74\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "\n"
);

void ScrollMenuPage::SetPosition(i16 position)
{
    scroll_position = position;
}

i16 ScrollMenuPage::GetMaximumScrollPosition() const
{
    i32 limit = scroll.value->bottom_limit;
    return limit - 0xA0;
}

ScrollState * ScrollMenuPage::GetScrollState() const
{
    return scroll.value;
}

ScrollMenu * ScrollMenuPage::GetMenu() const
{
    return menu;
}



// Native digit glyphs follow the actual queue API standard-library dependency.

#include FOMT_TEXT_INCLUDE(scroll_menu.cc)
