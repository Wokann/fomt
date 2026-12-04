    .section .rodata

    .include "MPlayDef.s"

.LSfxMenuCancel_Track1:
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
    .global gSong_SfxMenuCancel
gSong_SfxMenuCancel:
    .byte (.LSfxMenuCancel_TracksEnd - .LSfxMenuCancel_Tracks) / 4, 0x00, 0x40, 0x00
    .word voicegroup_sfx
.LSfxMenuCancel_Tracks:
    .word .LSfxMenuCancel_Track1
.LSfxMenuCancel_TracksEnd:
