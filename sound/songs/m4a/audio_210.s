    .section .rodata

    .include "MPlayDef.s"

.LAudio210_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x61
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x3C, 0x7F
    .byte W12
    .byte W06
    .byte N18
    .byte W06
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_Audio210
gSong_Audio210:
    .byte (.LAudio210_TracksEnd - .LAudio210_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio210_Tracks:
    .word .LAudio210_Track1
.LAudio210_TracksEnd:
