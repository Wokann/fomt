# `func_080A2BA4` BG resource set

> Build-workflow update (2026-10-04): The old per-family `gfx-*` targets
> and Python extraction, preview, and inventory helpers have been retired.
> Their audit observations below are retained as historical evidence, not as
> current build instructions. Assets are generated beside authored sources
> and included at link time; see the [current workflow](README.md).
> Removed helpers can be recovered from Git revision `31411d1d` if an old
> audit must be reproduced. Normal builds do not read baserom or patch ROMs.

`func_080A2BA4` is an overseas-only, as-yet unnamed UI-scene setup routine.
Its resource labels and VRAM loads are nevertheless concrete: the routine clears VRAM
screen blocks, passes four labelled ROM streams to `Unpack`, then configures
BG control values `0x1C43`, `0x1D41`, and `0x1E42`. Those controls select the
three screen blocks at `0x0600E000`, `0x0600E800`, and `0x0600F000`; the fourth
stream supplies the 4bpp character tiles at `0x06000000`.

The source therefore uses the native representation rather than an invented
screen capture:

| Source | Packed bytes | Decoded bytes | Native format | Runtime destination |
| --- | ---: | ---: | --- | --- |
| `layer_0.tilemap` | `0x28` | `0x500` (32x20 u16 entries) | `030`, ladder `125` | `0x0600E000` |
| `layer_1.tilemap` | `0xB0` | `0x500` (32x20 u16 entries) | `020`, ladder `1234679` | `0x0600E800` |
| `layer_2.tilemap` | `0x64` | `0x500` (32x20 u16 entries) | `020`, ladder `1234679` | `0x0600F000` |
| `tiles.4bpp` | `0x29C` | `0x1400` (160 4bpp tiles) | `020`, ladder `125681012` | `0x06000000` |

## Overseas runtime evidence and JP carrier boundary

The four packed streams and decoded payloads are byte-identical in JP, US, EU,
and DE, but that does **not** establish a four-region runtime call relation.
The callable routine above exists in US/EU/DE and consumes the overseas labels.
JP has a byte-identical carrier block at `0x4D5430` for its data build, but the
JP UI routine `func_080AE208` instead consumes the separate labels at
`0x4B5D9C`; those inputs belong to the managed `func_080AE7D0` resource group.
The physical starts of this carrier block differ only by ROM layout:

| Region | First stream | Last stream |
| --- | ---: | ---: |
| JP | `0x4D5430` | `0x4D556C` |
| US | `0x74EF14` | `0x74F050` |
| EU | `0x74EF70` | `0x74F0AC` |
| DE | `0x4D6380` | `0x4D64BC` |

The four packed SHA-256 values in source order are:

```text
f89eac66fe9bfe4d66b2540a85e31a01b689315178f0e6381a7a3e53357fa2a5
4713bef027f8a799ac01398ed175f9dc6d9c6ec3601cd1a199e553bc21da4d31
2be4fe990176fbdce9ceda3a34de17f25c5864b6b433e681733fcf0d850ecee6
affe9000551cfe131462a85c89847ac8d7909a7883a8201e3109a5e577fdb54d
```

## Shared palette boundary and read-only preview

The overseas routine copies exactly `0x200` bytes from `gCalendarBackgroundPalette` to BG
palette RAM. The existing assembly label boundary after its first `0x60` bytes is
`gCalendarUiIndexedResourceArchive`, and that latter label is also constructed as an
`IndexedResourceArchive` by nearby code. Therefore the range is **not** an
independently editable palette source: changing it as artwork could damage the
archive's other consumer.

It is nevertheless the exact palette supplied to the overseas routine, so the
repository contains read-only, code-backed previews in `reference/us/`,
`reference/eu/`, and `reference/de/`. Each contains the three 256-by-160 BG
layers and a `screen.png` cropped to the GBA's actual 240-by-160 viewport.
`reference/jp/` remains only a byte-carrier visualization, not a claim of the
JP runtime scene. These files are reference output only and have no build or
patch rule. Their source hashes and each region's copied 0x200-byte palette
range are checked before rendering.

The four checked-in native sources are editable. The compiled C `fomt-lz`
tool encodes Raw-LZ2/LZ3 into source-adjacent `.tilemap.lz` and `.4bpp.lz`
files, using each stream's verified ladder and original slot size. Its output
is byte-identical to all four retail ROMs for the checked-in sources. An edit
that does not fit the current fixed slot fails at resource conversion.

## Build and linkage

The assembly source includes these four generated files directly under the
shared semantic labels `gUiSceneBackgroundLayer0Tilemap`,
`gUiSceneBackgroundLayer1Tilemap`, `gUiSceneBackgroundLayer2Tilemap`, and
`gUiSceneBackgroundTiles`. The assembler object depends on all four
outputs, so editing a source rebuilds the referring object before link. This
set no longer reads a baseline ROM or patches the ROM after `objcopy` during
the normal build; baseline ROMs are used only by the explicit comparison and
reference-rendering commands. The archive-owned palette boundary is unchanged.
