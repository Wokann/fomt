.LSfxAddItemToFire_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N06, 0x34, 0x7F
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxAddItemToFire
gSong_SfxAddItemToFire:
    .byte (.LSfxAddItemToFire_TracksEnd - .LSfxAddItemToFire_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxAddItemToFire_Tracks:
    .word .LSfxAddItemToFire_Track1
.LSfxAddItemToFire_TracksEnd:
