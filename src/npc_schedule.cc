#include "npc_schedule.hh"
#include "byte_search.h"
#include "npc_collection.hh"
#include "game_state.hh"
#include "npc_schedule_rick.hh"
#include "npc_schedule_popuri.hh"
#include "npc_schedule_lillia.hh"
#include "npc_schedule_child.hh"
#include "npc_schedule_cliff.hh"
#include "npc_schedule_zack.hh"
#include "npc_schedule_doctor.hh"
#include "npc_schedule_ellen.hh"
#include "npc_schedule_jeff.hh"
#include "npc_schedule_karen.hh"
#include "npc_schedule_sasha.hh"
#include "npc_schedule_doug.hh"
#include "npc_schedule_ann.hh"
#include "npc_schedule_lou.hh"
#include "npc_schedule_basil.hh"
#include "npc_schedule_mary.hh"
#include "npc_schedule_anna.hh"
#include "npc_schedule_won.hh"
#include "npc_schedule_thomas.hh"
#include "npc_schedule_elli.hh"
#include "npc_schedule_stu.hh"
#include "npc_schedule_duke.hh"
#include "npc_schedule_manna.hh"
#include "npc_schedule_van.hh"
#include "npc_schedule_harris.hh"
#include "npc_schedule_carter.hh"
#include "npc_schedule_kai.hh"
#include "npc_schedule_gray.hh"
#include "npc_schedule_saibara.hh"
#include "npc_schedule_gotz.hh"
#include "npc_schedule_may.hh"
#include "npc_schedule_barley.hh"

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "    .align 2, 0\n"
    "    thumb_func_start __11GameDayDateRC12GameCalendar\n"
    "__11GameDayDateRC12GameCalendar:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #12\n"
    "    adds\tr7, r0, #0\n"
    "    adds\tr5, r1, #0\n"
    "    ldrb\tr3, [r5, #1]\n"
    "    add\tr4, sp, #8\n"
    "    strb\tr3, [r4, #0]\n"
    "    ldrb\tr2, [r5, #0]\n"
    "    lsls\tr2, r2, #29\n"
    "    lsrs\tr2, r2, #29\n"
    "    lsls\tr0, r3, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    lsls\tr3, r3, #25\n"
    "    lsrs\tr3, r3, #27\n"
    "    adds\tr2, #6\n"
    "    lsls\tr1, r0, #4\n"
    "    subs\tr1, r1, r0\n"
    "    lsls\tr1, r1, #1\n"
    "    lsls\tr0, r2, #4\n"
    "    subs\tr0, r0, r2\n"
    "    lsls\tr0, r0, #3\n"
    "    adds\tr1, r1, r0\n"
    "    adds\tr3, r3, r1\n"
    "    mov\tr8, r4\n"
    "    cmp\tr3, #6\n"
    "    bls .LgameDayWeekdayReady\n"
    "    adds\tr0, r3, #0\n"
    "    movs\tr1, #7\n"
    "    bl __umodsi3\n"
    "    adds\tr3, r0, #0\n"
    ".LgameDayWeekdayReady:\n"
    "    movs\tr1, #8\n"
    "    negs\tr1, r1\n"
    "    movs\tr0, #7\n"
    "    ands\tr0, r3\n"
    "    ands\tr1, r6\n"
    "    adds\tr6, r1, #0\n"
    "    orrs\tr6, r0\n"
    "    movs\tr3, #200\n"
    "    str\tr3, [sp, #0]\n"
    "    ldrb\tr0, [r5, #0]\n"
    "    lsrs\tr2, r0, #3\n"
    "    lsls\tr1, r2, #3\n"
    "    subs\tr1, r1, r2\n"
    "    lsls\tr0, r0, #29\n"
    "    lsrs\tr0, r0, #29\n"
    "    adds\tr1, r1, r0\n"
    "    str\tr1, [sp, #4]\n"
    "    add\tr0, sp, #4\n"
    "    mov\tr2, sp\n"
    "    cmp\tr3, r1\n"
    "    bls .LgameDayYearReady\n"
    "    adds\tr2, r0, #0\n"
    ".LgameDayYearReady:\n"
    "    ldr\tr4, [r2, #0]\n"
    "    ldr\tr0, [r5, #0]\n"
    "    lsls\tr0, r0, #11\n"
    "    lsrs\tr0, r0, #27\n"
    "    cmp\tr0, #5\n"
    "    bhi .LgameDayStoreResult\n"
    "    mov\tr5, r8\n"
    "    ldrb\tr3, [r5, #0]\n"
    "    lsls\tr0, r3, #25\n"
    "    lsrs\tr2, r0, #27\n"
    "    cmp\tr2, #0\n"
    "    bne .LgameDayDecrementDay\n"
    "    lsls\tr0, r3, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    movs\tr1, #4\n"
    "    negs\tr1, r1\n"
    "    subs\tr0, #1\n"
    "    movs\tr2, #3\n"
    "    ands\tr0, r2\n"
    "    ands\tr1, r3\n"
    "    orrs\tr1, r0\n"
    "    strb\tr1, [r5, #0]\n"
    "    movs\tr2, #29\n"
    "    b .LgameDayStoreDay\n"
    ".LgameDayDecrementDay:\n"
    "    subs\tr2, #1\n"
    ".LgameDayStoreDay:\n"
    "    movs\tr0, #31\n"
    "    ands\tr2, r0\n"
    "    lsls\tr2, r2, #2\n"
    "    ldrb\tr1, [r5, #0]\n"
    "    movs\tr0, #125\t@ 0x7d\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r2\n"
    "    strb\tr0, [r5, #0]\n"
    "    mov\tr0, r8\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    lsls\tr0, r1, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    cmp\tr0, #3\n"
    "    bne .LgameDayRollbackWeekday\n"
    "    lsls\tr0, r1, #25\n"
    "    lsrs\tr0, r0, #27\n"
    "    cmp\tr0, #29\n"
    "    bne .LgameDayRollbackWeekday\n"
    "    subs\tr4, #1\n"
    ".LgameDayRollbackWeekday:\n"
    "    lsls\tr0, r6, #29\n"
    "    lsrs\tr0, r0, #29\n"
    "    movs\tr1, #6\n"
    "    cmp\tr0, #1\n"
    "    ble .LgameDayStoreWeekday\n"
    "    subs\tr1, r0, #1\n"
    ".LgameDayStoreWeekday:\n"
    "    movs\tr0, #7\n"
    "    ands\tr1, r0\n"
    "    movs\tr0, #8\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r6\n"
    "    adds\tr6, r0, #0\n"
    "    orrs\tr6, r1\n"
    ".LgameDayStoreResult:\n"
    "    strb\tr4, [r7, #0]\n"
    "    mov\tr1, r8\n"
    "    ldrb\tr0, [r1, #0]\n"
    "    lsls\tr0, r0, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    strb\tr0, [r7, #1]\n"
    "    add\tr0, sp, #8\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #25\n"
    "    lsrs\tr0, r0, #27\n"
    "    adds\tr0, #1\n"
    "    strb\tr0, [r7, #2]\n"
    "    lsls\tr0, r6, #29\n"
    "    lsrs\tr0, r0, #29\n"
    "    strb\tr0, [r7, #3]\n"
    "    adds\tr0, r7, #0\n"
    "    add\tsp, #12\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r1}\n"
    "    bx\tr1\n"
);


u8 const gNpcFestivalScheduleDates[] ALIGN(1) = {
    DATE_NEW_YEAR_FESTIVAL,
    DATE_SPRING_HORSE_RACE,
    DATE_COOKING_FESTIVAL,
    DATE_BEACH_DAY,
    DATE_CHICKEN_FESTIVAL,
    DATE_COW_FESTIVAL,
    DATE_FIREWORKS_FESTIVAL,
    DATE_MUSIC_FESTIVAL,
    DATE_HARVEST_FESTIVAL,
    DATE_FULL_MOON_FESTIVAL,
    DATE_FALL_HORSE_RACE,
    DATE_SHEEP_FESTIVAL,
    DATE_STARRY_NIGHT_FESTIVAL,
    DATE_YEAR_END_GATHERING,
};

extern "C" u32 IsNpcScheduleDateListed(u32 season, u32 day)
{
    // The caller supplies a one-based day.
    u32 key = season * 30 - 1;
    key += day;
    u8 const * first = gNpcFestivalScheduleDates;
    u8 const * end = first;
    end += ARRAY_COUNT(gNpcFestivalScheduleDates);
    u8 const * found = std::lower_bound(first, end, key, UnsignedByteLess());
    return found != end && !(key < *found);
}


void Npc::InitializeSchedule(ScheduleInfo const & info, GameStateSaveImage const * context)
{
    u32 selected = info.select_schedule(context);
    PathInfo const * path = nullptr;
    // Preserve all four native null/empty checks. num_schedules is not used
    // as a bound here; the selector supplies the index, without clamping it.
    if (info.schedules != nullptr) {
        Schedule const * schedule = info.schedules[selected];
        if (schedule != nullptr && schedule->num_time_entries != 0
            && schedule->time_entries != nullptr)
            path = schedule->time_entries[0].path;
    }
    ActorLocation initial = path != nullptr
        ? ActorLocation(Location(path->location_start, path->x_start, path->y_start), path->facing_start)
        : ActorLocation(Location(MAP_NONE, 0, 0), FACING_DOWN);
    SetLocation(initial);
    // The selected index is saved in five bits; the other route cursors
    // are reset. Their individual roles remain unclassified.
    unk_0C_0 = selected;
    unk_0C_5 = 0;
    unk_0D_2 = 0;
    unk_0D_7 = 0;
}

// Initialize the 31 regular NPC schedules, then the child when present.
void NpcCollection::InitializeSchedules(GameStateSaveImage const & state)
{
    lillia.InitializeSchedule(gLilliaScheduleData.descriptor, &state);
    rick.InitializeSchedule(gRickScheduleData.descriptor, &state);
    popuri.InitializeSchedule(gPopuriScheduleData.descriptor, &state);
    barley.InitializeSchedule(gBarleyScheduleData.descriptor, &state);
    may.InitializeSchedule(gMayScheduleData.descriptor, &state);
    saibara.InitializeSchedule(gSaibaraScheduleData.descriptor, &state);
    gray.InitializeSchedule(gGrayScheduleData.descriptor, &state);
    duke.InitializeSchedule(gDukeScheduleData.descriptor, &state);
    manna.InitializeSchedule(gMannaScheduleData.descriptor, &state);
    basil.InitializeSchedule(gBasilScheduleData.descriptor, &state);
    anna.InitializeSchedule(gAnnaScheduleData.descriptor, &state);
    mary.InitializeSchedule(gMaryScheduleData.descriptor, &state);
    thomas.InitializeSchedule(gThomasScheduleData.descriptor, &state);
    harris.InitializeSchedule(gHarrisScheduleData.descriptor, &state);
    ellen.InitializeSchedule(gEllenScheduleData.descriptor, &state);
    stu.InitializeSchedule(gStuScheduleData.descriptor, &state);
    jeff.InitializeSchedule(gJeffScheduleData.descriptor, &state);
    sasha.InitializeSchedule(gSashaScheduleData.descriptor, &state);
    karen.InitializeSchedule(gKarenScheduleData.descriptor, &state);
    doctor.InitializeSchedule(gDoctorScheduleData.descriptor, &state);
    elli.InitializeSchedule(gElliScheduleData.descriptor, &state);
    carter.InitializeSchedule(gCarterScheduleData.descriptor, &state);
    cliff.InitializeSchedule(gCliffScheduleData.descriptor, &state);
    doug.InitializeSchedule(gDougScheduleData.descriptor, &state);
    ann.InitializeSchedule(gAnnScheduleData.descriptor, &state);
    kai.InitializeSchedule(gKaiScheduleData.descriptor, &state);
    gotz.InitializeSchedule(gGotzScheduleData.descriptor, &state);
    zack.InitializeSchedule(gZackScheduleData.descriptor, &state);
    won.InitializeSchedule(gWonScheduleData.descriptor, &state);
    van.InitializeSchedule(gVanScheduleData.descriptor, &state);
    lou.InitializeSchedule(gLouScheduleData.descriptor, &state);
    Child * current_child = GetChild();
    if (current_child != nullptr) {
        current_child->InitializeSchedule(gChildScheduleData.descriptor, &state);
    }
}
