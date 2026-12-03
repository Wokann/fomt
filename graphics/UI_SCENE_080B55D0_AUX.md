# `func_080B55D0` auxiliary BG resource set

> Build-workflow update (2026-10-04): The old per-family `gfx-*` targets
> and Python extraction, preview, and inventory helpers have been retired.
> Their audit observations below are retained as historical evidence, not as
> current build instructions. Assets are generated beside authored sources
> and included at link time; see the [current workflow](README.md).
> Removed helpers can be recovered from Git revision `31411d1d` if an old
> audit must be reproduced. Normal builds do not read baserom or patch ROMs.

`func_080B55D0` loads a larger scene with several unrelated resource classes.
Its main `gUnk_086FB004` stream is separately managed as the native source in
`graphics/ui/scene_080b55d0_main/`. This pipeline manages the later,
contiguous, independently decodable streams loaded to
two BG map blocks and one 4bpp tile block.

| Source | Packed bytes | Decoded bytes | Native format | Runtime destination |
| --- | ---: | ---: | --- | --- |
| `layer_0.tilemap` | `0x16C` | `0x800` (32x32 u16 entries) | `030`, ladder `125` | `0x0600E800` |
| `layer_1.tilemap` | `0x110` | `0x800` (32x32 u16 entries) | `030`, ladder `159` | `0x0600F800` |
| `tiles.4bpp` | `0xD60` | `0x1180` (140 4bpp tiles) | `020`, ladder `2589101112` | `0x06004000` |

All packed and decoded payloads are byte-identical in all four retail FoMT
regions:

| Region | First stream | Last stream |
| --- | ---: | ---: |
| JP | `0x4B2738` | `0x4B29B4` |
| US | `0x72C5D0` | `0x72C84C` |
| EU | `0x72C62C` | `0x72C8A8` |
| DE | `0x4B38A4` | `0x4B3B20` |

The full scene also loads a compressed `0x1E0`-byte palette stream at
`gFarmOutdoorPaletteLz` to BG palette bank 0, then copies `0x200` bytes beginning at
`gChickenFestivalArenaPaletteBank7` to `0x050000E0` (BG bank 7 through into OBJ palette RAM).
The auxiliary maps use BG bank 2 and bank 7 respectively, so those two runtime
operations prove the colours of the visible auxiliary layers. Both ranges
overlap other resource classes, therefore neither is an independently editable
palette source.

`reference/layer_0.png`, `layer_1.png`, `scene.png`, and the 240-by-160
`screen.png` are consequently verified read-only references. The latter is
only the auxiliary BG composition: the routine's larger unhandled main stream
and later objects may add further runtime content. Before emitting the PNGs,
the renderer verifies the two palette operations, their decoded format, and
all four retail regions. No JSON layout sidecar is used.

The normal ROM recipe builds these three streams beside their native sources
with the C Raw-LZ tool and includes them directly in the linked data object.
Unchanged sources reproduce their retail physical ranges exactly; an edit is
rejected if its Raw-LZ result exceeds the original slot.
