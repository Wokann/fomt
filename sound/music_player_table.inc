// The linker uses this table boundary to derive NUM_MUSIC_PLAYERS.
struct MusicPlayerEnt const gMusicPlayerTable[] = {
    { &gMusicPlayerA, gMusicPlayerTrackA, ARRAY_COUNT(gMusicPlayerTrackA), 0 },
    { &gMusicPlayerB, gMusicPlayerTrackB, ARRAY_COUNT(gMusicPlayerTrackB), 0 },
    { &gMusicPlayerC, gMusicPlayerTrackC, ARRAY_COUNT(gMusicPlayerTrackC), 0 },
    { &gMusicPlayerD, gMusicPlayerTrackD, ARRAY_COUNT(gMusicPlayerTrackD), 0 },
    { &gMusicPlayerE, gMusicPlayerTrackE, ARRAY_COUNT(gMusicPlayerTrackE), 0 },
};
asm(".global gMusicPlayerTableEnd\n"
    "gMusicPlayerTableEnd:");
