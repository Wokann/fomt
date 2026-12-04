.LSfxHammerVariant2_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x35, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxHammerVariant2
gSong_SfxHammerVariant2:
    .byte (.LSfxHammerVariant2_TracksEnd - .LSfxHammerVariant2_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxHammerVariant2_Tracks:
    .word .LSfxHammerVariant2_Track1
.LSfxHammerVariant2_TracksEnd:
