    .section .rodata

    .include "MPlayDef.s"

.LRecordSummerMemories_Track1:
    .byte VOL, 0x5F
    .byte KEYSH, 0x00
    .byte TEMPO, 0x28
    .byte VOICE, 0x13
    .byte PAN, 0x32
    .byte BEND
    .ifdef REGION_JP
    .byte 0x45
    .else
    .byte 0x42
    .endif
    .byte W96
.LRecordSummerMemories_Track1_Loop1:
    .byte W96
    .byte W96
    .byte W96
    .byte W18
    .byte N30, 0x4D, 0x7F
    .byte W48
    .byte N18
    .byte W18
    .byte N06
    .byte W06
    .byte 0x4F
    .byte W06
    .byte N48, 0x46
    .byte W60
    .byte N06, 0x43
    .byte W06
    .byte 0x46
    .byte W06
    .byte N12, 0x48
    .byte W12
    .byte N06, 0x46
    .byte W06
    .byte 0x48
    .byte W06
    .byte N18, 0x4A
    .byte W18
    .byte 0x4F
    .byte W18
    .byte N12, 0x4A
    .byte W12
    .byte N18, 0x48
    .byte W18
    .byte N24, 0x4D
    .byte W30
    .byte N18, 0x4B
    .byte W18
    .byte N12, 0x46
    .byte W12
    .byte N06
    .byte W06
    .byte 0x45, 0x7C
    .byte W06
    .byte 0x43, 0x74
    .byte W06
    .byte N18, 0x45, 0x7F
    .byte W18
    .byte 0x46
    .byte W18
    .byte N12, 0x48, 0x7C
    .byte W12
    .byte N18, 0x4A, 0x7F
    .byte W18
    .byte N30, 0x4D
    .byte W48
    .byte N18
    .byte W18
    .byte N06, 0x4D, 0x7C
    .byte W06
    .byte 0x4F, 0x74
    .byte W06
    .byte N48, 0x52, 0x7C
    .byte W60
    .byte N12, 0x4F, 0x7F
    .byte W12
    .byte 0x4D
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x48
    .byte W12
    .byte N06, 0x4A, 0x78
    .byte W06
    .byte N18, 0x46, 0x7F
    .byte W24
    .byte N06, 0x41
    .byte W06
    .byte 0x43
    .byte W06
    .byte N30, 0x46
    .byte W36
    .byte N06, 0x3E
    .byte W06
    .byte N12, 0x3F
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x46
    .byte W12
    .byte 0x48
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x4B
    .byte W12
    .byte N36, 0x4D
    .byte W36
    .byte N06, 0x4A, 0x7C
    .byte W06
    .byte 0x4B
    .byte W06
    .byte N36, 0x4D, 0x7F
    .byte W36
    .byte N06, 0x4A, 0x78
    .byte W06
    .byte 0x4B, 0x7C
    .byte W06
    .byte N12, 0x4D, 0x7F
    .byte W12
    .byte N06, 0x4B, 0x7C
    .byte W06
    .byte N48, 0x46, 0x7F
    .byte W54
    .byte N24, 0x48
    .byte W24
    .byte N36, 0x4A
    .byte W36
    .byte N06, 0x46, 0x74
    .byte W06
    .byte 0x48, 0x7C
    .byte W06
    .byte N36, 0x4A, 0x7F
    .byte W36
    .byte N06, 0x46, 0x78
    .byte W06
    .byte 0x48, 0x74
    .byte W06
    .byte N12, 0x46, 0x7F
    .byte W12
    .byte N06, 0x45, 0x78
    .byte W06
    .byte N18, 0x48, 0x7F
    .byte W30
    .byte N24, 0x4A
    .byte W24
    .byte 0x4B
    .byte W24
    .byte N36, 0x4D
    .byte W36
    .byte N06, 0x4A, 0x78
    .byte W06
    .byte 0x4B, 0x74
    .byte W06
    .byte N36, 0x4D, 0x7F
    .byte W36
    .byte N06, 0x4A, 0x78
    .byte W06
    .byte 0x4B, 0x74
    .byte W06
    .byte N12, 0x4D, 0x7F
    .byte W12
    .byte N06, 0x4B, 0x78
    .byte W06
    .byte N48, 0x46, 0x7F
    .byte W66
    .byte N12, 0x41
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x46
    .byte W12
    .byte 0x48
    .byte W12
    .byte 0x4A
    .byte W12
    .byte 0x4B
    .byte W12
    .byte 0x4D
    .byte W12
    .byte 0x46
    .byte W12
    .byte N24, 0x43
    .byte W24
    .byte 0x45
    .byte W24
    .byte N48, 0x46
    .byte W48
    .byte W48
    .byte GOTO
    .word .LRecordSummerMemories_Track1_Loop1
    .byte FINE

.LRecordSummerMemories_Track2:
    .byte VOL, 0x5F
    .byte KEYSH, 0x00
    .byte VOICE, 0x04
    .byte PAN, 0x50
    .byte N06, 0x41, 0x34
    .byte W06
    .byte 0x46, 0x30
    .byte W06
    .byte 0x41, 0x34
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41
    .byte W12
    .byte N06
    .byte W06
    .byte 0x48, 0x30
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte N12, 0x45, 0x34
    .byte W12
.LRecordSummerMemories_Track2_Loop1:
    .byte N06, 0x3F, 0x30
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43, 0x30
    .byte W12
    .byte N06, 0x3F
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x43, 0x30
    .byte W06
    .byte N12, 0x4B
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43, 0x2C
    .byte W12
    .byte N06, 0x41, 0x34
    .byte W06
    .byte 0x46, 0x30
    .byte W06
    .byte 0x41, 0x34
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41, 0x30
    .byte W12
    .byte N06, 0x41, 0x34
    .byte W06
    .byte 0x48, 0x30
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte N12, 0x45, 0x2C
    .byte W12
    .byte N06, 0x3F, 0x34
    .byte W06
    .byte 0x46
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43, 0x30
    .byte W12
    .byte N06, 0x41, 0x34
    .byte W06
    .byte 0x3C
    .byte W06
    .byte 0x3F
    .byte W06
    .byte N12, 0x43
    .byte W12
    .byte N06, 0x46
    .byte W06
    .byte N12, 0x48, 0x30
    .byte W12
    .byte N06, 0x4A
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41
    .byte W12
    .byte N06, 0x48, 0x30
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte N12, 0x48, 0x30
    .byte W12
    .byte N06, 0x45, 0x34
    .byte W06
    .byte N12, 0x41, 0x2C
    .byte W12
    .byte N06, 0x4B, 0x30
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x44, 0x34
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x43, 0x34
    .byte W06
    .byte N12, 0x3F, 0x30
    .byte W12
    .byte N06, 0x4B
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x44, 0x34
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x43, 0x34
    .byte W06
    .byte N12, 0x3F, 0x30
    .byte W12
    .byte N06, 0x4A
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43
    .byte W12
    .byte N06, 0x4D, 0x30
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte N12, 0x45, 0x34
    .byte W12
    .byte N06, 0x4B, 0x30
    .byte W06
    .byte 0x43, 0x34
    .byte W06
    .byte N18, 0x3F
    .byte W18
    .byte N06, 0x43
    .byte W06
    .byte 0x3F
    .byte W06
    .byte 0x41, 0x28
    .byte W06
    .byte N18, 0x41, 0x2C
    .byte W18
    .byte 0x43, 0x34
    .byte W18
    .byte N12, 0x45
    .byte W12
    .byte N06, 0x46
    .byte W06
    .byte 0x41, 0x30
    .byte W06
    .byte 0x3E, 0x34
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41
    .byte W12
    .byte N06, 0x48, 0x30
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte 0x41, 0x30
    .byte W06
    .byte N12, 0x48, 0x2C
    .byte W12
    .byte N06, 0x45, 0x30
    .byte W06
    .byte N12, 0x41, 0x28
    .byte W12
    .byte N06, 0x4B, 0x2C
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x44, 0x34
    .byte W06
    .byte N12, 0x4B, 0x2C
    .byte W12
    .byte N06, 0x43, 0x34
    .byte W06
    .byte N12, 0x3F
    .byte W12
    .byte N18, 0x41
    .byte W18
    .byte 0x43
    .byte W18
    .byte N12, 0x48, 0x30
    .byte W12
    .byte N06, 0x4A
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte 0x3E
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x4A
    .byte W06
    .byte N12, 0x46, 0x34
    .byte W12
    .byte N06
    .byte W06
    .byte 0x43
    .byte W06
    .byte 0x3F
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43, 0x30
    .byte W12
    .byte N06, 0x41, 0x2C
    .byte W06
    .byte 0x3C, 0x34
    .byte W06
    .byte 0x3F
    .byte W06
    .byte N12, 0x41
    .byte W12
    .byte N06, 0x43
    .byte W06
    .byte N12, 0x45, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte 0x3E
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41, 0x30
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte N12, 0x48, 0x30
    .byte W12
    .byte N06, 0x45, 0x34
    .byte W06
    .byte N12, 0x41, 0x30
    .byte W12
    .byte N06, 0x4B
    .byte W06
    .byte 0x48
    .byte W06
    .byte 0x44, 0x34
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x43, 0x34
    .byte W06
    .byte N12, 0x3F
    .byte W12
    .byte N18, 0x41, 0x2C
    .byte W18
    .byte 0x43, 0x30
    .byte W18
    .byte N12, 0x48, 0x2C
    .byte W12
    .byte N06, 0x4A, 0x30
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte 0x3E
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x4A, 0x34
    .byte W06
    .byte N12, 0x46, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte 0x3F
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x46
    .byte W06
    .byte N12, 0x43
    .byte W12
    .byte N06, 0x41, 0x28
    .byte W06
    .byte 0x3C, 0x34
    .byte W06
    .byte 0x3F
    .byte W06
    .byte N12, 0x41, 0x3C
    .byte W12
    .byte N06, 0x43
    .byte W06
    .byte N12, 0x45, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte 0x3E
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41
    .byte W12
    .byte N06, 0x48, 0x30
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte N12, 0x45, 0x34
    .byte W12
    .byte N06, 0x46
    .byte W06
    .byte 0x43
    .byte W06
    .byte 0x3F
    .byte W06
    .byte N12, 0x4B, 0x30
    .byte W12
    .byte N06, 0x46
    .byte W06
    .byte N18, 0x43
    .byte W18
    .byte N06, 0x3F, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x46
    .byte W12
    .byte N06, 0x3F
    .byte W06
    .byte N12, 0x43, 0x30
    .byte W12
    .byte N06, 0x4A
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x43, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte 0x41
    .byte W06
    .byte 0x3E
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41, 0x30
    .byte W12
    .byte N06, 0x4B
    .byte W06
    .byte 0x46, 0x34
    .byte W06
    .byte 0x43
    .byte W06
    .byte N12, 0x3F
    .byte W12
    .byte N06, 0x43
    .byte W06
    .byte N12, 0x45, 0x30
    .byte W12
    .byte N06, 0x41, 0x34
    .byte W06
    .byte 0x46
    .byte W06
    .byte 0x41
    .byte W06
    .byte N12, 0x4A, 0x30
    .byte W12
    .byte N06, 0x46, 0x34
    .byte W06
    .byte N12, 0x41, 0x30
    .byte W12
    .byte N06, 0x41, 0x34
    .byte W06
    .byte 0x48, 0x30
    .byte W06
    .byte 0x45, 0x34
    .byte W06
    .byte N12, 0x4D, 0x30
    .byte W12
    .byte N06, 0x48
    .byte W06
    .byte N12, 0x45, 0x38
    .byte W12
    .byte GOTO
    .word .LRecordSummerMemories_Track2_Loop1
    .byte FINE

.LRecordSummerMemories_Track3:
    .byte VOL, 0x5F
    .byte KEYSH, 0x00
    .byte VOICE, 0x0B
    .byte PAN, 0x1E
    .byte N48, 0x2E, 0x7F
    .byte W48
    .byte 0x2E, 0x64
    .byte W48
.LRecordSummerMemories_Track3_Loop1:
    .byte N48, 0x33, 0x64
    .byte W48
    .byte 0x27
    .byte W48
.LRecordSummerMemories_Track3_Pattern1:
    .byte N48, 0x2E, 0x64
    .byte W48
    .byte N48
    .byte W48
    .byte PEND
    .byte 0x35
    .byte W48
    .byte N24
    .byte W24
    .byte 0x29
    .byte W24
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern1
    .byte N96, 0x2E, 0x64
    .byte W96
.LRecordSummerMemories_Track3_Pattern2:
    .byte N48, 0x33, 0x64
    .byte W48
    .byte 0x32
    .byte W48
    .byte PEND
.LRecordSummerMemories_Track3_Pattern3:
    .byte N48, 0x30, 0x64
    .byte W48
    .byte 0x35
    .byte W48
    .byte PEND
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern1
    .byte N96, 0x2E, 0x64
    .byte W96
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern2
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern3
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern1
    .byte N96, 0x2E, 0x64
    .byte W96
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern2
    .byte N48, 0x30, 0x64
    .byte W48
    .byte 0x29
    .byte W48
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern1
    .byte N96, 0x2E, 0x64
    .byte W96
    .byte PATT
    .word .LRecordSummerMemories_Track3_Pattern2
    .byte N24, 0x30, 0x64
    .byte W24
    .byte 0x35
    .byte W24
    .byte N48, 0x2E
    .byte W48
    .byte N48
    .byte W48
    .byte GOTO
    .word .LRecordSummerMemories_Track3_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_RecordSummerMemories
gSong_RecordSummerMemories:
    .byte (.LRecordSummerMemories_TracksEnd - .LRecordSummerMemories_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordSummerMemories_Tracks:
    .word .LRecordSummerMemories_Track1
    .word .LRecordSummerMemories_Track2
    .word .LRecordSummerMemories_Track3
.LRecordSummerMemories_TracksEnd:
