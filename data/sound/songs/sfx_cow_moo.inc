.LSfxCowMoo_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x59
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N96, 0x3C, 0x7F
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_SfxCowMoo
gSong_SfxCowMoo:
    .byte (.LSfxCowMoo_TracksEnd - .LSfxCowMoo_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxCowMoo_Tracks:
    .word .LSfxCowMoo_Track1
.LSfxCowMoo_TracksEnd:
