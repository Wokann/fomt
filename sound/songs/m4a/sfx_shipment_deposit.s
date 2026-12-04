    .section .rodata

    .include "MPlayDef.s"

.LSfxShipmentDeposit_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x49
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N28, 0x3C, 0x7F
    .byte W24
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_SfxShipmentDeposit
gSong_SfxShipmentDeposit:
    .byte (.LSfxShipmentDeposit_TracksEnd - .LSfxShipmentDeposit_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxShipmentDeposit_Tracks:
    .word .LSfxShipmentDeposit_Track1
.LSfxShipmentDeposit_TracksEnd:
