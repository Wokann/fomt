.LAudio208_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x66
    .byte VOL, 0x73
    .byte BEND, 0x40
    .byte N03, 0x3C, 0x50
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_Audio208
gSong_Audio208:
    .byte (.LAudio208_TracksEnd - .LAudio208_Tracks) / 4, 0x00, 0x0F, 0x80
    .word gM4aSfxVoiceGroup
.LAudio208_Tracks:
    .word .LAudio208_Track1
.LAudio208_TracksEnd:
