    .section .rodata

    .include "MPlayDef.s"

.LBgmMusicFestival_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x2B
    .byte W13
    .byte VOICE, 0x2A
    .byte W01
    .byte PAN, 0x40
    .byte W01
    .byte VOL, 0x64
    .byte W08
    .byte W01
.LBgmMusicFestival_Track1_Loop1:
    .byte N07, 0x35, 0x7F
    .byte W24
    .byte W24
    .byte W23
    .byte N07
    .byte W01
    .byte W24
    .byte W24
.LBgmMusicFestival_Track1_Pattern1:
    .byte W11
    .byte N06, 0x30, 0x7F
    .byte W12
    .byte N07, 0x35
    .byte W01
    .byte PEND
    .byte W24
    .byte W24
    .byte W23
    .byte N07
    .byte W01
    .byte W24
    .byte W24
    .byte PATT
    .word .LBgmMusicFestival_Track1_Pattern1
    .byte W24
    .byte W24
    .byte W23
    .byte N07, 0x32, 0x7F
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N06
    .byte W12
    .byte N07, 0x37
    .byte W01
    .byte W24
    .byte W24
    .byte W23
    .byte N22, 0x30
    .byte W01
    .byte W23
    .byte 0x32
    .byte W01
    .byte W23
    .byte 0x34
    .byte W01
    .byte W23
    .byte N07, 0x35
    .byte W01
    .byte W24
    .byte W24
    .byte W23
    .byte N07
    .byte W01
    .byte W24
    .byte W24
    .byte PATT
    .word .LBgmMusicFestival_Track1_Pattern1
    .byte W24
    .byte W24
    .byte W23
    .byte N07, 0x35, 0x7F
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N06
    .byte W12
    .byte N22, 0x39
    .byte W01
    .byte W23
    .byte 0x3C
    .byte W01
    .byte W23
    .byte 0x32
    .byte W01
    .byte W23
    .byte N44, 0x37
    .byte W01
    .byte W24
    .byte W23
    .byte N22, 0x30
    .byte W01
    .byte W23
    .byte N07, 0x35
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N06, 0x30
    .byte W12
    .byte N22, 0x35
    .byte W01
    .byte W23
    .byte 0x37
    .byte W01
    .byte W23
    .byte 0x39
    .byte W01
    .byte W23
    .byte N64, 0x3A
    .byte W01
    .byte W24
    .byte W24
    .byte W23
    .byte N54, 0x3B
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N07
    .byte W12
    .byte N54, 0x3C
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N07
    .byte W12
    .byte N44, 0x3D
    .byte W01
    .byte W24
    .byte W23
    .byte N17, 0x39
    .byte W01
    .byte W23
    .byte N54, 0x3A
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N07
    .byte W12
    .byte N54, 0x39
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N07
    .byte W12
    .byte N54, 0x37
    .byte W01
    .byte W24
    .byte W24
    .byte W11
    .byte N07
    .byte W12
    .byte N22, 0x30
    .byte W01
    .byte W23
    .byte 0x32
    .byte W01
    .byte W23
    .byte 0x34
    .byte W01
    .byte W23
    .byte N44, 0x35
    .byte W01
    .byte W24
    .byte W23
    .byte N22, 0x39
    .byte W01
    .byte W23
    .byte N44, 0x3A
    .byte W01
    .byte W24
    .byte W23
    .byte N22, 0x39
    .byte W01
    .byte W23
    .byte N44, 0x37
    .byte W01
    .byte W24
    .byte W23
    .byte N22, 0x3B
    .byte W01
    .byte W23
    .byte 0x3C
    .byte W01
    .byte W23
    .byte 0x30
    .byte W01
    .byte W23
    .byte 0x34
    .byte W01
    .byte W23
    .byte N44, 0x35
    .byte W01
    .byte W24
    .byte W23
    .byte N11, 0x37
    .byte W01
    .byte W11
    .byte 0x39
    .byte W12
    .byte N40, 0x3A
    .byte W01
    .byte W24
    .byte W23
    .byte N22
    .byte W01
    .byte W23
    .byte N44, 0x3C
    .byte W01
    .byte W24
    .byte W23
    .byte N22, 0x30
    .byte W01
    .byte W23
    .byte N44, 0x35
    .byte W01
    .byte W24
    .byte W24
    .byte W24
    .byte GOTO
    .word .LBgmMusicFestival_Track1_Loop1
    .byte FINE

.LBgmMusicFestival_Track2:
    .byte KEYSH, 0x00
    .byte W08
    .byte VOICE, 0x03
    .byte W01
    .byte PAN, 0x5A
    .byte W01
    .byte VOL, 0x42
    .byte W14
.LBgmMusicFestival_Track2_Loop1:
    .byte W24
    .byte N04, 0x45, 0x54
    .byte N04, 0x48
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x46
    .byte N04, 0x4A
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x45
    .byte N04, 0x48
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x46
    .byte N04, 0x4A
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x45
    .byte N04, 0x48
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x45
    .byte N04, 0x4A
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x46
    .byte N04, 0x4A
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte N17, 0x48, 0x40
    .byte N17, 0x4C
    .byte W24
    .byte 0x46
    .byte N17, 0x4A
    .byte W24
    .byte 0x48
    .byte N17, 0x4C
    .byte W24
    .byte W24
    .byte N04, 0x45, 0x54
    .byte N04, 0x48
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x46
    .byte N04, 0x4A
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x45
    .byte N04, 0x48
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x46
    .byte N04, 0x4A
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x45
    .byte N04, 0x48
    .byte W24
    .byte 0x4A
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x46
    .byte N04, 0x4A
    .byte W24
    .byte 0x48
    .byte N04, 0x4C
    .byte W24
    .byte W24
    .byte 0x45
    .byte N04, 0x48
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte 0x45
    .byte N04, 0x48
    .byte W24
    .byte N04
    .byte N04, 0x4D
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte GOTO
    .word .LBgmMusicFestival_Track2_Loop1
    .byte FINE

.LBgmMusicFestival_Track3:
    .byte KEYSH, 0x00
    .byte VOICE, 0x02
    .byte VOL, 0x48
    .byte PAN, 0x50
    .byte N21, 0x48, 0x30
    .byte W23
    .byte VOL, 0x3C
    .byte W01
.LBgmMusicFestival_Track3_Loop1:
    .byte VOL, 0x3E
    .byte N23, 0x48, 0x30
    .byte W02
    .byte VOL, 0x3E
    .byte W01
    .byte 0x3F
    .byte W01
    .byte 0x41
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x43
    .byte W01
    .byte 0x44
    .byte W02
    .byte 0x46
    .byte W02
    .byte 0x46
    .byte W01
    .byte 0x47
    .byte W02
    .byte 0x48
    .byte W01
    .byte 0x49
    .byte W02
    .byte 0x4A
    .byte W01
    .byte 0x4A
    .byte W03
    .byte 0x4B
    .byte N23, 0x4D, 0x34
    .byte W01
    .byte VOL, 0x4C
    .byte W03
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W05
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W04
    .byte 0x50
    .byte W01
    .byte 0x51
    .byte W05
    .byte 0x51
    .byte W02
    .byte 0x52
    .byte W01
    .byte N23, 0x54, 0x30
    .byte W01
    .byte W03
    .byte VOL, 0x53
    .byte W01
    .byte 0x54
    .byte W06
    .byte 0x55
    .byte W01
    .byte 0x55
    .byte W09
    .byte 0x56
    .byte W03
    .byte N32, 0x52, 0x34
    .byte W01
    .byte W24
.LBgmMusicFestival_Track3_Pattern1:
    .byte W11
    .byte N11, 0x51, 0x30
    .byte W12
    .byte N23, 0x4F
    .byte W01
    .byte PEND
    .byte VOL, 0x54
    .byte W06
    .byte 0x53
    .byte W01
    .byte 0x52
    .byte W04
    .byte 0x51
    .byte W01
    .byte 0x51
    .byte W03
    .byte 0x4F
    .byte W02
    .byte 0x4E
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4A
    .byte W02
    .byte N23, 0x51, 0x34
    .byte W01
    .byte VOL, 0x4D
    .byte W01
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W01
    .byte 0x51
    .byte W02
    .byte 0x52
    .byte W03
    .byte 0x53
    .byte W01
    .byte 0x54
    .byte W04
    .byte 0x55
    .byte W01
    .byte 0x55
    .byte W06
    .byte 0x56
    .byte W03
    .byte N23, 0x4D, 0x30
    .byte W01
    .byte W23
    .byte 0x48, 0x28
    .byte W01
    .byte W23
    .byte N44, 0x4A, 0x30
    .byte W01
    .byte W06
    .byte VOL, 0x54
    .byte W06
    .byte 0x53
    .byte W01
    .byte 0x52
    .byte W06
    .byte 0x51
    .byte W01
    .byte 0x51
    .byte W04
    .byte 0x50
    .byte W01
    .byte 0x4F
    .byte W03
    .byte 0x4D
    .byte W03
    .byte 0x4D
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4A
    .byte W02
    .byte 0x49
    .byte W01
    .byte 0x47
    .byte W01
    .byte 0x46
    .byte W01
    .byte 0x46
    .byte W01
    .byte 0x44
    .byte W08
    .byte 0x54
    .byte N11, 0x4C, 0x28
    .byte W01
    .byte W11
    .byte 0x4A, 0x24
    .byte W12
    .byte N23, 0x48, 0x30
    .byte W01
    .byte VOL, 0x46
    .byte W01
    .byte 0x47
    .byte W02
    .byte 0x49
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x4C
    .byte W02
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W03
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W02
    .byte 0x50
    .byte W01
    .byte 0x51
    .byte W04
    .byte 0x51
    .byte W01
    .byte 0x52
    .byte W01
    .byte N23, 0x4D, 0x34
    .byte W01
    .byte W04
    .byte VOL, 0x53
    .byte W03
    .byte 0x54
    .byte W16
    .byte N21, 0x54, 0x30
    .byte W01
    .byte W23
    .byte N32
    .byte W01
    .byte W24
    .byte W11
    .byte N11, 0x52
    .byte W12
    .byte 0x51
    .byte W01
    .byte W11
    .byte 0x4F, 0x28
    .byte W12
    .byte N23, 0x4D
    .byte W01
    .byte W23
    .byte N11, 0x4F
    .byte W01
.LBgmMusicFestival_Track3_Pattern2:
    .byte W11
    .byte N11, 0x4D, 0x28
    .byte W12
    .byte 0x4C
    .byte W01
    .byte PEND
    .byte W11
    .byte 0x4D, 0x24
    .byte W12
    .byte N44, 0x4F, 0x28
    .byte W01
    .byte W15
    .byte VOL, 0x53
    .byte W06
    .byte 0x51
    .byte W03
    .byte 0x4F
    .byte W02
    .byte 0x4D
    .byte W03
    .byte 0x4C
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x46
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x3F
    .byte W10
    .byte 0x4F
    .byte N21, 0x48, 0x30
    .byte W01
    .byte W23
    .byte VOL, 0x46
    .byte N23
    .byte W01
    .byte VOL, 0x46
    .byte W02
    .byte 0x49
    .byte W04
    .byte 0x4C
    .byte W06
    .byte 0x4F
    .byte W05
    .byte 0x51
    .byte W05
    .byte 0x52
    .byte W01
    .byte N23, 0x4D, 0x34
    .byte W01
    .byte W02
    .byte VOL, 0x53
    .byte W02
    .byte 0x54
    .byte W19
    .byte N23, 0x54, 0x30
    .byte W01
    .byte W23
    .byte N32, 0x52
    .byte W01
    .byte W24
    .byte PATT
    .word .LBgmMusicFestival_Track3_Pattern1
    .byte W04
    .byte VOL, 0x4E
    .byte W06
    .byte 0x4D
    .byte W03
    .byte 0x4A
    .byte W03
    .byte 0x48
    .byte W02
    .byte 0x45
    .byte W02
    .byte 0x41
    .byte W03
    .byte N23, 0x51, 0x34
    .byte W01
    .byte W01
    .byte VOL, 0x47
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x4C
    .byte W03
    .byte 0x4E
    .byte W04
    .byte 0x51
    .byte W08
    .byte 0x53
    .byte W03
    .byte N23, 0x4D, 0x30
    .byte W01
    .byte W23
    .byte 0x48, 0x28
    .byte W01
    .byte W23
    .byte N44, 0x4A, 0x30
    .byte W01
    .byte W12
    .byte VOL, 0x53
    .byte W06
    .byte 0x51
    .byte W05
    .byte 0x4F
    .byte W01
    .byte W05
    .byte 0x4D
    .byte W02
    .byte 0x4B
    .byte W02
    .byte 0x4A
    .byte W03
    .byte 0x46
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x3E
    .byte W07
    .byte 0x51
    .byte N11, 0x4C, 0x28
    .byte W01
    .byte W11
    .byte 0x4A, 0x24
    .byte W12
    .byte VOL, 0x41
    .byte N23, 0x48, 0x30
    .byte W01
    .byte VOL, 0x42
    .byte W02
    .byte 0x44
    .byte W02
    .byte 0x46
    .byte W02
    .byte 0x47
    .byte W04
    .byte 0x4A
    .byte W03
    .byte 0x4C
    .byte W04
    .byte 0x4D
    .byte W05
    .byte 0x4F
    .byte W01
    .byte N23, 0x4D
    .byte W01
    .byte W03
    .byte VOL, 0x51
    .byte W06
    .byte 0x52
    .byte W14
    .byte N23, 0x48, 0x28
    .byte W01
    .byte W23
    .byte N32, 0x51, 0x34
    .byte W01
    .byte W24
    .byte W11
    .byte N11, 0x4F, 0x28
    .byte W12
    .byte 0x4D
    .byte W01
    .byte W11
    .byte 0x4C, 0x24
    .byte W12
    .byte N80, 0x4D, 0x30
    .byte W01
    .byte W15
    .byte VOL, 0x51
    .byte W09
    .byte W05
    .byte 0x51
    .byte W07
    .byte 0x51
    .byte W10
    .byte 0x50
    .byte W02
    .byte W04
    .byte 0x4E
    .byte W05
    .byte 0x4D
    .byte W04
    .byte 0x4A
    .byte W03
    .byte 0x49
    .byte W02
    .byte 0x47
    .byte W02
    .byte 0x45
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x40
    .byte W02
    .byte 0x3E
    .byte W02
    .byte 0x3C
    .byte W02
    .byte 0x39
    .byte W18
    .byte W23
    .byte 0x48
    .byte N11
    .byte W01
    .byte W11
    .byte 0x4C, 0x28
    .byte W12
    .byte VOL, 0x3E
    .byte N23, 0x4A, 0x34
    .byte W01
    .byte W01
    .byte VOL, 0x40
    .byte W03
    .byte 0x42
    .byte W02
    .byte 0x42
    .byte W03
    .byte 0x44
    .byte W05
    .byte 0x46
    .byte W09
    .byte 0x47
    .byte N23, 0x4C
    .byte W01
    .byte W01
    .byte VOL, 0x48
    .byte W08
    .byte 0x4A
    .byte W11
    .byte 0x4B
    .byte W03
    .byte N23, 0x4D
    .byte W01
    .byte W23
    .byte N32, 0x4F, 0x38
    .byte W01
    .byte W24
    .byte W11
    .byte N11, 0x4D, 0x30
    .byte W09
    .byte VOL, 0x4A
    .byte W03
    .byte N11, 0x4C, 0x28
    .byte W01
    .byte VOL, 0x49
    .byte W05
    .byte 0x47
    .byte W05
    .byte 0x46
    .byte W01
    .byte 0x45
    .byte N11, 0x4D, 0x24
    .byte W02
    .byte VOL, 0x44
    .byte W03
    .byte 0x42
    .byte W04
    .byte 0x3E
    .byte W03
    .byte 0x3B
    .byte N23, 0x51, 0x30
    .byte W01
    .byte VOL, 0x3C
    .byte W03
    .byte 0x3F
    .byte W04
    .byte 0x42
    .byte W03
    .byte 0x44
    .byte W03
    .byte 0x46
    .byte W06
    .byte 0x47
    .byte W04
    .byte N11, 0x52, 0x28
    .byte W01
    .byte W01
    .byte VOL, 0x49
    .byte W09
    .byte 0x4A
    .byte W01
    .byte N11, 0x51
    .byte W12
    .byte 0x4F
    .byte W01
    .byte W11
    .byte 0x51
    .byte W12
    .byte N23, 0x4F, 0x34
    .byte W01
    .byte W18
    .byte VOL, 0x4A
    .byte W05
    .byte N23, 0x4D, 0x30
    .byte W01
    .byte W03
    .byte VOL, 0x49
    .byte W13
    .byte 0x47
    .byte W02
    .byte 0x46
    .byte W05
    .byte N23, 0x4C, 0x28
    .byte W01
    .byte W03
    .byte VOL, 0x45
    .byte W04
    .byte 0x43
    .byte W04
    .byte 0x42
    .byte W03
    .byte 0x40
    .byte W05
    .byte 0x3E
    .byte W04
    .byte N11, 0x4A
    .byte W01
    .byte W01
    .byte VOL, 0x3D
    .byte W03
    .byte 0x3F
    .byte W03
    .byte 0x41
    .byte W01
    .byte 0x42
    .byte W03
    .byte 0x43
    .byte N11, 0x4C
    .byte W03
    .byte VOL, 0x44
    .byte W06
    .byte 0x46
    .byte W03
    .byte N11, 0x4D, 0x2C
    .byte W01
    .byte W08
    .byte VOL, 0x47
    .byte W02
    .byte 0x48
    .byte W01
    .byte N11, 0x4F, 0x30
    .byte W12
    .byte 0x51
    .byte W01
    .byte W11
    .byte 0x52, 0x34
    .byte W12
    .byte N23, 0x51
    .byte W01
    .byte W23
    .byte 0x4F
    .byte W01
    .byte W23
    .byte N21, 0x4D, 0x30
    .byte W01
    .byte W23
    .byte N23, 0x4D, 0x34
    .byte W01
    .byte W23
    .byte N11, 0x4F, 0x30
    .byte W01
    .byte PATT
    .word .LBgmMusicFestival_Track3_Pattern2
    .byte W11
    .byte N11, 0x4D, 0x28
    .byte W12
    .byte N36, 0x4F, 0x34
    .byte W01
    .byte W04
    .byte VOL, 0x47
    .byte W10
    .byte 0x46
    .byte W05
    .byte 0x44
    .byte W04
    .byte 0x42
    .byte W01
    .byte W02
    .byte 0x3F
    .byte W02
    .byte 0x3C
    .byte W02
    .byte 0x39
    .byte W02
    .byte 0x36
    .byte W15
    .byte 0x50
    .byte N11, 0x51, 0x30
    .byte W01
    .byte W11
    .byte 0x52, 0x34
    .byte W12
    .byte VOL, 0x56
    .byte N23, 0x54, 0x38
    .byte W01
    .byte W23
    .byte 0x51, 0x34
    .byte W01
    .byte W23
    .byte 0x4D
    .byte W01
    .byte W23
    .byte 0x4A, 0x30
    .byte W01
    .byte W23
    .byte 0x4C, 0x34
    .byte W01
    .byte W23
    .byte 0x4D, 0x30
    .byte W01
    .byte W23
    .byte 0x4F
    .byte W01
    .byte W23
    .byte N11, 0x51, 0x34
    .byte W01
    .byte W11
    .byte 0x4F
    .byte W12
    .byte 0x4D
    .byte W01
    .byte W11
    .byte 0x4F, 0x30
    .byte W12
    .byte N23, 0x4D, 0x34
    .byte W01
    .byte W05
    .byte VOL, 0x56
    .byte W08
    .byte 0x55
    .byte W04
    .byte 0x53
    .byte W03
    .byte 0x51
    .byte W01
    .byte 0x4E
    .byte W02
    .byte N19, 0x4C, 0x30
    .byte W01
    .byte W01
    .byte VOL, 0x4D
    .byte W03
    .byte 0x4A
    .byte W03
    .byte 0x47
    .byte W16
    .byte 0x51
    .byte N23, 0x48, 0x38
    .byte W01
    .byte W23
    .byte VOL, 0x46
    .byte N23, 0x54, 0x34
    .byte W01
    .byte VOL, 0x47
    .byte W02
    .byte 0x49
    .byte W02
    .byte 0x4A
    .byte W04
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W04
    .byte 0x4F
    .byte W02
    .byte 0x50
    .byte W05
    .byte 0x51
    .byte W03
    .byte N23, 0x56, 0x30
    .byte W01
    .byte W03
    .byte VOL, 0x53
    .byte W08
    .byte 0x55
    .byte W11
    .byte 0x56
    .byte W01
    .byte N21, 0x57, 0x28
    .byte W01
    .byte W23
    .byte N23, 0x57, 0x30
    .byte W01
    .byte W23
    .byte N11, 0x56
    .byte W01
    .byte W11
    .byte 0x54
    .byte W12
    .byte N23, 0x52
    .byte W01
    .byte W07
    .byte VOL, 0x54
    .byte W04
    .byte 0x52
    .byte W05
    .byte 0x50
    .byte W03
    .byte 0x4E
    .byte W01
    .byte 0x4D
    .byte W02
    .byte 0x4C
    .byte W01
    .byte N23, 0x51, 0x34
    .byte W01
    .byte VOL, 0x49
    .byte W03
    .byte 0x4C
    .byte W02
    .byte 0x4D
    .byte W03
    .byte 0x4F
    .byte W07
    .byte 0x52
    .byte W04
    .byte 0x54
    .byte W04
    .byte N23, 0x52, 0x30
    .byte W01
    .byte W23
    .byte 0x4F
    .byte W01
    .byte W23
    .byte N36, 0x4D
    .byte W01
    .byte W08
    .byte VOL, 0x55
    .byte W09
    .byte 0x54
    .byte W02
    .byte 0x53
    .byte W01
    .byte 0x52
    .byte W04
    .byte W01
    .byte 0x4F
    .byte W04
    .byte 0x4C
    .byte W01
    .byte 0x4A
    .byte W02
    .byte 0x48
    .byte W02
    .byte 0x44
    .byte W01
    .byte 0x41
    .byte W02
    .byte 0x3C
    .byte W10
    .byte N21, 0x48
    .byte W01
    .byte W24
    .byte GOTO
    .word .LBgmMusicFestival_Track3_Loop1
    .byte FINE

.LBgmMusicFestival_Track4:
    .byte KEYSH, 0x00
    .byte VOICE, 0x02
    .byte VOL, 0x48
    .byte PAN, 0x50
    .byte N21, 0x3C, 0x50
    .byte W23
    .byte VOL, 0x3C
    .byte W01
.LBgmMusicFestival_Track4_Loop1:
    .byte VOL, 0x3E
    .byte N23, 0x3C, 0x50
    .byte W02
    .byte VOL, 0x3E
    .byte W01
    .byte 0x3F
    .byte W01
    .byte 0x41
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x43
    .byte W01
    .byte 0x44
    .byte W02
    .byte 0x46
    .byte W02
    .byte 0x46
    .byte W01
    .byte 0x47
    .byte W02
    .byte 0x48
    .byte W01
    .byte 0x49
    .byte W02
    .byte 0x4A
    .byte W01
    .byte 0x4A
    .byte W03
    .byte 0x4B
    .byte W01
    .byte 0x4C
    .byte N23, 0x41, 0x58
    .byte W03
    .byte VOL, 0x4D
    .byte W01
    .byte 0x4D
    .byte W05
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W04
    .byte 0x50
    .byte W01
    .byte 0x51
    .byte W05
    .byte 0x51
    .byte W02
    .byte 0x52
    .byte W02
    .byte N23, 0x48, 0x50
    .byte W03
    .byte VOL, 0x53
    .byte W01
    .byte 0x54
    .byte W06
    .byte 0x55
    .byte W01
    .byte 0x55
    .byte W09
    .byte 0x56
    .byte W04
    .byte N32, 0x46, 0x4C
    .byte W24
    .byte W12
    .byte N11, 0x45, 0x50
    .byte W12
    .byte VOL, 0x54
    .byte N23, 0x43
    .byte W06
    .byte VOL, 0x53
    .byte W01
    .byte 0x52
    .byte W04
    .byte 0x51
    .byte W01
    .byte 0x51
    .byte W03
    .byte 0x4F
    .byte W02
    .byte 0x4E
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4A
    .byte W03
    .byte 0x4D
    .byte N23, 0x45, 0x4C
    .byte W01
    .byte VOL, 0x4E
    .byte W01
    .byte 0x4F
    .byte W01
    .byte 0x51
    .byte W02
    .byte 0x52
    .byte W03
    .byte 0x53
    .byte W01
    .byte 0x54
    .byte W04
    .byte 0x55
    .byte W01
    .byte 0x55
    .byte W06
    .byte 0x56
    .byte W04
    .byte N23, 0x41, 0x50
    .byte W24
    .byte 0x3C, 0x4C
    .byte W24
    .byte N44, 0x3E, 0x3C
    .byte W06
    .byte VOL, 0x54
    .byte W06
    .byte 0x53
    .byte W01
    .byte 0x52
    .byte W06
    .byte 0x51
    .byte W01
    .byte 0x51
    .byte W04
    .byte 0x50
    .byte W01
    .byte 0x4F
    .byte W03
    .byte 0x4D
    .byte W03
    .byte 0x4D
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4A
    .byte W02
    .byte 0x49
    .byte W01
    .byte 0x47
    .byte W01
    .byte 0x46
    .byte W01
    .byte 0x46
    .byte W01
    .byte 0x44
    .byte W08
    .byte 0x54
    .byte W01
    .byte N11, 0x40, 0x4C
    .byte W12
    .byte 0x3E, 0x48
    .byte W12
    .byte VOL, 0x46
    .byte N23, 0x3C, 0x50
    .byte W01
    .byte VOL, 0x47
    .byte W02
    .byte 0x49
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x4C
    .byte W02
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W03
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W02
    .byte 0x50
    .byte W01
    .byte 0x51
    .byte W04
    .byte 0x51
    .byte W01
    .byte 0x52
    .byte W02
    .byte N23, 0x41, 0x58
    .byte W04
    .byte VOL, 0x53
    .byte W03
    .byte 0x54
    .byte W17
    .byte N21, 0x48, 0x50
    .byte W24
    .byte N32, 0x48, 0x4C
    .byte W24
    .byte W12
    .byte N11, 0x46, 0x50
    .byte W12
    .byte 0x45
    .byte W12
    .byte 0x43, 0x4C
    .byte W12
    .byte N23, 0x41, 0x58
    .byte W24
    .byte N11, 0x43, 0x4C
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x41, 0x48
    .byte W12
    .byte N44, 0x43, 0x50
    .byte W15
    .byte VOL, 0x53
    .byte W06
    .byte 0x51
    .byte W03
    .byte 0x4F
    .byte W02
    .byte 0x4D
    .byte W03
    .byte 0x4C
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x46
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x3F
    .byte W10
    .byte 0x4F
    .byte W01
    .byte N21, 0x3C
    .byte W23
    .byte VOL, 0x46
    .byte W01
    .byte 0x46
    .byte N23
    .byte W02
    .byte VOL, 0x49
    .byte W04
    .byte 0x4C
    .byte W06
    .byte 0x4F
    .byte W05
    .byte 0x51
    .byte W05
    .byte 0x52
    .byte W02
    .byte N23, 0x41, 0x58
    .byte W02
    .byte VOL, 0x53
    .byte W02
    .byte 0x54
    .byte W20
    .byte N23, 0x48, 0x48
    .byte W24
    .byte N32, 0x46, 0x5C
    .byte W24
    .byte W12
    .byte N11, 0x45, 0x50
    .byte W12
    .byte N23, 0x43
    .byte W04
    .byte VOL, 0x4E
    .byte W06
    .byte 0x4D
    .byte W03
    .byte 0x4A
    .byte W03
    .byte 0x48
    .byte W02
    .byte 0x45
    .byte W02
    .byte 0x41
    .byte W04
    .byte N23, 0x45, 0x58
    .byte W01
    .byte VOL, 0x47
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x4C
    .byte W03
    .byte 0x4E
    .byte W04
    .byte 0x51
    .byte W08
    .byte 0x53
    .byte W04
    .byte N23, 0x41, 0x50
    .byte W24
    .byte 0x3C, 0x4C
    .byte W24
    .byte N44, 0x3E, 0x44
    .byte W12
    .byte VOL, 0x53
    .byte W06
    .byte 0x51
    .byte W05
    .byte 0x4F
    .byte W01
    .byte W05
    .byte 0x4D
    .byte W02
    .byte 0x4B
    .byte W02
    .byte 0x4A
    .byte W03
    .byte 0x46
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x3E
    .byte W07
    .byte 0x51
    .byte W01
    .byte N11, 0x40, 0x4C
    .byte W12
    .byte 0x3E, 0x48
    .byte W11
    .byte VOL, 0x41
    .byte W01
    .byte 0x42
    .byte N23, 0x3C, 0x50
    .byte W02
    .byte VOL, 0x44
    .byte W02
    .byte 0x46
    .byte W02
    .byte 0x47
    .byte W04
    .byte 0x4A
    .byte W03
    .byte 0x4C
    .byte W04
    .byte 0x4D
    .byte W05
    .byte 0x4F
    .byte W02
    .byte N23, 0x41
    .byte W03
    .byte VOL, 0x51
    .byte W06
    .byte 0x52
    .byte W15
    .byte N23, 0x3C, 0x4C
    .byte W24
    .byte N32, 0x45
    .byte W24
    .byte W12
    .byte N11, 0x43
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x40, 0x48
    .byte W12
    .byte N80, 0x41, 0x50
    .byte W15
    .byte VOL, 0x51
    .byte W09
    .byte W05
    .byte 0x51
    .byte W07
    .byte 0x51
    .byte W10
    .byte 0x50
    .byte W02
    .byte W04
    .byte 0x4E
    .byte W05
    .byte 0x4D
    .byte W04
    .byte 0x4A
    .byte W03
    .byte 0x49
    .byte W02
    .byte 0x47
    .byte W02
    .byte 0x45
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x40
    .byte W02
    .byte 0x3E
    .byte W02
    .byte 0x3C
    .byte W02
    .byte 0x39
    .byte W18
    .byte W23
    .byte 0x48
    .byte W01
    .byte N11
    .byte W12
    .byte 0x40, 0x4C
    .byte W11
    .byte VOL, 0x3E
    .byte W01
    .byte N23, 0x3E, 0x58
    .byte W01
    .byte VOL, 0x40
    .byte W03
    .byte 0x42
    .byte W02
    .byte 0x42
    .byte W03
    .byte 0x44
    .byte W05
    .byte 0x46
    .byte W09
    .byte 0x47
    .byte W01
    .byte N23, 0x40
    .byte W01
    .byte VOL, 0x48
    .byte W08
    .byte 0x4A
    .byte W11
    .byte 0x4B
    .byte W04
    .byte N23, 0x41
    .byte W24
    .byte N32, 0x43, 0x5C
    .byte W24
    .byte W12
    .byte N11, 0x41, 0x50
    .byte W08
    .byte VOL, 0x4A
    .byte W04
    .byte 0x49
    .byte N11, 0x40, 0x4C
    .byte W05
    .byte VOL, 0x47
    .byte W05
    .byte 0x46
    .byte W01
    .byte 0x45
    .byte W01
    .byte N11, 0x41, 0x48
    .byte W01
    .byte VOL, 0x44
    .byte W03
    .byte 0x42
    .byte W04
    .byte 0x3E
    .byte W03
    .byte 0x3B
    .byte W01
    .byte 0x3C
    .byte N23, 0x45, 0x50
    .byte W03
    .byte VOL, 0x3F
    .byte W04
    .byte 0x42
    .byte W03
    .byte 0x44
    .byte W03
    .byte 0x46
    .byte W06
    .byte 0x47
    .byte W05
    .byte N11, 0x46, 0x4C
    .byte W01
    .byte VOL, 0x49
    .byte W09
    .byte 0x4A
    .byte W02
    .byte N11, 0x45
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x45
    .byte W12
    .byte N23, 0x43, 0x58
    .byte W18
    .byte VOL, 0x4A
    .byte W06
    .byte N23, 0x41, 0x50
    .byte W03
    .byte VOL, 0x49
    .byte W13
    .byte 0x47
    .byte W02
    .byte 0x46
    .byte W06
    .byte N23, 0x40, 0x4C
    .byte W03
    .byte VOL, 0x45
    .byte W04
    .byte 0x43
    .byte W04
    .byte 0x42
    .byte W03
    .byte 0x40
    .byte W05
    .byte 0x3E
    .byte W05
    .byte N11, 0x3E
    .byte W01
    .byte VOL, 0x3D
    .byte W03
    .byte 0x3F
    .byte W03
    .byte 0x41
    .byte W01
    .byte 0x42
    .byte W03
    .byte 0x43
    .byte W01
    .byte N11, 0x40
    .byte W02
    .byte VOL, 0x44
    .byte W06
    .byte 0x46
    .byte W04
    .byte N11, 0x41, 0x50
    .byte W08
    .byte VOL, 0x47
    .byte W02
    .byte 0x48
    .byte W02
    .byte N11, 0x43
    .byte W12
    .byte 0x45, 0x54
    .byte W12
    .byte 0x46
    .byte W12
    .byte N23, 0x45, 0x58
    .byte W24
    .byte 0x43
    .byte W24
    .byte N21, 0x41, 0x50
    .byte W24
    .byte N23, 0x41, 0x5C
    .byte W24
    .byte N11, 0x43, 0x50
    .byte W12
    .byte 0x41, 0x4C
    .byte W12
    .byte 0x40
    .byte W12
    .byte 0x41
    .byte W12
    .byte N36, 0x43, 0x58
    .byte W04
    .byte VOL, 0x47
    .byte W10
    .byte 0x46
    .byte W05
    .byte 0x44
    .byte W04
    .byte 0x42
    .byte W01
    .byte W02
    .byte 0x3F
    .byte W02
    .byte 0x3C
    .byte W02
    .byte 0x39
    .byte W02
    .byte 0x36
    .byte W15
    .byte 0x50
    .byte W01
    .byte N11, 0x45, 0x50
    .byte W12
    .byte 0x46, 0x58
    .byte W11
    .byte VOL, 0x56
    .byte W01
    .byte N23, 0x48, 0x5C
    .byte W24
    .byte 0x45, 0x58
    .byte W24
    .byte 0x41, 0x54
    .byte W24
    .byte 0x3E
    .byte W24
    .byte 0x40
    .byte W24
    .byte 0x41
    .byte W24
    .byte 0x43, 0x5C
    .byte W24
    .byte N11, 0x45, 0x58
    .byte W12
    .byte 0x43
    .byte W12
    .byte 0x41
    .byte W12
    .byte 0x43, 0x50
    .byte W12
    .byte N23, 0x41, 0x58
    .byte W05
    .byte VOL, 0x56
    .byte W08
    .byte 0x55
    .byte W04
    .byte 0x53
    .byte W03
    .byte 0x51
    .byte W01
    .byte 0x4E
    .byte W03
    .byte N19, 0x40, 0x50
    .byte W01
    .byte VOL, 0x4D
    .byte W03
    .byte 0x4A
    .byte W03
    .byte 0x47
    .byte W16
    .byte 0x51
    .byte W01
    .byte N23, 0x3C, 0x5C
    .byte W23
    .byte VOL, 0x46
    .byte W01
    .byte 0x47
    .byte N23, 0x48, 0x58
    .byte W02
    .byte VOL, 0x49
    .byte W02
    .byte 0x4A
    .byte W04
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W04
    .byte 0x4F
    .byte W02
    .byte 0x50
    .byte W05
    .byte 0x51
    .byte W04
    .byte N23, 0x4A, 0x5C
    .byte W03
    .byte VOL, 0x53
    .byte W08
    .byte 0x55
    .byte W11
    .byte 0x56
    .byte W02
    .byte N21, 0x4B, 0x58
    .byte W24
    .byte N23, 0x4B, 0x5C
    .byte W24
    .byte N11, 0x4A, 0x54
    .byte W12
    .byte 0x48
    .byte W12
    .byte N23, 0x46, 0x50
    .byte W07
    .byte VOL, 0x54
    .byte W04
    .byte 0x52
    .byte W05
    .byte 0x50
    .byte W03
    .byte 0x4E
    .byte W01
    .byte 0x4D
    .byte W02
    .byte 0x4C
    .byte W02
    .byte 0x49
    .byte N23, 0x45, 0x58
    .byte W03
    .byte VOL, 0x4C
    .byte W02
    .byte 0x4D
    .byte W03
    .byte 0x4F
    .byte W07
    .byte 0x52
    .byte W04
    .byte 0x54
    .byte W05
    .byte N23, 0x46, 0x54
    .byte W24
    .byte 0x43, 0x50
    .byte W24
    .byte N36, 0x41
    .byte W08
    .byte VOL, 0x55
    .byte W09
    .byte 0x54
    .byte W02
    .byte 0x53
    .byte W01
    .byte 0x52
    .byte W04
    .byte W01
    .byte 0x4F
    .byte W04
    .byte 0x4C
    .byte W01
    .byte 0x4A
    .byte W02
    .byte 0x48
    .byte W02
    .byte 0x44
    .byte W01
    .byte 0x41
    .byte W02
    .byte 0x3C
    .byte W11
    .byte N21, 0x3C
    .byte W24
    .byte GOTO
    .word .LBgmMusicFestival_Track4_Loop1
    .byte FINE

.LBgmMusicFestival_Track5:
    .byte KEYSH, 0x00
    .byte W24
.LBgmMusicFestival_Track5_Loop1:
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W24
    .byte W12
    .byte VOICE, 0x0D
    .byte W03
    .byte PAN, 0x55
    .byte W02
    .byte VOL, 0x64
    .byte W07
    .byte W24
    .byte W23
    .byte N05, 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W01
    .byte W05
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3E, 0x74
    .byte N05, 0x41, 0x7F
    .byte W01
.LBgmMusicFestival_Track5_Pattern1:
    .byte W05
    .byte N05, 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x41, 0x7F
    .byte W01
    .byte PEND
    .byte W05
    .byte 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x40, 0x60
    .byte N05, 0x43, 0x7F
    .byte W01
    .byte W05
    .byte 0x3E, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x43, 0x7F
    .byte W01
    .byte W05
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3B, 0x7F
    .byte W06
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x32, 0x60
    .byte N05, 0x37, 0x7F
    .byte W01
    .byte W05
    .byte 0x37, 0x60
    .byte N05, 0x3B, 0x7F
    .byte W06
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x43, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W01
.LBgmMusicFestival_Track5_Pattern2:
    .byte W05
    .byte N05, 0x39, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x35, 0x60
    .byte N05, 0x39, 0x7F
    .byte W06
    .byte 0x39, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W01
    .byte PEND
.LBgmMusicFestival_Track5_Pattern3:
    .byte W05
    .byte N05, 0x39, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x40, 0x60
    .byte N05, 0x43, 0x7F
    .byte W06
    .byte 0x41, 0x60
    .byte N05, 0x45, 0x7F
    .byte W01
    .byte PEND
    .byte W05
    .byte 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x39, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x39, 0x60
    .byte N05, 0x3D, 0x7F
    .byte W01
    .byte W05
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3D, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x39, 0x60
    .byte N05, 0x3D, 0x7F
    .byte W06
    .byte 0x34, 0x60
    .byte N05, 0x39, 0x7F
    .byte W01
    .byte W05
    .byte 0x3D, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x39, 0x60
    .byte N05, 0x3D, 0x7F
    .byte W06
    .byte 0x34, 0x60
    .byte N05, 0x39, 0x7F
    .byte W06
    .byte 0x40, 0x60
    .byte N05, 0x43, 0x7F
    .byte W01
    .byte W05
    .byte 0x3D, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x39, 0x60
    .byte N05, 0x3D, 0x7F
    .byte W06
    .byte 0x34, 0x60
    .byte N05, 0x39, 0x7F
    .byte W06
    .byte 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W01
    .byte PATT
    .word .LBgmMusicFestival_Track5_Pattern1
    .byte W05
    .byte N05, 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W01
    .byte W05
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x3A, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W01
    .byte PATT
    .word .LBgmMusicFestival_Track5_Pattern2
    .byte PATT
    .word .LBgmMusicFestival_Track5_Pattern3
    .byte W05
    .byte N05, 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x39, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x43, 0x7F
    .byte W01
    .byte W05
    .byte 0x3E, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3B, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W01
    .byte W05
    .byte 0x37, 0x60
    .byte N05, 0x3B, 0x7F
    .byte W06
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x41, 0x7F
    .byte W06
    .byte 0x3E, 0x60
    .byte N05, 0x43, 0x7F
    .byte W01
    .byte W05
    .byte 0x3B, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3B, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3E, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W01
    .byte W05
    .byte 0x37, 0x60
    .byte N05, 0x3A, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x40, 0x60
    .byte N05, 0x43, 0x7F
    .byte W01
    .byte W05
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x37, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x34, 0x60
    .byte N05, 0x3A, 0x7F
    .byte W06
    .byte 0x34, 0x60
    .byte N05, 0x37, 0x7F
    .byte W01
    .byte W05
    .byte 0x37, 0x60
    .byte N05, 0x3C, 0x7F
    .byte W06
    .byte 0x3C, 0x60
    .byte N05, 0x40, 0x7F
    .byte W06
    .byte 0x40, 0x60
    .byte N05, 0x43, 0x7F
    .byte W06
    .byte VOL, 0x4A
    .byte W01
    .byte 0x4A
    .byte N23, 0x3C, 0x58
    .byte N23, 0x41, 0x6C
    .byte W02
    .byte VOL, 0x4C
    .byte W02
    .byte 0x4D
    .byte W02
    .byte 0x4F
    .byte W02
    .byte 0x50
    .byte W01
    .byte 0x51
    .byte W02
    .byte 0x51
    .byte W01
    .byte 0x52
    .byte W02
    .byte 0x54
    .byte W03
    .byte 0x55
    .byte W03
    .byte 0x56
    .byte W01
    .byte 0x57
    .byte W03
    .byte 0x58
    .byte N23, 0x39, 0x58
    .byte N23, 0x3C, 0x6C
    .byte W01
    .byte VOL, 0x58
    .byte W05
    .byte 0x59
    .byte W02
    .byte 0x5A
    .byte W06
    .byte 0x5B
    .byte W02
    .byte 0x5C
    .byte W05
    .byte 0x5C
    .byte W02
    .byte 0x5D
    .byte W01
    .byte N23, 0x41, 0x58
    .byte N23, 0x45, 0x6C
    .byte W08
    .byte VOL, 0x5E
    .byte W16
.LBgmMusicFestival_Track5_Pattern4:
    .byte N44, 0x3E, 0x58
    .byte N44, 0x46, 0x6C
    .byte W24
    .byte PEND
    .byte W24
    .byte N23, 0x3E, 0x58
    .byte N23, 0x46, 0x6C
    .byte W24
    .byte N44, 0x3B, 0x58
    .byte N44, 0x43, 0x6C
    .byte W24
    .byte W24
    .byte N23, 0x3E, 0x58
    .byte N23, 0x41, 0x6C
    .byte W24
    .byte 0x3C, 0x58
    .byte N23, 0x41, 0x6C
    .byte W08
    .byte VOL, 0x5F
    .byte W12
    .byte 0x5E
    .byte W04
    .byte 0x5D
    .byte N44, 0x3C, 0x58
    .byte N44, 0x40, 0x6C
    .byte W10
    .byte VOL, 0x5C
    .byte W02
    .byte 0x5C
    .byte W04
    .byte 0x5B
    .byte W02
    .byte 0x5A
    .byte W04
    .byte 0x59
    .byte W01
    .byte 0x58
    .byte W01
    .byte W02
    .byte 0x58
    .byte W01
    .byte 0x57
    .byte W02
    .byte 0x55
    .byte W02
    .byte 0x55
    .byte W01
    .byte 0x54
    .byte W01
    .byte 0x53
    .byte W01
    .byte 0x52
    .byte W01
    .byte 0x51
    .byte W02
    .byte 0x4F
    .byte W02
    .byte 0x4D
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4B
    .byte W01
    .byte 0x4A
    .byte W01
    .byte 0x49
    .byte W01
    .byte 0x47
    .byte W03
    .byte 0x47
    .byte W01
    .byte N44, 0x3C, 0x58
    .byte N44, 0x41, 0x6C
    .byte W01
    .byte VOL, 0x49
    .byte W01
    .byte 0x4A
    .byte W01
    .byte 0x4A
    .byte W01
    .byte 0x4B
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W02
    .byte 0x51
    .byte W02
    .byte 0x51
    .byte W01
    .byte 0x52
    .byte W02
    .byte 0x54
    .byte W03
    .byte 0x55
    .byte W01
    .byte 0x55
    .byte W03
    .byte 0x57
    .byte W01
    .byte W03
    .byte 0x58
    .byte W01
    .byte 0x58
    .byte W03
    .byte 0x59
    .byte W02
    .byte 0x5A
    .byte W06
    .byte 0x5B
    .byte W01
    .byte 0x5C
    .byte W05
    .byte 0x5C
    .byte W02
    .byte 0x5D
    .byte W01
    .byte N23, 0x3F, 0x58
    .byte N23, 0x45, 0x6C
    .byte W24
    .byte PATT
    .word .LBgmMusicFestival_Track5_Pattern4
    .byte W24
    .byte N23, 0x3D, 0x58
    .byte N23, 0x46, 0x6C
    .byte W24
    .byte N44, 0x41, 0x58
    .byte N44, 0x48, 0x6C
    .byte W24
    .byte W24
    .byte N23, 0x40, 0x58
    .byte N23, 0x46, 0x6C
    .byte W09
    .byte VOL, 0x5E
    .byte W07
    .byte 0x5D
    .byte W08
    .byte 0x5C
    .byte N56, 0x41, 0x58
    .byte N56, 0x45, 0x6C
    .byte W02
    .byte VOL, 0x5C
    .byte W06
    .byte 0x5B
    .byte W02
    .byte 0x5A
    .byte W06
    .byte 0x59
    .byte W01
    .byte 0x58
    .byte W04
    .byte 0x58
    .byte W01
    .byte 0x57
    .byte W02
    .byte W01
    .byte 0x56
    .byte W01
    .byte 0x55
    .byte W03
    .byte 0x54
    .byte W04
    .byte 0x52
    .byte W02
    .byte 0x51
    .byte W01
    .byte 0x51
    .byte W02
    .byte 0x4F
    .byte W02
    .byte 0x4D
    .byte W02
    .byte 0x4C
    .byte W01
    .byte 0x4B
    .byte W01
    .byte 0x4A
    .byte W01
    .byte 0x49
    .byte W01
    .byte 0x48
    .byte W01
    .byte 0x47
    .byte W01
    .byte 0x46
    .byte W01
    .byte 0x44
    .byte W01
    .byte 0x42
    .byte W01
    .byte 0x42
    .byte W01
    .byte 0x41
    .byte W01
    .byte 0x3E
    .byte W01
    .byte 0x3E
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x39
    .byte W01
    .byte 0x37
    .byte W15
    .byte GOTO
    .word .LBgmMusicFestival_Track5_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_BgmMusicFestival
gSong_BgmMusicFestival:
    .byte (.LBgmMusicFestival_TracksEnd - .LBgmMusicFestival_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LBgmMusicFestival_Tracks:
    .word .LBgmMusicFestival_Track1
    .word .LBgmMusicFestival_Track2
    .word .LBgmMusicFestival_Track3
    .word .LBgmMusicFestival_Track4
    .word .LBgmMusicFestival_Track5
.LBgmMusicFestival_TracksEnd:
