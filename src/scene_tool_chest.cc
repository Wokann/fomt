#include "game_menu_item_icon_ops.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_tool_chest.hh"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"

extern "C" u32 func_080CF050(GameSceneMenuSpriteData const *);
extern "C" u32 func_080CF054(GameSceneMenuSpriteData const *);
extern "C" void func_080CE598(GameSceneMenuTilemapData *);

extern "C" GameMenuItemIcon * func_080CC70C(GameMenuPanel *, u32);

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

ToolChestSceneCore::ToolChestSceneCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image)
{
    held_tool = &save->farmer.unk_5C;
    rucksack = &save->farmer.rucksack;
    tool_chest = &save->farm.farm_house.tool_chest;
    phase = 0;
}

ToolChestSceneCore::~ToolChestSceneCore()
{
}

void ToolChestSceneCore::DrawRucksackTools(u32 count)
{
#if defined(REGION_JP)
    u8 const * const archive = gUnk_083ED9FC;
#else
    u8 const * const archive = gUnk_086678A0;
#endif
    u16 icon;
    u32 slot = 0;
    if (count != 0) {
        do {
            ToolStack stack = rucksack->GetToolAt(slot);
            if (!stack.IsEmpty()) {
                Tool tool = stack.GetTool();
                icon = save->farmer.GetUpgradedTool(tool).GetIconId();
                left_panel->SetCellIcon(slot, archive, icon, stack.GetAmount());
            }
        } while (++slot < count);
    }
    if (!held_tool->IsEmpty()) {
        Tool tool = held_tool->GetTool();
        icon = save->farmer.GetUpgradedTool(tool).GetIconId();
        left_panel->SetHeaderIcon(archive, icon, held_tool->GetAmount());
    }
}

void ToolChestSceneCore::DrawToolChestPage(u32 page)
{
    for (u32 slot = 0; slot < 8; ++slot) {
        ToolStack stack = *tool_chest->GetToolStackAt(page * 8 + slot);
        if (!stack.IsEmpty()) {
            Tool tool = stack.GetTool();
            u16 icon = save->farmer.GetUpgradedTool(tool).GetIconId();
            GameMenuSpritePanel * panel = right_panel.value;
#if defined(REGION_JP)
            SetSpriteMenuCellIconFromArchive(panel, slot, gUnk_083ED9FC, icon, stack.GetAmount());
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            SetSpriteMenuCellIconFromArchive(panel, slot, gUnk_086678A0, icon, stack.GetAmount());
#endif
        } else {
            ClearSpriteMenuCellIcon(right_panel.value, slot);
        }
    }
}

extern "C" u32 func_080CEB80(void *);
void ToolChestSceneCore::ShowNextPage()
{
    DrawToolChestPage(func_080CEB80(tilemap.value));
}

extern "C" u32 func_080CEBC0(void *);
void ToolChestSceneCore::ShowPreviousPage()
{
    DrawToolChestPage(func_080CEBC0(tilemap.value));
}

void ToolChestSceneCore::UpdateDescription(i32 selection)
{
    char const * text = nullptr;
    if (selection == 0) {
        if (!held_tool->IsEmpty())
            text = FormatMenuToolDescription(this, item_description, held_tool->GetTool(), 1);
    } else if (selection != 9) {
        if (selection <= 8) {
            if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty())
                text = FormatMenuToolDescription(this, item_description,
                    rucksack->GetToolAt(GetItemIndex(selection, 0)).GetTool(), 0);
        } else {
            ToolStack * stack = tool_chest->GetToolStackAt(GetItemIndex(selection, tilemap.value->unk_BC));
            if (!stack->IsEmpty())
                text = FormatMenuToolDescription(this, item_description, stack->GetTool(), 0);
        }
    }
    if (text)
        func_08050DC8(reinterpret_cast<void * const *>(&ui), reinterpret_cast<u32>(text), 0, 0);
    else
        func_08050DC8(reinterpret_cast<void * const *>(&ui),
            reinterpret_cast<u32>(gText_ToolChest_EmptyDescription), 0, 0);
}

bool ToolChestSceneCore::ExchangeHeldTool(i32 selection, u32 page)
{
    bool success = true;
    if (selection != 0) {
        if (selection <= 8) {
            if (held_tool->IsEmpty()) {
                GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                if (!IsMenuItemIconEmpty(&icon)) {
                    left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(),
                        GetMenuItemIconQuantity(&icon));
                    left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    ToolStack taken = rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                    *held_tool = taken;
                }
            } else {
                GameMenuItemIcon header = *GetMenuPanelHeaderIcon(left_panel.value);
                GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                ToolStack held = *held_tool;
                if (IsCursedTool(held.GetTool())) {
                    func_08050DC8(reinterpret_cast<void * const *>(&ui),
                        reinterpret_cast<u32>(gItemDiscardCursedTextRef), 0, 0);
                    phase = 1;
                    success = false;
                } else if (!IsMenuItemIconEmpty(&icon)) {
                    ToolStack target = rucksack->GetToolAt(GetItemIndex(selection, 0));
                    if (held.GetTool().GetId() == target.GetTool().GetId()) {
                        u32 space = ToolStack::MAX_AMOUNT - held.GetAmount();
                        if (space >= target.GetAmount()) {
                            held_tool->AddAmount(target.GetAmount());
                            rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                            left_panel->SetHeaderQuantity(held_tool->GetAmount());
                            left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                        } else {
                            held_tool->AddAmount(space);
                            rucksack->GetToolAt(GetItemIndex(selection, 0)).SubtractAmount(space);
                            left_panel->SetHeaderQuantity(held_tool->GetAmount());
                            left_panel->SetCellQuantity(GetItemIndex(selection, 0),
                                rucksack->GetToolAt(GetItemIndex(selection, 0)).GetAmount());
                        }
                    } else {
                        left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(),
                            GetMenuItemIconQuantity(&icon));
                        left_panel->SetCellIcon(GetItemIndex(selection, 0),
                            header.GetTiles(), header.GetPalette(), GetMenuItemIconQuantity(&header));
                        *held_tool = rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                        rucksack->GetToolAt(GetItemIndex(selection, 0)) = held;
                    }
                } else {
                    left_panel->ClearHeaderIcon();
                    left_panel->SetCellIcon(GetItemIndex(selection, 0),
                        header.GetTiles(), header.GetPalette(), GetMenuItemIconQuantity(&header));
                    rucksack->GetToolAt(GetItemIndex(selection, 0)) = *held_tool;
                    *held_tool = ToolStack();
                }
            }
        } else {
            u32 index = GetItemIndex(selection, page);
            ToolStack target = *tool_chest->GetToolStackAt(index);
            if (held_tool->IsEmpty()) {
                if (!target.IsEmpty()) {
                    Tool tool = target.GetTool();
                    *held_tool = target;
                    *tool_chest->GetToolStackAt(index) = ToolStack();
                    u16 icon = save->farmer.GetUpgradedTool(tool).GetIconId();
#if defined(REGION_JP)
                    left_panel->SetHeaderIcon(gUnk_083ED9FC, icon, target.GetAmount());
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    left_panel->SetHeaderIcon(gUnk_086678A0, icon, target.GetAmount());
#endif
                    if (tilemap.value->unk_BC == page)
                        right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                }
            } else if (IsCursedTool(held_tool->GetTool())) {
                func_08050DC8(reinterpret_cast<void * const *>(&ui),
                    reinterpret_cast<u32>(gItemDiscardCursedTextRef), 0, 0);
                phase = 1;
                success = false;
            } else if (!target.IsEmpty()) {
                if (target.GetTool().GetId() == held_tool->GetTool().GetId()) {
                    u32 space = ToolStack::MAX_AMOUNT - held_tool->GetAmount();
                    if (space >= target.GetAmount()) {
                        held_tool->AddAmount(target.GetAmount());
                        *tool_chest->GetToolStackAt(index) = ToolStack();
                        left_panel->SetHeaderQuantity(held_tool->GetAmount());
                        u32 visible_page = tilemap.value->unk_BC;
                        if (visible_page == func_080CF054(sprite.value))
                            right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    } else {
                        held_tool->AddAmount(space);
                        tool_chest->GetToolStackAt(index)->SubtractAmount(space);
                        left_panel->SetHeaderQuantity(held_tool->GetAmount());
                        u32 visible_page = tilemap.value->unk_BC;
                        if (visible_page == func_080CF054(sprite.value))
                            right_panel->SetCellQuantity(GetItemIndex(selection, 0),
                                tool_chest->GetToolStackAt(index)->GetAmount());
                    }
                } else {
                    Tool new_tool = target.GetTool();
                    Tool old_tool = held_tool->GetTool();
                    u16 icon = save->farmer.GetUpgradedTool(new_tool).GetIconId();
#if defined(REGION_JP)
                    left_panel->SetHeaderIcon(gUnk_083ED9FC, icon, target.GetAmount());
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    left_panel->SetHeaderIcon(gUnk_086678A0, icon, target.GetAmount());
#endif
                    u32 visible_page = tilemap.value->unk_BC;
                    if (visible_page == func_080CF054(sprite.value)) {
                        u16 old_icon = save->farmer.GetUpgradedTool(old_tool).GetIconId();
#if defined(REGION_JP)
                        right_panel->SetCellIcon(GetItemIndex(selection, 0), gUnk_083ED9FC, old_icon, held_tool->GetAmount());
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                        right_panel->SetCellIcon(GetItemIndex(selection, 0), gUnk_086678A0, old_icon, held_tool->GetAmount());
#endif
                    }
                    *tool_chest->GetToolStackAt(index) = *held_tool;
                    *held_tool = target;
                }
            } else {
                Tool tool = held_tool->GetTool();
                left_panel->ClearHeaderIcon();
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value)) {
                    u16 icon = save->farmer.GetUpgradedTool(tool).GetIconId();
#if defined(REGION_JP)
                    right_panel->SetCellIcon(GetItemIndex(selection, 0), gUnk_083ED9FC, icon, held_tool->GetAmount());
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    right_panel->SetCellIcon(GetItemIndex(selection, 0), gUnk_086678A0, icon, held_tool->GetAmount());
#endif
                }
                *tool_chest->GetToolStackAt(index) = *held_tool;
                *held_tool = ToolStack();
            }
        }
    }
    return success;
}


bool ToolChestSceneCore::MoveTool(i32 source, i32 destination)
{
    bool success = true;
    if (destination == 0) {
        success = ExchangeHeldTool(source, func_080CF054(sprite.value));
    } else if (source == 0) {
        if (destination <= 8) {
            success = ExchangeHeldTool(destination, 0);
        } else {
            GameMenuItemIcon header = *GetMenuPanelHeaderIcon(left_panel.value);
            GameMenuItemIcon icon = *right_panel->GetCellIcon(GetItemIndex(destination, 0));
            ToolStack held = *held_tool;
            u32 index = GetItemIndex(destination, tilemap.value->unk_BC);
            ToolStack target = *tool_chest->GetToolStackAt(index);
            if (held_tool->IsEmpty()) {
                ExchangeHeldTool(destination, tilemap.value->unk_BC);
            } else if (IsCursedTool(held.GetTool())) {
                func_08050DC8(reinterpret_cast<void * const *>(&ui),
                    reinterpret_cast<u32>(gItemDiscardCursedTextRef), 0, 0);
                phase = 1;
                success = false;
            } else if (!IsMenuItemIconEmpty(&icon)) {
                if (held.GetTool().GetId() == target.GetTool().GetId()) {
                    u32 space = ToolStack::MAX_AMOUNT - target.GetAmount();
                    if (space >= held.GetAmount()) {
                        tool_chest->GetToolStackAt(index)->AddAmount(held.GetAmount());
                        *held_tool = ToolStack();
                        right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                            tool_chest->GetToolStackAt(index)->GetAmount());
                        left_panel->ClearHeaderIcon();
                    } else {
                        tool_chest->GetToolStackAt(index)->AddAmount(space);
                        held_tool->SubtractAmount(space);
                        left_panel->SetHeaderQuantity(held_tool->GetAmount());
                        right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                            tool_chest->GetToolStackAt(index)->GetAmount());
                    }
                } else {
                    *held_tool = target;
                    *tool_chest->GetToolStackAt(index) = held;
                    left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), GetMenuItemIconQuantity(&icon));
                    right_panel->SetCellIcon(GetItemIndex(destination, 0),
                        header.GetTiles(), header.GetPalette(), GetMenuItemIconQuantity(&header));
                }
            } else {
                *held_tool = ToolStack();
                *tool_chest->GetToolStackAt(index) = held;
                left_panel->ClearHeaderIcon();
                right_panel->SetCellIcon(GetItemIndex(destination, 0),
                    header.GetTiles(), header.GetPalette(), GetMenuItemIconQuantity(&header));
            }
        }
    } else if (source <= 8) {
        if (destination <= 8) {
            ToolStack item = rucksack->GetToolAt(GetItemIndex(source, 0));
            ToolStack target = rucksack->GetToolAt(GetItemIndex(destination, 0));
            GameMenuItemIcon source_icon = *left_panel->GetCellIcon(GetItemIndex(source, 0));
            GameMenuItemIcon target_icon = *left_panel->GetCellIcon(GetItemIndex(destination, 0));
            if (item.IsEmpty() && target.IsEmpty()) {
            } else if (item.IsEmpty()) {
                rucksack->GetToolAt(GetItemIndex(source, 0)) = target;
                rucksack->ExtractToolAt(GetItemIndex(destination, 0));
                left_panel->ClearCellIcon(GetItemIndex(destination, 0));
                left_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(),
                    target_icon.GetPalette(), GetMenuItemIconQuantity(&target_icon));
            } else if (target.IsEmpty()) {
                rucksack->GetToolAt(GetItemIndex(destination, 0)) = item;
                rucksack->ExtractToolAt(GetItemIndex(source, 0));
                left_panel->ClearCellIcon(GetItemIndex(source, 0));
                left_panel->SetCellIcon(GetItemIndex(destination, 0), source_icon.GetTiles(),
                    source_icon.GetPalette(), GetMenuItemIconQuantity(&source_icon));
            } else if (item.GetTool().GetId() == target.GetTool().GetId()) {
                u32 space = ToolStack::MAX_AMOUNT - target.GetAmount();
                if (space > item.GetAmount()) {
                    rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(item.GetAmount());
                    rucksack->GetToolAt(GetItemIndex(source, 0)) = ToolStack();
                    left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
                    left_panel->ClearCellIcon(GetItemIndex(source, 0));
                } else {
                    rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(space);
                    rucksack->GetToolAt(GetItemIndex(source, 0)).SubtractAmount(space);
                    left_panel->SetCellQuantity(GetItemIndex(source, 0),
                        rucksack->GetToolAt(GetItemIndex(source, 0)).GetAmount());
                    left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
                }
            } else {
                rucksack->GetToolAt(GetItemIndex(source, 0)) = target;
                rucksack->GetToolAt(GetItemIndex(destination, 0)) = item;
                left_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(),
                    target_icon.GetPalette(), GetMenuItemIconQuantity(&target_icon));
                left_panel->SetCellIcon(GetItemIndex(destination, 0), source_icon.GetTiles(),
                    source_icon.GetPalette(), GetMenuItemIconQuantity(&source_icon));
            }
        } else {
            u32 index = GetItemIndex(destination, tilemap.value->unk_BC);
            ToolStack item = rucksack->GetToolAt(GetItemIndex(source, 0));
            ToolStack target = *tool_chest->GetToolStackAt(index);
            GameMenuItemIcon source_icon = *left_panel->GetCellIcon(GetItemIndex(source, 0));
            GameMenuItemIcon target_icon = *right_panel->GetCellIcon(GetItemIndex(destination, 0));
            if (item.IsEmpty() && target.IsEmpty()) {
            } else if (item.IsEmpty()) {
                rucksack->GetToolAt(GetItemIndex(source, 0)) = target;
                *tool_chest->GetToolStackAt(index) = ToolStack();
                right_panel->ClearCellIcon(GetItemIndex(destination, 0));
                left_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(),
                    target_icon.GetPalette(), GetMenuItemIconQuantity(&target_icon));
            } else if (target.IsEmpty()) {
                *tool_chest->GetToolStackAt(index) = item;
                rucksack->ExtractToolAt(GetItemIndex(source, 0));
                left_panel->ClearCellIcon(GetItemIndex(source, 0));
                right_panel->SetCellIcon(GetItemIndex(destination, 0),
                    source_icon.GetTiles(), source_icon.GetPalette(), GetMenuItemIconQuantity(&source_icon));
            } else if (item.GetTool().GetId() == target.GetTool().GetId()) {
                u32 space = ToolStack::MAX_AMOUNT - target.GetAmount();
                if (space > item.GetAmount()) {
                    tool_chest->GetToolStackAt(index)->AddAmount(item.GetAmount());
                    rucksack->GetToolAt(GetItemIndex(source, 0)) = ToolStack();
                    right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        tool_chest->GetToolStackAt(index)->GetAmount());
                    left_panel->ClearCellIcon(GetItemIndex(source, 0));
                } else {
                    rucksack->GetToolAt(GetItemIndex(source, 0)).SubtractAmount(space);
                    tool_chest->GetToolStackAt(index)->AddAmount(space);
                    left_panel->SetCellQuantity(GetItemIndex(source, 0),
                        rucksack->GetToolAt(GetItemIndex(source, 0)).GetAmount());
                    right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        tool_chest->GetToolStackAt(index)->GetAmount());
                }
            } else {
                rucksack->GetToolAt(GetItemIndex(source, 0)) = target;
                *tool_chest->GetToolStackAt(index) = item;
                left_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(),
                    target_icon.GetPalette(), GetMenuItemIconQuantity(&target_icon));
                right_panel->SetCellIcon(GetItemIndex(destination, 0),
                    source_icon.GetTiles(), source_icon.GetPalette(), GetMenuItemIconQuantity(&source_icon));
            }
        }
    } else {
        u32 index = GetItemIndex(source, func_080CF054(sprite.value));
        if (destination <= 8) {
            ToolStack item = *tool_chest->GetToolStackAt(index);
            ToolStack target = rucksack->GetToolAt(GetItemIndex(destination, 0));
            if (item.IsEmpty() && target.IsEmpty()) {
            } else if (item.IsEmpty()) {
                *tool_chest->GetToolStackAt(index) = target;
                rucksack->GetToolAt(GetItemIndex(destination, 0)) = ToolStack();
                Tool tool = target.GetTool();
                left_panel->ClearCellIcon(GetItemIndex(destination, 0));
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value)) {
                    u16 icon = save->farmer.GetUpgradedTool(tool).GetIconId();

    #if defined(REGION_JP)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, icon, target.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, icon, target.GetAmount());
    #endif
                }
            } else if (target.IsEmpty()) {
                *tool_chest->GetToolStackAt(index) = ToolStack();
                rucksack->GetToolAt(GetItemIndex(destination, 0)) = item;
                Tool tool = item.GetTool();
                u16 icon = save->farmer.GetUpgradedTool(tool).GetIconId();

    #if defined(REGION_JP)
                left_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, icon, item.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                left_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, icon, item.GetAmount());
    #endif
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value))
                    right_panel->ClearCellIcon(GetItemIndex(source, 0));
            } else if (item.GetTool().GetId() == target.GetTool().GetId()) {
                u32 space = ToolStack::MAX_AMOUNT - target.GetAmount();
                if (space > item.GetAmount()) {
                    rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(item.GetAmount());
                    *tool_chest->GetToolStackAt(index) = ToolStack();
                    left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
                    u32 visible_page = tilemap.value->unk_BC;
                    if (visible_page == func_080CF054(sprite.value))
                        right_panel->ClearCellIcon(GetItemIndex(source, 0));
                } else {
                    rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(space);
                    tool_chest->GetToolStackAt(index)->SubtractAmount(space);
                    left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
                    u32 visible_page = tilemap.value->unk_BC;
                    if (visible_page == func_080CF054(sprite.value))
                        right_panel->SetCellQuantity(GetItemIndex(source, 0),
                            tool_chest->GetToolStackAt(index)->GetAmount());
                }
            } else {
                rucksack->GetToolAt(GetItemIndex(destination, 0)) = item;
                *tool_chest->GetToolStackAt(index) = target;
                Tool new_tool = item.GetTool();
                Tool old_tool = target.GetTool();
                u16 icon = save->farmer.GetUpgradedTool(new_tool).GetIconId();

    #if defined(REGION_JP)
                left_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, icon, item.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                left_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, icon, item.GetAmount());
    #endif
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value)) {
                    u16 old_icon = save->farmer.GetUpgradedTool(old_tool).GetIconId();

    #if defined(REGION_JP)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, old_icon, target.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, old_icon, target.GetAmount());
    #endif
                }
            }
        } else {
            u32 destination_index = GetItemIndex(destination, tilemap.value->unk_BC);
            ToolStack item = *tool_chest->GetToolStackAt(index);
            ToolStack target = *tool_chest->GetToolStackAt(destination_index);
            if (item.IsEmpty() && target.IsEmpty()) {
            } else if (item.IsEmpty()) {
                *tool_chest->GetToolStackAt(index) = target;
                *tool_chest->GetToolStackAt(destination_index) = ToolStack();
                Tool tool = target.GetTool();
                right_panel->ClearCellIcon(GetItemIndex(destination, 0));
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value)) {
                    u16 icon = save->farmer.GetUpgradedTool(tool).GetIconId();

    #if defined(REGION_JP)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, icon, target.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, icon, target.GetAmount());
    #endif
                }
            } else if (target.IsEmpty()) {
                *tool_chest->GetToolStackAt(destination_index) = item;
                *tool_chest->GetToolStackAt(index) = ToolStack();
                Tool tool = item.GetTool();
                u16 icon = save->farmer.GetUpgradedTool(tool).GetIconId();

    #if defined(REGION_JP)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, icon, item.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, icon, item.GetAmount());
    #endif
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value))
                    right_panel->ClearCellIcon(GetItemIndex(source, 0));
            } else if (item.GetTool().GetId() == target.GetTool().GetId()) {
                u32 space = ToolStack::MAX_AMOUNT - target.GetAmount();
                if (space > item.GetAmount()) {
                    tool_chest->GetToolStackAt(destination_index)->AddAmount(item.GetAmount());
                    *tool_chest->GetToolStackAt(index) = ToolStack();
                    right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        tool_chest->GetToolStackAt(destination_index)->GetAmount());
                    u32 visible_page = tilemap.value->unk_BC;
                    if (visible_page == func_080CF054(sprite.value))
                        right_panel->ClearCellIcon(GetItemIndex(source, 0));
                } else {
                    tool_chest->GetToolStackAt(destination_index)->AddAmount(space);
                    tool_chest->GetToolStackAt(index)->SubtractAmount(space);
                    right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                        tool_chest->GetToolStackAt(destination_index)->GetAmount());
                    u32 visible_page = tilemap.value->unk_BC;
                    if (visible_page == func_080CF054(sprite.value))
                        right_panel->SetCellQuantity(GetItemIndex(source, 0),
                            tool_chest->GetToolStackAt(index)->GetAmount());
                }
            } else {
                *tool_chest->GetToolStackAt(index) = target;
                *tool_chest->GetToolStackAt(destination_index) = item;
                Tool new_tool = item.GetTool();
                Tool old_tool = target.GetTool();
                u16 icon = save->farmer.GetUpgradedTool(new_tool).GetIconId();

    #if defined(REGION_JP)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_083ED9FC, icon, item.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                right_panel->SetCellIcon(GetItemIndex(destination, 0), gUnk_086678A0, icon, item.GetAmount());
    #endif
                u32 visible_page = tilemap.value->unk_BC;
                if (visible_page == func_080CF054(sprite.value)) {
                    u16 old_icon = save->farmer.GetUpgradedTool(old_tool).GetIconId();

    #if defined(REGION_JP)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_083ED9FC, old_icon, target.GetAmount());
    #elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    right_panel->SetCellIcon(GetItemIndex(source, 0), gUnk_086678A0, old_icon, target.GetAmount());
    #endif
                }
            }
        }
    }
    return success;
}


void ToolChestSceneCore::ShowCannotDiscard(i32 selection)
{
    GameMenuItemIcon icon;
    InitializeMenuItemIcon(&icon);
    if (selection == 0)
        icon = *GetMenuPanelHeaderIcon(left_panel.value);
    else if (selection <= 8)
        icon = *GetMenuPanelItemIcon(left_panel.value, GetItemIndex(selection, 0));
    else
        icon = *func_080CC70C(right_panel.value, GetItemIndex(selection, 0));

    bool empty = icon.tiles == nullptr || icon.palette == nullptr;
    if (!empty) {
        func_08050DC8(reinterpret_cast<void * const *>(&ui),
            reinterpret_cast<u32>(gItemDiscardCannotDiscardTextRef), 0, 0);
        phase = 1;
        music.Start(0xC7);
    }
}

void ToolChestSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    func_080CE294(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        count, gText_ToolChest_HeaderTools, true);
    func_080CB090(left_panel.value);
    DrawRucksackTools(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(reinterpret_cast<void * const *>(this)),
        GetHardwareCommandList(reinterpret_cast<void * const *>(this)),
        8, gText_ToolChest_Title, false);
    func_080CC310(right_panel.value);
    tilemap = new GameSceneMenuTilemapData(this);
    DrawToolChestPage(tilemap.value->unk_BC);
    func_080CE598(tilemap.value);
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
                                    if (MoveTool(static_cast<i32>(func_080CF050(sprite.value)), cursor.value->selection))
                                    {
                                        UpdateDescription(cursor.value->selection);
                                        music.Start(0xC5);
                                        sprite.value->Hide();
                                    }
                                    else
                                        music.Start(0xC7);
                                    goto update_selection;
                                }
                            }
                            i32 source = static_cast<i32>(func_080CF050(sprite.value));
                            if (ExchangeHeldTool(source, func_080CF054(sprite.value)))
                            {
                                UpdateDescription(cursor.value->selection);
                                music.Start(0xC5);
                                sprite.value->Hide();
                            }
                            else
                                music.Start(0xC7);
                        }
                        else if (MoveTool(static_cast<i32>(func_080CF050(sprite.value)), cursor.value->selection))
                        {
                            UpdateDescription(cursor.value->selection);
                            music.Start(0xC5);
                            sprite.value->Hide();
                        }
                        else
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
                        blend.object->blend.End(0x889, 1, 1);
                        GetHardwareCommandList(reinterpret_cast<void * const *>(this))->Append(blend.object);
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(reinterpret_cast<void * const *>(this)) & START_BUTTON))
                    ShowCannotDiscard(cursor.value->selection);
            }
        update_selection:
            if (previous != cursor.value->selection)
                UpdateDescription(cursor.value->selection);
            break;
        case 1:
            if (unk_88 == 3)
            {
                UpdateDescription(previous);
                phase = 0;
            }
            break;
        }
    }
}

ToolChestScene::ToolChestScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new ToolChestSceneCore(image)), continuation(next)
{
}

inline ToolChestSceneCoreOwner::~ToolChestSceneCoreOwner() { delete value; }

ToolChestScene::~ToolChestScene()
{
}

SceneTransitionOwner ToolChestScene::Run()
{
    core.value->Run();
    return continuation;
}

// Preserve independent runtime literals until their original emission is recovered.
#include FOMT_TEXT_INCLUDE(scene_tool_chest.cc)
