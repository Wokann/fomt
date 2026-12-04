    .section .rodata

    .include "MPlayDef.s"

.LSfxWateringCanPourVariant5_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4E
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N92, 0x35, 0x7F
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_SfxWateringCanPourVariant5
gSong_SfxWateringCanPourVariant5:
    .byte (.LSfxWateringCanPourVariant5_TracksEnd - .LSfxWateringCanPourVariant5_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxWateringCanPourVariant5_Tracks:
    .word .LSfxWateringCanPourVariant5_Track1
.LSfxWateringCanPourVariant5_TracksEnd:
