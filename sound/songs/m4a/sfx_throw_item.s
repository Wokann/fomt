    .section .rodata

    .include "MPlayDef.s"

.LSfxThrowItem_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x47
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N09, 0x3C, 0x7F
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxThrowItem
gSong_SfxThrowItem:
    .byte (.LSfxThrowItem_TracksEnd - .LSfxThrowItem_Tracks) / 4, 0x00, 0x40, 0x00
    .word voicegroup_sfx
.LSfxThrowItem_Tracks:
    .word .LSfxThrowItem_Track1
.LSfxThrowItem_TracksEnd:
