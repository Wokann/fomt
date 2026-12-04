.LSfxHammerVariant3_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N13, 0x33, 0x7F
    .byte W13
    .byte FINE

    .align 2, 0
    .global gSong_SfxHammerVariant3
gSong_SfxHammerVariant3:
    .byte (.LSfxHammerVariant3_TracksEnd - .LSfxHammerVariant3_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxHammerVariant3_Tracks:
    .word .LSfxHammerVariant3_Track1
.LSfxHammerVariant3_TracksEnd:
