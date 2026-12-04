    .section .rodata

    .include "MPlayDef.s"

.LSfxSickleVariant1_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x50
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N09, 0x3A, 0x7F
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxSickleVariant1
gSong_SfxSickleVariant1:
    .byte (.LSfxSickleVariant1_TracksEnd - .LSfxSickleVariant1_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxSickleVariant1_Tracks:
    .word .LSfxSickleVariant1_Track1
.LSfxSickleVariant1_TracksEnd:
