    .section .rodata

    .include "MPlayDef.s"

.LSfxShearSheep_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x57
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte 0x3C, 0x78
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W04
    .byte 0x3D, 0x70
    .byte W02
    .byte W06
    .byte W06
    .byte W06
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_SfxShearSheep
gSong_SfxShearSheep:
    .byte (.LSfxShearSheep_TracksEnd - .LSfxShearSheep_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxShearSheep_Tracks:
    .word .LSfxShearSheep_Track1
.LSfxShearSheep_TracksEnd:
