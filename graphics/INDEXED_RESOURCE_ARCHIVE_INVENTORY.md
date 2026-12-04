# Label-bound IndexedResourceArchive inventory

> Build-workflow update (2026-10-04): The old per-family `gfx-*` targets
> and Python extraction, preview, and inventory helpers have been retired.
> Their audit observations below are retained as historical evidence, not as
> current build instructions. Assets are generated beside authored sources
> and included at link time; see the [current workflow](README.md).
> Removed helpers can be recovered from Git revision `31411d1d` if an old
> audit must be reproduced. Normal builds do not read baserom or patch ROMs.

This inventory was originally generated from DE records already bounded by
the project, then validated against the native archive header. Some rows have
since moved to source-owned linking; their physical bounds remain recorded.
It is not
a blind ROM scan and does not claim that every parseable byte sequence is an
image resource. `different` means that the complete DE archive payload does
not occur verbatim in that regional ROM. Such records either retain a
separate per-region pipeline or remain pending audit; they are never treated
as a shared payload.

| Label | JP | US | EU | DE | Length | Header counts | Entries | Source status |
| --- | --- | --- | --- | --- | ---: | --- | ---: | --- |
| `gUiNavigationArrowArchive` | `0x2AD1F0` | `0x527094` | `0x5270F0` | `0x2AE130` | `0x1A4` | 4, 8, 7, 4, 1, 0 | 8 | source-owned direct link, four-region shared: `graphics/shared_resource_08527094/` |
| `gWorldMapSpriteArchive` | `0x3ED1BC` | `0x667060` | `0x6670BC` | `0x3EE0FC` | `0x840` | 3, 16, 3, 52, 2, 0 | 16 | source-owned direct link, four-region shared: `graphics/small_companion_archive/` |
| `gCommonIndexedResourceArchive` | `0x3ED9FC` | `0x6678A0` | `0x6678FC` | `0x3EE93C` | `0x12848` | 493, 500, 101, 1624, 342, 0 | 532 | source-owned direct link, four-region shared: `graphics/common_resource_archive/` |
| `gWorldBeachHouseSpriteArchive` | `0x479108` | `0x6F2FAC` | `0x6F3008` | `0x47A048` | `0x31FC` | 4, 16, 2, 384, 4, 0 | 16 | source-owned direct link, four-region shared: `graphics/shared_resource_086f2fac/` |
| `gWorldFireplaceSpriteArchive` | `0x480BDC` | `0x6FAA80` | `0x6FAADC` | `0x481B1C` | `0x584` | 3, 9, 1, 36, 1, 0 | 9 | source-owned direct link, four-region shared: `graphics/shared_resource_086faa80/` |
| `gCharacterEmotionBubbleArchive` | `0x4A3678` | `0x71D51C` | `0x71D578` | `0x4A45B8` | `0x13BC` | 11, 33, 1, 132, 1, 0 | 47 | source-owned direct link, region-local: `graphics/regional_resource_0871d51c/` |
| `gUnk_0871E7A8` | `0x4A4910` | `0x71E7A8` | `0x71E804` | `0x4A5974` | `0x504` | 8, 8, 1, 32, 1, 0 | 8 | rebuild, four-region shared: `graphics/ui/menu_resource_archive/` |
| `gWorldRainSpriteArchive` | `0x4A4E14` | `0x71ECAC` | `0x71ED08` | `0x4A5E78` | `0x128` | 1, 5, 1, 4, 1, 0 | 4 | rebuild, four-region shared: `graphics/shared_resource_0871ecac/` |
| `gWorldSnowSpriteArchive` | `0x4A4F3C` | `0x71EDD4` | `0x71EE30` | `0x4A5FA0` | `0x12C` | 1, 5, 1, 4, 1, 0 | 5 | rebuild, four-region shared: `graphics/shared_resource_0871edd4/` |
| `gWorldTelevisionProgramArchive` | `0x4A5068` | `0x71EF00` | `0x71EF5C` | `0x4A60CC` | `0x6EA0` | 27, 102, 1, 768, 46, 0 | 124 | source-owned direct link, four-region shared: `graphics/large_resource_archive/` |
| `gEventScrollingSpriteArchive` | `0x4ABF08` | `0x725DA0` | `0x725DFC` | `0x4ACF6C` | `0xF2C` | 6, 6, 20, 109, 2, 0 | 6 | source-owned direct link, four-region shared: `graphics/shared_resource_08725da0/` |
| `gMoonViewingSpriteArchive` | `0x4ACE34` | `0x726CCC` | `0x726D28` | `0x4ADE98` | `0x69C` | 1, 1, 9, 48, 1, 0 | 1 | source-owned direct link, four-region shared: `graphics/shared_resource_08726ccc/` |
| `gEventStarSparkleSpriteArchive` | `0x4AD4D0` | `0x727368` | `0x7273C4` | `0x4AE534` | `0x70C` | 3, 21, 68, 22, 1, 0 | 37 | source-owned direct link, four-region shared: `graphics/shared_resource_08727368/` |
| `gNewYearSunriseSpriteArchive` | `0x4ADBDC` | `0x727A74` | `0x727AD0` | `0x4AEC40` | `0x794` | 1, 1, 36, 49, 1, 0 | 1 | source-owned direct link, four-region shared: `graphics/shared_resource_08727a74/` |
| `gUiHandCursorArchive` | `0x4AE370` | `0x728208` | `0x728264` | `0x4AF3D4` | `0x118` | 1, 3, 3, 4, 1, 0 | 4 | source-owned direct link, JP/overseas assets: `graphics/regional_resource_08728208/` |
| `gUnk_08728320` | `0x4AE488` | `0x728320` | `0x72837C` | `0x4AF4EC` | `0x105C` | 7, 21, 32, 107, 1, 0 | 21 | source-owned direct link, four-region shared: `graphics/shared_resource_08728320/` |
| `gDialogueChoiceCursorArchive` | `0x4AF4E4` | `0x72937C` | `0x7293D8` | `0x4B0548` | `0xE4` | 1, 3, 1, 3, 1, 0 | 3 | rebuild, four-region shared: `graphics/shared_resource_0872937c/` |
| `gChickenFestivalMatchBackdropArchive` | `0x4AF5C8` | `0x729460` | `0x7294BC` | `0x4B062C` | `0x2A04` | 1, 3, 9, 330, 1, 0 | 3 | source-owned direct link, four-region shared: `graphics/shared_resource_08729460/` |
| `gMinigameClearBannerArchive` | `0x4B1FCC` | `0x72BE64` | `0x72BEC0` | `0x4B3030` | `0x874` | 1, 1, 4, 64, 1, 0 | 1 | source-owned direct link, regional shared/DE layouts: `graphics/regional_resource_0872be64/` |
| `gFrisbeeInterfaceSpriteArchive` | `0x4B3FAC` | `0x72DE44` | `0x72DEA0` | `0x4B5118` | `0x1034` shared / `0x10CC` DE | 27, 27, 6, 106, 1, 0 shared / 27, 27, 9, 110, 1, 0 DE | 27 | source-owned direct link, shared/DE layouts: `graphics/regional_resource_0872de44/` |
| `gHorseRaceLaneMarkerArchive` | `0x4B4FE0` | `0x72EE78` | `0x72EED4` | `0x4B61E4` | `0x2A4` | 4, 4, 1, 16, 1, 0 | 4 | source-owned direct link, four-region shared: `graphics/shared_resource_0872ee78/` |
| `gChickenFestivalLeftFacingPortraitsArchive` | `0x4B7CA8` | `0x731B40` | `0x731B9C` | `0x4B8EAC` | `0x6604` | 20, 20, 13, 794, 3, 0 | 20 | source-owned direct link, four-region shared: `graphics/shared_resource_08731b40/` |
| `gChickenFestivalRoundLabelArchive` | `0x4BE2AC` | `0x738144` | `0x7381A0` | `0x4BF4B0` | `0x994` | 3, 3, 2, 72, 1, 0 | 3 | source-owned direct link, common tables / regional tiles: `graphics/regional_resource_08738144/` |
| `gFrisbeeGoodBannerArchive` | `0x4C0850` | `0x73A6E8` | `0x73A744` | `0x4C1A54` | `0x76C` | 1, 1, 3, 56, 1, 0 | 1 | source-owned direct link, common tables / DE-specific tiles: `graphics/regional_resource_0873a6e8/` |
| `gAnimalCareFeedSpriteArchive` | `0x4C0FBC` | `0x73AE54` | `0x73AEB0` | `0x4C21C0` | `0x174` | 2, 2, 1, 8, 1, 0 | 2 | linked from indexed PNG, no baserom input or post-link patch: `graphics/shared_resource_0873ae54/` |
| `gChickenFestivalRightFacingPortraitArchive` | `0x4C1130` | `0x73AFC8` | `0x73B024` | `0x4C2334` | `0xE5C` | 1, 1, 9, 110, 1, 0 | 1 | source-owned direct link, four-region shared: `graphics/shared_resource_0873afc8/` |
| `gHorseRaceTrackDustArchive` | `0x4C2E1C` | `0x73CCB4` | `0x73CD10` | `0x4C4020` | `0x1F8` | 1, 2, 2, 12, 1, 0 | 2 | native PNG + assembly tables, directly linked: `graphics/shared_resource_0873ccb4/` |
| `gChickenFestivalChickenIconArchive` | `0x4C3014` | `0x73CEAC` | `0x73CF08` | `0x4C4218` | `0xE4` | 1, 1, 2, 4, 1, 0 | 1 | native PNG + assembly tables, directly linked: `graphics/shared_resource_0873ceac/` |
| `gHorseRaceTicketEntryMarkerArchive` | `0x4C30F8` | `0x73CF90` | `0x73CFEC` | `0x4C42FC` | `0x2A4` | 4, 4, 1, 16, 1, 0 | 4 | native PNG + assembly tables, directly linked: `graphics/shared_resource_0873cf90/` |
| `gHorseRaceStaminaIndicatorArchive` | `0x4C339C` | `0x73D234` | `0x73D290` | `0x4C45A0` | `0x3C8` | 3, 6, 1, 24, 1, 0 | 6 | native PNG + assembly tables, directly linked: `graphics/shared_resource_0873d234/` |
| `gWateringMinigameSoilTileArchive` | `0x4C3764` | `0x73D5FC` | `0x73D658` | `0x4C4968` | `0xDC` | 1, 1, 1, 4, 1, 0 | 1 | linked from indexed PNG, no baserom input or post-link patch: `graphics/shared_resource_0873d5fc/` |
| `gMinigameMissBannerArchive` | `0x4C3840` | `0x73D6D8` | `0x73D734` | `0x4C4A44` | `0x874` | 1, 1, 4, 64, 1, 0 | 1 | source-owned direct link, common palette / DE-specific OAM and tiles: `graphics/regional_resource_0873d6d8/` |
| `gMinigamePauseBannerArchive` | `0x4C3FAC` | `0x73DE44` | `0x73DEA0` | `0x4C52B8` | `0x76C` | 1, 1, 3, 56, 1, 0 | 1 | native PNG + assembly tables, directly linked: `graphics/shared_resource_0873de44/` |
| `gMinigameStartBannerArchive` | `0x4C4718` | `0x73E5B0` | `0x73E60C` | `0x4C5A24` | `0x76C` | 1, 1, 3, 56, 1, 0 | 1 | native PNG + assembly tables, directly linked: `graphics/shared_resource_0873e5b0/` |
| `gMinigameDustPuffArchive` | `0x4C4E84` | `0x73ED1C` | `0x73ED78` | `0x4C6190` | `0x6AC` | 3, 10, 11, 41, 2, 0 | 11 | native PNG/PAL + assembly tables, directly linked: `graphics/shared_resource_0873ed1c/` |
| `gHorseRaceBoostOverlayArchive` | `0x4C630C` | `0x7401A4` | `0x740200` | `0x4C7618` | `0x2B0` | 1, 4, 4, 16, 1, 0 | 4 | native PNG + assembly tables, directly linked: `graphics/shared_resource_087401a4/` |
| `gFrisbeeDirectionArrowArchive` | `0x4C65BC` | `0x740454` | `0x7404B0` | `0x4C78C8` | `0x14C` | 1, 3, 2, 6, 1, 0 | 3 | native PNG + assembly tables, directly linked: `graphics/shared_resource_08740454/` |
| `gMinigameGoldenSwirlArchive` | `0x4C6708` | `0x7405A0` | `0x7405FC` | `0x4C7A14` | `0x368` | 2, 1, 2, 24, 1, 0 | 1 | native PNG + assembly tables, directly linked: `graphics/shared_resource_087405a0/` |
| `gWateringMinigameSeedlingArchive` | `0x4C6A70` | `0x740908` | `0x740964` | `0x4C7D7C` | `0xDC` | 1, 1, 1, 4, 1, 0 | 1 | linked from indexed PNG, no baserom input or post-link patch: `graphics/shared_resource_08740908/` |
| `gChickenFestivalVersusBadgeArchive` | `0x4C6B4C` | `0x7409E4` | `0x740A40` | `0x4C7E58` | `0x1010` | 1, 3, 18, 120, 1, 0 | 4 | native PNG + assembly tables, directly linked: `graphics/shared_resource_087409e4/` |
| `gIntroSceneSmallIndexedArchive` | `0x4D4CC4` | `0x74E530` | `0x74E58C` | `0x4D599C` | `0x118` | 1, 3, 3, 4, 1, 0 | 4 | linked from indexed PNG, no baserom input or post-link patch: `graphics/intro_scene/small_indexed_archive/shared/` |
| `gBlacksmithCheeseMakerArchive` | `0x4D5354` | `0x74EE38` | `0x74EE94` | `0x4D62A4` | `0xDC` | 1, 1, 1, 4, 1, 0 | 1 | linked from indexed PNG, no baserom input or post-link patch: `graphics/shared_resource_0874ee38/` |
| `gCalendarUiIndexedResourceArchive` | `0x4D5868` | `0x74F34C` | `0x74F3A8` | `0x4D67B8` | `0x1444` | 22, 22, 7, 140, 3, 0 | 22 | source-owned direct link, common selectors/palettes/index and regional descriptors/OAM/tiles: `graphics/regional_resource_0874f34c/` |
| `gCalendarMarkerIndexedResourceArchive` | `0x4D668C` | `0x7506E0` | `0x75073C` | `0x4D7BFC` | `0x56C` | 4, 4, 10, 36, 1, 0 | 4 | native PNG + assembly tables, directly linked: `graphics/shared_resource_087506e0/` |
| `gBlacksmithMayonnaiseMakerArchive` | `0x4D94D8` | `0x75352C` | `0x753588` | `0x4DAA48` | `0xDC` | 1, 1, 1, 4, 1, 0 | 1 | linked from indexed PNG, no baserom input or post-link patch: `graphics/shared_resource_0875352c/` |
| `gSpecialMerchantRecordPlayerArchive` | `0x4D95B4` | `0x753608` | `0x753664` | `0x4DAB24` | `0xDC` | 1, 1, 1, 4, 1, 0 | 1 | linked from indexed PNG, no baserom input or post-link patch: `graphics/shared_resource_08753608/` |
| `gShopQuantityArrowArchive` | `0x4D9690` | `0x7536E4` | `0x753740` | `0x4DAC00` | `0xEC` | 2, 4, 3, 2, 1, 0 | 4 | native PNG + assembly tables, directly linked: `graphics/shared_resource_087536e4/` |
| `gFarmStatusMapIndexedResourceArchive` | `0x4D977C` | `0x7537D0` | `0x75382C` | `0x4DACEC` | `0xEA4` | 20, 40, 11, 73, 13, 0 | 40 | source-owned direct link, four-region shared: `graphics/ui/farm_status/resource_archive/` |
| `gCookingSeasoningMarkArchive` | `0x4DA620` | `0x754674` | `0x7546D0` | `0x4DBB90` | `0x598` | 1, 3, 3, 40, 1, 0 | 4 | source-owned native PNG/PAL and tables, directly linked: `graphics/ui/cooking_resource_archive/` |
| `gMenuSelectionHighlightArchive` | `0x4DABB8` | `0x754C0C` | `0x754C68` | `0x4DC128` | `0x548` | 2, 4, 2, 36, 2, 0 | 5 | rebuild, four-region shared: `graphics/ui/small_resource_archive/` |
| `gBlacksmithYarnMakerArchive` | `0x4DB100` | `0x755154` | `0x7551B0` | `0x4DC670` | `0xDC` | 1, 1, 1, 4, 1, 0 | 1 | linked from indexed PNG, no baserom input or post-link patch: `graphics/shared_resource_08755154/` |
| `gMapClockStatusHudSpriteArchive` | `0x4E07CC` | `0x75B444` | `0x75B4A0` | `0x4E2960` | `0x3D4` | 6, 6, 1, 24, 1, 0 | 6 | source-owned direct link, JP/overseas assets: `graphics/regional_resource_0875b444/` |

Generated records: 51 (42 rebuilt shared, 9 rebuilt regional, 0 unmanaged but four-region identical, 0 regionally different).
