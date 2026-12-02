#include "npc_schedule_elli.hh"
#include "game_state.hh"

extern "C" u32 SelectElliSchedule(GameStateSaveImage const * save)
{
    if (save->event_state.elli_and_doctor_rival_wedding_routing_state)
        return 0;

    GameDayDate date;
    DecodeGameDayDate(&date, &save->clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    NpcCollection const & characters = save->npcs;
    u32 spouse = characters.GetSpouseCharacterId();
    if (spouse == CHARACTER_ELLI) {
        if (season == SEASON_FALL) {
            if (day == DAY_09)
                return 14;
            if (day == DAY_13)
                return 15;
        }
        if (save->event_state.elli_spouse_collapse_event_state == 1)
            return 16;
        bool has_child = save->npcs.GetChild() != nullptr;
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))
            || save->clock.weather_today == WEATHER_TYPHOON
            || save->clock.weather_today == WEATHER_SNOWSTORM) {
            if (has_child)
                return 12;
            return 13;
        }
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (has_child)
                return 9;
            return 11;
        }
        if (has_child)
            return 8;
        return 10;
    }
    if (save->npcs.elli.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 7;
        if (weekday == DAY_OF_WEEK_WEDNESDAY)
            return 4;
        return 3;
    }
    Bachelorette const * elli = characters.GetBachelorette(CHARACTER_ELLI);
    if (season == SEASON_WINTER && day == DAY_14 && spouse == 0
        && elli != nullptr && elli->GetLove() >= LOVE_HEART_PURPLE_MIN
        && save->event_state.winter_thanksgiving_elli_visit_event_state != 2)
        return 6;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 5;
    if (weekday == DAY_OF_WEEK_WEDNESDAY)
        return 2;
    return 1;
}

extern "C" ElliScheduleData const gElliScheduleData = {
    // descriptor
    {
        SelectElliSchedule,
        ARRAY_COUNT(gElliScheduleData.table_choices),
        gElliScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gElliScheduleData.table_storage[0],
        &gElliScheduleData.table_storage[1],
        &gElliScheduleData.table_storage[2],
        &gElliScheduleData.table_storage[3],
        &gElliScheduleData.table_storage[4],
        &gElliScheduleData.table_storage[5],
        &gElliScheduleData.table_storage[6],
        &gElliScheduleData.table_storage[7],
        &gElliScheduleData.table_storage[8],
        &gElliScheduleData.table_storage[9],
        &gElliScheduleData.table_storage[10],
        &gElliScheduleData.table_storage[11],
        &gElliScheduleData.table_storage[12],
        &gElliScheduleData.table_storage[13],
        &gElliScheduleData.table_storage[14],
        &gElliScheduleData.table_storage[15],
    },
    // table_storage
    {
        { ARRAY_COUNT(gElliScheduleData.entries_0), gElliScheduleData.entries_0 },
        { ARRAY_COUNT(gElliScheduleData.entries_1), gElliScheduleData.entries_1 },
        { ARRAY_COUNT(gElliScheduleData.entries_2), gElliScheduleData.entries_2 },
        { ARRAY_COUNT(gElliScheduleData.entries_3), gElliScheduleData.entries_3 },
        { ARRAY_COUNT(gElliScheduleData.entries_4), gElliScheduleData.entries_4 },
        { ARRAY_COUNT(gElliScheduleData.entries_5), gElliScheduleData.entries_5 },
        { ARRAY_COUNT(gElliScheduleData.entries_6), gElliScheduleData.entries_6 },
        { ARRAY_COUNT(gElliScheduleData.entries_7), gElliScheduleData.entries_7 },
        { ARRAY_COUNT(gElliScheduleData.entries_8), gElliScheduleData.entries_8 },
        { ARRAY_COUNT(gElliScheduleData.entries_9), gElliScheduleData.entries_9 },
        { ARRAY_COUNT(gElliScheduleData.entries_10), gElliScheduleData.entries_10 },
        { ARRAY_COUNT(gElliScheduleData.entries_11), gElliScheduleData.entries_11 },
        { ARRAY_COUNT(gElliScheduleData.entries_12), gElliScheduleData.entries_12 },
        { ARRAY_COUNT(gElliScheduleData.entries_13), gElliScheduleData.entries_13 },
        { ARRAY_COUNT(gElliScheduleData.entries_14), gElliScheduleData.entries_14 },
        { ARRAY_COUNT(gElliScheduleData.entries_15), gElliScheduleData.entries_15 },
    },
    // entries_0
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
        { 0x000000B4, &gElliScheduleData.payload_storage[1] },
        { 0x0000030C, &gElliScheduleData.payload_storage[0] },
    },
    // entries_1
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
        { 0x000000B4, &gElliScheduleData.payload_storage[2] },
        { 0x000000CA, &gElliScheduleData.payload_storage[3] },
        { 0x000001A4, &gElliScheduleData.payload_storage[4] },
        { 0x000001B4, &gElliScheduleData.payload_storage[5] },
        { 0x00000258, &gElliScheduleData.payload_storage[6] },
        { 0x00000268, &gElliScheduleData.payload_storage[3] },
        { 0x0000030C, &gElliScheduleData.payload_storage[7] },
        { 0x00000322, &gElliScheduleData.payload_storage[0] },
    },
    // entries_2
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
        { 0x000000B4, &gElliScheduleData.payload_storage[1] },
        { 0x0000030C, &gElliScheduleData.payload_storage[0] },
    },
    // entries_3
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
        { 0x000000B4, &gElliScheduleData.payload_storage[2] },
        { 0x000000CA, &gElliScheduleData.payload_storage[3] },
        { 0x000001A4, &gElliScheduleData.payload_storage[4] },
        { 0x000001B4, &gElliScheduleData.payload_storage[5] },
        { 0x00000258, &gElliScheduleData.payload_storage[6] },
        { 0x00000268, &gElliScheduleData.payload_storage[3] },
        { 0x0000030C, &gElliScheduleData.payload_storage[7] },
        { 0x00000322, &gElliScheduleData.payload_storage[0] },
    },
    // entries_4
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
    },
    // entries_5
    {
        { 0x00000000, &gElliScheduleData.payload_storage[1] },
        { 0x000000F0, &gElliScheduleData.payload_storage[8] },
        { 0x000000FA, &gElliScheduleData.payload_storage[9] },
        { 0x0000012C, &gElliScheduleData.payload_storage[13] },
        { 0x00000136, &gElliScheduleData.payload_storage[1] },
    },
    // entries_6
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
    },
    // entries_7
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x000000B4, &gElliScheduleData.payload_storage[1] },
        { 0x000002D0, &gElliScheduleData.payload_storage[12] },
        { 0x00000348, &gElliScheduleData.payload_storage[11] },
    },
    // entries_8
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x0000012C, &gElliScheduleData.payload_storage[10] },
        { 0x000002D0, &gElliScheduleData.payload_storage[12] },
        { 0x00000348, &gElliScheduleData.payload_storage[11] },
    },
    // entries_9
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x000000B4, &gElliScheduleData.payload_storage[1] },
        { 0x000002D0, &gElliScheduleData.payload_storage[12] },
        { 0x00000348, &gElliScheduleData.payload_storage[11] },
    },
    // entries_10
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x0000012C, &gElliScheduleData.payload_storage[10] },
        { 0x000002D0, &gElliScheduleData.payload_storage[12] },
        { 0x00000348, &gElliScheduleData.payload_storage[11] },
    },
    // entries_11
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x0000012C, &gElliScheduleData.payload_storage[10] },
        { 0x000002D0, &gElliScheduleData.payload_storage[12] },
        { 0x00000348, &gElliScheduleData.payload_storage[11] },
    },
    // entries_12
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x0000012C, &gElliScheduleData.payload_storage[10] },
        { 0x000002D0, &gElliScheduleData.payload_storage[12] },
        { 0x00000348, &gElliScheduleData.payload_storage[11] },
    },
    // entries_13
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x000000F0, &gElliScheduleData.payload_storage[14] },
        { 0x000002D0, &gElliScheduleData.payload_storage[12] },
        { 0x00000348, &gElliScheduleData.payload_storage[11] },
    },
    // entries_14
    {
        { 0x00000000, &gElliScheduleData.payload_storage[12] },
        { 0x0000012C, &gElliScheduleData.payload_storage[10] },
        { 0x000002D0, &gElliScheduleData.payload_storage[14] },
    },
    // entries_15
    {
        { 0x00000000, &gElliScheduleData.payload_storage[11] },
    },
    // payload_storage
    {
        { gElliScheduleData.points_0, ARRAY_COUNT(gElliScheduleData.points_0), 344, 240, 20, 0, true },
        { nullptr, 0, 136, 107, 19, 0, false },
        { gElliScheduleData.points_2, ARRAY_COUNT(gElliScheduleData.points_2), 856, 164, 5, 0, false },
        { gElliScheduleData.points_3, ARRAY_COUNT(gElliScheduleData.points_3), 80, 88, 14, 0, true },
        { gElliScheduleData.points_4, ARRAY_COUNT(gElliScheduleData.points_4), 400, 160, 5, 0, false },
        { nullptr, 0, 56, 136, 15, 3, false },
        { gElliScheduleData.points_6, ARRAY_COUNT(gElliScheduleData.points_6), 688, 160, 5, 0, false },
        { gElliScheduleData.points_7, ARRAY_COUNT(gElliScheduleData.points_7), 400, 160, 5, 0, false },
        { gElliScheduleData.points_8, ARRAY_COUNT(gElliScheduleData.points_8), 340, 0, 2, 0, false },
        { nullptr, 0, 228, 145, 2, 1, false },
        { gElliScheduleData.points_10, ARRAY_COUNT(gElliScheduleData.points_10), 112, 76, 29, 0, true },
        { nullptr, 0, 440, -48, 29, 0, false },
        { gElliScheduleData.points_12, ARRAY_COUNT(gElliScheduleData.points_12), 256, 152, 29, 0, true },
        { gElliScheduleData.points_13, ARRAY_COUNT(gElliScheduleData.points_13), 228, 145, 2, 0, false },
        { nullptr, 0, 0, 0, 564, 1, false },
    },
    // points_0
    {
        { 296, 2, 120, 2, false },
        { 344, 2, 120, 3, false },
    },
    // points_2
    {
        { 2, 216, true },
        { 20, 400, false },
        { 22, 160, true },
    },
    // points_3
    {
        { 24, 2, 120, 1, false },
        { 80, 2, 120, 1, false },
    },
    // points_4
    {
        { 2, 216, true },
        { 14, 688, false },
        { 16, 160, true },
    },
    // points_6
    {
        { 2, 216, true },
        { 14, 400, false },
        { 16, 160, true },
    },
    // points_7
    {
        { 2, 216, true },
        { 20, 856, false },
        { 22, 164, true },
    },
    // points_8
    {
        { 6, 145, true },
        { 10, 228, false },
    },
    // points_10
    {
        { 108, 2, 120, 2, true },
        { 128, 2, 120, 3, false },
        { 76, 2, 120, 3, true },
        { 112, 2, 120, 2, false },
    },
    // points_12
    {
        { 96, 2, 0, 0, true },
        { 328, 2, 120, 3, false },
        { 256, 2, 0, 0, false },
        { 152, 2, 120, 0, true },
    },
    // points_13
    {
        { 4, 340, false },
        { 10, 0, true },
    },
};
