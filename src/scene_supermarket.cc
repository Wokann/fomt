#include <new>
#include "font_decimal.hh"
#include "font_draw.hh"
#include "game_state_types.hh"
#include "hardware_blend_owner.hh"
#include "shop_ui.hh"

#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "game_scene.hh"
#include "scene_supermarket.hh"
#include "item.hh"

SupermarketSceneCore::SupermarketSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image)
{
    description[0] = '\0';
    phase = 0;
    has_purchased = false;
}

SupermarketSceneCore::~SupermarketSceneCore()
{
}

extern "C" void SetShopDescriptionText(ShopScreenCore * core, char const * text);

void SupermarketSceneCore::UpdateDescription(u32 selection)
{
    Tool tool(gSupermarketCropSeedCatalog[catalog[selection]].item_id);

    SetShopDescriptionText(this, tool.GetDesc());
}


extern "C" u8 const gCommonIndexedResourceArchive[];

namespace {

enum SupermarketSeedSlot {
    SeedTurnip,
    SeedPotato,
    SeedCucumber,
    SeedStrawberry,
    SeedTomato,
    SeedCorn,
    SeedOnion,
    SeedPumpkin,
    SeedEggplant,
    SeedCarrot,
    SeedSweetPotato,
    SeedSpinach,
    SeedGrass,
};

enum SupermarketSeedPhase {
    BrowseSeeds,
    OfferMoreSeeds,
    DismissSeedNotice,
    ChooseSeedQuantity,
    ConfirmSeedShopExit,
};

enum {
    SeedShippingRequirement = 100,
    SeedPriceFirstTile = 160,
    OwnedQuantityDigits = 7,
    QuantitySelectorColumn = 5,
    SeedShopFadeStep = 0x889,
    SeedShopNoticeComplete = 3,
};

struct SupermarketBlendOwner : HardwareBlendOwner {
    explicit SupermarketBlendOwner(HardwareBlendObject * blend)
        : HardwareBlendOwner(blend)
    {
    }

    // Keep the owner in aggregate stack storage so it can reuse the icon
    // group's completed return slot on the original compiler.
    u8 aggregate_storage[0];
};

template<class T, u32 Capacity>
inline void AppendSupermarketEntry(ShopScreenList<T, Capacity> & list, T const & value)
{
    if ((list.count) < Capacity) {
        T * entry = list.entries + list.count;
        if (entry != nullptr)
            new (entry) T(value);
        ++list.count;
    }
}

inline SupermarketCatalogEntry ReadSelectedSeedOffer(ShopScreenCore & shop)
{
    return gSupermarketCropSeedCatalog[shop.catalog[shop.selected_row]];
}

inline bool IsToolKind(Tool const & tool, u32 const & id)
{
    return tool.GetId() == id;
}

inline bool CanAffordSeedOffer(u32 money, u32 const & price)
{
    return money >= price;
}

inline void ShowSeedShopMessage(ShopScreenCore * shop, char const * text, u32 portrait)
{
    SetShopMessageText(shop, text);
    shop->dialog.ShowPortrait(portrait);
}

} // namespace

namespace {

// Form member addresses from the original scene slot to keep their lifetimes
// independent through the old compiler's loop optimization.
inline SupermarketSceneCore * SeedShopState(u8 * scene_bytes)
{
    return reinterpret_cast<SupermarketSceneCore *>(scene_bytes);
}

} // namespace

void SupermarketSceneCore::Run()
{
    u8 * scene_bytes = reinterpret_cast<u8 *>(this);

    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    ShippingBin const * shipping = &save->farm.shipping_bin;
    switch (save->clock.calendar.date.GetSeason()) {
    case SEASON_SPRING: {
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedTurnip));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedPotato));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedCucumber));

        u32 crops = 0;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_TURNIP)
            && shipping->GetAmountShipped(ITEM_FOOD_TURNIP) >= SeedShippingRequirement)
            crops = 1;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_POTATO)
            && shipping->GetAmountShipped(ITEM_FOOD_POTATO) >= SeedShippingRequirement)
            ++crops;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_CUCUMBER)
            && shipping->GetAmountShipped(ITEM_FOOD_CUCUMBER) >= SeedShippingRequirement)
            ++crops;
        if (crops == 3)
            AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedStrawberry));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedGrass));
        break;
    }
    case SEASON_SUMMER: {
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedTomato));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedCorn));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedOnion));

        u32 crops = 0;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_TOMATO)
            && shipping->GetAmountShipped(ITEM_FOOD_TOMATO) >= SeedShippingRequirement)
            crops = 1;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_CORN)
            && shipping->GetAmountShipped(ITEM_FOOD_CORN) >= SeedShippingRequirement)
            ++crops;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_ONION)
            && shipping->GetAmountShipped(ITEM_FOOD_ONION) >= SeedShippingRequirement)
            ++crops;
        if (crops == 3)
            AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedPumpkin));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedGrass));
        break;
    }
    case SEASON_FALL: {
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedEggplant));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedCarrot));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedSweetPotato));

        u32 crops = 0;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_EGGPLANT)
            && shipping->GetAmountShipped(ITEM_FOOD_EGGPLANT) >= SeedShippingRequirement)
            crops = 1;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_CARROT)
            && shipping->GetAmountShipped(ITEM_FOOD_CARROT) >= SeedShippingRequirement)
            ++crops;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_SWEET_POTATO)
            && shipping->GetAmountShipped(ITEM_FOOD_SWEET_POTATO) >= SeedShippingRequirement)
            ++crops;
        if (crops == 3)
            AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedSpinach));
        AppendSupermarketEntry(SeedShopState(scene_bytes)->catalog, static_cast<u32>(SeedGrass));
        break;
    }
    }

    ShopScreenRow icon;
    SupermarketCatalogEntry offer;
    icon.x = 16;
    i32 tile_row = 4;
    IndexedResourceArchive archive(gCommonIndexedResourceArchive);
    ShopScreenSprite preview(&archive);
    IndexedResourceGroupResult group;

    for (u32 i = 0; i < SeedShopState(scene_bytes)->catalog.Size(); ++i) {
        icon.y = tile_row * 8;
        ShopScreenList<u32, 40> & catalog = SeedShopState(scene_bytes)->catalog;
        offer = gSupermarketCropSeedCatalog[catalog[i]];
        ShopScreenList<ShopScreenRow, 40> & rows = SeedShopState(scene_bytes)->rows;
        Tool seed(offer.item_id);
        u16 icon_id = seed.GetIconId();
        ResolveIndexedResourceHandle(&preview.handle, icon_id);
        group = preview.handle.GetGroupData();
        icon.tiles = group.tiles.GetData();
        icon.palette = group.palettes.GetData();
        AppendSupermarketEntry(rows, icon);
        {
            u16 * tilemap = &SeedShopState(scene_bytes)->scroll.value->rows[tile_row][25];
#if defined(REGION_JP)
            DrawDecimalTo2x2Tilemap(offer.price, tilemap, SeedPriceFirstTile, 0, 32);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
            DrawDecimalTo1x2Tilemap(offer.price, tilemap, SeedPriceFirstTile, 0, 32);
#endif
        }
        u16 * tilemap = &SeedShopState(scene_bytes)->scroll.value->rows[tile_row][26];
        Fill2DGfxTilemapRect(tilemap, 32, 2, 2, 0, 32);
        tile_row += 2;
    }

    SetScrollPosition(SeedShopState(scene_bytes)->scroll.value, SeedShopState(scene_bytes)->scroll_y);
    SetScrollBottomLimit(SeedShopState(scene_bytes)->scroll.value, static_cast<i16>((tile_row + 8) * 8));
    SeedShopState(scene_bytes)->UpdateDescription(SeedShopState(scene_bytes)->selected_row);
    {
        HardwareDisplayState * display = GetHardwareDisplayState(&SeedShopState(scene_bytes)->state);
        HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
        // Materialize the halfword value in its original temporary slot.
        asm ("" : : "m"(control));
        display->SetBlendControl(control);
    }

    {
        SupermarketBlendOwner fade(new HardwareBlendObject(GetHardwareDisplayState(
            &SeedShopState(scene_bytes)->state)));
        BeginHardwareBlend(&fade.object->blend, SeedShopFadeStep, 1, 1);
        GetHardwareCommandList(&SeedShopState(scene_bytes)->state)->Append(fade.object);
        bool closing = false;

        for (;;) {
            UpdateHardwareFrame(SeedShopState(scene_bytes));
            UpdateHardwareInput(&SeedShopState(scene_bytes)->state);
            if (fade.object->IsLinked()) {
                UpdateShopScreenDisplay(SeedShopState(scene_bytes));
                continue;
            }
            if (closing)
                goto close_shop;

            switch (SeedShopState(scene_bytes)->phase) {
            case BrowseSeeds: {
                if (SeedShopState(scene_bytes)->previous_selected_row != static_cast<i32>(SeedShopState(scene_bytes)->selected_row))
                    SeedShopState(scene_bytes)->UpdateDescription(SeedShopState(scene_bytes)->selected_row);

                if (SeedShopState(scene_bytes)->confirm_ready) {
                    offer = ReadSelectedSeedOffer(*SeedShopState(scene_bytes));
                    u32 price = offer.price;
                    u32 capacity = SeedShopState(scene_bytes)->save->farmer.rucksack.GetAvailableSpaceForTool(offer.item_id);
                    capacity += SeedShopState(scene_bytes)->save->farm.farm_house.tool_chest.GetAvailableSpaceFor(offer.item_id);
                    if (SeedShopState(scene_bytes)->save->farmer.held_tool.IsEmpty()) {
                        capacity += ToolStack::MAX_AMOUNT;
                    } else {
                        Tool held = SeedShopState(scene_bytes)->save->farmer.held_tool.GetTool();
                        if (IsToolKind(held, offer.item_id))
                            capacity += ToolStack::MAX_AMOUNT - SeedShopState(scene_bytes)->save->farmer.held_tool.GetAmount();
                    }

                    u32 in_rucksack = SeedShopState(scene_bytes)->save->farmer.rucksack.GetAmountOfTool(offer.item_id);
                    u32 held_count = 0;
                    u32 in_chest = SeedShopState(scene_bytes)->save->farm.farm_house.tool_chest.GetAmountOf(offer.item_id);
                    if (!SeedShopState(scene_bytes)->save->farmer.held_tool.IsEmpty()) {
                        Tool held = SeedShopState(scene_bytes)->save->farmer.held_tool.GetTool();
                        if (IsToolKind(held, offer.item_id))
                            held_count = SeedShopState(scene_bytes)->save->farmer.held_tool.GetAmount();
                    }

                    char number[2 * OwnedQuantityDigits + 1];
#if defined(REGION_JP)
                    FormatFullWidthDecimal(in_rucksack + held_count + in_chest, number, OwnedQuantityDigits);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                    FormatSignedDecimal(in_rucksack + held_count + in_chest, number, OwnedQuantityDigits);
#endif
                    if (CanAffordSeedOffer(SeedShopState(scene_bytes)->save->money_account.GetBalance(), offer.price)) {
                        if (capacity == 0) {
                            SetShopMessageText(SeedShopState(scene_bytes), gText_Supermarket_EquipmentCapacityFull);
                            SeedShopState(scene_bytes)->phase = DismissSeedNotice;
                        } else {
                            SeedShopState(scene_bytes)->quantity_selector.Configure(price, capacity, QuantitySelectorColumn);
                            SeedShopState(scene_bytes)->phase = ChooseSeedQuantity;
                            Tool seed(offer.item_id);
                            SeedShopState(scene_bytes)->description.Clear();
                            char const * name = seed.GetName();
                            FixedStr<99> & text = SeedShopState(scene_bytes)->description;
                            // Preserve separate live pointers for measuring and copying the name.
                            char const * length_source = name;
                            asm ("" : "+l"(length_source));
                            text.AppendClipped(name, length_source);
                            text.AppendClipped(gText_Supermarket_BlankLinePair);
                            text.AppendClipped(gShopCommonOwnedQuantityLabelTextRef);
                            text.AppendClipped(number);
                            text.AppendClipped(gShopCommonQuantitySuffixTextRef);
                            SetShopDescriptionText(SeedShopState(scene_bytes), SeedShopState(scene_bytes)->description);
                        }
                    } else {
                        ShowSeedShopMessage(SeedShopState(scene_bytes), gText_Supermarket_InsufficientGold, TALK_PORTRAIT_JEFF_AFRAID);
                        SeedShopState(scene_bytes)->phase = DismissSeedNotice;
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&SeedShopState(scene_bytes)->state)) & B_BUTTON) {
                    if (SeedShopState(scene_bytes)->has_purchased)
                        ShowSeedShopMessage(SeedShopState(scene_bytes), gText_Supermarket_ThankYou, TALK_PORTRAIT_JEFF_NORMAL);
                    else
                        ShowSeedShopMessage(SeedShopState(scene_bytes), gText_Supermarket_PurchaseConfirmation, TALK_PORTRAIT_JEFF_AFRAID);
                    SeedShopState(scene_bytes)->phase = ConfirmSeedShopExit;
                }

                SeedShopState(scene_bytes)->previous_selected_row = SeedShopState(scene_bytes)->selected_row;
                UpdateShopInputState(SeedShopState(scene_bytes), SeedShopState(scene_bytes)->catalog.count);
                break;
            }

            case OfferMoreSeeds:
                if (SeedShopState(scene_bytes)->dialog_state == SeedShopNoticeComplete) {
                    ShowSeedShopMessage(SeedShopState(scene_bytes), gText_Supermarket_PurchaseMorePrompt, TALK_PORTRAIT_JEFF_NORMAL);
                    SeedShopState(scene_bytes)->phase = DismissSeedNotice;
                }
                break;

            case DismissSeedNotice:
                if (SeedShopState(scene_bytes)->dialog_state == SeedShopNoticeComplete) {
                    HideUiWindowPortrait(&SeedShopState(scene_bytes)->dialog);
                    SeedShopState(scene_bytes)->phase = BrowseSeeds;
                    SeedShopState(scene_bytes)->previous_selected_row = -1;
                }
                break;

            case ChooseSeedQuantity:
                if (GetHardwarePressedKeys(&SeedShopState(scene_bytes)->state) & A_BUTTON) {
                    u32 amount = SeedShopState(scene_bytes)->quantity_selector.GetQuantity();
                    bool all_in_chest = true;
                    SeedShopState(scene_bytes)->quantity_selector.Hide();
                    SeedShopState(scene_bytes)->UpdateDescription(SeedShopState(scene_bytes)->selected_row);
                    offer = ReadSelectedSeedOffer(*SeedShopState(scene_bytes));
                    SubtractMoneyFromAccount(&SeedShopState(scene_bytes)->save->money_account, offer.price * amount);
                    DrawShopMoney(SeedShopState(scene_bytes));

                    bool empty_hand = SeedShopState(scene_bytes)->save->farmer.held_tool.IsEmpty();
                    if (empty_hand) {
                        ToolStack * held = &SeedShopState(scene_bytes)->save->farmer.held_tool;
                        *held = ToolStack(Tool(offer.item_id), amount);
                        // Direct handover and a fully delivered remainder share this receipt.
                        goto purchase_thanks;
                    } else {
                        {
                            Tool held = SeedShopState(scene_bytes)->save->farmer.held_tool.GetTool();
                            if (IsToolKind(held, offer.item_id)) {
                                u32 room = ToolStack::MAX_AMOUNT - SeedShopState(scene_bytes)->save->farmer.held_tool.GetAmount();
                                if (amount > room) {
                                    SeedShopState(scene_bytes)->save->farmer.held_tool.AddAmount(room);
                                    amount -= room;
                                    if (room != 0)
                                        all_in_chest = false;
                                } else {
                                    SeedShopState(scene_bytes)->save->farmer.held_tool.AddAmount(amount);
                                    amount = 0;
                                }
                            }
                        }

                        if (amount != 0) {
                            u32 remainder = SeedShopState(scene_bytes)->save->farmer.rucksack.AddAmountOfTool(offer.item_id, amount);
                            if (amount > remainder)
                                all_in_chest = false;
                            if (remainder != 0) {
                                SeedShopState(scene_bytes)->save->farm.farm_house.tool_chest.AddAmountOf(offer.item_id, remainder);
                                if (all_in_chest)
                                    SetShopMessageText(SeedShopState(scene_bytes), gText_Supermarket_EquipmentDelivery);
                                else
                                    SetShopMessageText(SeedShopState(scene_bytes), gText_Supermarket_DeliveryPartial);
                            } else {
                                goto purchase_thanks;
                            }
                        } else {
                        purchase_thanks:
                            SetShopMessageText(SeedShopState(scene_bytes), gText_Supermarket_ThankYou);
                        }
                    }
                    SeedShopState(scene_bytes)->dialog.ShowPortrait(TALK_PORTRAIT_JEFF_HAPPY);
                    SeedShopState(scene_bytes)->phase = OfferMoreSeeds;
                    SeedShopState(scene_bytes)->has_purchased = true;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&SeedShopState(scene_bytes)->state)) & B_BUTTON) {
                    SeedShopState(scene_bytes)->quantity_selector.Hide();
                    SeedShopState(scene_bytes)->phase = BrowseSeeds;
                    SeedShopState(scene_bytes)->UpdateDescription(SeedShopState(scene_bytes)->selected_row);
                } else if (SeedShopState(scene_bytes)->quantity_selector.IsActive()) {
                    SeedShopState(scene_bytes)->quantity_selector.Update();
                }
                break;

            case ConfirmSeedShopExit:
                if (SeedShopState(scene_bytes)->dialog_state == SeedShopNoticeComplete && !fade.object->IsLinked()) {
                    closing = true;
                    {
                        u32 step = SeedShopFadeStep;
                        EndHardwareBlend(&fade.object->blend, step, 1, 1);
                    }
                    GetHardwareCommandList(&SeedShopState(scene_bytes)->state)->Append(fade.object);
                }
                break;
            }
            UpdateShopScreenDisplay(SeedShopState(scene_bytes));
        }
    }
close_shop:
    return;
}


SupermarketScene::SupermarketScene(SceneTransitionOwner next,
    GameStateSaveImage * image)
    : core(new SupermarketSceneCore(image)), continuation(next)
{
}

SupermarketScene::~SupermarketScene()
{
}

SceneTransitionOwner SupermarketScene::Run()
{
    core->Run();
    return continuation;
}

SupermarketPurchaseSceneCore::SupermarketPurchaseSceneCore(
    GameStateSaveImage * image, MarySupermarketItemId item)
    : ShopScreenCore(image), item_id(item), phase(0)
{
}

SupermarketPurchaseSceneCore::~SupermarketPurchaseSceneCore()
{
}

#include "shop_ui.hh"
void SupermarketPurchaseSceneCore::UpdateDescription(u32 index)
{
    Food food(gSupermarketFoodCatalog[index].item_id);
    SetShopDescriptionText(this, food.GetDesc());
}

namespace {

enum FoodPurchasePhase {
    ChooseFoodQuantity,
    ShowFoodPurchaseReceipt,
    FadeOutFoodPurchase,
};

} // namespace

void SupermarketPurchaseSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);

    ShopScreenRow row;
    row.x = 16;
    i32 tile_row = 4;
    IndexedResourceArchive archive(gCommonIndexedResourceArchive);
    ShopScreenSprite preview(&archive);
    IndexedResourceGroupResult group;
    row.y = tile_row * 8;

    SupermarketCatalogEntry offer;
    SupermarketCatalogEntry const product = gSupermarketFoodCatalog[item_id];
    // Keep the catalog snapshot across icon resolution and use a low register for the copy.
    register SupermarketCatalogEntry * snapshot asm("r8") = &offer;
    register SupermarketCatalogEntry * destination asm("r4") = snapshot;
    *destination = product;
    {
        u32 const & code = destination->item_id;
        Food food(code);
        u16 food_icon = food.GetIconId();
        ResolveIndexedResourceHandle(&preview.handle, food_icon);
    }
    group = preview.handle.GetGroupData();
    row.tiles = group.tiles.GetData();
    row.palette = group.palettes.GetData();

    // Read the row count before retaining the offer for the purchase loop.
    u32 count = rows.Size();
    SupermarketCatalogEntry const * selected = snapshot;
    if (count < ARRAY_COUNT(rows.entries)) {
        ShopScreenRow * entry = rows.End();
        new (entry) ShopScreenRow(row);
        ++rows.count;
    }

    {
        u16 * price_tile = &scroll.value->rows[tile_row][25];
#if defined(REGION_JP)
        DrawDecimalTo2x2Tilemap(selected->price, price_tile, SeedPriceFirstTile, 0, 32);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
        DrawDecimalTo1x2Tilemap(selected->price, price_tile, SeedPriceFirstTile, 0, 32);
#endif
    }
    Fill2DGfxTilemapRect(&scroll.value->rows[tile_row][26], 32, 2, 2, 0, 32);
    {
        HardwareDisplayState * display = GetHardwareDisplayState(&state);
        HardwareDisplayRegisterValue control;
        u16 flags = BLDCNT_TGT1_ALL;
        // Stage the halfword before updating the display shadow.
        static_cast<volatile u16 &>(control.value) = flags;
        display->registers.blend_control = flags;
    }

    struct BlendCommand {
        HardwareBlendObject * object;
        // Keep the command in the completed icon return slot, as in the seed shop.
        u8 aggregate_storage[0];
    } command;
    HardwareBlendObject * fade = new HardwareBlendObject(GetHardwareDisplayState(&state));
    command.object = fade;
    BeginHardwareBlend(&fade->blend, SeedShopFadeStep, 1, 1);
    GetHardwareCommandList(&state)->Append(command.object);
    bool closing = false;

    offer = gSupermarketFoodCatalog[item_id];
    u32 price = selected->price;
    u32 empty_hand = 0;
    u32 fridge_space = 0;
    u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();
    if (save->farm.farm_house.GetFridge() != nullptr)
        fridge_space = save->farm.farm_house.GetFridge()->GetAvailableSpaceFor(selected->item_id);
    if (IsHeldItemEmpty(&save->farmer.held_item))
        empty_hand = 1;
    u32 capacity = bag_space + empty_hand + fridge_space;
    quantity_selector.Configure(price, capacity, QuantitySelectorColumn);

    u32 held_count = 0;
    u32 fridge_count = 0;
    u32 bag_count = save->farmer.rucksack.GetAmountOfFood(selected->item_id);
    if (save->farm.farm_house.GetFridge() != nullptr)
        fridge_count = save->farm.farm_house.GetFridge()->GetAmountOf(selected->item_id);
    if (!IsHeldItemEmpty(&save->farmer.held_item)
        && save->farmer.held_item.GetKind() == HeldItem::KIND_FOOD) {
        Food held = GetHeldFood(&save->farmer.held_item);
        bool same_food = (held.GetId() == selected->item_id);
        if (same_food)
            held_count = 1;
    }

    char owned_quantity[2 * OwnedQuantityDigits + 1];
#if defined(REGION_JP)
    FormatFullWidthDecimal(bag_count + held_count + fridge_count, owned_quantity, OwnedQuantityDigits);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    FormatSignedDecimal(bag_count + held_count + fridge_count, owned_quantity, OwnedQuantityDigits);
#endif

    Food described_food(selected->item_id);
    description.Clear();
    char const * name = described_food.GetName();
    FixedStr<99> & text = description;
    // Keep the name available for copying while measuring its length in a low register.
    register char const * length_source asm("r5") = name;
    text.AppendClipped(name, length_source);
    text.AppendClipped(gText_Supermarket_BlankLinePair);
    text.AppendClipped(gShopCommonOwnedQuantityLabelTextRef);
    text.AppendClipped(owned_quantity);
    text.AppendClipped(gShopCommonQuantitySuffixTextRef);
    SetShopDescriptionText(this, description);

    HardwareBlendObject * const * fade_slot = &command.object;
    i32 receipt_phase = ShowFoodPurchaseReceipt;

    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        HardwareBlendObject * active_fade = *fade_slot;
        if (!active_fade->IsLinked()) {
            if (closing) {
                delete active_fade;
                return;
            }

            i32 * current_phase = &phase;
            switch (*current_phase) {
            case ChooseFoodQuantity:
                if (static_cast<u8>(GetHardwarePressedKeys(&state)) & A_BUTTON) {
                    u32 remaining = quantity_selector.GetQuantity();
                    bool all_delivered = true;
                    save->npcs.AddUnk00_6(remaining);
                    SubtractMoneyFromAccount(&save->money_account, selected->price * remaining);
                    DrawShopMoney(this);

                    if (empty_hand != 0) {
                        remaining -= empty_hand;
                        SetHeldFood(&save->farmer.held_item, Food(selected->item_id));
                        all_delivered = false;
                    }

                    u32 unplaced;
                    if (remaining != 0) {
                        // This folded-out constraint keeps the receipt registers live during
                        // allocation without adding a phase write or a runtime branch.
                        if ((static_cast<u16>(remaining) >> 16) != 0)
                            asm("" : : "l"(current_phase), "l"(receipt_phase));
                        unplaced = save->farmer.rucksack.AddAmountOfFood(selected->item_id, remaining);
                        if (remaining > unplaced)
                            all_delivered = false;
                        // Branch past the common receipt only for a refrigerator delivery.
                        if (unplaced != 0)
                            goto deliver_food;
                    }

                    {
                        // Load the shop receiver before the message address.
                        register ShopScreenCore * screen asm("r0") = this;
                        SetShopMessageText(screen, gText_Supermarket_ThankYou);
                    }
                    dialog.ShowPortrait(TALK_PORTRAIT_JEFF_HAPPY);
                    *current_phase = receipt_phase;
                    break;

deliver_food:
                    save->farm.farm_house.GetFridge()->AddAmountOf(selected->item_id, unplaced);
                    // Keep the receiver in r0 before loading either regional receipt.
                    if (all_delivered) {
                        register ShopScreenCore * screen asm("r0") = this;
#if defined(REGION_JP)
                        SetShopMessageText(screen, gText_Supermarket_FoodDelivery);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                        SetShopMessageText(screen, gText_Supermarket_DeliveryPartial);
#endif
                    } else {
                        register ShopScreenCore * screen asm("r0") = this;
#if defined(REGION_JP)
                        SetShopMessageText(screen, gText_Supermarket_FoodDelivery_2);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                        SetShopMessageText(screen, gText_Supermarket_FoodDelivery);
#endif
                    }
                    dialog.ShowPortrait(TALK_PORTRAIT_JEFF_HAPPY);
                    phase = receipt_phase;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    // Preserve the same receiver-first order on cancellation.
                    register ShopScreenCore * screen asm("r0") = this;
                    SetShopMessageText(screen, gText_Supermarket_FoodPurchaseConfirmation);
                    dialog.ShowPortrait(TALK_PORTRAIT_JEFF_AFRAID);
                    *current_phase = receipt_phase;
                } else if (quantity_selector.IsActive()) {
                    quantity_selector.Update();
                }
                break;
            case ShowFoodPurchaseReceipt:
                if (dialog_state == SeedShopNoticeComplete) {
                    *current_phase = FadeOutFoodPurchase;
                    closing = true;
                    EndHardwareBlend(&active_fade->blend, SeedShopFadeStep, 1, 1);
                    GetHardwareCommandList(&state)->Append(*fade_slot);
                }
                break;
            case FadeOutFoodPurchase:
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

SupermarketPurchaseScene::SupermarketPurchaseScene(
    SceneTransitionOwner next, GameStateSaveImage * image,
    MarySupermarketItemId item)
    : core(new SupermarketPurchaseSceneCore(image, item)),
      continuation(next)
{
}

SupermarketPurchaseScene::~SupermarketPurchaseScene()
{
}

SceneTransitionOwner SupermarketPurchaseScene::Run()
{
    core->Run();
    return continuation;
}

SupermarketCatalogEntry const gSupermarketCropSeedCatalog[] = {
    { ITEM_TOOL_SEEDS_TURNIP      , 120 },
    { ITEM_TOOL_SEEDS_POTATO      , 150 },
    { ITEM_TOOL_SEEDS_CUCUMBER    , 200 },
    { ITEM_TOOL_SEEDS_STRAWBERRY  , 150 },
    { ITEM_TOOL_SEEDS_TOMATO      , 200 },
    { ITEM_TOOL_SEEDS_CORN        , 300 },
    { ITEM_TOOL_SEEDS_ONION       , 150 },
    { ITEM_TOOL_SEEDS_PUMPKIN     , 500 },
    { ITEM_TOOL_SEEDS_EGGPLANT    , 120 },
    { ITEM_TOOL_SEEDS_CARROT      , 300 },
    { ITEM_TOOL_SEEDS_SWEET_POTATO, 300 },
    { ITEM_TOOL_SEEDS_SPINACH     , 200 },
    { ITEM_TOOL_SEEDS_GRASS       , 500 },
};

#include FOMT_TEXT_INCLUDE(scene_supermarket_1.cc)

SupermarketCatalogEntry const gSupermarketFoodCatalog[] = {
    { ITEM_FOOD_RICE_BALL               , 100 },
    { ITEM_FOOD_BREAD                   , 100 },
    { ITEM_FOOD_OIL                     , 50  },
    { ITEM_FOOD_FLOUR                   , 50  },
    { ITEM_FOOD_CURRY_POWDER            , 50  },
    { ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR, 100 },
    { ITEM_FOOD_CHOCOLATE               , 100 },
    { 0                                 , 0   }, // Retained zero entry; the purchase routine indexes the table directly.
};

#include FOMT_TEXT_INCLUDE(scene_supermarket_2.cc)
