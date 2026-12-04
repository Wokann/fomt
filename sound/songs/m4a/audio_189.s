    .section .rodata

    .include "MPlayDef.s"

.LAudio189_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x7A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x3C, 0x7F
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
    .global gSong_Audio189
gSong_Audio189:
    .byte (.LAudio189_TracksEnd - .LAudio189_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio189_Tracks:
    .word .LAudio189_Track1
.LAudio189_TracksEnd:
