.LSfxSickleVariant4_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x50
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x36, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxSickleVariant4
gSong_SfxSickleVariant4:
    .byte (.LSfxSickleVariant4_TracksEnd - .LSfxSickleVariant4_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxSickleVariant4_Tracks:
    .word .LSfxSickleVariant4_Track1
.LSfxSickleVariant4_TracksEnd:
