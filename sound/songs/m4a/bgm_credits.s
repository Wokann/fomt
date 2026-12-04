    .section .rodata

    .include "MPlayDef.s"

.LBgmCredits_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x32
    .byte VOICE, 0x2E
    .byte VOL, 0x46
    .byte N05, 0x51, 0x28
    .byte W07
    .byte 0x51, 0x2C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte 0x51, 0x2C
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte 0x51, 0x28
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W01
.LBgmCredits_Track1_Pattern1:
    .byte W07
    .byte N05, 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W01
    .byte PEND
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte W07
    .byte N05, 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte W01
.LBgmCredits_Track1_Loop1:
    .byte N05, 0x51, 0x24
    .byte W07
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W01
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
.LBgmCredits_Track1_Pattern2:
    .byte W30
    .byte W01
    .byte N05, 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W24
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W01
    .byte PEND
    .byte PATT
    .word .LBgmCredits_Track1_Pattern2
    .byte PATT
    .word .LBgmCredits_Track1_Pattern2
    .byte PATT
    .word .LBgmCredits_Track1_Pattern2
    .byte PATT
    .word .LBgmCredits_Track1_Pattern2
    .byte PATT
    .word .LBgmCredits_Track1_Pattern2
    .byte PATT
    .word .LBgmCredits_Track1_Pattern2
    .byte PATT
    .word .LBgmCredits_Track1_Pattern2
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte PATT
    .word .LBgmCredits_Track1_Pattern1
    .byte W07
    .byte N05, 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W08
    .byte N05
    .byte W08
    .byte 0x51, 0x1C
    .byte W08
    .byte 0x51, 0x24
    .byte W09
    .byte GOTO
    .word .LBgmCredits_Track1_Loop1
    .byte FINE

.LBgmCredits_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x25
    .byte VOL, 0x7F
    .byte PAN, 0x50
    .byte BEND, 0x45
    .byte N07, 0x55, 0x7F
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x4A
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
.LBgmCredits_Track2_Pattern1:
    .byte N07, 0x55, 0x7F
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x56
    .byte W08
    .byte 0x4E
    .byte W08
    .byte 0x56
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x55
    .byte W08
    .byte PEND
.LBgmCredits_Track2_Pattern2:
    .byte N07, 0x55, 0x7F
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x4A
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte PEND
.LBgmCredits_Track2_Pattern3:
    .byte N07, 0x51, 0x7F
    .byte W08
    .byte 0x4A
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x56
    .byte W08
    .byte 0x4E
    .byte W08
    .byte 0x56
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x58
    .byte W08
    .byte 0x50
    .byte W08
    .byte 0x58
    .byte W08
    .byte PEND
.LBgmCredits_Track2_Loop1:
    .byte PATT
    .word .LBgmCredits_Track2_Pattern2
    .byte PATT
    .word .LBgmCredits_Track2_Pattern1
    .byte N07, 0x55, 0x7F
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x4A
    .byte W16
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte PATT
    .word .LBgmCredits_Track2_Pattern3
    .byte PATT
    .word .LBgmCredits_Track2_Pattern2
    .byte PATT
    .word .LBgmCredits_Track2_Pattern1
    .byte N07, 0x51, 0x7F
    .byte W08
    .byte 0x4A
    .byte W16
    .byte 0x56
    .byte W08
    .byte 0x4E
    .byte W08
    .byte 0x56
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x58
    .byte W08
    .byte 0x50
    .byte W08
    .byte 0x58
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x56
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x53
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x4C
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x51
    .byte W08
    .byte 0x55
    .byte W08
    .byte 0x58
    .byte W08
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LBgmCredits_Track2_Pattern2
    .byte PATT
    .word .LBgmCredits_Track2_Pattern1
    .byte PATT
    .word .LBgmCredits_Track2_Pattern2
    .byte PATT
    .word .LBgmCredits_Track2_Pattern3
    .byte GOTO
    .word .LBgmCredits_Track2_Loop1
    .byte FINE

.LBgmCredits_Track3:
    .byte KEYSH, 0x00
    .byte VOICE, 0x22
    .byte VOL, 0x3C
    .byte PAN, 0x50
    .byte BEND, 0x45
    .byte N07, 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
    .byte 0x42, 0x44
    .byte W16
    .byte 0x42, 0x38
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
.LBgmCredits_Track3_Pattern1:
    .byte N07, 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
    .byte 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte PEND
.LBgmCredits_Track3_Pattern2:
    .byte N07, 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
    .byte 0x42, 0x44
    .byte W16
    .byte 0x42, 0x38
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
    .byte PEND
.LBgmCredits_Track3_Pattern3:
    .byte N07, 0x42, 0x44
    .byte W16
    .byte 0x42, 0x38
    .byte W08
    .byte 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
    .byte 0x47, 0x44
    .byte W16
    .byte 0x47, 0x38
    .byte W08
    .byte PEND
.LBgmCredits_Track3_Loop1:
    .byte N07, 0x45, 0x38
    .byte W16
    .byte N07
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
    .byte 0x42, 0x44
    .byte W16
    .byte 0x42, 0x38
    .byte W08
    .byte 0x44, 0x44
    .byte W16
    .byte 0x44, 0x38
    .byte W08
    .byte PATT
    .word .LBgmCredits_Track3_Pattern1
    .byte PATT
    .word .LBgmCredits_Track3_Pattern2
    .byte PATT
    .word .LBgmCredits_Track3_Pattern3
    .byte PATT
    .word .LBgmCredits_Track3_Pattern2
    .byte PATT
    .word .LBgmCredits_Track3_Pattern1
    .byte PATT
    .word .LBgmCredits_Track3_Pattern3
    .byte N07, 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte 0x47, 0x44
    .byte W08
    .byte 0x45
    .byte W08
    .byte 0x44, 0x38
    .byte W08
    .byte 0x45, 0x44
    .byte W16
    .byte 0x45, 0x38
    .byte W08
    .byte 0x45, 0x4C
    .byte W08
    .byte 0x45, 0x44
    .byte W08
    .byte 0x49, 0x38
    .byte W08
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LBgmCredits_Track3_Pattern2
    .byte PATT
    .word .LBgmCredits_Track3_Pattern1
    .byte PATT
    .word .LBgmCredits_Track3_Pattern2
    .byte PATT
    .word .LBgmCredits_Track3_Pattern3
    .byte GOTO
    .word .LBgmCredits_Track3_Loop1
    .byte FINE

.LBgmCredits_Track4:
    .byte KEYSH, 0x00
    .byte W96
    .byte W21
    .byte VOICE, 0x1D
    .byte W01
    .byte PAN, 0x40
    .byte VOL, 0x3C
    .byte W66
    .byte N07, 0x28, 0x74
    .byte W08
.LBgmCredits_Track4_Pattern1:
    .byte N84, 0x2D, 0x7F
    .byte W88
    .byte N07, 0x2D, 0x74
    .byte W08
    .byte PEND
.LBgmCredits_Track4_Pattern2:
    .byte N44, 0x26, 0x7F
    .byte W48
    .byte N22, 0x28
    .byte W24
    .byte N06, 0x2F, 0x74
    .byte W08
    .byte 0x28
    .byte W08
    .byte 0x2F, 0x6C
    .byte W08
    .byte PEND
.LBgmCredits_Track4_Block1:
    .byte N84, 0x2D, 0x7F
    .byte W88
    .byte N07, 0x28, 0x74
    .byte W08
    .byte PEND
    .byte PATT
    .word .LBgmCredits_Track4_Block1
    .byte PATT
    .word .LBgmCredits_Track4_Pattern1
    .byte PATT
    .word .LBgmCredits_Track4_Pattern2
    .byte PATT
    .word .LBgmCredits_Track4_Block1
    .byte PATT
    .word .LBgmCredits_Track4_Block1
    .byte N36, 0x26, 0x7F
    .byte W40
    .byte N07, 0x26, 0x74
    .byte W08
    .byte N30, 0x28, 0x7F
    .byte W32
    .byte N07, 0x2F, 0x74
    .byte W08
    .byte 0x28
    .byte W08
    .byte N36, 0x2D, 0x7F
    .byte W40
    .byte N07, 0x28, 0x74
    .byte W08
    .byte N30, 0x2D, 0x7F
    .byte W32
    .byte N07, 0x28, 0x6C
    .byte W08
    .byte 0x2D
    .byte W08
.LBgmCredits_Track4_Pattern3:
    .byte N68, 0x29, 0x74
    .byte W72
    .byte N14, 0x29, 0x6C
    .byte W16
    .byte N07, 0x29, 0x60
    .byte W08
    .byte PEND
.LBgmCredits_Track4_Pattern4:
    .byte N68, 0x2B, 0x74
    .byte W72
    .byte N07, 0x2B, 0x6C
    .byte W08
    .byte 0x26, 0x64
    .byte W08
    .byte 0x2B, 0x60
    .byte W08
    .byte PEND
    .byte PATT
    .word .LBgmCredits_Track4_Pattern3
    .byte N44, 0x2B, 0x74
    .byte W48
    .byte N07, 0x2B, 0x6C
    .byte W08
    .byte 0x26, 0x64
    .byte W08
    .byte 0x2B, 0x60
    .byte W08
    .byte 0x2F, 0x6C
    .byte W08
    .byte 0x2D, 0x64
    .byte W08
    .byte 0x2B, 0x60
    .byte W08
    .byte PATT
    .word .LBgmCredits_Track4_Pattern3
    .byte PATT
    .word .LBgmCredits_Track4_Pattern4
    .byte N44, 0x2D, 0x74
    .byte W48
    .byte N14, 0x34, 0x6C
    .byte W16
    .byte 0x31, 0x64
    .byte W16
    .byte 0x2D, 0x60
    .byte W16
    .byte N54, 0x28, 0x74
    .byte W56
    .byte N07, 0x2C, 0x6C
    .byte W08
    .byte 0x2F, 0x60
    .byte W08
    .byte 0x34
    .byte W08
    .byte 0x2F, 0x5C
    .byte W08
    .byte 0x28, 0x58
    .byte W08
    .byte PATT
    .word .LBgmCredits_Track4_Block1
    .byte PATT
    .word .LBgmCredits_Track4_Block1
    .byte PATT
    .word .LBgmCredits_Track4_Pattern1
    .byte PATT
    .word .LBgmCredits_Track4_Pattern2
    .byte GOTO
    .word .LBgmCredits_Track4_Block1
    .byte FINE

.LBgmCredits_Track5:
    .byte KEYSH, 0x00
    .byte W96
    .byte W96
    .byte W96
    .byte W21
    .byte VOICE, 0x06
    .byte PAN, 0x5A
    .byte W01
    .byte VOL, 0x78
    .byte W24
    .byte W02
    .byte N04, 0x3B, 0x64
    .byte W04
    .byte 0x40, 0x68
    .byte W04
    .byte 0x44, 0x6C
    .byte W04
    .byte 0x47, 0x70
    .byte W04
    .byte 0x44, 0x74
    .byte W04
    .byte 0x40, 0x70
    .byte W04
    .byte 0x3E, 0x6C
    .byte W04
    .byte 0x44, 0x70
    .byte W04
    .byte 0x47, 0x74
    .byte W04
    .byte 0x4C
    .byte W04
    .byte 0x47
    .byte W04
    .byte N03, 0x44, 0x70
    .byte W04
.LBgmCredits_Track5_Block1:
    .byte N17, 0x3D, 0x68
    .byte W02
    .byte 0x40, 0x6C
    .byte W03
    .byte 0x45, 0x70
    .byte W19
    .byte 0x40, 0x68
    .byte W02
    .byte 0x44, 0x6C
    .byte W03
    .byte 0x47, 0x68
    .byte W19
    .byte 0x42, 0x64
    .byte W02
    .byte 0x45, 0x68
    .byte W03
    .byte 0x4A, 0x6C
    .byte W19
    .byte 0x40, 0x64
    .byte W02
    .byte 0x44, 0x68
    .byte W03
    .byte 0x47, 0x6C
    .byte W19
    .byte PEND
.LBgmCredits_Track5_Pattern1:
    .byte N17, 0x3D, 0x68
    .byte W02
    .byte 0x40, 0x6C
    .byte W03
    .byte 0x45, 0x70
    .byte W19
    .byte 0x40, 0x68
    .byte W02
    .byte 0x44, 0x6C
    .byte W03
    .byte 0x47, 0x68
    .byte W19
    .byte 0x3E, 0x64
    .byte W02
    .byte 0x42, 0x68
    .byte W03
    .byte 0x45, 0x6C
    .byte W19
    .byte 0x3D, 0x64
    .byte W02
    .byte 0x40, 0x68
    .byte W03
    .byte 0x45, 0x6C
    .byte W19
    .byte PEND
    .byte PATT
    .word .LBgmCredits_Track5_Block1
    .byte N17, 0x42, 0x68
    .byte W02
    .byte 0x45, 0x6C
    .byte W03
    .byte 0x4A, 0x70
    .byte W19
    .byte 0x3E, 0x68
    .byte W02
    .byte 0x42, 0x6C
    .byte W03
    .byte 0x45, 0x68
    .byte W19
    .byte N04, 0x3E, 0x64
    .byte W04
    .byte 0x44, 0x68
    .byte W04
    .byte 0x47, 0x6C
    .byte W04
    .byte 0x4A, 0x70
    .byte W04
    .byte 0x47, 0x74
    .byte W04
    .byte 0x44, 0x70
    .byte W04
    .byte 0x40, 0x6C
    .byte W04
    .byte 0x44, 0x70
    .byte W04
    .byte 0x47, 0x74
    .byte W04
    .byte 0x4C
    .byte W04
    .byte 0x47
    .byte W04
    .byte 0x44, 0x70
    .byte W04
    .byte PATT
    .word .LBgmCredits_Track5_Block1
    .byte PATT
    .word .LBgmCredits_Track5_Pattern1
    .byte N17, 0x42, 0x68
    .byte W02
    .byte 0x45, 0x6C
    .byte W03
    .byte 0x4A, 0x70
    .byte W19
    .byte 0x3E, 0x68
    .byte W02
    .byte 0x42, 0x6C
    .byte W03
    .byte 0x45, 0x68
    .byte W19
    .byte 0x44, 0x64
    .byte W02
    .byte 0x47, 0x68
    .byte W03
    .byte 0x4C, 0x6C
    .byte W19
    .byte 0x40, 0x64
    .byte W02
    .byte 0x44, 0x68
    .byte W03
    .byte 0x47, 0x6C
    .byte W19
    .byte 0x40, 0x68
    .byte W02
    .byte 0x45, 0x6C
    .byte W03
    .byte 0x49, 0x70
    .byte W19
    .byte 0x42, 0x68
    .byte W02
    .byte 0x45, 0x6C
    .byte W03
    .byte 0x4A, 0x68
    .byte W19
    .byte N04, 0x3D, 0x64
    .byte W04
    .byte 0x40, 0x68
    .byte W04
    .byte 0x45, 0x6C
    .byte W04
    .byte 0x49, 0x70
    .byte W04
    .byte 0x45, 0x74
    .byte W04
    .byte 0x40, 0x70
    .byte W04
    .byte 0x3D, 0x6C
    .byte W04
    .byte 0x45, 0x70
    .byte W04
    .byte 0x49, 0x74
    .byte W04
    .byte 0x4C
    .byte W04
    .byte 0x49
    .byte W04
    .byte 0x45, 0x70
    .byte W04
.LBgmCredits_Track5_Pattern2:
    .byte N08, 0x41, 0x6C
    .byte W08
    .byte 0x45, 0x64
    .byte W08
    .byte 0x48, 0x5C
    .byte W08
    .byte 0x4D, 0x50
    .byte W08
    .byte 0x48, 0x5C
    .byte W08
    .byte 0x45, 0x64
    .byte W08
    .byte 0x3C, 0x6C
    .byte W08
    .byte 0x41, 0x64
    .byte W08
    .byte 0x45, 0x5C
    .byte W08
    .byte 0x48, 0x50
    .byte W08
    .byte 0x45, 0x5C
    .byte W08
    .byte 0x41, 0x64
    .byte W08
    .byte PEND
.LBgmCredits_Track5_Pattern3:
    .byte N08, 0x43, 0x6C
    .byte W08
    .byte 0x47, 0x64
    .byte W08
    .byte 0x4A, 0x5C
    .byte W08
    .byte 0x4F, 0x50
    .byte W08
    .byte 0x4A, 0x5C
    .byte W08
    .byte 0x47, 0x64
    .byte W08
    .byte 0x3E, 0x6C
    .byte W08
    .byte 0x43, 0x64
    .byte W08
    .byte 0x47, 0x5C
    .byte W08
    .byte 0x4A, 0x50
    .byte W08
    .byte 0x47, 0x5C
    .byte W08
    .byte 0x43, 0x64
    .byte W08
    .byte PEND
    .byte PATT
    .word .LBgmCredits_Track5_Pattern2
    .byte PATT
    .word .LBgmCredits_Track5_Pattern3
    .byte PATT
    .word .LBgmCredits_Track5_Pattern2
    .byte PATT
    .word .LBgmCredits_Track5_Pattern3
    .byte N08, 0x40, 0x6C
    .byte W08
    .byte 0x45, 0x64
    .byte W08
    .byte 0x49, 0x5C
    .byte W08
    .byte 0x4C, 0x50
    .byte W08
    .byte 0x49, 0x5C
    .byte W08
    .byte 0x45, 0x64
    .byte W08
    .byte 0x3D, 0x6C
    .byte W08
    .byte 0x40, 0x64
    .byte W08
    .byte 0x45, 0x5C
    .byte W08
    .byte 0x49, 0x50
    .byte W08
    .byte 0x45, 0x5C
    .byte W08
    .byte 0x40, 0x64
    .byte W08
    .byte 0x3D, 0x6C
    .byte W08
    .byte 0x40, 0x64
    .byte W08
    .byte 0x45, 0x5C
    .byte W08
    .byte 0x49, 0x50
    .byte W08
    .byte 0x4C, 0x5C
    .byte W08
    .byte 0x45, 0x64
    .byte W08
    .byte N04, 0x3B
    .byte W04
    .byte 0x40, 0x68
    .byte W04
    .byte 0x44, 0x6C
    .byte W04
    .byte 0x47, 0x70
    .byte W04
    .byte 0x44, 0x74
    .byte W04
    .byte 0x40, 0x70
    .byte W04
    .byte 0x3E, 0x6C
    .byte W04
    .byte 0x44, 0x70
    .byte W04
    .byte 0x47, 0x74
    .byte W04
    .byte 0x4C
    .byte W04
    .byte 0x47
    .byte W04
    .byte 0x44, 0x70
    .byte W04
    .byte W96
    .byte W96
    .byte W96
    .byte W48
    .byte 0x3B
    .byte W04
    .byte 0x40, 0x74
    .byte W04
    .byte 0x44, 0x78
    .byte W04
    .byte 0x47, 0x7F
    .byte W04
    .byte 0x44
    .byte W04
    .byte 0x40
    .byte W04
    .byte 0x3E, 0x78
    .byte W04
    .byte 0x44, 0x7F
    .byte W04
    .byte 0x47
    .byte W04
    .byte 0x4C
    .byte W04
    .byte 0x47
    .byte W04
    .byte 0x44
    .byte W04
    .byte GOTO
    .word .LBgmCredits_Track5_Block1
    .byte FINE

.LBgmCredits_Track6:
    .byte KEYSH, 0x00
    .byte W96
    .byte W96
    .byte W96
    .byte W08
    .byte VOICE, 0x03
    .byte W01
    .byte PAN, 0x37
    .byte W01
    .byte VOL, 0x64
    .byte BEND, 0x43
    .byte W78
    .byte N06, 0x40, 0x50
    .byte W08
.LBgmCredits_Track6_Block1:
    .byte N36, 0x49, 0x58
    .byte W40
    .byte N03, 0x47, 0x50
    .byte W04
    .byte 0x49
    .byte W04
    .byte N36, 0x4A, 0x58
    .byte W40
    .byte N03, 0x49, 0x50
    .byte W04
    .byte 0x47, 0x4C
    .byte W04
    .byte PEND
.LBgmCredits_Track6_Pattern1:
    .byte N07, 0x49, 0x58
    .byte W16
    .byte N06, 0x45, 0x4C
    .byte W08
    .byte N54, 0x40, 0x54
    .byte W64
    .byte N06, 0x40, 0x50
    .byte W08
    .byte PEND
    .byte N36, 0x49, 0x58
    .byte W40
    .byte N03, 0x47, 0x50
    .byte W04
    .byte 0x49
    .byte W04
    .byte N30, 0x4A, 0x58
    .byte W32
    .byte N07, 0x4C, 0x50
    .byte W08
    .byte N04, 0x4E
    .byte W08
    .byte N44, 0x4E, 0x58
    .byte W48
    .byte N30, 0x4C, 0x54
    .byte W40
    .byte N06, 0x40, 0x50
    .byte W08
    .byte PATT
    .word .LBgmCredits_Track6_Block1
    .byte PATT
    .word .LBgmCredits_Track6_Pattern1
    .byte N07, 0x42, 0x54
    .byte W08
    .byte 0x44, 0x50
    .byte W08
    .byte N15, 0x45, 0x58
    .byte W16
    .byte N07, 0x47, 0x54
    .byte W08
    .byte 0x49, 0x50
    .byte W08
    .byte N15, 0x47, 0x58
    .byte W16
    .byte N07, 0x45, 0x50
    .byte W08
    .byte 0x44
    .byte W08
    .byte 0x45
    .byte W08
    .byte 0x47
    .byte W08
    .byte N80, 0x45, 0x58
    .byte W24
    .byte W02
    .byte VOL, 0x78
    .byte W08
    .byte 0x76
    .byte W05
    .byte 0x74
    .byte W05
    .byte 0x71
    .byte W04
    .byte 0x6F
    .byte W05
    .byte 0x6B
    .byte W02
    .byte 0x69
    .byte W03
    .byte 0x66
    .byte W01
    .byte 0x65
    .byte W02
    .byte 0x61
    .byte W01
    .byte 0x5F
    .byte W02
    .byte 0x5B
    .byte W01
    .byte 0x59
    .byte W02
    .byte 0x53
    .byte W01
    .byte 0x51
    .byte W02
    .byte 0x4B
    .byte W01
    .byte 0x49
    .byte W02
    .byte 0x43
    .byte W02
    .byte 0x3D
    .byte W01
    .byte 0x39
    .byte W02
    .byte 0x33
    .byte W01
    .byte 0x2F
    .byte W02
    .byte 0x27
    .byte W15
    .byte 0x64
    .byte N36, 0x41, 0x50
    .byte N36, 0x45, 0x58
    .byte W40
    .byte N07, 0x40, 0x48
    .byte N07, 0x44, 0x58
    .byte W08
    .byte N22, 0x41, 0x50
    .byte N22, 0x45, 0x58
    .byte W24
    .byte N07, 0x45, 0x50
    .byte N07, 0x48, 0x58
    .byte W08
    .byte 0x43, 0x4C
    .byte N07, 0x47, 0x58
    .byte W08
    .byte 0x41, 0x48
    .byte N07, 0x45, 0x58
    .byte W08
.LBgmCredits_Track6_Pattern2:
    .byte N15, 0x43, 0x50
    .byte N15, 0x47, 0x58
    .byte W16
    .byte N07, 0x45, 0x48
    .byte N07, 0x48, 0x58
    .byte W08
    .byte N36, 0x47, 0x50
    .byte N36, 0x4A, 0x58
    .byte W40
    .byte N07, 0x45, 0x48
    .byte N07, 0x48, 0x58
    .byte W08
    .byte N15, 0x43, 0x50
    .byte N15, 0x47, 0x58
    .byte W16
    .byte N07, 0x47, 0x48
    .byte N07, 0x4A, 0x58
    .byte W08
    .byte PEND
    .byte 0x45, 0x50
    .byte N07, 0x48, 0x58
    .byte W08
    .byte 0x43, 0x4C
    .byte N07, 0x47, 0x58
    .byte W08
    .byte 0x45, 0x50
    .byte N07, 0x48, 0x58
    .byte W08
    .byte N36, 0x41, 0x50
    .byte N36, 0x45, 0x58
    .byte W40
    .byte N07, 0x48, 0x48
    .byte N07, 0x4C, 0x58
    .byte W08
    .byte N15, 0x47, 0x50
    .byte N15, 0x4A, 0x58
    .byte W16
    .byte N07, 0x45, 0x48
    .byte N07, 0x48, 0x58
    .byte W08
    .byte N22, 0x47, 0x4C
    .byte N22, 0x4A, 0x58
    .byte W24
    .byte 0x43, 0x4C
    .byte N22, 0x47, 0x58
    .byte W24
    .byte 0x3E, 0x4C
    .byte N22, 0x43, 0x58
    .byte W24
    .byte 0x43, 0x48
    .byte N22, 0x47, 0x58
    .byte W24
    .byte N36, 0x41, 0x50
    .byte N36, 0x45, 0x58
    .byte W40
    .byte N07, 0x40, 0x48
    .byte N07, 0x44, 0x58
    .byte W08
    .byte N22, 0x41, 0x50
    .byte N22, 0x45, 0x58
    .byte W24
    .byte N07, 0x45, 0x50
    .byte N07, 0x48, 0x58
    .byte W08
    .byte 0x43, 0x4C
    .byte N07, 0x47, 0x58
    .byte W08
    .byte 0x41, 0x48
    .byte N07, 0x45, 0x58
    .byte W08
    .byte PATT
    .word .LBgmCredits_Track6_Pattern2
    .byte N07, 0x45, 0x4C
    .byte N07, 0x49, 0x58
    .byte W08
    .byte 0x47, 0x4C
    .byte N07, 0x4A, 0x58
    .byte W08
    .byte N06, 0x45, 0x50
    .byte N06, 0x49, 0x58
    .byte W08
    .byte N22, 0x40, 0x50
    .byte N22, 0x45, 0x58
    .byte W24
    .byte N30, 0x49, 0x50
    .byte N30, 0x4C, 0x58
    .byte W32
    .byte N07, 0x47, 0x4C
    .byte N07, 0x4A, 0x58
    .byte W08
    .byte N05, 0x45, 0x48
    .byte N05, 0x49, 0x58
    .byte W08
    .byte N30, 0x45, 0x50
    .byte N30, 0x49, 0x58
    .byte W32
    .byte N07, 0x47, 0x4C
    .byte N07, 0x4A, 0x58
    .byte W08
    .byte N06, 0x45, 0x48
    .byte N06, 0x49, 0x58
    .byte W08
    .byte N44, 0x44, 0x50
    .byte N44, 0x47, 0x58
    .byte W11
    .byte VOL, 0x64
    .byte W03
    .byte 0x62
    .byte W03
    .byte 0x5F
    .byte W03
    .byte 0x5D
    .byte W02
    .byte 0x5B
    .byte W02
    .byte 0x58
    .byte W02
    .byte 0x55
    .byte W02
    .byte 0x52
    .byte W02
    .byte 0x4F
    .byte W02
    .byte 0x4B
    .byte W02
    .byte 0x46
    .byte W01
    .byte 0x43
    .byte W02
    .byte 0x3D
    .byte W02
    .byte 0x35
    .byte W02
    .byte 0x2D
    .byte W01
    .byte 0x27
    .byte W02
    .byte 0x1D
    .byte W02
    .byte 0x0F
    .byte W02
    .byte W96
    .byte W96
    .byte W96
    .byte W72
    .byte 0x78
    .byte W16
    .byte N06, 0x40
    .byte W08
    .byte GOTO
    .word .LBgmCredits_Track6_Block1
    .byte FINE

    .align 2, 0
    .global gSong_BgmCredits
gSong_BgmCredits:
    .byte (.LBgmCredits_TracksEnd - .LBgmCredits_Tracks) / 4, 0x00, 0x0A, 0xC1
    .word voicegroup_bgm
.LBgmCredits_Tracks:
    .word .LBgmCredits_Track1
    .word .LBgmCredits_Track2
    .word .LBgmCredits_Track3
    .word .LBgmCredits_Track4
    .word .LBgmCredits_Track5
    .word .LBgmCredits_Track6
.LBgmCredits_TracksEnd:
