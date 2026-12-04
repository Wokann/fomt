    .section .rodata

    .include "MPlayDef.s"

.LSfxWaterSplash_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4F
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N42, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxWaterSplash
gSong_SfxWaterSplash:
    .byte (.LSfxWaterSplash_TracksEnd - .LSfxWaterSplash_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxWaterSplash_Tracks:
    .word .LSfxWaterSplash_Track1
.LSfxWaterSplash_TracksEnd:
