.LSfxSickleVariant5_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x50
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x35, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxSickleVariant5
gSong_SfxSickleVariant5:
    .byte (.LSfxSickleVariant5_TracksEnd - .LSfxSickleVariant5_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxSickleVariant5_Tracks:
    .word .LSfxSickleVariant5_Track1
.LSfxSickleVariant5_TracksEnd:
