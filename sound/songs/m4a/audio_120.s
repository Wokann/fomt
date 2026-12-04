    .section .rodata

    .include "MPlayDef.s"

.LAudio120_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N07, 0x39, 0x7F
    .byte W06
    .byte W01
    .byte FINE

    .align 2, 0
    .global gSong_Audio120
gSong_Audio120:
    .byte (.LAudio120_TracksEnd - .LAudio120_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio120_Tracks:
    .word .LAudio120_Track1
.LAudio120_TracksEnd:
