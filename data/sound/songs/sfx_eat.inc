.LSfxEat_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x40
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x3C, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxEat
gSong_SfxEat:
    .byte (.LSfxEat_TracksEnd - .LSfxEat_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxEat_Tracks:
    .word .LSfxEat_Track1
.LSfxEat_TracksEnd:
