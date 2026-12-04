    .section .rodata

    .include "MPlayDef.s"

.LAudio171_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x63
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N36, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_Audio171
gSong_Audio171:
    .byte (.LAudio171_TracksEnd - .LAudio171_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio171_Tracks:
    .word .LAudio171_Track1
.LAudio171_TracksEnd:
