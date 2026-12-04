    .section .rodata

    .include "MPlayDef.s"

.LAudio153_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x52
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x38, 0x7F
    .byte W03
    .byte W03
    .byte W03
    .byte W03
    .byte W03
    .byte W03
    .byte W03
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_Audio153
gSong_Audio153:
    .byte (.LAudio153_TracksEnd - .LAudio153_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio153_Tracks:
    .word .LAudio153_Track1
.LAudio153_TracksEnd:
