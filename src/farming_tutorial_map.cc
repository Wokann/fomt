#include "farming_tutorial_map.hh"
#include "map_data.hh"
#include "map_selection.h"
#include "compression.hh"
#include "hardware_dma.hh"
#include "hardware_dma_queue.hh"
#include "gbaio.h"
#include <string.h>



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

extern "C" u8 const gUnk_086D5508[];
extern "C" u8 const gUnk_08698E14[];

void FarmingTutorialMap::LoadTiles(HardwareDmaQueue & queue)
{
    GameSceneWorldMap::LoadTiles(queue);
    if (map_data_id == MAP_DATA_TUTORIAL_ANIMAL_FIELD) {
        QueueHardwareDmaTransfer(&queue, gUnk_086D5508,
            reinterpret_cast<void *>(BG_VRAM + 766 * TILE_SIZE_4BPP), 0xE60);
        QueueHardwareDmaTransfer(&queue, gUnk_08698E14,
            reinterpret_cast<void *>(BG_VRAM + 881 * TILE_SIZE_4BPP), 0x11E0);
    }
}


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
    tile_attributes[x + y * width].fields.blocks_movement =
        tile_attributes[x + 1 + y * width].fields.blocks_movement =
        tile_attributes[x + (y + 1) * width].fields.blocks_movement =
        tile_attributes[x + 1 + (y + 1) * width].fields.blocks_movement = plot.IsTerrainBlocking();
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
