    .section .rodata

    .include "MPlayDef.s"

.LSfxHarvestSpriteFusionFinish_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x00
    .byte VOL, 0x7F
    .byte N68, 0x3C, 0x7F
    .byte W78
    .byte VOICE, 0x01
    .byte VOL, 0x50
    .byte W06
    .byte N54, 0x53, 0x48
    .byte W12
    .byte W44
    .byte W01
    .byte FINE

.LSfxHarvestSpriteFusionFinish_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x02
    .byte W24
    .byte VOL, 0x7F
    .byte W48
    .byte BEND, 0x4F
    .byte W12
    .byte N78, 0x6C, 0x50
    .byte W12
    .byte W68
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxHarvestSpriteFusionFinish
gSong_SfxHarvestSpriteFusionFinish:
    .byte (.LSfxHarvestSpriteFusionFinish_TracksEnd - .LSfxHarvestSpriteFusionFinish_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxHarvestSpriteFusionFinish_Tracks:
    .word .LSfxHarvestSpriteFusionFinish_Track1
    .word .LSfxHarvestSpriteFusionFinish_Track2
.LSfxHarvestSpriteFusionFinish_TracksEnd:
