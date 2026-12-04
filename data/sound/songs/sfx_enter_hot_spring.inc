.LSfxEnterHotSpring_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x44
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x3C, 0x7F
    .byte W18
    .byte FINE

    .align 2, 0
    .global gSong_SfxEnterHotSpring
gSong_SfxEnterHotSpring:
    .byte (.LSfxEnterHotSpring_TracksEnd - .LSfxEnterHotSpring_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxEnterHotSpring_Tracks:
    .word .LSfxEnterHotSpring_Track1
.LSfxEnterHotSpring_TracksEnd:
