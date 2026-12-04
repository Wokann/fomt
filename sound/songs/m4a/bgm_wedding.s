    .section .rodata

    .include "MPlayDef.s"

.LBgmWedding_Track1:
    .byte KEYSH, 0x00
.LBgmWedding_Track1_Loop1:
    .byte TEMPO, 0x28
    .byte VOICE, 0x3C
    .byte PAN, 0x37
    .byte VOL, 0x64
    .byte N30, 0x48, 0x78
    .byte W96
    .byte W96
    .byte W96
    .byte W68
    .byte W03
    .byte N22
    .byte W24
    .byte N30
    .byte W01
    .byte W96
    .byte W96
    .byte W96
    .byte W92
    .byte W03
    .byte N30
    .byte W01
    .byte W96
    .byte W96
    .byte W96
    .byte W68
    .byte W03
    .byte N22
    .byte W24
    .byte N48
    .byte W01
    .byte W96
    .byte W96
    .byte W96
    .byte W68
    .byte W03
    .byte N22
    .byte W24
    .byte N36
    .byte W01
    .byte W96
    .byte W96
    .byte W96
    .byte W68
    .byte W03
    .byte N30
    .byte W24
    .byte W01
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W68
    .byte W03
    .byte N24
    .byte W24
    .byte W01
    .byte GOTO
    .word .LBgmWedding_Track1_Loop1
    .byte FINE

.LBgmWedding_Track2:
    .byte KEYSH, 0x00
.LBgmWedding_Track2_Loop1:
    .byte VOICE, 0x30
    .byte PAN, 0x14
    .byte VOL, 0x52
    .byte N21, 0x29, 0x50
    .byte W24
    .byte N14, 0x29, 0x60
    .byte W18
    .byte N02, 0x29, 0x58
    .byte W06
    .byte N30, 0x29, 0x60
    .byte W36
    .byte N07, 0x29, 0x58
    .byte W12
    .byte N21, 0x29, 0x60
    .byte W24
    .byte N14
    .byte W18
    .byte N02, 0x29, 0x58
    .byte W06
    .byte N10, 0x29, 0x60
    .byte W12
    .byte 0x24, 0x5C
    .byte W11
    .byte 0x26, 0x60
    .byte W12
    .byte 0x28
    .byte W13
    .byte N21, 0x29
    .byte W24
    .byte N21
    .byte W24
    .byte 0x2D
    .byte W24
    .byte N21
    .byte W24
.LBgmWedding_Track2_Pattern1:
    .byte N21, 0x2E, 0x60
    .byte W24
    .byte 0x2F
    .byte W24
    .byte 0x30
    .byte W24
    .byte 0x24
    .byte W24
    .byte PEND
.LBgmWedding_Track2_Pattern2:
    .byte N21, 0x29, 0x60
    .byte W24
    .byte N14
    .byte W18
    .byte N02, 0x29, 0x58
    .byte W06
    .byte N30, 0x29, 0x60
    .byte W36
    .byte N07, 0x29, 0x58
    .byte W12
    .byte PEND
.LBgmWedding_Track2_Pattern3:
    .byte N21, 0x29, 0x60
    .byte W24
    .byte N14
    .byte W18
    .byte N02, 0x29, 0x58
    .byte W06
    .byte N10, 0x29, 0x60
    .byte W12
    .byte N11, 0x24
    .byte W12
    .byte N10, 0x26
    .byte W12
    .byte 0x28
    .byte W12
    .byte PEND
.LBgmWedding_Track2_Pattern4:
    .byte N44, 0x29, 0x60
    .byte W48
    .byte N22, 0x2D
    .byte W24
    .byte 0x26
    .byte W24
    .byte PEND
.LBgmWedding_Track2_Pattern5:
    .byte N22, 0x2B, 0x60
    .byte W24
    .byte 0x30
    .byte W24
    .byte N11, 0x29
    .byte W12
    .byte 0x24, 0x58
    .byte W12
    .byte 0x26
    .byte W12
    .byte 0x24
    .byte W12
    .byte PEND
    .byte N32, 0x2B
    .byte W36
    .byte N10, 0x2D
    .byte W12
    .byte N22, 0x2E
    .byte W24
    .byte N22
    .byte W24
    .byte 0x30
    .byte W24
    .byte 0x2B
    .byte W24
    .byte 0x28
    .byte W24
    .byte 0x24
    .byte W24
    .byte N32, 0x2B
    .byte W36
    .byte N10, 0x2D
    .byte W12
    .byte N22, 0x2E
    .byte W24
    .byte 0x2F
    .byte W24
    .byte N18, 0x30
    .byte W24
    .byte N22, 0x24
    .byte W24
    .byte 0x26
    .byte W24
    .byte 0x28
    .byte W24
    .byte N21, 0x29, 0x60
    .byte W23
    .byte N14
    .byte W18
    .byte N02, 0x29, 0x58
    .byte W06
    .byte N30, 0x29, 0x60
    .byte W36
    .byte N07, 0x29, 0x58
    .byte W12
    .byte N21, 0x29, 0x60
    .byte W01
    .byte W23
    .byte N14
    .byte W18
    .byte N02, 0x29, 0x58
    .byte W06
    .byte N10, 0x29, 0x60
    .byte W13
    .byte 0x24
    .byte W12
    .byte N09, 0x26
    .byte W12
    .byte 0x28
    .byte W12
    .byte N20, 0x29
    .byte W24
    .byte N20
    .byte W24
    .byte N21, 0x2D
    .byte W24
    .byte N21
    .byte W24
    .byte PATT
    .word .LBgmWedding_Track2_Pattern1
    .byte PATT
    .word .LBgmWedding_Track2_Pattern2
    .byte PATT
    .word .LBgmWedding_Track2_Pattern3
    .byte PATT
    .word .LBgmWedding_Track2_Pattern4
    .byte PATT
    .word .LBgmWedding_Track2_Pattern5
    .byte N68, 0x2E, 0x4C
    .byte W72
    .byte N21
    .byte W24
    .byte N68, 0x2D
    .byte W72
    .byte N21
    .byte W24
    .byte N44, 0x2E
    .byte W48
    .byte 0x2F
    .byte W48
    .byte 0x30
    .byte W48
    .byte N11, 0x24, 0x58
    .byte W12
    .byte 0x2B
    .byte W12
    .byte 0x30
    .byte W12
    .byte 0x24
    .byte W12
    .byte N44, 0x2E, 0x4C
    .byte W48
    .byte N21, 0x30
    .byte W24
    .byte 0x2E
    .byte W24
    .byte N44, 0x2D, 0x50
    .byte W48
    .byte N21, 0x32
    .byte W24
    .byte 0x30
    .byte W24
    .byte N44, 0x2E, 0x4C
    .byte W48
    .byte 0x30, 0x50
    .byte W48
    .byte N48, 0x31, 0x58
    .byte W48
    .byte N21, 0x33, 0x5C
    .byte W24
    .byte N24, 0x27, 0x60
    .byte W24
    .byte GOTO
    .word .LBgmWedding_Track2_Loop1
    .byte FINE

.LBgmWedding_Track3:
    .byte KEYSH, 0x00
.LBgmWedding_Track3_Loop1:
    .byte VOICE, 0x30
    .byte PAN, 0x5A
    .byte VOL, 0x5E
    .byte N21, 0x39, 0x4C
    .byte N21, 0x41, 0x58
    .byte W24
    .byte N16, 0x39, 0x4C
    .byte N16, 0x41, 0x60
    .byte W18
    .byte N02, 0x39, 0x44
    .byte N02, 0x41, 0x58
    .byte W06
    .byte N30, 0x39, 0x4C
    .byte N30, 0x41, 0x60
    .byte W36
    .byte N07, 0x39, 0x44
    .byte N07, 0x41, 0x58
    .byte W12
    .byte N22, 0x3A, 0x4C
    .byte N22, 0x40, 0x58
    .byte W24
    .byte N16, 0x3A, 0x4C
    .byte N16, 0x3E, 0x58
    .byte W18
    .byte N02, 0x3A, 0x44
    .byte N02, 0x40, 0x58
    .byte W06
    .byte N30, 0x39, 0x44
    .byte N30, 0x41, 0x58
    .byte W36
    .byte N07, 0x3C, 0x4C
    .byte W12
.LBgmWedding_Track3_Pattern1:
    .byte N21, 0x39, 0x4C
    .byte N21, 0x41, 0x60
    .byte W24
    .byte N17, 0x39, 0x4C
    .byte N16, 0x41, 0x60
    .byte W18
    .byte N02, 0x43, 0x58
    .byte W06
    .byte N17, 0x3C, 0x4C
    .byte N11, 0x45, 0x60
    .byte W12
    .byte N09, 0x41, 0x58
    .byte W12
    .byte N17, 0x39, 0x44
    .byte N11, 0x40, 0x58
    .byte W12
    .byte N09, 0x41
    .byte W12
    .byte PEND
    .byte N22, 0x3A, 0x44
    .byte N11, 0x40, 0x58
    .byte W12
    .byte N09, 0x3E
    .byte W12
    .byte N22, 0x3B, 0x44
    .byte N11, 0x43, 0x58
    .byte W12
    .byte N09, 0x41
    .byte W12
    .byte N22, 0x3C, 0x44
    .byte N11, 0x41, 0x58
    .byte W12
    .byte N10, 0x40
    .byte W12
    .byte N22, 0x3C, 0x44
    .byte N11, 0x3E, 0x58
    .byte W12
    .byte N10, 0x40
    .byte W12
.LBgmWedding_Track3_Pattern2:
    .byte N21, 0x39, 0x4C
    .byte N21, 0x41, 0x60
    .byte W24
    .byte N16, 0x39, 0x4C
    .byte N16, 0x41, 0x60
    .byte W18
    .byte N02, 0x39, 0x44
    .byte N02, 0x41, 0x58
    .byte W06
    .byte N30, 0x39, 0x4C
    .byte N30, 0x41, 0x60
    .byte W36
    .byte N07, 0x39, 0x44
    .byte N07, 0x41, 0x58
    .byte W12
    .byte PEND
    .byte N22, 0x3A, 0x4C
    .byte N22, 0x40, 0x58
    .byte W24
    .byte N16, 0x3A, 0x44
    .byte N16, 0x3E, 0x4C
    .byte W18
    .byte N02, 0x3A, 0x38
    .byte N02, 0x40, 0x44
    .byte W06
    .byte N30, 0x39
    .byte N30, 0x41, 0x58
    .byte W36
    .byte N07, 0x3C, 0x4C
    .byte W12
    .byte N11, 0x39
    .byte N09, 0x41, 0x60
    .byte W12
    .byte N10, 0x3C, 0x58
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x45
    .byte W12
    .byte N19, 0x40, 0x44
    .byte N10, 0x48, 0x4C
    .byte W12
    .byte 0x45
    .byte W12
    .byte N19, 0x39, 0x44
    .byte N10, 0x41, 0x58
    .byte W12
    .byte N07, 0x3C
    .byte W12
    .byte N19, 0x35, 0x44
    .byte N10, 0x3E, 0x58
    .byte W12
    .byte N22, 0x41
    .byte W12
    .byte N19, 0x37, 0x44
    .byte W12
    .byte N09, 0x40, 0x58
    .byte W12
    .byte N32, 0x39, 0x44
    .byte N32, 0x41, 0x58
    .byte W36
    .byte N09
    .byte W12
    .byte N21, 0x3E, 0x38
    .byte N21, 0x46, 0x4C
    .byte W24
    .byte N10, 0x3E, 0x38
    .byte N10, 0x45, 0x4C
    .byte W12
    .byte 0x3E, 0x38
    .byte N10, 0x46, 0x4C
    .byte W12
    .byte N21, 0x3A, 0x38
    .byte N21, 0x43, 0x4C
    .byte W24
    .byte 0x37, 0x30
    .byte N21, 0x3E, 0x44
    .byte W24
    .byte 0x37, 0x38
    .byte N21, 0x40, 0x4C
    .byte W24
    .byte 0x3A, 0x38
    .byte N11, 0x41, 0x4C
    .byte W12
    .byte N10, 0x40
    .byte W12
    .byte N42, 0x3C, 0x38
    .byte N42, 0x43, 0x4C
    .byte W48
    .byte N21, 0x3E, 0x38
    .byte N21, 0x46, 0x4C
    .byte W24
    .byte N10, 0x3E, 0x38
    .byte N10, 0x45, 0x4C
    .byte W12
    .byte 0x3E, 0x38
    .byte N10, 0x46, 0x4C
    .byte W12
    .byte N21, 0x3A, 0x38
    .byte N21, 0x43, 0x4C
    .byte W24
    .byte 0x37, 0x30
    .byte N21, 0x41, 0x44
    .byte W24
    .byte 0x37, 0x38
    .byte N21, 0x41, 0x4C
    .byte W24
    .byte 0x37, 0x38
    .byte N21, 0x40, 0x4C
    .byte W24
    .byte 0x37, 0x38
    .byte N21, 0x3E, 0x4C
    .byte W24
    .byte 0x37, 0x38
    .byte N21, 0x40, 0x4C
    .byte W24
    .byte 0x39
    .byte N21, 0x41, 0x60
    .byte W24
    .byte N16, 0x39, 0x4C
    .byte N16, 0x41, 0x60
    .byte W18
    .byte N02, 0x39, 0x44
    .byte N02, 0x41, 0x58
    .byte W06
    .byte N30, 0x39, 0x44
    .byte N30, 0x41, 0x58
    .byte W36
    .byte N07, 0x39, 0x38
    .byte N07, 0x41, 0x4C
    .byte W12
    .byte N22, 0x3A, 0x44
    .byte N22, 0x40, 0x4C
    .byte W24
    .byte N16, 0x3A, 0x44
    .byte N16, 0x3E, 0x4C
    .byte W18
    .byte N02, 0x3A, 0x38
    .byte N02, 0x40, 0x44
    .byte W06
    .byte N30, 0x39
    .byte N30, 0x41, 0x58
    .byte W36
    .byte N07, 0x3C, 0x4C
    .byte W12
    .byte PATT
    .word .LBgmWedding_Track3_Pattern1
    .byte N22, 0x35, 0x44
    .byte N11, 0x40, 0x58
    .byte W12
    .byte N09, 0x3E
    .byte W12
    .byte N22, 0x3B, 0x44
    .byte N11, 0x43, 0x58
    .byte W12
    .byte N09, 0x41
    .byte W12
    .byte N22, 0x37, 0x44
    .byte N11, 0x41, 0x58
    .byte W12
    .byte N10, 0x40
    .byte W12
    .byte N22, 0x37, 0x44
    .byte N11, 0x3E, 0x58
    .byte W12
    .byte N10, 0x40
    .byte W12
    .byte PATT
    .word .LBgmWedding_Track3_Pattern2
    .byte N22, 0x3A, 0x3C
    .byte N22, 0x40, 0x50
    .byte W24
    .byte N16, 0x3A, 0x3C
    .byte N16, 0x3E, 0x50
    .byte W18
    .byte N02, 0x3A, 0x38
    .byte N02, 0x40, 0x48
    .byte W06
    .byte N30, 0x39, 0x44
    .byte N30, 0x41, 0x58
    .byte W36
    .byte N07, 0x3C, 0x4C
    .byte W12
    .byte N11, 0x39
    .byte N09, 0x41, 0x60
    .byte W12
    .byte N10, 0x3C, 0x58
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x45
    .byte W12
    .byte N19, 0x40, 0x3C
    .byte N10, 0x48, 0x4C
    .byte W12
    .byte 0x45
    .byte W12
    .byte N19, 0x39, 0x44
    .byte N10, 0x41, 0x58
    .byte W12
    .byte N07, 0x3C
    .byte W12
    .byte N19, 0x35, 0x3C
    .byte N10, 0x3E, 0x50
    .byte W12
    .byte N22, 0x41
    .byte W12
    .byte N19, 0x37, 0x3C
    .byte W12
    .byte N09, 0x40, 0x50
    .byte W12
    .byte N32, 0x39, 0x3C
    .byte N32, 0x41, 0x50
    .byte W36
    .byte N09
    .byte W12
    .byte N10, 0x35, 0x30
    .byte N10, 0x3E, 0x44
    .byte W12
    .byte 0x37, 0x30
    .byte N10, 0x40, 0x44
    .byte W12
    .byte 0x39, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte 0x37, 0x30
    .byte N10, 0x40, 0x44
    .byte W12
    .byte 0x3A, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x39, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte 0x37, 0x30
    .byte N10, 0x40, 0x44
    .byte W12
    .byte 0x35, 0x30
    .byte N10, 0x3E, 0x44
    .byte W12
    .byte 0x35, 0x30
    .byte N10, 0x3C, 0x44
    .byte W12
    .byte 0x39, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte 0x3A, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x39, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte N21, 0x3C, 0x30
    .byte N10, 0x46, 0x44
    .byte W12
    .byte 0x45
    .byte W12
    .byte N21, 0x39, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x41, 0x38
    .byte W12
    .byte 0x3A, 0x30
    .byte N10, 0x3E, 0x44
    .byte W12
    .byte 0x3C, 0x30
    .byte N10, 0x40, 0x44
    .byte W12
    .byte 0x3E, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte 0x40, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x41, 0x30
    .byte N10, 0x45, 0x44
    .byte W12
    .byte 0x40, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x3E, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte 0x40, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x41, 0x30
    .byte N10, 0x45, 0x44
    .byte W12
    .byte 0x43, 0x30
    .byte N10, 0x46, 0x44
    .byte W12
    .byte 0x41, 0x30
    .byte N10, 0x45, 0x44
    .byte W12
    .byte 0x43, 0x30
    .byte N10, 0x46, 0x44
    .byte W12
    .byte N44, 0x40, 0x30
    .byte N44, 0x43, 0x44
    .byte W48
    .byte N10, 0x3E, 0x30
    .byte N10, 0x46, 0x44
    .byte W12
    .byte 0x3C, 0x30
    .byte N10, 0x45, 0x44
    .byte W12
    .byte 0x3A, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x39, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte 0x3C, 0x30
    .byte N10, 0x40, 0x44
    .byte W12
    .byte 0x3E, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte N21, 0x40, 0x30
    .byte N21, 0x43, 0x44
    .byte W24
    .byte N10, 0x40, 0x34
    .byte N10, 0x48, 0x48
    .byte W12
    .byte 0x3E, 0x34
    .byte N10, 0x46, 0x48
    .byte W12
    .byte 0x3C, 0x34
    .byte N10, 0x45, 0x48
    .byte W12
    .byte 0x3A, 0x34
    .byte N10, 0x43, 0x48
    .byte W12
    .byte 0x3E, 0x34
    .byte N10, 0x42, 0x48
    .byte W12
    .byte 0x40, 0x34
    .byte N10, 0x43, 0x48
    .byte W12
    .byte N21, 0x42, 0x34
    .byte N21, 0x45, 0x48
    .byte W24
    .byte 0x37, 0x30
    .byte N21, 0x3E, 0x44
    .byte W24
    .byte N10, 0x3A, 0x30
    .byte N10, 0x43, 0x44
    .byte W12
    .byte 0x37, 0x30
    .byte N10, 0x3E, 0x44
    .byte W12
    .byte N21, 0x37, 0x30
    .byte N10, 0x41, 0x44
    .byte W12
    .byte 0x40
    .byte W12
    .byte N21, 0x37, 0x30
    .byte N10, 0x3E, 0x44
    .byte W12
    .byte 0x40, 0x30
    .byte W12
    .byte N21, 0x38, 0x38
    .byte N21, 0x41, 0x50
    .byte W24
    .byte N10, 0x48
    .byte W12
    .byte 0x41, 0x3C
    .byte W12
    .byte N21, 0x3A, 0x38
    .byte N10, 0x44, 0x50
    .byte W12
    .byte 0x43
    .byte W12
    .byte N21, 0x3A, 0x34
    .byte N10, 0x41, 0x50
    .byte W12
    .byte 0x3F
    .byte W12
    .byte GOTO
    .word .LBgmWedding_Track3_Loop1
    .byte FINE

.LBgmWedding_Track4:
    .byte KEYSH, 0x00
.LBgmWedding_Track4_Loop1:
    .byte W02
    .byte VOICE, 0x03
    .byte PAN, 0x4B
    .byte VOL, 0x5E
    .byte BEND, 0x41
    .byte N21, 0x41, 0x60
    .byte W24
    .byte N16, 0x41, 0x64
    .byte W18
    .byte N02, 0x41, 0x60
    .byte W06
    .byte N30, 0x41, 0x68
    .byte W36
    .byte N07, 0x41, 0x60
    .byte W10
.LBgmWedding_Track4_Pattern1:
    .byte W02
    .byte N22, 0x40, 0x60
    .byte W24
    .byte N16, 0x3E
    .byte W18
    .byte N02, 0x40, 0x58
    .byte W06
    .byte N30, 0x41, 0x60
    .byte W36
    .byte N07, 0x3C
    .byte W10
    .byte PEND
.LBgmWedding_Track4_Pattern2:
    .byte W02
    .byte N21, 0x41, 0x68
    .byte W24
    .byte N16
    .byte W18
    .byte N02, 0x43, 0x60
    .byte W06
    .byte N11, 0x45, 0x68
    .byte W12
    .byte N09, 0x41, 0x60
    .byte W12
    .byte N11, 0x40
    .byte W12
    .byte N09, 0x41
    .byte W10
    .byte PEND
.LBgmWedding_Track4_Pattern3:
    .byte W02
    .byte N11, 0x40, 0x60
    .byte W12
    .byte N09, 0x3E
    .byte W12
    .byte N11, 0x43
    .byte W12
    .byte N09, 0x41
    .byte W12
    .byte N11
    .byte W12
    .byte N10, 0x40
    .byte W12
    .byte N11, 0x3E
    .byte W12
    .byte N10, 0x40
    .byte W10
    .byte PEND
.LBgmWedding_Track4_Pattern4:
    .byte W02
    .byte N21, 0x41, 0x68
    .byte W24
    .byte N16
    .byte W18
    .byte N02, 0x41, 0x60
    .byte W06
    .byte N30, 0x41, 0x68
    .byte W36
    .byte N07, 0x41, 0x60
    .byte W10
    .byte PEND
    .byte PATT
    .word .LBgmWedding_Track4_Pattern1
.LBgmWedding_Track4_Pattern5:
    .byte W02
    .byte N09, 0x41, 0x68
    .byte W12
    .byte N10, 0x3C, 0x60
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x48
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x3C
    .byte W10
    .byte PEND
.LBgmWedding_Track4_Pattern6:
    .byte W02
    .byte N10, 0x3E, 0x60
    .byte W12
    .byte N22, 0x41
    .byte W24
    .byte N09, 0x40
    .byte W12
    .byte N32, 0x41
    .byte W36
    .byte N09
    .byte W10
    .byte PEND
    .byte W02
    .byte N21, 0x46, 0x58
    .byte W24
    .byte N10, 0x45
    .byte W12
    .byte 0x46
    .byte W12
    .byte N21, 0x43
    .byte W24
    .byte 0x3E, 0x50
    .byte W22
    .byte W02
    .byte 0x40, 0x58
    .byte W24
    .byte N11, 0x41
    .byte W12
    .byte N10, 0x40
    .byte W12
    .byte N42, 0x43
    .byte W44
    .byte W02
    .byte W02
    .byte N21, 0x46
    .byte W24
    .byte N10, 0x45
    .byte W12
    .byte 0x46
    .byte W12
    .byte N21, 0x43
    .byte W24
    .byte 0x41, 0x50
    .byte W22
    .byte W02
    .byte 0x41, 0x58
    .byte W24
    .byte 0x40
    .byte W24
    .byte 0x3E
    .byte W24
    .byte 0x40
    .byte W22
    .byte PATT
    .word .LBgmWedding_Track4_Pattern4
    .byte W02
    .byte N22, 0x40, 0x60
    .byte W24
    .byte N16, 0x3E
    .byte W18
    .byte N02, 0x40, 0x58
    .byte W06
    .byte N30, 0x41, 0x68
    .byte W36
    .byte N07, 0x3C, 0x60
    .byte W10
    .byte PATT
    .word .LBgmWedding_Track4_Pattern2
    .byte PATT
    .word .LBgmWedding_Track4_Pattern3
    .byte PATT
    .word .LBgmWedding_Track4_Pattern4
    .byte W02
    .byte N22, 0x40, 0x60
    .byte W24
    .byte N16, 0x3E
    .byte W18
    .byte N02, 0x40
    .byte W06
    .byte N30, 0x41, 0x68
    .byte W36
    .byte N07, 0x3C, 0x60
    .byte W10
    .byte PATT
    .word .LBgmWedding_Track4_Pattern5
    .byte PATT
    .word .LBgmWedding_Track4_Pattern6
    .byte W02
    .byte N10, 0x3E, 0x50
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3E
    .byte W10
    .byte W02
    .byte 0x3C
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x46
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x41, 0x44
    .byte W10
    .byte W02
    .byte 0x3E, 0x50
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x43
    .byte W10
    .byte W02
    .byte 0x45
    .byte W12
    .byte 0x46
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x46
    .byte W12
    .byte N44, 0x43
    .byte W44
    .byte W02
    .byte W02
    .byte N10, 0x46
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x41
    .byte W12
    .byte N21, 0x43
    .byte W22
    .byte W02
    .byte N10, 0x48, 0x54
    .byte W12
    .byte 0x46
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x43
    .byte W12
    .byte N21, 0x45
    .byte W22
    .byte W02
    .byte 0x3E, 0x50
    .byte W24
    .byte N10, 0x43
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x40, 0x3C
    .byte W10
    .byte W02
    .byte N21, 0x41, 0x5C
    .byte W24
    .byte N10, 0x48
    .byte W12
    .byte 0x41, 0x48
    .byte W12
    .byte 0x44, 0x5C
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x41, 0x54
    .byte W12
    .byte 0x3F
    .byte W10
    .byte GOTO
    .word .LBgmWedding_Track4_Loop1
    .byte 0x81, 0xB1

.LBgmWedding_Track5:
    .byte KEYSH, 0x00
.LBgmWedding_Track5_Loop1:
    .byte VOICE, 0x03
    .byte PAN, 0x1E
    .byte VOL, 0x3E
    .byte N40, 0x4D, 0x38
    .byte N40, 0x51
    .byte W42
    .byte N04, 0x4F
    .byte N04, 0x52
    .byte W06
    .byte N10, 0x51
    .byte N10, 0x54
    .byte W12
    .byte 0x4D
    .byte N10, 0x51
    .byte W12
    .byte 0x48
    .byte N10, 0x4D
    .byte W12
    .byte N10
    .byte N10, 0x51
    .byte W12
.LBgmWedding_Track5_Pattern1:
    .byte N22, 0x4C, 0x38
    .byte N22, 0x4F
    .byte W24
    .byte N22
    .byte N22, 0x52
    .byte W24
    .byte N44, 0x4D
    .byte N44, 0x51
    .byte W48
    .byte PEND
.LBgmWedding_Track5_Pattern2:
    .byte N40, 0x4D, 0x38
    .byte N40, 0x51
    .byte W42
    .byte N04, 0x4F
    .byte N04, 0x52
    .byte W06
    .byte N22, 0x51
    .byte N22, 0x54
    .byte W24
    .byte 0x51
    .byte N22, 0x59
    .byte W24
    .byte PEND
.LBgmWedding_Track5_Pattern3:
    .byte N22, 0x52, 0x38
    .byte N22, 0x58
    .byte W24
    .byte 0x53
    .byte N10, 0x56
    .byte W12
    .byte 0x58
    .byte W12
    .byte N44, 0x4F
    .byte N44, 0x54
    .byte W48
    .byte PEND
.LBgmWedding_Track5_Pattern4:
    .byte N40, 0x4D, 0x38
    .byte N40, 0x51
    .byte W42
    .byte N04, 0x4F
    .byte N04, 0x52
    .byte W06
    .byte N10, 0x51
    .byte N10, 0x54
    .byte W12
    .byte 0x4D
    .byte N10, 0x51
    .byte W12
    .byte 0x48
    .byte N10, 0x4D
    .byte W12
    .byte N10
    .byte N10, 0x51
    .byte W12
    .byte PEND
.LBgmWedding_Track5_Pattern5:
    .byte N23, 0x4C, 0x38
    .byte N23, 0x4F
    .byte W24
    .byte N23
    .byte N23, 0x52
    .byte W24
    .byte N44, 0x4D
    .byte N44, 0x51
    .byte W48
    .byte PEND
.LBgmWedding_Track5_Pattern6:
    .byte N32, 0x4D, 0x38
    .byte N32, 0x51
    .byte W36
    .byte N10, 0x4C
    .byte N10, 0x4F
    .byte W12
    .byte N22, 0x48
    .byte N22, 0x4C
    .byte W24
    .byte 0x4A
    .byte N22, 0x4D
    .byte W24
    .byte PEND
.LBgmWedding_Track5_Pattern7:
    .byte N22, 0x4D, 0x38
    .byte N22, 0x51
    .byte W24
    .byte 0x4C
    .byte N22, 0x4F
    .byte W24
    .byte N44, 0x48
    .byte N44, 0x4D
    .byte W48
    .byte PEND
    .byte N05, 0x46, 0x30
    .byte N05, 0x4A
    .byte W06
    .byte 0x48
    .byte N05, 0x4C
    .byte W06
    .byte 0x46
    .byte N05, 0x4A
    .byte W06
    .byte 0x48
    .byte N05, 0x4C
    .byte W06
    .byte 0x4A
    .byte N05, 0x4D
    .byte W06
    .byte 0x4C
    .byte N05, 0x4F
    .byte W06
    .byte 0x4A
    .byte N05, 0x4D
    .byte W06
    .byte 0x4C
    .byte N05, 0x4F
    .byte W06
    .byte N10, 0x4D
    .byte N10, 0x51
    .byte W12
    .byte 0x4C
    .byte N10, 0x4F
    .byte W12
    .byte 0x4A
    .byte N10, 0x4D
    .byte W12
    .byte 0x46
    .byte N10, 0x4A
    .byte W12
    .byte N21, 0x43
    .byte N21, 0x48
    .byte W24
    .byte 0x43
    .byte N10, 0x46
    .byte W12
    .byte 0x48
    .byte W12
    .byte N10
    .byte N10, 0x4C
    .byte W12
    .byte 0x46
    .byte N10, 0x4A
    .byte W12
    .byte 0x43
    .byte N10, 0x48
    .byte W12
    .byte N09
    .byte N09, 0x4C
    .byte W12
    .byte N05, 0x46
    .byte N05, 0x4A
    .byte W06
    .byte 0x48
    .byte N05, 0x4C
    .byte W06
    .byte 0x46
    .byte N05, 0x4A
    .byte W06
    .byte 0x48
    .byte N05, 0x4C
    .byte W06
    .byte 0x4A
    .byte N05, 0x4D
    .byte W06
    .byte 0x4C
    .byte N05, 0x4F
    .byte W06
    .byte 0x4A
    .byte N05, 0x4D
    .byte W06
    .byte 0x4C
    .byte N05, 0x4F
    .byte W06
    .byte N10, 0x4D
    .byte N10, 0x51
    .byte W12
    .byte 0x4C
    .byte N10, 0x4F
    .byte W12
    .byte 0x4A
    .byte N10, 0x4D
    .byte W12
    .byte 0x47
    .byte N10, 0x4A
    .byte W12
    .byte N42, 0x43
    .byte N42, 0x48
    .byte W48
    .byte N10, 0x43
    .byte N10, 0x48
    .byte W12
    .byte 0x43, 0x34
    .byte N10, 0x4A
    .byte W12
    .byte 0x48, 0x38
    .byte N10, 0x4C
    .byte W12
    .byte N09, 0x4C, 0x3C
    .byte N09, 0x4F
    .byte W12
    .byte PATT
    .word .LBgmWedding_Track5_Pattern4
    .byte PATT
    .word .LBgmWedding_Track5_Pattern1
    .byte PATT
    .word .LBgmWedding_Track5_Pattern2
    .byte PATT
    .word .LBgmWedding_Track5_Pattern3
    .byte PATT
    .word .LBgmWedding_Track5_Pattern4
    .byte PATT
    .word .LBgmWedding_Track5_Pattern5
    .byte PATT
    .word .LBgmWedding_Track5_Pattern6
    .byte PATT
    .word .LBgmWedding_Track5_Pattern7
    .byte N44, 0x41, 0x30
    .byte N44, 0x4A
    .byte W48
    .byte N21, 0x46
    .byte N21, 0x4D
    .byte W24
    .byte 0x41
    .byte N21, 0x4A
    .byte W24
    .byte N44, 0x41
    .byte N44, 0x48
    .byte W48
    .byte N21, 0x45
    .byte N21, 0x4D
    .byte W24
    .byte 0x41
    .byte N21, 0x48
    .byte W24
    .byte N44, 0x41
    .byte N44, 0x4A
    .byte W48
    .byte N21, 0x43
    .byte N21, 0x4A
    .byte W24
    .byte 0x43
    .byte N21, 0x47
    .byte W24
    .byte N22, 0x45
    .byte N22, 0x48
    .byte W24
    .byte 0x45
    .byte N22, 0x4D
    .byte W24
    .byte 0x46
    .byte N22, 0x4F
    .byte W24
    .byte 0x46
    .byte N22, 0x4C
    .byte W24
    .byte N44, 0x46
    .byte N44, 0x4A
    .byte W48
    .byte N10, 0x48, 0x34
    .byte N10, 0x4C
    .byte W12
    .byte 0x46
    .byte N10, 0x4A
    .byte W12
    .byte 0x45
    .byte N10, 0x48
    .byte W12
    .byte 0x43
    .byte N10, 0x46
    .byte W12
    .byte N44, 0x45, 0x30
    .byte N44, 0x48
    .byte W48
    .byte N10, 0x46, 0x34
    .byte N10, 0x4A
    .byte W12
    .byte 0x45
    .byte N10, 0x48
    .byte W12
    .byte 0x43
    .byte N10, 0x46
    .byte W12
    .byte 0x42
    .byte N10, 0x45
    .byte W12
    .byte N44, 0x46, 0x30
    .byte N44, 0x4A
    .byte W48
    .byte 0x43
    .byte N44, 0x46
    .byte W48
    .byte 0x44
    .byte N44, 0x48
    .byte W48
    .byte N21, 0x46
    .byte N21, 0x4B
    .byte W24
    .byte N21
    .byte N21, 0x4F
    .byte W24
    .byte GOTO
    .word .LBgmWedding_Track5_Loop1
    .byte FINE

.LBgmWedding_Track6:
    .byte KEYSH, 0x00
.LBgmWedding_Track6_Loop1:
    .byte W21
    .byte VOICE, 0x03
    .byte BEND, 0x3E
    .byte W01
    .byte PAN, 0x64
    .byte VOL, 0x3E
    .byte W02
    .byte N15, 0x45, 0x34
    .byte N15, 0x4D, 0x3C
    .byte W18
    .byte N02, 0x45, 0x44
    .byte N02, 0x4D
    .byte W03
    .byte 0x45, 0x40
    .byte N02, 0x4D
    .byte W03
    .byte N44, 0x45, 0x44
    .byte N44, 0x4D
    .byte W48
.LBgmWedding_Track6_Pattern1:
    .byte W24
    .byte N15, 0x46, 0x44
    .byte N15, 0x4F
    .byte W18
    .byte N02, 0x46
    .byte N02, 0x4F
    .byte W03
    .byte 0x46, 0x40
    .byte N02, 0x4F
    .byte W03
    .byte N05, 0x48, 0x44
    .byte N05, 0x51
    .byte W12
    .byte 0x45
    .byte N05, 0x4D
    .byte W12
    .byte 0x41
    .byte N05, 0x48
    .byte W12
    .byte 0x45
    .byte N05, 0x4D
    .byte W12
    .byte PEND
.LBgmWedding_Track6_Pattern2:
    .byte W24
    .byte N15, 0x45, 0x44
    .byte N15, 0x4D
    .byte W18
    .byte N02, 0x45
    .byte N02, 0x4D
    .byte W03
    .byte 0x45, 0x40
    .byte N02, 0x4D
    .byte W03
    .byte N44, 0x45, 0x44
    .byte N44, 0x4D
    .byte W48
    .byte PEND
.LBgmWedding_Track6_Pattern3:
    .byte W24
    .byte N15, 0x47, 0x44
    .byte N15, 0x4A
    .byte W18
    .byte N02, 0x47, 0x40
    .byte N02, 0x4D
    .byte W03
    .byte 0x47, 0x3C
    .byte N02, 0x4D
    .byte W03
    .byte N40, 0x48, 0x44
    .byte N40, 0x4F
    .byte W48
    .byte PEND
    .byte PATT
    .word .LBgmWedding_Track6_Pattern2
    .byte PATT
    .word .LBgmWedding_Track6_Pattern1
.LBgmWedding_Track6_Pattern4:
    .byte W24
    .byte N15, 0x45, 0x44
    .byte N15, 0x4D
    .byte W18
    .byte N02, 0x45, 0x40
    .byte N02, 0x4D
    .byte W03
    .byte 0x45, 0x3C
    .byte N02, 0x4D
    .byte W03
    .byte N19, 0x45, 0x44
    .byte N19, 0x48
    .byte W24
    .byte 0x45
    .byte N19, 0x4D
    .byte W24
    .byte PEND
.LBgmWedding_Track6_Pattern5:
    .byte W12
    .byte N17, 0x45, 0x44
    .byte N17, 0x4D
    .byte W24
    .byte N05, 0x46, 0x40
    .byte N05, 0x4C
    .byte W12
    .byte N42, 0x45, 0x44
    .byte N42, 0x4D
    .byte W48
    .byte PEND
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LBgmWedding_Track6_Pattern2
    .byte PATT
    .word .LBgmWedding_Track6_Pattern1
    .byte PATT
    .word .LBgmWedding_Track6_Pattern2
    .byte PATT
    .word .LBgmWedding_Track6_Pattern3
    .byte PATT
    .word .LBgmWedding_Track6_Pattern2
    .byte PATT
    .word .LBgmWedding_Track6_Pattern1
    .byte PATT
    .word .LBgmWedding_Track6_Pattern4
    .byte PATT
    .word .LBgmWedding_Track6_Pattern5
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte GOTO
    .word .LBgmWedding_Track6_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_BgmWedding
gSong_BgmWedding:
    .byte (.LBgmWedding_TracksEnd - .LBgmWedding_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LBgmWedding_Tracks:
    .word .LBgmWedding_Track1
    .word .LBgmWedding_Track2
    .word .LBgmWedding_Track3
    .word .LBgmWedding_Track4
    .word .LBgmWedding_Track5
    .word .LBgmWedding_Track6
.LBgmWedding_TracksEnd:
