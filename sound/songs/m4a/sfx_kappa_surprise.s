    .section .rodata

    .include "MPlayDef.s"

.LSfxKappaSurprise_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x0D
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N24, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W05
    .byte VOL, 0x00
    .byte W01
    .byte FINE

    .align 2, 0
    .global gSong_SfxKappaSurprise
gSong_SfxKappaSurprise:
    .byte (.LSfxKappaSurprise_TracksEnd - .LSfxKappaSurprise_Tracks) / 4, 0x00, 0x40, 0x00
    .word voicegroup_sfx
.LSfxKappaSurprise_Tracks:
    .word .LSfxKappaSurprise_Track1
.LSfxKappaSurprise_TracksEnd:
