    .section .rodata

    .include "MPlayDef.s"

.LAudio180_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x6B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte TIE, 0x3C, 0x28
    .byte W06
    .byte 0x39, 0x48
    .byte W90
    .byte W96
    .byte W96
    .byte W78
    .byte EOT, 0x3C
    .byte W06
    .byte 0x39
    .byte W12
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_Audio180
gSong_Audio180:
    .byte (.LAudio180_TracksEnd - .LAudio180_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio180_Tracks:
    .word .LAudio180_Track1
.LAudio180_TracksEnd:
