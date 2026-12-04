    .section .rodata

    .include "MPlayDef.s"

.LRecordAlbum13_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x7F
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x45, 0x50
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_RecordAlbum13
gSong_RecordAlbum13:
    .byte (.LRecordAlbum13_TracksEnd - .LRecordAlbum13_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordAlbum13_Tracks:
    .word .LRecordAlbum13_Track1
.LRecordAlbum13_TracksEnd:
