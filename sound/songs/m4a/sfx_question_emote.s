    .section .rodata

    .include "MPlayDef.s"

.LSfxQuestionEmote_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x0B
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N15, 0x3C, 0x7F
    .byte W16
    .byte FINE

    .align 2, 0
    .global gSong_SfxQuestionEmote
gSong_SfxQuestionEmote:
    .byte (.LSfxQuestionEmote_TracksEnd - .LSfxQuestionEmote_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxQuestionEmote_Tracks:
    .word .LSfxQuestionEmote_Track1
.LSfxQuestionEmote_TracksEnd:
