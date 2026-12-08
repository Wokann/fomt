#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_special_merchant_shop.hh"
#include "item.hh"

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
);

enum SpecialMerchantShopPhase {
    SPECIAL_MERCHANT_BROWSE,
    SPECIAL_MERCHANT_BUY_ONE,
    SPECIAL_MERCHANT_WAIT_FOR_RECEIPT,
    SPECIAL_MERCHANT_WAIT_FOR_DIALOG,
    SPECIAL_MERCHANT_CHOOSE_QUANTITY,
    SPECIAL_MERCHANT_LEAVE,
};

SpecialMerchantShopSceneCore::SpecialMerchantShopSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image), phase(SPECIAL_MERCHANT_BROWSE), has_purchased(false), description()
{
}

SpecialMerchantShopSceneCore::~SpecialMerchantShopSceneCore()
{
}

asm_unified(
    "    .align 2, 0\n"
    "thumb_func_start DrawCatalog__28SpecialMerchantShopSceneCore\n"
    "DrawCatalog__28SpecialMerchantShopSceneCore:\n"
    "push {r4, r5, r6, r7, lr}\n"
    "mov r7, sl\n"
    "mov r6, sb\n"
    "mov r5, r8\n"
    "push {r5, r6, r7}\n"
    "sub sp, #0x140\n"
    "adds r7, r0, #0\n"
    "movs r0, #0x10\n"
    "str r0, [sp, #0xc]\n"
    "movs r0, #4\n"
    "str r0, [sp, #0x134]\n"
    "add r6, sp, #0x18\n"
    "ldr r1, .Lspecial_merchant_2_0160\n"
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
    "add r1, sp, #0x80\n"
    "str r4, [sp, #0x80]\n"
    "strh r4, [r1, #4]\n"
    "add r6, sp, #0x88\n"
    "str r4, [r6]\n"
    "strh r4, [r6, #4]\n"
    "add r5, sp, #0x90\n"
    "str r4, [r5]\n"
    "strh r4, [r5, #4]\n"
    "add r0, sp, #0x98\n"
    "str r4, [r0]\n"
    "strh r4, [r0, #4]\n"
    "ldr r0, [r7, #0x1c]\n"
    "bl ClearScrollBuffer\n"
    "adds r3, r7, #0\n"
    "adds r3, #0x20\n"
    "movs r2, #0x24\n"
    "adds r2, r2, r7\n"
    "mov ip, r2\n"
    "ldr r0, [r7, #0x20]\n"
    "lsls r0, r0, #4\n"
    "adds r0, #4\n"
    "adds r0, r3, r0\n"
    "adds r2, r0, #0\n"
    "mov r1, ip\n"
    "ldr r4, [r3]\n"
    "cmp r1, r2\n"
    "beq .Lspecial_merchant_2_0092\n"
    ".Lspecial_merchant_2_008c:\n"
    "adds r1, #0x10\n"
    "cmp r1, r2\n"
    "bne .Lspecial_merchant_2_008c\n"
    ".Lspecial_merchant_2_0092:\n"
    "mov r1, ip\n"
    "subs r0, r0, r1\n"
    "asrs r0, r0, #4\n"
    "subs r0, r4, r0\n"
    "str r0, [r3]\n"
    "movs r2, #0\n"
    "mov sl, r2\n"
    "movs r3, #0xa9\n"
    "lsls r3, r3, #2\n"
    "adds r0, r7, r3\n"
    "ldr r0, [r0]\n"
    "cmp sl, r0\n"
    "blo .Lspecial_merchant_2_00ae\n"
    "b .Lspecial_merchant_2_025c\n"
    ".Lspecial_merchant_2_00ae:\n"
    "movs r4, #0\n"
    "mov sb, r4\n"
    "movs r5, #0\n"
    "adds r0, r3, #0\n"
    "adds r0, r7, r0\n"
    "str r0, [sp, #0x138]\n"
    "add r6, sp, #0xa0\n"
    "movs r1, #0xaa\n"
    "lsls r1, r1, #2\n"
    "adds r1, r1, r7\n"
    "mov r8, r1\n"
    ".Lspecial_merchant_2_00c4:\n"
    "add r1, sp, #8\n"
    "ldr r2, [sp, #0x134]\n"
    "lsls r0, r2, #3\n"
    "strh r0, [r1]\n"
    "mov r3, r8\n"
    "ldr r0, [r3]\n"
    "lsls r0, r0, #3\n"
    "ldr r1, .Lspecial_merchant_2_0164\n"
    "adds r0, r0, r1\n"
    "ldr r1, [r0, #4]\n"
    "ldr r0, [r0]\n"
    "add r2, sp, #0x12c\n"
    "str r0, [r2]\n"
    "str r1, [r2, #4]\n"
    "ldr r1, [r2]\n"
    "cmp r1, #0xa\n"
    "beq .Lspecial_merchant_2_0168\n"
    "add r4, sp, #0x128\n"
    "adds r0, r4, #0\n"
    "bl __7ArticleUi\n"
    "adds r0, r4, #0\n"
    "bl GetIconId__C7Article\n"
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
    "add r0, sp, #0xa0\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "adds r0, r6, #0\n"
    "adds r1, r6, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "add r1, sp, #0x80\n"
    "adds r0, r6, #0\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldm r0!, {r2, r4}\n"
    "stm r1!, {r2, r4}\n"
    "ldr r0, [sp, #0x88]\n"
    "str r0, [sp, #0x10]\n"
    "ldr r0, [sp, #0x90]\n"
    "str r0, [sp, #0x14]\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x20\n"
    "ldr r0, [r7, #0x20]\n"
    "cmp r0, #0x27\n"
    "bhi .Lspecial_merchant_2_0210\n"
    "lsls r0, r0, #4\n"
    "adds r0, #4\n"
    "adds r0, r1, r0\n"
    "cmp r0, #0\n"
    "beq .Lspecial_merchant_2_0158\n"
    "add r1, sp, #8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lspecial_merchant_2_0158:\n"
    "ldr r0, [r7, #0x20]\n"
    "adds r0, #1\n"
    "str r0, [r7, #0x20]\n"
    "b .Lspecial_merchant_2_0210\n"
    ".align 2, 0\n"
    ".Lspecial_merchant_2_0160: .word gCommonIndexedResourceArchive\n"
    ".Lspecial_merchant_2_0164: .word gSpecialMerchantShopCatalog\n"
    ".Lspecial_merchant_2_0168:\n"
    "mov r3, sp\n"
    "adds r3, #0xc0\n"
    "str r3, [sp, #0x13c]\n"
    "adds r0, r3, #0\n"
    "ldr r1, .Lspecial_merchant_2_0298\n"
    "bl __22IndexedResourceArchivePCUc\n"
    "add r0, sp, #0xf0\n"
    "strh r5, [r0]\n"
    "strh r5, [r0, #2]\n"
    "add r0, sp, #0xf4\n"
    "ldr r1, [sp, #0x13c]\n"
    "movs r2, #0\n"
    "movs r3, #0x80\n"
    "lsls r3, r3, #1\n"
    "bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "add r0, sp, #0x108\n"
    "strh r5, [r0]\n"
    "strh r5, [r0, #2]\n"
    "strh r5, [r0, #4]\n"
    "strh r5, [r0, #6]\n"
    "strh r5, [r0, #8]\n"
    "str r5, [r0, #0xc]\n"
    "mov r4, sb\n"
    "strb r4, [r0, #0x10]\n"
    "strb r4, [r0, #0x11]\n"
    "str r5, [r0, #0x14]\n"
    "strb r4, [r0, #0x18]\n"
    "add r0, sp, #0x124\n"
    "strb r4, [r0]\n"
    "add r0, sp, #0xf4\n"
    "ldr r1, [r0]\n"
    "ldr r3, [r1]\n"
    "ldrh r2, [r0, #0xc]\n"
    "add r0, sp, #0xf8\n"
    "lsls r2, r2, #2\n"
    "ldr r0, [r0]\n"
    "adds r0, r0, r2\n"
    "ldrh r2, [r0]\n"
    "add r0, sp, #0xa0\n"
    "ldr r3, [r3, #0x10]\n"
    "bl _call_via_r3\n"
    "adds r0, r6, #0\n"
    "adds r1, r6, #0\n"
    "movs r2, #0x20\n"
    "bl memcpy\n"
    "add r1, sp, #0x80\n"
    "adds r0, r6, #0\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldm r0!, {r2, r3, r4}\n"
    "stm r1!, {r2, r3, r4}\n"
    "ldm r0!, {r2, r3}\n"
    "stm r1!, {r2, r3}\n"
    "ldr r0, [sp, #0x88]\n"
    "str r0, [sp, #0x10]\n"
    "ldr r0, [sp, #0x90]\n"
    "str r0, [sp, #0x14]\n"
    "adds r1, r7, #0\n"
    "adds r1, #0x20\n"
    "ldr r0, [r7, #0x20]\n"
    "ldr r4, [sp, #0x13c]\n"
    "mov ip, r4\n"
    "cmp r0, #0x27\n"
    "bhi .Lspecial_merchant_2_020a\n"
    "lsls r0, r0, #4\n"
    "adds r0, #4\n"
    "adds r0, r1, r0\n"
    "cmp r0, #0\n"
    "beq .Lspecial_merchant_2_0204\n"
    "add r1, sp, #8\n"
    "ldm r1!, {r2, r3, r4}\n"
    "stm r0!, {r2, r3, r4}\n"
    "ldr r1, [r1]\n"
    "str r1, [r0]\n"
    ".Lspecial_merchant_2_0204:\n"
    "ldr r0, [r7, #0x20]\n"
    "adds r0, #1\n"
    "str r0, [r7, #0x20]\n"
    ".Lspecial_merchant_2_020a:\n"
    "ldr r0, .Lspecial_merchant_2_029c\n"
    "mov r1, ip\n"
    "str r0, [r1]\n"
    ".Lspecial_merchant_2_0210:\n"
    "ldr r0, [r7, #0x1c]\n"
    "ldr r1, [r0, #0x18]\n"
    "ldr r2, [sp, #0x134]\n"
    "lsls r4, r2, #6\n"
    "adds r1, r1, r4\n"
    "adds r1, #0x32\n"
    "add r0, sp, #0x12c\n"
    "ldr r0, [r0, #4]\n"
    "movs r3, #0x20\n"
    "str r3, [sp]\n"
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
    "str r5, [sp]\n"
    "movs r4, #0x20\n"
    "str r4, [sp, #4]\n"
    "movs r1, #0x20\n"
    "movs r2, #2\n"
    "movs r3, #2\n"
    "bl Fill2DGfxTilemapRect\n"
    "ldr r0, [sp, #0x134]\n"
    "adds r0, #2\n"
    "str r0, [sp, #0x134]\n"
    "movs r1, #4\n"
    "add r8, r1\n"
    "movs r2, #1\n"
    "add sl, r2\n"
    "ldr r3, [sp, #0x138]\n"
    "ldr r0, [r3]\n"
    "cmp sl, r0\n"
    "bhs .Lspecial_merchant_2_025c\n"
    "b .Lspecial_merchant_2_00c4\n"
    ".Lspecial_merchant_2_025c:\n"
    "movs r0, #0\n"
    "strh r0, [r7, #0xc]\n"
    "movs r4, #0xc9\n"
    "lsls r4, r4, #3\n"
    "adds r1, r7, r4\n"
    "movs r0, #0x28\n"
    "str r0, [r1]\n"
    "ldr r0, [r7, #0x1c]\n"
    "movs r2, #0xc\n"
    "ldrsh r1, [r7, r2]\n"
    "bl ResetScrollPosition\n"
    "ldr r0, [r7, #0x1c]\n"
    "ldr r1, [sp, #0x134]\n"
    "adds r1, #8\n"
    "lsls r1, r1, #0x13\n"
    "asrs r1, r1, #0x10\n"
    "bl SetScrollBottomLimit\n"
    "ldr r0, .Lspecial_merchant_2_029c\n"
    "str r0, [sp, #0x18]\n"
    "add sp, #0x140\n"
    "pop {r3, r4, r5}\n"
    "mov r8, r3\n"
    "mov sb, r4\n"
    "mov sl, r5\n"
    "pop {r4, r5, r6, r7}\n"
    "pop {r0}\n"
    "bx r0\n"
    ".align 2, 0\n"
    ".Lspecial_merchant_2_0298: .word gSpecialMerchantRecordPlayerArchive\n"
    ".Lspecial_merchant_2_029c: .word __vt_23IndexedResourceProvider\n"
    "\n"
);

#include "shop_ui.hh"
void SpecialMerchantShopSceneCore::UpdateDescription(u32 selection)
{
    if (selection != SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL)
    {
        Article article(gSpecialMerchantShopCatalog[selection].item_id);
        SetShopDescriptionText(this, article.GetDesc());
    }
    else
    {
        SetShopDescriptionText(this, gText_SpecialMerchantShop_RecordPlayerDescription);
    }
}

#include "game_state.hh"
#include "hardware_blend_owner.hh"
#include "font_decimal.hh"

void SpecialMerchantShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    for (u32 album = 0; album < SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL; ++album) {
        if (save->npcs.van.IsAlbumAvailable(album))
            catalog.PushBack(album);
    }
    if (save->farm.farm_house.GetRecordPlayer() == nullptr)
        catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 1);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 2);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 3);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 4);
    DrawCatalog();
    UpdateDescription(catalog[selected_row]);
    GetHardwareDisplayState(&state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    blend.Begin(0x889, 1, 1);
    GetHardwareCommandList(&state)->Append(blend.object);
    u32 exiting = 0;
    SpecialMerchantShopCatalogEntry entry;
    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!blend.IsQueued()) {
            if (exiting)
                return;
            switch (phase) {
            case SPECIAL_MERCHANT_BROWSE:
                if (previous_selected_row != selected_row)
                    UpdateDescription(catalog[selected_row]);
                if (confirm_ready) {
                    u32 selection = catalog[selected_row];
                    entry = gSpecialMerchantShopCatalog[selection];
                    u32 const balance = save->money_account.GetBalance();
                    bool const insufficient = (entry.price > balance);
                    if (insufficient) {
                        SetShopMessageText(this, gText_SpecialMerchantShop_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_VAN_AFRAID);
                        phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                    } else {
                        switch (selection) {
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL:
                            phase = SPECIAL_MERCHANT_BUY_ONE;
                            break;
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 1:
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 2:
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 3:
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 4: {
                            u32 held_space = 0;
                            u32 shelf_space = 0;
                            u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();
                            if (save->farm.farm_house.GetShelf() != nullptr)
                                shelf_space = save->farm.farm_house.GetShelf()->GetAvailableSpaceFor(entry.item_id);
                            if (IsHeldItemEmpty(&save->farmer.held_item))
                                held_space = 1;
                            u32 available = bag_space + held_space + shelf_space;
                            if (available == 0) {
                                SetShopMessageText(this, gText_SpecialMerchantShop_InventoryFull);
                                dialog.ShowPortrait(TALK_PORTRAIT_VAN_AFRAID);
                                phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                            } else {
                                u32 bag_amount = save->farmer.rucksack.GetAmountOfArticles(entry.item_id);
                                u32 held_amount = 0;
                                u32 shelf_amount = 0;
                                if (save->farm.farm_house.GetShelf() != nullptr)
                                    shelf_amount = save->farm.farm_house.GetShelf()->GetAmountOf(entry.item_id);
                                if (!IsHeldItemEmpty(&save->farmer.held_item)
                                    && save->farmer.held_item.GetKind() == HeldItem::KIND_ARTICLE
                                    && save->farmer.held_item.GetArticle().GetId() == entry.item_id)
                                    held_amount = 1;
                                char amount[16];
#if defined(REGION_JP)
                                FormatFullWidthDecimal(bag_amount + held_amount + shelf_amount, amount, 7);
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
                                FormatSignedDecimal(bag_amount + held_amount + shelf_amount, amount, 7);
#endif
                                Article article(entry.item_id);
                                // Keep one NUL operand live from the clear through the first append.
                                u8 const terminator = (reinterpret_cast<unsigned long>(&description) % 4u) / 4u;
                                description[0] = terminator;
                                char const * name = article.GetName();
                                FixedStr<99> & text = description;
                                // The byte-sized quotient is zero. It keeps the length and copy operands separate in agbcp.
                                char const * name_for_length = name + (static_cast<u8>(reinterpret_cast<unsigned long>(name)) / 256u);
                                u32 const used = strlen(text);
                                char * destination = &text[used];
                                u32 remaining = FixedStr<99>::MAX_LENGTH - used;
                                if (remaining != 0) {
                                    u32 length = min_inl<u32>(strlen(name_for_length), remaining);
                                    memcpy(destination, name, length);
                                    destination[length] = terminator;
                                }
                                text += gText_SpecialMerchantShop_BlankLinePair;
                                text += gShopCommonOwnedQuantityLabelTextRef;
                                text += amount;
                                text += gShopCommonQuantitySuffixTextRef;
                                SetShopDescriptionText(this, description);
                                quantity_selector.Configure(entry.price, available, 5);
                                phase = SPECIAL_MERCHANT_CHOOSE_QUANTITY;
                            }
                            break;
                        }
                        default: {
                            u32 held_space = 0;
                            u32 shelf_space = 0;
                            u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();
                            if (save->farm.farm_house.GetShelf() != nullptr)
                                shelf_space = save->farm.farm_house.GetShelf()->GetAvailableSpaceFor(entry.item_id);
                            if (IsHeldItemEmpty(&save->farmer.held_item))
                                held_space = 1;
                            if (bag_space + held_space + shelf_space == 0) {
                                SetShopMessageText(this, gText_SpecialMerchantShop_InventoryFull);
                                dialog.ShowPortrait(TALK_PORTRAIT_VAN_AFRAID);
                                phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                            } else {
                                phase = SPECIAL_MERCHANT_BUY_ONE;
                            }
                            break;
                        }
                        }
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    // Both original farewell paths use the same text.
                    if (has_purchased)
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseComplete);
                    else
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseComplete);
                    dialog.ShowPortrait(TALK_PORTRAIT_VAN_NORMAL);
                    phase = SPECIAL_MERCHANT_LEAVE;
                }
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                break;
            case SPECIAL_MERCHANT_BUY_ONE: {
                ShopScreenList<u32, 40> & choices = catalog;
                entry = gSpecialMerchantShopCatalog[choices[selected_row]];
                save->money_account.Subtract(entry.price);
                DrawShopMoney(this);
                if (entry.item_id == SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL) {
                    save->farm.farm_house.AddRecordPlayer();
                    SetShopMessageText(this, gText_SpecialMerchantShop_RecordPlayerDelivery);
                    choices.Erase(&choices[selected_row]);
                    DrawCatalog();
                    selected_row = 0;
                    previous_selected_row = -1;
                } else if (IsHeldItemEmpty(&save->farmer.held_item)) {
                    SetHeldArticle(&save->farmer.held_item, Article(entry.item_id));
                    SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseCompleteShort);
                } else if (save->farmer.rucksack.GetEmptyItemSlotCount() != 0) {
                    if (save->farmer.rucksack.AddAmountOfArticle(entry.item_id, 1) == 0)
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseCompleteShort);
                } else if (save->farm.farm_house.GetShelf() != nullptr) {
                    save->farm.farm_house.GetShelf()->AddAmountOf(entry.item_id, 1);
                    SetShopMessageText(this, gText_SpecialMerchantShop_ArticleDelivery);
                }
                dialog.ShowPortrait(TALK_PORTRAIT_VAN_HAPPY);
                phase = SPECIAL_MERCHANT_WAIT_FOR_RECEIPT;
                break;
            }
            case SPECIAL_MERCHANT_WAIT_FOR_RECEIPT:
                if (dialog_state == 3) {
                    SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseMorePrompt);
                    phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                }
                break;
            case SPECIAL_MERCHANT_WAIT_FOR_DIALOG:
                if (dialog_state == 3) {
                    HideUiWindowPortrait(&dialog);
                    phase = SPECIAL_MERCHANT_BROWSE;
                    previous_selected_row = -1;
                }
                break;
            case SPECIAL_MERCHANT_CHOOSE_QUANTITY:
                if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                    u32 quantity = quantity_selector.GetQuantity();
                    quantity_selector.Hide();
                    entry = gSpecialMerchantShopCatalog[catalog[selected_row]];
                    MoneyAccount * const account = &save->money_account;
                    SubtractMoneyFromAccount(account, entry.price * quantity);
                    DrawShopMoney(this);
                    if (IsHeldItemEmpty(&save->farmer.held_item)) {
                        --quantity;
                        SetHeldArticle(&save->farmer.held_item, Article(entry.item_id));
                    }
                    if (quantity != 0
                        && (quantity = save->farmer.rucksack.AddAmountOfArticle(entry.item_id, quantity)) != 0) {
                        save->farm.farm_house.GetShelf()->AddAmountOf(entry.item_id, quantity);
                        SetShopMessageText(this, gText_SpecialMerchantShop_ArticleDelivery);
                    } else
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseCompleteShort);
                    dialog.ShowPortrait(TALK_PORTRAIT_VAN_HAPPY);
                    phase = SPECIAL_MERCHANT_WAIT_FOR_RECEIPT;
                    has_purchased = true;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    quantity_selector.Hide();
                    phase = SPECIAL_MERCHANT_BROWSE;
                    previous_selected_row = -1;
                } else if (quantity_selector.IsActive())
                    quantity_selector.Update();
                break;
            case SPECIAL_MERCHANT_LEAVE:
                if (dialog_state == 3 && !blend.IsQueued()) {
                    exiting = 1;
                    blend.End(0x889, 1, 1);
                    GetHardwareCommandList(&state)->Append(blend.object);
                }
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

SpecialMerchantShopScene::SpecialMerchantShopScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new SpecialMerchantShopSceneCore(image)), continuation(next)
{
}

inline SpecialMerchantShopSceneCoreOwner::~SpecialMerchantShopSceneCoreOwner() { delete value; }

SpecialMerchantShopScene::~SpecialMerchantShopScene()
{
}

SceneTransitionOwner SpecialMerchantShopScene::Run()
{
    core.value->Run();
    return continuation;
}

SpecialMerchantShopCatalogEntry const gSpecialMerchantShopCatalog[] = {
    { ITEM_ARTICLE_ALBUM_1                   , 500  },
    { ITEM_ARTICLE_ALBUM_2                   , 600  },
    { ITEM_ARTICLE_ALBUM_3                   , 700  },
    { ITEM_ARTICLE_ALBUM_4                   , 800  },
    { ITEM_ARTICLE_ALBUM_5                   , 900  },
    { ITEM_ARTICLE_ALBUM_6                   , 1000 },
    { ITEM_ARTICLE_ALBUM_7                   , 1100 },
    { ITEM_ARTICLE_ALBUM_8                   , 1200 },
    { ITEM_ARTICLE_ALBUM_9                   , 1300 },
    { ITEM_ARTICLE_ALBUM_10                  , 1400 },
    { SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL, 2000 },
    { ITEM_ARTICLE_COPPER                    , 150  },
    { ITEM_ARTICLE_SILVER                    , 200  },
    { ITEM_ARTICLE_GOLD                      , 250  },
    { ITEM_ARTICLE_MYSTRILE                  , 400  },
};

#include FOMT_TEXT_INCLUDE(scene_special_merchant_shop.cc)
