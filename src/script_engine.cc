#include "script_engine.hh"
#include "config.h"

ScriptEngine::ScriptEngine(GameStateSaveImage * image)
{
    save = image;
    scene = nullptr;
    event_context = 0;
}

ScriptEngine::ScriptEngine(GameStateSaveImage * image, GameScene * current_scene)
{
    save = image;
    scene = current_scene;
    event_context = 0;
}

void ScriptEngine::LoadById(int id, int context_value)
{
    Load(gMaryScriptTable[id]);
    event_context = context_value;
}

void ScriptEngine::SetScene(GameScene * current_scene)
{
    scene = current_scene;
}

void ScriptEngine::ClearScene()
{
    scene = nullptr;
}

void ScriptEngine::Push(i32 value)
{
    stack.Push(value);
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
    "\n"
    "    thumb_func_start OnCall__12ScriptEnginei\n"
    "OnCall__12ScriptEnginei:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x40\n"
    "    adds r5, r0, #0\n"
    "    @ Native callable IDs 0x000 through 0x146.\n"
    "    movs r0, #0xa3\n"
    "    lsls r0, r0, #1\n"
    "    cmp r1, r0\n"
    "    bls .LscriptCall_001A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_001A:\n"
    "    lsls r0, r1, #2\n"
    "    ldr r1, .LscriptCall_0024 @ =.LnativeScriptCallHandlers\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_0024: .word .LnativeScriptCallHandlers\n"
    ".LnativeScriptCallHandlers: @ jump table\n"
    "    .word .LscriptCall_0544 @ 0x000 NULL\n"
    "    .word .LscriptCall_054C @ 0x001 NULL\n"
    "    .word .LscriptCall_0564 @ 0x002 SetEntityPosition\n"
    "    .word .LscriptCall_05D6 @ 0x003 GetEntityX\n"
    "    .word .LscriptCall_0610 @ 0x004 GetEntityY\n"
    "    .word .LscriptCall_064A @ 0x005 SetEntityFacing\n"
    "    .word .LscriptCall_072E @ 0x006 GetEntityFacing\n"
    "    .word .LscriptCall_06E8 @ 0x007 SetEntitySpritePriority\n"
    "    .word .LscriptCall_0768 @ 0x008 MoveEntityXTo\n"
    "    .word .LscriptCall_07C2 @ 0x009 MoveEntityXToRaw\n"
    "    .word .LscriptCall_081A @ 0x00A MoveEntityYTo\n"
    "    .word .LscriptCall_0874 @ 0x00B MoveEntityYToRaw\n"
    "    .word .LscriptCall_08CC @ 0x00C WaitForEntityMovement\n"
    "    .word .LscriptCall_08FA @ 0x00D SetEntityAnim\n"
    "    .word .LscriptCall_0940 @ 0x00E NoOp014\n"
    "    .word .LscriptCall_096E @ 0x00F HideEntity\n"
    "    .word .LscriptCall_0A22 @ 0x010 SetEntityAuxRenderProfile\n"
    "    .word .LscriptCall_099C @ 0x011 StartEntityEffect\n"
    "    .word .LscriptCall_09F4 @ 0x012 StopEntityEffect\n"
    "    .word .LscriptCall_18E8 @ 0x013 GetOppositeFacing\n"
    "    .word .LscriptCall_1984 @ 0x014 GetEntityLocation\n"
    "    .word .LscriptCall_0690 @ 0x015 OffsetEntityPosition\n"
    "    .word .LscriptCall_0A68 @ 0x016 ChangeMap\n"
    "    .word .LscriptCall_0AD0 @ 0x017 PanCameraTo\n"
    "    .word .LscriptCall_0B28 @ 0x018 WaitForCameraMovement\n"
    "    .word .LscriptCall_0B40 @ 0x019 PlayBGM\n"
    "    .word .LscriptCall_0BA4 @ 0x01A StopBGM\n"
    "    .word .LscriptCall_0BBC @ 0x01B PlaySong\n"
    "    .word .LscriptCall_0C02 @ 0x01C StopAllSongs\n"
    "    .word .LscriptCall_5BA8 @ 0x01D FadeOutBGM\n"
    "    .word .LscriptCall_0C1A @ 0x01E ResetTalkUi\n"
    "    .word .LscriptCall_0C32 @ 0x01F TalkOpen\n"
    "    .word .LscriptCall_0C4A @ 0x020 TalkClose\n"
    "    .word .LscriptCall_0D00 @ 0x021 TalkMessage\n"
    "    .word .LscriptCall_0C62 @ 0x022 TalkMessageSlow\n"
    "    .word .LscriptCall_0CB0 @ 0x023 TalkAppendMessage\n"
    "    .word .LscriptCall_0DE4 @ 0x024 TalkPromptChoice2\n"
    "    .word .LscriptCall_0EA0 @ 0x025 TalkPromptChoice3\n"
    "    .word .LscriptCall_0F8C @ 0x026 TalkPromptChoice4\n"
    "    .word .LscriptCall_10A4 @ 0x027 TalkChoice2\n"
    "    .word .LscriptCall_1134 @ 0x028 TalkChoice3\n"
    "    .word .LscriptCall_11F0 @ 0x029 TalkChoice4\n"
    "    .word .LscriptCall_12DC @ 0x02A TalkChoice5\n"
    "    .word .LscriptCall_13F8 @ 0x02B TalkChoice6\n"
    "    .word .LscriptCall_0D50 @ 0x02C SetTalkNameplateCharacter\n"
    "    .word .LscriptCall_0D7E @ 0x02D SetTalkNameplateText\n"
    "    .word .LscriptCall_0DCC @ 0x02E ClearTalkNameplate\n"
    "    .word .LscriptCall_1540 @ 0x02F SetTalkPortrait\n"
    "    .word .LscriptCall_156E @ 0x030 ClearTalkPortrait\n"
    "    .word .LscriptCall_1586 @ 0x031 ShowTalkHeartIndicator\n"
    "    .word .LscriptCall_15B4 @ 0x032 HideTalkHeartIndicator\n"
    "    .word .LscriptCall_15CC @ 0x033 FadeOutScreen\n"
    "    .word .LscriptCall_161A @ 0x034 FadeInScreen\n"
    "    .word .LscriptCall_1668 @ 0x035 FadeInScreenWithoutSceneHook\n"
    "    .word .LscriptCall_16B6 @ 0x036 WaitFrames\n"
    "    .word .LscriptCall_16E0 @ 0x037 CallScript\n"
    "    .word .LscriptCall_1710 @ 0x038 SetTextVariableNumber\n"
    "    .word .LscriptCall_1756 @ 0x039 SetTextVariableNumberFieldWidth\n"
    "    .word .LscriptCall_17AE @ 0x03A SetTextVariableString\n"
    "    .word .LscriptCall_1814 @ 0x03B RandomU15\n"
    "    .word .LscriptCall_1830 @ 0x03C RandomIntInclusive\n"
    "    .word .LscriptCall_1888 @ 0x03D VarGet\n"
    "    .word .LscriptCall_18B0 @ 0x03E VarSet\n"
    "    .word .LscriptCall_19BE @ 0x03F IsPlayerHoldingNothing\n"
    "    .word .LscriptCall_1A56 @ 0x040 GetPlayerHeldItemKind\n"
    "    .word .LscriptCall_1AA8 @ 0x041 IsPlayerHeldItemWrapped\n"
    "    .word .LscriptCall_1AFA @ 0x042 GetPlayerHeldFoodId\n"
    "    .word .LscriptCall_1B60 @ 0x043 GetPlayerHeldArticleId\n"
    "    .word .LscriptCall_1BC8 @ 0x044 GetPlayerHeldChickenId\n"
    "    .word .LscriptCall_1C24 @ 0x045 UsePlayerHeldItem\n"
    "    .word .LscriptCall_1C38 @ 0x046 ClearPlayerHeldItem\n"
    "    .word .LscriptCall_1C50 @ 0x047 SetPlayerHeldFood\n"
    "    .word .LscriptCall_1CA4 @ 0x048 SetPlayerHeldArticle\n"
    "    .word .LscriptCall_1CE4 @ 0x049 SetPlayerHeldWrappedFood\n"
    "    .word .LscriptCall_1D36 @ 0x04A SetPlayerHeldWrappedArticle\n"
    "    .word .LscriptCall_19DC @ 0x04B CanDiscardPlayerHeldArticle\n"
    "    .word .LscriptCall_1D76 @ 0x04C TryShipPlayerHeldItem\n"
    "    .word .LscriptCall_1DB4 @ 0x04D ThrowPlayerHeldItem\n"
    "    .word .LscriptCall_1DC6 @ 0x04E GetPlayerHeldToolId\n"
    "    .word .LscriptCall_1E18 @ 0x04F GetPlayerHeldToolStackCount\n"
    "    .word .LscriptCall_1E60 @ 0x050 SetPlayerHeldTool\n"
    "    .word .LscriptCall_1F84 @ 0x051 ClearPlayerHeldTool\n"
    "    .word .LscriptCall_1FA8 @ 0x052 FindFoodInRucksack\n"
    "    .word .LscriptCall_1FE0 @ 0x053 FindArticleInRucksack\n"
    "    .word .LscriptCall_2018 @ 0x054 ClearRucksackItemSlot\n"
    "    .word .LscriptCall_2054 @ 0x055 GetFirstFreeRucksackToolSlot\n"
    "    .word .LscriptCall_206C @ 0x056 GetFirstFreeRucksackItemSlot\n"
    "    .word .LscriptCall_2090 @ 0x057 AddArticleToRucksack\n"
    "    .word .LscriptCall_20D8 @ 0x058 AddFoodToRucksack\n"
    "    .word .LscriptCall_2120 @ 0x059 AddToolToRucksack\n"
    "    .word .LscriptCall_5B7A @ 0x05A ShowPlayerHoldingTool\n"
    "    .word .LscriptCall_49B0 @ 0x05B ChangePlayerStaminaAndFatigue\n"
    "    .word .LscriptCall_4702 @ 0x05C IsPlayerHoldingTool\n"
    "    .word .LscriptCall_47F2 @ 0x05D PlayerOwnsTool\n"
    "    .word .LscriptCall_481C @ 0x05E PlayerOwnsFood\n"
    "    .word .LscriptCall_4846 @ 0x05F PlayerOwnsArticle\n"
    "    .word .LscriptCall_5912 @ 0x060 RemoveAllOwnedArticles\n"
    "    .word .LscriptCall_51B8 @ 0x061 ObtainPowerBerry\n"
    "    .word .LscriptCall_51D0 @ 0x062 ObtainMysticBerry\n"
    "    .word .LscriptCall_51E8 @ 0x063 IsPlayerRidingHorse\n"
    "    .word .LscriptCall_56C4 @ 0x064 EnterHotSpringBathingState\n"
    "    .word .LscriptCall_56D8 @ 0x065 ExitHotSpringBathingState\n"
    "    .word .LscriptCall_56EC @ 0x066 PreservePlayerLocationForNextDay\n"
    "    .word .LscriptCall_5700 @ 0x067 ClearPreservedPlayerLocation\n"
    "    .word .LscriptCall_5714 @ 0x068 GetPreservedPlayerMapId\n"
    "    .word .LscriptCall_5734 @ 0x069 EatRandomMeal\n"
    "    .word .LscriptCall_574C @ 0x06A PreparePlayerForScriptedAnimation\n"
    "    .word .LscriptCall_5760 @ 0x06B RestorePlayerAfterScriptedAnimation\n"
    "    .word .LscriptCall_520C @ 0x06C GetPresentedItemKind\n"
    "    .word .LscriptCall_522E @ 0x06D GetPresentedItemId\n"
    "    .word .LscriptCall_5250 @ 0x06E IsPresentedItemGiftWrapped\n"
    "    .word .LscriptCall_4774 @ 0x06F CanReceiveTool\n"
    "    .word .LscriptCall_479E @ 0x070 CanReceiveFood\n"
    "    .word .LscriptCall_47C8 @ 0x071 CanReceiveArticle\n"
    "    .word .LscriptCall_492A @ 0x072 GivePlayerBasket\n"
    "    .word .LscriptCall_4958 @ 0x073 PlayerHasBasket\n"
    "    .word .LscriptCall_4980 @ 0x074 UpgradeRucksack\n"
    "    .word .LscriptCall_4998 @ 0x075 GetRucksackUpgradeLevel\n"
    "    .word .LscriptCall_58E2 @ 0x076 SetPlayerActorUpdateSuspended\n"
    "    .word .LscriptCall_2168 @ 0x077 HasLocalLinkMilestone\n"
    "    .word .LscriptCall_21B0 @ 0x078 HasReceivedLinkMilestone\n"
    "    .word .LscriptCall_21F8 @ 0x079 SetLocalLinkMilestone\n"
    "    .word .LscriptCall_223C @ 0x07A ClearLocalLinkMilestone\n"
    "    .word .LscriptCall_2280 @ 0x07B IsCharacterBirthdayToday\n"
    "    .word .LscriptCall_22F0 @ 0x07C GetNpcFriendship\n"
    "    .word .LscriptCall_2334 @ 0x07D AddNpcFriendship\n"
    "    .word .LscriptCall_2388 @ 0x07E SetNpcFriendship\n"
    "    .word .LscriptCall_23DC @ 0x07F GetDaysSinceLastSpokenToNpc\n"
    "    .word .LscriptCall_2420 @ 0x080 MarkNpcSpokenTo\n"
    "    .word .LscriptCall_245C @ 0x081 WasNpcSpokenToToday\n"
    "    .word .LscriptCall_24A4 @ 0x082 WasNpcSpokenToJustNow\n"
    "    .word .LscriptCall_24EC @ 0x083 HasMetNpc\n"
    "    .word .LscriptCall_2534 @ 0x084 MarkNpcGifted\n"
    "    .word .LscriptCall_2570 @ 0x085 WasNpcGiftedToday\n"
    "    .word .LscriptCall_25B8 @ 0x086 GetCharacterLove\n"
    "    .word .LscriptCall_25FC @ 0x087 AddCharacterLove\n"
    "    .word .LscriptCall_2650 @ 0x088 SetCharacterLove\n"
    "    .word .LscriptCall_26A4 @ 0x089 SetEntityEventScript\n"
    "    .word .LscriptCall_26EA @ 0x08A ClearEntityEventScript\n"
    "    .word .LscriptCall_2718 @ 0x08B OpenSupermarketShop\n"
    "    .word .LscriptCall_2730 @ 0x08C PurchaseSupermarketItem\n"
    "    .word .LscriptCall_278E @ 0x08D OpenWonShop\n"
    "    .word .LscriptCall_27A6 @ 0x08E OpenCarpenterShop\n"
    "    .word .LscriptCall_27BE @ 0x08F OpenBlacksmithShop\n"
    "    .word .LscriptCall_27D6 @ 0x090 OpenClinicShop\n"
    "    .word .LscriptCall_27EE @ 0x091 OpenBeachCafeShop\n"
    "    .word .LscriptCall_2806 @ 0x092 OpenYodelRanchShop\n"
    "    .word .LscriptCall_281E @ 0x093 OpenWineryShop\n"
    "    .word .LscriptCall_2836 @ 0x094 OpenInnShop\n"
    "    .word .LscriptCall_284E @ 0x095 OpenPoultryFarmShop\n"
    "    .word .LscriptCall_275E @ 0x096 OpenSpecialMerchantShop\n"
    "    .word .LscriptCall_2776 @ 0x097 OpenGiftWrappingMenu\n"
    "    .word .LscriptCall_2866 @ 0x098 ShowReferencePage\n"
    "    .word .LscriptCall_2894 @ 0x099 OpenBookList\n"
    "    .word .LscriptCall_28AC @ 0x09A OpenLetterList\n"
    "    .word .LscriptCall_28C4 @ 0x09B OpenCalendar\n"
    "    .word .LscriptCall_28DC @ 0x09C OpenToolChest (Mary: OpenShelf)\n"
    "    .word .LscriptCall_28F4 @ 0x09D OpenRefrigerator (Mary: OpenToolChest)\n"
    "    .word .LscriptCall_290C @ 0x09E OpenShelf (Mary: OpenRefrigerator)\n"
    "    .word .LscriptCall_2924 @ 0x09F OpenClock\n"
    "    .word .LscriptCall_2C14 @ 0x0A0 OpenCookingMenu\n"
    "    .word .LscriptCall_2C2C @ 0x0A1 OpenRecipeList\n"
    "    .word .LscriptCall_2C44 @ 0x0A2 RunGameCubeLink\n"
    "    .word .LscriptCall_3C56 @ 0x0A3 OpenNameEntry\n"
    "    .word .LscriptCall_2C5C @ 0x0A4 StartFarmInheritanceFlashback\n"
    "    .word .LscriptCall_2C74 @ 0x0A5 OpenNameEntryKeyboard\n"
    "    .word .LscriptCall_2C8C @ 0x0A6 OpenTownMap\n"
    "    .word .LscriptCall_2CC0 @ 0x0A7 SelectFestivalAnimal\n"
    "    .word .LscriptCall_2CEE @ 0x0A8 RunStaffCredits\n"
    "    .word .LscriptCall_2D06 @ 0x0A9 OpenFarmingTutorial\n"
    "    .word .LscriptCall_293C @ 0x0AA PrepareClockMenuTransition\n"
    "    .word .LscriptCall_2954 @ 0x0AB RestoreAfterClockMenu\n"
    "    .word .LscriptCall_296C @ 0x0AC PrepareCookingMenuTransition\n"
    "    .word .LscriptCall_2984 @ 0x0AD RestoreAfterCookingMenu\n"
    "    .word .LscriptCall_299C @ 0x0AE PrepareRecipeMenuTransition\n"
    "    .word .LscriptCall_29B4 @ 0x0AF RestoreAfterRecipeMenu\n"
    "    .word .LscriptCall_2B5A @ 0x0B0 RecordPlayerHasAlbum\n"
    "    .word .LscriptCall_2B82 @ 0x0B1 SwapRecordPlayerAlbum\n"
    "    .word .LscriptCall_2BF2 @ 0x0B2 RemoveRecordPlayerAlbum\n"
    "    .word .LscriptCall_3D6C @ 0x0B3 LightFireplaceAtLocation\n"
    "    .word .LscriptCall_3D9A @ 0x0B4 IsFireplaceLitAtLocation\n"
    "    .word .LscriptCall_3E3C @ 0x0B5 SetVaseArticleId\n"
    "    .word .LscriptCall_3E6A @ 0x0B6 GetVaseArticleId\n"
    "    .word .LscriptCall_29CC @ 0x0B7 IsChickenFeedTroughFilled\n"
    "    .word .LscriptCall_2A02 @ 0x0B8 FillChickenFeedTrough\n"
    "    .word .LscriptCall_3EBC @ 0x0B9 BeginEggIncubation\n"
    "    .word .LscriptCall_3EEA @ 0x0BA IsIncubatorOccupied\n"
    "    .word .LscriptCall_5272 @ 0x0BB GetIncubatorCapacity\n"
    "    .word .LscriptCall_5294 @ 0x0BC IsEggReadyToHatch\n"
    "    .word .LscriptCall_52C8 @ 0x0BD AttemptEggHatch\n"
    "    .word .LscriptCall_2A46 @ 0x0BE IsBarnFeedTroughFilled\n"
    "    .word .LscriptCall_2A9C @ 0x0BF FillBarnFeedTrough\n"
    "    .word .LscriptCall_2AFC @ 0x0C0 StartShipmentBoxDepositAnimation\n"
    "    .word .LscriptCall_5322 @ 0x0C1 GetPregnancyStallCapacity\n"
    "    .word .LscriptCall_5344 @ 0x0C2 IsBarnAnimalReadyToGiveBirth\n"
    "    .word .LscriptCall_5378 @ 0x0C3 AttemptBarnAnimalBirth\n"
    "    .word .LscriptCall_5560 @ 0x0C4 BuildMountainCottage\n"
    "    .word .LscriptCall_556E @ 0x0C5 BuildSeasideCottage\n"
    "    .word .LscriptCall_3C9C @ 0x0C6 HasGoldenLumberOnFarm\n"
    "    .word .LscriptCall_557C @ 0x0C7 OpenDoor\n"
    "    .word .LscriptCall_55A6 @ 0x0C8 CloseDoor\n"
    "    .word .LscriptCall_2BC2 @ 0x0C9 RedrawRucksackShelfAfterPurchase\n"
    "    .word .LscriptCall_2BDA @ 0x0CA RedrawBlueFeatherShelfAfterPurchase\n"
    "    .word .LscriptCall_2D34 @ 0x0CB GetHarvestSpriteCurrentTask\n"
    "    .word .LscriptCall_2D78 @ 0x0CC GetHarvestSpriteWorkDaysLeft\n"
    "    .word .LscriptCall_2DBC @ 0x0CD GetHarvestSpriteTaskExperience\n"
    "    .word .LscriptCall_2E14 @ 0x0CE HasHarvestSpritePlayedMinigameToday\n"
    "    .word .LscriptCall_2E5C @ 0x0CF HasHarvestSpriteMinigameExperience\n"
    "    .word .LscriptCall_2EC4 @ 0x0D0 StartHarvestSpriteTask\n"
    "    .word .LscriptCall_2F2C @ 0x0D1 ScheduleHarvestSpriteTaskToEndAfterToday\n"
    "    .word .LscriptCall_2F68 @ 0x0D2 IsHarvestSpriteDailyWorkComplete\n"
    "    .word .LscriptCall_2FA2 @ 0x0D3 RunHarvestSpriteAnimalCareMinigame\n"
    "    .word .LscriptCall_2FFE @ 0x0D4 RunHarvestSpriteHarvestingMinigame\n"
    "    .word .LscriptCall_2FD0 @ 0x0D5 RunHarvestSpriteWateringMinigame\n"
    "    .word .LscriptCall_302C @ 0x0D6 RunChickenFestivalContest\n"
    "    .word .LscriptCall_3044 @ 0x0D7 RunHorseRace\n"
    "    .word .LscriptCall_3072 @ 0x0D8 PrepareHorseRaceEntries\n"
    "    .word .LscriptCall_30CC @ 0x0D9 OpenHorseRaceMedalExchange\n"
    "    .word .LscriptCall_30E4 @ 0x0DA RunFrisbeeGame\n"
    "    .word .LscriptCall_3118 @ 0x0DB RunFrisbeeTournamentRound\n"
    "    .word .LscriptCall_3130 @ 0x0DC PrepareAnimalFestivalOpponents\n"
    "    .word .LscriptCall_3158 @ 0x0DD GetTVShoppingSelection\n"
    "    .word .LscriptCall_317C @ 0x0DE GetPendingTVShoppingItem\n"
    "    .word .LscriptCall_31A0 @ 0x0DF IsTVShoppingDeliveryReady\n"
    "    .word .LscriptCall_31C8 @ 0x0E0 SetTVShoppingSelection\n"
    "    .word .LscriptCall_31F8 @ 0x0E1 ConfirmTVShoppingOrder\n"
    "    .word .LscriptCall_3210 @ 0x0E2 CompleteTVShoppingDelivery\n"
    "    .word .LscriptCall_33BC @ 0x0E3 IsVacationVillaBuilt\n"
    "    .word .LscriptCall_33E0 @ 0x0E4 AreAllRequiredVillagersAtMaxFriendship\n"
    "    .word .LscriptCall_3408 @ 0x0E5 HasShippedOneOfEachCrop\n"
    "    .word .LscriptCall_343E @ 0x0E6 AreAllFarmAnimalsAtMaxAffection\n"
    "    .word .LscriptCall_345C @ 0x0E7 HasShippedOneOfEachMineral\n"
    "    .word .LscriptCall_3472 @ 0x0E8 HasCaughtEveryFishSpecies\n"
    "    .word .LscriptCall_3496 @ 0x0E9 GetTotalFishCaught\n"
    "    .word .LscriptCall_34B8 @ 0x0EA HasObtainedMythicTool\n"
    "    .word .LscriptCall_3428 @ 0x0EB HasShippedOneOfEachProduct\n"
    "    .word .LscriptCall_34D6 @ 0x0EC GetMoney\n"
    "    .word .LscriptCall_34F8 @ 0x0ED AddMoney\n"
    "    .word .LscriptCall_3528 @ 0x0EE SubtractMoney\n"
    "    .word .LscriptCall_3D3C @ 0x0EF EnableScriptedNpcControl\n"
    "    .word .LscriptCall_3D54 @ 0x0F0 DisableScriptedNpcControl\n"
    "    .word .LscriptCall_3F20 @ 0x0F1 GetBlacksmithOrderId\n"
    "    .word .LscriptCall_3F44 @ 0x0F2 IsBlacksmithOrderReady\n"
    "    .word .LscriptCall_3F6C @ 0x0F3 CollectBlacksmithOrder\n"
    "    .word .LscriptCall_44E0 @ 0x0F4 SetGameTime\n"
    "    .word .LscriptCall_4554 @ 0x0F5 IsLetterWaiting\n"
    "    .word .LscriptCall_458A @ 0x0F6 HasReceivedLetter\n"
    "    .word .LscriptCall_45C0 @ 0x0F7 DeliverLetter\n"
    "    .word .LscriptCall_45EC @ 0x0F8 MarkLetterRead\n"
    "    .word .LscriptCall_4618 @ 0x0F9 GetWaitingLetterCount\n"
    "    .word .LscriptCall_462E @ 0x0FA GetSavedLetterCount\n"
    "    .word .LscriptCall_5514 @ 0x0FB ShowTelevisionMessage\n"
    "    .word .LscriptCall_2B14 @ 0x0FC SetTelevisionProgram\n"
    "    .word .LscriptCall_2B42 @ 0x0FD EndTelevisionProgram\n"
    "    .word .LscriptCall_49F6 @ 0x0FE RefreshAllNpcSchedules\n"
    "    .word .LscriptCall_4A0E @ 0x0FF DoesAnimalExist\n"
    "    .word .LscriptCall_4A5A @ 0x100 CreateFarmHorse\n"
    "    .word .LscriptCall_4AE4 @ 0x101 RemoveFarmHorse\n"
    "    .word .LscriptCall_4B2A @ 0x102 GetAnimalName\n"
    "    .word .LscriptCall_4B96 @ 0x103 GetInteractingAnimalIndex\n"
    "    .word .LscriptCall_4BB0 @ 0x104 HasAnimalBeenTalkedTo\n"
    "    .word .LscriptCall_4BFA @ 0x105 SetAnimalTalkedTo\n"
    "    .word .LscriptCall_4C86 @ 0x106 AddAnimalAffection\n"
    "    .word .LscriptCall_4CDE @ 0x107 IsAnimalUnhappy\n"
    "    .word .LscriptCall_4D28 @ 0x108 IsAnimalSick\n"
    "    .word .LscriptCall_4D72 @ 0x109 IsAnimalPregnant\n"
    "    .word .LscriptCall_4DBC @ 0x10A GetAnimalHealthyPregnancyDays\n"
    "    .word .LscriptCall_4C3E @ 0x10B GetAnimalAge\n"
    "    .word .LscriptCall_4E04 @ 0x10C GetAnimalAffection\n"
    "    .word .LscriptCall_4E4C @ 0x10D GetAnimalGrowthStage\n"
    "    .word .LscriptCall_4F3A @ 0x10E IsSheepSheared\n"
    "    .word .LscriptCall_5036 @ 0x10F CountAnimalsByLifeState\n"
    "    .word .LscriptCall_5158 @ 0x110 ShowLivestockNeglectDeathSummary\n"
    "    .word .LscriptCall_5170 @ 0x111 RemoveLivestockDeadFromNeglect\n"
    "    .word .LscriptCall_5188 @ 0x112 ShowNaturalLivestockDeathSummary\n"
    "    .word .LscriptCall_51A0 @ 0x113 RemoveNaturallyDeadLivestock\n"
    "    .word .LscriptCall_53D2 @ 0x114 IsCowAtBarnSlot\n"
    "    .word .LscriptCall_48D0 @ 0x115 GetCowCount\n"
    "    .word .LscriptCall_48E6 @ 0x116 GetSheepCount\n"
    "    .word .LscriptCall_4908 @ 0x117 GetChickenCount\n"
    "    .word .LscriptCall_4F74 @ 0x118 SetContestAnimal\n"
    "    .word .LscriptCall_4FBA @ 0x119 ClearContestAnimal\n"
    "    .word .LscriptCall_4FE8 @ 0x11A GetContestAnimalIndex\n"
    "    .word .LscriptCall_547C @ 0x11B SetTextVariableToCaughtFishName\n"
    "    .word .LscriptCall_54B4 @ 0x11C GetCaughtFishSize\n"
    "    .word .LscriptCall_54D4 @ 0x11D IsCaughtFishMaximumSize\n"
    "    .word .LscriptCall_54F4 @ 0x11E IsCaughtFishKing\n"
    "    .word .LscriptCall_3558 @ 0x11F SelectMoonViewingPartner\n"
    "    .word .LscriptCall_387E @ 0x120 GetCookingFestivalDishRating\n"
    "    .word .LscriptCall_3B7C @ 0x121 SelectThomasStockingGift\n"
    "    .word .LscriptCall_3BA8 @ 0x122 GetRandomSpouseGiftArticleId\n"
    "    .word .LscriptCall_3BDE @ 0x123 UnlockNextVanAlbum\n"
    "    .word .LscriptCall_3C04 @ 0x124 AreAllVanAlbumsAvailable\n"
    "    .word .LscriptCall_3CB2 @ 0x125 SetPlayerNicknameForSpouse\n"
    "    .word .LscriptCall_4650 @ 0x126 PlacePlayerAtFarmhouseBed\n"
    "    .word .LscriptCall_46A0 @ 0x127 FlashScreenColor\n"
    "    .word .LscriptCall_475C @ 0x128 RebuildMapEntitiesForNewDay\n"
    "    .word .LscriptCall_5AF0 @ 0x129 CureAllSickLivestock\n"
    "    .word .LscriptCall_5A4E @ 0x12A AddAffectionToAllFarmAnimals\n"
    "    .word .LscriptCall_4870 @ 0x12B EnableShootingStarShippingBonus\n"
    "    .word .LscriptCall_4888 @ 0x12C GetAmountShipped\n"
    "    .word .LscriptCall_544C @ 0x12D CreatePlayerChildEntity\n"
    "    .word .LscriptCall_5B04 @ 0x12E RelocateEntityToMap\n"
    "    .word .LscriptCall_566C @ 0x12F CreateNewYearSunriseEffect\n"
    "    .word .LscriptCall_5680 @ 0x130 PlayNewYearSunriseEffect\n"
    "    .word .LscriptCall_5698 @ 0x131 DestroyNewYearSunriseEffect\n"
    "    .word .LscriptCall_56AC @ 0x132 PlayStarSparkleEffect\n"
    "    .word .LscriptCall_5BBA @ 0x133 GetKnownRecipeCount\n"
    "    .word .LscriptCall_4716 @ 0x134 GenerateMineFloorLayout\n"
    "    .word .LscriptCall_5464 @ 0x135 DescendMineFloor\n"
    "    .word .LscriptCall_55D0 @ 0x136 IsToolCursed\n"
    "    .word .LscriptCall_5604 @ 0x137 AdvanceCursedToolLiftProgress\n"
    "    .word .LscriptCall_5638 @ 0x138 AttemptChurchCursedToolRemoval\n"
    "    .word .LscriptCall_5778 @ 0x139 CreateEventIcon\n"
    "    .word .LscriptCall_5806 @ 0x13A RemoveEventIcon\n"
    "    .word .LscriptCall_585E @ 0x13B GetFoodIconId\n"
    "    .word .LscriptCall_589E @ 0x13C GetArticleIconId\n"
    "    .word .LscriptCall_5830 @ 0x13D GetToolIconId\n"
    "    .word .LscriptCall_5C96 @ 0x13E NoOpTutorialFieldTile\n"
    "    .word .LscriptCall_5C96 @ 0x13F NoOpTutorialFieldObject\n"
    "    .word .LscriptCall_5C96 @ 0x140 NoOpTutorialEggDefinition\n"
    "    .word .LscriptCall_5C96 @ 0x141 NoOpTutorialEggSelection\n"
    "    .word .LscriptCall_5BEC @ 0x142 BeginHoldingActorGraphic\n"
    "    .word .LscriptCall_5C96 @ 0x143 NoOpAnimalEventEntityInitialization\n"
    "    .word .LscriptCall_5C42 @ 0x144 SetTextVariableToProductName\n"
    "    .word .LscriptCall_5C1E @ 0x145 GetEventContextValue\n"
    "    .word .LscriptCall_1EB8 @ 0x146 CycleBackwardToNonCursedTool\n"
    ".LnativeScriptCallHandlersEnd:\n"
    ".LscriptCall_0544:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    b .LscriptCall_0552\n"
    ".LscriptCall_054C:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r5, r2\n"
    ".LscriptCall_0552:\n"
    "    ldr r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_055C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_055C:\n"
    "    subs r0, #1\n"
    "    str r0, [r1]\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0564:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r5, r3\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0582\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0582:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0594\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0594:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_05A6\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_05A6:\n"
    "    ldr r4, [r2]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_05B8\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_05B8:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_05C8\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_05C8:\n"
    "    mov r6, r8\n"
    "    str r6, [sp]\n"
    "    adds r2, r7, #0\n"
    "    bl SetEntityPosition__9GameSceneUiiiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_05D6:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_05F2\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_05F2:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_0602\n"
    "    bl .LscriptCall_501E\n"
    ".LscriptCall_0602:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityX__9GameSceneUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_0610:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_062C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_062C:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_063C\n"
    "    bl .LscriptCall_501E\n"
    ".LscriptCall_063C:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityY__9GameSceneUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_064A:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0666\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0666:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_0678\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0678:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0688\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0688:\n"
    "    bl SetEntityFacing__9GameSceneUiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0690:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r6, r5, r4\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_06AC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_06AC:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_06BE\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_06BE:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_06D0\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_06D0:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_06E0\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_06E0:\n"
    "    bl OffsetEntityPosition__9GameSceneUiii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_06E8:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0704\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0704:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_0716\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0716:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0726\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0726:\n"
    "    bl SetEntitySpritePriority__9GameSceneUiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_072E:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_074A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_074A:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_075A\n"
    "    bl .LscriptCall_501E\n"
    ".LscriptCall_075A:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityFacing__9GameSceneUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_0768:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0784\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0784:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0796\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0796:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_07A8\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_07A8:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_07B8\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_07B8:\n"
    "    lsls r3, r3, #0x10\n"
    "    bl MoveEntityXTo__9GameSceneUiUii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_07C2:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_07DE\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_07DE:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_07F0\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_07F0:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_0802\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0802:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0812\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0812:\n"
    "    bl MoveEntityXTo__9GameSceneUiUii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_081A:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0836\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0836:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0848\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0848:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_085A\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_085A:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_086A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_086A:\n"
    "    lsls r3, r3, #0x10\n"
    "    bl MoveEntityYTo__9GameSceneUiUii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0874:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0890\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0890:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_08A2\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_08A2:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_08B4\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_08B4:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_08C4\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_08C4:\n"
    "    bl MoveEntityYTo__9GameSceneUiUii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_08CC:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_08E2\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_08E2:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_08F2\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_08F2:\n"
    "    bl WaitForEntityMovement__9GameSceneUi\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_08FA:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0916\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0916:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_0928\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0928:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0938\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0938:\n"
    "    bl SetEntityAnim__9GameSceneUiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0940:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_0956\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_0956:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0966\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0966:\n"
    "    bl NoOp014__9GameScenei\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_096E:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_0984\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_0984:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0994\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0994:\n"
    "    bl HideEntity__9GameSceneUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_099C:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_09B8\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_09B8:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_09CA\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_09CA:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_09DC\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_09DC:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_09EC\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_09EC:\n"
    "    bl StartEntityEffect__9GameSceneUiUiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_09F4:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_0A0A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_0A0A:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0A1A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0A1A:\n"
    "    bl StopEntityEffect__9GameSceneUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0A22:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0A3E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0A3E:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_0A50\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0A50:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0A60\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0A60:\n"
    "    bl SetEntityAuxRenderProfile__9GameSceneUiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0A68:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0A84\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0A84:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0A96\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0A96:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_0AA8\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0AA8:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_0AB8\n"
    "    bl ChangeMap__9GameSceneUiii\n"
    ".LscriptCall_0AB8:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_0ACC @ =0x000034D8\n"
    "    adds r0, r0, r1\n"
    "    bl ClearAll__13MapPatchFlags\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_0ACC: .word 0x000034D8\n"
    ".LscriptCall_0AD0:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0AEC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0AEC:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0AFE\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0AFE:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_0B10\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_0B10:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0B20\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0B20:\n"
    "    bl PanCameraTo__9GameSceneiiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0B28:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0B38\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0B38:\n"
    "    bl WaitForCameraMovement__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0B40:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0B5C\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_0B5C:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_0B6E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_0B6E:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .LscriptCall_0B7E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0B7E:\n"
    "    add r0, sp, #0xc\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #1\n"
    "    strh r1, [r0]\n"
    "    strh r1, [r0, #2]\n"
    "    strh r3, [r0, #4]\n"
    "    strb r2, [r0, #6]\n"
    "    strb r2, [r0, #7]\n"
    "    strb r2, [r0, #8]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    add r3, sp, #0xc\n"
    "    bl PlayBGM__9GameSceneiUiRC20GameSceneBgmSettings\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0BA4:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0BB4\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0BB4:\n"
    "    bl StopBGM__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0BBC:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0BD8\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0BD8:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_0BEA\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_0BEA:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0BFA\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0BFA:\n"
    "    bl PlaySong__9GameSceneiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0C02:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0C12\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0C12:\n"
    "    bl StopAllSongs__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0C1A:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0C2A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0C2A:\n"
    "    bl TalkResetUi__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0C32:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0C42\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0C42:\n"
    "    bl TalkOpen__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0C4A:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0C5A\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0C5A:\n"
    "    bl TalkClose__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0C62:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0C78\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0C78:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0C88\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0C88:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LscriptCall_0C9E\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_0CA0\n"
    ".LscriptCall_0C9E:\n"
    "    ldr r1, .LscriptCall_0CAC @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0CA0:\n"
    "    adds r0, r2, #0\n"
    "    movs r2, #0x40\n"
    "    bl TalkMessage__9GameScenePCcUi\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_0CAC: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0CB0:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0CC6\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0CC6:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0CD6\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0CD6:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LscriptCall_0CEC\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_0CEE\n"
    ".LscriptCall_0CEC:\n"
    "    ldr r1, .LscriptCall_0CFC @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0CEE:\n"
    "    adds r0, r2, #0\n"
    "    movs r2, #0\n"
    "    bl TalkMessage__9GameScenePCcUi\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_0CFC: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0D00:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r5, r3\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0D16\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0D16:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0D26\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0D26:\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LscriptCall_0D3C\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_0D3E\n"
    ".LscriptCall_0D3C:\n"
    "    ldr r1, .LscriptCall_0D4C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0D3E:\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r4, #0\n"
    "    bl TalkMessage__9GameScenePCcUi\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_0D4C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0D50:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_0D66\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_0D66:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0D76\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0D76:\n"
    "    bl TalkSetNameplateCharacter__9GameSceneUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0D7E:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r5, r3\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0D94\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0D94:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0DA4\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0DA4:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LscriptCall_0DBA\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_0DBC\n"
    ".LscriptCall_0DBA:\n"
    "    ldr r1, .LscriptCall_0DC8 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0DBC:\n"
    "    adds r0, r2, #0\n"
    "    bl TalkSetNameplateText__9GameScenePCc\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_0DC8: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0DCC:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0DDC\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0DDC:\n"
    "    bl TalkClearNameplate__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_0DE4:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0E02\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0E02:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0E14\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0E14:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0E26\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0E26:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0E36\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0E36:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_0E4A\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LscriptCall_0E4C\n"
    ".LscriptCall_0E4A:\n"
    "    ldr r6, .LscriptCall_0E60 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0E4C:\n"
    "    cmp r7, r4\n"
    "    bhi .LscriptCall_0E64\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r7, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_0E66\n"
    "    .align 2, 0\n"
    ".LscriptCall_0E60: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0E64:\n"
    "    ldr r2, .LscriptCall_0E7C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0E66:\n"
    "    cmp r8, r4\n"
    "    bhi .LscriptCall_0E80\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_0E82\n"
    "    .align 2, 0\n"
    ".LscriptCall_0E7C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0E80:\n"
    "    ldr r3, .LscriptCall_0E9C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0E82:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    str r1, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    adds r1, r6, #0\n"
    "    bl TalkPromptChoices__9GameScenePCcN41\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_0E9C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0EA0:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0EBE\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0EBE:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0ED2\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0ED2:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0EE4\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0EE4:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0EF6\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0EF6:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_0F06\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_0F06:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_0F1A\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LscriptCall_0F1C\n"
    ".LscriptCall_0F1A:\n"
    "    ldr r7, .LscriptCall_0F30 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F1C:\n"
    "    cmp r6, r4\n"
    "    bhi .LscriptCall_0F34\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_0F36\n"
    "    .align 2, 0\n"
    ".LscriptCall_0F30: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F34:\n"
    "    ldr r2, .LscriptCall_0F4C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F36:\n"
    "    cmp r8, r4\n"
    "    bhi .LscriptCall_0F50\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_0F52\n"
    "    .align 2, 0\n"
    ".LscriptCall_0F4C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F50:\n"
    "    ldr r3, .LscriptCall_0F68 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F52:\n"
    "    cmp sb, r4\n"
    "    bhi .LscriptCall_0F6C\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sb\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_0F6E\n"
    "    .align 2, 0\n"
    ".LscriptCall_0F68: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F6C:\n"
    "    ldr r1, .LscriptCall_0F88 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F6E:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    str r1, [sp]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #4]\n"
    "    adds r1, r7, #0\n"
    "    bl TalkPromptChoices__9GameScenePCcN41\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_0F88: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_0F8C:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0FAA\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0FAA:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0FBE\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0FBE:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0FD2\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0FD2:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0FE4\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0FE4:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_0FF6\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_0FF6:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1006\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_1006:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_101A\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LscriptCall_101C\n"
    ".LscriptCall_101A:\n"
    "    ldr r7, .LscriptCall_1030 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_101C:\n"
    "    cmp r6, r4\n"
    "    bhi .LscriptCall_1034\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_1036\n"
    "    .align 2, 0\n"
    ".LscriptCall_1030: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1034:\n"
    "    ldr r2, .LscriptCall_104C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1036:\n"
    "    cmp r8, r4\n"
    "    bhi .LscriptCall_1050\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_1052\n"
    "    .align 2, 0\n"
    ".LscriptCall_104C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1050:\n"
    "    ldr r3, .LscriptCall_1068 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1052:\n"
    "    cmp sb, r4\n"
    "    bhi .LscriptCall_106C\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sb\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LscriptCall_106E\n"
    "    .align 2, 0\n"
    ".LscriptCall_1068: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_106C:\n"
    "    ldr r6, .LscriptCall_1084 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_106E:\n"
    "    cmp sl, r4\n"
    "    bhi .LscriptCall_1088\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sl\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_108A\n"
    "    .align 2, 0\n"
    ".LscriptCall_1084: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1088:\n"
    "    ldr r1, .LscriptCall_10A0 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_108A:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    str r6, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    adds r1, r7, #0\n"
    "    bl TalkPromptChoices__9GameScenePCcN41\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_10A0: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_10A4:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_10C0\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_10C0:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_10D2\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_10D2:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_10E2\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_10E2:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_10F6\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_10F8\n"
    ".LscriptCall_10F6:\n"
    "    ldr r3, .LscriptCall_110C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_10F8:\n"
    "    cmp r6, r4\n"
    "    bhi .LscriptCall_1110\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_1112\n"
    "    .align 2, 0\n"
    ".LscriptCall_110C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1110:\n"
    "    ldr r2, .LscriptCall_1130 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1112:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    str r1, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r3, #0\n"
    "    movs r3, #0\n"
    "    bl TalkChoices__9GameScenePCcN51\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_1130: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1134:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1152\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1152:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1164\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1164:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1176\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1176:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1186\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_1186:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_119A\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LscriptCall_119C\n"
    ".LscriptCall_119A:\n"
    "    ldr r6, .LscriptCall_11B0 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_119C:\n"
    "    cmp r7, r4\n"
    "    bhi .LscriptCall_11B4\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r7, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_11B6\n"
    "    .align 2, 0\n"
    ".LscriptCall_11B0: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_11B4:\n"
    "    ldr r2, .LscriptCall_11CC @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_11B6:\n"
    "    cmp r8, r4\n"
    "    bhi .LscriptCall_11D0\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_11D2\n"
    "    .align 2, 0\n"
    ".LscriptCall_11CC: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_11D0:\n"
    "    ldr r3, .LscriptCall_11EC @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_11D2:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    str r1, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r6, #0\n"
    "    bl TalkChoices__9GameScenePCcN51\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_11EC: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_11F0:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_120E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_120E:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1222\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1222:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1234\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1234:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1246\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1246:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1256\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_1256:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_126A\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LscriptCall_126C\n"
    ".LscriptCall_126A:\n"
    "    ldr r7, .LscriptCall_1280 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_126C:\n"
    "    cmp r6, r4\n"
    "    bhi .LscriptCall_1284\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_1286\n"
    "    .align 2, 0\n"
    ".LscriptCall_1280: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1284:\n"
    "    ldr r2, .LscriptCall_129C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1286:\n"
    "    cmp r8, r4\n"
    "    bhi .LscriptCall_12A0\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_12A2\n"
    "    .align 2, 0\n"
    ".LscriptCall_129C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_12A0:\n"
    "    ldr r3, .LscriptCall_12B8 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_12A2:\n"
    "    cmp sb, r4\n"
    "    bhi .LscriptCall_12BC\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sb\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_12BE\n"
    "    .align 2, 0\n"
    ".LscriptCall_12B8: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_12BC:\n"
    "    ldr r1, .LscriptCall_12D8 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_12BE:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    str r1, [sp]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r7, #0\n"
    "    bl TalkChoices__9GameScenePCcN51\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_12D8: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_12DC:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_12FA\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_12FA:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_130E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_130E:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1322\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1322:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1334\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1334:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1346\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1346:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1356\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_1356:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_136A\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LscriptCall_136C\n"
    ".LscriptCall_136A:\n"
    "    ldr r7, .LscriptCall_1380 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_136C:\n"
    "    cmp r6, r4\n"
    "    bhi .LscriptCall_1384\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_1386\n"
    "    .align 2, 0\n"
    ".LscriptCall_1380: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1384:\n"
    "    ldr r2, .LscriptCall_139C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1386:\n"
    "    cmp r8, r4\n"
    "    bhi .LscriptCall_13A0\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_13A2\n"
    "    .align 2, 0\n"
    ".LscriptCall_139C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_13A0:\n"
    "    ldr r3, .LscriptCall_13B8 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_13A2:\n"
    "    cmp sb, r4\n"
    "    bhi .LscriptCall_13BC\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sb\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LscriptCall_13BE\n"
    "    .align 2, 0\n"
    ".LscriptCall_13B8: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_13BC:\n"
    "    ldr r6, .LscriptCall_13D4 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_13BE:\n"
    "    cmp sl, r4\n"
    "    bhi .LscriptCall_13D8\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sl\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_13DA\n"
    "    .align 2, 0\n"
    ".LscriptCall_13D4: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_13D8:\n"
    "    ldr r1, .LscriptCall_13F4 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_13DA:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    str r6, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r7, #0\n"
    "    bl TalkChoices__9GameScenePCcN51\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_13F4: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_13F8:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov ip, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1416\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1416:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_142A\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_142A:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_143E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_143E:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1450\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1450:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1462\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1462:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1474\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_1474:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1484\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_1484:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LscriptCall_149A\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    mov r8, r1\n"
    "    b .LscriptCall_149E\n"
    ".LscriptCall_149A:\n"
    "    ldr r2, .LscriptCall_14B0 @ =gText_ScriptEngineUi_Error\n"
    "    mov r8, r2\n"
    ".LscriptCall_149E:\n"
    "    cmp r6, r4\n"
    "    bhi .LscriptCall_14B4\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_14B6\n"
    "    .align 2, 0\n"
    ".LscriptCall_14B0: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_14B4:\n"
    "    ldr r2, .LscriptCall_14C8 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_14B6:\n"
    "    cmp r7, r4\n"
    "    bhi .LscriptCall_14CC\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r7, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LscriptCall_14CE\n"
    "    .align 2, 0\n"
    ".LscriptCall_14C8: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_14CC:\n"
    "    ldr r3, .LscriptCall_14E4 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_14CE:\n"
    "    cmp sb, r4\n"
    "    bhi .LscriptCall_14E8\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sb\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LscriptCall_14EA\n"
    "    .align 2, 0\n"
    ".LscriptCall_14E4: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_14E8:\n"
    "    ldr r7, .LscriptCall_1500 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_14EA:\n"
    "    cmp sl, r4\n"
    "    bhi .LscriptCall_1504\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sl\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LscriptCall_1506\n"
    "    .align 2, 0\n"
    ".LscriptCall_1500: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1504:\n"
    "    ldr r6, .LscriptCall_151C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1506:\n"
    "    cmp ip, r4\n"
    "    bhi .LscriptCall_1520\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, ip\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_1522\n"
    "    .align 2, 0\n"
    ".LscriptCall_151C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1520:\n"
    "    ldr r1, .LscriptCall_153C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1522:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    str r7, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    mov r1, r8\n"
    "    bl TalkChoices__9GameScenePCcN51\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_153C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1540:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1556\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_1556:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1566\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1566:\n"
    "    bl TalkSetPortrait__9GameSceneUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_156E:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_157E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_157E:\n"
    "    bl TalkClearPortrait__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1586:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_159C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_159C:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_15AC\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_15AC:\n"
    "    bl TalkShowHeartIndicator__9GameSceneUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_15B4:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_15C4\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_15C4:\n"
    "    bl TalkHideHeartIndicator__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_15CC:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_15E8\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_15E8:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_15FA\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_15FA:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_1608\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1608:\n"
    "    mov r3, sp\n"
    "    movs r0, #1\n"
    "    strb r0, [r3]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r3, #1\n"
    "    bl FadeScreen__9GameSceneUiibT3\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_161A:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1636\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_1636:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_1648\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_1648:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_1656\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1656:\n"
    "    mov r3, sp\n"
    "    movs r0, #1\n"
    "    strb r0, [r3]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r3, #0\n"
    "    bl FadeScreen__9GameSceneUiibT3\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1668:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1684\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_1684:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_1696\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_1696:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_16A4\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_16A4:\n"
    "    mov r3, sp\n"
    "    movs r0, #0\n"
    "    strb r0, [r3]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r3, #0\n"
    "    bl FadeScreen__9GameSceneUiibT3\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_16B6:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_16CC\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_16CC:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_16DA\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_16DA:\n"
    "    bl WaitFrames__9GameScenei\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_16E0:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_16F6\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_16F6:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1706\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1706:\n"
    "    movs r2, #0\n"
    "    bl CallScript__9GameSceneii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1710:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_172C\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_172C:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_173E\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_173E:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_174E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_174E:\n"
    "    bl TextVariableSetNumber__9GameSceneUii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1756:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1772\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_1772:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1784\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_1784:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_1796\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_1796:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_17A6\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_17A6:\n"
    "    bl TextVariableSetNumberFieldWidth__9GameSceneUiiUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_17AE:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_17CA\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_17CA:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_17DC\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_17DC:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_17EC\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_17EC:\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r6, r0\n"
    "    bhi .LscriptCall_1802\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LscriptCall_1804\n"
    ".LscriptCall_1802:\n"
    "    ldr r2, .LscriptCall_1810 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1804:\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r4, #0\n"
    "    bl TextVariableSetString__9GameSceneUiPCc\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_1810: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_1814:\n"
    "    bl rand\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LscriptCall_182C @ =0x00007FFF\n"
    "    ands r4, r0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_182C: .word 0x00007FFF\n"
    ".LscriptCall_1830:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_184C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_184C:\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r5, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_185E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_185E:\n"
    "    cmp r5, r7\n"
    "    bgt .LscriptCall_1874\n"
    "    bl rand\n"
    "    subs r1, r7, r5\n"
    "    adds r1, #1\n"
    "    bl __modsi3\n"
    "    adds r2, r0, r5\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_1874:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LscriptCall_187E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_187E:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    movs r1, #0\n"
    "    bl .LscriptCall_541A\n"
    ".LscriptCall_1888:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_18A4\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_18A4:\n"
    "    adds r0, r5, #0\n"
    "    bl VarGet__12ScriptEngineUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_18B0:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_18CC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_18CC:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_18DE\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_18DE:\n"
    "    adds r0, r5, #0\n"
    "    bl VarSet__12ScriptEngineUii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_18E8:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r4, [r1]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r3, [r0]\n"
    "    adds r6, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_1908\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_1908:\n"
    "    cmp r3, #1\n"
    "    beq .LscriptCall_1934\n"
    "    cmp r3, #1\n"
    "    bgt .LscriptCall_1916\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_1920\n"
    "    b .LscriptCall_1970\n"
    ".LscriptCall_1916:\n"
    "    cmp r3, #2\n"
    "    beq .LscriptCall_1948\n"
    "    cmp r3, #3\n"
    "    beq .LscriptCall_195C\n"
    "    b .LscriptCall_1970\n"
    ".LscriptCall_1920:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_192A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_192A:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    bl .LscriptCall_3E32\n"
    ".LscriptCall_1934:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_193E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_193E:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #0\n"
    "    bl .LscriptCall_3E32\n"
    ".LscriptCall_1948:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1952\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1952:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #3\n"
    "    bl .LscriptCall_3E32\n"
    ".LscriptCall_195C:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1966\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1966:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #2\n"
    "    bl .LscriptCall_3E32\n"
    ".LscriptCall_1970:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_197A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_197A:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    bl .LscriptCall_3E32\n"
    ".LscriptCall_1984:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_19A0\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_19A0:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_19B0\n"
    "    bl .LscriptCall_501E\n"
    ".LscriptCall_19B0:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityMap__9GameSceneUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_19BE:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_19D8 @ =0x00001C2C\n"
    "    adds r0, r0, r3\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    bl .LscriptCall_5BCC\n"
    "    .align 2, 0\n"
    ".LscriptCall_19D8: .word 0x00001C2C\n"
    ".LscriptCall_19DC:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_1A34 @ =0x00001C2C\n"
    "    adds r4, r0, r2\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1A38\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, #1\n"
    "    bne .LscriptCall_1A38\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x18\n"
    "    strb r1, [r0]\n"
    "    bl CanBeDiscarded__C7Article\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_1A38\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1A2A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1A2A:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LscriptCall_5BE2\n"
    "    .align 2, 0\n"
    ".LscriptCall_1A34: .word 0x00001C2C\n"
    ".LscriptCall_1A38:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1A4C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1A4C:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #0\n"
    "    bl .LscriptCall_5C3A\n"
    ".LscriptCall_1A56:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_1A84 @ =0x00001C2C\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1A88\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_1A84: .word 0x00001C2C\n"
    ".LscriptCall_1A88:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1A9C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1A9C:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LscriptCall_5C3A\n"
    ".LscriptCall_1AA8:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_1AD8 @ =0x00001C2C\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1ADC\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemWrapped\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_1AD8: .word 0x00001C2C\n"
    ".LscriptCall_1ADC:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1AF0\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1AF0:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #0\n"
    "    bl .LscriptCall_5C3A\n"
    ".LscriptCall_1AFA:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_1B3C @ =0x00001C2C\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1B40\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1B40\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r4, #0\n"
    "    bl GetHeldFood\n"
    "    add r0, sp, #0xc\n"
    "    bl GetId__C4Food\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_1B3C: .word 0x00001C2C\n"
    ".LscriptCall_1B40:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1B54\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1B54:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LscriptCall_5C3A\n"
    ".LscriptCall_1B60:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_1BA4 @ =0x00001C2C\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1BA8\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #1\n"
    "    bne .LscriptCall_1BA8\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x19\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C7Article\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_1BA4: .word 0x00001C2C\n"
    ".LscriptCall_1BA8:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1BBC\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1BBC:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LscriptCall_5C3A\n"
    ".LscriptCall_1BC8:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_1C00 @ =0x00001C2C\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1C04\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #3\n"
    "    bne .LscriptCall_1C04\n"
    "    adds r0, r4, #0\n"
    "    bl GetHeldChickenSlot\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_1C00: .word 0x00001C2C\n"
    ".LscriptCall_1C04:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1C18\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1C18:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LscriptCall_5C3A\n"
    ".LscriptCall_1C24:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1C32\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1C32:\n"
    "    bl UsePlayerHeldItem__9GameScene\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1C38:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1C48\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1C48:\n"
    "    bl ClearPlayerHeldItem__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1C50:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1C66\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_1C66:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    bne .LscriptCall_1C74\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1C74:\n"
    "    add r4, sp, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl __4FoodUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    adds r0, #0x11\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r0, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #0x12\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r1, r0\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG4Food\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #0\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1CA4:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1CBA\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_1CBA:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    beq .LscriptCall_1DAE\n"
    "    mov r4, sp\n"
    "    adds r4, #0x1a\n"
    "    adds r0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG7Article\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #0\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1CE4:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1CFA\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_1CFA:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    beq .LscriptCall_1DAE\n"
    "    add r4, sp, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl __4FoodUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    adds r0, #0x11\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r0, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #0x12\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r1, r0\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG4Food\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #1\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1D36:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1D4C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_1D4C:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    beq .LscriptCall_1DAE\n"
    "    mov r4, sp\n"
    "    adds r4, #0x1b\n"
    "    adds r0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG7Article\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #1\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1D76:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_1D8C\n"
    "    bl TryShipPlayerHeldItem__9GameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    ".LscriptCall_1D8C:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bhi .LscriptCall_1DA6\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r4, [r0]\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_1DA6:\n"
    "    cmp r4, #0\n"
    "    bne .LscriptCall_1DAE\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1DAE:\n"
    "    movs r0, #1\n"
    "    bl .LscriptCall_5C98\n"
    ".LscriptCall_1DB4:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_1DAE\n"
    "    bl ThrowPlayerHeldItem__9GameScene\n"
    "    b .LscriptCall_1DAE\n"
    ".LscriptCall_1DC6:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_1E14 @ =0x00001C34\n"
    "    adds r4, r0, r1\n"
    "    movs r6, #1\n"
    "    rsbs r6, r6, #0\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1DF4\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x1c\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    adds r6, r0, #0\n"
    ".LscriptCall_1DF4:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1E08\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1E08:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LscriptCall_5BE2\n"
    "    .align 2, 0\n"
    ".LscriptCall_1E14: .word 0x00001C34\n"
    ".LscriptCall_1E18:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_1E5C @ =0x00001C34\n"
    "    adds r4, r0, r6\n"
    "    movs r6, #1\n"
    "    rsbs r6, r6, #0\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_1E3C\n"
    "    adds r0, r4, #0\n"
    "    bl GetAmount__C9ToolStack\n"
    "    adds r6, r0, #0\n"
    ".LscriptCall_1E3C:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_1E50\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1E50:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LscriptCall_5BE2\n"
    "    .align 2, 0\n"
    ".LscriptCall_1E5C: .word 0x00001C34\n"
    ".LscriptCall_1E60:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r5, r1\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_1E7C\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_1E7C:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1E8E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_1E8E:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r5, [r0]\n"
    "    ldr r3, .LscriptCall_1EB4 @ =0x00001C34\n"
    "    adds r5, r5, r3\n"
    "    mov r4, sp\n"
    "    adds r4, #0x1d\n"
    "    adds r0, r4, #0\n"
    "    bl __4ToolUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    adds r2, r6, #0\n"
    "    bl __9ToolStackG4ToolUi\n"
    "    adds r0, r5, #0\n"
    "    b .LscriptCall_1F98\n"
    "    .align 2, 0\n"
    ".LscriptCall_1EB4: .word 0x00001C34\n"
    ".LscriptCall_1EB8:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_1EC8 @ =0x00001BD8\n"
    "    adds r7, r0, r6\n"
    "    movs r6, #0\n"
    "    b .LscriptCall_1F54\n"
    "    .align 2, 0\n"
    ".LscriptCall_1EC8: .word 0x00001BD8\n"
    ".LscriptCall_1ECC:\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x1e\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #5\n"
    "    beq .LscriptCall_1F52\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x1f\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0xd\n"
    "    beq .LscriptCall_1F52\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x20\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x15\n"
    "    beq .LscriptCall_1F52\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x21\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x1d\n"
    "    beq .LscriptCall_1F52\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x22\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x25\n"
    "    beq .LscriptCall_1F52\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x23\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x2d\n"
    "    beq .LscriptCall_1F52\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1F52:\n"
    "    adds r6, #1\n"
    ".LscriptCall_1F54:\n"
    "    cmp r6, #9\n"
    "    bls .LscriptCall_1F5C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_1F5C:\n"
    "    adds r0, r7, #0\n"
    "    bl CycleFarmerToolBackward\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_1F80 @ =0x00001C34\n"
    "    adds r4, r0, r2\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_1ECC\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_1F80: .word 0x00001C34\n"
    ".LscriptCall_1F84:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r4, [r0]\n"
    "    ldr r6, .LscriptCall_1FA4 @ =0x00001C34\n"
    "    adds r4, r4, r6\n"
    "    add r0, sp, #0xc\n"
    "    bl __9ToolStack\n"
    "    adds r0, r4, #0\n"
    ".LscriptCall_1F98:\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_1FA4: .word 0x00001C34\n"
    ".LscriptCall_1FA8:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1FC4\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_1FC4:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_1FDC @ =0x00001C38\n"
    "    adds r0, r0, r3\n"
    "    bl GetFirstSlotWithFood__C8RucksackUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_1FDC: .word 0x00001C38\n"
    ".LscriptCall_1FE0:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_1FFC\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_1FFC:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2014 @ =0x00001C38\n"
    "    adds r0, r0, r3\n"
    "    bl GetFirstSlotWithArticle__C8RucksackUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2014: .word 0x00001C38\n"
    ".LscriptCall_2018:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_202E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_202E:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_2050 @ =0x00001C38\n"
    "    adds r0, r0, r2\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    adds r4, r0, #0\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItem\n"
    "    ldr r0, [sp, #0xc]\n"
    "    str r0, [r4]\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_2050: .word 0x00001C38\n"
    ".LscriptCall_2054:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LscriptCall_2068 @ =0x00001C38\n"
    "    adds r0, r0, r4\n"
    "    bl GetFirstFreeToolSlot__C8Rucksack\n"
    "    bl .LscriptCall_5BCA\n"
    "    .align 2, 0\n"
    ".LscriptCall_2068: .word 0x00001C38\n"
    ".LscriptCall_206C:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_208C @ =0x00001C38\n"
    "    adds r0, r0, r2\n"
    "    bl GetFirstFreeItemSlot__C8Rucksack\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_208C: .word 0x00001C38\n"
    ".LscriptCall_2090:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_20AC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_20AC:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_20BE\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_20BE:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_20D4 @ =0x00001C38\n"
    "    adds r0, r0, r3\n"
    "    bl AddAmountOfArticle__8RucksackUiUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_20D4: .word 0x00001C38\n"
    ".LscriptCall_20D8:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_20F4\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_20F4:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_2106\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2106:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_211C @ =0x00001C38\n"
    "    adds r0, r0, r3\n"
    "    bl AddAmountOfFood__8RucksackUiUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_211C: .word 0x00001C38\n"
    ".LscriptCall_2120:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_213C\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_213C:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_214E\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_214E:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2164 @ =0x00001C38\n"
    "    adds r0, r0, r3\n"
    "    bl AddAmountOfTool__8RucksackUiUi\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2164: .word 0x00001C38\n"
    ".LscriptCall_2168:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2184\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2184:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LscriptCall_2194\n"
    "    adds r2, r3, #7\n"
    ".LscriptCall_2194:\n"
    "    asrs r2, r2, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r3, r1\n"
    "    ldr r3, .LscriptCall_21AC @ =0x000021DC\n"
    "    adds r0, r0, r3\n"
    "    adds r0, r0, r2\n"
    "    ldrb r2, [r0]\n"
    "    asrs r2, r1\n"
    "    movs r0, #1\n"
    "    ands r2, r0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_21AC: .word 0x000021DC\n"
    ".LscriptCall_21B0:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_21CC\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_21CC:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LscriptCall_21DC\n"
    "    adds r2, r3, #7\n"
    ".LscriptCall_21DC:\n"
    "    asrs r2, r2, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r3, r1\n"
    "    ldr r3, .LscriptCall_21F4 @ =0x000021D4\n"
    "    adds r0, r0, r3\n"
    "    adds r0, r0, r2\n"
    "    ldrb r2, [r0]\n"
    "    asrs r2, r1\n"
    "    movs r0, #1\n"
    "    ands r2, r0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_21F4: .word 0x000021D4\n"
    ".LscriptCall_21F8:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_220E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_220E:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LscriptCall_221E\n"
    "    adds r0, r3, #7\n"
    ".LscriptCall_221E:\n"
    "    asrs r0, r0, #3\n"
    "    lsls r1, r0, #3\n"
    "    subs r1, r3, r1\n"
    "    ldr r3, .LscriptCall_2238 @ =0x000021DC\n"
    "    adds r2, r2, r3\n"
    "    adds r2, r2, r0\n"
    "    movs r0, #1\n"
    "    lsls r0, r1\n"
    "    ldrb r1, [r2]\n"
    "    orrs r0, r1\n"
    "    strb r0, [r2]\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_2238: .word 0x000021DC\n"
    ".LscriptCall_223C:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_2252\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_2252:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r2, [r0]\n"
    "    adds r1, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LscriptCall_2262\n"
    "    adds r1, r3, #7\n"
    ".LscriptCall_2262:\n"
    "    asrs r1, r1, #3\n"
    "    lsls r0, r1, #3\n"
    "    subs r0, r3, r0\n"
    "    ldr r3, .LscriptCall_227C @ =0x000021DC\n"
    "    adds r2, r2, r3\n"
    "    adds r2, r2, r1\n"
    "    movs r1, #1\n"
    "    lsls r1, r0\n"
    "    ldrb r0, [r2]\n"
    "    bics r0, r1\n"
    "    strb r0, [r2]\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_227C: .word 0x000021DC\n"
    ".LscriptCall_2280:\n"
    "    movs r4, #0x24\n"
    "    adds r4, r4, r5\n"
    "    mov r8, r4\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r2, [r6]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    add r0, r8\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_229E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_229E:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldrb r5, [r0, #0x11]\n"
    "    ldr r2, .LscriptCall_22E8 @ =0x00001CD4\n"
    "    adds r4, r0, r2\n"
    "    ldr r3, .LscriptCall_22EC @ =0x00001BD8\n"
    "    adds r0, r0, r3\n"
    "    bl GetBirthday__C6Farmer\n"
    "    add r2, sp, #0x24\n"
    "    strb r0, [r2]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r7, #0\n"
    "    bl GetCharacterBirthday__C13NpcCollectionUiRC8GameDate\n"
    "    movs r3, #0\n"
    "    movs r1, #0x7f\n"
    "    adds r2, r1, #0\n"
    "    ands r2, r5\n"
    "    ands r1, r0\n"
    "    cmp r2, r1\n"
    "    bne .LscriptCall_22D0\n"
    "    movs r3, #1\n"
    ".LscriptCall_22D0:\n"
    "    adds r2, r3, #0\n"
    "    ldr r1, [r6]\n"
    "    cmp r1, #0x63\n"
    "    bls .LscriptCall_22DC\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_22DC:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r2, [r0]\n"
    "    bl .LscriptCall_5150\n"
    "    .align 2, 0\n"
    ".LscriptCall_22E8: .word 0x00001CD4\n"
    ".LscriptCall_22EC: .word 0x00001BD8\n"
    ".LscriptCall_22F0:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_230C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_230C:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2330 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2326\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2326:\n"
    "    bl GetFriendship__C3Npc\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2330: .word 0x00001CD4\n"
    ".LscriptCall_2334:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2350\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2350:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2362\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2362:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_2384 @ =0x00001CD4\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_237A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_237A:\n"
    "    adds r1, r4, #0\n"
    "    bl AddFriendship__3Npci\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_2384: .word 0x00001CD4\n"
    ".LscriptCall_2388:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_23A4\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_23A4:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_23B6\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_23B6:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_23D8 @ =0x00001CD4\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_23CE\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_23CE:\n"
    "    adds r1, r4, #0\n"
    "    bl SetFriendship__3Npci\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_23D8: .word 0x00001CD4\n"
    ".LscriptCall_23DC:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_23F8\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_23F8:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_241C @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2412\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2412:\n"
    "    bl GetDaysSinceLastSpoken__C3Npc\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_241C: .word 0x00001CD4\n"
    ".LscriptCall_2420:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2436\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2436:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_2458 @ =0x00001CD4\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_244E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_244E:\n"
    "    bl SetSpokenTo__3Npc\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_2458: .word 0x00001CD4\n"
    ".LscriptCall_245C:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2478\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2478:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_24A0 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2492\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2492:\n"
    "    bl HasBeenSpokenToToday__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_24A0: .word 0x00001CD4\n"
    ".LscriptCall_24A4:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_24C0\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_24C0:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_24E8 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_24DA\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_24DA:\n"
    "    bl HasBeenSpokenToJustNow__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_24E8: .word 0x00001CD4\n"
    ".LscriptCall_24EC:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2508\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2508:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2530 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2522\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2522:\n"
    "    bl HasBeenMet__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2530: .word 0x00001CD4\n"
    ".LscriptCall_2534:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_254A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_254A:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_256C @ =0x00001CD4\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2562\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2562:\n"
    "    bl SetGifted__3Npc\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_256C: .word 0x00001CD4\n"
    ".LscriptCall_2570:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_258C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_258C:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_25B4 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_25A6\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_25A6:\n"
    "    bl HasBeenGiftedToday__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_25B4: .word 0x00001CD4\n"
    ".LscriptCall_25B8:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_25D4\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_25D4:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_25F8 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetBachelorette__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_25EE\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_25EE:\n"
    "    bl GetLove__C12Bachelorette\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_25F8: .word 0x00001CD4\n"
    ".LscriptCall_25FC:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2618\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2618:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_262A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_262A:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_264C @ =0x00001CD4\n"
    "    adds r0, r0, r2\n"
    "    bl GetBachelorette__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2642\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2642:\n"
    "    adds r1, r4, #0\n"
    "    bl AddLove__12Bachelorettei\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_264C: .word 0x00001CD4\n"
    ".LscriptCall_2650:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_266C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_266C:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_267E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_267E:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_26A0 @ =0x00001CD4\n"
    "    adds r0, r0, r2\n"
    "    bl GetBachelorette__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2696\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2696:\n"
    "    adds r1, r4, #0\n"
    "    bl SetLove__12Bachelorettei\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_26A0: .word 0x00001CD4\n"
    ".LscriptCall_26A4:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_26C0\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_26C0:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_26D2\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_26D2:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_26E2\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_26E2:\n"
    "    bl SetEntityEventScript__9GameSceneUii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_26EA:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2700\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2700:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2710\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2710:\n"
    "    bl ClearEntityEventScript__9GameSceneUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2718:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2728\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2728:\n"
    "    bl OpenSupermarketShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2730:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2746\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2746:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2756\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2756:\n"
    "    bl OpenSupermarketPurchase__9GameScene21MarySupermarketItemId\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_275E:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_276E\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_276E:\n"
    "    bl OpenSpecialMerchantShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2776:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2786\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2786:\n"
    "    bl OpenGiftWrappingMenu__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_278E:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_279E\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_279E:\n"
    "    bl OpenWonShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27A6:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_27B6\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27B6:\n"
    "    bl OpenCarpenterShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27BE:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_27CE\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27CE:\n"
    "    bl OpenBlacksmithShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27D6:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_27E6\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27E6:\n"
    "    bl OpenClinicShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27EE:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_27FE\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_27FE:\n"
    "    bl OpenBeachCafeShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2806:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2816\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2816:\n"
    "    bl OpenYodelRanchShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_281E:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_282E\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_282E:\n"
    "    bl OpenWineryShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2836:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2846\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2846:\n"
    "    bl OpenInnShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_284E:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_285E\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_285E:\n"
    "    bl OpenPoultryFarmShop__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2866:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_287C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_287C:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_288C\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_288C:\n"
    "    bl ShowReferencePage__9GameScenei\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2894:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_28A4\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28A4:\n"
    "    bl OpenBookList__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28AC:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_28BC\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28BC:\n"
    "    bl OpenLetterList__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28C4:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_28D4\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28D4:\n"
    "    bl OpenCalendar__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28DC:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_28EC\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28EC:\n"
    "    bl OpenToolChest__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_28F4:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2904\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2904:\n"
    "    bl OpenRefrigerator__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_290C:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_291C\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_291C:\n"
    "    bl OpenShelf__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2924:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2934\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2934:\n"
    "    bl OpenClock__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_293C:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_294C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_294C:\n"
    "    bl PrepareClockMenuTransition__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2954:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2964\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2964:\n"
    "    bl RestoreAfterClockMenu__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_296C:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_297C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_297C:\n"
    "    bl PrepareCookingMenuTransition__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2984:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2994\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2994:\n"
    "    bl RestoreAfterCookingMenu__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_299C:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_29AC\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_29AC:\n"
    "    bl PrepareRecipeMenuTransition__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_29B4:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_29C4\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_29C4:\n"
    "    bl RestoreAfterRecipeMenu__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_29CC:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_29E8\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_29E8:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl HasBushelForEnt__C4CoopUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2A02:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r4, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2A18\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_2A18:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl SetEntBushel__4CoopUi\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2A3C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2A3C:\n"
    "    adds r1, r4, #0\n"
    "    bl RefreshChickenFeedTrough__9GameScene30MaryChickenCoopFeedTroughIndex\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2A46:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2A62\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2A62:\n"
    "    cmp r1, #0xf\n"
    "    ble .LscriptCall_2A82\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    subs r1, #0x10\n"
    "    bl HasBushelForPregnancyStall__C4BarnUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2A82:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl HasBushelForStall__C4BarnUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2A9C:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r4, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2AB2\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_2AB2:\n"
    "    cmp r4, #0xf\n"
    "    ble .LscriptCall_2ACE\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xbe\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    subs r1, #0x10\n"
    "    bl SetBushelForPregnancyStall__4BarnUi\n"
    "    b .LscriptCall_2AE2\n"
    ".LscriptCall_2ACE:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    adds r1, r4, #0\n"
    "    bl SetBushelForStall__4BarnUi\n"
    ".LscriptCall_2AE2:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2AF2\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2AF2:\n"
    "    adds r1, r4, #0\n"
    "    bl RefreshBarnFeedTrough__9GameScene23MaryBarnFeedTroughIndex\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2AFC:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2B0C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2B0C:\n"
    "    bl StartShipmentBoxDepositAnimation__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2B14:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2B2A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2B2A:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2B3A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2B3A:\n"
    "    bl SetTelevisionProgram__9GameScene23MaryTelevisionProgramId\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2B42:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2B52\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2B52:\n"
    "    bl EndTelevisionProgram__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2B5A:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl GetRecordPlayer__9FarmHouse\n"
    "    bl HasAlbum__C12RecordPlayer\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_2B82:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2B9E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2B9E:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_2BB0\n"
    "    bl SwapRecordPlayerAlbum__9GameScene17MaryItemArticleId\n"
    "    adds r1, r0, #0\n"
    ".LscriptCall_2BB0:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LscriptCall_2BBA\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2BBA:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    bl .LscriptCall_541A\n"
    ".LscriptCall_2BC2:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2BD2\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2BD2:\n"
    "    bl RedrawRucksackShelfAfterPurchase__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2BDA:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2BEA\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2BEA:\n"
    "    bl RedrawBlueFeatherShelfAfterPurchase__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2BF2:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_2C06\n"
    "    bl RemoveRecordPlayerAlbum__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LscriptCall_2C06:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_2C14:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2C24\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C24:\n"
    "    bl OpenCookingMenu__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C2C:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2C3C\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C3C:\n"
    "    bl OpenRecipeList__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C44:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2C54\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C54:\n"
    "    bl RunGameCubeLink__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C5C:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2C6C\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C6C:\n"
    "    bl StartFarmInheritanceFlashback__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C74:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2C84\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C84:\n"
    "    bl OpenRucksackMenu__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2C8C:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2CA2\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_2CA2:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2CB2\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2CB2:\n"
    "    rsbs r1, r3, #0\n"
    "    orrs r1, r3\n"
    "    lsrs r1, r1, #0x1f\n"
    "    bl OpenTownMap__9GameSceneUc\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2CC0:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2CD6\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2CD6:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2CE6\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2CE6:\n"
    "    bl SelectFestivalAnimal__9GameScene22MaryFestivalAnimalKind\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2CEE:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2CFE\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2CFE:\n"
    "    bl RunStaffCredits__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2D06:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2D1C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2D1C:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2D2C\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2D2C:\n"
    "    bl OpenFarmingTutorial__9GameScene23MaryFarmingTutorialKind\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2D34:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2D50\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2D50:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2D74 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #3\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2D6A\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2D6A:\n"
    "    bl GetCurrentTask__C13HarvestSprite\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2D74: .word 0x00001CD4\n"
    ".LscriptCall_2D78:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2D94\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2D94:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2DB8 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2DAE\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2DAE:\n"
    "    bl GetWorkDaysLeft__C13HarvestSprite\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2DB8: .word 0x00001CD4\n"
    ".LscriptCall_2DBC:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2DD8\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2DD8:\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2DEA\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2DEA:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2E10 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2E04\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2E04:\n"
    "    adds r1, r7, #0\n"
    "    bl GetTaskExp__C13HarvestSpriteQ213HarvestSprite4Task\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2E10: .word 0x00001CD4\n"
    ".LscriptCall_2E14:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2E30\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2E30:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2E58 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2E4A\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2E4A:\n"
    "    bl HasPlayedMinigameToday__C13HarvestSprite\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2E58: .word 0x00001CD4\n"
    ".LscriptCall_2E5C:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2E78\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2E78:\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2E8A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2E8A:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2EC0 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r1, #0\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_2EAC\n"
    "    adds r1, r7, #0\n"
    "    bl GetMinigameExp__C13HarvestSpriteQ213HarvestSprite4Task\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    lsrs r1, r1, #0x1f\n"
    ".LscriptCall_2EAC:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LscriptCall_2EB6\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2EB6:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    bl .LscriptCall_541A\n"
    "    .align 2, 0\n"
    ".LscriptCall_2EC0: .word 0x00001CD4\n"
    ".LscriptCall_2EC4:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_2EE0\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2EE0:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2EF2\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2EF2:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2F04\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2F04:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_2F28 @ =0x00001CD4\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2F1C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2F1C:\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    bl StartTask__13HarvestSpriteQ213HarvestSprite4Taski\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_2F28: .word 0x00001CD4\n"
    ".LscriptCall_2F2C:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2F42\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2F42:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_2F64 @ =0x00001CD4\n"
    "    adds r0, r0, r2\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2F5A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_2F5A:\n"
    "    bl method_0809E6EC__13HarvestSprite\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_2F64: .word 0x00001CD4\n"
    ".LscriptCall_2F68:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2F84\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_2F84:\n"
    "    movs r2, #0\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2F96\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2F96:\n"
    "    bl IsHarvestSpriteDailyWorkComplete__9GameScene15MaryCharacterId\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_2FA2:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2FB8\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2FB8:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2FC8\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2FC8:\n"
    "    bl RunHarvestSpriteAnimalCareMinigame__9GameScene15MaryCharacterId\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2FD0:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_2FE6\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_2FE6:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_2FF6\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2FF6:\n"
    "    bl RunHarvestSpriteWateringMinigame__9GameScene15MaryCharacterId\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_2FFE:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_3014\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_3014:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3024\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3024:\n"
    "    bl RunHarvestSpriteHarvestingMinigame__9GameScene15MaryCharacterId\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_302C:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_303C\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_303C:\n"
    "    bl RunChickenFestivalContest__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3044:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_305A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_305A:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_306A\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_306A:\n"
    "    bl RunHorseRace__9GameScene25MaryFestivalHorseRaceMode\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3072:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_3088\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_3088:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r1, [r0]\n"
    "    ldr r0, .LscriptCall_30C8 @ =0x00002C1C\n"
    "    adds r5, r1, r0\n"
    "    rsbs r0, r3, #0\n"
    "    orrs r0, r3\n"
    "    lsrs r4, r0, #0x1f\n"
    "    movs r3, #0xc8\n"
    "    str r3, [sp, #0x28]\n"
    "    ldrb r0, [r1, #0x10]\n"
    "    lsrs r2, r0, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r1, r2\n"
    "    lsls r0, r0, #0x1d\n"
    "    lsrs r0, r0, #0x1d\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #0x2c]\n"
    "    add r0, sp, #0x2c\n"
    "    add r2, sp, #0x28\n"
    "    cmp r3, r1\n"
    "    bls .LscriptCall_30B8\n"
    "    adds r2, r0, #0\n"
    ".LscriptCall_30B8:\n"
    "    ldr r2, [r2]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl PrepareHorseRaceEntries\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_30C8: .word 0x00002C1C\n"
    ".LscriptCall_30CC:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_30DC\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_30DC:\n"
    "    bl OpenHorseRaceMedalExchange__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_30E4:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r5, r2\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_30FA\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_30FA:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_310A\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_310A:\n"
    "    rsbs r1, r3, #0\n"
    "    orrs r1, r3\n"
    "    lsrs r1, r1, #0x1f\n"
    "    bl RunFrisbeeGame__9GameSceneb\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3118:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3128\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3128:\n"
    "    bl ShowFrisbeeScoreboard__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3130:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, .LscriptCall_3150 @ =0x00002C4C\n"
    "    adds r0, r1, r2\n"
    "    ldr r3, .LscriptCall_3154 @ =0x00001C9C\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    lsls r1, r1, #0xb\n"
    "    lsrs r1, r1, #0x18\n"
    "    bl Generate__23AnimalFestivalOpponentsUi\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_3150: .word 0x00002C4C\n"
    ".LscriptCall_3154: .word 0x00001C9C\n"
    ".LscriptCall_3158:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_3178 @ =0x00002C74\n"
    "    adds r0, r0, r6\n"
    "    bl GetTVShoppingSelection\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_3178: .word 0x00002C74\n"
    ".LscriptCall_317C:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_319C @ =0x00002C74\n"
    "    adds r0, r0, r2\n"
    "    bl GetTVShoppingPendingItem\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_319C: .word 0x00002C74\n"
    ".LscriptCall_31A0:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_31C4 @ =0x00002C74\n"
    "    adds r0, r0, r6\n"
    "    bl IsTVShoppingDeliveryReady\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_31C4: .word 0x00002C74\n"
    ".LscriptCall_31C8:\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r5, r1\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_31DE\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_31DE:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_31F4 @ =0x00002C74\n"
    "    adds r0, r0, r3\n"
    "    bl SetTVShoppingSelection\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_31F4: .word 0x00002C74\n"
    ".LscriptCall_31F8:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_320C @ =0x00002C74\n"
    "    adds r0, r0, r6\n"
    "    bl ConfirmTVShoppingOrder\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_320C: .word 0x00002C74\n"
    ".LscriptCall_3210:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_3230 @ =0x00002C74\n"
    "    adds r0, r0, r2\n"
    "    bl GetTVShoppingPendingItem\n"
    "    cmp r0, #0xf\n"
    "    bls .LscriptCall_3226\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_3226:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_3234 @ =.LscriptCall_3238\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_3230: .word 0x00002C74\n"
    ".LscriptCall_3234: .word .LscriptCall_3238\n"
    ".LscriptCall_3238: @ jump table\n"
    "    .word .LscriptCall_3278 @ case 0\n"
    "    .word .LscriptCall_328C @ case 1\n"
    "    .word .LscriptCall_32A0 @ case 2\n"
    "    .word .LscriptCall_32B4 @ case 3\n"
    "    .word .LscriptCall_32C8 @ case 4\n"
    "    .word .LscriptCall_32DC @ case 5\n"
    "    .word .LscriptCall_32F0 @ case 6\n"
    "    .word .LscriptCall_3304 @ case 7\n"
    "    .word .LscriptCall_3318 @ case 8\n"
    "    .word .LscriptCall_332C @ case 9\n"
    "    .word .LscriptCall_3340 @ case 10\n"
    "    .word .LscriptCall_3354 @ case 11\n"
    "    .word .LscriptCall_3368 @ case 12\n"
    "    .word .LscriptCall_337C @ case 13\n"
    "    .word .LscriptCall_3390 @ case 14\n"
    "    .word .LscriptCall_33A2 @ case 15\n"
    ".LscriptCall_3278:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xfa\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r0, r4\n"
    "    bl AddClock__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_328C:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl AddMirror__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_32A0:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    bl AddFridge__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_32B4:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl AddShelf__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_32C8:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl AddKitchen__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_32DC:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xfa\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r0, r4\n"
    "    bl AddCarpet__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_32F0:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl AddLargeBed__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_3304:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    bl AddKitchenKnife__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_3318:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl AddKitchenFryingPan__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_332C:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl AddKitchenPot__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_3340:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xfa\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r0, r4\n"
    "    bl AddKitchenMixer__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_3354:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl AddKitchenWhisk__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_3368:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    bl KitchenRollingPin__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_337C:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl AddKitchenOven__9FarmHouse\n"
    "    b .LscriptCall_33A2\n"
    ".LscriptCall_3390:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl AddKitchenSeasoningSet__9FarmHouse\n"
    ".LscriptCall_33A2:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LscriptCall_33B8 @ =0x00002C74\n"
    "    adds r0, r0, r4\n"
    "    bl CompleteTVShoppingDelivery\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_33B8: .word 0x00002C74\n"
    ".LscriptCall_33BC:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_33DC @ =0x00001AA8\n"
    "    adds r0, r0, r1\n"
    "    ldrb r0, [r0, #4]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r4, r0, #0x1f\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_33DC: .word 0x00001AA8\n"
    ".LscriptCall_33E0:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_3404 @ =0x00001CD4\n"
    "    adds r0, r0, r6\n"
    "    bl HasRequiredFriendshipLevels__C13NpcCollection\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_3404: .word 0x00001CD4\n"
    ".LscriptCall_3408:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x54\n"
    "    bl HasShippedOneOfEachCrop__C11ShippingBin\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_3428:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x54\n"
    "    bl HasShippedOneOfEachProduct__C11ShippingBin\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    bl .LscriptCall_5BCC\n"
    ".LscriptCall_343E:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    bl AllAnimalsHaveHighAffection__C18GameStateSaveImage\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_345C:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x54\n"
    "    bl HasShippedOneOfEachMineral__C11ShippingBin\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    bl .LscriptCall_5BCC\n"
    ".LscriptCall_3472:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xb2\n"
    "    lsls r2, r2, #6\n"
    "    adds r0, r0, r2\n"
    "    bl HasCaughtEveryFishSpecies__C14FishingRecords\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_3496:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xb2\n"
    "    lsls r6, r6, #6\n"
    "    adds r0, r0, r6\n"
    "    bl GetTotalFishCaught__C14FishingRecords\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_34B8:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    bl HasObtainedMythicTool__C18GameStateSaveImage\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_34D6:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_34F4 @ =0x00001AA8\n"
    "    adds r0, r0, r6\n"
    "    ldr r4, [r0]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_34F4: .word 0x00001AA8\n"
    ".LscriptCall_34F8:\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r5, r1\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_350E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_350E:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_3524 @ =0x00001AA8\n"
    "    adds r0, r0, r3\n"
    "    bl AddMoneyToAccount\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_3524: .word 0x00001AA8\n"
    ".LscriptCall_3528:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_353E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_353E:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_3554 @ =0x00001AA8\n"
    "    adds r0, r0, r2\n"
    "    bl SubtractMoneyFromAccount\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_3554: .word 0x00001AA8\n"
    ".LscriptCall_3558:\n"
    "    movs r3, #0x64\n"
    "    mov sb, r3\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r4, r5, r6\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LscriptCall_3594 @ =0x00001CD4\n"
    "    adds r0, r0, r1\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, #0\n"
    "    beq .LscriptCall_3574\n"
    "    b .LscriptCall_36E6\n"
    ".LscriptCall_3574:\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LscriptCall_3598 @ =0x00001D6C\n"
    "    adds r0, r0, r2\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_359C\n"
    "    ldr r0, [r4]\n"
    "    ldr r3, .LscriptCall_3598 @ =0x00001D6C\n"
    "    adds r0, r0, r3\n"
    "    bl GetLove__C12Bachelorette\n"
    "    add r1, sp, #0xc\n"
    "    strh r0, [r1]\n"
    "    b .LscriptCall_35A0\n"
    "    .align 2, 0\n"
    ".LscriptCall_3594: .word 0x00001CD4\n"
    ".LscriptCall_3598: .word 0x00001D6C\n"
    ".LscriptCall_359C:\n"
    "    add r0, sp, #0xc\n"
    "    strh r6, [r0]\n"
    ".LscriptCall_35A0:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r4, r5, r6\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LscriptCall_35C4 @ =0x00001E28\n"
    "    adds r0, r0, r1\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_35C8\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LscriptCall_35C4 @ =0x00001E28\n"
    "    adds r0, r0, r2\n"
    "    bl GetLove__C12Bachelorette\n"
    "    add r1, sp, #0xc\n"
    "    b .LscriptCall_35CC\n"
    "    .align 2, 0\n"
    ".LscriptCall_35C4: .word 0x00001E28\n"
    ".LscriptCall_35C8:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LscriptCall_35CC:\n"
    "    strh r0, [r1, #2]\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    ldr r6, .LscriptCall_35F0 @ =0x00001EB8\n"
    "    adds r0, r0, r6\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_35F4\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r6\n"
    "    bl GetLove__C12Bachelorette\n"
    "    add r1, sp, #0xc\n"
    "    b .LscriptCall_35F8\n"
    "    .align 2, 0\n"
    ".LscriptCall_35F0: .word 0x00001EB8\n"
    ".LscriptCall_35F4:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LscriptCall_35F8:\n"
    "    strh r0, [r1, #4]\n"
    "    movs r0, #0xd4\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r5, r0\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LscriptCall_361C @ =0x00001EE4\n"
    "    adds r0, r0, r1\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_3620\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LscriptCall_361C @ =0x00001EE4\n"
    "    adds r0, r0, r2\n"
    "    bl GetLove__C12Bachelorette\n"
    "    add r1, sp, #0xc\n"
    "    b .LscriptCall_3624\n"
    "    .align 2, 0\n"
    ".LscriptCall_361C: .word 0x00001EE4\n"
    ".LscriptCall_3620:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LscriptCall_3624:\n"
    "    strh r0, [r1, #6]\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    ldr r6, .LscriptCall_3648 @ =0x00001F38\n"
    "    adds r0, r0, r6\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_364C\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r6\n"
    "    bl GetLove__C12Bachelorette\n"
    "    add r1, sp, #0xc\n"
    "    b .LscriptCall_3650\n"
    "    .align 2, 0\n"
    ".LscriptCall_3648: .word 0x00001F38\n"
    ".LscriptCall_364C:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LscriptCall_3650:\n"
    "    strh r0, [r1, #8]\n"
    "    movs r7, #1\n"
    "    rsbs r7, r7, #0\n"
    "    ldr r2, .LscriptCall_3674 @ =0x00007530\n"
    "    movs r4, #0\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    adds r5, #0x24\n"
    "    mov r8, r5\n"
    "    add r5, sp, #0xc\n"
    ".LscriptCall_3666:\n"
    "    ldrh r0, [r5]\n"
    "    cmp r0, r2\n"
    "    bls .LscriptCall_3678\n"
    "    adds r7, r4, #0\n"
    "    adds r2, r0, #0\n"
    "    b .LscriptCall_3698\n"
    "    .align 2, 0\n"
    ".LscriptCall_3674: .word 0x00007530\n"
    ".LscriptCall_3678:\n"
    "    cmp r0, r2\n"
    "    bne .LscriptCall_3698\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    cmp r7, r0\n"
    "    beq .LscriptCall_3696\n"
    "    str r2, [sp, #0x3c]\n"
    "    bl rand\n"
    "    asrs r0, r0, #8\n"
    "    movs r1, #1\n"
    "    ands r0, r1\n"
    "    ldr r2, [sp, #0x3c]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3698\n"
    ".LscriptCall_3696:\n"
    "    adds r7, r4, #0\n"
    ".LscriptCall_3698:\n"
    "    adds r5, #2\n"
    "    adds r4, #1\n"
    "    cmp r4, #4\n"
    "    ble .LscriptCall_3666\n"
    "    cmp r7, #4\n"
    "    bls .LscriptCall_36A6\n"
    "    b .LscriptCall_37A6\n"
    ".LscriptCall_36A6:\n"
    "    lsls r0, r7, #2\n"
    "    ldr r1, .LscriptCall_36B0 @ =.LscriptCall_36B4\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_36B0: .word .LscriptCall_36B4\n"
    ".LscriptCall_36B4: @ jump table\n"
    "    .word .LscriptCall_36C8 @ case 0\n"
    "    .word .LscriptCall_36CE @ case 1\n"
    "    .word .LscriptCall_36D4 @ case 2\n"
    "    .word .LscriptCall_36DA @ case 3\n"
    "    .word .LscriptCall_36E0 @ case 4\n"
    ".LscriptCall_36C8:\n"
    "    movs r1, #3\n"
    "    mov sb, r1\n"
    "    b .LscriptCall_37A6\n"
    ".LscriptCall_36CE:\n"
    "    movs r2, #0xc\n"
    "    mov sb, r2\n"
    "    b .LscriptCall_37A6\n"
    ".LscriptCall_36D4:\n"
    "    movs r3, #0x13\n"
    "    mov sb, r3\n"
    "    b .LscriptCall_37A6\n"
    ".LscriptCall_36DA:\n"
    "    movs r4, #0x15\n"
    "    mov sb, r4\n"
    "    b .LscriptCall_37A6\n"
    ".LscriptCall_36E0:\n"
    "    movs r0, #0x19\n"
    "    mov sb, r0\n"
    "    b .LscriptCall_37A6\n"
    ".LscriptCall_36E6:\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LscriptCall_370C @ =0x00001CD4\n"
    "    adds r0, r0, r1\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    subs r0, #3\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    movs r3, #0x24\n"
    "    adds r3, r3, r5\n"
    "    mov r8, r3\n"
    "    cmp r0, #0x16\n"
    "    bhi .LscriptCall_37A6\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_3710 @ =.LscriptCall_3714\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_370C: .word 0x00001CD4\n"
    ".LscriptCall_3710: .word .LscriptCall_3714\n"
    ".LscriptCall_3714: @ jump table\n"
    "    .word .LscriptCall_3770 @ case 0\n"
    "    .word .LscriptCall_37A6 @ case 1\n"
    "    .word .LscriptCall_37A6 @ case 2\n"
    "    .word .LscriptCall_37A6 @ case 3\n"
    "    .word .LscriptCall_37A6 @ case 4\n"
    "    .word .LscriptCall_37A6 @ case 5\n"
    "    .word .LscriptCall_37A6 @ case 6\n"
    "    .word .LscriptCall_37A6 @ case 7\n"
    "    .word .LscriptCall_37A6 @ case 8\n"
    "    .word .LscriptCall_377C @ case 9\n"
    "    .word .LscriptCall_37A6 @ case 10\n"
    "    .word .LscriptCall_37A6 @ case 11\n"
    "    .word .LscriptCall_37A6 @ case 12\n"
    "    .word .LscriptCall_37A6 @ case 13\n"
    "    .word .LscriptCall_37A6 @ case 14\n"
    "    .word .LscriptCall_37A6 @ case 15\n"
    "    .word .LscriptCall_3780 @ case 16\n"
    "    .word .LscriptCall_37A6 @ case 17\n"
    "    .word .LscriptCall_378C @ case 18\n"
    "    .word .LscriptCall_37A6 @ case 19\n"
    "    .word .LscriptCall_37A6 @ case 20\n"
    "    .word .LscriptCall_37A6 @ case 21\n"
    "    .word .LscriptCall_3798 @ case 22\n"
    ".LscriptCall_3770:\n"
    "    movs r4, #3\n"
    "    mov sb, r4\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    b .LscriptCall_37A2\n"
    ".LscriptCall_377C:\n"
    "    movs r1, #0xc\n"
    "    b .LscriptCall_379A\n"
    ".LscriptCall_3780:\n"
    "    movs r3, #0x13\n"
    "    mov sb, r3\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r6, r5, r4\n"
    "    b .LscriptCall_37A2\n"
    ".LscriptCall_378C:\n"
    "    movs r6, #0x15\n"
    "    mov sb, r6\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    b .LscriptCall_37A2\n"
    ".LscriptCall_3798:\n"
    "    movs r1, #0x19\n"
    ".LscriptCall_379A:\n"
    "    mov sb, r1\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    ".LscriptCall_37A2:\n"
    "    adds r5, #0x24\n"
    "    mov r8, r5\n"
    ".LscriptCall_37A6:\n"
    "    mov r3, sb\n"
    "    cmp r3, #0x64\n"
    "    bne .LscriptCall_37B0\n"
    "    movs r4, #3\n"
    "    mov sb, r4\n"
    ".LscriptCall_37B0:\n"
    "    mov r0, sb\n"
    "    subs r0, #3\n"
    "    cmp r0, #0x16\n"
    "    bhi .LscriptCall_3824\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_37C4 @ =.LscriptCall_37C8\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_37C4: .word .LscriptCall_37C8\n"
    ".LscriptCall_37C8: @ jump table\n"
    "    .word .LscriptCall_3848 @ case 0\n"
    "    .word .LscriptCall_3824 @ case 1\n"
    "    .word .LscriptCall_3824 @ case 2\n"
    "    .word .LscriptCall_3824 @ case 3\n"
    "    .word .LscriptCall_3824 @ case 4\n"
    "    .word .LscriptCall_3824 @ case 5\n"
    "    .word .LscriptCall_3824 @ case 6\n"
    "    .word .LscriptCall_3824 @ case 7\n"
    "    .word .LscriptCall_3824 @ case 8\n"
    "    .word .LscriptCall_385A @ case 9\n"
    "    .word .LscriptCall_3824 @ case 10\n"
    "    .word .LscriptCall_3824 @ case 11\n"
    "    .word .LscriptCall_3824 @ case 12\n"
    "    .word .LscriptCall_3824 @ case 13\n"
    "    .word .LscriptCall_3824 @ case 14\n"
    "    .word .LscriptCall_3824 @ case 15\n"
    "    .word .LscriptCall_3824 @ case 16\n"
    "    .word .LscriptCall_3824 @ case 17\n"
    "    .word .LscriptCall_386C @ case 18\n"
    "    .word .LscriptCall_3824 @ case 19\n"
    "    .word .LscriptCall_3824 @ case 20\n"
    "    .word .LscriptCall_3824 @ case 21\n"
    "    .word .LscriptCall_3836 @ case 22\n"
    ".LscriptCall_3824:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_382E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_382E:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #0\n"
    "    b .LscriptCall_3E32\n"
    ".LscriptCall_3836:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3840\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3840:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    b .LscriptCall_3E32\n"
    ".LscriptCall_3848:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3852\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3852:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #2\n"
    "    b .LscriptCall_3E32\n"
    ".LscriptCall_385A:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3864\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3864:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #3\n"
    "    b .LscriptCall_3E32\n"
    ".LscriptCall_386C:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3876\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3876:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #4\n"
    "    b .LscriptCall_3E32\n"
    ".LscriptCall_387E:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r7, [r0]\n"
    "    ldr r0, .LscriptCall_38B4 @ =0x00001C2C\n"
    "    adds r4, r7, r0\n"
    "    movs r6, #5\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_38A2\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_38BC\n"
    ".LscriptCall_38A2:\n"
    "    ldr r0, .LscriptCall_38B8 @ =gCurrentGameSceneScriptController\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r0, r1\n"
    "    movs r1, #0xab\n"
    "    str r1, [r0]\n"
    "    b .LscriptCall_3B5E\n"
    "    .align 2, 0\n"
    ".LscriptCall_38B4: .word 0x00001C2C\n"
    ".LscriptCall_38B8: .word gCurrentGameSceneScriptController\n"
    ".LscriptCall_38BC:\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r4, #0\n"
    "    bl GetHeldFood\n"
    "    add r6, sp, #0xc\n"
    "    ldr r0, .LscriptCall_38F4 @ =gCurrentGameSceneScriptController\n"
    "    ldr r4, [r0]\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r4, r2\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    str r0, [r4]\n"
    "    ldr r3, .LscriptCall_38F8 @ =0x0000219B\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1c\n"
    "    lsrs r7, r0, #0x1d\n"
    "    movs r4, #0\n"
    "    cmp r7, #4\n"
    "    bls .LscriptCall_38EA\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_38EA:\n"
    "    lsls r0, r7, #2\n"
    "    ldr r1, .LscriptCall_38FC @ =.LscriptCall_3900\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_38F4: .word gCurrentGameSceneScriptController\n"
    ".LscriptCall_38F8: .word 0x0000219B\n"
    ".LscriptCall_38FC: .word .LscriptCall_3900\n"
    ".LscriptCall_3900: @ jump table\n"
    "    .word .LscriptCall_3914 @ case 0\n"
    "    .word .LscriptCall_395E @ case 1\n"
    "    .word .LscriptCall_3A90 @ case 2\n"
    "    .word .LscriptCall_3ABC @ case 3\n"
    "    .word .LscriptCall_3AD0 @ case 4\n"
    ".LscriptCall_3914:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x5c\n"
    "    bne .LscriptCall_3920\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_3920:\n"
    "    cmp r0, #0x5c\n"
    "    bgt .LscriptCall_393E\n"
    "    cmp r0, #0x3e\n"
    "    bne .LscriptCall_392A\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_392A:\n"
    "    cmp r0, #0x3e\n"
    "    bge .LscriptCall_3930\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_3930:\n"
    "    cmp r0, #0x5a\n"
    "    ble .LscriptCall_3936\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_3936:\n"
    "    cmp r0, #0x54\n"
    "    bge .LscriptCall_393C\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_393C:\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_393E:\n"
    "    cmp r0, #0x6f\n"
    "    bne .LscriptCall_3944\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_3944:\n"
    "    cmp r0, #0x6f\n"
    "    bgt .LscriptCall_3950\n"
    "    cmp r0, #0x64\n"
    "    bne .LscriptCall_394E\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_394E:\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_3950:\n"
    "    cmp r0, #0x91\n"
    "    bne .LscriptCall_3956\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_3956:\n"
    "    cmp r0, #0x9b\n"
    "    beq .LscriptCall_395C\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_395C:\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_395E:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    subs r0, #0x65\n"
    "    cmp r0, #0x44\n"
    "    bls .LscriptCall_396C\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_396C:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_3978 @ =.LscriptCall_397C\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_3978: .word .LscriptCall_397C\n"
    ".LscriptCall_397C: @ jump table\n"
    "    .word .LscriptCall_3B0C @ case 0\n"
    "    .word .LscriptCall_3B08 @ case 1\n"
    "    .word .LscriptCall_3B08 @ case 2\n"
    "    .word .LscriptCall_3B0C @ case 3\n"
    "    .word .LscriptCall_3B0C @ case 4\n"
    "    .word .LscriptCall_3B08 @ case 5\n"
    "    .word .LscriptCall_3B08 @ case 6\n"
    "    .word .LscriptCall_3B08 @ case 7\n"
    "    .word .LscriptCall_3B08 @ case 8\n"
    "    .word .LscriptCall_3B08 @ case 9\n"
    "    .word .LscriptCall_3B08 @ case 10\n"
    "    .word .LscriptCall_3B08 @ case 11\n"
    "    .word .LscriptCall_3B0C @ case 12\n"
    "    .word .LscriptCall_3B08 @ case 13\n"
    "    .word .LscriptCall_3B0C @ case 14\n"
    "    .word .LscriptCall_3B08 @ case 15\n"
    "    .word .LscriptCall_3B0C @ case 16\n"
    "    .word .LscriptCall_3B08 @ case 17\n"
    "    .word .LscriptCall_3B08 @ case 18\n"
    "    .word .LscriptCall_3B08 @ case 19\n"
    "    .word .LscriptCall_3B08 @ case 20\n"
    "    .word .LscriptCall_3B08 @ case 21\n"
    "    .word .LscriptCall_3B08 @ case 22\n"
    "    .word .LscriptCall_3B08 @ case 23\n"
    "    .word .LscriptCall_3B08 @ case 24\n"
    "    .word .LscriptCall_3B08 @ case 25\n"
    "    .word .LscriptCall_3B08 @ case 26\n"
    "    .word .LscriptCall_3B08 @ case 27\n"
    "    .word .LscriptCall_3B08 @ case 28\n"
    "    .word .LscriptCall_3B08 @ case 29\n"
    "    .word .LscriptCall_3B08 @ case 30\n"
    "    .word .LscriptCall_3B08 @ case 31\n"
    "    .word .LscriptCall_3B08 @ case 32\n"
    "    .word .LscriptCall_3B08 @ case 33\n"
    "    .word .LscriptCall_3B08 @ case 34\n"
    "    .word .LscriptCall_3B08 @ case 35\n"
    "    .word .LscriptCall_3B08 @ case 36\n"
    "    .word .LscriptCall_3B08 @ case 37\n"
    "    .word .LscriptCall_3B0C @ case 38\n"
    "    .word .LscriptCall_3B0C @ case 39\n"
    "    .word .LscriptCall_3B08 @ case 40\n"
    "    .word .LscriptCall_3B0C @ case 41\n"
    "    .word .LscriptCall_3B0C @ case 42\n"
    "    .word .LscriptCall_3B0C @ case 43\n"
    "    .word .LscriptCall_3B08 @ case 44\n"
    "    .word .LscriptCall_3B08 @ case 45\n"
    "    .word .LscriptCall_3B08 @ case 46\n"
    "    .word .LscriptCall_3B0C @ case 47\n"
    "    .word .LscriptCall_3B08 @ case 48\n"
    "    .word .LscriptCall_3B0C @ case 49\n"
    "    .word .LscriptCall_3B0C @ case 50\n"
    "    .word .LscriptCall_3B0C @ case 51\n"
    "    .word .LscriptCall_3B08 @ case 52\n"
    "    .word .LscriptCall_3B08 @ case 53\n"
    "    .word .LscriptCall_3B08 @ case 54\n"
    "    .word .LscriptCall_3B08 @ case 55\n"
    "    .word .LscriptCall_3B0C @ case 56\n"
    "    .word .LscriptCall_3B08 @ case 57\n"
    "    .word .LscriptCall_3B08 @ case 58\n"
    "    .word .LscriptCall_3B08 @ case 59\n"
    "    .word .LscriptCall_3B08 @ case 60\n"
    "    .word .LscriptCall_3B08 @ case 61\n"
    "    .word .LscriptCall_3B08 @ case 62\n"
    "    .word .LscriptCall_3B08 @ case 63\n"
    "    .word .LscriptCall_3B08 @ case 64\n"
    "    .word .LscriptCall_3B08 @ case 65\n"
    "    .word .LscriptCall_3B0C @ case 66\n"
    "    .word .LscriptCall_3B08 @ case 67\n"
    "    .word .LscriptCall_3B0C @ case 68\n"
    ".LscriptCall_3A90:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x7c\n"
    "    bgt .LscriptCall_3AA8\n"
    "    cmp r0, #0x7a\n"
    "    bge .LscriptCall_3B0C\n"
    "    cmp r0, #0x40\n"
    "    beq .LscriptCall_3B0C\n"
    "    cmp r0, #0x53\n"
    "    beq .LscriptCall_3B0C\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_3AA8:\n"
    "    cmp r0, #0x93\n"
    "    bgt .LscriptCall_3AB6\n"
    "    cmp r0, #0x92\n"
    "    bge .LscriptCall_3B0C\n"
    "    cmp r0, #0x7e\n"
    "    beq .LscriptCall_3B0C\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_3AB6:\n"
    "    cmp r0, #0x9e\n"
    "    bne .LscriptCall_3B08\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_3ABC:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x83\n"
    "    blt .LscriptCall_3B08\n"
    "    cmp r0, #0x86\n"
    "    ble .LscriptCall_3B0C\n"
    "    cmp r0, #0x9f\n"
    "    bne .LscriptCall_3B08\n"
    "    b .LscriptCall_3B0C\n"
    ".LscriptCall_3AD0:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x79\n"
    "    bgt .LscriptCall_3AF6\n"
    "    cmp r0, #0x76\n"
    "    bge .LscriptCall_3B06\n"
    "    cmp r0, #0x4d\n"
    "    beq .LscriptCall_3B06\n"
    "    cmp r0, #0x4d\n"
    "    bgt .LscriptCall_3AEC\n"
    "    cmp r0, #0x3f\n"
    "    beq .LscriptCall_3B06\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_3AEC:\n"
    "    cmp r0, #0x51\n"
    "    beq .LscriptCall_3B06\n"
    "    cmp r0, #0x6d\n"
    "    beq .LscriptCall_3B06\n"
    "    b .LscriptCall_3B08\n"
    ".LscriptCall_3AF6:\n"
    "    cmp r0, #0x81\n"
    "    beq .LscriptCall_3B06\n"
    "    cmp r0, #0x81\n"
    "    blt .LscriptCall_3B08\n"
    "    cmp r0, #0xa6\n"
    "    bgt .LscriptCall_3B08\n"
    "    cmp r0, #0xa3\n"
    "    blt .LscriptCall_3B08\n"
    ".LscriptCall_3B06:\n"
    "    movs r4, #1\n"
    ".LscriptCall_3B08:\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_3B5C\n"
    ".LscriptCall_3B0C:\n"
    "    adds r0, r6, #0\n"
    "    bl GetStaminaGain__C4Food\n"
    "    adds r4, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    bl GetFatigueGain__C4Food\n"
    "    subs r4, r4, r0\n"
    "    ldr r2, .LscriptCall_3B2C @ =gCookingFestivalDishCategoryRatingThresholds\n"
    "    lsls r1, r7, #2\n"
    "    adds r0, r1, r2\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LscriptCall_3B30\n"
    "    movs r6, #0\n"
    "    b .LscriptCall_3B5E\n"
    "    .align 2, 0\n"
    ".LscriptCall_3B2C: .word gCookingFestivalDishCategoryRatingThresholds\n"
    ".LscriptCall_3B30:\n"
    "    adds r0, r2, #1\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LscriptCall_3B3E\n"
    "    movs r6, #1\n"
    "    b .LscriptCall_3B5E\n"
    ".LscriptCall_3B3E:\n"
    "    adds r0, r2, #2\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LscriptCall_3B4C\n"
    "    movs r6, #2\n"
    "    b .LscriptCall_3B5E\n"
    ".LscriptCall_3B4C:\n"
    "    adds r0, r2, #3\n"
    "    adds r0, r1, r0\n"
    "    movs r6, #4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LscriptCall_3B5E\n"
    "    movs r6, #3\n"
    "    b .LscriptCall_3B5E\n"
    ".LscriptCall_3B5C:\n"
    "    movs r6, #5\n"
    ".LscriptCall_3B5E:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3B72\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3B72:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LscriptCall_5BE2\n"
    ".LscriptCall_3B7C:\n"
    "    bl rand\n"
    "    asrs r1, r0, #4\n"
    "    movs r0, #0xff\n"
    "    ands r1, r0\n"
    "    movs r2, #0\n"
    "    ldr r3, .LscriptCall_3B98 @ =gThomasStockingGiftSelectionWeights\n"
    ".LscriptCall_3B8A:\n"
    "    adds r0, r2, r3\n"
    "    ldrb r0, [r0]\n"
    "    cmp r1, r0\n"
    "    bhi .LscriptCall_3B9C\n"
    "    adds r4, r2, #1\n"
    "    bl .LscriptCall_5BCC\n"
    "    .align 2, 0\n"
    ".LscriptCall_3B98: .word gThomasStockingGiftSelectionWeights\n"
    ".LscriptCall_3B9C:\n"
    "    subs r1, r1, r0\n"
    "    adds r2, #1\n"
    "    cmp r2, #4\n"
    "    bls .LscriptCall_3B8A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3BA8:\n"
    "    bl rand\n"
    "    asrs r1, r0, #4\n"
    "    movs r0, #0xff\n"
    "    ands r1, r0\n"
    "    movs r3, #0\n"
    "    ldr r2, .LscriptCall_3BCC @ =gSpouseGiftArticleSelectionEntries\n"
    ".LscriptCall_3BB6:\n"
    "    ldrb r0, [r2]\n"
    "    cmp r1, r0\n"
    "    bhi .LscriptCall_3BD0\n"
    "    ldrh r4, [r2, #2]\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_3BCC: .word gSpouseGiftArticleSelectionEntries\n"
    ".LscriptCall_3BD0:\n"
    "    subs r1, r1, r0\n"
    "    adds r2, #4\n"
    "    adds r3, #1\n"
    "    cmp r3, #4\n"
    "    bls .LscriptCall_3BB6\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3BDE:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_3C00 @ =0x00001FE4\n"
    "    adds r0, r0, r2\n"
    "    bl UnlockNextAlbum__3Van\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_3C00: .word 0x00001FE4\n"
    ".LscriptCall_3C04:\n"
    "    movs r4, #1\n"
    "    mov sb, r4\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_3C24 @ =0x00001FE4\n"
    "    adds r7, r0, r1\n"
    "    movs r4, #0\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    adds r5, #0x24\n"
    "    mov r8, r5\n"
    "    b .LscriptCall_3C2A\n"
    "    .align 2, 0\n"
    ".LscriptCall_3C24: .word 0x00001FE4\n"
    ".LscriptCall_3C28:\n"
    "    adds r4, #1\n"
    ".LscriptCall_3C2A:\n"
    "    cmp r4, #9\n"
    "    bhi .LscriptCall_3C40\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r4, #0\n"
    "    bl IsAlbumAvailable__C3VanUi\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3C28\n"
    "    movs r3, #0\n"
    "    mov sb, r3\n"
    ".LscriptCall_3C40:\n"
    "    ldr r1, [r6]\n"
    "    cmp r1, #0x63\n"
    "    bls .LscriptCall_3C4A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3C4A:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    mov r4, sb\n"
    "    str r4, [r0]\n"
    "    bl .LscriptCall_5150\n"
    ".LscriptCall_3C56:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_3C72\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_3C72:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_3C84\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_3C84:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3C94\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3C94:\n"
    "    bl OpenNameEntry__9GameScene17MaryNameEntryKindi\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_3C9C:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x14\n"
    "    bl HasGoldenLumber__C4Farm\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    bl .LscriptCall_5BCC\n"
    ".LscriptCall_3CB2:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r2, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_3CC8\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_3CC8:\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r2, r0\n"
    "    bhi .LscriptCall_3CDC\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r4, r1, r0\n"
    "    b .LscriptCall_3CDE\n"
    ".LscriptCall_3CDC:\n"
    "    ldr r4, .LscriptCall_3D14 @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_3CDE:\n"
    "    adds r0, r4, #0\n"
    "    bl strlen\n"
    "    cmp r0, #1\n"
    "    bls .LscriptCall_3D20\n"
    "    ldrb r0, [r4]\n"
    "    lsls r0, r0, #8\n"
    "    ldrb r1, [r4, #1]\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, .LscriptCall_3D18 @ =0x0000FF21\n"
    "    cmp r0, r1\n"
    "    bne .LscriptCall_3D20\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r2, .LscriptCall_3D1C @ =0x00001BD8\n"
    "    adds r4, r4, r2\n"
    "    adds r0, r4, #0\n"
    "    bl GetName__C6Farmer\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl SetSpouseNickname__6FarmerPCc\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_3D14: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_3D18: .word 0x0000FF21\n"
    ".LscriptCall_3D1C: .word 0x00001BD8\n"
    ".LscriptCall_3D20:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_3D38 @ =0x00001BD8\n"
    "    adds r0, r0, r6\n"
    "    adds r1, r4, #0\n"
    "    bl SetSpouseNickname__6FarmerPCc\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_3D38: .word 0x00001BD8\n"
    ".LscriptCall_3D3C:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3D4C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3D4C:\n"
    "    bl EnableScriptedNpcControl__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3D54:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3D64\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3D64:\n"
    "    bl DisableScriptedNpcControl__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3D6C:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_3D82\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_3D82:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3D92\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3D92:\n"
    "    bl LightFireplaceAtLocation__9GameScene9MaryMapId\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3D9A:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r4, [r0]\n"
    "    adds r6, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_3DBA\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_3DBA:\n"
    "    cmp r4, #0x1d\n"
    "    beq .LscriptCall_3DDE\n"
    "    cmp r4, #0x1d\n"
    "    bgt .LscriptCall_3DC8\n"
    "    cmp r4, #0x12\n"
    "    beq .LscriptCall_3E08\n"
    "    b .LscriptCall_3DCC\n"
    ".LscriptCall_3DC8:\n"
    "    cmp r4, #0x27\n"
    "    beq .LscriptCall_3E16\n"
    ".LscriptCall_3DCC:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3DD6\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3DD6:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #0\n"
    "    b .LscriptCall_3E32\n"
    ".LscriptCall_3DDE:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl IsFireplaceLighted__C9FarmHouse\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    ldr r1, [r6]\n"
    "    cmp r1, #0x63\n"
    "    bls .LscriptCall_3DFE\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3DFE:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r2, [r0]\n"
    "    bl .LscriptCall_5150\n"
    ".LscriptCall_3E08:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldrb r0, [r0, #3]\n"
    "    lsrs r1, r0, #7\n"
    "    b .LscriptCall_3E24\n"
    ".LscriptCall_3E16:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldrb r0, [r0, #4]\n"
    "    lsls r0, r0, #0x1f\n"
    "    lsrs r1, r0, #0x1f\n"
    ".LscriptCall_3E24:\n"
    "    ldr r3, [r6]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3E2E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3E2E:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    ".LscriptCall_3E32:\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r6]\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3E3C:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_3E52\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_3E52:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3E62\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3E62:\n"
    "    bl SetVaseArticleId__9GameScene17MaryItemArticleId\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3E6A:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl GetVaseArticleId__C9FarmHouse\n"
    "    cmp r0, #0x5f\n"
    "    bne .LscriptCall_3EA0\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_3E94\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3E94:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LscriptCall_5C3A\n"
    ".LscriptCall_3EA0:\n"
    "    ldr r0, [r4]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl GetVaseArticleId__C9FarmHouse\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_3EBC:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_3ED2\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_3ED2:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_3EE2\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3EE2:\n"
    "    bl BeginEggIncubation__9GameScene29MaryChickenCoopIncubatorIndex\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_3EEA:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_3F06\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_3F06:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x82\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl IsIncubatorOccupied__C4CoopUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_3F20:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_3F40 @ =0x00001DAC\n"
    "    adds r0, r0, r6\n"
    "    bl GetOrder__C7Saibara\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_3F40: .word 0x00001DAC\n"
    ".LscriptCall_3F44:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_3F68 @ =0x00001DAC\n"
    "    adds r0, r0, r2\n"
    "    bl IsOrderComplete__C7Saibara\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_3F68: .word 0x00001DAC\n"
    ".LscriptCall_3F6C:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_3F94 @ =0x00001DAC\n"
    "    adds r0, r0, r6\n"
    "    bl GetOrder__C7Saibara\n"
    "    mov sl, r0\n"
    "    movs r6, #0x51\n"
    "    movs r7, #0x5f\n"
    "    subs r0, #1\n"
    "    cmp r0, #0x24\n"
    "    bls .LscriptCall_3F8A\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_3F8A:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_3F98 @ =.LscriptCall_3F9C\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_3F94: .word 0x00001DAC\n"
    ".LscriptCall_3F98: .word .LscriptCall_3F9C\n"
    ".LscriptCall_3F9C: @ jump table\n"
    "    .word .LscriptCall_4030 @ case 0\n"
    "    .word .LscriptCall_4030 @ case 1\n"
    "    .word .LscriptCall_4030 @ case 2\n"
    "    .word .LscriptCall_4030 @ case 3\n"
    "    .word .LscriptCall_4030 @ case 4\n"
    "    .word .LscriptCall_409C @ case 5\n"
    "    .word .LscriptCall_409C @ case 6\n"
    "    .word .LscriptCall_409C @ case 7\n"
    "    .word .LscriptCall_409C @ case 8\n"
    "    .word .LscriptCall_409C @ case 9\n"
    "    .word .LscriptCall_4108 @ case 10\n"
    "    .word .LscriptCall_4108 @ case 11\n"
    "    .word .LscriptCall_4108 @ case 12\n"
    "    .word .LscriptCall_4108 @ case 13\n"
    "    .word .LscriptCall_4108 @ case 14\n"
    "    .word .LscriptCall_4174 @ case 15\n"
    "    .word .LscriptCall_4174 @ case 16\n"
    "    .word .LscriptCall_4174 @ case 17\n"
    "    .word .LscriptCall_4174 @ case 18\n"
    "    .word .LscriptCall_4174 @ case 19\n"
    "    .word .LscriptCall_41E0 @ case 20\n"
    "    .word .LscriptCall_41E0 @ case 21\n"
    "    .word .LscriptCall_41E0 @ case 22\n"
    "    .word .LscriptCall_41E0 @ case 23\n"
    "    .word .LscriptCall_41E0 @ case 24\n"
    "    .word .LscriptCall_424C @ case 25\n"
    "    .word .LscriptCall_424C @ case 26\n"
    "    .word .LscriptCall_424C @ case 27\n"
    "    .word .LscriptCall_424C @ case 28\n"
    "    .word .LscriptCall_424C @ case 29\n"
    "    .word .LscriptCall_42B8 @ case 30\n"
    "    .word .LscriptCall_42BC @ case 31\n"
    "    .word .LscriptCall_42C0 @ case 32\n"
    "    .word .LscriptCall_42C4 @ case 33\n"
    "    .word .LscriptCall_42C6 @ case 34\n"
    "    .word .LscriptCall_42C6 @ case 35\n"
    "    .word .LscriptCall_42C6 @ case 36\n"
    ".LscriptCall_4030:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_407C\n"
    "    mov r0, sl\n"
    "    subs r0, #1\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_4068\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_4050 @ =.LscriptCall_4054\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_4050: .word .LscriptCall_4054\n"
    ".LscriptCall_4054: @ jump table\n"
    "    .word .LscriptCall_4068 @ case 0\n"
    "    .word .LscriptCall_406C @ case 1\n"
    "    .word .LscriptCall_4070 @ case 2\n"
    "    .word .LscriptCall_4074 @ case 3\n"
    "    .word .LscriptCall_4078 @ case 4\n"
    ".LscriptCall_4068:\n"
    "    movs r6, #1\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_406C:\n"
    "    movs r6, #2\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4070:\n"
    "    movs r6, #3\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4074:\n"
    "    movs r6, #4\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4078:\n"
    "    movs r6, #7\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_407C:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_4098 @ =0x00001BD8\n"
    "    adds r0, r0, r2\n"
    "    movs r1, #1\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0\n"
    "    b .LscriptCall_42C6\n"
    "    .align 2, 0\n"
    ".LscriptCall_4098: .word 0x00001BD8\n"
    ".LscriptCall_409C:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #8\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_40E8\n"
    "    mov r0, sl\n"
    "    subs r0, #6\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_40D4\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_40BC @ =.LscriptCall_40C0\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_40BC: .word .LscriptCall_40C0\n"
    ".LscriptCall_40C0: @ jump table\n"
    "    .word .LscriptCall_40D4 @ case 0\n"
    "    .word .LscriptCall_40D8 @ case 1\n"
    "    .word .LscriptCall_40DC @ case 2\n"
    "    .word .LscriptCall_40E0 @ case 3\n"
    "    .word .LscriptCall_40E4 @ case 4\n"
    ".LscriptCall_40D4:\n"
    "    movs r6, #9\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_40D8:\n"
    "    movs r6, #0xa\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_40DC:\n"
    "    movs r6, #0xb\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_40E0:\n"
    "    movs r6, #0xc\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_40E4:\n"
    "    movs r6, #0xf\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_40E8:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LscriptCall_4104 @ =0x00001BD8\n"
    "    adds r0, r0, r4\n"
    "    movs r1, #0\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #8\n"
    "    b .LscriptCall_42C6\n"
    "    .align 2, 0\n"
    ".LscriptCall_4104: .word 0x00001BD8\n"
    ".LscriptCall_4108:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x10\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_4154\n"
    "    mov r0, sl\n"
    "    subs r0, #0xb\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_4140\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_4128 @ =.LscriptCall_412C\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_4128: .word .LscriptCall_412C\n"
    ".LscriptCall_412C: @ jump table\n"
    "    .word .LscriptCall_4140 @ case 0\n"
    "    .word .LscriptCall_4144 @ case 1\n"
    "    .word .LscriptCall_4148 @ case 2\n"
    "    .word .LscriptCall_414C @ case 3\n"
    "    .word .LscriptCall_4150 @ case 4\n"
    ".LscriptCall_4140:\n"
    "    movs r6, #0x11\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4144:\n"
    "    movs r6, #0x12\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4148:\n"
    "    movs r6, #0x13\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_414C:\n"
    "    movs r6, #0x14\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4150:\n"
    "    movs r6, #0x17\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4154:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LscriptCall_4170 @ =0x00001BD8\n"
    "    adds r0, r0, r1\n"
    "    movs r1, #2\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x10\n"
    "    b .LscriptCall_42C6\n"
    "    .align 2, 0\n"
    ".LscriptCall_4170: .word 0x00001BD8\n"
    ".LscriptCall_4174:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x18\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_41C0\n"
    "    mov r0, sl\n"
    "    subs r0, #0x10\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_41AC\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_4194 @ =.LscriptCall_4198\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_4194: .word .LscriptCall_4198\n"
    ".LscriptCall_4198: @ jump table\n"
    "    .word .LscriptCall_41AC @ case 0\n"
    "    .word .LscriptCall_41B0 @ case 1\n"
    "    .word .LscriptCall_41B4 @ case 2\n"
    "    .word .LscriptCall_41B8 @ case 3\n"
    "    .word .LscriptCall_41BC @ case 4\n"
    ".LscriptCall_41AC:\n"
    "    movs r6, #0x19\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_41B0:\n"
    "    movs r6, #0x1a\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_41B4:\n"
    "    movs r6, #0x1b\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_41B8:\n"
    "    movs r6, #0x1c\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_41BC:\n"
    "    movs r6, #0x1f\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_41C0:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_41DC @ =0x00001BD8\n"
    "    adds r0, r0, r3\n"
    "    movs r1, #3\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x18\n"
    "    b .LscriptCall_42C6\n"
    "    .align 2, 0\n"
    ".LscriptCall_41DC: .word 0x00001BD8\n"
    ".LscriptCall_41E0:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x20\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_422C\n"
    "    mov r0, sl\n"
    "    subs r0, #0x15\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_4218\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_4200 @ =.LscriptCall_4204\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_4200: .word .LscriptCall_4204\n"
    ".LscriptCall_4204: @ jump table\n"
    "    .word .LscriptCall_4218 @ case 0\n"
    "    .word .LscriptCall_421C @ case 1\n"
    "    .word .LscriptCall_4220 @ case 2\n"
    "    .word .LscriptCall_4224 @ case 3\n"
    "    .word .LscriptCall_4228 @ case 4\n"
    ".LscriptCall_4218:\n"
    "    movs r6, #0x21\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_421C:\n"
    "    movs r6, #0x22\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4220:\n"
    "    movs r6, #0x23\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4224:\n"
    "    movs r6, #0x24\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4228:\n"
    "    movs r6, #0x27\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_422C:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_4248 @ =0x00001BD8\n"
    "    adds r0, r0, r6\n"
    "    movs r1, #4\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x20\n"
    "    b .LscriptCall_42C6\n"
    "    .align 2, 0\n"
    ".LscriptCall_4248: .word 0x00001BD8\n"
    ".LscriptCall_424C:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x28\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_4298\n"
    "    mov r0, sl\n"
    "    subs r0, #0x1a\n"
    "    cmp r0, #4\n"
    "    bhi .LscriptCall_4284\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_426C @ =.LscriptCall_4270\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_426C: .word .LscriptCall_4270\n"
    ".LscriptCall_4270: @ jump table\n"
    "    .word .LscriptCall_4284 @ case 0\n"
    "    .word .LscriptCall_4288 @ case 1\n"
    "    .word .LscriptCall_428C @ case 2\n"
    "    .word .LscriptCall_4290 @ case 3\n"
    "    .word .LscriptCall_4294 @ case 4\n"
    ".LscriptCall_4284:\n"
    "    movs r6, #0x29\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4288:\n"
    "    movs r6, #0x2a\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_428C:\n"
    "    movs r6, #0x2b\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4290:\n"
    "    movs r6, #0x2c\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4294:\n"
    "    movs r6, #0x2f\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_4298:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_42B4 @ =0x00001BD8\n"
    "    adds r0, r0, r2\n"
    "    movs r1, #5\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x28\n"
    "    b .LscriptCall_42C6\n"
    "    .align 2, 0\n"
    ".LscriptCall_42B4: .word 0x00001BD8\n"
    ".LscriptCall_42B8:\n"
    "    movs r7, #0x2c\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_42BC:\n"
    "    movs r7, #0x2d\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_42C0:\n"
    "    movs r7, #0x2e\n"
    "    b .LscriptCall_42C6\n"
    ".LscriptCall_42C4:\n"
    "    movs r7, #0x2f\n"
    ".LscriptCall_42C6:\n"
    "    movs r3, #3\n"
    "    mov sb, r3\n"
    "    movs r4, #0\n"
    "    mov r8, r4\n"
    "    cmp r6, #0x51\n"
    "    bne .LscriptCall_42D4\n"
    "    b .LscriptCall_442A\n"
    ".LscriptCall_42D4:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_4314 @ =0x00001C34\n"
    "    adds r7, r0, r2\n"
    "    adds r0, r7, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_4318\n"
    "    add r4, sp, #0x30\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl __4ToolUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    movs r2, #1\n"
    "    bl __9ToolStackG4ToolUi\n"
    "    adds r0, r7, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    "    movs r3, #0\n"
    "    mov sb, r3\n"
    "    movs r4, #1\n"
    "    mov r8, r4\n"
    "    b .LscriptCall_439C\n"
    "    .align 2, 0\n"
    ".LscriptCall_4314: .word 0x00001C34\n"
    ".LscriptCall_4318:\n"
    "    movs r4, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x31\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, r6\n"
    "    bne .LscriptCall_433C\n"
    "    adds r0, r7, #0\n"
    "    bl GetAmount__C9ToolStack\n"
    "    cmp r0, #0x62\n"
    "    bhi .LscriptCall_433C\n"
    "    movs r4, #1\n"
    ".LscriptCall_433C:\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_4352\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #1\n"
    "    bl AddAmount__9ToolStackUi\n"
    "    movs r6, #0\n"
    "    mov sb, r6\n"
    "    movs r0, #1\n"
    "    mov r8, r0\n"
    "    b .LscriptCall_439C\n"
    ".LscriptCall_4352:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r5, r1\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LscriptCall_4374 @ =0x00001C38\n"
    "    adds r0, r0, r2\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOfTool__8RucksackUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4378\n"
    "    movs r3, #1\n"
    "    mov sb, r3\n"
    "    mov r8, r3\n"
    "    b .LscriptCall_439C\n"
    "    .align 2, 0\n"
    ".LscriptCall_4374: .word 0x00001C38\n"
    ".LscriptCall_4378:\n"
    "    ldr r0, [r4]\n"
    "    movs r4, #0xe0\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r0, r4\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOf__9ToolChestUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4394\n"
    "    movs r6, #2\n"
    "    mov sb, r6\n"
    "    movs r0, #1\n"
    "    mov r8, r0\n"
    ".LscriptCall_4394:\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_439C\n"
    "    b .LscriptCall_44BC\n"
    ".LscriptCall_439C:\n"
    "    mov r0, sl\n"
    "    subs r0, #5\n"
    "    cmp r0, #0x19\n"
    "    bls .LscriptCall_43A6\n"
    "    b .LscriptCall_44A6\n"
    ".LscriptCall_43A6:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LscriptCall_43B0 @ =.LscriptCall_43B4\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_43B0: .word .LscriptCall_43B4\n"
    ".LscriptCall_43B4: @ jump table\n"
    "    .word .LscriptCall_441C @ case 0\n"
    "    .word .LscriptCall_44A6 @ case 1\n"
    "    .word .LscriptCall_44A6 @ case 2\n"
    "    .word .LscriptCall_44A6 @ case 3\n"
    "    .word .LscriptCall_44A6 @ case 4\n"
    "    .word .LscriptCall_441C @ case 5\n"
    "    .word .LscriptCall_44A6 @ case 6\n"
    "    .word .LscriptCall_44A6 @ case 7\n"
    "    .word .LscriptCall_44A6 @ case 8\n"
    "    .word .LscriptCall_44A6 @ case 9\n"
    "    .word .LscriptCall_441C @ case 10\n"
    "    .word .LscriptCall_44A6 @ case 11\n"
    "    .word .LscriptCall_44A6 @ case 12\n"
    "    .word .LscriptCall_44A6 @ case 13\n"
    "    .word .LscriptCall_44A6 @ case 14\n"
    "    .word .LscriptCall_441C @ case 15\n"
    "    .word .LscriptCall_44A6 @ case 16\n"
    "    .word .LscriptCall_44A6 @ case 17\n"
    "    .word .LscriptCall_44A6 @ case 18\n"
    "    .word .LscriptCall_44A6 @ case 19\n"
    "    .word .LscriptCall_441C @ case 20\n"
    "    .word .LscriptCall_44A6 @ case 21\n"
    "    .word .LscriptCall_44A6 @ case 22\n"
    "    .word .LscriptCall_44A6 @ case 23\n"
    "    .word .LscriptCall_44A6 @ case 24\n"
    "    .word .LscriptCall_441C @ case 25\n"
    ".LscriptCall_441C:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    bl MarkMythicToolObtained__18GameStateSaveImage\n"
    "    b .LscriptCall_44A6\n"
    ".LscriptCall_442A:\n"
    "    cmp r7, #0x5f\n"
    "    beq .LscriptCall_44A2\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LscriptCall_4460 @ =0x00001C2C\n"
    "    adds r6, r0, r1\n"
    "    adds r0, r6, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_4464\n"
    "    mov r4, sp\n"
    "    adds r4, #0x32\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r7, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    adds r0, r6, #0\n"
    "    bl SetHeldArticle\n"
    "    movs r2, #0\n"
    "    mov sb, r2\n"
    "    b .LscriptCall_44AC\n"
    "    .align 2, 0\n"
    ".LscriptCall_4460: .word 0x00001C2C\n"
    ".LscriptCall_4464:\n"
    "    ldr r0, [r4]\n"
    "    ldr r3, .LscriptCall_447C @ =0x00001C38\n"
    "    adds r0, r0, r3\n"
    "    adds r1, r7, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOfArticle__8RucksackUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4480\n"
    "    movs r4, #1\n"
    "    mov sb, r4\n"
    "    b .LscriptCall_44AC\n"
    "    .align 2, 0\n"
    ".LscriptCall_447C: .word 0x00001C38\n"
    ".LscriptCall_4480:\n"
    "    ldr r0, [r4]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl GetShelf__9FarmHouse\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_44A6\n"
    "    adds r1, r7, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOf__5ShelfUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_44A6\n"
    "    movs r0, #2\n"
    "    mov sb, r0\n"
    "    b .LscriptCall_44AC\n"
    ".LscriptCall_44A2:\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    ".LscriptCall_44A6:\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_44BC\n"
    ".LscriptCall_44AC:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LscriptCall_44DC @ =0x00001DAC\n"
    "    adds r0, r0, r4\n"
    "    bl CollectOrder__7Saibara\n"
    ".LscriptCall_44BC:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_44D0\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_44D0:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    mov r2, sb\n"
    "    str r2, [r0]\n"
    "    bl .LscriptCall_5BE2\n"
    "    .align 2, 0\n"
    ".LscriptCall_44DC: .word 0x00001DAC\n"
    ".LscriptCall_44E0:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r4, r5, r6\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_44FC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_44FC:\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_450E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_450E:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    bne .LscriptCall_451E\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_451E:\n"
    "    lsls r3, r3, #0x18\n"
    "    lsrs r3, r3, #0x18\n"
    "    lsls r2, r2, #0x18\n"
    "    lsrs r2, r2, #0x18\n"
    "    add r1, sp, #0x34\n"
    "    movs r0, #0x1f\n"
    "    ands r3, r0\n"
    "    ldrb r4, [r1]\n"
    "    subs r0, #0x3f\n"
    "    ands r0, r4\n"
    "    orrs r0, r3\n"
    "    strb r0, [r1]\n"
    "    movs r0, #0x3f\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #5\n"
    "    ldrh r3, [r1]\n"
    "    ldr r0, .LscriptCall_4550 @ =0xFFFFF81F\n"
    "    ands r0, r3\n"
    "    orrs r0, r2\n"
    "    strh r0, [r1]\n"
    "    adds r0, r5, #0\n"
    "    bl SetGameTime__9GameSceneRC8GameTime\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_4550: .word 0xFFFFF81F\n"
    ".LscriptCall_4554:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_4570\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4570:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl IsLetterWaiting__C11FarmMailboxUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_458A:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_45A6\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_45A6:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl HasReceivedLetter__C11FarmMailboxUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_45C0:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_45D6\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_45D6:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl DeliverLetter__11FarmMailboxUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_45EC:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_4602\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_4602:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl MarkLetterRead__11FarmMailboxUi\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4618:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0x80\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r0, r4\n"
    "    bl GetWaitingLetterCount__C11FarmMailbox\n"
    "    bl .LscriptCall_5BCA\n"
    ".LscriptCall_462E:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetSavedLetterCount__C11FarmMailbox\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_4650:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r6, r5, r4\n"
    "    ldr r0, [r6]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4660\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4660:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl GetUpgradeLevel__C9FarmHouse\n"
    "    ldr r2, [r6]\n"
    "    ldr r1, .LscriptCall_469C @ =gFarmHouseBedXPositions\n"
    "    lsls r0, r0, #1\n"
    "    adds r0, r0, r1\n"
    "    ldrh r4, [r0]\n"
    "    adds r0, r2, #0\n"
    "    movs r1, #0x1d\n"
    "    adds r2, r4, #0\n"
    "    movs r3, #0x70\n"
    "    bl ChangeMap__9GameSceneUiii\n"
    "    ldr r0, [r6]\n"
    "    movs r1, #2\n"
    "    str r1, [sp]\n"
    "    movs r1, #0\n"
    "    adds r2, r4, #0\n"
    "    movs r3, #0x70\n"
    "    bl SetEntityPosition__9GameSceneUiiiUi\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_469C: .word gFarmHouseBedXPositions\n"
    ".LscriptCall_46A0:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_46BC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_46BC:\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_46CE\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_46CE:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_46E0\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_46E0:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r2, [r0]\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_46F0\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_46F0:\n"
    "    lsls r0, r6, #5\n"
    "    orrs r1, r0\n"
    "    lsls r0, r7, #0xa\n"
    "    orrs r1, r0\n"
    "    adds r0, r2, #0\n"
    "    bl FlashScreenColor__9GameSceneUi\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_4702:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    bl IsPlayerHoldingTool__9GameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    bl .LscriptCall_5BCC\n"
    ".LscriptCall_4716:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4732\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4732:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4744\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4744:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4754\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4754:\n"
    "    bl GenerateMineFloorLayout\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_475C:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_476C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_476C:\n"
    "    bl RebuildMapEntitiesForNewDay__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4774:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_4790\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4790:\n"
    "    adds r0, r5, #0\n"
    "    bl CanStoreScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_479E:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_47BA\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_47BA:\n"
    "    adds r0, r5, #0\n"
    "    bl CanStoreScriptFood\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_47C8:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_47E4\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_47E4:\n"
    "    adds r0, r5, #0\n"
    "    bl CanStoreScriptArticle\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_47F2:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_480E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_480E:\n"
    "    adds r0, r5, #0\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_481C:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_4838\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4838:\n"
    "    adds r0, r5, #0\n"
    "    bl HasScriptFood\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4846:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_4862\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4862:\n"
    "    adds r0, r5, #0\n"
    "    bl HasScriptArticle\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4870:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_4884 @ =0x000034C5\n"
    "    adds r0, r0, r3\n"
    "    movs r1, #1\n"
    "    strb r1, [r0]\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_4884: .word 0x000034C5\n"
    ".LscriptCall_4888:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_48A4\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_48A4:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r5, r5, r1\n"
    "    ldr r0, [r5]\n"
    "    adds r0, #0x54\n"
    "    adds r1, r7, #0\n"
    "    bl IsDisplayEnabled__C11ShippingBini\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_48C0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_48C0:\n"
    "    ldr r0, [r5]\n"
    "    adds r0, #0x54\n"
    "    adds r1, r7, #0\n"
    "    bl GetAmountShipped__C11ShippingBini\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_48D0:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl CountCows__C4Barn\n"
    "    bl .LscriptCall_5BCA\n"
    ".LscriptCall_48E6:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xbe\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl CountSheeps__C4Barn\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_4908:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0x82\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r0, r6\n"
    "    bl CountChickens__C4Coop\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_492A:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_4954 @ =0x00001BD8\n"
    "    adds r0, r0, r2\n"
    "    bl MarkShippingBasketOwned__6Farmer\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_494A\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_494A:\n"
    "    bl GivePlayerBasket__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_4954: .word 0x00001BD8\n"
    ".LscriptCall_4958:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LscriptCall_497C @ =0x00001BD8\n"
    "    adds r0, r0, r6\n"
    "    bl HasShippingBasket__C6Farmer\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    "    .align 2, 0\n"
    ".LscriptCall_497C: .word 0x00001BD8\n"
    ".LscriptCall_4980:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_4994 @ =0x00001C38\n"
    "    adds r0, r0, r2\n"
    "    bl Upgrade__8Rucksack\n"
    "    bl .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_4994: .word 0x00001C38\n"
    ".LscriptCall_4998:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LscriptCall_49AC @ =0x00001C38\n"
    "    adds r0, r0, r4\n"
    "    bl GetUpgradeLevel__C8Rucksack\n"
    "    bl .LscriptCall_5BCA\n"
    "    .align 2, 0\n"
    ".LscriptCall_49AC: .word 0x00001C38\n"
    ".LscriptCall_49B0:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_49CC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_49CC:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_49DE\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_49DE:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_49EE\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_49EE:\n"
    "    bl ChangePlayerStaminaAndFatigue__9GameSceneii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_49F6:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4A06\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4A06:\n"
    "    bl RefreshAllNpcSchedules__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4A0E:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4A2A\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4A2A:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4A3C\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4A3C:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    lsrs r1, r1, #0x1f\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LscriptCall_4A52\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4A52:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    bl .LscriptCall_541A\n"
    ".LscriptCall_4A5A:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r2, r5, r1\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4A78\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_4A78:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4A8C\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_4A8C:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4A9E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_4A9E:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4AB0\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_4AB0:\n"
    "    ldr r4, [r2]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_4AC2\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_4AC2:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4AD2\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4AD2:\n"
    "    mov r4, r8\n"
    "    str r4, [sp]\n"
    "    mov r6, sb\n"
    "    str r6, [sp, #4]\n"
    "    adds r2, r7, #0\n"
    "    bl CreateFarmHorse__9GameScene8MaryBool23MaryAnimalHorseAgeStage9MaryMapIdii\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4AE4:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4B00\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4B00:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4B12\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4B12:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4B22\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4B22:\n"
    "    bl RemoveFarmHorse__9GameScene8MaryBooli\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4B2A:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4B46\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4B46:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4B58\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4B58:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4B6A\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4B6A:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_4B7A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4B7A:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .LscriptCall_4B8A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4B8A:\n"
    "    adds r0, r1, #0\n"
    "    bl GetName__C6Animal\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_54AA\n"
    ".LscriptCall_4B96:\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4BA8\n"
    "    bl .LscriptCall_5BCC\n"
    ".LscriptCall_4BA8:\n"
    "    bl GetInteractingAnimalIndex__9GameScene\n"
    "    bl .LscriptCall_5BCA\n"
    ".LscriptCall_4BB0:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4BCC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4BCC:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4BDE\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4BDE:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_4BEE\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4BEE:\n"
    "    bl HasBeenTalkedTo__C6Animal\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4BFA:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4C16\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4C16:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4C28\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4C28:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4C36\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4C36:\n"
    "    bl SetTalkedTo__6Animal\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4C3E:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4C5A\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4C5A:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4C6C\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4C6C:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_4C7C\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4C7C:\n"
    "    bl GetAge__C6Animal\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4C86:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_4CA2\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4CA2:\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4CB4\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4CB4:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4CC6\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4CC6:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4CD4\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4CD4:\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4CDE:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4CFA\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4CFA:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4D0C\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4D0C:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_4D1C\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4D1C:\n"
    "    bl IsUnhappy__C9Livestock\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4D28:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4D44\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4D44:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4D56\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4D56:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_4D66\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4D66:\n"
    "    bl IsSick__C9Livestock\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4D72:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4D8E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4D8E:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4DA0\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4DA0:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_4DB0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4DB0:\n"
    "    bl IsPregnant__C10BarnAnimal\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4DBC:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4DD8\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4DD8:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4DEA\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4DEA:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_4DFA\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4DFA:\n"
    "    bl GetDaysPregnantHealthy__C10BarnAnimal\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4E04:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4E20\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4E20:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4E32\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4E32:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4E42\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4E42:\n"
    "    bl GetAffection__C6Animal\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4E4C:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r4, [r0]\n"
    "    adds r6, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4E6C\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_4E6C:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    add r0, r8\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4E7E\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_4E7E:\n"
    "    movs r7, #0\n"
    "    cmp r2, #4\n"
    "    bls .LscriptCall_4E86\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_4E86:\n"
    "    lsls r0, r2, #2\n"
    "    ldr r1, .LscriptCall_4E90 @ =.LscriptCall_4E94\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_4E90: .word .LscriptCall_4E94\n"
    ".LscriptCall_4E94: @ jump table\n"
    "    .word .LscriptCall_4EA8 @ case 0\n"
    "    .word .LscriptCall_4ED8 @ case 1\n"
    "    .word .LscriptCall_4EF8 @ case 2\n"
    "    .word .LscriptCall_4F18 @ case 3\n"
    "    .word .LscriptCall_4EC2 @ case 4\n"
    ".LscriptCall_4EA8:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4EBC\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_4EBC:\n"
    "    bl GetGrowthStage__C5Horse\n"
    "    b .LscriptCall_4F36\n"
    ".LscriptCall_4EC2:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_4ED4 @ =0x00001C70\n"
    "    adds r0, r0, r2\n"
    "    bl GetGrowthStage__C3Dog\n"
    "    b .LscriptCall_4F36\n"
    "    .align 2, 0\n"
    ".LscriptCall_4ED4: .word 0x00001C70\n"
    ".LscriptCall_4ED8:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xbe\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetCow__4BarnUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4EF2\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_4EF2:\n"
    "    bl GetGrowthStage__C3Cow\n"
    "    b .LscriptCall_4F36\n"
    ".LscriptCall_4EF8:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    adds r1, r4, #0\n"
    "    bl GetSheep__4BarnUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4F12\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_4F12:\n"
    "    bl GetGrowthStage__C5Sheep\n"
    "    b .LscriptCall_4F36\n"
    ".LscriptCall_4F18:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    adds r1, r4, #0\n"
    "    bl GetChicken__4CoopUi\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4F32\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_4F32:\n"
    "    bl GetGrowthStage__C7Chicken\n"
    ".LscriptCall_4F36:\n"
    "    adds r7, r0, #0\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_4F3A:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4F56\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4F56:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #2\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_4F68\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4F68:\n"
    "    bl IsSheared__C5Sheep\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_4F74:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_4F90\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4F90:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_4FA2\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_4FA2:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4FB2\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4FB2:\n"
    "    bl SetContestAnimal__9GameScene14MaryAnimalKind19MaryAnimalSlotIndex\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4FBA:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_4FD0\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_4FD0:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_4FE0\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4FE0:\n"
    "    bl ClearContestAnimal__9GameScene14MaryAnimalKind\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_4FE8:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5004\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_5004:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_501E\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetContestAnimalIndex__9GameScene14MaryAnimalKind\n"
    "    adds r2, r0, #0\n"
    "    bl .LscriptCall_588A\n"
    ".LscriptCall_501E:\n"
    "    ldr r3, [r4]\n"
    "    cmp r3, #0x63\n"
    "    bls .LscriptCall_5028\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5028:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r6, r0\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r4]\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5036:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    adds r6, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LscriptCall_5058\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_5058:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    add r0, r8\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_506A\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LscriptCall_506A:\n"
    "    movs r7, #0\n"
    "    cmp r2, #4\n"
    "    bhi .LscriptCall_5140\n"
    "    lsls r0, r2, #2\n"
    "    ldr r1, .LscriptCall_507C @ =.LscriptCall_5080\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".LscriptCall_507C: .word .LscriptCall_5080\n"
    ".LscriptCall_5080: @ jump table\n"
    "    .word .LscriptCall_5140 @ case 0\n"
    "    .word .LscriptCall_5094 @ case 1\n"
    "    .word .LscriptCall_50CE @ case 2\n"
    "    .word .LscriptCall_5108 @ case 3\n"
    "    .word .LscriptCall_5140 @ case 4\n"
    ".LscriptCall_5094:\n"
    "    movs r4, #0\n"
    "    movs r0, #0xd4\n"
    "    lsls r0, r0, #2\n"
    "    adds r5, r5, r0\n"
    "    b .LscriptCall_50BC\n"
    ".LscriptCall_509E:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xbe\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetCow__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_50BA\n"
    "    bl GetLifeState__C9Livestock\n"
    "    cmp r0, sb\n"
    "    bne .LscriptCall_50BA\n"
    "    adds r7, #1\n"
    ".LscriptCall_50BA:\n"
    "    adds r4, #1\n"
    ".LscriptCall_50BC:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xbe\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LscriptCall_509E\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_50CE:\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r5, r5, r3\n"
    "    b .LscriptCall_50F6\n"
    ".LscriptCall_50D8:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xbe\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetSheep__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_50F4\n"
    "    bl GetLifeState__C9Livestock\n"
    "    cmp r0, sb\n"
    "    bne .LscriptCall_50F4\n"
    "    adds r7, #1\n"
    ".LscriptCall_50F4:\n"
    "    adds r4, #1\n"
    ".LscriptCall_50F6:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xbe\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LscriptCall_50D8\n"
    "    b .LscriptCall_5140\n"
    ".LscriptCall_5108:\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r5, r5, r3\n"
    "    b .LscriptCall_5130\n"
    ".LscriptCall_5112:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetChicken__4CoopUi\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_512E\n"
    "    bl GetLifeState__C9Livestock\n"
    "    cmp r0, sb\n"
    "    bne .LscriptCall_512E\n"
    "    adds r7, #1\n"
    ".LscriptCall_512E:\n"
    "    adds r4, #1\n"
    ".LscriptCall_5130:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Coop\n"
    "    cmp r4, r0\n"
    "    blo .LscriptCall_5112\n"
    ".LscriptCall_5140:\n"
    "    ldr r1, [r6]\n"
    "    cmp r1, #0x63\n"
    "    bls .LscriptCall_514A\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_514A:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r7, [r0]\n"
    ".LscriptCall_5150:\n"
    "    adds r0, r1, #1\n"
    "    str r0, [r6]\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5158:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5168\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5168:\n"
    "    bl ShowLivestockNeglectDeathSummary\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5170:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5180\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5180:\n"
    "    bl RemoveLivestockDeadFromNeglect\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5188:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5198\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5198:\n"
    "    bl ShowNaturalLivestockDeathSummary\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_51A0:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_51B0\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_51B0:\n"
    "    bl RemoveNaturallyDeadLivestock\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_51B8:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_51C8\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_51C8:\n"
    "    bl ObtainPowerBerry__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_51D0:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_51E0\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_51E0:\n"
    "    bl ObtainMysticBerry__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_51E8:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_51FE\n"
    "    bl IsPlayerRidingHorse__9GameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    ".LscriptCall_51FE:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_520C:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5220\n"
    "    bl GetPresentedItemKind__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LscriptCall_5220:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_522E:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5242\n"
    "    bl GetPresentedItemId__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LscriptCall_5242:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_5250:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5264\n"
    "    bl IsPresentedItemGiftWrapped__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LscriptCall_5264:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_5272:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0x82\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r0, r6\n"
    "    bl GetIncubatorCapacity__C4Coop\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_5294:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_52B0\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_52B0:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x82\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl ShouldHatch__4CoopUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LscriptCall_588A\n"
    ".LscriptCall_52C8:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_52E4\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_52E4:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x82\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl AttemptHatch__4CoopUi\n"
    "    adds r1, r0, #0\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bhi .LscriptCall_5308\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    str r1, [r0]\n"
    "    adds r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_5308:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5318\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5318:\n"
    "    adds r1, #0x2e\n"
    "    bl RefreshEntity__9GameScene12MaryEntityId\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5322:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xbe\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    bl GetPregnancyStallCapacity__C4Barn\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LscriptCall_5BD6\n"
    ".LscriptCall_5344:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5360\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_5360:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl IsReadyToGiveBirth__C4BarnUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LscriptCall_588A\n"
    ".LscriptCall_5378:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5394\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_5394:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl AttemptBirth__4BarnUi\n"
    "    adds r1, r0, #0\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bhi .LscriptCall_53B8\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    str r1, [r0]\n"
    "    adds r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_53B8:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_53C8\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_53C8:\n"
    "    adds r1, #0x36\n"
    "    bl RefreshEntity__9GameScene12MaryEntityId\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_53D2:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_53F0\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_53F0:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r5, r5, r1\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xbe\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    mov r1, r8\n"
    "    bl GetCow__4BarnUi\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    beq .LscriptCall_5424\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LscriptCall_5414\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5414:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    movs r1, #1\n"
    ".LscriptCall_541A:\n"
    "    str r1, [r0]\n"
    "    adds r0, r2, #1\n"
    "    str r0, [r4]\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5424:\n"
    "    ldr r0, [r5]\n"
    "    movs r3, #0xbe\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    mov r1, r8\n"
    "    bl GetSheep__4BarnUi\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LscriptCall_543A\n"
    "    b .LscriptCall_588A\n"
    ".LscriptCall_543A:\n"
    "    ldr r1, [r4]\n"
    "    cmp r1, #0x63\n"
    "    bls .LscriptCall_5444\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5444:\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r6, r0\n"
    "    str r7, [r0]\n"
    "    b .LscriptCall_5898\n"
    ".LscriptCall_544C:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_545C\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_545C:\n"
    "    bl CreatePlayerChildEntity__9GameScene\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5464:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5474\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_5474:\n"
    "    bl DescendMineFloor\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_547C:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r6, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5492\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_5492:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .LscriptCall_54A2\n"
    "    bl .LscriptCall_5C96\n"
    ".LscriptCall_54A2:\n"
    "    adds r0, r4, #0\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldr r2, [r0]\n"
    ".LscriptCall_54AA:\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl TextVariableSetString__9GameSceneUiPCc\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_54B4:\n"
    "    movs r4, #0\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_54C8\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldrh r4, [r0, #4]\n"
    ".LscriptCall_54C8:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    b .LscriptCall_5BD6\n"
    ".LscriptCall_54D4:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_54E8\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldrb r4, [r0, #0x14]\n"
    ".LscriptCall_54E8:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    b .LscriptCall_5BD6\n"
    ".LscriptCall_54F4:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5508\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldrb r4, [r0, #0xd]\n"
    ".LscriptCall_5508:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    b .LscriptCall_5BD6\n"
    ".LscriptCall_5514:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_552A\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_552A:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_553A\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_553A:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LscriptCall_5550\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LscriptCall_5552\n"
    ".LscriptCall_5550:\n"
    "    ldr r1, .LscriptCall_555C @ =gText_ScriptEngineUi_Error\n"
    ".LscriptCall_5552:\n"
    "    adds r0, r2, #0\n"
    "    bl TalkTelevisionMessage__9GameScenePCc\n"
    "    bl .LscriptCall_1DAE\n"
    "    .align 2, 0\n"
    ".LscriptCall_555C: .word gText_ScriptEngineUi_Error\n"
    ".LscriptCall_5560:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    bl MarkMountainCottageOwned__18GameStateSaveImage\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_556E:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    bl MarkSeasideCottageOwned__18GameStateSaveImage\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_557C:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5592\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_5592:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_55A0\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_55A0:\n"
    "    bl OpenDoor__9GameScene13MaryDoorIndex\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_55A6:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_55BC\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_55BC:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_55CA\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_55CA:\n"
    "    bl CloseDoor__9GameScene13MaryDoorIndex\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_55D0:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_55EC\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_55EC:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xd2\n"
    "    lsls r3, r3, #6\n"
    "    adds r0, r0, r3\n"
    "    bl IsCursed__C15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LscriptCall_588A\n"
    ".LscriptCall_5604:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5620\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_5620:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xd2\n"
    "    lsls r3, r3, #6\n"
    "    adds r0, r0, r3\n"
    "    bl AdvanceEquippedDays__15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LscriptCall_588A\n"
    ".LscriptCall_5638:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5654\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_5654:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xd2\n"
    "    lsls r3, r3, #6\n"
    "    adds r0, r0, r3\n"
    "    bl AttemptChurchRemoval__15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LscriptCall_588A\n"
    ".LscriptCall_566C:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_567A\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_567A:\n"
    "    bl CreateNewYearSunriseEffect__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5680:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5690\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5690:\n"
    "    bl PlayNewYearSunriseEffect__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5698:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_56A6\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_56A6:\n"
    "    bl DestroyNewYearSunriseEffect__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_56AC:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_56BC\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_56BC:\n"
    "    bl PlayStarSparkleEffect__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_56C4:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_56D4\n"
    "    bl EnterHotSpringBathingState__9GameScene\n"
    ".LscriptCall_56D4:\n"
    "    movs r0, #2\n"
    "    b .LscriptCall_5C98\n"
    ".LscriptCall_56D8:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_56E6\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_56E6:\n"
    "    bl ExitHotSpringBathingState__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_56EC:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_56FA\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_56FA:\n"
    "    bl PreservePlayerLocationForNextDay__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5700:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_570E\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_570E:\n"
    "    bl ClearPreservedPlayerLocation__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5714:\n"
    "    movs r4, #0x1d\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5728\n"
    "    bl GetPreservedPlayerMapId__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LscriptCall_5728:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    b .LscriptCall_5BD6\n"
    ".LscriptCall_5734:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5744\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5744:\n"
    "    bl EatRandomMeal__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_574C:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_575A\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_575A:\n"
    "    bl PreparePlayerForScriptedAnimation__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5760:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5770\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5770:\n"
    "    bl RestorePlayerAfterScriptedAnimation__9GameScene\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5778:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r5, r3\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_5796\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_5796:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_57AA\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_57AA:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_57BC\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_57BC:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_57CE\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_57CE:\n"
    "    ldr r4, [r2]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_57E0\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_57E0:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_57EE\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_57EE:\n"
    "    mov r0, r8\n"
    "    str r0, [sp]\n"
    "    mov r2, sb\n"
    "    lsls r0, r2, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    str r0, [sp, #4]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    bl CreateEventIcon__9GameScene17MaryEventIconSlotii18MaryEventIconLayeri\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5806:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_581C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_581C:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_582A\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_582A:\n"
    "    bl RemoveEventIcon__9GameScene17MaryEventIconSlot\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5830:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r5, r5, r0\n"
    "    ldr r2, [r5]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_584C\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r5]\n"
    ".LscriptCall_584C:\n"
    "    mov r4, sp\n"
    "    adds r4, #0x36\n"
    "    adds r0, r4, #0\n"
    "    bl __4ToolUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C4Tool\n"
    "    b .LscriptCall_58CA\n"
    ".LscriptCall_585E:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_587A\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LscriptCall_587A:\n"
    "    add r0, sp, #0xc\n"
    "    bl __4FoodUi\n"
    "    add r0, sp, #0xc\n"
    "    bl GetIconId__C4Food\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    ".LscriptCall_588A:\n"
    "    ldr r1, [r4]\n"
    "    cmp r1, #0x63\n"
    "    bls .LscriptCall_5892\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5892:\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r6, r0\n"
    "    str r2, [r0]\n"
    ".LscriptCall_5898:\n"
    "    adds r0, r1, #1\n"
    "    str r0, [r4]\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_589E:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r5, r5, r2\n"
    "    ldr r2, [r5]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_58BA\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r5]\n"
    ".LscriptCall_58BA:\n"
    "    mov r4, sp\n"
    "    adds r4, #0x37\n"
    "    adds r0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C7Article\n"
    ".LscriptCall_58CA:\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r1, [r5]\n"
    "    cmp r1, #0x63\n"
    "    bls .LscriptCall_58D6\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_58D6:\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r6, r0\n"
    "    str r2, [r0]\n"
    "    adds r0, r1, #1\n"
    "    str r0, [r5]\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_58E2:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_58F8\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_58F8:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5906\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5906:\n"
    "    rsbs r1, r3, #0\n"
    "    orrs r1, r3\n"
    "    lsrs r1, r1, #0x1f\n"
    "    bl SetPlayerActorUpdateSuspended__9GameScene8MaryBool\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5912:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r0, [r0, #0x20]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_592A\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_592A:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LscriptCall_5980 @ =0x00001C2C\n"
    "    adds r4, r0, r2\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_596E\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #1\n"
    "    bne .LscriptCall_596E\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    add r1, sp, #0x38\n"
    "    strb r0, [r1]\n"
    "    adds r0, r1, #0\n"
    "    bl GetId__C7Article\n"
    "    movs r1, #0\n"
    "    cmp r0, r8\n"
    "    bne .LscriptCall_5964\n"
    "    movs r1, #1\n"
    ".LscriptCall_5964:\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_596E\n"
    "    adds r0, r4, #0\n"
    "    bl ClearHeldItem\n"
    ".LscriptCall_596E:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LscriptCall_5984 @ =0x00001C38\n"
    "    adds r7, r0, r4\n"
    "    movs r6, #0\n"
    "    b .LscriptCall_59D0\n"
    "    .align 2, 0\n"
    ".LscriptCall_5980: .word 0x00001C2C\n"
    ".LscriptCall_5984: .word 0x00001C38\n"
    ".LscriptCall_5988:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    adds r4, r0, #0\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_59CE\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp r0, #1\n"
    "    bne .LscriptCall_59CE\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    mov r1, sp\n"
    "    adds r1, #0x39\n"
    "    strb r0, [r1]\n"
    "    adds r0, r1, #0\n"
    "    bl GetId__C7Article\n"
    "    movs r1, #0\n"
    "    cmp r0, r8\n"
    "    bne .LscriptCall_59C0\n"
    "    movs r1, #1\n"
    ".LscriptCall_59C0:\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_59CE\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItem\n"
    "    ldr r0, [sp, #0xc]\n"
    "    str r0, [r4]\n"
    ".LscriptCall_59CE:\n"
    "    adds r6, #1\n"
    ".LscriptCall_59D0:\n"
    "    adds r0, r7, #0\n"
    "    bl GetSize__C8Rucksack\n"
    "    cmp r6, r0\n"
    "    blo .LscriptCall_5988\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r4, r5, r6\n"
    "    ldr r0, [r4]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl GetShelf__9FarmHouse\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_59F2\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_59F2:\n"
    "    ldr r0, [r4]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl GetShelf__9FarmHouse\n"
    "    adds r7, r0, #0\n"
    "    movs r5, #0\n"
    ".LscriptCall_5A02:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r5, #0\n"
    "    bl GetArticleStackAt__5ShelfUi\n"
    "    adds r4, r0, #0\n"
    "    adds r6, r4, #0\n"
    "    bl IsEmpty__C12ArticleStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5A46\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C12ArticleStack\n"
    "    mov r1, sp\n"
    "    adds r1, #0x3a\n"
    "    strb r0, [r1]\n"
    "    adds r0, r1, #0\n"
    "    bl GetId__C7Article\n"
    "    movs r1, #0\n"
    "    cmp r0, r8\n"
    "    bne .LscriptCall_5A32\n"
    "    movs r1, #1\n"
    ".LscriptCall_5A32:\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_5A46\n"
    "    add r0, sp, #0xc\n"
    "    bl __12ArticleStack\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    ".LscriptCall_5A46:\n"
    "    adds r5, #1\n"
    "    cmp r5, #0x3f\n"
    "    bls .LscriptCall_5A02\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5A4E:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r7, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5A64\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LscriptCall_5A64:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r4, r5, r6\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LscriptCall_5A9C @ =0x00001C70\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    "    ldr r0, [r4]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5A90\n"
    "    ldr r0, [r4]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    ".LscriptCall_5A90:\n"
    "    ldr r0, [r4]\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #3\n"
    "    adds r6, r0, r2\n"
    "    movs r4, #0\n"
    "    b .LscriptCall_5AB4\n"
    "    .align 2, 0\n"
    ".LscriptCall_5A9C: .word 0x00001C70\n"
    ".LscriptCall_5AA0:\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl GetChicken__4CoopUi\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5AB2\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    ".LscriptCall_5AB2:\n"
    "    adds r4, #1\n"
    ".LscriptCall_5AB4:\n"
    "    adds r0, r6, #0\n"
    "    bl GetCapacity__C4Coop\n"
    "    cmp r4, r0\n"
    "    blo .LscriptCall_5AA0\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xbe\n"
    "    lsls r4, r4, #3\n"
    "    adds r5, r0, r4\n"
    "    movs r4, #0\n"
    "    b .LscriptCall_5AE4\n"
    ".LscriptCall_5AD0:\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl GetBarnAnimal__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5AE2\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    ".LscriptCall_5AE2:\n"
    "    adds r4, #1\n"
    ".LscriptCall_5AE4:\n"
    "    adds r0, r5, #0\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LscriptCall_5AD0\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5AF0:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5AFE\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5AFE:\n"
    "    bl CureAllSickLivestock__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5B04:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_5B22\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_5B22:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_5B34\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_5B34:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LscriptCall_5B46\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_5B46:\n"
    "    ldr r4, [r2]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LscriptCall_5B58\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r2]\n"
    ".LscriptCall_5B58:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LscriptCall_5B66\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5B66:\n"
    "    mov r2, r8\n"
    "    str r2, [sp]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #4]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    bl RelocateEntityToMap__9GameSceneiUiiiUi\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5B7A:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5B90\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_5B90:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5BA0\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5BA0:\n"
    "    bl ShowPlayerHoldingTool__9GameScene14MaryItemToolId\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5BA8:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LscriptCall_5C96\n"
    "    bl FadeOutBackgroundMusic__9GameScene\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5BBA:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LscriptCall_5BE8 @ =0x00002214\n"
    "    adds r0, r0, r3\n"
    "    bl CountLearnedRecipes__C22CookingRecipeInventory\n"
    ".LscriptCall_5BCA:\n"
    "    adds r4, r0, #0\n"
    ".LscriptCall_5BCC:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    ".LscriptCall_5BD6:\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bhi .LscriptCall_5C96\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r4, [r0]\n"
    ".LscriptCall_5BE2:\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r1]\n"
    "    b .LscriptCall_5C96\n"
    "    .align 2, 0\n"
    ".LscriptCall_5BE8: .word 0x00002214\n"
    ".LscriptCall_5BEC:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5C02\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_5C02:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LscriptCall_5C12\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5C12:\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #0x10\n"
    "    bl BeginHoldingActorGraphic__9GameScene15MaryAnimationId\n"
    "    bl .LscriptCall_1DAE\n"
    ".LscriptCall_5C1E:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r3, #0xd6\n"
    "    lsls r3, r3, #2\n"
    "    adds r1, r5, r3\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bhi .LscriptCall_5C96\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r1]\n"
    ".LscriptCall_5C3A:\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r2]\n"
    "    b .LscriptCall_5C96\n"
    ".LscriptCall_5C42:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5C5E\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_5C5E:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LscriptCall_5C70\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LscriptCall_5C70:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    beq .LscriptCall_5C96\n"
    "    mov r4, sp\n"
    "    adds r4, #0x3b\n"
    "    adds r0, r4, #0\n"
    "    bl __7ProductUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetName__C7Product\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r6, #0\n"
    "    bl TextVariableSetString__9GameSceneUiPCc\n"
    ".LscriptCall_5C96:\n"
    "    movs r0, #0\n"
    ".LscriptCall_5C98:\n"
    "    add sp, #0x40\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
);

#include "game_state_types.hh"
#include "game_scene.hh"
#include "game_scene_controller.hh"
#include "child.hh"

extern "C" u32 GetScriptDaysSinceFinalRomanceEvent(ScriptEngine * engine, u32 character_id, bool rival)
{
    Bachelorette * candidate = engine->save->npcs.GetBachelorette(character_id);
    if (candidate == nullptr)
        return 0;
    if (!rival)
    {
        if (candidate->GetPlayerEventCount() == 5)
            return candidate->GetDaysSincePlayerEvent_bugged();
    }
    else if (candidate->GetRivalEventCount() == 4)
        return candidate->GetDaysSinceRivalEvent();
    return 0;
}

extern "C" u32 GetScriptRomanceEventProgress(ScriptEngine * engine, u16 event_id,
    u32 character_id, u32 required_count, bool rival)
{
    if (engine->save->event_state.IsActiveRomanceEvent(event_id))
        return 1;
    Bachelorette * candidate = engine->save->npcs.GetBachelorette(character_id);
    if (candidate == nullptr)
        return 0;
    u32 count = !rival ? candidate->GetPlayerEventCount() : candidate->GetRivalEventCount();
    if (count >= required_count)
        return 2;
    return 0;
}

// The JP routine misses the engaged candidate and does not retry all birthday exclusions.
asm_unified(
#if defined(REGION_JP) && !defined(BUGFIX)
    "    thumb_func_start UpdateScriptRomanceEvent\n"
    "UpdateScriptRomanceEvent:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, r9\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #28\n"
    "    mov sl, r0\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #60]\n"
    "    mov r9, r0\n"
    "    add r0, sp, #64\n"
    "    lsls r1, r1, #16\n"
    "    lsrs r1, r1, #16\n"
    "    mov r8, r1\n"
    "    ldrb r6, [r0, #0]\n"
    "    movs r0, #212\n"
    "    lsls r0, r0, #2\n"
    "    add r0, sl\n"
    "    ldr r0, [r0, #0]\n"
    "    ldr r1, .Lromance04C\n"
    "    adds r7, r0, r1\n"
    "    ldr r1, .Lromance050\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r2, #0\n"
    "    bl GetBachelorette__13NpcCollectionUi\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #0\n"
    "    bne .Lromance03C\n"
    "    b .Lromance470\n"
    ".Lromance03C:\n"
    "    cmp r5, #1\n"
    "    beq .Lromance074\n"
    "    cmp r5, #1\n"
    "    bgt .Lromance054\n"
    "    cmp r5, #0\n"
    "    beq .Lromance05A\n"
    "    b .Lromance470\n"
    "    .align 2, 0\n"
    ".Lromance04C: .word 0x0000214C\n"
    ".Lromance050: .word 0x00001CD4\n"
    ".Lromance054:\n"
    "    cmp r5, #2\n"
    "    beq .Lromance0A8\n"
    "    b .Lromance470\n"
    ".Lromance05A:\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    bne .Lromance06A\n"
    "    b .Lromance470\n"
    ".Lromance06A:\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    bl ClearActiveRomanceEvent__14GameEventStateUs\n"
    "    b .Lromance470\n"
    ".Lromance074:\n"
    "    cmp r6, #0\n"
    "    bne .Lromance080\n"
    "    adds r0, r4, #0\n"
    "    bl GetPlayerEventCount__C12Bachelorette\n"
    "    b .Lromance086\n"
    ".Lromance080:\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    ".Lromance086:\n"
    "    cmp r0, r9\n"
    "    bcc .Lromance08C\n"
    "    b .Lromance470\n"
    ".Lromance08C:\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    bl SetActiveRomanceEvent__14GameEventStateUs\n"
    "    b .Lromance470\n"
    ".Lromance096:\n"
    "    cmp r6, #0\n"
    "    bne .Lromance0A2\n"
    "    adds r0, r4, #0\n"
    "    bl PlayerEventUpdate__12Bachelorette\n"
    "    b .Lromance0A8\n"
    ".Lromance0A2:\n"
    "    adds r0, r4, #0\n"
    "    bl RivalEventUpdate__12Bachelorette\n"
    ".Lromance0A8:\n"
    "    cmp r6, #0\n"
    "    bne .Lromance0B4\n"
    "    adds r0, r4, #0\n"
    "    bl GetPlayerEventCount__C12Bachelorette\n"
    "    b .Lromance0BA\n"
    ".Lromance0B4:\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C12Bachelorette\n"
    ".Lromance0BA:\n"
    "    cmp r0, r9\n"
    "    bcc .Lromance096\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    beq .Lromance0D4\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    bl ClearActiveRomanceEvent__14GameEventStateUs\n"
    ".Lromance0D4:\n"
    "    cmp r6, #0\n"
    "    beq .Lromance0DA\n"
    "    b .Lromance470\n"
    ".Lromance0DA:\n"
    "    adds r0, r4, #0\n"
    "    bl GetPlayerEventCount__C12Bachelorette\n"
    "    cmp r0, #5\n"
    "    beq .Lromance0E6\n"
    "    b .Lromance470\n"
    ".Lromance0E6:\n"
    "    movs r0, #212\n"
    "    lsls r0, r0, #2\n"
    "    add r0, sl\n"
    "    ldr r5, [r0, #0]\n"
    "    ldrb r4, [r5, #17]\n"
    "    movs r2, #0\n"
    "    lsls r0, r4, #25\n"
    "    lsrs r0, r0, #27\n"
    "    adds r3, r0, #7\n"
    "    cmp r3, #29\n"
    "    bls .Lromance100\n"
    "    movs r2, #1\n"
    "    subs r3, #30\n"
    ".Lromance100:\n"
    "    lsls r0, r4, #30\n"
    "    lsrs r0, r0, #30\n"
    "    movs r1, #4\n"
    "    negs r1, r1\n"
    "    adds r0, r0, r2\n"
    "    movs r2, #3\n"
    "    ands r0, r2\n"
    "    ands r1, r4\n"
    "    orrs r1, r0\n"
    "    movs r0, #31\n"
    "    ands r3, r0\n"
    "    lsls r2, r3, #2\n"
    "    movs r0, #125\n"
    "    negs r0, r0\n"
    "    ands r1, r0\n"
    "    orrs r1, r2\n"
    "    mov r2, sp\n"
    "    adds r2, #2\n"
    "    strb r1, [r2, #0]\n"
    "    ldrb r3, [r5, #16]\n"
    "    mov r0, sp\n"
    "    strb r3, [r0, #0]\n"
    "    ldrb r0, [r5, #17]\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    adds r7, r2, #0\n"
    "    cmp r0, #3\n"
    "    bne .Lromance174\n"
    "    ldrb r0, [r7, #0]\n"
    "    lsls r0, r0, #30\n"
    "    cmp r0, #0\n"
    "    bne .Lromance174\n"
    "    mov r4, sp\n"
    "    lsls r0, r3, #29\n"
    "    lsrs r0, r0, #29\n"
    "    adds r2, r0, #1\n"
    "    cmp r2, #6\n"
    "    bls .Lromance164\n"
    "    movs r2, #0\n"
    "    lsls r0, r3, #24\n"
    "    lsrs r0, r0, #27\n"
    "    cmp r0, #28\n"
    "    bhi .Lromance164\n"
    "    adds r0, #1\n"
    "    lsls r0, r0, #3\n"
    "    movs r1, #7\n"
    "    ands r1, r3\n"
    "    orrs r1, r0\n"
    "    mov r0, sp\n"
    "    strb r1, [r0, #0]\n"
    ".Lromance164:\n"
    "    movs r0, #7\n"
    "    ands r2, r0\n"
    "    ldrb r1, [r4, #0]\n"
    "    movs r0, #8\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r4, #0]\n"
    ".Lromance174:\n"
    "    movs r4, #212\n"
    "    lsls r4, r4, #2\n"
    "    add r4, sl\n"
    "    ldr r0, [r4, #0]\n"
    "    ldr r5, .Lromance480\n"
    "    adds r6, r0, r5\n"
    "    adds r0, r6, #0\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    adds r5, r0, #0\n"
    "    cmp r5, #0\n"
    "    beq .Lromance24E\n"
    "    ldr r0, [r4, #0]\n"
    "    ldr r1, .Lromance484\n"
    "    adds r0, r0, r1\n"
    "    bl GetBirthday__C6Farmer\n"
    "    mov r2, sp\n"
    "    adds r2, #1\n"
    "    strb r0, [r2, #0]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r5, #0\n"
    "    bl GetCharacterBirthday__C13NpcCollectionUiRC8GameDate\n"
    "    movs r3, #0\n"
    "    ldrb r4, [r7, #0]\n"
    "    movs r1, #127\n"
    "    adds r2, r1, #0\n"
    "    ands r2, r4\n"
    "    ands r1, r0\n"
    "    cmp r2, r1\n"
    "    bne .Lromance1B6\n"
    "    movs r3, #1\n"
    ".Lromance1B6:\n"
    "    cmp r3, #0\n"
    "    beq .Lromance24E\n"
    "    lsls r0, r4, #30\n"
    "    lsrs r5, r0, #30\n"
    "    lsls r0, r4, #25\n"
    "    lsrs r2, r0, #27\n"
    "    adds r2, #1\n"
    "    cmp r2, #30\n"
    "    bne .Lromance1F6\n"
    "    movs r3, #3\n"
    "    movs r2, #4\n"
    "    negs r2, r2\n"
    "    adds r0, r2, #0\n"
    "    mov r6, sp\n"
    "    ldrb r6, [r6, #12]\n"
    "    ands r0, r6\n"
    "    orrs r0, r5\n"
    "    lsls r1, r0, #30\n"
    "    lsrs r1, r1, #30\n"
    "    adds r1, #1\n"
    "    ands r1, r3\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    ands r0, r3\n"
    "    ands r2, r4\n"
    "    orrs r2, r0\n"
    "    mov r0, sp\n"
    "    adds r0, #2\n"
    "    strb r2, [r0, #0]\n"
    "    movs r2, #0\n"
    ".Lromance1F6:\n"
    "    movs r0, #31\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r1, [r7, #0]\n"
    "    movs r0, #125\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    mov r1, sp\n"
    "    adds r1, #2\n"
    "    strb r0, [r1, #0]\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    cmp r5, #3\n"
    "    bne .Lromance24E\n"
    "    cmp r0, #0\n"
    "    bne .Lromance24E\n"
    "    mov r4, sp\n"
    "    mov r0, sp\n"
    "    ldrb r3, [r0, #0]\n"
    "    lsls r0, r3, #29\n"
    "    lsrs r0, r0, #29\n"
    "    adds r2, r0, #1\n"
    "    cmp r2, #6\n"
    "    bls .Lromance23E\n"
    "    movs r2, #0\n"
    "    lsrs r0, r3, #3\n"
    "    cmp r0, #28\n"
    "    bhi .Lromance23E\n"
    "    adds r0, #1\n"
    "    lsls r0, r0, #3\n"
    "    movs r1, #7\n"
    "    ands r1, r3\n"
    "    orrs r1, r0\n"
    "    mov r0, sp\n"
    "    strb r1, [r0, #0]\n"
    ".Lromance23E:\n"
    "    movs r0, #7\n"
    "    ands r2, r0\n"
    "    ldrb r1, [r4, #0]\n"
    "    movs r0, #8\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r4, #0]\n"
    ".Lromance24E:\n"
    "    movs r0, #212\n"
    "    lsls r0, r0, #2\n"
    "    add r0, sl\n"
    "    ldr r0, [r0, #0]\n"
    "    ldr r1, .Lromance484\n"
    "    adds r0, r0, r1\n"
    "    bl GetBirthday__C6Farmer\n"
    "    movs r3, #0\n"
    "    ldrb r4, [r7, #0]\n"
    "    movs r1, #127\n"
    "    adds r2, r1, #0\n"
    "    ands r2, r4\n"
    "    ands r1, r0\n"
    "    cmp r2, r1\n"
    "    bne .Lromance270\n"
    "    movs r3, #1\n"
    ".Lromance270:\n"
    "    cmp r3, #0\n"
    "    beq .Lromance308\n"
    "    lsls r0, r4, #30\n"
    "    lsrs r5, r0, #30\n"
    "    lsls r0, r4, #25\n"
    "    lsrs r2, r0, #27\n"
    "    adds r2, #1\n"
    "    cmp r2, #30\n"
    "    bne .Lromance2B0\n"
    "    movs r3, #3\n"
    "    movs r2, #4\n"
    "    negs r2, r2\n"
    "    adds r0, r2, #0\n"
    "    mov r6, sp\n"
    "    ldrb r6, [r6, #16]\n"
    "    ands r0, r6\n"
    "    orrs r0, r5\n"
    "    lsls r1, r0, #30\n"
    "    lsrs r1, r1, #30\n"
    "    adds r1, #1\n"
    "    ands r1, r3\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    ands r0, r3\n"
    "    ands r2, r4\n"
    "    orrs r2, r0\n"
    "    mov r0, sp\n"
    "    adds r0, #2\n"
    "    strb r2, [r0, #0]\n"
    "    movs r2, #0\n"
    ".Lromance2B0:\n"
    "    movs r0, #31\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r1, [r7, #0]\n"
    "    movs r0, #125\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    mov r1, sp\n"
    "    adds r1, #2\n"
    "    strb r0, [r1, #0]\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    cmp r5, #3\n"
    "    bne .Lromance308\n"
    "    cmp r0, #0\n"
    "    bne .Lromance308\n"
    "    mov r4, sp\n"
    "    mov r0, sp\n"
    "    ldrb r3, [r0, #0]\n"
    "    lsls r0, r3, #29\n"
    "    lsrs r0, r0, #29\n"
    "    adds r2, r0, #1\n"
    "    cmp r2, #6\n"
    "    bls .Lromance2F8\n"
    "    movs r2, #0\n"
    "    lsrs r0, r3, #3\n"
    "    cmp r0, #28\n"
    "    bhi .Lromance2F8\n"
    "    adds r0, #1\n"
    "    lsls r0, r0, #3\n"
    "    movs r1, #7\n"
    "    ands r1, r3\n"
    "    orrs r1, r0\n"
    "    mov r0, sp\n"
    "    strb r1, [r0, #0]\n"
    ".Lromance2F8:\n"
    "    movs r0, #7\n"
    "    ands r2, r0\n"
    "    ldrb r1, [r4, #0]\n"
    "    movs r0, #8\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r4, #0]\n"
    ".Lromance308:\n"
    "    adds r0, r7, #0\n"
    "    bl IsWeddingDateUnavailable\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    beq .Lromance3AE\n"
    "    ldrb r4, [r7, #0]\n"
    "    lsls r0, r4, #30\n"
    "    lsrs r1, r0, #30\n"
    "    mov r8, r1\n"
    "    lsls r0, r4, #25\n"
    "    lsrs r2, r0, #27\n"
    "    adds r2, #1\n"
    "    cmp r2, #30\n"
    "    bne .Lromance354\n"
    "    movs r3, #3\n"
    "    movs r2, #4\n"
    "    negs r2, r2\n"
    "    adds r0, r2, #0\n"
    "    mov r5, sp\n"
    "    ldrb r5, [r5, #20]\n"
    "    ands r0, r5\n"
    "    orrs r0, r1\n"
    "    lsls r1, r0, #30\n"
    "    lsrs r1, r1, #30\n"
    "    adds r1, #1\n"
    "    ands r1, r3\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    ands r0, r3\n"
    "    ands r2, r4\n"
    "    orrs r2, r0\n"
    "    mov r0, sp\n"
    "    adds r0, #2\n"
    "    strb r2, [r0, #0]\n"
    "    movs r2, #0\n"
    ".Lromance354:\n"
    "    movs r0, #31\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r1, [r7, #0]\n"
    "    movs r0, #125\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    mov r1, sp\n"
    "    adds r1, #2\n"
    "    strb r0, [r1, #0]\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    mov r6, r8\n"
    "    cmp r6, #3\n"
    "    bne .Lromance3AE\n"
    "    cmp r0, #0\n"
    "    bne .Lromance3AE\n"
    "    mov r4, sp\n"
    "    mov r0, sp\n"
    "    ldrb r3, [r0, #0]\n"
    "    lsls r0, r3, #29\n"
    "    lsrs r0, r0, #29\n"
    "    adds r2, r0, #1\n"
    "    cmp r2, #6\n"
    "    bls .Lromance39E\n"
    "    movs r2, #0\n"
    "    lsrs r0, r3, #3\n"
    "    cmp r0, #28\n"
    "    bhi .Lromance39E\n"
    "    adds r0, #1\n"
    "    lsls r0, r0, #3\n"
    "    movs r1, #7\n"
    "    ands r1, r3\n"
    "    orrs r1, r0\n"
    "    mov r0, sp\n"
    "    strb r1, [r0, #0]\n"
    ".Lromance39E:\n"
    "    movs r0, #7\n"
    "    ands r2, r0\n"
    "    ldrb r1, [r4, #0]\n"
    "    movs r0, #8\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r4, #0]\n"
    ".Lromance3AE:\n"
    "    adds r0, r7, #0\n"
    "    bl IsWeddingDateUnavailable\n"
    "    lsls r0, r0, #24\n"
    "    cmp r0, #0\n"
    "    beq .Lromance454\n"
    "    ldrb r4, [r7, #0]\n"
    "    lsls r0, r4, #30\n"
    "    lsrs r1, r0, #30\n"
    "    mov r8, r1\n"
    "    lsls r0, r4, #25\n"
    "    lsrs r2, r0, #27\n"
    "    adds r2, #1\n"
    "    cmp r2, #30\n"
    "    bne .Lromance3FA\n"
    "    movs r3, #3\n"
    "    movs r2, #4\n"
    "    negs r2, r2\n"
    "    adds r0, r2, #0\n"
    "    mov r5, sp\n"
    "    ldrb r5, [r5, #24]\n"
    "    ands r0, r5\n"
    "    orrs r0, r1\n"
    "    lsls r1, r0, #30\n"
    "    lsrs r1, r1, #30\n"
    "    adds r1, #1\n"
    "    ands r1, r3\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    ands r0, r3\n"
    "    ands r2, r4\n"
    "    orrs r2, r0\n"
    "    mov r0, sp\n"
    "    adds r0, #2\n"
    "    strb r2, [r0, #0]\n"
    "    movs r2, #0\n"
    ".Lromance3FA:\n"
    "    movs r0, #31\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r1, [r7, #0]\n"
    "    movs r0, #125\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    mov r1, sp\n"
    "    adds r1, #2\n"
    "    strb r0, [r1, #0]\n"
    "    lsls r0, r0, #30\n"
    "    lsrs r0, r0, #30\n"
    "    mov r6, r8\n"
    "    cmp r6, #3\n"
    "    bne .Lromance454\n"
    "    cmp r0, #0\n"
    "    bne .Lromance454\n"
    "    mov r4, sp\n"
    "    mov r0, sp\n"
    "    ldrb r3, [r0, #0]\n"
    "    lsls r0, r3, #29\n"
    "    lsrs r0, r0, #29\n"
    "    adds r2, r0, #1\n"
    "    cmp r2, #6\n"
    "    bls .Lromance444\n"
    "    movs r2, #0\n"
    "    lsrs r0, r3, #3\n"
    "    cmp r0, #28\n"
    "    bhi .Lromance444\n"
    "    adds r0, #1\n"
    "    lsls r0, r0, #3\n"
    "    movs r1, #7\n"
    "    ands r1, r3\n"
    "    orrs r1, r0\n"
    "    mov r0, sp\n"
    "    strb r1, [r0, #0]\n"
    ".Lromance444:\n"
    "    movs r0, #7\n"
    "    ands r2, r0\n"
    "    ldrb r1, [r4, #0]\n"
    "    movs r0, #8\n"
    "    negs r0, r0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strb r0, [r4, #0]\n"
    ".Lromance454:\n"
    "    movs r0, #212\n"
    "    lsls r0, r0, #2\n"
    "    add r0, sl\n"
    "    ldr r0, [r0, #0]\n"
    "    ldr r1, .Lromance480\n"
    "    adds r0, r0, r1\n"
    "    add r1, sp, #4\n"
    "    mov r2, sp\n"
    "    ldrb r2, [r2, #0]\n"
    "    strb r2, [r1, #0]\n"
    "    ldrb r2, [r7, #0]\n"
    "    strb r2, [r1, #1]\n"
    "    bl SetWeddingDate__13NpcCollectionRC11WeddingDate\n"
    ".Lromance470:\n"
    "    add sp, #28\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov r9, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".Lromance480: .word 0x00001CD4\n"
    ".Lromance484: .word 0x00001BD8\n"
    "\n"
#elif defined(BUGFIX) || defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    "\tthumb_func_start UpdateScriptRomanceEvent\n"
    "UpdateScriptRomanceEvent:\n"
    "\tpush {r4, r5, r6, r7, lr}\n"
    "\tmov r7, sl\n"
    "\tmov r6, sb\n"
    "\tmov r5, r8\n"
    "\tpush {r5, r6, r7}\n"
    "\tsub sp, #0x1c\n"
    "\tmov sl, r0\n"
    "\tstr r2, [sp, #8]\n"
    "\tadds r5, r3, #0\n"
    "\tldr r0, [sp, #0x3c]\n"
    "\tmov sb, r0\n"
    "\tadd r0, sp, #0x40\n"
    "\tlsls r1, r1, #0x10\n"
    "\tlsrs r1, r1, #0x10\n"
    "\tmov r8, r1\n"
    "\tldrb r6, [r0]\n"
    "\tmovs r0, #0xd4\n"
    "\tlsls r0, r0, #2\n"
    "\tadd r0, sl\n"
    "\tldr r0, [r0]\n"
    "\tldr r1, .L08045684 @ =0x0000214C\n"
    "\tadds r7, r0, r1\n"
    "\tldr r2, .L08045688 @ =0x00001CD4\n"
    "\tadds r0, r0, r2\n"
    "\tldr r1, [sp, #8]\n"
    "\tbl GetBachelorette__13NpcCollectionUi\n"
    "\tadds r4, r0, #0\n"
    "\tcmp r4, #0\n"
    "\tbne .L08045676\n"
    "\tb .L080458F8\n"
    ".L08045676:\n"
    "\tcmp r5, #1\n"
    "\tbeq .L080456AC\n"
    "\tcmp r5, #1\n"
    "\tbgt .L0804568C\n"
    "\tcmp r5, #0\n"
    "\tbeq .L08045692\n"
    "\tb .L080458F8\n"
    "\t.align 2, 0\n"
    ".L08045684: .word 0x0000214C\n"
    ".L08045688: .word 0x00001CD4\n"
    ".L0804568C:\n"
    "\tcmp r5, #2\n"
    "\tbeq .L080456E0\n"
    "\tb .L080458F8\n"
    ".L08045692:\n"
    "\tadds r0, r7, #0\n"
    "\tmov r1, r8\n"
    "\tbl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbne .L080456A2\n"
    "\tb .L080458F8\n"
    ".L080456A2:\n"
    "\tadds r0, r7, #0\n"
    "\tmov r1, r8\n"
    "\tbl ClearActiveRomanceEvent__14GameEventStateUs\n"
    "\tb .L080458F8\n"
    ".L080456AC:\n"
    "\tcmp r6, #0\n"
    "\tbne .L080456B8\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetPlayerEventCount__C12Bachelorette\n"
    "\tb .L080456BE\n"
    ".L080456B8:\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetRivalEventCount__C12Bachelorette\n"
    ".L080456BE:\n"
    "\tcmp r0, sb\n"
    "\tblo .L080456C4\n"
    "\tb .L080458F8\n"
    ".L080456C4:\n"
    "\tadds r0, r7, #0\n"
    "\tmov r1, r8\n"
    "\tbl SetActiveRomanceEvent__14GameEventStateUs\n"
    "\tb .L080458F8\n"
    ".L080456CE:\n"
    "\tcmp r6, #0\n"
    "\tbne .L080456DA\n"
    "\tadds r0, r4, #0\n"
    "\tbl PlayerEventUpdate__12Bachelorette\n"
    "\tb .L080456E0\n"
    ".L080456DA:\n"
    "\tadds r0, r4, #0\n"
    "\tbl RivalEventUpdate__12Bachelorette\n"
    ".L080456E0:\n"
    "\tcmp r6, #0\n"
    "\tbne .L080456EC\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetPlayerEventCount__C12Bachelorette\n"
    "\tb .L080456F2\n"
    ".L080456EC:\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetRivalEventCount__C12Bachelorette\n"
    ".L080456F2:\n"
    "\tcmp r0, sb\n"
    "\tblo .L080456CE\n"
    "\tadds r0, r7, #0\n"
    "\tmov r1, r8\n"
    "\tbl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbeq .L0804570C\n"
    "\tadds r0, r7, #0\n"
    "\tmov r1, r8\n"
    "\tbl ClearActiveRomanceEvent__14GameEventStateUs\n"
    ".L0804570C:\n"
    "\tcmp r6, #0\n"
    "\tbeq .L08045712\n"
    "\tb .L080458F8\n"
    ".L08045712:\n"
    "\tadds r0, r4, #0\n"
    "\tbl GetPlayerEventCount__C12Bachelorette\n"
    "\tcmp r0, #5\n"
    "\tbeq .L0804571E\n"
    "\tb .L080458F8\n"
    ".L0804571E:\n"
    "\tmovs r0, #0xd4\n"
    "\tlsls r0, r0, #2\n"
    "\tadd r0, sl\n"
    "\tldr r2, [r0]\n"
    "\tldrb r1, [r2, #0x10]\n"
    "\tmov r0, sp\n"
    "\tstrb r1, [r0]\n"
    "\tldrb r4, [r2, #0x11]\n"
    "\tmovs r1, #0\n"
    "\tlsls r0, r4, #0x19\n"
    "\tlsrs r0, r0, #0x1b\n"
    "\tadds r3, r0, #7\n"
    "\tcmp r3, #0x1d\n"
    "\tbls .L0804573E\n"
    "\tmovs r1, #1\n"
    "\tsubs r3, #0x1e\n"
    ".L0804573E:\n"
    "\tlsls r0, r4, #0x1e\n"
    "\tlsrs r0, r0, #0x1e\n"
    "\tmovs r2, #4\n"
    "\trsbs r2, r2, #0\n"
    "\tadds r0, r0, r1\n"
    "\tmovs r1, #3\n"
    "\tands r0, r1\n"
    "\tands r2, r4\n"
    "\torrs r2, r0\n"
    "\tmovs r0, #0x1f\n"
    "\tands r3, r0\n"
    "\tlsls r1, r3, #2\n"
    "\tmovs r0, #0x7d\n"
    "\trsbs r0, r0, #0\n"
    "\tands r2, r0\n"
    "\torrs r2, r1\n"
    "\tmov r0, sp\n"
    "\tadds r0, #2\n"
    "\tstrb r2, [r0]\n"
    "\tlsls r1, r2, #0x1e\n"
    "\tadds r7, r0, #0\n"
    "\tcmp r1, #0\n"
    "\tbne .L080457AC\n"
    "\tlsls r0, r2, #0x19\n"
    "\tlsrs r0, r0, #0x1b\n"
    "\tadds r0, #1\n"
    "\tcmp r0, #7\n"
    "\tbhi .L080457AC\n"
    "\tmov r4, sp\n"
    "\tmov r0, sp\n"
    "\tldrb r3, [r0]\n"
    "\tlsls r0, r3, #0x1d\n"
    "\tlsrs r0, r0, #0x1d\n"
    "\tadds r2, r0, #1\n"
    "\tcmp r2, #6\n"
    "\tbls .L0804579C\n"
    "\tmovs r2, #0\n"
    "\tlsrs r0, r3, #3\n"
    "\tcmp r0, #0x1c\n"
    "\tbhi .L0804579C\n"
    "\tadds r0, #1\n"
    "\tlsls r0, r0, #3\n"
    "\tmovs r1, #7\n"
    "\tands r1, r3\n"
    "\torrs r1, r0\n"
    "\tmov r0, sp\n"
    "\tstrb r1, [r0]\n"
    ".L0804579C:\n"
    "\tmovs r0, #7\n"
    "\tands r2, r0\n"
    "\tldrb r1, [r4]\n"
    "\tmovs r0, #8\n"
    "\trsbs r0, r0, #0\n"
    "\tands r0, r1\n"
    "\torrs r0, r2\n"
    "\tstrb r0, [r4]\n"
    ".L080457AC:\n"
    "\tmovs r5, #0xd4\n"
    "\tlsls r5, r5, #2\n"
    "\tadd r5, sl\n"
    "\tldr r0, [r5]\n"
    "\tldr r3, .L080457F0 @ =0x00001BD8\n"
    "\tadds r0, r0, r3\n"
    "\tbl GetBirthday__C6Farmer\n"
    "\tmov r4, sp\n"
    "\tadds r4, #1\n"
    "\tstrb r0, [r4]\n"
    "\tldr r0, [r5]\n"
    "\tldr r6, .L080457F4 @ =0x00001CD4\n"
    "\tadds r0, r0, r6\n"
    "\tldr r1, [sp, #8]\n"
    "\tadds r2, r4, #0\n"
    "\tbl GetCharacterBirthday__C13NpcCollectionUiRC8GameDate\n"
    "\tmov sb, r0\n"
    "\tmovs r0, #4\n"
    "\trsbs r0, r0, #0\n"
    "\tmov r1, sp\n"
    "\tldrb r1, [r1, #0x10]\n"
    "\tands r0, r1\n"
    "\tmovs r1, #0x7d\n"
    "\trsbs r1, r1, #0\n"
    "\tands r0, r1\n"
    "\tmov r2, sp\n"
    "\tstrb r0, [r2, #0x10]\n"
    "\tmov r8, r4\n"
    "\tadds r2, #4\n"
    "\tstr r2, [sp, #0x18]\n"
    "\tb .L08045892\n"
    "\t.align 2, 0\n"
    ".L080457F0: .word 0x00001BD8\n"
    ".L080457F4: .word 0x00001CD4\n"
    ".L080457F8:\n"
    "\tldrb r5, [r7]\n"
    "\tlsls r0, r5, #0x19\n"
    "\tlsrs r2, r0, #0x1b\n"
    "\tadds r2, #1\n"
    "\tcmp r2, #0x1e\n"
    "\tbne .L08045836\n"
    "\tlsls r1, r5, #0x1e\n"
    "\tmovs r3, #3\n"
    "\tlsrs r1, r1, #0x1e\n"
    "\tmovs r2, #4\n"
    "\trsbs r2, r2, #0\n"
    "\tadds r0, r2, #0\n"
    "\tmov r4, sp\n"
    "\tldrb r4, [r4, #0x14]\n"
    "\tands r0, r4\n"
    "\torrs r0, r1\n"
    "\tadds r1, #1\n"
    "\tands r1, r3\n"
    "\tands r0, r2\n"
    "\torrs r0, r1\n"
    "\tmov r6, sp\n"
    "\tstrb r0, [r6, #0x14]\n"
    "\tlsls r0, r0, #0x1e\n"
    "\tlsrs r0, r0, #0x1e\n"
    "\tands r0, r3\n"
    "\tands r2, r5\n"
    "\torrs r2, r0\n"
    "\tmov r0, sp\n"
    "\tadds r0, #2\n"
    "\tstrb r2, [r0]\n"
    "\tmovs r2, #0\n"
    ".L08045836:\n"
    "\tmovs r0, #0x1f\n"
    "\tands r2, r0\n"
    "\tlsls r2, r2, #2\n"
    "\tldrb r1, [r7]\n"
    "\tmovs r0, #0x7d\n"
    "\trsbs r0, r0, #0\n"
    "\tands r0, r1\n"
    "\torrs r0, r2\n"
    "\tmov r1, sp\n"
    "\tadds r1, #2\n"
    "\tstrb r0, [r1]\n"
    "\tmovs r2, #0\n"
    "\tmovs r1, #0x7f\n"
    "\tands r0, r1\n"
    "\tcmp r0, #0\n"
    "\tbne .L08045858\n"
    "\tmovs r2, #1\n"
    ".L08045858:\n"
    "\tcmp r2, #0\n"
    "\tbeq .L08045892\n"
    "\tmov r5, sp\n"
    "\tmov r0, sp\n"
    "\tldrb r3, [r0]\n"
    "\tlsls r0, r3, #0x1d\n"
    "\tlsrs r0, r0, #0x1d\n"
    "\tadds r2, r0, #1\n"
    "\tcmp r2, #6\n"
    "\tbls .L08045882\n"
    "\tmovs r2, #0\n"
    "\tlsrs r0, r3, #3\n"
    "\tcmp r0, #0x1c\n"
    "\tbhi .L08045882\n"
    "\tadds r0, #1\n"
    "\tlsls r0, r0, #3\n"
    "\tmovs r1, #7\n"
    "\tands r1, r3\n"
    "\torrs r1, r0\n"
    "\tmov r0, sp\n"
    "\tstrb r1, [r0]\n"
    ".L08045882:\n"
    "\tmovs r0, #7\n"
    "\tands r2, r0\n"
    "\tldrb r1, [r5]\n"
    "\tmovs r0, #8\n"
    "\trsbs r0, r0, #0\n"
    "\tands r0, r1\n"
    "\torrs r0, r2\n"
    "\tstrb r0, [r5]\n"
    ".L08045892:\n"
    "\tmovs r6, #0\n"
    "\tmovs r1, #0\n"
    "\tmov r0, sp\n"
    "\tadds r0, #2\n"
    "\tldrb r0, [r0]\n"
    "\tmovs r5, #0x7f\n"
    "\tadds r2, r5, #0\n"
    "\tands r2, r0\n"
    "\tadds r0, r5, #0\n"
    "\tmov r3, sb\n"
    "\tands r0, r3\n"
    "\tcmp r2, r0\n"
    "\tbne .L080458AE\n"
    "\tmovs r1, #1\n"
    ".L080458AE:\n"
    "\tcmp r1, #0\n"
    "\tbne .L080458D2\n"
    "\tmov r4, r8\n"
    "\tldrb r1, [r4]\n"
    "\tmovs r3, #0\n"
    "\tadds r0, r5, #0\n"
    "\tands r0, r1\n"
    "\tcmp r2, r0\n"
    "\tbne .L080458C2\n"
    "\tmovs r3, #1\n"
    ".L080458C2:\n"
    "\tcmp r3, #0\n"
    "\tbne .L080458D2\n"
    "\tadds r0, r7, #0\n"
    "\tbl IsWeddingDateUnavailable\n"
    "\tlsls r0, r0, #0x18\n"
    "\tcmp r0, #0\n"
    "\tbeq .L080458D4\n"
    ".L080458D2:\n"
    "\tmovs r6, #1\n"
    ".L080458D4:\n"
    "\tcmp r6, #0\n"
    "\tbne .L080457F8\n"
    "\tmovs r0, #0xd4\n"
    "\tlsls r0, r0, #2\n"
    "\tadd r0, sl\n"
    "\tldr r0, [r0]\n"
    "\tldr r6, .L08045908 @ =0x00001CD4\n"
    "\tadds r0, r0, r6\n"
    "\tmov r1, sp\n"
    "\tldrb r2, [r1]\n"
    "\tadd r1, sp, #4\n"
    "\tstrb r2, [r1]\n"
    "\tldrb r1, [r7]\n"
    "\tldr r2, [sp, #0x18]\n"
    "\tstrb r1, [r2, #1]\n"
    "\tldr r1, [sp, #0x18]\n"
    "\tbl SetWeddingDate__13NpcCollectionRC11WeddingDate\n"
    ".L080458F8:\n"
    "\tadd sp, #0x1c\n"
    "\tpop {r3, r4, r5}\n"
    "\tmov r8, r3\n"
    "\tmov sb, r4\n"
    "\tmov sl, r5\n"
    "\tpop {r4, r5, r6, r7}\n"
    "\tpop {r0}\n"
    "\tbx r0\n"
    "\t.align 2, 0\n"
    ".L08045908: .word 0x00001CD4\n"
    "\n"
#endif
);

template<class T>
static inline T const & min_ref_inl(T const & first, T const & second)
{
    return second < first ? second : first;
}


int ScriptEngine::VarGet(u32 variable_id)
{
    ScriptEngine * const engine = this;
    switch (variable_id) {
    case VAR_YEAR: {
        GameCalendar const & calendar = engine->save->clock.calendar;
        return min_ref_inl<u32>(200, calendar.GetYear());
    }
    case VAR_SEASON:
        return engine->save->clock.calendar.date.GetSeason();
    case VAR_DAY:
        return engine->save->clock.calendar.date.GetDay() + 1;
    case VAR_HOUR:
        return static_cast<u8>(engine->save->clock.calendar.time.clock_hour);
    case VAR_MINUTE:
        return engine->save->clock.calendar.time.clock_minute;
    case VAR_DAY_OF_WEEK:
        return engine->save->clock.calendar.GetWeekday().value;
    case VAR_WEATHER_TODAY:
        return engine->save->clock.weather_today;
    case VAR_WEATHER_TOMORROW:
        return engine->save->clock.weather_tomorrow;
    case VAR_PLAYER_BIRTHDAY_SEASON:
        return engine->save->farmer.GetBirthday().GetSeason();
    case VAR_PLAYER_BIRTHDAY_DAY:
        return engine->save->farmer.GetBirthday().GetDay() + 1;
    case VAR_PLAYER_STAMINA:
        return GetFarmerStamina(engine->save->farmer);
    case VAR_PLAYER_MAX_STAMINA:
        return GetFarmerMaxStamina(engine->save->farmer);
    case VAR_PLAYER_FATIGUE:
        return GetFarmerFatigue(engine->save->farmer);
    case VAR_HAS_MYSTIC_BERRY:
        return HasFarmerMysticBerry(engine->save->farmer);
    case VAR_STORED_LUMBER:
        return engine->save->farm.GetStoredLumberCount();
    case VAR_BARN_STORED_FODDER:
        return engine->save->farm.barn.GetStoredBushelCount();
    case VAR_COOP_STORED_CHICKEN_FEED:
        return engine->save->farm.coop.GetStoredBushelCount();
    case VAR_BEEHIVE_HONEY_AVAILABLE:
        return engine->save->farm.HasBeehiveHoney();
    case VAR_FARMHOUSE_UPGRADE_LEVEL:
        return engine->save->farm.farm_house.GetUpgradeLevel();
    case VAR_COOP_UPGRADE_LEVEL:
        return engine->save->farm.coop.GetUpgradeLevel();
    case VAR_BARN_UPGRADE_LEVEL:
        return engine->save->farm.barn.GetUpgradeLevel();
    case VAR_HAS_MOUNTAIN_COTTAGE:
        return engine->save->HasMountainCottage();
    case VAR_HAS_TOWN_COTTAGE:
        return engine->save->HasTownCottage();
    case VAR_HAS_SEASIDE_COTTAGE:
        return engine->save->HasSeasideCottage();
    case VAR_HAS_BATHROOM:
        return engine->save->farm.farm_house.HasBathroom();
    case VAR_HAS_REFRIGERATOR:
        return engine->save->farm.farm_house.GetFridge() != nullptr;
    case VAR_HAS_SHELF:
        return engine->save->farm.farm_house.GetShelf() != nullptr;
    case VAR_HAS_CARPET:
        return engine->save->farm.farm_house.HasCarpet();
    case VAR_HAS_LARGE_BED:
        return engine->save->farm.farm_house.HasLargeBed();
    case VAR_HAS_MIRROR:
        return engine->save->farm.farm_house.HasMirror();
    case VAR_HAS_CLOCK:
        return engine->save->farm.farm_house.HasClock();
    case VAR_HAS_VASE:
        return engine->save->farm.farm_house.HasVase();
    case VAR_HAS_RECORD_PLAYER:
        return engine->save->farm.farm_house.GetRecordPlayer() != nullptr;
    case VAR_HAS_KITCHEN:
        return engine->save->farm.farm_house.HasKitchen();
    case VAR_HAS_KITCHEN_KNIFE:
        return engine->save->farm.farm_house.HasKitchenKnife();
    case VAR_HAS_KITCHEN_FRYING_PAN:
        return engine->save->farm.farm_house.HasKitchenFryingPan();
    case VAR_HAS_KITCHEN_POT:
        return engine->save->farm.farm_house.HasKitchenPot();
    case VAR_HAS_KITCHEN_MIXER:
        return engine->save->farm.farm_house.HasKitchenMixer();
    case VAR_HAS_KITCHEN_WHISK:
        return engine->save->farm.farm_house.HasKitchenWhisk();
    case VAR_HAS_KITCHEN_ROLLING_PIN:
        return engine->save->farm.farm_house.HasKitchenRollingPin();
    case VAR_HAS_KITCHEN_OVEN:
        return engine->save->farm.farm_house.HasKitchenOven();
    case VAR_HAS_KITCHEN_SEASONING_SET:
        return engine->save->farm.farm_house.HasKitchenSeasoningSet();
    case VAR_HAS_STOCKING:
        return engine->save->farm.farm_house.HasStocking();
    case VAR_RUCKSACK_UPGRADE_LEVEL:
        return engine->save->farmer.rucksack.GetUpgradeLevel();
    case VAR_DOG_GROWTH_STAGE:
        return engine->save->dog.GetGrowthStage();
    case VAR_DOG_AFFECTION:
        return engine->save->dog.GetAffection();
    case VAR_PLAYER_STEP_COUNT:
        return engine->save->farmer.GetStepCount();
    case VAR_STOCKING_ARTICLE_ID:
        return engine->save->farm.farm_house.GetStockingArticleId();
    case VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE:
        return engine->save->npcs.GetUnk03_2();
    case VAR_CHILD_AGE_DAYS: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetAgeDays();
    }
    case VAR_CHILD_CAN_WALK: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->CanWalk();
    }
    case VAR_CHILD_BIRTHDAY_SEASON: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetBirthday().GetSeason();
    }
    case VAR_CHILD_BIRTHDAY_DAY: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetBirthday().GetDay() + 1;
    }
    case VAR_BUGGED_KAREN_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_KAREN, false);
    case VAR_BUGGED_POPURI_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_POPURI, false);
    case VAR_BUGGED_MARY_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_MARY, false);
    case VAR_BUGGED_ELLI_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_ELLI, false);
    case VAR_BUGGED_ANN_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_ANN, false);
    case VAR_BUGGED_HARVEST_GODDESS_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_HARVEST_GODDESS, false);
    case VAR_DAYS_SINCE_KAREN_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_KAREN, true);
    case VAR_DAYS_SINCE_POPURI_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_POPURI, true);
    case VAR_DAYS_SINCE_MARY_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_MARY, true);
    case VAR_DAYS_SINCE_ELLI_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_ELLI, true);
    case VAR_DAYS_SINCE_ANN_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, CHARACTER_ANN, true);
    case VAR_DAYS_SINCE_PREGNANCY_EVENT: {
        GameEventState const & event = engine->save->event_state;
        if (event.popuri_pregnancy_event_state == 2
            || event.ann_pregnancy_event_state == 2
            || event.elli_pregnancy_event_state == 2
            || event.karen_pregnancy_event_state == 2
            || event.mary_pregnancy_event_state == 2
            || event.harvest_goddess_pregnancy_event_state == 2)
            return engine->save->npcs.days_since_pregnancy_event;
        return 0;
    }
    case VAR_WEDDING_SEASON:
        return engine->save->npcs.GetWeddingDate().date.GetSeason();
    case VAR_WEDDING_DAY:
        return engine->save->npcs.GetWeddingDate().date.GetDay() + 1;
    case VAR_SPOUSE_CONTINUES_FAMILY_WORK:
        return engine->save->npcs.spouse_continues_family_work;
    case VAR_HAS_HORSE:
        return engine->save->farm.GetHorse() != nullptr;
    case VAR_HORSE_GROWTH_STAGE: {
        Horse * horse = engine->save->farm.GetHorse();
        if (horse == nullptr)
            return 0;
        return horse->GetGrowthStage();
    }
    case VAR_HORSE_AFFECTION: {
        if (Horse const * horse = engine->save->farm.GetHorse())
            return horse->GetAffection();
        return 0;
    }
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID:
        return gCurrentGameSceneScriptController->cooking_festival_player_dish_id;
    case VAR_KAREN_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAREN_BLACK_HEART_EVENT_STATE, CHARACTER_KAREN, 1, false);
    case VAR_KAREN_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAREN_PURPLE_HEART_EVENT_STATE, CHARACTER_KAREN, 2, false);
    case VAR_KAREN_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAREN_BLUE_HEART_EVENT_STATE, CHARACTER_KAREN, 3, false);
    case VAR_KAREN_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAREN_YELLOW_HEART_EVENT_STATE, CHARACTER_KAREN, 4, false);
    case VAR_KAREN_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAREN_PROPOSAL_EVENT_STATE, CHARACTER_KAREN, 5, false);
    case VAR_KAREN_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAREN_MARRIAGE_STATE, CHARACTER_KAREN, 6, false);
    case VAR_POPURI_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_BLACK_HEART_EVENT_STATE, CHARACTER_POPURI, 1, false);
    case VAR_POPURI_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_PURPLE_HEART_EVENT_STATE, CHARACTER_POPURI, 2, false);
    case VAR_POPURI_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_BLUE_HEART_EVENT_STATE, CHARACTER_POPURI, 3, false);
    case VAR_POPURI_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_YELLOW_HEART_EVENT_STATE, CHARACTER_POPURI, 4, false);
    case VAR_POPURI_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_PROPOSAL_EVENT_STATE, CHARACTER_POPURI, 5, false);
    case VAR_POPURI_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_MARRIAGE_STATE, CHARACTER_POPURI, 6, false);
    case VAR_ANN_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_BLACK_HEART_EVENT_STATE, CHARACTER_ANN, 1, false);
    case VAR_ANN_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_PURPLE_HEART_EVENT_STATE, CHARACTER_ANN, 2, false);
    case VAR_ANN_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_BLUE_HEART_EVENT_STATE, CHARACTER_ANN, 3, false);
    case VAR_ANN_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_YELLOW_HEART_EVENT_STATE, CHARACTER_ANN, 4, false);
    case VAR_ANN_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_PROPOSAL_EVENT_STATE, CHARACTER_ANN, 5, false);
    case VAR_ANN_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_MARRIAGE_STATE, CHARACTER_ANN, 6, false);
    case VAR_MARY_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_BLACK_HEART_EVENT_STATE, CHARACTER_MARY, 1, false);
    case VAR_MARY_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_PURPLE_HEART_EVENT_STATE, CHARACTER_MARY, 2, false);
    case VAR_MARY_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_BLUE_HEART_EVENT_STATE, CHARACTER_MARY, 3, false);
    case VAR_MARY_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_YELLOW_HEART_EVENT_STATE, CHARACTER_MARY, 4, false);
    case VAR_MARY_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_PROPOSAL_EVENT_STATE, CHARACTER_MARY, 5, false);
    case VAR_MARY_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_MARRIAGE_STATE, CHARACTER_MARY, 6, false);
    case VAR_ELLI_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_BLACK_HEART_EVENT_STATE, CHARACTER_ELLI, 1, false);
    case VAR_ELLI_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_PURPLE_HEART_EVENT_STATE, CHARACTER_ELLI, 2, false);
    case VAR_ELLI_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_BLUE_HEART_EVENT_STATE, CHARACTER_ELLI, 3, false);
    case VAR_ELLI_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_YELLOW_HEART_EVENT_STATE, CHARACTER_ELLI, 4, false);
    case VAR_ELLI_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_PROPOSAL_EVENT_STATE, CHARACTER_ELLI, 5, false);
    case VAR_ELLI_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_MARRIAGE_STATE, CHARACTER_ELLI, 6, false);
    case VAR_HARVEST_GODDESS_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_HARVEST_GODDESS_PROPOSAL_EVENT_STATE, CHARACTER_HARVEST_GODDESS, 5, false);
    case VAR_HARVEST_GODDESS_WEDDING_AND_NICKNAME_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_HARVEST_GODDESS_WEDDING_AND_NICKNAME_EVENT_STATE, CHARACTER_HARVEST_GODDESS, 6, false);
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, CHARACTER_KAREN, 1, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_2_STATE, CHARACTER_KAREN, 2, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, CHARACTER_KAREN, 3, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_4_STATE, CHARACTER_KAREN, 4, true);
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_WEDDING_EVENT_STATE, CHARACTER_KAREN, 5, true);
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE, CHARACTER_KAREN, 5, true);
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, CHARACTER_KAREN, 5, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_1_STATE, CHARACTER_POPURI, 1, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_2_STATE, CHARACTER_POPURI, 2, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_3_STATE, CHARACTER_POPURI, 3, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_4_STATE, CHARACTER_POPURI, 4, true);
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_WEDDING_EVENT_STATE, CHARACTER_POPURI, 5, true);
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, CHARACTER_POPURI, 5, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE, CHARACTER_ANN, 1, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE, CHARACTER_ANN, 2, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE, CHARACTER_ANN, 3, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE, CHARACTER_ANN, 4, true);
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_WEDDING_EVENT_STATE, CHARACTER_ANN, 5, true);
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, CHARACTER_ANN, 5, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_1_STATE, CHARACTER_MARY, 1, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_2_STATE, CHARACTER_MARY, 2, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_3_STATE, CHARACTER_MARY, 3, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_4_STATE, CHARACTER_MARY, 4, true);
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_WEDDING_EVENT_STATE, CHARACTER_MARY, 5, true);
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, CHARACTER_MARY, 5, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE, CHARACTER_ELLI, 1, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE, CHARACTER_ELLI, 2, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE, CHARACTER_ELLI, 3, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE, CHARACTER_ELLI, 4, true);
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE, CHARACTER_ELLI, 5, true);
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, CHARACTER_ELLI, 5, true);
    case VAR_KAREN_NICKNAME_EVENT_STATE:
        return engine->save->event_state.karen_nickname_event_state;
    case VAR_POPURI_NICKNAME_EVENT_STATE:
        return engine->save->event_state.popuri_nickname_event_state;
    case VAR_ANN_NICKNAME_EVENT_STATE:
        return engine->save->event_state.ann_nickname_event_state;
    case VAR_MARY_NICKNAME_EVENT_STATE:
        return engine->save->event_state.mary_nickname_event_state;
    case VAR_ELLI_NICKNAME_EVENT_STATE:
        return engine->save->event_state.elli_nickname_event_state;
    case VAR_KAREN_PURPLE_HEART_EVENT_CHOICE:
        return engine->save->event_state.karen_purple_heart_event_choice;
    case VAR_POPURI_BLUE_HEART_EVENT_CHOICE:
        return engine->save->event_state.popuri_blue_heart_event_choice;
    case VAR_POPURI_YELLOW_HEART_EVENT_CHOICE:
        return engine->save->event_state.popuri_yellow_heart_event_choice;
    case VAR_ANN_PURPLE_HEART_EVENT_CHOICE:
        return engine->save->event_state.ann_purple_heart_event_choice;
    case VAR_ANN_BLUE_HEART_EVENT_CHOICE:
        return engine->save->event_state.ann_blue_heart_event_choice;
    case VAR_ANN_YELLOW_HEART_EVENT_CHOICE:
        return engine->save->event_state.ann_yellow_heart_event_choice;
    case VAR_MARY_PURPLE_HEART_EVENT_CHOICE:
        return engine->save->event_state.mary_purple_heart_event_choice;
    case VAR_ELLI_BLUE_HEART_EVENT_CHOICE:
        return engine->save->event_state.elli_blue_heart_event_choice;
    case VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.rick_karen_wedding_attendance_deferred;
    case VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.popuri_kai_wedding_attendance_deferred;
    case VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.ann_cliff_wedding_attendance_deferred;
    case VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.mary_gray_wedding_attendance_deferred;
    case VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.elli_doctor_wedding_attendance_deferred;
    case VAR_RICK_KAREN_WEDDING_MISSED:
        return engine->save->event_state.rick_karen_wedding_missed;
    case VAR_POPURI_KAI_WEDDING_MISSED:
        return engine->save->event_state.popuri_kai_wedding_missed;
    case VAR_ANN_CLIFF_WEDDING_MISSED:
        return engine->save->event_state.ann_cliff_wedding_missed;
    case VAR_MARY_GRAY_WEDDING_MISSED:
        return engine->save->event_state.mary_gray_wedding_missed;
    case VAR_ELLI_DOCTOR_WEDDING_MISSED:
        return engine->save->event_state.elli_doctor_wedding_missed;
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_refrigerator_delivery_state;
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_shelf_delivery_state;
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_kitchen_delivery_state;
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_carpet_delivery_state;
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_large_bed_delivery_state;
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_knife_delivery_state;
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_frying_pan_delivery_state;
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_pot_delivery_state;
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_mixer_delivery_state;
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_whisk_delivery_state;
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_rolling_pin_delivery_state;
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_oven_delivery_state;
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_seasoning_set_delivery_state;
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_power_berry_delivery_state;
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_mirror_delivery_state;
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_clock_delivery_state;
    case VAR_POPURI_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.popuri_anniversary_event_state;
    case VAR_POPURI_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.popuri_anniversary_morning_reminder_state;
    case VAR_ANN_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.ann_anniversary_event_state;
    case VAR_ANN_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.ann_anniversary_morning_reminder_state;
    case VAR_ELLI_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.elli_anniversary_event_state;
    case VAR_ELLI_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.elli_anniversary_morning_reminder_state;
    case VAR_KAREN_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.karen_anniversary_event_state;
    case VAR_KAREN_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.karen_anniversary_morning_reminder_state;
    case VAR_MARY_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.mary_anniversary_event_state;
    case VAR_MARY_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.mary_anniversary_morning_reminder_state;
    case VAR_POPURI_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.popuri_child_birthday_event_state;
    case VAR_ANN_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.ann_child_birthday_event_state;
    case VAR_ELLI_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.elli_child_birthday_event_state;
    case VAR_KAREN_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.karen_child_birthday_event_state;
    case VAR_MARY_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.mary_child_birthday_event_state;
    case VAR_POPURI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.popuri_family_event_child_stage_1_state;
    case VAR_ANN_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.ann_family_event_child_stage_1_state;
    case VAR_ELLI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.elli_family_event_child_stage_1_state;
    case VAR_KAREN_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.karen_family_event_child_stage_1_state;
    case VAR_MARY_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.mary_family_event_child_stage_1_state;
    case VAR_POPURI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.popuri_family_event_child_stage_2_state;
    case VAR_ANN_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.ann_family_event_child_stage_2_state;
    case VAR_ELLI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.elli_family_event_child_stage_2_state;
    case VAR_KAREN_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.karen_family_event_child_stage_2_state;
    case VAR_MARY_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.mary_family_event_child_stage_2_state;
    case VAR_POPURI_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.popuri_pregnancy_event_state;
    case VAR_ANN_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.ann_pregnancy_event_state;
    case VAR_ELLI_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.elli_pregnancy_event_state;
    case VAR_KAREN_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.karen_pregnancy_event_state;
    case VAR_MARY_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.mary_pregnancy_event_state;
    case VAR_POPURI_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.popuri_childbirth_event_state;
    case VAR_ANN_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.ann_childbirth_event_state;
    case VAR_ELLI_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.elli_childbirth_event_state;
    case VAR_KAREN_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.karen_childbirth_event_state;
    case VAR_MARY_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.mary_childbirth_event_state;
    case VAR_POPURI_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.popuri_child_first_steps_event_state;
    case VAR_ANN_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.ann_child_first_steps_event_state;
    case VAR_ELLI_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.elli_child_first_steps_event_state;
    case VAR_KAREN_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.karen_child_first_steps_event_state;
    case VAR_MARY_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.mary_child_first_steps_event_state;
    case VAR_POPURI_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.popuri_spouse_collapse_event_state;
    case VAR_ANN_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.ann_spouse_collapse_event_state;
    case VAR_ELLI_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.elli_spouse_collapse_event_state;
    case VAR_KAREN_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.karen_spouse_collapse_event_state;
    case VAR_MARY_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.mary_spouse_collapse_event_state;
    case VAR_POPURI_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.popuri_child_injury_event_state;
    case VAR_ANN_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.ann_child_injury_event_state;
    case VAR_ELLI_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.elli_child_injury_event_state;
    case VAR_KAREN_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.karen_child_injury_event_state;
    case VAR_MARY_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.mary_child_injury_event_state;
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
        return engine->save->event_state.barley_foal_offer_event_state;
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
        return engine->save->event_state.barley_horse_year_evaluation_event_state;
    case VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION:
        return engine->save->event_state.days_since_failed_horse_year_evaluation;
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
        return engine->save->event_state.barley_replacement_foal_event_state;
    case VAR_UNKNOWN_001:
        return engine->save->event_state.unknown_001;
    case VAR_UNKNOWN_002:
        return engine->save->event_state.unknown_002;
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
        return engine->save->event_state.festival_day_announcement_event_state;
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
        return engine->save->event_state.player_collapse_recovery_event_state;
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
        return engine->save->event_state.rick_and_popuri_rush_to_sick_lillia_event_state;
    case VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE:
        return engine->save->event_state.rick_and_popuri_sick_lillia_followup_state;
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
        return engine->save->event_state.lillia_reads_rods_letter_event_state;
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
        return engine->save->event_state.rick_confronts_kai_about_popuri_event_state;
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
        return engine->save->event_state.karen_comforts_lonely_rick_event_state;
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
        return engine->save->event_state.popuri_asks_kai_for_necklace_event_state;
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
        return engine->save->event_state.popuri_plans_lillia_birthday_gift_event_state;
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
        return engine->save->event_state.barley_and_doug_discuss_joannas_phone_call_event_state;
    case VAR_UNKNOWN_003:
        return engine->save->event_state.unknown_003;
    case VAR_UNKNOWN_004:
        return engine->save->event_state.unknown_004;
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
        return engine->save->event_state.may_phone_call_with_joanna_event_state;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
        return engine->save->event_state.saibara_visits_ellen_event_1_state;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
        return engine->save->event_state.saibara_visits_ellen_event_2_state;
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
        return engine->save->event_state.gray_and_kai_friendship_event_state;
    case VAR_UNKNOWN_005:
        return engine->save->event_state.unknown_005;
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
        return engine->save->event_state.duke_grape_harvest_invitation_event_state;
    case VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_cliff_about_grape_harvest_job;
    case VAR_TOLD_GRAY_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_gray_about_grape_harvest_job;
    case VAR_TOLD_BASIL_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_basil_about_grape_harvest_job;
    case VAR_TOLD_JEFF_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_jeff_about_grape_harvest_job;
    case VAR_TOLD_CARTER_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_carter_about_grape_harvest_job;
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
        return engine->save->event_state.cliff_permanent_winery_job_event_state;
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
        return engine->save->event_state.cliff_winery_employment_status;
    case VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.duke_and_manna_missing_juice_argument_event_state;
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
        return engine->save->event_state.manna_flatters_jeff_event_state;
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
        return engine->save->event_state.basil_letter_advice_event_state;
    case VAR_BASIL_LETTER_ADVICE_CHOICE:
        return engine->save->event_state.basil_letter_advice_choice;
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
        return engine->save->event_state.basil_publishing_award_event_state;
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
        return engine->save->event_state.anna_cooking_lessons_invitation_event_state;
    case VAR_ANNA_COOKING_LESSONS_ACCEPTED:
        return engine->save->event_state.anna_cooking_lessons_accepted;
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
        return engine->save->event_state.anna_cooking_lesson_event_state;
    case VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT:
        return engine->save->event_state.anna_cooking_lessons_completed_count;
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
        return engine->save->event_state.mary_and_gray_book_and_health_event_state;
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
        return engine->save->event_state.mary_married_life_and_writing_event_state;
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE:
        return engine->save->event_state.farm_introduction_and_shipping_tutorial_state;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
        return engine->save->event_state.thomas_random_item_request_event_state;
    case VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX:
        return engine->save->event_state.thomas_random_item_requested_item_index;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE:
        return engine->save->event_state.thomas_random_item_request_choice;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
        return engine->save->event_state.thomas_random_item_request_delivery_state;
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
        return engine->save->event_state.harris_aja_letter_advice_event_state;
    case VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE:
        return engine->save->event_state.harris_aja_letter_advice_choice;
    case VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE:
        return engine->save->event_state.days_since_harris_aja_letter_advice;
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE:
        return engine->save->event_state.harris_aja_letter_rejection_followup_state;
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
        return engine->save->event_state.ellen_white_flower_legend_event_state;
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
        return engine->save->event_state.ellen_white_flower_discovery_event_state;
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
        return engine->save->event_state.ellen_grandfathers_hidden_letter_event_state;
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
        return engine->save->event_state.ellen_knits_stocking_event_state;
    case VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED:
        return engine->save->event_state.ellen_stocking_yarn_special_response_blocked;
    case VAR_UNKNOWN_006:
        return engine->save->event_state.unknown_006;
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
        return engine->save->event_state.elli_and_stu_play_together_event_state;
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
        return engine->save->event_state.won_offers_to_buy_jeffs_painting_event_state;
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
        return engine->save->event_state.jeff_and_sasha_store_credit_lesson_event_state;
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
        return engine->save->event_state.manna_ajas_departure_advice_from_friends_event_state;
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
        return engine->save->event_state.lillia_and_sasha_reminisce_about_jeffs_marriage_event_state;
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
        return engine->save->event_state.karen_and_duke_drinking_contest_event_state;
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
        return engine->save->event_state.won_and_karen_first_meeting_at_zacks_house_event_state;
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
        return engine->save->event_state.doctor_reflects_on_parents_and_medical_calling_event_state;
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
        return engine->save->event_state.jeff_blood_type_correction_event_state;
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
        return engine->save->event_state.elli_studies_medicine_for_ellens_legs_event_state;
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
        return engine->save->event_state.elli_treats_stus_cold_event_state;
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
        return engine->save->event_state.carter_confessional_dream_predicts_good_fortune_event_state;
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
        return engine->save->event_state.carter_church_back_door_mushroom_secret_event_state;
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
        return engine->save->event_state.player_sneaks_past_sleeping_carter_event_state;
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
        return engine->save->event_state.cliff_collapses_in_snow_event_state;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE:
        return engine->save->event_state.cliff_collapse_followup_event_state;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_DELAY_DAY_COUNTER:
        return engine->save->event_state.cliff_collapse_followup_delay_day_counter;
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
        return engine->save->event_state.cliff_leaves_mineral_town_event_state;
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.ann_mothers_death_anniversary_event_state;
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.doug_and_duke_argument_event_state;
    case VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE:
        return engine->save->event_state.doug_and_duke_argument_choice;
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
        return engine->save->event_state.ann_gives_doug_birthday_present_event_state;
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.ann_and_cliff_sibling_comparison_argument_event_state;
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
        return engine->save->event_state.popuri_brings_customers_to_kais_beach_cafe_event_state;
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
        return engine->save->event_state.kai_returns_for_summer_event_state;
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
        return engine->save->event_state.kai_return_greeting_event_state;
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
        return engine->save->event_state.kai_leaves_after_summer_event_state;
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
        return engine->save->event_state.gotz_loses_motivation_event_state;
    case VAR_GOTZ_WORK_SUSPENDED:
        return engine->save->event_state.gotz_work_suspended;
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
        return engine->save->event_state.gotz_regains_motivation_event_state;
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
        return engine->save->event_state.gotz_and_harris_patrol_discussion_event_state;
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
        return engine->save->event_state.zack_visits_sick_lillia_event_state;
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
        return engine->save->event_state.zack_gives_fishing_rod_event_state;
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
        return engine->save->event_state.zack_congratulates_catching_every_fish_event_state;
    case VAR_WON_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.won_introduction_event_state;
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
        return engine->save->event_state.won_apple_challenge_event_state;
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
        return engine->save->event_state.won_vase_purchase_event_state;
    case VAR_UNKNOWN_007:
        return engine->save->event_state.unknown_007;
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.van_introduction_event_state;
    case VAR_UNKNOWN_008:
        return engine->save->event_state.unknown_008;
    case VAR_UNKNOWN_009:
        return engine->save->event_state.unknown_009;
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.lou_or_ruby_introduction_event_state;
    case VAR_UNKNOWN_010:
        return engine->save->event_state.unknown_010;
    case VAR_UNKNOWN_011:
        return engine->save->event_state.unknown_011;
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
        return engine->save->event_state.harvest_sprite_tea_party_event_state;
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_first_offering_event_state;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_ten_offerings_matchmaking_event_state;
    case VAR_HARVEST_GODDESS_CHOSEN_AS_FAVORITE_VALUE:
        return engine->save->event_state.harvest_goddess_chosen_as_favorite_value;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE:
        return engine->save->event_state.harvest_goddess_ten_offerings_power_berry_state;
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_STATE:
        return engine->save->event_state.harvest_goddess_jewel_exchange_state;
    case VAR_UNKNOWN_012:
        return engine->save->event_state.unknown_012;
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_STATE:
        return engine->save->event_state.kappa_first_cucumber_offering_state;
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
        return engine->save->event_state.collect_power_berry_event_state;
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_STATE:
        return engine->save->event_state.kappa_mystic_berry_reward_state;
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
        return engine->save->event_state.kappa_daily_appearance_event_state;
    case VAR_KAPPA_JEWEL_EXCHANGE_STATE:
        return engine->save->event_state.kappa_jewel_exchange_state;
    case VAR_UNKNOWN_013:
        return engine->save->event_state.unknown_013;
    case VAR_UNKNOWN_SLOT_334:
        return engine->save->event_state.unknown_slot_334;
    case VAR_UNKNOWN_014:
        return engine->save->event_state.unknown_014;
    case VAR_UNKNOWN_015:
        return engine->save->event_state.unknown_015;
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_VARIANT_STATE:
        return engine->save->event_state.golden_lumber_anger_dialogue_variant_state;
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
        return engine->save->event_state.golden_lumber_anger_event_today_state;
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
        return engine->save->event_state.jewels_of_truth_exchange_retry_state;
    case VAR_JEWELS_OF_TRUTH_FOUND_COUNT:
        return engine->save->event_state.jewels_of_truth_found_count;
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
        return engine->save->event_state.jewels_of_truth_reward_state;
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
        return engine->save->event_state.shooting_star_wish_event_state;
    case VAR_UNKNOWN_016:
        return engine->save->event_state.unknown_016;
    case VAR_UNKNOWN_017:
        return engine->save->event_state.unknown_017;
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_10000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_100000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_1000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_10000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_100000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_1000000000_steps_state;
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_10000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_100000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_1000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_10000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_100000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_1000000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
        return engine->save->event_state.achievement_shipped_every_item_kind_state;
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
        return engine->save->event_state.achievement_caught_10000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
        return engine->save->event_state.achievement_caught_100000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_1000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_10000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_100000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_1000000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
        return engine->save->event_state.achievement_caught_every_fish_species_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_b100_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_b200_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_bottom_state;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
        return engine->save->event_state.achievement_collected_every_spring_mine_item_state;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
        return engine->save->event_state.achievement_collected_every_lake_mine_item_state;
    case VAR_HARVEST_GODDESS_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_anniversary_and_birthday_event_state;
    case VAR_HARVEST_GODDESS_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_fiftieth_anniversary_gift_event_state;
    case VAR_HARVEST_GODDESS_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_child_birthday_event_state;
    case VAR_HARVEST_GODDESS_FAMILY_EVENING_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_family_evening_event_state;
    case VAR_HARVEST_GODDESS_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_player_birthday_event_state;
    case VAR_HARVEST_GODDESS_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_pregnancy_event_state;
    case VAR_HARVEST_GODDESS_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_childbirth_event_state;
    case VAR_HARVEST_GODDESS_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_child_first_steps_event_state;
    case VAR_HARVEST_GODDESS_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_child_injury_event_state;
    case VAR_UNKNOWN_018:
        return engine->save->event_state.unknown_018;
    case VAR_UNKNOWN_019:
        return engine->save->event_state.unknown_019;
    case VAR_UNKNOWN_020:
        return engine->save->event_state.unknown_020;
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.new_year_rice_cake_festival_event_state;
    case VAR_UNKNOWN_021:
        return engine->save->event_state.unknown_021;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_karen;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_popuri;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_mary;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_elli;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_ann;
    case VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        return engine->save->event_state.festival_horse_race_invitation_event_state;
    case VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.festival_horse_race_player_entry_selected;
    case VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
        return engine->save->event_state.spring_festival_horse_race_festival_active;
    case VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT:
        return engine->save->event_state.spring_festival_horse_race_result;
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.cooking_festival_invitation_event_state;
    case VAR_COOKING_FESTIVAL_ACTIVE:
        return engine->save->event_state.cooking_festival_active;
    case VAR_COOKING_FESTIVAL_DISH_CATEGORY:
        return engine->save->event_state.cooking_festival_dish_category;
    case VAR_COOKING_FESTIVAL_COMPLETED:
        return engine->save->event_state.cooking_festival_completed;
    case VAR_COOKING_FESTIVAL_PLAYER_ENTERED:
        return engine->save->event_state.cooking_festival_player_entered;
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING:
        return engine->save->event_state.cooking_festival_player_dish_rating;
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
        return engine->save->event_state.frisbee_tournament_invitation_event_state;
    case VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED:
        return engine->save->event_state.frisbee_tournament_player_dog_entry_selected;
    case VAR_BEACH_DAY_FESTIVAL_ACTIVE:
        return engine->save->event_state.beach_day_festival_active;
    case VAR_FRISBEE_TOURNAMENT_RESULT:
        return engine->save->event_state.frisbee_tournament_result;
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.chicken_festival_invitation_event_state;
    case VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.chicken_festival_player_entry_selected;
    case VAR_CHICKEN_FESTIVAL_ACTIVE:
        return engine->save->event_state.chicken_festival_active;
    case VAR_CHICKEN_FESTIVAL_RESULT:
        return engine->save->event_state.chicken_festival_result;
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.cow_festival_invitation_event_state;
    case VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.cow_festival_player_entry_selected;
    case VAR_COW_FESTIVAL_SESSION_STATE:
        return engine->save->event_state.cow_festival_session_state;
    case VAR_COW_FESTIVAL_PLAYER_RESULT:
        return engine->save->event_state.cow_festival_player_result;
    case VAR_FIREWORKS_FESTIVAL_ACTIVE:
        return engine->save->event_state.fireworks_festival_active;
    case VAR_FIREWORKS_FESTIVAL_PARTNER:
        return engine->save->event_state.fireworks_festival_partner;
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.music_festival_invitation_event_state;
    case VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED:
        return engine->save->event_state.music_festival_player_performance_accepted;
    case VAR_MUSIC_FESTIVAL_ACTIVE:
        return engine->save->event_state.music_festival_active;
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.harvest_festival_invitation_event_state;
    case VAR_HARVEST_FESTIVAL_ACTIVE:
        return engine->save->event_state.harvest_festival_active;
    case VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED:
        return engine->save->event_state.harvest_festival_contributed_ingredient_accepted;
    case VAR_HARVEST_FESTIVAL_SESSION_PHASE:
        return engine->save->event_state.harvest_festival_session_phase;
    case VAR_UNKNOWN_022:
        return engine->save->event_state.unknown_022;
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.moon_viewing_festival_event_state;
    case VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX:
        return engine->save->event_state.festival_moon_viewing_partner_index;
    case VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        return engine->save->event_state.fall_festival_horse_race_invitation_event_state;
    case VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.fall_festival_horse_race_player_entry_selected;
    case VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
        return engine->save->event_state.fall_festival_horse_race_festival_active;
    case VAR_FALL_FESTIVAL_HORSE_RACE_RESULT:
        return engine->save->event_state.fall_festival_horse_race_result;
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.sheep_festival_invitation_event_state;
    case VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.sheep_festival_player_entry_selected;
    case VAR_SHEEP_FESTIVAL_ACTIVE:
        return engine->save->event_state.sheep_festival_active;
    case VAR_SHEEP_FESTIVAL_RESULT:
        return engine->save->event_state.sheep_festival_result;
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE:
        return engine->save->event_state.pumpkin_festival_may_treat_visit_state;
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE:
        return engine->save->event_state.pumpkin_festival_stu_treat_visit_state;
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE:
        return engine->save->event_state.pumpkin_festival_popuri_treat_visit_state;
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
        return engine->save->event_state.pumpkin_festival_farmhouse_spouse_event_state;
    case VAR_WINTER_THANKSGIVING_POPURI_VISIT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_popuri_visit_event_state;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_POPURI:
        return engine->save->event_state.winter_thanksgiving_gift_received_from_popuri;
    case VAR_WINTER_THANKSGIVING_ANN_VISIT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_ann_visit_event_state;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_ANN:
        return engine->save->event_state.winter_thanksgiving_gift_received_from_ann;
    case VAR_WINTER_THANKSGIVING_ELLI_VISIT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_elli_visit_event_state;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_ELLI:
        return engine->save->event_state.winter_thanksgiving_gift_received_from_elli;
    case VAR_WINTER_THANKSGIVING_KAREN_VISIT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_karen_visit_event_state;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_KAREN:
        return engine->save->event_state.winter_thanksgiving_gift_received_from_karen;
    case VAR_WINTER_THANKSGIVING_MARY_VISIT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_mary_visit_event_state;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_MARY:
        return engine->save->event_state.winter_thanksgiving_gift_received_from_mary;
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_farmhouse_spouse_gift_event_state;
    case VAR_UNKNOWN_SLOT_449:
        return engine->save->event_state.unknown_slot_449;
    case VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX:
        return engine->save->event_state.festival_starry_night_host_index;
    case VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_popuri_invitation_handled;
    case VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_ann_invitation_handled;
    case VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_elli_invitation_handled;
    case VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_karen_invitation_handled;
    case VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_mary_invitation_handled;
    case VAR_STARRY_NIGHT_POPURI_EVENT_STATE:
        return engine->save->event_state.starry_night_popuri_event_state;
    case VAR_STARRY_NIGHT_ANN_EVENT_STATE:
        return engine->save->event_state.starry_night_ann_event_state;
    case VAR_STARRY_NIGHT_ELLI_EVENT_STATE:
        return engine->save->event_state.starry_night_elli_event_state;
    case VAR_STARRY_NIGHT_KAREN_EVENT_STATE:
        return engine->save->event_state.starry_night_karen_event_state;
    case VAR_STARRY_NIGHT_MARY_EVENT_STATE:
        return engine->save->event_state.starry_night_mary_event_state;
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
        return engine->save->event_state.starry_night_farmhouse_spouse_event_state;
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
        return engine->save->event_state.thomas_stocking_delivery_event_state;
    case VAR_THOMAS_STOCKING_GIFT_SELECTION:
        return engine->save->event_state.thomas_stocking_gift_selection;
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.new_years_eve_noodle_festival_event_state;
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
        return engine->save->event_state.new_year_sunrise_event_state;
    case VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER:
        return engine->save->event_state.new_year_sunrise_scene_write_marker;
    case VAR_RECIPE_LEARNED_FROM_LILLIA:
        return engine->save->event_state.recipe_learned_from_lillia;
    case VAR_RECIPE_LEARNED_FROM_BARLEY:
        return engine->save->event_state.recipe_learned_from_barley;
    case VAR_RECIPE_LEARNED_FROM_SAIBARA:
        return engine->save->event_state.recipe_learned_from_saibara;
    case VAR_RECIPE_LEARNED_FROM_MANNA:
        return engine->save->event_state.recipe_learned_from_manna;
    case VAR_RECIPE_LEARNED_FROM_BASIL:
        return engine->save->event_state.recipe_learned_from_basil;
    case VAR_RECIPE_LEARNED_FROM_HARRIS:
        return engine->save->event_state.recipe_learned_from_harris;
    case VAR_RECIPE_LEARNED_FROM_ELLEN:
        return engine->save->event_state.recipe_learned_from_ellen;
    case VAR_RECIPE_LEARNED_FROM_SASHA:
        return engine->save->event_state.recipe_learned_from_sasha;
    case VAR_RECIPE_LEARNED_FROM_DOCTOR:
        return engine->save->event_state.recipe_learned_from_doctor;
    case VAR_RECIPE_LEARNED_FROM_CARTER:
        return engine->save->event_state.recipe_learned_from_carter;
    case VAR_RECIPE_LEARNED_FROM_DOUG:
        return engine->save->event_state.recipe_learned_from_doug;
    case VAR_RECIPE_LEARNED_FROM_KAI:
        return engine->save->event_state.recipe_learned_from_kai;
    case VAR_RECIPE_LEARNED_FROM_GOTZ:
        return engine->save->event_state.recipe_learned_from_gotz;
    case VAR_RECIPE_LEARNED_FROM_ZACK:
        return engine->save->event_state.recipe_learned_from_zack;
    case VAR_RECIPE_LEARNED_FROM_CHEF:
        return engine->save->event_state.recipe_learned_from_chef;
    case VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX:
        return engine->save->event_state.tv_card_collector_chisato_episode_index;
    case VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX:
        return engine->save->event_state.tv_my_dear_princess_episode_index;
    case VAR_TV_DUELING_CHEFS_EPISODE_INDEX:
        return engine->save->event_state.tv_dueling_chefs_episode_index;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX:
        return engine->save->event_state.tv_fairy_and_me_his_story_episode_index;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX:
        return engine->save->event_state.tv_fairy_and_me_her_story_episode_index;
    case VAR_TV_AARON_CHANGES_EPISODE_INDEX:
        return engine->save->event_state.tv_aaron_changes_episode_index;
    case VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX:
        return engine->save->event_state.tv_mechabot_ultror_episode_index;
    case VAR_TV_MECHABOT_ULTROR_ZERO_REMINDER_INDEX:
        return engine->save->event_state.tv_mechabot_ultror_zero_reminder_index;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX:
        return engine->save->event_state.tv_star_lily_bandit_girl_episode_index;
    case VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX:
        return engine->save->event_state.tv_st_emerald_academy_episode_index;
    case VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX:
        return engine->save->event_state.tv_mine_research_group_episode_index;
    case VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX:
        return engine->save->event_state.tv_mineral_town_friends_profile_index;
    case VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS:
        return engine->save->event_state.tv_harvest_goddess_number_game_progress;
    case VAR_TV_FISHING_HOUR_SEGMENT_INDEX:
        return engine->save->event_state.tv_fishing_hour_segment_index;
    case VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_van_dialogue_pending;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_dialogue_pending;
    case VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_ellen_dialogue_pending;
    case VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_barley_dialogue_pending;
    case VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_rick_dialogue_pending;
    case VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_thomas_dialogue_pending;
    case VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_jeff_dialogue_pending;
    case VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_carter_dialogue_pending;
    case VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_gotz_dialogue_pending;
    case VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_harvest_sprites_dialogue_pending;
    case VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_van_album_unlock_dialogue_pending;
    case VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS:
        return engine->save->event_state.gamecube_link_update_in_progress;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED:
        return engine->save->event_state.gamecube_link_lou_or_ruby_recipes_learned;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_REWARD_DIALOGUES_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_recipe_unlocks_pending;
    case VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE:
        return engine->save->event_state.gamecube_link_van_introduction_available;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE:
        return engine->save->event_state.gamecube_link_lou_or_ruby_introduction_available;
    case VAR_GAMECUBE_LINK_VACATION_VILLA_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_vacation_villa_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_VILLAGERS_MAX_FRIENDSHIP_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_villagers_max_friendship_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_crops_shipped_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_FARM_ANIMALS_MAX_AFFECTION_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_farm_animals_max_affection_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_minerals_shipped_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_fish_species_caught_milestone_recorded;
    case VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_one_million_steps_milestone_recorded;
    case VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_fifty_years_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_thousand_fish_caught_milestone_recorded;
    case VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_golden_lumber_on_farm_milestone_recorded;
    case VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_mountain_and_seaside_cottages_milestone_recorded;
    case VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_mythic_tool_milestone_recorded;
    case VAR_GAMECUBE_LINK_LEVEL:
        return engine->save->event_state.gamecube_link_level;
    case VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_refrigerator_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_FESTIVAL_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_festival_horse_race_prize_exchange_collected;
    case VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON:
        return engine->save->event_state.jewel_of_truth_purchased_from_won;
    case VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_calendar_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_bookshelf_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_harvest_goddess_math_quiz_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_dog_house_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_street_lamp_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_water_tank_collected;
    case VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_player_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_child_profile_level;
    case VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_takakura_profile_level;
    case VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_romana_profile_level;
    case VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_lumina_profile_level;
    case VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_sebastian_profile_level;
    case VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_wally_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_chris_profile_level;
    case VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_hugh_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_grant_profile_level;
    case VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_samantha_profile_level;
    case VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_kate_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_galen_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nina_profile_level;
    case VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_daryl_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_gustafa_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_cody_profile_level;
    case VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_kassey_profile_level;
    case VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_patrick_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_murrey_profile_level;
    case VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_tim_profile_level;
    case VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_lou_or_ruby_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nami_profile_level;
    case VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_rock_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_griffin_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_muffy_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_carter_profile_level;
    case VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_flora_profile_level;
    case VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_vesta_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_marlin_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_celia_profile_level;
    case VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_hardy_profile_level;
    case VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_van_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_mooky_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nak_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nic_profile_level;
    case VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_flak_profile_level;
    case VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START:
        return engine->save->event_state.golden_lumber_was_on_farm_at_day_start;
    case VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY:
        return engine->save->event_state.harvest_goddess_offering_made_today;
    case VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE:
        return engine->save->event_state.harvest_goddess_offering_reward_cycle;
    case VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY:
        return engine->save->event_state.kappa_cucumber_offering_made_today;
    case VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE:
        return engine->save->event_state.kappa_cucumber_offering_reward_cycle;
    case VAR_CHURCH_CONFESSION_USED_TODAY:
        return engine->save->event_state.church_confession_used_today;
    case VAR_ENTERED_FARMHOUSE_TODAY:
        return engine->save->event_state.entered_farmhouse_today;
    case VAR_HARVEST_GODDESS_MARRIAGE_BLESSING_RECEIVED:
        return engine->save->event_state.harvest_goddess_marriage_blessing_received;
    case VAR_SHARED_CALLED_SCRIPT_ARGUMENT:
        return engine->save->event_state.shared_called_script_argument;
    case VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.rick_and_karen_rival_wedding_routing_state;
    case VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.popuri_and_kai_rival_wedding_routing_state;
    case VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.mary_and_gray_rival_wedding_routing_state;
    case VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.elli_and_doctor_rival_wedding_routing_state;
    case VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.ann_and_cliff_rival_wedding_routing_state;
    case VAR_WEDDING_ANNIVERSARIES_ELAPSED:
        return engine->save->event_state.wedding_anniversaries_elapsed;
    case VAR_FESTIVAL_HORSE_RACE_POWER_BERRY_OBTAINED:
        return engine->save->event_state.festival_horse_race_power_berry_obtained;
    case VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED:
        return engine->save->event_state.frisbee_tournament_power_berry_obtained;
    }
    return 0;
}


extern "C" Animal * GetScriptAnimal(ScriptEngine * engine, MaryAnimalKind kind, i32 index);
extern "C" void UpdateScriptRomanceEvent(ScriptEngine * engine, u16 event_id,
    MaryCharacterId character, i32 value, u32 event_number, bool rival);

void ScriptEngine::VarSet(u32 variable_id, int value)
{
    int const previous = VarGet(variable_id);
    switch (variable_id) {
    case VAR_BEEHIVE_HONEY_AVAILABLE:
        if (value == 0 && save->farm.HasBeehiveHoney())
            save->farm.ClearBeehiveHoney();
        break;
    case VAR_STORED_LUMBER: {
        i32 const delta = static_cast<u32>(value) - save->farm.GetStoredLumberCount();
        if (delta >= 0)
            save->farm.AddStoredLumber(delta);
        else
            save->farm.SubtractStoredLumber(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_BARN_STORED_FODDER: {
        i32 const delta = static_cast<u32>(value) - save->farm.barn.GetStoredBushelCount();
        if (delta >= 0)
            save->farm.barn.AddStoredBushels(delta);
        else
            save->farm.barn.SubtractStoredBushels(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_COOP_STORED_CHICKEN_FEED: {
        i32 const delta = static_cast<u32>(value) - save->farm.coop.GetStoredBushelCount();
        if (delta >= 0)
            save->farm.coop.AddStoredBushels(delta);
        else
            save->farm.coop.SubtractStoredBushels(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_SPOUSE_CONTINUES_FAMILY_WORK:
        save->npcs.spouse_continues_family_work = value != 0;
        break;
    case VAR_CHILD_CAN_WALK: {
        Child * child = save->npcs.GetChild();
        if (child != nullptr && value != 0 && !child->CanWalk())
            child->SetCanWalk();
        break;
    }
    case VAR_HAS_VASE:
        if (!save->farm.farm_house.HasVase() && value != 0)
            save->farm.farm_house.AddVase();
        break;
    case VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED:
        save->event_state.frisbee_tournament_player_dog_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_DOG, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_DOG);
        }
        break;
    case VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        save->event_state.festival_horse_race_player_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_HORSE, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_HORSE);
        }
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        save->event_state.fall_festival_horse_race_player_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_HORSE, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_HORSE);
        }
        break;
    case VAR_HAS_STOCKING:
        save->farm.farm_house.AddStocking();
        if (scene != nullptr)
            scene->func_08016C10();
        break;
    case VAR_STOCKING_ARTICLE_ID:
        save->farm.farm_house.SetStockingArticleId(value);
        if (scene != nullptr)
            scene->func_08016C10();
        break;
    case VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE:
        save->npcs.SetUnk03_2(value);
        break;
    case VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT:
        save->event_state.spring_festival_horse_race_result = value;
        if (value != 0 && scene != nullptr) {
            MaryAnimalSlotIndex index = scene->GetContestAnimalIndex(ANIMAL_KIND_HORSE);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_HORSE, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_FRISBEE_TOURNAMENT_RESULT:
        save->event_state.frisbee_tournament_result = value;
        if (value != 0 && scene != nullptr) {
            MaryAnimalSlotIndex index = scene->GetContestAnimalIndex(ANIMAL_KIND_DOG);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_DOG, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_CHICKEN_FESTIVAL_RESULT:
        save->event_state.chicken_festival_result = value;
        if (value != 0 && scene != nullptr) {
            MaryAnimalSlotIndex index = scene->GetContestAnimalIndex(ANIMAL_KIND_CHICKEN);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_CHICKEN, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_COW_FESTIVAL_PLAYER_RESULT:
        save->event_state.cow_festival_player_result = value;
        if (value != 0 && scene != nullptr) {
            MaryAnimalSlotIndex index = scene->GetContestAnimalIndex(ANIMAL_KIND_COW);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_COW, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_RESULT:
        save->event_state.fall_festival_horse_race_result = value;
        if (value != 0 && scene != nullptr) {
            MaryAnimalSlotIndex index = scene->GetContestAnimalIndex(ANIMAL_KIND_HORSE);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_HORSE, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_SHEEP_FESTIVAL_RESULT:
        save->event_state.sheep_festival_result = value;
        if (value != 0 && scene != nullptr) {
            MaryAnimalSlotIndex index = scene->GetContestAnimalIndex(ANIMAL_KIND_SHEEP);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_SHEEP, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_KAREN_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAREN_BLACK_HEART_EVENT_STATE, CHARACTER_KAREN, value, 1, false);
        break;
    case VAR_KAREN_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAREN_PURPLE_HEART_EVENT_STATE, CHARACTER_KAREN, value, 2, false);
        break;
    case VAR_KAREN_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAREN_BLUE_HEART_EVENT_STATE, CHARACTER_KAREN, value, 3, false);
        break;
    case VAR_KAREN_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAREN_YELLOW_HEART_EVENT_STATE, CHARACTER_KAREN, value, 4, false);
        break;
    case VAR_KAREN_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAREN_PROPOSAL_EVENT_STATE, CHARACTER_KAREN, value, 5, false);
        break;
    case VAR_KAREN_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAREN_MARRIAGE_STATE, CHARACTER_KAREN, value, 6, false);
        break;
    case VAR_POPURI_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_BLACK_HEART_EVENT_STATE, CHARACTER_POPURI, value, 1, false);
        break;
    case VAR_POPURI_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_PURPLE_HEART_EVENT_STATE, CHARACTER_POPURI, value, 2, false);
        break;
    case VAR_POPURI_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_BLUE_HEART_EVENT_STATE, CHARACTER_POPURI, value, 3, false);
        break;
    case VAR_POPURI_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_YELLOW_HEART_EVENT_STATE, CHARACTER_POPURI, value, 4, false);
        break;
    case VAR_POPURI_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_PROPOSAL_EVENT_STATE, CHARACTER_POPURI, value, 5, false);
        break;
    case VAR_POPURI_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_MARRIAGE_STATE, CHARACTER_POPURI, value, 6, false);
        break;
    case VAR_ANN_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_BLACK_HEART_EVENT_STATE, CHARACTER_ANN, value, 1, false);
        break;
    case VAR_ANN_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_PURPLE_HEART_EVENT_STATE, CHARACTER_ANN, value, 2, false);
        break;
    case VAR_ANN_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_BLUE_HEART_EVENT_STATE, CHARACTER_ANN, value, 3, false);
        break;
    case VAR_ANN_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_YELLOW_HEART_EVENT_STATE, CHARACTER_ANN, value, 4, false);
        break;
    case VAR_ANN_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_PROPOSAL_EVENT_STATE, CHARACTER_ANN, value, 5, false);
        break;
    case VAR_ANN_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_MARRIAGE_STATE, CHARACTER_ANN, value, 6, false);
        break;
    case VAR_MARY_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_BLACK_HEART_EVENT_STATE, CHARACTER_MARY, value, 1, false);
        break;
    case VAR_MARY_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_PURPLE_HEART_EVENT_STATE, CHARACTER_MARY, value, 2, false);
        break;
    case VAR_MARY_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_BLUE_HEART_EVENT_STATE, CHARACTER_MARY, value, 3, false);
        break;
    case VAR_MARY_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_YELLOW_HEART_EVENT_STATE, CHARACTER_MARY, value, 4, false);
        break;
    case VAR_MARY_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_PROPOSAL_EVENT_STATE, CHARACTER_MARY, value, 5, false);
        break;
    case VAR_MARY_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_MARRIAGE_STATE, CHARACTER_MARY, value, 6, false);
        break;
    case VAR_ELLI_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_BLACK_HEART_EVENT_STATE, CHARACTER_ELLI, value, 1, false);
        break;
    case VAR_ELLI_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_PURPLE_HEART_EVENT_STATE, CHARACTER_ELLI, value, 2, false);
        break;
    case VAR_ELLI_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_BLUE_HEART_EVENT_STATE, CHARACTER_ELLI, value, 3, false);
        break;
    case VAR_ELLI_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_YELLOW_HEART_EVENT_STATE, CHARACTER_ELLI, value, 4, false);
        break;
    case VAR_ELLI_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_PROPOSAL_EVENT_STATE, CHARACTER_ELLI, value, 5, false);
        break;
    case VAR_ELLI_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_MARRIAGE_STATE, CHARACTER_ELLI, value, 6, false);
        break;
    case VAR_HARVEST_GODDESS_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_HARVEST_GODDESS_PROPOSAL_EVENT_STATE, CHARACTER_HARVEST_GODDESS, value, 5, false);
        break;
    case VAR_HARVEST_GODDESS_WEDDING_AND_NICKNAME_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_HARVEST_GODDESS_WEDDING_AND_NICKNAME_EVENT_STATE, CHARACTER_HARVEST_GODDESS, value, 6, false);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, CHARACTER_KAREN, value, 1, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_2_STATE, CHARACTER_KAREN, value, 2, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, CHARACTER_KAREN, value, 3, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_4_STATE, CHARACTER_KAREN, value, 4, true);
        break;
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_WEDDING_EVENT_STATE, CHARACTER_KAREN, value, 5, true);
        break;
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE, CHARACTER_KAREN, value, 5, true);
        break;
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, CHARACTER_KAREN, value, 5, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_1_STATE, CHARACTER_POPURI, value, 1, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_2_STATE, CHARACTER_POPURI, value, 2, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_3_STATE, CHARACTER_POPURI, value, 3, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_4_STATE, CHARACTER_POPURI, value, 4, true);
        break;
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_WEDDING_EVENT_STATE, CHARACTER_POPURI, value, 5, true);
        break;
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, CHARACTER_POPURI, value, 5, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE, CHARACTER_ANN, value, 1, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE, CHARACTER_ANN, value, 2, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE, CHARACTER_ANN, value, 3, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE, CHARACTER_ANN, value, 4, true);
        break;
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_WEDDING_EVENT_STATE, CHARACTER_ANN, value, 5, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, CHARACTER_ANN, value, 5, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_1_STATE, CHARACTER_MARY, value, 1, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_2_STATE, CHARACTER_MARY, value, 2, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_3_STATE, CHARACTER_MARY, value, 3, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_4_STATE, CHARACTER_MARY, value, 4, true);
        break;
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_WEDDING_EVENT_STATE, CHARACTER_MARY, value, 5, true);
        break;
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, CHARACTER_MARY, value, 5, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE, CHARACTER_ELLI, value, 1, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE, CHARACTER_ELLI, value, 2, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE, CHARACTER_ELLI, value, 3, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE, CHARACTER_ELLI, value, 4, true);
        break;
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE, CHARACTER_ELLI, value, 5, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, CHARACTER_ELLI, value, 5, true);
        break;
    case VAR_KAREN_NICKNAME_EVENT_STATE:
        save->event_state.karen_nickname_event_state = value;
        break;
    case VAR_POPURI_NICKNAME_EVENT_STATE:
        save->event_state.popuri_nickname_event_state = value;
        break;
    case VAR_ANN_NICKNAME_EVENT_STATE:
        save->event_state.ann_nickname_event_state = value;
        break;
    case VAR_MARY_NICKNAME_EVENT_STATE:
        save->event_state.mary_nickname_event_state = value;
        break;
    case VAR_ELLI_NICKNAME_EVENT_STATE:
        save->event_state.elli_nickname_event_state = value;
        break;
    case VAR_KAREN_PURPLE_HEART_EVENT_CHOICE:
        save->event_state.karen_purple_heart_event_choice = value;
        break;
    case VAR_POPURI_BLUE_HEART_EVENT_CHOICE:
        save->event_state.popuri_blue_heart_event_choice = value;
        break;
    case VAR_POPURI_YELLOW_HEART_EVENT_CHOICE:
        save->event_state.popuri_yellow_heart_event_choice = value;
        break;
    case VAR_ANN_PURPLE_HEART_EVENT_CHOICE:
        save->event_state.ann_purple_heart_event_choice = value;
        break;
    case VAR_ANN_BLUE_HEART_EVENT_CHOICE:
        save->event_state.ann_blue_heart_event_choice = value;
        break;
    case VAR_ANN_YELLOW_HEART_EVENT_CHOICE:
        save->event_state.ann_yellow_heart_event_choice = value;
        break;
    case VAR_MARY_PURPLE_HEART_EVENT_CHOICE:
        save->event_state.mary_purple_heart_event_choice = value;
        break;
    case VAR_ELLI_BLUE_HEART_EVENT_CHOICE:
        save->event_state.elli_blue_heart_event_choice = value;
        break;
    case VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.rick_karen_wedding_attendance_deferred = value;
        break;
    case VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.popuri_kai_wedding_attendance_deferred = value;
        break;
    case VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.ann_cliff_wedding_attendance_deferred = value;
        break;
    case VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.mary_gray_wedding_attendance_deferred = value;
        break;
    case VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.elli_doctor_wedding_attendance_deferred = value;
        break;
    case VAR_RICK_KAREN_WEDDING_MISSED:
        save->event_state.rick_karen_wedding_missed = value;
        break;
    case VAR_POPURI_KAI_WEDDING_MISSED:
        save->event_state.popuri_kai_wedding_missed = value;
        break;
    case VAR_ANN_CLIFF_WEDDING_MISSED:
        save->event_state.ann_cliff_wedding_missed = value;
        break;
    case VAR_MARY_GRAY_WEDDING_MISSED:
        save->event_state.mary_gray_wedding_missed = value;
        break;
    case VAR_ELLI_DOCTOR_WEDDING_MISSED:
        save->event_state.elli_doctor_wedding_missed = value;
        break;
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
        save->event_state.tv_shopping_refrigerator_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
        save->event_state.tv_shopping_shelf_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
        save->event_state.tv_shopping_kitchen_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
        save->event_state.tv_shopping_carpet_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
        save->event_state.tv_shopping_large_bed_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
        save->event_state.tv_shopping_knife_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
        save->event_state.tv_shopping_frying_pan_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
        save->event_state.tv_shopping_pot_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
        save->event_state.tv_shopping_mixer_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
        save->event_state.tv_shopping_whisk_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
        save->event_state.tv_shopping_rolling_pin_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
        save->event_state.tv_shopping_oven_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
        save->event_state.tv_shopping_seasoning_set_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
        save->event_state.tv_shopping_power_berry_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
        save->event_state.tv_shopping_mirror_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
        save->event_state.tv_shopping_clock_delivery_state = value;
        break;
    case VAR_POPURI_ANNIVERSARY_EVENT_STATE:
        save->event_state.popuri_anniversary_event_state = value;
        break;
    case VAR_POPURI_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.popuri_anniversary_morning_reminder_state = value;
        break;
    case VAR_ANN_ANNIVERSARY_EVENT_STATE:
        save->event_state.ann_anniversary_event_state = value;
        break;
    case VAR_ANN_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.ann_anniversary_morning_reminder_state = value;
        break;
    case VAR_ELLI_ANNIVERSARY_EVENT_STATE:
        save->event_state.elli_anniversary_event_state = value;
        break;
    case VAR_ELLI_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.elli_anniversary_morning_reminder_state = value;
        break;
    case VAR_KAREN_ANNIVERSARY_EVENT_STATE:
        save->event_state.karen_anniversary_event_state = value;
        break;
    case VAR_KAREN_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.karen_anniversary_morning_reminder_state = value;
        break;
    case VAR_MARY_ANNIVERSARY_EVENT_STATE:
        save->event_state.mary_anniversary_event_state = value;
        break;
    case VAR_MARY_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.mary_anniversary_morning_reminder_state = value;
        break;
    case VAR_POPURI_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.popuri_child_birthday_event_state = value;
        break;
    case VAR_ANN_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.ann_child_birthday_event_state = value;
        break;
    case VAR_ELLI_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.elli_child_birthday_event_state = value;
        break;
    case VAR_KAREN_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.karen_child_birthday_event_state = value;
        break;
    case VAR_MARY_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.mary_child_birthday_event_state = value;
        break;
    case VAR_POPURI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.popuri_family_event_child_stage_1_state = value;
        break;
    case VAR_ANN_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.ann_family_event_child_stage_1_state = value;
        break;
    case VAR_ELLI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.elli_family_event_child_stage_1_state = value;
        break;
    case VAR_KAREN_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.karen_family_event_child_stage_1_state = value;
        break;
    case VAR_MARY_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.mary_family_event_child_stage_1_state = value;
        break;
    case VAR_POPURI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.popuri_family_event_child_stage_2_state = value;
        break;
    case VAR_ANN_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.ann_family_event_child_stage_2_state = value;
        break;
    case VAR_ELLI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.elli_family_event_child_stage_2_state = value;
        break;
    case VAR_KAREN_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.karen_family_event_child_stage_2_state = value;
        break;
    case VAR_MARY_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.mary_family_event_child_stage_2_state = value;
        break;
    case VAR_POPURI_PREGNANCY_EVENT_STATE:
        save->event_state.popuri_pregnancy_event_state = value;
        break;
    case VAR_ANN_PREGNANCY_EVENT_STATE:
        save->event_state.ann_pregnancy_event_state = value;
        break;
    case VAR_ELLI_PREGNANCY_EVENT_STATE:
        save->event_state.elli_pregnancy_event_state = value;
        break;
    case VAR_KAREN_PREGNANCY_EVENT_STATE:
        save->event_state.karen_pregnancy_event_state = value;
        break;
    case VAR_MARY_PREGNANCY_EVENT_STATE:
        save->event_state.mary_pregnancy_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_PREGNANCY_EVENT_STATE:
        save->event_state.harvest_goddess_pregnancy_event_state = value;
        break;
    case VAR_POPURI_CHILDBIRTH_EVENT_STATE:
        save->event_state.popuri_childbirth_event_state = value;
        break;
    case VAR_ANN_CHILDBIRTH_EVENT_STATE:
        save->event_state.ann_childbirth_event_state = value;
        break;
    case VAR_ELLI_CHILDBIRTH_EVENT_STATE:
        save->event_state.elli_childbirth_event_state = value;
        break;
    case VAR_KAREN_CHILDBIRTH_EVENT_STATE:
        save->event_state.karen_childbirth_event_state = value;
        break;
    case VAR_MARY_CHILDBIRTH_EVENT_STATE:
        save->event_state.mary_childbirth_event_state = value;
        break;
    case VAR_POPURI_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.popuri_child_first_steps_event_state = value;
        break;
    case VAR_ANN_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.ann_child_first_steps_event_state = value;
        break;
    case VAR_ELLI_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.elli_child_first_steps_event_state = value;
        break;
    case VAR_KAREN_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.karen_child_first_steps_event_state = value;
        break;
    case VAR_MARY_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.mary_child_first_steps_event_state = value;
        break;
    case VAR_POPURI_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.popuri_spouse_collapse_event_state = value;
        break;
    case VAR_ANN_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.ann_spouse_collapse_event_state = value;
        break;
    case VAR_ELLI_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.elli_spouse_collapse_event_state = value;
        break;
    case VAR_KAREN_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.karen_spouse_collapse_event_state = value;
        break;
    case VAR_MARY_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.mary_spouse_collapse_event_state = value;
        break;
    case VAR_POPURI_CHILD_INJURY_EVENT_STATE:
        save->event_state.popuri_child_injury_event_state = value;
        break;
    case VAR_ANN_CHILD_INJURY_EVENT_STATE:
        save->event_state.ann_child_injury_event_state = value;
        break;
    case VAR_ELLI_CHILD_INJURY_EVENT_STATE:
        save->event_state.elli_child_injury_event_state = value;
        break;
    case VAR_KAREN_CHILD_INJURY_EVENT_STATE:
        save->event_state.karen_child_injury_event_state = value;
        break;
    case VAR_MARY_CHILD_INJURY_EVENT_STATE:
        save->event_state.mary_child_injury_event_state = value;
        break;
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
        save->event_state.barley_foal_offer_event_state = value;
        break;
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
        save->event_state.barley_horse_year_evaluation_event_state = value;
        break;
    case VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION:
        save->event_state.days_since_failed_horse_year_evaluation = value;
        break;
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
        save->event_state.barley_replacement_foal_event_state = value;
        break;
    case VAR_UNKNOWN_001:
        save->event_state.unknown_001 = value;
        break;
    case VAR_UNKNOWN_002:
        save->event_state.unknown_002 = value;
        break;
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
        save->event_state.festival_day_announcement_event_state = value;
        break;
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
        save->event_state.player_collapse_recovery_event_state = value;
        break;
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
        save->event_state.rick_and_popuri_rush_to_sick_lillia_event_state = value;
        break;
    case VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE:
        save->event_state.rick_and_popuri_sick_lillia_followup_state = value;
        break;
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
        save->event_state.lillia_reads_rods_letter_event_state = value;
        break;
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
        save->event_state.rick_confronts_kai_about_popuri_event_state = value;
        break;
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
        save->event_state.karen_comforts_lonely_rick_event_state = value;
        break;
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
        save->event_state.popuri_asks_kai_for_necklace_event_state = value;
        break;
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
        save->event_state.popuri_plans_lillia_birthday_gift_event_state = value;
        break;
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
        save->event_state.barley_and_doug_discuss_joannas_phone_call_event_state = value;
        break;
    case VAR_UNKNOWN_003:
        save->event_state.unknown_003 = value;
        break;
    case VAR_UNKNOWN_004:
        save->event_state.unknown_004 = value;
        break;
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
        save->event_state.may_phone_call_with_joanna_event_state = value;
        break;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
        save->event_state.saibara_visits_ellen_event_1_state = value;
        break;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
        save->event_state.saibara_visits_ellen_event_2_state = value;
        break;
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
        save->event_state.gray_and_kai_friendship_event_state = value;
        break;
    case VAR_UNKNOWN_005:
        save->event_state.unknown_005 = value;
        break;
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
        save->event_state.duke_grape_harvest_invitation_event_state = value;
        break;
    case VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_cliff_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_GRAY_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_gray_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_BASIL_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_basil_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_JEFF_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_jeff_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_CARTER_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_carter_about_grape_harvest_job = value;
        break;
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
        save->event_state.cliff_permanent_winery_job_event_state = value;
        break;
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
        save->event_state.cliff_winery_employment_status = value;
        break;
    case VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE:
        save->event_state.duke_and_manna_missing_juice_argument_event_state = value;
        break;
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
        save->event_state.manna_flatters_jeff_event_state = value;
        break;
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
        save->event_state.basil_letter_advice_event_state = value;
        break;
    case VAR_BASIL_LETTER_ADVICE_CHOICE:
        save->event_state.basil_letter_advice_choice = value;
        break;
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
        save->event_state.basil_publishing_award_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
        save->event_state.anna_cooking_lessons_invitation_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_ACCEPTED:
        save->event_state.anna_cooking_lessons_accepted = value;
        break;
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
        save->event_state.anna_cooking_lesson_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT:
        save->event_state.anna_cooking_lessons_completed_count = value;
        break;
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
        save->event_state.mary_and_gray_book_and_health_event_state = value;
        break;
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
        save->event_state.mary_married_life_and_writing_event_state = value;
        break;
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE:
        save->event_state.farm_introduction_and_shipping_tutorial_state = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
        save->event_state.thomas_random_item_request_event_state = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX:
        save->event_state.thomas_random_item_requested_item_index = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE:
        save->event_state.thomas_random_item_request_choice = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
        save->event_state.thomas_random_item_request_delivery_state = value;
        break;
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
        save->event_state.harris_aja_letter_advice_event_state = value;
        break;
    case VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE:
        save->event_state.harris_aja_letter_advice_choice = value;
        break;
    case VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE:
        save->event_state.days_since_harris_aja_letter_advice = value;
        break;
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE:
        save->event_state.harris_aja_letter_rejection_followup_state = value;
        break;
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
        save->event_state.ellen_white_flower_legend_event_state = value;
        break;
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
        save->event_state.ellen_white_flower_discovery_event_state = value;
        break;
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
        save->event_state.ellen_grandfathers_hidden_letter_event_state = value;
        break;
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
        save->event_state.ellen_knits_stocking_event_state = value;
        break;
    case VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED:
        save->event_state.ellen_stocking_yarn_special_response_blocked = value;
        break;
    case VAR_UNKNOWN_006:
        save->event_state.unknown_006 = value;
        break;
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
        save->event_state.elli_and_stu_play_together_event_state = value;
        break;
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
        save->event_state.won_offers_to_buy_jeffs_painting_event_state = value;
        break;
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
        save->event_state.jeff_and_sasha_store_credit_lesson_event_state = value;
        break;
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
        save->event_state.manna_ajas_departure_advice_from_friends_event_state = value;
        break;
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
        save->event_state.lillia_and_sasha_reminisce_about_jeffs_marriage_event_state = value;
        break;
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
        save->event_state.karen_and_duke_drinking_contest_event_state = value;
        break;
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
        save->event_state.won_and_karen_first_meeting_at_zacks_house_event_state = value;
        break;
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
        save->event_state.doctor_reflects_on_parents_and_medical_calling_event_state = value;
        break;
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
        save->event_state.jeff_blood_type_correction_event_state = value;
        break;
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
        save->event_state.elli_studies_medicine_for_ellens_legs_event_state = value;
        break;
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
        save->event_state.elli_treats_stus_cold_event_state = value;
        break;
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
        save->event_state.carter_confessional_dream_predicts_good_fortune_event_state = value;
        break;
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
        save->event_state.carter_church_back_door_mushroom_secret_event_state = value;
        break;
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
        save->event_state.player_sneaks_past_sleeping_carter_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
        save->event_state.cliff_collapses_in_snow_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE:
        save->event_state.cliff_collapse_followup_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_DELAY_DAY_COUNTER:
        save->event_state.cliff_collapse_followup_delay_day_counter = value;
        break;
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
        save->event_state.cliff_leaves_mineral_town_event_state = value;
        break;
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
        save->event_state.ann_mothers_death_anniversary_event_state = value;
        break;
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
        save->event_state.doug_and_duke_argument_event_state = value;
        break;
    case VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE:
        save->event_state.doug_and_duke_argument_choice = value;
        break;
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
        save->event_state.ann_gives_doug_birthday_present_event_state = value;
        break;
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
        save->event_state.ann_and_cliff_sibling_comparison_argument_event_state = value;
        break;
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
        save->event_state.popuri_brings_customers_to_kais_beach_cafe_event_state = value;
        break;
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
        save->event_state.kai_returns_for_summer_event_state = value;
        break;
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
        save->event_state.kai_return_greeting_event_state = value;
        break;
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
        save->event_state.kai_leaves_after_summer_event_state = value;
        break;
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
        save->event_state.gotz_loses_motivation_event_state = value;
        break;
    case VAR_GOTZ_WORK_SUSPENDED:
        save->event_state.gotz_work_suspended = value;
        break;
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
        save->event_state.gotz_regains_motivation_event_state = value;
        break;
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
        save->event_state.gotz_and_harris_patrol_discussion_event_state = value;
        break;
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
        save->event_state.zack_visits_sick_lillia_event_state = value;
        break;
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
        save->event_state.zack_gives_fishing_rod_event_state = value;
        break;
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
        save->event_state.zack_congratulates_catching_every_fish_event_state = value;
        break;
    case VAR_WON_INTRODUCTION_EVENT_STATE:
        save->event_state.won_introduction_event_state = value;
        break;
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
        save->event_state.won_apple_challenge_event_state = value;
        break;
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
        save->event_state.won_vase_purchase_event_state = value;
        break;
    case VAR_UNKNOWN_007:
        save->event_state.unknown_007 = value;
        break;
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
        save->event_state.van_introduction_event_state = value;
        break;
    case VAR_UNKNOWN_008:
        save->event_state.unknown_008 = value;
        break;
    case VAR_UNKNOWN_009:
        save->event_state.unknown_009 = value;
        break;
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
        save->event_state.lou_or_ruby_introduction_event_state = value;
        break;
    case VAR_UNKNOWN_010:
        save->event_state.unknown_010 = value;
        break;
    case VAR_UNKNOWN_011:
        save->event_state.unknown_011 = value;
        break;
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
        save->event_state.harvest_sprite_tea_party_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
        save->event_state.harvest_goddess_first_offering_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE:
        save->event_state.harvest_goddess_ten_offerings_matchmaking_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_CHOSEN_AS_FAVORITE_VALUE:
        save->event_state.harvest_goddess_chosen_as_favorite_value = value;
        break;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE:
        save->event_state.harvest_goddess_ten_offerings_power_berry_state = value;
        break;
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_STATE:
        save->event_state.harvest_goddess_jewel_exchange_state = value;
        break;
    case VAR_UNKNOWN_012:
        save->event_state.unknown_012 = value;
        break;
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_STATE:
        save->event_state.kappa_first_cucumber_offering_state = value;
        break;
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
        save->event_state.collect_power_berry_event_state = value;
        break;
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_STATE:
        save->event_state.kappa_mystic_berry_reward_state = value;
        break;
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
        save->event_state.kappa_daily_appearance_event_state = value;
        break;
    case VAR_KAPPA_JEWEL_EXCHANGE_STATE:
        save->event_state.kappa_jewel_exchange_state = value;
        break;
    case VAR_UNKNOWN_013:
        save->event_state.unknown_013 = value;
        break;
    case VAR_UNKNOWN_SLOT_334:
        save->event_state.unknown_slot_334 = value;
        break;
    case VAR_UNKNOWN_014:
        save->event_state.unknown_014 = value;
        break;
    case VAR_UNKNOWN_015:
        save->event_state.unknown_015 = value;
        break;
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_VARIANT_STATE:
        save->event_state.golden_lumber_anger_dialogue_variant_state = value;
        break;
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
        save->event_state.golden_lumber_anger_event_today_state = value;
        break;
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
        save->event_state.jewels_of_truth_exchange_retry_state = value;
        break;
    case VAR_JEWELS_OF_TRUTH_FOUND_COUNT:
        save->event_state.jewels_of_truth_found_count = value;
        break;
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
        save->event_state.jewels_of_truth_reward_state = value;
        break;
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
        save->event_state.shooting_star_wish_event_state = value;
        break;
    case VAR_UNKNOWN_016:
        save->event_state.unknown_016 = value;
        break;
    case VAR_UNKNOWN_017:
        save->event_state.unknown_017 = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
        save->event_state.achievement_walked_10000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
        save->event_state.achievement_walked_100000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
        save->event_state.achievement_walked_1000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
        save->event_state.achievement_walked_10000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
        save->event_state.achievement_walked_100000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
        save->event_state.achievement_walked_1000000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
        save->event_state.achievement_shipped_10000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
        save->event_state.achievement_shipped_100000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
        save->event_state.achievement_shipped_1000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
        save->event_state.achievement_shipped_10000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
        save->event_state.achievement_shipped_100000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
        save->event_state.achievement_shipped_1000000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
        save->event_state.achievement_shipped_every_item_kind_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
        save->event_state.achievement_caught_10000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
        save->event_state.achievement_caught_100000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
        save->event_state.achievement_caught_1000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
        save->event_state.achievement_caught_10000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
        save->event_state.achievement_caught_100000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
        save->event_state.achievement_caught_1000000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
        save->event_state.achievement_caught_every_fish_species_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
        save->event_state.achievement_reached_spring_mine_b100_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
        save->event_state.achievement_reached_spring_mine_b200_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
        save->event_state.achievement_reached_spring_mine_bottom_state = value;
        break;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
        save->event_state.achievement_collected_every_spring_mine_item_state = value;
        break;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
        save->event_state.achievement_collected_every_lake_mine_item_state = value;
        break;
    case VAR_HARVEST_GODDESS_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        save->event_state.harvest_goddess_anniversary_and_birthday_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.harvest_goddess_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.harvest_goddess_child_birthday_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_FAMILY_EVENING_EVENT_STATE:
        save->event_state.harvest_goddess_family_evening_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.harvest_goddess_player_birthday_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_CHILDBIRTH_EVENT_STATE:
        save->event_state.harvest_goddess_childbirth_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.harvest_goddess_child_first_steps_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_CHILD_INJURY_EVENT_STATE:
        save->event_state.harvest_goddess_child_injury_event_state = value;
        break;
    case VAR_UNKNOWN_018:
        save->event_state.unknown_018 = value;
        break;
    case VAR_UNKNOWN_019:
        save->event_state.unknown_019 = value;
        break;
    case VAR_UNKNOWN_020:
        save->event_state.unknown_020 = value;
        break;
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
        save->event_state.new_year_rice_cake_festival_event_state = value;
        break;
    case VAR_UNKNOWN_021:
        save->event_state.unknown_021 = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN:
        save->event_state.thanksgiving_gift_exchanged_with_karen = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI:
        save->event_state.thanksgiving_gift_exchanged_with_popuri = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY:
        save->event_state.thanksgiving_gift_exchanged_with_mary = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI:
        save->event_state.thanksgiving_gift_exchanged_with_elli = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN:
        save->event_state.thanksgiving_gift_exchanged_with_ann = value;
        break;
    case VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        save->event_state.festival_horse_race_invitation_event_state = value;
        break;
    case VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
        save->event_state.spring_festival_horse_race_festival_active = value;
        break;
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.cooking_festival_invitation_event_state = value;
        break;
    case VAR_COOKING_FESTIVAL_ACTIVE:
        save->event_state.cooking_festival_active = value;
        break;
    case VAR_COOKING_FESTIVAL_DISH_CATEGORY:
        save->event_state.cooking_festival_dish_category = value;
        break;
    case VAR_COOKING_FESTIVAL_COMPLETED:
        save->event_state.cooking_festival_completed = value;
        break;
    case VAR_COOKING_FESTIVAL_PLAYER_ENTERED:
        save->event_state.cooking_festival_player_entered = value;
        break;
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING:
        save->event_state.cooking_festival_player_dish_rating = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
        save->event_state.frisbee_tournament_invitation_event_state = value;
        break;
    case VAR_BEACH_DAY_FESTIVAL_ACTIVE:
        save->event_state.beach_day_festival_active = value;
        break;
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.chicken_festival_invitation_event_state = value;
        break;
    case VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.chicken_festival_player_entry_selected = value;
        break;
    case VAR_CHICKEN_FESTIVAL_ACTIVE:
        save->event_state.chicken_festival_active = value;
        break;
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.cow_festival_invitation_event_state = value;
        break;
    case VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.cow_festival_player_entry_selected = value;
        break;
    case VAR_COW_FESTIVAL_SESSION_STATE:
        save->event_state.cow_festival_session_state = value;
        break;
    case VAR_FIREWORKS_FESTIVAL_ACTIVE:
        save->event_state.fireworks_festival_active = value;
        break;
    case VAR_FIREWORKS_FESTIVAL_PARTNER:
        save->event_state.fireworks_festival_partner = value;
        break;
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.music_festival_invitation_event_state = value;
        break;
    case VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED:
        save->event_state.music_festival_player_performance_accepted = value;
        break;
    case VAR_MUSIC_FESTIVAL_ACTIVE:
        save->event_state.music_festival_active = value;
        break;
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.harvest_festival_invitation_event_state = value;
        break;
    case VAR_HARVEST_FESTIVAL_ACTIVE:
        save->event_state.harvest_festival_active = static_cast<MaryFestivalActivityPhase>(value);
        break;
    case VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED:
        save->event_state.harvest_festival_contributed_ingredient_accepted = value;
        break;
    case VAR_HARVEST_FESTIVAL_SESSION_PHASE:
        save->event_state.harvest_festival_session_phase = value;
        break;
    case VAR_UNKNOWN_022:
        save->event_state.unknown_022 = value;
        break;
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
        save->event_state.moon_viewing_festival_event_state = value;
        break;
    case VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX:
        save->event_state.festival_moon_viewing_partner_index = value;
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        save->event_state.fall_festival_horse_race_invitation_event_state = value;
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
        save->event_state.fall_festival_horse_race_festival_active = value;
        break;
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.sheep_festival_invitation_event_state = value;
        break;
    case VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.sheep_festival_player_entry_selected = value;
        break;
    case VAR_SHEEP_FESTIVAL_ACTIVE:
        save->event_state.sheep_festival_active = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE:
        save->event_state.pumpkin_festival_may_treat_visit_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE:
        save->event_state.pumpkin_festival_stu_treat_visit_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE:
        save->event_state.pumpkin_festival_popuri_treat_visit_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
        save->event_state.pumpkin_festival_farmhouse_spouse_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_POPURI_VISIT_EVENT_STATE:
        save->event_state.winter_thanksgiving_popuri_visit_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_POPURI:
        save->event_state.winter_thanksgiving_gift_received_from_popuri = value;
        break;
    case VAR_WINTER_THANKSGIVING_ANN_VISIT_EVENT_STATE:
        save->event_state.winter_thanksgiving_ann_visit_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_ANN:
        save->event_state.winter_thanksgiving_gift_received_from_ann = value;
        break;
    case VAR_WINTER_THANKSGIVING_ELLI_VISIT_EVENT_STATE:
        save->event_state.winter_thanksgiving_elli_visit_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_ELLI:
        save->event_state.winter_thanksgiving_gift_received_from_elli = value;
        break;
    case VAR_WINTER_THANKSGIVING_KAREN_VISIT_EVENT_STATE:
        save->event_state.winter_thanksgiving_karen_visit_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_KAREN:
        save->event_state.winter_thanksgiving_gift_received_from_karen = value;
        break;
    case VAR_WINTER_THANKSGIVING_MARY_VISIT_EVENT_STATE:
        save->event_state.winter_thanksgiving_mary_visit_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_RECEIVED_FROM_MARY:
        save->event_state.winter_thanksgiving_gift_received_from_mary = value;
        break;
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
        save->event_state.winter_thanksgiving_farmhouse_spouse_gift_event_state = value;
        break;
    case VAR_UNKNOWN_SLOT_449:
        save->event_state.unknown_slot_449 = value;
        break;
    case VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX:
        save->event_state.festival_starry_night_host_index = value;
        break;
    case VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED:
        save->event_state.starry_night_popuri_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED:
        save->event_state.starry_night_ann_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED:
        save->event_state.starry_night_elli_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED:
        save->event_state.starry_night_karen_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED:
        save->event_state.starry_night_mary_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_POPURI_EVENT_STATE:
        save->event_state.starry_night_popuri_event_state = value;
        break;
    case VAR_STARRY_NIGHT_ANN_EVENT_STATE:
        save->event_state.starry_night_ann_event_state = value;
        break;
    case VAR_STARRY_NIGHT_ELLI_EVENT_STATE:
        save->event_state.starry_night_elli_event_state = value;
        break;
    case VAR_STARRY_NIGHT_KAREN_EVENT_STATE:
        save->event_state.starry_night_karen_event_state = value;
        break;
    case VAR_STARRY_NIGHT_MARY_EVENT_STATE:
        save->event_state.starry_night_mary_event_state = value;
        break;
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
        save->event_state.starry_night_farmhouse_spouse_event_state = value;
        break;
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
        save->event_state.thomas_stocking_delivery_event_state = value;
        break;
    case VAR_THOMAS_STOCKING_GIFT_SELECTION:
        save->event_state.thomas_stocking_gift_selection = value;
        break;
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
        save->event_state.new_years_eve_noodle_festival_event_state = value;
        break;
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
        save->event_state.new_year_sunrise_event_state = value;
        break;
    case VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER:
        save->event_state.new_year_sunrise_scene_write_marker = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_LILLIA:
        save->event_state.recipe_learned_from_lillia = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_BARLEY:
        save->event_state.recipe_learned_from_barley = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_SAIBARA:
        save->event_state.recipe_learned_from_saibara = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_MANNA:
        save->event_state.recipe_learned_from_manna = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_BASIL:
        save->event_state.recipe_learned_from_basil = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_HARRIS:
        save->event_state.recipe_learned_from_harris = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_ELLEN:
        save->event_state.recipe_learned_from_ellen = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_SASHA:
        save->event_state.recipe_learned_from_sasha = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_DOCTOR:
        save->event_state.recipe_learned_from_doctor = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_CARTER:
        save->event_state.recipe_learned_from_carter = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_DOUG:
        save->event_state.recipe_learned_from_doug = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_KAI:
        save->event_state.recipe_learned_from_kai = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_GOTZ:
        save->event_state.recipe_learned_from_gotz = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_ZACK:
        save->event_state.recipe_learned_from_zack = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_CHEF:
        save->event_state.recipe_learned_from_chef = value;
        break;
    case VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX:
        save->event_state.tv_card_collector_chisato_episode_index = value;
        break;
    case VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX:
        save->event_state.tv_my_dear_princess_episode_index = value;
        break;
    case VAR_TV_DUELING_CHEFS_EPISODE_INDEX:
        save->event_state.tv_dueling_chefs_episode_index = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX:
        save->event_state.tv_fairy_and_me_his_story_episode_index = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX:
        save->event_state.tv_fairy_and_me_her_story_episode_index = value;
        break;
    case VAR_TV_AARON_CHANGES_EPISODE_INDEX:
        save->event_state.tv_aaron_changes_episode_index = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX:
        save->event_state.tv_mechabot_ultror_episode_index = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_ZERO_REMINDER_INDEX:
        save->event_state.tv_mechabot_ultror_zero_reminder_index = value;
        break;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX:
        save->event_state.tv_star_lily_bandit_girl_episode_index = value;
        break;
    case VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX:
        save->event_state.tv_st_emerald_academy_episode_index = value;
        break;
    case VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX:
        save->event_state.tv_mine_research_group_episode_index = value;
        break;
    case VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX:
        save->event_state.tv_mineral_town_friends_profile_index = value;
        break;
    case VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS:
        save->event_state.tv_harvest_goddess_number_game_progress = value;
        break;
    case VAR_TV_FISHING_HOUR_SEGMENT_INDEX:
        save->event_state.tv_fishing_hour_segment_index = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_van_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_ellen_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_barley_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING:
        save->event_state.gamecube_link_rick_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING:
        save->event_state.gamecube_link_thomas_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING:
        save->event_state.gamecube_link_jeff_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING:
        save->event_state.gamecube_link_carter_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING:
        save->event_state.gamecube_link_gotz_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING:
        save->event_state.gamecube_link_harvest_sprites_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING:
        save->event_state.gamecube_link_van_album_unlock_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS:
        save->event_state.gamecube_link_update_in_progress = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED:
        save->event_state.gamecube_link_lou_or_ruby_recipes_learned = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_REWARD_DIALOGUES_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_recipe_unlocks_pending = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE:
        save->event_state.gamecube_link_van_introduction_available = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE:
        save->event_state.gamecube_link_lou_or_ruby_introduction_available = value;
        break;
    case VAR_GAMECUBE_LINK_VACATION_VILLA_MILESTONE_RECORDED:
        save->event_state.gamecube_link_vacation_villa_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_VILLAGERS_MAX_FRIENDSHIP_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_villagers_max_friendship_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_crops_shipped_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_FARM_ANIMALS_MAX_AFFECTION_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_farm_animals_max_affection_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_minerals_shipped_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_fish_species_caught_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_one_million_steps_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_fifty_years_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_thousand_fish_caught_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED:
        save->event_state.gamecube_link_golden_lumber_on_farm_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED:
        save->event_state.gamecube_link_mountain_and_seaside_cottages_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED:
        save->event_state.gamecube_link_mythic_tool_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_LEVEL:
        save->event_state.gamecube_link_level = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED:
        save->event_state.jewel_of_truth_from_refrigerator_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_FESTIVAL_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED:
        save->event_state.jewel_of_truth_from_festival_horse_race_prize_exchange_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON:
        save->event_state.jewel_of_truth_purchased_from_won = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED:
        save->event_state.jewel_of_truth_from_calendar_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED:
        save->event_state.jewel_of_truth_from_bookshelf_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED:
        save->event_state.jewel_of_truth_from_harvest_goddess_math_quiz_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED:
        save->event_state.jewel_of_truth_from_dog_house_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED:
        save->event_state.jewel_of_truth_from_street_lamp_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED:
        save->event_state.jewel_of_truth_from_water_tank_collected = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_player_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_child_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_takakura_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_romana_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_lumina_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_sebastian_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_wally_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_chris_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_hugh_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_grant_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_samantha_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_kate_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_galen_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nina_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_daryl_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_gustafa_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_cody_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_kassey_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_patrick_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_murrey_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_tim_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_lou_or_ruby_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nami_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_rock_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_griffin_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_muffy_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_carter_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_flora_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_vesta_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_marlin_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_celia_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_hardy_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_van_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_mooky_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nak_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nic_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_flak_profile_level = value;
        break;
    case VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START:
        save->event_state.golden_lumber_was_on_farm_at_day_start = value;
        break;
    case VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY:
        save->event_state.harvest_goddess_offering_made_today = value;
        break;
    case VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE:
        save->event_state.harvest_goddess_offering_reward_cycle = value;
        break;
    case VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY:
        save->event_state.kappa_cucumber_offering_made_today = value;
        break;
    case VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE:
        save->event_state.kappa_cucumber_offering_reward_cycle = value;
        break;
    case VAR_CHURCH_CONFESSION_USED_TODAY:
        save->event_state.church_confession_used_today = value;
        break;
    case VAR_ENTERED_FARMHOUSE_TODAY:
        save->event_state.entered_farmhouse_today = value;
        break;
    case VAR_HARVEST_GODDESS_MARRIAGE_BLESSING_RECEIVED:
        save->event_state.harvest_goddess_marriage_blessing_received = value;
        break;
    case VAR_SHARED_CALLED_SCRIPT_ARGUMENT:
        save->event_state.shared_called_script_argument = value;
        break;
    case VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.rick_and_karen_rival_wedding_routing_state = value;
        break;
    case VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.popuri_and_kai_rival_wedding_routing_state = value;
        break;
    case VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.mary_and_gray_rival_wedding_routing_state = value;
        break;
    case VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.elli_and_doctor_rival_wedding_routing_state = value;
        break;
    case VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.ann_and_cliff_rival_wedding_routing_state = value;
        break;
    case VAR_WEDDING_ANNIVERSARIES_ELAPSED:
        save->event_state.wedding_anniversaries_elapsed = value;
        break;
    case VAR_FESTIVAL_HORSE_RACE_POWER_BERRY_OBTAINED:
        save->event_state.festival_horse_race_power_berry_obtained = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED:
        save->event_state.frisbee_tournament_power_berry_obtained = value;
        break;
    }

    int const stored = VarGet(variable_id);
    switch (variable_id) {
    case VAR_KAREN_BLACK_HEART_EVENT_STATE:
    case VAR_KAREN_PURPLE_HEART_EVENT_STATE:
    case VAR_KAREN_BLUE_HEART_EVENT_STATE:
    case VAR_KAREN_YELLOW_HEART_EVENT_STATE:
    case VAR_KAREN_PROPOSAL_EVENT_STATE:
    case VAR_KAREN_MARRIAGE_STATE:
    case VAR_KAREN_NICKNAME_EVENT_STATE:
    case VAR_POPURI_BLACK_HEART_EVENT_STATE:
    case VAR_POPURI_PURPLE_HEART_EVENT_STATE:
    case VAR_POPURI_BLUE_HEART_EVENT_STATE:
    case VAR_POPURI_YELLOW_HEART_EVENT_STATE:
    case VAR_POPURI_PROPOSAL_EVENT_STATE:
    case VAR_POPURI_MARRIAGE_STATE:
    case VAR_POPURI_NICKNAME_EVENT_STATE:
    case VAR_ANN_BLACK_HEART_EVENT_STATE:
    case VAR_ANN_PURPLE_HEART_EVENT_STATE:
    case VAR_ANN_BLUE_HEART_EVENT_STATE:
    case VAR_ANN_YELLOW_HEART_EVENT_STATE:
    case VAR_ANN_PROPOSAL_EVENT_STATE:
    case VAR_ANN_MARRIAGE_STATE:
    case VAR_ANN_NICKNAME_EVENT_STATE:
    case VAR_MARY_BLACK_HEART_EVENT_STATE:
    case VAR_MARY_PURPLE_HEART_EVENT_STATE:
    case VAR_MARY_BLUE_HEART_EVENT_STATE:
    case VAR_MARY_YELLOW_HEART_EVENT_STATE:
    case VAR_MARY_PROPOSAL_EVENT_STATE:
    case VAR_MARY_MARRIAGE_STATE:
    case VAR_MARY_NICKNAME_EVENT_STATE:
    case VAR_ELLI_BLACK_HEART_EVENT_STATE:
    case VAR_ELLI_PURPLE_HEART_EVENT_STATE:
    case VAR_ELLI_BLUE_HEART_EVENT_STATE:
    case VAR_ELLI_YELLOW_HEART_EVENT_STATE:
    case VAR_ELLI_PROPOSAL_EVENT_STATE:
    case VAR_ELLI_MARRIAGE_STATE:
    case VAR_ELLI_NICKNAME_EVENT_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
    case VAR_POPURI_ANNIVERSARY_EVENT_STATE:
    case VAR_POPURI_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_ANN_ANNIVERSARY_EVENT_STATE:
    case VAR_ANN_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_ELLI_ANNIVERSARY_EVENT_STATE:
    case VAR_ELLI_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_KAREN_ANNIVERSARY_EVENT_STATE:
    case VAR_KAREN_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_MARY_ANNIVERSARY_EVENT_STATE:
    case VAR_MARY_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_POPURI_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_ANN_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_ELLI_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_KAREN_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_MARY_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_POPURI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_ANN_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_ELLI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_KAREN_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_MARY_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_POPURI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_ANN_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_ELLI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_KAREN_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_MARY_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_POPURI_PREGNANCY_EVENT_STATE:
    case VAR_ANN_PREGNANCY_EVENT_STATE:
    case VAR_ELLI_PREGNANCY_EVENT_STATE:
    case VAR_KAREN_PREGNANCY_EVENT_STATE:
    case VAR_MARY_PREGNANCY_EVENT_STATE:
    case VAR_POPURI_CHILDBIRTH_EVENT_STATE:
    case VAR_ANN_CHILDBIRTH_EVENT_STATE:
    case VAR_ELLI_CHILDBIRTH_EVENT_STATE:
    case VAR_KAREN_CHILDBIRTH_EVENT_STATE:
    case VAR_MARY_CHILDBIRTH_EVENT_STATE:
    case VAR_POPURI_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_ANN_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_ELLI_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_KAREN_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_MARY_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_POPURI_CHILD_INJURY_EVENT_STATE:
    case VAR_ANN_CHILD_INJURY_EVENT_STATE:
    case VAR_ELLI_CHILD_INJURY_EVENT_STATE:
    case VAR_KAREN_CHILD_INJURY_EVENT_STATE:
    case VAR_MARY_CHILD_INJURY_EVENT_STATE:
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
    case VAR_UNKNOWN_001:
    case VAR_UNKNOWN_002:
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
    case VAR_UNKNOWN_003:
    case VAR_UNKNOWN_004:
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
    case VAR_UNKNOWN_005:
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
    case VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE:
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE:
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE:
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
    case VAR_UNKNOWN_006:
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
    case VAR_WON_INTRODUCTION_EVENT_STATE:
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
    case VAR_UNKNOWN_008:
    case VAR_UNKNOWN_009:
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
    case VAR_UNKNOWN_010:
    case VAR_UNKNOWN_011:
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE:
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE:
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_STATE:
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_STATE:
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_STATE:
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
    case VAR_KAPPA_JEWEL_EXCHANGE_STATE:
    case VAR_UNKNOWN_SLOT_334:
    case VAR_UNKNOWN_014:
    case VAR_UNKNOWN_015:
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_VARIANT_STATE:
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
    case VAR_UNKNOWN_017:
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
    case VAR_HARVEST_GODDESS_PROPOSAL_EVENT_STATE:
    case VAR_HARVEST_GODDESS_WEDDING_AND_NICKNAME_EVENT_STATE:
    case VAR_HARVEST_GODDESS_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_HARVEST_GODDESS_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_FAMILY_EVENING_EVENT_STATE:
    case VAR_HARVEST_GODDESS_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_PREGNANCY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_CHILDBIRTH_EVENT_STATE:
    case VAR_HARVEST_GODDESS_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_HARVEST_GODDESS_CHILD_INJURY_EVENT_STATE:
    case VAR_UNKNOWN_018:
    case VAR_UNKNOWN_019:
    case VAR_UNKNOWN_020:
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
    case VAR_UNKNOWN_021:
    case VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
    case VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_COOKING_FESTIVAL_ACTIVE:
    case VAR_COOKING_FESTIVAL_COMPLETED:
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
    case VAR_BEACH_DAY_FESTIVAL_ACTIVE:
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_CHICKEN_FESTIVAL_ACTIVE:
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_COW_FESTIVAL_SESSION_STATE:
    case VAR_FIREWORKS_FESTIVAL_ACTIVE:
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_MUSIC_FESTIVAL_ACTIVE:
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_HARVEST_FESTIVAL_ACTIVE:
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
    case VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
    case VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_SHEEP_FESTIVAL_ACTIVE:
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE:
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE:
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE:
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
    case VAR_WINTER_THANKSGIVING_POPURI_VISIT_EVENT_STATE:
    case VAR_WINTER_THANKSGIVING_ANN_VISIT_EVENT_STATE:
    case VAR_WINTER_THANKSGIVING_ELLI_VISIT_EVENT_STATE:
    case VAR_WINTER_THANKSGIVING_KAREN_VISIT_EVENT_STATE:
    case VAR_WINTER_THANKSGIVING_MARY_VISIT_EVENT_STATE:
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
    case VAR_UNKNOWN_SLOT_449:
    case VAR_STARRY_NIGHT_POPURI_EVENT_STATE:
    case VAR_STARRY_NIGHT_ANN_EVENT_STATE:
    case VAR_STARRY_NIGHT_ELLI_EVENT_STATE:
    case VAR_STARRY_NIGHT_KAREN_EVENT_STATE:
    case VAR_STARRY_NIGHT_MARY_EVENT_STATE:
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
        if (stored != previous) {
            switch (stored) {
            case 1:
                if (scene != nullptr)
                    scene->TalkResetUi();
                save->event_state.RegisterEventVariable(variable_id);
                break;
            case 0:
            case 2:
                save->event_state.RemoveEventVariable(variable_id);
                break;
            }
        }
        break;
    }
}

#include "farm.hh"

extern "C" bool CanStoreScriptTool(ScriptEngine * engine, u32 tool_id);

bool CanStoreScriptTool(ScriptEngine * engine, u32 tool_id)
{
    ToolStack & stack =
        engine->save->farmer.held_tool;

    if (stack.IsEmpty())
        return true;

    if (stack.GetTool().GetId() == tool_id && stack.GetAmount() != 0x63)
        return true;

    if (engine->save->farmer.rucksack
            .GetAvailableSpaceForTool(tool_id) != 0)
        return true;

    if (engine->save->farm.farm_house
            .tool_chest.GetAvailableSpaceFor(tool_id) != 0)
        return true;

    return false;
}

EC bool CanStoreScriptFood(ScriptEngine * engine, u32 food_id)
{
    if (IsHeldItemEmpty(&engine->save->farmer.held_item))
        return true;
    if (engine->save->farmer.rucksack.GetEmptyItemSlotCount() != 0)
        return true;
    Fridge * fridge = engine->save->farm.farm_house.GetFridge();
    if (fridge != nullptr && fridge->GetAvailableSpaceFor(food_id) != 0)
        return true;
    return false;
}

EC bool CanStoreScriptArticle(ScriptEngine * engine, u32 article_id)
{
    if (IsHeldItemEmpty(&engine->save->farmer.held_item))
        return true;
    if (engine->save->farmer.rucksack.GetEmptyItemSlotCount() != 0)
        return true;
    Shelf * shelf = engine->save->farm.farm_house.GetShelf();
    if (shelf != nullptr && shelf->GetAvailableSpaceFor(article_id) != 0)
        return true;
    return false;
}

EC bool HasScriptArticle(ScriptEngine * engine, u32 article_id)
{
    HeldItem const & held = engine->save->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HeldItem::KIND_ARTICLE) {
        Article article = held.GetArticle();
        bool matches = article.GetId() == article_id;
        if (matches)
            return true;
    }
    u32 slot = engine->save->farmer.rucksack.GetFirstSlotWithArticle(article_id);
    if (slot != static_cast<u32>(-1))
        return true;
    Shelf * shelf = engine->save->farm.farm_house.GetShelf();
    if (shelf != nullptr && shelf->GetFirstSlotWith(article_id) != slot)
        return true;
    return false;
}

EC bool HasScriptFood(ScriptEngine * engine, u32 food_id)
{
    HeldItem const & held = engine->save->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HeldItem::KIND_FOOD) {
        Food food = GetHeldFood(&held);
        bool matches = food.GetId() == food_id;
        if (matches)
            return true;
    }
    u32 slot = engine->save->farmer.rucksack.GetFirstSlotWithFood(food_id);
    if (slot != static_cast<u32>(-1))
        return true;
    Fridge * fridge = engine->save->farm.farm_house.GetFridge();
    if (fridge != nullptr && fridge->GetFirstSlotWith(food_id) != slot)
        return true;
    return false;
}

EC bool HasScriptTool(ScriptEngine * engine, u32 tool_id)
{
    ToolStack const & stack = engine->save->farmer.held_tool;
    if (!stack.IsEmpty()) {
        Tool tool = stack.GetTool();
        bool matches = tool.GetId() == tool_id;
        if (matches)
            return true;
    }
    GameStateSaveImage * const & saved_state = engine->save;
    u32 slot = saved_state->farmer.rucksack.GetFirstSlotWithTool(tool_id);
    if (slot != static_cast<u32>(-1))
        return true;
    if (saved_state->farm.farm_house.tool_chest.GetFirstSlotWith(tool_id) != slot)
        return true;
    return false;
}

EC Animal * GetScriptAnimal(ScriptEngine * engine, MaryAnimalKind kind, i32 index)
{
    Animal * animal = nullptr;
    switch (kind) {
    case ANIMAL_KIND_HORSE:
        animal = engine->save->farm.GetHorse();
        break;
    case ANIMAL_KIND_COW:
        if (index < static_cast<i32>(engine->save->farm.barn.GetCapacity()))
            animal = engine->save->farm.barn.GetCow(index);
        break;
    case ANIMAL_KIND_SHEEP:
        if (index < static_cast<i32>(engine->save->farm.barn.GetCapacity()))
            animal = engine->save->farm.barn.GetSheep(index);
        break;
    case ANIMAL_KIND_CHICKEN:
        if (index < static_cast<i32>(engine->save->farm.coop.GetCapacity()))
            animal = engine->save->farm.coop.GetChicken(index);
        break;
    case ANIMAL_KIND_DOG:
        animal = &engine->save->dog;
        break;
    }
    return animal;
}



#include FOMT_TEXT_INCLUDE(script_engine.cc)
