.LAudio166_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x5E
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N13, 0x3C, 0x7F
    .byte W13
    .byte FINE

    .align 2, 0
    .global gSong_Audio166
gSong_Audio166:
    .byte (.LAudio166_TracksEnd - .LAudio166_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio166_Tracks:
    .word .LAudio166_Track1
.LAudio166_TracksEnd:
