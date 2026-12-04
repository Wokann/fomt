.LSfxIncorrectAnswer_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x0C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N15, 0x3C, 0x7F
    .byte W15
    .byte FINE

    .align 2, 0
    .global gSong_SfxIncorrectAnswer
gSong_SfxIncorrectAnswer:
    .byte (.LSfxIncorrectAnswer_TracksEnd - .LSfxIncorrectAnswer_Tracks) / 4, 0x00, 0x40, 0x00
    .word gM4aSfxVoiceGroup
.LSfxIncorrectAnswer_Tracks:
    .word .LSfxIncorrectAnswer_Track1
.LSfxIncorrectAnswer_TracksEnd:
