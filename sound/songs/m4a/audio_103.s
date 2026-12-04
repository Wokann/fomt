    .section .rodata

    .include "MPlayDef.s"

.LAudio103_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x42
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N30, 0x3C, 0x7F
    .byte W24
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_Audio103
gSong_Audio103:
    .byte (.LAudio103_TracksEnd - .LAudio103_Tracks) / 4, 0x00, 0x40, 0x00
    .word voicegroup_sfx
.LAudio103_Tracks:
    .word .LAudio103_Track1
.LAudio103_TracksEnd:
