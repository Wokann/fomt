    .section .rodata

    .include "MPlayDef.s"

.LSfxMenuCancelDuplicate_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x62
    .byte VOL, 0x5A
    .byte BEND, 0x40
    .byte N60, 0x3C, 0x7F
    .byte W60
    .byte W02
    .byte FINE

    .align 2, 0
    .global gSong_SfxMenuCancelDuplicate
gSong_SfxMenuCancelDuplicate:
    .byte (.LSfxMenuCancelDuplicate_TracksEnd - .LSfxMenuCancelDuplicate_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxMenuCancelDuplicate_Tracks:
    .word .LSfxMenuCancelDuplicate_Track1
.LSfxMenuCancelDuplicate_TracksEnd:
