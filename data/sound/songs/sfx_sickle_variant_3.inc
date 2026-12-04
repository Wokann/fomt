.LSfxSickleVariant3_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x50
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x38, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxSickleVariant3
gSong_SfxSickleVariant3:
    .byte (.LSfxSickleVariant3_TracksEnd - .LSfxSickleVariant3_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxSickleVariant3_Tracks:
    .word .LSfxSickleVariant3_Track1
.LSfxSickleVariant3_TracksEnd:
