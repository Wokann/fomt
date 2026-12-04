.LSfxMenuConfirm_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x5E
    .byte VOL, 0x5A
    .byte BEND, 0x40
    .byte N13, 0x3C, 0x7F
    .byte W13
    .byte FINE

    .align 2, 0
    .global gSong_SfxMenuConfirm
gSong_SfxMenuConfirm:
    .byte (.LSfxMenuConfirm_TracksEnd - .LSfxMenuConfirm_Tracks) / 4, 0x00, 0x40, 0x00
    .word gM4aSfxVoiceGroup
.LSfxMenuConfirm_Tracks:
    .word .LSfxMenuConfirm_Track1
.LSfxMenuConfirm_TracksEnd:
