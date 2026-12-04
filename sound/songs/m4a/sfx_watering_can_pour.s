    .section .rodata

    .include "MPlayDef.s"

.LSfxWateringCanPour_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x4E
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N36, 0x3C, 0x7F
    .byte W24
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxWateringCanPour
gSong_SfxWateringCanPour:
    .byte (.LSfxWateringCanPour_TracksEnd - .LSfxWateringCanPour_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxWateringCanPour_Tracks:
    .word .LSfxWateringCanPour_Track1
.LSfxWateringCanPour_TracksEnd:
