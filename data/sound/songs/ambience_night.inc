.LAmbienceNight_Track1:
    .byte KEYSH, 0x00
.LAmbienceNight_Track1_Loop1:
    .byte TEMPO, 0x1E
    .byte VOICE, 0x39
    .byte PAN, 0x28
    .byte VOL, 0x78
    .byte W96
.LAmbienceNight_Track1_Pattern1:
    .byte N14, 0x3C, 0x7F
    .byte W16
    .byte N14
    .byte W24
    .byte W02
    .byte 0x3C, 0x74
    .byte W16
    .byte 0x3C, 0x60
    .byte W36
    .byte W02
    .byte PEND
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W88
    .byte 0x3C, 0x7C
    .byte W08
    .byte W08
    .byte 0x3C, 0x68
    .byte W88
    .byte W96
    .byte W96
    .byte W96
    .byte W88
    .byte 0x3C, 0x7C
    .byte W08
    .byte W08
    .byte 0x3C, 0x68
    .byte W88
    .byte W96
    .byte W96
    .byte W88
    .byte 0x3C, 0x7C
    .byte W08
    .byte W08
    .byte 0x3C, 0x68
    .byte W88
    .byte W96
    .byte W96
    .byte 0x3C, 0x7F
    .byte W16
    .byte 0x3C, 0x70
    .byte W24
    .byte W02
    .byte 0x3C, 0x74
    .byte W16
    .byte 0x3C, 0x60
    .byte W36
    .byte W02
    .byte W96
    .byte W96
    .byte W88
    .byte 0x3C, 0x7C
    .byte W08
    .byte W08
    .byte 0x3C, 0x68
    .byte W88
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track1_Pattern1
    .byte W96
    .byte W88
    .byte N14, 0x3C, 0x7C
    .byte W08
    .byte W08
    .byte 0x3C, 0x68
    .byte W88
    .byte W88
    .byte 0x3C, 0x7C
    .byte W08
    .byte W08
    .byte 0x3C, 0x68
    .byte W88
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track1_Pattern1
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track1_Pattern1
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W88
    .byte N14, 0x3C, 0x60
    .byte W08
    .byte W08
    .byte 0x3C, 0x4C
    .byte W88
    .byte W96
    .byte GOTO
    .word .LAmbienceNight_Track1_Loop1
    .byte FINE

.LAmbienceNight_Track2:
    .byte KEYSH, 0x00
.LAmbienceNight_Track2_Loop1:
    .byte VOICE, 0x3A
    .byte PAN, 0x4B
    .byte VOL, 0x79
    .byte W01
    .byte TIE, 0x29, 0x7F
    .byte W92
    .byte W03
    .byte W40
    .byte VOL, 0x77
    .byte W02
    .byte 0x76
    .byte W06
    .byte 0x75
    .byte W02
    .byte 0x74
    .byte W04
    .byte 0x73
    .byte W02
    .byte 0x72
    .byte W04
    .byte 0x70
    .byte W04
    .byte 0x6F
    .byte W02
    .byte 0x6E
    .byte W02
    .byte 0x6D
    .byte W02
    .byte 0x6C
    .byte W02
    .byte 0x6A
    .byte W02
    .byte 0x69
    .byte W02
    .byte 0x68
    .byte W02
    .byte 0x66
    .byte W02
    .byte 0x64
    .byte W02
    .byte 0x63
    .byte W02
    .byte 0x62
    .byte W02
    .byte 0x60
    .byte W02
    .byte 0x5E
    .byte W02
    .byte 0x5C
    .byte W02
    .byte 0x58
    .byte W02
    .byte 0x56
    .byte W02
    .byte 0x3B
    .byte W02
    .byte 0x38
    .byte W02
    .byte 0x34
    .byte W02
    .byte 0x30
    .byte W02
    .byte 0x2D
    .byte W02
    .byte 0x28
    .byte W02
    .byte 0x24
    .byte W02
    .byte 0x1E
    .byte W02
    .byte 0x19
    .byte W01
    .byte EOT
    .byte W01
    .byte VOL, 0x14
    .byte W78
    .byte 0x79
    .byte W17
    .byte TIE
    .byte W78
    .byte W01
    .byte W40
    .byte VOL, 0x76
    .byte W02
    .byte 0x75
    .byte W06
    .byte 0x74
    .byte W02
    .byte 0x73
    .byte W04
    .byte 0x72
    .byte W02
    .byte 0x71
    .byte W04
    .byte 0x6F
    .byte W04
    .byte 0x6E
    .byte W02
    .byte 0x6D
    .byte W02
    .byte 0x6C
    .byte W02
    .byte 0x6B
    .byte W02
    .byte 0x69
    .byte W02
    .byte 0x68
    .byte W02
    .byte 0x67
    .byte W02
    .byte 0x65
    .byte W02
    .byte 0x63
    .byte W02
    .byte 0x62
    .byte W02
    .byte 0x61
    .byte W02
    .byte 0x5F
    .byte W02
    .byte 0x5D
    .byte W02
    .byte 0x5B
    .byte W02
    .byte 0x57
    .byte W02
    .byte 0x55
    .byte W02
    .byte 0x52
    .byte W02
    .byte 0x43
    .byte W02
    .byte 0x3F
    .byte W02
    .byte 0x3B
    .byte W02
    .byte 0x38
    .byte W02
    .byte 0x33
    .byte W02
    .byte 0x2F
    .byte W02
    .byte 0x29
    .byte W02
    .byte 0x24
    .byte W02
    .byte 0x1F
    .byte W15
    .byte EOT
    .byte W60
    .byte W03
    .byte VOL, 0x79
    .byte W18
    .byte TIE
    .byte W78
.LAmbienceNight_Track2_Pattern1:
    .byte W16
    .byte VOL, 0x79
    .byte W02
    .byte 0x78
    .byte W06
    .byte 0x77
    .byte W02
    .byte 0x76
    .byte W04
    .byte 0x75
    .byte W02
    .byte 0x74
    .byte W04
    .byte 0x72
    .byte W04
    .byte 0x71
    .byte W02
    .byte 0x70
    .byte W02
    .byte 0x6F
    .byte W02
    .byte 0x6E
    .byte W02
    .byte 0x6C
    .byte W02
    .byte 0x6B
    .byte W02
    .byte 0x6A
    .byte W02
    .byte 0x68
    .byte W02
    .byte 0x66
    .byte W02
    .byte 0x65
    .byte W02
    .byte 0x64
    .byte W02
    .byte 0x62
    .byte W02
    .byte 0x60
    .byte W02
    .byte 0x5E
    .byte W02
    .byte 0x5A
    .byte W02
    .byte 0x58
    .byte W02
    .byte 0x55
    .byte W02
    .byte 0x52
    .byte W02
    .byte 0x4E
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x47
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x3E
    .byte W02
    .byte 0x38
    .byte W02
    .byte 0x33
    .byte W02
    .byte 0x2E
    .byte W06
    .byte PEND
    .byte W32
    .byte W02
    .byte EOT, 0x29
    .byte W60
    .byte W02
    .byte VOL, 0x79
    .byte W23
    .byte TIE, 0x29, 0x7F
    .byte W72
    .byte W01
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W36
    .byte W03
    .byte EOT, 0x29
    .byte W56
    .byte W01
.LAmbienceNight_Track2_Pattern2:
    .byte VOL, 0x79
    .byte W24
    .byte TIE, 0x29, 0x7F
    .byte W72
    .byte PEND
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern1
    .byte W40
    .byte EOT, 0x29
    .byte W56
    .byte PATT
    .word .LAmbienceNight_Track2_Pattern2
    .byte W16
    .byte VOL, 0x79
    .byte W02
    .byte 0x78
    .byte W06
    .byte 0x77
    .byte W02
    .byte 0x76
    .byte W04
    .byte 0x75
    .byte W02
    .byte 0x74
    .byte W04
    .byte 0x72
    .byte W04
    .byte 0x71
    .byte W02
    .byte 0x70
    .byte W02
    .byte 0x6F
    .byte W02
    .byte 0x6E
    .byte W02
    .byte 0x6C
    .byte W02
    .byte 0x6B
    .byte W02
    .byte 0x6A
    .byte W02
    .byte 0x68
    .byte W02
    .byte 0x66
    .byte W02
    .byte 0x65
    .byte W02
    .byte 0x64
    .byte W02
    .byte 0x62
    .byte W02
    .byte 0x60
    .byte W02
    .byte 0x5E
    .byte W02
    .byte 0x5A
    .byte W02
    .byte 0x58
    .byte W02
    .byte 0x55
    .byte W02
    .byte 0x52
    .byte W02
    .byte 0x4E
    .byte W02
    .byte 0x4A
    .byte W02
    .byte 0x47
    .byte W02
    .byte 0x42
    .byte W02
    .byte 0x3E
    .byte W02
    .byte 0x38
    .byte W02
    .byte 0x33
    .byte W02
    .byte 0x2E
    .byte W04
    .byte EOT, 0x29
    .byte W02
    .byte GOTO
    .word .LAmbienceNight_Track2_Loop1
    .byte FINE

.LAmbienceNight_Track3:
    .byte KEYSH, 0x00
.LAmbienceNight_Track3_Loop1:
    .byte W96
    .byte VOICE, 0x3A
    .byte PAN, 0x4B
    .byte VOL, 0x79
    .byte W30
    .byte TIE, 0x32, 0x7F
    .byte W66
    .byte W40
    .byte VOL, 0x77
    .byte W02
    .byte 0x76
    .byte W06
    .byte 0x75
    .byte W02
    .byte 0x74
    .byte W04
    .byte 0x73
    .byte W02
    .byte 0x72
    .byte W04
    .byte 0x70
    .byte W04
    .byte 0x6F
    .byte W02
    .byte 0x6E
    .byte W02
    .byte 0x6D
    .byte W02
    .byte 0x6C
    .byte W02
    .byte 0x6A
    .byte W02
    .byte 0x69
    .byte W02
    .byte 0x68
    .byte W02
    .byte 0x66
    .byte W02
    .byte 0x64
    .byte W02
    .byte 0x63
    .byte W02
    .byte 0x62
    .byte W02
    .byte 0x60
    .byte W02
    .byte 0x5E
    .byte W02
    .byte 0x5C
    .byte W02
    .byte 0x58
    .byte W02
    .byte 0x56
    .byte W02
    .byte 0x3B
    .byte W02
    .byte 0x38
    .byte W02
    .byte 0x34
    .byte W02
    .byte 0x30
    .byte W02
    .byte 0x2D
    .byte W02
    .byte 0x28
    .byte W02
    .byte 0x24
    .byte W02
    .byte 0x1E
    .byte W02
    .byte 0x19
    .byte W02
    .byte 0x14
    .byte W36
    .byte EOT
    .byte W42
    .byte W42
    .byte W01
    .byte VOL, 0x79
    .byte W40
    .byte TIE
    .byte W13
.LAmbienceNight_Track3_Pattern1:
    .byte W80
    .byte W03
    .byte VOL, 0x76
    .byte W02
    .byte 0x75
    .byte W06
    .byte 0x74
    .byte W02
    .byte 0x73
    .byte W03
    .byte PEND
.LAmbienceNight_Track3_Pattern2:
    .byte W01
    .byte VOL, 0x72
    .byte W02
    .byte 0x71
    .byte W04
    .byte 0x6F
    .byte W04
    .byte 0x6E
    .byte W02
    .byte 0x6D
    .byte W02
    .byte 0x6C
    .byte W02
    .byte 0x6B
    .byte W02
    .byte 0x69
    .byte W02
    .byte 0x68
    .byte W02
    .byte 0x67
    .byte W02
    .byte 0x65
    .byte W02
    .byte 0x63
    .byte W02
    .byte 0x62
    .byte W02
    .byte 0x61
    .byte W02
    .byte 0x5F
    .byte W02
    .byte 0x5D
    .byte W02
    .byte 0x5B
    .byte W02
    .byte 0x57
    .byte W02
    .byte 0x55
    .byte W02
    .byte 0x52
    .byte W02
    .byte 0x43
    .byte W02
    .byte 0x3F
    .byte W02
    .byte 0x3B
    .byte W02
    .byte 0x38
    .byte W02
    .byte 0x33
    .byte W02
    .byte 0x2F
    .byte W02
    .byte 0x29
    .byte W02
    .byte 0x24
    .byte W02
    .byte 0x1F
    .byte W32
    .byte W03
    .byte PEND
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W40
    .byte TIE, 0x32, 0x7F
    .byte W13
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern1
    .byte PATT
    .word .LAmbienceNight_Track3_Pattern2
    .byte W11
    .byte EOT, 0x32
    .byte W32
    .byte VOL, 0x79
    .byte W52
    .byte W01
    .byte GOTO
    .word .LAmbienceNight_Track3_Loop1
    .byte FINE

.LAmbienceNight_Track4:
    .byte KEYSH, 0x00
.LAmbienceNight_Track4_Loop1:
    .byte W96
    .byte W96
    .byte W96
    .byte VOICE, 0x3B
    .byte W01
    .byte VOL, 0x64
    .byte PAN, 0x64
    .byte N96, 0x3C, 0x64
    .byte W01
    .byte PAN, 0x63
    .byte W01
    .byte 0x62
    .byte W01
    .byte 0x61
    .byte W02
    .byte 0x5F
    .byte W02
    .byte 0x5D
    .byte W02
    .byte 0x5B
    .byte W02
    .byte 0x59
    .byte W02
    .byte 0x58
    .byte W01
    .byte 0x57
    .byte W01
    .byte 0x55
    .byte W02
    .byte 0x53
    .byte W02
    .byte 0x52
    .byte W01
    .byte 0x51
    .byte W01
    .byte 0x50
    .byte W01
    .byte 0x4F
    .byte W01
    .byte 0x4E
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4B
    .byte W01
    .byte 0x49
    .byte W02
    .byte 0x48
    .byte W01
    .byte 0x47
    .byte W01
    .byte 0x45
    .byte W03
    .byte 0x43
    .byte W01
    .byte 0x42
    .byte W01
    .byte 0x41
    .byte W01
    .byte 0x3F
    .byte W02
    .byte 0x3E
    .byte W01
    .byte 0x3D
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x3B
    .byte W02
    .byte 0x39
    .byte W01
    .byte 0x38
    .byte W01
    .byte 0x37
    .byte W01
    .byte 0x36
    .byte W01
    .byte 0x35
    .byte W02
    .byte 0x33
    .byte W01
    .byte 0x32
    .byte W01
    .byte 0x31
    .byte W02
    .byte 0x2F
    .byte W02
    .byte 0x2D
    .byte W02
    .byte 0x2C
    .byte W01
    .byte 0x2B
    .byte W01
    .byte 0x29
    .byte W02
    .byte 0x27
    .byte W02
    .byte 0x26
    .byte W01
    .byte 0x25
    .byte W01
    .byte 0x23
    .byte W02
    .byte 0x22
    .byte W01
    .byte 0x21
    .byte W01
    .byte 0x1F
    .byte W02
    .byte 0x1D
    .byte W02
    .byte 0x1B
    .byte W02
    .byte 0x19
    .byte W02
    .byte 0x18
    .byte W01
    .byte 0x17
    .byte W01
    .byte 0x16
    .byte W01
    .byte 0x15
    .byte W01
    .byte 0x13
    .byte W02
    .byte 0x12
    .byte W01
    .byte 0x11
    .byte W01
    .byte 0x10
    .byte W01
    .byte 0x0F
    .byte W01
    .byte 0x0E
    .byte W01
    .byte 0x0D
    .byte W01
    .byte 0x0C
    .byte W01
    .byte 0x0B
    .byte W04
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
.LAmbienceNight_Track4_Pattern1:
    .byte W01
    .byte VOL, 0x64
    .byte PAN, 0x64
    .byte N96, 0x3C, 0x64
    .byte W01
    .byte PAN, 0x63
    .byte W01
    .byte 0x62
    .byte W01
    .byte 0x61
    .byte W02
    .byte 0x5F
    .byte W02
    .byte 0x5D
    .byte W02
    .byte 0x5B
    .byte W02
    .byte 0x59
    .byte W02
    .byte 0x58
    .byte W01
    .byte 0x57
    .byte W01
    .byte 0x55
    .byte W02
    .byte 0x53
    .byte W02
    .byte 0x52
    .byte W01
    .byte 0x51
    .byte W01
    .byte 0x50
    .byte W01
    .byte 0x4F
    .byte W01
    .byte 0x4E
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4B
    .byte W01
    .byte 0x49
    .byte W02
    .byte 0x48
    .byte W01
    .byte 0x47
    .byte W01
    .byte 0x45
    .byte W03
    .byte 0x43
    .byte W01
    .byte 0x42
    .byte W01
    .byte 0x41
    .byte W01
    .byte 0x3F
    .byte W02
    .byte 0x3E
    .byte W01
    .byte 0x3D
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x3B
    .byte W02
    .byte 0x39
    .byte W01
    .byte 0x38
    .byte W01
    .byte 0x37
    .byte W01
    .byte 0x36
    .byte W01
    .byte 0x35
    .byte W02
    .byte 0x33
    .byte W01
    .byte 0x32
    .byte W01
    .byte 0x31
    .byte W02
    .byte 0x2F
    .byte W02
    .byte 0x2D
    .byte W02
    .byte 0x2C
    .byte W01
    .byte 0x2B
    .byte W01
    .byte 0x29
    .byte W02
    .byte 0x27
    .byte W02
    .byte 0x26
    .byte W01
    .byte 0x25
    .byte W01
    .byte 0x23
    .byte W02
    .byte 0x22
    .byte W01
    .byte 0x21
    .byte W01
    .byte 0x1F
    .byte W02
    .byte 0x1D
    .byte W02
    .byte 0x1B
    .byte W02
    .byte 0x19
    .byte W02
    .byte 0x18
    .byte W01
    .byte 0x17
    .byte W01
    .byte 0x16
    .byte W01
    .byte 0x15
    .byte W01
    .byte 0x13
    .byte W02
    .byte 0x12
    .byte W01
    .byte 0x11
    .byte W01
    .byte 0x10
    .byte W01
    .byte 0x0F
    .byte W01
    .byte 0x0E
    .byte W01
    .byte 0x0D
    .byte W01
    .byte 0x0C
    .byte W01
    .byte 0x0B
    .byte W04
    .byte PEND
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track4_Pattern1
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track4_Pattern1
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
    .byte GOTO
    .word .LAmbienceNight_Track4_Loop1
    .byte FINE

.LAmbienceNight_Track5:
    .byte KEYSH, 0x00
.LAmbienceNight_Track5_Loop1:
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte VOICE, 0x3B
    .byte W01
    .byte PAN, 0x09
    .byte VOL, 0x64
    .byte N96, 0x3C, 0x64
    .byte W01
    .byte PAN, 0x0B
    .byte W02
    .byte 0x0D
    .byte W01
    .byte 0x0E
    .byte W01
    .byte 0x0F
    .byte W01
    .byte 0x11
    .byte W02
    .byte 0x13
    .byte W02
    .byte 0x15
    .byte W01
    .byte 0x16
    .byte W01
    .byte 0x17
    .byte W01
    .byte 0x19
    .byte W02
    .byte 0x1B
    .byte W02
    .byte 0x1D
    .byte W01
    .byte 0x1F
    .byte W02
    .byte 0x21
    .byte W02
    .byte 0x23
    .byte W02
    .byte 0x25
    .byte W02
    .byte 0x27
    .byte W01
    .byte 0x29
    .byte W02
    .byte 0x2B
    .byte W01
    .byte 0x2C
    .byte W01
    .byte 0x2D
    .byte W01
    .byte 0x2E
    .byte W01
    .byte 0x2F
    .byte W01
    .byte 0x31
    .byte W02
    .byte 0x33
    .byte W02
    .byte 0x35
    .byte W01
    .byte 0x36
    .byte W01
    .byte 0x37
    .byte W01
    .byte 0x39
    .byte W02
    .byte 0x3B
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x3D
    .byte W01
    .byte 0x3E
    .byte W01
    .byte 0x3F
    .byte W01
    .byte 0x41
    .byte W02
    .byte 0x43
    .byte W01
    .byte 0x44
    .byte W01
    .byte 0x45
    .byte W01
    .byte 0x46
    .byte W01
    .byte 0x47
    .byte W01
    .byte 0x48
    .byte W01
    .byte 0x49
    .byte W01
    .byte 0x4B
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W01
    .byte 0x50
    .byte W01
    .byte 0x51
    .byte W01
    .byte 0x53
    .byte W02
    .byte 0x55
    .byte W01
    .byte 0x56
    .byte W01
    .byte 0x57
    .byte W01
    .byte 0x59
    .byte W02
    .byte 0x5B
    .byte W02
    .byte 0x5D
    .byte W01
    .byte 0x5E
    .byte W01
    .byte 0x5F
    .byte W01
    .byte 0x61
    .byte W02
    .byte 0x63
    .byte W02
    .byte 0x65
    .byte W01
    .byte 0x67
    .byte W02
    .byte 0x69
    .byte W02
    .byte 0x6B
    .byte W02
    .byte 0x6D
    .byte W01
    .byte 0x6F
    .byte W07
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
.LAmbienceNight_Track5_Pattern1:
    .byte W01
    .byte PAN, 0x09
    .byte VOL, 0x64
    .byte N96, 0x3C, 0x64
    .byte W01
    .byte PAN, 0x0B
    .byte W02
    .byte 0x0D
    .byte W01
    .byte 0x0E
    .byte W01
    .byte 0x0F
    .byte W01
    .byte 0x11
    .byte W02
    .byte 0x13
    .byte W02
    .byte 0x15
    .byte W01
    .byte 0x16
    .byte W01
    .byte 0x17
    .byte W01
    .byte 0x19
    .byte W02
    .byte 0x1B
    .byte W02
    .byte 0x1D
    .byte W01
    .byte 0x1F
    .byte W02
    .byte 0x21
    .byte W02
    .byte 0x23
    .byte W02
    .byte 0x25
    .byte W02
    .byte 0x27
    .byte W01
    .byte 0x29
    .byte W02
    .byte 0x2B
    .byte W01
    .byte 0x2C
    .byte W01
    .byte 0x2D
    .byte W01
    .byte 0x2E
    .byte W01
    .byte 0x2F
    .byte W01
    .byte 0x31
    .byte W02
    .byte 0x33
    .byte W02
    .byte 0x35
    .byte W01
    .byte 0x36
    .byte W01
    .byte 0x37
    .byte W01
    .byte 0x39
    .byte W02
    .byte 0x3B
    .byte W01
    .byte 0x3C
    .byte W01
    .byte 0x3D
    .byte W01
    .byte 0x3E
    .byte W01
    .byte 0x3F
    .byte W01
    .byte 0x41
    .byte W02
    .byte 0x43
    .byte W01
    .byte 0x44
    .byte W01
    .byte 0x45
    .byte W01
    .byte 0x46
    .byte W01
    .byte 0x47
    .byte W01
    .byte 0x48
    .byte W01
    .byte 0x49
    .byte W01
    .byte 0x4B
    .byte W01
    .byte 0x4C
    .byte W01
    .byte 0x4D
    .byte W01
    .byte 0x4E
    .byte W01
    .byte 0x4F
    .byte W01
    .byte 0x50
    .byte W01
    .byte 0x51
    .byte W01
    .byte 0x53
    .byte W02
    .byte 0x55
    .byte W01
    .byte 0x56
    .byte W01
    .byte 0x57
    .byte W01
    .byte 0x59
    .byte W02
    .byte 0x5B
    .byte W02
    .byte 0x5D
    .byte W01
    .byte 0x5E
    .byte W01
    .byte 0x5F
    .byte W01
    .byte 0x61
    .byte W02
    .byte 0x63
    .byte W02
    .byte 0x65
    .byte W01
    .byte 0x67
    .byte W02
    .byte 0x69
    .byte W02
    .byte 0x6B
    .byte W02
    .byte 0x6D
    .byte W01
    .byte 0x6F
    .byte W07
    .byte PEND
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track5_Pattern1
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track5_Pattern1
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track5_Pattern1
    .byte W96
    .byte W96
    .byte GOTO
    .word .LAmbienceNight_Track5_Loop1
    .byte FINE

.LAmbienceNight_Track6:
    .byte KEYSH, 0x00
.LAmbienceNight_Track6_Loop1:
    .byte W96
    .byte VOICE, 0x39
    .byte PAN, 0x50
    .byte VOL, 0x78
    .byte W96
    .byte W88
    .byte N14, 0x3C, 0x74
    .byte W08
    .byte W08
    .byte 0x3C, 0x60
    .byte W88
    .byte W96
    .byte W88
    .byte 0x3C, 0x74
    .byte W08
    .byte W08
    .byte 0x3C, 0x60
    .byte W88
    .byte W96
    .byte W96
.LAmbienceNight_Track6_Pattern1:
    .byte N14, 0x3C, 0x7F
    .byte W16
    .byte 0x3C, 0x78
    .byte W24
    .byte W02
    .byte 0x3C, 0x6C
    .byte W16
    .byte 0x3C, 0x58
    .byte W36
    .byte W02
    .byte PEND
    .byte W88
    .byte 0x3C, 0x74
    .byte W08
    .byte W08
    .byte 0x3C, 0x60
    .byte W88
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track6_Pattern1
    .byte W96
    .byte W88
    .byte N14, 0x3C, 0x74
    .byte W08
    .byte W08
    .byte 0x3C, 0x60
    .byte W88
    .byte W96
    .byte W96
    .byte W96
    .byte W96
    .byte PATT
    .word .LAmbienceNight_Track6_Pattern1
    .byte W96
    .byte W88
    .byte N14, 0x3C, 0x74
    .byte W08
    .byte W08
    .byte 0x3C, 0x60
    .byte W88
    .byte W96
    .byte W96
    .byte W96
    .byte W64
    .byte 0x3C, 0x74
    .byte W16
    .byte 0x3C, 0x60
    .byte W16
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
    .byte PATT
    .word .LAmbienceNight_Track6_Pattern1
    .byte W96
    .byte W88
    .byte N14, 0x3C, 0x74
    .byte W08
    .byte W08
    .byte 0x3C, 0x60
    .byte W88
    .byte W96
    .byte W96
    .byte W96
    .byte GOTO
    .word .LAmbienceNight_Track6_Loop1
    .byte FINE

    .align 2, 0
    .global gSong_AmbienceNight
gSong_AmbienceNight:
    .byte (.LAmbienceNight_TracksEnd - .LAmbienceNight_Tracks) / 4, 0x00, 0x0A, 0x80
    .word gM4aBgmVoiceGroup
.LAmbienceNight_Tracks:
    .word .LAmbienceNight_Track1
    .word .LAmbienceNight_Track2
    .word .LAmbienceNight_Track3
    .word .LAmbienceNight_Track4
    .word .LAmbienceNight_Track5
    .word .LAmbienceNight_Track6
.LAmbienceNight_TracksEnd:
