#include "rucksack.hh"
#include "game_state_types.hh"
#include "obj_palette_collection.hh"
#include "prelude.h"
#include "gbaio.h"
#include "game_scene.hh"
#include "town_map.hh"
#include "calendar.hh"
#include "compression.hh"
#include "hardware_dma.hh"
#include "hardware_blend.hh"
#include <memory>
#include <algorithm>

inline void TownMapMarkers::PushBack(TownMapMarker const & value)
{
    if (last != capacity_end) {
        std::construct(last, value);
        ++last;
    } else {
        u32 count = 1;
        u32 size = last - first;
        u32 capacity = size + std::max(size, count);
        TownMapMarker * storage = nullptr;
        if (capacity != 0) {
            storage = static_cast<TownMapMarker *>(malloc(capacity * sizeof(TownMapMarker)));
            if (storage == nullptr)
                storage = static_cast<TownMapMarker *>(RetryMemoryAllocation(capacity * sizeof(TownMapMarker)));
        }
        TownMapMarker * end = storage;
        for (TownMapMarker const * source = first; source != last; ++source, ++end)
            std::construct(end, *source);
        end = std::uninitialized_fill_n(end, count, value);
        std::destroy(first, last);
        if (first != nullptr)
            free(first);
        first = storage;
        last = end;
        capacity_end = storage + capacity;
    }
}

void FadeInTownMap(TownMapUiCore * core)
{
    GetHardwareDisplayState(reinterpret_cast<void * const *>(core))->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(reinterpret_cast<void * const *>(core)));
    blend.blend.Begin(0x889, 1, 1);
    GetHardwareCommandList(reinterpret_cast<void * const *>(core))->Append(&blend);
    while (blend.IsLinked()) {
        DrawTownMap(core);
        UpdateHardwareFrame(core);
    }
}

void FadeOutTownMap(TownMapUiCore * core)
{
    GetHardwareDisplayState(reinterpret_cast<void * const *>(core))->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(reinterpret_cast<void * const *>(core)));
    blend.blend.End(0x889, 1, 1);
    GetHardwareCommandList(reinterpret_cast<void * const *>(core))->Append(&blend);
    while (blend.IsLinked()) {
        DrawTownMap(core);
        UpdateHardwareFrame(core);
    }
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

extern "C" void UpdateTownMapUi(TownMapUiCore * core)
{
    HardwareMusicPlayerSlot * music = nullptr;
    HardwareInputState input(0);
    void * const * hardware = reinterpret_cast<void * const *>(core);
    core->ui.Update(&input, GetHardwareSpriteBuffer(hardware),
        GetHardwareDisplayState(hardware), GetHardwareCommandList(hardware),
        GetHardwareInterruptList(hardware), music);
}

extern "C" void CopyBgMap30x13(void const *, u32 map_block, u16 const * source)
{
    u32 next_row;

    for (u32 row = 0; row <= 12; row = next_row)
    {
        u32 column = 0;
        u32 row_offset = row << 6;

        next_row = row + 1;

        volatile u16 * destination = reinterpret_cast<volatile u16 *>(
            BG_SCREEN_ADDR(map_block) + row_offset);

        for (; column <= 29; column++)
            destination[column] = *source++;
    }
}

extern "C" void CopyBgMapRect(
    void const *,
    u32 map_block,
    u32 x,
    u32 y,
    u32 width,
    u32 height,
    u16 const * source)
{
    u32 max_x = x + width;
    u32 max_y = y + height;

    for (; y < max_y; y++)
    {
        for (u32 column = x; column < max_x; column++)
        {
            volatile u16 * destination = reinterpret_cast<volatile u16 *>(
                BG_SCREEN_ADDR(map_block) + (y << 6) + (column << 1));

            *destination = *source++;
        }
    }
}

extern "C" {
extern u8 const gTownMapNonWinterTiles[];
extern u8 const gTownMapWinterTiles[];
extern u16 const gTownMapNonWinterPalette[];
extern u16 const gTownMapWinterPalette[];
extern u16 const gTownMapNonWinterBaseTilemap[];
extern u16 const gTownMapWinterBaseTilemap[];
extern u16 const gTownMapNonWinterOverlayTilemap[];
extern u16 const gTownMapWinterOverlayTilemap[];
extern u16 const gTownMapSpringTilemapPatch[];
extern u16 const gTownMapFallTilemapPatch[];
extern u16 const gTownMapSummerTilemapPatch[];
extern u16 const gTownMapMountainCottageWinterTilemap[];
extern u16 const gTownMapMountainCottageTilemap[];
extern u16 const gTownMapTownCottageWinterTilemap[];
extern u16 const gTownMapTownCottageTilemap[];
extern u16 const gTownMapSeasideCottageWinterTilemap[];
extern u16 const gTownMapSeasideCottageTilemap[];
}

extern "C" void LoadTownMapBackground(TownMapUiCore * core)
{
    u32 season = GetCalendarEffectiveSeason(core->save->clock.calendar);
    bool winter = season == SEASON_WINTER;
    Unpack(winter ? gTownMapWinterTiles : gTownMapNonWinterTiles,
        reinterpret_cast<void *>(BG_VRAM));
    CopyHardwareDma3(winter ? gTownMapWinterPalette : gTownMapNonWinterPalette,
        reinterpret_cast<void *>(BG_PLTT + PLTT_SIZE_4BPP), 6 * PLTT_SIZE_4BPP);
    CopyBgMap30x13(core, 30, winter ? gTownMapWinterBaseTilemap : gTownMapNonWinterBaseTilemap);
    CopyBgMap30x13(core, 29, winter ? gTownMapWinterOverlayTilemap : gTownMapNonWinterOverlayTilemap);
    if (season == SEASON_SPRING)
        CopyBgMapRect(core, 30, 10, 10, 5, 3, gTownMapSpringTilemapPatch);
    else if (season == SEASON_FALL)
        CopyBgMapRect(core, 30, 10, 10, 5, 3, gTownMapFallTilemapPatch);
    if (season == SEASON_SUMMER)
        CopyBgMapRect(core, 29, 24, 7, 3, 2, gTownMapSummerTilemapPatch);
    if (core->save->GetFlag0())
        CopyBgMapRect(core, 29, 0, 5, 3, 2,
            winter ? gTownMapMountainCottageWinterTilemap : gTownMapMountainCottageTilemap);
    if (core->save->GetFlag1())
        CopyBgMapRect(core, 29, 14, 5, 2, 2,
            winter ? gTownMapTownCottageWinterTilemap : gTownMapTownCottageTilemap);
    if (core->save->GetFlag2())
        CopyBgMapRect(core, 29, 27, 6, 3, 3,
            winter ? gTownMapSeasideCottageWinterTilemap : gTownMapSeasideCottageTilemap);
}

extern "C" void UpdateTownMapHotspot(TownMapUiCore * core, i32 delta_x, i32 delta_y)
{
    i32 x = core->cursor_x + delta_x;
    if (x > 232 * 256)
        x = 232 * 256;
    else if (x < 8 * 256)
        x = 8 * 256;
    i32 y = core->cursor_y + delta_y;
    if (y > 96 * 256)
        y = 96 * 256;
    else if (y < 4 * 256)
        y = 4 * 256;
    core->cursor_x = x;
    core->cursor_y = y;
    i32 pixel_x = x / 256;
    i32 pixel_y = y / 256;
    if (delta_x == 0 && delta_y == 0) {
        IndexedResourceHandle & cursor = core->cursor;
        UpdateIndexedResourceHandle(&cursor);
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(core));
        DrawResourceSprite(&core->renderer, buffer, cursor.GetGroupData(), pixel_x, pixel_y);
    } else {
        DrawResourceSprite(&core->renderer,
            GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(core)),
            core->cursor_group, pixel_x, pixel_y);
    }
    i32 hotspot = core->current_hotspot;
    if (delta_x != 0 || delta_y != 0) {
        hotspot = TOWN_MAP_HOTSPOT_COUNT;
        if (core->save->GetFlag0() && TownMapHotspotContains(core, pixel_x, pixel_y, &gTownMapHotspots[0]))
            hotspot = 0;
        else if (core->save->GetFlag1() && TownMapHotspotContains(core, pixel_x, pixel_y, &gTownMapHotspots[2]))
            hotspot = 2;
        else if (core->save->GetFlag2() && TownMapHotspotContains(core, pixel_x, pixel_y, &gTownMapHotspots[1]))
            hotspot = 1;
        else {
            i32 first = core->save->display_options.show_clock ? 3 : 9;
            for (i32 index = first; index < TOWN_MAP_HOTSPOT_COUNT; ++index) {
                if (TownMapHotspotContains(core, pixel_x, pixel_y, &gTownMapHotspots[index])) {
                    hotspot = index;
                    break;
                }
            }
        }
        core->current_hotspot = hotspot;
    }
    char const * text;
    switch (hotspot) {
    case TOWN_MAP_HOTSPOT_COUNT:
        text = gText_TownMap_Empty;
        break;
    case 29:
        text = core->unk_14 ? core->farm_label : core->farm_description;
        break;
    case 10:
        if (core->unk_14 && core->save->npcs.mary.GetRivalEventCount() > 4)
            text = gText_TownMap_LibraryOpeningHours;
        else
            text = core->unk_14 ? gTownMapHotspots[10].alternate_text : gTownMapHotspots[10].primary_text;
        break;
    default:
        text = core->unk_14 ? gTownMapHotspots[hotspot].alternate_text : gTownMapHotspots[hotspot].primary_text;
        break;
    }
    if (text == nullptr)
        text = gText_TownMap_Empty;
    if (text != core->description_text) {
        func_08050DC8(reinterpret_cast<void * const *>(&core->ui), reinterpret_cast<u32>(text), 0, 0);
        core->description_text = text;
    }
}

extern "C" bool TownMapHotspotContains(
    void const *, u32 cursor_x, u32 cursor_y, TownMapHotspot const * hotspot)
{
    bool result = false;

    if (hotspot->min_cursor_x <= cursor_x &&
        cursor_x <= hotspot->max_cursor_x &&
        hotspot->min_cursor_y <= cursor_y &&
        cursor_y <= hotspot->max_cursor_y)
        result = true;

    return result;
}

asm_unified(
    ".text\n"
    "thumb_func_start AddTownMapMarker\n"
    "AddTownMapMarker:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, r9\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #76\n"
    "    mov sl, r0\n"
    "    adds r3, r1, #0\n"
    "    str r2, [sp, #64]\n"
    "    movs r0, #206\n"
    "    lsls r0, r0, #1\n"
    "    add r0, sl\n"
    "    ldrh r0, [r0, #32]\n"
    "    cmp r2, r0\n"
    "    bcc .Lscalar_9_0\n"
    "    b .Lscalar_9_45\n"
    ".Lscalar_9_0:\n"
    "    movs r6, #0\n"
    "    ldrh r0, [r3, #0]\n"
    "    lsls r0, r0, #22\n"
    "    lsrs r1, r0, #22\n"
    "    cmp r1, #51\n"
    "    bhi .Lscalar_9_7\n"
    "    lsls r1, r1, #3\n"
    "    ldr r0, .Lscalar_9_4\n"
    "    adds r7, r1, r0\n"
    "    ldr r5, [r7, #4]\n"
    "    cmp r5, #0\n"
    "    beq .Lscalar_9_3\n"
    "    ldrb r1, [r3, #1]\n"
    "    lsrs r1, r1, #2\n"
    "    ldrh r0, [r3, #2]\n"
    "    ldr r2, .Lscalar_9_5\n"
    "    ands r0, r2\n"
    "    lsls r0, r0, #6\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #16\n"
    "    asrs r4, r0, #16\n"
    "    ldrb r1, [r3, #3]\n"
    "    lsrs r1, r1, #2\n"
    "    ldrh r0, [r3, #4]\n"
    "    ands r0, r2\n"
    "    lsls r0, r0, #6\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #16\n"
    "    asrs r1, r0, #16\n"
    "    adds r2, r5, #0\n"
    "    ldrh r0, [r2, #0]\n"
    "    ldrh r3, [r2, #4]\n"
    "    cmp r0, r3\n"
    "    bcs .Lscalar_9_3\n"
    "    ldrh r0, [r2, #2]\n"
    "    ldrh r5, [r2, #6]\n"
    "    cmp r0, r5\n"
    "    bcs .Lscalar_9_3\n"
    ".Lscalar_9_1:\n"
    "    ldrh r0, [r2, #0]\n"
    "    cmp r0, r4\n"
    "    bgt .Lscalar_9_2\n"
    "    ldrh r0, [r2, #4]\n"
    "    cmp r4, r0\n"
    "    bge .Lscalar_9_2\n"
    "    ldrh r0, [r2, #2]\n"
    "    cmp r0, r1\n"
    "    bgt .Lscalar_9_2\n"
    "    ldrh r3, [r2, #6]\n"
    "    cmp r1, r3\n"
    "    blt .Lscalar_9_6\n"
    ".Lscalar_9_2:\n"
    "    adds r2, #12\n"
    "    ldrh r0, [r2, #0]\n"
    "    ldrh r5, [r2, #4]\n"
    "    cmp r0, r5\n"
    "    bcs .Lscalar_9_3\n"
    "    ldrh r0, [r2, #2]\n"
    "    ldrh r3, [r2, #6]\n"
    "    cmp r0, r3\n"
    "    bcc .Lscalar_9_1\n"
    ".Lscalar_9_3:\n"
    "    cmp r6, #0\n"
    "    bne .Lscalar_9_11\n"
    "    adds r6, r7, #0\n"
    "    b .Lscalar_9_10\n"
    "    .align 2, 0\n"
    ".Lscalar_9_4: .word gTownMapAreaLookup\n"
    ".Lscalar_9_5: .word 0x000003ff\n"
    ".Lscalar_9_6:\n"
    "    adds r6, r2, #0\n"
    "    adds r6, #8\n"
    "    b .Lscalar_9_3\n"
    ".Lscalar_9_7:\n"
    "    adds r0, r1, #0\n"
    "    subs r0, #52\n"
    "    cmp r0, #255\n"
    "    bhi .Lscalar_9_9\n"
    "    ldr r6, .Lscalar_9_8\n"
    "    b .Lscalar_9_10\n"
    "    .align 2, 0\n"
    ".Lscalar_9_8: .word gTownMapAreaLookupFallback_034To133\n"
    ".Lscalar_9_9:\n"
    "    ldr r4, .Lscalar_9_15\n"
    "    adds r0, r1, r4\n"
    "    cmp r0, #255\n"
    "    bhi .Lscalar_9_10\n"
    "    ldr r6, .Lscalar_9_16\n"
    ".Lscalar_9_10:\n"
    "    cmp r6, #0\n"
    "    bne .Lscalar_9_11\n"
    "    b .Lscalar_9_45\n"
    ".Lscalar_9_11:\n"
    "    mov r9, sp\n"
    "    movs r7, #238\n"
    "    lsls r7, r7, #1\n"
    "    add r7, sl\n"
    "    add r5, sp, #28\n"
    "    mov r8, r5\n"
    "    ldr r3, [r7, #4]\n"
    "    ldr r1, [r3, #4]\n"
    "    cmp r1, #0\n"
    "    beq .Lscalar_9_19\n"
    "    ldrb r4, [r6, #0]\n"
    ".Lscalar_9_12:\n"
    "    adds r2, r1, #0\n"
    "    adds r2, #16\n"
    "    movs r5, #0\n"
    "    ldrb r0, [r1, #16]\n"
    "    cmp r0, r4\n"
    "    bcc .Lscalar_9_13\n"
    "    cmp r4, r0\n"
    "    bcc .Lscalar_9_14\n"
    "    ldrb r0, [r2, #1]\n"
    "    ldrb r2, [r6, #1]\n"
    "    cmp r0, r2\n"
    "    bcs .Lscalar_9_14\n"
    ".Lscalar_9_13:\n"
    "    movs r5, #1\n"
    ".Lscalar_9_14:\n"
    "    cmp r5, #0\n"
    "    bne .Lscalar_9_17\n"
    "    adds r3, r1, #0\n"
    "    ldr r1, [r3, #8]\n"
    "    b .Lscalar_9_18\n"
    "    .align 2, 0\n"
    ".Lscalar_9_15: .word 0xfffffecc\n"
    ".Lscalar_9_16: .word gTownMapAreaLookupFallback_134To233\n"
    ".Lscalar_9_17:\n"
    "    ldr r1, [r1, #12]\n"
    ".Lscalar_9_18:\n"
    "    cmp r1, #0\n"
    "    bne .Lscalar_9_12\n"
    ".Lscalar_9_19:\n"
    "    mov r4, r8\n"
    "    str r3, [r4, #0]\n"
    "    movs r5, #0\n"
    "    ldr r0, [r7, #4]\n"
    "    str r0, [sp, #32]\n"
    "    movs r2, #0\n"
    "    ldr r1, [sp, #28]\n"
    "    cmp r1, r0\n"
    "    bne .Lscalar_9_20\n"
    "    movs r2, #1\n"
    ".Lscalar_9_20:\n"
    "    cmp r2, #0\n"
    "    bne .Lscalar_9_23\n"
    "    adds r3, r1, #0\n"
    "    adds r3, #16\n"
    "    movs r4, #0\n"
    "    ldrb r2, [r6, #0]\n"
    "    ldrb r0, [r1, #16]\n"
    "    cmp r2, r0\n"
    "    bcc .Lscalar_9_21\n"
    "    cmp r0, r2\n"
    "    bcc .Lscalar_9_22\n"
    "    ldrb r0, [r6, #1]\n"
    "    ldrb r3, [r3, #1]\n"
    "    cmp r0, r3\n"
    "    bcs .Lscalar_9_22\n"
    ".Lscalar_9_21:\n"
    "    movs r4, #1\n"
    ".Lscalar_9_22:\n"
    "    cmp r4, #0\n"
    "    beq .Lscalar_9_24\n"
    ".Lscalar_9_23:\n"
    "    movs r5, #1\n"
    ".Lscalar_9_24:\n"
    "    cmp r5, #0\n"
    "    beq .Lscalar_9_25\n"
    "    ldr r0, [sp, #28]\n"
    "    str r0, [sp, #40]\n"
    "    movs r1, #0\n"
    "    add r3, sp, #44\n"
    "    ldr r0, [r6, #0]\n"
    "    str r0, [sp, #44]\n"
    "    strb r1, [r3, #4]\n"
    "    add r2, sp, #52\n"
    "    ldr r0, [sp, #40]\n"
    "    str r0, [sp, #52]\n"
    "    add r0, sp, #36\n"
    "    adds r1, r7, #0\n"
    "    bl InsertTownMapMarkerCountWithHint\n"
    "    ldr r0, [sp, #36]\n"
    "    str r0, [sp, #28]\n"
    ".Lscalar_9_25:\n"
    "    ldr r1, [sp, #28]\n"
    "    ldrb r2, [r6, #0]\n"
    "    ldrb r4, [r1, #20]\n"
    "    adds r0, r4, #1\n"
    "    strb r0, [r1, #20]\n"
    "    lsls r4, r4, #24\n"
    "    ldrb r5, [r6, #1]\n"
    "    lsrs r4, r4, #21\n"
    "    adds r4, r4, r2\n"
    "    movs r1, #206\n"
    "    lsls r1, r1, #1\n"
    "    add r1, sl\n"
    "    movs r3, #128\n"
    "    lsls r3, r3, #1\n"
    "    add r0, sp, #28\n"
    "    ldr r2, [sp, #64]\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    mov r7, r9\n"
    "    str r4, [r7, #0]\n"
    "    str r5, [r7, #4]\n"
    "    mov r1, r9\n"
    "    adds r1, #8\n"
    "    add r0, sp, #28\n"
    "    ldmia r0!, {r2, r3, r4}\n"
    "    stmia r1!, {r2, r3, r4}\n"
    "    ldmia r0!, {r5, r7}\n"
    "    stmia r1!, {r5, r7}\n"
    "    movs r6, #230\n"
    "    lsls r6, r6, #1\n"
    "    add r6, sl\n"
    "    mov r9, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #12]\n"
    "    cmp r1, r0\n"
    "    beq .Lscalar_9_27\n"
    "    cmp r1, #0\n"
    "    beq .Lscalar_9_26\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sp\n"
    "    ldmia r1!, {r2, r3, r4}\n"
    "    stmia r0!, {r2, r3, r4}\n"
    "    ldmia r1!, {r2, r5, r7}\n"
    "    stmia r0!, {r2, r5, r7}\n"
    "    ldr r1, [r1, #0]\n"
    "    str r1, [r0, #0]\n"
    ".Lscalar_9_26:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #28\n"
    "    str r0, [r6, #4]\n"
    "    b .Lscalar_9_45\n"
    ".Lscalar_9_27:\n"
    "    str r1, [sp, #68]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #60]\n"
    "    ldr r2, [r6, #0]\n"
    "    adds r3, r1, #0\n"
    "    subs r1, r3, r2\n"
    "    ldr r0, .Lscalar_9_30\n"
    "    muls r0, r1\n"
    "    asrs r4, r0, #2\n"
    "    str r4, [sp, #56]\n"
    "    add r3, sp, #60\n"
    "    add r0, sp, #56\n"
    "    adds r1, r2, #0\n"
    "    cmp r4, #1\n"
    "    bcs .Lscalar_9_28\n"
    "    adds r0, r3, #0\n"
    ".Lscalar_9_28:\n"
    "    ldr r0, [r0, #0]\n"
    "    adds r4, r4, r0\n"
    "    mov r8, r4\n"
    "    cmp r4, #0\n"
    "    beq .Lscalar_9_31\n"
    "    lsls r4, r4, #3\n"
    "    mov r5, r8\n"
    "    subs r0, r4, r5\n"
    "    lsls r5, r0, #2\n"
    "    adds r0, r5, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .Lscalar_9_29\n"
    "    adds r0, r5, #0\n"
    "    bl RetryMemoryAllocation\n"
    ".Lscalar_9_29:\n"
    "    ldr r1, [r6, #0]\n"
    "    b .Lscalar_9_32\n"
    ".Lscalar_9_30: .word 0xb6db6db7\n"
    ".Lscalar_9_31:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".Lscalar_9_32:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #72]\n"
    "    adds r2, r1, #0\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #68]\n"
    "    cmp r2, r7\n"
    "    beq .Lscalar_9_35\n"
    ".Lscalar_9_33:\n"
    "    cmp r3, #0\n"
    "    beq .Lscalar_9_34\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldmia r1!, {r4, r5, r7}\n"
    "    stmia r0!, {r4, r5, r7}\n"
    "    ldmia r1!, {r4, r5, r7}\n"
    "    stmia r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1, #0]\n"
    "    str r1, [r0, #0]\n"
    ".Lscalar_9_34:\n"
    "    adds r2, #28\n"
    "    adds r3, #28\n"
    "    ldr r0, [sp, #68]\n"
    "    cmp r2, r0\n"
    "    bne .Lscalar_9_33\n"
    ".Lscalar_9_35:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #60]\n"
    "    cmp r0, #1\n"
    "    bne .Lscalar_9_37\n"
    "    cmp r5, #0\n"
    "    beq .Lscalar_9_36\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r9\n"
    "    ldmia r1!, {r2, r3, r4}\n"
    "    stmia r0!, {r2, r3, r4}\n"
    "    ldmia r1!, {r2, r3, r7}\n"
    "    stmia r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1, #0]\n"
    "    str r1, [r0, #0]\n"
    ".Lscalar_9_36:\n"
    "    adds r5, #28\n"
    "    b .Lscalar_9_41\n"
    ".Lscalar_9_37:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .Lscalar_9_40\n"
    ".Lscalar_9_38:\n"
    "    cmp r2, #0\n"
    "    beq .Lscalar_9_39\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r9\n"
    "    ldmia r1!, {r4, r5, r7}\n"
    "    stmia r0!, {r4, r5, r7}\n"
    "    ldmia r1!, {r4, r5, r7}\n"
    "    stmia r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1, #0]\n"
    "    str r1, [r0, #0]\n"
    ".Lscalar_9_39:\n"
    "    subs r3, #1\n"
    "    adds r2, #28\n"
    "    cmp r3, #0\n"
    "    bne .Lscalar_9_38\n"
    ".Lscalar_9_40:\n"
    "    adds r5, r2, #0\n"
    ".Lscalar_9_41:\n"
    "    ldr r3, [r6, #4]\n"
    "    ldr r1, [r6, #0]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r3\n"
    "    beq .Lscalar_9_43\n"
    ".Lscalar_9_42:\n"
    "    adds r0, #28\n"
    "    cmp r0, r3\n"
    "    bne .Lscalar_9_42\n"
    ".Lscalar_9_43:\n"
    "    cmp r1, #0\n"
    "    beq .Lscalar_9_44\n"
    "    adds r0, r1, #0\n"
    "    bl free\n"
    ".Lscalar_9_44:\n"
    "    mov r1, sl\n"
    "    mov r2, r8\n"
    "    subs r0, r1, r2\n"
    "    lsls r0, r0, #2\n"
    "    ldr r3, [sp, #72]\n"
    "    adds r0, r0, r3\n"
    "    str r3, [r6, #0]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #12]\n"
    ".Lscalar_9_45:\n"
    "    add sp, #76\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov r9, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
);

asm_unified(
    ".text\n"
);
void DrawTownMap(TownMapUiCore * core)
{
    UpdateTownMapUi(core);
    TownMapMarkers const & entries = core->markers;
    TownMapMarker * marker = entries.first;
    TownMapMarker * end = entries.last;
    for (; marker != end; ++marker) {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(core));
        DrawResourceSprite(&core->renderer, buffer, marker->resource.GetGroupData(), marker->x, marker->y);
    }
    if (core->save->display_options.show_clock) {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(core));
        HardwareLinkedList * queue = GetHardwareCommandList(reinterpret_cast<void * const *>(core));
        DrawMapClockStatusHud(&core->clock, 152, 80, buffer, queue);
    }
}

#if defined(REGION_JP)
asm_unified(
    "    .global __14TownMapUiSceneP18GameStateSaveImageG20SceneTransitionOwnerb\n"
    "    .thumb_func\n"
    "__14TownMapUiSceneP18GameStateSaveImageG20SceneTransitionOwnerb: @ 0x0807865C\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tsub sp, #0x90\n"
    "\tstr r0, [sp, #0x78]\n"
    "\tadds r4, r1, #0\n"
    "\tstr r2, [sp, #0x7c]\n"
    "\tadds r6, r3, #0\n"
    "\tldr r0, .Ljp_080789F8 @ =__vt_14TownMapUiScene\n"
    "\tldr r1, [sp, #0x78]\n"
    "\tstr r0, [r1]\n"
    "\tmovs r0, #0xf6\n"
    "\tlsls r0, r0, #1\n"
    "\tbl __builtin_new\n"
    "\tadds r1, r0, #0\n"
    "\tldr r2, [sp, #0x7c]\n"
    "\tldr r0, [r2]\n"
    "\tmovs r3, #0\n"
    "\tmov r8, r3\n"
    "\tstr r3, [r2]\n"
    "\tstr r0, [sp, #0xc]\n"
    "\tadd r5, sp, #0x10\n"
    "\tadds r7, r1, #0\n"
    "\tadds r0, r7, #0\n"
    "\tbl __15HardwareContext\n"
    "\tldr r0, .Ljp_080789FC @ =__vt_13TownMapUiCore\n"
    "\tstr r0, [r7, #4]\n"
    "\tstr r4, [r7, #8]\n"
    "\tldr r0, [sp, #0xc]\n"
    "\tmov r1, r8\n"
    "\tstr r1, [sp, #0xc]\n"
    "\tstr r0, [r7, #0xc]\n"
    "\tstr r6, [r7, #0x10]\n"
    "\tstrb r1, [r7, #0x14]\n"
    "\tadds r0, r5, #0\n"
    "\tbl __17ObjTileCollection\n"
    "\tadd r0, sp, #0x14\n"
    "\tbl __20ObjPaletteCollection\n"
    "\tadd r4, sp, #0x14\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x18\n"
    "\tmov r2, r8\n"
    "\tstr r2, [sp]\n"
    "\tstr r5, [sp, #4]\n"
    "\tstr r4, [sp, #8]\n"
    "\tmovs r1, #0\n"
    "\tmovs r2, #0x1f\n"
    "\tmovs r3, #0xf\n"
    "\tbl __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection\n"
    "\tadds r0, r4, #0\n"
    "\tmovs r1, #2\n"
    "\tbl _._20ObjPaletteCollection\n"
    "\tadds r0, r5, #0\n"
    "\tmovs r1, #2\n"
    "\tbl _._17ObjTileCollection\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x1c\n"
    "\tbl __24MapClockStatusHudContent\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x20\n"
    "\tbl __22ResourceSpriteRenderer\n"
    "\tadds r5, r7, #0\n"
    "\tadds r5, #0x28\n"
    "\tldr r1, .Ljp_08078A00 @ =gUiHandCursorArchive\n"
    "\tadds r0, r5, #0\n"
    "\tbl __22IndexedResourceArchivePCUc\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x58\n"
    "\tadds r1, r5, #0\n"
    "\tmovs r2, #0\n"
    "\tbl GetGroupData__C22IndexedResourceArchiveUi\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x78\n"
    "\tadds r1, r5, #0\n"
    "\tmovs r2, #0\n"
    "\tmovs r3, #0x80\n"
    "\tlsls r3, r3, #1\n"
    "\tbl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x8c\n"
    "\tmov r3, r8\n"
    "\tstr r3, [r0]\n"
    "\tadds r0, #4\n"
    "\tstr r3, [r0]\n"
    "\tadds r1, r7, #0\n"
    "\tadds r1, #0x94\n"
    "\tmovs r0, #0x28\n"
    "\tstr r0, [r1]\n"
    "\tmovs r0, #0x98\n"
    "\tadds r0, r0, r7\n"
    "\tmov sl, r0\n"
    "\tstrb r3, [r0]\n"
    "\tmovs r1, #0x8c\n"
    "\tlsls r1, r1, #1\n"
    "\tadds r1, r1, r7\n"
    "\tmov sb, r1\n"
    "\tmov r2, r8\n"
    "\tstrb r2, [r1]\n"
    "\tmovs r3, #0xcc\n"
    "\tlsls r3, r3, #1\n"
    "\tadds r0, r7, r3\n"
    "\tmov r1, r8\n"
    "\tstr r1, [r0]\n"
    "\tmovs r2, #0xce\n"
    "\tlsls r2, r2, #1\n"
    "\tadds r6, r7, r2\n"
    "\tldr r1, .Ljp_08078A04 @ =gUnk_084D977C\n"
    "\tadds r0, r6, #0\n"
    "\tbl __22IndexedResourceArchivePCUc\n"
    "\tmovs r3, #0xe6\n"
    "\tlsls r3, r3, #1\n"
    "\tadds r0, r7, r3\n"
    "\tmov r1, r8\n"
    "\tstr r1, [r0]\n"
    "\tstr r1, [r0, #4]\n"
    "\tmovs r2, #0xea\n"
    "\tlsls r2, r2, #1\n"
    "\tadds r0, r7, r2\n"
    "\tstr r1, [r0, #4]\n"
    "\tadds r3, #0x10\n"
    "\tadds r4, r7, r3\n"
    "\tstr r1, [r4, #4]\n"
    "\tmovs r0, #0x18\n"
    "\tbl malloc\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_0807877E\n"
    "\tmovs r0, #0x18\n"
    "\tbl RetryMemoryAllocation\n"
    ".Ljp_0807877E:\n"
    "\tstr r0, [r4, #4]\n"
    "\tmov r1, r8\n"
    "\tstr r1, [r4, #8]\n"
    "\tstr r1, [r4, #0xc]\n"
    "\tstrb r1, [r0]\n"
    "\tstr r1, [r0, #4]\n"
    "\tldr r0, [r4, #4]\n"
    "\tstr r0, [r0, #8]\n"
    "\tldr r0, [r4, #4]\n"
    "\tstr r0, [r0, #0xc]\n"
    "\tmovs r4, #0\n"
    "\tldrh r5, [r5, #0x22]\n"
    "\tmov r2, sl\n"
    "\tstr r2, [sp, #0x8c]\n"
    "\tmov r3, sb\n"
    "\tstr r3, [sp, #0x84]\n"
    "\tmov sb, r6\n"
    "\tmov r0, sp\n"
    "\tadds r0, #0x24\n"
    "\tstr r0, [sp, #0x80]\n"
    "\tmov r1, sp\n"
    "\tadds r1, #0x64\n"
    "\tstr r1, [sp, #0x88]\n"
    "\tadd r2, sp, #0x6c\n"
    "\tmov sl, r2\n"
    "\tcmp r4, r5\n"
    "\tbhs .Ljp_080787D0\n"
    ".Ljp_080787B4:\n"
    "\tadd r0, sp, #0x24\n"
    "\tadds r1, r7, #0\n"
    "\tadds r1, #0x28\n"
    "\tadds r2, r4, #0\n"
    "\tbl GetGroupData__C22IndexedResourceArchiveUi\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x20\n"
    "\tadd r1, sp, #0x24\n"
    "\tbl LoadResourceSprite\n"
    "\tadds r4, #1\n"
    "\tcmp r4, r5\n"
    "\tblo .Ljp_080787B4\n"
    ".Ljp_080787D0:\n"
    "\tldr r1, .Ljp_08078A08 @ =gTownMapResourceIds\n"
    "\tadd r0, sp, #0x24\n"
    "\tmovs r2, #8\n"
    "\tbl memcpy\n"
    "\tmovs r6, #0\n"
    "\tmov r8, sl\n"
    ".Ljp_080787DE:\n"
    "\tlsls r0, r6, #1\n"
    "\tldr r3, [sp, #0x80]\n"
    "\tadds r0, r3, r0\n"
    "\tldrh r2, [r0]\n"
    "\tldr r0, [sp, #0x88]\n"
    "\tmov r1, sb\n"
    "\tbl Resolve__C22IndexedResourceArchiveUi\n"
    "\tldr r0, [sp, #0x64]\n"
    "\tldr r1, [sp, #0x68]\n"
    "\tstr r0, [sp, #0x6c]\n"
    "\tstr r1, [sp, #0x70]\n"
    "\tmovs r4, #0\n"
    "\tldr r0, [sp, #0x6c]\n"
    "\tmovs r1, #0\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_08078804\n"
    "\tmov r0, sl\n"
    "\tldrh r1, [r0, #4]\n"
    ".Ljp_08078804:\n"
    "\tadds r5, r1, #0\n"
    "\tadds r6, #1\n"
    "\tcmp r4, r5\n"
    "\tbhs .Ljp_0807882E\n"
    ".Ljp_0807880C:\n"
    "\tlsls r0, r4, #2\n"
    "\tmov r2, r8\n"
    "\tldr r1, [r2]\n"
    "\tadds r1, r1, r0\n"
    "\tldrh r2, [r1]\n"
    "\tadd r0, sp, #0x44\n"
    "\tmov r1, sb\n"
    "\tbl GetGroupData__C22IndexedResourceArchiveUi\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x20\n"
    "\tadd r1, sp, #0x44\n"
    "\tbl LoadResourceSprite\n"
    "\tadds r4, #1\n"
    "\tcmp r4, r5\n"
    "\tblo .Ljp_0807880C\n"
    ".Ljp_0807882E:\n"
    "\tcmp r6, #3\n"
    "\tbls .Ljp_080787DE\n"
    "\tldr r0, [r7, #8]\n"
    "\tadds r0, #0x14\n"
    "\tbl GetName__C4Farm\n"
    "\tmov sb, r0\n"
    "\tldr r6, [sp, #0x8c]\n"
    "\tmov r4, sb\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r3, r6, r0\n"
    "\tmov r8, r3\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .Ljp_08078872\n"
    "\tadds r0, r4, #0\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .Ljp_08078860\n"
    "\tadds r4, r5, #0\n"
    ".Ljp_08078860:\n"
    "\tmov r0, r8\n"
    "\tmov r1, sb\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tmov r0, r8\n"
    "\tadds r1, r0, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".Ljp_08078872:\n"
    "\tldr r1, .Ljp_08078A0C @ =gText_TownMap_PlayerFarmNameSuffix\n"
    "\tmov sb, r1\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r2, r6, r0\n"
    "\tmov r8, r2\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .Ljp_080788A8\n"
    "\tmov r0, sb\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .Ljp_08078896\n"
    "\tadds r4, r5, #0\n"
    ".Ljp_08078896:\n"
    "\tmov r0, r8\n"
    "\tmov r1, sb\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tmov r3, r8\n"
    "\tadds r1, r3, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".Ljp_080788A8:\n"
    "\tldr r0, .Ljp_08078A10 @ =gText_TownMap_PlayerFarmDescription\n"
    "\tmov r8, r0\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r6, r6, r0\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .Ljp_080788DA\n"
    "\tmov r0, r8\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .Ljp_080788CA\n"
    "\tadds r4, r5, #0\n"
    ".Ljp_080788CA:\n"
    "\tadds r0, r6, #0\n"
    "\tmov r1, r8\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tadds r1, r6, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".Ljp_080788DA:\n"
    "\tldr r0, [r7, #8]\n"
    "\tadds r0, #0x14\n"
    "\tbl GetName__C4Farm\n"
    "\tmov sb, r0\n"
    "\tldr r6, [sp, #0x84]\n"
    "\tmov r4, sb\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r1, r6, r0\n"
    "\tmov r8, r1\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .Ljp_0807891A\n"
    "\tadds r0, r4, #0\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .Ljp_08078908\n"
    "\tadds r4, r5, #0\n"
    ".Ljp_08078908:\n"
    "\tmov r0, r8\n"
    "\tmov r1, sb\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tmov r2, r8\n"
    "\tadds r1, r2, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".Ljp_0807891A:\n"
    "\tldr r3, .Ljp_08078A14 @ =gText_TownMap_PlayerFarmLabel\n"
    "\tmov r8, r3\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r6, r6, r0\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .Ljp_0807894C\n"
    "\tmov r0, r8\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .Ljp_0807893C\n"
    "\tadds r4, r5, #0\n"
    ".Ljp_0807893C:\n"
    "\tadds r0, r6, #0\n"
    "\tmov r1, r8\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tadds r1, r6, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".Ljp_0807894C:\n"
    "\tldr r4, [r7, #8]\n"
    "\tldr r0, .Ljp_08078A18 @ =0x00001BD8\n"
    "\tadds r5, r4, r0\n"
    "\tadd r0, sp, #0x2c\n"
    "\tadds r1, r5, #0\n"
    "\tbl GetLocation__C6Farmer\n"
    "\tadds r0, r7, #0\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r2, #0\n"
    "\tbl AddTownMapMarker\n"
    "\tldr r1, [r7, #8]\n"
    "\tldr r2, .Ljp_08078A1C @ =0x0000219C\n"
    "\tadds r0, r1, r2\n"
    "\tldrb r0, [r0]\n"
    "\tlsls r0, r0, #0x1b\n"
    "\tcmp r0, #0\n"
    "\tblt .Ljp_08078986\n"
    "\tldr r3, .Ljp_08078A20 @ =0x00001C70\n"
    "\tadds r1, r1, r3\n"
    "\tadd r0, sp, #0x2c\n"
    "\tbl __5ActorRC5Actor\n"
    "\tadds r0, r7, #0\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r2, #1\n"
    "\tbl AddTownMapMarker\n"
    ".Ljp_08078986:\n"
    "\tadds r0, r5, #0\n"
    "\tbl HasShippingBasket__C6Farmer\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_080789C4\n"
    "\tldr r0, .Ljp_08078A24 @ =0x00001C2C\n"
    "\tadds r4, r4, r0\n"
    "\tadds r0, r4, #0\n"
    "\tbl IsHeldItemEmpty\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_080789AC\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetKind__C8HeldItem\n"
    "\tcmp r0, #4\n"
    "\tbeq .Ljp_080789C4\n"
    ".Ljp_080789AC:\n"
    "\tldr r1, [r7, #8]\n"
    "\tmovs r2, #0xe5\n"
    "\tlsls r2, r2, #5\n"
    "\tadds r1, r1, r2\n"
    "\tadd r0, sp, #0x2c\n"
    "\tbl GetLocation__C9MoreItems\n"
    "\tadds r0, r7, #0\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r2, #3\n"
    "\tbl AddTownMapMarker\n"
    ".Ljp_080789C4:\n"
    "\tadds r0, r5, #0\n"
    "\tbl HasDogBall__C6Farmer\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_08078AA6\n"
    "\tadds r4, r5, #0\n"
    "\tadds r4, #0x54\n"
    "\tadds r0, r4, #0\n"
    "\tbl IsHeldItemEmpty\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbne .Ljp_08078A32\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetKind__C8HeldItem\n"
    "\tcmp r0, #1\n"
    "\tbne .Ljp_08078A32\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetArticle__C8HeldItem\n"
    "\tadds r1, r0, #0\n"
    "\tadd r0, sp, #0x74\n"
    "\tb .Ljp_08078A28\n"
    "\t.align 2, 0\n"
    ".Ljp_080789F8: .word __vt_14TownMapUiScene\n"
    ".Ljp_080789FC: .word __vt_13TownMapUiCore\n"
    ".Ljp_08078A00: .word gUiHandCursorArchive\n"
    ".Ljp_08078A04: .word gUnk_084D977C\n"
    ".Ljp_08078A08: .word gTownMapResourceIds\n"
    ".Ljp_08078A0C: .word gText_TownMap_PlayerFarmNameSuffix\n"
    ".Ljp_08078A10: .word gText_TownMap_PlayerFarmDescription\n"
    ".Ljp_08078A14: .word gText_TownMap_PlayerFarmLabel\n"
    ".Ljp_08078A18: .word 0x00001BD8\n"
    ".Ljp_08078A1C: .word 0x0000219C\n"
    ".Ljp_08078A20: .word 0x00001C70\n"
    ".Ljp_08078A24: .word 0x00001C2C\n"
    ".Ljp_08078A28:\n"
    "\tstrb r1, [r0]\n"
    "\tbl GetId__C7Article\n"
    "\tcmp r0, #0x35\n"
    "\tbeq .Ljp_08078AA6\n"
    ".Ljp_08078A32:\n"
    "\tadds r0, r5, #0\n"
    "\tadds r0, #0x60\n"
    "\tmovs r1, #0x35\n"
    "\tbl GetFirstSlotWithArticle__C8RucksackUi\n"
    "\tcmp r0, #0\n"
    "\tbge .Ljp_08078AA6\n"
    "\tldr r0, [r7, #8]\n"
    "\tmovs r3, #0xfa\n"
    "\tlsls r3, r3, #1\n"
    "\tadds r0, r0, r3\n"
    "\tbl GetShelf__C9FarmHouse\n"
    "\tcmp r0, #0\n"
    "\tbeq .Ljp_08078A5A\n"
    "\tmovs r1, #0x35\n"
    "\tbl GetFirstSlotWith__C5ShelfUi\n"
    "\tcmp r0, #0\n"
    "\tbge .Ljp_08078A70\n"
    ".Ljp_08078A5A:\n"
    "\tldr r1, [r7, #8]\n"
    "\tldr r0, .Ljp_08078A6C @ =0x00001CCC\n"
    "\tadds r1, r1, r0\n"
    "\tadds r0, r7, #0\n"
    "\tmovs r2, #2\n"
    "\tbl AddTownMapMarker\n"
    "\tb .Ljp_08078AA6\n"
    "\t.align 2, 0\n"
    ".Ljp_08078A6C: .word 0x00001CCC\n"
    ".Ljp_08078A70:\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r4, #0x1d\n"
    "\tldrh r2, [r1]\n"
    "\tldr r3, .Ljp_08078AE4 @ =0xFFFFFC00\n"
    "\tadds r0, r3, #0\n"
    "\tands r0, r2\n"
    "\torrs r0, r4\n"
    "\tstrh r0, [r1]\n"
    "\tldrb r4, [r1, #1]\n"
    "\tmovs r2, #3\n"
    "\tadds r0, r2, #0\n"
    "\tands r0, r4\n"
    "\tstrb r0, [r1, #1]\n"
    "\tldrh r4, [r1, #2]\n"
    "\tadds r0, r3, #0\n"
    "\tands r0, r4\n"
    "\tstrh r0, [r1, #2]\n"
    "\tldrb r0, [r1, #3]\n"
    "\tands r2, r0\n"
    "\tstrb r2, [r1, #3]\n"
    "\tldrh r0, [r1, #4]\n"
    "\tands r3, r0\n"
    "\tstrh r3, [r1, #4]\n"
    "\tadds r0, r7, #0\n"
    "\tmovs r2, #2\n"
    "\tbl AddTownMapMarker\n"
    ".Ljp_08078AA6:\n"
    "\tldr r1, [sp, #0xc]\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_08078AB8\n"
    "\tldr r0, [r1]\n"
    "\tldr r2, [r0, #8]\n"
    "\tadds r0, r1, #0\n"
    "\tmovs r1, #3\n"
    "\tbl _call_via_r2\n"
    ".Ljp_08078AB8:\n"
    "\tldr r1, [sp, #0x78]\n"
    "\tstr r7, [r1, #4]\n"
    "\tldr r2, [sp, #0x7c]\n"
    "\tldr r1, [r2]\n"
    "\tcmp r1, #0\n"
    "\tbeq .Ljp_08078AD0\n"
    "\tldr r0, [r1]\n"
    "\tldr r2, [r0, #8]\n"
    "\tadds r0, r1, #0\n"
    "\tmovs r1, #3\n"
    "\tbl _call_via_r2\n"
    ".Ljp_08078AD0:\n"
    "\tldr r0, [sp, #0x78]\n"
    "\tadd sp, #0x90\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r1}\n"
    "\tbx r1\n"
    "\t.align 2, 0\n"
    ".Ljp_08078AE4: .word 0xFFFFFC00\n"
    "\n"
);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
asm_unified(
    "\n"
    "\tthumb_func_start __14TownMapUiSceneP18GameStateSaveImageG20SceneTransitionOwnerb\n"
    "__14TownMapUiSceneP18GameStateSaveImageG20SceneTransitionOwnerb: @ 0x0807865C\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tsub sp, #0x90\n"
    "\tstr r0, [sp, #0x78]\n"
    "\tadds r4, r1, #0\n"
    "\tstr r2, [sp, #0x7c]\n"
    "\tadds r6, r3, #0\n"
    "\tldr r0, .L080789F8 @ =__vt_14TownMapUiScene\n"
    "\tldr r1, [sp, #0x78]\n"
    "\tstr r0, [r1]\n"
    "\tmovs r0, #0xf6\n"
    "\tlsls r0, r0, #1\n"
    "\tbl __builtin_new\n"
    "\tadds r1, r0, #0\n"
    "\tldr r2, [sp, #0x7c]\n"
    "\tldr r0, [r2]\n"
    "\tmovs r3, #0\n"
    "\tmov r8, r3\n"
    "\tstr r3, [r2]\n"
    "\tstr r0, [sp, #0xc]\n"
    "\tadd r5, sp, #0x10\n"
    "\tadds r7, r1, #0\n"
    "\tadds r0, r7, #0\n"
    "\tbl __15HardwareContext\n"
    "\tldr r0, .L080789FC @ =__vt_13TownMapUiCore\n"
    "\tstr r0, [r7, #4]\n"
    "\tstr r4, [r7, #8]\n"
    "\tldr r0, [sp, #0xc]\n"
    "\tmov r1, r8\n"
    "\tstr r1, [sp, #0xc]\n"
    "\tstr r0, [r7, #0xc]\n"
    "\tstr r6, [r7, #0x10]\n"
    "\tstrb r1, [r7, #0x14]\n"
    "\tadds r0, r5, #0\n"
    "\tbl __17ObjTileCollection\n"
    "\tadd r0, sp, #0x14\n"
    "\tbl __20ObjPaletteCollection\n"
    "\tadd r4, sp, #0x14\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x18\n"
    "\tmov r2, r8\n"
    "\tstr r2, [sp]\n"
    "\tstr r5, [sp, #4]\n"
    "\tstr r4, [sp, #8]\n"
    "\tmovs r1, #0\n"
    "\tmovs r2, #0x1f\n"
    "\tmovs r3, #0xf\n"
    "\tbl __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection\n"
    "\tadds r0, r4, #0\n"
    "\tmovs r1, #2\n"
    "\tbl _._20ObjPaletteCollection\n"
    "\tadds r0, r5, #0\n"
    "\tmovs r1, #2\n"
    "\tbl _._17ObjTileCollection\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x1c\n"
    "\tbl __24MapClockStatusHudContent\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x20\n"
    "\tbl __22ResourceSpriteRenderer\n"
    "\tadds r5, r7, #0\n"
    "\tadds r5, #0x28\n"
    "\tldr r1, .L08078A00 @ =gUiHandCursorArchive\n"
    "\tadds r0, r5, #0\n"
    "\tbl __22IndexedResourceArchivePCUc\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x58\n"
    "\tadds r1, r5, #0\n"
    "\tmovs r2, #0\n"
    "\tbl GetGroupData__C22IndexedResourceArchiveUi\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x78\n"
    "\tadds r1, r5, #0\n"
    "\tmovs r2, #0\n"
    "\tmovs r3, #0x80\n"
    "\tlsls r3, r3, #1\n"
    "\tbl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x8c\n"
    "\tmov r3, r8\n"
    "\tstr r3, [r0]\n"
    "\tadds r0, #4\n"
    "\tstr r3, [r0]\n"
    "\tadds r1, r7, #0\n"
    "\tadds r1, #0x94\n"
    "\tmovs r0, #0x28\n"
    "\tstr r0, [r1]\n"
    "\tmovs r0, #0x98\n"
    "\tadds r0, r0, r7\n"
    "\tmov sl, r0\n"
    "\tstrb r3, [r0]\n"
    "\tmovs r1, #0x8c\n"
    "\tlsls r1, r1, #1\n"
    "\tadds r1, r1, r7\n"
    "\tmov sb, r1\n"
    "\tmov r2, r8\n"
    "\tstrb r2, [r1]\n"
    "\tmovs r3, #0xcc\n"
    "\tlsls r3, r3, #1\n"
    "\tadds r0, r7, r3\n"
    "\tmov r1, r8\n"
    "\tstr r1, [r0]\n"
    "\tmovs r2, #0xce\n"
    "\tlsls r2, r2, #1\n"
    "\tadds r6, r7, r2\n"
    "\tldr r1, .L08078A04 @ =gUnk_087537D0\n"
    "\tadds r0, r6, #0\n"
    "\tbl __22IndexedResourceArchivePCUc\n"
    "\tmovs r3, #0xe6\n"
    "\tlsls r3, r3, #1\n"
    "\tadds r0, r7, r3\n"
    "\tmov r1, r8\n"
    "\tstr r1, [r0]\n"
    "\tstr r1, [r0, #4]\n"
    "\tmovs r2, #0xea\n"
    "\tlsls r2, r2, #1\n"
    "\tadds r0, r7, r2\n"
    "\tstr r1, [r0, #4]\n"
    "\tadds r3, #0x10\n"
    "\tadds r4, r7, r3\n"
    "\tstr r1, [r4, #4]\n"
    "\tmovs r0, #0x18\n"
    "\tbl malloc\n"
    "\tcmp r0, #0\n"
    "\tbne .L0807877E\n"
    "\tmovs r0, #0x18\n"
    "\tbl RetryMemoryAllocation\n"
    ".L0807877E:\n"
    "\tstr r0, [r4, #4]\n"
    "\tmov r1, r8\n"
    "\tstr r1, [r4, #8]\n"
    "\tstr r1, [r4, #0xc]\n"
    "\tstrb r1, [r0]\n"
    "\tstr r1, [r0, #4]\n"
    "\tldr r0, [r4, #4]\n"
    "\tstr r0, [r0, #8]\n"
    "\tldr r0, [r4, #4]\n"
    "\tstr r0, [r0, #0xc]\n"
    "\tmovs r4, #0\n"
    "\tldrh r5, [r5, #0x22]\n"
    "\tmov r2, sl\n"
    "\tstr r2, [sp, #0x8c]\n"
    "\tmov r3, sb\n"
    "\tstr r3, [sp, #0x84]\n"
    "\tmov sb, r6\n"
    "\tmov r0, sp\n"
    "\tadds r0, #0x24\n"
    "\tstr r0, [sp, #0x80]\n"
    "\tmov r1, sp\n"
    "\tadds r1, #0x64\n"
    "\tstr r1, [sp, #0x88]\n"
    "\tadd r2, sp, #0x6c\n"
    "\tmov sl, r2\n"
    "\tcmp r4, r5\n"
    "\tbhs .L080787D0\n"
    ".L080787B4:\n"
    "\tadd r0, sp, #0x24\n"
    "\tadds r1, r7, #0\n"
    "\tadds r1, #0x28\n"
    "\tadds r2, r4, #0\n"
    "\tbl GetGroupData__C22IndexedResourceArchiveUi\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x20\n"
    "\tadd r1, sp, #0x24\n"
    "\tbl LoadResourceSprite\n"
    "\tadds r4, #1\n"
    "\tcmp r4, r5\n"
    "\tblo .L080787B4\n"
    ".L080787D0:\n"
    "\tldr r1, .L08078A08 @ =gTownMapResourceIds\n"
    "\tadd r0, sp, #0x24\n"
    "\tmovs r2, #8\n"
    "\tbl memcpy\n"
    "\tmovs r6, #0\n"
    "\tmov r8, sl\n"
    ".L080787DE:\n"
    "\tlsls r0, r6, #1\n"
    "\tldr r3, [sp, #0x80]\n"
    "\tadds r0, r3, r0\n"
    "\tldrh r2, [r0]\n"
    "\tldr r0, [sp, #0x88]\n"
    "\tmov r1, sb\n"
    "\tbl Resolve__C22IndexedResourceArchiveUi\n"
    "\tldr r0, [sp, #0x64]\n"
    "\tldr r1, [sp, #0x68]\n"
    "\tstr r0, [sp, #0x6c]\n"
    "\tstr r1, [sp, #0x70]\n"
    "\tmovs r4, #0\n"
    "\tldr r0, [sp, #0x6c]\n"
    "\tmovs r1, #0\n"
    "\tcmp r0, #0\n"
    "\tbeq .L08078804\n"
    "\tmov r0, sl\n"
    "\tldrh r1, [r0, #4]\n"
    ".L08078804:\n"
    "\tadds r5, r1, #0\n"
    "\tadds r6, #1\n"
    "\tcmp r4, r5\n"
    "\tbhs .L0807882E\n"
    ".L0807880C:\n"
    "\tlsls r0, r4, #2\n"
    "\tmov r2, r8\n"
    "\tldr r1, [r2]\n"
    "\tadds r1, r1, r0\n"
    "\tldrh r2, [r1]\n"
    "\tadd r0, sp, #0x44\n"
    "\tmov r1, sb\n"
    "\tbl GetGroupData__C22IndexedResourceArchiveUi\n"
    "\tadds r0, r7, #0\n"
    "\tadds r0, #0x20\n"
    "\tadd r1, sp, #0x44\n"
    "\tbl LoadResourceSprite\n"
    "\tadds r4, #1\n"
    "\tcmp r4, r5\n"
    "\tblo .L0807880C\n"
    ".L0807882E:\n"
    "\tcmp r6, #3\n"
    "\tbls .L080787DE\n"
    "\tldr r0, [r7, #8]\n"
    "\tadds r0, #0x14\n"
    "\tbl GetName__C4Farm\n"
    "\tmov sb, r0\n"
    "\tldr r6, [sp, #0x8c]\n"
    "\tmov r4, sb\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r3, r6, r0\n"
    "\tmov r8, r3\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .L08078872\n"
    "\tadds r0, r4, #0\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .L08078860\n"
    "\tadds r4, r5, #0\n"
    ".L08078860:\n"
    "\tmov r0, r8\n"
    "\tmov r1, sb\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tmov r0, r8\n"
    "\tadds r1, r0, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".L08078872:\n"
    "\tldr r1, .L08078A0C @ =gText_TownMap_PlayerFarmNameSuffix\n"
    "\tmov sb, r1\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r2, r6, r0\n"
    "\tmov r8, r2\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .L080788A8\n"
    "\tmov r0, sb\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .L08078896\n"
    "\tadds r4, r5, #0\n"
    ".L08078896:\n"
    "\tmov r0, r8\n"
    "\tmov r1, sb\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tmov r3, r8\n"
    "\tadds r1, r3, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".L080788A8:\n"
    "\tldr r0, .L08078A10 @ =gText_TownMap_PlayerFarmDescription\n"
    "\tmov r8, r0\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r6, r6, r0\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .L080788DA\n"
    "\tmov r0, r8\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .L080788CA\n"
    "\tadds r4, r5, #0\n"
    ".L080788CA:\n"
    "\tadds r0, r6, #0\n"
    "\tmov r1, r8\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tadds r1, r6, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".L080788DA:\n"
    "\tldr r0, [r7, #8]\n"
    "\tadds r0, #0x14\n"
    "\tbl GetName__C4Farm\n"
    "\tmov sb, r0\n"
    "\tldr r6, [sp, #0x84]\n"
    "\tmov r4, sb\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r1, r6, r0\n"
    "\tmov r8, r1\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .L0807891A\n"
    "\tadds r0, r4, #0\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .L08078908\n"
    "\tadds r4, r5, #0\n"
    ".L08078908:\n"
    "\tmov r0, r8\n"
    "\tmov r1, sb\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tmov r2, r8\n"
    "\tadds r1, r2, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".L0807891A:\n"
    "\tldr r3, .L08078A14 @ =gText_TownMap_PlayerFarmLabel\n"
    "\tmov r8, r3\n"
    "\tadds r0, r6, #0\n"
    "\tbl strlen\n"
    "\tadds r6, r6, r0\n"
    "\tmovs r1, #0x7f\n"
    "\tsubs r5, r1, r0\n"
    "\tcmp r5, #0\n"
    "\tbeq .L0807894C\n"
    "\tmov r0, r8\n"
    "\tbl strlen\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, r5\n"
    "\tbls .L0807893C\n"
    "\tadds r4, r5, #0\n"
    ".L0807893C:\n"
    "\tadds r0, r6, #0\n"
    "\tmov r1, r8\n"
    "\tadds r2, r4, #0\n"
    "\tbl memcpy\n"
    "\tadds r1, r6, r4\n"
    "\tmovs r0, #0\n"
    "\tstrb r0, [r1]\n"
    ".L0807894C:\n"
    "\tldr r4, [r7, #8]\n"
    "\tldr r0, .L08078A18 @ =0x00001BD8\n"
    "\tadds r5, r4, r0\n"
    "\tadd r0, sp, #0x2c\n"
    "\tadds r1, r5, #0\n"
    "\tbl GetLocation__C6Farmer\n"
    "\tadds r0, r7, #0\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r2, #0\n"
    "\tbl AddTownMapMarker\n"
    "\tldr r1, [r7, #8]\n"
    "\tldr r2, .L08078A1C @ =0x0000219C\n"
    "\tadds r0, r1, r2\n"
    "\tldrb r0, [r0]\n"
    "\tlsls r0, r0, #0x1b\n"
    "\tcmp r0, #0\n"
    "\tblt .L08078986\n"
    "\tldr r3, .L08078A20 @ =0x00001C70\n"
    "\tadds r1, r1, r3\n"
    "\tadd r0, sp, #0x2c\n"
    "\tbl __5ActorRC5Actor\n"
    "\tadds r0, r7, #0\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r2, #1\n"
    "\tbl AddTownMapMarker\n"
    ".L08078986:\n"
    "\tadds r0, r5, #0\n"
    "\tbl HasShippingBasket__C6Farmer\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbeq .L080789C4\n"
    "\tldr r0, .L08078A24 @ =0x00001C2C\n"
    "\tadds r4, r4, r0\n"
    "\tadds r0, r4, #0\n"
    "\tbl IsHeldItemEmpty\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbne .L080789AC\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetKind__C8HeldItem\n"
    "\tcmp r0, #4\n"
    "\tbeq .L080789C4\n"
    ".L080789AC:\n"
    "\tldr r1, [r7, #8]\n"
    "\tmovs r2, #0xe5\n"
    "\tlsls r2, r2, #5\n"
    "\tadds r1, r1, r2\n"
    "\tadd r0, sp, #0x2c\n"
    "\tbl GetLocation__C9MoreItems\n"
    "\tadds r0, r7, #0\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r2, #3\n"
    "\tbl AddTownMapMarker\n"
    ".L080789C4:\n"
    "\tadds r0, r5, #0\n"
    "\tbl HasDogBall__C6Farmer\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbeq .L08078AA6\n"
    "\tadds r4, r5, #0\n"
    "\tadds r4, #0x54\n"
    "\tadds r0, r4, #0\n"
    "\tbl IsHeldItemEmpty\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbne .L08078A32\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetKind__C8HeldItem\n"
    "\tcmp r0, #1\n"
    "\tbne .L08078A32\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetArticle__C8HeldItem\n"
    "\tadds r1, r0, #0\n"
    "\tadd r0, sp, #0x74\n"
    "\tb .L08078A28\n"
    "\t.align 2, 0\n"
    ".L080789F8: .word __vt_14TownMapUiScene\n"
    ".L080789FC: .word __vt_13TownMapUiCore\n"
    ".L08078A00: .word gUiHandCursorArchive\n"
    ".L08078A04: .word gUnk_087537D0\n"
    ".L08078A08: .word gTownMapResourceIds\n"
    ".L08078A0C: .word gText_TownMap_PlayerFarmNameSuffix\n"
    ".L08078A10: .word gText_TownMap_PlayerFarmDescription\n"
    ".L08078A14: .word gText_TownMap_PlayerFarmLabel\n"
    ".L08078A18: .word 0x00001BD8\n"
    ".L08078A1C: .word 0x0000219C\n"
    ".L08078A20: .word 0x00001C70\n"
    ".L08078A24: .word 0x00001C2C\n"
    ".L08078A28:\n"
    "\tstrb r1, [r0]\n"
    "\tbl GetId__C7Article\n"
    "\tcmp r0, #0x35\n"
    "\tbeq .L08078AA6\n"
    ".L08078A32:\n"
    "\tadds r0, r5, #0\n"
    "\tadds r0, #0x60\n"
    "\tmovs r1, #0x35\n"
    "\tbl GetFirstSlotWithArticle__C8RucksackUi\n"
    "\tcmp r0, #0\n"
    "\tbge .L08078AA6\n"
    "\tldr r0, [r7, #8]\n"
    "\tmovs r3, #0xfa\n"
    "\tlsls r3, r3, #1\n"
    "\tadds r0, r0, r3\n"
    "\tbl GetShelf__C9FarmHouse\n"
    "\tcmp r0, #0\n"
    "\tbeq .L08078A5A\n"
    "\tmovs r1, #0x35\n"
    "\tbl GetFirstSlotWith__C5ShelfUi\n"
    "\tcmp r0, #0\n"
    "\tbge .L08078A70\n"
    ".L08078A5A:\n"
    "\tldr r1, [r7, #8]\n"
    "\tldr r0, .L08078A6C @ =0x00001CCC\n"
    "\tadds r1, r1, r0\n"
    "\tadds r0, r7, #0\n"
    "\tmovs r2, #2\n"
    "\tbl AddTownMapMarker\n"
    "\tb .L08078AA6\n"
    "\t.align 2, 0\n"
    ".L08078A6C: .word 0x00001CCC\n"
    ".L08078A70:\n"
    "\tadd r1, sp, #0x2c\n"
    "\tmovs r4, #0x1d\n"
    "\tldrh r2, [r1]\n"
    "\tldr r3, .L08078AE4 @ =0xFFFFFC00\n"
    "\tadds r0, r3, #0\n"
    "\tands r0, r2\n"
    "\torrs r0, r4\n"
    "\tstrh r0, [r1]\n"
    "\tldrb r4, [r1, #1]\n"
    "\tmovs r2, #3\n"
    "\tadds r0, r2, #0\n"
    "\tands r0, r4\n"
    "\tstrb r0, [r1, #1]\n"
    "\tldrh r4, [r1, #2]\n"
    "\tadds r0, r3, #0\n"
    "\tands r0, r4\n"
    "\tstrh r0, [r1, #2]\n"
    "\tldrb r0, [r1, #3]\n"
    "\tands r2, r0\n"
    "\tstrb r2, [r1, #3]\n"
    "\tldrh r0, [r1, #4]\n"
    "\tands r3, r0\n"
    "\tstrh r3, [r1, #4]\n"
    "\tadds r0, r7, #0\n"
    "\tmovs r2, #2\n"
    "\tbl AddTownMapMarker\n"
    ".L08078AA6:\n"
    "\tldr r1, [sp, #0xc]\n"
    "\tcmp r1, #0\n"
    "\tbeq .L08078AB8\n"
    "\tldr r0, [r1]\n"
    "\tldr r2, [r0, #8]\n"
    "\tadds r0, r1, #0\n"
    "\tmovs r1, #3\n"
    "\tbl _call_via_r2\n"
    ".L08078AB8:\n"
    "\tldr r1, [sp, #0x78]\n"
    "\tstr r7, [r1, #4]\n"
    "\tldr r2, [sp, #0x7c]\n"
    "\tldr r1, [r2]\n"
    "\tcmp r1, #0\n"
    "\tbeq .L08078AD0\n"
    "\tldr r0, [r1]\n"
    "\tldr r2, [r0, #8]\n"
    "\tadds r0, r1, #0\n"
    "\tmovs r1, #3\n"
    "\tbl _call_via_r2\n"
    ".L08078AD0:\n"
    "\tldr r0, [sp, #0x78]\n"
    "\tadd sp, #0x90\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r1}\n"
    "\tbx r1\n"
    "\t.align 2, 0\n"
    ".L08078AE4: .word 0xFFFFFC00\n"
    ".L08078AE8:\n"
);

#endif

TownMapUiScene::~TownMapUiScene()
{
    delete core;
}


asm_unified(
    ".text\n"
    "    .global Run__14TownMapUiScene\n"
    "    .thumb_func\n"
    "Run__14TownMapUiScene:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x44\n"
    "    str r0, [sp, #0x34]\n"
    "    str r0, [sp, #0x38]\n"
    "    ldr r7, [r1, #4]\n"
    "    adds r0, r7, #0\n"
    "\tbl GetHardwareDisplayState\n"
    "    adds r2, r0, #0\n"
    "    adds r5, r2, #0\n"
    "    add r1, sp, #0x10\n"
    "    movs r3, #0xe2\n"
    "    lsls r3, r3, #5\n"
    "    adds r0, r3, #0\n"
    "    strh r0, [r1]\n"
    "    strh r0, [r2]\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r3, .Lraw_code_0803EE94_67358_4\n"
    "    adds r0, r0, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    bge .Lraw_code_0803EE94_67332_4\n"
    "    movs r0, #0xf2\n"
    "    lsls r0, r0, #5\n"
    "    strh r0, [r2]\n"
    ".Lraw_code_0803EE94_67332_4:\n"
    "    movs r1, #0xf2\n"
    "    lsls r1, r1, #5\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sp\n"
    "    strh r0, [r2, #0x10]\n"
    "    strh r0, [r5, #0xe]\n"
    "    movs r3, #0xea\n"
    "    lsls r3, r3, #5\n"
    "    adds r0, r3, #0\n"
    "    strh r0, [r2, #0x10]\n"
    "    strh r0, [r5, #0xc]\n"
    "    adds r0, r7, #0\n"
    "\tbl LoadTownMapBackground\n"
    "    ldr r1, .Lraw_code_0803EE94_67358_8\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sp\n"
    "    strh r0, [r2, #0x10]\n"
    "    strh r0, [r5, #0xa]\n"
    "    ldr r0, .Lraw_code_0803EE94_67359_0\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .Lraw_code_0803EE94_67360_0\n"
    "    ldr r2, [r1]\n"
    "    ldr r1, .Lraw_code_0803EE94_67361_0\n"
    "\tbl CopyHardwareDma3\n"
    "    movs r0, #0\n"
    "    ldr r1, .Lraw_code_0803EE94_67361_4\n"
    "    movs r2, #0x20\n"
    "\tbl FillHardwareDma3\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    ldr r1, .Lraw_code_0803EE94_67361_8\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #4\n"
    "\tbl FillHardwareDma3\n"
    "    movs r0, #3\n"
    "    str r0, [sp]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #4]\n"
    "    movs r0, #0xf\n"
    "    str r0, [sp, #8]\n"
    "    ldr r0, .Lraw_code_0803EE94_67361_8\n"
    "    movs r1, #0x13\n"
    "    movs r2, #0xa\n"
    "    movs r3, #0xb\n"
    "\tbl DrawUiTextWindowBorder\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x1c\n"
    "    ldr r1, [r7, #8]\n"
    "    adds r1, #0x10\n"
    "    adds r0, r4, #0\n"
    "    movs r2, #1\n"
    "\tbl UpdateMapClockStatusHudCalendar\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r1, [r0, #8]\n"
    "    adds r0, r4, #0\n"
    "\tbl SetMapClockStatusHudUnkSelector\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x18\n"
    "\tbl func_08050D68\n"
    "    ldrh r0, [r5, #8]\n"
    "    movs r1, #0x40\n"
    "    orrs r0, r1\n"
    "    strh r0, [r5, #8]\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #0xf0\n"
    "    lsls r1, r1, #7\n"
    "    movs r2, #0xc8\n"
    "    lsls r2, r2, #6\n"
    "\tbl UpdateTownMapHotspot\n"
    "    adds r0, r7, #0\n"
    "\tbl FadeInTownMap\n"
    "    mov r3, sp\n"
    "    adds r3, #0x24\n"
    "    str r3, [sp, #0x3c]\n"
    "    mov r0, sp\n"
    "    adds r0, #0x2c\n"
    "    str r0, [sp, #0x40]\n"
    "    b .Lraw_code_0803EE94_67407_0\n"
    ".Lraw_code_0803EE94_67358_4: .word 0x00002210\n"
    ".Lraw_code_0803EE94_67358_8: .word 0x00001C48\n"
    ".Lraw_code_0803EE94_67359_0: .word gUiSharedTiles\n"
    ".Lraw_code_0803EE94_67360_0: .word gUiSharedTileByteCount\n"
    ".Lraw_code_0803EE94_67361_0: .word 0x06008000\n"
    ".Lraw_code_0803EE94_67361_4: .word 0x0600FFE0\n"
    ".Lraw_code_0803EE94_67361_8: .word 0x0600E000\n"
    ".Lraw_code_0803EE94_67362_0:\n"
    "    movs r4, #1\n"
    "    movs r0, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_67389_0\n"
    "    ldr r6, [r7, #0x10]\n"
    "    cmp r6, #1\n"
    "    bne .Lraw_code_0803EE94_67386_2\n"
    "    adds r5, r7, #0\n"
    "    adds r5, #0x94\n"
    "    ldr r1, [r5]\n"
    "    cmp r1, #0x28\n"
    "    beq .Lraw_code_0803EE94_67384_12\n"
    "    ldr r2, .Lraw_code_0803EE94_67383_0\n"
    "    mov r8, r2\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r1\n"
    "    lsls r0, r0, #2\n"
    "    mov r1, r8\n"
    "    adds r1, #8\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r0, .Lraw_code_0803EE94_67384_0\n"
    "    cmp r1, r0\n"
    "    bgt .Lraw_code_0803EE94_67384_12\n"
    "    movs r0, #0xb1\n"
    "\tbl StartHardwareSong\n"
    "    add r4, sp, #0x1c\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0\n"
    "\tbl __23HardwareMusicPlayerSlotUc\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "\tbl FadeOut__23HardwareMusicPlayerSlotUs\n"
    "    ldr r0, [r5]\n"
    "    lsls r2, r0, #2\n"
    "    adds r2, r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    add r2, r8\n"
    "    ldr r0, [r7, #0xc]\n"
    "    strb r6, [r0, #4]\n"
    "    ldr r0, [r7, #0xc]\n"
    "    adds r0, #6\n"
    "    movs r3, #0xc\n"
    "    ldrsh r6, [r2, r3]\n"
    "    movs r3, #0xe\n"
    "    ldrsh r1, [r2, r3]\n"
    "    mov sb, r1\n"
    "    add r1, sp, #0x14\n"
    "    ldr r3, [r2, #8]\n"
    "    ldr r2, .Lraw_code_0803EE94_67384_4\n"
    "    mov sl, r2\n"
    "    mov r2, sl\n"
    "    ands r3, r2\n"
    "    ldrh r4, [r1]\n"
    "    ldr r2, .Lraw_code_0803EE94_67384_8\n"
    "    mov r8, r2\n"
    "    ands r2, r4\n"
    "    orrs r2, r3\n"
    "    strh r2, [r1]\n"
    "    lsls r6, r6, #0x10\n"
    "    lsrs r3, r6, #0x10\n"
    "    movs r2, #0x3f\n"
    "    mov ip, r2\n"
    "    ands r3, r2\n"
    "    lsls r3, r3, #2\n"
    "    ldrb r5, [r1, #1]\n"
    "    movs r4, #3\n"
    "    adds r2, r4, #0\n"
    "    ands r2, r5\n"
    "    orrs r2, r3\n"
    "    strb r2, [r1, #1]\n"
    "    lsrs r6, r6, #0x16\n"
    "    mov r3, sl\n"
    "    ands r6, r3\n"
    "    ldrh r3, [r1, #2]\n"
    "    mov r2, r8\n"
    "    ands r2, r3\n"
    "    orrs r2, r6\n"
    "    strh r2, [r1, #2]\n"
    "    mov r2, sb\n"
    "    lsls r2, r2, #0x10\n"
    "    mov sb, r2\n"
    "    lsrs r2, r2, #0x10\n"
    "    mov r3, ip\n"
    "    ands r2, r3\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r3, [r1, #3]\n"
    "    ands r4, r3\n"
    "    orrs r4, r2\n"
    "    strb r4, [r1, #3]\n"
    "    mov r2, sb\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r3, sl\n"
    "    ands r2, r3\n"
    "    mov sb, r2\n"
    "    ldrh r2, [r1, #4]\n"
    "    mov r3, r8\n"
    "    ands r3, r2\n"
    "    mov r2, sb\n"
    "    orrs r3, r2\n"
    "    strh r3, [r1, #4]\n"
    "    movs r2, #6\n"
    "\tbl memcpy\n"
    "    b .Lraw_code_0803EE94_67411_12\n"
    "    .align 2, 0\n"
    ".Lraw_code_0803EE94_67383_0: .word gTownMapHotspots\n"
    ".Lraw_code_0803EE94_67384_0: .word 0x00000233\n"
    ".Lraw_code_0803EE94_67384_4: .word 0x000003FF\n"
    ".Lraw_code_0803EE94_67384_8: .word 0xFFFFFC00\n"
    ".Lraw_code_0803EE94_67384_12:\n"
    "    movs r0, #0xc7\n"
    "\tbl StartHardwareSong\n"
    "    b .Lraw_code_0803EE94_67389_0\n"
    ".Lraw_code_0803EE94_67386_2:\n"
    "    movs r0, #0xca\n"
    "\tbl StartHardwareSong\n"
    "    ldrb r0, [r7, #0x14]\n"
    "    eors r0, r4\n"
    "    strb r0, [r7, #0x14]\n"
    ".Lraw_code_0803EE94_67389_0:\n"
    "    adds r0, r7, #0\n"
    "\tbl GetHardwareHeldKeys\n"
    "    adds r3, r0, #0\n"
    "    str r3, [sp, #0x20]\n"
    "    movs r5, #0\n"
    "    movs r2, #0\n"
    "    movs r4, #0\n"
    "    lsls r1, r3, #0x18\n"
    "    lsls r0, r3, #0x19\n"
    "    lsrs r1, r1, #0x1f\n"
    "    lsrs r0, r0, #0x1f\n"
    "    cmp r1, r0\n"
    "    beq .Lraw_code_0803EE94_67393_6\n"
    "    lsls r1, r3, #0x1a\n"
    "    lsls r0, r3, #0x1b\n"
    "    lsrs r4, r1, #0x1f\n"
    "    lsrs r0, r0, #0x1f\n"
    "    eors r4, r0\n"
    ".Lraw_code_0803EE94_67393_6:\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #2\n"
    "    cmp r4, #0\n"
    "    beq .Lraw_code_0803EE94_67394_0\n"
    "    subs r3, #0x96\n"
    ".Lraw_code_0803EE94_67394_0:\n"
    "    add r4, sp, #0x20\n"
    "    ldrb r1, [r4, #1]\n"
    "    movs r0, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_67394_14\n"
    "    lsls r3, r3, #1\n"
    ".Lraw_code_0803EE94_67394_14:\n"
    "    movs r0, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_67395_12\n"
    "    lsrs r0, r3, #0x1f\n"
    "    adds r0, r3, r0\n"
    "    asrs r3, r0, #1\n"
    ".Lraw_code_0803EE94_67395_12:\n"
    "    ldrb r1, [r4]\n"
    "    movs r0, #0x80\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_67396_8\n"
    "    adds r2, r3, #0\n"
    ".Lraw_code_0803EE94_67396_8:\n"
    "    movs r0, #0x40\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_67397_2\n"
    "    subs r2, r2, r3\n"
    ".Lraw_code_0803EE94_67397_2:\n"
    "    movs r0, #0x20\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_67397_12\n"
    "    rsbs r5, r3, #0\n"
    ".Lraw_code_0803EE94_67397_12:\n"
    "    movs r0, #0x10\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Lraw_code_0803EE94_67398_6\n"
    "    adds r5, r5, r3\n"
    ".Lraw_code_0803EE94_67398_6:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r5, #0\n"
    "\tbl UpdateTownMapHotspot\n"
    "    movs r3, #0xe6\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r7, r3\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [r0, #4]\n"
    "    cmp r4, r5\n"
    "    beq .Lraw_code_0803EE94_67403_6\n"
    ".Lraw_code_0803EE94_67401_12:\n"
    "    adds r0, r4, #0\n"
    "    adds r0, #8\n"
    "\tbl UpdateIndexedResourceHandle\n"
    "    adds r4, #0x1c\n"
    "    cmp r4, r5\n"
    "    bne .Lraw_code_0803EE94_67401_12\n"
    ".Lraw_code_0803EE94_67403_6:\n"
    "    adds r0, r7, #0\n"
    "\tbl DrawTownMap\n"
    "    adds r0, r7, #0\n"
    "\tbl UpdateHardwareFrame\n"
    ".Lraw_code_0803EE94_67407_0:\n"
    "    adds r0, r7, #0\n"
    "\tbl UpdateHardwareInput\n"
    "    adds r0, r7, #0\n"
    "\tbl GetHardwarePressedKeys\n"
    "    adds r1, r0, #0\n"
    "    movs r0, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Lraw_code_0803EE94_67411_12\n"
    "    b .Lraw_code_0803EE94_67362_0\n"
    ".Lraw_code_0803EE94_67411_12:\n"
    "    adds r0, r7, #0\n"
    "\tbl FadeOutTownMap\n"
    "    ldr r0, [r7, #0xc]\n"
    "    movs r4, #0\n"
    "    str r4, [r7, #0xc]\n"
    "    str r0, [sp, #0x10]\n"
    "    add r1, sp, #0x10\n"
    "    str r1, [sp, #0x24]\n"
    "    ldr r2, [sp, #0x3c]\n"
    "    str r0, [r2, #4]\n"
    "    str r4, [sp, #0x10]\n"
    "    str r0, [sp, #0xc]\n"
    "    adds r1, r4, #0\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_67417_0\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "\tbl _call_via_r2\n"
    ".Lraw_code_0803EE94_67417_0:\n"
    "    ldr r1, [sp, #0xc]\n"
    "    add r3, sp, #0xc\n"
    "    str r3, [sp, #0x2c]\n"
    "    ldr r0, [sp, #0x40]\n"
    "    str r1, [r0, #4]\n"
    "    ldr r0, [sp, #0x2c]\n"
    "    str r4, [r0]\n"
    "    ldr r2, [sp, #0x38]\n"
    "    str r1, [r2]\n"
    "    ldr r1, [sp, #0xc]\n"
    "    cmp r1, #0\n"
    "    beq .Lraw_code_0803EE94_67421_0\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "\tbl _call_via_r2\n"
    ".Lraw_code_0803EE94_67421_0:\n"
    "    ldr r0, [sp, #0x34]\n"
    "    add sp, #0x44\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "\n"
);

// TownMapUiScene copies these four IDs then resolves each from the Town Map
// indexed resource archive before its UI is created.
u16 const gTownMapResourceIds[] = {
        0x0000,
        0x0001,
        0x0003,
        0x0002,
    };

// The selected regional labels and descriptions immediately precede the
// native Town Map tables in all four ROMs.
#include FOMT_TEXT_INCLUDE(town_map_1.cc)

TownMapHotspot const gTownMapHotspots[TOWN_MAP_HOTSPOT_COUNT] = {
    { gText_TownMap_MountainCottageLabel, gText_TownMap_MountainCottageLabel, MAP_MOTHERS_HILL_MIDDLE, 0x0168, 0x0090, 0x02, 0x29, 0x14, 0x37 },
    { gText_TownMap_SeasideCottageLabel, gText_TownMap_SeasideCottageLabel, MAP_MINERAL_BEACH, 0x0104, 0x01F8, 0xDB, 0x31, 0xEC, 0x42 },
    { gText_TownMap_TownCottageLabel, gText_TownMap_TownCottageLabel, MAP_SOUTH_SIDE_TOWN, 0x0224, 0x006A, 0x70, 0x30, 0x7E, 0x3A },
    { gText_TownMap_TimeWindowSeasonDescription, gText_TownMap_TimeWindowSeasonDescription, MAP_NONE, 0x0000, 0x0000, 0x9C, 0x54, 0xAB, 0x5B },
    { gText_TownMap_TimeWindowDateDescription, gText_TownMap_TimeWindowDateDescription, MAP_NONE, 0x0000, 0x0000, 0xAC, 0x54, 0xC3, 0x5B },
    { gText_TownMap_TimeWindowDayDescription, gText_TownMap_TimeWindowDayDescription, MAP_NONE, 0x0000, 0x0000, 0xC4, 0x54, 0xDB, 0x5B },
    { gText_TownMap_TimeWindowTimeDescription, gText_TownMap_TimeWindowTimeDescription, MAP_NONE, 0x0000, 0x0000, 0x9C, 0x5C, 0xDB, 0x68 },
    { gText_TownMap_TimeWindowWeatherDescription, gText_TownMap_TimeWindowWeatherDescription, MAP_NONE, 0x0000, 0x0000, 0xDC, 0x54, 0xEC, 0x68 },
    { gText_TownMap_TimeWindowLabel, gText_TownMap_TimeWindowLabel, MAP_NONE, 0x0000, 0x0000, 0x98, 0x50, 0xF0, 0x68 },
    { gText_TownMap_BasilHouseLabel, gText_TownMap_BasilHouseLabel, MAP_NORTH_SIDE_TOWN, 0x00C8, 0x00A8, 0x50, 0x02, 0x58, 0x0F },
    { gText_TownMap_MaryLibraryDescription, gText_TownMap_MaryLibraryHours, MAP_NORTH_SIDE_TOWN, 0x0114, 0x00B0, 0x59, 0x02, 0x5E, 0x0F },
    { gText_TownMap_EllenHouseLabel, gText_TownMap_EllenHouseLabel, MAP_NORTH_SIDE_TOWN, 0x0190, 0x00A8, 0x61, 0x02, 0x6B, 0x0F },
    { gText_TownMap_MayorHouseLabel, gText_TownMap_MayorHouseLabel, MAP_NORTH_SIDE_TOWN, 0x01E0, 0x00A8, 0x6D, 0x02, 0x77, 0x0F },
    { gText_TownMap_SupermarketDescription, gText_TownMap_SupermarketHours, MAP_NORTH_SIDE_TOWN, 0x02B0, 0x00A8, 0x7C, 0x02, 0x8F, 0x0F },
    { gText_TownMap_MineralClinicDescription, gText_TownMap_MineralClinicHours, MAP_NORTH_SIDE_TOWN, 0x0358, 0x00A8, 0x98, 0x02, 0xA8, 0x0F },
    { gText_TownMap_ChurchDescription, gText_TownMap_ChurchHours, MAP_NORTH_SIDE_TOWN, 0x04D0, 0x00A8, 0xB1, 0x02, 0xC7, 0x0F },
    { gText_TownMap_AjaWineryDescription, gText_TownMap_AjaWineryHours, MAP_NORTH_SIDE_TOWN, 0x00E8, 0x01E8, 0x52, 0x16, 0x71, 0x22 },
    { gText_TownMap_DukeCellarLabel, gText_TownMap_DukeCellarLabel, MAP_NORTH_SIDE_TOWN, 0x013C, 0x01D0, 0x61, 0x16, 0x68, 0x1E },
    { gText_TownMap_DougsInnDescription, gText_TownMap_DougsInnHours, MAP_NORTH_SIDE_TOWN, 0x0278, 0x01F0, 0x78, 0x17, 0x8A, 0x22 },
    { gText_TownMap_HarvestSpritesHomeDescription, gText_TownMap_HarvestSpritesHomeHours, MAP_BEHIND_CHURCH, 0x0174, 0x0138, 0xD8, 0x00, 0xDF, 0x08 },
    { gText_TownMap_ZackHouseDescription, gText_TownMap_ZackHouseLabel, MAP_MINERAL_BEACH, 0x00D4, 0x0078, 0xD2, 0x22, 0xDE, 0x2B },
    { gText_TownMap_KaiSeasideLodgeDescription, gText_TownMap_KaiSeasideLodgeHours, MAP_MINERAL_BEACH, 0x0054, 0x0078, 0xC8, 0x22, 0xCF, 0x2B },
    { gText_TownMap_SaibaraBlacksmithDescription, gText_TownMap_SaibaraBlacksmithHours, MAP_SOUTH_SIDE_TOWN, 0x0128, 0x0078, 0x56, 0x2B, 0x68, 0x3A },
    { gText_TownMap_YodelFarmDescription, gText_TownMap_YodelFarmHours, MAP_SOUTH_SIDE_TOWN, 0x03E0, 0x00F0, 0x94, 0x3C, 0xBF, 0x4E },
    { gText_TownMap_PoultryFarmDescription, gText_TownMap_PoultryFarmHours, MAP_SOUTH_SIDE_TOWN, 0x023C, 0x00E8, 0x6C, 0x3C, 0x80, 0x4E },
    { gText_TownMap_WoodcutterHouseDescription, gText_TownMap_WoodcutterHouseHours, MAP_FOREST, 0x0264, 0x00F8, 0x74, 0x51, 0x7B, 0x5D },
    { gText_TownMap_LakeMineDescription, gText_TownMap_LakeMineLabel, MAP_MOTHERS_HILL_MIDDLE, 0x01A8, 0x01C0, 0x04, 0x4A, 0x11, 0x55 },
    { gText_TownMap_SpringMineDescription, gText_TownMap_SpringMineLabel, MAP_MOTHERS_HILL_MIDDLE, 0x0384, 0x015E, 0x22, 0x3A, 0x2F, 0x45 },
    { gText_TownMap_HotSpringDescription, gText_TownMap_HotSpringLabel, MAP_MOTHERS_HILL_MIDDLE, 0x0358, 0x0218, 0x28, 0x4A, 0x37, 0x58 },
    { gText_TownMap_Empty, gText_TownMap_Empty, MAP_FARM, 0x00E4, 0x0078, 0x41, 0x3D, 0x66, 0x59 },
    { gText_TownMap_NorthMineralTownDescription, gText_TownMap_NorthMineralTownLabel, MAP_NORTH_SIDE_TOWN, 0x0068, 0x02A8, 0x41, 0x00, 0xC6, 0x27 },
    { gText_TownMap_RearChurchDescription, gText_TownMap_RearChurchLabel, MAP_BEHIND_CHURCH, 0x014C, 0x0170, 0xC7, 0x00, 0xE4, 0x20 },
    { gText_TownMap_RoseSquareDescription, gText_TownMap_RoseSquareLabel, MAP_ROSE_SQUARE, 0x00DC, 0x01B0, 0xAB, 0x28, 0xC7, 0x36 },
    { gText_TownMap_MineralBeachDescription, gText_TownMap_MineralBeachLabel, MAP_MINERAL_BEACH, 0x0018, 0x0118, 0xC8, 0x21, 0xEA, 0x48 },
    { gText_TownMap_SouthMineralTownDescription, gText_TownMap_SouthMineralTownLabel, MAP_SOUTH_SIDE_TOWN, 0x0068, 0x01F0, 0x41, 0x28, 0xAA, 0x3C },
    { gText_TownMap_SouthMineralTownDescription, gText_TownMap_SouthMineralTownLabel, MAP_SOUTH_SIDE_TOWN, 0x0068, 0x01F0, 0x67, 0x37, 0xC7, 0x50 },
    { gText_TownMap_ForestDescription, gText_TownMap_ForestLabel, MAP_FOREST, 0x00A8, 0x0018, 0x67, 0x51, 0xC7, 0x5A },
    { gText_TownMap_ForestDescription, gText_TownMap_ForestLabel, MAP_FOREST, 0x00A8, 0x0018, 0x41, 0x5A, 0xB9, 0x67 },
    { gText_TownMap_MothersHillPeakDescription, gText_TownMap_MothersHillPeakLabel, MAP_MOTHERS_HILL_SUMMIT, 0x00EC, 0x01D0, 0x10, 0x00, 0x28, 0x14 },
    { gText_TownMap_MothersHillDescription, gText_TownMap_MothersHillLabel, MAP_MOTHERS_HILL_MIDDLE, 0x0497, 0x02F0, 0x00, 0x20, 0x40, 0x67 },
};

TownMapAreaLookup const gTownMapAreaLookup[TOWN_MAP_AREA_LOOKUP_COUNT] = {
        /* 0x00 */ { { 0x21, 0x5C }, gTownMapAreaBounds.map_000 },
        /* 0x01 */ { { 0xD3, 0x34 }, gTownMapAreaBounds.map_001 },
        /* 0x02 */ { { 0x54, 0x50 }, nullptr },
        /* 0x03 */ { { 0x8C, 0x5E }, gTownMapAreaBounds.map_003 },
        /* 0x04 */ { { 0xD0, 0x0C }, nullptr },
        /* 0x05 */ { { 0x8E, 0x1C }, gTownMapAreaBounds.map_005 },
        /* 0x06 */ { { 0xB8, 0x30 }, nullptr },
        /* 0x07 */ { { 0x8F, 0x3C }, gTownMapAreaBounds.map_007 },
        /* 0x08 */ { { 0x1B, 0x08 }, nullptr },
        /* 0x09 */ { { 0x62, 0x44 }, nullptr },
        /* 0x0A */ { { 0x7A, 0x41 }, nullptr },
        /* 0x0B */ { { 0x7A, 0x41 }, nullptr },
        /* 0x0C */ { { 0xBF, 0x0B }, nullptr },
        /* 0x0D */ { { 0xD8, 0x27 }, nullptr },
        /* 0x0E */ { { 0x66, 0x0B }, nullptr },
        /* 0x0F */ { { 0x85, 0x0B }, nullptr },
        /* 0x10 */ { { 0x85, 0x0B }, nullptr },
        /* 0x11 */ { { 0x44, 0x53 }, nullptr },
        /* 0x12 */ { { 0x0A, 0x31 }, nullptr },
        /* 0x13 */ { { 0x9E, 0x0B }, nullptr },
        /* 0x14 */ { { 0x9E, 0x0B }, nullptr },
        /* 0x15 */ { { 0x82, 0x1E }, nullptr },
        /* 0x16 */ { { 0x82, 0x1E }, nullptr },
        /* 0x17 */ { { 0x82, 0x1E }, nullptr },
        /* 0x18 */ { { 0x5B, 0x0B }, nullptr },
        /* 0x19 */ { { 0x5B, 0x0B }, nullptr },
        /* 0x1A */ { { 0x54, 0x0B }, nullptr },
        /* 0x1B */ { { 0x54, 0x0B }, nullptr },
        /* 0x1C */ { { 0xDB, 0x06 }, nullptr },
        /* 0x1D */ { { 0x48, 0x47 }, nullptr },
        /* 0x1E */ { { 0x72, 0x0B }, nullptr },
        /* 0x1F */ { { 0x58, 0x1E }, nullptr },
        /* 0x20 */ { { 0x58, 0x1E }, nullptr },
        /* 0x21 */ { { 0x64, 0x1A }, nullptr },
        /* 0x22 */ { { 0x64, 0x1A }, nullptr },
        /* 0x23 */ { { 0xE4, 0x35 }, nullptr },
        /* 0x24 */ { { 0xCB, 0x27 }, nullptr },
        /* 0x25 */ { { 0x5A, 0x44 }, nullptr },
        /* 0x26 */ { { 0x60, 0x31 }, nullptr },
        /* 0x27 */ { { 0x75, 0x34 }, nullptr },
        /* 0x28 */ { { 0x77, 0x58 }, nullptr },
        /* 0x29 */ { { 0x9D, 0x41 }, nullptr },
        /* 0x2A */ { { 0x9D, 0x41 }, nullptr },
        /* 0x2B */ { { 0x0A, 0x4F }, nullptr },
        /* 0x2C */ { { 0x00, 0x00 }, nullptr },
        /* 0x2D */ { { 0x00, 0x00 }, nullptr },
        /* 0x2E */ { { 0x00, 0x00 }, nullptr },
        /* 0x2F */ { { 0x00, 0x00 }, nullptr },
        /* 0x30 */ { { 0x00, 0x00 }, nullptr },
        /* 0x31 */ { { 0x00, 0x00 }, nullptr },
        /* 0x32 */ { { 0x00, 0x00 }, nullptr },
        /* 0x33 */ { { 0x00, 0x00 }, nullptr },
    };

TownMapAreaLookup const gTownMapAreaLookupFallback_034To133 = {
        { 0x28, 0x3F },
        nullptr,
    };

TownMapAreaLookup const gTownMapAreaLookupFallback_134To233 = {
        { 0x0A, 0x4F },
        nullptr,
    };

#include FOMT_TEXT_INCLUDE(town_map_2.cc)

TownMapAreaBoundsTables const gTownMapAreaBounds = {
    {
        // Map 0x000; its final all-zero record terminates the native scan.
        /* 0x00 */ { 0x00B8, 0x0020, 0x0148, 0x0128, { 0x04, 0x3C } },
        /* 0x01 */ { 0x0148, 0x0020, 0x01D8, 0x0140, { 0x14, 0x34 } },
        /* 0x02 */ { 0x01D8, 0x0000, 0x0280, 0x00F8, { 0x18, 0x30 } },
        /* 0x03 */ { 0x0280, 0x0028, 0x02D8, 0x00E0, { 0x24, 0x30 } },
        /* 0x04 */ { 0x0280, 0x00E0, 0x02A0, 0x0118, { 0x24, 0x30 } },
        /* 0x05 */ { 0x0278, 0x0118, 0x02F0, 0x0210, { 0x1C, 0x48 } },
        /* 0x06 */ { 0x0000, 0x012E, 0x0148, 0x01B8, { 0x06, 0x48 } },
        /* 0x07 */ { 0x0000, 0x01B8, 0x0088, 0x02C0, { 0x02, 0x54 } },
        /* 0x08 */ { 0x0088, 0x0298, 0x0280, 0x0308, { 0x10, 0x62 } },
        /* 0x09 */ { 0x0180, 0x01B8, 0x01D0, 0x01D8, { 0x0A, 0x56 } },
        /* 0x0A */ { 0x0088, 0x01C8, 0x0280, 0x0298, { 0x0C, 0x5C } },
        /* 0x0B */ { 0x00F0, 0x00F8, 0x0280, 0x0230, { 0x0C, 0x50 } },
        /* 0x0C */ { 0x0280, 0x0210, 0x0338, 0x02D8, { 0x20, 0x5A } },
        /* 0x0D */ { 0x0338, 0x0298, 0x04B0, 0x0318, { 0x30, 0x62 } },
        /* 0x0E */ { 0x0348, 0x0148, 0x0490, 0x01D0, { 0x30, 0x48 } },
        /* 0x0F */ { 0x0328, 0x0168, 0x034E, 0x0240, { 0x26, 0x50 } },
        /* 0x10 */ { 0x0350, 0x01C8, 0x04B0, 0x0270, { 0x38, 0x5A } },
        /* 0x11 */ { 0x0000, 0x0000, 0x0000, 0x0000, { 0x00, 0x00 } },
    },
    {
        // Map 0x003; its final all-zero record terminates the native scan.
        /* 0x00 */ { 0x0000, 0x00F0, 0x0098, 0x01E8, { 0x4C, 0x60 } },
        /* 0x01 */ { 0x0098, 0x0000, 0x00F2, 0x0188, { 0x50, 0x60 } },
        /* 0x02 */ { 0x00F2, 0x0000, 0x0148, 0x0188, { 0x58, 0x60 } },
        /* 0x03 */ { 0x0148, 0x0000, 0x0198, 0x0188, { 0x60, 0x60 } },
        /* 0x04 */ { 0x0198, 0x0000, 0x01E0, 0x0188, { 0x68, 0x60 } },
        /* 0x05 */ { 0x01E0, 0x0000, 0x0220, 0x0188, { 0x70, 0x60 } },
        /* 0x06 */ { 0x0220, 0x0010, 0x02E0, 0x0038, { 0x7C, 0x52 } },
        /* 0x07 */ { 0x0220, 0x00B8, 0x02C0, 0x0190, { 0x78, 0x60 } },
        /* 0x08 */ { 0x0220, 0x0000, 0x0378, 0x00B8, { 0x84, 0x54 } },
        /* 0x09 */ { 0x02C0, 0x00B8, 0x0378, 0x0178, { 0x8C, 0x5E } },
        /* 0x0A */ { 0x0000, 0x0000, 0x0000, 0x0000, { 0x00, 0x00 } },
    },
    {
        // Map 0x005; its final all-zero record terminates the native scan.
        /* 0x00 */ { 0x0048, 0x0250, 0x0088, 0x02C0, { 0x4E, 0x2A } },
        /* 0x01 */ { 0x0048, 0x01D8, 0x00A8, 0x02E6, { 0x4E, 0x26 } },
        /* 0x02 */ { 0x00A8, 0x01D8, 0x0118, 0x0228, { 0x58, 0x26 } },
        /* 0x03 */ { 0x0118, 0x0128, 0x01E8, 0x01E8, { 0x6A, 0x20 } },
        /* 0x04 */ { 0x0118, 0x0200, 0x01F0, 0x0228, { 0x6A, 0x26 } },
        /* 0x05 */ { 0x01F0, 0x01E0, 0x02E8, 0x0228, { 0x83, 0x26 } },
        /* 0x06 */ { 0x02E8, 0x01E0, 0x0370, 0x0228, { 0x8E, 0x26 } },
        /* 0x07 */ { 0x0370, 0x0200, 0x04B0, 0x0228, { 0xA4, 0x26 } },
        /* 0x08 */ { 0x0048, 0x0128, 0x0088, 0x01D8, { 0x4E, 0x1E } },
        /* 0x09 */ { 0x0048, 0x00B8, 0x00A8, 0x0128, { 0x4E, 0x13 } },
        /* 0x0A */ { 0x00A8, 0x00A0, 0x00F0, 0x00E8, { 0x54, 0x13 } },
        /* 0x0B */ { 0x00F0, 0x00A0, 0x0148, 0x00E8, { 0x5B, 0x13 } },
        /* 0x0C */ { 0x0148, 0x00A0, 0x01B8, 0x00E8, { 0x66, 0x13 } },
        /* 0x0D */ { 0x01B8, 0x00A0, 0x0208, 0x00E8, { 0x72, 0x13 } },
        /* 0x0E */ { 0x0208, 0x00C0, 0x0280, 0x00E8, { 0x80, 0x13 } },
        /* 0x0F */ { 0x0280, 0x00A0, 0x02E0, 0x00E8, { 0x88, 0x13 } },
        /* 0x10 */ { 0x0340, 0x00A0, 0x03C0, 0x00E8, { 0xA0, 0x13 } },
        /* 0x11 */ { 0x02E0, 0x0088, 0x0350, 0x0110, { 0x92, 0x13 } },
        /* 0x12 */ { 0x0310, 0x0110, 0x0348, 0x01E0, { 0x8E, 0x1C } },
        /* 0x13 */ { 0x03C0, 0x00C0, 0x0400, 0x00E8, { 0xAD, 0x13 } },
        /* 0x14 */ { 0x0400, 0x00C0, 0x04B0, 0x00E8, { 0xB6, 0x13 } },
        /* 0x15 */ { 0x04B0, 0x00C0, 0x0508, 0x0110, { 0xBC, 0x13 } },
        /* 0x16 */ { 0x0428, 0x0070, 0x04C0, 0x00A8, { 0xB4, 0x0C } },
        /* 0x17 */ { 0x04B8, 0x0000, 0x0518, 0x00C0, { 0xC4, 0x10 } },
        /* 0x18 */ { 0x04D0, 0x0110, 0x0508, 0x01D8, { 0xBD, 0x1C } },
        /* 0x19 */ { 0x04B0, 0x01D8, 0x0508, 0x02C0, { 0xBD, 0x25 } },
        /* 0x1A */ { 0x0000, 0x0000, 0x0000, 0x0000, { 0x00, 0x00 } },
    },
    {
        // Map 0x007; its final all-zero record terminates the native scan.
        /* 0x00 */ { 0x0048, 0x00E0, 0x0088, 0x0200, { 0x4E, 0x42 } },
        /* 0x01 */ { 0x0048, 0x0058, 0x00B0, 0x00E0, { 0x4E, 0x3A } },
        /* 0x02 */ { 0x0048, 0x0000, 0x0088, 0x0058, { 0x4E, 0x32 } },
        /* 0x03 */ { 0x00B0, 0x0070, 0x01A8, 0x00B0, { 0x60, 0x3A } },
        /* 0x04 */ { 0x0160, 0x00B0, 0x0270, 0x01D0, { 0x74, 0x48 } },
        /* 0x05 */ { 0x01A8, 0x0080, 0x0270, 0x00B0, { 0x76, 0x3A } },
        /* 0x06 */ { 0x01E0, 0x0010, 0x0250, 0x0080, { 0x76, 0x38 } },
        /* 0x07 */ { 0x0270, 0x0080, 0x0300, 0x00B0, { 0x87, 0x3A } },
        /* 0x08 */ { 0x0300, 0x0080, 0x0350, 0x00D0, { 0x8F, 0x3C } },
        /* 0x09 */ { 0x0310, 0x00D0, 0x0348, 0x01C0, { 0x8F, 0x46 } },
        /* 0x0A */ { 0x0310, 0x01C0, 0x0348, 0x0200, { 0x8F, 0x4E } },
        /* 0x0B */ { 0x0350, 0x00C0, 0x03B8, 0x00F0, { 0x98, 0x42 } },
        /* 0x0C */ { 0x0350, 0x00B0, 0x04E0, 0x01D0, { 0xAA, 0x44 } },
        /* 0x0D */ { 0x0350, 0x0080, 0x0400, 0x00B0, { 0x9C, 0x3A } },
        /* 0x0E */ { 0x0400, 0x0080, 0x0448, 0x00B0, { 0xAA, 0x3A } },
        /* 0x0F */ { 0x0448, 0x0000, 0x0512, 0x00B0, { 0xBC, 0x3A } },
        /* 0x10 */ { 0x0000, 0x0000, 0x0000, 0x0000, { 0x00, 0x00 } },
    },
    {
        // Map 0x001; its final all-zero record terminates the native scan.
        /* 0x00 */ { 0x00D8, 0x0178, 0x01F8, 0x0250, { 0xE0, 0x3C } },
        /* 0x01 */ { 0x0000, 0x0000, 0x0198, 0x0250, { 0xD3, 0x34 } },
        /* 0x02 */ { 0x0000, 0x0000, 0x0000, 0x0000, { 0x00, 0x00 } },
    },
};
