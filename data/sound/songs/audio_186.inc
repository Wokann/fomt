.LAudio186_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x71
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N10, 0x3C, 0x7F
    .byte W10
    .byte FINE

    .align 2, 0
    .global gSong_Audio186
gSong_Audio186:
    .byte (.LAudio186_TracksEnd - .LAudio186_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio186_Tracks:
    .word .LAudio186_Track1
.LAudio186_TracksEnd:
