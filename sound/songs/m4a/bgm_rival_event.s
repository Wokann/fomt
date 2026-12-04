    .section .rodata

    .include "MPlayDef.s"

.LBgmRivalEvent_Track1:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
    .byte TEMPO, 0x40
    .byte VOICE, 0x08
    .byte W30
.LBgmRivalEvent_Track1_Loop1:
    .byte N72, 0x21, 0x48
    .byte W48
    .byte N24, 0x2D, 0x3C
    .byte N24, 0x31, 0x50
    .byte N24, 0x34, 0x44
    .byte W24
.LBgmRivalEvent_Track1_Pattern1:
    .byte N72, 0x21, 0x48
    .byte W24
    .byte N48, 0x2F, 0x44
    .byte N24, 0x38, 0x50
    .byte W01
    .byte 0x34, 0x54
    .byte W24
    .byte N24
    .byte W23
    .byte PEND
    .byte N72, 0x1E, 0x48
    .byte W24
    .byte N24, 0x31, 0x4C
    .byte N24, 0x36, 0x54
    .byte N24, 0x39
    .byte W24
    .byte 0x31
    .byte W24
    .byte N72, 0x1C, 0x48
    .byte W24
    .byte N24, 0x2C, 0x30
    .byte N24, 0x2F, 0x54
    .byte N24, 0x34, 0x50
    .byte W24
    .byte 0x2C, 0x44
    .byte N24, 0x2F, 0x54
    .byte W24
.LBgmRivalEvent_Track1_Pattern2:
    .byte N72, 0x1A, 0x40
    .byte W24
    .byte N24, 0x2A, 0x38
    .byte N24, 0x2D, 0x4C
    .byte N24, 0x32, 0x50
    .byte W24
    .byte 0x2D, 0x40
    .byte N24, 0x32, 0x54
    .byte N24, 0x36, 0x58
    .byte W24
    .byte PEND
.LBgmRivalEvent_Track1_Pattern3:
    .byte N72, 0x19, 0x48
    .byte W24
    .byte N24, 0x28, 0x38
    .byte N24, 0x2D, 0x44
    .byte N24, 0x31, 0x54
    .byte W24
    .byte 0x28, 0x34
    .byte N24, 0x2D, 0x4C
    .byte N24, 0x34, 0x3C
    .byte W24
    .byte PEND
.LBgmRivalEvent_Track1_Pattern4:
    .byte N72, 0x1A, 0x40
    .byte W24
    .byte N24, 0x2D
    .byte N24, 0x2F, 0x54
    .byte W24
    .byte 0x2D, 0x2C
    .byte N24, 0x2F, 0x54
    .byte N24, 0x36, 0x50
    .byte W24
    .byte PEND
.LBgmRivalEvent_Track1_Pattern5:
    .byte N72, 0x1C, 0x48
    .byte W24
    .byte N24, 0x2C, 0x3C
    .byte N24, 0x2F, 0x50
    .byte N24, 0x34
    .byte W24
    .byte 0x2F, 0x48
    .byte N24, 0x32, 0x50
    .byte N24, 0x34
    .byte N24, 0x38, 0x48
    .byte W24
    .byte PEND
    .byte N72, 0x21
    .byte W24
    .byte N48, 0x2D, 0x3C
    .byte N48, 0x31, 0x50
    .byte N24, 0x39, 0x44
    .byte W24
    .byte 0x34
    .byte W24
    .byte PATT
    .word .LBgmRivalEvent_Track1_Pattern1
    .byte N72, 0x1E, 0x48
    .byte W24
    .byte N24, 0x2D, 0x50
    .byte N24, 0x31, 0x4C
    .byte N24, 0x36, 0x54
    .byte W24
    .byte 0x31
    .byte W24
    .byte N72, 0x19, 0x48
    .byte W24
    .byte N24, 0x2C, 0x30
    .byte N24, 0x31, 0x54
    .byte N24, 0x34, 0x50
    .byte W24
    .byte 0x2C, 0x44
    .byte N24, 0x31, 0x54
    .byte W24
    .byte PATT
    .word .LBgmRivalEvent_Track1_Pattern2
    .byte PATT
    .word .LBgmRivalEvent_Track1_Pattern3
    .byte PATT
    .word .LBgmRivalEvent_Track1_Pattern4
    .byte PATT
    .word .LBgmRivalEvent_Track1_Pattern5
    .byte N48, 0x21, 0x40
    .byte W24
    .byte N24, 0x31, 0x48
    .byte N24, 0x34, 0x50
    .byte W24
    .byte 0x28, 0x3C
    .byte N24, 0x2D, 0x40
    .byte W24
    .byte N48, 0x1F, 0x44
    .byte W24
    .byte N24, 0x2F, 0x48
    .byte N24, 0x34, 0x50
    .byte W24
    .byte 0x2B, 0x3C
    .byte N24, 0x2F, 0x50
    .byte W24
    .byte N48, 0x1E, 0x40
    .byte W24
    .byte N24, 0x2E
    .byte N24, 0x31, 0x50
    .byte N24, 0x36, 0x48
    .byte W24
    .byte 0x2E, 0x50
    .byte N24, 0x31, 0x4C
    .byte W24
    .byte N48, 0x23, 0x44
    .byte W24
    .byte N24, 0x2F, 0x50
    .byte N24, 0x32, 0x4C
    .byte N24, 0x36, 0x48
    .byte W24
    .byte 0x2F
    .byte N24, 0x32
    .byte W24
    .byte N48, 0x21, 0x40
    .byte W24
    .byte N24, 0x32, 0x50
    .byte N24, 0x36, 0x4C
    .byte W24
    .byte 0x2D, 0x44
    .byte N24, 0x32, 0x50
    .byte W24
    .byte 0x20, 0x4C
    .byte W24
    .byte 0x2F
    .byte N24, 0x34
    .byte W24
    .byte 0x1C, 0x48
    .byte N24, 0x2C
    .byte N24, 0x32, 0x50
    .byte W24
    .byte 0x21, 0x40
    .byte N24, 0x2D, 0x44
    .byte N24, 0x32, 0x50
    .byte W24
    .byte 0x31, 0x48
    .byte W24
    .byte 0x1F, 0x40
    .byte N24, 0x2F, 0x4C
    .byte N24, 0x34, 0x54
    .byte W24
    .byte N48, 0x1E, 0x48
    .byte N24, 0x2D, 0x44
    .byte N24, 0x34, 0x50
    .byte N24, 0x39, 0x44
    .byte W24
    .byte 0x32, 0x4C
    .byte W24
    .byte 0x39, 0x48
    .byte W24
    .byte N48, 0x1D
    .byte N24, 0x32
    .byte W24
    .byte 0x39, 0x50
    .byte W24
    .byte 0x3B, 0x54
    .byte W24
    .byte N48, 0x1C, 0x48
    .byte N24, 0x34, 0x4C
    .byte N24, 0x3D, 0x48
    .byte W24
    .byte 0x39, 0x50
    .byte W24
    .byte 0x34, 0x54
    .byte W24
    .byte N48, 0x1A, 0x44
    .byte N24, 0x32, 0x48
    .byte N24, 0x36, 0x50
    .byte W24
    .byte 0x38, 0x44
    .byte W24
    .byte 0x39, 0x50
    .byte W24
    .byte N96, 0x1C, 0x48
    .byte N24, 0x39, 0x50
    .byte W24
    .byte 0x2F, 0x4C
    .byte W24
    .byte 0x2F, 0x40
    .byte N24, 0x34, 0x48
    .byte W24
    .byte 0x39
    .byte W24
    .byte 0x2F
    .byte N24, 0x34, 0x50
    .byte W24
    .byte 0x39
    .byte W24
    .byte N48, 0x1C, 0x38
    .byte N24, 0x2F, 0x48
    .byte N24, 0x38
    .byte W24
    .byte 0x2F
    .byte N24, 0x36, 0x50
    .byte W24
    .byte 0x2F, 0x40
    .byte N24, 0x34, 0x50
    .byte W24
    .byte 0x1C, 0x38
    .byte N24, 0x28, 0x3C
    .byte N24, 0x2C, 0x40
    .byte W24
    .byte 0x1E, 0x38
    .byte N24, 0x28, 0x30
    .byte N24, 0x2D, 0x48
    .byte W24
    .byte 0x20, 0x40
    .byte N24, 0x28, 0x38
    .byte N24, 0x2F, 0x50
    .byte W24
    .byte GOTO
    .word .LBgmRivalEvent_Track1_Loop1
    .byte FINE

.LBgmRivalEvent_Track2:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
    .byte VOICE, 0x08
    .byte W30
.LBgmRivalEvent_Track2_Loop1:
    .byte N24, 0x39, 0x48
    .byte W72
    .byte N24
    .byte W72
.LBgmRivalEvent_Track2_Pattern1:
    .byte N12, 0x36, 0x40
    .byte W24
    .byte N24, 0x36, 0x48
    .byte W24
    .byte 0x36, 0x44
    .byte W24
    .byte PEND
    .byte N12, 0x34
    .byte W12
    .byte N12
    .byte W12
    .byte N24, 0x34, 0x40
    .byte W24
    .byte 0x32, 0x44
    .byte W24
.LBgmRivalEvent_Track2_Pattern2:
    .byte N24, 0x32, 0x48
    .byte W48
    .byte 0x3B, 0x40
    .byte W24
    .byte PEND
    .byte 0x3B, 0x3C
    .byte W24
    .byte N12, 0x39, 0x4C
    .byte W12
    .byte 0x38
    .byte W12
    .byte 0x39
    .byte W24
    .byte N72, 0x32, 0x48
    .byte W72
    .byte N24, 0x38, 0x40
    .byte W24
    .byte 0x36, 0x48
    .byte W24
    .byte 0x34, 0x50
    .byte W24
    .byte 0x39, 0x48
    .byte W72
    .byte N24
    .byte W72
    .byte PATT
    .word .LBgmRivalEvent_Track2_Pattern1
    .byte N12, 0x34, 0x44
    .byte W12
    .byte N12
    .byte W12
    .byte N24, 0x34, 0x40
    .byte W24
    .byte 0x31, 0x44
    .byte W24
    .byte PATT
    .word .LBgmRivalEvent_Track2_Pattern2
    .byte N24, 0x3B, 0x3C
    .byte W24
    .byte N12, 0x40, 0x4C
    .byte W24
    .byte 0x40, 0x44
    .byte W24
    .byte N24, 0x3B, 0x3C
    .byte W24
    .byte N12, 0x42, 0x4C
    .byte W24
    .byte N12
    .byte W24
    .byte N48, 0x40, 0x44
    .byte W48
    .byte N12, 0x39, 0x54
    .byte W12
    .byte 0x3B, 0x50
    .byte W12
    .byte N24, 0x3D, 0x4C
    .byte W24
    .byte N48, 0x40, 0x58
    .byte W48
    .byte N24, 0x3B, 0x48
    .byte W24
    .byte N48, 0x40, 0x50
    .byte W48
    .byte N12, 0x3A, 0x48
    .byte W12
    .byte 0x3B
    .byte W12
    .byte N24, 0x3D
    .byte W24
    .byte 0x36
    .byte W24
    .byte 0x3D
    .byte W24
    .byte 0x3E
    .byte W24
    .byte 0x3B
    .byte W24
    .byte 0x3B, 0x4C
    .byte W48
    .byte 0x42
    .byte W24
    .byte N36, 0x40, 0x48
    .byte W36
    .byte N12, 0x3E
    .byte W12
    .byte 0x3D, 0x44
    .byte W12
    .byte 0x3B, 0x4C
    .byte W12
    .byte N48, 0x3D, 0x44
    .byte W48
    .byte N12, 0x3B, 0x54
    .byte W12
    .byte 0x3D, 0x50
    .byte W12
    .byte N24, 0x39, 0x58
    .byte W48
    .byte 0x45, 0x4C
    .byte W24
    .byte 0x39, 0x58
    .byte W24
    .byte 0x3D, 0x54
    .byte W24
    .byte 0x3E, 0x58
    .byte W24
    .byte 0x40, 0x50
    .byte W24
    .byte 0x3D, 0x58
    .byte W24
    .byte 0x39
    .byte W24
    .byte 0x32
    .byte W24
    .byte 0x34
    .byte W24
    .byte 0x36
    .byte W24
    .byte N24
    .byte W48
    .byte 0x3E
    .byte W24
    .byte 0x3D
    .byte W24
    .byte 0x3B
    .byte W24
    .byte 0x39
    .byte W24
    .byte N72
    .byte W72
    .byte 0x38
    .byte W72
    .byte GOTO
    .word .LBgmRivalEvent_Track2_Loop1
    .byte FINE

.LBgmRivalEvent_Track3:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
    .byte VOICE, 0x03
    .byte PAN, 0x64
    .byte W06
    .byte N12, 0x45, 0x44
    .byte W12
    .byte 0x47
    .byte W12
.LBgmRivalEvent_Track3_Block1:
    .byte N24, 0x49, 0x3C
    .byte W24
    .byte N48, 0x4C, 0x48
    .byte W48
    .byte PEND
.LBgmRivalEvent_Track3_Pattern1:
    .byte N24, 0x47, 0x3C
    .byte W24
    .byte N48, 0x4C, 0x44
    .byte W48
    .byte PEND
.LBgmRivalEvent_Track3_Pattern2:
    .byte N12, 0x45, 0x3C
    .byte W12
    .byte 0x47
    .byte W12
    .byte N24, 0x49
    .byte W24
    .byte 0x45
    .byte W24
    .byte PEND
.LBgmRivalEvent_Track3_Pattern3:
    .byte N48, 0x44, 0x3C
    .byte W48
    .byte N24, 0x40
    .byte W24
    .byte PEND
.LBgmRivalEvent_Track3_Pattern4:
    .byte N24, 0x42, 0x40
    .byte W48
    .byte 0x4E, 0x3C
    .byte W24
    .byte PEND
    .byte N36, 0x4C
    .byte W36
    .byte N12, 0x49
    .byte W12
    .byte 0x47, 0x38
    .byte W12
    .byte 0x45, 0x3C
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x44
    .byte W12
    .byte 0x45, 0x44
    .byte W12
    .byte 0x42, 0x38
    .byte W12
    .byte 0x44, 0x44
    .byte W12
    .byte 0x45, 0x3C
    .byte W12
    .byte N48, 0x47, 0x38
    .byte W48
    .byte N12, 0x45, 0x44
    .byte W12
    .byte 0x47
    .byte W12
    .byte PATT
    .word .LBgmRivalEvent_Track3_Block1
    .byte PATT
    .word .LBgmRivalEvent_Track3_Pattern1
    .byte PATT
    .word .LBgmRivalEvent_Track3_Pattern2
    .byte PATT
    .word .LBgmRivalEvent_Track3_Pattern3
    .byte PATT
    .word .LBgmRivalEvent_Track3_Pattern4
    .byte N12, 0x4C, 0x3C
    .byte W12
    .byte 0x4E
    .byte W12
    .byte 0x50
    .byte W24
    .byte 0x51
    .byte W22
    .byte BEND, 0x45
    .byte W02
    .byte N12, 0x55, 0x48
    .byte W20
    .byte BEND, 0x40
    .byte W04
    .byte N12, 0x53, 0x44
    .byte W24
    .byte 0x51
    .byte W24
    .byte N24, 0x51, 0x34
    .byte W24
    .byte 0x50, 0x3C
    .byte W24
    .byte 0x4E, 0x40
    .byte W24
    .byte N78, 0x4C
    .byte W72
    .byte W68
    .byte W03
    .byte N12, 0x49, 0x3C
    .byte W01
    .byte W11
    .byte 0x4A, 0x44
    .byte W12
    .byte N24, 0x4C, 0x3C
    .byte W24
    .byte 0x4F, 0x40
    .byte W24
    .byte 0x4F, 0x3C
    .byte W01
    .byte W23
    .byte 0x4E
    .byte W24
    .byte 0x47
    .byte W24
    .byte N12, 0x4E
    .byte W01
    .byte W11
    .byte 0x47
    .byte W12
    .byte 0x46
    .byte W12
    .byte 0x47
    .byte W12
    .byte 0x4A, 0x4C
    .byte W12
    .byte 0x4E, 0x40
    .byte W12
    .byte N48, 0x4C, 0x38
    .byte W01
    .byte W44
    .byte W03
    .byte N24, 0x40, 0x3C
    .byte W24
    .byte N12, 0x45, 0x40
    .byte W01
    .byte W11
    .byte 0x47, 0x3C
    .byte W12
    .byte N24, 0x49, 0x44
    .byte W24
    .byte 0x45, 0x3C
    .byte W24
    .byte N12, 0x4A, 0x44
    .byte W01
    .byte W23
    .byte N72, 0x51, 0x3C
    .byte W48
    .byte W01
    .byte W23
    .byte N18
    .byte W24
    .byte 0x53, 0x40
    .byte W24
    .byte 0x55, 0x3C
    .byte W01
    .byte W23
    .byte 0x51, 0x40
    .byte W24
    .byte 0x4C, 0x44
    .byte W24
    .byte 0x4A, 0x34
    .byte W01
    .byte W23
    .byte 0x4C, 0x38
    .byte W24
    .byte N24, 0x4E
    .byte W24
    .byte N72, 0x4E, 0x34
    .byte W01
    .byte W68
    .byte W03
    .byte N24, 0x4C, 0x3C
    .byte W01
    .byte W23
    .byte 0x4A, 0x44
    .byte W24
    .byte 0x49, 0x40
    .byte W24
    .byte N60, 0x47, 0x3C
    .byte W01
    .byte W56
    .byte W03
    .byte N12, 0x45, 0x2C
    .byte W12
    .byte 0x44, 0x24
    .byte W01
    .byte W11
    .byte 0x42, 0x28
    .byte W12
    .byte 0x40, 0x2C
    .byte W12
    .byte 0x42, 0x28
    .byte W12
    .byte 0x44, 0x24
    .byte W12
    .byte 0x4A, 0x20
    .byte W13
    .byte GOTO
    .word .LBgmRivalEvent_Track3_Block1
    .byte FINE

.LBgmRivalEvent_Track4:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
    .byte W01
    .byte VOICE, 0x27
    .byte PAN, 0x16
    .byte W06
    .byte N12, 0x51, 0x2C
    .byte W12
    .byte 0x53, 0x28
    .byte W11
.LBgmRivalEvent_Track4_Block1:
    .byte W01
    .byte N24, 0x55, 0x30
    .byte W24
    .byte N48, 0x58, 0x38
    .byte W44
    .byte W03
    .byte PEND
.LBgmRivalEvent_Track4_Pattern1:
    .byte W01
    .byte N24, 0x53, 0x2C
    .byte W24
    .byte N48, 0x58, 0x34
    .byte W44
    .byte W03
    .byte PEND
.LBgmRivalEvent_Track4_Pattern2:
    .byte W01
    .byte N12, 0x51, 0x2C
    .byte W12
    .byte 0x53
    .byte W12
    .byte N24, 0x55
    .byte W24
    .byte 0x51
    .byte W23
    .byte PEND
.LBgmRivalEvent_Track4_Pattern3:
    .byte W01
    .byte N48, 0x50, 0x2C
    .byte W48
    .byte N24, 0x4C
    .byte W23
    .byte PEND
.LBgmRivalEvent_Track4_Pattern4:
    .byte W01
    .byte N24, 0x4E, 0x30
    .byte W48
    .byte 0x5A
    .byte W23
    .byte PEND
    .byte W01
    .byte N36, 0x58, 0x2C
    .byte W36
    .byte N12, 0x55
    .byte W12
    .byte 0x53
    .byte W12
    .byte 0x51, 0x30
    .byte W11
    .byte W01
    .byte 0x4E
    .byte W12
    .byte 0x50, 0x2C
    .byte W12
    .byte 0x51, 0x34
    .byte W12
    .byte 0x4E, 0x28
    .byte W12
    .byte 0x50, 0x34
    .byte W12
    .byte 0x51, 0x2C
    .byte W11
    .byte W01
    .byte N48, 0x53
    .byte W48
    .byte N12, 0x51, 0x34
    .byte W12
    .byte 0x53
    .byte W11
    .byte PATT
    .word .LBgmRivalEvent_Track4_Block1
    .byte PATT
    .word .LBgmRivalEvent_Track4_Pattern1
    .byte PATT
    .word .LBgmRivalEvent_Track4_Pattern2
    .byte PATT
    .word .LBgmRivalEvent_Track4_Pattern3
    .byte PATT
    .word .LBgmRivalEvent_Track4_Pattern4
    .byte W01
    .byte N12, 0x58, 0x2C
    .byte W12
    .byte 0x5A, 0x30
    .byte W12
    .byte 0x5C
    .byte W24
    .byte 0x5D, 0x2C
    .byte W23
    .byte W01
    .byte 0x61, 0x30
    .byte W24
    .byte 0x5F, 0x34
    .byte W24
    .byte 0x5D
    .byte W23
    .byte W01
    .byte N24, 0x5D, 0x28
    .byte W24
    .byte 0x5C, 0x2C
    .byte W24
    .byte 0x5A, 0x30
    .byte W23
    .byte W01
    .byte N78, 0x58
    .byte W68
    .byte W03
    .byte W72
    .byte W01
    .byte N12, 0x55, 0x2C
    .byte W12
    .byte 0x56, 0x34
    .byte W12
    .byte N24, 0x58, 0x30
    .byte W24
    .byte 0x5B
    .byte W23
    .byte W01
    .byte 0x5B, 0x2C
    .byte W24
    .byte 0x5A, 0x30
    .byte W24
    .byte 0x53
    .byte W23
    .byte W01
    .byte N12, 0x5A, 0x2C
    .byte W12
    .byte 0x53, 0x30
    .byte W12
    .byte 0x52
    .byte W12
    .byte 0x53
    .byte W12
    .byte 0x56, 0x38
    .byte W12
    .byte 0x5A, 0x30
    .byte W11
    .byte W01
    .byte N48, 0x58, 0x28
    .byte W48
    .byte N24, 0x4C, 0x30
    .byte W23
    .byte W01
    .byte N12, 0x51
    .byte W12
    .byte 0x53
    .byte W12
    .byte N24, 0x55, 0x34
    .byte W24
    .byte 0x51, 0x2C
    .byte W23
    .byte W01
    .byte N12, 0x56, 0x34
    .byte W24
    .byte N72, 0x5D, 0x2C
    .byte W44
    .byte W03
    .byte W24
    .byte W01
    .byte N18, 0x5D, 0x30
    .byte W24
    .byte 0x5F
    .byte W23
    .byte W01
    .byte 0x61, 0x2C
    .byte W24
    .byte 0x5D, 0x30
    .byte W24
    .byte 0x58, 0x34
    .byte W23
    .byte W01
    .byte 0x56, 0x28
    .byte W24
    .byte 0x58, 0x2C
    .byte W24
    .byte N24, 0x5A, 0x28
    .byte W23
    .byte W01
    .byte N72
    .byte W68
    .byte W03
    .byte W01
    .byte N24, 0x58, 0x30
    .byte W24
    .byte 0x56, 0x34
    .byte W24
    .byte 0x55, 0x30
    .byte W23
    .byte W01
    .byte N60, 0x53
    .byte W60
    .byte N12, 0x51, 0x24
    .byte W11
    .byte W01
    .byte 0x50, 0x20
    .byte W12
    .byte 0x4E, 0x24
    .byte W12
    .byte 0x4C, 0x28
    .byte W12
    .byte 0x4E, 0x24
    .byte W12
    .byte 0x50, 0x20
    .byte W12
    .byte 0x56
    .byte W11
    .byte GOTO
    .word .LBgmRivalEvent_Track4_Block1
    .byte 0x81, 0xB1

    .align 2, 0
    .global gSong_BgmRivalEvent
gSong_BgmRivalEvent:
    .byte (.LBgmRivalEvent_TracksEnd - .LBgmRivalEvent_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LBgmRivalEvent_Tracks:
    .word .LBgmRivalEvent_Track1
    .word .LBgmRivalEvent_Track2
    .word .LBgmRivalEvent_Track3
    .word .LBgmRivalEvent_Track4
.LBgmRivalEvent_TracksEnd:
