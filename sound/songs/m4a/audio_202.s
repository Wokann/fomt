    .section .rodata

    .include "MPlayDef.s"

.LAudio202_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x3C
    .byte VOICE, 0x0F
    .byte PAN, 0x46
    .byte VOL, 0x73
    .byte N18, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte VOL, 0x0B
    .byte FINE

    .align 2, 0
    .global gSong_Audio202
gSong_Audio202:
    .byte (.LAudio202_TracksEnd - .LAudio202_Tracks) / 4, 0x00, 0x68, 0x00
    .word voicegroup_sfx
.LAudio202_Tracks:
    .word .LAudio202_Track1
.LAudio202_TracksEnd:
