.LSfxHammerMaxChargedSwing_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N15, 0x31, 0x7F
    .byte W15
    .byte FINE

    .align 2, 0
    .global gSong_SfxHammerMaxChargedSwing
gSong_SfxHammerMaxChargedSwing:
    .byte (.LSfxHammerMaxChargedSwing_TracksEnd - .LSfxHammerMaxChargedSwing_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxHammerMaxChargedSwing_Tracks:
    .word .LSfxHammerMaxChargedSwing_Track1
.LSfxHammerMaxChargedSwing_TracksEnd:
