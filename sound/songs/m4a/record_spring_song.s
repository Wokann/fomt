    .section .rodata

    .include "MPlayDef.s"

.LRecordSpringSong_Track1:
    .byte VOL, 0x64
    .byte KEYSH, 0x00
    .byte TEMPO, 0x3C
    .byte VOICE, 0x2D
    .byte W03
.LRecordSpringSong_Track1_Block1:
    .byte N48, 0x53, 0x7F
    .byte W48
    .byte N24, 0x54
    .byte W24
    .byte PEND
.LRecordSpringSong_Track1_Pattern1:
    .byte N48, 0x56, 0x7F
    .byte W48
    .byte N24, 0x4F
    .byte W24
    .byte PEND
.LRecordSpringSong_Track1_Pattern2:
    .byte N24, 0x58, 0x7F
    .byte W24
    .byte 0x54
    .byte W24
    .byte 0x56
    .byte W24
    .byte PEND
    .byte N72, 0x53
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track1_Block1
.LRecordSpringSong_Track1_Pattern3:
    .byte N24, 0x56, 0x7F
    .byte W24
    .byte N48, 0x4F
    .byte W48
    .byte PEND
    .byte N24, 0x54
    .byte W24
    .byte 0x53
    .byte W24
    .byte 0x54
    .byte W24
    .byte N72, 0x56
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track1_Block1
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern1
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern2
    .byte N72, 0x53, 0x7F
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track1_Block1
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern3
    .byte N24, 0x54, 0x7F
    .byte W24
    .byte 0x53
    .byte W24
    .byte 0x51
    .byte W24
    .byte 0x4F
    .byte W72
.LRecordSpringSong_Track1_Pattern4:
    .byte N24, 0x4E, 0x7F
    .byte W48
    .byte N24
    .byte W24
    .byte PEND
.LRecordSpringSong_Track1_Pattern5:
    .byte N24, 0x4E, 0x7F
    .byte W24
    .byte 0x4F
    .byte W24
    .byte 0x51
    .byte W24
    .byte PEND
.LRecordSpringSong_Track1_Pattern6:
    .byte N48, 0x4F, 0x7F
    .byte W48
    .byte N24, 0x4C
    .byte W24
    .byte PEND
    .byte N72, 0x4A
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern4
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern5
    .byte N48, 0x53, 0x7F
    .byte W48
    .byte N24, 0x51
    .byte W24
    .byte N72, 0x4F
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern4
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern5
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern6
    .byte N72, 0x4A, 0x7F
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern4
    .byte PATT
    .word .LRecordSpringSong_Track1_Pattern5
    .byte N72, 0x4F, 0x7F
    .byte W72
    .byte N24
    .byte W72
    .byte GOTO
    .word .LRecordSpringSong_Track1_Block1
    .byte FINE

.LRecordSpringSong_Track2:
    .byte VOL, 0x64
    .byte KEYSH, 0x00
    .byte VOICE, 0x03
    .byte W03
.LRecordSpringSong_Track2_Loop1:
    .byte N72, 0x47, 0x34
    .byte W72
    .byte 0x4A
    .byte W72
    .byte N12, 0x4E, 0x28
    .byte W36
    .byte 0x4F, 0x24
    .byte W12
    .byte 0x4E, 0x28
    .byte W12
    .byte 0x4F
    .byte W12
    .byte N72, 0x4A, 0x3C
    .byte W72
    .byte 0x47, 0x34
    .byte W72
    .byte 0x4A, 0x38
    .byte W72
    .byte N12, 0x48, 0x34
    .byte W36
    .byte 0x4A, 0x38
    .byte W12
    .byte 0x48, 0x34
    .byte W12
    .byte 0x4A, 0x38
    .byte W12
    .byte N72, 0x47, 0x30
    .byte W72
    .byte N72
    .byte W72
    .byte 0x4A, 0x3C
    .byte W72
    .byte N12, 0x4E, 0x28
    .byte W36
    .byte 0x4F
    .byte W12
    .byte 0x4E
    .byte W12
    .byte 0x4F
    .byte W12
    .byte N72, 0x4A, 0x38
    .byte W72
    .byte 0x47, 0x30
    .byte W72
    .byte 0x4A, 0x38
    .byte W72
    .byte N12, 0x48, 0x30
    .byte W24
    .byte 0x47
    .byte W24
    .byte 0x45, 0x2C
    .byte W24
    .byte N72, 0x43, 0x30
    .byte W72
    .byte N12, 0x4A, 0x28
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x28
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x28
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x28
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x2C
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x28
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4F
    .byte W12
    .byte 0x51
    .byte W12
    .byte 0x4F, 0x1C
    .byte W12
    .byte 0x51, 0x20
    .byte W12
    .byte 0x4F
    .byte W12
    .byte 0x51
    .byte W12
.LRecordSpringSong_Track2_Pattern1:
    .byte N12, 0x4F, 0x20
    .byte W12
    .byte 0x51
    .byte W12
    .byte 0x4F
    .byte W12
    .byte 0x51
    .byte W12
    .byte 0x4F
    .byte W12
    .byte 0x51
    .byte W12
    .byte PEND
    .byte 0x4A, 0x2C
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x2C
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x2C
    .byte W12
    .byte 0x4C, 0x24
    .byte W12
.LRecordSpringSong_Track2_Pattern2:
    .byte N12, 0x4A, 0x2C
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x28
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte 0x4A, 0x2C
    .byte W12
    .byte 0x4C, 0x20
    .byte W12
    .byte PEND
    .byte PATT
    .word .LRecordSpringSong_Track2_Pattern1
    .byte PATT
    .word .LRecordSpringSong_Track2_Pattern1
    .byte PATT
    .word .LRecordSpringSong_Track2_Pattern2
    .byte PATT
    .word .LRecordSpringSong_Track2_Pattern2
    .byte PATT
    .word .LRecordSpringSong_Track2_Pattern1
    .byte PATT
    .word .LRecordSpringSong_Track2_Pattern1
    .byte N48, 0x51, 0x24
    .byte W48
    .byte N24, 0x4A, 0x2C
    .byte W24
    .byte N12, 0x54, 0x20
    .byte W24
    .byte 0x56, 0x1C
    .byte W24
    .byte 0x53, 0x20
    .byte W24
    .byte N72, 0x4F
    .byte W72
    .byte N12, 0x5B
    .byte W72
    .byte GOTO
    .word .LRecordSpringSong_Track2_Loop1
    .byte FINE

.LRecordSpringSong_Track3:
    .byte VOL, 0x64
    .byte KEYSH, 0x00
    .byte VOICE, 0x03
    .byte W03
.LRecordSpringSong_Track3_Block1:
    .byte N24, 0x37, 0x30
    .byte W24
    .byte 0x32, 0x34
    .byte W24
    .byte 0x3B, 0x30
    .byte W24
    .byte PEND
    .byte PATT
    .word .LRecordSpringSong_Track3_Block1
    .byte N24, 0x3C, 0x30
    .byte W24
    .byte 0x3B
    .byte W24
    .byte 0x39
    .byte W24
    .byte N72, 0x3B
    .byte W72
.LRecordSpringSong_Track3_Pattern1:
    .byte N24, 0x37, 0x30
    .byte W24
    .byte 0x32
    .byte W24
    .byte 0x3B
    .byte W24
    .byte PEND
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern1
    .byte N24, 0x3C, 0x30
    .byte W24
    .byte 0x40, 0x2C
    .byte W24
    .byte 0x39, 0x34
    .byte W24
    .byte N72, 0x3B, 0x30
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern1
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern1
.LRecordSpringSong_Track3_Pattern2:
    .byte N24, 0x3C, 0x34
    .byte W24
    .byte 0x3B
    .byte W24
    .byte 0x39, 0x30
    .byte W24
    .byte PEND
    .byte N72, 0x3B, 0x34
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern1
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern1
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern2
    .byte N72, 0x37, 0x30
    .byte W72
.LRecordSpringSong_Track3_Pattern3:
    .byte N24, 0x3E, 0x30
    .byte W24
    .byte 0x39, 0x34
    .byte W24
    .byte 0x39, 0x30
    .byte W24
    .byte PEND
.LRecordSpringSong_Track3_Pattern4:
    .byte N24, 0x3E, 0x30
    .byte W24
    .byte 0x39, 0x34
    .byte W24
    .byte 0x3E, 0x30
    .byte W24
    .byte PEND
    .byte N72, 0x3B
    .byte W72
    .byte 0x37
    .byte W72
.LRecordSpringSong_Track3_Pattern5:
    .byte N24, 0x3E, 0x30
    .byte W24
    .byte 0x39
    .byte W24
    .byte N24
    .byte W24
    .byte PEND
    .byte 0x3E
    .byte W24
    .byte 0x39, 0x34
    .byte W24
    .byte 0x3C
    .byte W24
    .byte N72, 0x3B, 0x30
    .byte W72
    .byte 0x37
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern5
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern4
    .byte N72, 0x3B, 0x34
    .byte W72
    .byte 0x37
    .byte W72
    .byte PATT
    .word .LRecordSpringSong_Track3_Pattern3
    .byte N24, 0x3E, 0x30
    .byte W24
    .byte 0x39, 0x34
    .byte W24
    .byte 0x36, 0x30
    .byte W24
    .byte 0x37
    .byte W24
    .byte 0x3B, 0x34
    .byte W24
    .byte 0x3E, 0x30
    .byte W24
    .byte 0x43, 0x34
    .byte W72
    .byte GOTO
    .word .LRecordSpringSong_Track3_Block1
    .byte FINE

    .align 2, 0
    .global gSong_RecordSpringSong
gSong_RecordSpringSong:
    .byte (.LRecordSpringSong_TracksEnd - .LRecordSpringSong_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordSpringSong_Tracks:
    .word .LRecordSpringSong_Track1
    .word .LRecordSpringSong_Track2
    .word .LRecordSpringSong_Track3
.LRecordSpringSong_TracksEnd:
