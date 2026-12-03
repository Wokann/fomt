#include "game_menu_item_icon_ops.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_refrigerator.hh"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"

extern "C" u32 func_080CF050(GameSceneMenuSpriteData const *);
extern "C" u32 func_080CF054(GameSceneMenuSpriteData const *);
extern "C" void func_080CE598(GameSceneMenuTilemapData *);

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

RefrigeratorSceneCore::RefrigeratorSceneCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image)
    , held_item(&save->farmer.held_item)
    , rucksack(&save->farmer.rucksack)
    , fridge(save->farm.farm_house.GetFridge())
    , phase(0)
{
}

RefrigeratorSceneCore::~RefrigeratorSceneCore()
{
}

void RefrigeratorSceneCore::DrawRucksackItems(u32 count)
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
            SetMenuGridCellIconFromArchive(left_panel.value, slot, gUnk_083ED9FC, icon, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            SetMenuGridCellIconFromArchive(left_panel.value, slot, gUnk_086678A0, icon, 1);
#endif
        }
    }
    if (IsHeldItemEmpty(held_item))
        return;
    u16 icon;
    switch (held_item->GetKind()) {
    case HeldItem::KIND_FOOD: {
        icon = func_0800F20C(held_item).GetIconId();
        if (func_0800F294(held_item).IsWrapped())
            icon = GAME_MENU_ICON_WRAPPED_ITEM;
#if defined(REGION_JP)
        SetMenuGridHeaderIconFromArchive(left_panel.value, gUnk_083ED9FC, icon, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        SetMenuGridHeaderIconFromArchive(left_panel.value, gUnk_086678A0, icon, 1);
#endif
        break;
    }
    case HeldItem::KIND_ARTICLE: {
        icon = held_item->GetArticle().GetIconId();
        if (func_0800F294(held_item).IsWrapped())
            icon = GAME_MENU_ICON_WRAPPED_ITEM;
#if defined(REGION_JP)
        SetMenuGridHeaderIconFromArchive(left_panel.value, gUnk_083ED9FC, icon, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        SetMenuGridHeaderIconFromArchive(left_panel.value, gUnk_086678A0, icon, 1);
#endif
        break;
    }
    case HeldItem::KIND_DOG:
        if (save->dog.GetGrowthStage() == Dog::STAGE_0)
            SetMenuGridHeaderIconFromArchive(left_panel.value, gActorIndexedResourceArchive, ANIMATION_ID_0986, 1);
        else
            SetMenuGridHeaderIconFromArchive(left_panel.value, gActorIndexedResourceArchive, ANIMATION_ID_0884, 1);
        break;
    case HeldItem::KIND_CHICKEN: {
        u32 slot = GetHeldChickenSlot(held_item);
        Chicken * chicken = save->farm.coop.GetChicken(slot);
        if (chicken) {
            if (chicken->GetGrowthStage() == Chicken::STAGE_0)
                SetMenuGridHeaderIconFromArchive(left_panel.value, gActorIndexedResourceArchive, ANIMATION_ID_1853, 1);
            else
                SetMenuGridHeaderIconFromArchive(left_panel.value, gActorIndexedResourceArchive, ANIMATION_CHICKEN_HELD, 1);
        }
        break;
    }
    case HeldItem::KIND_BASKET:
#if defined(REGION_JP)
        SetMenuGridHeaderIconFromArchive(left_panel.value, gUnk_083ED9FC, GAME_MENU_ICON_BASKET, 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        SetMenuGridHeaderIconFromArchive(left_panel.value, gUnk_086678A0, GAME_MENU_ICON_BASKET, 1);
#endif
        break;
    case HeldItem::KIND_ACTOR_GRAPHIC:
        break;
    }
}


void RefrigeratorSceneCore::DrawFridgePage(u32 page)
{
    for (u32 slot = 0; slot < 8; ++slot) {
        FoodStack stack = *fridge->GetFoodStackAt(page * 8 + slot);
        if (!stack.IsEmpty()) {
            u16 icon = stack.GetFood().GetIconId();
#if defined(REGION_JP)
            SetSpriteMenuCellIconFromArchive(right_panel.value, slot, gUnk_083ED9FC, icon, stack.GetAmount());
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            SetSpriteMenuCellIconFromArchive(right_panel.value, slot, gUnk_086678A0, icon, stack.GetAmount());
#endif
        } else {
            ClearSpriteMenuCellIcon(right_panel.value, slot);
        }
    }
}

extern "C" u32 func_080CEB80(void *);
void RefrigeratorSceneCore::ShowNextPage()
{
    DrawFridgePage(func_080CEB80(tilemap.value));
}

extern "C" u32 func_080CEBC0(void *);
void RefrigeratorSceneCore::ShowPreviousPage()
{
    DrawFridgePage(func_080CEBC0(tilemap.value));
}

void RefrigeratorSceneCore::UpdateDescription(i32 selection)
{
    char const * text = nullptr;
    item_description[0] = '\0';
    if (selection == 0) {
        if (!IsHeldItemEmpty(held_item))
            text = FormatMenuHeldItemDescription(this, item_description, held_item);
    } else if (selection <= 8) {
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
        if (!item.IsEmpty())
            text = FormatMenuRucksackItemDescription(this, item_description, item);
    } else {
        u32 page = tilemap.value->unk_BC;
        u32 index = page * 8 + GetItemIndex(selection, 0);
        if (!fridge->GetFoodStackAt(index)->IsEmpty()) {
            Food item = fridge->GetFoodStackAt(index)->GetFood();
            text = item.GetDesc();
        }
    }
    if (text)
        func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(text), 0, 0);
    else
        func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(gText_Fridge_EmptyDescription), 0, 0);
}

bool RefrigeratorSceneCore::ExchangeHeldItem(i32 selection, u32 page)
{
    bool result = true;
    if (selection != 0) {
        if (selection <= 8) {
            if (IsHeldItemEmpty(held_item)) {
                GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                if (!IsMenuItemIconEmpty(&icon)) {
                    left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                    left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    RucksackItem item = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                    func_0800F418(held_item, item);
                }
            } else {
                switch (held_item->GetKind()) {
                case HeldItem::KIND_FOOD:
                case HeldItem::KIND_ARTICLE: {
                    GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                    GameMenuItemIcon header = *GetMenuPanelHeaderIcon(left_panel.value);
                    if (!IsMenuItemIconEmpty(&icon)) {
                        left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                        left_panel->SetCellIcon(GetItemIndex(selection, 0), header.GetTiles(), header.GetPalette(), 1);
                        RucksackItem held = func_0800F294(held_item);
                        ClearHeldItem(held_item);
                        RucksackItem previous = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = held;
                        func_0800F418(held_item, previous);
                    } else {
                        left_panel->ClearHeaderIcon();
                        left_panel->SetCellIcon(GetItemIndex(selection, 0), header.GetTiles(), header.GetPalette(), 1);
                        RucksackItem held = func_0800F294(held_item);
                        ClearHeldItem(held_item);
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = held;
                    }
                    break;
                }
                case HeldItem::KIND_DOG:
                case HeldItem::KIND_CHICKEN:
                case HeldItem::KIND_BASKET:
                    result = false;
                    break;
                case HeldItem::KIND_ACTOR_GRAPHIC:
                    break;
                }
            }
        } else {
            u32 index = GetItemIndex(selection, page);
            FoodStack stack = *fridge->GetFoodStackAt(index);
            if (IsHeldItemEmpty(held_item)) {
                if (!stack.IsEmpty()) {
                    func_0800F3B0(held_item, stack.GetFood());
                    fridge->GetFoodStackAt(index)->SubtractAmount(1);
#if defined(REGION_JP)
                    left_panel->SetHeaderIcon(gUnk_083ED9FC, stack.GetFood().GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    left_panel->SetHeaderIcon(gUnk_086678A0, stack.GetFood().GetIconId(), 1);
#endif
                    if (tilemap.value->unk_BC == page) {
                        if (fridge->GetFoodStackAt(index)->IsEmpty())
                            right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                        else
                            right_panel->SetCellQuantity(GetItemIndex(selection, 0),
                                fridge->GetFoodStackAt(index)->GetAmount());
                    }
                }
            } else {
                switch (held_item->GetKind()) {
                case HeldItem::KIND_FOOD: {
                    Food held = func_0800F20C(held_item);
                    if (!stack.IsEmpty()) {
                        if (stack.GetAmount() > 1)
                            result = false;
                        else if (!func_0800F388(held_item)) {
                            ClearHeldItem(held_item);
                            func_0800F3B0(held_item, stack.GetFood());
                            *fridge->GetFoodStackAt(index) = FoodStack(held, 1);
#if defined(REGION_JP)
                            left_panel->SetHeaderIcon(gUnk_083ED9FC, stack.GetFood().GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                            left_panel->SetHeaderIcon(gUnk_086678A0, stack.GetFood().GetIconId(), 1);
#endif
                            if (tilemap.value->unk_BC == page) {
#if defined(REGION_JP)
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    gUnk_083ED9FC, held.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    gUnk_086678A0, held.GetIconId(), 1);
#endif
                            }
                        } else {
                            if (held.GetId() != stack.GetFood().GetId()) {
                                func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(gText_Fridge_WrappedGiftWarning), 0, 0);
                                phase = 1;
                            }
                            result = false;
                        }
                    } else {
                        if (!func_0800F388(held_item)) {
                            ClearHeldItem(held_item);
                            *fridge->GetFoodStackAt(index) = FoodStack(held, 1);
                            left_panel->ClearHeaderIcon();
                            if (tilemap.value->unk_BC == page) {
#if defined(REGION_JP)
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    gUnk_083ED9FC, held.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    gUnk_086678A0, held.GetIconId(), 1);
#endif
                            }
                        } else {
                            func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(gText_Fridge_WrappedGiftWarning), 0, 0);
                            phase = 1;
                            result = false;
                        }
                    }
                    break;
                }
                case HeldItem::KIND_ARTICLE:
                case HeldItem::KIND_DOG:
                case HeldItem::KIND_CHICKEN:
                case HeldItem::KIND_BASKET:
                    result = false;
                    break;
                case HeldItem::KIND_ACTOR_GRAPHIC:
                    break;
                }
            }
        }
    }
    return result;
}


asm_unified(
    ".text\n"
    "thumb_func_start MoveItem__21RefrigeratorSceneCoreii\n"
    "MoveItem__21RefrigeratorSceneCoreii:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x60\n"
    "adds r7, r0, #0\n"
    "str r1, [sp, #0x2c]\n"
    "mov sl, r2\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x30]\n"
    "cmp r2, #0\n"
    "bne .Lrefrigerator_8_002c\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x90\n"
    "ldr r0, [r0]\n"
    "bl func_080CF054\n"
    "adds r2, r0, #0\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "b .Lrefrigerator_8_0190\n"
    ".Lrefrigerator_8_002c:\n"
    "ldr r1, [sp, #0x2c]\n"
    "cmp r1, #0\n"
    "beq .Lrefrigerator_8_0034\n"
    "b .Lrefrigerator_8_0214\n"
    ".Lrefrigerator_8_0034:\n"
    "mov r2, sl\n"
    "cmp r2, #8\n"
    "bgt .Lrefrigerator_8_0048\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl ExchangeHeldItem__21RefrigeratorSceneCoreiUi\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0048:\n"
    "movs r3, #0xfc\n"
    "adds r3, r3, r7\n"
    "mov r8, r3\n"
    "ldr r0, [r3]\n"
    "bl IsHeldItemEmpty\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0070\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x94\n"
    "ldr r0, [r0]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "bl ExchangeHeldItem__21RefrigeratorSceneCoreiUi\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0070:\n"
    "mov r4, r8\n"
    "ldr r0, [r4]\n"
    "bl GetKind__C8HeldItem\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_007e\n"
    "b .Lrefrigerator_8_019e\n"
    ".Lrefrigerator_8_007e:\n"
    "mov r2, r8\n"
    "ldr r1, [r2]\n"
    "add r0, sp, #4\n"
    "bl func_0800F294\n"
    "mov r3, sp\n"
    "adds r3, #8\n"
    "str r3, [sp, #0x34]\n"
    "adds r0, r3, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C12RucksackItem\n"
    "adds r4, r7, #0\n"
    "adds r4, #0x94\n"
    "str r4, [sp, #0x3c]\n"
    "ldr r0, [r4]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "str r0, [sp, #0x38]\n"
    "add r6, sp, #0xc\n"
    "movs r0, #0x82\n"
    "lsls r0, r0, #1\n"
    "adds r0, r0, r7\n"
    "mov sb, r0\n"
    "ldr r0, [r0]\n"
    "ldr r1, [sp, #0x38]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #0xc]\n"
    "adds r0, r6, #0\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0158\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "bne .Lrefrigerator_8_0136\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "bl ClearHeldItem\n"
    "mov r2, sb\n"
    "ldr r0, [r2]\n"
    "ldr r1, [sp, #0x38]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r6, r0, #0\n"
    "add r5, sp, #0x10\n"
    "add r4, sp, #0x14\n"
    "adds r0, r4, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C12RucksackItem\n"
    "ldrb r1, [r4]\n"
    "mov r0, sp\n"
    "adds r0, #0x15\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "mov r1, sp\n"
    "adds r1, #0x16\n"
    "ldrb r1, [r1]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "adds r0, r5, #0\n"
    "movs r2, #1\n"
    "bl __9FoodStackG4FoodUi\n"
    "ldr r0, [sp, #0x10]\n"
    "str r0, [r6]\n"
    "ldr r0, [r7, #0x78]\n"
    "bl ClearMenuGridHeaderIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [sp, #0x34]\n"
    "bl .Lrefrigerator_8_0a22\n"
    ".Lrefrigerator_8_0136:\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrefrigerator_8_0154\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r1, #0x84\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r2, [sp, #0x30]\n"
    "str r2, [r0]\n"
    "bl .Lrefrigerator_8_0a80\n"
    ".align 2, 0\n"
    ".Lrefrigerator_8_0154: .word gText_Fridge_WrappedGiftWarning\n"
    ".Lrefrigerator_8_0158:\n"
    "ldr r0, [sp, #0x34]\n"
    "bl GetId__C4Food\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "adds r1, r6, #0\n"
    "bl GetFood__C9FoodStack\n"
    "adds r0, r4, #0\n"
    "bl GetId__C4Food\n"
    "eors r0, r5\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "bge .Lrefrigerator_8_01a6\n"
    "adds r0, r6, #0\n"
    "bl GetAmount__C9FoodStack\n"
    "cmp r0, #1\n"
    "bne .Lrefrigerator_8_019e\n"
    "ldr r4, [sp, #0x3c]\n"
    "ldr r0, [r4]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    ".Lrefrigerator_8_0190:\n"
    "bl ExchangeHeldItem__21RefrigeratorSceneCoreiUi\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "str r0, [sp, #0x30]\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_019e:\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x30]\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_01a6:\n"
    "adds r0, r6, #0\n"
    "bl GetAmount__C9FoodStack\n"
    "cmp r0, #0x63\n"
    "bne .Lrefrigerator_8_01b4\n"
    "bl .Lrefrigerator_8_0a40\n"
    ".Lrefrigerator_8_01b4:\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "bne .Lrefrigerator_8_01f6\n"
    "mov r2, r8\n"
    "ldr r0, [r2]\n"
    "bl ClearHeldItem\n"
    "mov r3, sb\n"
    "ldr r0, [r3]\n"
    "ldr r1, [sp, #0x38]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "movs r1, #1\n"
    "bl AddAmount__9FoodStackUi\n"
    "ldr r0, [r7, #0x78]\n"
    "bl ClearMenuGridHeaderIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r1, sb\n"
    "ldr r0, [r1]\n"
    "ldr r1, [sp, #0x38]\n"
    "bl .Lrefrigerator_8_0e6c\n"
    ".Lrefrigerator_8_01f6:\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrefrigerator_8_0210\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r2, #0x84\n"
    "lsls r2, r2, #1\n"
    "adds r0, r7, r2\n"
    "ldr r3, [sp, #0x30]\n"
    "str r3, [r0]\n"
    "b .Lrefrigerator_8_078c\n"
    ".align 2, 0\n"
    ".Lrefrigerator_8_0210: .word gText_Fridge_WrappedGiftWarning\n"
    ".Lrefrigerator_8_0214:\n"
    "ldr r0, [sp, #0x2c]\n"
    "cmp r0, #8\n"
    "ble .Lrefrigerator_8_021c\n"
    "b .Lrefrigerator_8_07fa\n"
    ".Lrefrigerator_8_021c:\n"
    "mov r1, sl\n"
    "cmp r1, #8\n"
    "ble .Lrefrigerator_8_0224\n"
    "b .Lrefrigerator_8_03ee\n"
    ".Lrefrigerator_8_0224:\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "add r1, sp, #4\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "add r4, sp, #0x18\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "add r4, sp, #0x10\n"
    "mov r8, r4\n"
    "movs r0, #0x80\n"
    "lsls r0, r0, #1\n"
    "adds r5, r7, r0\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #0x10]\n"
    "add r6, sp, #0x24\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #0x24]\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_02b0\n"
    "adds r0, r6, #0\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_02b0\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_02b0:\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0328\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x24]\n"
    "str r1, [r0]\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x28\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0x28]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #0x1c]\n"
    "ldr r3, [sp, #0x20]\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0328:\n"
    "adds r0, r6, #0\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0382\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x28\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0x28]\n"
    "str r0, [r4]\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x10]\n"
    "str r1, [r0]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "b .Lrefrigerator_8_03ce\n"
    ".Lrefrigerator_8_0382:\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x24]\n"
    "str r1, [r0]\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #0x10]\n"
    "str r1, [r0]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #0x1c]\n"
    "ldr r3, [sp, #0x20]\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    ".Lrefrigerator_8_03ce:\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #8]\n"
    "ldr r3, [sp, #0xc]\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_03ee:\n"
    "movs r1, #0x80\n"
    "lsls r1, r1, #1\n"
    "adds r1, r7, r1\n"
    "str r1, [sp, #0x40]\n"
    "ldr r4, [r1]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #4]\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x94\n"
    "ldr r0, [r0]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "mov sb, r0\n"
    "add r4, sp, #8\n"
    "movs r2, #0x82\n"
    "lsls r2, r2, #1\n"
    "adds r2, r7, r2\n"
    "str r2, [sp, #0x44]\n"
    "ldr r0, [r2]\n"
    "mov r1, sb\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #8]\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "mov r8, r4\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_051c\n"
    "mov r0, r8\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0456\n"
    "bl .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0456:\n"
    "add r5, sp, #0xc\n"
    "adds r0, r5, #0\n"
    "mov r1, r8\n"
    "bl GetFood__C9FoodStack\n"
    "ldr r3, [sp, #0x40]\n"
    "ldr r4, [r3]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "mov r8, r0\n"
    "add r6, sp, #0x10\n"
    "add r4, sp, #0x14\n"
    "adds r0, r4, #0\n"
    "adds r1, r5, #0\n"
    "movs r2, #3\n"
    "bl memcpy\n"
    "ldrb r1, [r4]\n"
    "mov r0, sp\n"
    "adds r0, #0x15\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "mov r1, sp\n"
    "adds r1, #0x16\n"
    "ldrb r1, [r1]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "adds r0, r6, #0\n"
    "bl __12RucksackItemG4Food\n"
    "ldr r0, [sp, #0x10]\n"
    "mov r4, r8\n"
    "str r0, [r4]\n"
    "ldr r1, [sp, #0x44]\n"
    "ldr r0, [r1]\n"
    "mov r1, sb\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "movs r1, #1\n"
    "bl SubtractAmount__9FoodStackUi\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, .Lrefrigerator_8_0500\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r4, #0\n"
    "bl SetMenuGridCellIconFromArchive\n"
    "ldr r1, [sp, #0x44]\n"
    "ldr r0, [r1]\n"
    "mov r1, sb\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0504\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "bl .Lrefrigerator_8_0dde\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0500: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0500: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_0504:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r2, [sp, #0x44]\n"
    "ldr r0, [r2]\n"
    "mov r1, sb\n"
    "bl .Lrefrigerator_8_0e6c\n"
    ".Lrefrigerator_8_051c:\n"
    "mov r0, r8\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0600\n"
    "add r0, sp, #4\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0534\n"
    "b .Lrefrigerator_8_0a80\n"
    ".Lrefrigerator_8_0534:\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_055c\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrefrigerator_8_0558\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r4, #0x84\n"
    "lsls r4, r4, #1\n"
    "adds r0, r7, r4\n"
    "ldr r1, [sp, #0x30]\n"
    "b .Lrefrigerator_8_0aca\n"
    ".align 2, 0\n"
    ".Lrefrigerator_8_0558: .word gText_Fridge_WrappedGiftWarning\n"
    ".Lrefrigerator_8_055c:\n"
    "add r6, sp, #0xc\n"
    "adds r0, r6, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C12RucksackItem\n"
    "ldr r3, [sp, #0x44]\n"
    "ldr r0, [r3]\n"
    "mov r1, sb\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "mov r8, r0\n"
    "add r5, sp, #0x10\n"
    "add r4, sp, #0x14\n"
    "adds r0, r4, #0\n"
    "adds r1, r6, #0\n"
    "movs r2, #3\n"
    "bl memcpy\n"
    "ldrb r1, [r4]\n"
    "mov r0, sp\n"
    "adds r0, #0x15\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "mov r1, sp\n"
    "adds r1, #0x16\n"
    "ldrb r1, [r1]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "adds r0, r5, #0\n"
    "movs r2, #1\n"
    "bl __9FoodStackG4FoodUi\n"
    "ldr r0, [sp, #0x10]\n"
    "mov r4, r8\n"
    "str r0, [r4]\n"
    "ldr r0, [sp, #0x40]\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0x10]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "adds r0, r6, #0\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, .Lrefrigerator_8_05fc\n"
    "ldr r1, [sp, #0x30]\n"
    "str r1, [sp]\n"
    "b .Lrefrigerator_8_0a32\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_05fc: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_05fc: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_0600:\n"
    "add r0, sp, #4\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_060c\n"
    "b .Lrefrigerator_8_0acc\n"
    ".Lrefrigerator_8_060c:\n"
    "add r5, sp, #0xc\n"
    "adds r0, r5, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C12RucksackItem\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "mov r1, r8\n"
    "bl GetFood__C9FoodStack\n"
    "adds r0, r5, #0\n"
    "bl GetId__C4Food\n"
    "adds r6, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetId__C4Food\n"
    "cmp r6, r0\n"
    "beq .Lrefrigerator_8_063e\n"
    "mov r0, r8\n"
    "bl GetAmount__C9FoodStack\n"
    "cmp r0, #1\n"
    "beq .Lrefrigerator_8_063e\n"
    "b .Lrefrigerator_8_0a80\n"
    ".Lrefrigerator_8_063e:\n"
    "add r0, sp, #0xc\n"
    "bl GetId__C4Food\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x10\n"
    "bl GetId__C4Food\n"
    "cmp r4, r0\n"
    "bne .Lrefrigerator_8_0652\n"
    "b .Lrefrigerator_8_075c\n"
    ".Lrefrigerator_8_0652:\n"
    "mov r0, r8\n"
    "bl GetAmount__C9FoodStack\n"
    "str r0, [sp, #0x48]\n"
    "cmp r0, #1\n"
    "beq .Lrefrigerator_8_0660\n"
    "b .Lrefrigerator_8_075c\n"
    ".Lrefrigerator_8_0660:\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0688\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrefrigerator_8_0684\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r4, #0x84\n"
    "lsls r4, r4, #1\n"
    "adds r0, r7, r4\n"
    "ldr r1, [sp, #0x48]\n"
    "b .Lrefrigerator_8_0aca\n"
    ".align 2, 0\n"
    ".Lrefrigerator_8_0684: .word gText_Fridge_WrappedGiftWarning\n"
    ".Lrefrigerator_8_0688:\n"
    "movs r3, #0x82\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "mov r1, sb\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x14\n"
    "mov sb, r0\n"
    "add r5, sp, #0x18\n"
    "adds r0, r5, #0\n"
    "add r1, sp, #0xc\n"
    "movs r2, #3\n"
    "bl memcpy\n"
    "ldrb r1, [r5]\n"
    "movs r2, #0x19\n"
    "add r2, sp\n"
    "mov r8, r2\n"
    "ldrb r0, [r2]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "mov r6, sp\n"
    "adds r6, #0x1a\n"
    "ldrb r1, [r6]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "mov r0, sb\n"
    "movs r2, #1\n"
    "bl __9FoodStackG4FoodUi\n"
    "ldr r0, [sp, #0x14]\n"
    "str r0, [r4]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "add r1, sp, #0x10\n"
    "movs r2, #3\n"
    "bl memcpy\n"
    "ldrb r1, [r5]\n"
    "mov r2, r8\n"
    "ldrb r0, [r2]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "ldrb r1, [r6]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "mov r0, sb\n"
    "bl __12RucksackItemG4Food\n"
    "ldr r0, [sp, #0x14]\n"
    "str r0, [r4]\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x10\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r6, .Lrefrigerator_8_0758\n"
    "ldr r0, [sp, #0x48]\n"
    "str r0, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "adds r2, r6, #0\n"
    "bl SetMenuGridCellIconFromArchive\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0xc\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r1, [sp, #0x48]\n"
    "str r1, [sp]\n"
    "b .Lrefrigerator_8_0bbc\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0758: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0758: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_075c:\n"
    "mov r0, r8\n"
    "bl GetAmount__C9FoodStack\n"
    "cmp r0, #0x63\n"
    "bne .Lrefrigerator_8_0768\n"
    "b .Lrefrigerator_8_0acc\n"
    ".Lrefrigerator_8_0768:\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0798\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrefrigerator_8_0794\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r3, #0x84\n"
    "lsls r3, r3, #1\n"
    "adds r1, r7, r3\n"
    "movs r0, #1\n"
    "str r0, [r1]\n"
    ".Lrefrigerator_8_078c:\n"
    "movs r4, #0\n"
    "str r4, [sp, #0x30]\n"
    "b .Lrefrigerator_8_0f20\n"
    ".align 2, 0\n"
    ".Lrefrigerator_8_0794: .word gText_Fridge_WrappedGiftWarning\n"
    ".Lrefrigerator_8_0798:\n"
    "movs r0, #0x82\n"
    "lsls r0, r0, #1\n"
    "adds r6, r7, r0\n"
    "ldr r0, [r6]\n"
    "mov r1, sb\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "movs r1, #1\n"
    "bl AddAmount__9FoodStackUi\n"
    "movs r1, #0x80\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x14\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0x14]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    "mov r1, sb\n"
    "b .Lrefrigerator_8_0e6c\n"
    ".Lrefrigerator_8_07fa:\n"
    "adds r2, r7, #0\n"
    "adds r2, #0x90\n"
    "str r2, [sp, #0x50]\n"
    "ldr r0, [r2]\n"
    "bl func_080CF054\n"
    "adds r2, r0, #0\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "str r0, [sp, #0x4c]\n"
    "ldr r3, [sp, #0x50]\n"
    "str r3, [sp, #0x5c]\n"
    "mov r4, sl\n"
    "cmp r4, #8\n"
    "ble .Lrefrigerator_8_081e\n"
    "b .Lrefrigerator_8_0bcc\n"
    ".Lrefrigerator_8_081e:\n"
    "movs r0, #0x82\n"
    "lsls r0, r0, #1\n"
    "adds r0, r0, r7\n"
    "mov sb, r0\n"
    "ldr r0, [r0]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #4]\n"
    "add r5, sp, #8\n"
    "movs r1, #0x80\n"
    "lsls r1, r1, #1\n"
    "adds r6, r7, r1\n"
    "ldr r4, [r6]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #8]\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "mov r8, r5\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_086e\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_086e\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_086e:\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0944\n"
    "ldr r4, [r6]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r6, r0, #0\n"
    "add r5, sp, #0xc\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C9FoodStack\n"
    "ldrb r1, [r4]\n"
    "mov r0, sp\n"
    "adds r0, #0x11\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "mov r1, sp\n"
    "adds r1, #0x12\n"
    "ldrb r1, [r1]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "adds r0, r5, #0\n"
    "bl __12RucksackItemG4Food\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r6]\n"
    "mov r2, sb\n"
    "ldr r0, [r2]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "movs r1, #1\n"
    "bl SubtractAmount__9FoodStackUi\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C9FoodStack\n"
    "adds r0, r5, #0\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, .Lrefrigerator_8_0940\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r4, #0\n"
    "bl SetMenuGridCellIconFromArchive\n"
    "ldr r1, [sp, #0x50]\n"
    "ldr r0, [r1]\n"
    "bl func_080CF054\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x94\n"
    "ldr r1, [r1]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lrefrigerator_8_0914\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0914:\n"
    "mov r2, sb\n"
    "ldr r0, [r2]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_092a\n"
    "b .Lrefrigerator_8_0dd8\n"
    ".Lrefrigerator_8_092a:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r3, sb\n"
    "ldr r0, [r3]\n"
    "b .Lrefrigerator_8_0e6a\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0940: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0940: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_0944:\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0a46\n"
    "mov r0, r8\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #0\n"
    "bne .Lrefrigerator_8_0a40\n"
    "mov r0, r8\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0984\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrefrigerator_8_0980\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r4, #0x84\n"
    "lsls r4, r4, #1\n"
    "adds r0, r7, r4\n"
    "ldr r1, [sp, #0x30]\n"
    "b .Lrefrigerator_8_0aca\n"
    ".align 2, 0\n"
    ".Lrefrigerator_8_0980: .word gText_Fridge_WrappedGiftWarning\n"
    ".Lrefrigerator_8_0984:\n"
    "ldr r4, [r6]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r6, sp, #0xc\n"
    "adds r0, r6, #0\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r4]\n"
    "mov r3, sb\n"
    "ldr r0, [r3]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "mov r1, r8\n"
    "bl GetFood__C12RucksackItem\n"
    "ldrb r1, [r4]\n"
    "mov r0, sp\n"
    "adds r0, #0x11\n"
    "ldrb r0, [r0]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "mov r1, sp\n"
    "adds r1, #0x12\n"
    "ldrb r1, [r1]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "adds r0, r6, #0\n"
    "movs r2, #1\n"
    "bl __9FoodStackG4FoodUi\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r5]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r4, [sp, #0x50]\n"
    "ldr r0, [r4]\n"
    "bl func_080CF054\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x94\n"
    "ldr r1, [r1]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lrefrigerator_8_0a0a\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0a0a:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "bl GetFood__C12RucksackItem\n"
    "adds r0, r6, #0\n"
    ".Lrefrigerator_8_0a22:\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, .Lrefrigerator_8_0a3c\n"
    "ldr r0, [sp, #0x30]\n"
    "str r0, [sp]\n"
    ".Lrefrigerator_8_0a32:\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lrefrigerator_8_0f20\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0a3c: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0a3c: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_0a40:\n"
    "movs r1, #0\n"
    "str r1, [sp, #0x30]\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0a46:\n"
    "mov r0, r8\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #0\n"
    "bne .Lrefrigerator_8_0acc\n"
    "add r5, sp, #0xc\n"
    "adds r0, r5, #0\n"
    "mov r1, r8\n"
    "bl GetFood__C12RucksackItem\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C9FoodStack\n"
    "adds r0, r4, #0\n"
    "bl GetId__C4Food\n"
    "adds r6, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetId__C4Food\n"
    "cmp r6, r0\n"
    "beq .Lrefrigerator_8_0a86\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9FoodStack\n"
    "cmp r0, #1\n"
    "beq .Lrefrigerator_8_0a86\n"
    ".Lrefrigerator_8_0a80:\n"
    "movs r3, #0\n"
    "str r3, [sp, #0x30]\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0a86:\n"
    "add r0, sp, #0x10\n"
    "bl GetId__C4Food\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0xc\n"
    "bl GetId__C4Food\n"
    "cmp r4, r0\n"
    "bne .Lrefrigerator_8_0a9a\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0a9a:\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9FoodStack\n"
    "str r0, [sp, #0x54]\n"
    "cmp r0, #1\n"
    "beq .Lrefrigerator_8_0aa8\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0aa8:\n"
    "mov r0, r8\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0ad8\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lrefrigerator_8_0ad4\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r4, #0x84\n"
    "lsls r4, r4, #1\n"
    "adds r0, r7, r4\n"
    "ldr r1, [sp, #0x54]\n"
    ".Lrefrigerator_8_0aca:\n"
    "str r1, [r0]\n"
    ".Lrefrigerator_8_0acc:\n"
    "movs r2, #0\n"
    "str r2, [sp, #0x30]\n"
    "b .Lrefrigerator_8_0f20\n"
    ".align 2, 0\n"
    ".Lrefrigerator_8_0ad4: .word gText_Fridge_WrappedGiftWarning\n"
    ".Lrefrigerator_8_0ad8:\n"
    "movs r3, #0x82\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x14\n"
    "mov sb, r0\n"
    "add r5, sp, #0x18\n"
    "adds r0, r5, #0\n"
    "add r1, sp, #0xc\n"
    "movs r2, #3\n"
    "bl memcpy\n"
    "ldrb r1, [r5]\n"
    "movs r2, #0x19\n"
    "add r2, sp\n"
    "mov r8, r2\n"
    "ldrb r0, [r2]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "mov r6, sp\n"
    "adds r6, #0x1a\n"
    "ldrb r1, [r6]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "mov r0, sb\n"
    "movs r2, #1\n"
    "bl __9FoodStackG4FoodUi\n"
    "ldr r0, [sp, #0x14]\n"
    "str r0, [r4]\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "add r1, sp, #0x10\n"
    "movs r2, #3\n"
    "bl memcpy\n"
    "ldrb r1, [r5]\n"
    "mov r2, r8\n"
    "ldrb r0, [r2]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "ldrb r1, [r6]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "mov r0, sb\n"
    "bl __12RucksackItemG4Food\n"
    "ldr r0, [sp, #0x14]\n"
    "str r0, [r4]\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x10\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r6, .Lrefrigerator_8_0bc8\n"
    "ldr r0, [sp, #0x54]\n"
    "str r0, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "adds r2, r6, #0\n"
    "bl SetMenuGridCellIconFromArchive\n"
    "ldr r1, [sp, #0x5c]\n"
    "ldr r0, [r1]\n"
    "bl func_080CF054\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x94\n"
    "ldr r1, [r1]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lrefrigerator_8_0b9e\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0b9e:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0xc\n"
    "bl GetIconId__C4Food\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, [sp, #0x54]\n"
    "str r2, [sp]\n"
    ".Lrefrigerator_8_0bbc:\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "adds r2, r6, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lrefrigerator_8_0f20\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0bc8: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0bc8: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_0bcc:\n"
    "adds r3, r7, #0\n"
    "adds r3, #0x94\n"
    "str r3, [sp, #0x58]\n"
    "ldr r0, [r3]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "mov r8, r0\n"
    "movs r4, #0x82\n"
    "lsls r4, r4, #1\n"
    "adds r6, r7, r4\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #4]\n"
    "add r0, sp, #8\n"
    "mov sb, r0\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #8]\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0c1e\n"
    "mov r0, sb\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0c1e\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0c1e:\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0cb4\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r1, [sp, #8]\n"
    "str r1, [r0]\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "add r1, sp, #0xc\n"
    "mov r8, r1\n"
    "mov r0, r8\n"
    "bl __9FoodStack\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearSpriteMenuCellIcon\n"
    "ldr r2, [sp, #0x50]\n"
    "ldr r0, [r2]\n"
    "bl func_080CF054\n"
    "ldr r3, [sp, #0x58]\n"
    "ldr r1, [r3]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lrefrigerator_8_0c78\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0c78:\n"
    "ldr r6, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "bl GetFood__C9FoodStack\n"
    "mov r0, r8\n"
    "bl GetIconId__C4Food\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "mov r0, sb\n"
    "bl GetAmount__C9FoodStack\n"
    "ldr r2, .Lrefrigerator_8_0cb0\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lrefrigerator_8_0f20\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0cb0: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0cb0: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_0cb4:\n"
    "mov r0, sb\n"
    "bl IsEmpty__C9FoodStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lrefrigerator_8_0d2c\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "add r5, sp, #0xc\n"
    "adds r0, r5, #0\n"
    "bl __9FoodStack\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r4]\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r1, [sp, #4]\n"
    "str r1, [r0]\n"
    "ldr r4, [r7, #0x7c]\n"
    "mov r8, r4\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r6, r0, #0\n"
    "adds r0, r5, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C9FoodStack\n"
    "adds r0, r5, #0\n"
    "bl GetIconId__C4Food\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9FoodStack\n"
    "ldr r2, .Lrefrigerator_8_0d28\n"
    "str r0, [sp]\n"
    "mov r0, r8\n"
    "adds r1, r6, #0\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "ldr r1, [sp, #0x50]\n"
    "ldr r0, [r1]\n"
    "bl func_080CF054\n"
    "ldr r2, [sp, #0x58]\n"
    "ldr r1, [r2]\n"
    "b .Lrefrigerator_8_0dce\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0d28: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0d28: .word gUnk_086678A0\n"
#endif
    ".Lrefrigerator_8_0d2c:\n"
    "add r4, sp, #0xc\n"
    "adds r0, r4, #0\n"
    "add r1, sp, #4\n"
    "bl GetFood__C9FoodStack\n"
    "adds r0, r4, #0\n"
    "bl GetId__C4Food\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0x10\n"
    "adds r0, r4, #0\n"
    "mov r1, sb\n"
    "bl GetFood__C9FoodStack\n"
    "adds r0, r4, #0\n"
    "bl GetId__C4Food\n"
    "movs r1, #0\n"
    "cmp r5, r0\n"
    "bne .Lrefrigerator_8_0d56\n"
    "movs r1, #1\n"
    ".Lrefrigerator_8_0d56:\n"
    "cmp r1, #0\n"
    "bne .Lrefrigerator_8_0d5c\n"
    "b .Lrefrigerator_8_0e80\n"
    ".Lrefrigerator_8_0d5c:\n"
    "mov r0, sb\n"
    "bl GetAmount__C9FoodStack\n"
    "adds r4, r0, #0\n"
    "movs r5, #0x63\n"
    "subs r4, r5, r4\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9FoodStack\n"
    "cmp r4, r0\n"
    "blo .Lrefrigerator_8_0dee\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x14\n"
    "bl __9FoodStack\n"
    "ldr r0, [sp, #0x14]\n"
    "str r0, [r4]\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9FoodStack\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl AddAmount__9FoodStackUi\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "bl GetAmount__C9FoodStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellQuantity\n"
    "ldr r3, [sp, #0x50]\n"
    "ldr r0, [r3]\n"
    "bl func_080CF054\n"
    "ldr r4, [sp, #0x58]\n"
    "ldr r1, [r4]\n"
    ".Lrefrigerator_8_0dce:\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lrefrigerator_8_0dd8\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0dd8:\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    ".Lrefrigerator_8_0dde:\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearSpriteMenuCellIcon\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0dee:\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "mov r0, sb\n"
    "bl GetAmount__C9FoodStack\n"
    "adds r1, r0, #0\n"
    "subs r1, r5, r1\n"
    "adds r0, r4, #0\n"
    "bl SubtractAmount__9FoodStackUi\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "adds r4, r0, #0\n"
    "mov r0, sb\n"
    "bl GetAmount__C9FoodStack\n"
    "adds r1, r0, #0\n"
    "subs r1, r5, r1\n"
    "adds r0, r4, #0\n"
    "bl AddAmount__9FoodStackUi\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "bl GetAmount__C9FoodStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellQuantity\n"
    "ldr r1, [sp, #0x50]\n"
    "ldr r0, [r1]\n"
    "bl func_080CF054\n"
    "ldr r2, [sp, #0x58]\n"
    "ldr r1, [r2]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "bne .Lrefrigerator_8_0f20\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    ".Lrefrigerator_8_0e6a:\n"
    "ldr r1, [sp, #0x4c]\n"
    ".Lrefrigerator_8_0e6c:\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "bl GetAmount__C9FoodStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellQuantity\n"
    "b .Lrefrigerator_8_0f20\n"
    ".Lrefrigerator_8_0e80:\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r1, [sp, #8]\n"
    "str r1, [r0]\n"
    "ldr r0, [r6]\n"
    "mov r1, r8\n"
    "bl GetFoodStackAt__6FridgeUi\n"
    "ldr r1, [sp, #4]\n"
    "str r1, [r0]\n"
    "ldr r6, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sl\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "add r3, sp, #0x14\n"
    "mov r8, r3\n"
    "mov r0, r8\n"
    "add r1, sp, #4\n"
    "bl GetFood__C9FoodStack\n"
    "mov r0, r8\n"
    "bl GetIconId__C4Food\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C9FoodStack\n"
    "ldr r1, .Lrefrigerator_8_0f34\n"
    "mov sl, r1\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "mov r2, sl\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "ldr r2, [sp, #0x50]\n"
    "ldr r0, [r2]\n"
    "bl func_080CF054\n"
    "ldr r3, [sp, #0x58]\n"
    "ldr r1, [r3]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "bne .Lrefrigerator_8_0f20\n"
    "ldr r6, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x2c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "bl GetFood__C9FoodStack\n"
    "mov r0, r8\n"
    "bl GetIconId__C4Food\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "mov r0, sb\n"
    "bl GetAmount__C9FoodStack\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "mov r2, sl\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    ".Lrefrigerator_8_0f20:\n"
    "add r4, sp, #0x30\n"
    "ldrb r0, [r4]\n"
    "add sp, #0x60\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lrefrigerator_8_0f34: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lrefrigerator_8_0f34: .word gUnk_086678A0\n"
#endif
    "\n"
);

void RefrigeratorSceneCore::ConfirmWrappedItemMove(i32 source, i32 destination)
{
    if (source == 0) {
        Food item = func_0800F20C(held_item);
        u32 index = GetItemIndex(destination, tilemap.value->unk_BC);
        FoodStack stack = *fridge->GetFoodStackAt(index);
        if (!stack.IsEmpty()) {
            Food previous = stack.GetFood();
            if (item.GetId() == previous.GetId()) {
                fridge->GetFoodStackAt(index)->AddAmount(1);
                ClearHeldItem(held_item);
                left_panel->ClearHeaderIcon();
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    fridge->GetFoodStackAt(index)->GetAmount());
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
                ClearHeldItem(held_item);
                func_0800F3B0(held_item, previous);

#if defined(REGION_JP)
                left_panel->SetHeaderIcon(gUnk_083ED9FC, previous.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                left_panel->SetHeaderIcon(gUnk_086678A0, previous.GetIconId(), 1);
#endif

#if defined(REGION_JP)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, item.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, item.GetIconId(), 1);
#endif
            }
        } else {
            *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
            ClearHeldItem(held_item);
            left_panel->ClearHeaderIcon();

#if defined(REGION_JP)
            right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, item.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, item.GetIconId(), 1);
#endif
        }
    } else if (source <= 8) {
        Food item = rucksack->GetItemAt(GetItemIndex(source, 0)).GetFood();
        u32 index = GetItemIndex(destination, tilemap.value->unk_BC);
        FoodStack stack = *fridge->GetFoodStackAt(index);
        if (!stack.IsEmpty()) {
            Food previous = stack.GetFood();
            if (item.GetId() == previous.GetId()) {
                fridge->GetFoodStackAt(index)->AddAmount(1);
                rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
                left_panel->ClearCellIcon(GetItemIndex(source, 0));
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    fridge->GetFoodStackAt(index)->GetAmount());
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
                rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem(previous);

#if defined(REGION_JP)
                left_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, previous.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                left_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, previous.GetIconId(), 1);
#endif

#if defined(REGION_JP)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, item.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, item.GetIconId(), 1);
#endif
            }
        } else {
            *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
            rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
            left_panel->ClearCellIcon(GetItemIndex(source, 0));

#if defined(REGION_JP)
            right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, item.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, item.GetIconId(), 1);
#endif
        }
    } else {
        if (source == destination)
            destination = 0;
        u32 index = GetItemIndex(source, func_080CF054(sprite.value));
        FoodStack stack = *fridge->GetFoodStackAt(index);
        if (destination == 0) {
            Food previous = func_0800F20C(held_item);
            if (!stack.IsEmpty()) {
                Food item = fridge->GetFoodStackAt(index)->GetFood();
                if (item.GetId() != previous.GetId()) {
                    ClearHeldItem(held_item);
                    func_0800F3B0(held_item, item);
                    *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);

#if defined(REGION_JP)
                    left_panel->SetHeaderIcon(gUnk_083ED9FC, item.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    left_panel->SetHeaderIcon(gUnk_086678A0, item.GetIconId(), 1);
#endif
                    u32 visible_page = tilemap.value->unk_BC;
                    if (visible_page == func_080CF054(sprite.value)) {

#if defined(REGION_JP)
                        right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, previous.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                        right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, previous.GetIconId(), 1);
#endif
                    }
                }
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);
                ClearHeldItem(held_item);
                left_panel->ClearHeaderIcon();
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value)) {

#if defined(REGION_JP)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, previous.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, previous.GetIconId(), 1);
#endif
                }
            }
        } else {
            Food previous = rucksack->GetItemAt(GetItemIndex(destination, 0)).GetFood();
            if (!stack.IsEmpty()) {
                Food item = fridge->GetFoodStackAt(index)->GetFood();
                if (item.GetId() != previous.GetId()) {
                    rucksack->GetItemAt(GetItemIndex(destination, 0)) = RucksackItem(item);
                    *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);

#if defined(REGION_JP)
                    left_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, item.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    left_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, item.GetIconId(), 1);
#endif
                    u32 visible_page = tilemap.value->unk_BC;
                    if (visible_page == func_080CF054(sprite.value)) {

#if defined(REGION_JP)
                        right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, previous.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                        right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, previous.GetIconId(), 1);
#endif
                    }
                }
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);
                rucksack->GetItemAt(GetItemIndex(destination, 0)) = RucksackItem();
                left_panel->ClearCellIcon(GetItemIndex(destination, 0));
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value)) {

#if defined(REGION_JP)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, previous.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, previous.GetIconId(), 1);
#endif
                }
            }
        }
    }
    sprite.value->Hide();
}


void RefrigeratorSceneCore::BeginDiscard(i32 selection)
{
    if (selection == 0) {
        if (IsHeldItemEmpty(held_item))
            return;
        switch (held_item->GetKind()) {
        case HeldItem::KIND_FOOD:
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Fridge_Yes, gText_Fridge_No, nullptr);
            phase = 3;
            break;
        case HeldItem::KIND_ARTICLE:
            if (!held_item->GetArticle().CanBeDiscarded()) {
                func_08050DC8(reinterpret_cast<void * const *>(&ui),
                    reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
                phase = 4;
                music.Start(0xC7);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_Fridge_Yes, gText_Fridge_No, nullptr);
                phase = 3;
            }
            break;
        default:
            func_08050DC8(reinterpret_cast<void * const *>(&ui),
                reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
            phase = 4;
            music.Start(0xC7);
            break;
        }
    } else if (selection <= 8) {
        GameMenuItemIcon const & icon = *GetMenuPanelItemIcon(
            left_panel.value, GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
        if (item.GetKind() == RucksackItem::KIND_ARTICLE) {
            if (!item.GetArticle().CanBeDiscarded()) {
                func_08050DC8(reinterpret_cast<void * const *>(&ui),
                    reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
                phase = 4;
                music.Start(0xC7);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_Fridge_Yes, gText_Fridge_No, nullptr);
                phase = 3;
            }
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Fridge_Yes, gText_Fridge_No, nullptr);
            phase = 3;
        }
    } else {
        GameMenuItemIcon const & icon = *GetSpriteMenuCellIcon(
            right_panel.value, GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
            gText_Fridge_Yes, gText_Fridge_No, nullptr);
        phase = 3;
    }
}



void RefrigeratorSceneCore::DiscardItem(i32 selection)
{
    if (selection == 0)
    {
        ClearHeldItem(held_item);
        ClearMenuGridHeaderIcon(left_panel.value);
    }
    else if (selection <= 8)
    {
        RucksackItem item =
            rucksack->ExtractItemAt(GetItemIndex(selection, 0));
        ClearMenuGridCellIcon(left_panel.value, GetItemIndex(selection, 0));
    }
    else
    {
        i32 index = GetItemIndex(selection, tilemap.value->unk_BC);
        FoodStack * slot = fridge->GetFoodStackAt(index);
        FoodStack empty;
        *slot = empty;
        ClearSpriteMenuCellIcon(right_panel.value, GetItemIndex(selection, 0));
    }
}

void RefrigeratorSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    func_080CE294(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        count, gText_Fridge_Items, true);
    func_080CB090(left_panel.value);
    DrawRucksackItems(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        8, gText_Fridge_Title, false);
    func_080CC310(right_panel.value);
    tilemap = new GameSceneMenuTilemapData(this);
    DrawFridgePage(tilemap.value->unk_BC);
    func_080CE598(tilemap.value);
    cursor = new GameSceneMenuCursorData(this, 1);
    sprite = new GameSceneMenuSpriteData(this);
    UpdateDescription(cursor.value->selection);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(reinterpret_cast<void * const *>(this))->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(reinterpret_cast<void * const *>(this))));
    blend.Begin(0x889, 1, 1);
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
        switch (phase)
        {
        case 0:
            if (static_cast<u8>(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)) & DPAD_UP))
            {
                if (cursor.value->selection > 9)
                {
                    if (cursor.value->selection <= 13)
                        ShowPreviousPage();
                }
                cursor.value->MoveUp();
                music.Start(0xCB);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)) & DPAD_DOWN))
            {
                if (cursor.value->selection > 13)
                    ShowNextPage();
                cursor.value->MoveDown();
                music.Start(0xCB);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(reinterpret_cast<void * const *>(this)) & DPAD_RIGHT))
            {
                cursor.value->MoveRight();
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
                    {
                        if (cursor.value->selection <= 8)
                            sprite.value->Show(cursor.value->selection, 0);
                        else
                            sprite.value->Show(cursor.value->selection, tilemap.value->unk_BC);
                    }
                    else
                    {
                        i32 selection = cursor.value->selection;
                        if (selection == static_cast<i32>(func_080CF050(sprite.value)))
                        {
                            if (static_cast<i32>(func_080CF050(sprite.value)) > 9)
                            {
                                u32 page = tilemap.value->unk_BC;
                                if (page != func_080CF054(sprite.value))
                                {
                                    if (MoveItem(static_cast<i32>(func_080CF050(sprite.value)), cursor.value->selection))
                                    {
                                        UpdateDescription(cursor.value->selection);
                                        music.Start(0xC5);
                                        sprite.value->Hide();
                                    }
                                    else if (phase != 1)
                                        music.Start(0xC7);
                                    goto update_selection;
                                }
                            }
                            i32 source = static_cast<i32>(func_080CF050(sprite.value));
                            if (ExchangeHeldItem(source, func_080CF054(sprite.value)))
                            {
                                UpdateDescription(cursor.value->selection);
                                music.Start(0xC5);
                                sprite.value->Hide();
                            }
                            else if (phase != 1)
                                music.Start(0xC7);
                        }
                        else if (MoveItem(static_cast<i32>(func_080CF050(sprite.value)), cursor.value->selection))
                        {
                            UpdateDescription(cursor.value->selection);
                            music.Start(0xC5);
                            sprite.value->Hide();
                        }
                        else if (phase != 1)
                            music.Start(0xC7);
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(reinterpret_cast<void * const *>(this)) & B_BUTTON))
                {
                    if (sprite.value->unk_84)
                        sprite.value->Hide();
                    else if (!blend.IsQueued())
                    {
                        finished = true;
                        blend.End(0x889, 1, 1);
                        GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(reinterpret_cast<void * const *>(this)) & START_BUTTON))
                    BeginDiscard(cursor.value->selection);
            }
        update_selection:
            if (previous != cursor.value->selection)
                UpdateDescription(cursor.value->selection);
            break;
        case 1:
            if (unk_88 == 3)
            {
                func_08050E0C(&ui, gText_Fridge_Yes, gText_Fridge_No, nullptr, nullptr, nullptr, nullptr, nullptr);
                phase = 2;
            }
            break;
        case 2:
            if (unk_88 == 3)
            {
                switch (ui.GetChoiceResult())
                {
                case 1:
                    ConfirmWrappedItemMove(static_cast<i32>(func_080CF050(sprite.value)), cursor.value->selection);
                    break;
                case 2:
                    sprite.value->Hide();
                    break;
                }
                UpdateDescription(cursor.value->selection);
                phase = 0;
            }
            break;
        case 3:
            if (unk_88 == 3)
            {
                if (ui.GetChoiceResult() == 1)
                    DiscardItem(cursor.value->selection);
                UpdateDescription(cursor.value->selection);
                phase = 0;
            }
            break;
        case 4:
            if (unk_88 == 3)
            {
                UpdateDescription(cursor.value->selection);
                phase = 0;
            }
            break;
        }
    }
}

RefrigeratorScene::RefrigeratorScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new RefrigeratorSceneCore(image)), continuation(next)
{
}

inline RefrigeratorSceneCoreOwner::~RefrigeratorSceneCoreOwner() { delete value; }

RefrigeratorScene::~RefrigeratorScene()
{
}

SceneTransitionOwner RefrigeratorScene::Run()
{
    core.value->Run();
    return continuation;
}

// The leading library literal is emitted through the existing <new> dependency.
#include FOMT_TEXT_INCLUDE(scene_refrigerator.cc)
