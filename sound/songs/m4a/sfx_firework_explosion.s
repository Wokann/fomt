    .section .rodata

    .include "MPlayDef.s"

.LSfxFireworkExplosion_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x6A
    .byte PAN, 0x0A
    .byte VOL, 0x69
    .byte W01
    .byte N84, 0x4A, 0x2C
    .byte N84, 0x5E, 0x30
    .byte N84, 0x69, 0x50
    .byte W02
    .byte 0x54, 0x30
    .byte W90
    .byte VOICE, 0x73
    .byte W03
    .byte W05
    .byte N18, 0x40, 0x64
    .byte W20
    .byte 0x41, 0x74
    .byte W68
    .byte W03
    .byte FINE

.LSfxFireworkExplosion_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x6A
    .byte VOL, 0x69
    .byte PAN, 0x78
    .byte W01
    .byte N84, 0x4B, 0x38
    .byte N78, 0x5F, 0x48
    .byte W02
    .byte 0x53, 0x30
    .byte W03
    .byte N72, 0x3F, 0x28
    .byte W84
    .byte W03
    .byte VOICE, 0x73
    .byte W03
    .byte W12
    .byte N18, 0x3C, 0x64
    .byte W18
    .byte N16, 0x3C, 0x54
    .byte W11
    .byte 0x3A, 0x7F
    .byte W54
    .byte W01
    .byte FINE

    .align 2, 0
    .global gSong_SfxFireworkExplosion
gSong_SfxFireworkExplosion:
    .byte (.LSfxFireworkExplosion_TracksEnd - .LSfxFireworkExplosion_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxFireworkExplosion_Tracks:
    .word .LSfxFireworkExplosion_Track1
    .word .LSfxFireworkExplosion_Track2
.LSfxFireworkExplosion_TracksEnd:
