    .section .rodata

    .include "MPlayDef.s"

.LSfxHammerLargeStone_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4A
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N12, 0x3A, 0x7F
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxHammerLargeStone
gSong_SfxHammerLargeStone:
    .byte (.LSfxHammerLargeStone_TracksEnd - .LSfxHammerLargeStone_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxHammerLargeStone_Tracks:
    .word .LSfxHammerLargeStone_Track1
.LSfxHammerLargeStone_TracksEnd:
