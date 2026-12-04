    .section .rodata

    .include "MPlayDef.s"

.LBgmSpring_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x36
    .byte VOICE, 0x1F
    .byte PAN, 0x54
    .byte VOL, 0x37
    .byte N05, 0x24, 0x58
    .byte W72
.LBgmSpring_Track1_Pattern1:
    .byte N05, 0x24, 0x58
    .byte W60
    .byte 0x2B, 0x44
    .byte W12
    .byte PEND
    .byte 0x24, 0x58
    .byte W72
    .byte PATT
    .word .LBgmSpring_Track1_Pattern1
.LBgmSpring_Track1_Loop1:
    .byte N05, 0x24, 0x58
    .byte W72
    .byte PATT
    .word .LBgmSpring_Track1_Pattern1
    .byte N05, 0x24, 0x58
    .byte W72
    .byte PATT
    .word .LBgmSpring_Track1_Pattern1
    .byte N05, 0x24, 0x58
    .byte W72
    .byte PATT
    .word .LBgmSpring_Track1_Pattern1
    .byte N05, 0x24, 0x58
    .byte W72
    .byte N05
    .byte W60
    .byte 0x24, 0x44
    .byte W12
.LBgmSpring_Track1_Pattern2:
    .byte N30, 0x2B, 0x48
    .byte W36
    .byte N10, 0x26
    .byte W12
    .byte N19, 0x2B
    .byte W24
    .byte PEND
.LBgmSpring_Track1_Pattern3:
    .byte N42, 0x2B, 0x48
    .byte W48
    .byte N19, 0x2F
    .byte W24
    .byte PEND
    .byte N30, 0x30
    .byte W36
    .byte N10, 0x2B
    .byte W12
    .byte N19, 0x28
    .byte W24
    .byte N42, 0x24
    .byte W48
    .byte N19, 0x2B
    .byte W24
    .byte PATT
    .word .LBgmSpring_Track1_Pattern2
    .byte PATT
    .word .LBgmSpring_Track1_Pattern3
    .byte N19, 0x30, 0x48
    .byte W24
    .byte 0x28
    .byte W24
    .byte 0x2D
    .byte W24
    .byte 0x26
    .byte W24
    .byte 0x2B
    .byte W24
    .byte 0x2F
    .byte W24
    .byte N05, 0x24, 0x58
    .byte W72
    .byte PATT
    .word .LBgmSpring_Track1_Pattern1
    .byte N05, 0x24, 0x58
    .byte W72
    .byte PATT
    .word .LBgmSpring_Track1_Pattern1
.LBgmSpring_Track1_Pattern4:
    .byte N56, 0x29, 0x48
    .byte W60
    .byte N10, 0x30, 0x40
    .byte W12
    .byte PEND
    .byte N32, 0x29, 0x48
    .byte W36
    .byte N10, 0x30, 0x40
    .byte W12
    .byte N22, 0x29, 0x48
    .byte W24
    .byte N56, 0x28
    .byte W60
    .byte N10, 0x30, 0x40
    .byte W12
    .byte N22, 0x24, 0x48
    .byte W24
    .byte 0x28
    .byte W24
    .byte 0x2B
    .byte W24
    .byte PATT
    .word .LBgmSpring_Track1_Pattern4
    .byte N22, 0x2A, 0x48
    .byte W24
    .byte 0x26
    .byte W24
    .byte 0x2A
    .byte W24
    .byte N56, 0x2B
    .byte W60
    .byte N10, 0x26, 0x40
    .byte W12
    .byte N22, 0x2B, 0x48
    .byte W24
    .byte 0x2F
    .byte W24
    .byte 0x32
    .byte W24
    .byte GOTO
    .word .LBgmSpring_Track1_Loop1
    .byte FINE

.LBgmSpring_Track2:
    .byte KEYSH, 0x00
    .byte W10
    .byte VOICE, 0x01
    .byte W01
    .byte PAN, 0x58
    .byte VOL, 0x3C
    .byte N05, 0x37, 0x50
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x58
    .byte N05, 0x3E
    .byte W24
    .byte 0x37, 0x54
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x50
    .byte N05, 0x3C
    .byte W13
    .byte W11
    .byte 0x37
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x58
    .byte N05, 0x3E
    .byte W24
    .byte 0x37, 0x54
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x50
    .byte N05, 0x40
    .byte W13
.LBgmSpring_Track2_Pattern1:
    .byte W11
    .byte N05, 0x37, 0x50
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x58
    .byte N05, 0x3E
    .byte W24
    .byte 0x37, 0x54
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x50
    .byte N05, 0x3C
    .byte W13
    .byte PEND
    .byte PATT
    .word .LBgmSpring_Track2_Pattern1
.LBgmSpring_Track2_Loop1:
    .byte PATT
    .word .LBgmSpring_Track2_Pattern1
.LBgmSpring_Track2_Pattern2:
    .byte W11
    .byte N05, 0x39, 0x50
    .byte N05, 0x3C
    .byte W12
    .byte 0x39, 0x58
    .byte N05, 0x3C
    .byte W24
    .byte 0x37, 0x54
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x50
    .byte N05, 0x3B
    .byte W13
    .byte PEND
    .byte W11
    .byte 0x37
    .byte N05, 0x3C
    .byte W12
    .byte 0x37, 0x58
    .byte N05, 0x3C
    .byte W24
    .byte 0x37, 0x54
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x50
    .byte N05, 0x3B
    .byte W13
    .byte PATT
    .word .LBgmSpring_Track2_Pattern1
    .byte PATT
    .word .LBgmSpring_Track2_Pattern1
    .byte PATT
    .word .LBgmSpring_Track2_Pattern2
    .byte W11
    .byte N05, 0x37, 0x50
    .byte N05, 0x3C
    .byte W12
    .byte 0x37, 0x58
    .byte N05, 0x3C
    .byte W24
    .byte 0x37, 0x54
    .byte N05, 0x3B
    .byte W12
    .byte 0x37, 0x50
    .byte N05, 0x3E
    .byte W13
    .byte W11
    .byte 0x37
    .byte N05, 0x3C
    .byte W12
    .byte 0x37, 0x58
    .byte N05, 0x3C
    .byte W12
    .byte 0x3C, 0x50
    .byte N05, 0x40
    .byte W12
    .byte 0x37, 0x48
    .byte N05, 0x3C
    .byte W12
    .byte N04, 0x34, 0x44
    .byte N05, 0x37
    .byte W13
.LBgmSpring_Track2_Pattern3:
    .byte W11
    .byte N05, 0x3B, 0x48
    .byte N05, 0x3E
    .byte W12
    .byte 0x3B, 0x54
    .byte N05, 0x3E
    .byte W36
    .byte 0x37, 0x48
    .byte N05, 0x3B
    .byte W13
    .byte PEND
.LBgmSpring_Track2_Pattern4:
    .byte W11
    .byte N05, 0x3B, 0x48
    .byte N05, 0x3E
    .byte W12
    .byte 0x3B, 0x54
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x48
    .byte N05, 0x3B
    .byte W24
    .byte N05
    .byte N05, 0x3E
    .byte W13
    .byte PEND
    .byte W11
    .byte 0x3C
    .byte N05, 0x40
    .byte W12
    .byte 0x3C, 0x54
    .byte N05, 0x40
    .byte W36
    .byte 0x37, 0x48
    .byte N05, 0x3C
    .byte W13
    .byte W11
    .byte N05
    .byte N05, 0x40
    .byte W12
    .byte 0x3C, 0x54
    .byte N05, 0x40
    .byte W12
    .byte 0x37, 0x48
    .byte N05, 0x3C
    .byte W24
    .byte 0x40
    .byte N05, 0x43
    .byte W13
    .byte PATT
    .word .LBgmSpring_Track2_Pattern3
    .byte PATT
    .word .LBgmSpring_Track2_Pattern4
    .byte W11
    .byte N05, 0x3C, 0x54
    .byte N05, 0x40
    .byte W24
    .byte 0x40, 0x48
    .byte N05, 0x43
    .byte W12
    .byte 0x39
    .byte N05, 0x3C
    .byte W12
    .byte N05
    .byte N05, 0x40
    .byte W13
    .byte W11
    .byte 0x39, 0x54
    .byte N05, 0x3E
    .byte W24
    .byte 0x3E, 0x48
    .byte N05, 0x41
    .byte W12
    .byte 0x37
    .byte N05, 0x3B
    .byte W12
    .byte N05
    .byte N05, 0x3E
    .byte W13
.LBgmSpring_Track2_Pattern5:
    .byte W11
    .byte N05, 0x37, 0x54
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x5C
    .byte N05, 0x3E
    .byte W24
    .byte 0x37, 0x58
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x54
    .byte N05, 0x3C
    .byte W13
    .byte PEND
    .byte W11
    .byte 0x37
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x5C
    .byte N05, 0x3E
    .byte W24
    .byte 0x37, 0x58
    .byte N05, 0x3E
    .byte W12
    .byte 0x37, 0x54
    .byte N05, 0x40
    .byte W13
    .byte PATT
    .word .LBgmSpring_Track2_Pattern5
    .byte PATT
    .word .LBgmSpring_Track2_Pattern5
.LBgmSpring_Track2_Pattern6:
    .byte W05
    .byte N05, 0x35, 0x40
    .byte N05, 0x39, 0x50
    .byte W06
    .byte 0x39, 0x40
    .byte N05, 0x3C, 0x50
    .byte W06
    .byte 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte N28, 0x40, 0x40
    .byte N28, 0x45, 0x50
    .byte W30
    .byte N05, 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte 0x39, 0x40
    .byte N05, 0x3C, 0x50
    .byte W06
    .byte 0x35, 0x40
    .byte N05, 0x39, 0x50
    .byte W07
    .byte PEND
    .byte PATT
    .word .LBgmSpring_Track2_Pattern6
    .byte W05
    .byte N05, 0x34, 0x40
    .byte N05, 0x37, 0x50
    .byte W06
    .byte 0x37, 0x40
    .byte N05, 0x3C, 0x50
    .byte W06
    .byte 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte N28, 0x40, 0x40
    .byte N28, 0x43, 0x50
    .byte W30
    .byte N05, 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte 0x37, 0x40
    .byte N05, 0x3C, 0x50
    .byte W06
    .byte 0x34, 0x40
    .byte N05, 0x37, 0x50
    .byte W07
    .byte W05
    .byte 0x37, 0x40
    .byte N05, 0x3C, 0x50
    .byte W06
    .byte 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte 0x40, 0x40
    .byte N05, 0x43, 0x50
    .byte W06
    .byte N28, 0x43, 0x40
    .byte N28, 0x48, 0x50
    .byte W30
    .byte N05, 0x40, 0x40
    .byte N05, 0x43, 0x50
    .byte W06
    .byte 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte 0x37, 0x40
    .byte N05, 0x3C, 0x50
    .byte W07
    .byte PATT
    .word .LBgmSpring_Track2_Pattern6
    .byte W05
    .byte N05, 0x36, 0x40
    .byte N05, 0x39, 0x50
    .byte W06
    .byte 0x39, 0x40
    .byte N05, 0x3C, 0x50
    .byte W06
    .byte 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte N28, 0x40, 0x40
    .byte N28, 0x45, 0x50
    .byte W30
    .byte N05, 0x3C, 0x40
    .byte N05, 0x40, 0x50
    .byte W06
    .byte 0x39, 0x40
    .byte N05, 0x3C, 0x50
    .byte W06
    .byte 0x36, 0x40
    .byte N05, 0x39, 0x50
    .byte W07
    .byte W05
    .byte 0x36, 0x40
    .byte N05, 0x3B, 0x50
    .byte W06
    .byte 0x39, 0x40
    .byte N05, 0x3E, 0x50
    .byte W06
    .byte 0x37, 0x40
    .byte N05, 0x3B, 0x50
    .byte W06
    .byte N28, 0x3E, 0x40
    .byte N28, 0x43, 0x50
    .byte W30
    .byte N05, 0x37, 0x40
    .byte N05, 0x3B, 0x50
    .byte W06
    .byte 0x3B, 0x40
    .byte N05, 0x3E, 0x50
    .byte W06
    .byte 0x36, 0x40
    .byte N05, 0x43, 0x50
    .byte W06
    .byte N07, 0x43, 0x40
    .byte N07, 0x47, 0x50
    .byte W01
    .byte W11
    .byte 0x3E, 0x40
    .byte N07, 0x43, 0x50
    .byte W12
    .byte 0x3B, 0x40
    .byte N07, 0x3E, 0x50
    .byte W12
    .byte 0x3E, 0x40
    .byte N07, 0x43, 0x50
    .byte W12
    .byte 0x3B, 0x40
    .byte N07, 0x3E, 0x50
    .byte W12
    .byte 0x37, 0x40
    .byte N07, 0x3B, 0x50
    .byte W13
    .byte GOTO
    .word .LBgmSpring_Track2_Loop1
    .byte FINE

.LBgmSpring_Track3:
    .byte KEYSH, 0x00
    .byte W72
    .byte W72
    .byte W72
    .byte W20
    .byte VOICE, 0x23
    .byte W01
    .byte PAN, 0x40
    .byte W01
    .byte VOL, 0x42
    .byte W36
    .byte W02
    .byte N05, 0x4C, 0x28
    .byte W06
    .byte 0x4D, 0x30
    .byte W06
.LBgmSpring_Track3_Loop1:
    .byte N04, 0x4F, 0x38
    .byte W12
    .byte N05, 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte N28, 0x48, 0x34
    .byte W36
    .byte N07, 0x4F, 0x3C
    .byte W12
    .byte N21, 0x4D, 0x38
    .byte W24
    .byte 0x4C
    .byte W24
    .byte 0x4A
    .byte W24
    .byte N14, 0x4C, 0x40
    .byte W18
    .byte N04, 0x48, 0x3C
    .byte W06
    .byte N56, 0x43, 0x30
    .byte W48
    .byte W60
    .byte N05, 0x4C
    .byte W06
    .byte 0x4D, 0x38
    .byte W06
    .byte N04, 0x4F, 0x34
    .byte W12
    .byte N05, 0x48, 0x38
    .byte W06
    .byte 0x47, 0x2C
    .byte W06
    .byte N28, 0x48, 0x40
    .byte W36
    .byte N07, 0x4F, 0x3C
    .byte W12
    .byte N21, 0x51, 0x40
    .byte W24
    .byte 0x4F
    .byte W24
    .byte 0x4D
    .byte W24
    .byte N14, 0x4F
    .byte W18
    .byte N04, 0x4C, 0x38
    .byte W06
    .byte N68, 0x4C, 0x40
    .byte W48
    .byte W36
    .byte N09, 0x4C, 0x3C
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x48
    .byte W12
.LBgmSpring_Track3_Pattern1:
    .byte N05, 0x47, 0x38
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x4A, 0x40
    .byte W12
    .byte N04, 0x43, 0x3C
    .byte W12
    .byte N19, 0x43, 0x40
    .byte W24
    .byte PEND
    .byte N32, 0x4F
    .byte W36
    .byte N11, 0x4A, 0x3C
    .byte W12
    .byte 0x4C
    .byte W12
    .byte 0x4D, 0x38
    .byte W12
    .byte N30, 0x4D, 0x40
    .byte W36
    .byte N09, 0x4C, 0x38
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x48
    .byte W12
    .byte 0x51, 0x2C
    .byte W12
    .byte 0x4F, 0x3C
    .byte W12
    .byte 0x4D
    .byte W12
    .byte 0x4C
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x48, 0x38
    .byte W12
    .byte PATT
    .word .LBgmSpring_Track3_Pattern1
    .byte N32, 0x4F, 0x38
    .byte W36
    .byte N11, 0x4D, 0x34
    .byte W12
    .byte 0x4C
    .byte W12
    .byte 0x4D, 0x38
    .byte W12
    .byte N09, 0x4F
    .byte W12
    .byte N06, 0x54, 0x3C
    .byte W12
    .byte 0x54, 0x44
    .byte W12
    .byte N09, 0x4F, 0x3C
    .byte W12
    .byte 0x4C
    .byte W12
    .byte 0x4D, 0x38
    .byte W12
    .byte 0x4F, 0x40
    .byte W12
    .byte 0x4D, 0x3C
    .byte W12
    .byte 0x4C
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x48
    .byte W12
    .byte 0x47, 0x38
    .byte W12
    .byte N68, 0x48, 0x34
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
    .byte W60
    .byte N05, 0x4C, 0x30
    .byte W06
    .byte 0x4D
    .byte W06
    .byte GOTO
    .word .LBgmSpring_Track3_Loop1
    .byte FINE

.LBgmSpring_Track4:
    .byte KEYSH, 0x00
    .byte W72
    .byte W72
    .byte W72
    .byte W24
    .byte W01
    .byte VOICE, 0x25
    .byte W01
    .byte PAN, 0x19
    .byte W01
    .byte VOL, 0x3C
    .byte W36
    .byte W02
    .byte N05, 0x58, 0x58
    .byte W06
    .byte N01, 0x59
    .byte W01
.LBgmSpring_Track4_Loop1:
    .byte W05
    .byte N04, 0x5B, 0x6C
    .byte W12
    .byte N05, 0x54, 0x60
    .byte W06
    .byte 0x53
    .byte W06
    .byte N30, 0x54, 0x6C
    .byte W36
    .byte N07, 0x5B
    .byte W07
    .byte W05
    .byte N21, 0x59
    .byte W24
    .byte 0x58
    .byte W24
    .byte 0x56
    .byte W19
    .byte W05
    .byte N14, 0x58
    .byte W18
    .byte N04, 0x54, 0x64
    .byte W06
    .byte N56, 0x4F
    .byte W42
    .byte W01
    .byte W64
    .byte W01
    .byte N05, 0x58, 0x58
    .byte W06
    .byte 0x59
    .byte W01
    .byte W05
    .byte N04, 0x5B, 0x6C
    .byte W12
    .byte N05, 0x54, 0x60
    .byte W06
    .byte 0x53
    .byte W06
    .byte N28, 0x54, 0x6C
    .byte W36
    .byte N07, 0x5B, 0x64
    .byte W07
    .byte W05
    .byte N21, 0x5D, 0x6C
    .byte W24
    .byte 0x5B
    .byte W24
    .byte 0x59
    .byte W19
    .byte W05
    .byte N14, 0x5B
    .byte W18
    .byte N04, 0x58, 0x60
    .byte W06
    .byte N68, 0x58, 0x6C
    .byte W42
    .byte W01
    .byte W40
    .byte W01
    .byte N09, 0x58, 0x64
    .byte W12
    .byte 0x56
    .byte W12
    .byte 0x54
    .byte W07
.LBgmSpring_Track4_Pattern1:
    .byte W05
    .byte N05, 0x53, 0x60
    .byte W06
    .byte 0x54
    .byte W06
    .byte 0x53
    .byte W06
    .byte 0x54
    .byte W06
    .byte 0x56, 0x6C
    .byte W12
    .byte N04, 0x4F, 0x64
    .byte W12
    .byte N19, 0x4F, 0x6C
    .byte W19
    .byte PEND
    .byte W05
    .byte N32, 0x5B
    .byte W36
    .byte N11, 0x56, 0x64
    .byte W12
    .byte 0x58
    .byte W12
    .byte 0x59, 0x60
    .byte W07
    .byte W05
    .byte N30, 0x59, 0x6C
    .byte W36
    .byte N09, 0x58, 0x64
    .byte W12
    .byte 0x56
    .byte W12
    .byte 0x54, 0x60
    .byte W07
    .byte W05
    .byte 0x5D, 0x6C
    .byte W12
    .byte 0x5B, 0x64
    .byte W12
    .byte 0x59
    .byte W12
    .byte 0x58
    .byte W12
    .byte 0x56
    .byte W12
    .byte 0x54, 0x60
    .byte W07
    .byte PATT
    .word .LBgmSpring_Track4_Pattern1
    .byte W05
    .byte N32, 0x5B, 0x6C
    .byte W36
    .byte N11, 0x59, 0x64
    .byte W12
    .byte 0x58
    .byte W12
    .byte 0x59, 0x60
    .byte W07
    .byte W05
    .byte N09, 0x5B, 0x6C
    .byte W12
    .byte N06, 0x60, 0x60
    .byte W12
    .byte 0x60, 0x6C
    .byte W12
    .byte N09, 0x5B, 0x64
    .byte W12
    .byte 0x58
    .byte W12
    .byte 0x59, 0x60
    .byte W07
    .byte W05
    .byte 0x5B, 0x6C
    .byte W12
    .byte 0x59, 0x64
    .byte W12
    .byte 0x58
    .byte W12
    .byte 0x56
    .byte W12
    .byte 0x54
    .byte W12
    .byte 0x53, 0x60
    .byte W07
    .byte W05
    .byte N68, 0x54, 0x6C
    .byte W66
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
    .byte W64
    .byte W01
    .byte N05, 0x58, 0x5C
    .byte W06
    .byte N01, 0x59
    .byte W01
    .byte GOTO
    .word .LBgmSpring_Track4_Loop1
    .byte FINE

.LBgmSpring_Track5:
    .byte KEYSH, 0x00
    .byte VOICE, 0x00
    .byte PAN, 0x32
    .byte VOL, 0x3F
    .byte BEND, 0x40
    .byte TIE, 0x43, 0x50
    .byte W68
    .byte W03
    .byte N68, 0x48, 0x48
    .byte W01
    .byte W68
    .byte W03
    .byte N48, 0x4A
    .byte W01
    .byte W44
    .byte W03
    .byte N23, 0x4F
    .byte W24
    .byte N68, 0x4C
    .byte W01
    .byte W24
    .byte VOL, 0x2C
    .byte W08
    .byte 0x2B
    .byte W11
    .byte 0x27
    .byte W07
    .byte 0x26
    .byte W07
    .byte 0x24
    .byte W03
    .byte 0x21
    .byte W01
    .byte 0x20
    .byte W03
    .byte 0x1D
    .byte W01
    .byte 0x1C
    .byte W01
    .byte 0x1B
    .byte W01
    .byte 0x19
    .byte W01
    .byte 0x18
    .byte W02
    .byte EOT, 0x43
    .byte W02
.LBgmSpring_Track5_Loop1:
    .byte VOL, 0x21
    .byte N68, 0x40, 0x44
    .byte N68, 0x43
    .byte W01
    .byte VOL, 0x21
    .byte W01
    .byte 0x23
    .byte W01
    .byte 0x23
    .byte W08
    .byte 0x26
    .byte W12
    .byte 0x29
    .byte W11
    .byte 0x2C
    .byte W36
    .byte W01
    .byte N56, 0x41
    .byte N56, 0x45
    .byte W01
    .byte W56
    .byte W03
    .byte N11, 0x43
    .byte N11, 0x47
    .byte W12
    .byte N56, 0x40
    .byte N56, 0x43
    .byte W01
    .byte W56
    .byte W03
    .byte N11, 0x3E
    .byte N11, 0x41
    .byte W12
    .byte N23, 0x3C
    .byte N23, 0x40
    .byte W01
    .byte W23
    .byte 0x3E
    .byte N23, 0x41
    .byte W24
    .byte N21, 0x40
    .byte N24, 0x43
    .byte W24
    .byte N68, 0x40
    .byte N68, 0x43
    .byte W01
    .byte W68
    .byte W03
    .byte N56, 0x41
    .byte N56, 0x45
    .byte W01
    .byte W56
    .byte W03
    .byte N11, 0x43
    .byte N11, 0x47
    .byte W12
    .byte N44, 0x40
    .byte N44, 0x43
    .byte W01
    .byte W44
    .byte W03
    .byte N21
    .byte N24, 0x48
    .byte W24
    .byte N22, 0x40
    .byte N22, 0x48
    .byte W01
    .byte W23
    .byte 0x3E
    .byte N22, 0x47
    .byte W24
    .byte 0x3C
    .byte N22, 0x45
    .byte W24
    .byte N32, 0x3B
    .byte N36, 0x43
    .byte W01
    .byte W32
    .byte W03
    .byte N11, 0x3C
    .byte N11, 0x45
    .byte W12
    .byte N22, 0x3E
    .byte N24, 0x47
    .byte W24
    .byte N44
    .byte N44, 0x4A
    .byte W01
    .byte W44
    .byte W03
    .byte N21, 0x43
    .byte N24, 0x47
    .byte W24
    .byte N32, 0x40
    .byte N36, 0x48
    .byte W01
    .byte W32
    .byte W03
    .byte N10, 0x41
    .byte N12, 0x4A
    .byte W12
    .byte N22, 0x43
    .byte N24, 0x4C
    .byte W24
    .byte N44, 0x43
    .byte N48, 0x4C
    .byte W01
    .byte W44
    .byte W03
    .byte N21, 0x40
    .byte N24, 0x48
    .byte W24
    .byte N32, 0x3B
    .byte N32, 0x43
    .byte W01
    .byte W32
    .byte W03
    .byte N11, 0x3C
    .byte N11, 0x45
    .byte W12
    .byte N19, 0x3E
    .byte N22, 0x47
    .byte W24
    .byte N42
    .byte N44, 0x4A
    .byte W01
    .byte W44
    .byte W03
    .byte N21, 0x43
    .byte N24, 0x47
    .byte W24
    .byte N22, 0x43
    .byte N22, 0x48
    .byte W01
    .byte W23
    .byte 0x40
    .byte N22, 0x43
    .byte W24
    .byte 0x45
    .byte N22, 0x48
    .byte W24
    .byte 0x41
    .byte N22, 0x45
    .byte W01
    .byte W23
    .byte 0x40
    .byte N22, 0x43
    .byte W24
    .byte 0x3E
    .byte N22, 0x41
    .byte W24
    .byte N68, 0x40, 0x50
    .byte TIE, 0x43
    .byte W01
    .byte W68
    .byte W03
    .byte N68, 0x48
    .byte W01
    .byte W68
    .byte W03
    .byte N44, 0x4A
    .byte W01
    .byte W44
    .byte W03
    .byte N23, 0x4F
    .byte W24
    .byte N68, 0x4C
    .byte W01
    .byte W03
    .byte VOL, 0x2C
    .byte W02
    .byte 0x2C
    .byte W01
    .byte 0x2B
    .byte W07
    .byte 0x2A
    .byte W01
    .byte 0x2A
    .byte W05
    .byte 0x29
    .byte W02
    .byte 0x29
    .byte W05
    .byte 0x28
    .byte W01
    .byte 0x28
    .byte W04
    .byte 0x27
    .byte W01
    .byte 0x27
    .byte W04
    .byte 0x26
    .byte W01
    .byte 0x26
    .byte W03
    .byte 0x25
    .byte W01
    .byte 0x24
    .byte W02
    .byte 0x24
    .byte W01
    .byte 0x23
    .byte W02
    .byte 0x23
    .byte W01
    .byte 0x22
    .byte W02
    .byte 0x22
    .byte W01
    .byte 0x21
    .byte W02
    .byte 0x21
    .byte W01
    .byte 0x20
    .byte W01
    .byte 0x1F
    .byte W01
    .byte 0x1F
    .byte W01
    .byte 0x1E
    .byte W01
    .byte 0x1E
    .byte W02
    .byte 0x1D
    .byte W01
    .byte 0x1C
    .byte W01
    .byte 0x1C
    .byte W01
    .byte 0x1B
    .byte W02
    .byte 0x19
    .byte W01
    .byte 0x18
    .byte W02
    .byte 0x17
    .byte W01
    .byte 0x16
    .byte W01
    .byte EOT, 0x43
    .byte W01
    .byte VOL, 0x3A
    .byte W01
    .byte N05, 0x41, 0x48
    .byte N05, 0x45
    .byte W01
    .byte W05
    .byte 0x43
    .byte N05, 0x47
    .byte W06
    .byte 0x41
    .byte N05, 0x45
    .byte W06
    .byte 0x43
    .byte N05, 0x47
    .byte W06
    .byte 0x41
    .byte N06, 0x45
    .byte W12
    .byte N05, 0x43
    .byte N06, 0x47
    .byte W12
    .byte N05, 0x41
    .byte N06, 0x45
    .byte W12
    .byte N05
    .byte N06, 0x48
    .byte W12
    .byte N22
    .byte N22, 0x4C
    .byte W01
    .byte W23
    .byte 0x47
    .byte N22, 0x4A
    .byte W24
    .byte 0x45
    .byte N22, 0x48
    .byte W24
    .byte N05, 0x40
    .byte N05, 0x43
    .byte W01
    .byte W05
    .byte 0x41
    .byte N05, 0x45
    .byte W06
    .byte 0x40
    .byte N05, 0x43
    .byte W06
    .byte 0x41
    .byte N05, 0x45
    .byte W06
    .byte 0x40
    .byte N06, 0x43
    .byte W12
    .byte N05
    .byte N06, 0x48
    .byte W12
    .byte N05, 0x47
    .byte N06, 0x4A
    .byte W12
    .byte N05, 0x43
    .byte N06, 0x48
    .byte W12
    .byte N22, 0x4C
    .byte N22, 0x4F
    .byte W01
    .byte W23
    .byte 0x4A
    .byte N22, 0x4D
    .byte W24
    .byte 0x48
    .byte N22, 0x4C
    .byte W24
    .byte N05, 0x41
    .byte N05, 0x45
    .byte W01
    .byte W05
    .byte 0x43
    .byte N05, 0x47
    .byte W06
    .byte 0x41
    .byte N05, 0x45
    .byte W06
    .byte 0x43
    .byte N05, 0x47
    .byte W06
    .byte 0x45
    .byte N06, 0x48
    .byte W12
    .byte N05, 0x43
    .byte N06, 0x47
    .byte W12
    .byte N05, 0x41
    .byte N06, 0x45
    .byte W12
    .byte N05, 0x43
    .byte N06, 0x47
    .byte W12
    .byte N22, 0x42
    .byte N22, 0x48
    .byte W01
    .byte W23
    .byte 0x42
    .byte N22, 0x4A
    .byte W24
    .byte N21, 0x42
    .byte N22, 0x4C
    .byte W24
    .byte N32, 0x43
    .byte N32, 0x4C
    .byte W01
    .byte W32
    .byte W03
    .byte N11, 0x41
    .byte N11, 0x4A
    .byte W12
    .byte 0x40
    .byte N11, 0x48
    .byte W12
    .byte 0x41
    .byte N11, 0x4A
    .byte W12
    .byte N23, 0x3B
    .byte N68, 0x43
    .byte W01
    .byte W05
    .byte VOL, 0x3C
    .byte W01
    .byte 0x3C
    .byte W04
    .byte 0x3B
    .byte W01
    .byte 0x3A
    .byte W04
    .byte 0x3A
    .byte W01
    .byte 0x39
    .byte W05
    .byte 0x38
    .byte W02
    .byte N23, 0x3C
    .byte W01
    .byte VOL, 0x38
    .byte W01
    .byte 0x37
    .byte W02
    .byte 0x37
    .byte W01
    .byte 0x36
    .byte W03
    .byte 0x36
    .byte W01
    .byte 0x35
    .byte W03
    .byte 0x34
    .byte W03
    .byte 0x33
    .byte W02
    .byte 0x32
    .byte W01
    .byte 0x32
    .byte W02
    .byte 0x31
    .byte W01
    .byte 0x30
    .byte W01
    .byte 0x2F
    .byte W02
    .byte 0x2E
    .byte N22, 0x3E
    .byte W02
    .byte VOL, 0x2D
    .byte W01
    .byte 0x2C
    .byte W02
    .byte 0x2C
    .byte W01
    .byte 0x2A
    .byte W01
    .byte 0x2A
    .byte W01
    .byte 0x28
    .byte W01
    .byte 0x28
    .byte W01
    .byte 0x27
    .byte W01
    .byte 0x26
    .byte W01
    .byte 0x25
    .byte W01
    .byte 0x24
    .byte W01
    .byte 0x22
    .byte W01
    .byte 0x21
    .byte W01
    .byte 0x20
    .byte W01
    .byte 0x1E
    .byte W01
    .byte 0x1D
    .byte W01
    .byte 0x1C
    .byte W01
    .byte 0x19
    .byte W05
    .byte GOTO
    .word .LBgmSpring_Track5_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_BgmSpring
gSong_BgmSpring:
    .byte (.LBgmSpring_TracksEnd - .LBgmSpring_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LBgmSpring_Tracks:
    .word .LBgmSpring_Track1
    .word .LBgmSpring_Track2
    .word .LBgmSpring_Track3
    .word .LBgmSpring_Track4
    .word .LBgmSpring_Track5
.LBgmSpring_TracksEnd:
