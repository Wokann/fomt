.LSfxSickleVariant2_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x50
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x39, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxSickleVariant2
gSong_SfxSickleVariant2:
    .byte (.LSfxSickleVariant2_TracksEnd - .LSfxSickleVariant2_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxSickleVariant2_Tracks:
    .word .LSfxSickleVariant2_Track1
.LSfxSickleVariant2_TracksEnd:
