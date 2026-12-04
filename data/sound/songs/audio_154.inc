.LAudio154_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x52
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N20, 0x37, 0x7F
    .byte W20
    .byte FINE

    .align 2, 0
    .global gSong_Audio154
gSong_Audio154:
    .byte (.LAudio154_TracksEnd - .LAudio154_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio154_Tracks:
    .word .LAudio154_Track1
.LAudio154_TracksEnd:
