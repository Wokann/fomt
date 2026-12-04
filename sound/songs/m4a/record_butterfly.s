    .section .rodata

    .include "MPlayDef.s"

.LRecordButterfly_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x64
    .byte VOICE, 0x2C
    .byte W01
    .byte VOL, 0x4A
    .byte W02
.LRecordButterfly_Track1_Loop1:
    .byte TEMPO, 0x40
    .byte N24, 0x30, 0x64
    .byte W24
    .byte 0x30, 0x1C
    .byte W24
    .byte 0x30, 0x64
    .byte W24
    .byte N12, 0x30, 0x1C
    .byte W12
    .byte 0x32, 0x64
    .byte W12
.LRecordButterfly_Track1_Pattern1:
    .byte N24, 0x32, 0x1C
    .byte W24
    .byte N36, 0x32, 0x64
    .byte W36
    .byte N06
    .byte W06
    .byte N18, 0x32, 0x1C
    .byte W18
    .byte N12, 0x32, 0x64
    .byte W12
    .byte PEND
.LRecordButterfly_Track1_Pattern2:
    .byte N24, 0x34, 0x64
    .byte W24
    .byte 0x34, 0x1C
    .byte W24
    .byte 0x34, 0x64
    .byte W24
    .byte N12, 0x34, 0x1C
    .byte W12
    .byte 0x32, 0x64
    .byte W12
    .byte PEND
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern1
.LRecordButterfly_Track1_Pattern3:
    .byte N24, 0x30, 0x64
    .byte W24
    .byte 0x30, 0x1C
    .byte W24
    .byte 0x30, 0x64
    .byte W24
    .byte N12, 0x30, 0x1C
    .byte W12
    .byte 0x32, 0x64
    .byte W12
    .byte PEND
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern2
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern3
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern2
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern3
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern1
    .byte N24, 0x34, 0x64
    .byte W24
    .byte 0x34, 0x1C
    .byte W24
    .byte 0x34, 0x64
    .byte W24
    .byte N12, 0x34, 0x1C
    .byte W12
    .byte 0x37, 0x64
    .byte W12
    .byte 0x37, 0x1C
    .byte W12
    .byte 0x37, 0x64
    .byte W12
    .byte N36
    .byte W36
    .byte N06
    .byte W06
    .byte N18, 0x37, 0x1C
    .byte W18
    .byte N12, 0x2B, 0x64
    .byte W12
.LRecordButterfly_Track1_Pattern4:
    .byte N24, 0x32, 0x64
    .byte W24
    .byte N12, 0x32, 0x1C
    .byte W12
    .byte N30, 0x32, 0x64
    .byte W30
    .byte N06, 0x32, 0x1C
    .byte W06
    .byte 0x32, 0x64
    .byte W06
    .byte 0x32, 0x1C
    .byte W06
    .byte N36, 0x34, 0x64
    .byte W12
    .byte PEND
    .byte W24
    .byte N12, 0x34, 0x1C
    .byte W12
    .byte N24, 0x34, 0x64
    .byte W24
    .byte N12, 0x34, 0x1C
    .byte W12
    .byte N24, 0x34, 0x64
    .byte W24
    .byte 0x35
    .byte W24
    .byte N12, 0x35, 0x1C
    .byte W12
    .byte N24, 0x35, 0x64
    .byte W24
    .byte N12, 0x35, 0x1C
    .byte W12
    .byte N06, 0x35, 0x64
    .byte W06
    .byte 0x35, 0x1C
    .byte W06
    .byte N36, 0x34, 0x64
    .byte W12
    .byte W24
    .byte N12, 0x34, 0x1C
    .byte W12
    .byte N24, 0x34, 0x64
    .byte W24
    .byte N12, 0x34, 0x1C
    .byte W12
    .byte 0x37, 0x64
    .byte W12
    .byte 0x37, 0x1C
    .byte W12
    .byte PATT
    .word .LRecordButterfly_Track1_Pattern4
    .byte W24
    .byte N12, 0x34, 0x1C
    .byte W12
    .byte N30, 0x34, 0x64
    .byte W30
    .byte N06, 0x34, 0x1C
    .byte W06
    .byte 0x34, 0x64
    .byte W06
    .byte 0x34, 0x1C
    .byte W06
    .byte N24, 0x35, 0x64
    .byte W12
    .byte W12
    .byte N12
    .byte W12
    .byte 0x35, 0x1C
    .byte W12
    .byte 0x35, 0x64
    .byte W12
    .byte 0x35, 0x1C
    .byte W12
    .byte 0x35, 0x64
    .byte W12
    .byte 0x35, 0x1C
    .byte W12
    .byte N06, 0x35, 0x64
    .byte W12
    .byte N12, 0x37
    .byte W12
    .byte 0x37, 0x1C
    .byte W12
    .byte N68, 0x37, 0x64
    .byte W72
    .byte GOTO
    .word .LRecordButterfly_Track1_Loop1
    .byte FINE

.LRecordButterfly_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x1A
    .byte W01
    .byte VOL, 0x5F
    .byte W02
.LRecordButterfly_Track2_Loop1:
    .byte TIE, 0x43, 0x7F
    .byte W96
    .byte W12
    .byte EOT
    .byte W12
    .byte N03
    .byte W03
    .byte 0x45
    .byte W03
    .byte 0x43
    .byte W03
    .byte 0x45, 0x7C
    .byte W03
    .byte 0x43, 0x78
    .byte W03
    .byte 0x45, 0x70
    .byte W03
    .byte 0x43, 0x6C
    .byte W03
    .byte 0x45
    .byte W03
    .byte 0x43
    .byte W03
    .byte 0x45
    .byte W03
    .byte 0x43
    .byte W03
    .byte 0x45
    .byte W03
    .byte 0x43
    .byte W03
    .byte 0x45
    .byte W03
    .byte 0x43, 0x70
    .byte W03
    .byte 0x45, 0x74
    .byte W03
    .byte 0x43, 0x78
    .byte W03
    .byte 0x45, 0x7F
    .byte W03
    .byte 0x43
    .byte W03
    .byte 0x45
    .byte W03
    .byte 0x43
    .byte W03
    .byte 0x45, 0x7C
    .byte W03
    .byte 0x43, 0x78
    .byte W03
    .byte 0x45, 0x74
    .byte W03
    .byte N96, 0x43, 0x70
    .byte W96
    .byte W12
    .byte N06, 0x43, 0x7F
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x48
    .byte W12
    .byte 0x47
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x47
    .byte W12
    .byte N96, 0x43
    .byte W96
    .byte W12
    .byte N06
    .byte W12
    .byte 0x4F, 0x7C
    .byte W12
    .byte 0x43, 0x7F
    .byte W12
    .byte 0x4F
    .byte W12
    .byte 0x43
    .byte W12
    .byte N12, 0x4C, 0x78
    .byte W12
    .byte 0x4D
    .byte W12
    .byte N84, 0x4F, 0x7F
    .byte W84
    .byte N06, 0x5B, 0x64
    .byte W12
    .byte W12
    .byte 0x4F, 0x70
    .byte W12
    .byte N72, 0x43, 0x7F
    .byte W72
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W84
    .byte N05, 0x51, 0x70
    .byte N05, 0x54, 0x78
    .byte W12
    .byte W12
    .byte 0x45, 0x70
    .byte N05, 0x48, 0x74
    .byte W12
    .byte N32, 0x45, 0x6C
    .byte N32, 0x48, 0x70
    .byte W48
    .byte N05, 0x48, 0x64
    .byte W06
    .byte 0x4D, 0x68
    .byte W06
    .byte 0x51, 0x54
    .byte W06
    .byte 0x54
    .byte W06
    .byte N06, 0x58
    .byte W06
    .byte 0x58, 0x3C
    .byte W06
    .byte 0x54, 0x54
    .byte W06
    .byte 0x53, 0x50
    .byte W06
    .byte N03
    .byte W03
    .byte 0x54, 0x54
    .byte W03
    .byte 0x53, 0x4C
    .byte W03
    .byte N24, 0x54
    .byte W36
    .byte W03
    .byte N05, 0x48, 0x60
    .byte W06
    .byte 0x4D
    .byte W06
    .byte 0x51, 0x54
    .byte W06
    .byte 0x54
    .byte W06
    .byte N06, 0x56
    .byte W06
    .byte 0x56, 0x3C
    .byte W06
    .byte 0x53, 0x54
    .byte W06
    .byte 0x52, 0x50
    .byte W06
    .byte N03, 0x53
    .byte W03
    .byte 0x54, 0x54
    .byte W03
    .byte N30, 0x53, 0x4C
    .byte W42
    .byte N05, 0x47, 0x60
    .byte W06
    .byte 0x4A, 0x64
    .byte W06
    .byte 0x4F, 0x54
    .byte W06
    .byte 0x53
    .byte W06
    .byte W12
    .byte N06, 0x50
    .byte W06
    .byte 0x4F, 0x50
    .byte W06
    .byte 0x50, 0x4C
    .byte W06
    .byte 0x50, 0x3C
    .byte W30
    .byte 0x59, 0x50
    .byte W06
    .byte 0x58, 0x4C
    .byte W06
    .byte 0x59, 0x48
    .byte W06
    .byte 0x59, 0x38
    .byte W06
    .byte 0x50, 0x48
    .byte W06
    .byte 0x50, 0x38
    .byte W06
    .byte 0x4F, 0x4C
    .byte W06
    .byte 0x4F, 0x3C
    .byte W06
    .byte 0x4C, 0x64
    .byte W06
    .byte 0x4B, 0x60
    .byte W06
    .byte 0x4C
    .byte W06
    .byte 0x4C, 0x50
    .byte W06
    .byte 0x4D, 0x60
    .byte W06
    .byte 0x4D, 0x50
    .byte W06
    .byte N03, 0x4F
    .byte W03
    .byte 0x51, 0x54
    .byte W03
    .byte N18, 0x4F, 0x4C
    .byte W18
    .byte N05, 0x48, 0x60
    .byte W06
    .byte 0x4D
    .byte W06
    .byte 0x51, 0x54
    .byte W06
    .byte 0x54
    .byte W06
    .byte N06, 0x58
    .byte W06
    .byte 0x58, 0x3C
    .byte W06
    .byte 0x54, 0x54
    .byte W06
    .byte 0x58, 0x50
    .byte W06
    .byte N03, 0x5B, 0x48
    .byte W03
    .byte 0x5D, 0x4C
    .byte W03
    .byte N42, 0x5B, 0x48
    .byte W42
    .byte N05, 0x54, 0x4C
    .byte W06
    .byte 0x58, 0x50
    .byte W06
    .byte 0x5B, 0x54
    .byte W06
    .byte 0x58, 0x50
    .byte W06
    .byte N06, 0x56, 0x54
    .byte W06
    .byte 0x56, 0x3C
    .byte W06
    .byte 0x53, 0x54
    .byte W06
    .byte 0x56, 0x50
    .byte W06
    .byte N03, 0x5B, 0x48
    .byte W03
    .byte 0x5D, 0x4C
    .byte W03
    .byte N42, 0x5B, 0x48
    .byte W42
    .byte N05, 0x53, 0x50
    .byte W06
    .byte 0x56
    .byte W06
    .byte 0x5B, 0x54
    .byte W06
    .byte 0x56, 0x50
    .byte W06
    .byte N11, 0x54, 0x54
    .byte W12
    .byte N05, 0x54, 0x4C
    .byte W24
    .byte N06, 0x56, 0x54
    .byte W24
    .byte N05, 0x54
    .byte W24
    .byte N05
    .byte W06
    .byte 0x56, 0x50
    .byte W06
    .byte N06, 0x53, 0x54
    .byte W24
    .byte N36, 0x4F, 0x4C
    .byte W48
    .byte N05, 0x5F
    .byte W06
    .byte 0x5B
    .byte W06
    .byte 0x56
    .byte W06
    .byte 0x4F, 0x44
    .byte W06
    .byte GOTO
    .word .LRecordButterfly_Track2_Loop1
    .byte FINE

.LRecordButterfly_Track3:
    .byte KEYSH, 0x00
    .byte VOICE, 0x3E
    .byte W01
    .byte VOL, 0x34
    .byte W02
.LRecordButterfly_Track3_Loop1:
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W36
    .byte N05, 0x5B, 0x68
    .byte W06
    .byte 0x5A, 0x5C
    .byte W06
    .byte N06, 0x5B, 0x68
    .byte W12
    .byte N05, 0x4F, 0x5C
    .byte W36
    .byte W36
    .byte 0x5B, 0x68
    .byte W06
    .byte 0x5D, 0x5C
    .byte W06
    .byte N06, 0x5B, 0x68
    .byte W12
    .byte N05, 0x4F, 0x5C
    .byte W36
    .byte N09, 0x50, 0x6C
    .byte W36
    .byte N05, 0x54
    .byte W06
    .byte 0x53, 0x60
    .byte W06
    .byte N06, 0x54, 0x6C
    .byte W48
    .byte W96
    .byte W36
    .byte N05
    .byte W06
    .byte 0x56, 0x64
    .byte W06
    .byte N06, 0x58, 0x6C
    .byte W12
    .byte N05, 0x5D, 0x64
    .byte W36
    .byte W36
    .byte 0x53, 0x6C
    .byte W06
    .byte 0x54, 0x64
    .byte W06
    .byte N06, 0x56, 0x6C
    .byte W12
    .byte N05, 0x5B, 0x64
    .byte W36
    .byte N11, 0x50, 0x70
    .byte W12
    .byte N05, 0x50, 0x68
    .byte W24
    .byte N06, 0x52, 0x70
    .byte W24
    .byte N05, 0x50
    .byte W24
    .byte N05
    .byte W06
    .byte 0x52, 0x6C
    .byte W06
    .byte N06, 0x4F, 0x70
    .byte W24
    .byte N36, 0x4B, 0x68
    .byte W48
    .byte N05, 0x5B
    .byte W06
    .byte 0x56
    .byte W06
    .byte 0x53
    .byte W06
    .byte 0x4A, 0x60
    .byte W06
    .byte GOTO
    .word .LRecordButterfly_Track3_Loop1
    .byte FINE

.LRecordButterfly_Track4:
    .byte KEYSH, 0x00
    .byte VOICE, 0x01
    .byte W01
    .byte VOL, 0x52
    .byte W02
.LRecordButterfly_Track4_Loop1:
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
.LRecordButterfly_Track4_Pattern1:
    .byte W12
    .byte N10, 0x37, 0x6C
    .byte W12
    .byte 0x39, 0x78
    .byte W12
    .byte 0x3B, 0x68
    .byte W12
    .byte 0x3C, 0x7C
    .byte W12
    .byte 0x3E, 0x78
    .byte W12
    .byte 0x40, 0x7F
    .byte W12
    .byte 0x41
    .byte W12
    .byte PEND
    .byte N12, 0x43
    .byte W12
    .byte N06, 0x40, 0x50
    .byte W24
    .byte N60, 0x37, 0x7C
    .byte W60
    .byte PATT
    .word .LRecordButterfly_Track4_Pattern1
    .byte N12, 0x41, 0x7F
    .byte W12
    .byte N06, 0x40, 0x70
    .byte W24
    .byte N10, 0x3E, 0x7C
    .byte W24
    .byte 0x3C, 0x78
    .byte W24
    .byte 0x3B, 0x6C
    .byte W12
    .byte N12, 0x3B, 0x7F
    .byte W12
    .byte N06, 0x3C, 0x54
    .byte W12
    .byte N12, 0x37, 0x7F
    .byte W12
    .byte N06, 0x39, 0x78
    .byte W12
    .byte N10, 0x3B, 0x7F
    .byte W12
    .byte 0x3C, 0x78
    .byte W12
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x40, 0x7C
    .byte W06
    .byte N10, 0x41, 0x6C
    .byte W12
    .byte N12, 0x43, 0x7F
    .byte W12
    .byte N06, 0x40, 0x54
    .byte W24
    .byte N60, 0x37, 0x78
    .byte W60
    .byte W12
    .byte N06, 0x37, 0x68
    .byte W12
    .byte N12, 0x43, 0x78
    .byte W12
    .byte N06, 0x37, 0x60
    .byte W12
    .byte N12, 0x43, 0x70
    .byte W12
    .byte N06, 0x37, 0x60
    .byte W12
    .byte N12, 0x40, 0x78
    .byte W12
    .byte 0x41, 0x6C
    .byte W12
    .byte 0x43, 0x64
    .byte W12
    .byte 0x45, 0x5C
    .byte W24
    .byte N22, 0x47, 0x64
    .byte W24
    .byte 0x48, 0x70
    .byte W24
    .byte TIE, 0x45, 0x78
    .byte W12
    .byte W92
    .byte W02
    .byte EOT
    .byte W02
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte GOTO
    .word .LRecordButterfly_Track4_Loop1
    .byte FINE

.LRecordButterfly_Track5:
    .byte KEYSH, 0x00
    .byte VOICE, 0x2E
    .byte W01
    .byte VOL, 0x4A
    .byte W02
.LRecordButterfly_Track5_Block1:
    .byte N03, 0x54, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x54, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte PEND
.LRecordButterfly_Track5_Pattern1:
    .byte N03, 0x54, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x54, 0x1C
    .byte W06
    .byte 0x57, 0x18
    .byte W06
    .byte 0x54, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x54, 0x10
    .byte W12
    .byte PEND
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte PATT
    .word .LRecordButterfly_Track5_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte PATT
    .word .LRecordButterfly_Track5_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte PATT
    .word .LRecordButterfly_Track5_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte PATT
    .word .LRecordButterfly_Track5_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte PATT
    .word .LRecordButterfly_Track5_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte PATT
    .word .LRecordButterfly_Track5_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte N03, 0x54, 0x1C
    .byte W12
    .byte N01, 0x55, 0x14
    .byte W03
    .byte N01
    .byte W03
    .byte N01
    .byte W03
    .byte 0x55, 0x18
    .byte W03
    .byte N03, 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x55, 0x1C
    .byte W06
    .byte 0x55, 0x14
    .byte W06
    .byte 0x55, 0x10
    .byte W06
    .byte 0x54
    .byte W06
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte PATT
    .word .LRecordButterfly_Track5_Pattern1
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte N03, 0x54, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x54, 0x1C
    .byte W06
    .byte 0x57, 0x18
    .byte W06
    .byte 0x54, 0x10
    .byte W12
    .byte N01, 0x57, 0x20
    .byte W03
    .byte N01
    .byte W03
    .byte N03, 0x57, 0x1C
    .byte W06
    .byte N03
    .byte W06
    .byte N03
    .byte W06
    .byte PATT
    .word .LRecordButterfly_Track5_Block1
    .byte N03, 0x54, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x54, 0x1C
    .byte W06
    .byte 0x57, 0x18
    .byte W06
    .byte 0x54, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W24
    .byte 0x55, 0x1C
    .byte W24
    .byte N03
    .byte W24
    .byte N03
    .byte W12
    .byte N03
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x57, 0x1C
    .byte W12
    .byte 0x55, 0x10
    .byte W12
    .byte 0x55, 0x1C
    .byte W06
    .byte 0x57, 0x18
    .byte W06
    .byte 0x55, 0x10
    .byte W12
    .byte N01, 0x57, 0x20
    .byte W03
    .byte N01
    .byte W03
    .byte N03, 0x57, 0x1C
    .byte W06
    .byte N03
    .byte W06
    .byte N02
    .byte W06
    .byte GOTO
    .word .LRecordButterfly_Track5_Block1
    .byte FINE

    .align 2, 0
    .global gSong_RecordButterfly
gSong_RecordButterfly:
    .byte (.LRecordButterfly_TracksEnd - .LRecordButterfly_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordButterfly_Tracks:
    .word .LRecordButterfly_Track1
    .word .LRecordButterfly_Track2
    .word .LRecordButterfly_Track3
    .word .LRecordButterfly_Track4
    .word .LRecordButterfly_Track5
.LRecordButterfly_TracksEnd:
