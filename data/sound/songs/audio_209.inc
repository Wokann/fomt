.LAudio209_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x65
    .byte VOL, 0x28
    .byte BEND, 0x40
    .byte N03, 0x47, 0x48
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_Audio209
gSong_Audio209:
    .byte (.LAudio209_TracksEnd - .LAudio209_Tracks) / 4, 0x00, 0x0F, 0x80
    .word gM4aSfxVoiceGroup
.LAudio209_Tracks:
    .word .LAudio209_Track1
.LAudio209_TracksEnd:
