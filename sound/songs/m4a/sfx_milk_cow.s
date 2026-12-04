    .section .rodata

    .include "MPlayDef.s"

.LSfxMilkCow_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x56
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N44, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxMilkCow
gSong_SfxMilkCow:
    .byte (.LSfxMilkCow_TracksEnd - .LSfxMilkCow_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxMilkCow_Tracks:
    .word .LSfxMilkCow_Track1
.LSfxMilkCow_TracksEnd:
