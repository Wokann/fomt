    .section .rodata

    .include "MPlayDef.s"

.LSfxItemObtained_Track1:
    .byte VOL, 0x7F
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x68
    .byte N06, 0x45, 0x7F
    .byte W06
    .byte 0x47
    .byte W06
    .byte N24, 0x39, 0x68
    .byte N24, 0x3E
    .byte N24, 0x42, 0x70
    .byte N06, 0x49, 0x7F
    .byte W06
    .byte 0x4A
    .byte W06
    .byte 0x4C
    .byte W06
    .byte 0x4E
    .byte W06
    .byte 0x50
    .byte W06
    .byte N36, 0x2D, 0x60
    .byte N36, 0x40, 0x5C
    .byte N36, 0x45, 0x40
    .byte N36, 0x49, 0x48
    .byte N36, 0x4C
    .byte N36, 0x51, 0x5C
    .byte W36
    .byte FINE

    .align 2, 0
    .global gSong_SfxItemObtained
gSong_SfxItemObtained:
    .byte (.LSfxItemObtained_TracksEnd - .LSfxItemObtained_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxItemObtained_Tracks:
    .word .LSfxItemObtained_Track1
.LSfxItemObtained_TracksEnd:
