    .section .rodata

    .include "MPlayDef.s"

.LSfxAxeMaxChargedSwing_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N30, 0x2D, 0x7F
    .byte W24
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxAxeMaxChargedSwing
gSong_SfxAxeMaxChargedSwing:
    .byte (.LSfxAxeMaxChargedSwing_TracksEnd - .LSfxAxeMaxChargedSwing_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxAxeMaxChargedSwing_Tracks:
    .word .LSfxAxeMaxChargedSwing_Track1
.LSfxAxeMaxChargedSwing_TracksEnd:
