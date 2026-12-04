    .section .rodata

    .include "MPlayDef.s"

.LRecord64Memories_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x30
    .byte VOICE, 0x04
    .byte PAN, 0x40
    .byte VOL, 0x55
    .byte W24
.LRecord64Memories_Track1_Loop1:
    .byte N48, 0x3B, 0x64
    .byte W48
    .byte N15, 0x3C
    .byte W16
    .byte N07, 0x3B
    .byte W08
.LRecord64Memories_Track1_Pattern1:
    .byte N48, 0x39, 0x64
    .byte W48
    .byte N16, 0x37
    .byte W16
    .byte N08, 0x39
    .byte W08
    .byte PEND
.LRecord64Memories_Track1_Pattern2:
    .byte N08, 0x37, 0x64
    .byte W08
    .byte 0x36
    .byte W08
    .byte N40, 0x37
    .byte W48
    .byte N08
    .byte W08
    .byte PEND
.LRecord64Memories_Track1_Pattern3:
    .byte N24, 0x3A, 0x64
    .byte W24
    .byte 0x39
    .byte W24
    .byte 0x37
    .byte W24
    .byte PEND
.LRecord64Memories_Track1_Pattern4:
    .byte N48, 0x3B, 0x64
    .byte W48
    .byte N16, 0x3C
    .byte W16
    .byte N08, 0x3B
    .byte W08
    .byte PEND
.LRecord64Memories_Track1_Pattern5:
    .byte N08, 0x39, 0x64
    .byte W08
    .byte 0x37
    .byte W08
    .byte N32, 0x39
    .byte W32
    .byte N16, 0x37
    .byte W16
    .byte N08, 0x39
    .byte W08
    .byte PEND
    .byte N56, 0x37
    .byte W64
    .byte N08
    .byte W08
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern3
    .byte N48, 0x37, 0x64
    .byte W48
    .byte N22, 0x3E
    .byte W24
    .byte N16, 0x37
    .byte W16
    .byte N08, 0x36
    .byte W08
    .byte N24, 0x37
    .byte W24
    .byte 0x39
    .byte W24
    .byte N48, 0x37
    .byte W64
    .byte N08
    .byte W08
    .byte N24, 0x36
    .byte W24
    .byte 0x37
    .byte W24
    .byte 0x32
    .byte W24
    .byte N48, 0x37
    .byte W48
    .byte N24, 0x3E
    .byte W24
    .byte 0x41, 0x50
    .byte W24
    .byte 0x40, 0x5C
    .byte W24
    .byte 0x3E, 0x64
    .byte W24
    .byte N72, 0x40
    .byte W72
    .byte 0x43
    .byte W72
    .byte N48, 0x3B
    .byte W48
    .byte N16, 0x3C
    .byte W18
    .byte N08, 0x3B
    .byte W06
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern1
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern2
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern3
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern4
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern5
    .byte N56, 0x37, 0x64
    .byte W64
    .byte N10
    .byte W08
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern3
.LRecord64Memories_Track1_Pattern6:
    .byte N24, 0x37, 0x64
    .byte W24
    .byte 0x36
    .byte W24
    .byte 0x37
    .byte W24
    .byte PEND
    .byte N64, 0x3E
    .byte W72
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern6
    .byte N64, 0x34, 0x64
    .byte W72
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern6
    .byte N64, 0x3E, 0x64
    .byte W72
    .byte PATT
    .word .LRecord64Memories_Track1_Pattern6
    .byte N64, 0x34, 0x64
    .byte W64
    .byte N08, 0x36
    .byte W08
    .byte TIE, 0x37
    .byte W72
    .byte W48
    .byte EOT
    .byte W24
    .byte GOTO
    .word .LRecord64Memories_Track1_Loop1
    .byte FINE

.LRecord64Memories_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x3E
    .byte PAN, 0x40
    .byte VOL, 0x3E
    .byte W24
.LRecord64Memories_Track2_Loop1:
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
    .byte W60
    .byte W02
    .byte BEND, 0x35
    .byte W01
    .byte 0x19
    .byte W01
    .byte 0x00
    .byte W06
    .byte 0x11
    .byte W01
    .byte 0x17
    .byte W01
    .byte 0x19
    .byte N48, 0x4F, 0x64
    .byte W01
    .byte BEND, 0x20
    .byte W01
    .byte 0x23
    .byte W01
    .byte 0x28
    .byte W01
    .byte 0x2E
    .byte W01
    .byte 0x30
    .byte W01
    .byte 0x39
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x3F
    .byte W01
    .byte 0x40
    .byte W36
    .byte W03
    .byte N16, 0x4E
    .byte W16
    .byte N08, 0x4F
    .byte W06
    .byte BEND, 0x39
    .byte W01
    .byte 0x22
    .byte W01
    .byte 0x1D
    .byte N68, 0x4A
    .byte W02
    .byte BEND, 0x24
    .byte W01
    .byte 0x30
    .byte W01
    .byte 0x40
    .byte W60
    .byte W02
    .byte 0x38
    .byte W01
    .byte 0x1F
    .byte W01
    .byte 0x13
    .byte W01
    .byte 0x11
    .byte W01
    .byte 0x12
    .byte W01
    .byte 0x17
    .byte W01
    .byte 0x1F
    .byte N44, 0x4C
    .byte W01
    .byte BEND, 0x27
    .byte W01
    .byte 0x33
    .byte W01
    .byte 0x37
    .byte W01
    .byte 0x3D
    .byte W01
    .byte 0x40
    .byte W42
    .byte W01
    .byte N16
    .byte W16
    .byte N08, 0x4F
    .byte W07
    .byte BEND, 0x31
    .byte W01
    .byte 0x22
    .byte N24, 0x52
    .byte W02
    .byte BEND, 0x24
    .byte W01
    .byte 0x32
    .byte W01
    .byte 0x40
    .byte W20
    .byte N24, 0x51
    .byte W24
    .byte N22, 0x4F
    .byte W20
    .byte BEND, 0x3A
    .byte W01
    .byte 0x2A
    .byte W01
    .byte 0x22
    .byte W01
    .byte 0x1B
    .byte W01
    .byte 0x1B
    .byte N68
    .byte W01
    .byte BEND, 0x29
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x40
    .byte W64
    .byte 0x37
    .byte W01
    .byte 0x16
    .byte W01
    .byte 0x0C
    .byte W02
    .byte 0x0F
    .byte W01
    .byte 0x1F
    .byte N68, 0x56
    .byte W01
    .byte BEND, 0x30
    .byte W01
    .byte 0x39
    .byte W01
    .byte 0x3D
    .byte W01
    .byte 0x40
    .byte W64
    .byte 0x2C
    .byte W01
    .byte 0x21
    .byte W01
    .byte 0x1F
    .byte W02
    .byte N44, 0x58
    .byte W01
    .byte BEND, 0x21
    .byte W01
    .byte 0x22
    .byte W01
    .byte 0x27
    .byte W01
    .byte 0x30
    .byte W01
    .byte 0x35
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x40
    .byte W40
    .byte W01
    .byte N16, 0x56
    .byte W16
    .byte N08, 0x57
    .byte W08
    .byte N16, 0x58
    .byte W16
    .byte N08, 0x56
    .byte W08
    .byte N16, 0x54
    .byte W16
    .byte N08, 0x53
    .byte W08
    .byte N16, 0x51
    .byte W16
    .byte N08, 0x53
    .byte W06
    .byte BEND, 0x3D
    .byte W01
    .byte 0x2A
    .byte W01
    .byte 0x1F
    .byte N48, 0x4F
    .byte W01
    .byte BEND, 0x1C
    .byte W02
    .byte 0x1E
    .byte W01
    .byte 0x29
    .byte W01
    .byte 0x32
    .byte W01
    .byte 0x3A
    .byte W01
    .byte 0x3E
    .byte W01
    .byte 0x40
    .byte W40
    .byte N16, 0x4E
    .byte W16
    .byte N08, 0x4F
    .byte W05
    .byte BEND, 0x3E
    .byte W01
    .byte 0x33
    .byte W01
    .byte 0x22
    .byte W01
    .byte 0x20
    .byte N68, 0x4A
    .byte W02
    .byte BEND, 0x24
    .byte W01
    .byte 0x2E
    .byte W01
    .byte 0x31
    .byte W01
    .byte 0x38
    .byte W01
    .byte 0x3A
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x3E
    .byte W02
    .byte 0x40
    .byte W60
    .byte W02
    .byte N44, 0x4C
    .byte W48
    .byte N16
    .byte W16
    .byte N08, 0x4F
    .byte W05
    .byte BEND, 0x3E
    .byte W01
    .byte 0x34
    .byte W01
    .byte 0x26
    .byte W01
    .byte 0x1F
    .byte N24, 0x52
    .byte W02
    .byte BEND, 0x25
    .byte W01
    .byte 0x31
    .byte W01
    .byte 0x3E
    .byte W01
    .byte 0x40
    .byte W19
    .byte N24, 0x51
    .byte W19
    .byte BEND, 0x3C
    .byte W01
    .byte 0x2E
    .byte W01
    .byte 0x29
    .byte W01
    .byte 0x25
    .byte W01
    .byte 0x27
    .byte W01
    .byte 0x2A
    .byte N20, 0x4F
    .byte W01
    .byte BEND, 0x33
    .byte W01
    .byte 0x40
    .byte W22
    .byte N72
    .byte W68
    .byte W02
    .byte BEND, 0x30
    .byte W01
    .byte 0x28
    .byte W01
    .byte N68, 0x56
    .byte W02
    .byte BEND, 0x2C
    .byte W01
    .byte 0x30
    .byte W01
    .byte 0x34
    .byte W01
    .byte 0x3A
    .byte W01
    .byte 0x3F
    .byte W01
    .byte 0x40
    .byte W64
    .byte W01
    .byte N48, 0x58
    .byte W48
    .byte N16, 0x56
    .byte W16
    .byte N08, 0x57
    .byte W08
    .byte N16, 0x58
    .byte W16
    .byte N07, 0x56
    .byte W08
    .byte N16, 0x54
    .byte W16
    .byte N08, 0x53
    .byte W08
    .byte N16, 0x51
    .byte W16
    .byte N08, 0x53
    .byte W07
    .byte BEND, 0x3D
    .byte W01
    .byte 0x2B
    .byte TIE, 0x4F
    .byte W01
    .byte BEND, 0x22
    .byte W03
    .byte 0x28
    .byte W01
    .byte 0x30
    .byte W01
    .byte 0x38
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x3F
    .byte W01
    .byte 0x40
    .byte W60
    .byte W03
    .byte W48
    .byte EOT
    .byte W24
    .byte GOTO
    .word .LRecord64Memories_Track2_Loop1
    .byte FINE

.LRecord64Memories_Track3:
    .byte KEYSH, 0x00
    .byte VOICE, 0x43
    .byte PAN, 0x40
    .byte W24
.LRecord64Memories_Track3_Loop1:
    .byte VOL, 0x33
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte W72
    .byte N68, 0x5B, 0x7F
    .byte W72
    .byte N24, 0x5D
    .byte W24
    .byte 0x5B
    .byte W24
    .byte 0x5D
    .byte W24
    .byte N68, 0x5F
    .byte W72
    .byte N24, 0x60
    .byte W24
    .byte 0x5F
    .byte W24
    .byte N22, 0x5D
    .byte W24
    .byte N68, 0x5B
    .byte W72
    .byte N24, 0x5D
    .byte W24
    .byte 0x5B
    .byte W24
    .byte N22, 0x5D
    .byte W24
    .byte N72, 0x5F
    .byte W72
    .byte N48, 0x62
    .byte W48
    .byte N20, 0x5B
    .byte W24
    .byte VOL, 0x4E
    .byte N72
    .byte W72
    .byte 0x5A
    .byte W72
    .byte 0x5B
    .byte W72
    .byte 0x58
    .byte W72
    .byte 0x5B
    .byte W72
    .byte 0x5A
    .byte W72
    .byte 0x5B
    .byte W72
    .byte N72
    .byte W72
    .byte N72
    .byte W72
    .byte 0x5A
    .byte W72
    .byte 0x5B
    .byte W72
    .byte 0x58
    .byte W72
    .byte 0x5B
    .byte W72
    .byte 0x5A
    .byte W72
    .byte 0x5B
    .byte W72
    .byte N72
    .byte W72
    .byte TIE, 0x4F
    .byte W72
    .byte W48
    .byte EOT
    .byte W24
    .byte GOTO
    .word .LRecord64Memories_Track3_Loop1
    .byte FINE

.LRecord64Memories_Track4:
    .byte KEYSH, 0x00
    .byte VOICE, 0x04
    .byte PAN, 0x32
    .byte VOL, 0x4E
    .byte W24
.LRecord64Memories_Track4_Block1:
    .byte N48, 0x2B, 0x64
    .byte W16
    .byte N44, 0x32
    .byte W08
    .byte N48, 0x37
    .byte W48
    .byte PEND
.LRecord64Memories_Track4_Pattern1:
    .byte N48, 0x26, 0x64
    .byte W16
    .byte N44, 0x2D
    .byte W08
    .byte N48, 0x32
    .byte W48
    .byte PEND
    .byte N54, 0x28
    .byte W16
    .byte N44, 0x2F
    .byte W08
    .byte N48, 0x34
    .byte W48
    .byte N42, 0x24
    .byte W16
    .byte N44, 0x2B
    .byte W08
    .byte N48, 0x30
    .byte W40
    .byte N08, 0x2B
    .byte W08
    .byte PATT
    .word .LRecord64Memories_Track4_Block1
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern1
.LRecord64Memories_Track4_Pattern2:
    .byte N48, 0x28, 0x64
    .byte W16
    .byte N44, 0x2F
    .byte W08
    .byte N48, 0x34
    .byte W48
    .byte PEND
    .byte 0x24
    .byte W16
    .byte N44, 0x2B
    .byte W08
    .byte N48, 0x30
    .byte W40
    .byte N08, 0x2B
    .byte W08
.LRecord64Memories_Track4_Pattern3:
    .byte N44, 0x2B, 0x64
    .byte W16
    .byte 0x32
    .byte W08
    .byte N48, 0x37
    .byte W48
    .byte PEND
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern1
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern2
.LRecord64Memories_Track4_Pattern4:
    .byte N44, 0x24, 0x64
    .byte W16
    .byte 0x2B
    .byte W08
    .byte N48, 0x30
    .byte W40
    .byte N08, 0x2B
    .byte W08
    .byte PEND
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern3
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern1
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern2
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern4
    .byte PATT
    .word .LRecord64Memories_Track4_Block1
    .byte N42, 0x26, 0x64
    .byte W16
    .byte N44, 0x2D
    .byte W08
    .byte N48, 0x32
    .byte W48
    .byte N42, 0x28
    .byte W16
    .byte N44, 0x2F
    .byte W08
    .byte N48, 0x34
    .byte W48
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern4
    .byte N42, 0x2B, 0x64
    .byte W16
    .byte N44, 0x32
    .byte W08
    .byte N48, 0x37
    .byte W48
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern1
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern2
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern4
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern3
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern1
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern2
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern4
    .byte N36, 0x2B, 0x64
    .byte W16
    .byte 0x32
    .byte W08
    .byte N48, 0x37
    .byte W48
    .byte N42, 0x26
    .byte W16
    .byte N36, 0x2D
    .byte W08
    .byte N48, 0x32
    .byte W48
    .byte N36, 0x28
    .byte W16
    .byte 0x2F
    .byte W08
    .byte N48, 0x34
    .byte W48
    .byte N30, 0x24
    .byte W16
    .byte N44, 0x2B
    .byte W08
    .byte N48, 0x30
    .byte W40
    .byte N08, 0x2B
    .byte W08
.LRecord64Memories_Track4_Pattern5:
    .byte N44, 0x2B, 0x64
    .byte W16
    .byte N36, 0x32
    .byte W08
    .byte N48, 0x37
    .byte W48
    .byte PEND
    .byte PATT
    .word .LRecord64Memories_Track4_Pattern5
    .byte GOTO
    .word .LRecord64Memories_Track4_Block1
    .byte FINE

    .align 2, 0
    .global gSong_Record64Memories
gSong_Record64Memories:
    .byte (.LRecord64Memories_TracksEnd - .LRecord64Memories_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecord64Memories_Tracks:
    .word .LRecord64Memories_Track1
    .word .LRecord64Memories_Track2
    .word .LRecord64Memories_Track3
    .word .LRecord64Memories_Track4
.LRecord64Memories_TracksEnd:
