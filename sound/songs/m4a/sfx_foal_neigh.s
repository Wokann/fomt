    .section .rodata

    .include "MPlayDef.s"

.LSfxFoalNeigh_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x5F
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N24, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte FINE

.LSfxFoalNeigh_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x5F
    .byte VOL, 0x52
    .byte BEND, 0x40
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte N24, 0x3C, 0x7F
    .byte W03
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxFoalNeigh
gSong_SfxFoalNeigh:
    .byte (.LSfxFoalNeigh_TracksEnd - .LSfxFoalNeigh_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxFoalNeigh_Tracks:
    .word .LSfxFoalNeigh_Track1
    .word .LSfxFoalNeigh_Track2
.LSfxFoalNeigh_TracksEnd:
