.LAudio150_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x52
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N15, 0x3B, 0x7F
    .byte W15
    .byte FINE

    .align 2, 0
    .global gSong_Audio150
gSong_Audio150:
    .byte (.LAudio150_TracksEnd - .LAudio150_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio150_Tracks:
    .word .LAudio150_Track1
.LAudio150_TracksEnd:
