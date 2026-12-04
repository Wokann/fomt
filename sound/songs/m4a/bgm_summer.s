    .section .rodata

    .include "MPlayDef.s"

.LBgmSummer_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x3C
    .byte VOICE, 0x2E
    .byte VOL, 0x42
    .byte N02, 0x68, 0x3C
    .byte W05
    .byte 0x68, 0x20
    .byte W12
    .byte N02
    .byte W06
    .byte 0x68, 0x3C
    .byte W12
    .byte 0x68, 0x28
    .byte W06
    .byte 0x68, 0x20
    .byte W06
    .byte 0x68, 0x3C
    .byte W01
.LBgmSummer_Track1_Block1:
    .byte W05
    .byte N02, 0x68, 0x20
    .byte W06
    .byte 0x68, 0x28
    .byte W06
    .byte 0x68, 0x20
    .byte W06
    .byte 0x68, 0x3C
    .byte W06
    .byte 0x68, 0x20
    .byte W06
    .byte 0x68, 0x28
    .byte W06
    .byte 0x68, 0x20
    .byte W06
    .byte 0x68, 0x3C
    .byte W01
    .byte PEND
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte PATT
    .word .LBgmSummer_Track1_Block1
    .byte W05
    .byte N02, 0x68, 0x20
    .byte W06
    .byte 0x68, 0x28
    .byte W06
    .byte 0x68, 0x20
    .byte W06
    .byte 0x68, 0x3C
    .byte W06
    .byte 0x68, 0x20
    .byte W06
    .byte 0x68, 0x28
    .byte W06
    .byte 0x68, 0x20
    .byte W07
    .byte GOTO
    .word .LBgmSummer_Track1_Block1
    .byte FINE

.LBgmSummer_Track2:
    .byte KEYSH, 0x00
    .byte W16
    .byte VOICE, 0x1E
    .byte PAN, 0x40
    .byte BEND, 0x40
    .byte W01
    .byte VOL, 0x3C
    .byte W30
    .byte W01
.LBgmSummer_Track2_Block1:
    .byte N14, 0x2B, 0x58
    .byte W18
    .byte 0x26
    .byte W18
    .byte N06, 0x2B
    .byte W12
    .byte PEND
.LBgmSummer_Track2_Pattern1:
    .byte N14, 0x24, 0x58
    .byte W18
    .byte 0x28
    .byte W18
    .byte N06, 0x2B
    .byte W12
    .byte PEND
.LBgmSummer_Track2_Pattern2:
    .byte N14, 0x26, 0x58
    .byte W18
    .byte 0x2A
    .byte W18
    .byte N06, 0x2D
    .byte W12
    .byte PEND
    .byte PATT
    .word .LBgmSummer_Track2_Block1
    .byte PATT
    .word .LBgmSummer_Track2_Block1
    .byte PATT
    .word .LBgmSummer_Track2_Pattern1
    .byte PATT
    .word .LBgmSummer_Track2_Pattern2
.LBgmSummer_Track2_Pattern3:
    .byte N14, 0x2B, 0x58
    .byte W18
    .byte N09, 0x2F
    .byte W12
    .byte N04, 0x2B
    .byte W06
    .byte N06, 0x26
    .byte W12
    .byte PEND
    .byte PATT
    .word .LBgmSummer_Track2_Block1
    .byte PATT
    .word .LBgmSummer_Track2_Pattern1
    .byte PATT
    .word .LBgmSummer_Track2_Pattern2
    .byte PATT
    .word .LBgmSummer_Track2_Block1
    .byte PATT
    .word .LBgmSummer_Track2_Block1
    .byte PATT
    .word .LBgmSummer_Track2_Pattern1
    .byte PATT
    .word .LBgmSummer_Track2_Pattern2
    .byte PATT
    .word .LBgmSummer_Track2_Pattern3
    .byte PATT
    .word .LBgmSummer_Track2_Pattern1
.LBgmSummer_Track2_Pattern4:
    .byte N14, 0x30, 0x58
    .byte W18
    .byte 0x28
    .byte W18
    .byte N06, 0x2B
    .byte W12
    .byte PEND
    .byte PATT
    .word .LBgmSummer_Track2_Pattern2
.LBgmSummer_Track2_Pattern5:
    .byte N14, 0x32, 0x58
    .byte W18
    .byte 0x2A
    .byte W18
    .byte N06, 0x2D
    .byte W12
    .byte PEND
.LBgmSummer_Track2_Pattern6:
    .byte N14, 0x2B, 0x58
    .byte W18
    .byte 0x2F
    .byte W18
    .byte N06, 0x26
    .byte W12
    .byte PEND
    .byte N14, 0x2B
    .byte W18
    .byte 0x24
    .byte W18
    .byte N06, 0x28
    .byte W12
    .byte PATT
    .word .LBgmSummer_Track2_Pattern6
    .byte PATT
    .word .LBgmSummer_Track2_Pattern3
    .byte PATT
    .word .LBgmSummer_Track2_Pattern1
    .byte PATT
    .word .LBgmSummer_Track2_Pattern4
    .byte PATT
    .word .LBgmSummer_Track2_Pattern2
    .byte PATT
    .word .LBgmSummer_Track2_Pattern5
    .byte PATT
    .word .LBgmSummer_Track2_Pattern6
    .byte N14, 0x2D, 0x58
    .byte W18
    .byte 0x28
    .byte W18
    .byte N06, 0x2D
    .byte W12
    .byte PATT
    .word .LBgmSummer_Track2_Pattern2
    .byte N14, 0x32, 0x58
    .byte W18
    .byte N09, 0x2D
    .byte W12
    .byte N04, 0x2A
    .byte W06
    .byte N06, 0x26
    .byte W12
    .byte GOTO
    .word .LBgmSummer_Track2_Block1
    .byte FINE

.LBgmSummer_Track3:
    .byte KEYSH, 0x00
    .byte W09
    .byte VOICE, 0x04
    .byte W02
    .byte PAN, 0x64
    .byte W01
    .byte VOL, 0x26
    .byte W32
    .byte W03
    .byte BEND, 0x3D
    .byte W01
.LBgmSummer_Track3_Block1:
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W18
    .byte N08, 0x3E, 0x58
    .byte N08, 0x43
    .byte N08, 0x47
    .byte W12
    .byte N02, 0x3E, 0x3C
    .byte N02, 0x43
    .byte N02, 0x47
    .byte W06
    .byte N04, 0x3E, 0x48
    .byte N04, 0x43
    .byte N04, 0x47
    .byte W12
    .byte PEND
.LBgmSummer_Track3_Pattern1:
    .byte W06
    .byte N03, 0x40, 0x4C
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W12
    .byte N08, 0x40, 0x58
    .byte N08, 0x43
    .byte N08, 0x48
    .byte W12
    .byte N02, 0x40, 0x3C
    .byte N02, 0x43
    .byte N02, 0x48
    .byte W06
    .byte N04, 0x40, 0x48
    .byte N04, 0x43
    .byte N04, 0x48
    .byte W12
    .byte PEND
.LBgmSummer_Track3_Pattern2:
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x42
    .byte N03, 0x45
    .byte W18
    .byte N08, 0x3E, 0x58
    .byte N08, 0x42
    .byte N08, 0x45
    .byte W12
    .byte N02, 0x3E, 0x3C
    .byte N02, 0x42
    .byte N02, 0x45
    .byte W06
    .byte N04, 0x3E, 0x48
    .byte N04, 0x42
    .byte N04, 0x45
    .byte W12
    .byte PEND
.LBgmSummer_Track3_Pattern3:
    .byte W06
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W12
    .byte N08, 0x3E, 0x58
    .byte N08, 0x43
    .byte N08, 0x47
    .byte W12
    .byte N02, 0x3E, 0x3C
    .byte N02, 0x43
    .byte N02, 0x47
    .byte W06
    .byte 0x3E, 0x48
    .byte N02, 0x43
    .byte N02, 0x47
    .byte W06
    .byte 0x3E, 0x38
    .byte N02, 0x43
    .byte N02, 0x47
    .byte W06
    .byte PEND
    .byte PATT
    .word .LBgmSummer_Track3_Block1
    .byte PATT
    .word .LBgmSummer_Track3_Pattern1
    .byte PATT
    .word .LBgmSummer_Track3_Pattern2
    .byte PATT
    .word .LBgmSummer_Track3_Pattern3
    .byte PATT
    .word .LBgmSummer_Track3_Block1
    .byte PATT
    .word .LBgmSummer_Track3_Pattern1
    .byte PATT
    .word .LBgmSummer_Track3_Pattern2
    .byte PATT
    .word .LBgmSummer_Track3_Pattern3
    .byte PATT
    .word .LBgmSummer_Track3_Block1
    .byte PATT
    .word .LBgmSummer_Track3_Pattern1
    .byte PATT
    .word .LBgmSummer_Track3_Pattern2
    .byte PATT
    .word .LBgmSummer_Track3_Pattern3
.LBgmSummer_Track3_Pattern4:
    .byte N03, 0x40, 0x4C
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte 0x40, 0x44
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte 0x40, 0x38
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte N10, 0x40, 0x58
    .byte N10, 0x43
    .byte N10, 0x48
    .byte W12
    .byte N03, 0x40, 0x4C
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte 0x40, 0x44
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte 0x40, 0x38
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte PEND
.LBgmSummer_Track3_Pattern5:
    .byte W06
    .byte N03, 0x40, 0x44
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W12
    .byte N10, 0x40, 0x58
    .byte N10, 0x43
    .byte N10, 0x48
    .byte W12
    .byte N03, 0x40, 0x4C
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte 0x40, 0x44
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte 0x40, 0x38
    .byte N03, 0x43
    .byte N03, 0x48
    .byte W06
    .byte PEND
.LBgmSummer_Track3_Pattern6:
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte 0x3E, 0x44
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte 0x3E, 0x38
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte N10, 0x3E, 0x58
    .byte N10, 0x42
    .byte N10, 0x48
    .byte W12
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte 0x3E, 0x44
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte 0x3E, 0x38
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte PEND
.LBgmSummer_Track3_Pattern7:
    .byte W06
    .byte N03, 0x3E, 0x44
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W12
    .byte N10, 0x3E, 0x58
    .byte N10, 0x42
    .byte N10, 0x48
    .byte W12
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte 0x3E, 0x44
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte 0x3E, 0x38
    .byte N03, 0x42
    .byte N03, 0x48
    .byte W06
    .byte PEND
.LBgmSummer_Track3_Pattern8:
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte 0x3E, 0x44
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte 0x3E, 0x38
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte N10, 0x3E, 0x58
    .byte N10, 0x43
    .byte N10, 0x47
    .byte W12
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte 0x3E, 0x44
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte 0x3E, 0x38
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte PEND
    .byte PATT
    .word .LBgmSummer_Track3_Pattern5
    .byte PATT
    .word .LBgmSummer_Track3_Pattern8
    .byte W06
    .byte N03, 0x3E, 0x44
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W12
    .byte N10, 0x3E, 0x58
    .byte N10, 0x43
    .byte N10, 0x47
    .byte W12
    .byte N03, 0x3E, 0x4C
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte 0x3E, 0x44
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte 0x3E, 0x38
    .byte N03, 0x43
    .byte N03, 0x47
    .byte W06
    .byte PATT
    .word .LBgmSummer_Track3_Pattern4
    .byte PATT
    .word .LBgmSummer_Track3_Pattern5
    .byte PATT
    .word .LBgmSummer_Track3_Pattern6
    .byte PATT
    .word .LBgmSummer_Track3_Pattern7
    .byte PATT
    .word .LBgmSummer_Track3_Pattern8
    .byte W06
    .byte N03, 0x40, 0x44
    .byte N03, 0x43
    .byte N03, 0x49
    .byte W12
    .byte N10, 0x40, 0x58
    .byte N10, 0x43
    .byte N10, 0x49
    .byte W12
    .byte N03, 0x40, 0x4C
    .byte N03, 0x43
    .byte N03, 0x49
    .byte W06
    .byte 0x40, 0x44
    .byte N03, 0x43
    .byte N03, 0x49
    .byte W06
    .byte 0x40, 0x38
    .byte N03, 0x43
    .byte N03, 0x49
    .byte W06
    .byte 0x42, 0x4C
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte 0x42, 0x44
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte 0x42, 0x38
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte N10, 0x42, 0x58
    .byte N10, 0x45
    .byte N10, 0x4A
    .byte W12
    .byte N03, 0x42, 0x4C
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte 0x42, 0x44
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte 0x42, 0x38
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte W06
    .byte 0x42, 0x44
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W12
    .byte N10, 0x42, 0x58
    .byte N10, 0x45
    .byte N10, 0x4A
    .byte W12
    .byte N03, 0x42, 0x4C
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte 0x42, 0x44
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte 0x42, 0x38
    .byte N03, 0x45
    .byte N03, 0x4A
    .byte W06
    .byte GOTO
    .word .LBgmSummer_Track3_Block1
    .byte FINE

.LBgmSummer_Track4:
    .byte KEYSH, 0x00
    .byte W21
    .byte VOICE, 0x21
    .byte W01
    .byte PAN, 0x40
    .byte VOL, 0x21
    .byte W24
    .byte W02
.LBgmSummer_Track4_Block1:
    .byte N07, 0x4F, 0x70
    .byte W18
    .byte N17, 0x53, 0x78
    .byte W18
    .byte N06, 0x4F, 0x70
    .byte W12
    .byte PEND
.LBgmSummer_Track4_Pattern1:
    .byte W06
    .byte N17, 0x51, 0x78
    .byte W18
    .byte N05, 0x54, 0x70
    .byte W12
    .byte 0x58
    .byte W12
    .byte PEND
.LBgmSummer_Track4_Pattern2:
    .byte N07, 0x56, 0x70
    .byte W18
    .byte N17, 0x54, 0x78
    .byte W18
    .byte N06, 0x51, 0x70
    .byte W12
    .byte PEND
.LBgmSummer_Track4_Pattern3:
    .byte W06
    .byte N17, 0x53, 0x78
    .byte W18
    .byte N05, 0x4F, 0x70
    .byte W12
    .byte 0x4A
    .byte W12
    .byte PEND
    .byte PATT
    .word .LBgmSummer_Track4_Block1
    .byte PATT
    .word .LBgmSummer_Track4_Pattern1
    .byte PATT
    .word .LBgmSummer_Track4_Pattern2
    .byte N05, 0x4F, 0x78
    .byte W24
    .byte N21, 0x4A, 0x70
    .byte W24
    .byte PATT
    .word .LBgmSummer_Track4_Block1
    .byte PATT
    .word .LBgmSummer_Track4_Pattern1
    .byte PATT
    .word .LBgmSummer_Track4_Pattern2
    .byte PATT
    .word .LBgmSummer_Track4_Pattern3
    .byte PATT
    .word .LBgmSummer_Track4_Block1
    .byte PATT
    .word .LBgmSummer_Track4_Pattern1
    .byte N07, 0x56, 0x70
    .byte W18
    .byte N17, 0x54, 0x78
    .byte W18
    .byte N07, 0x51, 0x70
    .byte W12
    .byte N05, 0x4F, 0x78
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte GOTO
    .word .LBgmSummer_Track4_Block1
    .byte FINE

.LBgmSummer_Track5:
    .byte KEYSH, 0x00
    .byte W48
.LBgmSummer_Track5_Loop1:
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W16
    .byte VOICE, 0x27
    .byte PAN, 0x40
    .byte BEND, 0x40
    .byte W01
    .byte VOL, 0x31
    .byte W30
    .byte W01
    .byte W36
    .byte N03, 0x4F, 0x58
    .byte W04
    .byte 0x51
    .byte W04
    .byte 0x53
    .byte W04
    .byte N40, 0x54, 0x60
    .byte W48
.LBgmSummer_Track5_Pattern1:
    .byte N17, 0x54, 0x60
    .byte W18
    .byte 0x53
    .byte W18
    .byte N11, 0x54
    .byte W12
    .byte PEND
.LBgmSummer_Track5_Pattern2:
    .byte N17, 0x56, 0x60
    .byte W18
    .byte 0x54
    .byte W18
    .byte N11, 0x53
    .byte W12
    .byte PEND
.LBgmSummer_Track5_Pattern3:
    .byte N19, 0x51, 0x60
    .byte W24
    .byte N07
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x54
    .byte W08
    .byte PEND
    .byte N40, 0x56
    .byte W48
    .byte N15, 0x58
    .byte W18
    .byte 0x56
    .byte W18
    .byte N11, 0x54
    .byte W12
    .byte N17, 0x56
    .byte W18
    .byte 0x53
    .byte W18
    .byte N11, 0x5B
    .byte W12
    .byte N19, 0x56
    .byte W24
    .byte N07, 0x4F
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x53
    .byte W08
    .byte N40, 0x54
    .byte W48
    .byte PATT
    .word .LBgmSummer_Track5_Pattern1
    .byte PATT
    .word .LBgmSummer_Track5_Pattern2
    .byte PATT
    .word .LBgmSummer_Track5_Pattern3
    .byte N40, 0x56, 0x60
    .byte W48
    .byte N17, 0x55
    .byte W18
    .byte 0x56
    .byte W18
    .byte N11, 0x58
    .byte W12
    .byte N72, 0x56
    .byte W48
    .byte W48
    .byte GOTO
    .word .LBgmSummer_Track5_Loop1
    .byte FINE

.LBgmSummer_Track6:
    .byte KEYSH, 0x00
    .byte W48
.LBgmSummer_Track6_Loop1:
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W48
    .byte W16
    .byte PAN, 0x14
    .byte BEND, 0x40
    .byte W01
    .byte VOL, 0x16
    .byte W02
    .byte VOICE, 0x24
    .byte W28
    .byte W01
    .byte W36
    .byte W03
    .byte N03, 0x43, 0x30
    .byte W04
    .byte 0x45
    .byte W04
    .byte 0x47
    .byte W01
.LBgmSummer_Track6_Pattern1:
    .byte W03
    .byte N40, 0x48, 0x30
    .byte W44
    .byte W01
    .byte PEND
.LBgmSummer_Track6_Pattern2:
    .byte W03
    .byte N17, 0x48, 0x30
    .byte W18
    .byte 0x47
    .byte W18
    .byte N11, 0x48
    .byte W09
    .byte PEND
.LBgmSummer_Track6_Pattern3:
    .byte W03
    .byte N17, 0x4A, 0x30
    .byte W18
    .byte 0x48
    .byte W18
    .byte N11, 0x47
    .byte W09
    .byte PEND
.LBgmSummer_Track6_Pattern4:
    .byte W03
    .byte N19, 0x45, 0x30
    .byte W24
    .byte N07
    .byte W08
    .byte 0x47
    .byte W08
    .byte 0x48
    .byte W05
    .byte PEND
.LBgmSummer_Track6_Pattern5:
    .byte W03
    .byte N40, 0x4A, 0x30
    .byte W44
    .byte W01
    .byte PEND
    .byte W03
    .byte N15, 0x4C
    .byte W18
    .byte 0x4A
    .byte W18
    .byte N11, 0x48
    .byte W09
    .byte W03
    .byte N17, 0x4A
    .byte W18
    .byte 0x47
    .byte W18
    .byte N11, 0x4F
    .byte W09
    .byte W03
    .byte N19, 0x4A
    .byte W24
    .byte N07, 0x43
    .byte W08
    .byte 0x45
    .byte W08
    .byte 0x47
    .byte W05
    .byte PATT
    .word .LBgmSummer_Track6_Pattern1
    .byte PATT
    .word .LBgmSummer_Track6_Pattern2
    .byte PATT
    .word .LBgmSummer_Track6_Pattern3
    .byte PATT
    .word .LBgmSummer_Track6_Pattern4
    .byte PATT
    .word .LBgmSummer_Track6_Pattern5
    .byte W03
    .byte N17, 0x49, 0x30
    .byte W18
    .byte 0x4A
    .byte W18
    .byte N11, 0x4C
    .byte W09
    .byte W03
    .byte N72, 0x4A
    .byte W44
    .byte W01
    .byte W48
    .byte GOTO
    .word .LBgmSummer_Track6_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_BgmSummer
gSong_BgmSummer:
    .byte (.LBgmSummer_TracksEnd - .LBgmSummer_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LBgmSummer_Tracks:
    .word .LBgmSummer_Track1
    .word .LBgmSummer_Track2
    .word .LBgmSummer_Track3
    .word .LBgmSummer_Track4
    .word .LBgmSummer_Track5
    .word .LBgmSummer_Track6
.LBgmSummer_TracksEnd:
