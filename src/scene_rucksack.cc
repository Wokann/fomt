#include "game_menu_item_icon_ops.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "game_scene.hh"
#include "game_state.hh"
#include "scene_rucksack.hh"
#include "game_menu.hh"
#include "held_item.hh"
#include "ui_state.hh"
#include "game_menu_panels.hh"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"

extern "C" GameMenuItemIcon * func_080CC720(GameMenuPanel *);

extern "C" u32 func_080CF050(GameSceneMenuSpriteData const *);

void * operator new(unsigned long);
void operator delete(void *);

RucksackMenuCore::RucksackMenuCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image)
{
    held_tool = &save->farmer.unk_5C;
    held_item = &save->farmer.held_item;
    rucksack = &save->farmer.rucksack;
    phase = 0;
}

RucksackMenuCore::~RucksackMenuCore() {}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

bool RucksackMenuCore::ExchangeHeldSlot(i32 selection)
{
    bool success = true;
    if (selection != 9 && selection != 0) {
        if (selection <= 8) {
            if (held_tool->IsEmpty()) {
                GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                if (!IsMenuItemIconEmpty(&icon)) {
                    left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), GetMenuItemIconQuantity(&icon));
                    left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    ToolStack selected = rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                    *held_tool = selected;
                }
            } else {
                GameMenuItemIcon held_icon = *GetMenuPanelHeaderIcon(left_panel.value);
                GameMenuItemIcon slot_icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                ToolStack previous = *held_tool;
                if (IsCursedTool(previous.GetTool())) {
                    func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(gItemDiscardCursedTextRef), 0, 0);
                    phase = 2;
                    success = false;
                } else if (!IsMenuItemIconEmpty(&slot_icon)) {
                    ToolStack selected = rucksack->GetToolAt(GetItemIndex(selection, 0));
                    if (previous.GetTool().GetId() == selected.GetTool().GetId()) {
                        u32 remaining = ToolStack::MAX_AMOUNT - previous.GetAmount();
                        if (remaining >= selected.GetAmount()) {
                            held_tool->AddAmount(selected.GetAmount());
                            rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                            left_panel->SetHeaderQuantity(held_tool->GetAmount());
                            left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                        } else {
                            held_tool->AddAmount(remaining);
                            rucksack->GetToolAt(GetItemIndex(selection, 0)).SubtractAmount(remaining);
                            left_panel->SetHeaderQuantity(held_tool->GetAmount());
                            left_panel->SetCellQuantity(GetItemIndex(selection, 0), rucksack->GetToolAt(GetItemIndex(selection, 0)).GetAmount());
                        }
                    } else {
                        left_panel->SetHeaderIcon(slot_icon.GetTiles(), slot_icon.GetPalette(), GetMenuItemIconQuantity(&slot_icon));
                        left_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), GetMenuItemIconQuantity(&held_icon));
                        *held_tool = rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                        rucksack->GetToolAt(GetItemIndex(selection, 0)) = previous;
                    }
                } else {
                    left_panel->ClearHeaderIcon();
                    left_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), GetMenuItemIconQuantity(&held_icon));
                    rucksack->GetToolAt(GetItemIndex(selection, 0)) = *held_tool;
                    *held_tool = ToolStack();
                }
            }
        } else {
            if (IsHeldItemEmpty(held_item)) {
                GameMenuItemIcon icon = *right_panel->GetCellIcon(GetItemIndex(selection, 0));
                if (!IsMenuItemIconEmpty(&icon)) {
                    right_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                    right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    RucksackItem selected = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                    func_0800F418(held_item, selected);
                }
            } else {
                switch (held_item->GetKind()) {
                case HeldItem::KIND_FOOD:
                case HeldItem::KIND_ARTICLE:
                {
                    GameMenuItemIcon icon = *right_panel->GetCellIcon(GetItemIndex(selection, 0));
                    GameMenuItemIcon held_icon = *func_080CC720(right_panel.value);
                    if (!IsMenuItemIconEmpty(&icon)) {
                        right_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                        right_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), 1);
                        RucksackItem previous = func_0800F294(held_item);
                        ClearHeldItem(held_item);
                        RucksackItem selected = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = previous;
                        func_0800F418(held_item, selected);
                    } else {
                        right_panel->ClearHeaderIcon();
                        right_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), 1);
                        RucksackItem previous = func_0800F294(held_item);
                        ClearHeldItem(held_item);
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = previous;
                    }
                    break;
                }
                case HeldItem::KIND_DOG:
                case HeldItem::KIND_CHICKEN:
                case HeldItem::KIND_BASKET:
                    success = false;
                    break;
                case HeldItem::KIND_ACTOR_GRAPHIC:
                    break;
                }
            }
        }
    }
    return success;
}

asm_unified(
    ".text\n"
    "thumb_func_start MoveSlot__16RucksackMenuCoreii\n"
    "MoveSlot__16RucksackMenuCoreii:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x48\n"
    "adds r7, r0, #0\n"
    "mov sl, r1\n"
    "mov sb, r2\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x38]\n"
    "cmp r2, #0\n"
    "beq .Lrucksack_1_001e\n"
    "cmp r2, #9\n"
    "bne .Lrucksack_1_0024\n"
    ".Lrucksack_1_001e:\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "b .Lrucksack_1_06f4\n"
    ".Lrucksack_1_0024:\n"
    "mov r1, sl\n"
    "cmp r1, #0\n"
    "beq .Lrucksack_1_002c\n"
    "b .Lrucksack_1_0364\n"
    ".Lrucksack_1_002c:\n"
    "adds r4, r7, #0\n"
    "adds r4, #0xfc\n"
    "ldr r0, [r4]\n"
    "bl IsEmpty__C9ToolStack\n"
    "lsls r0, r0, #0x18\n"
    "str r4, [sp, #0x44]\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_00c2\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "add r1, sp, #4\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "movs r1, #0\n"
    "ldr r0, [sp, #8]\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0066\n"
    "ldr r0, [sp, #0xc]\n"
    "cmp r0, #0\n"
    "bne .Lrucksack_1_0068\n"
    ".Lrucksack_1_0066:\n"
    "movs r1, #1\n"
    ".Lrucksack_1_0068:\n"
    "cmp r1, #0\n"
    "beq .Lrucksack_1_0070\n"
    "bl .Lrucksack_1_08de\n"
    ".Lrucksack_1_0070:\n"
    "ldr r4, [r7, #0x78]\n"
    "ldr r5, [sp, #8]\n"
    "ldr r6, [sp, #0xc]\n"
    "add r0, sp, #4\n"
    "bl GetMenuItemIconQuantity\n"
    "adds r3, r0, #0\n"
    "adds r0, r4, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r6, #0\n"
    "bl SetMenuGridHeaderIconFromData\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "add r5, sp, #0x10\n"
    "movs r1, #0x82\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r2, r0, #0\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl ExtractToolAt__8RucksackUi\n"
    "ldr r2, [sp, #0x44]\n"
    "ldr r0, [r2]\n"
    "adds r1, r5, #0\n"
    "b .Lrucksack_1_035c\n"
    ".Lrucksack_1_00c2:\n"
    "ldr r0, [r7, #0x78]\n"
    "bl GetMenuPanelHeaderIcon\n"
    "add r1, sp, #4\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "add r5, sp, #0x14\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "adds r1, r5, #0\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "add r4, sp, #0x20\n"
    "ldr r3, [sp, #0x44]\n"
    "ldr r1, [r3]\n"
    "adds r0, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "adds r0, r4, #0\n"
    "bl GetTool__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl IsCursedTool__C26GameSceneMenuSelectionCoreG4Tool\n"
    "lsls r0, r0, #0x18\n"
    "mov r8, r5\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0134\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrucksack_1_0130\n"
    "ldr r1, [r1]\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r4, #0x84\n"
    "lsls r4, r4, #1\n"
    "adds r1, r7, r4\n"
    "movs r0, #2\n"
    "str r0, [r1]\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x38]\n"
    "b .Lrucksack_1_08de\n"
    ".align 2, 0\n"
    ".Lrucksack_1_0130: .word gItemDiscardCursedTextRef\n"
    ".Lrucksack_1_0134:\n"
    "movs r1, #0\n"
    "ldr r0, [sp, #0x18]\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0142\n"
    "ldr r0, [sp, #0x1c]\n"
    "cmp r0, #0\n"
    "bne .Lrucksack_1_0144\n"
    ".Lrucksack_1_0142:\n"
    "movs r1, #1\n"
    ".Lrucksack_1_0144:\n"
    "cmp r1, #0\n"
    "beq .Lrucksack_1_014a\n"
    "b .Lrucksack_1_02fa\n"
    ".Lrucksack_1_014a:\n"
    "add r5, sp, #0x24\n"
    "movs r1, #0x82\n"
    "lsls r1, r1, #1\n"
    "adds r1, r1, r7\n"
    "mov sl, r1\n"
    "ldr r4, [r1]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "add r6, sp, #0x20\n"
    "adds r0, r6, #0\n"
    "bl GetTool__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #0x34\n"
    "strb r1, [r0]\n"
    "bl GetId__C4Tool\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetTool__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x35\n"
    "strb r1, [r0]\n"
    "bl GetId__C4Tool\n"
    "movs r1, #0\n"
    "cmp r4, r0\n"
    "bne .Lrucksack_1_01a0\n"
    "movs r1, #1\n"
    ".Lrucksack_1_01a0:\n"
    "cmp r1, #0\n"
    "beq .Lrucksack_1_0278\n"
    "adds r0, r5, #0\n"
    "bl GetAmount__C9ToolStack\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "adds r0, r6, #0\n"
    "bl GetAmount__C9ToolStack\n"
    "cmp r5, r0\n"
    "blo .Lrucksack_1_022e\n"
    "mov r2, sl\n"
    "ldr r4, [r2]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "adds r0, r6, #0\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl AddAmount__9ToolStackUi\n"
    "ldr r3, [sp, #0x44]\n"
    "ldr r5, [r3]\n"
    "add r4, sp, #0x28\n"
    "adds r0, r4, #0\n"
    "bl __9ToolStack\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, sl\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "bl SetMenuGridCellQuantity\n"
    "ldr r0, [r7, #0x78]\n"
    "bl ClearMenuGridHeaderIcon\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_022e:\n"
    "mov r1, sl\n"
    "ldr r4, [r1]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r5, #0\n"
    "bl AddAmount__9ToolStackUi\n"
    "ldr r2, [sp, #0x44]\n"
    "ldr r0, [r2]\n"
    "adds r1, r5, #0\n"
    "bl SubtractAmount__9ToolStackUi\n"
    "ldr r4, [r7, #0x78]\n"
    "ldr r3, [sp, #0x44]\n"
    "ldr r0, [r3]\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl SetMenuGridHeaderQuantity\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, sl\n"
    "b .Lrucksack_1_0638\n"
    ".Lrucksack_1_0278:\n"
    "ldr r4, [r7, #0x78]\n"
    "ldr r5, [sp, #0x18]\n"
    "ldr r6, [sp, #0x1c]\n"
    "mov r0, r8\n"
    "bl GetMenuItemIconQuantity\n"
    "adds r3, r0, #0\n"
    "adds r0, r4, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r6, #0\n"
    "bl SetMenuGridHeaderIconFromData\n"
    "ldr r1, [r7, #0x78]\n"
    "mov r8, r1\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #8]\n"
    "ldr r6, [sp, #0xc]\n"
    "add r0, sp, #4\n"
    "bl GetMenuItemIconQuantity\n"
    "str r0, [sp]\n"
    "mov r0, r8\n"
    "adds r1, r4, #0\n"
    "adds r2, r5, #0\n"
    "adds r3, r6, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "ldr r2, [sp, #0x44]\n"
    "ldr r6, [r2]\n"
    "mov r3, sl\n"
    "ldr r5, [r3]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r2, r0, #0\n"
    "add r4, sp, #0x28\n"
    "adds r0, r4, #0\n"
    "adds r1, r5, #0\n"
    "bl ExtractToolAt__8RucksackUi\n"
    "adds r0, r6, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "mov r0, sl\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "add r1, sp, #0x20\n"
    "b .Lrucksack_1_035c\n"
    ".Lrucksack_1_02fa:\n"
    "ldr r0, [r7, #0x78]\n"
    "bl ClearMenuGridHeaderIcon\n"
    "ldr r1, [r7, #0x78]\n"
    "mov r8, r1\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #8]\n"
    "ldr r6, [sp, #0xc]\n"
    "add r0, sp, #4\n"
    "bl GetMenuItemIconQuantity\n"
    "str r0, [sp]\n"
    "mov r0, r8\n"
    "adds r1, r4, #0\n"
    "adds r2, r5, #0\n"
    "adds r3, r6, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "movs r2, #0x82\n"
    "lsls r2, r2, #1\n"
    "adds r0, r7, r2\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "ldr r3, [sp, #0x44]\n"
    "ldr r1, [r3]\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r4, [sp, #0x44]\n"
    "ldr r5, [r4]\n"
    "add r4, sp, #0x24\n"
    "adds r0, r4, #0\n"
    "bl __9ToolStack\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    ".Lrucksack_1_035c:\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_0364:\n"
    "mov r0, sl\n"
    "cmp r0, #9\n"
    "bne .Lrucksack_1_036c\n"
    "b .Lrucksack_1_06f0\n"
    ".Lrucksack_1_036c:\n"
    "mov r1, sl\n"
    "cmp r1, #8\n"
    "ble .Lrucksack_1_0374\n"
    "b .Lrucksack_1_06ea\n"
    ".Lrucksack_1_0374:\n"
    "movs r2, #0x82\n"
    "lsls r2, r2, #1\n"
    "adds r2, r2, r7\n"
    "mov r8, r2\n"
    "ldr r4, [r2]\n"
    "adds r0, r7, #0\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "add r5, sp, #8\n"
    "mov r3, r8\n"
    "ldr r4, [r3]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "mov r4, sp\n"
    "adds r4, #0xc\n"
    "str r4, [sp, #0x3c]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "ldr r1, [sp, #0x3c]\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "mov r0, sp\n"
    "adds r0, #0x18\n"
    "str r0, [sp, #0x40]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "ldr r1, [sp, #0x40]\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C9ToolStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0414\n"
    "adds r0, r5, #0\n"
    "bl IsEmpty__C9ToolStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0414\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_0414:\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C9ToolStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0482\n"
    "mov r0, r8\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r5, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "mov r1, r8\n"
    "ldr r4, [r1]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r2, r0, #0\n"
    "add r0, sp, #0x2c\n"
    "adds r1, r4, #0\n"
    "bl ExtractToolAt__8RucksackUi\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r2, [r7, #0x78]\n"
    "mov r8, r2\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #0x1c]\n"
    "ldr r6, [sp, #0x20]\n"
    "ldr r0, [sp, #0x40]\n"
    "b .Lrucksack_1_06d6\n"
    ".Lrucksack_1_0482:\n"
    "adds r0, r5, #0\n"
    "bl IsEmpty__C9ToolStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_04de\n"
    "mov r3, r8\n"
    "ldr r4, [r3]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "add r1, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r2, r0, #0\n"
    "add r0, sp, #0x2c\n"
    "adds r1, r4, #0\n"
    "bl ExtractToolAt__8RucksackUi\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r1, [r7, #0x78]\n"
    "mov r8, r1\n"
    "b .Lrucksack_1_06c4\n"
    ".Lrucksack_1_04de:\n"
    "add r0, sp, #4\n"
    "bl GetTool__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x36\n"
    "strb r1, [r0]\n"
    "bl GetId__C4Tool\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetTool__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x37\n"
    "strb r1, [r0]\n"
    "bl GetId__C4Tool\n"
    "movs r1, #0\n"
    "cmp r4, r0\n"
    "bne .Lrucksack_1_050c\n"
    "movs r1, #1\n"
    ".Lrucksack_1_050c:\n"
    "cmp r1, #0\n"
    "bne .Lrucksack_1_0512\n"
    "b .Lrucksack_1_065c\n"
    ".Lrucksack_1_0512:\n"
    "adds r0, r5, #0\n"
    "bl GetAmount__C9ToolStack\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9ToolStack\n"
    "cmp r5, r0\n"
    "bls .Lrucksack_1_05be\n"
    "mov r2, r8\n"
    "ldr r4, [r2]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl AddAmount__9ToolStackUi\n"
    "mov r3, r8\n"
    "ldr r4, [r3]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0x2c\n"
    "adds r0, r4, #0\n"
    "bl __9ToolStack\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, r8\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "bl SetMenuGridCellQuantity\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_05be:\n"
    "mov r1, r8\n"
    "ldr r4, [r1]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r5, #0\n"
    "bl AddAmount__9ToolStackUi\n"
    "mov r2, r8\n"
    "ldr r4, [r2]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r5, #0\n"
    "bl SubtractAmount__9ToolStackUi\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r3, r8\n"
    "ldr r4, [r3]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "bl SetMenuGridCellQuantity\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, r8\n"
    ".Lrucksack_1_0638:\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "bl SetMenuGridCellQuantity\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_065c:\n"
    "mov r1, r8\n"
    "ldr r4, [r1]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r5, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "mov r2, r8\n"
    "ldr r4, [r2]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "add r1, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r3, [r7, #0x78]\n"
    "mov r8, r3\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #0x1c]\n"
    "ldr r6, [sp, #0x20]\n"
    "ldr r0, [sp, #0x40]\n"
    "bl GetMenuItemIconQuantity\n"
    "str r0, [sp]\n"
    "mov r0, r8\n"
    "adds r1, r4, #0\n"
    "adds r2, r5, #0\n"
    "adds r3, r6, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "ldr r4, [r7, #0x78]\n"
    "mov r8, r4\n"
    ".Lrucksack_1_06c4:\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r5, [sp, #0x10]\n"
    "ldr r6, [sp, #0x14]\n"
    "ldr r0, [sp, #0x3c]\n"
    ".Lrucksack_1_06d6:\n"
    "bl GetMenuItemIconQuantity\n"
    "str r0, [sp]\n"
    "mov r0, r8\n"
    "adds r1, r4, #0\n"
    "adds r2, r5, #0\n"
    "adds r3, r6, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_06ea:\n"
    "mov r0, sl\n"
    "cmp r0, #9\n"
    "bne .Lrucksack_1_0700\n"
    ".Lrucksack_1_06f0:\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    ".Lrucksack_1_06f4:\n"
    "bl ExchangeHeldSlot__16RucksackMenuCorei\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "str r0, [sp, #0x38]\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_0700:\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl func_080CC70C\n"
    "add r1, sp, #4\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "add r4, sp, #0x10\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl func_080CC70C\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "add r4, sp, #0x1c\n"
    "mov r8, r4\n"
    "movs r0, #0x82\n"
    "lsls r0, r0, #1\n"
    "adds r5, r7, r0\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #0x1c]\n"
    "add r6, sp, #0x20\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #0x20]\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_078a\n"
    "adds r0, r6, #0\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_078a\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_078a:\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0800\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x20]\n"
    "str r1, [r0]\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x30\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #0x14]\n"
    "ldr r3, [sp, #0x18]\n"
    "ldr r0, [sp, #0x38]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetSpriteMenuCellIconFromData\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearSpriteMenuCellIcon\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_0800:\n"
    "adds r0, r6, #0\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrucksack_1_0876\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x30\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [r4]\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x1c]\n"
    "str r1, [r0]\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearSpriteMenuCellIcon\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #8]\n"
    "ldr r3, [sp, #0xc]\n"
    "ldr r0, [sp, #0x38]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetSpriteMenuCellIconFromData\n"
    "b .Lrucksack_1_08de\n"
    ".Lrucksack_1_0876:\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x20]\n"
    "str r1, [r0]\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x1c]\n"
    "str r1, [r0]\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #0x14]\n"
    "ldr r3, [sp, #0x18]\n"
    "ldr r0, [sp, #0x38]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetSpriteMenuCellIconFromData\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #8]\n"
    "ldr r3, [sp, #0xc]\n"
    "ldr r0, [sp, #0x38]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetSpriteMenuCellIconFromData\n"
    ".Lrucksack_1_08de:\n"
    "add r1, sp, #0x38\n"
    "ldrb r0, [r1]\n"
    "add sp, #0x48\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
    "\n"
);

void RucksackMenuCore::BeginDiscard(i32 selection)
{
    if (selection <= 8) {
        GameMenuItemIcon const * icon;
        if (selection == 0)
            icon = GetMenuPanelHeaderIcon(left_panel.value);
        else
            icon = GetMenuPanelItemIcon(left_panel.value, GetItemIndex(selection, 0));
        if (!IsMenuItemIconEmpty(icon)) {
            func_08050DC8(reinterpret_cast<void * const *>(&ui),
                reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
            phase = 2;
            music.Start(0xC7);
        }
    } else if (selection == 9) {
        if (IsHeldItemEmpty(held_item))
            return;
        switch (held_item->GetKind()) {
        case HeldItem::KIND_FOOD:
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
            phase = 1;
            break;
        case HeldItem::KIND_ARTICLE:
            if (!held_item->GetArticle().CanBeDiscarded()) {
                func_08050DC8(reinterpret_cast<void * const *>(&ui),
                    reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
                phase = 2;
                music.Start(0xC7);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
                phase = 1;
            }
            break;
        default:
            func_08050DC8(reinterpret_cast<void * const *>(&ui),
                reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
            phase = 2;
            music.Start(0xC7);
            break;
        }
    } else {
        GameMenuItemIcon const & icon = *func_080CC70C(
            right_panel.value, GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
        if (item.GetKind() == RucksackItem::KIND_ARTICLE) {
            if (!item.GetArticle().CanBeDiscarded()) {
                func_08050DC8(reinterpret_cast<void * const *>(&ui),
                    reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
                phase = 2;
                music.Start(0xC7);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
                phase = 1;
            }
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
            phase = 1;
        }
    }
}



void RucksackMenuCore::DiscardItem(i32 selection)
{
    if (selection == 9)
    {
        if (this->held_item->GetKind() == 1)
        {
            Article article = this->held_item->GetArticle();

            if (article.GetId() == 0x35)
                func_0800ED2C(this->save->farmer);
        }

        ClearHeldItem(this->held_item);
        ClearSpriteMenuHeaderIcon(this->right_panel.value);
    }
    else
    {
        RucksackItem item =
            this->rucksack->ExtractItemAt(this->GetItemIndex(selection, 0));

        if (item.GetKind() == 1)
        {
            Article article = item.GetArticle();

            if (article.GetId() == 0x35)
                func_0800ED2C(this->save->farmer);
        }

        ClearSpriteMenuCellIcon(this->right_panel.value,
            this->GetItemIndex(selection, 0));
    }
}

asm_unified(
    "    .align 2, 0\n"
    "thumb_func_start DrawTools__16RucksackMenuCoreUi\n"
    "DrawTools__16RucksackMenuCoreUi:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, r8\n"
    "push {r7}\n"
    "sub sp, #0xc\n"
    "adds r5, r0, #0\n"
    "mov r8, r1\n"
    "movs r7, #0\n"
    "cmp r1, #0\n"
    "beq .Lrucksack_4_0072\n"
    ".Lrucksack_4_0012:\n"
    "movs r1, #0x82\n"
    "lsls r1, r1, #1\n"
    "adds r0, r5, r1\n"
    "ldr r0, [r0]\n"
    "adds r1, r7, #0\n"
    "bl GetToolAt__8RucksackUi\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C9ToolStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "bne .Lrucksack_4_006c\n"
    "add r0, sp, #4\n"
    "bl GetTool__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "ldr r0, [r5, #8]\n"
    "ldr r2, .Lrucksack_4_00c8\n"
    "adds r0, r0, r2\n"
    "bl GetUpgradedTool__C6FarmerG4Tool\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #8\n"
    "strb r1, [r0]\n"
    "bl GetIconId__C4Tool\n"
    "lsls r0, r0, #0x10\n"
    "lsrs r6, r0, #0x10\n"
    "ldr r4, [r5, #0x78]\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9ToolStack\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "adds r1, r7, #0\n"
    "ldr r2, .Lrucksack_4_00cc\n"
    "adds r3, r6, #0\n"
    "bl SetMenuGridCellIconFromArchive\n"
    ".Lrucksack_4_006c:\n"
    "adds r7, #1\n"
    "cmp r7, r8\n"
    "blo .Lrucksack_4_0012\n"
    ".Lrucksack_4_0072:\n"
    "adds r7, r5, #0\n"
    "adds r7, #0xfc\n"
    "ldr r0, [r7]\n"
    "bl IsEmpty__C9ToolStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "bne .Lrucksack_4_00ba\n"
    "ldr r0, [r7]\n"
    "bl GetTool__C9ToolStack\n"
    "adds r1, r0, #0\n"
    "ldr r0, [r5, #8]\n"
    "ldr r2, .Lrucksack_4_00c8\n"
    "adds r0, r0, r2\n"
    "bl GetUpgradedTool__C6FarmerG4Tool\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #9\n"
    "strb r1, [r0]\n"
    "bl GetIconId__C4Tool\n"
    "lsls r0, r0, #0x10\n"
    "lsrs r6, r0, #0x10\n"
    "ldr r4, [r5, #0x78]\n"
    "ldr r5, .Lrucksack_4_00cc\n"
    "ldr r0, [r7]\n"
    "bl GetAmount__C9ToolStack\n"
    "adds r3, r0, #0\n"
    "adds r0, r4, #0\n"
    "adds r1, r5, #0\n"
    "adds r2, r6, #0\n"
    "bl SetMenuGridHeaderIconFromArchive\n"
    ".Lrucksack_4_00ba:\n"
    "add sp, #0xc\n"
    "pop {r3}\n"
    "mov r8, r3\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lrucksack_4_00c8: .word 0x1bd8\n"
#if defined(REGION_JP)
    ".Lrucksack_4_00cc: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrucksack_4_00cc: .word gUnk_086678A0\n"
#endif
    "\n"
);

void RucksackMenuCore::DrawItems(u32 count)
{
    for (u32 slot = 0; slot < count; ++slot) {
        RucksackItem item = rucksack->GetItemAt(slot);
        if (!item.IsEmpty()) {
            u16 icon = 0;
            switch (item.GetKind()) {
            case RucksackItem::KIND_FOOD:
                icon = item.GetFood().GetIconId();
                break;
            case RucksackItem::KIND_ARTICLE:
                icon = item.GetArticle().GetIconId();
                break;
            }
            if (item.IsWrapped())
                icon = GAME_MENU_ICON_WRAPPED_ITEM;
#if defined(REGION_JP)
            SetSpriteMenuCellIconFromArchive(right_panel.value, slot, gUnk_083ED9FC, icon, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            SetSpriteMenuCellIconFromArchive(right_panel.value, slot, gUnk_086678A0, icon, 1);
#endif
        }
    }
    if (IsHeldItemEmpty(held_item))
        return;
    switch (held_item->GetKind()) {
    case HeldItem::KIND_FOOD: {
        u16 icon = func_0800F20C(held_item).GetIconId();
        if (func_0800F294(held_item).IsWrapped())
            icon = GAME_MENU_ICON_WRAPPED_ITEM;
#if defined(REGION_JP)
        SetSpriteMenuHeaderIconFromArchive(right_panel.value, gUnk_083ED9FC, icon, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        SetSpriteMenuHeaderIconFromArchive(right_panel.value, gUnk_086678A0, icon, 1);
#endif
        break;
    }
    case HeldItem::KIND_ARTICLE: {
        u16 icon = held_item->GetArticle().GetIconId();
        if (func_0800F294(held_item).IsWrapped())
            icon = GAME_MENU_ICON_WRAPPED_ITEM;
#if defined(REGION_JP)
        SetSpriteMenuHeaderIconFromArchive(right_panel.value, gUnk_083ED9FC, icon, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        SetSpriteMenuHeaderIconFromArchive(right_panel.value, gUnk_086678A0, icon, 1);
#endif
        break;
    }
    case HeldItem::KIND_DOG:
        if (save->dog.GetGrowthStage() == Dog::STAGE_0)
            SetSpriteMenuHeaderIconFromArchive(right_panel.value, gActorIndexedResourceArchive, ANIMATION_ID_0986, 1);
        else
            SetSpriteMenuHeaderIconFromArchive(right_panel.value, gActorIndexedResourceArchive, ANIMATION_ID_0884, 1);
        break;
    case HeldItem::KIND_CHICKEN: {
        u32 slot = GetHeldChickenSlot(held_item);
        Chicken * chicken = save->farm.coop.GetChicken(slot);
        if (chicken) {
            if (chicken->GetGrowthStage() == Chicken::STAGE_0)
                SetSpriteMenuHeaderIconFromArchive(right_panel.value, gActorIndexedResourceArchive, ANIMATION_ID_1853, 1);
            else
                SetSpriteMenuHeaderIconFromArchive(right_panel.value, gActorIndexedResourceArchive, ANIMATION_CHICKEN_HELD, 1);
        }
        break;
    }
    case HeldItem::KIND_BASKET:
#if defined(REGION_JP)
        SetSpriteMenuHeaderIconFromArchive(right_panel.value, gUnk_083ED9FC, GAME_MENU_ICON_BASKET, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        SetSpriteMenuHeaderIconFromArchive(right_panel.value, gUnk_086678A0, GAME_MENU_ICON_BASKET, 1);
#endif
        break;
    case HeldItem::KIND_ACTOR_GRAPHIC:
        break;
    }
}


void RucksackMenuCore::UpdateDescription(i32 selection)
{
    char const * text = nullptr;
    item_description[0] = '\0';
    switch (selection) {
    case 0:
        if (!held_tool->IsEmpty())
            text = FormatMenuToolDescription(this, item_description, held_tool->GetTool(), 1);
        break;
    case 9:
        if (!IsHeldItemEmpty(held_item))
            text = FormatMenuHeldItemDescription(this, item_description, held_item);
        break;
    default:
        if (selection <= 8) {
            if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty())
                text = FormatMenuToolDescription(this, item_description,
                    rucksack->GetToolAt(GetItemIndex(selection, 0)).GetTool(), 0);
        } else {
            RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
            if (!item.IsEmpty())
                text = FormatMenuRucksackItemDescription(this, item_description, item);
        }
        break;
    }
    if (text)
        func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(text), 0, 0);
    else
        func_08050DC8(reinterpret_cast<void * const *>(&ui),
            reinterpret_cast<u32>(gText_HomeStorage_EmptyDescription), 0, 0);
}

void RucksackMenuCore::Run()
{
    EnableHardwareForcedBlank(this);
    func_080CE294(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        count, gText_HomeStorage_CategoryTools, true);
    func_080CB090(left_panel.value);
    DrawTools(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        count, gText_HomeStorage_CategoryItems, true);
    func_080CC310(right_panel.value);
    DrawItems(count);
    cursor = new GameSceneMenuCursorData(this, 1);
    sprite = new GameSceneMenuSpriteData(this);
    UpdateDescription(cursor.value->selection);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(reinterpret_cast<void * const *>(this))));
    blend.object->blend.Begin(0x889, 1, 1);
    GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
    bool finished = false;
    for (;;)
    {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(reinterpret_cast<void * const *>(this));
        Update();
        if (blend.IsQueued())
            continue;
        if (finished)
            return;
        i32 previous = cursor.value->selection;
        switch (static_cast<i32>(phase))
        {
        case 0:
            if (static_cast<u8>(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)) & DPAD_UP))
            {
                cursor.value->MoveUp();
                music.Start(0xCB);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)) & DPAD_DOWN))
            {
                cursor.value->MoveDown();
                music.Start(0xCB);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)) & DPAD_RIGHT))
            {
                func_080CDCD0(cursor.value);
                music.Start(0xCB);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)) & DPAD_LEFT))
            {
                cursor.value->MoveLeft();
                music.Start(0xCB);
            }
            else
            {
                bool switch_panel = false;
                if (HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)), R_BUTTON)
                    || HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)), L_BUTTON))
                    switch_panel = true;
                if (switch_panel)
                {
                    cursor.value->SwitchPanel();
                    music.Start(0xCB);
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(reinterpret_cast<void * const *>(this)) & A_BUTTON))
                {
                    if (!sprite.value->unk_84)
                        sprite.value->Show(cursor.value->selection, 0);
                    else
                    {
                        i32 selection = cursor.value->selection;
                        if (selection == static_cast<i32>(func_080CF050(sprite.value)))
                        {
                            if (ExchangeHeldSlot(cursor.value->selection))
                            {
                                UpdateDescription(cursor.value->selection);
                                music.Start(0xC5);
                                sprite.value->Hide();
                            }
                            else
                                music.Start(0xC7);
                        }
                        else if ((cursor.value->selection <= 8 && static_cast<i32>(func_080CF050(sprite.value)) > 8)
                            || (cursor.value->selection > 8 && static_cast<i32>(func_080CF050(sprite.value)) <= 8))
                            music.Start(0xC7);
                        else
                        {
                            if (MoveSlot(static_cast<i32>(func_080CF050(sprite.value)), cursor.value->selection))
                            {
                                music.Start(0xC5);
                                UpdateDescription(cursor.value->selection);
                                sprite.value->Hide();
                            }
                            else
                                music.Start(0xC7);
                        }
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(reinterpret_cast<void * const *>(this)) & B_BUTTON))
                {
                    if (sprite.value->unk_84)
                        sprite.value->Hide();
                    else if (!blend.IsQueued())
                    {
                        finished = true;
                        blend.object->blend.End(0x889, 1, 1);
                        GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(reinterpret_cast<void * const *>(this)) & START_BUTTON))
                    BeginDiscard(cursor.value->selection);
            }
            if (previous != cursor.value->selection)
                UpdateDescription(cursor.value->selection);
            break;
        case 1:
            if (unk_88 == 3)
            {
                if (ui.GetChoiceResult() == 1)
                    DiscardItem(cursor.value->selection);
                UpdateDescription(cursor.value->selection);
                phase = 0;
            }
            break;
        case 2:
            if (unk_88 == 3)
            {
                UpdateDescription(previous);
                phase = 0;
            }
            break;
        }
    }
}



RucksackMenuScene::RucksackMenuScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new RucksackMenuCore(image)), continuation(next) {}

inline RucksackMenuCoreOwner::~RucksackMenuCoreOwner() { delete value; }

RucksackMenuScene::~RucksackMenuScene() {}

SceneTransitionOwner RucksackMenuScene::Run()
{
    core.value->Run();
    return continuation;
}

// Preserve independent runtime literals until their original emission is recovered.
#include FOMT_TEXT_INCLUDE(scene_rucksack.cc)
