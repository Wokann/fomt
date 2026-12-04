    .section .rodata

    .include "MPlayDef.s"

.LRecordAlbum12_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x7F
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x45, 0x50
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_RecordAlbum12
gSong_RecordAlbum12:
    .byte (.LRecordAlbum12_TracksEnd - .LRecordAlbum12_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordAlbum12_Tracks:
    .word .LRecordAlbum12_Track1
.LRecordAlbum12_TracksEnd:
