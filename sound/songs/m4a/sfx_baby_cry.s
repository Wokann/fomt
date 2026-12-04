    .section .rodata

    .include "MPlayDef.s"

.LSfxBabyCry_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x64
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N72, 0x3C, 0x7F
    .byte W72
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxBabyCry
gSong_SfxBabyCry:
    .byte (.LSfxBabyCry_TracksEnd - .LSfxBabyCry_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxBabyCry_Tracks:
    .word .LSfxBabyCry_Track1
.LSfxBabyCry_TracksEnd:
