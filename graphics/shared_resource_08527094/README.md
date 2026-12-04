# Shared resource `08527094`

`full/native.bmp` contains the four native tiles in ROM order. The ordinary
graphics rules generate `native.4bpp` and `native.gbapal` from it. `archive.inc`
declares the native selector, descriptor, OAM, and entry tables and links those
assets directly, without a ROM template or post-link patch. The existing
`full/group_000.png` through `group_007.png` are rendered reference views,
not build inputs. No JSON layout sidecar is used.

The archive is byte-identical in all four retail FoMT ROMs:

| Region | ROM offset |
| --- | ---: |
| JP | `0x2AD1F0` |
| US | `0x527094` |
| EU | `0x5270F0` |
| DE | `0x2AE130` |

It has four selector descriptors, eight resource descriptors, seven OAM
records, four native 4bpp tiles, one BGR555 palette, eight entries, and four
native flipped OAM compositions. It supplies the four navigation arrows
shown in the scroll menu, farm map, and guide pages.

All four regions include the same `archive.inc` and define
`gUiNavigationArrowArchive` at their own archive start. The verified
references, including three former JP literal-pool byte words, relocate
directly to the archive definition.

`preview/` is reference-only; compilation reads `full/native.bmp` only.
