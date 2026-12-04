    .section .rodata

    .include "MPlayDef.s"

.LSfxWateringCanPourVariant1_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4E
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N72, 0x3A, 0x7F
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_SfxWateringCanPourVariant1
gSong_SfxWateringCanPourVariant1:
    .byte (.LSfxWateringCanPourVariant1_TracksEnd - .LSfxWateringCanPourVariant1_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxWateringCanPourVariant1_Tracks:
    .word .LSfxWateringCanPourVariant1_Track1
.LSfxWateringCanPourVariant1_TracksEnd:
