    .section .rodata

    .include "MPlayDef.s"

.LSfxCeremonialChime_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x78
    .byte PAN, 0x64
    .byte VOL, 0x6E
    .byte BEND, 0x40
    .byte TIE, 0x40, 0x7C
    .byte W24
    .byte 0x42
    .byte W72
    .byte W24
    .byte EOT, 0x40
    .byte TIE
    .byte W48
    .byte EOT, 0x42
    .byte TIE, 0x42, 0x4C
    .byte W24
    .byte W32
    .byte W01
    .byte EOT, 0x40
    .byte W03
    .byte N96, 0x40, 0x44
    .byte W60
    .byte EOT, 0x42
    .byte W36
    .byte FINE

.LSfxCeremonialChime_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x78
    .byte PAN, 0x14
    .byte VOL, 0x6E
    .byte BEND, 0x40
    .byte W09
    .byte TIE, 0x40, 0x54
    .byte W24
    .byte 0x42
    .byte W60
    .byte W03
    .byte W32
    .byte W01
    .byte EOT, 0x40
    .byte TIE, 0x40, 0x40
    .byte W48
    .byte EOT, 0x42
    .byte TIE, 0x42, 0x3C
    .byte W15
    .byte W42
    .byte EOT, 0x40
    .byte W03
    .byte TIE, 0x40, 0x24
    .byte W48
    .byte W03
    .byte W09
    .byte EOT, 0x42
    .byte W60
    .byte 0x40
    .byte FINE

    .align 2, 0
    .global gSong_SfxCeremonialChime
gSong_SfxCeremonialChime:
    .byte (.LSfxCeremonialChime_TracksEnd - .LSfxCeremonialChime_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxCeremonialChime_Tracks:
    .word .LSfxCeremonialChime_Track1
    .word .LSfxCeremonialChime_Track2
.LSfxCeremonialChime_TracksEnd:
