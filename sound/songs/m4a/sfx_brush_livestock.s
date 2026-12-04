    .section .rodata

    .include "MPlayDef.s"

.LSfxBrushLivestock_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x48
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N06, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte N06
    .byte W03
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxBrushLivestock
gSong_SfxBrushLivestock:
    .byte (.LSfxBrushLivestock_TracksEnd - .LSfxBrushLivestock_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxBrushLivestock_Tracks:
    .word .LSfxBrushLivestock_Track1
.LSfxBrushLivestock_TracksEnd:
