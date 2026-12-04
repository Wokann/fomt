    .section .rodata

    .include "MPlayDef.s"

.LAudio122_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x4B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N07, 0x36, 0x7F
    .byte W06
    .byte W01
    .byte FINE

    .align 2, 0
    .global gSong_Audio122
gSong_Audio122:
    .byte (.LAudio122_TracksEnd - .LAudio122_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio122_Tracks:
    .word .LAudio122_Track1
.LAudio122_TracksEnd:
