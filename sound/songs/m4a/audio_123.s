    .section .rodata

    .include "MPlayDef.s"

.LAudio123_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N09, 0x35, 0x7F
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_Audio123
gSong_Audio123:
    .byte (.LAudio123_TracksEnd - .LAudio123_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio123_Tracks:
    .word .LAudio123_Track1
.LAudio123_TracksEnd:
