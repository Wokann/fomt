    .section .rodata

    .include "MPlayDef.s"

.LBgmChildhood_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x23
    .byte VOICE, 0x08
    .byte VOL, 0x64
    .byte PAN, 0x64
    .byte N10, 0x3E, 0x78
    .byte W12
    .byte 0x40
    .byte W11
    .byte W01
.LBgmChildhood_Track1_Block1:
    .byte N10, 0x42, 0x78
    .byte W12
    .byte 0x3E
    .byte W12
    .byte PEND
.LBgmChildhood_Track1_Pattern1:
    .byte N10, 0x42, 0x78
    .byte W12
    .byte 0x43
    .byte W12
    .byte PEND
.LBgmChildhood_Track1_Pattern2:
    .byte N10, 0x45, 0x78
    .byte W12
    .byte 0x42
    .byte W12
    .byte PEND
.LBgmChildhood_Track1_Pattern3:
    .byte N10, 0x3E, 0x78
    .byte W12
    .byte 0x45
    .byte W12
    .byte PEND
.LBgmChildhood_Track1_Pattern4:
    .byte N10, 0x47, 0x64
    .byte W12
    .byte 0x45, 0x78
    .byte W12
    .byte PEND
    .byte 0x43
    .byte W11
    .byte 0x47, 0x64
    .byte W13
    .byte N17, 0x45, 0x78
    .byte W24
.LBgmChildhood_Track1_Pattern5:
    .byte N10, 0x3E, 0x78
    .byte W12
    .byte 0x40
    .byte W12
    .byte PEND
    .byte PATT
    .word .LBgmChildhood_Track1_Block1
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern1
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern2
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern3
    .byte N10, 0x43, 0x78
    .byte W12
    .byte 0x3B, 0x60
    .byte W12
    .byte 0x42, 0x78
    .byte W12
    .byte 0x3B, 0x60
    .byte W12
    .byte N17, 0x40, 0x78
    .byte W24
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern5
    .byte PATT
    .word .LBgmChildhood_Track1_Block1
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern1
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern2
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern3
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern4
    .byte N10, 0x43, 0x78
    .byte W12
    .byte 0x47, 0x64
    .byte W12
    .byte N17, 0x45, 0x78
    .byte W24
    .byte 0x3E
    .byte W24
    .byte 0x43
    .byte W24
    .byte N17
    .byte W24
    .byte N10, 0x42
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x3D
    .byte W12
    .byte N72, 0x3E
    .byte W24
    .byte W24
    .byte W24
    .byte W12
    .byte N05
    .byte W06
    .byte 0x40
    .byte W06
    .byte N10, 0x42, 0x70
    .byte W12
    .byte 0x3E
    .byte W12
.LBgmChildhood_Track1_Pattern6:
    .byte N10, 0x43, 0x70
    .byte W12
    .byte 0x42
    .byte W12
    .byte PEND
    .byte N17
    .byte W24
    .byte N10, 0x40
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x42
    .byte W11
    .byte 0x47, 0x5C
    .byte W01
    .byte W11
    .byte 0x49
    .byte W13
    .byte N24, 0x45, 0x70
    .byte W24
    .byte W12
    .byte N10, 0x43
    .byte W12
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern6
    .byte N10, 0x40, 0x70
    .byte W12
    .byte 0x3E
    .byte W11
    .byte N32, 0x47, 0x5C
    .byte W01
    .byte W24
    .byte W11
    .byte N10, 0x49
    .byte W13
    .byte N68, 0x45, 0x70
    .byte W24
    .byte W24
    .byte W24
    .byte W12
    .byte N10
    .byte W11
    .byte 0x4A, 0x5C
    .byte W01
    .byte W12
    .byte 0x45, 0x70
    .byte W12
    .byte 0x42
    .byte W11
    .byte 0x49, 0x5C
    .byte W12
    .byte 0x47
    .byte W01
    .byte W12
    .byte 0x45, 0x70
    .byte W12
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern6
    .byte N17, 0x43, 0x70
    .byte W24
    .byte 0x42
    .byte W24
    .byte 0x40
    .byte W24
    .byte N10, 0x3E
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x4A, 0x5C
    .byte W12
    .byte 0x45, 0x70
    .byte W12
    .byte 0x42
    .byte W12
    .byte N05, 0x40
    .byte W06
    .byte 0x43
    .byte W06
    .byte 0x47, 0x5C
    .byte W06
    .byte 0x4A
    .byte W06
    .byte N18, 0x40, 0x50
    .byte N05, 0x49, 0x5C
    .byte W06
    .byte 0x47
    .byte W06
    .byte N10, 0x49
    .byte W12
    .byte 0x42, 0x50
    .byte N64, 0x4A, 0x5C
    .byte W12
    .byte N10, 0x45, 0x50
    .byte W12
    .byte N05, 0x47, 0x3C
    .byte W06
    .byte 0x45, 0x50
    .byte W06
    .byte N10, 0x43
    .byte W12
    .byte N17, 0x42, 0x48
    .byte W24
    .byte PATT
    .word .LBgmChildhood_Track1_Pattern5
    .byte GOTO
    .word .LBgmChildhood_Track1_Block1
    .byte FINE

.LBgmChildhood_Track2:
    .byte KEYSH, 0x00
    .byte W02
    .byte VOICE, 0x08
    .byte W01
    .byte PAN, 0x14
    .byte VOL, 0x37
    .byte N10, 0x3E, 0x50
    .byte W12
    .byte N08, 0x40
    .byte W09
.LBgmChildhood_Track2_Block1:
    .byte W03
    .byte N10, 0x42, 0x50
    .byte W12
    .byte 0x3E
    .byte W09
    .byte PEND
.LBgmChildhood_Track2_Pattern1:
    .byte W03
    .byte N10, 0x42, 0x50
    .byte W12
    .byte 0x43
    .byte W09
    .byte PEND
.LBgmChildhood_Track2_Pattern2:
    .byte W03
    .byte N10, 0x45, 0x50
    .byte W12
    .byte 0x42
    .byte W09
    .byte PEND
.LBgmChildhood_Track2_Pattern3:
    .byte W03
    .byte N10, 0x3E, 0x50
    .byte W12
    .byte 0x45
    .byte W09
    .byte PEND
.LBgmChildhood_Track2_Pattern4:
    .byte W03
    .byte N10, 0x47, 0x40
    .byte W12
    .byte 0x45, 0x50
    .byte W09
    .byte PEND
.LBgmChildhood_Track2_Pattern5:
    .byte W03
    .byte N10, 0x43, 0x50
    .byte W12
    .byte 0x47, 0x40
    .byte W09
    .byte PEND
    .byte W03
    .byte N17, 0x45, 0x50
    .byte W21
.LBgmChildhood_Track2_Pattern6:
    .byte W03
    .byte N10, 0x3E, 0x50
    .byte W12
    .byte 0x40
    .byte W09
    .byte PEND
    .byte PATT
    .word .LBgmChildhood_Track2_Block1
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern1
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern2
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern3
    .byte W03
    .byte N10, 0x43, 0x50
    .byte W12
    .byte 0x3B, 0x38
    .byte W09
    .byte W03
    .byte 0x42, 0x50
    .byte W12
    .byte 0x3B, 0x3C
    .byte W09
    .byte W03
    .byte N17, 0x40, 0x50
    .byte W21
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern6
    .byte PATT
    .word .LBgmChildhood_Track2_Block1
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern1
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern2
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern3
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern4
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern5
    .byte W03
    .byte N17, 0x45, 0x50
    .byte W21
    .byte W03
    .byte 0x3E
    .byte W21
    .byte W03
    .byte 0x43
    .byte W21
    .byte W03
    .byte N17
    .byte W21
    .byte W03
    .byte N10, 0x42
    .byte W12
    .byte 0x40
    .byte W09
    .byte W03
    .byte 0x3E
    .byte W12
    .byte 0x3D
    .byte W09
    .byte W03
    .byte N72, 0x3E
    .byte W21
    .byte W24
    .byte W24
    .byte W15
    .byte N05
    .byte W06
    .byte 0x40
    .byte W03
    .byte W03
    .byte N10, 0x42, 0x48
    .byte W12
    .byte 0x3E
    .byte W09
.LBgmChildhood_Track2_Pattern7:
    .byte W03
    .byte N10, 0x43, 0x48
    .byte W12
    .byte 0x42
    .byte W09
    .byte PEND
    .byte W03
    .byte N17
    .byte W21
    .byte W03
    .byte N10, 0x40
    .byte W12
    .byte 0x3D
    .byte W09
    .byte W03
    .byte 0x3E
    .byte W12
    .byte 0x42
    .byte W09
    .byte W03
    .byte 0x47, 0x38
    .byte W12
    .byte 0x49
    .byte W09
    .byte W03
    .byte N24, 0x45, 0x48
    .byte W21
    .byte W15
    .byte N10, 0x43
    .byte W09
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern7
    .byte W03
    .byte N10, 0x40, 0x48
    .byte W12
    .byte 0x3E
    .byte W09
    .byte W03
    .byte N32, 0x47, 0x38
    .byte W21
    .byte W15
    .byte N10, 0x49
    .byte W09
    .byte W03
    .byte N68, 0x45, 0x48
    .byte W21
    .byte W24
    .byte W24
    .byte W15
    .byte N10
    .byte W09
    .byte W03
    .byte 0x4A, 0x38
    .byte W12
    .byte 0x45, 0x48
    .byte W09
    .byte W03
    .byte 0x42
    .byte W12
    .byte 0x49, 0x38
    .byte W09
    .byte W03
    .byte 0x47
    .byte W12
    .byte 0x45, 0x48
    .byte W09
    .byte PATT
    .word .LBgmChildhood_Track2_Pattern7
    .byte W03
    .byte N17, 0x43, 0x48
    .byte W21
    .byte W03
    .byte 0x42
    .byte W21
    .byte W03
    .byte 0x40
    .byte W21
    .byte W03
    .byte N10, 0x3E
    .byte W12
    .byte 0x40
    .byte W09
    .byte W03
    .byte 0x42
    .byte W12
    .byte 0x4A, 0x38
    .byte W09
    .byte W03
    .byte 0x45, 0x48
    .byte W12
    .byte 0x42
    .byte W09
    .byte W03
    .byte N05, 0x40
    .byte W06
    .byte 0x43
    .byte W06
    .byte 0x47, 0x38
    .byte W06
    .byte 0x4A
    .byte W03
    .byte W03
    .byte 0x49
    .byte W06
    .byte 0x47
    .byte W06
    .byte N10, 0x49
    .byte W09
    .byte W03
    .byte N64, 0x4A
    .byte W21
    .byte W24
    .byte W24
    .byte W03
    .byte N10, 0x3E, 0x50
    .byte W12
    .byte N08, 0x40
    .byte W09
    .byte GOTO
    .word .LBgmChildhood_Track2_Block1
    .byte FINE

.LBgmChildhood_Track3:
    .byte KEYSH, 0x00
    .byte W21
    .byte VOICE, 0x08
    .byte PAN, 0x32
    .byte W01
    .byte VOL, 0x50
    .byte W02
.LBgmChildhood_Track3_Block1:
    .byte N10, 0x32, 0x7F
    .byte W12
    .byte 0x36
    .byte W12
    .byte PEND
    .byte N17, 0x39
    .byte W24
.LBgmChildhood_Track3_Pattern1:
    .byte N10, 0x36, 0x7F
    .byte W12
    .byte 0x39
    .byte W12
    .byte PEND
    .byte N17, 0x3E, 0x30
    .byte W24
.LBgmChildhood_Track3_Pattern2:
    .byte N10, 0x37, 0x7F
    .byte W12
    .byte 0x3B
    .byte W12
    .byte PEND
    .byte N17, 0x3E
    .byte W24
    .byte PATT
    .word .LBgmChildhood_Track3_Pattern1
    .byte N17, 0x3E, 0x30
    .byte W24
    .byte PATT
    .word .LBgmChildhood_Track3_Block1
    .byte N17, 0x39, 0x7F
    .byte W24
    .byte N10, 0x2F
    .byte W12
    .byte 0x36
    .byte W12
    .byte N17, 0x3B
    .byte W24
    .byte N10, 0x34
    .byte W12
    .byte 0x37, 0x4C
    .byte W12
    .byte 0x32, 0x7F
    .byte W12
    .byte 0x37, 0x50
    .byte W12
    .byte 0x31, 0x7F
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x2D
    .byte W12
    .byte PATT
    .word .LBgmChildhood_Track3_Block1
    .byte N17, 0x39, 0x7F
    .byte W24
    .byte PATT
    .word .LBgmChildhood_Track3_Pattern1
    .byte N17, 0x3E, 0x30
    .byte W24
    .byte PATT
    .word .LBgmChildhood_Track3_Pattern2
    .byte N17, 0x3E, 0x7F
    .byte W24
    .byte PATT
    .word .LBgmChildhood_Track3_Pattern1
    .byte N12, 0x3E, 0x30
    .byte W12
    .byte N10, 0x32, 0x7F
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x2D
    .byte W12
    .byte 0x31
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32, 0x74
    .byte N10, 0x36, 0x7F
    .byte W12
    .byte 0x2D
    .byte W12
    .byte 0x34, 0x74
    .byte N10, 0x37, 0x7F
    .byte W12
    .byte 0x2D
    .byte W12
    .byte 0x32, 0x74
    .byte N10, 0x36, 0x7F
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39
    .byte W11
    .byte N17, 0x32
    .byte W01
    .byte N15, 0x36, 0x78
    .byte W01
    .byte N14, 0x39, 0x70
    .byte W22
    .byte N17, 0x32, 0x7F
    .byte W01
    .byte N16, 0x37, 0x78
    .byte W01
    .byte N15, 0x3B, 0x70
    .byte W22
    .byte N40, 0x31, 0x7F
    .byte W01
    .byte 0x34, 0x78
    .byte W01
    .byte N36, 0x39, 0x70
    .byte W23
    .byte W24
    .byte N16, 0x2F, 0x7F
    .byte W01
    .byte N15, 0x32, 0x78
    .byte W01
    .byte N14, 0x36, 0x70
    .byte W22
    .byte N16, 0x2F, 0x7F
    .byte W01
    .byte N15, 0x34, 0x78
    .byte W01
    .byte N14, 0x38, 0x70
    .byte W22
    .byte N16, 0x2D, 0x7F
    .byte W01
    .byte N15, 0x31, 0x78
    .byte W01
    .byte N14, 0x34, 0x70
    .byte W22
    .byte N16, 0x37, 0x7F
    .byte W01
    .byte N15, 0x31, 0x78
    .byte W23
    .byte N16, 0x2F, 0x7F
    .byte W01
    .byte N15, 0x32, 0x78
    .byte W23
    .byte N16, 0x36, 0x7F
    .byte W01
    .byte N15, 0x3B, 0x78
    .byte W23
    .byte N17, 0x34, 0x7F
    .byte W01
    .byte N15, 0x38, 0x78
    .byte W23
    .byte N17, 0x38, 0x7F
    .byte W01
    .byte N15, 0x3B, 0x78
    .byte W01
    .byte N14, 0x3E, 0x70
    .byte W22
    .byte N09, 0x3D, 0x7F
    .byte W01
    .byte 0x39, 0x78
    .byte W11
    .byte N10, 0x3E, 0x7F
    .byte W01
    .byte N09, 0x3B, 0x78
    .byte W11
    .byte N10, 0x3D, 0x7F
    .byte W01
    .byte N09, 0x39, 0x78
    .byte W11
    .byte N10, 0x3B, 0x7F
    .byte W01
    .byte N09, 0x37, 0x78
    .byte W11
    .byte N10, 0x39, 0x7F
    .byte W01
    .byte N09, 0x36, 0x78
    .byte W11
    .byte N10, 0x3B, 0x7F
    .byte W01
    .byte N09, 0x37, 0x78
    .byte W11
    .byte N10, 0x39, 0x7F
    .byte W01
    .byte N09, 0x36, 0x78
    .byte W11
    .byte N10, 0x37, 0x7F
    .byte W01
    .byte N09, 0x34, 0x78
    .byte W11
    .byte N22, 0x32, 0x7F
    .byte W01
    .byte N21, 0x36, 0x78
    .byte W23
    .byte W12
    .byte N10, 0x34, 0x7F
    .byte W01
    .byte N08, 0x37, 0x78
    .byte W11
    .byte N22, 0x2F, 0x7F
    .byte W01
    .byte N21, 0x32, 0x78
    .byte W01
    .byte N19, 0x36, 0x70
    .byte W22
    .byte W12
    .byte N05, 0x3B, 0x78
    .byte W06
    .byte 0x3E, 0x70
    .byte W06
    .byte 0x34, 0x7F
    .byte W06
    .byte 0x37, 0x78
    .byte W06
    .byte 0x3B, 0x74
    .byte W06
    .byte 0x40, 0x70
    .byte W06
    .byte 0x32, 0x7F
    .byte W06
    .byte 0x37, 0x78
    .byte W06
    .byte 0x3B, 0x74
    .byte W06
    .byte 0x40, 0x70
    .byte W06
    .byte 0x31, 0x7F
    .byte W06
    .byte 0x34, 0x78
    .byte W06
    .byte 0x39, 0x74
    .byte W06
    .byte 0x3D, 0x70
    .byte W06
    .byte 0x2D, 0x7F
    .byte W06
    .byte 0x31, 0x78
    .byte W06
    .byte 0x34, 0x74
    .byte W06
    .byte 0x39, 0x70
    .byte W06
.LBgmChildhood_Track3_Pattern3:
    .byte N17, 0x32, 0x7F
    .byte W01
    .byte N16, 0x36, 0x78
    .byte W02
    .byte 0x39, 0x70
    .byte W21
    .byte PEND
    .byte N17, 0x2F, 0x7F
    .byte W01
    .byte N16, 0x32, 0x78
    .byte W02
    .byte 0x36, 0x70
    .byte W21
    .byte 0x34, 0x7F
    .byte W01
    .byte 0x37, 0x78
    .byte W23
    .byte N12, 0x2D, 0x7F
    .byte W01
    .byte N16, 0x34, 0x78
    .byte W11
    .byte N12, 0x31, 0x7F
    .byte W12
    .byte PATT
    .word .LBgmChildhood_Track3_Pattern3
    .byte N17, 0x32, 0x7F
    .byte W01
    .byte N16, 0x37, 0x78
    .byte W02
    .byte 0x3B, 0x70
    .byte W21
    .byte PATT
    .word .LBgmChildhood_Track3_Pattern3
    .byte W24
    .byte GOTO
    .word .LBgmChildhood_Track3_Block1
    .byte FINE

    .align 2, 0
    .global gSong_BgmChildhood
gSong_BgmChildhood:
    .byte (.LBgmChildhood_TracksEnd - .LBgmChildhood_Tracks) / 4, 0x00, 0x0A, 0x9E
    .word voicegroup_bgm
.LBgmChildhood_Tracks:
    .word .LBgmChildhood_Track1
    .word .LBgmChildhood_Track2
    .word .LBgmChildhood_Track3
.LBgmChildhood_TracksEnd:
