    .section .rodata

    .include "MPlayDef.s"

.LSfxSickleVariant6_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x50
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N08, 0x30, 0x7F
    .byte W09
    .byte FINE

    .align 2, 0
    .global gSong_SfxSickleVariant6
gSong_SfxSickleVariant6:
    .byte (.LSfxSickleVariant6_TracksEnd - .LSfxSickleVariant6_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxSickleVariant6_Tracks:
    .word .LSfxSickleVariant6_Track1
.LSfxSickleVariant6_TracksEnd:
