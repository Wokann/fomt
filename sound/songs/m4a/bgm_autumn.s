    .section .rodata

    .include "MPlayDef.s"

.LBgmAutumn_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x50
    .byte VOICE, 0x2E
    .byte VOL, 0x4B
    .byte N05, 0x52, 0x1C
    .byte W11
    .byte 0x52, 0x18
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x18
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x18
    .byte W01
.LBgmAutumn_Track1_Pattern1:
    .byte W11
    .byte N05, 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W01
    .byte PEND
.LBgmAutumn_Track1_Pattern2:
    .byte W11
    .byte N05, 0x52, 0x18
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x18
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x18
    .byte W01
    .byte PEND
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte W11
    .byte N05, 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W01
.LBgmAutumn_Track1_Loop1:
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track1_Pattern2
    .byte W11
    .byte N05, 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x10
    .byte W12
    .byte 0x52, 0x1C
    .byte W12
    .byte 0x52, 0x10
    .byte W13
    .byte GOTO
    .word .LBgmAutumn_Track1_Loop1
    .byte FINE

.LBgmAutumn_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x0B
    .byte PAN, 0x46
    .byte VOL, 0x50
    .byte N10, 0x21, 0x7F
    .byte W12
    .byte N22, 0x28
    .byte W24
    .byte 0x2D
    .byte W24
    .byte N10, 0x28
    .byte W12
.LBgmAutumn_Track2_Pattern1:
    .byte N22, 0x21, 0x7F
    .byte W24
    .byte 0x28
    .byte W24
    .byte 0x2C
    .byte W24
    .byte PEND
.LBgmAutumn_Track2_Pattern2:
    .byte N10, 0x21, 0x7F
    .byte W12
    .byte N22, 0x28
    .byte W24
    .byte 0x2D
    .byte W24
    .byte N10, 0x28
    .byte W12
    .byte PEND
.LBgmAutumn_Track2_Pattern3:
    .byte N22, 0x21, 0x7F
    .byte W24
    .byte 0x26
    .byte W24
    .byte 0x2D
    .byte W24
    .byte PEND
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
.LBgmAutumn_Track2_Loop1:
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern3
    .byte N10, 0x26, 0x7F
    .byte W12
    .byte N22, 0x2D
    .byte W24
    .byte 0x32
    .byte W24
    .byte N10, 0x2D
    .byte W12
.LBgmAutumn_Track2_Pattern4:
    .byte N22, 0x28, 0x7F
    .byte W24
    .byte 0x2F
    .byte W24
    .byte 0x34
    .byte W24
    .byte PEND
    .byte N10, 0x25
    .byte W12
    .byte N22, 0x2C
    .byte W24
    .byte 0x31
    .byte W24
    .byte N10, 0x2C
    .byte W12
    .byte N22, 0x2A
    .byte W24
    .byte 0x31
    .byte W24
    .byte 0x2A
    .byte W24
    .byte N10, 0x23
    .byte W12
    .byte N22, 0x2A
    .byte W24
    .byte 0x2F
    .byte W24
    .byte N10, 0x2A
    .byte W12
    .byte N22, 0x23
    .byte W24
    .byte 0x2A
    .byte W24
    .byte 0x2F
    .byte W24
    .byte N10, 0x28
    .byte W12
    .byte N22, 0x2D
    .byte W24
    .byte 0x34
    .byte W24
    .byte N10, 0x2D
    .byte W12
    .byte PATT
    .word .LBgmAutumn_Track2_Pattern4
    .byte GOTO
    .word .LBgmAutumn_Track2_Loop1
    .byte FINE

.LBgmAutumn_Track3:
    .byte KEYSH, 0x00
    .byte VOICE, 0x0D
    .byte PAN, 0x1E
    .byte VOL, 0x50
    .byte BEND, 0x40
    .byte N05, 0x39, 0x70
    .byte N05, 0x3D
    .byte W12
    .byte N17, 0x39, 0x7C
    .byte N17, 0x3D
    .byte W24
    .byte 0x39
    .byte N17, 0x3D
    .byte W24
    .byte N05, 0x39, 0x64
    .byte N05, 0x3D
    .byte W12
.LBgmAutumn_Track3_Pattern1:
    .byte N10, 0x38, 0x70
    .byte N10, 0x3B
    .byte W24
    .byte 0x38
    .byte N10, 0x3B
    .byte W24
    .byte 0x38
    .byte N10, 0x3B
    .byte W24
    .byte PEND
.LBgmAutumn_Track3_Pattern2:
    .byte N05, 0x39, 0x70
    .byte N05, 0x3D
    .byte W12
    .byte N17, 0x39, 0x7C
    .byte N17, 0x3D
    .byte W24
    .byte 0x39
    .byte N17, 0x3D
    .byte W24
    .byte N05, 0x39, 0x64
    .byte N05, 0x3D
    .byte W12
    .byte PEND
.LBgmAutumn_Track3_Pattern3:
    .byte BEND, 0x3E
    .byte N10, 0x39, 0x70
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte PEND
.LBgmAutumn_Track3_Pattern4:
    .byte BEND, 0x40
    .byte N05, 0x39, 0x70
    .byte N05, 0x3D
    .byte W12
    .byte N17, 0x39, 0x7C
    .byte N17, 0x3D
    .byte W24
    .byte 0x39
    .byte N17, 0x3D
    .byte W24
    .byte N05, 0x39, 0x64
    .byte N05, 0x3D
    .byte W12
    .byte PEND
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
.LBgmAutumn_Track3_Pattern5:
    .byte BEND, 0x3D
    .byte N10, 0x39, 0x70
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte PEND
.LBgmAutumn_Track3_Loop1:
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern4
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern3
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern4
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
.LBgmAutumn_Track3_Pattern6:
    .byte BEND, 0x3C
    .byte N10, 0x39, 0x70
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte PEND
    .byte N05, 0x39
    .byte N05, 0x3D
    .byte W12
    .byte BEND, 0x40
    .byte N17, 0x39, 0x7C
    .byte N17, 0x3D
    .byte W24
    .byte 0x39
    .byte N17, 0x3D
    .byte W24
    .byte N05, 0x39, 0x64
    .byte N05, 0x3D
    .byte W12
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern5
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern4
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern6
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern4
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern5
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern4
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern5
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern4
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern1
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern2
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern5
    .byte PATT
    .word .LBgmAutumn_Track3_Pattern4
    .byte N10, 0x38, 0x74
    .byte N10, 0x3B
    .byte W24
    .byte 0x38
    .byte N10, 0x3B
    .byte W24
    .byte 0x38
    .byte N10, 0x3B
    .byte W24
    .byte N05, 0x39
    .byte N05, 0x3D
    .byte W12
    .byte N17, 0x39, 0x7F
    .byte N17, 0x3D
    .byte W24
    .byte 0x39
    .byte N17, 0x3D
    .byte W24
    .byte N05, 0x39, 0x68
    .byte N05, 0x3D
    .byte W12
    .byte BEND, 0x3D
    .byte N10, 0x39, 0x74
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte 0x39
    .byte N10, 0x3E
    .byte W24
    .byte N05, 0x39
    .byte N05, 0x3E
    .byte W12
    .byte N17, 0x39, 0x7F
    .byte N17, 0x3E
    .byte W24
    .byte 0x39
    .byte N17, 0x3E
    .byte W24
    .byte N05, 0x39, 0x68
    .byte N05, 0x3E
    .byte W12
    .byte N10, 0x38, 0x74
    .byte N10, 0x3E
    .byte W24
    .byte 0x38
    .byte N10, 0x3E
    .byte W24
    .byte 0x38
    .byte N10, 0x3E
    .byte W24
    .byte N05, 0x38
    .byte N05, 0x3B
    .byte W12
    .byte N17, 0x38, 0x7F
    .byte N17, 0x3B
    .byte W24
    .byte 0x38
    .byte N17, 0x3B
    .byte W24
    .byte N05, 0x38, 0x68
    .byte N05, 0x3B
    .byte W12
    .byte N10, 0x3A, 0x74
    .byte N10, 0x3D
    .byte W24
    .byte 0x3A
    .byte N10, 0x3D
    .byte W24
    .byte 0x3A
    .byte N10, 0x3D
    .byte W24
    .byte N05, 0x39
    .byte N05, 0x3E
    .byte W12
    .byte BEND, 0x40
    .byte N17, 0x39, 0x7F
    .byte N17, 0x3E
    .byte W24
    .byte 0x39
    .byte N17, 0x3E
    .byte W24
    .byte N05, 0x39, 0x68
    .byte N05, 0x3E
    .byte W12
    .byte N10, 0x39, 0x74
    .byte N10, 0x3F
    .byte W24
    .byte 0x39
    .byte N10, 0x3F
    .byte W24
    .byte 0x39
    .byte N10, 0x3F
    .byte W24
    .byte N05, 0x3D
    .byte N05, 0x40
    .byte W12
    .byte N17, 0x3D, 0x7F
    .byte N17, 0x40
    .byte W24
    .byte 0x3D
    .byte N17, 0x40
    .byte W24
    .byte N05, 0x3D, 0x68
    .byte N05, 0x40
    .byte W12
    .byte N10, 0x3E, 0x70
    .byte N10, 0x40
    .byte W24
    .byte 0x3E
    .byte N10, 0x40
    .byte W24
    .byte 0x3E
    .byte N10, 0x40
    .byte W24
    .byte GOTO
    .word .LBgmAutumn_Track3_Loop1
    .byte FINE

.LBgmAutumn_Track4:
    .byte KEYSH, 0x00
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
.LBgmAutumn_Track4_Loop1:
    .byte W72
    .byte W72
    .byte W72
    .byte W36
    .byte W03
    .byte VOICE, 0x1F
    .byte W01
    .byte PAN, 0x59
    .byte BEND, 0x40
    .byte W01
    .byte VOL, 0x45
    .byte W30
    .byte W01
.LBgmAutumn_Track4_Pattern1:
    .byte N14, 0x40, 0x38
    .byte W18
    .byte N04, 0x42
    .byte W06
    .byte N17, 0x45
    .byte W24
    .byte 0x40
    .byte W24
    .byte PEND
    .byte N40, 0x47, 0x3C
    .byte W48
    .byte N17, 0x40, 0x38
    .byte W24
    .byte N30, 0x49, 0x28
    .byte W36
    .byte N07, 0x47
    .byte W12
    .byte N17, 0x45
    .byte W24
    .byte N19, 0x47
    .byte W24
    .byte 0x45
    .byte W24
    .byte 0x42
    .byte W24
    .byte N36, 0x40, 0x30
    .byte W36
    .byte 0x3D, 0x28
    .byte W36
    .byte W72
    .byte W72
    .byte W72
    .byte PATT
    .word .LBgmAutumn_Track4_Pattern1
    .byte N40, 0x47, 0x30
    .byte W48
    .byte N17, 0x40, 0x38
    .byte W24
    .byte N30, 0x49
    .byte W36
    .byte N07, 0x47, 0x30
    .byte W12
    .byte N17, 0x45
    .byte W24
    .byte N19, 0x47
    .byte W24
    .byte 0x45
    .byte W24
    .byte 0x42
    .byte W24
    .byte N60, 0x45
    .byte W72
    .byte W72
    .byte W72
    .byte W72
.LBgmAutumn_Track4_Pattern2:
    .byte N14, 0x40, 0x44
    .byte W18
    .byte N04, 0x42
    .byte W06
    .byte N17, 0x45
    .byte W24
    .byte 0x40
    .byte W24
    .byte PEND
    .byte N40, 0x47
    .byte W48
    .byte N17, 0x40
    .byte W24
    .byte N30, 0x49
    .byte W36
    .byte N07, 0x47
    .byte W12
    .byte N17, 0x45
    .byte W24
    .byte N19, 0x47
    .byte W24
    .byte 0x45
    .byte W24
    .byte 0x42, 0x48
    .byte W24
    .byte N36, 0x40
    .byte W36
    .byte 0x3D, 0x40
    .byte W36
    .byte W72
    .byte W72
    .byte W72
    .byte PATT
    .word .LBgmAutumn_Track4_Pattern2
    .byte N40, 0x47, 0x44
    .byte W48
    .byte N17, 0x40, 0x40
    .byte W24
    .byte N30, 0x49
    .byte W36
    .byte N07, 0x47, 0x3C
    .byte W12
    .byte N17, 0x45
    .byte W24
    .byte N19, 0x47
    .byte W24
    .byte 0x45
    .byte W24
    .byte 0x42
    .byte W24
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte GOTO
    .word .LBgmAutumn_Track4_Loop1
    .byte FINE

.LBgmAutumn_Track5:
    .byte KEYSH, 0x00
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W20
    .byte VOICE, 0x2B
    .byte W01
    .byte PAN, 0x14
    .byte W01
    .byte VOL, 0x4B
    .byte BEND, 0x47
    .byte W48
    .byte W02
.LBgmAutumn_Track5_Loop1:
    .byte N08, 0x4C, 0x6C
    .byte W09
    .byte N07, 0x4C, 0x30
    .byte W08
    .byte N03, 0x4E, 0x6C
    .byte W06
    .byte N08, 0x51
    .byte W09
    .byte N06, 0x51, 0x30
    .byte W15
    .byte N08, 0x4C, 0x6C
    .byte W09
    .byte N06, 0x4C, 0x30
    .byte W15
    .byte N09, 0x53, 0x6C
    .byte W01
    .byte W09
    .byte N18, 0x53, 0x30
    .byte W36
    .byte W02
    .byte N08, 0x4C, 0x6C
    .byte W09
    .byte 0x4C, 0x30
    .byte W15
    .byte N09, 0x55, 0x6C
    .byte W01
    .byte W09
    .byte N15, 0x55, 0x30
    .byte W24
    .byte W02
    .byte N05, 0x53, 0x6C
    .byte W09
    .byte N03, 0x53, 0x30
    .byte W04
    .byte N08, 0x51, 0x6C
    .byte W08
    .byte 0x51, 0x30
    .byte W15
    .byte 0x53, 0x6C
    .byte W01
    .byte W08
    .byte 0x53, 0x30
    .byte W15
    .byte 0x51, 0x6C
    .byte W09
    .byte 0x51, 0x30
    .byte W15
    .byte 0x4E, 0x6C
    .byte W09
    .byte 0x4E, 0x30
    .byte W15
    .byte N09, 0x4C, 0x6C
    .byte W01
.LBgmAutumn_Track5_Pattern1:
    .byte W09
    .byte N15, 0x4C, 0x30
    .byte W24
    .byte W02
    .byte N09, 0x49, 0x6C
    .byte W10
    .byte N40, 0x49, 0x30
    .byte W24
    .byte W03
    .byte PEND
    .byte W72
    .byte W72
.LBgmAutumn_Track5_Pattern2:
    .byte W68
    .byte W03
    .byte N08, 0x4C, 0x6C
    .byte W01
    .byte PEND
    .byte W08
    .byte N07, 0x4C, 0x30
    .byte W09
    .byte N03, 0x4E, 0x6C
    .byte W06
    .byte N08, 0x51
    .byte W09
    .byte N06, 0x51, 0x30
    .byte W15
    .byte N08, 0x4C, 0x6C
    .byte W09
    .byte N06, 0x4C, 0x30
    .byte W15
    .byte N09, 0x53, 0x6C
    .byte W01
    .byte W09
    .byte N24, 0x53, 0x30
    .byte W36
    .byte W02
    .byte N07, 0x4C, 0x6C
    .byte W09
    .byte N06, 0x4C, 0x30
    .byte W15
    .byte N09, 0x55, 0x6C
    .byte W01
    .byte W09
    .byte N24, 0x55, 0x30
    .byte W24
    .byte W02
    .byte N06, 0x53, 0x6C
    .byte W09
    .byte N03, 0x53, 0x30
    .byte W03
    .byte N08, 0x51, 0x6C
    .byte W09
    .byte 0x51, 0x30
    .byte W15
    .byte 0x53, 0x6C
    .byte W01
    .byte W08
    .byte 0x53, 0x30
    .byte W15
    .byte 0x51, 0x6C
    .byte W09
    .byte 0x51, 0x30
    .byte W15
    .byte 0x4E, 0x6C
    .byte W09
    .byte 0x4E, 0x30
    .byte W16
    .byte N09, 0x51, 0x6C
    .byte W10
    .byte N48, 0x51, 0x30
    .byte W60
    .byte W02
    .byte W72
    .byte W72
    .byte PATT
    .word .LBgmAutumn_Track5_Pattern2
    .byte W08
    .byte N07, 0x4C, 0x30
    .byte W09
    .byte N03, 0x4E, 0x6C
    .byte W06
    .byte N07, 0x51
    .byte W09
    .byte N06, 0x51, 0x30
    .byte W15
    .byte N07, 0x4C, 0x6C
    .byte W09
    .byte N06, 0x4C, 0x30
    .byte W15
    .byte N13, 0x53, 0x6C
    .byte W01
    .byte W13
    .byte N16, 0x53, 0x30
    .byte W32
    .byte W02
    .byte N08, 0x4C, 0x6C
    .byte W09
    .byte N06, 0x4C, 0x30
    .byte W15
    .byte N11, 0x55, 0x6C
    .byte W01
    .byte W11
    .byte N16, 0x55, 0x30
    .byte W24
    .byte N06, 0x53, 0x6C
    .byte W09
    .byte N03, 0x53, 0x30
    .byte W03
    .byte N09, 0x51, 0x6C
    .byte W10
    .byte N08, 0x51, 0x30
    .byte W14
    .byte 0x53, 0x6C
    .byte W01
    .byte W08
    .byte 0x53, 0x30
    .byte W15
    .byte 0x51, 0x6C
    .byte W09
    .byte 0x51, 0x30
    .byte W15
    .byte N07, 0x4E, 0x6C
    .byte W09
    .byte N08, 0x4E, 0x30
    .byte W15
    .byte N09, 0x4C, 0x6C
    .byte W01
    .byte PATT
    .word .LBgmAutumn_Track5_Pattern1
    .byte W72
    .byte W72
    .byte PATT
    .word .LBgmAutumn_Track5_Pattern2
    .byte W08
    .byte N07, 0x4C, 0x30
    .byte W09
    .byte N02, 0x4E, 0x6C
    .byte W06
    .byte N08, 0x51
    .byte W09
    .byte N06, 0x51, 0x30
    .byte W15
    .byte N08, 0x4C, 0x6C
    .byte W09
    .byte N06, 0x4C, 0x30
    .byte W15
    .byte N09, 0x53, 0x6C
    .byte W01
    .byte W09
    .byte N20, 0x53, 0x30
    .byte W36
    .byte W02
    .byte N08, 0x4C, 0x6C
    .byte W09
    .byte N06, 0x4C, 0x30
    .byte W15
    .byte N09, 0x55, 0x6C
    .byte W01
    .byte W09
    .byte N15, 0x55, 0x30
    .byte W24
    .byte W02
    .byte N06, 0x53, 0x6C
    .byte W09
    .byte N03, 0x53, 0x30
    .byte W03
    .byte N08, 0x51, 0x6C
    .byte W09
    .byte 0x51, 0x30
    .byte W15
    .byte 0x53, 0x6C
    .byte W01
    .byte W08
    .byte 0x53, 0x30
    .byte W15
    .byte 0x51, 0x6C
    .byte W09
    .byte 0x51, 0x30
    .byte W15
    .byte 0x4E, 0x6C
    .byte W09
    .byte 0x4E, 0x30
    .byte W15
    .byte N09, 0x51, 0x6C
    .byte W01
    .byte W09
    .byte N56, 0x51, 0x30
    .byte W60
    .byte W03
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte GOTO
    .word .LBgmAutumn_Track5_Loop1
    .byte FINE

.LBgmAutumn_Track6:
    .byte KEYSH, 0x00
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
.LBgmAutumn_Track6_Loop1:
    .byte W72
    .byte W72
    .byte W72
    .byte W36
    .byte W03
    .byte VOICE, 0x09
    .byte W01
    .byte PAN, 0x59
    .byte BEND, 0x40
    .byte W01
    .byte VOL, 0x3E
    .byte W30
    .byte W01
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte N14, 0x49, 0x74
    .byte W18
    .byte N04, 0x47, 0x68
    .byte W06
    .byte N30, 0x45, 0x74
    .byte W36
    .byte N06, 0x49
    .byte W12
    .byte N19
    .byte W24
    .byte N36, 0x47
    .byte W48
    .byte N14
    .byte W18
    .byte N04, 0x45
    .byte W06
    .byte N30, 0x44
    .byte W36
    .byte N06, 0x47
    .byte W12
    .byte N19
    .byte W24
    .byte N36, 0x46
    .byte W48
    .byte N14, 0x45
    .byte W18
    .byte N04, 0x44
    .byte W06
    .byte N30, 0x42
    .byte W36
    .byte N06, 0x45
    .byte W12
    .byte N19, 0x42
    .byte W24
    .byte 0x44
    .byte W24
    .byte 0x45
    .byte W24
    .byte N32, 0x49
    .byte W36
    .byte N07, 0x47
    .byte W12
    .byte N14, 0x45
    .byte W18
    .byte N04, 0x47
    .byte W06
    .byte N52, 0x40
    .byte W72
    .byte GOTO
    .word .LBgmAutumn_Track6_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_BgmAutumn
gSong_BgmAutumn:
    .byte (.LBgmAutumn_TracksEnd - .LBgmAutumn_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LBgmAutumn_Tracks:
    .word .LBgmAutumn_Track1
    .word .LBgmAutumn_Track2
    .word .LBgmAutumn_Track3
    .word .LBgmAutumn_Track4
    .word .LBgmAutumn_Track5
    .word .LBgmAutumn_Track6
.LBgmAutumn_TracksEnd:
