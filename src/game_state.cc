#include "prelude.h"
#include FOMT_TEXT_INCLUDE(game_state.cc)
#include "game_state.hh"
#include "game_scene_state.hh"
#include "unknown_types.hh"
#include "sram_access.hh"
#include "sram_image.hh"
#include <stdlib.h>

u32 GenerateGameCubeLinkSaveId()
{
    u32 value;
    do {
        value = rand();
    } while (value == 0);
    return value;
}

static inline u32 const & BoundDayIndex(u32 const & limit, u32 const & index)
{
    return index < limit ? index : limit;
}

// Startup placement requires all plots to be unoccupied and empty, unlike
// the weather-update placement path. Try at most 100 random coordinates.
static inline bool FindInitialSpot(Field<43, 25> const & field, u8 footprint_width, i32 (&pos)[2]) {
    bool big = footprint_width == 2;
    for (u32 attempt = 0; attempt < 100; ++attempt) {
        int x, y;
        if (big) {
            x = static_cast<u32>(rand()) % 42;
            y = static_cast<u32>(rand()) % 24;
        } else {
            x = static_cast<u32>(rand()) % 43;
            y = static_cast<u32>(rand()) % 25;
        }
        if (field.PlotAt(x, y).HasLargeObstacle()) continue;
        if (big) {
            if (field.PlotAt(x + 1, y).HasLargeObstacle()) continue;
            if (field.PlotAt(x, y + 1).HasLargeObstacle()) continue;
            if (field.PlotAt(x + 1, y + 1).HasLargeObstacle()) continue;
        }
        if (field.PlotAt(x, y).GetContentsStage() != 0) continue;
        if (big) {
            if (field.PlotAt(x + 1, y).GetContentsStage() != 0) continue;
            if (field.PlotAt(x, y + 1).GetContentsStage() != 0) continue;
            if (field.PlotAt(x + 1, y + 1).GetContentsStage() != 0) continue;
        }
        pos[0] = x;
        pos[1] = y;
        return true;
    }
    return false;
}
static inline void PutInitialItem(Field<43, 25> & field, int id) {
    i32 pos[2];
    bool found = FindInitialSpot(field, id > 0x1A ? 2 : 1, pos);
    if (found) {
        field.PlotAt(pos[0], pos[1]).SetContents(id, 8);
        if (id > 0x1A) {
            field.PlotAt(pos[0] + 1, pos[1]).SetContents(id + 1, 8);
            field.PlotAt(pos[0], pos[1] + 1).SetContents(id + 2, 8);
            field.PlotAt(pos[0] + 1, pos[1] + 1).SetContents(id + 3, 8);
        }
    }
}
GameStateSaveImage::GameStateSaveImage(char const * farm_name, char const * player_name,
    GameDate birthday, char const * dog_name)
    : owns_mountain_cottage(false), owns_town_cottage(false), owns_seaside_cottage(false), obtained_mythic_tool(false), offered_small_fish_at_beach(false),
      sprite_harvesting_record(0), sprite_animal_care_record(0), sprite_watering_record(0),
      mountain_cottage_fireplace_lit(false), town_cottage_fireplace_lit(false),
      clock(GameCalendar(1, GameDate(SEASON_SPRING, BoundDayIndex(DAY_30 - 1, DAY_01 - 1) + 1), GameTime(6, 0))),
      farm(farm_name), farmer(player_name, birthday), dog(dog_name), ball_location(MAP_NONE, 0, 0),
      link_record(GenerateGameCubeLinkSaveId()), scripted_npc_control(0), shooting_star_shipping_bonus(0)
{
    dog.AddAffection(50);
    for (u32 i = 0; i < 10; ++i) PutInitialItem(farm.field, 0x1F);
    for (u32 i = 0; i < 5; ++i) PutInitialItem(farm.field, 0x23);
    for (u32 i = 0; i < 10; ++i) PutInitialItem(farm.field, 0x1B);
    for (u32 i = 0; i < 300; ++i) PutInitialItem(farm.field, 0x15);
    for (u32 i = 0; i < 50; ++i) PutInitialItem(farm.field, 0x16);
    for (u32 i = 0; i < 50; ++i) PutInitialItem(farm.field, 0x17);
}

bool GameStateSaveImage::HasMountainCottage() const { return owns_mountain_cottage; }
bool GameStateSaveImage::HasTownCottage() const { return owns_town_cottage; }
bool GameStateSaveImage::HasSeasideCottage() const { return owns_seaside_cottage; }
bool GameStateSaveImage::HasObtainedMythicTool() const { return obtained_mythic_tool; }

// Every present animal must have affection >= 200. Missing horse, chicken,
// cow or sheep slots are ignored; the dog is always checked. Do not return
// early: the native routine visits every slot even after a failed check.
bool GameStateSaveImage::AllAnimalsHaveHighAffection() const
{
    bool result = true;
    if (dog.GetAffection() < 200)
        result = false;

    Horse const * horse = farm.GetHorse();
    if (horse != nullptr && horse->GetAffection() < 200)
        result = false;

    for (u32 i = 0; i < farm.coop.GetCapacity(); ++i) {
        Chicken const * chicken = farm.coop.GetChicken(i);
        if (chicken != nullptr && chicken->GetAffection() < 200)
            result = false;
    }

    for (u32 i = 0; i < farm.barn.GetCapacity(); ++i) {
        Animal const * animal = farm.barn.GetCow(i);
        if (animal == nullptr)
            animal = farm.barn.GetSheep(i);
        if (animal != nullptr && animal->GetAffection() < 200)
            result = false;
    }
    return result;
}

bool GameStateSaveImage::HasOfferedSmallFishAtBeach() const { return offered_small_fish_at_beach; }
u32 GameStateSaveImage::GetHarvestingMinigameRecord() const { return sprite_harvesting_record; }
u32 GameStateSaveImage::GetAnimalCareMinigameRecord() const { return sprite_animal_care_record; }
u32 GameStateSaveImage::GetWateringMinigameRecord() const { return sprite_watering_record; }
void GameStateSaveImage::MarkMountainCottageOwned() { owns_mountain_cottage = true; }
void GameStateSaveImage::MarkTownCottageOwned() { owns_town_cottage = true; }
void GameStateSaveImage::MarkSeasideCottageOwned() { owns_seaside_cottage = true; }
void GameStateSaveImage::MarkMythicToolObtained() { obtained_mythic_tool = true; }

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "    thumb_func_start DayUpdate__18GameStateSaveImage\n"
    "DayUpdate__18GameStateSaveImage:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x1c\n"
    "    adds r6, r0, #0\n"
    "    ldrb r1, [r6]\n"
    "    movs r0, #0x11\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    strb r0, [r6]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    str r0, [r6, #8]\n"
    "    ldrb r0, [r6, #0x11]\n"
    "    lsls r1, r0, #0x1e\n"
    "    movs r3, #3\n"
    "    lsrs r1, r1, #0x1e\n"
    "    movs r4, #4\n"
    "    rsbs r4, r4, #0\n"
    "    adds r2, r4, #0\n"
    "    mov r5, sb\n"
    "    ands r2, r5\n"
    "    orrs r2, r1\n"
    "    mov sb, r2\n"
    "    lsls r0, r0, #0x19\n"
    "    lsrs r0, r0, #0x1b\n"
    "    adds r0, #1\n"
    "    adds r5, r0, #1\n"
    "    cmp r0, #0x1e\n"
    "    bne .Ljp_08010F82\n"
    "    lsls r0, r2, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    adds r0, #1\n"
    "    ands r0, r3\n"
    "    ands r2, r4\n"
    "    orrs r2, r0\n"
    "    mov sb, r2\n"
    "    movs r5, #1\n"
    ".Ljp_08010F82:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    "    movs r2, #0\n"
    "    movs r1, #0x14\n"
    "    adds r1, r1, r6\n"
    "    mov sl, r1\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x11\n"
    "    str r0, [sp, #0x18]\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #8\n"
    "    str r1, [sp, #0x14]\n"
    "    mov r1, sb\n"
    "    lsls r0, r1, #0x1e\n"
    "    lsrs r3, r0, #0x1e\n"
    "    ldr r4, .Ljp_080110CC @ =gMandatorySunnyCalendarDates\n"
    ".Ljp_08010FA2:\n"
    "    adds r0, r2, r4\n"
    "    ldrb r1, [r0]\n"
    "    lsls r0, r1, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r3, r0\n"
    "    bne .Ljp_08010FBA\n"
    "    lsls r0, r1, #0x19\n"
    "    lsrs r0, r0, #0x1b\n"
    "    cmp r5, r0\n"
    "    bne .Ljp_08010FBA\n"
    "    movs r0, #1\n"
    "    mov r8, r0\n"
    ".Ljp_08010FBA:\n"
    "    adds r2, #1\n"
    "    cmp r2, #0x18\n"
    "    ble .Ljp_08010FA2\n"
    "    ldr r1, .Ljp_080110D0 @ =0x00001CD4\n"
    "    adds r4, r6, r1\n"
    "    adds r0, r4, #0\n"
    "    bl GetPartnerCharacterId__C13NpcCollection\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08011036\n"
    "    adds r0, r4, #0\n"
    "    bl GetWeddingDate__C13NpcCollection\n"
    "    adds r4, r0, #0\n"
    "    mov ip, r4\n"
    "    movs r3, #0xc8\n"
    "    str r3, [sp, #4]\n"
    "    ldrb r0, [r6, #0x10]\n"
    "    lsrs r2, r0, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r1, r2\n"
    "    lsls r0, r0, #0x1d\n"
    "    lsrs r0, r0, #0x1d\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #8]\n"
    "    add r0, sp, #8\n"
    "    add r2, sp, #4\n"
    "    cmp r3, r1\n"
    "    bls .Ljp_08010FF6\n"
    "    adds r2, r0, #0\n"
    ".Ljp_08010FF6:\n"
    "    ldr r7, [r2]\n"
    "    str r3, [sp, #0xc]\n"
    "    ldrb r0, [r4]\n"
    "    lsrs r2, r0, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r1, r2\n"
    "    lsls r0, r0, #0x1d\n"
    "    lsrs r0, r0, #0x1d\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #0x10]\n"
    "    add r2, sp, #0x10\n"
    "    add r0, sp, #0xc\n"
    "    cmp r3, r1\n"
    "    bls .Ljp_08011014\n"
    "    adds r0, r2, #0\n"
    ".Ljp_08011014:\n"
    "    ldr r0, [r0]\n"
    "    cmp r7, r0\n"
    "    bne .Ljp_08011036\n"
    "    mov r0, sb\n"
    "    lsls r1, r0, #0x1e\n"
    "    mov r0, ip\n"
    "    ldrb r2, [r0, #1]\n"
    "    lsls r0, r2, #0x1e\n"
    "    cmp r1, r0\n"
    "    bne .Ljp_08011036\n"
    "    lsls r0, r2, #0x19\n"
    "    lsrs r0, r0, #0x1b\n"
    "    adds r0, #1\n"
    "    cmp r5, r0\n"
    "    bne .Ljp_08011036\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    ".Ljp_08011036:\n"
    "    ldr r5, .Ljp_080110D4 @ =0x00001D6C\n"
    "    adds r4, r6, r5\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bne .Ljp_08011052\n"
    "    adds r0, r4, #0\n"
    "    bl GetDaysSinceRivalEvent__C12Bachelorette\n"
    "    cmp r0, #5\n"
    "    bne .Ljp_08011052\n"
    "    movs r0, #1\n"
    "    mov r8, r0\n"
    ".Ljp_08011052:\n"
    "    ldr r1, .Ljp_080110D8 @ =0x00001E28\n"
    "    adds r4, r6, r1\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bne .Ljp_0801106E\n"
    "    adds r0, r4, #0\n"
    "    bl GetDaysSinceRivalEvent__C12Bachelorette\n"
    "    cmp r0, #5\n"
    "    bne .Ljp_0801106E\n"
    "    movs r5, #1\n"
    "    mov r8, r5\n"
    ".Ljp_0801106E:\n"
    "    ldr r0, .Ljp_080110DC @ =0x00001EB8\n"
    "    adds r4, r6, r0\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bne .Ljp_0801108A\n"
    "    adds r0, r4, #0\n"
    "    bl GetDaysSinceRivalEvent__C12Bachelorette\n"
    "    cmp r0, #5\n"
    "    bne .Ljp_0801108A\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    ".Ljp_0801108A:\n"
    "    ldr r5, .Ljp_080110E0 @ =0x00001EE4\n"
    "    adds r4, r6, r5\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bne .Ljp_080110A6\n"
    "    adds r0, r4, #0\n"
    "    bl GetDaysSinceRivalEvent__C12Bachelorette\n"
    "    cmp r0, #5\n"
    "    bne .Ljp_080110A6\n"
    "    movs r0, #1\n"
    "    mov r8, r0\n"
    ".Ljp_080110A6:\n"
    "    ldr r1, .Ljp_080110E4 @ =0x00001F38\n"
    "    adds r4, r6, r1\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bne .Ljp_080110C2\n"
    "    adds r0, r4, #0\n"
    "    bl GetDaysSinceRivalEvent__C12Bachelorette\n"
    "    cmp r0, #5\n"
    "    bne .Ljp_080110C2\n"
    "    movs r5, #1\n"
    "    mov r8, r5\n"
    ".Ljp_080110C2:\n"
    "    mov r0, r8\n"
    "    cmp r0, #1\n"
    "    bne .Ljp_080110E8\n"
    "    movs r0, #0\n"
    "    b .Ljp_0801114A\n"
    "    .align 2, 0\n"
    ".Ljp_080110CC: .word gMandatorySunnyCalendarDates\n"
    ".Ljp_080110D0: .word 0x00001CD4\n"
    ".Ljp_080110D4: .word 0x00001D6C\n"
    ".Ljp_080110D8: .word 0x00001E28\n"
    ".Ljp_080110DC: .word 0x00001EB8\n"
    ".Ljp_080110E0: .word 0x00001EE4\n"
    ".Ljp_080110E4: .word 0x00001F38\n"
    ".Ljp_080110E8:\n"
    "    bl rand\n"
    "    asrs r2, r0, #2\n"
    "    movs r0, #0xff\n"
    "    ands r2, r0\n"
    "    mov r1, sb\n"
    "    lsls r0, r1, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #1\n"
    "    beq .Ljp_08011118\n"
    "    cmp r0, #1\n"
    "    bgt .Ljp_08011106\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_08011110\n"
    "    b .Ljp_0801114C\n"
    ".Ljp_08011106:\n"
    "    cmp r0, #2\n"
    "    beq .Ljp_0801112A\n"
    "    cmp r0, #3\n"
    "    beq .Ljp_08011136\n"
    "    b .Ljp_0801114C\n"
    ".Ljp_08011110:\n"
    "    cmp r2, #0xb3\n"
    "    bls .Ljp_0801114A\n"
    "    movs r0, #1\n"
    "    b .Ljp_0801114A\n"
    ".Ljp_08011118:\n"
    "    cmp r2, #0xe5\n"
    "    bhi .Ljp_08011120\n"
    "    movs r0, #0\n"
    "    b .Ljp_0801114A\n"
    ".Ljp_08011120:\n"
    "    subs r2, #0xe6\n"
    "    cmp r2, #0xc\n"
    "    bls .Ljp_0801114A\n"
    "    movs r0, #3\n"
    "    b .Ljp_0801114A\n"
    ".Ljp_0801112A:\n"
    "    cmp r2, #0xcd\n"
    "    bhi .Ljp_08011132\n"
    "    movs r0, #0\n"
    "    b .Ljp_0801114A\n"
    ".Ljp_08011132:\n"
    "    movs r0, #1\n"
    "    b .Ljp_0801114A\n"
    ".Ljp_08011136:\n"
    "    cmp r2, #0x7f\n"
    "    bhi .Ljp_0801113E\n"
    "    movs r0, #0\n"
    "    b .Ljp_0801114A\n"
    ".Ljp_0801113E:\n"
    "    subs r2, #0x80\n"
    "    cmp r2, #0x65\n"
    "    bhi .Ljp_08011148\n"
    "    movs r0, #2\n"
    "    b .Ljp_0801114A\n"
    ".Ljp_08011148:\n"
    "    movs r0, #4\n"
    ".Ljp_0801114A:\n"
    "    str r0, [r6, #0xc]\n"
    ".Ljp_0801114C:\n"
    "    ldr r1, [r6, #8]\n"
    "    mov r0, sl\n"
    "    ldr r2, [sp, #0x18]\n"
    "    bl DayUpdate__4FarmiRC8GameDate\n"
    "    ldrb r1, [r6, #0x11]\n"
    "    lsls r0, r1, #0x19\n"
    "    lsrs r0, r0, #0x1b\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08011180\n"
    "    lsls r0, r1, #0x1e\n"
    "    lsrs r7, r0, #0x1e\n"
    "    ldr r5, .Ljp_080111E0 @ =0x000009DC\n"
    "    adds r4, r6, r5\n"
    "    ldr r1, .Ljp_080111E4 @ =0x00001AA8\n"
    "    adds r0, r6, r1\n"
    "    cmp r4, r0\n"
    "    bhs .Ljp_08011180\n"
    "    adds r5, r0, #0\n"
    ".Ljp_08011172:\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r7, #0\n"
    "    bl OnSeasonChange__9FieldPlot6Season\n"
    "    adds r4, #4\n"
    "    cmp r4, r5\n"
    "    blo .Ljp_08011172\n"
    ".Ljp_08011180:\n"
    "    ldr r0, .Ljp_080111E8 @ =0x00001BD8\n"
    "    adds r5, r6, r0\n"
    "    adds r0, r5, #0\n"
    "    bl UpdateFarmerDailyCounters\n"
    "    ldr r1, .Ljp_080111EC @ =0x00001C70\n"
    "    adds r0, r6, r1\n"
    "    bl DayUpdate__3Dog\n"
    "    ldr r1, .Ljp_080111F0 @ =0x00002C74\n"
    "    adds r0, r6, r1\n"
    "    bl UpdateTVShoppingDeliveryCountdown\n"
    "    ldr r0, .Ljp_080111F4 @ =0x00001CD4\n"
    "    adds r4, r6, r0\n"
    "    ldr r1, .Ljp_080111F8 @ =0x0000214C\n"
    "    adds r2, r6, r1\n"
    "    mov r0, sl\n"
    "    str r0, [sp]\n"
    "    adds r0, r4, #0\n"
    "    ldr r1, [sp, #0x14]\n"
    "    adds r3, r5, #0\n"
    "    bl DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl InitializeSchedules__13NpcCollectionRC18GameStateSaveImage\n"
    "    ldr r1, .Ljp_080111FC @ =0x00001F64\n"
    "    adds r4, r6, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsConstructionComplete__C4Gotz\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_080111CA\n"
    "    b .Ljp_08011308\n"
    ".Ljp_080111CA:\n"
    "    adds r0, r4, #0\n"
    "    bl GetConstruction__C4Gotz\n"
    "    cmp r0, #0xd\n"
    "    bls .Ljp_080111D6\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_080111D6:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Ljp_08011200 @ =.Ljp_08011204\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_080111E0: .word 0x000009DC\n"
    ".Ljp_080111E4: .word 0x00001AA8\n"
    ".Ljp_080111E8: .word 0x00001BD8\n"
    ".Ljp_080111EC: .word 0x00001C70\n"
    ".Ljp_080111F0: .word 0x00002C74\n"
    ".Ljp_080111F4: .word 0x00001CD4\n"
    ".Ljp_080111F8: .word 0x0000214C\n"
    ".Ljp_080111FC: .word 0x00001F64\n"
    ".Ljp_08011200: .word .Ljp_08011204\n"
    ".Ljp_08011204: @ jump table\n"
    "    .word .Ljp_080112F8 @ case 0\n"
    "    .word .Ljp_0801123C @ case 1\n"
    "    .word .Ljp_0801125C @ case 2\n"
    "    .word .Ljp_08011268 @ case 3\n"
    "    .word .Ljp_08011274 @ case 4\n"
    "    .word .Ljp_0801127C @ case 5\n"
    "    .word .Ljp_0801128A @ case 6\n"
    "    .word .Ljp_08011298 @ case 7\n"
    "    .word .Ljp_080112A6 @ case 8\n"
    "    .word .Ljp_080112B4 @ case 9\n"
    "    .word .Ljp_080112C2 @ case 10\n"
    "    .word .Ljp_080112D0 @ case 11\n"
    "    .word .Ljp_080112DE @ case 12\n"
    "    .word .Ljp_080112EC @ case 13\n"
    ".Ljp_0801123C:\n"
    "    movs r5, #0xfa\n"
    "    lsls r5, r5, #1\n"
    "    adds r4, r6, r5\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradeLevel__C9FarmHouse\n"
    "    cmp r0, #1\n"
    "    bhi .Ljp_08011254\n"
    "    adds r0, r4, #0\n"
    "    bl UpgradeHouseLevel__9FarmHouse\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_08011254:\n"
    "    adds r0, r4, #0\n"
    "    bl AddBathroom__9FarmHouse\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_0801125C:\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r6, r1\n"
    "    bl Upgrade__4Coop\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_08011268:\n"
    "    movs r5, #0xbe\n"
    "    lsls r5, r5, #3\n"
    "    adds r0, r6, r5\n"
    "    bl Upgrade__4Barn\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_08011274:\n"
    "    adds r0, r6, #0\n"
    "    bl MarkTownCottageOwned__18GameStateSaveImage\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_0801127C:\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r6, r1\n"
    "    movs r1, #0\n"
    "    bl SetWindowStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_0801128A:\n"
    "    movs r5, #0xfa\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r6, r5\n"
    "    movs r1, #1\n"
    "    bl SetWindowStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_08011298:\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r6, r1\n"
    "    movs r1, #2\n"
    "    bl SetWindowStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_080112A6:\n"
    "    movs r5, #0xfa\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r6, r5\n"
    "    movs r1, #0\n"
    "    bl SetMailboxStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_080112B4:\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r6, r1\n"
    "    movs r1, #1\n"
    "    bl SetMailboxStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_080112C2:\n"
    "    movs r5, #0xfa\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r6, r5\n"
    "    movs r1, #2\n"
    "    bl SetMailboxStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_080112D0:\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r6, r1\n"
    "    movs r1, #0\n"
    "    bl SetDoghouseStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_080112DE:\n"
    "    movs r5, #0xfa\n"
    "    lsls r5, r5, #1\n"
    "    adds r0, r6, r5\n"
    "    movs r1, #1\n"
    "    bl SetDoghouseStyle__9FarmHouseUi\n"
    "    b .Ljp_080112F8\n"
    ".Ljp_080112EC:\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r6, r1\n"
    "    movs r1, #2\n"
    "    bl SetDoghouseStyle__9FarmHouseUi\n"
    ".Ljp_080112F8:\n"
    "    ldr r5, .Ljp_08011304 @ =0x00001F64\n"
    "    adds r0, r6, r5\n"
    "    bl FinishConstruction__4Gotz\n"
    "    b .Ljp_0801130E\n"
    "    .align 2, 0\n"
    ".Ljp_08011304: .word 0x00001F64\n"
    ".Ljp_08011308:\n"
    "    adds r0, r4, #0\n"
    "    bl UpdateConstructionWorksite__4Gotz\n"
    ".Ljp_0801130E:\n"
    "    ldr r0, .Ljp_08011334 @ =0x00001DAC\n"
    "    adds r4, r6, r0\n"
    "    adds r0, r4, #0\n"
    "    bl IsOrderComplete__C7Saibara\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0801138A\n"
    "    adds r0, r4, #0\n"
    "    bl GetOrder__C7Saibara\n"
    "    cmp r0, #0x24\n"
    "    beq .Ljp_08011358\n"
    "    cmp r0, #0x24\n"
    "    bgt .Ljp_08011338\n"
    "    cmp r0, #0x23\n"
    "    beq .Ljp_0801133E\n"
    "    b .Ljp_0801138A\n"
    "    .align 2, 0\n"
    ".Ljp_08011334: .word 0x00001DAC\n"
    ".Ljp_08011338:\n"
    "    cmp r0, #0x25\n"
    "    beq .Ljp_08011372\n"
    "    b .Ljp_0801138A\n"
    ".Ljp_0801133E:\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #3\n"
    "    adds r4, r6, r1\n"
    "    adds r0, r4, #0\n"
    "    bl method_0800C5C4__C4Coop\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0801138A\n"
    "    adds r0, r4, #0\n"
    "    bl method_0800C888__4Coop\n"
    "    b .Ljp_0801138A\n"
    ".Ljp_08011358:\n"
    "    movs r5, #0xbe\n"
    "    lsls r5, r5, #3\n"
    "    adds r4, r6, r5\n"
    "    adds r0, r4, #0\n"
    "    bl method_0800CF00__C4Barn\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0801138A\n"
    "    adds r0, r4, #0\n"
    "    bl method_0800D3A0__4Barn\n"
    "    b .Ljp_0801138A\n"
    ".Ljp_08011372:\n"
    "    movs r0, #0xbe\n"
    "    lsls r0, r0, #3\n"
    "    adds r4, r6, r0\n"
    "    adds r0, r4, #0\n"
    "    bl method_0800CF08__C4Barn\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0801138A\n"
    "    adds r0, r4, #0\n"
    "    bl method_0800D3B8__4Barn\n"
    ".Ljp_0801138A:\n"
    "    ldrb r0, [r6, #0x11]\n"
    "    lsls r0, r0, #0x19\n"
    "    lsrs r0, r0, #0x1b\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_080113A4\n"
    "    ldr r1, .Ljp_080113A0 @ =0x00001AA8\n"
    "    adds r0, r6, r1\n"
    "    bl StartMoneyAccountSeason\n"
    "    b .Ljp_080113AC\n"
    "    .align 2, 0\n"
    ".Ljp_080113A0: .word 0x00001AA8\n"
    ".Ljp_080113A4:\n"
    "    ldr r5, .Ljp_080113E0 @ =0x00001AA8\n"
    "    adds r0, r6, r5\n"
    "    bl StartMoneyAccountDay\n"
    ".Ljp_080113AC:\n"
    "    ldr r1, .Ljp_080113E4 @ =0x000034C8\n"
    "    adds r0, r6, r1\n"
    "    bl Reset__14FieldItemState\n"
    "    ldr r5, .Ljp_080113E8 @ =0x000034DC\n"
    "    adds r0, r6, r5\n"
    "    bl ResetWildDogRuntimeState\n"
    "    ldrb r1, [r6, #3]\n"
    "    movs r0, #0x7f\n"
    "    ands r0, r1\n"
    "    strb r0, [r6, #3]\n"
    "    ldrb r1, [r6, #4]\n"
    "    movs r0, #2\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    strb r0, [r6, #4]\n"
    "    add sp, #0x1c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Ljp_080113E0: .word 0x00001AA8\n"
    ".Ljp_080113E4: .word 0x000034C8\n"
    ".Ljp_080113E8: .word 0x000034DC\n"
);


bool GameStateSaveImage::CollectShippingRevenue()
{
    u32 value = farm.shipping_bin.GetValueShipped();
    AddMoneyToAccount(&money_account, value);
    // The shooting-star wish doubles this settlement, even if it is zero.
    // Consume the pending bonus here; do not change product prices.
    if (shooting_star_shipping_bonus != 0) {
        AddMoneyToAccount(&money_account, value);
        shooting_star_shipping_bonus = 0;
    }
    farm.shipping_bin.ResetValueShipped();
    return value != 0;
}

void GameStateSaveImage::MarkSmallFishOfferedAtBeach() { offered_small_fish_at_beach = true; }

bool GameStateSaveImage::UpdateHarvestingMinigameRecord(u32 value)
{
    if (value > 99) value = 99;
    if (sprite_harvesting_record < value) {
        sprite_harvesting_record = value;
        return true;
    }
    return false;
}

bool GameStateSaveImage::UpdateAnimalCareMinigameRecord(u32 value)
{
    if (value > 99) value = 99;
    if (sprite_animal_care_record < value) {
        sprite_animal_care_record = value;
        return true;
    }
    return false;
}

bool GameStateSaveImage::UpdateWateringMinigameRecord(u32 value)
{
    if (value > 99) value = 99;
    if (sprite_watering_record < value) {
        sprite_watering_record = value;
        return true;
    }
    return false;
}

void InitializeGameDisplayOptions(GameDisplayOptions * options)
{
    options->control_scheme = 0;
    options->show_clock = 1;
    options->show_portrait = 1;
    options->show_nameplate = 1;
}

void InitializeTVShoppingOrderState(TVShoppingOrderState * state)
{
    state->selection = TV_SHOPPING_ITEM_NONE;
    state->pending_item = TV_SHOPPING_ITEM_NONE;
    state->countdown = 0;
}

u32 GetTVShoppingSelection(TVShoppingOrderState const * state)
{
    return state->selection;
}

u32 GetTVShoppingPendingItem(TVShoppingOrderState const * state)
{
    return state->pending_item;
}

bool IsTVShoppingDeliveryReady(TVShoppingOrderState const * state)
{
    return state->pending_item != TV_SHOPPING_ITEM_NONE && state->countdown == 0;
}

void SetTVShoppingSelection(TVShoppingOrderState * state, u32 item)
{
    state->selection = item;
}

void ConfirmTVShoppingOrder(TVShoppingOrderState * state)
{
    state->pending_item = state->selection;
    state->countdown = 2;
}

void CompleteTVShoppingDelivery(TVShoppingOrderState * state)
{
    if (state->pending_item == state->selection)
        state->selection = TV_SHOPPING_ITEM_NONE;
    state->pending_item = TV_SHOPPING_ITEM_NONE;
}

void UpdateTVShoppingDeliveryCountdown(TVShoppingOrderState * state)
{
    if (state->selection != TV_SHOPPING_ITEM_NONE &&
        state->pending_item != TV_SHOPPING_ITEM_NONE && state->countdown != 0)
        --state->countdown;
}

u32 CalculateSaveImageChecksum(u8 const * data, u32 count)
{
    u32 sum = 0;
    if (data != nullptr && count != 0) {
        u8 const * cursor = data;
        do {
            sum += *cursor++;
        } while (--count != 0);
    }
    return sum;
}

u32 GetSaveImageRecordSize()
{
    return sizeof(SramSaveRecord);
}

u32 WriteGameStateSaveImage(GameStateSaveImage const * image, SramAccess * access, u32 offset)
{
    u32 const record_offset = offset;
    u32 const size = sizeof(*image);
    u32 error;
    u32 stage;
    u32 checksum;

    if (!access->Write(offset, &size, sizeof(size))) {
        error = gSramAccessStatus;
        stage = GAME_STATE_SAVE_WRITE_SIZE_ERROR;
        goto failed;
    }

    offset += offsetof(SramSaveRecord, image);
    if (!access->Write(offset, image, size)) {
        error = gSramAccessStatus;
        stage = GAME_STATE_SAVE_WRITE_IMAGE_ERROR;
        goto failed;
    }

    offset = record_offset + offsetof(SramSaveRecord, checksum);
    checksum = CalculateSaveImageChecksum(reinterpret_cast<u8 const *>(image), size);
    if (access->Write(offset, &checksum, sizeof(checksum)))
        return 0;

    error = gSramAccessStatus;
    stage = GAME_STATE_SAVE_WRITE_CHECKSUM_ERROR;
failed:
    return error | stage;
}

GameStateSaveImage::GameStateSaveImage(SramAccess & access, u32 offset, u32 & status)
    : farm(gText_LoadError), farmer(gText_LoadError, GameDate(SEASON_SPRING, 0)),
      dog(gText_LoadError), ball_location(MAP_NONE, 0, 0), link_record(1)
{
    status = 0;
    u32 stored_size = 0;
    // Use the validated length for both the image read and its checksum.
    u32 image_bytes;
    if (!access.Read(&stored_size, offset, sizeof(stored_size)) ||
        (image_bytes = stored_size) != sizeof(*this)) {
        status |= GAME_STATE_SAVE_READ_RECORD_ERROR | SramAccess::GetStatus();
        return;
    }
    if (!access.Read(this, offset + offsetof(SramSaveRecord, image), image_bytes)) {
        status |= GAME_STATE_SAVE_READ_IMAGE_ERROR | SramAccess::GetStatus();
        return;
    }
    u32 const checksum_offset = offset + offsetof(SramSaveRecord, checksum);
    u32 checksum = 0;
    if (!access.Read(&checksum, checksum_offset, sizeof(checksum))) {
        status |= GAME_STATE_SAVE_READ_CHECKSUM_ERROR | SramAccess::GetStatus();
        return;
    }
    if (CalculateSaveImageChecksum(reinterpret_cast<u8 const *>(this), image_bytes) != checksum)
        status |= GAME_STATE_SAVE_READ_RECORD_ERROR | SramAccess::GetStatus();
}

asm_unified(
    ".text\n"
    "\n"
    "    @ Append matching chicken, cow and sheep names to the existing message.\n"
    "    @ Text pointers are relocations; this 932-byte body remains native.\n"
    "    thumb_func_start AppendAnimalMemorialNames\n"
    "AppendAnimalMemorialNames: @ 0x08011934\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x2c\n"
    "    str r0, [sp, #8]\n"
    "    str r1, [sp, #0xc]\n"
    "    mov sb, r2\n"
    "    ldr r1, .Lmemorial_names_01 @ =gText_AnimalMemorial_LineBreak\n"
    "    mov r0, sp\n"
    "    movs r2, #3\n"
    "    bl memcpy\n"
    "    add r0, sp, #4\n"
    "    ldr r1, .Lmemorial_names_02 @ =gText_AnimalMemorial_Continue\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x10]\n"
    "    movs r1, #0\n"
    "    mov sl, r1\n"
    "    ldr r0, [sp, #8]\n"
    "    adds r0, #0x8c\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Coop\n"
    "    str r0, [sp, #0x14]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x18]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    cmp sl, r1\n"
    "    bhs .Lmemorial_names_11\n"
    ".Lmemorial_names_00:\n"
    "    ldr r0, [sp, #8]\n"
    "    adds r0, #0x8c\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    ldr r1, [sp, #0x18]\n"
    "    bl GetChicken__4CoopUi\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    beq .Lmemorial_names_10\n"
    "    bl GetLifeState__C9Livestock\n"
    "    ldr r1, [sp, #0xc]\n"
    "    cmp r0, r1\n"
    "    bne .Lmemorial_names_10\n"
    "    ldr r2, [sp, #0x10]\n"
    "    cmp r2, #0\n"
    "    beq .Lmemorial_names_03\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x10]\n"
    "    b .Lmemorial_names_05\n"
    "    .align 2, 0\n"
    ".Lmemorial_names_01: .word gText_AnimalMemorial_LineBreak\n"
    ".Lmemorial_names_02: .word gText_AnimalMemorial_Continue\n"
    ".Lmemorial_names_03:\n"
    "    ldr r1, .Lmemorial_names_13 @ =gText_AnimalMemorial_LineBreak\n"
    "    mov r8, r1\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r2, sb\n"
    "    adds r6, r2, r0\n"
    "    ldr r1, .Lmemorial_names_14 @ =0x00000383\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_05\n"
    "    mov r0, r8\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_04\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_04:\n"
    "    adds r0, r6, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r0, r6, r4\n"
    "    mov r2, sp\n"
    "    ldrb r2, [r2, #0x10]\n"
    "    strb r2, [r0]\n"
    ".Lmemorial_names_05:\n"
    "    adds r0, r7, #0\n"
    "    bl GetName__C6Animal\n"
    "    adds r7, r0, #0\n"
    "    adds r4, r7, #0\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r1, sb\n"
    "    adds r6, r1, r0\n"
    "    ldr r2, .Lmemorial_names_14 @ =0x00000383\n"
    "    subs r5, r2, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_07\n"
    "    adds r0, r4, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_06\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_06:\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r6, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".Lmemorial_names_07:\n"
    "    movs r0, #1\n"
    "    add sl, r0\n"
    "    mov r1, sl\n"
    "    cmp r1, #2\n"
    "    bls .Lmemorial_names_10\n"
    "    ldr r7, .Lmemorial_names_15 @ =gText_AnimalMemorial_Continue\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r2, sb\n"
    "    adds r6, r2, r0\n"
    "    ldr r1, .Lmemorial_names_14 @ =0x00000383\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_09\n"
    "    adds r0, r7, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_08\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_08:\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r6, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".Lmemorial_names_09:\n"
    "    movs r2, #0\n"
    "    mov sl, r2\n"
    ".Lmemorial_names_10:\n"
    "    ldr r0, [sp, #0x18]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x18]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    cmp r0, r1\n"
    "    blo .Lmemorial_names_00\n"
    ".Lmemorial_names_11:\n"
    "    ldr r4, [sp, #8]\n"
    "    adds r4, #0x8c\n"
    "    ldr r0, [r4]\n"
    "    movs r2, #0xbe\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    str r0, [sp, #0x1c]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x20]\n"
    "    str r4, [sp, #0x28]\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    cmp r0, r1\n"
    "    bhs .Lmemorial_names_24\n"
    ".Lmemorial_names_12:\n"
    "    ldr r2, [sp, #0x28]\n"
    "    ldr r0, [r2]\n"
    "    movs r1, #0xbe\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [sp, #0x20]\n"
    "    bl GetCow__4BarnUi\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    beq .Lmemorial_names_23\n"
    "    bl GetLifeState__C9Livestock\n"
    "    ldr r2, [sp, #0xc]\n"
    "    cmp r0, r2\n"
    "    bne .Lmemorial_names_23\n"
    "    ldr r0, [sp, #0x10]\n"
    "    cmp r0, #0\n"
    "    beq .Lmemorial_names_16\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0x10]\n"
    "    b .Lmemorial_names_18\n"
    "    .align 2, 0\n"
    ".Lmemorial_names_13: .word gText_AnimalMemorial_LineBreak\n"
    ".Lmemorial_names_14: .word 0x00000383\n"
    ".Lmemorial_names_15: .word gText_AnimalMemorial_Continue\n"
    ".Lmemorial_names_16:\n"
    "    ldr r2, .Lmemorial_names_26 @ =gText_AnimalMemorial_LineBreak\n"
    "    mov r8, r2\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r1, sb\n"
    "    adds r6, r1, r0\n"
    "    ldr r2, .Lmemorial_names_27 @ =0x00000383\n"
    "    subs r5, r2, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_18\n"
    "    mov r0, r8\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_17\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_17:\n"
    "    adds r0, r6, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r0, r6, r4\n"
    "    mov r1, sp\n"
    "    ldrb r1, [r1, #0x10]\n"
    "    strb r1, [r0]\n"
    ".Lmemorial_names_18:\n"
    "    adds r0, r7, #0\n"
    "    bl GetName__C6Animal\n"
    "    mov r8, r0\n"
    "    mov r6, r8\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r2, sb\n"
    "    adds r7, r2, r0\n"
    "    ldr r1, .Lmemorial_names_27 @ =0x00000383\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_20\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_19\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_19:\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r7, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".Lmemorial_names_20:\n"
    "    movs r2, #1\n"
    "    add sl, r2\n"
    "    mov r0, sl\n"
    "    cmp r0, #2\n"
    "    bls .Lmemorial_names_23\n"
    "    ldr r7, .Lmemorial_names_28 @ =gText_AnimalMemorial_Continue\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r1, sb\n"
    "    adds r6, r1, r0\n"
    "    ldr r2, .Lmemorial_names_27 @ =0x00000383\n"
    "    subs r5, r2, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_22\n"
    "    adds r0, r7, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_21\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_21:\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r6, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".Lmemorial_names_22:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".Lmemorial_names_23:\n"
    "    ldr r1, [sp, #0x20]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x20]\n"
    "    ldr r2, [sp, #0x1c]\n"
    "    cmp r1, r2\n"
    "    blo .Lmemorial_names_12\n"
    ".Lmemorial_names_24:\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x24]\n"
    "    ldr r1, [sp, #0x1c]\n"
    "    cmp r0, r1\n"
    "    bhs .Lmemorial_names_37\n"
    ".Lmemorial_names_25:\n"
    "    ldr r2, [sp, #0x28]\n"
    "    ldr r0, [r2]\n"
    "    movs r1, #0xbe\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [sp, #0x24]\n"
    "    bl GetSheep__4BarnUi\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    beq .Lmemorial_names_36\n"
    "    bl GetLifeState__C9Livestock\n"
    "    ldr r2, [sp, #0xc]\n"
    "    cmp r0, r2\n"
    "    bne .Lmemorial_names_36\n"
    "    ldr r0, [sp, #0x10]\n"
    "    cmp r0, #0\n"
    "    beq .Lmemorial_names_29\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0x10]\n"
    "    b .Lmemorial_names_31\n"
    "    .align 2, 0\n"
    ".Lmemorial_names_26: .word gText_AnimalMemorial_LineBreak\n"
    ".Lmemorial_names_27: .word 0x00000383\n"
    ".Lmemorial_names_28: .word gText_AnimalMemorial_Continue\n"
    ".Lmemorial_names_29:\n"
    "    ldr r2, .Lmemorial_names_40 @ =gText_AnimalMemorial_LineBreak\n"
    "    mov r8, r2\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r1, sb\n"
    "    adds r6, r1, r0\n"
    "    ldr r2, .Lmemorial_names_41 @ =0x00000383\n"
    "    subs r5, r2, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_31\n"
    "    mov r0, r8\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_30\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_30:\n"
    "    adds r0, r6, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r0, r6, r4\n"
    "    mov r1, sp\n"
    "    ldrb r1, [r1, #0x10]\n"
    "    strb r1, [r0]\n"
    ".Lmemorial_names_31:\n"
    "    adds r0, r7, #0\n"
    "    bl GetName__C6Animal\n"
    "    mov r8, r0\n"
    "    mov r6, r8\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r2, sb\n"
    "    adds r7, r2, r0\n"
    "    ldr r1, .Lmemorial_names_41 @ =0x00000383\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_33\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_32\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_32:\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r7, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".Lmemorial_names_33:\n"
    "    movs r2, #1\n"
    "    add sl, r2\n"
    "    mov r0, sl\n"
    "    cmp r0, #2\n"
    "    bls .Lmemorial_names_36\n"
    "    ldr r7, .Lmemorial_names_42 @ =gText_AnimalMemorial_Continue\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r1, sb\n"
    "    adds r6, r1, r0\n"
    "    ldr r2, .Lmemorial_names_41 @ =0x00000383\n"
    "    subs r5, r2, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_35\n"
    "    adds r0, r7, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_34\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_34:\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r6, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".Lmemorial_names_35:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".Lmemorial_names_36:\n"
    "    ldr r1, [sp, #0x24]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x24]\n"
    "    ldr r2, [sp, #0x1c]\n"
    "    cmp r1, r2\n"
    "    blo .Lmemorial_names_25\n"
    ".Lmemorial_names_37:\n"
    "    mov r0, sl\n"
    "    cmp r0, #0\n"
    "    beq .Lmemorial_names_39\n"
    "    ldr r7, .Lmemorial_names_42 @ =gText_AnimalMemorial_Continue\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    mov r1, sb\n"
    "    adds r6, r1, r0\n"
    "    ldr r1, .Lmemorial_names_41 @ =0x00000383\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .Lmemorial_names_39\n"
    "    adds r0, r7, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .Lmemorial_names_38\n"
    "    adds r4, r5, #0\n"
    ".Lmemorial_names_38:\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r6, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".Lmemorial_names_39:\n"
    "    add sp, #0x2c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Lmemorial_names_40: .word gText_AnimalMemorial_LineBreak\n"
    ".Lmemorial_names_41: .word 0x00000383\n"
    ".Lmemorial_names_42: .word gText_AnimalMemorial_Continue\n"
    "\n"
    "    thumb_func_end AppendAnimalMemorialNames\n"
);



// DayUpdate compares tomorrow with these 25 one-based calendar dates before
// choosing random weather. The next object's alignment supplies the gap.
u8 const gMandatorySunnyCalendarDates[] ALIGN(1) = {
    SEASON_SPRING | DAY_01 << 2,
    SEASON_SPRING | DAY_17 << 2,
    SEASON_SPRING | DAY_18 << 2,
    SEASON_SPRING | DAY_21 << 2,
    SEASON_SPRING | DAY_22 << 2,
    SEASON_SPRING | DAY_30 << 2,
    SEASON_SUMMER | DAY_01 << 2,
    SEASON_SUMMER | DAY_06 << 2,
    SEASON_SUMMER | DAY_07 << 2,
    SEASON_SUMMER | DAY_19 << 2,
    SEASON_SUMMER | DAY_20 << 2,
    SEASON_SUMMER | DAY_24 << 2,
    SEASON_FALL | DAY_02 << 2,
    SEASON_FALL | DAY_03 << 2,
    SEASON_FALL | DAY_08 << 2,
    SEASON_FALL | DAY_09 << 2,
    SEASON_FALL | DAY_13 << 2,
    SEASON_FALL | DAY_17 << 2,
    SEASON_FALL | DAY_18 << 2,
    SEASON_FALL | DAY_20 << 2,
    SEASON_FALL | DAY_21 << 2,
    SEASON_FALL | DAY_30 << 2,
    SEASON_WINTER | DAY_14 << 2,
    SEASON_WINTER | DAY_24 << 2,
    SEASON_WINTER | DAY_30 << 2,
};
