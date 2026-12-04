.LSfxHammerSmallStone_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N15, 0x3C, 0x7F
    .byte W15
    .byte FINE

    .align 2, 0
    .global gSong_SfxHammerSmallStone
gSong_SfxHammerSmallStone:
    .byte (.LSfxHammerSmallStone_TracksEnd - .LSfxHammerSmallStone_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxHammerSmallStone_Tracks:
    .word .LSfxHammerSmallStone_Track1
.LSfxHammerSmallStone_TracksEnd:
