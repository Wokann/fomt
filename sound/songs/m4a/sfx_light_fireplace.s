    .section .rodata

    .include "MPlayDef.s"

.LSfxLightFireplace_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N09, 0x38, 0x7F
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxLightFireplace
gSong_SfxLightFireplace:
    .byte (.LSfxLightFireplace_TracksEnd - .LSfxLightFireplace_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxLightFireplace_Tracks:
    .word .LSfxLightFireplace_Track1
.LSfxLightFireplace_TracksEnd:
