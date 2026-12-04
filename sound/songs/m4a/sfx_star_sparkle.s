    .section .rodata

    .include "MPlayDef.s"

.LSfxStarSparkle_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x79
    .byte PAN, 0x50
    .byte VOL, 0x3C
    .byte BEND, 0x40
    .byte N12, 0x3C, 0x78
    .byte W04
    .byte N11, 0x38
    .byte W11
    .byte FINE

.LSfxStarSparkle_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x79
    .byte PAN, 0x50
    .byte VOL, 0x3C
    .byte BEND, 0x40
    .byte W09
    .byte N24, 0x3C, 0x48
    .byte W06
    .byte N22, 0x38
    .byte W22
    .byte FINE

    .align 2, 0
    .global gSong_SfxStarSparkle
gSong_SfxStarSparkle:
    .byte (.LSfxStarSparkle_TracksEnd - .LSfxStarSparkle_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxStarSparkle_Tracks:
    .word .LSfxStarSparkle_Track1
    .word .LSfxStarSparkle_Track2
.LSfxStarSparkle_TracksEnd:
