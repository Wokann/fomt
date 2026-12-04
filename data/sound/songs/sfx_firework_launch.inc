.LSfxFireworkLaunch_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x69
    .byte PAN, 0x5F
    .byte VOL, 0x7F
    .byte W06
    .byte N72, 0x3C, 0x7F
    .byte W72
    .byte FINE

    .align 2, 0
    .global gSong_SfxFireworkLaunch
gSong_SfxFireworkLaunch:
    .byte (.LSfxFireworkLaunch_TracksEnd - .LSfxFireworkLaunch_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxFireworkLaunch_Tracks:
    .word .LSfxFireworkLaunch_Track1
.LSfxFireworkLaunch_TracksEnd:
