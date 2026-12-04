    .section .rodata

    .include "MPlayDef.s"

.LSfxHealOrPurify_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x54
    .byte VOL, 0x73
    .byte BEND, 0x40
    .byte N13, 0x53, 0x6C
    .byte W07
    .byte N30, 0x54, 0x64
    .byte W06
    .byte N18, 0x53, 0x60
    .byte W06
    .byte N30, 0x4F, 0x50
    .byte W06
    .byte 0x4C, 0x64
    .byte W06
    .byte N12, 0x53
    .byte W06
    .byte N30, 0x54, 0x50
    .byte W06
    .byte N18, 0x53, 0x54
    .byte W06
    .byte N30, 0x4F
    .byte W06
    .byte 0x4C
    .byte W06
    .byte N12, 0x53
    .byte W06
    .byte N10, 0x54, 0x4C
    .byte W06
    .byte N09, 0x53, 0x54
    .byte W06
    .byte N16, 0x4F, 0x5C
    .byte W05
    .byte N05, 0x48, 0x10
    .byte W03
    .byte N84, 0x47, 0x44
    .byte N06, 0x4C
    .byte W02
    .byte N84, 0x48, 0x48
    .byte W04
    .byte N80, 0x4C, 0x50
    .byte W03
    .byte 0x4F, 0x70
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_SfxHealOrPurify
gSong_SfxHealOrPurify:
    .byte (.LSfxHealOrPurify_TracksEnd - .LSfxHealOrPurify_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxHealOrPurify_Tracks:
    .word .LSfxHealOrPurify_Track1
.LSfxHealOrPurify_TracksEnd:
