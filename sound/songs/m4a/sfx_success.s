    .section .rodata

    .include "MPlayDef.s"

.LSfxSuccess_Track1:
    .byte VOL, 0x7F
    .byte KEYSH, 0x00
    .byte TEMPO, 0x3C
    .byte VOICE, 0x68
    .byte PAN, 0x64
    .byte N24, 0x47, 0x54
    .byte N24, 0x4A, 0x50
    .byte N24, 0x4F, 0x70
    .byte W36
    .byte N02, 0x47, 0x4C
    .byte N01, 0x4A, 0x50
    .byte N02, 0x4F, 0x70
    .byte W03
    .byte 0x47, 0x50
    .byte N02, 0x4A
    .byte N02, 0x4F, 0x6C
    .byte W04
    .byte 0x47, 0x48
    .byte N02, 0x4A, 0x50
    .byte N02, 0x4F, 0x68
    .byte W05
    .byte N05, 0x47, 0x50
    .byte N05, 0x4A
    .byte N05, 0x4F, 0x74
    .byte W24
    .byte N07, 0x48, 0x50
    .byte N07, 0x4C, 0x54
    .byte N07, 0x51, 0x70
    .byte W18
    .byte N02, 0x48, 0x4C
    .byte N03, 0x4C, 0x50
    .byte N03, 0x51, 0x6C
    .byte W06
    .byte N48, 0x4A, 0x50
    .byte N48, 0x4F, 0x58
    .byte N48, 0x53, 0x74
    .byte W96
    .byte FINE

.LSfxSuccess_Track2:
    .byte VOL, 0x7F
    .byte KEYSH, 0x00
    .byte VOICE, 0x68
    .byte PAN, 0x14
    .byte N24, 0x2B, 0x5C
    .byte W36
    .byte N02
    .byte W04
    .byte 0x2B, 0x58
    .byte W03
    .byte 0x2B, 0x54
    .byte W05
    .byte N05, 0x2B, 0x60
    .byte W24
    .byte N07, 0x26, 0x50
    .byte W18
    .byte N03, 0x26, 0x4C
    .byte W06
    .byte N48, 0x2B, 0x50
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_SfxSuccess
gSong_SfxSuccess:
    .byte (.LSfxSuccess_TracksEnd - .LSfxSuccess_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxSuccess_Tracks:
    .word .LSfxSuccess_Track1
    .word .LSfxSuccess_Track2
.LSfxSuccess_TracksEnd:
