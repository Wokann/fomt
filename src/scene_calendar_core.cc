#include "obj_palette_collection.hh"
// The native core reads this actual saved-image layout and its existing API.
#include "game_state.hh"
#include "scene_calendar_core.hh"
#include "hardware_display_state.hh"
#include "hardware_dma.hh"
#include "compression.hh"
#include "gbaio.h"

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    "thumb_func_start __17CalendarSceneCoreP18GameStateSaveImage\n"
    "__17CalendarSceneCoreP18GameStateSaveImage:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x20\n"
    "adds r7, r0, #0\n"
    "adds r4, r1, #0\n"
    "add r1, sp, #0x14\n"
    "movs r0, #0x1e\n"
    "movs r2, #1\n"
    "movs r3, #0\n"
    "mov r8, r3\n"
    "movs r5, #0\n"
    "strh r0, [r1]\n"
    "strh r2, [r1, #2]\n"
    "adds r0, r7, #0\n"
    "bl __15HardwareContextRC29HardwareInputRepeatParameters\n"
    "ldr r0, .Lcalendar_0_0250\n"
    "str r0, [r7, #4]\n"
    "str r4, [r7, #8]\n"
    "str r5, [r7, #0xc]\n"
    "movs r0, #4\n"
    "bl __builtin_new\n"
    "adds r6, r0, #0\n"
    "add r0, sp, #0xc\n"
    "bl __17ObjTileCollection\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "bl __20ObjPaletteCollection\n"
    "ldr r0, [r7, #0xc]\n"
    "str r0, [sp]\n"
    "add r0, sp, #0xc\n"
    "str r0, [sp, #4]\n"
    "str r4, [sp, #8]\n"
    "adds r0, r6, #0\n"
    "movs r1, #0\n"
    "movs r2, #0x1f\n"
    "movs r3, #0xf\n"
    "bl __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection\n"
    "str r0, [r7, #0x10]\n"
    "adds r0, r4, #0\n"
    "movs r1, #2\n"
    "bl _._20ObjPaletteCollection\n"
    "add r0, sp, #0xc\n"
    "movs r1, #2\n"
    "bl _._17ObjTileCollection\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x14\n"
    "movs r1, #1\n"
    "bl __23HardwareMusicPlayerSlotUc\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x18\n"
    "movs r1, #0\n"
    "bl __23HardwareMusicPlayerSlotUc\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x1c\n"
    "movs r1, #2\n"
    "bl __23HardwareMusicPlayerSlotUc\n"
    "adds r4, r7, #0\n"
    "adds r4, #0x20\n"
    "ldr r1, .Lcalendar_0_0254\n"
    "adds r0, r4, #0\n"
    "bl __22IndexedResourceArchivePCUc\n"
    "adds r6, r7, #0\n"
    "adds r6, #0x50\n"
    "ldr r1, .Lcalendar_0_0258\n"
    "adds r0, r6, #0\n"
    "bl __22IndexedResourceArchivePCUc\n"
    "movs r1, #0x80\n"
    "adds r1, r1, r7\n"
    "mov sb, r1\n"
    "ldr r1, .Lcalendar_0_025c\n"
    "mov r0, sb\n"
    "bl __22IndexedResourceArchivePCUc\n"
    "adds r0, r7, #0\n"
    "adds r0, #0xb0\n"
    "adds r1, r4, #0\n"
    "movs r2, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r0, r7, #0\n"
    "adds r0, #0xc4\n"
    "strh r5, [r0]\n"
    "strh r5, [r0, #2]\n"
    "strh r5, [r0, #4]\n"
    "strh r5, [r0, #6]\n"
    "strh r5, [r0, #8]\n"
    "str r5, [r0, #0xc]\n"
    "mov r2, r8\n"
    "strb r2, [r0, #0x10]\n"
    "strb r2, [r0, #0x11]\n"
    "str r5, [r0, #0x14]\n"
    "strb r2, [r0, #0x18]\n"
    "adds r0, #0x1c\n"
    "adds r1, r6, #0\n"
    "movs r2, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "adds r0, r7, #0\n"
    "adds r0, #0xf4\n"
    "strh r5, [r0]\n"
    "strh r5, [r0, #2]\n"
    "strh r5, [r0, #4]\n"
    "strh r5, [r0, #6]\n"
    "strh r5, [r0, #8]\n"
    "str r5, [r0, #0xc]\n"
    "mov r3, r8\n"
    "strb r3, [r0, #0x10]\n"
    "strb r3, [r0, #0x11]\n"
    "str r5, [r0, #0x14]\n"
    "strb r3, [r0, #0x18]\n"
    "movs r1, #0x88\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "movs r2, #0x92\n"
    "lsls r2, r2, #1\n"
    "adds r0, r7, r2\n"
    "strh r5, [r0]\n"
    "strh r5, [r0, #2]\n"
    "strh r5, [r0, #4]\n"
    "strh r5, [r0, #6]\n"
    "strh r5, [r0, #8]\n"
    "str r5, [r0, #0xc]\n"
    "mov r3, r8\n"
    "strb r3, [r0, #0x10]\n"
    "strb r3, [r0, #0x11]\n"
    "str r5, [r0, #0x14]\n"
    "strb r3, [r0, #0x18]\n"
    "movs r0, #0xba\n"
    "lsls r0, r0, #1\n"
    "adds r4, r7, r0\n"
    "adds r0, r4, #0\n"
    "bl InitializeObjTilePoolOwner\n"
    "adds r0, r4, #0\n"
    "movs r1, #7\n"
    "bl AllocateObjTileHandle\n"
    "str r0, [r4, #4]\n"
    "movs r1, #0xbe\n"
    "lsls r1, r1, #1\n"
    "adds r4, r7, r1\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "adds r0, r4, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r4, #4]\n"
    "movs r2, #0xc2\n"
    "lsls r2, r2, #1\n"
    "adds r4, r7, r2\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "adds r0, r4, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r4, #4]\n"
    "movs r3, #0xc6\n"
    "lsls r3, r3, #1\n"
    "adds r4, r7, r3\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "adds r0, r4, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r4, #4]\n"
    "movs r0, #0xca\n"
    "lsls r0, r0, #1\n"
    "adds r4, r7, r0\n"
    "adds r0, r4, #0\n"
    "bl InitializeObjTilePoolOwner\n"
    "adds r0, r4, #0\n"
    "movs r1, #6\n"
    "bl AllocateObjTileHandle\n"
    "str r0, [r4, #4]\n"
    "movs r1, #0xce\n"
    "lsls r1, r1, #1\n"
    "adds r4, r7, r1\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "adds r0, r4, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r4, #4]\n"
    "movs r2, #0xd2\n"
    "lsls r2, r2, #1\n"
    "adds r4, r7, r2\n"
    "adds r0, r4, #0\n"
    "bl InitializeObjTilePoolOwner\n"
    "adds r0, r4, #0\n"
    "movs r1, #4\n"
    "bl AllocateObjTileHandle\n"
    "str r0, [r4, #4]\n"
    "movs r3, #0xd6\n"
    "lsls r3, r3, #1\n"
    "adds r4, r7, r3\n"
    "adds r0, r4, #0\n"
    "bl ConstructObjPalettePoolOwner\n"
    "adds r0, r4, #0\n"
    "bl AllocateObjPaletteHandle\n"
    "str r0, [r4, #4]\n"
    "movs r0, #0xef\n"
    "lsls r0, r0, #1\n"
    "adds r3, r7, r0\n"
    "ldrb r1, [r3]\n"
    "movs r6, #4\n"
    "rsbs r6, r6, #0\n"
    "adds r0, r6, #0\n"
    "ands r0, r1\n"
    "movs r1, #0x7d\n"
    "rsbs r1, r1, #0\n"
    "ands r0, r1\n"
    "strb r0, [r3]\n"
    "movs r1, #0x87\n"
    "lsls r1, r1, #2\n"
    "adds r0, r7, r1\n"
    "ldr r1, .Lcalendar_0_0260\n"
    "str r1, [r0]\n"
    "mov r2, r8\n"
    "strb r2, [r0, #4]\n"
    "strb r2, [r0, #5]\n"
    "str r5, [r0, #8]\n"
    "ldr r0, [r7, #8]\n"
    "ldrb r0, [r0, #0x11]\n"
    "strb r0, [r3]\n"
    "ldr r0, [r7, #8]\n"
    "ldrb r0, [r0, #0x10]\n"
    "lsls r1, r0, #0x1d\n"
    "lsrs r0, r0, #3\n"
    "lsls r2, r0, #3\n"
    "subs r2, r2, r0\n"
    "lsrs r1, r1, #0x1d\n"
    "adds r1, r1, r2\n"
    "subs r1, #1\n"
    "movs r2, #0xf0\n"
    "lsls r2, r2, #1\n"
    "adds r0, r7, r2\n"
    "strh r1, [r0]\n"
    "ldr r0, [r7, #8]\n"
    "ldrb r0, [r0, #0x12]\n"
    "lsls r0, r0, #0x1b\n"
    "lsrs r0, r0, #0x1b\n"
    "cmp r0, #5\n"
    "bhi .Lcalendar_0_029c\n"
    "adds r4, r3, #0\n"
    "ldrb r3, [r4]\n"
    "lsls r0, r3, #0x19\n"
    "lsrs r2, r0, #0x1b\n"
    "cmp r2, #0\n"
    "bne .Lcalendar_0_0264\n"
    "lsls r0, r3, #0x1e\n"
    "lsrs r0, r0, #0x1e\n"
    "subs r0, #1\n"
    "movs r1, #3\n"
    "ands r0, r1\n"
    "adds r1, r6, #0\n"
    "ands r1, r3\n"
    "orrs r1, r0\n"
    "strb r1, [r4]\n"
    "movs r2, #0x1d\n"
    "b .Lcalendar_0_0266\n"
    ".align 2, 0\n"
    ".Lcalendar_0_0250: .word __vt_17CalendarSceneCore\n"
    ".Lcalendar_0_0254: .word gCalendarUiIndexedResourceArchive\n"
    ".Lcalendar_0_0258: .word gCalendarMarkerIndexedResourceArchive\n"
    ".Lcalendar_0_025c: .word gUiHandCursorArchive\n"
    ".Lcalendar_0_0260: .word __vt_21CalendarTextVariables\n"
    ".Lcalendar_0_0264:\n"
    "subs r2, #1\n"
    ".Lcalendar_0_0266:\n"
    "movs r0, #0x1f\n"
    "ands r2, r0\n"
    "lsls r2, r2, #2\n"
    "ldrb r1, [r4]\n"
    "movs r0, #0x7d\n"
    "rsbs r0, r0, #0\n"
    "ands r0, r1\n"
    "orrs r0, r2\n"
    "strb r0, [r4]\n"
    "movs r3, #0xef\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldrb r1, [r0]\n"
    "lsls r0, r1, #0x1e\n"
    "lsrs r0, r0, #0x1e\n"
    "cmp r0, #3\n"
    "bne .Lcalendar_0_029c\n"
    "lsls r0, r1, #0x19\n"
    "lsrs r0, r0, #0x1b\n"
    "cmp r0, #0x1d\n"
    "bne .Lcalendar_0_029c\n"
    "movs r0, #0xf0\n"
    "lsls r0, r0, #1\n"
    "adds r1, r7, r0\n"
    "ldrh r0, [r1]\n"
    "subs r0, #1\n"
    "strh r0, [r1]\n"
    ".Lcalendar_0_029c:\n"
    "movs r1, #0xef\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #0x1e\n"
    "lsrs r0, r0, #0x1e\n"
    "cmp r0, #1\n"
    "beq .Lcalendar_0_02d0\n"
    "cmp r0, #1\n"
    "bgt .Lcalendar_0_02b6\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_0_02c0\n"
    "b .Lcalendar_0_02d8\n"
    ".Lcalendar_0_02b6:\n"
    "cmp r0, #2\n"
    "beq .Lcalendar_0_02c8\n"
    "cmp r0, #3\n"
    "beq .Lcalendar_0_02d0\n"
    "b .Lcalendar_0_02d8\n"
    ".Lcalendar_0_02c0:\n"
    "movs r2, #0xf1\n"
    "lsls r2, r2, #1\n"
    "adds r1, r7, r2\n"
    "b .Lcalendar_0_02d6\n"
    ".Lcalendar_0_02c8:\n"
    "movs r2, #0xf1\n"
    "lsls r2, r2, #1\n"
    "adds r1, r7, r2\n"
    "b .Lcalendar_0_02d6\n"
    ".Lcalendar_0_02d0:\n"
    "movs r3, #0xf1\n"
    "lsls r3, r3, #1\n"
    "adds r1, r7, r3\n"
    ".Lcalendar_0_02d6:\n"
    "strh r0, [r1]\n"
    ".Lcalendar_0_02d8:\n"
    "ldr r0, [r7, #8]\n"
    "ldr r1, .Lcalendar_0_0308\n"
    "adds r0, r0, r1\n"
    "bl GetPartnerCharacterId__C13NpcCollection\n"
    "cmp r0, #0\n"
    "bne .Lcalendar_0_0310\n"
    "movs r2, #0xf3\n"
    "lsls r2, r2, #1\n"
    "adds r1, r7, r2\n"
    "ldr r0, .Lcalendar_0_030c\n"
    "strh r0, [r1]\n"
    "movs r3, #0xf4\n"
    "lsls r3, r3, #1\n"
    "adds r1, r7, r3\n"
    "movs r0, #1\n"
    "rsbs r0, r0, #0\n"
    "strh r0, [r1]\n"
    "movs r0, #0xf5\n"
    "lsls r0, r0, #1\n"
    "adds r1, r7, r0\n"
    "movs r0, #1\n"
    "rsbs r0, r0, #0\n"
    "b .Lcalendar_0_0390\n"
    ".align 2, 0\n"
    ".Lcalendar_0_0308: .word 0x1cd4\n"
    ".Lcalendar_0_030c: .word 0xffff\n"
    ".Lcalendar_0_0310:\n"
    "ldr r0, [r7, #8]\n"
    "ldr r1, .Lcalendar_0_035c\n"
    "adds r0, r0, r1\n"
    "bl GetWeddingDate__C13NpcCollection\n"
    "adds r4, r0, #0\n"
    "movs r3, #0xc8\n"
    "str r3, [sp, #0x18]\n"
    "ldrb r0, [r4]\n"
    "lsrs r2, r0, #3\n"
    "lsls r1, r2, #3\n"
    "subs r1, r1, r2\n"
    "lsls r0, r0, #0x1d\n"
    "lsrs r0, r0, #0x1d\n"
    "adds r1, r1, r0\n"
    "str r1, [sp, #0x1c]\n"
    "add r2, sp, #0x1c\n"
    "add r0, sp, #0x18\n"
    "cmp r3, r1\n"
    "bls .Lcalendar_0_033a\n"
    "adds r0, r2, #0\n"
    ".Lcalendar_0_033a:\n"
    "ldr r0, [r0]\n"
    "subs r0, #1\n"
    "movs r2, #0xf3\n"
    "lsls r2, r2, #1\n"
    "adds r1, r7, r2\n"
    "strh r0, [r1]\n"
    "ldrb r0, [r4, #1]\n"
    "lsls r0, r0, #0x1e\n"
    "lsrs r1, r0, #0x1e\n"
    "cmp r1, #1\n"
    "beq .Lcalendar_0_037a\n"
    "cmp r1, #1\n"
    "bgt .Lcalendar_0_0360\n"
    "cmp r1, #0\n"
    "beq .Lcalendar_0_036a\n"
    "b .Lcalendar_0_0382\n"
    ".align 2, 0\n"
    ".Lcalendar_0_035c: .word 0x1cd4\n"
    ".Lcalendar_0_0360:\n"
    "cmp r1, #2\n"
    "beq .Lcalendar_0_0372\n"
    "cmp r1, #3\n"
    "beq .Lcalendar_0_037a\n"
    "b .Lcalendar_0_0382\n"
    ".Lcalendar_0_036a:\n"
    "movs r3, #0xf4\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "b .Lcalendar_0_0380\n"
    ".Lcalendar_0_0372:\n"
    "movs r3, #0xf4\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "b .Lcalendar_0_0380\n"
    ".Lcalendar_0_037a:\n"
    "movs r2, #0xf4\n"
    "lsls r2, r2, #1\n"
    "adds r0, r7, r2\n"
    ".Lcalendar_0_0380:\n"
    "strh r1, [r0]\n"
    ".Lcalendar_0_0382:\n"
    "ldrb r0, [r4, #1]\n"
    "lsls r0, r0, #0x19\n"
    "lsrs r0, r0, #0x1b\n"
    "adds r0, #1\n"
    "movs r3, #0xf5\n"
    "lsls r3, r3, #1\n"
    "adds r1, r7, r3\n"
    ".Lcalendar_0_0390:\n"
    "strh r0, [r1]\n"
    "adds r0, r7, #0\n"
    "add sp, #0x20\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    "\n"
    "thumb_func_start Run__17CalendarSceneCore\n"
    "Run__17CalendarSceneCore:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x18\n"
    "mov sl, r0\n"
    "adds r7, r1, #0\n"
    "adds r0, r7, #0\n"
    "bl EnableHardwareForcedBlank\n"
    "adds r0, r7, #0\n"
    "bl LoadGraphics__17CalendarSceneCore\n"
    "adds r0, r7, #0\n"
    "bl BuildMonthGrid__17CalendarSceneCore\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "mov r1, sp\n"
    "movs r2, #0x3f\n"
    "strh r2, [r1]\n"
    "adds r0, #0x50\n"
    "strh r2, [r0]\n"
    "movs r0, #0x10\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "adds r1, r0, #0\n"
    "movs r6, #0\n"
    "str r6, [r4]\n"
    "str r6, [r4, #4]\n"
    "ldr r0, .Lcalendar_1_00b8\n"
    "str r0, [r4, #8]\n"
    "adds r5, r4, #0\n"
    "adds r5, #0xc\n"
    "adds r0, r5, #0\n"
    "bl __23HardwareBlendControllerP20HardwareDisplayState\n"
    "str r4, [sp, #4]\n"
    "ldr r1, .Lcalendar_1_00bc\n"
    "adds r0, r5, #0\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl BeginHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [sp, #4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    "ldr r0, .Lcalendar_1_00c0\n"
    "adds r1, r7, r0\n"
    "movs r0, #2\n"
    "strb r0, [r1]\n"
    "movs r1, #0x85\n"
    "lsls r1, r1, #2\n"
    "adds r0, r7, r1\n"
    "strh r6, [r0]\n"
    "mov r8, r6\n"
    "add r2, sp, #8\n"
    "mov sb, r2\n"
    "mov r3, sp\n"
    "adds r3, #0xc\n"
    "str r3, [sp, #0x14]\n"
    ".Lcalendar_1_0090:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareInput\n"
    "movs r6, #0x85\n"
    "lsls r6, r6, #2\n"
    "adds r0, r7, r6\n"
    "movs r1, #0\n"
    "ldrsh r0, [r0, r1]\n"
    "cmp r0, #4\n"
    "bls .Lcalendar_1_00ac\n"
    "b .Lcalendar_1_0334\n"
    ".Lcalendar_1_00ac:\n"
    "lsls r0, r0, #2\n"
    "ldr r1, .Lcalendar_1_00c4\n"
    "adds r0, r0, r1\n"
    "ldr r0, [r0]\n"
    "mov pc, r0\n"
    ".align 2, 0\n"
    ".Lcalendar_1_00b8: .word __vt_19HardwareBlendObject\n"
    ".Lcalendar_1_00bc: .word 0x889\n"
    ".Lcalendar_1_00c0: .word 0x216\n"
    ".Lcalendar_1_00c4: .word .Lcalendar_1_00c8\n"
    ".Lcalendar_1_00c8: .word .Lcalendar_1_00dc\n"
    ".word .Lcalendar_1_0120\n"
    ".word .Lcalendar_1_02d4\n"
    ".word .Lcalendar_1_02f4\n"
    ".word .Lcalendar_1_0324\n"
    ".Lcalendar_1_00dc:\n"
    "ldr r0, [sp, #4]\n"
    "ldr r1, [r0]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "bge .Lcalendar_1_00ea\n"
    "b .Lcalendar_1_0334\n"
    ".Lcalendar_1_00ea:\n"
    "movs r2, #0x85\n"
    "lsls r2, r2, #2\n"
    "adds r1, r7, r2\n"
    "b .Lcalendar_1_02e8\n"
    ".Lcalendar_1_00f2:\n"
    "ldr r3, .Lcalendar_1_011c\n"
    "adds r0, r1, r3\n"
    "ldrb r1, [r0]\n"
    "movs r6, #0x88\n"
    "lsls r6, r6, #2\n"
    "adds r0, r7, r6\n"
    "strb r1, [r0]\n"
    "movs r1, #0xf1\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldrh r1, [r0]\n"
    "adds r3, #0x34\n"
    "adds r0, r7, r3\n"
    "strb r1, [r0]\n"
    "movs r1, #0\n"
    "ldrsb r1, [r2, r1]\n"
    "subs r6, #8\n"
    "adds r0, r7, r6\n"
    "strh r1, [r0]\n"
    "b .Lcalendar_1_0282\n"
    ".align 2, 0\n"
    ".Lcalendar_1_011c: .word 0x1ed\n"
    ".Lcalendar_1_0120:\n"
    "movs r5, #0\n"
    "movs r4, #0xff\n"
    ".Lcalendar_1_0124:\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareRepeatedKeys\n"
    "movs r1, #0x10\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_0150\n"
    "movs r0, #0xf2\n"
    "lsls r0, r0, #1\n"
    "adds r1, r7, r0\n"
    "ldrb r0, [r1]\n"
    "cmp r0, #5\n"
    "bhi .Lcalendar_1_0148\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "adds r1, r4, #0\n"
    "ands r1, r0\n"
    "b .Lcalendar_1_014a\n"
    ".Lcalendar_1_0148:\n"
    "movs r1, #0\n"
    ".Lcalendar_1_014a:\n"
    "movs r2, #0xf2\n"
    "lsls r2, r2, #1\n"
    "b .Lcalendar_1_01a8\n"
    ".Lcalendar_1_0150:\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareRepeatedKeys\n"
    "movs r1, #0x20\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_017e\n"
    "movs r3, #0xf2\n"
    "lsls r3, r3, #1\n"
    "adds r1, r7, r3\n"
    "ldrb r0, [r1]\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_0174\n"
    "subs r0, #1\n"
    "strb r0, [r1]\n"
    "adds r1, r4, #0\n"
    "ands r1, r0\n"
    "b .Lcalendar_1_0176\n"
    ".Lcalendar_1_0174:\n"
    "movs r1, #6\n"
    ".Lcalendar_1_0176:\n"
    "movs r6, #0xf2\n"
    "lsls r6, r6, #1\n"
    "adds r0, r7, r6\n"
    "b .Lcalendar_1_01aa\n"
    ".Lcalendar_1_017e:\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareRepeatedKeys\n"
    "movs r1, #0x80\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_01bc\n"
    "ldr r0, .Lcalendar_1_01a0\n"
    "adds r1, r7, r0\n"
    "ldrb r0, [r1]\n"
    "cmp r0, #4\n"
    "bhi .Lcalendar_1_01a4\n"
    "adds r0, #1\n"
    "strb r0, [r1]\n"
    "adds r1, r4, #0\n"
    "ands r1, r0\n"
    "b .Lcalendar_1_01a6\n"
    ".align 2, 0\n"
    ".Lcalendar_1_01a0: .word 0x1e5\n"
    ".Lcalendar_1_01a4:\n"
    "movs r1, #0\n"
    ".Lcalendar_1_01a6:\n"
    "ldr r2, .Lcalendar_1_01b8\n"
    ".Lcalendar_1_01a8:\n"
    "adds r0, r7, r2\n"
    ".Lcalendar_1_01aa:\n"
    "strb r1, [r0]\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x1c\n"
    "movs r1, #0xcb\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    "b .Lcalendar_1_01f6\n"
    ".align 2, 0\n"
    ".Lcalendar_1_01b8: .word 0x1e5\n"
    ".Lcalendar_1_01bc:\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareRepeatedKeys\n"
    "movs r1, #0x40\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_01f6\n"
    "ldr r3, .Lcalendar_1_01e0\n"
    "adds r1, r7, r3\n"
    "ldrb r0, [r1]\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_01e4\n"
    "subs r0, #1\n"
    "strb r0, [r1]\n"
    "adds r1, r4, #0\n"
    "ands r1, r0\n"
    "b .Lcalendar_1_01e6\n"
    ".align 2, 0\n"
    ".Lcalendar_1_01e0: .word 0x1e5\n"
    ".Lcalendar_1_01e4:\n"
    "movs r1, #5\n"
    ".Lcalendar_1_01e6:\n"
    "ldr r6, .Lcalendar_1_0298\n"
    "adds r0, r7, r6\n"
    "strb r1, [r0]\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x1c\n"
    "movs r1, #0xcb\n"
    "bl Start__23HardwareMusicPlayerSlotUs\n"
    ".Lcalendar_1_01f6:\n"
    "movs r0, #0xf2\n"
    "lsls r0, r0, #1\n"
    "adds r2, r7, r0\n"
    "ldr r1, .Lcalendar_1_0298\n"
    "adds r0, r7, r1\n"
    "ldrb r1, [r0]\n"
    "lsls r0, r1, #3\n"
    "subs r0, r0, r1\n"
    "ldrb r2, [r2]\n"
    "adds r0, r0, r2\n"
    "movs r2, #0xda\n"
    "lsls r2, r2, #1\n"
    "adds r1, r7, r2\n"
    "adds r1, r1, r0\n"
    "ldrb r0, [r1]\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_021a\n"
    "movs r5, #1\n"
    ".Lcalendar_1_021a:\n"
    "cmp r5, #0\n"
    "bne .Lcalendar_1_0220\n"
    "b .Lcalendar_1_0124\n"
    ".Lcalendar_1_0220:\n"
    "adds r0, r7, #0\n"
    "bl GetHardwarePressedKeys\n"
    "movs r1, #1\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_02a4\n"
    "movs r3, #0x86\n"
    "lsls r3, r3, #2\n"
    "adds r1, r7, r3\n"
    "movs r0, #0x63\n"
    "strh r0, [r1]\n"
    "movs r3, #1\n"
    "movs r6, #1\n"
    "rsbs r6, r6, #0\n"
    "mov ip, r6\n"
    "movs r0, #0xf2\n"
    "lsls r0, r0, #1\n"
    "adds r5, r7, r0\n"
    "adds r1, r7, #4\n"
    "ldr r2, .Lcalendar_1_0298\n"
    "adds r4, r7, r2\n"
    ".Lcalendar_1_024c:\n"
    "movs r6, #0xf6\n"
    "lsls r6, r6, #1\n"
    "adds r2, r1, r6\n"
    "movs r0, #0\n"
    "ldrsb r0, [r2, r0]\n"
    "cmp r0, ip\n"
    "beq .Lcalendar_1_027a\n"
    "adds r6, #2\n"
    "adds r0, r1, r6\n"
    "ldrb r0, [r0]\n"
    "lsrs r0, r0, #4\n"
    "ldrb r6, [r5]\n"
    "cmp r0, r6\n"
    "bne .Lcalendar_1_027a\n"
    "ldr r6, .Lcalendar_1_029c\n"
    "adds r0, r1, r6\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #0x1c\n"
    "lsrs r0, r0, #0x1c\n"
    "ldrb r6, [r4]\n"
    "cmp r0, r6\n"
    "bne .Lcalendar_1_027a\n"
    "b .Lcalendar_1_00f2\n"
    ".Lcalendar_1_027a:\n"
    "adds r1, #4\n"
    "adds r3, #1\n"
    "cmp r3, #9\n"
    "ble .Lcalendar_1_024c\n"
    ".Lcalendar_1_0282:\n"
    "ldr r0, .Lcalendar_1_02a0\n"
    "adds r1, r7, r0\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    "movs r2, #0x85\n"
    "lsls r2, r2, #2\n"
    "adds r1, r7, r2\n"
    "movs r0, #2\n"
    "strh r0, [r1]\n"
    "b .Lcalendar_1_0334\n"
    ".align 2, 0\n"
    ".Lcalendar_1_0298: .word 0x1e5\n"
    ".Lcalendar_1_029c: .word 0x1ef\n"
    ".Lcalendar_1_02a0: .word 0x216\n"
    ".Lcalendar_1_02a4:\n"
    "movs r4, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwarePressedKeys\n"
    "movs r1, #2\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "bne .Lcalendar_1_02c2\n"
    "adds r0, r7, #0\n"
    "bl GetHardwarePressedKeys\n"
    "movs r1, #8\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "beq .Lcalendar_1_02c4\n"
    ".Lcalendar_1_02c2:\n"
    "movs r4, #1\n"
    ".Lcalendar_1_02c4:\n"
    "cmp r4, #0\n"
    "beq .Lcalendar_1_0334\n"
    "movs r3, #0x85\n"
    "lsls r3, r3, #2\n"
    "adds r1, r7, r3\n"
    "movs r0, #3\n"
    "strh r0, [r1]\n"
    "b .Lcalendar_1_0334\n"
    ".Lcalendar_1_02d4:\n"
    "ldr r6, .Lcalendar_1_02f0\n"
    "adds r0, r7, r6\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #0x18\n"
    "asrs r0, r0, #0x18\n"
    "cmp r0, #2\n"
    "bne .Lcalendar_1_0334\n"
    "movs r0, #0x85\n"
    "lsls r0, r0, #2\n"
    "adds r1, r7, r0\n"
    ".Lcalendar_1_02e8:\n"
    "movs r0, #1\n"
    "strh r0, [r1]\n"
    "b .Lcalendar_1_0334\n"
    ".align 2, 0\n"
    ".Lcalendar_1_02f0: .word 0x216\n"
    ".Lcalendar_1_02f4:\n"
    "ldr r0, [sp, #4]\n"
    "ldr r1, .Lcalendar_1_0320\n"
    "adds r0, #0xc\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl EndHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [sp, #4]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    "movs r2, #0x85\n"
    "lsls r2, r2, #2\n"
    "adds r1, r7, r2\n"
    "movs r0, #4\n"
    "strh r0, [r1]\n"
    "b .Lcalendar_1_0334\n"
    ".align 2, 0\n"
    ".Lcalendar_1_0320: .word 0x889\n"
    ".Lcalendar_1_0324:\n"
    "ldr r0, [sp, #4]\n"
    "ldr r1, [r0]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "blt .Lcalendar_1_0334\n"
    "movs r3, #1\n"
    "mov r8, r3\n"
    ".Lcalendar_1_0334:\n"
    "adds r0, r7, #0\n"
    "bl UpdateDialogue__17CalendarSceneCore\n"
    "adds r0, r7, #0\n"
    "bl Draw__17CalendarSceneCore\n"
    "mov r6, r8\n"
    "cmp r6, #0\n"
    "bne .Lcalendar_1_0348\n"
    "b .Lcalendar_1_0090\n"
    ".Lcalendar_1_0348:\n"
    "movs r0, #0\n"
    "str r0, [sp, #8]\n"
    "mov r1, sb\n"
    "str r1, [sp, #0xc]\n"
    "ldr r2, [sp, #0x14]\n"
    "str r0, [r2, #4]\n"
    "str r0, [r1]\n"
    "mov r3, sl\n"
    "str r0, [r3]\n"
    "ldr r1, [sp, #8]\n"
    "cmp r1, #0\n"
    "beq .Lcalendar_1_036c\n"
    "ldr r0, [r1]\n"
    "ldr r2, [r0, #8]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lcalendar_1_036c:\n"
    "ldr r1, [sp, #4]\n"
    "cmp r1, #0\n"
    "beq .Lcalendar_1_037e\n"
    "ldr r0, [r1, #8]\n"
    "ldr r2, [r0, #0xc]\n"
    "adds r0, r1, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    ".Lcalendar_1_037e:\n"
    "mov r0, sl\n"
    "add sp, #0x18\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    "\n"
);

void CalendarSceneCore::UpdateDialogue()
{
    UiStateOwner * window = ui.Get();
    HardwareCoreState * hardware = GetHardwareCoreState(reinterpret_cast<void * const *>(this));
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(this));
    HardwareDisplayState * display = GetHardwareDisplayState(reinterpret_cast<void * const *>(this));
    HardwareLinkedList * commands = GetHardwareCommandList(reinterpret_cast<void * const *>(this));
    HardwareInterruptList * interrupts = GetHardwareInterruptList(reinterpret_cast<void * const *>(this));
    HardwareMusicPlayerSlot * music = music_players;
    switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music))
    {
    case 0:
        if (dialogue_phase == 0)
        {
            OpenUiWindowImmediately(ui.Get());
            dialogue_phase = 3;
        }
        else
            dialogue_phase = 2;
        break;
    case 1:
    case 2:
        break;
    case 3:
        if (dialogue_phase == 5)
        {
            CloseUiWindowImmediately(reinterpret_cast<void * const *>(ui.Get()));
            dialogue_phase = 1;
        }
        else if (dialogue_phase == 3)
        {
            dialogue_phase = 5;
            switch (selected_event)
            {
            case 0:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_NewYearFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 1:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_SpringThanksgiving), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 2:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_SpringHorseRace), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 3:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_CookingFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 4:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_BeachDay), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 5:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_ChickenFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 6:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_CowFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 7:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_FireworksFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 8:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_MusicFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 9:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_HarvestFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 10:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_FullMoonFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 11:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_FallHorseRace), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 12:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_SheepFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 13:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_PumpkinFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 14:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_WinterThanksgiving), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 15:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_StarryNightFestival), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 16:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_YearEndGathering), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 17:
                {
                    NpcCollection const & npcs = image->npcs;
                    text_variables.partner_name = npcs.GetCharacterName(npcs.GetPartnerCharacterId());
                }
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_Marriage), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            case 18:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_WeddingAnniversary), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            default:
                SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(ui.Get()),
                    reinterpret_cast<u32>(gText_Calendar_Festival_NoPlans), 0,
                    reinterpret_cast<u32>(&text_variables));
                break;
            }
        }
        break;
    case 4:
    case 5:
    case 6:
        break;
    }
}

extern u8 const gUiSceneBackgroundLayer0Tilemap[];
extern u8 const gUiSceneBackgroundLayer1Tilemap[];
extern u8 const gUiSceneBackgroundLayer2Tilemap[];
extern u8 const gUiSceneBackgroundTiles[];
extern u8 const gCalendarBackgroundPalette[];

void CalendarSceneCore::LoadGraphics()
{
    void * const * context = reinterpret_cast<void * const *>(this);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->background_scroll[1][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->background_scroll[1][1], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->background_scroll[2][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->background_scroll[2][1], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->background_scroll[3][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->background_scroll[3][1], 0);
    FillHardwareDma3(0, reinterpret_cast<void *>(BG_CHAR_ADDR(1) + BG_CHAR_SIZE - TILE_SIZE_4BPP), TILE_SIZE_4BPP);
    u16 * const layer_0_tilemap = reinterpret_cast<u16 *>(BG_SCREEN_ADDR(28));
    FillHardwareDma3(~0u, layer_0_tilemap, BG_SCREEN_SIZE);
    u16 * const layer_1_tilemap = reinterpret_cast<u16 *>(BG_SCREEN_ADDR(29));
    FillHardwareDma3(~0u, layer_1_tilemap, BG_SCREEN_SIZE);
    u16 * const layer_2_tilemap = reinterpret_cast<u16 *>(BG_SCREEN_ADDR(30));
    FillHardwareDma3(~0u, layer_2_tilemap, BG_SCREEN_SIZE);
    Unpack(gUiSceneBackgroundLayer0Tilemap, layer_0_tilemap);
    Unpack(gUiSceneBackgroundLayer1Tilemap, layer_1_tilemap);
    Unpack(gUiSceneBackgroundLayer2Tilemap, layer_2_tilemap);
    Unpack(gUiSceneBackgroundTiles, reinterpret_cast<void *>(BG_VRAM));
    CopyHardwareDma3(gCalendarBackgroundPalette, reinterpret_cast<void *>(BG_PLTT), BG_PLTT_SIZE);
    GetHardwareDisplayState(context)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(context)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(28));
    GetHardwareDisplayState(context)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));
    GetHardwareDisplayState(context)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));

    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    group = cursor_archive.GetGroupData(0);
    CopyHardwareDma3(group.palettes.GetData(),
        reinterpret_cast<void *>(OBJ_PLTT + cursor_palette.GetIndex() * 32), group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        reinterpret_cast<void *>(OBJ_VRAM0 + cursor_tiles.GetTileIndex() * TILE_SIZE_4BPP), group.tiles.GetByteCount());

    ResolveIndexedResourceHandle(&glyph_sprite.resource, 0);
    group = glyph_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        reinterpret_cast<void *>(OBJ_PLTT + weekday_palette.GetIndex() * 32), group.palettes.GetByteCount());
    ResolveIndexedResourceHandle(&glyph_sprite.resource, 15);
    group = glyph_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        reinterpret_cast<void *>(OBJ_PLTT + sunday_palette.GetIndex() * 32), group.palettes.GetByteCount());
    ResolveIndexedResourceHandle(&glyph_sprite.resource, 21);
    group = glyph_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        reinterpret_cast<void *>(OBJ_PLTT + saturday_palette.GetIndex() * 32), group.palettes.GetByteCount());

    i32 tile_offset = 0;
    for (i32 index = 0; index < 22; ++index) {
        ResolveIndexedResourceHandle(&glyph_sprite.resource, index);
        group = glyph_sprite.resource.GetGroupData();
        glyph_tile_offsets[index] = tile_offset;
        CopyHardwareDma3(group.tiles.GetData(),
            reinterpret_cast<void *>(OBJ_VRAM0 + (glyph_tiles.GetTileIndex() + tile_offset) * TILE_SIZE_4BPP),
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() >> 5;
    }
    ResolveIndexedResourceHandle(&marker_sprite.resource, 0);
    group = marker_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        reinterpret_cast<void *>(OBJ_PLTT + marker_palette.GetIndex() * 32), group.palettes.GetByteCount());
    tile_offset = 0;
    for (i32 index = 0; index < 4; ++index) {
        ResolveIndexedResourceHandle(&marker_sprite.resource, index);
        group = marker_sprite.resource.GetGroupData();
        marker_tile_offsets[index] = tile_offset;
        CopyHardwareDma3(group.tiles.GetData(),
            reinterpret_cast<void *>(OBJ_VRAM0 + (marker_tiles.GetTileIndex() + tile_offset) * TILE_SIZE_4BPP),
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() >> 5;
    }
}


asm_unified(
    "thumb_func_start BuildMonthGrid__17CalendarSceneCore\n"
    "BuildMonthGrid__17CalendarSceneCore:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x30\n"
    "mov r8, r0\n"
    "movs r1, #0\n"
    "movs r3, #0\n"
    "movs r4, #0xda\n"
    "lsls r4, r4, #1\n"
    "add r4, r8\n"
    ".Lcalendar_4_0018:\n"
    "lsls r0, r1, #3\n"
    "adds r2, r1, #1\n"
    "subs r0, r0, r1\n"
    "movs r1, #6\n"
    "adds r0, r0, r4\n"
    "adds r0, #6\n"
    ".Lcalendar_4_0024:\n"
    "strb r3, [r0]\n"
    "subs r0, #1\n"
    "subs r1, #1\n"
    "cmp r1, #0\n"
    "bge .Lcalendar_4_0024\n"
    "adds r1, r2, #0\n"
    "cmp r1, #5\n"
    "ble .Lcalendar_4_0018\n"
    "movs r3, #0xff\n"
    "movs r1, #0xf6\n"
    "lsls r1, r1, #1\n"
    "add r1, r8\n"
    "movs r2, #9\n"
    ".Lcalendar_4_003e:\n"
    "ldrb r0, [r1]\n"
    "orrs r0, r3\n"
    "strb r0, [r1]\n"
    "adds r1, #4\n"
    "subs r2, #1\n"
    "cmp r2, #0\n"
    "bge .Lcalendar_4_003e\n"
    "movs r0, #0xf0\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "movs r2, #0\n"
    "ldrsh r1, [r0, r2]\n"
    "lsls r1, r1, #2\n"
    "movs r4, #0xf1\n"
    "lsls r4, r4, #1\n"
    "mov r3, r8\n"
    "adds r5, r3, r4\n"
    "movs r7, #0\n"
    "ldrsh r0, [r5, r7]\n"
    "adds r1, r1, r0\n"
    "lsls r0, r1, #1\n"
    "movs r1, #7\n"
    "bl __modsi3\n"
    "mov sb, r0\n"
    "movs r0, #0\n"
    "str r0, [sp]\n"
    "movs r1, #1\n"
    "str r1, [sp, #4]\n"
    "movs r2, #1\n"
    "str r2, [sp, #8]\n"
    "movs r3, #0xef\n"
    "lsls r3, r3, #1\n"
    "add r3, r8\n"
    "str r3, [sp, #0xc]\n"
    "movs r7, #4\n"
    "add r7, r8\n"
    "mov sl, r7\n"
    "movs r6, #0xf9\n"
    "lsls r6, r6, #1\n"
    "add r6, r8\n"
    "str r5, [sp, #0x18]\n"
    "str r0, [sp, #0x24]\n"
    ".Lcalendar_4_0094:\n"
    "ldr r1, [sp, #0x24]\n"
    "add r1, sb\n"
    "movs r0, #0xda\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "adds r0, r0, r1\n"
    "mov r1, sp\n"
    "ldrb r1, [r1, #8]\n"
    "strb r1, [r0]\n"
    "ldr r2, [sp, #0xc]\n"
    "ldrb r0, [r2]\n"
    "lsls r0, r0, #0x19\n"
    "lsrs r0, r0, #0x1b\n"
    "adds r0, #1\n"
    "ldr r3, [sp, #8]\n"
    "cmp r0, r3\n"
    "bne .Lcalendar_4_00ca\n"
    "movs r0, #0xf2\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "mov r4, sb\n"
    "strb r4, [r0]\n"
    "ldr r0, .Lcalendar_4_01c8\n"
    "add r0, r8\n"
    "mov r7, sp\n"
    "ldrb r7, [r7]\n"
    "strb r7, [r0]\n"
    ".Lcalendar_4_00ca:\n"
    "movs r5, #0\n"
    "mov r0, sb\n"
    "adds r0, #1\n"
    "str r0, [sp, #0x20]\n"
    "ldr r1, [sp, #8]\n"
    "adds r1, #1\n"
    "str r1, [sp, #0x1c]\n"
    "movs r2, #0xf1\n"
    "lsls r2, r2, #1\n"
    "add r2, r8\n"
    "str r2, [sp, #0x10]\n"
    "movs r0, #0xf\n"
    "ldr r3, [sp]\n"
    "adds r4, r3, #0\n"
    "ands r4, r0\n"
    "str r4, [sp, #0x2c]\n"
    "ldr r4, .Lcalendar_4_01cc\n"
    "ldr r7, [sp, #4]\n"
    "lsls r0, r7, #2\n"
    "add r0, r8\n"
    "mov ip, r0\n"
    "mov r0, sb\n"
    "lsls r0, r0, #4\n"
    "str r0, [sp, #0x14]\n"
    "movs r2, #0xf7\n"
    "lsls r2, r2, #1\n"
    "add r2, ip\n"
    ".Lcalendar_4_0100:\n"
    "lsls r1, r5, #1\n"
    "str r1, [sp, #0x28]\n"
    "ldrb r1, [r4]\n"
    "ldr r3, [sp, #0x10]\n"
    "movs r7, #0\n"
    "ldrsh r0, [r3, r7]\n"
    "cmp r1, r0\n"
    "bne .Lcalendar_4_0166\n"
    "ldr r0, .Lcalendar_4_01cc\n"
    "adds r0, #1\n"
    "ldr r1, [sp, #0x28]\n"
    "adds r0, r1, r0\n"
    "ldrb r0, [r0]\n"
    "ldr r3, [sp, #8]\n"
    "cmp r0, r3\n"
    "bne .Lcalendar_4_0166\n"
    "movs r0, #0xf6\n"
    "lsls r0, r0, #1\n"
    "add r0, ip\n"
    "strb r5, [r0]\n"
    "ldr r0, .Lcalendar_4_01d0\n"
    "add r0, ip\n"
    "strb r3, [r0]\n"
    "ldrb r1, [r2]\n"
    "movs r0, #0x10\n"
    "rsbs r0, r0, #0\n"
    "ands r0, r1\n"
    "movs r1, #1\n"
    "orrs r0, r1\n"
    "movs r1, #0xf\n"
    "ands r0, r1\n"
    "ldr r3, [sp, #0x14]\n"
    "orrs r0, r3\n"
    "strb r0, [r2]\n"
    "ldr r3, .Lcalendar_4_01d4\n"
    "add r3, ip\n"
    "ldrb r1, [r3]\n"
    "movs r0, #0x10\n"
    "rsbs r0, r0, #0\n"
    "ands r0, r1\n"
    "ldr r7, [sp, #0x2c]\n"
    "orrs r0, r7\n"
    "strb r0, [r3]\n"
    "adds r2, #4\n"
    "movs r0, #4\n"
    "add ip, r0\n"
    "add sl, r0\n"
    "adds r6, #4\n"
    "ldr r1, [sp, #4]\n"
    "adds r1, #1\n"
    "str r1, [sp, #4]\n"
    ".Lcalendar_4_0166:\n"
    "adds r4, #2\n"
    "adds r5, #1\n"
    "cmp r5, #0x10\n"
    "ble .Lcalendar_4_0100\n"
    "movs r0, #0xf0\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "movs r3, #0\n"
    "ldrsh r2, [r0, r3]\n"
    "movs r0, #1\n"
    "rsbs r0, r0, #0\n"
    "cmp r2, r0\n"
    "beq .Lcalendar_4_0228\n"
    "movs r0, #0xf4\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "ldr r4, [sp, #0x18]\n"
    "movs r7, #0\n"
    "ldrsh r1, [r4, r7]\n"
    "movs r3, #0\n"
    "ldrsh r0, [r0, r3]\n"
    "cmp r1, r0\n"
    "bne .Lcalendar_4_0228\n"
    "movs r0, #0xf5\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "movs r4, #0\n"
    "ldrsh r0, [r0, r4]\n"
    "ldr r7, [sp, #8]\n"
    "cmp r7, r0\n"
    "bne .Lcalendar_4_0228\n"
    "movs r0, #0xf3\n"
    "lsls r0, r0, #1\n"
    "add r0, r8\n"
    "movs r1, #0\n"
    "ldrsh r0, [r0, r1]\n"
    "cmp r2, r0\n"
    "bne .Lcalendar_4_01d8\n"
    "movs r1, #0xf6\n"
    "lsls r1, r1, #1\n"
    "add r1, sl\n"
    "movs r0, #0x11\n"
    "strb r0, [r1]\n"
    "ldrb r1, [r6]\n"
    "subs r0, #0x21\n"
    "ands r0, r1\n"
    "movs r1, #2\n"
    "b .Lcalendar_4_01ea\n"
    ".align 2, 0\n"
    ".Lcalendar_4_01c8: .word 0x1e5\n"
    ".Lcalendar_4_01cc: .word gCalendarFestivalDates\n"
    ".Lcalendar_4_01d0: .word 0x1ed\n"
    ".Lcalendar_4_01d4: .word 0x1ef\n"
    ".Lcalendar_4_01d8:\n"
    "movs r1, #0xf6\n"
    "lsls r1, r1, #1\n"
    "add r1, sl\n"
    "movs r0, #0x12\n"
    "strb r0, [r1]\n"
    "ldrb r1, [r6]\n"
    "subs r0, #0x22\n"
    "ands r0, r1\n"
    "movs r1, #3\n"
    ".Lcalendar_4_01ea:\n"
    "orrs r0, r1\n"
    "strb r0, [r6]\n"
    "ldr r0, .Lcalendar_4_0260\n"
    "add r0, sl\n"
    "mov r2, sp\n"
    "ldrb r2, [r2, #8]\n"
    "strb r2, [r0]\n"
    "mov r3, sb\n"
    "lsls r2, r3, #4\n"
    "ldrb r1, [r6]\n"
    "movs r0, #0xf\n"
    "ands r0, r1\n"
    "orrs r0, r2\n"
    "strb r0, [r6]\n"
    "ldr r3, .Lcalendar_4_0264\n"
    "add r3, sl\n"
    "ldr r1, [sp]\n"
    "movs r4, #0xf\n"
    "ands r1, r4\n"
    "ldrb r2, [r3]\n"
    "movs r0, #0x10\n"
    "rsbs r0, r0, #0\n"
    "ands r0, r2\n"
    "orrs r0, r1\n"
    "strb r0, [r3]\n"
    "movs r7, #4\n"
    "add sl, r7\n"
    "adds r6, #4\n"
    "ldr r0, [sp, #4]\n"
    "adds r0, #1\n"
    "str r0, [sp, #4]\n"
    ".Lcalendar_4_0228:\n"
    "ldr r1, [sp, #0x20]\n"
    "mov sb, r1\n"
    "cmp r1, #6\n"
    "ble .Lcalendar_4_0240\n"
    "movs r2, #0\n"
    "mov sb, r2\n"
    "ldr r3, [sp, #0x24]\n"
    "adds r3, #7\n"
    "str r3, [sp, #0x24]\n"
    "ldr r4, [sp]\n"
    "adds r4, #1\n"
    "str r4, [sp]\n"
    ".Lcalendar_4_0240:\n"
    "ldr r7, [sp, #0x1c]\n"
    "lsls r0, r7, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "str r0, [sp, #8]\n"
    "cmp r0, #0x1e\n"
    "bhi .Lcalendar_4_024e\n"
    "b .Lcalendar_4_0094\n"
    ".Lcalendar_4_024e:\n"
    "add sp, #0x30\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lcalendar_4_0260: .word 0x1ed\n"
    ".Lcalendar_4_0264: .word 0x1ef\n"
    "\n"
);

void CalendarSceneCore::Draw()
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    UpdateIndexedResourceHandle(&cursor_sprite.resource);
    group = cursor_sprite.resource.GetGroupData();
    parameters = cursor_sprite.parameters;
    parameters.x = cursor_column * 34 + 16;
    parameters.y = cursor_row * 20 + 48;
    parameters.tile_offset = cursor_tiles.GetTileIndex();
    parameters.palette_offset = cursor_palette.GetIndex();
    parameters.priority = 1;
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(this)),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    for (i32 index = 0; index < 10; ++index) {
        CalendarEventMarker const & event = events[index];
        if (event.event_id != -1) {
            ResolveIndexedResourceHandle(&marker_sprite.resource, event.kind);
            group = marker_sprite.resource.GetGroupData();
            parameters = marker_sprite.parameters;
            parameters.x = event.column * 34 + 10;
            parameters.y = event.row * 20 + 42;
            u32 first_tile = marker_tiles.GetTileIndex();
            parameters.tile_offset = marker_tile_offsets[event.kind] + first_tile;
            parameters.palette_offset = marker_palette.GetIndex();
            parameters.priority = 1;
            parameters.mosaic = 1;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(this)),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
    }
    i16 display_year = year + 1;
    if (display_year > 200)
        display_year = 200;
    DrawNumber(17, 1, display_year, 3, 0);
    DrawGlyph(65, 2, 10, 0);
    DrawGlyph(128, 2, season + 11, 0);
#if defined(REGION_JP)
    i32 x = 10;
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    i32 x = 6;
#endif
    for (i32 column = 0; column < 7; x += 34, ++column) {
        i32 palette = 0;
        if (column == 0)
            palette = 1;
        else if (column == 6)
            palette = 2;
        DrawGlyph(x, 21, column + 15, palette);
    }
    for (i32 row = 0; row < 6; ++row) {
        for (i32 column = 0; column < 7; ++column) {
            if (days[row][column] != 0) {
                i32 palette = 0;
                if (column == 0)
                    palette = 1;
                else if (column == 6)
                    palette = 2;
                DrawNumber(2 + column * 34, 42 + row * 20, days[row][column], 2, palette);
            }
        }
    }
}

void CalendarSceneCore::DrawNumber(i32 x, i32 y, i32 value, i32 width, i32 palette)
{
    i32 divisor = width;
    bool started = false;
    i32 digit;
    if (divisor > 1)
    {
        --divisor;
        digit = 10;
        while (divisor > 1)
        {
            digit *= 10;
            --divisor;
        }
        divisor = digit;
    }
    else
        divisor = 1;

    while (divisor > 0)
    {
        if (divisor == 1)
            started = true;
        digit = value / divisor;
        if (digit != 0 || started)
        {
            DrawGlyph(x, y, digit, palette);
            started = true;
        }
        x += 16;
        value -= digit * divisor;
        divisor /= 10;
    }
}

void CalendarSceneCore::DrawGlyph(i32 x, i32 y, i32 glyph, i32 palette)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    IndexedResourceHandle & handle = glyph_sprite.resource;
    ResolveIndexedResourceHandle(&handle, glyph);
    group = handle.GetGroupData();
    parameters = glyph_sprite.parameters;
    parameters.x = x;
    parameters.y = y;
    u32 first_tile = glyph_tiles.GetTileIndex();
    parameters.tile_offset = glyph_tile_offsets[glyph] + first_tile;
    switch (palette) {
    case 0:
        parameters.palette_offset = weekday_palette.GetIndex();
        break;
    case 1:
        parameters.palette_offset = sunday_palette.GetIndex();
        break;
    case 2:
        parameters.palette_offset = saturday_palette.GetIndex();
        break;
    }
    parameters.priority = 1;
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(reinterpret_cast<void * const *>(this)),
        group.sprites.Data(), group.sprites.Count(), &parameters);
}



#include FOMT_TEXT_INCLUDE(scene_calendar_core_1.cc)

// The native calendar scans 17 season/day pairs at this byte-aligned boundary.
CalendarFestivalDate const gCalendarFestivalDates[] ALIGN(1) = {
    { SEASON_OF(DATE_NEW_YEAR_FESTIVAL),     DAY_OF(DATE_NEW_YEAR_FESTIVAL)     },
    { SEASON_OF(DATE_SPRING_THANKSGIVING),   DAY_OF(DATE_SPRING_THANKSGIVING)   },
    { SEASON_OF(DATE_SPRING_HORSE_RACE),     DAY_OF(DATE_SPRING_HORSE_RACE)     },
    { SEASON_OF(DATE_COOKING_FESTIVAL),      DAY_OF(DATE_COOKING_FESTIVAL)      },
    { SEASON_OF(DATE_BEACH_DAY),             DAY_OF(DATE_BEACH_DAY)             },
    { SEASON_OF(DATE_CHICKEN_FESTIVAL),      DAY_OF(DATE_CHICKEN_FESTIVAL)      },
    { SEASON_OF(DATE_COW_FESTIVAL),          DAY_OF(DATE_COW_FESTIVAL)          },
    { SEASON_OF(DATE_FIREWORKS_FESTIVAL),    DAY_OF(DATE_FIREWORKS_FESTIVAL)    },
    { SEASON_OF(DATE_MUSIC_FESTIVAL),        DAY_OF(DATE_MUSIC_FESTIVAL)        },
    { SEASON_OF(DATE_HARVEST_FESTIVAL),      DAY_OF(DATE_HARVEST_FESTIVAL)      },
    { SEASON_OF(DATE_FULL_MOON_FESTIVAL),    DAY_OF(DATE_FULL_MOON_FESTIVAL)    },
    { SEASON_OF(DATE_FALL_HORSE_RACE),       DAY_OF(DATE_FALL_HORSE_RACE)       },
    { SEASON_OF(DATE_SHEEP_FESTIVAL),        DAY_OF(DATE_SHEEP_FESTIVAL)        },
    { SEASON_OF(DATE_PUMPKIN_FESTIVAL),      DAY_OF(DATE_PUMPKIN_FESTIVAL)      },
    { SEASON_OF(DATE_WINTER_THANKSGIVING),   DAY_OF(DATE_WINTER_THANKSGIVING)   },
    { SEASON_OF(DATE_STARRY_NIGHT_FESTIVAL), DAY_OF(DATE_STARRY_NIGHT_FESTIVAL) },
    { SEASON_OF(DATE_YEAR_END_GATHERING),    DAY_OF(DATE_YEAR_END_GATHERING)    },
};

#include FOMT_TEXT_INCLUDE(scene_calendar_core_2.cc)
