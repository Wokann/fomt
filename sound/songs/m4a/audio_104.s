    .section .rodata

    .include "MPlayDef.s"

.LAudio104_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x43
    .byte VOL, 0x7F
    .byte BEND, 0x00
    .byte N32, 0x38, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte BEND, 0x01
    .byte W06
    .byte W06
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_Audio104
gSong_Audio104:
    .byte (.LAudio104_TracksEnd - .LAudio104_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio104_Tracks:
    .word .LAudio104_Track1
.LAudio104_TracksEnd:
