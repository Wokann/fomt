#ifndef MAP_DATA_HH
#define MAP_DATA_HH

#include "prelude.h"

union FieldRenderTileAttributes;

extern "C" {

struct MapData
{
    u8 const * tiles;
    u8 const * palettes[2];
    u8 const * tilemaps[3];
    FieldRenderTileAttributes const * terrain_attributes;
    void const * terrain_grid;
    u16 width;
    u16 height;
    u8 flags;
    u8 padding[3];

    // Terrain grids retain their declared row width at the resource definition.
    u8 const * GetTerrainIndices() const { return static_cast<u8 const *>(terrain_grid); }
};


enum
{
    MAP_DATA_COUNT = 66,
};

extern MapData const gMapData[MAP_DATA_COUNT];

MapData const * GetMapData(u32 map_id);

}

#endif // MAP_DATA_HH
