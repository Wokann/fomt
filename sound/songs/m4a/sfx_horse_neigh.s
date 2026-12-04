    .section .rodata

    .include "MPlayDef.s"

.LSfxHorseNeigh_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x60
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N60, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxHorseNeigh
gSong_SfxHorseNeigh:
    .byte (.LSfxHorseNeigh_TracksEnd - .LSfxHorseNeigh_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxHorseNeigh_Tracks:
    .word .LSfxHorseNeigh_Track1
.LSfxHorseNeigh_TracksEnd:
