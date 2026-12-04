.LSfxAxeStumpChop_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x39, 0x7F
    .byte W18
    .byte FINE

    .align 2, 0
    .global gSong_SfxAxeStumpChop
gSong_SfxAxeStumpChop:
    .byte (.LSfxAxeStumpChop_TracksEnd - .LSfxAxeStumpChop_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxAxeStumpChop_Tracks:
    .word .LSfxAxeStumpChop_Track1
.LSfxAxeStumpChop_TracksEnd:
