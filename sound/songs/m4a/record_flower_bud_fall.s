    .section .rodata

    .include "MPlayDef.s"

.LRecordFlowerBudFall_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x96
    .byte VOICE, 0x0B
    .byte PAN, 0x40
    .byte VOL, 0x5E
    .byte W06
.LRecordFlowerBudFall_Track1_Loop1:
    .byte TEMPO, 0x38
    .byte N17, 0x2D, 0x64
    .byte W18
    .byte N06, 0x2D, 0x3C
    .byte W06
    .byte N12, 0x28, 0x64
    .byte W12
    .byte 0x2B
    .byte W12
    .byte N21, 0x2D
    .byte W24
    .byte N12, 0x28
    .byte W12
    .byte 0x2B
    .byte W12
.LRecordFlowerBudFall_Track1_Pattern1:
    .byte N17, 0x2D, 0x64
    .byte W18
    .byte N06, 0x2D, 0x3C
    .byte W06
    .byte N12, 0x28, 0x64
    .byte W12
    .byte 0x2B
    .byte W12
    .byte N21, 0x2D
    .byte W24
    .byte N12, 0x28
    .byte W12
    .byte 0x2B
    .byte W12
    .byte PEND
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern1
.LRecordFlowerBudFall_Track1_Pattern2:
    .byte N24, 0x32, 0x64
    .byte W24
    .byte N12, 0x2D
    .byte W12
    .byte 0x30
    .byte W12
    .byte N08, 0x32
    .byte W12
    .byte N12
    .byte W12
    .byte 0x2D
    .byte W12
    .byte 0x32
    .byte W12
    .byte PEND
.LRecordFlowerBudFall_Track1_Pattern3:
    .byte N24, 0x2D, 0x64
    .byte W24
    .byte N12, 0x28
    .byte W12
    .byte 0x2B
    .byte W12
    .byte N24, 0x2D
    .byte W24
    .byte N12, 0x28
    .byte W12
    .byte 0x2B
    .byte W12
    .byte PEND
    .byte N24, 0x32
    .byte W24
    .byte N12, 0x2D
    .byte W12
    .byte 0x30
    .byte W12
    .byte N08, 0x32
    .byte W12
    .byte N12
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x32
    .byte W12
    .byte N24, 0x2D
    .byte W24
    .byte N12, 0x28
    .byte W12
    .byte 0x2B
    .byte W12
    .byte N08, 0x2D
    .byte W12
    .byte N12
    .byte W12
    .byte 0x28
    .byte W12
    .byte 0x2B
    .byte W12
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern2
    .byte PATT
    .word .LRecordFlowerBudFall_Track1_Pattern3
    .byte N42, 0x2F, 0x64
    .byte W48
    .byte N24, 0x2E
    .byte W24
    .byte 0x2F
    .byte W24
    .byte 0x34
    .byte W24
    .byte 0x28
    .byte W24
    .byte 0x2A
    .byte W24
    .byte 0x2C
    .byte W24
    .byte GOTO
    .word .LRecordFlowerBudFall_Track1_Loop1
    .byte FINE

.LRecordFlowerBudFall_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x1B
    .byte PAN, 0x46
    .byte VOL, 0x4E
    .byte W06
.LRecordFlowerBudFall_Track2_Loop1:
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte N12, 0x51, 0x64
    .byte W12
    .byte N04, 0x58
    .byte W12
    .byte N04
    .byte W12
    .byte N06, 0x54
    .byte W06
    .byte N04, 0x56
    .byte W06
    .byte N12, 0x54
    .byte W12
    .byte N06, 0x56
    .byte W12
    .byte N12, 0x54
    .byte W12
    .byte N04, 0x53
    .byte W12
    .byte N24, 0x51
    .byte W24
    .byte N04, 0x4F
    .byte W12
    .byte N54, 0x51
    .byte W60
    .byte N12
    .byte W12
    .byte N04, 0x58
    .byte W12
    .byte N04
    .byte W12
    .byte N06, 0x54
    .byte W06
    .byte N04, 0x56
    .byte W06
    .byte N12, 0x54
    .byte W12
    .byte N04, 0x56
    .byte W12
    .byte N12, 0x54
    .byte W12
    .byte N04, 0x53
    .byte W12
    .byte 0x51
    .byte W12
    .byte N18, 0x53
    .byte W24
    .byte N42, 0x51
    .byte W60
.LRecordFlowerBudFall_Track2_Pattern1:
    .byte N12, 0x54, 0x64
    .byte W12
    .byte N04, 0x53
    .byte W12
    .byte N12
    .byte W12
    .byte N04, 0x51
    .byte W12
    .byte N12
    .byte W12
    .byte N04, 0x4F
    .byte W12
    .byte N12
    .byte W12
    .byte N04, 0x51
    .byte W12
    .byte PEND
    .byte N12
    .byte W12
    .byte N04, 0x53
    .byte W12
    .byte 0x54
    .byte W12
    .byte N54, 0x58
    .byte W60
    .byte PATT
    .word .LRecordFlowerBudFall_Track2_Pattern1
    .byte N18, 0x51, 0x64
    .byte W24
    .byte N04, 0x4F
    .byte W12
    .byte N42, 0x51
    .byte W60
.LRecordFlowerBudFall_Track2_Pattern2:
    .byte N66, 0x56, 0x64
    .byte W72
    .byte N12, 0x58
    .byte W12
    .byte N04, 0x56
    .byte W12
    .byte PEND
.LRecordFlowerBudFall_Track2_Pattern3:
    .byte N24, 0x5D, 0x64
    .byte W24
    .byte N04, 0x5B
    .byte W12
    .byte N42, 0x5D
    .byte W60
    .byte PEND
    .byte PATT
    .word .LRecordFlowerBudFall_Track2_Pattern2
    .byte PATT
    .word .LRecordFlowerBudFall_Track2_Pattern3
    .byte PATT
    .word .LRecordFlowerBudFall_Track2_Pattern2
    .byte PATT
    .word .LRecordFlowerBudFall_Track2_Pattern3
    .byte W24
    .byte N18, 0x5A, 0x64
    .byte W24
    .byte 0x5C
    .byte W24
    .byte 0x5D
    .byte W24
    .byte N78, 0x5F
    .byte W96
    .byte GOTO
    .word .LRecordFlowerBudFall_Track2_Loop1
    .byte FINE

.LRecordFlowerBudFall_Track3:
    .byte KEYSH, 0x00
    .byte VOICE, 0x3E
    .byte PAN, 0x24
    .byte W06
.LRecordFlowerBudFall_Track3_Loop1:
    .byte VOL, 0x64
    .byte N04, 0x45, 0x64
    .byte W06
    .byte N06, 0x44
    .byte W06
    .byte N04, 0x45
    .byte W12
    .byte 0x47
    .byte W06
    .byte N06, 0x45
    .byte W06
    .byte N04, 0x47
    .byte W12
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x48
    .byte W12
    .byte 0x4A
    .byte W06
    .byte N06, 0x48
    .byte W06
    .byte N04, 0x4A
    .byte W12
    .byte N92, 0x4C
    .byte W96
    .byte N06
    .byte W06
    .byte 0x4A
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x44
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x43
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte N92, 0x45
    .byte W96
    .byte VOL, 0x42
    .byte N05
    .byte W06
    .byte N06, 0x44
    .byte W06
    .byte N05, 0x45
    .byte W12
    .byte N06, 0x47
    .byte W06
    .byte N05, 0x45
    .byte W06
    .byte 0x47
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte N05, 0x47
    .byte W06
    .byte 0x48
    .byte W12
    .byte N06, 0x4A
    .byte W05
    .byte N07, 0x48
    .byte W06
    .byte N05, 0x4A
    .byte W13
    .byte N92, 0x4C
    .byte W96
    .byte N05
    .byte W06
    .byte N04, 0x4A
    .byte W06
    .byte 0x48
    .byte W12
    .byte N06
    .byte W06
    .byte N04, 0x47
    .byte W06
    .byte 0x45
    .byte W12
    .byte N06
    .byte W06
    .byte N04, 0x47
    .byte W06
    .byte 0x45
    .byte W12
    .byte N06
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x43
    .byte W06
    .byte N92, 0x45
    .byte W96
    .byte N06
    .byte W06
    .byte N04, 0x44
    .byte W06
    .byte 0x45
    .byte W12
    .byte N06, 0x47
    .byte W06
    .byte N04, 0x45
    .byte W06
    .byte 0x47
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte N04, 0x47
    .byte W06
    .byte 0x48
    .byte W12
    .byte N06, 0x4A
    .byte W06
    .byte N04, 0x48
    .byte W06
    .byte 0x4A
    .byte W12
    .byte N92, 0x4C
    .byte W96
    .byte W01
    .byte N06
    .byte W05
    .byte 0x4A
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x44
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x43
    .byte W06
    .byte 0x45
    .byte W06
    .byte 0x47
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x47
    .byte W06
    .byte N92, 0x45
    .byte W96
    .byte VOL, 0x46
    .byte N12, 0x32, 0x74
    .byte W12
    .byte N04, 0x39
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W12
    .byte N12, 0x32
    .byte W12
    .byte N04, 0x39
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W12
.LRecordFlowerBudFall_Track3_Pattern1:
    .byte N12, 0x2D, 0x74
    .byte W12
    .byte N04, 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x34
    .byte W12
    .byte N12, 0x2D
    .byte W12
    .byte N04, 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x34
    .byte W12
    .byte PEND
.LRecordFlowerBudFall_Track3_Pattern2:
    .byte N12, 0x32, 0x74
    .byte W12
    .byte N04, 0x39
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W12
    .byte N12, 0x32
    .byte W12
    .byte N04, 0x39
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W12
    .byte PEND
    .byte PATT
    .word .LRecordFlowerBudFall_Track3_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track3_Pattern2
    .byte PATT
    .word .LRecordFlowerBudFall_Track3_Pattern1
    .byte W24
    .byte N18, 0x3B, 0x64
    .byte W24
    .byte 0x3A
    .byte W24
    .byte N24, 0x39
    .byte W24
    .byte N18, 0x34
    .byte W24
    .byte N18
    .byte W24
    .byte 0x36
    .byte W24
    .byte N03, 0x38, 0x48
    .byte W03
    .byte 0x39, 0x4C
    .byte W03
    .byte 0x3B, 0x50
    .byte W03
    .byte 0x3D, 0x54
    .byte W03
    .byte 0x3E, 0x58
    .byte W03
    .byte 0x40, 0x5C
    .byte W03
    .byte 0x42, 0x60
    .byte W03
    .byte 0x44, 0x64
    .byte W03
    .byte GOTO
    .word .LRecordFlowerBudFall_Track3_Loop1
    .byte FINE

.LRecordFlowerBudFall_Track4:
    .byte KEYSH, 0x00
    .byte PAN, 0x7F
    .byte VOL, 0x43
    .byte W03
    .byte VOICE, 0x27
    .byte W03
.LRecordFlowerBudFall_Track4_Block1:
    .byte N03, 0x51, 0x7F
    .byte W03
    .byte 0x51, 0x44
    .byte W09
    .byte 0x4C, 0x7F
    .byte W03
    .byte 0x4C, 0x44
    .byte W09
    .byte 0x4F, 0x7F
    .byte W03
    .byte 0x4F, 0x44
    .byte W09
    .byte 0x51, 0x7F
    .byte W03
    .byte 0x51, 0x44
    .byte W21
    .byte 0x4C, 0x7F
    .byte W03
    .byte 0x4C, 0x44
    .byte W09
    .byte 0x4F, 0x7F
    .byte W03
    .byte 0x4F, 0x44
    .byte W09
    .byte 0x4C, 0x7F
    .byte W03
    .byte 0x4C, 0x44
    .byte W03
    .byte 0x4F, 0x7F
    .byte W03
    .byte 0x4F, 0x44
    .byte W03
    .byte PEND
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Block1
.LRecordFlowerBudFall_Track4_Pattern1:
    .byte N03, 0x56, 0x7F
    .byte W03
    .byte 0x56, 0x44
    .byte W09
    .byte 0x51, 0x7F
    .byte W03
    .byte 0x51, 0x44
    .byte W09
    .byte 0x54, 0x7F
    .byte W03
    .byte 0x54, 0x44
    .byte W09
    .byte 0x56, 0x7F
    .byte W03
    .byte N02, 0x56, 0x44
    .byte W21
    .byte N03, 0x51, 0x7F
    .byte W03
    .byte 0x51, 0x44
    .byte W09
    .byte 0x56, 0x7F
    .byte W03
    .byte 0x56, 0x44
    .byte W09
    .byte 0x51, 0x7F
    .byte W03
    .byte 0x51, 0x44
    .byte W03
    .byte 0x54, 0x7F
    .byte W03
    .byte 0x54, 0x44
    .byte W03
    .byte PEND
.LRecordFlowerBudFall_Track4_Pattern2:
    .byte N03, 0x51, 0x7F
    .byte W03
    .byte 0x51, 0x44
    .byte W09
    .byte 0x4C, 0x7F
    .byte W03
    .byte 0x4C, 0x44
    .byte W09
    .byte 0x4F, 0x7F
    .byte W03
    .byte 0x4F, 0x44
    .byte W09
    .byte 0x51, 0x7F
    .byte W03
    .byte N02, 0x51, 0x44
    .byte W21
    .byte N03, 0x4C, 0x7F
    .byte W03
    .byte 0x4C, 0x44
    .byte W09
    .byte 0x51, 0x7F
    .byte W03
    .byte 0x51, 0x44
    .byte W09
    .byte 0x4C, 0x7F
    .byte W03
    .byte 0x4C, 0x44
    .byte W03
    .byte 0x4F, 0x7F
    .byte W03
    .byte 0x4F, 0x44
    .byte W03
    .byte PEND
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Pattern2
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Pattern1
    .byte PATT
    .word .LRecordFlowerBudFall_Track4_Pattern2
    .byte W24
    .byte N03, 0x57, 0x7F
    .byte W03
    .byte N12, 0x57, 0x44
    .byte W21
    .byte N03, 0x59, 0x7F
    .byte W03
    .byte N12, 0x59, 0x44
    .byte W21
    .byte N03, 0x5A, 0x7F
    .byte W03
    .byte N12, 0x5A, 0x44
    .byte W21
    .byte N03, 0x5C, 0x7F
    .byte W03
    .byte N72, 0x5C, 0x44
    .byte W92
    .byte W01
    .byte GOTO
    .word .LRecordFlowerBudFall_Track4_Block1
    .byte FINE

.LRecordFlowerBudFall_Track5:
    .byte KEYSH, 0x00
    .byte VOICE, 0x2F
    .byte PAN, 0x40
    .byte VOL, 0x64
    .byte W06
.LRecordFlowerBudFall_Track5_Block1:
    .byte W12
    .byte N02, 0x5A, 0x1C
    .byte W24
    .byte N02
    .byte W24
    .byte N02
    .byte W24
    .byte N02
    .byte W12
    .byte PEND
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte PATT
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte W96
    .byte GOTO
    .word .LRecordFlowerBudFall_Track5_Block1
    .byte FINE

    .align 2, 0
    .global gSong_RecordFlowerBudFall
gSong_RecordFlowerBudFall:
    .byte (.LRecordFlowerBudFall_TracksEnd - .LRecordFlowerBudFall_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordFlowerBudFall_Tracks:
    .word .LRecordFlowerBudFall_Track1
    .word .LRecordFlowerBudFall_Track2
    .word .LRecordFlowerBudFall_Track3
    .word .LRecordFlowerBudFall_Track4
    .word .LRecordFlowerBudFall_Track5
.LRecordFlowerBudFall_TracksEnd:
