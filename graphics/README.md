# Graphics resources

`common/` holds resources shared by all regions, including map graphics, fonts
and icons. `jp/`, `us/`, `eu/` and `de/` hold localized resources. A resource
shared by only part of the overseas releases is stored once in `us/` and
referenced from the applicable builds.

Inside each region, one folder holds each theme. Shared location graphics and
map patches live in `common/map/<location>/`. Edit indexed `.bmp` tiles, independent
JASC `.pal` palettes and native `.map` screen entries in place. Maps use
little-endian 16-bit tile, flip and palette fields. The game keeps map dimensions,
terrain references and layer selection in `data/maps/<location>/layout.inc`.

[`graphics_file_rules.mk`](../graphics_file_rules.mk) uses `gbagfx` to generate
BPP and GBAPAL files next to their inputs. FoMT compression runs on those
files or the native maps. Assembly includes the resulting payloads with
`.incbin`. Archive definitions keep their original frame and palette order.
The Harvesting minigame stores its two non-tile stream bytes in a separate
trailer beside its background bitmap.
