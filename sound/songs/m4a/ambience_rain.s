    .section .rodata

    .include "MPlayDef.s"

.LAmbienceRain_Track1:
    .byte KEYSH, 0x00
.LAmbienceRain_Track1_Loop1:
    .byte TEMPO, 0x1E
    .byte VOICE, 0x31
    .byte VOL, 0x71
    .byte PAN, 0x46
    .byte TIE, 0x3C, 0x7F
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W06
    .byte TIE
    .byte W66
    .byte W30
    .byte VOL, 0x6E
    .byte W06
    .byte 0x6B
    .byte W12
    .byte 0x69
    .byte W12
    .byte 0x68
    .byte W06
    .byte 0x66
    .byte W06
    .byte 0x63
    .byte W06
    .byte 0x59
    .byte W06
    .byte 0x4F
    .byte W06
    .byte 0x3C
    .byte W06
    .byte 0x33
    .byte W06
    .byte 0x29
    .byte W06
    .byte 0x1E
    .byte W06
    .byte 0x13
    .byte W06
    .byte 0x0C
    .byte W06
    .byte 0x06
    .byte W06
    .byte 0x04
    .byte W12
    .byte EOT
    .byte GOTO
    .word .LAmbienceRain_Track1_Loop1
    .byte FINE

.LAmbienceRain_Track2:
    .byte KEYSH, 0x00
.LAmbienceRain_Track2_Loop1:
    .byte W01
    .byte VOL, 0x4B
    .byte W06
    .byte 0x4D
    .byte W06
    .byte 0x51
    .byte W06
    .byte 0x55
    .byte W06
    .byte 0x5D
    .byte N78, 0x40, 0x7F
    .byte W06
    .byte VOL, 0x65
    .byte W06
    .byte 0x66
    .byte W06
    .byte 0x6B
    .byte W06
    .byte 0x72
    .byte W06
    .byte 0x74
    .byte W06
    .byte 0x76
    .byte W06
    .byte 0x73
    .byte W05
    .byte W32
    .byte W02
    .byte PAN, 0x3A
    .byte W01
    .byte VOICE, 0x31
    .byte W14
    .byte TIE, 0x3C
    .byte W23
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT
    .byte W23
    .byte W72
.LAmbienceRain_Track2_Pattern1:
    .byte W48
    .byte W01
    .byte TIE, 0x3C, 0x7F
    .byte W23
    .byte PEND
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track2_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte W01
    .byte EOT, 0x3C
    .byte W23
    .byte W72
    .byte W24
    .byte W01
    .byte VOL, 0x74
    .byte N72, 0x3C, 0x7F
    .byte W44
    .byte W03
    .byte GOTO
    .word .LAmbienceRain_Track2_Loop1
    .byte 0x98, 0x81, 0xB1

.LAmbienceRain_Track3:
    .byte KEYSH, 0x00
.LAmbienceRain_Track3_Loop1:
    .byte VOL, 0x71
    .byte W72
    .byte W72
    .byte W30
    .byte VOICE, 0x31
    .byte W02
    .byte PAN, 0x46
    .byte W16
    .byte TIE, 0x3C, 0x7F
    .byte W24
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT
    .byte W24
    .byte W72
.LAmbienceRain_Track3_Pattern1:
    .byte W48
    .byte TIE, 0x3C, 0x7F
    .byte W24
    .byte PEND
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte PATT
    .word .LAmbienceRain_Track3_Pattern1
    .byte W72
    .byte W72
    .byte W72
    .byte W48
    .byte EOT, 0x3C
    .byte W24
    .byte W72
    .byte GOTO
    .word .LAmbienceRain_Track3_Loop1
    .byte FINE

.LAmbienceRain_Track4:
    .byte KEYSH, 0x00
.LAmbienceRain_Track4_Loop1:
    .byte W06
    .byte VOL, 0x5D
    .byte TIE, 0x3C, 0x7F
    .byte W06
    .byte VOL, 0x5E
    .byte W06
    .byte 0x61
    .byte W06
    .byte 0x63
    .byte W06
    .byte 0x65
    .byte W06
    .byte 0x67
    .byte W06
    .byte 0x6A
    .byte W06
    .byte 0x6D
    .byte W06
    .byte 0x6E
    .byte W06
    .byte 0x70
    .byte W06
    .byte 0x78
    .byte W06
    .byte W72
    .byte EOT
    .byte W72
    .byte W52
    .byte W01
    .byte VOICE, 0x31
    .byte W02
    .byte PAN, 0x3A
    .byte W17
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte EOT
    .byte W72
    .byte W72
    .byte TIE
    .byte W72
    .byte W42
    .byte VOL, 0x76
    .byte W30
    .byte W54
    .byte 0x74
    .byte W06
    .byte 0x73
    .byte W06
    .byte 0x71
    .byte W06
    .byte 0x6F
    .byte W68
    .byte W03
    .byte EOT
    .byte W01
    .byte GOTO
    .word .LAmbienceRain_Track4_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_AmbienceRain
gSong_AmbienceRain:
    .byte (.LAmbienceRain_TracksEnd - .LAmbienceRain_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LAmbienceRain_Tracks:
    .word .LAmbienceRain_Track1
    .word .LAmbienceRain_Track2
    .word .LAmbienceRain_Track3
    .word .LAmbienceRain_Track4
.LAmbienceRain_TracksEnd:
