    .section .rodata

    .include "MPlayDef.s"

.LAudio158_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x55
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x3C, 0x7F
    .byte W96
    .byte FINE

.LAudio158_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x55
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte W32
    .byte W02
    .byte N54, 0x3C, 0x7F
    .byte W60
    .byte W02
    .byte FINE

    .align 2, 0
    .global gSong_Audio158
gSong_Audio158:
    .byte (.LAudio158_TracksEnd - .LAudio158_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio158_Tracks:
    .word .LAudio158_Track1
    .word .LAudio158_Track2
.LAudio158_TracksEnd:
