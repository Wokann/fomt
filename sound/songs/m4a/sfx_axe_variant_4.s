    .section .rodata

    .include "MPlayDef.s"

.LSfxAxeVariant4_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x2F, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxAxeVariant4
gSong_SfxAxeVariant4:
    .byte (.LSfxAxeVariant4_TracksEnd - .LSfxAxeVariant4_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxAxeVariant4_Tracks:
    .word .LSfxAxeVariant4_Track1
.LSfxAxeVariant4_TracksEnd:
