    .section .rodata

    .include "MPlayDef.s"

.LAudio165_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x5C
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N10, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte 0x3C, 0x6C
    .byte W06
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_Audio165
gSong_Audio165:
    .byte (.LAudio165_TracksEnd - .LAudio165_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio165_Tracks:
    .word .LAudio165_Track1
.LAudio165_TracksEnd:
