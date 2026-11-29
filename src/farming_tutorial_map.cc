#include "farming_tutorial_map.hh"
#include "map_data.hh"
#include "map_selection.h"
#include "compression.hh"
#include "hardware_dma.hh"
#include <string.h>

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
);

FarmingTutorialMap::FarmingTutorialMap()
{
}

#if defined(REGION_JP)
extern "C" u8 const gUnk_0845C4C4[];
extern "C" u8 const gUnk_08420150[];
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
extern "C" u8 const gUnk_086D6368[];
extern "C" u8 const gUnk_08699FF4[];
#endif

void FarmingTutorialMap::LoadTimeOfDayPalette(i32 period, u32 buffer_index)
{
    Unpack(GetMapData(map_data_id)->palettes[0], time_palette_buffers[buffer_index]);
    if (map_data_id == MAP_DATA_TUTORIAL_ANIMAL_FIELD) {
#if defined(REGION_JP)
        CopyHardwareDma3(gUnk_0845C4C4, time_palette_buffers[buffer_index] + 8 * 16, 3 * 16 * sizeof(u16));
        CopyHardwareDma3(gUnk_08420150, time_palette_buffers[buffer_index] + 11 * 16, 4 * 16 * sizeof(u16));
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        CopyHardwareDma3(gUnk_086D6368, time_palette_buffers[buffer_index] + 8 * 16, 3 * 16 * sizeof(u16));
        CopyHardwareDma3(gUnk_08699FF4, time_palette_buffers[buffer_index] + 11 * 16, 4 * 16 * sizeof(u16));
#endif
    }
}

void FarmingTutorialMap::LoadTilemaps()
{
    GameSceneWorldMap::LoadTilemaps();
    if (map_data_id == MAP_DATA_TUTORIAL_ANIMAL_FIELD) {
        for (u32 y = 0; y < 7; ++y)
            for (u32 x = 0; x < 12; ++x)
                DrawPlot(x * 2, y * 2 + 7, field.PlotAt(x, y),
                    field.PlotRenderDataAt(x, y));
    }
}

asm_unified(
    "thumb_func_start LoadTiles__18FarmingTutorialMapR16HardwareDmaQueue\n"
    "LoadTiles__18FarmingTutorialMapR16HardwareDmaQueue:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x24\n"
    "adds r4, r0, #0\n"
    "adds r5, r1, #0\n"
    "bl LoadTiles__17GameSceneWorldMapR16HardwareDmaQueue\n"
    "ldr r0, [r4, #4]\n"
    "cmp r0, #0x3e\n"
    "beq .Lmenu_10_9_001c\n"
    "b .Lmenu_10_9_021a\n"
    ".Lmenu_10_9_001c:\n"
    "ldr r1, .Lmenu_10_9_004c\n"
    "mov r0, sp\n"
    "ldr r2, .Lmenu_10_9_0050\n"
    "movs r3, #0xe6\n"
    "lsls r3, r3, #4\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sb, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_10_9_0054\n"
    "cmp r1, #0\n"
    "beq .Lmenu_10_9_0044\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_0044:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lmenu_10_9_011a\n"
#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".align 2, 0\n"
#endif
    ".Lmenu_10_9_004c: .word gUnk_086D5508\n"
    ".Lmenu_10_9_0050: .word 0x6005fc0\n"
    ".Lmenu_10_9_0054:\n"
    "mov sl, r1\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x14]\n"
    "ldr r1, [r5]\n"
    "mov r6, sl\n"
    "subs r0, r6, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x10]\n"
    "add r2, sp, #0x14\n"
    "add r0, sp, #0x10\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_10_9_006e\n"
    "adds r0, r2, #0\n"
    ".Lmenu_10_9_006e:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_9_008e\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_10_9_008a\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_10_9_008a:\n"
    "ldr r1, [r5]\n"
    "b .Lmenu_10_9_0092\n"
    ".Lmenu_10_9_008e:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lmenu_10_9_0092:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x20]\n"
    "adds r2, r1, #0\n"
    "adds r3, r4, #0\n"
    "cmp r2, sl\n"
    "beq .Lmenu_10_9_00b6\n"
    ".Lmenu_10_9_009e:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_9_00ae\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_00ae:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "cmp r2, sl\n"
    "bne .Lmenu_10_9_009e\n"
    ".Lmenu_10_9_00b6:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x14]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_10_9_00d2\n"
    "cmp r4, #0\n"
    "beq .Lmenu_10_9_00ce\n"
    "adds r0, r4, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_00ce:\n"
    "adds r4, #0x10\n"
    "b .Lmenu_10_9_00f4\n"
    ".Lmenu_10_9_00d2:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_9_00f2\n"
    ".Lmenu_10_9_00da:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_10_9_00ea\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_00ea:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_10_9_00da\n"
    ".Lmenu_10_9_00f2:\n"
    "adds r4, r2, #0\n"
    ".Lmenu_10_9_00f4:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r1, [r5]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_10_9_0104\n"
    ".Lmenu_10_9_00fe:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_10_9_00fe\n"
    ".Lmenu_10_9_0104:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_10_9_010e\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_10_9_010e:\n"
    "ldr r0, [sp, #0x20]\n"
    "add r0, r8\n"
    "ldr r1, [sp, #0x20]\n"
    "str r1, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lmenu_10_9_011a:\n"
    "ldr r1, .Lmenu_10_9_014c\n"
    "mov r0, sp\n"
    "ldr r2, .Lmenu_10_9_0150\n"
    "movs r3, #0x8f\n"
    "lsls r3, r3, #5\n"
    "bl __21DmaTransferDescriptorPCvPvUi\n"
    "mov sb, sp\n"
    "ldr r1, [r5, #4]\n"
    "ldr r0, [r5, #0xc]\n"
    "cmp r1, r0\n"
    "beq .Lmenu_10_9_0154\n"
    "cmp r1, #0\n"
    "beq .Lmenu_10_9_0142\n"
    "adds r0, r1, #0\n"
    "mov r1, sp\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_0142:\n"
    "ldr r0, [r5, #4]\n"
    "adds r0, #0x10\n"
    "str r0, [r5, #4]\n"
    "b .Lmenu_10_9_021a\n"
    ".align 2, 0\n"
    ".Lmenu_10_9_014c: .word gUnk_08698E14\n"
    ".Lmenu_10_9_0150: .word 0x6006e20\n"
    ".Lmenu_10_9_0154:\n"
    "mov sl, r1\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x1c]\n"
    "ldr r1, [r5]\n"
    "mov r6, sl\n"
    "subs r0, r6, r1\n"
    "asrs r4, r0, #4\n"
    "str r4, [sp, #0x18]\n"
    "add r2, sp, #0x1c\n"
    "add r0, sp, #0x18\n"
    "cmp r4, #1\n"
    "bhs .Lmenu_10_9_016e\n"
    "adds r0, r2, #0\n"
    ".Lmenu_10_9_016e:\n"
    "ldr r0, [r0]\n"
    "adds r0, r4, r0\n"
    "cmp r0, #0\n"
    "beq .Lmenu_10_9_018e\n"
    "lsls r4, r0, #4\n"
    "adds r0, r4, #0\n"
    "bl malloc\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "bne .Lmenu_10_9_018a\n"
    "mov r0, r8\n"
    "bl RetryMemoryAllocation\n"
    ".Lmenu_10_9_018a:\n"
    "ldr r1, [r5]\n"
    "b .Lmenu_10_9_0192\n"
    ".Lmenu_10_9_018e:\n"
    "movs r0, #0\n"
    "mov r8, r0\n"
    ".Lmenu_10_9_0192:\n"
    "adds r4, r0, #0\n"
    "str r4, [sp, #0x20]\n"
    "adds r2, r1, #0\n"
    "adds r3, r4, #0\n"
    "cmp r2, sl\n"
    "beq .Lmenu_10_9_01b6\n"
    ".Lmenu_10_9_019e:\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_9_01ae\n"
    "adds r0, r3, #0\n"
    "adds r1, r2, #0\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_01ae:\n"
    "adds r2, #0x10\n"
    "adds r3, #0x10\n"
    "cmp r2, sl\n"
    "bne .Lmenu_10_9_019e\n"
    ".Lmenu_10_9_01b6:\n"
    "adds r4, r3, #0\n"
    "ldr r0, [sp, #0x1c]\n"
    "cmp r0, #1\n"
    "bne .Lmenu_10_9_01d2\n"
    "cmp r4, #0\n"
    "beq .Lmenu_10_9_01ce\n"
    "adds r0, r4, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r2, r3, r7}\n"
    "stm r0!, {r2, r3, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_01ce:\n"
    "adds r4, #0x10\n"
    "b .Lmenu_10_9_01f4\n"
    ".Lmenu_10_9_01d2:\n"
    "adds r3, r0, #0\n"
    "adds r2, r4, #0\n"
    "cmp r3, #0\n"
    "beq .Lmenu_10_9_01f2\n"
    ".Lmenu_10_9_01da:\n"
    "cmp r2, #0\n"
    "beq .Lmenu_10_9_01ea\n"
    "adds r0, r2, #0\n"
    "mov r1, sb\n"
    "ldm r1!, {r4, r6, r7}\n"
    "stm r0!, {r4, r6, r7}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lmenu_10_9_01ea:\n"
    "subs r3, #1\n"
    "adds r2, #0x10\n"
    "cmp r3, #0\n"
    "bne .Lmenu_10_9_01da\n"
    ".Lmenu_10_9_01f2:\n"
    "adds r4, r2, #0\n"
    ".Lmenu_10_9_01f4:\n"
    "ldr r2, [r5, #4]\n"
    "ldr r1, [r5]\n"
    "adds r0, r1, #0\n"
    "cmp r1, r2\n"
    "beq .Lmenu_10_9_0204\n"
    ".Lmenu_10_9_01fe:\n"
    "adds r0, #0x10\n"
    "cmp r0, r2\n"
    "bne .Lmenu_10_9_01fe\n"
    ".Lmenu_10_9_0204:\n"
    "cmp r1, #0\n"
    "beq .Lmenu_10_9_020e\n"
    "adds r0, r1, #0\n"
    "bl free\n"
    ".Lmenu_10_9_020e:\n"
    "ldr r0, [sp, #0x20]\n"
    "add r0, r8\n"
    "ldr r1, [sp, #0x20]\n"
    "str r1, [r5]\n"
    "str r4, [r5, #4]\n"
    "str r0, [r5, #0xc]\n"
    ".Lmenu_10_9_021a:\n"
    "add sp, #0x24\n"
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

void FarmingTutorialMap::DrawPlot(i32 x, i32 y, FieldPlot const & plot,
    FieldPlotRenderData const * render_data)
{
    u32 width = GetMapData(map_data_id)->width;
    u16 const * ground = static_cast<u16 const *>(plot.method_0800AF20());
    if (ground != nullptr) {
        memcpy(tile_layers[0] + x + y * width, ground, 4);
        memcpy(tile_layers[0] + x + (y + 1) * width, ground + 2, 4);
        view_changed = true;
    }
    if (render_data != nullptr) {
        memcpy(tile_layers[2] + x + (y - 1) * width, render_data->tiles[0], 4);
        memcpy(tile_layers[1] + x + y * width, render_data->tiles[1], 4);
        memcpy(tile_layers[1] + x + (y + 1) * width, render_data->tiles[2], 4);
        view_changed = true;
    }
    tile_attributes[x + y * width].fields.unk_00_00 =
        tile_attributes[x + 1 + y * width].fields.unk_00_00 =
        tile_attributes[x + (y + 1) * width].fields.unk_00_00 =
        tile_attributes[x + 1 + (y + 1) * width].fields.unk_00_00 = plot.IsTerrainBlocking();
}

void FarmingTutorialMap::SetPlot(i32 x, i32 y, FieldPlot const & plot)
{
    field.PlotAt(x, y) = plot;
    if (field.TryPlotAt(x, y - 1) != nullptr)
        DrawPlot(x * 2, (y - 1) * 2 + 7, field.PlotAt(x, y - 1),
            field.PlotRenderDataAt(x, y - 1));
    DrawPlot(x * 2, y * 2 + 7, field.PlotAt(x, y), field.PlotRenderDataAt(x, y));
    if (field.TryPlotAt(x, y + 1) != nullptr)
        DrawPlot(x * 2, (y + 1) * 2 + 7, field.PlotAt(x, y + 1),
            field.PlotRenderDataAt(x, y + 1));
}
