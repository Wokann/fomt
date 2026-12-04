    @ Farm Status / Town Map IndexedResourceArchive in ROM order.
    .word (.Lui_farm_status_resource_archive_selections_end - .Lui_farm_status_resource_archive_selections) / 4
.Lui_farm_status_resource_archive_selections:
    .2byte 2, 0
    .2byte 2, 2
    .2byte 2, 4
    .2byte 2, 6
    .2byte 2, 8
    .2byte 2, 10
    .2byte 2, 12
    .2byte 2, 14
    .2byte 2, 16
    .2byte 2, 18
    .2byte 2, 20
    .2byte 2, 22
    .2byte 2, 24
    .2byte 2, 26
    .2byte 2, 28
    .2byte 2, 30
    .2byte 2, 32
    .2byte 2, 34
    .2byte 2, 36
    .2byte 2, 38

.Lui_farm_status_resource_archive_selections_end:
    .word (.Lui_farm_status_resource_archive_groups_end - .Lui_farm_status_resource_archive_groups) / 16
.Lui_farm_status_resource_archive_groups:
    .2byte 1, 0, 4, 0, 1, 0, 0, 0
    .2byte 1, 1, 4, 0, 1, 0, 0, 0
    .2byte 1, 0, 4, 4, 1, 1, 0, 0
    .2byte 1, 1, 4, 4, 1, 1, 0, 0
    .2byte 1, 2, 1, 8, 1, 1, 0, 0
    .2byte 1, 3, 1, 8, 1, 1, 0, 0
    .2byte 1, 4, 4, 9, 1, 1, 0, 0
    .2byte 1, 5, 4, 9, 1, 1, 0, 0
    .2byte 1, 0, 4, 13, 1, 2, 0, 0
    .2byte 1, 1, 4, 13, 1, 2, 0, 0
    .2byte 1, 0, 4, 17, 1, 3, 0, 0
    .2byte 1, 1, 4, 17, 1, 3, 0, 0
    .2byte 1, 6, 4, 21, 1, 4, 0, 0
    .2byte 1, 7, 4, 21, 1, 4, 0, 0
    .2byte 1, 0, 4, 25, 1, 5, 0, 0
    .2byte 1, 1, 4, 25, 1, 5, 0, 0
    .2byte 1, 0, 4, 29, 1, 4, 0, 0
    .2byte 1, 1, 4, 29, 1, 4, 0, 0
    .2byte 1, 6, 4, 33, 1, 4, 0, 0
    .2byte 1, 7, 4, 33, 1, 4, 0, 0
    .2byte 1, 0, 4, 37, 1, 6, 0, 0
    .2byte 1, 1, 4, 37, 1, 6, 0, 0
    .2byte 1, 0, 4, 41, 1, 7, 0, 0
    .2byte 1, 1, 4, 41, 1, 7, 0, 0
    .2byte 1, 0, 4, 37, 1, 7, 0, 0
    .2byte 1, 1, 4, 37, 1, 7, 0, 0
    .2byte 1, 0, 4, 45, 1, 8, 0, 0
    .2byte 1, 1, 4, 45, 1, 8, 0, 0
    .2byte 1, 0, 4, 49, 1, 6, 0, 0
    .2byte 1, 1, 4, 49, 1, 6, 0, 0
    .2byte 1, 0, 4, 53, 1, 6, 0, 0
    .2byte 1, 1, 4, 53, 1, 6, 0, 0
    .2byte 1, 0, 4, 57, 1, 9, 0, 0
    .2byte 1, 1, 4, 57, 1, 9, 0, 0
    .2byte 1, 4, 4, 61, 1, 10, 0, 0
    .2byte 1, 5, 4, 61, 1, 10, 0, 0
    .2byte 1, 8, 4, 65, 1, 11, 0, 0
    .2byte 1, 9, 4, 65, 1, 11, 0, 0
    .2byte 1, 10, 4, 69, 1, 12, 0, 0
    .2byte 1, 4, 4, 69, 1, 12, 0, 0

.Lui_farm_status_resource_archive_groups_end:
    .word (.Lui_farm_status_resource_archive_sprites_end - .Lui_farm_status_resource_archive_sprites) / 8
.Lui_farm_status_resource_archive_sprites:
    .2byte 4345, 16889, 0, 0
    .2byte 4346, 16889, 0, 0
    .2byte 4349, 509, 0, 0
    .2byte 4350, 509, 0, 0
    .2byte 4346, 16890, 0, 0
    .2byte 4347, 16890, 0, 0
    .2byte 4347, 16891, 0, 0
    .2byte 4348, 16891, 0, 0
    .2byte 4345, 16891, 0, 0
    .2byte 4346, 16891, 0, 0
    .2byte 4345, 16890, 0, 0

.Lui_farm_status_resource_archive_sprites_end:
    .word (.Lui_farm_status_resource_archive_tiles_end - .Lui_farm_status_resource_archive_tiles) / 32
.Lui_farm_status_resource_archive_tiles:
    .incbin "graphics/common/farm_status_resource_archive/resource_archive_tiles_0.4bpp"
    .incbin "graphics/common/farm_status_resource_archive/farm_status_resource_archive_tiles_1.4bpp"

.Lui_farm_status_resource_archive_tiles_end:
    .word (.Lui_farm_status_resource_archive_palettes_end - .Lui_farm_status_resource_archive_palettes) / 32
.Lui_farm_status_resource_archive_palettes:
    .incbin "graphics/common/farm_status_resource_archive/farm_status_resource_archive_palettes.gbapal"

.Lui_farm_status_resource_archive_palettes_end:
    .word (.Lui_farm_status_resource_archive_sixth_end - .Lui_farm_status_resource_archive_sixth) / 8
.Lui_farm_status_resource_archive_sixth:

.Lui_farm_status_resource_archive_sixth_end:
    .word (.Lui_farm_status_resource_archive_entries_end - .Lui_farm_status_resource_archive_entries) / 4
.Lui_farm_status_resource_archive_entries:
    .2byte 0, 16
    .2byte 1, 16
    .2byte 2, 16
    .2byte 3, 16
    .2byte 4, 16
    .2byte 5, 16
    .2byte 6, 16
    .2byte 7, 16
    .2byte 8, 16
    .2byte 9, 16
    .2byte 10, 16
    .2byte 11, 16
    .2byte 12, 16
    .2byte 13, 16
    .2byte 14, 16
    .2byte 15, 16
    .2byte 16, 16
    .2byte 17, 16
    .2byte 18, 16
    .2byte 19, 16
    .2byte 20, 16
    .2byte 21, 16
    .2byte 22, 16
    .2byte 23, 16
    .2byte 24, 16
    .2byte 25, 16
    .2byte 26, 16
    .2byte 27, 16
    .2byte 28, 16
    .2byte 29, 16
    .2byte 30, 16
    .2byte 31, 16
    .2byte 32, 16
    .2byte 33, 16
    .2byte 34, 16
    .2byte 35, 16
    .2byte 36, 16
    .2byte 37, 16
    .2byte 38, 16
    .2byte 39, 16
.Lui_farm_status_resource_archive_entries_end:
