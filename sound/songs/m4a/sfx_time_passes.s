    .section .rodata

    .include "MPlayDef.s"

.LSfxTimePasses_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x74
    .byte VOL, 0x73
    .byte PAN, 0x7F
    .byte BEND, 0x40
    .byte W07
    .byte N18, 0x3C, 0x1C
    .byte W17
    .byte W01
    .byte N09, 0x39, 0x28
    .byte W08
    .byte N15, 0x35, 0x24
    .byte W15
    .byte W07
    .byte N14, 0x35, 0x28
    .byte W12
    .byte N12, 0x3E
    .byte W05
    .byte W06
    .byte N15, 0x3B, 0x3C
    .byte W14
    .byte N22, 0x37, 0x28
    .byte W04
    .byte W24
    .byte W03
    .byte N12, 0x3E, 0x34
    .byte W12
    .byte N05, 0x3A, 0x20
    .byte W05
    .byte FINE

.LSfxTimePasses_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x76
    .byte VOL, 0x73
    .byte PAN, 0x00
    .byte BEND, 0x40
    .byte W14
    .byte N24, 0x42, 0x1C
    .byte W10
    .byte W01
    .byte N09, 0x50, 0x4C
    .byte W18
    .byte 0x4B, 0x5C
    .byte W05
    .byte W04
    .byte N23, 0x45, 0x34
    .byte W20
    .byte W01
    .byte N21, 0x4B, 0x44
    .byte W23
    .byte W07
    .byte N13, 0x49, 0x28
    .byte W10
    .byte N15, 0x4D
    .byte W07
    .byte W07
    .byte N13, 0x48, 0x18
    .byte W13
    .byte FINE

    .align 2, 0
    .global gSong_SfxTimePasses
gSong_SfxTimePasses:
    .byte (.LSfxTimePasses_TracksEnd - .LSfxTimePasses_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxTimePasses_Tracks:
    .word .LSfxTimePasses_Track1
    .word .LSfxTimePasses_Track2
.LSfxTimePasses_TracksEnd:
