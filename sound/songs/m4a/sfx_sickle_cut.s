    .section .rodata

    .include "MPlayDef.s"

.LSfxSickleCut_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x50
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N09, 0x3C, 0x7F
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxSickleCut
gSong_SfxSickleCut:
    .byte (.LSfxSickleCut_TracksEnd - .LSfxSickleCut_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxSickleCut_Tracks:
    .word .LSfxSickleCut_Track1
.LSfxSickleCut_TracksEnd:
