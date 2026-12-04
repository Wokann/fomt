.LSfxAxeBranchChop_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4C
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x3C, 0x7F
    .byte W12
    .byte FINE

    .align 2, 0
    .global gSong_SfxAxeBranchChop
gSong_SfxAxeBranchChop:
    .byte (.LSfxAxeBranchChop_TracksEnd - .LSfxAxeBranchChop_Tracks) / 4, 0x00, 0x40, 0x80
    .word gM4aSfxVoiceGroup
.LSfxAxeBranchChop_Tracks:
    .word .LSfxAxeBranchChop_Track1
.LSfxAxeBranchChop_TracksEnd:
