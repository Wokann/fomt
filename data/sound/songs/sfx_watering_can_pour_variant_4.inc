.LSfxWateringCanPourVariant4_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4E
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N92, 0x36, 0x7F
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_SfxWateringCanPourVariant4
gSong_SfxWateringCanPourVariant4:
    .byte (.LSfxWateringCanPourVariant4_TracksEnd - .LSfxWateringCanPourVariant4_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxWateringCanPourVariant4_Tracks:
    .word .LSfxWateringCanPourVariant4_Track1
.LSfxWateringCanPourVariant4_TracksEnd:
