    .section .rodata

    .include "MPlayDef.s"

.LRecordAlbum15_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x7F
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x45, 0x50
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_RecordAlbum15
gSong_RecordAlbum15:
    .byte (.LRecordAlbum15_TracksEnd - .LRecordAlbum15_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordAlbum15_Tracks:
    .word .LRecordAlbum15_Track1
.LRecordAlbum15_TracksEnd:
