.LSfxHammerVariant1_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x38, 0x7F
    .byte W18
    .byte FINE

    .align 2, 0
    .global gSong_SfxHammerVariant1
gSong_SfxHammerVariant1:
    .byte (.LSfxHammerVariant1_TracksEnd - .LSfxHammerVariant1_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxHammerVariant1_Tracks:
    .word .LSfxHammerVariant1_Track1
.LSfxHammerVariant1_TracksEnd:
