.LSfxSheepBleat_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x5A
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N54, 0x3C, 0x7F
    .byte W54
    .byte FINE

    .align 2, 0
    .global gSong_SfxSheepBleat
gSong_SfxSheepBleat:
    .byte (.LSfxSheepBleat_TracksEnd - .LSfxSheepBleat_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxSheepBleat_Tracks:
    .word .LSfxSheepBleat_Track1
.LSfxSheepBleat_TracksEnd:
