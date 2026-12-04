.LSfxMinigameTimeUp_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x77
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N04, 0x3E, 0x7F
    .byte W06
    .byte N52
    .byte W52
    .byte FINE

    .align 2, 0
    .global gSong_SfxMinigameTimeUp
gSong_SfxMinigameTimeUp:
    .byte (.LSfxMinigameTimeUp_TracksEnd - .LSfxMinigameTimeUp_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxMinigameTimeUp_Tracks:
    .word .LSfxMinigameTimeUp_Track1
.LSfxMinigameTimeUp_TracksEnd:
