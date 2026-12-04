    .section .rodata

    .include "MPlayDef.s"

.LAudio164_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x5B
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N28, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_Audio164
gSong_Audio164:
    .byte (.LAudio164_TracksEnd - .LAudio164_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio164_Tracks:
    .word .LAudio164_Track1
.LAudio164_TracksEnd:
