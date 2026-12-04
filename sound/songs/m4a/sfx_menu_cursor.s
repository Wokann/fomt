    .section .rodata

    .include "MPlayDef.s"

.LSfxMenuCursor_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x5C
    .byte VOL, 0x64
    .byte BEND, 0x40
    .byte N10, 0x3C, 0x7F
    .byte W06
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_SfxMenuCursor
gSong_SfxMenuCursor:
    .byte (.LSfxMenuCursor_TracksEnd - .LSfxMenuCursor_Tracks) / 4, 0x00, 0x40, 0x00
    .word voicegroup_sfx
.LSfxMenuCursor_Tracks:
    .word .LSfxMenuCursor_Track1
.LSfxMenuCursor_TracksEnd:
