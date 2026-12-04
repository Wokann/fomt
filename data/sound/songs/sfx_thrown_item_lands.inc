.LSfxThrownItemLands_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4D
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x3C, 0x7F
    .byte W24
    .byte FINE

    .align 2, 0
    .global gSong_SfxThrownItemLands
gSong_SfxThrownItemLands:
    .byte (.LSfxThrownItemLands_TracksEnd - .LSfxThrownItemLands_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxThrownItemLands_Tracks:
    .word .LSfxThrownItemLands_Track1
.LSfxThrownItemLands_TracksEnd:
