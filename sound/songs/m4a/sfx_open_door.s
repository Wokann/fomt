    .section .rodata

    .include "MPlayDef.s"

.LSfxOpenDoor_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x53
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N22, 0x3C, 0x7F
    .byte W12
    .byte W10
    .byte FINE

    .align 2, 0
    .global gSong_SfxOpenDoor
gSong_SfxOpenDoor:
    .byte (.LSfxOpenDoor_TracksEnd - .LSfxOpenDoor_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxOpenDoor_Tracks:
    .word .LSfxOpenDoor_Track1
.LSfxOpenDoor_TracksEnd:
