    .section .rodata

    .include "MPlayDef.s"

.LSfxWateringCanPourVariant2_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4E
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N80, 0x38, 0x7F
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_SfxWateringCanPourVariant2
gSong_SfxWateringCanPourVariant2:
    .byte (.LSfxWateringCanPourVariant2_TracksEnd - .LSfxWateringCanPourVariant2_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxWateringCanPourVariant2_Tracks:
    .word .LSfxWateringCanPourVariant2_Track1
.LSfxWateringCanPourVariant2_TracksEnd:
