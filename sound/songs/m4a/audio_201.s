    .section .rodata

    .include "MPlayDef.s"

.LAudio201_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x3C
    .byte VOICE, 0x0E
    .byte VOL, 0x69
    .byte BEND, 0x40
    .byte N09, 0x3C, 0x7F
    .byte W06
    .byte W04
    .byte VOL, 0x00
    .byte FINE

    .align 2, 0
    .global gSong_Audio201
gSong_Audio201:
    .byte (.LAudio201_TracksEnd - .LAudio201_Tracks) / 4, 0x00, 0x54, 0x00
    .word voicegroup_sfx
.LAudio201_Tracks:
    .word .LAudio201_Track1
.LAudio201_TracksEnd:
