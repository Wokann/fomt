# Graphics resources

Map resources live in `maps/<location>/` and indexed archives live in
`archives/<package>/`. Graphics read directly live in `others/<theme>/`,
such as `others/font/` and `others/calendar_background/`. A theme's tiles,
maps and palettes live together.

Regional variants use a suffix before the file extension, such as
`calendar_interface_tiles.jp.bmp` or `credits_background_layer_1.us.map`.
Builds with identical source assets can use the same file. Each indexed
archive selects its regional assets in its C source.

Edit indexed `.bmp` tiles, independent JASC `.pal` palettes and native `.map`
screen entries in place. Maps use
little-endian 16-bit tile, flip and palette fields. The game keeps map dimensions,
terrain references and layer selection in `data/maps/<location>/layout.inc`.

[`graphics_file_rules.mk`](../graphics_file_rules.mk) uses `gbagfx` to generate
BPP and GBAPAL files next to their inputs. FoMT compression runs on those
files or the native maps. C definitions include the resulting payloads with
`INCBIN_*`. Archive definitions keep their original frame and palette order.
The Harvesting minigame stores its two non-tile stream bytes in a separate
trailer beside its background bitmap.
