#include "shop_ui.hh"

void SetShopMessageText(ShopScreenCore * core, char const * text)
{
    UiStateOwner & ui = core->dialog;

    SetUiStateLowFlags(ui, 4);
    SetUiStateLowFlags(ui, 8);
    SetUiStateLowFlags(ui, 1);
    SetUiStateLowFlags(ui, 2);
    SetUiStateLowFlags(ui, 0x10);
    SetUiStateLowFlags(ui, 0x20);

    SetUiWindowText(reinterpret_cast<void * const *>(&ui), text);
}

#include "ui_state.hh"
void SetShopDescriptionText(ShopScreenCore * core, char const * text)
{
    UiStateOwner & ui = core->dialog;
    ClearUiStateLowFlags(ui, 4);
    ClearUiStateLowFlags(ui, 8);
    ClearUiStateLowFlags(ui, 1);
    ClearUiStateLowFlags(ui, 2);
    ClearUiStateLowFlags(ui, 0x10);
    ClearUiStateLowFlags(ui, 0x20);
    SetUiWindowTextAtSpeedWithVariables(reinterpret_cast<void * const *>(&ui),
        reinterpret_cast<u32>(text), 0, 0);
}

u8 func_080CAC3C(ShopScreenCore const * core)
{
    return core->unk_6A3;
}

u8 func_080CAC48(ShopScreenCore const * core)
{
    return core->unk_6A1;
}

void SetVCountCompareRegister(void * receiver, u16 line)
{
    REG_DISPSTAT = REG_DISPSTAT & 0xFF;
    REG_DISPSTAT = REG_DISPSTAT | (line << 8);
}
