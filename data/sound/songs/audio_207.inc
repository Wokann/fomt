.LAudio207_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x7C
    .byte PAN, 0x5F
    .byte VOL, 0x7F
    .byte W06
    .byte TIE, 0x3C, 0x7F
    .byte W90
    .byte W12
    .byte EOT
    .byte FINE

    .align 2, 0
    .global gSong_Audio207
gSong_Audio207:
    .byte (.LAudio207_TracksEnd - .LAudio207_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LAudio207_Tracks:
    .word .LAudio207_Track1
.LAudio207_TracksEnd:
