.LSfxAxeVariant1_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x37, 0x7F
    .byte W18
    .byte FINE

    .align 2, 0
    .global gSong_SfxAxeVariant1
gSong_SfxAxeVariant1:
    .byte (.LSfxAxeVariant1_TracksEnd - .LSfxAxeVariant1_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxAxeVariant1_Tracks:
    .word .LSfxAxeVariant1_Track1
.LSfxAxeVariant1_TracksEnd:
