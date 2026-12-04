    .section .rodata

    .include "MPlayDef.s"

.LAmbienceBeach_Track1:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track1_Loop1:
    .byte TEMPO, 0x28
    .byte VOICE, 0x35
    .byte PAN, 0x5F
    .byte VOL, 0x5A
    .byte W72
    .byte W01
    .byte N10, 0x3C, 0x04
    .byte W13
    .byte N17, 0x3C, 0x20
    .byte W10
    .byte W09
    .byte 0x3C, 0x44
    .byte W28
    .byte W01
    .byte N12, 0x3C, 0x10
    .byte W14
    .byte N07, 0x3C, 0x0C
    .byte W09
    .byte N17, 0x3C, 0x24
    .byte W24
    .byte W01
    .byte 0x3C, 0x2C
    .byte W10
    .byte W10
    .byte 0x3C, 0x24
    .byte W84
    .byte W02
    .byte W96
    .byte W44
    .byte W03
    .byte N11, 0x3C, 0x1C
    .byte W14
    .byte N13, 0x3C, 0x10
    .byte W16
    .byte N17, 0x3C, 0x30
    .byte W19
    .byte W96
    .byte W19
    .byte 0x3C, 0x04
    .byte W28
    .byte N14, 0x3C, 0x0C
    .byte W17
    .byte N11, 0x3C, 0x20
    .byte W13
    .byte N17, 0x3C, 0x0C
    .byte W19
    .byte W02
    .byte 0x3C, 0x20
    .byte W92
    .byte W02
    .byte W96
    .byte W36
    .byte W02
    .byte 0x3C, 0x10
    .byte W24
    .byte 0x3C, 0x24
    .byte W32
    .byte W02
    .byte W96
    .byte W96
.LAmbienceBeach_Track1_Pattern1:
    .byte W24
    .byte W02
    .byte N15, 0x3C, 0x04
    .byte W18
    .byte N17, 0x3C, 0x24
    .byte W42
    .byte W01
    .byte N12, 0x3C, 0x14
    .byte W09
    .byte PEND
.LAmbienceBeach_Track1_Pattern2:
    .byte W04
    .byte N17, 0x3C, 0x0C
    .byte W21
    .byte N21, 0x3C, 0x20
    .byte W64
    .byte 0x3C, 0x1C
    .byte W07
    .byte PEND
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern2
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern2
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern2
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern2
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track1_Pattern2
    .byte W96
    .byte GOTO
    .word .LAmbienceBeach_Track1_Loop1
    .byte FINE

.LAmbienceBeach_Track2:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track2_Loop1:
    .byte W24
    .byte VOICE, 0x34
    .byte PAN, 0x28
    .byte VOL, 0x5A
    .byte W72
    .byte W02
    .byte N17, 0x3A, 0x38
    .byte W24
    .byte N11, 0x3A, 0x2C
    .byte W12
    .byte N17, 0x3A, 0x34
    .byte W22
    .byte 0x3A, 0x30
    .byte W36
    .byte 0x3A, 0x2C
    .byte W20
    .byte 0x3A, 0x3C
    .byte W68
    .byte 0x3A, 0x20
    .byte W08
    .byte W19
    .byte 0x3A, 0x34
    .byte W22
    .byte N11, 0x3A, 0x18
    .byte W14
    .byte N17, 0x3A, 0x24
    .byte W40
    .byte W01
    .byte W96
    .byte W96
    .byte W40
    .byte 0x3A, 0x30
    .byte W24
    .byte W03
    .byte N20, 0x3A, 0x24
    .byte W28
    .byte W01
    .byte W80
    .byte W02
    .byte N17, 0x3A, 0x28
    .byte W14
    .byte W18
    .byte N20, 0x3A, 0x34
    .byte W78
    .byte W96
.LAmbienceBeach_Track2_Pattern1:
    .byte W32
    .byte N17, 0x3A, 0x28
    .byte W54
    .byte N16, 0x3A, 0x38
    .byte W10
    .byte PEND
    .byte W08
    .byte N17, 0x3A, 0x2C
    .byte W32
    .byte 0x3A, 0x38
    .byte W19
    .byte N21, 0x3A, 0x30
    .byte W24
    .byte N17, 0x3A, 0x38
    .byte W13
.LAmbienceBeach_Track2_Pattern2:
    .byte W24
    .byte N17, 0x3A, 0x28
    .byte W30
    .byte W01
    .byte 0x3A, 0x3C
    .byte W32
    .byte W02
    .byte N20, 0x3A, 0x34
    .byte W07
    .byte PEND
    .byte W24
    .byte W01
    .byte N17, 0x3A, 0x28
    .byte W23
    .byte N14, 0x3A, 0x30
    .byte W16
    .byte N17, 0x3A, 0x34
    .byte W32
.LAmbienceBeach_Track2_Pattern3:
    .byte W30
    .byte N17, 0x3A, 0x34
    .byte W36
    .byte W03
    .byte 0x3A, 0x28
    .byte W19
    .byte 0x3A, 0x2C
    .byte W08
    .byte PEND
.LAmbienceBeach_Track2_Pattern4:
    .byte W36
    .byte W02
    .byte N17, 0x3A, 0x28
    .byte W28
    .byte W01
    .byte 0x3A, 0x18
    .byte W28
    .byte W01
    .byte PEND
    .byte W96
    .byte W96
    .byte W24
    .byte W01
    .byte N14, 0x3A, 0x1C
    .byte W17
    .byte N17, 0x3A, 0x24
    .byte W54
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern1
    .byte W08
    .byte N17, 0x3A, 0x2C
    .byte W32
    .byte 0x3A, 0x38
    .byte W19
    .byte N21, 0x3A, 0x2C
    .byte W24
    .byte N17, 0x3A, 0x38
    .byte W13
    .byte W24
    .byte 0x3A, 0x28
    .byte W30
    .byte W01
    .byte 0x3A, 0x30
    .byte W32
    .byte W02
    .byte N20, 0x3A, 0x34
    .byte W07
    .byte W24
    .byte W01
    .byte N17, 0x3A, 0x28
    .byte W23
    .byte N14, 0x3A, 0x2C
    .byte W16
    .byte N17, 0x3A, 0x34
    .byte W32
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern3
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern4
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern1
    .byte W08
    .byte N17, 0x3A, 0x40
    .byte W32
    .byte 0x3A, 0x38
    .byte W42
    .byte W01
    .byte N17
    .byte W13
    .byte W24
    .byte 0x3A, 0x28
    .byte W64
    .byte W01
    .byte N20, 0x3A, 0x34
    .byte W07
    .byte W24
    .byte W01
    .byte N17, 0x3A, 0x28
    .byte W36
    .byte W03
    .byte 0x3A, 0x34
    .byte W32
    .byte W30
    .byte N17
    .byte W36
    .byte W03
    .byte 0x3A, 0x28
    .byte W24
    .byte W03
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern4
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern1
.LAmbienceBeach_Track2_Pattern5:
    .byte W08
    .byte N17, 0x3A, 0x40
    .byte W32
    .byte 0x3A, 0x38
    .byte W19
    .byte N21, 0x3A, 0x40
    .byte W24
    .byte N17, 0x3A, 0x38
    .byte W13
    .byte PEND
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern2
.LAmbienceBeach_Track2_Pattern6:
    .byte W24
    .byte W01
    .byte N17, 0x3A, 0x28
    .byte W23
    .byte N14, 0x3A, 0x44
    .byte W16
    .byte N17, 0x3A, 0x34
    .byte W32
    .byte PEND
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern3
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern4
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern5
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern2
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern6
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern3
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern4
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern1
    .byte W08
    .byte N17, 0x3A, 0x40
    .byte W88
    .byte W54
    .byte W01
    .byte 0x3A, 0x3C
    .byte W32
    .byte W02
    .byte N20, 0x3A, 0x34
    .byte W07
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern6
    .byte PATT
    .word .LAmbienceBeach_Track2_Pattern3
    .byte GOTO
    .word .LAmbienceBeach_Track2_Loop1
    .byte 0x8A, 0xB1

.LAmbienceBeach_Track3:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track3_Loop1:
    .byte W15
    .byte VOICE, 0x33
    .byte W01
    .byte PAN, 0x32
    .byte W01
    .byte VOL, 0x4D
    .byte W24
    .byte W01
    .byte N17, 0x3B, 0x30
    .byte W54
    .byte W96
    .byte W96
    .byte W40
    .byte W01
    .byte N13, 0x3B, 0x2C
    .byte W14
    .byte N17, 0x3B, 0x34
    .byte W24
    .byte W01
    .byte 0x3B, 0x30
    .byte W16
    .byte W54
    .byte N08, 0x3B, 0x1C
    .byte W10
    .byte N17, 0x3B, 0x30
    .byte W32
    .byte W19
    .byte N12
    .byte W14
    .byte N17
    .byte W32
    .byte W02
    .byte 0x3B, 0x28
    .byte W28
    .byte W01
    .byte W96
    .byte W96
    .byte W19
    .byte N12, 0x3B, 0x10
    .byte W13
    .byte N17, 0x3B, 0x34
    .byte W64
    .byte W04
    .byte N14, 0x3B, 0x14
    .byte W15
    .byte N17, 0x3B, 0x30
    .byte W36
    .byte N17
    .byte W36
    .byte W01
    .byte 0x3B, 0x2C
    .byte W04
    .byte W96
    .byte W96
    .byte W96
    .byte W96
.LAmbienceBeach_Track3_Pattern1:
    .byte W80
    .byte W02
    .byte N17, 0x3B, 0x2C
    .byte W14
    .byte PEND
.LAmbienceBeach_Track3_Pattern2:
    .byte W04
    .byte N10, 0x3B, 0x14
    .byte W12
    .byte N17, 0x3B, 0x20
    .byte W80
    .byte PEND
    .byte W64
    .byte 0x3B, 0x44
    .byte W32
.LAmbienceBeach_Track3_Pattern3:
    .byte W16
    .byte N12, 0x3B, 0x28
    .byte W14
    .byte N17, 0x3B, 0x24
    .byte W32
    .byte W02
    .byte 0x3B, 0x34
    .byte W32
    .byte PEND
    .byte W96
.LAmbienceBeach_Track3_Pattern4:
    .byte W84
    .byte W01
    .byte N17, 0x3B, 0x18
    .byte W11
    .byte PEND
.LAmbienceBeach_Track3_Pattern5:
    .byte W24
    .byte N17, 0x3B, 0x20
    .byte W32
    .byte W02
    .byte 0x3B, 0x2C
    .byte W36
    .byte W02
    .byte PEND
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern2
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern2
    .byte W64
    .byte N17, 0x3B, 0x44
    .byte W32
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern3
    .byte W96
    .byte W24
    .byte W02
    .byte N15, 0x3C, 0x04
    .byte W18
    .byte N17, 0x3C, 0x24
    .byte W52
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern4
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern5
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern2
    .byte W64
    .byte N17, 0x3B, 0x44
    .byte W32
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern3
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern4
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern5
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern2
    .byte W64
    .byte N17, 0x3B, 0x44
    .byte W32
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern3
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern4
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern5
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern1
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern2
    .byte W64
    .byte N17, 0x3B, 0x44
    .byte W32
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern3
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern4
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern5
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track3_Pattern1
    .byte GOTO
    .word .LAmbienceBeach_Track3_Loop1
    .byte 0x83, 0xB1

.LAmbienceBeach_Track4:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track4_Loop1:
    .byte VOICE, 0x36
    .byte VOL, 0x56
    .byte PAN, 0x58
    .byte BEND, 0x40
    .byte W12
    .byte TIE, 0x3C, 0x78
    .byte W84
    .byte W56
    .byte W02
    .byte EOT
    .byte W36
    .byte W02
.LAmbienceBeach_Track4_Pattern1:
    .byte W60
    .byte TIE, 0x3C, 0x78
    .byte W36
    .byte PEND
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W84
    .byte W02
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W84
    .byte W56
    .byte W02
    .byte EOT
    .byte W02
    .byte TIE
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W84
    .byte W56
    .byte W02
    .byte EOT
    .byte W02
    .byte TIE
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W84
    .byte W56
    .byte W02
    .byte EOT
    .byte W02
    .byte TIE
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte W60
    .byte N96
    .byte W36
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W48
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W02
    .byte TIE
    .byte W84
    .byte W56
    .byte W02
    .byte EOT
    .byte W02
    .byte TIE
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W84
    .byte W56
    .byte W02
    .byte EOT
    .byte W02
    .byte TIE
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte W60
    .byte N96
    .byte W36
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W48
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W84
    .byte W02
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W84
    .byte W56
    .byte W02
    .byte EOT
    .byte W02
    .byte TIE
    .byte W36
    .byte W96
    .byte W10
    .byte EOT
    .byte W84
    .byte W02
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track4_Pattern1
    .byte W96
    .byte W10
    .byte EOT, 0x3C
    .byte W84
    .byte W02
    .byte GOTO
    .word .LAmbienceBeach_Track4_Loop1
    .byte FINE

.LAmbienceBeach_Track5:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track5_Loop1:
    .byte W19
    .byte VOICE, 0x36
    .byte W01
    .byte PAN, 0x29
    .byte W01
    .byte VOL, 0x56
    .byte W01
    .byte BEND, 0x3F
    .byte W02
    .byte TIE, 0x3C, 0x78
    .byte W72
    .byte W68
    .byte W02
    .byte EOT
    .byte W24
    .byte W02
    .byte W96
.LAmbienceBeach_Track5_Pattern1:
    .byte W24
    .byte TIE, 0x3C, 0x78
    .byte W72
    .byte PEND
    .byte W68
    .byte W02
    .byte EOT
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte W72
    .byte TIE, 0x3C, 0x78
    .byte W24
    .byte W96
    .byte W22
    .byte EOT
    .byte W72
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track5_Pattern1
    .byte W68
    .byte W02
    .byte EOT, 0x3C
    .byte W24
    .byte W02
    .byte GOTO
    .word .LAmbienceBeach_Track5_Loop1
    .byte FINE

.LAmbienceBeach_Track6:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track6_Loop1:
    .byte W08
    .byte VOICE, 0x37
    .byte W01
    .byte BEND, 0x3E
    .byte W01
    .byte PAN, 0x0A
    .byte W01
    .byte VOL, 0x56
    .byte W24
    .byte W01
    .byte TIE, 0x3C, 0x70
    .byte W60
    .byte W48
    .byte EOT
    .byte W30
    .byte TIE
    .byte W18
    .byte W90
    .byte EOT
    .byte W06
    .byte W36
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W23
    .byte EOT
    .byte W13
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte W96
    .byte W24
    .byte EOT
    .byte W12
    .byte TIE
    .byte W60
    .byte W48
    .byte EOT
    .byte W36
    .byte TIE
    .byte W12
    .byte GOTO
    .word .LAmbienceBeach_Track6_Loop1
    .byte 0xAF, 0x81, 0xCE, 0x3C, 0xB1

.LAmbienceBeach_Track7:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track7_Loop1:
    .byte W07
    .byte VOICE, 0x37
    .byte W05
    .byte BEND, 0x41
    .byte W03
    .byte PAN, 0x6E
    .byte W02
    .byte VOL, 0x56
    .byte W19
    .byte TIE, 0x3C, 0x70
    .byte W60
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x60
    .byte W36
    .byte W96
    .byte EOT
.LAmbienceBeach_Track7_Pattern1:
    .byte W36
    .byte TIE, 0x3C, 0x60
    .byte W60
    .byte PEND
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x64
    .byte W36
    .byte W96
    .byte EOT
.LAmbienceBeach_Track7_Pattern2:
    .byte W36
    .byte TIE, 0x3C, 0x70
    .byte W60
    .byte PEND
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x58
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern2
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x68
    .byte W36
    .byte W96
    .byte EOT
.LAmbienceBeach_Track7_Pattern3:
    .byte W36
    .byte TIE, 0x3C, 0x64
    .byte W60
    .byte PEND
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x5C
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern1
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x68
    .byte W36
    .byte W96
    .byte EOT
.LAmbienceBeach_Track7_Pattern4:
    .byte W36
    .byte TIE, 0x3C, 0x68
    .byte W60
    .byte PEND
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x5C
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern2
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x64
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern4
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x58
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern2
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x5C
    .byte W36
    .byte W96
    .byte EOT
    .byte W36
    .byte TIE, 0x3C, 0x58
    .byte W60
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x60
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern4
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x58
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern1
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x58
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern4
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x64
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern1
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x64
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern1
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x64
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern1
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x5C
    .byte W36
    .byte W96
    .byte EOT
    .byte W36
    .byte TIE, 0x3C, 0x54
    .byte W60
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x64
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern2
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x5C
    .byte W36
    .byte W96
    .byte EOT
    .byte PATT
    .word .LAmbienceBeach_Track7_Pattern3
    .byte W48
    .byte EOT, 0x3C
    .byte W12
    .byte TIE, 0x3C, 0x70
    .byte W36
    .byte W96
    .byte EOT
    .byte W36
    .byte TIE, 0x3C, 0x74
    .byte W60
    .byte W48
    .byte EOT
    .byte W12
    .byte TIE, 0x3C, 0x70
    .byte W36
    .byte GOTO
    .word .LAmbienceBeach_Track7_Loop1
    .byte 0xAF, 0x83, 0xCE, 0x3C, 0xB1

.LAmbienceBeach_Track8:
    .byte KEYSH, 0x00
.LAmbienceBeach_Track8_Loop1:
    .byte W05
    .byte VOICE, 0x38
    .byte W02
    .byte BEND, 0x41
    .byte W03
    .byte PAN, 0x3A
    .byte W02
    .byte VOL, 0x56
    .byte W84
.LAmbienceBeach_Track8_Pattern1:
    .byte W12
    .byte TIE, 0x3C, 0x70
    .byte W84
    .byte PEND
    .byte W56
    .byte W02
    .byte EOT
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte W56
    .byte W02
    .byte EOT, 0x3C
    .byte W36
    .byte W02
    .byte W96
    .byte PATT
    .word .LAmbienceBeach_Track8_Pattern1
    .byte GOTO
    .word .LAmbienceBeach_Track8_Loop1
    .byte 0xA3, 0x82, 0xCE, 0x3C, 0xB1

    .align 2, 0
    .global gSong_AmbienceBeach
gSong_AmbienceBeach:
    .byte (.LAmbienceBeach_TracksEnd - .LAmbienceBeach_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LAmbienceBeach_Tracks:
    .word .LAmbienceBeach_Track1
    .word .LAmbienceBeach_Track2
    .word .LAmbienceBeach_Track3
    .word .LAmbienceBeach_Track4
    .word .LAmbienceBeach_Track5
    .word .LAmbienceBeach_Track6
    .word .LAmbienceBeach_Track7
    .word .LAmbienceBeach_Track8
.LAmbienceBeach_TracksEnd:
