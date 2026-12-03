#include "game_menu_item_icon_ops.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_shelf.hh"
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

ShelfSceneCore::ShelfSceneCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image)
    , held_item(&save->farmer.held_item)
    , rucksack(&save->farmer.rucksack)
    , shelf(save->farm.farm_house.GetShelf())
    , phase(0)
{
}

ShelfSceneCore::~ShelfSceneCore()
{
}

void ShelfSceneCore::DrawRucksackItems(u32 count)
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


void ShelfSceneCore::DrawShelfPage(u32 page)
{
    for (u32 slot = 0; slot < 8; ++slot) {
        ArticleStack stack = *shelf->GetArticleStackAt(page * 8 + slot);
        if (!stack.IsEmpty()) {
            u16 icon = stack.GetArticle().GetIconId();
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
void ShelfSceneCore::ShowNextPage()
{
    DrawShelfPage(func_080CEB80(tilemap.value));
}

extern "C" u32 func_080CEBC0(void *);
void ShelfSceneCore::ShowPreviousPage()
{
    DrawShelfPage(func_080CEBC0(tilemap.value));
}

void ShelfSceneCore::UpdateDescription(i32 selection)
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
        if (!shelf->GetArticleStackAt(index)->IsEmpty()) {
            Article item = shelf->GetArticleStackAt(index)->GetArticle();
            text = item.GetDesc();
        }
    }
    if (text)
        func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(text), 0, 0);
    else
        func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(gText_Shelf_EmptyDescription), 0, 0);
}

bool ShelfSceneCore::ExchangeHeldItem(i32 selection, u32 page)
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
            ArticleStack stack = *shelf->GetArticleStackAt(index);
            if (IsHeldItemEmpty(held_item)) {
                if (!stack.IsEmpty()) {
                    func_0800F3E8(held_item, stack.GetArticle());
                    shelf->GetArticleStackAt(index)->SubtractAmount(1);
#if defined(REGION_JP)
                    left_panel->SetHeaderIcon(gUnk_083ED9FC, stack.GetArticle().GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    left_panel->SetHeaderIcon(gUnk_086678A0, stack.GetArticle().GetIconId(), 1);
#endif
                    if (tilemap.value->unk_BC == page) {
                        if (shelf->GetArticleStackAt(index)->IsEmpty())
                            right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                        else
                            right_panel->SetCellQuantity(GetItemIndex(selection, 0),
                                shelf->GetArticleStackAt(index)->GetAmount());
                    }
                }
            } else {
                switch (held_item->GetKind()) {
                case HeldItem::KIND_ARTICLE: {
                    Article held = held_item->GetArticle();
                    if (!stack.IsEmpty()) {
                        if (stack.GetAmount() > 1)
                            result = false;
                        else if (!func_0800F388(held_item)) {
                            ClearHeldItem(held_item);
                            func_0800F3E8(held_item, stack.GetArticle());
                            *shelf->GetArticleStackAt(index) = ArticleStack(held, 1);
#if defined(REGION_JP)
                            left_panel->SetHeaderIcon(gUnk_083ED9FC, stack.GetArticle().GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                            left_panel->SetHeaderIcon(gUnk_086678A0, stack.GetArticle().GetIconId(), 1);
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
                            if (held.GetId() != stack.GetArticle().GetId()) {
                                func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(gText_Shelf_WrappedGiftWarning), 0, 0);
                                phase = 1;
                            }
                            result = false;
                        }
                    } else {
                        if (!func_0800F388(held_item)) {
                            ClearHeldItem(held_item);
                            *shelf->GetArticleStackAt(index) = ArticleStack(held, 1);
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
                            func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(gText_Shelf_WrappedGiftWarning), 0, 0);
                            phase = 1;
                            result = false;
                        }
                    }
                    break;
                }
                case HeldItem::KIND_FOOD:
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
    "thumb_func_start MoveItem__14ShelfSceneCoreii\n"
    "MoveItem__14ShelfSceneCoreii:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x5c\n"
    "adds r7, r0, #0\n"
    "str r1, [sp, #0x3c]\n"
    "mov sb, r2\n"
    "movs r0, #1\n"
    "str r0, [sp, #0x40]\n"
    "cmp r2, #0\n"
    "bne .Lshelf_8_002c\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x90\n"
    "ldr r0, [r0]\n"
    "bl func_080CF054\n"
    "adds r2, r0, #0\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "b .Lshelf_8_017e\n"
    ".Lshelf_8_002c:\n"
    "ldr r1, [sp, #0x3c]\n"
    "cmp r1, #0\n"
    "beq .Lshelf_8_0034\n"
    "b .Lshelf_8_01fc\n"
    ".Lshelf_8_0034:\n"
    "mov r2, sb\n"
    "cmp r2, #8\n"
    "bgt .Lshelf_8_0048\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl ExchangeHeldItem__14ShelfSceneCoreiUi\n"
    "bl .Lshelf_8_0e76\n"
    ".Lshelf_8_0048:\n"
    "adds r6, r7, #0\n"
    "adds r6, #0xfc\n"
    "ldr r0, [r6]\n"
    "bl IsHeldItemEmpty\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_006e\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x94\n"
    "ldr r0, [r0]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "bl ExchangeHeldItem__14ShelfSceneCoreiUi\n"
    "bl .Lshelf_8_0e76\n"
    ".Lshelf_8_006e:\n"
    "ldr r0, [r6]\n"
    "bl GetKind__C8HeldItem\n"
    "cmp r0, #1\n"
    "beq .Lshelf_8_007c\n"
    "bl .Lshelf_8_09de\n"
    ".Lshelf_8_007c:\n"
    "ldr r1, [r6]\n"
    "add r0, sp, #4\n"
    "bl func_0800F294\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12RucksackItem\n"
    "add r4, sp, #0x2c\n"
    "strb r0, [r4]\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x94\n"
    "str r0, [sp, #0x44]\n"
    "ldr r0, [r0]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "mov sl, r0\n"
    "add r5, sp, #8\n"
    "movs r1, #0x82\n"
    "lsls r1, r1, #1\n"
    "adds r1, r1, r7\n"
    "mov r8, r1\n"
    "ldr r0, [r1]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "adds r0, r5, #0\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0140\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "bne .Lshelf_8_0120\n"
    "ldr r0, [r6]\n"
    "bl ClearHeldItem\n"
    "mov r2, r8\n"
    "ldr r0, [r2]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12RucksackItem\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "movs r2, #1\n"
    "bl __12ArticleStackG7ArticleUi\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r0, [r7, #0x78]\n"
    "bl ClearMenuGridHeaderIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x2c\n"
    "bl .Lshelf_8_0978\n"
    ".Lshelf_8_0120:\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lshelf_8_013c\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r1, #0x84\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r2, [sp, #0x40]\n"
    "str r2, [r0]\n"
    "bl .Lshelf_8_09de\n"
    ".align 2, 0\n"
    ".Lshelf_8_013c: .word gText_Shelf_WrappedGiftWarning\n"
    ".Lshelf_8_0140:\n"
    "adds r0, r4, #0\n"
    "bl GetId__C7Article\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x2d\n"
    "strb r1, [r0]\n"
    "bl GetId__C7Article\n"
    "eors r0, r4\n"
    "rsbs r1, r0, #0\n"
    "orrs r1, r0\n"
    "cmp r1, #0\n"
    "bge .Lshelf_8_018c\n"
    "adds r0, r5, #0\n"
    "bl GetAmount__C12ArticleStack\n"
    "cmp r0, #1\n"
    "beq .Lshelf_8_0172\n"
    "bl .Lshelf_8_0a28\n"
    ".Lshelf_8_0172:\n"
    "ldr r1, [sp, #0x44]\n"
    "ldr r0, [r1]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    ".Lshelf_8_017e:\n"
    "bl ExchangeHeldItem__14ShelfSceneCoreiUi\n"
    "lsls r0, r0, #0x18\n"
    "lsrs r0, r0, #0x18\n"
    "str r0, [sp, #0x40]\n"
    "bl .Lshelf_8_0e76\n"
    ".Lshelf_8_018c:\n"
    "adds r0, r5, #0\n"
    "bl GetAmount__C12ArticleStack\n"
    "cmp r0, #0x63\n"
    "bne .Lshelf_8_019a\n"
    "bl .Lshelf_8_09de\n"
    ".Lshelf_8_019a:\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "bne .Lshelf_8_01da\n"
    "ldr r0, [r6]\n"
    "bl ClearHeldItem\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "movs r1, #1\n"
    "bl AddAmount__12ArticleStackUi\n"
    "ldr r0, [r7, #0x78]\n"
    "bl ClearMenuGridHeaderIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r2, r8\n"
    "ldr r0, [r2]\n"
    "mov r1, sl\n"
    "bl .Lshelf_8_0db6\n"
    ".Lshelf_8_01da:\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lshelf_8_01f8\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r3, #0x84\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldr r1, [sp, #0x40]\n"
    "str r1, [r0]\n"
    "bl .Lshelf_8_0a28\n"
    ".align 2, 0\n"
    ".Lshelf_8_01f8: .word gText_Shelf_WrappedGiftWarning\n"
    ".Lshelf_8_01fc:\n"
    "ldr r3, [sp, #0x3c]\n"
    "cmp r3, #8\n"
    "ble .Lshelf_8_0204\n"
    "b .Lshelf_8_0772\n"
    ".Lshelf_8_0204:\n"
    "mov r0, sb\n"
    "cmp r0, #8\n"
    "ble .Lshelf_8_020c\n"
    "b .Lshelf_8_03d2\n"
    ".Lshelf_8_020c:\n"
    "add r4, sp, #0x10\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "adds r1, r3, #0\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "add r4, sp, #0x1c\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetMenuPanelItemIcon\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r4!, {r1, r2, r3}\n"
    "movs r0, #0x80\n"
    "lsls r0, r0, #1\n"
    "adds r5, r7, r0\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #4]\n"
    "add r6, sp, #8\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #8]\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0294\n"
    "adds r0, r6, #0\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0294\n"
    "bl .Lshelf_8_0e76\n"
    ".Lshelf_8_0294:\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_030c\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #8]\n"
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
    "add r0, sp, #0x28\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0x28]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #0x20]\n"
    "ldr r3, [sp, #0x24]\n"
    "ldr r0, [sp, #0x40]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "bl .Lshelf_8_0e76\n"
    ".Lshelf_8_030c:\n"
    "adds r0, r6, #0\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0366\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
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
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #4]\n"
    "str r1, [r0]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "b .Lshelf_8_03b2\n"
    ".Lshelf_8_0366:\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #8]\n"
    "str r1, [r0]\n"
    "ldr r4, [r5]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r1, [sp, #4]\n"
    "str r1, [r0]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #0x20]\n"
    "ldr r3, [sp, #0x24]\n"
    "ldr r0, [sp, #0x40]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    ".Lshelf_8_03b2:\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "ldr r2, [sp, #0x14]\n"
    "ldr r3, [sp, #0x18]\n"
    "ldr r0, [sp, #0x40]\n"
    "str r0, [sp]\n"
    "adds r0, r4, #0\n"
    "bl SetMenuGridCellIconFromData\n"
    "bl .Lshelf_8_0e76\n"
    ".Lshelf_8_03d2:\n"
    "movs r1, #0x80\n"
    "lsls r1, r1, #1\n"
    "adds r1, r7, r1\n"
    "str r1, [sp, #0x48]\n"
    "ldr r4, [r1]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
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
    "mov r1, sb\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "mov sl, r0\n"
    "add r4, sp, #8\n"
    "movs r2, #0x82\n"
    "lsls r2, r2, #1\n"
    "adds r2, r2, r7\n"
    "mov r8, r2\n"
    "ldr r0, [r2]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_04e0\n"
    "add r0, sp, #8\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_043e\n"
    "bl .Lshelf_8_0e76\n"
    ".Lshelf_8_043e:\n"
    "add r0, sp, #8\n"
    "bl GetArticle__C12ArticleStack\n"
    "mov r5, sp\n"
    "adds r5, #0x2e\n"
    "strb r0, [r5]\n"
    "ldr r3, [sp, #0x48]\n"
    "ldr r4, [r3]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0xc\n"
    "ldrb r1, [r5]\n"
    "bl __12RucksackItemG7Article\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r4]\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "movs r1, #1\n"
    "bl SubtractAmount__12ArticleStackUi\n"
    "ldr r6, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetIconId__C7Article\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, .Lshelf_8_04c4\n"
    "ldr r0, [sp, #0x40]\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r4, #0\n"
    "bl SetMenuGridCellIconFromArchive\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_04c8\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "bl .Lshelf_8_0d28\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_04c4: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_04c4: .word gUnk_086678A0\n"
#endif
    ".Lshelf_8_04c8:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r2, r8\n"
    "ldr r0, [r2]\n"
    "mov r1, sl\n"
    "bl .Lshelf_8_0db6\n"
    ".Lshelf_8_04e0:\n"
    "add r0, sp, #8\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_059a\n"
    "add r0, sp, #4\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #1\n"
    "beq .Lshelf_8_04f8\n"
    "b .Lshelf_8_09de\n"
    ".Lshelf_8_04f8:\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0524\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lshelf_8_0520\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r1, #0x84\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r2, [sp, #0x40]\n"
    "str r2, [r0]\n"
    "b .Lshelf_8_09de\n"
    ".align 2, 0\n"
    ".Lshelf_8_0520: .word gText_Shelf_WrappedGiftWarning\n"
    ".Lshelf_8_0524:\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12RucksackItem\n"
    "mov r6, sp\n"
    "adds r6, #0x2f\n"
    "strb r0, [r6]\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r4, r0, #0\n"
    "add r5, sp, #0xc\n"
    "ldrb r1, [r6]\n"
    "adds r0, r5, #0\n"
    "movs r2, #1\n"
    "bl __12ArticleStackG7ArticleUi\n"
    "adds r0, r4, #0\n"
    "adds r1, r5, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r2, [sp, #0x48]\n"
    "ldr r4, [r2]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "adds r0, r6, #0\n"
    "b .Lshelf_8_0978\n"
    ".Lshelf_8_059a:\n"
    "add r0, sp, #4\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #1\n"
    "beq .Lshelf_8_05a6\n"
    "b .Lshelf_8_0998\n"
    ".Lshelf_8_05a6:\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12RucksackItem\n"
    "add r5, sp, #0x30\n"
    "strb r0, [r5]\n"
    "add r0, sp, #8\n"
    "bl GetArticle__C12ArticleStack\n"
    "mov r4, sp\n"
    "adds r4, #0x31\n"
    "strb r0, [r4]\n"
    "adds r0, r5, #0\n"
    "bl GetId__C7Article\n"
    "adds r6, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetId__C7Article\n"
    "cmp r6, r0\n"
    "beq .Lshelf_8_05da\n"
    "add r0, sp, #8\n"
    "bl GetAmount__C12ArticleStack\n"
    "cmp r0, #1\n"
    "beq .Lshelf_8_05da\n"
    "b .Lshelf_8_0a28\n"
    ".Lshelf_8_05da:\n"
    "add r0, sp, #0x30\n"
    "bl GetId__C7Article\n"
    "adds r4, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x31\n"
    "bl GetId__C7Article\n"
    "cmp r4, r0\n"
    "beq .Lshelf_8_06d4\n"
    "add r0, sp, #8\n"
    "bl GetAmount__C12ArticleStack\n"
    "mov r8, r0\n"
    "cmp r0, #1\n"
    "bne .Lshelf_8_06d4\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0624\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lshelf_8_0620\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r3, #0x84\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "mov r1, r8\n"
    "str r1, [r0]\n"
    "b .Lshelf_8_0a28\n"
    ".align 2, 0\n"
    ".Lshelf_8_0620: .word gText_Shelf_WrappedGiftWarning\n"
    ".Lshelf_8_0624:\n"
    "movs r3, #0x82\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "add r0, sp, #0x30\n"
    "ldrb r1, [r0]\n"
    "adds r0, r4, #0\n"
    "movs r2, #1\n"
    "bl __12ArticleStackG7ArticleUi\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "movs r1, #0x80\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r5, [r0]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r5, r0, #0\n"
    "movs r2, #0x31\n"
    "add r2, sp\n"
    "ldrb r1, [r2]\n"
    "adds r0, r4, #0\n"
    "bl __12RucksackItemG7Article\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r5]\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x31\n"
    "bl GetIconId__C7Article\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r6, .Lshelf_8_06d0\n"
    "mov r0, r8\n"
    "str r0, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "adds r2, r6, #0\n"
    "bl SetMenuGridCellIconFromArchive\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0x30\n"
    "bl GetIconId__C7Article\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "mov r1, r8\n"
    "str r1, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "adds r2, r6, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lshelf_8_0e76\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_06d0: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_06d0: .word gUnk_086678A0\n"
#endif
    ".Lshelf_8_06d4:\n"
    "add r0, sp, #8\n"
    "bl GetAmount__C12ArticleStack\n"
    "cmp r0, #0x63\n"
    "bne .Lshelf_8_06e0\n"
    "b .Lshelf_8_0a28\n"
    ".Lshelf_8_06e0:\n"
    "add r0, sp, #4\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0710\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lshelf_8_070c\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r3, #0x84\n"
    "lsls r3, r3, #1\n"
    "adds r1, r7, r3\n"
    "movs r0, #1\n"
    "str r0, [r1]\n"
    "movs r0, #0\n"
    "str r0, [sp, #0x40]\n"
    "b .Lshelf_8_0e76\n"
    ".align 2, 0\n"
    ".Lshelf_8_070c: .word gText_Shelf_WrappedGiftWarning\n"
    ".Lshelf_8_0710:\n"
    "movs r1, #0x82\n"
    "lsls r1, r1, #1\n"
    "adds r6, r7, r1\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "movs r1, #1\n"
    "bl AddAmount__12ArticleStackUi\n"
    "movs r2, #0x80\n"
    "lsls r2, r2, #1\n"
    "adds r0, r7, r2\n"
    "ldr r4, [r0]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #0xc\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r4]\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "b .Lshelf_8_0db6\n"
    ".Lshelf_8_0772:\n"
    "adds r3, r7, #0\n"
    "adds r3, #0x90\n"
    "str r3, [sp, #0x50]\n"
    "ldr r0, [r3]\n"
    "bl func_080CF054\n"
    "adds r2, r0, #0\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "str r0, [sp, #0x4c]\n"
    "ldr r0, [sp, #0x50]\n"
    "str r0, [sp, #0x58]\n"
    "mov r1, sb\n"
    "cmp r1, #8\n"
    "ble .Lshelf_8_0796\n"
    "b .Lshelf_8_0af4\n"
    ".Lshelf_8_0796:\n"
    "movs r2, #0x82\n"
    "lsls r2, r2, #1\n"
    "adds r2, r2, r7\n"
    "mov r8, r2\n"
    "ldr r0, [r2]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "adds r6, r7, r3\n"
    "ldr r4, [r6]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "ldr r0, [r0]\n"
    "str r0, [sp, #8]\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_07e8\n"
    "add r0, sp, #8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_07e8\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_07e8:\n"
    "add r0, sp, #8\n"
    "bl IsEmpty__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_08a8\n"
    "ldr r4, [r6]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl __12RucksackItemG7Article\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r5]\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "movs r1, #1\n"
    "bl SubtractAmount__12ArticleStackUi\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x32\n"
    "strb r1, [r0]\n"
    "bl GetIconId__C7Article\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, .Lshelf_8_08a4\n"
    "ldr r0, [sp, #0x40]\n"
    "str r0, [sp]\n"
    "adds r0, r5, #0\n"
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
    "beq .Lshelf_8_087a\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_087a:\n"
    "mov r2, r8\n"
    "ldr r0, [r2]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0890\n"
    "b .Lshelf_8_0d22\n"
    ".Lshelf_8_0890:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r3, r8\n"
    "ldr r0, [r3]\n"
    "b .Lshelf_8_0db4\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_08a4: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_08a4: .word gUnk_086678A0\n"
#endif
    ".Lshelf_8_08a8:\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_099e\n"
    "add r0, sp, #8\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #1\n"
    "bne .Lshelf_8_0998\n"
    "add r0, sp, #8\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_08e8\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lshelf_8_08e4\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r1, #0x84\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r2, [sp, #0x40]\n"
    "str r2, [r0]\n"
    "b .Lshelf_8_09de\n"
    ".align 2, 0\n"
    ".Lshelf_8_08e4: .word gText_Shelf_WrappedGiftWarning\n"
    ".Lshelf_8_08e8:\n"
    "ldr r4, [r6]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "adds r0, r4, #0\n"
    "bl __12RucksackItem\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r5]\n"
    "mov r1, r8\n"
    "ldr r0, [r1]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r5, r0, #0\n"
    "add r0, sp, #8\n"
    "bl GetArticle__C12RucksackItem\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "movs r2, #1\n"
    "bl __12ArticleStackG7ArticleUi\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r4, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearMenuGridCellIcon\n"
    "ldr r2, [sp, #0x50]\n"
    "ldr r0, [r2]\n"
    "bl func_080CF054\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x94\n"
    "ldr r1, [r1]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lshelf_8_095c\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_095c:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #8\n"
    "bl GetArticle__C12RucksackItem\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x33\n"
    "strb r1, [r0]\n"
    ".Lshelf_8_0978:\n"
    "bl GetIconId__C7Article\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r2, .Lshelf_8_0994\n"
    "ldr r0, [sp, #0x40]\n"
    "str r0, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lshelf_8_0e76\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_0994: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_0994: .word gUnk_086678A0\n"
#endif
    ".Lshelf_8_0998:\n"
    "movs r1, #0\n"
    "str r1, [sp, #0x40]\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_099e:\n"
    "add r0, sp, #8\n"
    "bl GetKind__C12RucksackItem\n"
    "cmp r0, #1\n"
    "bne .Lshelf_8_0a28\n"
    "add r0, sp, #8\n"
    "bl GetArticle__C12RucksackItem\n"
    "mov r5, sp\n"
    "adds r5, #0x35\n"
    "strb r0, [r5]\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12ArticleStack\n"
    "add r4, sp, #0x34\n"
    "strb r0, [r4]\n"
    "adds r0, r4, #0\n"
    "bl GetId__C7Article\n"
    "adds r6, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetId__C7Article\n"
    "mov sl, r5\n"
    "mov r8, r4\n"
    "cmp r6, r0\n"
    "beq .Lshelf_8_09e4\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C12ArticleStack\n"
    "cmp r0, #1\n"
    "beq .Lshelf_8_09e4\n"
    ".Lshelf_8_09de:\n"
    "movs r3, #0\n"
    "str r3, [sp, #0x40]\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_09e4:\n"
    "mov r0, r8\n"
    "bl GetId__C7Article\n"
    "adds r4, r0, #0\n"
    "mov r0, sl\n"
    "bl GetId__C7Article\n"
    "cmp r4, r0\n"
    "bne .Lshelf_8_09f8\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_09f8:\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r6, r0, #0\n"
    "cmp r6, #1\n"
    "beq .Lshelf_8_0a06\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_0a06:\n"
    "add r0, sp, #8\n"
    "bl IsWrapped__C12RucksackItem\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0a34\n"
    "adds r0, r7, #0\n"
    "adds r0, #0x80\n"
    "ldr r1, .Lshelf_8_0a30\n"
    "movs r2, #0\n"
    "movs r3, #0\n"
    "bl func_08050DC8\n"
    "movs r1, #0x84\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "str r6, [r0]\n"
    ".Lshelf_8_0a28:\n"
    "movs r2, #0\n"
    "str r2, [sp, #0x40]\n"
    "b .Lshelf_8_0e76\n"
    ".align 2, 0\n"
    ".Lshelf_8_0a30: .word gText_Shelf_WrappedGiftWarning\n"
    ".Lshelf_8_0a34:\n"
    "movs r3, #0x82\n"
    "lsls r3, r3, #1\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "mov r0, sl\n"
    "ldrb r1, [r0]\n"
    "adds r0, r4, #0\n"
    "movs r2, #1\n"
    "bl __12ArticleStackG7ArticleUi\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "movs r1, #0x80\n"
    "lsls r1, r1, #1\n"
    "adds r0, r7, r1\n"
    "ldr r5, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r5, #0\n"
    "bl GetItemAt__8RucksackUi\n"
    "adds r5, r0, #0\n"
    "mov r2, r8\n"
    "ldrb r1, [r2]\n"
    "adds r0, r4, #0\n"
    "bl __12RucksackItemG7Article\n"
    "ldr r0, [sp, #0xc]\n"
    "str r0, [r5]\n"
    "ldr r5, [r7, #0x78]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r0, r8\n"
    "bl GetIconId__C7Article\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "ldr r0, .Lshelf_8_0af0\n"
    "mov r8, r0\n"
    "str r6, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "mov r2, r8\n"
    "bl SetMenuGridCellIconFromArchive\n"
    "ldr r1, [sp, #0x58]\n"
    "ldr r0, [r1]\n"
    "bl func_080CF054\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x94\n"
    "ldr r1, [r1]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lshelf_8_0ac8\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_0ac8:\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "mov r0, sl\n"
    "bl GetIconId__C7Article\n"
    "adds r3, r0, #0\n"
    "lsls r3, r3, #0x10\n"
    "lsrs r3, r3, #0x10\n"
    "str r6, [sp]\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "mov r2, r8\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lshelf_8_0e76\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_0af0: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_0af0: .word gUnk_086678A0\n"
#endif
    ".Lshelf_8_0af4:\n"
    "adds r2, r7, #0\n"
    "adds r2, #0x94\n"
    "str r2, [sp, #0x54]\n"
    "ldr r0, [r2]\n"
    "adds r0, #0xbc\n"
    "ldr r2, [r0]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "mov sl, r0\n"
    "movs r3, #0x82\n"
    "lsls r3, r3, #1\n"
    "adds r6, r7, r3\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "add r0, sp, #8\n"
    "mov r8, r0\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r1, r0, #0\n"
    "mov r0, r8\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0b52\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0b52\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_0b52:\n"
    "add r0, sp, #4\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0bf4\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "mov r1, r8\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "adds r0, r4, #0\n"
    "bl __12ArticleStack\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearSpriteMenuCellIcon\n"
    "ldr r1, [sp, #0x50]\n"
    "ldr r0, [r1]\n"
    "bl func_080CF054\n"
    "ldr r2, [sp, #0x54]\n"
    "ldr r1, [r2]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lshelf_8_0bb4\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_0bb4:\n"
    "ldr r6, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, r8\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x36\n"
    "strb r1, [r0]\n"
    "bl GetIconId__C7Article\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "mov r0, r8\n"
    "bl GetAmount__C12ArticleStack\n"
    "ldr r2, .Lshelf_8_0bf0\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lshelf_8_0e76\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_0bf0: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_0bf0: .word gUnk_086678A0\n"
#endif
    ".Lshelf_8_0bf4:\n"
    "mov r0, r8\n"
    "bl IsEmpty__C12ArticleStack\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lshelf_8_0c6c\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "adds r0, r4, #0\n"
    "bl __12ArticleStack\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "add r1, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r6, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x37\n"
    "strb r1, [r0]\n"
    "bl GetIconId__C7Article\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C12ArticleStack\n"
    "ldr r2, .Lshelf_8_0c68\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "b .Lshelf_8_0d0c\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_0c68: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_0c68: .word gUnk_086678A0\n"
#endif
    ".Lshelf_8_0c6c:\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "add r0, sp, #0x38\n"
    "strb r1, [r0]\n"
    "bl GetId__C7Article\n"
    "adds r4, r0, #0\n"
    "mov r0, r8\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x39\n"
    "strb r1, [r0]\n"
    "bl GetId__C7Article\n"
    "movs r1, #0\n"
    "cmp r4, r0\n"
    "bne .Lshelf_8_0c98\n"
    "movs r1, #1\n"
    ".Lshelf_8_0c98:\n"
    "cmp r1, #0\n"
    "bne .Lshelf_8_0c9e\n"
    "b .Lshelf_8_0dca\n"
    ".Lshelf_8_0c9e:\n"
    "mov r0, r8\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r4, r0, #0\n"
    "movs r5, #0x63\n"
    "subs r4, r5, r4\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C12ArticleStack\n"
    "cmp r4, r0\n"
    "blo .Lshelf_8_0d38\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r5, r0, #0\n"
    "add r4, sp, #0xc\n"
    "adds r0, r4, #0\n"
    "bl __12ArticleStack\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r4, r0, #0\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl AddAmount__12ArticleStackUi\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellQuantity\n"
    ".Lshelf_8_0d0c:\n"
    "ldr r3, [sp, #0x50]\n"
    "ldr r0, [r3]\n"
    "bl func_080CF054\n"
    "ldr r2, [sp, #0x54]\n"
    "ldr r1, [r2]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "beq .Lshelf_8_0d22\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_0d22:\n"
    "ldr r4, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    ".Lshelf_8_0d28:\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r1, r0, #0\n"
    "adds r0, r4, #0\n"
    "bl ClearSpriteMenuCellIcon\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_0d38:\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r4, r0, #0\n"
    "mov r0, r8\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "subs r1, r5, r1\n"
    "adds r0, r4, #0\n"
    "bl SubtractAmount__12ArticleStackUi\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "adds r4, r0, #0\n"
    "mov r0, r8\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "subs r1, r5, r1\n"
    "adds r0, r4, #0\n"
    "bl AddAmount__12ArticleStackUi\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellQuantity\n"
    "ldr r3, [sp, #0x50]\n"
    "ldr r0, [r3]\n"
    "bl func_080CF054\n"
    "ldr r2, [sp, #0x54]\n"
    "ldr r1, [r2]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "bne .Lshelf_8_0e76\n"
    "ldr r5, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r4, r0, #0\n"
    "ldr r0, [r6]\n"
    ".Lshelf_8_0db4:\n"
    "ldr r1, [sp, #0x4c]\n"
    ".Lshelf_8_0db6:\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "bl GetAmount__C12ArticleStack\n"
    "adds r2, r0, #0\n"
    "adds r0, r5, #0\n"
    "adds r1, r4, #0\n"
    "bl SetSpriteMenuCellQuantity\n"
    "b .Lshelf_8_0e76\n"
    ".Lshelf_8_0dca:\n"
    "ldr r0, [r6]\n"
    "ldr r1, [sp, #0x4c]\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "mov r1, r8\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r0, [r6]\n"
    "mov r1, sl\n"
    "bl GetArticleStackAt__5ShelfUi\n"
    "add r1, sp, #4\n"
    "movs r2, #2\n"
    "bl memcpy\n"
    "ldr r6, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "mov r1, sb\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "add r0, sp, #4\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x3a\n"
    "strb r1, [r0]\n"
    "bl GetIconId__C7Article\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "add r0, sp, #4\n"
    "bl GetAmount__C12ArticleStack\n"
    "ldr r3, .Lshelf_8_0e8c\n"
    "mov sb, r3\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "mov r2, sb\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    "ldr r1, [sp, #0x50]\n"
    "ldr r0, [r1]\n"
    "bl func_080CF054\n"
    "ldr r2, [sp, #0x54]\n"
    "ldr r1, [r2]\n"
    "adds r1, #0xbc\n"
    "ldr r1, [r1]\n"
    "cmp r0, r1\n"
    "bne .Lshelf_8_0e76\n"
    "ldr r6, [r7, #0x7c]\n"
    "adds r0, r7, #0\n"
    "ldr r1, [sp, #0x3c]\n"
    "movs r2, #0\n"
    "bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "adds r5, r0, #0\n"
    "mov r0, r8\n"
    "bl GetArticle__C12ArticleStack\n"
    "adds r1, r0, #0\n"
    "mov r0, sp\n"
    "adds r0, #0x3b\n"
    "strb r1, [r0]\n"
    "bl GetIconId__C7Article\n"
    "adds r4, r0, #0\n"
    "lsls r4, r4, #0x10\n"
    "lsrs r4, r4, #0x10\n"
    "mov r0, r8\n"
    "bl GetAmount__C12ArticleStack\n"
    "str r0, [sp]\n"
    "adds r0, r6, #0\n"
    "adds r1, r5, #0\n"
    "mov r2, sb\n"
    "adds r3, r4, #0\n"
    "bl SetSpriteMenuCellIconFromArchive\n"
    ".Lshelf_8_0e76:\n"
    "add r3, sp, #0x40\n"
    "ldrb r0, [r3]\n"
    "add sp, #0x5c\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r1}\n"
    "bx r1\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lshelf_8_0e8c: .word gUnk_083ED9FC\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lshelf_8_0e8c: .word gUnk_086678A0\n"
#endif
    "\n"
);

void ShelfSceneCore::ConfirmWrappedItemMove(i32 source, i32 destination)
{
    if (source == 0) {
        Article item = held_item->GetArticle();
        u32 index = GetItemIndex(destination, tilemap.value->unk_BC);
        ArticleStack stack = *shelf->GetArticleStackAt(index);
        if (!stack.IsEmpty()) {
            Article previous = stack.GetArticle();
            if (item.GetId() == previous.GetId()) {
                shelf->GetArticleStackAt(index)->AddAmount(1);
                ClearHeldItem(held_item);
                left_panel->ClearHeaderIcon();
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    shelf->GetArticleStackAt(index)->GetAmount());
            } else {
                *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
                ClearHeldItem(held_item);
                func_0800F3E8(held_item, previous);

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
            *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
            ClearHeldItem(held_item);
            left_panel->ClearHeaderIcon();

#if defined(REGION_JP)
            right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, item.GetIconId(), 1);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, item.GetIconId(), 1);
#endif
        }
    } else if (source <= 8) {
        Article item = rucksack->GetItemAt(GetItemIndex(source, 0)).GetArticle();
        u32 index = GetItemIndex(destination, tilemap.value->unk_BC);
        ArticleStack stack = *shelf->GetArticleStackAt(index);
        if (!stack.IsEmpty()) {
            Article previous = stack.GetArticle();
            if (item.GetId() == previous.GetId()) {
                shelf->GetArticleStackAt(index)->AddAmount(1);
                rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
                left_panel->ClearCellIcon(GetItemIndex(source, 0));
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    shelf->GetArticleStackAt(index)->GetAmount());
            } else {
                *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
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
            *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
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
        ArticleStack stack = *shelf->GetArticleStackAt(index);
        if (destination == 0) {
            Article previous = held_item->GetArticle();
            if (!stack.IsEmpty()) {
                Article item = shelf->GetArticleStackAt(index)->GetArticle();
                if (item.GetId() != previous.GetId()) {
                    ClearHeldItem(held_item);
                    func_0800F3E8(held_item, item);
                    *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);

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
                *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);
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
            Article previous = rucksack->GetItemAt(GetItemIndex(destination, 0)).GetArticle();
            if (!stack.IsEmpty()) {
                Article item = shelf->GetArticleStackAt(index)->GetArticle();
                if (item.GetId() != previous.GetId()) {
                    rucksack->GetItemAt(GetItemIndex(destination, 0)) = RucksackItem(item);
                    *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);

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
                *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);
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


void ShelfSceneCore::BeginDiscard(i32 selection)
{
    if (selection == 0) {
        if (IsHeldItemEmpty(held_item))
            return;
        switch (held_item->GetKind()) {
        case HeldItem::KIND_FOOD:
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Shelf_Yes, gText_Shelf_No, nullptr);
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
                    gText_Shelf_Yes, gText_Shelf_No, nullptr);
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
                    gText_Shelf_Yes, gText_Shelf_No, nullptr);
                phase = 3;
            }
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Shelf_Yes, gText_Shelf_No, nullptr);
            phase = 3;
        }
    } else {
        ArticleStack item = *shelf->GetArticleStackAt(GetItemIndex(selection, tilemap.value->unk_BC));
        GameMenuItemIcon const & icon = *GetSpriteMenuCellIcon(
            right_panel.value, GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        if (!item.GetArticle().CanBeDiscarded()) {
            func_08050DC8(reinterpret_cast<void * const *>(&ui),
                reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
            phase = 4;
            music.Start(0xC7);
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Shelf_Yes, gText_Shelf_No, nullptr);
            phase = 3;
        }
    }
}



void ShelfSceneCore::DiscardItem(i32 selection)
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
        ArticleStack * slot = shelf->GetArticleStackAt(index);
        ArticleStack empty;
        memcpy(slot, &empty, sizeof(empty));
        ClearSpriteMenuCellIcon(right_panel.value, GetItemIndex(selection, 0));
    }
}

void ShelfSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    func_080CE294(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        count, gText_Shelf_Items, true);
    func_080CB090(left_panel.value);
    DrawRucksackItems(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        8, gText_Shelf_Title, false);
    func_080CC310(right_panel.value);
    tilemap = new GameSceneMenuTilemapData(this);
    DrawShelfPage(tilemap.value->unk_BC);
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
                func_08050E0C(&ui, gText_Shelf_Yes, gText_Shelf_No, nullptr, nullptr, nullptr, nullptr, nullptr);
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

ShelfScene::ShelfScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new ShelfSceneCore(image)), continuation(next)
{
}

inline ShelfSceneCoreOwner::~ShelfSceneCoreOwner() { delete value; }

ShelfScene::~ShelfScene()
{
}

SceneTransitionOwner ShelfScene::Run()
{
    core.value->Run();
    return continuation;
}

// Preserve independent runtime literals until their original emission is recovered.
#include FOMT_TEXT_INCLUDE(scene_shelf.cc)
