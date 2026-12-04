    .section .rodata

    .include "MPlayDef.s"

.LSfxDogBark_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x61
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N18, 0x3C, 0x7F
    .byte W12
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxDogBark
gSong_SfxDogBark:
    .byte (.LSfxDogBark_TracksEnd - .LSfxDogBark_Tracks) / 4, 0x00, 0x40, 0x00
    .word voicegroup_sfx
.LSfxDogBark_Tracks:
    .word .LSfxDogBark_Track1
.LSfxDogBark_TracksEnd:
