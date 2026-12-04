    .section .rodata

    .include "MPlayDef.s"

.LSfxRucksackItemTransfer_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x46
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N07, 0x3C, 0x7F
    .byte W06
    .byte W01
    .byte FINE

    .align 2, 0
    .global gSong_SfxRucksackItemTransfer
gSong_SfxRucksackItemTransfer:
    .byte (.LSfxRucksackItemTransfer_TracksEnd - .LSfxRucksackItemTransfer_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxRucksackItemTransfer_Tracks:
    .word .LSfxRucksackItemTransfer_Track1
.LSfxRucksackItemTransfer_TracksEnd:
