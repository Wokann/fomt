    .section .rodata

    .include "MPlayDef.s"

.LSfxWateringCanPourVariant3_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4E
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N90, 0x37, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxWateringCanPourVariant3
gSong_SfxWateringCanPourVariant3:
    .byte (.LSfxWateringCanPourVariant3_TracksEnd - .LSfxWateringCanPourVariant3_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxWateringCanPourVariant3_Tracks:
    .word .LSfxWateringCanPourVariant3_Track1
.LSfxWateringCanPourVariant3_TracksEnd:
