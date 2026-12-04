.LAudio152_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x52
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N23, 0x39, 0x7F
    .byte W23
    .byte FINE

    .align 2, 0
    .global gSong_Audio152
gSong_Audio152:
    .byte (.LAudio152_TracksEnd - .LAudio152_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio152_Tracks:
    .word .LAudio152_Track1
.LAudio152_TracksEnd:
