    .section .rodata

    .include "MPlayDef.s"

.LAudio206_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x7B
    .byte PAN, 0x5F
    .byte VOL, 0x7F
    .byte TIE, 0x3C, 0x7F
    .byte W96
    .byte W66
    .byte EOT
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_Audio206
gSong_Audio206:
    .byte (.LAudio206_TracksEnd - .LAudio206_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LAudio206_Tracks:
    .word .LAudio206_Track1
.LAudio206_TracksEnd:
