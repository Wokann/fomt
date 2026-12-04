    .section .rodata

    .include "MPlayDef.s"

.LSfxVictory_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x6C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte TIE, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte EOT
    .byte FINE

    .align 2, 0
    .global gSong_SfxVictory
gSong_SfxVictory:
    .byte (.LSfxVictory_TracksEnd - .LSfxVictory_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxVictory_Tracks:
    .word .LSfxVictory_Track1
.LSfxVictory_TracksEnd:
