.LSfxHammerHugeStone_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x39, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxHammerHugeStone
gSong_SfxHammerHugeStone:
    .byte (.LSfxHammerHugeStone_TracksEnd - .LSfxHammerHugeStone_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxHammerHugeStone_Tracks:
    .word .LSfxHammerHugeStone_Track1
.LSfxHammerHugeStone_TracksEnd:
