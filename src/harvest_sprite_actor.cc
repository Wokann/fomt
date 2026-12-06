
#include "harvest_sprite_actor.hh"
#include "actor_movement.hh"
#include "npc_collection.hh"
#include "farm.hh"
#include "entity_ui.hh"
#include "random.hh"
#include "game_object.hh"
#include "time_of_day_types.hh"
#include "unknown_inlines.hh"
#include "utility/vec2.hh"
#include "data/scripts/fomt_scripts.mary.h"

#include FOMT_TEXT_INCLUDE(harvest_sprite_actor.cc)
extern "C" ActorBehaviorTiming const gHarvestSpriteWanderTimings[5] = {
    { 20, 1, 3, 0 },
    { 50, 1, 3, 0 },
    { 20, 3, 3, 0 },
    { 10, 3, 3, 0 },
    {  0, 0, 0, 0 },
};

extern "C" u16 const gEntityUiAnimationLookupTable[] = {
    0x03E0, 0x03E4, 0x03E8, 0x03EC, 0x03F0,
    0x0488, 0x048C, 0x0490, 0x0494, 0x0498,
    0x04DC, 0x04E0, 0x04E4, 0x04E8, 0x04EC,
    0x0530, 0x0534, 0x0538, 0x053C, 0x0540,
    0x0584, 0x0588, 0x058C, 0x0590, 0x0594,
    0x05D8, 0x05DC, 0x05E0, 0x05E4, 0x05E8,
    0x0434, 0x0438, 0x043C, 0x0440, 0x0444,
};

// The worker compares a roll below 200 with the threshold for its task.
extern "C" u8 const gHarvestSpriteWorkExperienceChances[] = {
    0x0A, 0x05, 0x14, 0x00, 0x00, 0x00,
};

extern "C" u32 const gHarvestSpriteCharacterIds[] = {
    CHARACTER_STAID, CHARACTER_NAPPY, CHARACTER_BOLD, CHARACTER_CHEF,
    CHARACTER_AQUA, CHARACTER_HOGGY, CHARACTER_TIMID,
};

extern "C" u32 const gHarvestSpritePaletteKinds[] = {
    0x00000013, 0x00000014, 0x00000015, 0x00000016,
    0x00000017, 0x00000018, 0x00000019,
};

extern "C" u16 const gHarvestSpriteDialogueScripts[] = {
    EventScript_0999_NPCEvent_Staid_DialogueAndWorkChoices,
    EventScript_1001_NPCEvent_Nappy_DialogueAndWorkChoices,
    EventScript_1002_NPCEvent_Bold_DialogueAndWorkChoices,
    EventScript_1003_NPCEvent_Chef_DialogueAndWorkChoices,
    EventScript_1004_NPCEvent_Aqua_DialogueAndWorkChoices,
    EventScript_1005_NPCEvent_Hoggy_DialogueAndWorkChoices,
    EventScript_1000_NPCEvent_Timid_DialogueAndWorkChoices,
};

extern "C" u16 const gHarvestSpriteInitialAnimations[] = {
    0x03E4, 0x048C, 0x04E0, 0x0534, 0x0588, 0x05DC, 0x0438,
};

extern "C" u16 const gHarvestSpriteEffectAnimations[] = {
    0x042C, 0x04D4, 0x0528, 0x057C,
    0x05D0, 0x0624, 0x0480, 0x0000,
};



asm_unified(
    ".text\n"
    "    .align 2, 0\n"
    ".include \"asm/macro.inc\"\n"
    "    .global SelectHarvestSpriteAnimalWorkTarget\n"
    "    .thumb_func\n"
    "SelectHarvestSpriteAnimalWorkTarget:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #72\t@ 0x48\n"
    "    str\tr0, [sp, #40]\t@ 0x28\n"
    "    str\tr1, [sp, #44]\t@ 0x2c\n"
    "    mov\tsl, r2\n"
    "    str\tr3, [sp, #48]\t@ 0x30\n"
    "    mov\tr2, sp\n"
    "    ldrb\tr1, [r2, #0]\n"
    "    movs\tr4, #16\n"
    "    negs\tr4, r4\n"
    "    adds\tr0, r4, #0\n"
    "    ands\tr0, r1\n"
    "    strb\tr0, [r2, #0]\n"
    "    movs\tr0, #0\n"
    "    str\tr0, [sp, #52]\t@ 0x34\n"
    "    ldr\tr1, [sp, #48]\t@ 0x30\n"
    "    cmp\tr1, #37\t@ 0x25\n"
    "    beq .Ljp_08032976\n"
    "    b .Ljp_08032BB0\n"
    ".Ljp_08032976:\n"
    "    ldr\tr2, [sp, #44]\t@ 0x2c\n"
    "    ldr r3, .Ljp_080329C4\n"
    "    adds\tr7, r2, r3\n"
    "    adds\tr0, r7, #0\n"
    "    bl GetStoredBushelCount__C4Barn\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032988\n"
    "    b .Ljp_08032BB0\n"
    ".Ljp_08032988:\n"
    "    movs\tr6, #0\n"
    "    str\tr6, [sp, #56]\t@ 0x38\n"
    "    adds\tr0, r7, #0\n"
    "    bl GetPregnancyStallCapacity__C4Barn\n"
    "    mov\tr9, r0\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    cmp\tr0, r9\n"
    "    bcs .Ljp_08032A3A\n"
    "    add\tr1, sp, #20\n"
    "    mov\tr8, r1\n"
    ".Ljp_0803299E:\n"
    "    adds\tr0, r7, #0\n"
    "    adds\tr1, r6, #0\n"
    "    bl GetPregnancyStallLinkedStall__C4BarnUi\n"
    "    mvns\tr0, r0\n"
    "    lsrs\tr4, r0, #31\n"
    "    adds\tr0, r7, #0\n"
    "    adds\tr1, r6, #0\n"
    "    bl HasBushelForPregnancyStall__C4BarnUi\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_080329C8\n"
    "    cmp\tr4, #0\n"
    "    bne .Ljp_08032A34\n"
    "    ldr\tr2, [sp, #56]\t@ 0x38\n"
    "    adds\tr2, #1\n"
    "    str\tr2, [sp, #56]\t@ 0x38\n"
    "    b .Ljp_08032A34\n"
    ".Ljp_080329C4:\n"
    "    .word 0x000005DC\n"
    ".Ljp_080329C8:\n"
    "    cmp\tr4, #0\n"
    "    beq .Ljp_08032A34\n"
    "    add\tr0, sp, #16\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr2, r6, #0\n"
    "    bl method_0800D0C0__C4BarnUi\n"
    "    ldr\tr0, [sp, #16]\n"
    "    str\tr0, [sp, #20]\n"
    "    mov\tr3, r8\n"
    "    movs\tr0, #0\n"
    "    ldrsh\tr1, [r3, r0]\n"
    "    ldr\tr2, [sp, #104]\t@ 0x68\n"
    "    subs\tr1, r1, r2\n"
    "    movs\tr2, #2\n"
    "    ldrsh\tr0, [r3, r2]\n"
    "    ldr\tr3, [sp, #108]\t@ 0x6c\n"
    "    subs\tr0, r0, r3\n"
    "    adds\tr2, r1, #0\n"
    "    muls\tr2, r1\n"
    "    adds\tr1, r2, #0\n"
    "    adds\tr3, r0, #0\n"
    "    muls\tr3, r0\n"
    "    adds\tr0, r3, #0\n"
    "    adds\tr5, r1, r0\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032A0A\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    cmp\tr5, r0\n"
    "    bcs .Ljp_08032A34\n"
    ".Ljp_08032A0A:\n"
    "    add\tr4, sp, #8\n"
    "    ldrb\tr1, [r4, #0]\n"
    "    movs\tr0, #16\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #5\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r4, #0]\n"
    "    strb\tr6, [r4, #1]\n"
    "    ldr\tr0, [sp, #112]\t@ 0x70\n"
    "    adds\tr1, r4, #0\n"
    "    bl HasHarvestSpriteWorkTarget__FPC23HarvestSpriteWorkTargetRC23HarvestSpriteWorkTarget\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032A34\n"
    "    mov\tr1, sp\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r3}\n"
    "    stmia\tr1!, {r2, r3}\n"
    "    str\tr5, [sp, #52]\t@ 0x34\n"
    ".Ljp_08032A34:\n"
    "    adds\tr6, #1\n"
    "    cmp\tr6, r9\n"
    "    bcc .Ljp_0803299E\n"
    ".Ljp_08032A3A:\n"
    "    movs\tr6, #0\n"
    "    mov\tr9, r6\n"
    "    ldr\tr1, [sp, #44]\t@ 0x2c\n"
    "    ldr r2, .Ljp_08032AC4\n"
    "    adds\tr0, r1, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    adds\tr6, r0, #0\n"
    "    movs\tr5, #0\n"
    "    cmp\tr9, r6\n"
    "    bcs .Ljp_08032A9A\n"
    ".Ljp_08032A50:\n"
    "    adds\tr0, r7, #0\n"
    "    adds\tr1, r5, #0\n"
    "    bl GetBarnAnimal__C4BarnUi\n"
    "    adds\tr4, r0, #0\n"
    "    cmp\tr4, #0\n"
    "    beq .Ljp_08032A94\n"
    "    mov\tr3, sl\n"
    "    ldr\tr0, [r3, #0]\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr1, #54\t@ 0x36\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    mov\tr0, sl\n"
    "    bl _call_via_r2\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032A94\n"
    "    ldrh\tr0, [r0, #4]\n"
    "    cmp\tr0, #37\t@ 0x25\n"
    "    bne .Ljp_08032A94\n"
    "    adds\tr0, r4, #0\n"
    "    bl HasBeenFed__C9Livestock\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032A94\n"
    "    adds\tr0, r4, #0\n"
    "    bl IsPregnant__C10BarnAnimal\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032A94\n"
    "    movs\tr0, #1\n"
    "    add\tr9, r0\n"
    ".Ljp_08032A94:\n"
    "    adds\tr5, #1\n"
    "    cmp\tr5, r6\n"
    "    bcc .Ljp_08032A50\n"
    ".Ljp_08032A9A:\n"
    "    mov\tr1, r9\n"
    "    cmp\tr1, #0\n"
    "    bne .Ljp_08032AA2\n"
    "    b .Ljp_08032BB0\n"
    ".Ljp_08032AA2:\n"
    "    str\tr6, [sp, #60]\t@ 0x3c\n"
    "    movs\tr2, #0\n"
    "    mov\tr8, r2\n"
    "    movs\tr4, #0\n"
    "    cmp\tr8, r6\n"
    "    bcs .Ljp_08032AE2\n"
    ".Ljp_08032AAE:\n"
    "    adds\tr0, r7, #0\n"
    "    adds\tr1, r4, #0\n"
    "    bl HasBushelForStall__C4BarnUi\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032AC8\n"
    "    ldr\tr3, [sp, #56]\t@ 0x38\n"
    "    adds\tr3, #1\n"
    "    str\tr3, [sp, #56]\t@ 0x38\n"
    "    b .Ljp_08032ADA\n"
    ".Ljp_08032AC4:\n"
    "    .word 0x000005DC\n"
    ".Ljp_08032AC8:\n"
    "    cmp\tr4, #15\n"
    "    bhi .Ljp_08032ADA\n"
    "    movs\tr1, #31\n"
    "    ands\tr1, r4\n"
    "    movs\tr0, #1\n"
    "    lsls\tr0, r1\n"
    "    mov\tr6, r8\n"
    "    orrs\tr6, r0\n"
    "    mov\tr8, r6\n"
    ".Ljp_08032ADA:\n"
    "    adds\tr4, #1\n"
    "    ldr\tr0, [sp, #60]\t@ 0x3c\n"
    "    cmp\tr4, r0\n"
    "    bcc .Ljp_08032AAE\n"
    ".Ljp_08032AE2:\n"
    "    ldr\tr1, [sp, #56]\t@ 0x38\n"
    "    cmp\tr9, r1\n"
    "    bls .Ljp_08032BB0\n"
    "    movs\tr3, #0\n"
    "    movs\tr4, #31\n"
    "    movs\tr5, #1\n"
    "    ldr\tr2, [sp, #112]\t@ 0x70\n"
    ".Ljp_08032AF0:\n"
    "    ldrb\tr0, [r2, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    lsrs\tr0, r0, #28\n"
    "    cmp\tr0, #4\n"
    "    bne .Ljp_08032B12\n"
    "    ldr\tr6, [sp, #56]\t@ 0x38\n"
    "    adds\tr6, #1\n"
    "    str\tr6, [sp, #56]\t@ 0x38\n"
    "    ldrb\tr1, [r2, #1]\n"
    "    cmp\tr1, #15\n"
    "    bhi .Ljp_08032B12\n"
    "    ands\tr1, r4\n"
    "    adds\tr0, r5, #0\n"
    "    lsls\tr0, r1\n"
    "    mov\tr1, r8\n"
    "    bics\tr1, r0\n"
    "    mov\tr8, r1\n"
    ".Ljp_08032B12:\n"
    "    adds\tr2, #8\n"
    "    adds\tr3, #1\n"
    "    cmp\tr3, #6\n"
    "    bls .Ljp_08032AF0\n"
    "    ldr\tr2, [sp, #56]\t@ 0x38\n"
    "    cmp\tr9, r2\n"
    "    bls .Ljp_08032BB0\n"
    "    movs\tr4, #0\n"
    "    ldr\tr3, [sp, #60]\t@ 0x3c\n"
    "    cmp\tr4, r3\n"
    "    bcs .Ljp_08032BB0\n"
    "    mov\tr6, sp\n"
    "    adds\tr6, #28\n"
    "    str\tr6, [sp, #68]\t@ 0x44\n"
    "    add\tr5, sp, #8\n"
    "    movs\tr0, #16\n"
    "    negs\tr0, r0\n"
    "    mov\tr9, r0\n"
    ".Ljp_08032B36:\n"
    "    movs\tr0, #0\n"
    "    cmp\tr4, #15\n"
    "    bhi .Ljp_08032B4E\n"
    "    movs\tr0, #31\n"
    "    ands\tr0, r4\n"
    "    movs\tr1, #1\n"
    "    lsls\tr1, r0\n"
    "    mov\tr2, r8\n"
    "    ands\tr1, r2\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    lsrs\tr0, r0, #31\n"
    ".Ljp_08032B4E:\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032BA8\n"
    "    add\tr0, sp, #24\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr2, r4, #0\n"
    "    bl method_0800D074__C4BarnUi\n"
    "    ldr\tr0, [sp, #24]\n"
    "    str\tr0, [sp, #28]\n"
    "    ldr\tr3, [sp, #68]\t@ 0x44\n"
    "    movs\tr6, #0\n"
    "    ldrsh\tr1, [r3, r6]\n"
    "    ldr\tr0, [sp, #104]\t@ 0x68\n"
    "    subs\tr1, r1, r0\n"
    "    movs\tr2, #2\n"
    "    ldrsh\tr0, [r3, r2]\n"
    "    ldr\tr3, [sp, #108]\t@ 0x6c\n"
    "    subs\tr0, r0, r3\n"
    "    adds\tr6, r1, #0\n"
    "    muls\tr6, r1\n"
    "    adds\tr1, r6, #0\n"
    "    adds\tr2, r0, #0\n"
    "    muls\tr2, r0\n"
    "    adds\tr0, r2, #0\n"
    "    adds\tr2, r1, r0\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032B90\n"
    "    ldr\tr3, [sp, #52]\t@ 0x34\n"
    "    cmp\tr2, r3\n"
    "    bcs .Ljp_08032BA8\n"
    ".Ljp_08032B90:\n"
    "    ldrb\tr1, [r5, #0]\n"
    "    mov\tr0, r9\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #4\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r5, #0]\n"
    "    strb\tr4, [r5, #1]\n"
    "    mov\tr1, sp\n"
    "    adds\tr0, r5, #0\n"
    "    ldmia\tr0!, {r3, r6}\n"
    "    stmia\tr1!, {r3, r6}\n"
    "    str\tr2, [sp, #52]\t@ 0x34\n"
    ".Ljp_08032BA8:\n"
    "    adds\tr4, #1\n"
    "    ldr\tr6, [sp, #60]\t@ 0x3c\n"
    "    cmp\tr4, r6\n"
    "    bcc .Ljp_08032B36\n"
    ".Ljp_08032BB0:\n"
    "    ldr\tr0, [sp, #48]\t@ 0x30\n"
    "    cmp\tr0, #17\n"
    "    beq .Ljp_08032BB8\n"
    "    b .Ljp_08032D20\n"
    ".Ljp_08032BB8:\n"
    "    ldr\tr1, [sp, #44]\t@ 0x2c\n"
    "    movs\tr2, #255\t@ 0xff\n"
    "    lsls\tr2, r2, #2\n"
    "    adds\tr7, r1, r2\n"
    "    adds\tr0, r7, #0\n"
    "    bl GetStoredBushelCount__C4Coop\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032BCC\n"
    "    b .Ljp_08032D20\n"
    ".Ljp_08032BCC:\n"
    "    adds\tr0, r7, #0\n"
    "    bl GetCapacity__C4Coop\n"
    "    adds\tr6, r0, #0\n"
    "    movs\tr3, #0\n"
    "    mov\tr9, r3\n"
    "    movs\tr5, #0\n"
    "    cmp\tr9, r6\n"
    "    bcs .Ljp_08032C1C\n"
    ".Ljp_08032BDE:\n"
    "    adds\tr0, r7, #0\n"
    "    adds\tr1, r5, #0\n"
    "    bl GetChicken__C4CoopUi\n"
    "    adds\tr4, r0, #0\n"
    "    cmp\tr4, #0\n"
    "    beq .Ljp_08032C16\n"
    "    mov\tr1, sl\n"
    "    ldr\tr0, [r1, #0]\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr1, #46\t@ 0x2e\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    mov\tr0, sl\n"
    "    bl _call_via_r2\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032C16\n"
    "    ldrh\tr0, [r0, #4]\n"
    "    cmp\tr0, #17\n"
    "    bne .Ljp_08032C16\n"
    "    adds\tr0, r4, #0\n"
    "    bl HasBeenFed__C9Livestock\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032C16\n"
    "    movs\tr2, #1\n"
    "    add\tr9, r2\n"
    ".Ljp_08032C16:\n"
    "    adds\tr5, #1\n"
    "    cmp\tr5, r6\n"
    "    bcc .Ljp_08032BDE\n"
    ".Ljp_08032C1C:\n"
    "    mov\tr3, r9\n"
    "    cmp\tr3, #0\n"
    "    beq .Ljp_08032D20\n"
    "    str\tr6, [sp, #64]\t@ 0x40\n"
    "    movs\tr5, #0\n"
    "    mov\tr8, r5\n"
    "    movs\tr4, #0\n"
    "    cmp\tr8, r6\n"
    "    bcs .Ljp_08032C5A\n"
    ".Ljp_08032C2E:\n"
    "    adds\tr0, r7, #0\n"
    "    adds\tr1, r4, #0\n"
    "    bl HasBushelForEnt__C4CoopUi\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032C40\n"
    "    adds\tr5, #1\n"
    "    b .Ljp_08032C52\n"
    ".Ljp_08032C40:\n"
    "    cmp\tr4, #7\n"
    "    bhi .Ljp_08032C52\n"
    "    movs\tr1, #31\n"
    "    ands\tr1, r4\n"
    "    movs\tr0, #1\n"
    "    lsls\tr0, r1\n"
    "    mov\tr6, r8\n"
    "    orrs\tr6, r0\n"
    "    mov\tr8, r6\n"
    ".Ljp_08032C52:\n"
    "    adds\tr4, #1\n"
    "    ldr\tr0, [sp, #64]\t@ 0x40\n"
    "    cmp\tr4, r0\n"
    "    bcc .Ljp_08032C2E\n"
    ".Ljp_08032C5A:\n"
    "    cmp\tr9, r5\n"
    "    bls .Ljp_08032D20\n"
    "    movs\tr3, #0\n"
    "    movs\tr4, #31\n"
    "    movs\tr6, #1\n"
    "    ldr\tr2, [sp, #112]\t@ 0x70\n"
    ".Ljp_08032C66:\n"
    "    ldrb\tr0, [r2, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    lsrs\tr0, r0, #28\n"
    "    cmp\tr0, #3\n"
    "    bne .Ljp_08032C84\n"
    "    adds\tr5, #1\n"
    "    ldrb\tr1, [r2, #1]\n"
    "    cmp\tr1, #7\n"
    "    bhi .Ljp_08032C84\n"
    "    ands\tr1, r4\n"
    "    adds\tr0, r6, #0\n"
    "    lsls\tr0, r1\n"
    "    mov\tr1, r8\n"
    "    bics\tr1, r0\n"
    "    mov\tr8, r1\n"
    ".Ljp_08032C84:\n"
    "    adds\tr2, #8\n"
    "    adds\tr3, #1\n"
    "    cmp\tr3, #6\n"
    "    bls .Ljp_08032C66\n"
    "    cmp\tr9, r5\n"
    "    bls .Ljp_08032D20\n"
    "    movs\tr4, #0\n"
    "    ldr\tr2, [sp, #64]\t@ 0x40\n"
    "    cmp\tr4, r2\n"
    "    bcs .Ljp_08032D20\n"
    "    mov\tr3, sp\n"
    "    adds\tr3, #36\t@ 0x24\n"
    "    str\tr3, [sp, #68]\t@ 0x44\n"
    "    add\tr5, sp, #8\n"
    "    movs\tr6, #16\n"
    "    negs\tr6, r6\n"
    "    mov\tr9, r6\n"
    ".Ljp_08032CA6:\n"
    "    movs\tr0, #0\n"
    "    cmp\tr4, #7\n"
    "    bhi .Ljp_08032CBE\n"
    "    movs\tr0, #31\n"
    "    ands\tr0, r4\n"
    "    movs\tr1, #1\n"
    "    lsls\tr1, r0\n"
    "    mov\tr0, r8\n"
    "    ands\tr1, r0\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    lsrs\tr0, r0, #31\n"
    ".Ljp_08032CBE:\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032D18\n"
    "    add\tr0, sp, #32\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr2, r4, #0\n"
    "    bl method_0800C6F0__C4CoopUi\n"
    "    ldr\tr0, [sp, #32]\n"
    "    str\tr0, [sp, #36]\t@ 0x24\n"
    "    ldr\tr2, [sp, #68]\t@ 0x44\n"
    "    movs\tr3, #0\n"
    "    ldrsh\tr1, [r2, r3]\n"
    "    ldr\tr6, [sp, #104]\t@ 0x68\n"
    "    subs\tr1, r1, r6\n"
    "    movs\tr3, #2\n"
    "    ldrsh\tr0, [r2, r3]\n"
    "    ldr\tr6, [sp, #108]\t@ 0x6c\n"
    "    subs\tr0, r0, r6\n"
    "    adds\tr2, r1, #0\n"
    "    muls\tr2, r1\n"
    "    adds\tr1, r2, #0\n"
    "    adds\tr3, r0, #0\n"
    "    muls\tr3, r0\n"
    "    adds\tr0, r3, #0\n"
    "    adds\tr2, r1, r0\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032D00\n"
    "    ldr\tr6, [sp, #52]\t@ 0x34\n"
    "    cmp\tr2, r6\n"
    "    bcs .Ljp_08032D18\n"
    ".Ljp_08032D00:\n"
    "    ldrb\tr1, [r5, #0]\n"
    "    mov\tr0, r9\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #3\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r5, #0]\n"
    "    strb\tr4, [r5, #1]\n"
    "    mov\tr1, sp\n"
    "    adds\tr0, r5, #0\n"
    "    ldmia\tr0!, {r3, r6}\n"
    "    stmia\tr1!, {r3, r6}\n"
    "    str\tr2, [sp, #52]\t@ 0x34\n"
    ".Ljp_08032D18:\n"
    "    adds\tr4, #1\n"
    "    ldr\tr0, [sp, #64]\t@ 0x40\n"
    "    cmp\tr4, r0\n"
    "    bcc .Ljp_08032CA6\n"
    ".Ljp_08032D20:\n"
    "    movs\tr6, #54\t@ 0x36\n"
    "    movs\tr7, #16\n"
    "    negs\tr7, r7\n"
    ".Ljp_08032D26:\n"
    "    mov\tr1, sl\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    mov\tr0, sl\n"
    "    adds\tr1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr4, r0, #0\n"
    "    cmp\tr4, #0\n"
    "    beq .Ljp_08032DCE\n"
    "    ldrh\tr0, [r4, #4]\n"
    "    ldr\tr2, [sp, #48]\t@ 0x30\n"
    "    cmp\tr0, r2\n"
    "    bne .Ljp_08032DCE\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #80]\t@ 0x50\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032D72\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #84]\t@ 0x54\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032D72\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #88]\t@ 0x58\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032DCE\n"
    ".Ljp_08032D72:\n"
    "    movs\tr3, #10\n"
    "    ldrsh\tr1, [r4, r3]\n"
    "    ldr\tr0, [sp, #104]\t@ 0x68\n"
    "    subs\tr1, r1, r0\n"
    "    movs\tr2, #14\n"
    "    ldrsh\tr0, [r4, r2]\n"
    "    ldr\tr3, [sp, #108]\t@ 0x6c\n"
    "    subs\tr0, r0, r3\n"
    "    adds\tr2, r1, #0\n"
    "    muls\tr2, r1\n"
    "    adds\tr1, r2, #0\n"
    "    adds\tr3, r0, #0\n"
    "    muls\tr3, r0\n"
    "    adds\tr0, r3, #0\n"
    "    adds\tr1, r1, r0\n"
    "    adds\tr5, r1, #0\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032DA2\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    cmp\tr1, r0\n"
    "    bcs .Ljp_08032DCE\n"
    ".Ljp_08032DA2:\n"
    "    add\tr4, sp, #8\n"
    "    ldrb\tr1, [r4, #0]\n"
    "    adds\tr0, r7, #0\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #6\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r4, #0]\n"
    "    adds\tr0, r6, #0\n"
    "    subs\tr0, #54\t@ 0x36\n"
    "    strb\tr0, [r4, #1]\n"
    "    ldr\tr0, [sp, #112]\t@ 0x70\n"
    "    adds\tr1, r4, #0\n"
    "    bl HasHarvestSpriteWorkTarget__FPC23HarvestSpriteWorkTargetRC23HarvestSpriteWorkTarget\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032DCE\n"
    "    mov\tr1, sp\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r3}\n"
    "    stmia\tr1!, {r2, r3}\n"
    "    str\tr5, [sp, #52]\t@ 0x34\n"
    ".Ljp_08032DCE:\n"
    "    adds\tr6, #1\n"
    "    cmp\tr6, #69\t@ 0x45\n"
    "    bls .Ljp_08032D26\n"
    "    movs\tr4, #46\t@ 0x2e\n"
    ".Ljp_08032DD6:\n"
    "    mov\tr6, sl\n"
    "    ldr\tr0, [r6, #0]\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    mov\tr0, sl\n"
    "    adds\tr1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr4, #1\n"
    "    cmp\tr4, #53\t@ 0x35\n"
    "    bls .Ljp_08032DD6\n"
    "    movs\tr5, #76\t@ 0x4c\n"
    "    movs\tr7, #16\n"
    "    negs\tr7, r7\n"
    ".Ljp_08032DF0:\n"
    "    mov\tr1, sl\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    mov\tr0, sl\n"
    "    adds\tr1, r5, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr2, r0, #0\n"
    "    cmp\tr2, #0\n"
    "    beq .Ljp_08032E68\n"
    "    ldrh\tr0, [r2, #4]\n"
    "    ldr\tr3, [sp, #48]\t@ 0x30\n"
    "    cmp\tr0, r3\n"
    "    bne .Ljp_08032E68\n"
    "    movs\tr6, #10\n"
    "    ldrsh\tr1, [r2, r6]\n"
    "    ldr\tr0, [sp, #104]\t@ 0x68\n"
    "    subs\tr1, r1, r0\n"
    "    movs\tr3, #14\n"
    "    ldrsh\tr0, [r2, r3]\n"
    "    ldr\tr6, [sp, #108]\t@ 0x6c\n"
    "    subs\tr0, r0, r6\n"
    "    adds\tr2, r1, #0\n"
    "    muls\tr2, r1\n"
    "    adds\tr1, r2, #0\n"
    "    adds\tr3, r0, #0\n"
    "    muls\tr3, r0\n"
    "    adds\tr0, r3, #0\n"
    "    adds\tr1, r1, r0\n"
    "    adds\tr6, r1, #0\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032E3C\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    cmp\tr1, r0\n"
    "    bcs .Ljp_08032E68\n"
    ".Ljp_08032E3C:\n"
    "    add\tr4, sp, #8\n"
    "    ldrb\tr1, [r4, #0]\n"
    "    adds\tr0, r7, #0\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #8\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r4, #0]\n"
    "    adds\tr0, r5, #0\n"
    "    subs\tr0, #76\t@ 0x4c\n"
    "    strb\tr0, [r4, #1]\n"
    "    ldr\tr0, [sp, #112]\t@ 0x70\n"
    "    adds\tr1, r4, #0\n"
    "    bl HasHarvestSpriteWorkTarget__FPC23HarvestSpriteWorkTargetRC23HarvestSpriteWorkTarget\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032E68\n"
    "    mov\tr1, sp\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r3}\n"
    "    stmia\tr1!, {r2, r3}\n"
    "    str\tr6, [sp, #52]\t@ 0x34\n"
    ".Ljp_08032E68:\n"
    "    adds\tr5, #1\n"
    "    cmp\tr5, #83\t@ 0x53\n"
    "    bls .Ljp_08032DF0\n"
    "    ldr\tr1, [sp, #40]\t@ 0x28\n"
    "    mov\tr0, sp\n"
    "    ldmia\tr0!, {r2, r6}\n"
    "    stmia\tr1!, {r2, r6}\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    add\tsp, #72\t@ 0x48\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r1}\n"
    "    bx\tr1\n"
    "    .global SelectHarvestSpriteWorkTarget\n"
    "    .thumb_func\n"
    "SelectHarvestSpriteWorkTarget:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #108\t@ 0x6c\n"
    "    str\tr0, [sp, #68]\t@ 0x44\n"
    "    adds\tr5, r1, #0\n"
    "    adds\tr7, r2, #0\n"
    "    adds\tr4, r3, #0\n"
    "    ldr\tr3, [sp, #140]\t@ 0x8c\n"
    "    add\tr2, sp, #12\n"
    "    ldrb\tr1, [r2, #0]\n"
    "    movs\tr6, #16\n"
    "    negs\tr6, r6\n"
    "    adds\tr0, r6, #0\n"
    "    ands\tr0, r1\n"
    "    strb\tr0, [r2, #0]\n"
    "    ldrb\tr1, [r4, #1]\n"
    "    lsrs\tr1, r1, #2\n"
    "    ldrh\tr0, [r4, #2]\n"
    "    ldr r2, .Ljp_08032EE4\n"
    "    ands\tr0, r2\n"
    "    lsls\tr0, r0, #6\n"
    "    orrs\tr0, r1\n"
    "    lsls\tr0, r0, #16\n"
    "    asrs\tr0, r0, #16\n"
    "    str\tr0, [sp, #72]\t@ 0x48\n"
    "    ldrb\tr1, [r4, #3]\n"
    "    lsrs\tr1, r1, #2\n"
    "    ldrh\tr0, [r4, #4]\n"
    "    ands\tr0, r2\n"
    "    lsls\tr0, r0, #6\n"
    "    orrs\tr0, r1\n"
    "    lsls\tr0, r0, #16\n"
    "    asrs\tr0, r0, #16\n"
    "    mov\tsl, r0\n"
    "    cmp\tr3, #1\n"
    "    bne .Ljp_08032ED8\n"
    "    b .Ljp_0803301A\n"
    ".Ljp_08032ED8:\n"
    "    cmp\tr3, #1\n"
    "    bgt .Ljp_08032EE8\n"
    "    cmp\tr3, #0\n"
    "    beq .Ljp_08032EF0\n"
    "    b .Ljp_080332FE\n"
    "    .align 2, 0\n"
    ".Ljp_08032EE4:\n"
    "    .word 0x000003FF\n"
    ".Ljp_08032EE8:\n"
    "    cmp\tr3, #2\n"
    "    bne .Ljp_08032EEE\n"
    "    b .Ljp_080330D0\n"
    ".Ljp_08032EEE:\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_08032EF0:\n"
    "    movs\tr0, #0\n"
    "    str\tr0, [sp, #76]\t@ 0x4c\n"
    "    mov\tr9, r0\n"
    "    ldr r1, .Ljp_08032F88\n"
    "    adds\tr1, r5, r1\n"
    "    str\tr1, [sp, #80]\t@ 0x50\n"
    "    mov\tr2, sp\n"
    "    adds\tr2, #32\n"
    "    str\tr2, [sp, #84]\t@ 0x54\n"
    ".Ljp_08032F02:\n"
    "    movs\tr7, #0\n"
    "    mov\tr3, r9\n"
    "    lsls\tr3, r3, #1\n"
    "    str\tr3, [sp, #100]\t@ 0x64\n"
    "    mov\tr4, r9\n"
    "    adds\tr4, #1\n"
    "    str\tr4, [sp, #96]\t@ 0x60\n"
    "    ldr\tr6, [sp, #72]\t@ 0x48\n"
    "    negs\tr0, r6\n"
    "    movs\tr1, #140\t@ 0x8c\n"
    "    lsls\tr1, r1, #1\n"
    "    adds\tr6, r0, r1\n"
    ".Ljp_08032F1A:\n"
    "    ldr\tr0, [sp, #100]\t@ 0x64\n"
    "    adds\tr0, #23\n"
    "    lsls\tr0, r0, #3\n"
    "    mov\tr2, sl\n"
    "    subs\tr0, r0, r2\n"
    "    adds\tr1, r6, #0\n"
    "    muls\tr1, r6\n"
    "    adds\tr3, r0, #0\n"
    "    muls\tr3, r0\n"
    "    adds\tr0, r3, #0\n"
    "    adds\tr1, r1, r0\n"
    "    mov\tr8, r1\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032F42\n"
    "    ldr\tr4, [sp, #76]\t@ 0x4c\n"
    "    cmp\tr8, r4\n"
    "    bcs .Ljp_08033006\n"
    ".Ljp_08032F42:\n"
    "    movs\tr0, #43\t@ 0x2b\n"
    "    mov\tr1, r9\n"
    "    muls\tr1, r0\n"
    "    adds\tr0, r1, #0\n"
    "    adds\tr0, r7, r0\n"
    "    lsls\tr0, r0, #2\n"
    "    ldr\tr2, [sp, #80]\t@ 0x50\n"
    "    adds\tr0, r2, r0\n"
    "    ldr\tr1, [r0, #0]\n"
    "    lsls\tr0, r1, #20\n"
    "    lsrs\tr0, r0, #28\n"
    "    cmp\tr0, #5\n"
    "    bne .Ljp_08032F82\n"
    "    str\tr1, [sp, #28]\n"
    "    add\tr0, sp, #20\n"
    "    add\tr1, sp, #28\n"
    "    bl PickUpContents__9FieldPlot\n"
    "    add\tr5, sp, #20\n"
    "    adds\tr0, r5, #0\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08032F82\n"
    "    adds\tr0, r5, #0\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08032F8C\n"
    "    cmp\tr0, #1\n"
    "    beq .Ljp_08032FB4\n"
    ".Ljp_08032F82:\n"
    "    movs\tr1, #0\n"
    "    b .Ljp_08032FD2\n"
    "    .align 2, 0\n"
    ".Ljp_08032F88:\n"
    "    .word 0x000009C8\n"
    ".Ljp_08032F8C:\n"
    "    add\tr0, sp, #24\n"
    "    adds\tr1, r5, #0\n"
    "    bl GetFood__C12RucksackItem\n"
    "    add\tr0, sp, #24\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    adds\tr0, #1\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #8\n"
    "    orrs\tr0, r1\n"
    "    mov\tr1, sp\n"
    "    adds\tr1, #26\n"
    "    ldrb\tr1, [r1, #0]\n"
    "    lsls\tr1, r1, #16\n"
    "    orrs\tr1, r0\n"
    "    ldr\tr0, [sp, #84]\t@ 0x54\n"
    "    bl __7ProductG4Food\n"
    "    ldr\tr0, [sp, #84]\t@ 0x54\n"
    "    b .Ljp_08032FC8\n"
    ".Ljp_08032FB4:\n"
    "    mov\tr4, sp\n"
    "    adds\tr4, #33\t@ 0x21\n"
    "    adds\tr0, r5, #0\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    adds\tr1, r0, #0\n"
    "    adds\tr0, r4, #0\n"
    "    bl __7ProductG7Article\n"
    "    adds\tr0, r4, #0\n"
    ".Ljp_08032FC8:\n"
    "    bl GetPrice__C7Product\n"
    "    negs\tr1, r0\n"
    "    orrs\tr1, r0\n"
    "    lsrs\tr1, r1, #31\n"
    ".Ljp_08032FD2:\n"
    "    cmp\tr1, #0\n"
    "    beq .Ljp_08033006\n"
    "    add\tr4, sp, #20\n"
    "    ldrb\tr1, [r4, #0]\n"
    "    movs\tr0, #16\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #2\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r4, #0]\n"
    "    strb\tr7, [r4, #1]\n"
    "    mov\tr3, r9\n"
    "    strb\tr3, [r4, #2]\n"
    "    ldr\tr0, [sp, #144]\t@ 0x90\n"
    "    adds\tr1, r4, #0\n"
    "    bl HasHarvestSpriteWorkTarget__FPC23HarvestSpriteWorkTargetRC23HarvestSpriteWorkTarget\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08033006\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r4}\n"
    "    stmia\tr1!, {r2, r4}\n"
    "    mov\tr3, r8\n"
    "    str\tr3, [sp, #76]\t@ 0x4c\n"
    ".Ljp_08033006:\n"
    "    adds\tr6, #16\n"
    "    adds\tr7, #1\n"
    "    cmp\tr7, #42\t@ 0x2a\n"
    "    bls .Ljp_08032F1A\n"
    "    ldr\tr4, [sp, #96]\t@ 0x60\n"
    "    mov\tr9, r4\n"
    "    cmp\tr4, #24\n"
    "    bhi .Ljp_08033018\n"
    "    b .Ljp_08032F02\n"
    ".Ljp_08033018:\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_0803301A:\n"
    "    movs\tr0, #0\n"
    "    str\tr0, [sp, #88]\t@ 0x58\n"
    "    movs\tr7, #0\n"
    "    ldr r1, .Ljp_080330CC\n"
    "    adds\tr1, r1, r5\n"
    "    mov\tr9, r1\n"
    ".Ljp_08033026:\n"
    "    movs\tr6, #0\n"
    "    adds\tr2, r7, #1\n"
    "    mov\tr8, r2\n"
    "    ldr\tr3, [sp, #72]\t@ 0x48\n"
    "    negs\tr0, r3\n"
    "    movs\tr4, #140\t@ 0x8c\n"
    "    lsls\tr4, r4, #1\n"
    "    adds\tr5, r0, r4\n"
    ".Ljp_08033036:\n"
    "    movs\tr0, #43\t@ 0x2b\n"
    "    muls\tr0, r7\n"
    "    adds\tr0, r6, r0\n"
    "    lsls\tr0, r0, #2\n"
    "    add\tr0, r9\n"
    "    ldr\tr1, [r0, #0]\n"
    "    lsls\tr0, r1, #20\n"
    "    lsrs\tr2, r0, #28\n"
    "    movs\tr3, #0\n"
    "    lsls\tr0, r1, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    cmp\tr0, #1\n"
    "    bne .Ljp_08033062\n"
    "    subs\tr0, r2, #1\n"
    "    cmp\tr0, #3\n"
    "    bhi .Ljp_08033062\n"
    "    lsls\tr0, r1, #24\n"
    "    lsrs\tr0, r0, #26\n"
    "    movs\tr1, #20\n"
    "    eors\tr0, r1\n"
    "    negs\tr0, r0\n"
    "    lsrs\tr3, r0, #31\n"
    ".Ljp_08033062:\n"
    "    cmp\tr3, #0\n"
    "    beq .Ljp_080330BC\n"
    "    lsls\tr0, r7, #4\n"
    "    adds\tr0, #184\t@ 0xb8\n"
    "    mov\tr1, sl\n"
    "    subs\tr0, r0, r1\n"
    "    adds\tr1, r5, #0\n"
    "    muls\tr1, r5\n"
    "    adds\tr2, r0, #0\n"
    "    muls\tr2, r0\n"
    "    adds\tr0, r2, #0\n"
    "    adds\tr1, r1, r0\n"
    "    adds\tr2, r1, #0\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0803308C\n"
    "    ldr\tr3, [sp, #88]\t@ 0x58\n"
    "    cmp\tr1, r3\n"
    "    bcs .Ljp_080330BC\n"
    ".Ljp_0803308C:\n"
    "    add\tr4, sp, #20\n"
    "    ldrb\tr1, [r4, #0]\n"
    "    movs\tr0, #16\n"
    "    negs\tr0, r0\n"
    "    ands\tr0, r1\n"
    "    movs\tr1, #1\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r4, #0]\n"
    "    strb\tr6, [r4, #1]\n"
    "    strb\tr7, [r4, #2]\n"
    "    ldr\tr0, [sp, #144]\t@ 0x90\n"
    "    adds\tr1, r4, #0\n"
    "    str\tr2, [sp, #104]\t@ 0x68\n"
    "    bl HasHarvestSpriteWorkTarget__FPC23HarvestSpriteWorkTargetRC23HarvestSpriteWorkTarget\n"
    "    lsls\tr0, r0, #24\n"
    "    ldr\tr2, [sp, #104]\t@ 0x68\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080330BC\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r3, r4}\n"
    "    stmia\tr1!, {r3, r4}\n"
    "    str\tr2, [sp, #88]\t@ 0x58\n"
    ".Ljp_080330BC:\n"
    "    adds\tr5, #16\n"
    "    adds\tr6, #1\n"
    "    cmp\tr6, #42\t@ 0x2a\n"
    "    bls .Ljp_08033036\n"
    "    mov\tr7, r8\n"
    "    cmp\tr7, #24\n"
    "    bls .Ljp_08033026\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_080330CC:\n"
    "    .word 0x000009C8\n"
    ".Ljp_080330D0:\n"
    "    add\tr0, sp, #36\t@ 0x24\n"
    "    bl GetBarnExitPosition__4Farm\n"
    "    ldr\tr0, [sp, #36]\t@ 0x24\n"
    "    str\tr0, [sp, #40]\t@ 0x28\n"
    "    add\tr6, sp, #40\t@ 0x28\n"
    "    mov\tr8, r6\n"
    "    add\tr0, sp, #44\t@ 0x2c\n"
    "    bl GetCoopExitPosition__4Farm\n"
    "    ldr\tr0, [sp, #44]\t@ 0x2c\n"
    "    str\tr0, [sp, #48]\t@ 0x30\n"
    "    add\tr6, sp, #48\t@ 0x30\n"
    "    add\tr0, sp, #52\t@ 0x34\n"
    "    bl method_0800CE58__4Barn\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    str\tr0, [sp, #56]\t@ 0x38\n"
    "    mov\tr0, sp\n"
    "    adds\tr0, #56\t@ 0x38\n"
    "    str\tr0, [sp, #92]\t@ 0x5c\n"
    "    add\tr0, sp, #60\t@ 0x3c\n"
    "    bl method_0800C554__4Coop\n"
    "    ldr\tr0, [sp, #60]\t@ 0x3c\n"
    "    str\tr0, [sp, #64]\t@ 0x40\n"
    "    add\tr1, sp, #64\t@ 0x40\n"
    "    mov\tr9, r1\n"
    "    ldrh\tr0, [r4, #0]\n"
    "    lsls\tr0, r0, #22\n"
    "    lsrs\tr0, r0, #22\n"
    "    cmp\tr0, #17\n"
    "    bne .Ljp_08033114\n"
    "    b .Ljp_0803327E\n"
    ".Ljp_08033114:\n"
    "    cmp\tr0, #17\n"
    "    bgt .Ljp_0803311E\n"
    "    cmp\tr0, #2\n"
    "    beq .Ljp_08033124\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_0803311E:\n"
    "    cmp\tr0, #37\t@ 0x25\n"
    "    beq .Ljp_080331FA\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_08033124:\n"
    "    ldr\tr2, [sp, #72]\t@ 0x48\n"
    "    str\tr2, [sp, #0]\n"
    "    mov\tr3, sl\n"
    "    str\tr3, [sp, #4]\n"
    "    ldr\tr4, [sp, #144]\t@ 0x90\n"
    "    str\tr4, [sp, #8]\n"
    "    add\tr4, sp, #20\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #2\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r3}\n"
    "    stmia\tr1!, {r2, r3}\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08033152\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_08033152:\n"
    "    mov\tr1, r8\n"
    "    movs\tr2, #0\n"
    "    ldrsh\tr0, [r1, r2]\n"
    "    ldr\tr1, [sp, #72]\t@ 0x48\n"
    "    subs\tr3, r0, r1\n"
    "    mov\tr2, r8\n"
    "    movs\tr1, #2\n"
    "    ldrsh\tr0, [r2, r1]\n"
    "    mov\tr2, sl\n"
    "    subs\tr1, r0, r2\n"
    "    adds\tr2, r3, #0\n"
    "    muls\tr2, r3\n"
    "    adds\tr0, r1, #0\n"
    "    muls\tr0, r1\n"
    "    adds\tr2, r2, r0\n"
    "    movs\tr3, #0\n"
    "    ldrsh\tr0, [r6, r3]\n"
    "    ldr\tr1, [sp, #72]\t@ 0x48\n"
    "    subs\tr3, r0, r1\n"
    "    movs\tr1, #2\n"
    "    ldrsh\tr0, [r6, r1]\n"
    "    mov\tr6, sl\n"
    "    subs\tr1, r0, r6\n"
    "    adds\tr0, r3, #0\n"
    "    muls\tr0, r3\n"
    "    adds\tr3, r1, #0\n"
    "    muls\tr3, r1\n"
    "    adds\tr1, r3, #0\n"
    "    adds\tr0, r0, r1\n"
    "    cmp\tr2, r0\n"
    "    bhi .Ljp_080331AC\n"
    "    ldr\tr6, [sp, #92]\t@ 0x5c\n"
    "    movs\tr1, #0\n"
    "    ldrsh\tr0, [r6, r1]\n"
    "    str\tr0, [sp, #0]\n"
    "    movs\tr2, #2\n"
    "    ldrsh\tr0, [r6, r2]\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr3, [sp, #144]\t@ 0x90\n"
    "    str\tr3, [sp, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #37\t@ 0x25\n"
    "    b .Ljp_08033240\n"
    ".Ljp_080331AC:\n"
    "    mov\tr6, r9\n"
    "    movs\tr1, #0\n"
    "    ldrsh\tr0, [r6, r1]\n"
    "    str\tr0, [sp, #0]\n"
    "    movs\tr2, #2\n"
    "    ldrsh\tr0, [r6, r2]\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr3, [sp, #144]\t@ 0x90\n"
    "    str\tr3, [sp, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #17\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r6}\n"
    "    stmia\tr1!, {r2, r6}\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_080331DE\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_080331DE:\n"
    "    ldr\tr3, [sp, #92]\t@ 0x5c\n"
    "    movs\tr6, #0\n"
    "    ldrsh\tr0, [r3, r6]\n"
    "    str\tr0, [sp, #0]\n"
    "    movs\tr1, #2\n"
    "    ldrsh\tr0, [r3, r1]\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr2, [sp, #144]\t@ 0x90\n"
    "    str\tr2, [sp, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #37\t@ 0x25\n"
    "    b .Ljp_08033270\n"
    ".Ljp_080331FA:\n"
    "    ldr\tr6, [sp, #72]\t@ 0x48\n"
    "    str\tr6, [sp, #0]\n"
    "    mov\tr0, sl\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr1, [sp, #144]\t@ 0x90\n"
    "    str\tr1, [sp, #8]\n"
    "    add\tr4, sp, #20\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #37\t@ 0x25\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r3}\n"
    "    stmia\tr1!, {r2, r3}\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080332FE\n"
    "    mov\tr6, r8\n"
    "    movs\tr1, #0\n"
    "    ldrsh\tr0, [r6, r1]\n"
    "    str\tr0, [sp, #0]\n"
    "    movs\tr2, #2\n"
    "    ldrsh\tr0, [r6, r2]\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr3, [sp, #144]\t@ 0x90\n"
    "    str\tr3, [sp, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #2\n"
    ".Ljp_08033240:\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r6}\n"
    "    stmia\tr1!, {r2, r6}\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080332FE\n"
    "    mov\tr3, r9\n"
    "    movs\tr6, #0\n"
    "    ldrsh\tr0, [r3, r6]\n"
    "    str\tr0, [sp, #0]\n"
    "    movs\tr1, #2\n"
    "    ldrsh\tr0, [r3, r1]\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr2, [sp, #144]\t@ 0x90\n"
    "    str\tr2, [sp, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #17\n"
    ".Ljp_08033270:\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r3, r4}\n"
    "    stmia\tr1!, {r3, r4}\n"
    "    b .Ljp_080332FE\n"
    ".Ljp_0803327E:\n"
    "    ldr\tr0, [sp, #72]\t@ 0x48\n"
    "    str\tr0, [sp, #0]\n"
    "    mov\tr1, sl\n"
    "    str\tr1, [sp, #4]\n"
    "    ldr\tr2, [sp, #144]\t@ 0x90\n"
    "    str\tr2, [sp, #8]\n"
    "    add\tr4, sp, #20\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #17\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r3}\n"
    "    stmia\tr1!, {r2, r3}\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080332FE\n"
    "    movs\tr3, #0\n"
    "    ldrsh\tr0, [r6, r3]\n"
    "    str\tr0, [sp, #0]\n"
    "    movs\tr1, #2\n"
    "    ldrsh\tr0, [r6, r1]\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr2, [sp, #144]\t@ 0x90\n"
    "    str\tr2, [sp, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #2\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r3, r6}\n"
    "    stmia\tr1!, {r3, r6}\n"
    "    add\tr0, sp, #12\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080332FE\n"
    "    ldr\tr1, [sp, #92]\t@ 0x5c\n"
    "    movs\tr2, #0\n"
    "    ldrsh\tr0, [r1, r2]\n"
    "    str\tr0, [sp, #0]\n"
    "    movs\tr3, #2\n"
    "    ldrsh\tr0, [r1, r3]\n"
    "    str\tr0, [sp, #4]\n"
    "    ldr\tr6, [sp, #144]\t@ 0x90\n"
    "    str\tr6, [sp, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr2, r7, #0\n"
    "    movs\tr3, #37\t@ 0x25\n"
    "    bl SelectHarvestSpriteAnimalWorkTarget\n"
    "    add\tr1, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    ldmia\tr0!, {r2, r3}\n"
    "    stmia\tr1!, {r2, r3}\n"
    ".Ljp_080332FE:\n"
    "    ldr\tr1, [sp, #68]\t@ 0x44\n"
    "    add\tr0, sp, #12\n"
    "    ldmia\tr0!, {r4, r6}\n"
    "    stmia\tr1!, {r4, r6}\n"
    "    ldr\tr0, [sp, #68]\t@ 0x44\n"
    "    add\tsp, #108\t@ 0x6c\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r1}\n"
    "    bx\tr1\n"
    "    .global IsHarvestSpriteWorkTargetAvailable\n"
    "    .thumb_func\n"
    "IsHarvestSpriteWorkTargetAvailable:\n"
    "    push\t{r4, r5, r6, lr}\n"
    "    sub\tsp, #16\n"
    "    adds\tr4, r0, #0\n"
    "    adds\tr5, r1, #0\n"
    "    adds\tr3, r2, #0\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    lsrs\tr0, r0, #28\n"
    "    cmp\tr0, #8\n"
    "    bhi .Ljp_080333DC\n"
    "    lsls\tr0, r0, #2\n"
    "    ldr r1, .Ljp_08033338\n"
    "    adds\tr0, r0, r1\n"
    "    ldr\tr0, [r0, #0]\n"
    "    mov\tpc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_08033338:\n"
    "    .word .Ljp_0803333C\n"
    ".Ljp_0803333C:\n"
    "    .word .Ljp_080333DC\n"
    "    .word .Ljp_08033360\n"
    "    .word .Ljp_0803339C\n"
    "    .word .Ljp_08033438\n"
    "    .word .Ljp_08033454\n"
    "    .word .Ljp_08033474\n"
    "    .word .Ljp_0803349C\n"
    "    .word .Ljp_080334E8\n"
    "    .word .Ljp_080334F8\n"
    ".Ljp_08033360:\n"
    "    ldrb\tr2, [r4, #2]\n"
    "    ldr r0, .Ljp_08033398\n"
    "    adds\tr1, r5, r0\n"
    "    movs\tr0, #43\t@ 0x2b\n"
    "    muls\tr0, r2\n"
    "    ldrb\tr4, [r4, #1]\n"
    "    adds\tr0, r0, r4\n"
    "    lsls\tr0, r0, #2\n"
    "    adds\tr1, r1, r0\n"
    "    ldr\tr1, [r1, #0]\n"
    "    lsls\tr0, r1, #20\n"
    "    lsrs\tr2, r0, #28\n"
    "    movs\tr3, #0\n"
    "    lsls\tr0, r1, #30\n"
    "    lsrs\tr0, r0, #30\n"
    "    cmp\tr0, #1\n"
    "    bne .Ljp_08033394\n"
    "    subs\tr0, r2, #1\n"
    "    cmp\tr0, #3\n"
    "    bhi .Ljp_08033394\n"
    "    lsls\tr0, r1, #24\n"
    "    lsrs\tr0, r0, #26\n"
    "    movs\tr1, #20\n"
    "    eors\tr0, r1\n"
    "    negs\tr0, r0\n"
    "    lsrs\tr3, r0, #31\n"
    ".Ljp_08033394:\n"
    "    adds\tr0, r3, #0\n"
    "    b .Ljp_0803350E\n"
    ".Ljp_08033398:\n"
    "    .word 0x000009C8\n"
    ".Ljp_0803339C:\n"
    "    ldrb\tr2, [r4, #2]\n"
    "    ldr r0, .Ljp_080333E0\n"
    "    adds\tr1, r5, r0\n"
    "    movs\tr0, #43\t@ 0x2b\n"
    "    muls\tr0, r2\n"
    "    ldrb\tr4, [r4, #1]\n"
    "    adds\tr0, r0, r4\n"
    "    lsls\tr0, r0, #2\n"
    "    adds\tr1, r1, r0\n"
    "    ldr\tr1, [r1, #0]\n"
    "    lsls\tr0, r1, #20\n"
    "    lsrs\tr0, r0, #28\n"
    "    cmp\tr0, #5\n"
    "    bne .Ljp_080333DC\n"
    "    str\tr1, [sp, #8]\n"
    "    add\tr1, sp, #8\n"
    "    mov\tr0, sp\n"
    "    bl PickUpContents__9FieldPlot\n"
    "    mov\tr0, sp\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080333DC\n"
    "    mov\tr0, sp\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_080333E4\n"
    "    cmp\tr0, #1\n"
    "    beq .Ljp_08033418\n"
    ".Ljp_080333DC:\n"
    "    movs\tr0, #0\n"
    "    b .Ljp_0803350E\n"
    ".Ljp_080333E0:\n"
    "    .word 0x000009C8\n"
    ".Ljp_080333E4:\n"
    "    add\tr4, sp, #12\n"
    "    add\tr0, sp, #4\n"
    "    mov\tr1, sp\n"
    "    bl GetFood__C12RucksackItem\n"
    "    add\tr0, sp, #4\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    adds\tr0, #1\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #8\n"
    "    orrs\tr0, r1\n"
    "    mov\tr1, sp\n"
    "    adds\tr1, #6\n"
    "    ldrb\tr1, [r1, #0]\n"
    "    lsls\tr1, r1, #16\n"
    "    orrs\tr1, r0\n"
    "    adds\tr0, r4, #0\n"
    "    bl __7ProductG4Food\n"
    "    adds\tr0, r4, #0\n"
    "    bl GetPrice__C7Product\n"
    "    negs\tr1, r0\n"
    "    orrs\tr1, r0\n"
    "    lsrs\tr0, r1, #31\n"
    "    b .Ljp_0803350E\n"
    ".Ljp_08033418:\n"
    "    mov\tr4, sp\n"
    "    adds\tr4, #13\n"
    "    mov\tr0, sp\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    adds\tr1, r0, #0\n"
    "    adds\tr0, r4, #0\n"
    "    bl __7ProductG7Article\n"
    "    adds\tr0, r4, #0\n"
    "    bl GetPrice__C7Product\n"
    "    negs\tr1, r0\n"
    "    orrs\tr1, r0\n"
    "    lsrs\tr0, r1, #31\n"
    "    b .Ljp_0803350E\n"
    ".Ljp_08033438:\n"
    "    movs\tr6, #0\n"
    "    movs\tr0, #255\t@ 0xff\n"
    "    lsls\tr0, r0, #2\n"
    "    adds\tr5, r5, r0\n"
    "    adds\tr0, r5, #0\n"
    "    bl GetStoredBushelCount__C4Coop\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08033494\n"
    "    ldrb\tr1, [r4, #1]\n"
    "    adds\tr0, r5, #0\n"
    "    bl HasBushelForEnt__C4CoopUi\n"
    "    b .Ljp_0803348C\n"
    ".Ljp_08033454:\n"
    "    movs\tr6, #0\n"
    "    ldr r0, .Ljp_08033470\n"
    "    adds\tr5, r5, r0\n"
    "    adds\tr0, r5, #0\n"
    "    bl GetStoredBushelCount__C4Barn\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08033494\n"
    "    ldrb\tr1, [r4, #1]\n"
    "    adds\tr0, r5, #0\n"
    "    bl HasBushelForStall__C4BarnUi\n"
    "    b .Ljp_0803348C\n"
    "    .align 2, 0\n"
    ".Ljp_08033470:\n"
    "    .word 0x000005DC\n"
    ".Ljp_08033474:\n"
    "    movs\tr6, #0\n"
    "    ldr r0, .Ljp_08033498\n"
    "    adds\tr5, r5, r0\n"
    "    adds\tr0, r5, #0\n"
    "    bl GetStoredBushelCount__C4Barn\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08033494\n"
    "    ldrb\tr1, [r4, #1]\n"
    "    adds\tr0, r5, #0\n"
    "    bl HasBushelForPregnancyStall__C4BarnUi\n"
    ".Ljp_0803348C:\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08033494\n"
    "    movs\tr6, #1\n"
    ".Ljp_08033494:\n"
    "    adds\tr0, r6, #0\n"
    "    b .Ljp_0803350E\n"
    ".Ljp_08033498:\n"
    "    .word 0x000005DC\n"
    ".Ljp_0803349C:\n"
    "    ldrb\tr1, [r4, #1]\n"
    "    adds\tr1, #54\t@ 0x36\n"
    "    ldr\tr0, [r3, #0]\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    adds\tr0, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr4, r0, #0\n"
    "    movs\tr5, #0\n"
    "    cmp\tr4, #0\n"
    "    beq .Ljp_080334E4\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #80]\t@ 0x50\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080334E2\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #84]\t@ 0x54\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_080334E2\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #88]\t@ 0x58\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_080334E4\n"
    ".Ljp_080334E2:\n"
    "    movs\tr5, #1\n"
    ".Ljp_080334E4:\n"
    "    adds\tr0, r5, #0\n"
    "    b .Ljp_0803350E\n"
    ".Ljp_080334E8:\n"
    "    ldrb\tr1, [r4, #1]\n"
    "    adds\tr1, #46\t@ 0x2e\n"
    "    ldr\tr0, [r3, #0]\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    adds\tr0, r3, #0\n"
    "    bl _call_via_r2\n"
    "    b .Ljp_080333DC\n"
    ".Ljp_080334F8:\n"
    "    ldrb\tr1, [r4, #1]\n"
    "    adds\tr1, #76\t@ 0x4c\n"
    "    ldr\tr0, [r3, #0]\n"
    "    ldr\tr2, [r0, #68]\t@ 0x44\n"
    "    adds\tr0, r3, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr1, r0, #0\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    lsrs\tr0, r0, #31\n"
    ".Ljp_0803350E:\n"
    "    add\tsp, #16\n"
    "    pop\t{r4, r5, r6}\n"
    "    pop\t{r1}\n"
    "    bx\tr1\n"
);

extern "C" u32 GetHarvestSpriteWorkTargetMap(HarvestSpriteWorkTarget const * target,
    Farm const *, GameObject const * world)
{
    u32 entity_id;
    switch (target->kind) {
    case HARVEST_SPRITE_TARGET_WATER_PLOT:
    case HARVEST_SPRITE_TARGET_HARVEST_PLOT:
        return MAP_FARM;
    case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
        return MAP_CHICKEN_COOP;
    case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH:
    case HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH:
        return MAP_BARN;
    case HARVEST_SPRITE_TARGET_BARN_ANIMAL:
        entity_id = target->x_or_index;
        entity_id += ENTITY_BARN_ANIMAL_SLOT_1;
        break;
    case HARVEST_SPRITE_TARGET_CHICKEN:
        entity_id = target->x_or_index;
        entity_id += ENTITY_ANIMAL_CHICKEN_SLOT_1;
        break;
    case HARVEST_SPRITE_TARGET_EGG:
        entity_id = target->x_or_index;
        entity_id += 76;
        break;
    default:
    case HARVEST_SPRITE_TARGET_NONE:
        return MAP_NONE;
    }
    AEntity * entity = world->GetEntity(entity_id);
    if (entity != nullptr)
        return entity->GetMap();
    return MAP_NONE;
}

extern "C" Vec2 GetHarvestSpriteTargetEntityPosition(GameObject const * world, u32 entity_id)
{
    AEntity * entity = world->GetEntity(entity_id);
    if (entity != nullptr)
        return Vec2(entity->GetQ16X() >> 16, entity->GetQ16Y() >> 16);
    return Vec2(0, 0);
}

extern "C" Vec2 GetHarvestSpriteWorkTargetPosition(
    HarvestSpriteWorkTarget const * target, Farm const * farm, GameObject const * world)
{
    switch (target->kind) {
    default:
    case HARVEST_SPRITE_TARGET_NONE:
        return Vec2(0, 0);
    case HARVEST_SPRITE_TARGET_WATER_PLOT:
    case HARVEST_SPRITE_TARGET_HARVEST_PLOT:
        return Vec2(target->x_or_index * 16 + 280, target->y * 16 + 184);
    case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
        return farm->coop.method_0800C6F0(target->x_or_index);
    case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH:
        return farm->barn.method_0800D074(target->x_or_index);
    case HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH:
        return farm->barn.method_0800D0C0(target->x_or_index);
    case HARVEST_SPRITE_TARGET_BARN_ANIMAL:
        return GetHarvestSpriteTargetEntityPosition(world,
            ENTITY_BARN_ANIMAL_SLOT_1 + target->x_or_index);
    case HARVEST_SPRITE_TARGET_CHICKEN:
        return GetHarvestSpriteTargetEntityPosition(world,
            ENTITY_ANIMAL_CHICKEN_SLOT_1 + target->x_or_index);
    case HARVEST_SPRITE_TARGET_EGG:
        return GetHarvestSpriteTargetEntityPosition(world, 76 + target->x_or_index);
    }
}

extern "C" bool RollHarvestSpriteWorkChance(u32 friendship)
{
    u32 roll = RandomBelow(512);
    bool success = false;
    if (roll < friendship + 256)
        success = true;
    return success;
}




extern "C" u32 GetHarvestSpriteWorkMovementSpeed(u32 task_experience)
{
    u32 scale = 0xC0;
    scale <<= 9;

    task_experience++;
    task_experience *= scale;
    task_experience >>= 8;

    u32 base = 0x80;
    base <<= 8;
    return task_experience + base;
}

HarvestSpriteActor::HarvestSpriteActor(GameObject * world, u32 index,
    NpcCollection * npcs, Farm * farm)
    : AActorEntity(world, npcs->GetNpcLocation(gHarvestSpriteCharacterIds[index]),
          2, gHarvestSpriteInitialAnimations[index]),
      entry_index(index),
      harvest_sprite(npcs->GetHarvestSpriteByIndex(index)),
      entries(npcs->work_targets.values),
      farm(farm)
{
    work_target_search_exhausted = 0;
    refresh_behavior_animation = 0;
    i32 behavior = 0;
    i32 speed = 0x8000;
    switch (harvest_sprite->work_state) {
    case 4:
        behavior = 4;
        break;
    case 2:
        behavior = harvest_sprite->work_state_data.wander_behavior;
        break;
    case 0: {
        ActorLocation location;
        InitializeHarvestSpriteHutLocation(&location, index);
        SetLocation(location);
        break;
    }
    case 3: {
        behavior = 1;
        HarvestSprite * sprite = harvest_sprite;
        speed = GetHarvestSpriteWorkMovementSpeed(sprite->GetTaskExp(sprite->GetCurrentTask()));
        break;
    }
    case 1:
    case 5:
        behavior = 1;
        break;
    }
    current_behavior = ~behavior;
    SetHarvestSpriteBehavior(this, behavior, GetFacing(), speed);
}

HarvestSpriteActor::~HarvestSpriteActor()
{
    harvest_sprite->SetLocation(GetLocation());
}

EntityVisualController * HarvestSpriteActor::CreateVisualController()
{
    EntitySpriteController * controller = new HarvestSpriteController(this);
    i32 effect = -1;
    switch (current_behavior) {
    case 2:
        effect = 8;
        break;
    case 3:
        effect = 5;
        break;
    }
    if (effect >= 0)
        StartEntitySpriteEffect(controller, effect, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return controller;
}



void HarvestSpriteActor::ResumeNormalUpdates()
{
    normal_update_suspended = false;
    refresh_behavior_animation = 1;
    ResetHarvestSpriteWorkTargetSearch(this);
}

u32 HarvestSpriteActor::vfunc_34()
{
    return gHarvestSpriteDialogueScripts[entry_index];
}

void HarvestSpriteActor::vfunc_14()
{
    AEntity::vfunc_14();
    harvest_sprite->SetChangedLocation();
}




extern "C" bool HasNoAvailableHarvestSpriteWorkTarget(HarvestSpriteActor * state)
{
    u32 index = state->entry_index;
    HarvestSpriteWorkTarget const * entry = state->entries;
    entry += index;
    if (entry->kind != HARVEST_SPRITE_TARGET_NONE)
        return false;
    GameObject * world = GetGameWorld(*state);
    HarvestSpriteWorkTarget target = SelectHarvestSpriteWorkTarget(state->farm,
        world, state->AEntity::GetLocation(),
        state->harvest_sprite->GetCurrentTask(), state->entries);
    HarvestSpriteWorkTarget const * result = &target;
    u32 value = 0;
    if (result->kind == HARVEST_SPRITE_TARGET_NONE)
        value = 1;
    return value;
}

extern "C" void ResetHarvestSpriteWorkTargetSearch(HarvestSpriteActor * state)
{
    state->work_target_search_exhausted = 0;
}

extern "C" void SetEntityUiResource(HarvestSpriteActor * state,
    u32 table_index, u32 first_value, u32 second_value)
{
    if (static_cast<HarvestSpriteController *>(state->unk_10.Get()) != nullptr)
        InitializeEntityUiResourceFromTable(static_cast<HarvestSpriteController *>(state->unk_10.Get()),
            table_index, first_value, second_value);
}

extern "C" bool TryPerformHarvestSpriteWork(HarvestSpriteActor * state);
extern "C" bool IsHarvestSpriteWorkTargetAvailable(HarvestSpriteWorkTarget const * target,
    Farm const * farm, GameObject const * world);

static inline u32 SelectHarvestSpriteBehaviorDuration(ActorBehaviorTiming const & timing, u32 frames_per_unit)
{
    return timing.base_duration * frames_per_unit + RandomBelow(timing.random_duration * frames_per_unit);
}

void HarvestSpriteActor::Update(EntityUpdateContext const & context)
{
    HarvestSprite * sprite = harvest_sprite;
    GameObject * world = GetGameWorld(*this);
    switch (sprite->work_state) {
    default:
    case 0:
        if (!context.minute_advanced)
            break;
        if (sprite->GetCurrentTask() == HarvestSprite::TASK_NONE)
            break;
        if (sprite->GetWorkDaysLeft() == 0)
            break;
        {
            GameStateClock const * clock = world->GetClock();
            if (clock->calendar.time.clock_hour == 6
                && clock->calendar.time.clock_minute == entry_index + 1) {
                if (clock->weather_today != WEATHER_TYPHOON && clock->weather_today != WEATHER_SNOWSTORM) {
                    AEntity::SetLocation(MAP_FARM, 360, -8);
                    HarvestSpriteWorkStateData work;
                    sprite->method_0809E7D0(&work);
                    SetHarvestSpriteBehavior(this, 1, FACING_DOWN, 0x8000);
                } else {
                    sprite->TaskDayUpdate();
                }
            }
        }
        break;
    case 1:
        if (location_map != MAP_FARM) {
            AEntity::SetLocation(MAP_FARM, 360, -8);
            SetHarvestSpriteBehavior(this, 1, FACING_DOWN, 0x8000);
        }
        if ((y_q16 >> 16) > 119)
            AttemptHarvestSpriteWork(this);
        break;
    case 2: {
        HarvestSpriteWorkStateData & work = sprite->work_state_data;
        if (work.frames_remaining == 0) {
            if (TryStartHarvestSpriteReturnHome(this))
                break;
            if (work.wander_cycles_until_target == 0 || --work.wander_cycles_until_target == 0) {
                if (TryAssignHarvestSpriteWorkTarget(this))
                    break;
            }
            ActorBehaviorTiming const * timings = gHarvestSpriteWanderTimings;
            u32 index = SelectActorBehaviorTimingIndex(timings, 5);
            ActorBehaviorTiming const & timing = timings[index];
            work.wander_behavior = index;
            work.frames_remaining = SelectHarvestSpriteBehaviorDuration(timing, 60);
            i32 map = location_map;
            Vec2 target(0, 0);
            switch (map) {
            case MAP_FARM:
                target.x = RandomBelow(72) + 128;
                target.y = RandomBelow(72) + 296;
                break;
            case MAP_BARN:
                target.x = RandomBelow(104) + 72;
                target.y = RandomBelow(48) + 96;
                break;
            case MAP_CHICKEN_COOP:
                target.x = RandomBelow(64) + 144;
                target.y = RandomBelow(48) + 112;
                break;
            }
            u32 current_facing = facing;
            MapTerrainView terrain = world->GetMapTerrain(map);
            UnkMapBox box(GetBox());
            ActorMovementBounds limits(terrain, box, 32);
            i32 next_facing = SelectApproachFacing(x_q16 >> 16, y_q16 >> 16,
                target.x, target.y, limits, current_facing);
            SetHarvestSpriteBehavior(this, work.wander_behavior, next_facing, 0x8000);
        } else {
            --work.frames_remaining;
        }
        break;
    }
    case 3: {
        HarvestSpriteWorkStateData & work = sprite->work_state_data;
        u32 slot = entry_index;
        HarvestSpriteWorkTarget const * reservations = entries;
        HarvestSpriteWorkTarget const & target = reservations[slot];
        u32 target_map = GetHarvestSpriteWorkTargetMap(&target, farm, world);
        i32 map = location_map;
        i32 x = x_q16 >> 16;
        i32 y = y_q16 >> 16;
        Vec2 destination(x, y);
        if (target_map == map) {
            destination = GetHarvestSpriteWorkTargetPosition(&target, farm, world);
        } else {
            switch (map) {
            case MAP_FARM:
                switch (static_cast<i32>(target_map)) {
                case MAP_BARN:
                    destination = Farm::GetBarnExitPosition();
                    break;
                case MAP_CHICKEN_COOP:
                    destination = Farm::GetCoopExitPosition();
                    break;
                default:
                    target_map = MAP_NONE;
                    break;
                }
                break;
            case MAP_BARN:
                destination = Barn::method_0800CE58();
                break;
            case MAP_CHICKEN_COOP:
                destination = Coop::method_0800C554();
                break;
            default:
                target_map = MAP_NONE;
                break;
            }
        }
        if (target_map != MAP_NONE && abs_inl(destination.x - x) <= 7
            && abs_inl(destination.y - y) <= 7) {
            if (TryStartHarvestSpriteReturnHome(this))
                break;
            if (target_map == map) {
                if (TryPerformHarvestSpriteWork(this)) {
                    HarvestSpriteWorkStateData next;
                    next.frames_remaining = 60;
                    sprite->method_0809E7F0(next);
                    SetHarvestSpriteBehavior(this, 4, facing, 0);
                } else {
                    AttemptHarvestSpriteWork(this);
                }
            } else {
                i32 next_map = MAP_FARM;
                Vec2 entrance(0, 0);
                switch (map) {
                case MAP_FARM:
                    switch (static_cast<i32>(target_map)) {
                    case MAP_BARN:
                        next_map = MAP_BARN;
                        entrance = Barn::method_0800CE58();
                        break;
                    case MAP_CHICKEN_COOP:
                        next_map = MAP_CHICKEN_COOP;
                        entrance = Coop::method_0800C554();
                        break;
                    }
                    break;
                case MAP_BARN:
                    entrance = Farm::GetBarnExitPosition();
                    break;
                case MAP_CHICKEN_COOP:
                    entrance = Farm::GetCoopExitPosition();
                    break;
                }
                AEntity::SetLocation(next_map, entrance.x, entrance.y);
                SetHarvestSpriteBehavior(this, 0, facing, 0);
                work.frames_remaining = 0;
            }
        } else if (work.frames_remaining == 0) {
            if (TryStartHarvestSpriteReturnHome(this))
                break;
            u32 slot = entry_index;
            HarvestSpriteWorkTarget const * reservations = entries;
            if (!IsHarvestSpriteWorkTargetAvailable(&reservations[slot], farm, world)) {
                AttemptHarvestSpriteWork(this);
                break;
            }
            i32 speed = GetHarvestSpriteWorkMovementSpeed(sprite->GetTaskExp(sprite->GetCurrentTask()));
            i32 dx = destination.x - x;
            i32 dy = destination.y - y;
            i32 distance = (abs_inl(dx) + abs_inl(dy)) / 2;
            u32 frames = (distance << 16) / speed;
            work.frames_remaining = RandomBelow(min_inl<u32 const &>(180u, frames));
            u32 current_facing = facing;
            ActorMovementBounds limits = ActorMovementBounds::Empty();
            i32 next_facing = SelectApproachFacing(x, y, destination.x,
                destination.y, limits, current_facing);
            SetHarvestSpriteBehavior(this, 1, next_facing, speed);
        } else {
            --work.frames_remaining;
        }
        break;
    }
    case 4:
        if (sprite->work_state_data.frames_remaining == 0) {
            if (!TryStartHarvestSpriteReturnHome(this))
                AttemptHarvestSpriteWork(this);
        } else {
            --sprite->work_state_data.frames_remaining;
        }
        break;
    case 5: {
        i32 x = x_q16 >> 16;
        if (x == 360) {
            if (static_cast<i32>(y_speed_q16) >= 0) {
                SetHarvestSpriteBehavior(this, 1, FACING_UP, 0x8000);
            } else if ((y_q16 >> 16) <= -8) {
                sprite->TaskDayUpdate();
                HarvestSpriteWorkStateData work;
                sprite->method_0809E7C8(&work);
                ActorLocation location;
                InitializeHarvestSpriteHutLocation(&location, entry_index);
                SetLocation(location);
                SetHarvestSpriteBehavior(this, 0, facing, 0);
            }
        } else {
            i32 speed = x_speed_q16;
            bool on_left = x < 360;
            if ((on_left && speed <= 0) || (!on_left && speed >= 0))
                SetHarvestSpriteBehavior(this, 1, on_left ? FACING_RIGHT : FACING_LEFT, 0x8000);
        }
        break;
    }
    }
    if (refresh_behavior_animation != 0) {
        u32 animation = GetHarvestSpriteBehaviorAnimation(this, current_behavior);
        if (anim_id != animation)
            SetAnim(animation);
        refresh_behavior_animation = 0;
    }
    if (y_speed_q16 != 0)
        y_q16 += y_speed_q16;
    if (x_speed_q16 != 0)
        x_q16 += x_speed_q16;
    if (animation_countdown != 0)
        --animation_countdown;
    else
        animation_countdown = animation_reload;
    EntityVisualController * visual = unk_10.Get();
    if (visual != nullptr)
        visual->Update();
}



extern "C" void SetHarvestSpriteBehavior(HarvestSpriteActor * state, i32 behavior,
    i32 facing, i32 speed)
{
    u32 animation = GetHarvestSpriteBehaviorAnimation(state, behavior);
    if (state->anim_id != animation)
        state->SetAnim(animation);
    if (state->facing != facing)
        state->SetAnimFacing(facing);
    state->refresh_behavior_animation = 0;
    switch (behavior) {
    case 0:
    case 2:
    case 3:
    case 4:
        state->x_speed_q16 = 0;
        state->y_speed_q16 = 0;
        break;
    case 1:
        speed = abs_inl(speed);
        switch (facing) {
        case FACING_DOWN:
            state->y_speed_q16 = speed;
            state->x_speed_q16 = 0;
            break;
        case FACING_UP:
            state->y_speed_q16 = -speed;
            state->x_speed_q16 = 0;
            break;
        case FACING_LEFT:
            state->x_speed_q16 = -speed;
            state->y_speed_q16 = 0;
            break;
        case FACING_RIGHT:
            state->x_speed_q16 = speed;
            state->y_speed_q16 = 0;
            break;
        }
        break;
    }
    if (behavior != state->current_behavior) {
        i32 effect = -1;
        switch (behavior) {
        case 2:
            effect = 8;
            break;
        case 3:
            effect = 5;
            break;
        }
        if (effect >= 0)
            StartActorSpriteEffect(*state, effect, true);
        else
            StopActorSpriteEffect(*state);
    }
    state->current_behavior = behavior;
}




extern "C" u32 GetHarvestSpriteBehaviorAnimation(HarvestSpriteActor const * state, u32 behavior)
{
    u16 const * table = gEntityUiAnimationLookupTable;
    u8 entry_index = state->entry_index;
    u32 table_offset = entry_index;
    table_offset <<= 2;
    table_offset += entry_index;
    table_offset += behavior;
    table_offset <<= 1;

    return *(u16 const *)((u8 const *)table + table_offset);
}

extern "C" bool TryAssignHarvestSpriteWorkTarget(HarvestSpriteActor * state)
{
    bool assigned;
    if (state->work_target_search_exhausted) {
        assigned = false;
    } else {
        GameObject * world = GetGameWorld(*state);
        HarvestSpriteWorkTarget target = SelectHarvestSpriteWorkTarget(
            state->farm, world, state->AEntity::GetLocation(),
            state->harvest_sprite->GetCurrentTask(), state->entries);
        if (target.kind == HARVEST_SPRITE_TARGET_NONE) {
            state->work_target_search_exhausted = 1;
            assigned = false;
        } else {
            SetHarvestSpriteWorkTarget(state->entries, state->entry_index, target);
            HarvestSpriteWorkStateData work;
            work.frames_remaining = 0;
            state->harvest_sprite->SetWorkTargetState(work);
            assigned = true;
        }
    }
    return assigned;
}


extern "C" void AttemptHarvestSpriteWork(HarvestSpriteActor * state)
{
    if (RollHarvestSpriteWorkChance(state->harvest_sprite->GetFriendship())
        && TryAssignHarvestSpriteWorkTarget(state))
        return;
    HarvestSpriteWorkStateData data;
    data.frames_remaining = RandomBelow(180);
    data.wander_behavior = 0;
    u32 experience = state->harvest_sprite->GetTaskExp(
        state->harvest_sprite->GetCurrentTask());
    data.wander_cycles_until_target = (RandomBelow(256 - experience) >> 6) + 2;
    state->harvest_sprite->SetWorkMovementState(data);
    SetHarvestSpriteBehavior(state, 0, state->GetFacing(), 0);
}


asm_unified(
    ".text\n"
    "    .align 2, 0\n"
    "    .align 2, 0\n"
    "    .global TryPerformHarvestSpriteWork\n"
    "    .thumb_func\n"
    "TryPerformHarvestSpriteWork:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #44\t@ 0x2c\n"
    "    str\tr0, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r0, #0]\n"
    "    str\tr0, [sp, #40]\t@ 0x28\n"
    "    ldr\tr3, [sp, #36]\t@ 0x24\n"
    "    adds\tr3, #48\t@ 0x30\n"
    "    ldrb\tr1, [r3, #0]\n"
    "    ldr\tr2, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r2, #56]\t@ 0x38\n"
    "    lsls\tr1, r1, #3\n"
    "    mov\tr2, sp\n"
    "    adds\tr1, r0, r1\n"
    "    ldmia\tr1!, {r4, r5}\n"
    "    stmia\tr2!, {r4, r5}\n"
    "    ldrb\tr1, [r3, #0]\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    ldr\tr0, [sp, #36]\t@ 0x24\n"
    "    ldr\tr1, [r0, #60]\t@ 0x3c\n"
    "    mov\tr0, sp\n"
    "    ldr\tr2, [sp, #40]\t@ 0x28\n"
    "    bl IsHarvestSpriteWorkTargetAvailable\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    bne .Ljp_08034140\n"
    "    b .Ljp_0803468E\n"
    ".Ljp_08034140:\n"
    "    ldr\tr1, [sp, #36]\t@ 0x24\n"
    "    ldr\tr5, [r1, #16]\n"
    "    cmp\tr5, #0\n"
    "    beq .Ljp_080341AE\n"
    "    ldr\tr2, [r1, #60]\t@ 0x3c\n"
    "    add\tr4, sp, #24\n"
    "    adds\tr0, r4, #0\n"
    "    mov\tr1, sp\n"
    "    ldr\tr3, [sp, #40]\t@ 0x28\n"
    "    bl GetHarvestSpriteWorkTargetPosition\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    lsrs\tr0, r0, #28\n"
    "    cmp\tr0, #4\n"
    "    beq .Ljp_08034178\n"
    "    cmp\tr0, #4\n"
    "    bgt .Ljp_0803416C\n"
    "    cmp\tr0, #3\n"
    "    beq .Ljp_08034172\n"
    "    b .Ljp_08034198\n"
    ".Ljp_0803416C:\n"
    "    cmp\tr0, #5\n"
    "    beq .Ljp_08034192\n"
    "    b .Ljp_08034198\n"
    ".Ljp_08034172:\n"
    "    ldrh\tr0, [r4, #2]\n"
    "    subs\tr0, #24\n"
    "    b .Ljp_08034196\n"
    ".Ljp_08034178:\n"
    "    movs\tr0, #2\n"
    "    ldrsh\tr2, [r4, r0]\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #1]\n"
    "    movs\tr1, #7\n"
    "    ands\tr0, r1\n"
    "    adds\tr1, r2, #0\n"
    "    adds\tr1, #24\n"
    "    cmp\tr0, #3\n"
    "    bhi .Ljp_0803418E\n"
    "    subs\tr1, #56\t@ 0x38\n"
    ".Ljp_0803418E:\n"
    "    strh\tr1, [r4, #2]\n"
    "    b .Ljp_08034198\n"
    ".Ljp_08034192:\n"
    "    ldrh\tr0, [r4, #2]\n"
    "    subs\tr0, #40\t@ 0x28\n"
    ".Ljp_08034196:\n"
    "    strh\tr0, [r4, #2]\n"
    ".Ljp_08034198:\n"
    "    ldr\tr0, [sp, #36]\t@ 0x24\n"
    "    adds\tr0, #48\t@ 0x30\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    movs\tr0, #0\n"
    "    ldrsh\tr2, [r4, r0]\n"
    "    add\tr0, sp, #24\n"
    "    movs\tr4, #2\n"
    "    ldrsh\tr3, [r0, r4]\n"
    "    adds\tr0, r5, #0\n"
    "    bl InitializeEntityUiResourceFromTable\n"
    ".Ljp_080341AE:\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #28\n"
    "    lsrs\tr0, r0, #28\n"
    "    cmp\tr0, #8\n"
    "    bls .Ljp_080341BC\n"
    "    b .Ljp_0803468E\n"
    ".Ljp_080341BC:\n"
    "    lsls\tr0, r0, #2\n"
    "    ldr r1, .Ljp_080341C8\n"
    "    adds\tr0, r0, r1\n"
    "    ldr\tr0, [r0, #0]\n"
    "    mov\tpc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_080341C8:\n"
    "    .word .Ljp_080341CC\n"
    ".Ljp_080341CC:\n"
    "    .word .Ljp_0803468E\n"
    "    .word .Ljp_080341F0\n"
    "    .word .Ljp_08034278\n"
    "    .word .Ljp_0803437E\n"
    "    .word .Ljp_080343AA\n"
    "    .word .Ljp_080343D8\n"
    "    .word .Ljp_08034414\n"
    "    .word .Ljp_08034580\n"
    "    .word .Ljp_080345C8\n"
    ".Ljp_080341F0:\n"
    "    ldr\tr5, [sp, #40]\t@ 0x28\n"
    "    ldr\tr5, [r5, #0]\n"
    "    mov\tr9, r5\n"
    "    movs\tr0, #216\t@ 0xd8\n"
    "    add\tr9, r0\n"
    "    ldr\tr1, [sp, #36]\t@ 0x24\n"
    "    movs\tr2, #10\n"
    "    ldrsh\tr6, [r1, r2]\n"
    "    movs\tr5, #14\n"
    "    ldrsh\tr4, [r1, r5]\n"
    "    mov\tr8, r4\n"
    "    add\tr4, sp, #8\n"
    "    movs\tr2, #2\n"
    "    ldrh\tr1, [r4, #0]\n"
    "    ldr r3, .Ljp_08034274\n"
    "    adds\tr0, r3, #0\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r2\n"
    "    strh\tr0, [r4, #0]\n"
    "    lsls\tr6, r6, #16\n"
    "    lsrs\tr1, r6, #16\n"
    "    movs\tr0, #63\t@ 0x3f\n"
    "    mov\tsl, r0\n"
    "    ands\tr1, r0\n"
    "    lsls\tr1, r1, #2\n"
    "    ldrb\tr5, [r4, #1]\n"
    "    movs\tr2, #3\n"
    "    adds\tr0, r2, #0\n"
    "    ands\tr0, r5\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r4, #1]\n"
    "    lsrs\tr6, r6, #22\n"
    "    ldrh\tr1, [r4, #2]\n"
    "    adds\tr0, r3, #0\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r6\n"
    "    strh\tr0, [r4, #2]\n"
    "    mov\tr1, r8\n"
    "    lsls\tr1, r1, #16\n"
    "    mov\tr8, r1\n"
    "    lsrs\tr0, r1, #16\n"
    "    mov\tr5, sl\n"
    "    ands\tr0, r5\n"
    "    lsls\tr0, r0, #2\n"
    "    ldrb\tr1, [r4, #3]\n"
    "    ands\tr2, r1\n"
    "    orrs\tr2, r0\n"
    "    strb\tr2, [r4, #3]\n"
    "    mov\tr0, r8\n"
    "    lsrs\tr0, r0, #22\n"
    "    mov\tr8, r0\n"
    "    ldrh\tr0, [r4, #4]\n"
    "    ands\tr3, r0\n"
    "    mov\tr1, r8\n"
    "    orrs\tr3, r1\n"
    "    strh\tr3, [r4, #4]\n"
    "    mov\tr5, r9\n"
    "    ldr\tr2, [r5, #0]\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    adds\tr1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    movs\tr6, #1\n"
    "    mov\tr8, r4\n"
    "    b .Ljp_08034692\n"
    "    .align 2, 0\n"
    ".Ljp_08034274:\n"
    "    .word 0xFFFFFC00\n"
    ".Ljp_08034278:\n"
    "    add\tr0, sp, #8\n"
    "    mov\tr9, r0\n"
    "    bl __12RucksackItem\n"
    "    ldr\tr1, [sp, #40]\t@ 0x28\n"
    "    ldr\tr1, [r1, #0]\n"
    "    mov\tr8, r1\n"
    "    movs\tr2, #224\t@ 0xe0\n"
    "    add\tr8, r2\n"
    "    ldr\tr4, [sp, #36]\t@ 0x24\n"
    "    movs\tr0, #10\n"
    "    ldrsh\tr5, [r4, r0]\n"
    "    movs\tr1, #14\n"
    "    ldrsh\tr6, [r4, r1]\n"
    "    add\tr7, sp, #16\n"
    "    movs\tr2, #2\n"
    "    ldrh\tr1, [r7, #0]\n"
    "    ldr r3, .Ljp_08034314\n"
    "    adds\tr0, r3, #0\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r2\n"
    "    strh\tr0, [r7, #0]\n"
    "    lsls\tr5, r5, #16\n"
    "    lsrs\tr1, r5, #16\n"
    "    movs\tr2, #63\t@ 0x3f\n"
    "    mov\tsl, r2\n"
    "    ands\tr1, r2\n"
    "    lsls\tr1, r1, #2\n"
    "    ldrb\tr4, [r7, #1]\n"
    "    movs\tr2, #3\n"
    "    adds\tr0, r2, #0\n"
    "    ands\tr0, r4\n"
    "    orrs\tr0, r1\n"
    "    strb\tr0, [r7, #1]\n"
    "    lsrs\tr5, r5, #22\n"
    "    ldrh\tr1, [r7, #2]\n"
    "    adds\tr0, r3, #0\n"
    "    ands\tr0, r1\n"
    "    orrs\tr0, r5\n"
    "    strh\tr0, [r7, #2]\n"
    "    lsls\tr6, r6, #16\n"
    "    lsrs\tr0, r6, #16\n"
    "    mov\tr4, sl\n"
    "    ands\tr0, r4\n"
    "    lsls\tr0, r0, #2\n"
    "    ldrb\tr1, [r7, #3]\n"
    "    ands\tr2, r1\n"
    "    orrs\tr2, r0\n"
    "    strb\tr2, [r7, #3]\n"
    "    lsrs\tr6, r6, #22\n"
    "    ldrh\tr0, [r7, #4]\n"
    "    ands\tr3, r0\n"
    "    orrs\tr3, r6\n"
    "    strh\tr3, [r7, #4]\n"
    "    mov\tr5, r8\n"
    "    ldr\tr3, [r5, #0]\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    adds\tr1, r7, #0\n"
    "    mov\tr2, r9\n"
    "    bl _call_via_r3\n"
    "    mov\tr0, r9\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls\tr0, r0, #24\n"
    "    mov\tr8, r9\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08034302\n"
    "    b .Ljp_0803468E\n"
    ".Ljp_08034302:\n"
    "    mov\tr0, r8\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08034318\n"
    "    cmp\tr0, #1\n"
    "    beq .Ljp_08034354\n"
    "    b .Ljp_0803468E\n"
    "    .align 2, 0\n"
    ".Ljp_08034314:\n"
    "    .word 0xFFFFFC00\n"
    ".Ljp_08034318:\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    ldr\tr4, [r0, #0]\n"
    "    movs\tr1, #174\t@ 0xae\n"
    "    lsls\tr1, r1, #1\n"
    "    adds\tr4, r4, r1\n"
    "    add\tr5, sp, #28\n"
    "    adds\tr0, r7, #0\n"
    "    mov\tr1, r8\n"
    "    bl GetFood__C12RucksackItem\n"
    "    ldrb\tr1, [r7, #0]\n"
    "    mov\tr0, sp\n"
    "    adds\tr0, #17\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #8\n"
    "    orrs\tr0, r1\n"
    "    mov\tr1, sp\n"
    "    adds\tr1, #18\n"
    "    ldrb\tr1, [r1, #0]\n"
    "    lsls\tr1, r1, #16\n"
    "    orrs\tr1, r0\n"
    "    adds\tr0, r5, #0\n"
    "    bl __7ProductG4Food\n"
    "    ldr\tr2, [r4, #0]\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    adds\tr1, r5, #0\n"
    "    bl _call_via_r2\n"
    "    b .Ljp_0803437A\n"
    ".Ljp_08034354:\n"
    "    ldr\tr2, [sp, #40]\t@ 0x28\n"
    "    ldr\tr4, [r2, #0]\n"
    "    movs\tr5, #174\t@ 0xae\n"
    "    lsls\tr5, r5, #1\n"
    "    adds\tr4, r4, r5\n"
    "    mov\tr5, sp\n"
    "    adds\tr5, #29\n"
    "    mov\tr0, r8\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    adds\tr1, r0, #0\n"
    "    adds\tr0, r5, #0\n"
    "    bl __7ProductG7Article\n"
    "    ldr\tr2, [r4, #0]\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    adds\tr1, r5, #0\n"
    "    bl _call_via_r2\n"
    ".Ljp_0803437A:\n"
    "    movs\tr6, #0\n"
    "    b .Ljp_08034692\n"
    ".Ljp_0803437E:\n"
    "    ldr\tr1, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r1, #60]\t@ 0x3c\n"
    "    movs\tr4, #255\t@ 0xff\n"
    "    lsls\tr4, r4, #2\n"
    "    adds\tr0, r0, r4\n"
    "    movs\tr1, #1\n"
    "    bl SubtractStoredBushels__4CoopUi\n"
    "    ldr\tr2, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r2, #60]\t@ 0x3c\n"
    "    adds\tr0, r0, r4\n"
    "    mov\tr1, sp\n"
    "    ldrb\tr1, [r1, #1]\n"
    "    bl SetEntBushel__4CoopUi\n"
    "    ldr\tr4, [sp, #40]\t@ 0x28\n"
    "    ldr\tr0, [r4, #0]\n"
    "    adds\tr0, #160\t@ 0xa0\n"
    "    mov\tr1, sp\n"
    "    ldrb\tr1, [r1, #1]\n"
    "    ldr\tr2, [r0, #0]\n"
    "    b .Ljp_08034402\n"
    ".Ljp_080343AA:\n"
    "    ldr\tr1, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r1, #60]\t@ 0x3c\n"
    "    ldr r4, .Ljp_080343D4\n"
    "    adds\tr0, r0, r4\n"
    "    movs\tr1, #1\n"
    "    bl SubtractStoredBushels__4BarnUi\n"
    "    ldr\tr2, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r2, #60]\t@ 0x3c\n"
    "    adds\tr0, r0, r4\n"
    "    mov\tr1, sp\n"
    "    ldrb\tr1, [r1, #1]\n"
    "    bl SetBushelForStall__4BarnUi\n"
    "    ldr\tr4, [sp, #40]\t@ 0x28\n"
    "    ldr\tr0, [r4, #0]\n"
    "    adds\tr0, #156\t@ 0x9c\n"
    "    mov\tr1, sp\n"
    "    ldrb\tr1, [r1, #1]\n"
    "    ldr\tr2, [r0, #0]\n"
    "    b .Ljp_08034402\n"
    ".Ljp_080343D4:\n"
    "    .word 0x000005DC\n"
    ".Ljp_080343D8:\n"
    "    ldr\tr1, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r1, #60]\t@ 0x3c\n"
    "    ldr r4, .Ljp_08034410\n"
    "    adds\tr0, r0, r4\n"
    "    movs\tr1, #1\n"
    "    bl SubtractStoredBushels__4BarnUi\n"
    "    ldr\tr2, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r2, #60]\t@ 0x3c\n"
    "    adds\tr0, r0, r4\n"
    "    mov\tr1, sp\n"
    "    ldrb\tr1, [r1, #1]\n"
    "    bl SetBushelForPregnancyStall__4BarnUi\n"
    "    ldr\tr4, [sp, #40]\t@ 0x28\n"
    "    ldr\tr2, [r4, #0]\n"
    "    adds\tr2, #156\t@ 0x9c\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr1, [r0, #1]\n"
    "    adds\tr1, #16\n"
    "    ldr\tr2, [r2, #0]\n"
    ".Ljp_08034402:\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r2\n"
    "    movs\tr6, #2\n"
    "    add\tr5, sp, #8\n"
    "    mov\tr8, r5\n"
    "    b .Ljp_08034692\n"
    ".Ljp_08034410:\n"
    "    .word 0x000005DC\n"
    ".Ljp_08034414:\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr1, [r0, #1]\n"
    "    adds\tr1, #54\t@ 0x36\n"
    "    ldr\tr2, [sp, #40]\t@ 0x28\n"
    "    ldr\tr0, [r2, #0]\n"
    "    ldr\tr2, [r0, #64]\t@ 0x40\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    bl _call_via_r2\n"
    "    adds\tr7, r0, #0\n"
    "    cmp\tr7, #0\n"
    "    bne .Ljp_0803442E\n"
    "    b .Ljp_0803468E\n"
    ".Ljp_0803442E:\n"
    "    ldr\tr0, [r7, #20]\n"
    "    ldr\tr1, [r0, #80]\t@ 0x50\n"
    "    adds\tr0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_08034448\n"
    "    ldr\tr0, [r7, #20]\n"
    "    ldr\tr1, [r0, #112]\t@ 0x70\n"
    "    adds\tr0, r7, #0\n"
    "    bl _call_via_r1\n"
    ".Ljp_08034448:\n"
    "    ldr\tr0, [r7, #20]\n"
    "    ldr\tr1, [r0, #84]\t@ 0x54\n"
    "    adds\tr0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    add\tr4, sp, #8\n"
    "    mov\tr8, r4\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_080344E8\n"
    "    ldr\tr0, [r7, #20]\n"
    "    ldr\tr1, [r0, #116]\t@ 0x74\n"
    "    adds\tr0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    movs\tr1, #28\n"
    "    cmp\tr0, #5\n"
    "    bhi .Ljp_080344AA\n"
    "    lsls\tr0, r0, #2\n"
    "    ldr r1, .Ljp_08034478\n"
    "    adds\tr0, r0, r1\n"
    "    ldr\tr0, [r0, #0]\n"
    "    mov\tpc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_08034478:\n"
    "    .word .Ljp_0803447C\n"
    ".Ljp_0803447C:\n"
    "    .word .Ljp_08034494\n"
    "    .word .Ljp_08034498\n"
    "    .word .Ljp_0803449C\n"
    "    .word .Ljp_080344A0\n"
    "    .word .Ljp_080344A4\n"
    "    .word .Ljp_080344A8\n"
    ".Ljp_08034494:\n"
    "    movs\tr1, #28\n"
    "    b .Ljp_080344AA\n"
    ".Ljp_08034498:\n"
    "    movs\tr1, #29\n"
    "    b .Ljp_080344AA\n"
    ".Ljp_0803449C:\n"
    "    movs\tr1, #30\n"
    "    b .Ljp_080344AA\n"
    ".Ljp_080344A0:\n"
    "    movs\tr1, #31\n"
    "    b .Ljp_080344AA\n"
    ".Ljp_080344A4:\n"
    "    movs\tr1, #32\n"
    "    b .Ljp_080344AA\n"
    ".Ljp_080344A8:\n"
    "    movs\tr1, #33\t@ 0x21\n"
    ".Ljp_080344AA:\n"
    "    ldr\tr5, [sp, #40]\t@ 0x28\n"
    "    ldr\tr4, [r5, #0]\n"
    "    movs\tr0, #174\t@ 0xae\n"
    "    lsls\tr0, r0, #1\n"
    "    adds\tr4, r4, r0\n"
    "    mov\tr6, sp\n"
    "    adds\tr6, #30\n"
    "    add\tr5, sp, #8\n"
    "    adds\tr0, r5, #0\n"
    "    bl __4FoodUi\n"
    "    ldrb\tr1, [r5, #0]\n"
    "    mov\tr0, sp\n"
    "    adds\tr0, #9\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #8\n"
    "    orrs\tr0, r1\n"
    "    mov\tr1, sp\n"
    "    adds\tr1, #10\n"
    "    ldrb\tr1, [r1, #0]\n"
    "    lsls\tr1, r1, #16\n"
    "    orrs\tr1, r0\n"
    "    adds\tr0, r6, #0\n"
    "    bl __7ProductG4Food\n"
    "    ldr\tr2, [r4, #0]\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    adds\tr1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    mov\tr8, r5\n"
    ".Ljp_080344E8:\n"
    "    ldr\tr0, [r7, #20]\n"
    "    ldr\tr1, [r0, #88]\t@ 0x58\n"
    "    adds\tr0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0803456E\n"
    "    ldr\tr0, [r7, #20]\n"
    "    ldr\tr1, [r0, #120]\t@ 0x78\n"
    "    adds\tr0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    movs\tr1, #5\n"
    "    cmp\tr0, #5\n"
    "    bhi .Ljp_08034546\n"
    "    lsls\tr0, r0, #2\n"
    "    ldr r1, .Ljp_08034514\n"
    "    adds\tr0, r0, r1\n"
    "    ldr\tr0, [r0, #0]\n"
    "    mov\tpc, r0\n"
    "    .align 2, 0\n"
    ".Ljp_08034514:\n"
    "    .word .Ljp_08034518\n"
    ".Ljp_08034518:\n"
    "    .word .Ljp_08034530\n"
    "    .word .Ljp_08034534\n"
    "    .word .Ljp_08034538\n"
    "    .word .Ljp_0803453C\n"
    "    .word .Ljp_08034540\n"
    "    .word .Ljp_08034544\n"
    ".Ljp_08034530:\n"
    "    movs\tr1, #5\n"
    "    b .Ljp_08034546\n"
    ".Ljp_08034534:\n"
    "    movs\tr1, #6\n"
    "    b .Ljp_08034546\n"
    ".Ljp_08034538:\n"
    "    movs\tr1, #7\n"
    "    b .Ljp_08034546\n"
    ".Ljp_0803453C:\n"
    "    movs\tr1, #8\n"
    "    b .Ljp_08034546\n"
    ".Ljp_08034540:\n"
    "    movs\tr1, #9\n"
    "    b .Ljp_08034546\n"
    ".Ljp_08034544:\n"
    "    movs\tr1, #10\n"
    ".Ljp_08034546:\n"
    "    ldr\tr2, [sp, #40]\t@ 0x28\n"
    "    ldr\tr5, [r2, #0]\n"
    "    movs\tr4, #174\t@ 0xae\n"
    "    lsls\tr4, r4, #1\n"
    "    adds\tr5, r5, r4\n"
    "    mov\tr6, sp\n"
    "    adds\tr6, #31\n"
    "    add\tr4, sp, #32\n"
    "    adds\tr0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb\tr1, [r4, #0]\n"
    "    adds\tr0, r6, #0\n"
    "    bl __7ProductG7Article\n"
    "    ldr\tr2, [r5, #0]\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    adds\tr1, r6, #0\n"
    "    bl _call_via_r2\n"
    ".Ljp_0803456E:\n"
    "    ldr\tr0, [r7, #20]\n"
    "    adds\tr0, #136\t@ 0x88\n"
    "    ldr\tr2, [r0, #0]\n"
    "    adds\tr0, r7, #0\n"
    "    movs\tr1, #60\t@ 0x3c\n"
    "    bl _call_via_r2\n"
    "    movs\tr6, #2\n"
    "    b .Ljp_08034692\n"
    ".Ljp_08034580:\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr1, [r0, #1]\n"
    "    adds\tr1, #46\t@ 0x2e\n"
    "    ldr\tr5, [sp, #40]\t@ 0x28\n"
    "    ldr\tr0, [r5, #0]\n"
    "    ldr\tr2, [r0, #64]\t@ 0x40\n"
    "    adds\tr0, r5, #0\n"
    "    bl _call_via_r2\n"
    "    adds\tr4, r0, #0\n"
    "    cmp\tr4, #0\n"
    "    beq .Ljp_0803468E\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #80]\t@ 0x50\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    lsls\tr0, r0, #24\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_080345B2\n"
    "    ldr\tr0, [r4, #20]\n"
    "    ldr\tr1, [r0, #112]\t@ 0x70\n"
    "    adds\tr0, r4, #0\n"
    "    bl _call_via_r1\n"
    ".Ljp_080345B2:\n"
    "    ldr\tr0, [r4, #20]\n"
    "    adds\tr0, #136\t@ 0x88\n"
    "    ldr\tr2, [r0, #0]\n"
    "    adds\tr0, r4, #0\n"
    "    movs\tr1, #60\t@ 0x3c\n"
    "    bl _call_via_r2\n"
    "    movs\tr6, #2\n"
    "    add\tr0, sp, #8\n"
    "    mov\tr8, r0\n"
    "    b .Ljp_08034692\n"
    ".Ljp_080345C8:\n"
    "    mov\tr0, sp\n"
    "    ldrb\tr1, [r0, #1]\n"
    "    adds\tr4, r1, #0\n"
    "    adds\tr4, #76\t@ 0x4c\n"
    "    ldr\tr2, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r2, #60]\t@ 0x3c\n"
    "    movs\tr5, #255\t@ 0xff\n"
    "    lsls\tr5, r5, #2\n"
    "    adds\tr0, r0, r5\n"
    "    bl GetEgg__C4CoopUi\n"
    "    cmp\tr0, #0\n"
    "    beq .Ljp_0803468E\n"
    "    ldrb\tr0, [r0, #6]\n"
    "    lsls\tr0, r0, #29\n"
    "    lsrs\tr0, r0, #29\n"
    "    movs\tr7, #15\n"
    "    cmp\tr0, #5\n"
    "    bhi .Ljp_0803462A\n"
    "    lsls\tr0, r0, #2\n"
    "    ldr r1, .Ljp_080345F8\n"
    "    adds\tr0, r0, r1\n"
    "    ldr\tr0, [r0, #0]\n"
    "    mov\tpc, r0\n"
    ".Ljp_080345F8:\n"
    "    .word .Ljp_080345FC\n"
    ".Ljp_080345FC:\n"
    "    .word .Ljp_08034614\n"
    "    .word .Ljp_08034618\n"
    "    .word .Ljp_0803461C\n"
    "    .word .Ljp_08034620\n"
    "    .word .Ljp_08034624\n"
    "    .word .Ljp_08034628\n"
    ".Ljp_08034614:\n"
    "    movs\tr7, #15\n"
    "    b .Ljp_0803462A\n"
    ".Ljp_08034618:\n"
    "    movs\tr7, #16\n"
    "    b .Ljp_0803462A\n"
    ".Ljp_0803461C:\n"
    "    movs\tr7, #17\n"
    "    b .Ljp_0803462A\n"
    ".Ljp_08034620:\n"
    "    movs\tr7, #18\n"
    "    b .Ljp_0803462A\n"
    ".Ljp_08034624:\n"
    "    movs\tr7, #19\n"
    "    b .Ljp_0803462A\n"
    ".Ljp_08034628:\n"
    "    movs\tr7, #20\n"
    ".Ljp_0803462A:\n"
    "    ldr\tr1, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr1, [r0, #0]\n"
    "    ldr\tr2, [r1, #60]\t@ 0x3c\n"
    "    adds\tr1, r4, #0\n"
    "    bl _call_via_r2\n"
    "    ldr\tr2, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r2, #60]\t@ 0x3c\n"
    "    movs\tr4, #255\t@ 0xff\n"
    "    lsls\tr4, r4, #2\n"
    "    adds\tr0, r0, r4\n"
    "    mov\tr1, sp\n"
    "    ldrb\tr1, [r1, #1]\n"
    "    bl method_0800C9B8__4CoopUi\n"
    "    ldr\tr5, [sp, #40]\t@ 0x28\n"
    "    ldr\tr4, [r5, #0]\n"
    "    movs\tr0, #174\t@ 0xae\n"
    "    lsls\tr0, r0, #1\n"
    "    adds\tr4, r4, r0\n"
    "    mov\tr6, sp\n"
    "    adds\tr6, #33\t@ 0x21\n"
    "    add\tr5, sp, #8\n"
    "    adds\tr0, r5, #0\n"
    "    adds\tr1, r7, #0\n"
    "    bl __4FoodUi\n"
    "    ldrb\tr1, [r5, #0]\n"
    "    mov\tr0, sp\n"
    "    adds\tr0, #9\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #8\n"
    "    orrs\tr0, r1\n"
    "    mov\tr1, sp\n"
    "    adds\tr1, #10\n"
    "    ldrb\tr1, [r1, #0]\n"
    "    lsls\tr1, r1, #16\n"
    "    orrs\tr1, r0\n"
    "    adds\tr0, r6, #0\n"
    "    bl __7ProductG4Food\n"
    "    ldr\tr2, [r4, #0]\n"
    "    ldr\tr0, [sp, #40]\t@ 0x28\n"
    "    adds\tr1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    movs\tr6, #2\n"
    "    mov\tr8, r5\n"
    "    b .Ljp_08034692\n"
    ".Ljp_0803468E:\n"
    "    movs\tr0, #0\n"
    "    b .Ljp_080346BE\n"
    ".Ljp_08034692:\n"
    "    ldr r1, .Ljp_080346D0\n"
    "    mov\tr0, r8\n"
    "    movs\tr2, #3\n"
    "    bl memcpy\n"
    "    cmp\tr6, #3\n"
    "    beq .Ljp_080346BC\n"
    "    movs\tr0, #200\t@ 0xc8\n"
    "    bl RandomBelow\n"
    "    mov\tr2, r8\n"
    "    adds\tr1, r2, r6\n"
    "    ldrb\tr1, [r1, #0]\n"
    "    cmp\tr0, r1\n"
    "    bcs .Ljp_080346BC\n"
    "    ldr\tr4, [sp, #36]\t@ 0x24\n"
    "    ldr\tr0, [r4, #52]\t@ 0x34\n"
    "    adds\tr1, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl AddTaskExp__13HarvestSpriteQ213HarvestSprite4Taski\n"
    ".Ljp_080346BC:\n"
    "    movs\tr0, #1\n"
    ".Ljp_080346BE:\n"
    "    add\tsp, #44\t@ 0x2c\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r1}\n"
    "    bx\tr1\n"
    "    .align 2, 0\n"
    ".Ljp_080346D0:\n"
    "    .word gHarvestSpriteWorkExperienceChances\n"
);

extern "C" bool TryStartHarvestSpriteReturnHome(HarvestSpriteActor * state)
{
    GameTime const & time = GetGameWorld(*state)->GetClock()->calendar.time;
    u32 hour = time.clock_hour;
    bool returning;
    if (hour <= 5 || (hour - 6) * 60 + time.clock_minute >= 15 * 60 + 1 + state->entry_index) {
        switch (static_cast<i32>(state->GetMap())) {
        case MAP_FARM:
            break;
        case MAP_BARN: {
            Vec2 door = Farm::GetBarnExitPosition();
            state->AEntity::SetLocation(MAP_FARM, door.x, door.y);
            break;
        }
        case MAP_CHICKEN_COOP: {
            Vec2 door = Farm::GetCoopExitPosition();
            state->AEntity::SetLocation(MAP_FARM, door.x, door.y);
            break;
        }
        }
        ClearHarvestSpriteWorkTarget(state->entries, state->entry_index);
        HarvestSpriteWorkStateData work;
        state->harvest_sprite->SetReturningHomeState(&work);
        i32 x = state->GetQ16X() >> 16;
        i32 facing;
        if (x == 360)
            facing = FACING_UP;
        else
            facing = x < 360 ? FACING_RIGHT : FACING_LEFT;
        SetHarvestSpriteBehavior(state, 1, facing, 0x8000);
        returning = true;
    } else {
        returning = false;
    }
    return returning;
}

static inline u32 GetHarvestSpriteEffectIndex(AActorEntity const * entity)
{
    return static_cast<HarvestSpriteActor const *>(entity)->entry_index;
}

HarvestSpriteController::HarvestSpriteController(AActorEntity * entity)
    : EntitySpriteController(entity, 3,
          gHarvestSpritePaletteKinds[GetHarvestSpriteEffectIndex(entity)],
          ENTITY_AUX_RENDER_SMALL_ANIMAL, 4, 0, false),
      resource_sprite(entity->GetGameObject()->GetActorAnimationArchive(),
          gHarvestSpriteEffectAnimations[GetHarvestSpriteEffectIndex(entity)],
          entity->GetGameObject(), 2,
          gHarvestSpritePaletteKinds[GetHarvestSpriteEffectIndex(entity)], false),
      duration(0)
{
}

void HarvestSpriteController::Update()
{
    EntitySpriteController::Update();
    if (duration != 0) {
        resource_sprite.UpdateAnimation();
        --duration;
    }
}

void HarvestSpriteController::Draw(EntityDrawContext const & context)
{
    EntitySpriteController::Draw(context);
    if (duration != 0) {
        GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
        i32 world_x = resource_x;
        i32 world_y = resource_y;
        i32 x = world_x - context.camera_x;
        i32 y = world_y - context.camera_y;
        u32 sort_key = 0x8000 - world_y;
        resource_sprite.Draw(sprites, x, y, 0x55, sort_key);
    }
}



extern "C" void InitializeEntityUiResourceFromTable(HarvestSpriteController * state,
                               u32 table_index, u32 first_value,
                               u32 second_value)
{
    u16 const * table = gHarvestSpriteEffectAnimations;
    u16 resource_id = table[table_index];
    state->resource_sprite.SetAnimation(resource_id);
    state->resource_x = first_value;
    state->resource_y = second_value;
    state->duration = 0x3C;
}

extern "C" u32 GetEntityUiResourceTableIndex(HarvestSpriteActor const * state)
{
    return state->entry_index;
}

extern "C" HarvestSpriteController * GetEntityUiResourceSetup(HarvestSpriteActor const * state)
{
    return static_cast<HarvestSpriteController *>(state->unk_10.Get());
}

extern "C" void SetSelectedEntityUiResource(HarvestSpriteActor * state,
    u32 first_value, u32 second_value)
{
    SetEntityUiResource(state, state->entry_index, first_value, second_value);
}
