    .section .rodata

    .include "MPlayDef.s"

.LAudio162_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x58
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N84, 0x3C, 0x7F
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
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_Audio162
gSong_Audio162:
    .byte (.LAudio162_TracksEnd - .LAudio162_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio162_Tracks:
    .word .LAudio162_Track1
.LAudio162_TracksEnd:
