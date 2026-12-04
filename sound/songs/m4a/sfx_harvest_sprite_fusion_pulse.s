    .section .rodata

    .include "MPlayDef.s"

.LSfxHarvestSpriteFusionPulse_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x71
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N18, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxHarvestSpriteFusionPulse
gSong_SfxHarvestSpriteFusionPulse:
    .byte (.LSfxHarvestSpriteFusionPulse_TracksEnd - .LSfxHarvestSpriteFusionPulse_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxHarvestSpriteFusionPulse_Tracks:
    .word .LSfxHarvestSpriteFusionPulse_Track1
.LSfxHarvestSpriteFusionPulse_TracksEnd:
