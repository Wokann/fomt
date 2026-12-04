.LSfxHoeTill_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N04, 0x3C, 0x7F
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_SfxHoeTill
gSong_SfxHoeTill:
    .byte (.LSfxHoeTill_TracksEnd - .LSfxHoeTill_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxHoeTill_Tracks:
    .word .LSfxHoeTill_Track1
.LSfxHoeTill_TracksEnd:
