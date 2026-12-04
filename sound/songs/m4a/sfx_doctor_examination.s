    .section .rodata

    .include "MPlayDef.s"

.LSfxDoctorExamination_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x52
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N16, 0x3C, 0x7F
    .byte W06
    .byte W06
    .byte W04
    .byte FINE

    .align 2, 0
    .global gSong_SfxDoctorExamination
gSong_SfxDoctorExamination:
    .byte (.LSfxDoctorExamination_TracksEnd - .LSfxDoctorExamination_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxDoctorExamination_Tracks:
    .word .LSfxDoctorExamination_Track1
.LSfxDoctorExamination_TracksEnd:
