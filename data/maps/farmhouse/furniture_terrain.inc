FieldRenderTileAttributes const gFarmhouseLargeBedTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0343_NPCEvent_Spouse_BedtimeDialogue } },
};

u8 const gFarmhouseLargeBedTerrainGrid[][6] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseClockTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { false, false, 0x0000, EventScript_0354_LocationInteraction_FarmhouseStockingGiftCollection } },
    { { true, false, 0x0000, EventScript_0347_SystemMenu_CalendarDateAndTimeDisplay } },
};

u8 const gFarmhouseClockTerrainGrid[][3] ALIGN(4) = {
    { 1, 2, 2 },
    { 1, 2, 2 },
    { 1, 2, 2 },
    { 1, 2, 2 },
    { 0, 2, 2 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseKitchenTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0349_SystemMenu_Kitchen } },
};

u8 const gFarmhouseKitchenTerrainGrid[][10] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
    { 1, 2, 2, 2, 2, 2, 2, 2, 2, 1 },
    { 0, 2, 2, 2, 2, 2, 2, 2, 2, 0 },
    { 0, 2, 2, 2, 2, 2, 2, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 2, 2, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
