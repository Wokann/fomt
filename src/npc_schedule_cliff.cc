#include "npc_schedule_cliff.hh"
#include "game_state.hh"

extern "C" u32 SelectCliffSchedule(void const * context)
{
    GameStateSaveImage const & save = *static_cast<GameStateSaveImage const *>(context);
    if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
        return 0;

    GameDayDate date;
    DecodeGameDayDate(&date, &save.clock.calendar);
    u8 year = date.year;
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (save.event_state.cliff_leaves_mineral_town_event_state == 2
        || (!save.event_state.told_cliff_about_grape_harvest_job
            && (year > 1 || (year == 1 && season == SEASON_WINTER && day > DAY_28))))
        return 0;
    if (save.event_state.cliff_collapse_followup_event_state == 1)
        return 5;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 4;
    if (year == 1 && season == SEASON_FALL && day == DAY_15
        && save.event_state.told_cliff_about_grape_harvest_job)
        return 2;
    if (static_cast<u32>(save.event_state.told_cliff_about_grape_harvest_job) == 1
        && save.event_state.cliff_permanent_winery_job_event_state == 2) {
        if (weekday == DAY_OF_WEEK_SATURDAY)
            return 3;
        return 2;
    }
    return 1;
}


// Recovered schedule data at US ROM 0x080F2AF8 (JP 0x080F2354).
// The two regional payloads differ only in relocated function/data pointers.

extern "C" CliffScheduleData const gCliffScheduleData = {
    // descriptor
    { SelectCliffSchedule, ARRAY_COUNT(gCliffScheduleData.table_choices), gCliffScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gCliffScheduleData.table_storage[0], &gCliffScheduleData.table_storage[1], &gCliffScheduleData.table_storage[2],
        &gCliffScheduleData.table_storage[3], &gCliffScheduleData.table_storage[4],
    },
    // table_storage
    {
        { ARRAY_COUNT(gCliffScheduleData.entries_0), gCliffScheduleData.entries_0 },
        { ARRAY_COUNT(gCliffScheduleData.entries_1), gCliffScheduleData.entries_1 },
        { ARRAY_COUNT(gCliffScheduleData.entries_2), gCliffScheduleData.entries_2 },
        { ARRAY_COUNT(gCliffScheduleData.entries_3), gCliffScheduleData.entries_3 },
        { ARRAY_COUNT(gCliffScheduleData.entries_4), gCliffScheduleData.entries_4 },
    },
    // entries_0
    {
        { 0, &gCliffScheduleData.payload_storage[0] },
        { 180, &gCliffScheduleData.payload_storage[1] },
        { 224, &gCliffScheduleData.payload_storage[2] },
        { 605, &gCliffScheduleData.payload_storage[3] },
        { 646, &gCliffScheduleData.payload_storage[0] },
    },
    // entries_1
    {
        { 0, &gCliffScheduleData.payload_storage[0] },
        { 240, &gCliffScheduleData.payload_storage[4] },
        { 265, &gCliffScheduleData.payload_storage[5] },
        { 420, &gCliffScheduleData.payload_storage[6] },
        { 427, &gCliffScheduleData.payload_storage[7] },
        { 600, &gCliffScheduleData.payload_storage[8] },
        { 667, &gCliffScheduleData.payload_storage[2] },
        { 783, &gCliffScheduleData.payload_storage[3] },
        { 824, &gCliffScheduleData.payload_storage[0] },
    },
    // entries_2
    {
        { 0, &gCliffScheduleData.payload_storage[0] },
        { 420, &gCliffScheduleData.payload_storage[9] },
        { 611, &gCliffScheduleData.payload_storage[1] },
        { 655, &gCliffScheduleData.payload_storage[2] },
        { 780, &gCliffScheduleData.payload_storage[10] },
        { 824, &gCliffScheduleData.payload_storage[0] },
    },
    // entries_3
    {
        { 0, &gCliffScheduleData.payload_storage[0] },
    },
    // entries_4
    {
        { 0, &gCliffScheduleData.payload_storage[11] },
    },
    // payload_storage
    {
        { nullptr, 0, 272, 72, 23, 0, 0 },
        { gCliffScheduleData.points_1, ARRAY_COUNT(gCliffScheduleData.points_1), 632, 488, 5, 0, 0 },
        { nullptr, 0, 104, 155, 12, 1, 0 },
        { gCliffScheduleData.points_3, ARRAY_COUNT(gCliffScheduleData.points_3), 1232, 156, 5, 0, 0 },
        { gCliffScheduleData.points_4, ARRAY_COUNT(gCliffScheduleData.points_4), 632, 488, 5, 0, 0 },
        { gCliffScheduleData.points_5, ARRAY_COUNT(gCliffScheduleData.points_5), 176, 88, 34, 0, 1 },
        { gCliffScheduleData.points_6, ARRAY_COUNT(gCliffScheduleData.points_6), 314, 456, 5, 0, 0 },
        { nullptr, 0, 456, 476, 5, 1, 0 },
        { gCliffScheduleData.points_8, ARRAY_COUNT(gCliffScheduleData.points_8), 456, 476, 5, 0, 0 },
        { nullptr, 0, 64, 136, 21, 0, 0 },
        { gCliffScheduleData.points_10, ARRAY_COUNT(gCliffScheduleData.points_10), 1232, 160, 5, 0, 0 },
        { nullptr, 0, 432, 232, 19, 0, 0 },
    },
    // points_1
    {
        { 2, 536, 1 },
        { 27, 1260, 0 },
        { 39, 240, 1 },
        { 40, 1248, 0 },
        { 41, 216, 1 },
        { 42, 1232, 0 },
        { 44, 156, 1 },
    },
    // points_3
    {
        { 2, 216, 1 },
        { 19, 808, 0 },
        { 32, 536, 1 },
        { 39, 632, 0 },
        { 41, 488, 1 },
    },
    // points_4
    {
        { 2, 536, 1 },
        { 18, 232, 0 },
        { 20, 480, 1 },
        { 21, 265, 0 },
        { 22, 476, 1 },
        { 24, 316, 0 },
        { 25, 460, 1 },
    },
    // points_5
    {
        { 208, 2, 120, 1, 0 },
        { 176, 2, 120, 1, 0 },
    },
    // points_6
    {
        { 1, 476, 1 },
        { 7, 456, 0 },
    },
    // points_8
    {
        { 8, 265, 0 },
        { 9, 496, 1 },
        { 10, 232, 0 },
        { 12, 536, 1 },
        { 35, 808, 0 },
        { 48, 216, 1 },
        { 65, 1232, 0 },
        { 67, 156, 1 },
    },
    // points_10
    {
        { 2, 216, 1 },
        { 3, 1248, 0 },
        { 4, 240, 1 },
        { 5, 1260, 0 },
        { 17, 536, 1 },
        { 42, 632, 0 },
        { 44, 488, 1 },
    },
};
