# Direct DMA-to-video-RAM audit

> Build-workflow update (2026-10-04): The old per-family `gfx-*` targets
> and Python extraction, preview, and inventory helpers have been retired.
> Their audit observations below are retained as historical evidence, not as
> current build instructions. Assets are generated beside authored sources
> and included at link time; see the [current workflow](README.md).
> Removed helpers can be recovered from Git revision `31411d1d` if an old
> audit must be reproduced. Normal builds do not read baserom or patch ROMs.

`tools/dma_vram_inventory.py` recognises only calls to `func_08008F0C` where
the preceding assembly establishes all three values: a named `g*` ROM source
in `r1`, a literal character-VRAM or palette-RAM destination in `r2`, and a
literal byte count in `r3`. Literal values may be loaded directly or formed
only by `mov`, left shift, and addition. It does not infer a palette, tile
format, OAM layout, or screen ownership from the destination.

The current conservative scanner finds 64 qualifying calls and 47 distinct
source labels: 46 character-VRAM copies and 18 palette-RAM copies. A further
direct call below uses an untracked high-register temporary for its literal
destination and is recorded after manual inspection. Repeated calls are
retained in the CSV because different consumers can copy a single source to
different video-RAM locations.

| Source label | Static copy size(s) | Audit state |
| --- | ---: | --- |
| `gFarmNonWinterFieldBaseTiles` | `0xE60` | Managed raw 4bpp field leading variant. |
| `gFarmWinterFieldBaseTiles` | `0xE60` | Managed raw 4bpp field leading variant. |
| `gFarmFallFieldDetailTiles` | `0x11E0` | Managed raw 4bpp field tail variant. |
| `gFarmSpringFieldDetailTiles` | `0x11E0` | Managed raw 4bpp field tail variant. |
| `gFarmSummerFieldDetailTiles` | `0x11E0` | Managed raw 4bpp field tail variant. |
| `gUnk_0875196C` | `0x80` | Existing Animal Festival icon 01 source. |
| `gAnimalAffectionHeartIconTiles` | `0x20` | Existing Farm Status UI icon record 03 source. |
| `gUnk_08752F8C` | `0x80` | Existing Farm Status UI icon record 11 source. |
| `gFarmStatusHarvestSpriteTaskIconTiles` | `0x20` | Farm Status Harvest Sprite task UI tile PNG source; a complete 8x8 OBJ tile paired with `gFarmStatusHarvestSpriteTaskIconPalette`. |
| `gFarmStatusHarvestSpriteTaskIconPalette` | `0x20` | Farm Status Harvest Sprite task UI tile BGR555 palette regenerated from the paired PNG source. |
| `gUnk_08750C8C` | `0x1A0`, `0x1C0` | Shared UI native tiles at BG slot `0x150`; Farm Status Earnings Report and Cooking menu code both consume it, and the shorter caller uses its leading subrange. |
| `gFarmStatusEarningsTiles0A5` | `0x120` | Farm Status Earnings Report native tiles at BG slot `0x0A5`; final layout unproven. |
| `gFarmStatusEarningsTiles09C` | `0x120` | Farm Status Earnings Report native tiles at BG slot `0x09C`; paired BGR555 palette is `gFarmStatusEarningsPagePalette`, while final layout remains unproven. |
| `gFarmStatusEarningsPagePalette` | `0x20` | Farm Status Earnings Report BGR555 palette bank 2; paired with `gFarmStatusEarningsTiles09C`. |
| `gFarmStatusHarvestSpritesTiles09C` | `0x120` | Farm Status Harvest Sprite List native tiles at BG slot `0x09C`; final layout unproven. |
| `gFarmStatusHarvestSpritesPagePalette` | `0x20` | Farm Status Harvest Sprite List BGR555 palette bank 3; paired with `gFarmStatusHarvestSpritesTiles0AE`. |
| `gFarmStatusHarvestSpritesTiles0A5` | `0x120` | Farm Status Harvest Sprite List native tiles at BG slot `0x0A5`; final layout unproven. |
| `gFarmStatusHarvestSpritesTiles0AE` | `0x120` | Farm Status Harvest Sprite List native tiles at BG slot `0x0AE`; paired BGR555 palette is `gFarmStatusHarvestSpritesPagePalette`, while final layout remains unproven. |
| `gFarmStatusToolsTiles09C` | `0x120` | Farm Status Tool Level List native tiles at BG slot `0x09C`; final layout unproven. |
| `gFarmStatusToolsPagePalette` | `0x20` | Farm Status Tool Level List BGR555 palette bank 2. All four regions use the same palette bytes. The destination is assembled through a stack temporary, so this manually audited call is outside the literal-only scanner. |
| `gFarmStatusToolsTiles0A5` | `0x120` | Farm Status Tool Level List native tiles at BG slot `0x0A5`; final layout unproven. |
| `gFarmStatusToolsTiles0AE` | `0x120` | Farm Status Tool Level List native tiles at BG slot `0x0AE`; final layout unproven. |
| `gFarmStatusToolsTiles0B7` | `0x120` | Farm Status Tool Level List native tiles at BG slot `0x0B7`; final layout unproven. |
| `gFarmStatusHarvestSpritesTile070` | `0x20` | Farm Status Harvest Sprite List native tile at BG slot `0x070`; final layout unproven. |
| `gFarmStatusHarvestSpritesTile071` | `0x20` | Farm Status Harvest Sprite List native tile at BG slot `0x071`; final layout unproven. |
| `gFarmStatusHarvestSpritesTile072` | `0x20` | Farm Status Harvest Sprite List native tile at BG slot `0x072`; final layout unproven. |
| `gFarmStatusHarvestSpritesTiles073` | `0x80` | Farm Status Harvest Sprite List native tiles at contiguous BG slots `0x073`–`0x076`; final layout unproven. |
| `gFarmStatusHarvestSpritesTiles077` | `0x80` | Farm Status Harvest Sprite List native tiles at contiguous BG slots `0x077`–`0x07A`; final layout unproven. |
| `gFarmStatusHarvestSpriteCakeIconTiles` | `0x80` | Existing Farm Status UI icon record 09 source; its adjacent `gFarmStatusHarvestSpriteCakeIconPalette` is the paired BGR555 palette. |
| `gFarmStatusToolsTile058` | `0x20` | Farm Status Tool Level List native tile at BG slot `0x058`; final layout unproven. |
| `gFarmStatusToolsPaletteBank1` | `0x20` | Farm Status Tool Level List BGR555 palette record; `func_08068344` copies it directly to palette RAM. |
| `gFarmStatusToolsTile059` | `0x20` | Farm Status Tool Level List native tile at BG slot `0x059`; final layout unproven. |
| `gFarmStatusToolsTile05A` | `0x20` | Farm Status Tool Level List native tile at BG slot `0x05A`; final layout unproven. |
| `gFarmStatusToolsTile05B` | `0x20` | Farm Status Tool Level List native tile at BG slot `0x05B`; final layout unproven. |

## Literal palette-RAM leads

The expanded scanner also records direct BGR555 palette uploads. The table
below closes every distinct literal-source palette label without treating an
adjacent range as an image merely because it is nearby. Rows already covered
by an icon pipeline identify the exact icon record; the three raw UI pairs
remain native sources because their tile arrangement is not proven.

| Palette source | Consumer relationship | State |
| --- | --- | --- |
| `gAnimalAffectionHeartIconPalette` | Palette for Farm Status UI icon record 03. | Managed by the Farm Status icon PNG pipeline. |
| `gUnk_087519EC` | Immediately follows Animal Festival icon record 01 (`gUnk_0875196C`). | Managed by the Animal Festival icon PNG pipeline. |
| `gFarmStatusHarvestSpriteCakeIconPalette` | Immediately follows Farm Status UI icon record 09 (`gFarmStatusHarvestSpriteCakeIconTiles`). | Managed by the Farm Status icon PNG pipeline. |
| `gUnk_0875300C` | Immediately follows Farm Status UI icon record 11 (`gUnk_08752F8C`). | Managed by the Farm Status icon PNG pipeline. |
| `gFarmStatusPowerBerryIconPalette` | Immediately follows Farm Status UI icon record 13 (`gFarmStatusPowerBerryIconTiles`). | Managed by the Farm Status icon PNG pipeline. |
| `gFarmStatusMysticBerryIconPalette` | Immediately follows Farm Status UI icon record 19 (`gFarmStatusMysticBerryIconTiles`). | Managed by the Farm Status icon PNG pipeline. |
| `gFarmStatusHarvestSpriteTaskIconPalette` | Immediately follows the single-tile `gFarmStatusHarvestSpriteTaskIconTiles` record. | Managed by the Farm Status Harvest Sprite task UI tile PNG pipeline. |
| `gFarmStatusHarvestSpritesPagePalette` | `func_080645F0` (Farm Status Harvest Sprite List) copies it to palette RAM immediately after loading `gFarmStatusHarvestSpritesTiles0AE`. | Native tile/palette pair; final layout remains unproven. |
| `gFarmStatusToolsPagePalette` | `func_08068344` uploads it to palette RAM beside the Tool Level List tiles. | Shared native BGR555 source; final screen layout remains unproven. |
| `gFarmStatusEarningsPagePalette` | `func_0806644C` (Farm Status Earnings Report) copies it to palette RAM immediately after loading `gFarmStatusEarningsTiles09C`. | Native tile/palette pair; final layout remains unproven. |

The icon rows and the single-tile Harvest Sprite row now point at checked-in
PNG pipelines. The remaining twenty-three raw UI records have verified
four-region physical bounds and reversible native source assets. A manual
second pass over every UI call site confirms that nineteen records target
character VRAM; the four still-raw palette-RAM records are
`gFarmStatusHarvestSpritesPagePalette`, `gFarmStatusToolsPagePalette`, `gFarmStatusEarningsPagePalette`, and `gFarmStatusToolsPaletteBank1`. No arbitrary tile-grid
PNG or JSON layout is treated as a source asset: a future visual pipeline must
still establish the companion palette and tilemap/OAM layout.

Every static `g*` source label currently found by this conservative scan is
now classified above: it is either already covered by an icon PNG pipeline,
preserved as a separately bounded native 4bpp tile or BGR555 palette record.
This does not
claim that every ROM graphic has been found: calls through pointers, runtime
descriptors, archive dispatch, or non-literal VRAM destinations remain outside
this scanner's deliberately narrow scope.
