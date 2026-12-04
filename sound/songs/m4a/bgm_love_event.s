    .section .rodata

    .include "MPlayDef.s"

.LBgmLoveEvent_Track1:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
.LBgmLoveEvent_Track1_Loop1:
    .byte TEMPO, 0x44
    .byte VOICE, 0x08
    .byte PAN, 0x64
    .byte N24, 0x42, 0x40
    .byte W48
    .byte 0x39, 0x48
    .byte W24
    .byte 0x42
    .byte W24
    .byte 0x43
    .byte W24
    .byte 0x42, 0x44
    .byte W24
    .byte 0x42, 0x48
    .byte W24
    .byte N48, 0x3B, 0x44
    .byte W48
    .byte W72
    .byte N24
    .byte W24
    .byte 0x3D, 0x48
    .byte W24
    .byte 0x3E, 0x50
    .byte W24
    .byte 0x42, 0x44
    .byte W24
    .byte 0x40, 0x48
    .byte W24
    .byte 0x3A, 0x40
    .byte W24
    .byte N48, 0x39, 0x44
    .byte W72
    .byte N12
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x3D, 0x48
    .byte W12
    .byte 0x3E, 0x50
    .byte W12
    .byte 0x40, 0x48
    .byte W12
    .byte 0x41
    .byte W12
    .byte N48, 0x42, 0x44
    .byte W48
    .byte N24, 0x3B, 0x48
    .byte W24
    .byte 0x42
    .byte W24
    .byte 0x43
    .byte W24
    .byte 0x42
    .byte W24
    .byte N72, 0x47, 0x40
    .byte W72
    .byte W72
    .byte N24, 0x46, 0x48
    .byte W24
    .byte 0x45
    .byte W24
    .byte 0x43
    .byte W24
    .byte 0x43, 0x44
    .byte W24
    .byte 0x3E, 0x4C
    .byte W24
    .byte 0x40, 0x48
    .byte W24
    .byte N48, 0x42
    .byte W72
    .byte 0x40, 0x4C
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte N24
    .byte W48
    .byte 0x46
    .byte W24
.LBgmLoveEvent_Track1_Pattern1:
    .byte N24, 0x45, 0x48
    .byte W24
    .byte 0x47, 0x44
    .byte W24
    .byte 0x49
    .byte W24
    .byte PEND
.LBgmLoveEvent_Track1_Pattern2:
    .byte N24, 0x4A, 0x44
    .byte W24
    .byte 0x49, 0x40
    .byte W24
    .byte 0x47, 0x48
    .byte W24
    .byte PEND
.LBgmLoveEvent_Track1_Pattern3:
    .byte N24, 0x45, 0x44
    .byte W24
    .byte 0x43, 0x48
    .byte W24
    .byte 0x42, 0x44
    .byte W24
    .byte PEND
    .byte 0x40, 0x48
    .byte W48
    .byte 0x42, 0x50
    .byte W24
    .byte 0x43, 0x48
    .byte W24
    .byte 0x39, 0x40
    .byte W24
    .byte 0x45, 0x48
    .byte W24
    .byte 0x43
    .byte W72
    .byte 0x42
    .byte W72
    .byte 0x40, 0x4C
    .byte W48
    .byte 0x46
    .byte W24
    .byte PATT
    .word .LBgmLoveEvent_Track1_Pattern1
    .byte PATT
    .word .LBgmLoveEvent_Track1_Pattern2
    .byte PATT
    .word .LBgmLoveEvent_Track1_Pattern3
    .byte N24, 0x40, 0x48
    .byte W48
    .byte 0x3B, 0x50
    .byte W24
    .byte 0x3F, 0x48
    .byte W24
    .byte 0x40, 0x40
    .byte W24
    .byte 0x43, 0x48
    .byte W24
    .byte 0x42
    .byte W72
    .byte 0x40
    .byte W72
    .byte GOTO
    .word .LBgmLoveEvent_Track1_Loop1
    .byte FINE

.LBgmLoveEvent_Track2:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
.LBgmLoveEvent_Track2_Loop1:
    .byte W06
    .byte VOICE, 0x08
    .byte PAN, 0x14
    .byte N24, 0x42, 0x18
    .byte W48
    .byte 0x39, 0x20
    .byte W18
    .byte W06
    .byte 0x42
    .byte W24
    .byte 0x43
    .byte W24
    .byte 0x42, 0x1C
    .byte W18
    .byte W06
    .byte 0x42, 0x20
    .byte W24
    .byte N48, 0x3B, 0x1C
    .byte W42
    .byte W72
    .byte W06
    .byte N24
    .byte W24
    .byte 0x3D, 0x20
    .byte W24
    .byte 0x3E, 0x28
    .byte W18
    .byte W06
    .byte 0x42, 0x1C
    .byte W24
    .byte 0x40, 0x20
    .byte W24
    .byte 0x3A, 0x18
    .byte W18
    .byte W06
    .byte N48, 0x39, 0x1C
    .byte W66
    .byte W06
    .byte N12
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x3D, 0x20
    .byte W12
    .byte 0x3E, 0x28
    .byte W12
    .byte 0x40, 0x20
    .byte W12
    .byte 0x41
    .byte W06
    .byte W06
    .byte N48, 0x42, 0x1C
    .byte W48
    .byte N24, 0x3B, 0x20
    .byte W18
    .byte W06
    .byte 0x42
    .byte W24
    .byte 0x43
    .byte W24
    .byte 0x42
    .byte W18
    .byte W06
    .byte N72, 0x47, 0x18
    .byte W66
    .byte W72
    .byte W06
    .byte N24, 0x46, 0x20
    .byte W24
    .byte 0x45
    .byte W24
    .byte 0x43
    .byte W18
    .byte W06
    .byte 0x43, 0x1C
    .byte W24
    .byte 0x3E, 0x24
    .byte W24
    .byte 0x40, 0x20
    .byte W18
    .byte W06
    .byte N48, 0x42
    .byte W66
    .byte W06
    .byte 0x40, 0x24
    .byte W66
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
.LBgmLoveEvent_Track2_Pattern1:
    .byte W06
    .byte N24, 0x40, 0x24
    .byte W48
    .byte 0x46
    .byte W18
    .byte PEND
.LBgmLoveEvent_Track2_Pattern2:
    .byte W06
    .byte N24, 0x45, 0x20
    .byte W24
    .byte 0x47, 0x1C
    .byte W24
    .byte 0x49
    .byte W18
    .byte PEND
    .byte W06
    .byte 0x4A
    .byte W24
    .byte 0x49, 0x18
    .byte W24
    .byte 0x47, 0x20
    .byte W18
    .byte W06
    .byte 0x45, 0x1C
    .byte W24
    .byte 0x43, 0x20
    .byte W24
    .byte 0x42, 0x1C
    .byte W18
    .byte W06
    .byte 0x40, 0x20
    .byte W48
    .byte 0x42, 0x28
    .byte W18
    .byte W06
    .byte 0x43, 0x20
    .byte W24
    .byte 0x39, 0x18
    .byte W24
    .byte 0x45, 0x20
    .byte W18
    .byte W06
    .byte 0x43
    .byte W66
    .byte W06
    .byte 0x42
    .byte W66
    .byte PATT
    .word .LBgmLoveEvent_Track2_Pattern1
    .byte PATT
    .word .LBgmLoveEvent_Track2_Pattern2
    .byte W06
    .byte N24, 0x4A, 0x38
    .byte W24
    .byte 0x49
    .byte W24
    .byte 0x47, 0x3C
    .byte W18
    .byte W06
    .byte 0x45
    .byte W24
    .byte 0x43
    .byte W24
    .byte 0x42
    .byte W18
    .byte W06
    .byte 0x40
    .byte W48
    .byte 0x3B, 0x48
    .byte W18
    .byte W06
    .byte 0x3F, 0x3C
    .byte W24
    .byte 0x40, 0x38
    .byte W24
    .byte 0x43, 0x40
    .byte W18
    .byte W06
    .byte 0x42, 0x3C
    .byte W66
    .byte W06
    .byte 0x40
    .byte W66
    .byte GOTO
    .word .LBgmLoveEvent_Track2_Loop1
    .byte FINE

.LBgmLoveEvent_Track3:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
.LBgmLoveEvent_Track3_Loop1:
    .byte VOICE, 0x13
    .byte PAN, 0x50
    .byte N12, 0x32, 0x38
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x39, 0x3C
    .byte W12
    .byte 0x26, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x42, 0x30
    .byte W12
    .byte 0x39, 0x3C
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x40, 0x28
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x26, 0x30
    .byte W12
    .byte 0x32, 0x3C
    .byte W12
    .byte 0x39, 0x40
    .byte W12
    .byte 0x40, 0x30
    .byte W12
    .byte 0x39, 0x38
    .byte W12
    .byte 0x34, 0x34
    .byte W12
    .byte 0x26, 0x38
    .byte W12
    .byte 0x34, 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x40, 0x30
    .byte W12
    .byte 0x3A, 0x38
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39, 0x3C
    .byte W12
    .byte 0x42, 0x34
    .byte W12
    .byte 0x39, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39, 0x3C
    .byte W12
    .byte 0x42, 0x38
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x42, 0x30
    .byte W12
    .byte 0x39, 0x38
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x42, 0x30
    .byte W12
    .byte 0x39, 0x38
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x28
    .byte W12
    .byte 0x38, 0x34
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3B, 0x38
    .byte W12
    .byte 0x38, 0x34
    .byte W12
    .byte 0x28, 0x3C
    .byte W12
    .byte 0x34, 0x38
    .byte W12
    .byte 0x3B, 0x34
    .byte W12
    .byte 0x40, 0x30
    .byte W12
    .byte 0x3B, 0x38
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x2B
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3E, 0x30
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x30
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3A
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x3A
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x2D, 0x34
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x42, 0x2C
    .byte W12
    .byte 0x39, 0x3C
    .byte W12
    .byte 0x32, 0x34
    .byte W12
    .byte 0x2D, 0x38
    .byte W12
    .byte 0x32, 0x2C
    .byte W12
    .byte 0x39, 0x38
    .byte W12
    .byte 0x40, 0x30
    .byte W12
    .byte 0x39, 0x34
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x2B, 0x38
    .byte W12
    .byte 0x32, 0x3C
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x37, 0x30
    .byte W12
    .byte 0x32, 0x3C
    .byte W12
    .byte 0x37, 0x34
    .byte W12
    .byte 0x2B, 0x38
    .byte W12
    .byte 0x32, 0x3C
    .byte W12
    .byte 0x2A, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x32, 0x3C
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32, 0x3C
    .byte W12
    .byte 0x2D, 0x38
    .byte W12
    .byte 0x28
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x40, 0x34
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x43, 0x34
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3B, 0x3C
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39, 0x3C
    .byte W12
    .byte 0x36, 0x38
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x3B, 0x38
    .byte W12
    .byte 0x42, 0x30
    .byte W12
    .byte 0x3E, 0x38
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x36
    .byte W12
.LBgmLoveEvent_Track3_Pattern1:
    .byte N12, 0x2C, 0x30
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3B, 0x30
    .byte W12
    .byte 0x34, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte PEND
.LBgmLoveEvent_Track3_Pattern2:
    .byte N12, 0x2B, 0x34
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x34, 0x28
    .byte W12
    .byte 0x3A, 0x34
    .byte W12
    .byte 0x34, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte PEND
.LBgmLoveEvent_Track3_Pattern3:
    .byte N12, 0x2A, 0x30
    .byte W12
    .byte 0x32, 0x2C
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W12
    .byte PEND
    .byte 0x2B
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3B, 0x34
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x2D, 0x34
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39, 0x34
    .byte W12
    .byte 0x36, 0x38
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x2D
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x40, 0x34
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x39, 0x38
    .byte W12
    .byte 0x2F, 0x34
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x37, 0x30
    .byte W12
    .byte 0x2D, 0x2C
    .byte W12
    .byte 0x36, 0x38
    .byte W12
    .byte 0x39, 0x34
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W12
    .byte PATT
    .word .LBgmLoveEvent_Track3_Pattern1
    .byte PATT
    .word .LBgmLoveEvent_Track3_Pattern2
    .byte PATT
    .word .LBgmLoveEvent_Track3_Pattern3
    .byte N12, 0x2A, 0x34
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39, 0x34
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x32, 0x38
    .byte W12
    .byte 0x2F, 0x34
    .byte W12
    .byte 0x34, 0x38
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3B, 0x34
    .byte W12
    .byte 0x37, 0x38
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x2B
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x40, 0x34
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x37, 0x3C
    .byte W12
    .byte 0x2D, 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x3E, 0x38
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x39, 0x2C
    .byte W12
    .byte 0x2D
    .byte W12
    .byte 0x39, 0x34
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x39
    .byte W12
    .byte GOTO
    .word .LBgmLoveEvent_Track3_Loop1
    .byte FINE

.LBgmLoveEvent_Track4:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
.LBgmLoveEvent_Track4_Loop1:
    .byte W03
    .byte VOICE, 0x22
    .byte PAN, 0x0A
    .byte N12, 0x32, 0x10
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W09
    .byte W03
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x40, 0x0C
    .byte W12
    .byte 0x37, 0x10
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x26
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39, 0x14
    .byte W12
    .byte 0x40, 0x10
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x34
    .byte W09
    .byte W03
    .byte 0x26
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3A
    .byte W12
    .byte 0x34
    .byte W09
.LBgmLoveEvent_Track4_Pattern1:
    .byte W03
    .byte N12, 0x26, 0x10
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39, 0x14
    .byte W12
    .byte 0x42, 0x10
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W09
    .byte PEND
    .byte PATT
    .word .LBgmLoveEvent_Track4_Pattern1
    .byte W03
    .byte N12, 0x2F, 0x10
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x36
    .byte W09
    .byte W03
    .byte 0x2F
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x36
    .byte W09
    .byte W03
    .byte 0x28
    .byte W12
    .byte 0x38
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x38
    .byte W09
    .byte W03
    .byte 0x28
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x34
    .byte W09
    .byte W03
    .byte 0x2B
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x30
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3A
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x3A
    .byte W12
    .byte 0x37
    .byte W09
    .byte W03
    .byte 0x2D
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x42, 0x0C
    .byte W12
    .byte 0x39, 0x14
    .byte W12
    .byte 0x32, 0x10
    .byte W09
    .byte W03
    .byte 0x2D
    .byte W12
    .byte 0x32, 0x0C
    .byte W12
    .byte 0x39, 0x10
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x2B
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x37
    .byte W09
    .byte W03
    .byte 0x3E
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x2B
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x2A
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x37
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x2D
    .byte W09
    .byte W03
    .byte 0x28
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x37
    .byte W09
    .byte W03
    .byte 0x43
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x34
    .byte W09
    .byte W03
    .byte 0x2F
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x3B
    .byte W09
    .byte W03
    .byte 0x42
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x2F
    .byte W12
    .byte 0x36
    .byte W09
.LBgmLoveEvent_Track4_Pattern2:
    .byte W03
    .byte N12, 0x2C, 0x10
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x32
    .byte W09
    .byte PEND
.LBgmLoveEvent_Track4_Pattern3:
    .byte W03
    .byte N12, 0x2B, 0x10
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x34, 0x0C
    .byte W12
    .byte 0x3A, 0x10
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x32
    .byte W09
    .byte PEND
.LBgmLoveEvent_Track4_Pattern4:
    .byte W03
    .byte N12, 0x2A, 0x10
    .byte W12
    .byte 0x32, 0x0C
    .byte W12
    .byte 0x39, 0x10
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x32
    .byte W09
    .byte PEND
    .byte W03
    .byte 0x2B
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x2D
    .byte W12
    .byte 0x32
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x32
    .byte W09
    .byte W03
    .byte 0x2D
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x39
    .byte W09
    .byte W03
    .byte 0x2F
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x37
    .byte W09
    .byte W03
    .byte 0x2D, 0x0C
    .byte W12
    .byte 0x36, 0x10
    .byte W12
    .byte 0x39
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x39
    .byte W09
    .byte PATT
    .word .LBgmLoveEvent_Track4_Pattern2
    .byte PATT
    .word .LBgmLoveEvent_Track4_Pattern3
    .byte PATT
    .word .LBgmLoveEvent_Track4_Pattern4
    .byte W03
    .byte N12, 0x2D, 0x0C
    .byte W12
    .byte 0x32, 0x10
    .byte W12
    .byte 0x36
    .byte W12
    .byte 0x39
    .byte W09
    .byte 0x36, 0x0C
    .byte W15
    .byte 0x32, 0x10
    .byte W09
    .byte W03
    .byte 0x2F, 0x0C
    .byte W12
    .byte 0x34, 0x10
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x37
    .byte W12
    .byte 0x2F
    .byte W09
    .byte W03
    .byte 0x2B
    .byte W12
    .byte 0x34
    .byte W12
    .byte 0x3B, 0x14
    .byte W12
    .byte 0x40, 0x10
    .byte W12
    .byte 0x3B
    .byte W12
    .byte 0x37, 0x14
    .byte W09
    .byte W03
    .byte 0x2D, 0x0C
    .byte W12
    .byte 0x39, 0x10
    .byte W12
    .byte 0x3E, 0x14
    .byte W12
    .byte 0x42
    .byte W12
    .byte 0x3E, 0x10
    .byte W12
    .byte 0x39, 0x08
    .byte W09
    .byte W03
    .byte 0x2D, 0x04
    .byte W12
    .byte 0x39, 0x10
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x3D
    .byte W12
    .byte 0x39
    .byte W09
    .byte GOTO
    .word .LBgmLoveEvent_Track4_Loop1
    .byte 0x83, 0xB1

.LBgmLoveEvent_Track5:
    .byte VOL, 0x6E
    .byte KEYSH, 0x00
.LBgmLoveEvent_Track5_Loop1:
    .byte VOICE, 0x03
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
    .byte W12
    .byte PAN, 0x46
    .byte N12, 0x3E, 0x34
    .byte W12
    .byte 0x43, 0x38
    .byte W12
    .byte 0x45, 0x34
    .byte W12
    .byte 0x43, 0x38
    .byte N12, 0x47
    .byte W12
    .byte 0x4A, 0x34
    .byte W12
    .byte 0x45
    .byte N12, 0x47, 0x38
    .byte W12
    .byte 0x4A, 0x34
    .byte W12
    .byte 0x43, 0x30
    .byte N12, 0x47, 0x34
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x43, 0x38
    .byte N12, 0x45, 0x34
    .byte W12
    .byte 0x4A
    .byte W12
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x43, 0x38
    .byte N12, 0x45, 0x30
    .byte W12
    .byte 0x4A, 0x38
    .byte W12
    .byte 0x42, 0x34
    .byte N12, 0x45
    .byte W12
    .byte 0x4A, 0x3C
    .byte W12
    .byte 0x40, 0x34
    .byte N12, 0x45, 0x38
    .byte W12
    .byte 0x4A, 0x3C
    .byte W12
    .byte 0x42, 0x34
    .byte N12, 0x45, 0x38
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x3E, 0x34
    .byte W12
    .byte 0x4A, 0x38
    .byte W12
    .byte W12
    .byte 0x3E
    .byte W12
    .byte 0x43, 0x34
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x43
    .byte N12, 0x47
    .byte W12
    .byte 0x4C
    .byte W12
    .byte 0x45, 0x30
    .byte N12, 0x47, 0x34
    .byte W12
    .byte 0x4C
    .byte W12
    .byte 0x43, 0x38
    .byte N12, 0x47, 0x34
    .byte W12
    .byte 0x4C, 0x38
    .byte W12
    .byte 0x40, 0x34
    .byte W12
    .byte 0x4C
    .byte W12
    .byte W12
    .byte 0x3E, 0x28
    .byte W12
    .byte 0x42, 0x30
    .byte W12
    .byte 0x45, 0x2C
    .byte W12
    .byte 0x42, 0x30
    .byte N12, 0x4A
    .byte W12
    .byte 0x47, 0x34
    .byte W12
    .byte 0x45
    .byte N12, 0x4E
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x40
    .byte N12, 0x43, 0x38
    .byte W12
    .byte 0x4A, 0x34
    .byte W12
    .byte 0x3E, 0x30
    .byte N12, 0x42, 0x34
    .byte W12
    .byte 0x4A
    .byte W12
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
    .byte GOTO
    .word .LBgmLoveEvent_Track5_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_BgmLoveEvent
gSong_BgmLoveEvent:
    .byte (.LBgmLoveEvent_TracksEnd - .LBgmLoveEvent_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LBgmLoveEvent_Tracks:
    .word .LBgmLoveEvent_Track1
    .word .LBgmLoveEvent_Track2
    .word .LBgmLoveEvent_Track3
    .word .LBgmLoveEvent_Track4
    .word .LBgmLoveEvent_Track5
.LBgmLoveEvent_TracksEnd:
