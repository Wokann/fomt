.LSfxAxeVariant2_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x34, 0x7F
    .byte W18
    .byte FINE

    .align 2, 0
    .global gSong_SfxAxeVariant2
gSong_SfxAxeVariant2:
    .byte (.LSfxAxeVariant2_TracksEnd - .LSfxAxeVariant2_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxAxeVariant2_Tracks:
    .word .LSfxAxeVariant2_Track1
.LSfxAxeVariant2_TracksEnd:
