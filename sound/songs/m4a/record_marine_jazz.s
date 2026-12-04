    .section .rodata

    .include "MPlayDef.s"

.LRecordMarineJazz_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x78
    .byte VOICE, 0x13
    .byte W01
    .byte PAN, 0x40
    .byte W01
    .byte W01
    .byte VOL, 0x5F
    .byte W21
.LRecordMarineJazz_Track1_Loop1:
    .byte TEMPO, 0x1B
    .byte W12
    .byte N48, 0x2B, 0x40
    .byte W80
    .byte 0x2A, 0x60
    .byte W04
    .byte W80
    .byte W03
    .byte N44, 0x29, 0x6C
    .byte W13
    .byte W30
    .byte W01
    .byte N42, 0x2E, 0x60
    .byte W42
    .byte N24, 0x27, 0x64
    .byte W23
    .byte W48
    .byte W03
    .byte N16, 0x2E, 0x58
    .byte W18
    .byte N36, 0x27, 0x64
    .byte W24
    .byte W03
    .byte W16
    .byte N32, 0x2C
    .byte W44
    .byte N10, 0x32, 0x5C
    .byte W21
    .byte N36, 0x2B, 0x58
    .byte W15
    .byte W28
    .byte N32, 0x28, 0x60
    .byte W36
    .byte W03
    .byte N36, 0x2D
    .byte W28
    .byte W01
    .byte W12
    .byte N21, 0x32, 0x58
    .byte W21
    .byte TIE, 0x2B
    .byte W60
    .byte W03
    .byte W48
    .byte W01
    .byte EOT
    .byte W04
    .byte N60, 0x2B, 0x50
    .byte W42
    .byte W01
    .byte W20
    .byte N80, 0x2A, 0x64
    .byte W76
    .byte W05
    .byte N54, 0x29, 0x6C
    .byte W56
    .byte N15, 0x2E, 0x54
    .byte W15
    .byte N44, 0x33, 0x60
    .byte W20
    .byte W24
    .byte W02
    .byte N48, 0x32, 0x50
    .byte W48
    .byte W01
    .byte N72, 0x27, 0x64
    .byte W21
    .byte W54
    .byte N18, 0x2C, 0x60
    .byte W19
    .byte N40, 0x26, 0x68
    .byte W23
    .byte W18
    .byte N68, 0x2B, 0x5C
    .byte W66
    .byte W01
    .byte N36, 0x24, 0x64
    .byte W11
    .byte W28
    .byte TIE, 0x26, 0x60
    .byte W68
    .byte W66
    .byte EOT
    .byte W15
    .byte N30, 0x34
    .byte W15
    .byte W16
    .byte N19, 0x34, 0x58
    .byte W20
    .byte N64, 0x2A, 0x68
    .byte W60
    .byte W10
    .byte N48, 0x29, 0x6C
    .byte W48
    .byte W01
    .byte N60, 0x2E, 0x64
    .byte W36
    .byte W01
    .byte W23
    .byte TIE, 0x27, 0x58
    .byte W72
    .byte W01
    .byte W52
    .byte EOT
    .byte W02
    .byte N48, 0x27, 0x68
    .byte W42
    .byte W09
    .byte N17, 0x2C
    .byte W19
    .byte N20, 0x26
    .byte W19
    .byte N60, 0x35, 0x64
    .byte W48
    .byte W01
    .byte W14
    .byte N44, 0x28, 0x5C
    .byte W44
    .byte N42, 0x2D, 0x60
    .byte W36
    .byte W02
    .byte W05
    .byte N22, 0x32, 0x5C
    .byte W23
    .byte N64, 0x2B, 0x44
    .byte W68
    .byte W48
    .byte GOTO
    .word .LRecordMarineJazz_Track1_Loop1
    .byte FINE

.LRecordMarineJazz_Track2:
    .byte KEYSH, 0x00
    .byte VOICE, 0x13
    .byte W01
    .byte PAN, 0x40
    .byte W01
    .byte W01
    .byte VOL, 0x5F
    .byte W21
.LRecordMarineJazz_Track2_Loop1:
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W80
    .byte W02
    .byte N66, 0x4E, 0x60
    .byte W14
    .byte W01
    .byte VOL, 0x59
    .byte W05
    .byte 0x52
    .byte W07
    .byte 0x48
    .byte W03
    .byte 0x43
    .byte W02
    .byte 0x3E
    .byte W03
    .byte 0x3B
    .byte W04
    .byte 0x32
    .byte W03
    .byte 0x2A
    .byte W05
    .byte 0x25
    .byte W07
    .byte 0x22
    .byte W03
    .byte 0x20
    .byte W03
    .byte 0x1F
    .byte W11
    .byte 0x25
    .byte W32
    .byte W02
    .byte 0x5F
    .byte W05
    .byte W19
    .byte N18, 0x56
    .byte W19
    .byte 0x51, 0x54
    .byte W10
    .byte VOL, 0x4D
    .byte W06
    .byte W04
    .byte N42, 0x4E, 0x44
    .byte W02
    .byte VOL, 0x3B
    .byte W06
    .byte 0x35
    .byte W06
    .byte W06
    .byte 0x2E
    .byte W06
    .byte 0x29
    .byte W06
    .byte W06
    .byte 0x1E
    .byte W06
    .byte 0x17
    .byte W06
    .byte 0x5F
    .byte W84
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W17
    .byte N48, 0x56, 0x54
    .byte W07
    .byte VOL, 0x4D
    .byte W06
    .byte 0x40
    .byte W06
    .byte 0x35
    .byte W06
    .byte 0x29
    .byte W06
    .byte 0x21
    .byte W06
    .byte 0x1D
    .byte W06
    .byte 0x5F
    .byte W36
    .byte W96
    .byte W96
    .byte W96
    .byte N52, 0x54, 0x4C
    .byte W06
    .byte VOL, 0x41
    .byte W06
    .byte 0x30
    .byte W06
    .byte 0x25
    .byte W06
    .byte 0x20
    .byte W06
    .byte 0x19
    .byte W06
    .byte 0x16
    .byte W06
    .byte 0x18
    .byte W12
    .byte 0x5F
    .byte W42
    .byte W96
    .byte W96
    .byte W96
    .byte W48
    .byte GOTO
    .word .LRecordMarineJazz_Track2_Loop1
    .byte FINE

.LRecordMarineJazz_Track3:
    .byte KEYSH, 0x00
    .byte VOICE, 0x13
    .byte W01
    .byte PAN, 0x40
    .byte W01
    .byte W01
    .byte VOL, 0x5F
    .byte W21
.LRecordMarineJazz_Track3_Loop1:
    .byte W12
    .byte N23, 0x3E, 0x7F
    .byte W24
    .byte W01
    .byte N06, 0x3E, 0x60
    .byte W07
    .byte N18, 0x42, 0x74
    .byte W06
    .byte N14, 0x45, 0x7F
    .byte W14
    .byte N11, 0x45, 0x7C
    .byte W07
    .byte N17, 0x3E, 0x5C
    .byte W06
    .byte N13, 0x43, 0x78
    .byte W15
    .byte N36, 0x45, 0x7F
    .byte W04
    .byte W16
    .byte N60, 0x3E, 0x78
    .byte W19
    .byte N22, 0x45, 0x60
    .byte W24
    .byte W01
    .byte N24, 0x4A, 0x44
    .byte W36
    .byte W06
    .byte 0x3F, 0x7F
    .byte W02
    .byte N08, 0x43
    .byte W08
    .byte N05, 0x43, 0x7C
    .byte W07
    .byte N06, 0x41
    .byte W08
    .byte N24, 0x43
    .byte W13
    .byte N28, 0x41, 0x7F
    .byte W14
    .byte N14, 0x3E, 0x78
    .byte W15
    .byte N24, 0x3C
    .byte N23, 0x41
    .byte W23
    .byte W01
    .byte N66, 0x3E, 0x68
    .byte N66, 0x41, 0x60
    .byte W68
    .byte N21, 0x3D, 0x7F
    .byte W01
    .byte 0x41, 0x70
    .byte W21
    .byte 0x41, 0x7C
    .byte N11, 0x48, 0x70
    .byte W05
    .byte W09
    .byte N07, 0x46, 0x7C
    .byte W07
    .byte N14, 0x3C
    .byte W01
    .byte N42, 0x48, 0x7F
    .byte W14
    .byte N11, 0x3C, 0x60
    .byte W13
    .byte N15, 0x46, 0x78
    .byte W16
    .byte N20, 0x41, 0x7C
    .byte N21, 0x45, 0x7F
    .byte W21
    .byte N42, 0x3F, 0x78
    .byte N22, 0x44, 0x7F
    .byte W15
    .byte W09
    .byte N18, 0x46, 0x78
    .byte W19
    .byte N24, 0x3E
    .byte N30, 0x43, 0x74
    .byte W24
    .byte W02
    .byte N11, 0x3E, 0x7F
    .byte W06
    .byte N08, 0x43, 0x78
    .byte W07
    .byte N40, 0x3D
    .byte N19, 0x41, 0x7C
    .byte W20
    .byte N20, 0x46, 0x7F
    .byte W09
    .byte W12
    .byte N21, 0x43, 0x74
    .byte W22
    .byte N22, 0x3F, 0x78
    .byte N22, 0x44
    .byte W22
    .byte N24, 0x44, 0x6C
    .byte N24, 0x49, 0x64
    .byte W24
    .byte W01
    .byte N66, 0x49, 0x68
    .byte W15
    .byte W56
    .byte N28, 0x3E, 0x78
    .byte W02
    .byte N10, 0x45, 0x7F
    .byte W10
    .byte N03, 0x46
    .byte W04
    .byte N04, 0x48, 0x78
    .byte W05
    .byte 0x4A, 0x7F
    .byte W05
    .byte 0x51, 0x74
    .byte W05
    .byte 0x4E, 0x7F
    .byte W06
    .byte 0x4F, 0x78
    .byte W03
    .byte W03
    .byte N05, 0x51, 0x74
    .byte W06
    .byte N04, 0x52, 0x70
    .byte W05
    .byte N06, 0x54, 0x78
    .byte W24
    .byte W01
    .byte N60, 0x41, 0x58
    .byte W36
    .byte W01
    .byte N30, 0x4A, 0x44
    .byte W20
    .byte W24
    .byte W01
    .byte N07, 0x43, 0x70
    .byte W01
    .byte 0x48, 0x7F
    .byte W07
    .byte N05, 0x46
    .byte W06
    .byte N06, 0x48, 0x7C
    .byte W05
    .byte N11, 0x46, 0x78
    .byte W08
    .byte N18, 0x48
    .byte W12
    .byte N15, 0x4B, 0x7C
    .byte W14
    .byte N10, 0x43, 0x78
    .byte N48, 0x4A
    .byte W12
    .byte N07, 0x43, 0x5C
    .byte W06
    .byte W03
    .byte N36, 0x46, 0x7F
    .byte W92
    .byte W01
    .byte W01
    .byte N13, 0x3D, 0x78
    .byte N23, 0x41
    .byte W13
    .byte N19, 0x42, 0x7C
    .byte W13
    .byte N15, 0x46, 0x74
    .byte W09
    .byte N07, 0x48, 0x68
    .byte W07
    .byte N08, 0x4D, 0x70
    .byte W09
    .byte 0x4B, 0x78
    .byte W08
    .byte 0x4D, 0x7F
    .byte W10
    .byte N09, 0x4B, 0x7C
    .byte W09
    .byte N07, 0x4D, 0x7F
    .byte W09
    .byte 0x4B, 0x78
    .byte W05
    .byte N18, 0x41
    .byte W03
    .byte N04, 0x4A, 0x7F
    .byte W05
    .byte 0x4B
    .byte W06
    .byte N05, 0x4A, 0x6C
    .byte W05
    .byte N07, 0x48, 0x74
    .byte W08
    .byte N68, 0x46
    .byte W15
    .byte N30, 0x44, 0x50
    .byte W32
    .byte N20, 0x42, 0x5C
    .byte W21
    .byte N36, 0x41, 0x7F
    .byte W01
    .byte N10, 0x45, 0x74
    .byte W03
    .byte W07
    .byte N07, 0x43, 0x78
    .byte W09
    .byte 0x45, 0x7F
    .byte W08
    .byte N08, 0x46, 0x70
    .byte W09
    .byte N36, 0x41, 0x44
    .byte N16, 0x48, 0x78
    .byte W17
    .byte TIE, 0x4A, 0x64
    .byte W24
    .byte W01
    .byte N16, 0x3C, 0x5C
    .byte W17
    .byte N72, 0x3E, 0x68
    .byte W04
    .byte W66
    .byte W01
    .byte EOT, 0x4A
    .byte W05
    .byte N66, 0x1F, 0x7C
    .byte W14
    .byte N09, 0x3E, 0x6C
    .byte W01
    .byte N12, 0x45, 0x7C
    .byte W08
    .byte N42, 0x3E, 0x78
    .byte W01
    .byte W07
    .byte N06, 0x43, 0x7F
    .byte W07
    .byte N05, 0x45
    .byte W06
    .byte N07, 0x43, 0x6C
    .byte W07
    .byte N06, 0x45, 0x70
    .byte W08
    .byte 0x43
    .byte W07
    .byte N28, 0x45, 0x7F
    .byte W24
    .byte N24, 0x3E, 0x6C
    .byte W07
    .byte N08, 0x45, 0x74
    .byte W07
    .byte N20, 0x46, 0x7F
    .byte W12
    .byte N08, 0x48, 0x74
    .byte W04
    .byte W05
    .byte N05, 0x49, 0x68
    .byte W04
    .byte N40, 0x4A, 0x6C
    .byte W06
    .byte N15, 0x48, 0x7F
    .byte W18
    .byte N03, 0x3F, 0x78
    .byte W04
    .byte N05, 0x43, 0x7C
    .byte W05
    .byte N03, 0x47, 0x7F
    .byte W04
    .byte N08, 0x48
    .byte W04
    .byte 0x4B
    .byte W05
    .byte N07, 0x4D, 0x78
    .byte W05
    .byte N12, 0x4F, 0x7C
    .byte W12
    .byte N13, 0x4F, 0x70
    .byte W07
    .byte N66, 0x43, 0x60
    .byte W08
    .byte N04, 0x4E, 0x70
    .byte W05
    .byte N03, 0x4F
    .byte W04
    .byte 0x52, 0x60
    .byte W04
    .byte N04, 0x54, 0x6C
    .byte W05
    .byte N10, 0x55
    .byte W11
    .byte N30, 0x56, 0x4C
    .byte W32
    .byte W01
    .byte N05, 0x3C, 0x40
    .byte N13, 0x41, 0x3C
    .byte W06
    .byte N08, 0x45, 0x78
    .byte W08
    .byte N06, 0x45, 0x70
    .byte N08, 0x48
    .byte W08
    .byte N06, 0x48, 0x7C
    .byte W01
    .byte N08, 0x4D, 0x78
    .byte W08
    .byte N09, 0x4D, 0x74
    .byte N11, 0x51
    .byte W12
    .byte N40, 0x51, 0x68
    .byte W76
    .byte N28, 0x3D, 0x78
    .byte W01
    .byte N11, 0x41, 0x7F
    .byte W11
    .byte N08, 0x41, 0x78
    .byte W08
    .byte W02
    .byte 0x3F, 0x7C
    .byte W08
    .byte N18, 0x41, 0x70
    .byte W11
    .byte N08, 0x3F, 0x7C
    .byte W09
    .byte N19, 0x3C, 0x74
    .byte N08, 0x40, 0x7F
    .byte W09
    .byte N10, 0x3B, 0x68
    .byte W10
    .byte N23, 0x3D, 0x7F
    .byte W05
    .byte N60, 0x1F, 0x78
    .byte W11
    .byte N19, 0x3F, 0x74
    .byte W09
    .byte N36, 0x41, 0x5C
    .byte W10
    .byte N24, 0x43, 0x6C
    .byte W12
    .byte W36
    .byte W02
    .byte N07, 0x3E, 0x70
    .byte N07, 0x43, 0x7C
    .byte W08
    .byte 0x41, 0x74
    .byte W08
    .byte N08, 0x48, 0x7C
    .byte W08
    .byte N19, 0x3D
    .byte N36, 0x41, 0x70
    .byte W21
    .byte N21, 0x46, 0x7F
    .byte W13
    .byte W08
    .byte N22, 0x3C, 0x68
    .byte N22, 0x44, 0x7C
    .byte W23
    .byte N64, 0x3F, 0x78
    .byte N64, 0x43, 0x68
    .byte W64
    .byte W01
    .byte W48
    .byte GOTO
    .word .LRecordMarineJazz_Track3_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_RecordMarineJazz
gSong_RecordMarineJazz:
    .byte (.LRecordMarineJazz_TracksEnd - .LRecordMarineJazz_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordMarineJazz_Tracks:
    .word .LRecordMarineJazz_Track1
    .word .LRecordMarineJazz_Track2
    .word .LRecordMarineJazz_Track3
.LRecordMarineJazz_TracksEnd:
