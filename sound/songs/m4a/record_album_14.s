    .section .rodata

    .include "MPlayDef.s"

.LRecordAlbum14_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x7F
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x45, 0x50
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_RecordAlbum14
gSong_RecordAlbum14:
    .byte (.LRecordAlbum14_TracksEnd - .LRecordAlbum14_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordAlbum14_Tracks:
    .word .LRecordAlbum14_Track1
.LRecordAlbum14_TracksEnd:
