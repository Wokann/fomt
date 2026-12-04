.LAudio119_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N09, 0x3A, 0x7F
    .byte W09
    .byte FINE

    .align 2, 0
    .global gSong_Audio119
gSong_Audio119:
    .byte (.LAudio119_TracksEnd - .LAudio119_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio119_Tracks:
    .word .LAudio119_Track1
.LAudio119_TracksEnd:
