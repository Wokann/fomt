.LAudio151_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x52
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x3A, 0x7F
    .byte W18
    .byte FINE

    .align 2, 0
    .global gSong_Audio151
gSong_Audio151:
    .byte (.LAudio151_TracksEnd - .LAudio151_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio151_Tracks:
    .word .LAudio151_Track1
.LAudio151_TracksEnd:
