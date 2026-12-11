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

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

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

asm_unified(
    ".text\n"
);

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

asm_unified(
    "    .align 2, 0\n"
    "thumb_func_start Run__28SupermarketPurchaseSceneCore\n"
    "Run__28SupermarketPurchaseSceneCore:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0xd8\n"
    "adds r7, r0, #0\n"
    "bl EnableHardwareForcedBlank\n"
    "adds r0, r7, #0\n"
    "bl InitializeShopScreenDisplay\n"
    "movs r0, #0x10\n"
    "str r0, [sp, #0xc]\n"
    "add r6, sp, #0x18\n"
    "ldr r1, .Lsupermarket_9_03b4\n"
    "adds r0, r6, #0\n"
    "bl __22IndexedResourceArchivePCUc\n"
    "add r0, sp, #0x48\n"
    "movs r5, #0\n"
    "movs r4, #0\n"
    "strh r4, [r0]\n"
    "strh r4, [r0, #2]\n"
    "add r0, sp, #0x4c\n"
    "adds r1, r6, #0\n"
    "movs r2, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "add r0, sp, #0x60\n"
    "strh r4, [r0]\n"
    "strh r4, [r0, #2]\n"
    "strh r4, [r0, #4]\n"
    "strh r4, [r0, #6]\n"
    "strh r4, [r0, #8]\n"
    "str r4, [r0, #0xc]\n"
    "strb r5, [r0, #0x10]\n"
    "strb r5, [r0, #0x11]\n"
    "str r4, [r0, #0x14]\n"
    "strb r5, [r0, #0x18]\n"
    "add r0, sp, #0x7c\n"
    "strb r5, [r0]\n"
    "add r5, sp, #0x80\n"
    "str r4, [sp, #0x80]\n"
    "strh r4, [r5, #4]\n"
    "add r0, sp, #0x88\n"
    "mov sl, r0\n"
    "str r4, [r0]\n"
    "strh r4, [r0, #4]\n"
    "add r1, sp, #0x90\n"
    "mov sb, r1\n"
    "str r4, [r1]\n"
    "strh r4, [r1, #4]\n"
    "add r0, sp, #0x98\n"
    "str r4, [r0]\n"
    "strh r4, [r0, #4]\n"
    "add r1, sp, #8\n"
    "movs r0, #0x20\n"
    "strh r0, [r1]\n"
    "ldr r2, .Lsupermarket_9_03b8\n"
    "adds r0, r7, r2\n"
    "ldr r0, [r0]\n"
    "lsls r0, r0, #3\n"
    "ldr r1, .Lsupermarket_9_03bc\n"
    "adds r0, r0, r1\n"
    "ldr r1, [r0, #4]\n"
    "ldr r0, [r0]\n"
    "add r3, sp, #0xc4\n"
    "mov r8, r3\n"
    "mov r4, r8\n"
    "str r0, [r4]\n"
    "str r1, [r4, #4]\n"
    "add r6, sp, #0xa0\n"
    "ldr r1, [r4]\n"
    "adds r0, r6, #0\n"
    "bl __4FoodUi\n"
    "adds r0, r6, #0\n"
    "bl GetIconId__C4Food\n"
    "adds r1, r0, #0\n"
    "lsls r1, r1, #0x10\n"
    "lsrs r1, r1, #0x10\n"
    "add r4, sp, #0x4c\n"
    "adds r0, r4, #0\n"
    "bl ResolveIndexedResourceHandle\n"
    "ldr r1, [sp, #0x4c]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r4, #0xc]\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [sp, #0x50]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "add r0, sp, #0xa4\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "add r4, sp, #0xa4\n"
    "adds r0, r4, #0\n"
    "adds r1, r4, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "adds r0, r4, #0\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r5!, {r1, r2, r3}\n"
    "ldm r0!, {r1, r2, r3}\n"
    "stm r5!, {r1, r2, r3}\n"
    "ldm r0!, {r1, r2}\n"
    "stm r5!, {r1, r2}\n"
    "mov r3, sl\n"
    "ldr r0, [r3]\n"
    "str r0, [sp, #0x10]\n"
    "mov r1, sb\n"
    "ldr r0, [r1]\n"
    "str r0, [sp, #0x14]\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x20\n"
    "ldr r0, [r7, #0x20]\n"
    "mov sl, r8\n"
    "cmp r0, #0x27\n"
    "bhi .Lsupermarket_9_0114\n"
    "lsls r0, r0, #4\n"
    "adds r0, #4\n"
    "adds r0, r1, r0\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_010e\n"
    "add r1, sp, #8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lsupermarket_9_010e:\n"
    "ldr r0, [r7, #0x20]\n"
    "adds r0, #1\n"
    "str r0, [r7, #0x20]\n"
    ".Lsupermarket_9_0114:\n"
    "ldr r0, [r7, #0x1c]\n"
    "ldr r1, [r0, #0x18]\n"
    "movs r4, #4\n"
    "lsls r4, r4, #6\n"
    "adds r1, r1, r4\n"
    "adds r1, #0x32\n"
    "mov r2, sl\n"
    "ldr r0, [r2, #4]\n"
    "movs r6, #0x20\n"
    "str r6, [sp]\n"
    "movs r2, #0xa0\n"
    "movs r3, #0\n"
#if defined(REGION_JP)
    "bl DrawDecimalTo2x2Tilemap\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl DrawDecimalTo1x2Tilemap\n"
#endif
    "ldr r0, [r7, #0x1c]\n"
    "ldr r0, [r0, #0x18]\n"
    "adds r0, r0, r4\n"
    "adds r0, #0x34\n"
    "movs r5, #0\n"
    "str r5, [sp]\n"
    "str r6, [sp, #4]\n"
    "movs r1, #0x20\n"
    "movs r2, #2\n"
    "movs r3, #2\n"
    "bl Fill2DGfxTilemapRect\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "movs r1, #0x3f\n"
    "add r3, sp, #0xa0\n"
    "strh r1, [r3]\n"
    "adds r0, #0x50\n"
    "strh r1, [r0]\n"
    "movs r0, #0x10\n"
    "bl __builtin_new\n"
    "adds r4, r0, #0\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareDisplayState\n"
    "adds r1, r0, #0\n"
    "str r5, [r4]\n"
    "str r5, [r4, #4]\n"
    "ldr r0, .Lsupermarket_9_03c0\n"
    "str r0, [r4, #8]\n"
    "adds r5, r4, #0\n"
    "adds r5, #0xc\n"
    "adds r0, r5, #0\n"
    "bl __23HardwareBlendControllerP20HardwareDisplayState\n"
    "str r4, [sp, #0xa0]\n"
    "ldr r1, .Lsupermarket_9_03c4\n"
    "adds r0, r5, #0\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl BeginHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r1, [sp, #0xa0]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    "movs r4, #0\n"
    "str r4, [sp, #0xcc]\n"
    "ldr r1, .Lsupermarket_9_03b8\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "lsls r0, r0, #3\n"
    "ldr r1, .Lsupermarket_9_03bc\n"
    "adds r0, r0, r1\n"
    "ldr r1, [r0, #4]\n"
    "ldr r0, [r0]\n"
    "add r2, sp, #0xc4\n"
    "str r0, [r2]\n"
    "str r1, [r2, #4]\n"
    "mov r2, sl\n"
    "ldr r2, [r2, #4]\n"
    "mov sb, r2\n"
    "movs r3, #0\n"
    "str r3, [sp, #0xd0]\n"
    "mov r8, r3\n"
    "ldr r0, [r7, #8]\n"
    "ldr r4, .Lsupermarket_9_03c8\n"
    "adds r0, r0, r4\n"
    "bl GetEmptyItemSlotCount__C8Rucksack\n"
    "adds r6, r0, #0\n"
    "ldr r0, [r7, #8]\n"
    "movs r5, #0xfa\n"
    "lsls r5, r5, #1\n"
    "adds r0, r0, r5\n"
    "bl GetFridge__9FarmHouse\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_01ec\n"
    "ldr r0, [r7, #8]\n"
    "adds r0, r0, r5\n"
    "bl GetFridge__9FarmHouse\n"
    "mov r2, sl\n"
    "ldr r1, [r2]\n"
    "bl GetAvailableSpaceFor__C6FridgeUi\n"
    "mov r8, r0\n"
    ".Lsupermarket_9_01ec:\n"
    "ldr r0, [r7, #8]\n"
    "ldr r4, .Lsupermarket_9_03cc\n"
    "adds r0, r0, r4\n"
    "bl IsHeldItemEmpty\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_0200\n"
    "movs r3, #1\n"
    "str r3, [sp, #0xd0]\n"
    ".Lsupermarket_9_0200:\n"
    "ldr r0, [sp, #0xd0]\n"
    "adds r2, r6, r0\n"
    "add r2, r8\n"
    "ldr r1, .Lsupermarket_9_03d0\n"
    "adds r0, r7, r1\n"
    "mov r1, sb\n"
    "movs r3, #5\n"
    "bl Configure__26UiPurchaseQuantitySelectorUiUiUi\n"
    "movs r2, #0\n"
    "mov sb, r2\n"
    "mov r8, r2\n"
    "ldr r0, [r7, #8]\n"
    "ldr r3, .Lsupermarket_9_03c8\n"
    "adds r0, r0, r3\n"
    "mov r2, sl\n"
    "ldr r1, [r2]\n"
    "bl GetAmountOfFood__C8RucksackUi\n"
    "adds r6, r0, #0\n"
    "ldr r0, [r7, #8]\n"
    "adds r0, r0, r5\n"
    "bl GetFridge__9FarmHouse\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_0246\n"
    "ldr r0, [r7, #8]\n"
    "adds r0, r0, r5\n"
    "bl GetFridge__9FarmHouse\n"
    "mov r3, sl\n"
    "ldr r1, [r3]\n"
    "bl GetAmountOf__C6FridgeUi\n"
    "mov r8, r0\n"
    ".Lsupermarket_9_0246:\n"
    "ldr r0, [r7, #8]\n"
    "adds r0, r0, r4\n"
    "bl IsHeldItemEmpty\n"
    "lsls r0, r0, #0x18\n"
    "cmp r0, #0\n"
    "bne .Lsupermarket_9_0284\n"
    "ldr r0, [r7, #8]\n"
    "adds r0, r0, r4\n"
    "bl GetKind__C8HeldItem\n"
    "cmp r0, #0\n"
    "bne .Lsupermarket_9_0284\n"
    "ldr r1, [r7, #8]\n"
    "adds r1, r1, r4\n"
    "add r0, sp, #0xa4\n"
    "bl GetHeldFood\n"
    "add r0, sp, #0xa4\n"
    "bl GetId__C4Food\n"
    "movs r2, #0\n"
    "mov r4, sl\n"
    "ldr r1, [r4]\n"
    "cmp r0, r1\n"
    "bne .Lsupermarket_9_027c\n"
    "movs r2, #1\n"
    ".Lsupermarket_9_027c:\n"
    "cmp r2, #0\n"
    "beq .Lsupermarket_9_0284\n"
    "movs r0, #1\n"
    "mov sb, r0\n"
    ".Lsupermarket_9_0284:\n"
    "mov r1, sb\n"
    "adds r0, r6, r1\n"
    "add r0, r8\n"
    "add r1, sp, #0xa4\n"
    "movs r2, #7\n"
#if defined(REGION_JP)
    "bl FormatFullWidthDecimal\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "bl FormatSignedDecimal\n"
#endif
    "add r5, sp, #0xb4\n"
    "mov r2, sl\n"
    "ldr r1, [r2]\n"
    "adds r0, r5, #0\n"
    "bl __4FoodUi\n"
    "movs r3, #0xd5\n"
    "lsls r3, r3, #3\n"
    "adds r4, r7, r3\n"
    "movs r0, #0\n"
    "strb r0, [r4]\n"
    "adds r0, r5, #0\n"
    "bl GetName__C4Food\n"
    "mov sb, r0\n"
    "mov r5, sb\n"
    "adds r0, r4, #0\n"
    "bl strlen\n"
    "adds r1, r4, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r6, r1, r0\n"
    "cmp r6, #0\n"
    "beq .Lsupermarket_9_02e4\n"
    "adds r0, r5, #0\n"
    "bl strlen\n"
    "adds r5, r0, #0\n"
    "cmp r5, r6\n"
    "bls .Lsupermarket_9_02d2\n"
    "adds r5, r6, #0\n"
    ".Lsupermarket_9_02d2:\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r5, #0\n"
    "bl memcpy\n"
    "mov r2, r8\n"
    "adds r0, r2, r5\n"
    "movs r3, #0\n"
    "strb r3, [r0]\n"
    ".Lsupermarket_9_02e4:\n"
    "ldr r0, .Lsupermarket_9_03d4\n"
    "mov sb, r0\n"
    "adds r0, r4, #0\n"
    "bl strlen\n"
    "adds r1, r4, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r6, r1, r0\n"
    "cmp r6, #0\n"
    "beq .Lsupermarket_9_031a\n"
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r5, r0, #0\n"
    "cmp r5, r6\n"
    "bls .Lsupermarket_9_0308\n"
    "adds r5, r6, #0\n"
    ".Lsupermarket_9_0308:\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r5, #0\n"
    "bl memcpy\n"
    "mov r2, r8\n"
    "adds r1, r2, r5\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lsupermarket_9_031a:\n"
    "ldr r0, .Lsupermarket_9_03d8\n"
    "ldr r0, [r0]\n"
    "mov sb, r0\n"
    "adds r0, r4, #0\n"
    "bl strlen\n"
    "adds r3, r4, r0\n"
    "mov r8, r3\n"
    "movs r1, #0x63\n"
    "subs r6, r1, r0\n"
    "cmp r6, #0\n"
    "beq .Lsupermarket_9_0352\n"
    "mov r0, sb\n"
    "bl strlen\n"
    "adds r5, r0, #0\n"
    "cmp r5, r6\n"
    "bls .Lsupermarket_9_0340\n"
    "adds r5, r6, #0\n"
    ".Lsupermarket_9_0340:\n"
    "mov r0, r8\n"
    "mov r1, sb\n"
    "adds r2, r5, #0\n"
    "bl memcpy\n"
    "mov r0, r8\n"
    "adds r1, r0, r5\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lsupermarket_9_0352:\n"
    "adds r0, r4, #0\n"
    "bl strlen\n"
    "adds r1, r4, r0\n"
    "mov r8, r1\n"
    "movs r1, #0x63\n"
    "subs r6, r1, r0\n"
    "cmp r6, #0\n"
    "beq .Lsupermarket_9_0384\n"
    "add r0, sp, #0xa4\n"
    "bl strlen\n"
    "adds r5, r0, #0\n"
    "cmp r5, r6\n"
    "bls .Lsupermarket_9_0372\n"
    "adds r5, r6, #0\n"
    ".Lsupermarket_9_0372:\n"
    "mov r0, r8\n"
    "add r1, sp, #0xa4\n"
    "adds r2, r5, #0\n"
    "bl memcpy\n"
    "mov r2, r8\n"
    "adds r1, r2, r5\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lsupermarket_9_0384:\n"
    "ldr r0, .Lsupermarket_9_03dc\n"
    "ldr r0, [r0]\n"
    "mov r8, r0\n"
    "adds r0, r4, #0\n"
    "bl strlen\n"
    "adds r6, r4, r0\n"
    "movs r1, #0x63\n"
    "subs r5, r1, r0\n"
    "cmp r5, #0\n"
    "beq .Lsupermarket_9_03e6\n"
    "mov r0, r8\n"
    "bl strlen\n"
    "adds r4, r0, #0\n"
    "cmp r4, r5\n"
    "bls .Lsupermarket_9_03a8\n"
    "adds r4, r5, #0\n"
    ".Lsupermarket_9_03a8:\n"
    "adds r0, r6, #0\n"
    "mov r1, r8\n"
    "adds r2, r4, #0\n"
    "bl memcpy\n"
    "b .Lsupermarket_9_03e0\n"
    ".align 2, 0\n"
    ".Lsupermarket_9_03b4: .word gCommonIndexedResourceArchive\n"
    ".Lsupermarket_9_03b8: .word 0x6a4\n"
    ".Lsupermarket_9_03bc: .word gSupermarketFoodCatalog\n"
    ".Lsupermarket_9_03c0: .word __vt_19HardwareBlendObject\n"
    ".Lsupermarket_9_03c4: .word 0x889\n"
    ".Lsupermarket_9_03c8: .word 0x1c38\n"
    ".Lsupermarket_9_03cc: .word 0x1c2c\n"
    ".Lsupermarket_9_03d0: .word 0x684\n"
    ".Lsupermarket_9_03d4: .word gText_Supermarket_BlankLinePair\n"
    ".Lsupermarket_9_03d8: .word gShopCommonOwnedQuantityLabelTextRef\n"
    ".Lsupermarket_9_03dc: .word gShopCommonQuantitySuffixTextRef\n"
    ".Lsupermarket_9_03e0:\n"
    "adds r1, r6, r4\n"
    "movs r0, #0\n"
    "strb r0, [r1]\n"
    ".Lsupermarket_9_03e6:\n"
    "movs r3, #0xd5\n"
    "lsls r3, r3, #3\n"
    "adds r1, r7, r3\n"
    "adds r0, r7, #0\n"
    "bl SetShopDescriptionText\n"
    "mov r4, sp\n"
    "adds r4, #0xa0\n"
    "str r4, [sp, #0xd4]\n"
    "movs r0, #1\n"
    "mov sb, r0\n"
    ".Lsupermarket_9_03fc:\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareFrame\n"
    "adds r0, r7, #0\n"
    "bl UpdateHardwareInput\n"
    "ldr r1, [sp, #0xd4]\n"
    "ldr r3, [r1]\n"
    "ldr r1, [r3]\n"
    "rsbs r0, r1, #0\n"
    "orrs r0, r1\n"
    "cmp r0, #0\n"
    "bge .Lsupermarket_9_0418\n"
    "b .Lsupermarket_9_05ca\n"
    ".Lsupermarket_9_0418:\n"
    "ldr r2, [sp, #0xcc]\n"
    "cmp r2, #0\n"
    "beq .Lsupermarket_9_0420\n"
    "b .Lsupermarket_9_05d8\n"
    ".Lsupermarket_9_0420:\n"
    "ldr r4, .Lsupermarket_9_04e0\n"
    "adds r4, r4, r7\n"
    "mov r8, r4\n"
    "ldr r0, [r4]\n"
    "cmp r0, #1\n"
    "bne .Lsupermarket_9_042e\n"
    "b .Lsupermarket_9_0594\n"
    ".Lsupermarket_9_042e:\n"
    "cmp r0, #1\n"
    "ble .Lsupermarket_9_0434\n"
    "b .Lsupermarket_9_05ca\n"
    ".Lsupermarket_9_0434:\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_043a\n"
    "b .Lsupermarket_9_05ca\n"
    ".Lsupermarket_9_043a:\n"
    "adds r0, r7, #0\n"
    "bl GetHardwarePressedKeys\n"
    "movs r1, #1\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "bne .Lsupermarket_9_044a\n"
    "b .Lsupermarket_9_054c\n"
    ".Lsupermarket_9_044a:\n"
    "ldr r1, .Lsupermarket_9_04e4\n"
    "adds r0, r7, r1\n"
    "ldr r6, [r0, #0x14]\n"
    "movs r5, #1\n"
    "ldr r0, [r7, #8]\n"
    "ldr r2, .Lsupermarket_9_04e8\n"
    "adds r0, r0, r2\n"
    "adds r1, r6, #0\n"
    "bl AddUnk00_6__13NpcCollectionUi\n"
    "ldr r0, [r7, #8]\n"
    "ldr r3, .Lsupermarket_9_04ec\n"
    "adds r0, r0, r3\n"
    "mov r4, sl\n"
    "ldr r1, [r4, #4]\n"
    "muls r1, r6, r1\n"
    "bl SubtractMoneyFromAccount\n"
    "adds r0, r7, #0\n"
    "bl DrawShopMoney\n"
    "ldr r0, [sp, #0xd0]\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_04a4\n"
    "subs r6, r6, r0\n"
    "ldr r5, [r7, #8]\n"
    "ldr r1, .Lsupermarket_9_04f0\n"
    "adds r5, r5, r1\n"
    "add r4, sp, #0xb8\n"
    "mov r2, sl\n"
    "ldr r1, [r2]\n"
    "adds r0, r4, #0\n"
    "bl __4FoodUi\n"
    "ldrb r1, [r4]\n"
    "ldrb r0, [r4, #1]\n"
    "lsls r0, r0, #8\n"
    "orrs r0, r1\n"
    "ldrb r1, [r4, #2]\n"
    "lsls r1, r1, #0x10\n"
    "orrs r1, r0\n"
    "adds r0, r5, #0\n"
    "bl SetHeldFood\n"
    "movs r5, #0\n"
    ".Lsupermarket_9_04a4:\n"
    "cmp r6, #0\n"
    "beq .Lsupermarket_9_04c4\n"
    "ldr r0, [r7, #8]\n"
    "ldr r1, .Lsupermarket_9_04f4\n"
    "adds r0, r0, r1\n"
    "mov r2, sl\n"
    "ldr r1, [r2]\n"
    "adds r2, r6, #0\n"
    "bl AddAmountOfFood__8RucksackUiUi\n"
    "adds r4, r0, #0\n"
    "cmp r6, r4\n"
    "bls .Lsupermarket_9_04c0\n"
    "movs r5, #0\n"
    ".Lsupermarket_9_04c0:\n"
    "cmp r4, #0\n"
    "bne .Lsupermarket_9_04fc\n"
    ".Lsupermarket_9_04c4:\n"
    "adds r0, r7, #0\n"
    "ldr r1, .Lsupermarket_9_04f8\n"
    "bl SetShopMessageText\n"
    "movs r3, #0xd2\n"
    "lsls r3, r3, #2\n"
    "adds r0, r7, r3\n"
    "movs r1, #0x44\n"
    "bl ShowPortrait__C12UiStateOwnerUi\n"
    "mov r4, sb\n"
    "mov r0, r8\n"
    "str r4, [r0]\n"
    "b .Lsupermarket_9_05ca\n"
    ".align 2, 0\n"
    ".Lsupermarket_9_04e0: .word 0x70c\n"
    ".Lsupermarket_9_04e4: .word 0x684\n"
    ".Lsupermarket_9_04e8: .word 0x1cd4\n"
    ".Lsupermarket_9_04ec: .word 0x1aa8\n"
    ".Lsupermarket_9_04f0: .word 0x1c2c\n"
    ".Lsupermarket_9_04f4: .word 0x1c38\n"
    ".Lsupermarket_9_04f8: .word gText_Supermarket_ThankYou\n"
    ".Lsupermarket_9_04fc:\n"
    "ldr r0, [r7, #8]\n"
    "movs r1, #0xfa\n"
    "lsls r1, r1, #1\n"
    "adds r0, r0, r1\n"
    "bl GetFridge__9FarmHouse\n"
    "mov r2, sl\n"
    "ldr r1, [r2]\n"
    "adds r2, r4, #0\n"
    "bl AddAmountOf__6FridgeUiUi\n"
    "cmp r5, #0\n"
    "beq .Lsupermarket_9_0524\n"
    "adds r0, r7, #0\n"
    "ldr r1, .Lsupermarket_9_0520\n"
    "bl SetShopMessageText\n"
    "b .Lsupermarket_9_052c\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lsupermarket_9_0520: .word gText_Supermarket_FoodDelivery\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lsupermarket_9_0520: .word gText_Supermarket_DeliveryPartial\n"
#endif
    ".Lsupermarket_9_0524:\n"
    "adds r0, r7, #0\n"
    "ldr r1, .Lsupermarket_9_0544\n"
    "bl SetShopMessageText\n"
    ".Lsupermarket_9_052c:\n"
    "movs r3, #0xd2\n"
    "lsls r3, r3, #2\n"
    "adds r0, r7, r3\n"
    "movs r1, #0x44\n"
    "bl ShowPortrait__C12UiStateOwnerUi\n"
    "ldr r4, .Lsupermarket_9_0548\n"
    "adds r0, r7, r4\n"
    "mov r1, sb\n"
    "str r1, [r0]\n"
    "b .Lsupermarket_9_05ca\n"
    ".align 2, 0\n"
#if defined(REGION_JP)
    ".Lsupermarket_9_0544: .word gText_Supermarket_FoodDelivery_2\n"
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    ".Lsupermarket_9_0544: .word gText_Supermarket_FoodDelivery\n"
#endif
    ".Lsupermarket_9_0548: .word 0x70c\n"
    ".Lsupermarket_9_054c:\n"
    "adds r0, r7, #0\n"
    "bl GetHardwarePressedKeys\n"
    "movs r1, #2\n"
    "ands r0, r1\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_057c\n"
    "adds r0, r7, #0\n"
    "ldr r1, .Lsupermarket_9_0578\n"
    "bl SetShopMessageText\n"
    "movs r2, #0xd2\n"
    "lsls r2, r2, #2\n"
    "adds r0, r7, r2\n"
    "movs r1, #0x46\n"
    "bl ShowPortrait__C12UiStateOwnerUi\n"
    "mov r3, sb\n"
    "mov r4, r8\n"
    "str r3, [r4]\n"
    "b .Lsupermarket_9_05ca\n"
    ".align 2, 0\n"
    ".Lsupermarket_9_0578: .word gText_Supermarket_FoodPurchaseConfirmation\n"
    ".Lsupermarket_9_057c:\n"
    "ldr r0, .Lsupermarket_9_0590\n"
    "adds r1, r7, r0\n"
    "ldrb r0, [r1, #8]\n"
    "cmp r0, #0\n"
    "beq .Lsupermarket_9_05ca\n"
    "adds r0, r1, #0\n"
    "bl Update__26UiPurchaseQuantitySelector\n"
    "b .Lsupermarket_9_05ca\n"
    ".align 2, 0\n"
    ".Lsupermarket_9_0590: .word 0x684\n"
    ".Lsupermarket_9_0594:\n"
    "movs r1, #0xd4\n"
    "lsls r1, r1, #2\n"
    "adds r0, r7, r1\n"
    "ldr r0, [r0]\n"
    "cmp r0, #3\n"
    "bne .Lsupermarket_9_05ca\n"
    "movs r0, #2\n"
    "mov r2, r8\n"
    "str r0, [r2]\n"
    "movs r4, #1\n"
    "str r4, [sp, #0xcc]\n"
    "adds r0, r3, #0\n"
    "adds r0, #0xc\n"
    "ldr r1, .Lsupermarket_9_05d4\n"
    "movs r2, #1\n"
    "movs r3, #1\n"
    "bl EndHardwareBlend\n"
    "adds r0, r7, #0\n"
    "bl GetHardwareCommandList\n"
    "ldr r2, [r0, #8]\n"
    "ldr r3, [sp, #0xd4]\n"
    "ldr r1, [r3]\n"
    "ldr r2, [r2, #0x10]\n"
    "bl _call_via_r2\n"
    ".Lsupermarket_9_05ca:\n"
    "adds r0, r7, #0\n"
    "bl UpdateShopScreenDisplay\n"
    "b .Lsupermarket_9_03fc\n"
    ".align 2, 0\n"
    ".Lsupermarket_9_05d4: .word 0x889\n"
    ".Lsupermarket_9_05d8:\n"
    "ldr r0, [r3, #8]\n"
    "ldr r2, [r0, #0xc]\n"
    "adds r0, r3, #0\n"
    "movs r1, #3\n"
    "bl _call_via_r2\n"
    "ldr r0, .Lsupermarket_9_05f8\n"
    "str r0, [sp, #0x18]\n"
    "add sp, #0xd8\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lsupermarket_9_05f8: .word __vt_23IndexedResourceProvider\n"
    "\n"
);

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
