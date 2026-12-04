    .section .rodata

    .include "MPlayDef.s"

.LSfxHarvestGoddessAppears_Track1:
    .byte VOL, 0x46
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x54
    .byte N24, 0x49, 0x6C
    .byte W06
    .byte 0x4B
    .byte W06
    .byte 0x4D, 0x74
    .byte W06
    .byte 0x4F, 0x70
    .byte W06
    .byte 0x51, 0x6C
    .byte W06
    .byte N30, 0x53, 0x70
    .byte W06
    .byte 0x55
    .byte W06
    .byte N32, 0x57, 0x7C
    .byte W32
    .byte W01
    .byte FINE

.LSfxHarvestGoddessAppears_Track2:
    .byte VOL, 0x46
    .byte KEYSH, 0x00
    .byte VOICE, 0x54
    .byte W09
    .byte N09, 0x55, 0x44
    .byte W06
    .byte 0x57, 0x48
    .byte W06
    .byte 0x59, 0x50
    .byte W06
    .byte 0x5B, 0x4C
    .byte W06
    .byte 0x5D, 0x44
    .byte W06
    .byte N06, 0x5F, 0x48
    .byte W06
    .byte 0x61
    .byte W06
    .byte N09, 0x63, 0x54
    .byte W09
    .byte FINE

    .align 2, 0
    .global gSong_SfxHarvestGoddessAppears
gSong_SfxHarvestGoddessAppears:
    .byte (.LSfxHarvestGoddessAppears_TracksEnd - .LSfxHarvestGoddessAppears_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxHarvestGoddessAppears_Tracks:
    .word .LSfxHarvestGoddessAppears_Track1
    .word .LSfxHarvestGoddessAppears_Track2
.LSfxHarvestGoddessAppears_TracksEnd:
