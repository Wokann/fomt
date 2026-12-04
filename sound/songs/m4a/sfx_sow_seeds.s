    .section .rodata

    .include "MPlayDef.s"

.LSfxSowSeeds_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x51
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x3C, 0x7F
    .byte W24
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxSowSeeds
gSong_SfxSowSeeds:
    .byte (.LSfxSowSeeds_TracksEnd - .LSfxSowSeeds_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxSowSeeds_Tracks:
    .word .LSfxSowSeeds_Track1
.LSfxSowSeeds_TracksEnd:
