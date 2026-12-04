    .section .rodata

    .include "MPlayDef.s"

.LSfxCloseDoor_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x72
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N32, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxCloseDoor
gSong_SfxCloseDoor:
    .byte (.LSfxCloseDoor_TracksEnd - .LSfxCloseDoor_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxCloseDoor_Tracks:
    .word .LSfxCloseDoor_Track1
.LSfxCloseDoor_TracksEnd:
