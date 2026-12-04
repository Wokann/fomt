    .section .rodata

    .include "MPlayDef.s"

.LAudio155_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x52
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N30, 0x36, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_Audio155
gSong_Audio155:
    .byte (.LAudio155_TracksEnd - .LAudio155_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio155_Tracks:
    .word .LAudio155_Track1
.LAudio155_TracksEnd:
