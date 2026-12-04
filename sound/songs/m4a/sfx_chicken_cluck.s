    .section .rodata

    .include "MPlayDef.s"

.LSfxChickenCluck_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x5D
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxChickenCluck
gSong_SfxChickenCluck:
    .byte (.LSfxChickenCluck_TracksEnd - .LSfxChickenCluck_Tracks) / 4, 0x00, 0x40, 0x00
    .word voicegroup_sfx
.LSfxChickenCluck_Tracks:
    .word .LSfxChickenCluck_Track1
.LSfxChickenCluck_TracksEnd:
