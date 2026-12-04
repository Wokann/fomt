    .section .rodata

    .include "MPlayDef.s"

.LSfxApplause_Track1:
    .byte VOL, 0x7F
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte N06, 0x38, 0x04
    .byte W06
    .byte FINE

    .align 2, 0
    .global gSong_SfxApplause
gSong_SfxApplause:
    .byte (.LSfxApplause_TracksEnd - .LSfxApplause_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxApplause_Tracks:
    .word .LSfxApplause_Track1
.LSfxApplause_TracksEnd:
