# Graphics conversion and packing rules.
#
# Like pret/pokeemerald's graphics_file_rules.mk, this file owns generated
# graphics artifacts.  Outputs live beside their authoring sources under
# graphics/; build/ is reserved for compiler and linker intermediates.
# Both font streams are physically identical in all four retail FoMT
# localizations. Native records have twelve active rows and are padded only
# for gbagfx's 8x8 tile conversion.
FONT_SHARED_SINGLE_BMP := graphics/common/font/single_width_font.bmp
FONT_SHARED_SINGLE_PADDED := graphics/common/font/single_width_font.padded.1bpp
FONT_SHARED_SINGLE_BIN := graphics/common/font/single_width_font.1bpp
FONT_SHARED_DOUBLE_BMP := graphics/common/font/double_width_font.bmp
FONT_SHARED_DOUBLE_PADDED := graphics/common/font/double_width_font.padded.1bpp
FONT_SHARED_DOUBLE_BIN := graphics/common/font/double_width_font.1bpp

# Farm-status background tiles are a 16-palette-bank, linear 4bpp grid.  The
# native Huffman/LZ3 stream is encoded directly from the current BMP-generated
# tile bytes, using the same generic C encoder as the other packed resources.
FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR := graphics/common/farm_status_secondary_tilemaps

FARM_STATUS_WINTER_TILES_SOURCE := graphics/common/farm_status_winter/farm_map_winter_tiles.bmp
FARM_STATUS_WINTER_OUTPUT_DIR := graphics/common/farm_status_winter
FARM_STATUS_WINTER_TILES_BIN := $(FARM_STATUS_WINTER_OUTPUT_DIR)/farm_map_winter_tiles.4bpp

# Intro Scene loading sends this 0x70 output straight to VRAM. The decoded
# 0x6E00-byte resource is a 40-by-22 linear 4bpp tile image (320 by 176
# pixels) and the immediately following 0x60 bytes are three palette banks.
# The stream and palette are byte-identical in JP, US, EU and DE.
INTRO_BACKGROUND_TILES_SOURCE := graphics/common/intro_story/background_tiles.bmp
INTRO_BACKGROUND_TILES_BIN := $(INTRO_BACKGROUND_TILES_SOURCE:.bmp=.4bpp)
INTRO_BACKGROUND_PACKED_BIN := $(INTRO_BACKGROUND_TILES_BIN).lz

# Childhood-story maps are twenty independent 32x20 halfword tilemaps.
# The maps store native screen entries. The ordinary compression suffix
# rule packs their unchanged native Raw-LZ formats beside the sources.
INTRO_TILEMAPS_SOURCE_DIR := graphics/common/intro_story
INTRO_REGION := $(shell echo "$(GAME_REGION)" | tr '[:upper:]' '[:lower:]')

# The earlier Intro Scene setup function creates two interleaved 32-by-32 BG
# tilemaps from each 0x1000-byte Huffman-4/LZ3 source.  Keep the native
# interleaving as editable source until the compositor's palette/layout rules
# are proven.
INTRO_STARTUP_TILEMAPS_SOURCE_DIR := graphics/common/intro_startup

# ConstructIntroSceneCore expands this regional IndexedResourceArchive immediately
# after the Intro Scene background data. Complete frames are composed from
# the archive's own OAM records, so no JSON layout sidecar is necessary.
INTRO_INDEXED_ARCHIVE_REGION := $(if $(filter US EU,$(GAME_REGION)),us,$(INTRO_REGION))
INTRO_INDEXED_ARCHIVE_SOURCE_DIR := graphics/$(INTRO_INDEXED_ARCHIVE_REGION)/intro_title_screen
INTRO_INDEXED_ARCHIVE_LAYOUT := $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/archive.inc
INTRO_INDEXED_ARCHIVE_TITLE_TILES := $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_tiles.8bpp
INTRO_INDEXED_ARCHIVE_FRAME_TILES := $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_frame_tiles.4bpp
INTRO_INDEXED_ARCHIVE_PALETTES := $(patsubst %.pal,%.gbapal,$(wildcard $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title*_palette*.pal))
INTRO_INDEXED_ARCHIVE_SOURCE_OBJ := $(BUILD_DIR)/intro_archive.o
INTRO_INDEXED_ARCHIVE_SOURCE_BIN := $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/archive.bin
INTRO_INDEXED_ARCHIVE_OUTPUT := $(INTRO_INDEXED_ARCHIVE_SOURCE_BIN).lz
INTRO_SCENE_SIZE_HEADER := $(BUILD_DIR)/intro_scene_resource_size.hh

# The menu's three poses share the complete tile stream from group zero.
UI_HAND_CURSOR_DOMAIN := $(if $(filter JP,$(GAME_REGION)),jp,us)
UI_HAND_CURSOR_TILES := graphics/$(UI_HAND_CURSOR_DOMAIN)/hand_cursor/hand_cursor.4bpp
UI_GRAPHICS_SIZE_HEADER := $(BUILD_DIR)/ui_graphics_sizes.hh

# func_080A2BA4 loads three 32-by-20 BG tilemaps and one 160-tile 4bpp
# character stream into fixed VRAM locations. Its adjacent palette bytes are
# also part of an indexed archive, so native tile/tilemap sources are kept
# without inventing an unproven coloured composite.
UI_SCENE_080A2BA4_SOURCE_DIR := graphics/common/calendar_background

# Overseas func_08077810 consumes two shared BG tilemaps and character tiles;
# JP uses a different code/data layout and its own resource group.
UI_SCENE_08077810_SOURCE_DIR := graphics/us/intro_credits_background
UI_SCENE_08077810_CHARACTER_TILES := $(UI_SCENE_08077810_SOURCE_DIR)/credits_background_tiles.4bpp
UI_SCENE_08077810_CHARACTER_PACKED := $(UI_SCENE_08077810_CHARACTER_TILES).lz
UI_SCENE_08077810_CHARACTER_TRAILER := $(UI_SCENE_08077810_SOURCE_DIR)/credits_background_tiles_trailer.bin
UI_SCENE_08077810_LAYER0_SOURCE := $(UI_SCENE_08077810_SOURCE_DIR)/credits_background_layer_0.map
UI_SCENE_08077810_LAYER0_PACKED := $(UI_SCENE_08077810_LAYER0_SOURCE).lz
UI_SCENE_08077810_LAYER1_SOURCE := $(UI_SCENE_08077810_SOURCE_DIR)/credits_background_layer_1.map
UI_SCENE_08077810_LAYER1_PACKED := $(UI_SCENE_08077810_LAYER1_SOURCE).lz
# JP reaches a different resource group from its separate intro-scene code.
# Keep it physically separate from the shared US/EU/DE sources.
UI_SCENE_08077810_JP_SOURCE_DIR := graphics/jp/intro_credits_background
UI_SCENE_08077810_JP_TILES := $(UI_SCENE_08077810_JP_SOURCE_DIR)/credits_background_tiles.4bpp
UI_SCENE_08077810_JP_TILES_PACKED := $(UI_SCENE_08077810_JP_TILES).lz
UI_SCENE_08077810_JP_LAYER1_SOURCE := $(UI_SCENE_08077810_JP_SOURCE_DIR)/credits_background_layer_1.map
UI_SCENE_08077810_JP_LAYER1_PACKED := $(UI_SCENE_08077810_JP_LAYER1_SOURCE).lz

# func_080AE7D0 has two 32-by-32 BG tilemaps, a 928-tile 4bpp character
# stream and an independently bounded 16-bank palette.  Native sources avoid
# assigning a visual compositor before the screen's layer logic is proven.
UI_SCENE_080AE7D0_SOURCE_DIR := graphics/common/minigame_animal_care_background
UI_SCENE_080AE7D0_MAP0_SOURCE := $(UI_SCENE_080AE7D0_SOURCE_DIR)/minigame_animal_care_background_layer_0.map
UI_SCENE_080AE7D0_MAP1_SOURCE := $(UI_SCENE_080AE7D0_SOURCE_DIR)/minigame_animal_care_background_layer_1.map
UI_SCENE_080AE7D0_TILES_SOURCE := $(UI_SCENE_080AE7D0_SOURCE_DIR)/minigame_animal_care_background_tiles.4bpp

# func_080B7164 loads two native 32-by-32 BG tilemaps and a 4bpp tile stream.
# Its 0x200-byte palette-RAM copy starts at the shared three-bank JASC-PAL
# source and continues into the following archive.  The rendered PNGs are
# references; the native tilemaps retain map/flip/bank metadata.
UI_SCENE_080B7164_SOURCE_DIR := graphics/common/festival_chicken_name_entry_background
UI_SCENE_080B7164_MAP0_SOURCE := $(UI_SCENE_080B7164_SOURCE_DIR)/festival_chicken_name_entry_background_layer_0.map
UI_SCENE_080B7164_MAP1_SOURCE := $(UI_SCENE_080B7164_SOURCE_DIR)/festival_chicken_name_entry_background_layer_1.map
UI_SCENE_080B7164_TILES_SOURCE := $(UI_SCENE_080B7164_SOURCE_DIR)/festival_chicken_name_entry_background_tiles.4bpp

# This profile shares the C Raw-LZ codec with 080B7164. It has its own
# physical ranges and ladders, but the same two tilemap plus 4bpp topology.
UI_SCENE_080C160C_SOURCE_DIR := graphics/common/minigame_watering_background
UI_SCENE_080C160C_MAP0_SOURCE := $(UI_SCENE_080C160C_SOURCE_DIR)/minigame_watering_background_layer_0.map
UI_SCENE_080C160C_MAP1_SOURCE := $(UI_SCENE_080C160C_SOURCE_DIR)/minigame_watering_background_layer_1.map
UI_SCENE_080C160C_TILES_SOURCE := $(UI_SCENE_080C160C_SOURCE_DIR)/minigame_watering_background_tiles.4bpp

UI_SCENE_080BCFAC_SOURCE_DIR := graphics/common/minigame_harvesting_background
UI_SCENE_080BCFAC_MAP0_SOURCE := $(UI_SCENE_080BCFAC_SOURCE_DIR)/minigame_harvesting_background_layer_0.map
UI_SCENE_080BCFAC_MAP1_SOURCE := $(UI_SCENE_080BCFAC_SOURCE_DIR)/minigame_harvesting_background_layer_1.map
UI_SCENE_080BCFAC_TILES_SOURCE := $(UI_SCENE_080BCFAC_SOURCE_DIR)/minigame_harvesting_background_tiles.4bpp

UI_SCENE_080B55D0_AUX_SOURCE_DIR := graphics/common/festival_chicken_overlay
UI_SCENE_080B55D0_AUX_MAP0_SOURCE := $(UI_SCENE_080B55D0_AUX_SOURCE_DIR)/festival_chicken_overlay_layer_0.map
UI_SCENE_080B55D0_AUX_MAP1_SOURCE := $(UI_SCENE_080B55D0_AUX_SOURCE_DIR)/festival_chicken_overlay_layer_1.map
UI_SCENE_080B55D0_AUX_TILES_SOURCE := $(UI_SCENE_080B55D0_AUX_SOURCE_DIR)/festival_chicken_overlay_tiles.4bpp

# The scene's 32 KiB main 4bpp tile stream is physically separate from its
# two auxiliary maps.  It has a verified editable native source but no
# asserted full-scene layout yet.
UI_SCENE_080B55D0_MAIN_SOURCE_DIR := graphics/common/map/rose_square
UI_SCENE_080B55D0_MAIN_SOURCE := $(UI_SCENE_080B55D0_MAIN_SOURCE_DIR)/rose_square_tiles.4bpp

UI_SCENE_08054F40_TILES_SOURCE_DIR := graphics/common/minigame_frisbee_background
UI_SCENE_08054F40_TILES_SOURCE := $(UI_SCENE_08054F40_TILES_SOURCE_DIR)/frisbee_beach_tiles.4bpp
UI_SCENE_08054F40_TILES_OUTPUT := $(UI_SCENE_08054F40_TILES_SOURCE).lz

UI_THREE_LAYER_BACKGROUND_DIR := graphics/common/festival_horse_race_background
$(UI_THREE_LAYER_BACKGROUND_DIR)/festival_horse_race_background_tiles.4bpp: GFX_TILE_COUNT := 358
$(UI_THREE_LAYER_BACKGROUND_DIR)/festival_horse_race_background_palettes.gbapal: GFX_PALETTE_COLORS := 176

# Seven FarmHouse visual descriptors each pass a separately bounded native
# 0x70 stream directly to Unpack. Shared indexed BMPs and independent
# PALs use the ordinary source-adjacent conversions below.
FARM_HOUSE_VISUAL_SOURCE_DIR := graphics/common/map/farmhouse
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_00.4bpp: GFX_TILE_COUNT := 64
$(addprefix $(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_,$(addsuffix .4bpp,01 02 05)): GFX_TILE_COUNT := 63
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_03.4bpp: GFX_TILE_COUNT := 159
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_04.4bpp: GFX_TILE_COUNT := 351
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_06.4bpp: GFX_TILE_COUNT := 223

# The first physical MapData run is assembled from source-adjacent packed
# streams. Read its incbin list instead of duplicating 42 paths in make.
MAP_DATA_SOURCE_DIR := graphics/common/map
MAP_DATA_PALETTE_OUTPUTS := $(patsubst %.pal,%.gbapal,$(wildcard $(MAP_DATA_SOURCE_DIR)/*/layer_*.pal))
$(MAP_DATA_PALETTE_OUTPUTS): GFX_PALETTE_COLORS := 240

MAP_STATE_PALETTE_SOURCE_DIR := graphics/common/map/state_palettes
$(MAP_STATE_PALETTE_SOURCE_DIR)/fallback_00.gbapal.lz: FOMT_LZ3_ARGS := 145
$(MAP_STATE_PALETTE_SOURCE_DIR)/fallback_01.gbapal.lz: FOMT_LZ3_ARGS := 147
$(MAP_STATE_PALETTE_SOURCE_DIR)/fallback_02.gbapal.lz: FOMT_LZ3_ARGS := 456
$(MAP_STATE_PALETTE_SOURCE_DIR)/fallback_03.gbapal.lz: FOMT_LZ3_ARGS := 456
$(MAP_STATE_PALETTE_SOURCE_DIR)/fallback_04.gbapal.lz: FOMT_LZ3_ARGS := 147

$(GFX_TOOL): $(GFX_TOOL_SOURCES)
	@$(MAKE) -C $(GFX_TOOL_DIR)

$(FONT_PAD): $(FONT_PAD_DIR)/fontpad.c $(FONT_PAD_DIR)/Makefile
	@$(MAKE) -C $(FONT_PAD_DIR)

$(OAM_PACK): $(OAM_PACK_DIR)/oam_pack.c $(OAM_PACK_DIR)/Makefile
	@$(MAKE) -C $(OAM_PACK_DIR)

$(FONT_SHARED_SINGLE_PADDED): $(FONT_SHARED_SINGLE_BMP) $(GFX_TOOL)
	@$(GFX_TOOL) $< $@

$(FONT_SHARED_SINGLE_BIN): $(FONT_SHARED_SINGLE_PADDED) $(FONT_PAD)
	@$(FONT_PAD) trim-grid-12-from-16 $< $@ 16 487

$(FONT_SHARED_DOUBLE_PADDED): $(FONT_SHARED_DOUBLE_BMP) $(GFX_TOOL)
	@$(GFX_TOOL) $< $@

$(FONT_SHARED_DOUBLE_BIN): $(FONT_SHARED_DOUBLE_PADDED) $(FONT_PAD)
	@$(FONT_PAD) trim-grid-16x12-from-16x16 $< $@ 32 6922

# The last row of these BMP sheets contains image-only padding.
graphics/common/actors/actor_animation_tiles_00.4bpp: GFX_TILE_COUNT := 8300
graphics/common/actors/actor_animation_tiles_01.4bpp: GFX_TILE_COUNT := 3678
graphics/common/actors/actor_animation_tiles_02.4bpp: GFX_TILE_COUNT := 3645
graphics/common/actors/actor_animation_tiles_03.4bpp: GFX_TILE_COUNT := 1642
graphics/common/actors/actor_animation_tiles_04.4bpp: GFX_TILE_COUNT := 2843
graphics/common/actors/actor_animation_tiles_05.4bpp: GFX_TILE_COUNT := 1694
graphics/common/actors/actor_animation_tiles_06.4bpp: GFX_TILE_COUNT := 2596
graphics/common/dialogue_portraits/dialogue_portrait_tiles_00.4bpp: GFX_TILE_COUNT := 4046
graphics/common/dialogue_portraits/dialogue_portrait_tiles_01.4bpp: GFX_TILE_COUNT := 3804
graphics/common/dialogue_portraits/dialogue_portrait_tiles_02.4bpp: GFX_TILE_COUNT := 3736
graphics/common/object_icons/object_icon_tiles_00.4bpp: GFX_TILE_COUNT := 88
graphics/common/object_icons/object_icon_tiles_01.4bpp: GFX_TILE_COUNT := 178
graphics/common/object_icons/object_icon_tiles_02.4bpp: GFX_TILE_COUNT := 91
graphics/common/object_icons/object_icon_tiles_03.4bpp: GFX_TILE_COUNT := 64
graphics/common/object_icons/object_icon_tiles_05.4bpp: GFX_TILE_COUNT := 76
graphics/common/object_icons/object_icon_tiles_06.4bpp: GFX_TILE_COUNT := 88
graphics/common/object_icons/object_icon_tiles_07.4bpp: GFX_TILE_COUNT := 92
graphics/common/object_icons/object_icon_tiles_08.4bpp: GFX_TILE_COUNT := 92
graphics/common/object_icons/object_icon_tiles_09.4bpp: GFX_TILE_COUNT := 64
graphics/common/object_icons/object_icon_tiles_10.4bpp: GFX_TILE_COUNT := 78
graphics/common/object_icons/object_icon_tiles_11.4bpp: GFX_TILE_COUNT := 64
graphics/common/object_icons/object_icon_tiles_12.4bpp: GFX_TILE_COUNT := 108
graphics/common/object_icons/object_icon_tiles_13.4bpp: GFX_TILE_COUNT := 339
graphics/common/object_icons/object_icon_tiles_14.4bpp: GFX_TILE_COUNT := 64
graphics/common/object_icons/object_icon_tiles_15.4bpp: GFX_TILE_COUNT := 66
graphics/common/television/television_program_tiles_00.4bpp: GFX_TILE_COUNT := 224
graphics/common/television/television_program_tiles_01.4bpp: GFX_TILE_COUNT := 256

# Match the tile order used by the OAM components in these sheets.
graphics/common/minigame_frisbee_direction_arrow/minigame_frisbee_direction_arrow_tiles.4bpp: GFX_METATILE := -mwidth 1 -mheight 2
graphics/common/calendar_markers/calendar_markers_tiles.4bpp \
    graphics/common/festival_horse_race_boost/festival_horse_race_boost_tiles.4bpp \
    graphics/common/festival_horse_race_stamina_indicator/festival_horse_race_stamina_indicator_tiles.4bpp \
    graphics/common/festival_horse_race_track_dust/festival_horse_race_track_dust_tiles.4bpp \
    graphics/common/fireplace/fireplace_tiles.4bpp \
    graphics/common/object_icons/object_icon_tiles_00.4bpp \
    graphics/common/object_icons/object_icon_tiles_02.4bpp \
    graphics/common/object_icons/object_icon_tiles_03.4bpp \
    graphics/common/object_icons/object_icon_tiles_04.4bpp \
    graphics/common/object_icons/object_icon_tiles_05.4bpp \
    graphics/common/object_icons/object_icon_tiles_06.4bpp \
    graphics/common/object_icons/object_icon_tiles_07.4bpp \
    graphics/common/object_icons/object_icon_tiles_08.4bpp \
    graphics/common/object_icons/object_icon_tiles_09.4bpp \
    graphics/common/object_icons/object_icon_tiles_11.4bpp \
    graphics/common/object_icons/object_icon_tiles_12.4bpp \
    graphics/common/object_icons/object_icon_tiles_14.4bpp \
    graphics/common/town_map_sprites/town_map_sprites_tiles.4bpp: GFX_METATILE := -mwidth 2 -mheight 2
graphics/common/actors/actor_animation_tiles_00.4bpp \
    graphics/common/actors/actor_animation_tiles_01.4bpp \
    graphics/common/actors/actor_animation_tiles_02.4bpp \
    graphics/common/actors/actor_animation_tiles_03.4bpp \
    graphics/common/actors/actor_animation_tiles_04.4bpp \
    graphics/common/actors/actor_animation_tiles_05.4bpp \
    graphics/common/actors/actor_animation_tiles_06.4bpp \
    graphics/common/object_icons/object_icon_tiles_01.4bpp \
    graphics/common/object_icons/object_icon_tiles_10.4bpp \
    graphics/common/object_icons/object_icon_tiles_13.4bpp \
    graphics/common/object_icons/object_icon_tiles_15.4bpp: GFX_METATILE := -mwidth 2 -mheight 4
graphics/de/intro_title_screen/title_frame_tiles.4bpp: GFX_METATILE := -mwidth 4 -mheight 1
graphics/common/cooking_seasoning_mark/cooking_seasoning_mark_tiles.4bpp \
    graphics/common/festival_chicken_versus_badge/festival_chicken_versus_badge_tiles.4bpp \
    graphics/common/television/television_program_tiles_00.4bpp \
    graphics/common/television/television_program_tiles_01.4bpp \
    graphics/common/television/television_program_tiles_02.4bpp \
    graphics/jp/intro_title_screen/title_frame_tiles.4bpp: GFX_METATILE := -mwidth 4 -mheight 2
graphics/common/beach_house_sprites/beach_house_sprites_tiles.4bpp \
    graphics/common/dialogue_portraits/dialogue_portrait_tiles_01.4bpp \
    graphics/common/dialogue_portraits/dialogue_portrait_tiles_02.4bpp \
    graphics/common/festival_moon_viewing/festival_moon_viewing_tiles.4bpp: GFX_METATILE := -mwidth 4 -mheight 4

$(FARM_STATUS_WINTER_TILES_BIN): $(FARM_STATUS_WINTER_TILES_SOURCE) $(GFX_TOOL)
	@$(GFX_TOOL) $(FARM_STATUS_WINTER_TILES_SOURCE) $(FARM_STATUS_WINTER_TILES_BIN)

# Native streams share one suffix rule. Codec variants, search ladders and
# encoding options are target metadata; scaninc discovers the actual
# requested outputs from source references, without a second resource list.

$(UI_SCENE_080A2BA4_SOURCE_DIR)/calendar_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 125
$(UI_SCENE_080A2BA4_SOURCE_DIR)/calendar_background_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1234679
$(UI_SCENE_080A2BA4_SOURCE_DIR)/calendar_background_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1234679
$(UI_SCENE_080A2BA4_SOURCE_DIR)/calendar_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,5,6,8,10,12
$(UI_SCENE_080AE7D0_MAP0_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz2 3,5,6,7,8,9,10
$(UI_SCENE_080AE7D0_MAP1_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 2,5,10
$(UI_SCENE_080AE7D0_TILES_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz2 2,5,7,10,11,13,15
$(UI_SCENE_080B7164_MAP0_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 3,5,7
$(UI_SCENE_080B7164_MAP1_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(UI_SCENE_080B7164_TILES_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz2 2,5,7,8,10,11,12
$(UI_SCENE_080C160C_MAP0_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz2 2,3,6,7,9,10,11
$(UI_SCENE_080C160C_MAP1_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 3,7,9
$(UI_SCENE_080C160C_TILES_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz2 2,4,6,7,8,10,12 --literal-tail
$(UI_SCENE_080BCFAC_MAP0_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 2,6,10
$(UI_SCENE_080BCFAC_MAP1_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 1,6,9
$(UI_SCENE_080BCFAC_TILES_SOURCE): GFX_TILE_COUNT := 991
$(UI_SCENE_080BCFAC_TILES_SOURCE).lz: $(UI_SCENE_080BCFAC_TILES_SOURCE) $(UI_SCENE_080BCFAC_SOURCE_DIR)/minigame_harvesting_background_tiles_trailer.bin $(FOMT_LZ_TOOL)
	@$(FOMT_LZ_TOOL) encode-lz2 $< $@ 2,5,6,7,9,11,13 --tail=$(word 2,$^)
$(UI_SCENE_080B55D0_AUX_MAP0_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 1,2,5
$(UI_SCENE_080B55D0_AUX_MAP1_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(UI_SCENE_080B55D0_AUX_TILES_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz2 2,5,8,9,10,11,12
$(UI_SCENE_08054F40_TILES_OUTPUT): FOMT_LZ_ENCODE := encode-lz2 2,5,7,8,10,13,14

# Frisbee BG maps and four-frame tile animation use the same native suffix rules.
$(UI_SCENE_08054F40_TILES_SOURCE_DIR)/background.map.lz: FOMT_LZ_ENCODE := encode-lz0 4,6
$(UI_SCENE_08054F40_TILES_SOURCE_DIR)/overlay.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(UI_SCENE_08054F40_TILES_SOURCE_DIR)/overlay_top.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,5
$(UI_SCENE_08054F40_TILES_SOURCE_DIR)/animation.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 3,6,7,8,11,12,13
$(UI_SCENE_08054F40_TILES_SOURCE_DIR)/frisbee_beach_palettes.gbapal: GFX_PALETTE_COLORS := 80
$(UI_THREE_LAYER_BACKGROUND_DIR)/festival_horse_race_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 3,5,7,10,11,12,14
$(UI_THREE_LAYER_BACKGROUND_DIR)/layout_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,5
$(UI_THREE_LAYER_BACKGROUND_DIR)/layout_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7
$(UI_THREE_LAYER_BACKGROUND_DIR)/layout_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,4,7
$(UI_THREE_LAYER_BACKGROUND_DIR)/layout_3.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,3,5
$(INTRO_BACKGROUND_PACKED_BIN): FOMT_LZ_ENCODE := encode-lz2 3,5,8,10,12,13,15 --literal-tail
graphics/common/intro_startup/startup_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange
graphics/common/farm_status/base_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,8,13 --greedy --tie=exchange
graphics/common/town_map_winter/winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,13 --greedy --tie=exchange
graphics/common/town_map/nonwinter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,8,10,11,12,14 --tie=exchange
$(FARM_STATUS_WINTER_TILES_BIN).lz: FOMT_LZ_ENCODE := encode-huff8-lz2 3,5,7,8,10,12,14 --tie=exchange
$(UI_SCENE_080B55D0_MAIN_SOURCE).lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,12 --greedy --tie=exchange
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,9 --parent-first
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,9 --tie=first
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,11
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg3.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,10 --tie=quick
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_00.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,12 --tie=heap
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_01.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,11
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_02.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=exchange
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_03.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,12 --tie=heap-sort
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_04.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,11
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_05.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=exchange
$(UI_SCENE_08077810_LAYER0_PACKED): FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,9
$(UI_SCENE_08077810_LAYER1_PACKED): FOMT_LZ_ENCODE := encode-huff4-lz0 1,10
$(UI_SCENE_08077810_JP_TILES_PACKED): FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,10
$(UI_SCENE_08077810_JP_LAYER1_PACKED): FOMT_LZ_ENCODE := encode-huff4-lz2 1,2,3,4,5,6,10 --tie=last
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_00.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,4,8 --greedy --tie=exchange
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_01.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,11 --filter=1
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_02.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,10 --filter=1
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_03.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,8,11 --greedy --tie=exchange
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_04.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,6,7,8,9,11,13 --tie=exchange
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_05.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,8
$(FARM_HOUSE_VISUAL_SOURCE_DIR)/farmhouse_fixture_tiles_06.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,8,12 --greedy --tie=exchange

# These eleven Raw-LZ3 maps are rebuilt directly from authored tilemaps.
# Original comparison samples are kept outside the formal source tree.
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_00_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_01_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_02_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_03_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_04_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,7
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_04_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_05_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_06_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_07_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_08_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_09_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,10
# These six Raw-LZ2 maps reproduce their original compressed streams exactly.
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_01_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,6,7,8,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_02_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,7,8,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_03_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,6,7,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_05_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,6,7,8,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_06_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_07_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,6,8,10
# The remaining three tilemaps use the same direct source-to-stream rule.
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_00_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz1 2,6,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_08_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz1 4,6,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_09_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz1 4,6,9,11
# This complete MapData run is bounded by still-raw neighboring resources.
# All six natural encodings already match; retain their verified storage
# budgets until those neighboring references are also relocatable.
$(MAP_DATA_SOURCE_DIR)/farm/farm_and_tutorial_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/farm/farm_day_and_tutorial_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,4 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/farm/farm_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,6
$(MAP_DATA_SOURCE_DIR)/farm/farm_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farm/farm_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,13 --tie=quick --filter=4
$(MAP_DATA_SOURCE_DIR)/farm/farm_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,8,10,11,12,11 --filter=4
# The next physical run has shared tiles/palettes and interleaved map layers.
# Keep its real payload order in assembly and use the same generic suffix rule.
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,5
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,13 --tie=first --filter=4
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,8,10,11,12,11 --filter=4
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,3
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_and_forest_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_and_forest_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,6
$(MAP_DATA_SOURCE_DIR)/forest/forest_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/forest/forest_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
$(MAP_DATA_SOURCE_DIR)/forest/forest_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --filter=4
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_and_forest_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_and_forest_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_and_forest_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/forest_winter/forest_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/forest_winter/forest_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
$(MAP_DATA_SOURCE_DIR)/forest_winter/forest_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_and_forest_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/ellen_house/ellen_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,8
$(MAP_DATA_SOURCE_DIR)/ellen_house/ellen_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/ellen_house/ellen_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,10
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,8,9,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,10 --tie=reverse --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,8,9,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,5,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,8 --tie=last
$(MAP_DATA_SOURCE_DIR)/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,8
$(MAP_DATA_SOURCE_DIR)/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,7 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/chicken_coop/chicken_coop_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=last
$(MAP_DATA_SOURCE_DIR)/chicken_coop/chicken_coop_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,6 --tie=quick
$(MAP_DATA_SOURCE_DIR)/chicken_coop/chicken_coop_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,7 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/mountain_cottage_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,8 --tie=heap-sort
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/mountain_cottage_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/mountain_cottage_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/mineral_clinic_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,10 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/mineral_clinic_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,6,9,10,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/mineral_clinic_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,11 --tie=heap --filter=4
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_2f/mineral_clinic_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,8,10 --tie=last
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_2f/mineral_clinic_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_2f/mineral_clinic_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,9,10,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/clinic_and_church_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/clinic_and_church_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,7,7 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,11 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_back_room/inn_back_room_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,8,10 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_back_room/inn_back_room_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,8,9,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_back_room/inn_back_room_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_2f/inn_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,8,10 --tie=heap
$(MAP_DATA_SOURCE_DIR)/inn_2f/inn_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,9,11 --filter=4
$(MAP_DATA_SOURCE_DIR)/inn_2f/inn_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --filter=3
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_and_ellen_houses_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_and_ellen_houses_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,6 --tie=quick --filter=3
$(MAP_DATA_SOURCE_DIR)/basil_house_1f/basil_house_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/basil_house_1f/basil_house_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/basil_house_1f/basil_house_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8
$(MAP_DATA_SOURCE_DIR)/basil_house_2f/basil_house_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=heap-sort --filter=4
$(MAP_DATA_SOURCE_DIR)/basil_house_2f/basil_house_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/basil_house_2f/basil_house_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/library_1f/library_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/library_1f/library_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/library_1f/library_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,9,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/library_2f/library_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=reverse-select --filter=4
$(MAP_DATA_SOURCE_DIR)/library_2f/library_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/library_2f/library_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/library_1f/library_and_basil_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/library_1f/library_and_basil_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,8,9,10,13 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,6,7,10 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_2/farmhouse_upgrade2_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_2/farmhouse_upgrade2_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,7,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_2/farmhouse_upgrade2_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_1/farmhouse_upgrade1_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_1/farmhouse_upgrade1_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,6,7,9,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_1/farmhouse_upgrade1_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=quick --filter=4
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,12 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,9,10 --tie=reverse-select --filter=3
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 8,9,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,11 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,9,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 8,9,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,5
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_layer_0.map.lz $(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 8,10,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/chicken_coop/farm_animal_buildings_and_mine_entrance_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/cottages_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,12 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,4
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,7
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,7
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,12
$(MAP_DATA_SOURCE_DIR)/church/church_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,6,11
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_2f/poultry_farm_house_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,7,8,9,12 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,7,10,12,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,7,8,9,12 --filter=3
$(MAP_DATA_SOURCE_DIR)/church/church_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,7,9,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_2f/poultry_farm_house_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,6
$(MAP_DATA_SOURCE_DIR)/chicken_coop/farm_animal_buildings_and_mine_entrance_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,5 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,10,14
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 9,11,13 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,10,14 --tie=first
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 7,9,12
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --filter=4 --tie=first
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_2f/poultry_farm_house_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,8
$(MAP_DATA_SOURCE_DIR)/church/church_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,11 --filter=3 --tie=first
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,9,12 --parent-first
$(MAP_DATA_SOURCE_DIR)/horse_stable/horse_stable_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=reverse --parent-first
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=last
$(MAP_DATA_SOURCE_DIR)/horse_stable/horse_stable_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,9 --tie=last
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/cottages_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,5 --filter=3 --tie=last
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,14 --tie=reverse-select
$(MAP_DATA_SOURCE_DIR)/horse_stable/horse_stable_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,7 --tie=shell

# Remaining MapData payloads keep their original physical gaps and identities.
# The shared UI/map tile stream reuses its existing profile above.
$(MAP_DATA_SOURCE_DIR)/zack_house/zack_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/zack_house/zack_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/zack_house/zack_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,10,11,13,15 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 5,6,6
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,14
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,14
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,14
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,3 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,10,11,13,15 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,6
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,13
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 7,11,14 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,6 --tie=shell
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,7,8,10 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_2f/aja_winery_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_2f/aja_winery_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_2f/aja_winery_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,7,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,6 --tie=last --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_floors_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,12 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_floors_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,5 --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_starting_floor_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_starting_floor_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_starting_floor_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,9,13 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,7,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,9,10,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_standard_floor/mine_standard_floor_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_standard_floor/mine_standard_floor_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_standard_floor/mine_standard_floor_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/lake_mine_entrance/lake_mine_entrance_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,6
$(MAP_DATA_SOURCE_DIR)/lake_mine_entrance/lake_mine_entrance_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,7
$(MAP_DATA_SOURCE_DIR)/lake_mine_entrance/lake_mine_entrance_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/lake_mine_underground_lake/lake_mine_underground_lake_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/lake_mine_underground_lake/lake_mine_underground_lake_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/lake_mine_underground_lake/lake_mine_underground_lake_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,4
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,10,12 --tie=reverse --filter=4
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,12 --tie=quick
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,11
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,4
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,12 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,10,12 --tie=shell --filter=3
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,12 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,11 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,5
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_1f/aja_winery_storage_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,6,7,10 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_1f/aja_winery_storage_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_1f/aja_winery_storage_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/beach_house/beach_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,8 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/beach_house/beach_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/beach_house/beach_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/kai_restaurant/kai_restaurant_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/kai_restaurant/kai_restaurant_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/kai_restaurant/kai_restaurant_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/barn_upgrade_1/barn_upgrade1_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,10 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/barn_upgrade_1/barn_upgrade1_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,10
$(MAP_DATA_SOURCE_DIR)/barn_upgrade_1/barn_upgrade1_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,10 --tie=first
$(MAP_DATA_SOURCE_DIR)/barn/barn_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 3,8,10 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/barn/barn_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,6,9
$(MAP_DATA_SOURCE_DIR)/barn/barn_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,9
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,7,8,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,6,6
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,11,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13 --tie=first --filter=4
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,13 --filter=3
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,7 --tie=first
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,6,7
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13 --tie=reverse --filter=3
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=reverse --filter=4
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,7 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 5,6
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 6,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,5 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,7
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 9,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 5,6
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,8,11 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/town_cottage/town_cottage_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/town_cottage/town_cottage_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/town_cottage/town_cottage_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/tutorial_animal_field/tutorial_animal_field_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,8
$(MAP_DATA_SOURCE_DIR)/tutorial_animal_field/tutorial_animal_field_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,8
$(MAP_DATA_SOURCE_DIR)/tutorial_chicken_coop/tutorial_chicken_coop_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 2,5,7 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/tutorial_chicken_coop/tutorial_chicken_coop_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/tutorial_barn/tutorial_barn_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/tutorial_barn/tutorial_barn_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,8 --tie=quick
$(MAP_DATA_SOURCE_DIR)/spring_mine_entrance/spring_mine_entrance_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8
$(MAP_DATA_SOURCE_DIR)/spring_mine_entrance/spring_mine_entrance_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/gotz_house/gotz_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,9 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/gotz_house/gotz_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/gotz_house/gotz_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,9,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_and_gotz_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_and_gotz_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,6 --tie=reverse-select --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,8
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,6 --filter=3

%.lz: % $(FOMT_LZ_TOOL)
	@$(if $(FOMT_LZ_ENCODE),$(FOMT_LZ_TOOL) $(firstword $(FOMT_LZ_ENCODE)) $< $@ $(wordlist 2,99,$(FOMT_LZ_ENCODE)),$(error Missing FoMT codec parameters for $@))

$(UI_SCENE_08077810_CHARACTER_PACKED): $(UI_SCENE_08077810_CHARACTER_TILES) $(UI_SCENE_08077810_CHARACTER_TRAILER) $(FOMT_LZ_TOOL)
	@$(FOMT_LZ_TOOL) encode-huff8-lz3 $< $@ 6,10,12 --greedy --tie=exchange --tail=$(UI_SCENE_08077810_CHARACTER_TRAILER)

$(MAP_STATE_PALETTE_SOURCE_DIR)/%.gbapal.lz: $(MAP_STATE_PALETTE_SOURCE_DIR)/%.gbapal $(FOMT_LZ_TOOL)
	@$(FOMT_LZ_TOOL) encode-lz3 $< $@ $(FOMT_LZ3_ARGS)

$(INTRO_INDEXED_ARCHIVE_TITLE_TILES): GFX_TILE_COUNT := $(if $(filter jp,$(INTRO_INDEXED_ARCHIVE_REGION)),361,237)
$(INTRO_INDEXED_ARCHIVE_FRAME_TILES): GFX_TILE_COUNT := $(if $(filter jp,$(INTRO_INDEXED_ARCHIVE_REGION)),88,$(if $(filter de,$(INTRO_INDEXED_ARCHIVE_REGION)),97,95))
$(filter-out $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_logo_palette.gbapal,$(INTRO_INDEXED_ARCHIVE_PALETTES)): GFX_PALETTE_COLORS := $(if $(filter jp,$(INTRO_INDEXED_ARCHIVE_REGION)),32,48)
$(INTRO_INDEXED_ARCHIVE_SOURCE_OBJ): $(INTRO_INDEXED_ARCHIVE_LAYOUT) $(INTRO_INDEXED_ARCHIVE_TITLE_TILES) $(INTRO_INDEXED_ARCHIVE_FRAME_TILES) $(INTRO_INDEXED_ARCHIVE_PALETTES)
	@mkdir -p $(dir $@)
	@$(CPP) $(CPPFLAGS) -D__ASSEMBLER__ -x assembler-with-cpp $< -o $(@:.o=.s)
	@$(AS) $(ASFLAGS) $(@:.o=.s) -o $@
$(INTRO_INDEXED_ARCHIVE_SOURCE_BIN): $(INTRO_INDEXED_ARCHIVE_SOURCE_OBJ)
	@$(OBJCOPY) -O binary $< $@

$(INTRO_SCENE_SIZE_HEADER): $(INTRO_INDEXED_ARCHIVE_SOURCE_BIN) graphics_file_rules.mk
	@mkdir -p $(dir $@)
	@printf '#define INTRO_SCENE_RESOURCE_BYTES %s\n' "$$(wc -c < $<)" > $@
ifeq ($(GAME_REGION),JP)
$(INTRO_INDEXED_ARCHIVE_OUTPUT): FOMT_LZ_ENCODE := encode-huff4-lz2 3,6,8,10,12,13,15
else
$(INTRO_INDEXED_ARCHIVE_OUTPUT): FOMT_LZ_ENCODE := encode-huff8-lz2 3,6,8,10,11,13,15 --tie=exchange
endif

# Reuse the existing generated-size-header mechanism. The allocator reserves
# a power-of-two count of 32-byte OBJ tile units, rounded up for the payload.
$(UI_GRAPHICS_SIZE_HEADER): graphics/common/text_window/border.4bpp graphics/common/text_window/border.gbapal $(UI_HAND_CURSOR_TILES) graphics_file_rules.mk
	@mkdir -p $(dir $@)
	@shared_tiles=$$(wc -c < graphics/common/text_window/border.4bpp); shared_palettes=$$(wc -c < graphics/common/text_window/border.gbapal); \
	bytes=$$(wc -c < $(UI_HAND_CURSOR_TILES)); units=$$((($$bytes + 31) / 32)); shift=0; capacity=1; \
	while [ $$capacity -lt $$units ]; do capacity=$$(($$capacity * 2)); shift=$$(($$shift + 1)); done; \
	printf '#define UI_SHARED_TILE_BYTES %s\n#define UI_SHARED_PALETTE_BYTES %s\n#define UI_HAND_CURSOR_TILE_BYTES %s\n#define UI_HAND_CURSOR_TILE_SIZE_SHIFT %s\n' "$$shared_tiles" "$$shared_palettes" "$$bytes" "$$shift" > $@

# Standard source-adjacent conversions mirror pret's graphics_file_rules.mk.
# Assets that need exact record packing or a retail-compatible compressor keep
# dedicated rules above; indexed tiles use these shared rules.
%.1bpp: %.bmp $(GFX_TOOL)
	@$(GFX_TOOL) $< $@

%.1bpp: %.png $(GFX_TOOL)
	@$(GFX_TOOL) $< $@

%.4bpp: %.bmp $(GFX_TOOL)
	@$(GFX_TOOL) $< $@ $(GFX_METATILE) $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT))

%.4bpp: %.png $(GFX_TOOL)
	@$(GFX_TOOL) $< $@ $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT))

%.8bpp: %.bmp $(GFX_TOOL)
	@$(GFX_TOOL) $< $@ $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT))

%.8bpp: %.png $(GFX_TOOL)
	@$(GFX_TOOL) $< $@ $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT))

%.gbapal: %.pal $(GFX_TOOL)
	@$(GFX_TOOL) $< $@ $(if $(GFX_PALETTE_COLORS),-num_colors $(GFX_PALETTE_COLORS))
