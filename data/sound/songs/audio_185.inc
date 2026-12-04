.LAudio185_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x70
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x3C, 0x7F
    .byte W24
    .byte FINE

    .align 2, 0
    .global gSong_Audio185
gSong_Audio185:
    .byte (.LAudio185_TracksEnd - .LAudio185_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio185_Tracks:
    .word .LAudio185_Track1
.LAudio185_TracksEnd:
