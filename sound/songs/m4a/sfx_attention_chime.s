    .section .rodata

    .include "MPlayDef.s"

.LSfxAttentionChime_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x6F
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N32, 0x3C, 0x7F
    .byte W24
    .byte W09
    .byte FINE

    .align 2, 0
    .global gSong_SfxAttentionChime
gSong_SfxAttentionChime:
    .byte (.LSfxAttentionChime_TracksEnd - .LSfxAttentionChime_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxAttentionChime_Tracks:
    .word .LSfxAttentionChime_Track1
.LSfxAttentionChime_TracksEnd:
