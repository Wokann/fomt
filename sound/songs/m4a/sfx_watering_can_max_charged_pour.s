    .section .rodata

    .include "MPlayDef.s"

.LSfxWateringCanMaxChargedPour_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x4E
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N92, 0x34, 0x7F
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W06
    .byte W03
    .byte FINE

    .align 2, 0
    .global gSong_SfxWateringCanMaxChargedPour
gSong_SfxWateringCanMaxChargedPour:
    .byte (.LSfxWateringCanMaxChargedPour_TracksEnd - .LSfxWateringCanMaxChargedPour_Tracks) / 4, 0x00, 0x40, 0x80
    .word voicegroup_sfx
.LSfxWateringCanMaxChargedPour_Tracks:
    .word .LSfxWateringCanMaxChargedPour_Track1
.LSfxWateringCanMaxChargedPour_TracksEnd:
