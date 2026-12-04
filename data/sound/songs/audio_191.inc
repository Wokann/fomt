.LAudio191_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x0A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x3C, 0x7F
    .byte W24
    .byte FINE

    .align 2, 0
    .global gSong_Audio191
gSong_Audio191:
    .byte (.LAudio191_TracksEnd - .LAudio191_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio191_Tracks:
    .word .LAudio191_Track1
.LAudio191_TracksEnd:
