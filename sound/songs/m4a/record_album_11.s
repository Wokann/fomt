    .section .rodata

    .include "MPlayDef.s"

.LRecordAlbum11_Track1:
    .byte KEYSH, 0x00
    .byte TEMPO, 0x4B
    .byte VOICE, 0x7F
    .byte VOL, 0x7F
    .byte BEND, 0x40
    .byte N48, 0x45, 0x50
    .byte W96
    .byte FINE

    .align 2, 0
    .global gSong_RecordAlbum11
gSong_RecordAlbum11:
    .byte (.LRecordAlbum11_TracksEnd - .LRecordAlbum11_Tracks) / 4, 0x00, 0x0A, 0x80
    .word voicegroup_bgm
.LRecordAlbum11_Tracks:
    .word .LRecordAlbum11_Track1
.LRecordAlbum11_TracksEnd:
