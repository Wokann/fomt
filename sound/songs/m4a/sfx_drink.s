    .section .rodata

    .include "MPlayDef.s"

.LSfxDrink_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x41
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N36, 0x3C, 0x7F
    .byte W36
    .byte W02
    .byte FINE

    .align 2, 0
    .global gSong_SfxDrink
gSong_SfxDrink:
    .byte (.LSfxDrink_TracksEnd - .LSfxDrink_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxDrink_Tracks:
    .word .LSfxDrink_Track1
.LSfxDrink_TracksEnd:
