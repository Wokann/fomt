.LSfxAxeVariant3_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x31, 0x7F
    .byte W24
    .byte FINE

    .align 2, 0
    .global gSong_SfxAxeVariant3
gSong_SfxAxeVariant3:
    .byte (.LSfxAxeVariant3_TracksEnd - .LSfxAxeVariant3_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxAxeVariant3_Tracks:
    .word .LSfxAxeVariant3_Track1
.LSfxAxeVariant3_TracksEnd:
