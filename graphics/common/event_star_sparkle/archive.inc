    @ Native IndexedResourceArchive tables in physical ROM order.
    .word (.Lshared_resource_08727368_selections_end - .Lshared_resource_08727368_selections) / 4
.Lshared_resource_08727368_selections:
    .2byte 11, 0
    .2byte 13, 11
    .2byte 13, 24

.Lshared_resource_08727368_selections_end:
    .word (.Lshared_resource_08727368_groups_end - .Lshared_resource_08727368_groups) / 16
.Lshared_resource_08727368_groups:
    .2byte 1, 0, 1, 0, 1, 0, 0, 0
    .2byte 4, 1, 3, 1, 1, 0, 0, 0
    .2byte 4, 5, 3, 4, 1, 0, 0, 0
    .2byte 4, 9, 3, 7, 1, 0, 0, 0
    .2byte 1, 13, 1, 10, 1, 0, 0, 0
    .2byte 0, 0, 0, 0, 0, 0, 0, 0
    .2byte 1, 14, 1, 11, 1, 0, 0, 0
    .2byte 1, 14, 1, 12, 1, 0, 0, 0
    .2byte 1, 14, 1, 13, 1, 0, 0, 0
    .2byte 1, 15, 1, 0, 1, 0, 0, 0
    .2byte 4, 16, 3, 1, 1, 0, 0, 0
    .2byte 4, 20, 3, 4, 1, 0, 0, 0
    .2byte 7, 24, 4, 14, 1, 0, 0, 0
    .2byte 7, 31, 4, 14, 1, 0, 0, 0
    .2byte 1, 38, 1, 0, 1, 0, 0, 0
    .2byte 4, 39, 3, 1, 1, 0, 0, 0
    .2byte 4, 43, 3, 4, 1, 0, 0, 0
    .2byte 7, 47, 4, 14, 1, 0, 0, 0
    .2byte 7, 54, 4, 18, 1, 0, 0, 0
    .2byte 7, 61, 4, 18, 1, 0, 0, 0
    .2byte 0, 0, 0, 0, 0, 0, 0, 0

.Lshared_resource_08727368_groups_end:
    .word (.Lshared_resource_08727368_sprites_end - .Lshared_resource_08727368_sprites) / 8
.Lshared_resource_08727368_sprites:
    .2byte 216, 32, 0, 0
    .2byte 224, 24, 0, 0
    .2byte 224, 32, 1, 0
    .2byte 216, 24, 1, 0
    .2byte 216, 32, 2, 0
    .2byte 232, 16, 0, 0
    .2byte 232, 24, 1, 0
    .2byte 224, 16, 1, 0
    .2byte 224, 24, 2, 0
    .2byte 232, 16, 0, 0
    .2byte 224, 24, 1, 0
    .2byte 232, 24, 2, 0
    .2byte 224, 16, 2, 0
    .2byte 240, 8, 0, 0
    .2byte 248, 0, 0, 0
    .2byte 200, 48, 0, 0
    .2byte 208, 40, 0, 0
    .2byte 208, 48, 1, 0
    .2byte 200, 40, 1, 0
    .2byte 200, 48, 2, 0
    .2byte 216, 32, 0, 0
    .2byte 216, 40, 1, 0
    .2byte 208, 32, 1, 0
    .2byte 208, 40, 2, 0
    .2byte 224, 24, 0, 0
    .2byte 216, 40, 1, 0
    .2byte 216, 24, 1, 0
    .2byte 216, 32, 2, 0
    .2byte 208, 40, 3, 0
    .2byte 208, 32, 1, 0
    .2byte 224, 32, 1, 0
    .2byte 232, 16, 0, 0
    .2byte 224, 32, 1, 0
    .2byte 224, 16, 1, 0
    .2byte 224, 24, 2, 0
    .2byte 216, 24, 1, 0
    .2byte 232, 24, 1, 0
    .2byte 216, 32, 3, 0
    .2byte 184, 64, 0, 0
    .2byte 192, 56, 0, 0
    .2byte 192, 64, 1, 0
    .2byte 184, 56, 1, 0
    .2byte 184, 64, 2, 0
    .2byte 200, 48, 0, 0
    .2byte 200, 56, 1, 0
    .2byte 192, 48, 1, 0
    .2byte 192, 56, 2, 0
    .2byte 208, 40, 0, 0
    .2byte 200, 56, 1, 0
    .2byte 200, 40, 1, 0
    .2byte 200, 48, 2, 0
    .2byte 192, 56, 3, 0
    .2byte 192, 48, 1, 0
    .2byte 208, 48, 1, 0
    .2byte 216, 32, 0, 0
    .2byte 208, 32, 1, 0
    .2byte 208, 40, 2, 0
    .2byte 216, 40, 1, 0
    .2byte 208, 48, 1, 0
    .2byte 200, 40, 1, 0
    .2byte 200, 48, 3, 0
    .2byte 224, 24, 0, 0
    .2byte 216, 24, 1, 0
    .2byte 216, 32, 2, 0
    .2byte 224, 32, 1, 0
    .2byte 216, 40, 1, 0
    .2byte 208, 32, 1, 0
    .2byte 208, 40, 3, 0

.Lshared_resource_08727368_sprites_end:
    .word (.Lshared_resource_08727368_tiles_end - .Lshared_resource_08727368_tiles) / 32
.Lshared_resource_08727368_tiles:
    .incbin "graphics/common/event_star_sparkle/event_star_sparkle_tiles.4bpp"

.Lshared_resource_08727368_tiles_end:
    .word (.Lshared_resource_08727368_palettes_end - .Lshared_resource_08727368_palettes) / 32
.Lshared_resource_08727368_palettes:
    .incbin "graphics/common/event_star_sparkle/event_star_sparkle_palettes.gbapal"

.Lshared_resource_08727368_palettes_end:
    .word (.Lshared_resource_08727368_sixth_end - .Lshared_resource_08727368_sixth) / 8
.Lshared_resource_08727368_sixth:

.Lshared_resource_08727368_sixth_end:
    .word (.Lshared_resource_08727368_entries_end - .Lshared_resource_08727368_entries) / 4
.Lshared_resource_08727368_entries:
    .2byte 0, 4
    .2byte 1, 4
    .2byte 2, 4
    .2byte 3, 4
    .2byte 4, 4
    .2byte 5, 4
    .2byte 6, 4
    .2byte 7, 4
    .2byte 8, 4
    .2byte 7, 5
    .2byte 6, 5
    .2byte 9, 4
    .2byte 10, 4
    .2byte 11, 4
    .2byte 12, 4
    .2byte 2, 4
    .2byte 3, 4
    .2byte 4, 4
    .2byte 5, 4
    .2byte 6, 4
    .2byte 7, 4
    .2byte 8, 4
    .2byte 7, 5
    .2byte 6, 5
    .2byte 14, 4
    .2byte 15, 4
    .2byte 16, 4
    .2byte 17, 4
    .2byte 18, 4
    .2byte 19, 4
    .2byte 13, 4
    .2byte 3, 4
    .2byte 4, 4
    .2byte 5, 4
    .2byte 6, 4
    .2byte 7, 5
    .2byte 8, 5
.Lshared_resource_08727368_entries_end:
