.LSfxPickUpItem_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x45
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N06, 0x3C, 0x7F
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxPickUpItem
gSong_SfxPickUpItem:
    .byte (.LSfxPickUpItem_TracksEnd - .LSfxPickUpItem_Tracks) / 4, 0x00, 0x40, 0x00
    .word gM4aSfxVoiceGroup
.LSfxPickUpItem_Tracks:
    .word .LSfxPickUpItem_Track1
.LSfxPickUpItem_TracksEnd:
