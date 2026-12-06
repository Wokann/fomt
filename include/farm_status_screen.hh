#ifndef FARM_STATUS_SCREEN_HH
#define FARM_STATUS_SCREEN_HH

#include "prelude.h"

#include "scene.hh"

struct GameStateSaveImage;
struct Livestock;

#include "scroll_menu.hh"
#include "hardware_context.hh"
#include "hardware_sprite_buffer.hh"
#include "sprite_oam.h"
#include "new_game_ui.hh"


// Native insertion constructs only count entries. Capacity is storage, not
// a set of default-constructed records; destruction visits that active range.
template <typename T, u32 Capacity>
struct FarmStatusEntries {
    FarmStatusEntries() : count(0) {}
    T * Begin() { return reinterpret_cast<T *>(storage); }
    T * End()
    {
        return reinterpret_cast<T *>(reinterpret_cast<u8 *>(this)
            + (sizeof(count) + count * sizeof(T)));
    }
    T & operator[](u32 index)
    {
        return *reinterpret_cast<T *>(reinterpret_cast<u8 *>(this)
            + (sizeof(count) + index * sizeof(T)));
    }
    ~FarmStatusEntries()
    {
        T * last = End();
        T * first = Begin();
        for (; first != last; ++first)
            first->~T();
    }
    inline void PushBack(T const & value);
    u32 count;
    u32 storage[Capacity * sizeof(T) / sizeof(u32)];
};

struct FarmStatusPageEntry {
    FarmStatusPageEntry() : page(0), scroll_position(0) {}
    u32 page;
    i16 scroll_position;
};

// The overlay uses the signed Y and X fields. The final two words are copied
// during insertion but their meaning is not yet established.
struct FarmStatusEarningsMarkerRow {
    i16 y;
    i32 x;
    u32 unk_08;
    u32 unk_0C;
};

#pragma interface "farm_status_screen.hh"

struct FarmStatusScreenCore;

// The scene owns the separately allocated menu core.
struct FarmStatusScreenScene : AScene
{
    FarmStatusScreenScene(SceneTransitionOwner next, GameStateSaveImage * image, u8 argument);
    virtual ~FarmStatusScreenScene();
    virtual SceneTransitionOwner Run();
    SceneCoreOwner<FarmStatusScreenCore> core;
    SceneTransitionOwner continuation;
};

struct FarmStatusScreenCore : ScrollMenu {
    enum Page {
        PAGE_OVERVIEW,
        PAGE_CHICKENS,
        PAGE_COWS,
        PAGE_SHEEP,
        PAGE_HARVEST_SPRITES,
        PAGE_EARNINGS,
        PAGE_TOOLS,
    };

    FarmStatusScreenCore(GameStateSaveImage * image, u8 argument);
    virtual void ChangePage(i32 direction);
    void SelectPage(u32 page);
    GameStateSaveImage * GetSave() const;
    GameStateSaveImage * save;
    FarmStatusEntries<FarmStatusPageEntry, 7> pages;
    u32 selected_page;
};

struct FarmStatusOverviewPage : ScrollMenuPage {
    FarmStatusOverviewPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        return 1;
    }
    NewGameTextTileBuffer<2> bird_count_label;
    NewGameTextTileBuffer<2> head_count_label;
    NewGameTextTileBuffer<2> animal_count_label;
    NewGameTextTileBuffer<2> sheet_count_label;
    NewGameTextTileBuffer<2> piece_count_label;
    NewGameTextTileBuffer<2> lumber_count_label;
    NewGameTextTileBuffer<2> gold_unit;
    NewGameTextTileBuffer<12> farmer_name;
    NewGameTextTileBuffer<12> spouse_name;
    NewGameTextTileBuffer<12> child_name;
    u8 unk_1260[0x1564 - 0x1260];
    NewGameTextTileBuffer<12> dog_name;
    NewGameTextTileBuffer<12> horse_name;
};

struct FarmStatusAnimalPage : ScrollMenuPage {
    FarmStatusAnimalPage(ScrollMenu * menu, GameStateSaveImage * image,
        u32 rows, char const * title);
    virtual u32 Draw();
    u32 const * DrawAnimalName(u32 index, char const * text);
    GameStateSaveImage const * GetSave() const;
    void AddAnimalRow(u32 row, Livestock const & animal,
        u8 const * tiles, u8 const * palette);
#if defined(REGION_JP)
    enum { CONDITION_LABEL_WIDTH = 6, SEASON_LABEL_WIDTH = 2 };
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    enum { CONDITION_LABEL_WIDTH = 8, SEASON_LABEL_WIDTH = 6 };
#endif
    NewGameTextTileBuffer<CONDITION_LABEL_WIDTH> healthy_label;
    NewGameTextTileBuffer<CONDITION_LABEL_WIDTH> unhappy_label;
    NewGameTextTileBuffer<CONDITION_LABEL_WIDTH> sick_label;
#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    NewGameTextTileBuffer<2> age_label;
    NewGameTextTileBuffer<2> count_label;
#endif
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> spring_label;
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> summer_label;
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> autumn_label;
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> winter_label;
#if defined(REGION_JP)
    NewGameTextTileBuffer<2> age_label;
    NewGameTextTileBuffer<2> count_label;
#endif
    NewGameTextTileBuffer<12> name_tiles[16];
};

struct FarmStatusChickenPage : FarmStatusAnimalPage {
    FarmStatusChickenPage(ScrollMenu * menu, GameStateSaveImage * image);
};

struct FarmStatusCowPage : FarmStatusAnimalPage {
    FarmStatusCowPage(ScrollMenu * menu, GameStateSaveImage * image);
};

struct FarmStatusSheepPage : FarmStatusAnimalPage {
    FarmStatusSheepPage(ScrollMenu * menu, GameStateSaveImage * image);
};

struct FarmStatusHarvestSpritesPage : ScrollMenuPage {
    FarmStatusHarvestSpritesPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        u32 index = 0;
        while (task_markers[index].y + 48 < scroll_position)
            ++index;

        uptr const count_offset = reinterpret_cast<uptr>(&task_markers.count) - reinterpret_cast<uptr>(this);
        u32 const initial_count = *reinterpret_cast<u32 const *>(reinterpret_cast<u8 const *>(this) + count_offset);
        if (index < initial_count) {
            // Keep the loop count address separate from the initial check in agbcp.
            uptr const loop_count_offset = count_offset + (index % 2u) / 2u;
            u32 const & count = *reinterpret_cast<u32 const *>(
                reinterpret_cast<u8 const *>(this) + loop_count_offset);
            i16 const & position = scroll_position;
            uptr const first_row = reinterpret_cast<uptr>(task_markers.Begin()) - reinterpret_cast<uptr>(this);
            uptr const row_offset = index * sizeof(ScrollMenuSpriteRow) + first_row;
            ScrollMenuSpriteRow const * marker = reinterpret_cast<ScrollMenuSpriteRow const *>(
                row_offset + reinterpret_cast<uptr>(this));
            do {
                if (marker->y <= position + 160) {
                    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
                        reinterpret_cast<void * const *>(menu));
                    i32 y = marker->y - position;
                    HardwareSpriteOamEntry sprite = InitializeMosaicSpriteOam(
                        marker->x, y, 5, 1, 1, ST_OAM_SIZE_0, ST_OAM_SQUARE);
                    u32 sprite_index = buffer->sprite_count;
                    if (sprite_index < 128) {
                        HardwareSpriteOamRecord & destination = buffer->sprites[sprite_index];
                        memcpy(&destination, &sprite,
                            offsetof(HardwareSpriteOamEntry, affine_coefficient));
                        buffer->sprite_count = sprite_index + 1;
                    }
                }
                ++marker;
                ++index;
            } while (index < count);
        }
        return 1;
    }
#if defined(REGION_DE)
    enum { DAYS_REMAINING_WIDTH = 6, WORK_ASSIGNMENT_WIDTH = 6 };
#else
    enum { DAYS_REMAINING_WIDTH = 4, WORK_ASSIGNMENT_WIDTH = 8 };
#endif
    NewGameTextTileBuffer<2> day_unit;
    NewGameTextTileBuffer<DAYS_REMAINING_WIDTH> days_remaining;
    NewGameTextTileBuffer<WORK_ASSIGNMENT_WIDTH> work_assignment;
    NewGameTextTileBuffer<12> not_assigned;
    NewGameTextTileBuffer<12> name_tiles[7];
    FarmStatusEntries<ScrollMenuSpriteRow, 21> task_markers;
};

struct FarmStatusEarningsPage : ScrollMenuPage {
    FarmStatusEarningsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        FarmStatusEarningsMarkerRow const * first_expense_marker;
        {
            u32 index = 0;
            while (income_markers[index].y + 48 < scroll_position)
                ++index;
            uptr const count_offset = reinterpret_cast<uptr>(&income_markers.count)
                - reinterpret_cast<uptr>(this);
            u32 const initial_count = *reinterpret_cast<u32 const *>(
                reinterpret_cast<u8 const *>(this) + count_offset);
            first_expense_marker = expense_markers.Begin();
            if (index < initial_count) {
                // Keep the loop count address separate from the initial check in agbcp.
                uptr const loop_count_offset = count_offset + (index % 2u) / 2u;
                u32 const & count = *reinterpret_cast<u32 const *>(
                    reinterpret_cast<u8 const *>(this) + loop_count_offset);
                i16 const & scroll = scroll_position;
                uptr const first_row = reinterpret_cast<uptr>(income_markers.Begin())
                    - reinterpret_cast<uptr>(this);
                uptr const row_offset = index * sizeof(FarmStatusEarningsMarkerRow) + first_row;
                FarmStatusEarningsMarkerRow const * row = reinterpret_cast<FarmStatusEarningsMarkerRow const *>(
                    row_offset + reinterpret_cast<uptr>(this));
                do {
                    if (row->y <= scroll + 160) {
                        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
                            reinterpret_cast<void * const *>(menu));
                        i32 y = row->y - scroll;
                        HardwareSpriteOamEntry sprite = InitializeMosaicSpriteOam(
                            row->x, y, 16, 2, 1,
                            ST_OAM_SIZE_1, ST_OAM_SQUARE);
                        u32 sprite_index = buffer->sprite_count;
                        if (sprite_index < 128) {
                            HardwareSpriteOamRecord & destination = buffer->sprites[sprite_index];
                            memcpy(&destination, &sprite,
                                offsetof(HardwareSpriteOamEntry, affine_coefficient));
                            buffer->sprite_count = sprite_index + 1;
                        }
                    }
                    ++row;
                    ++index;
                } while (index < count);
            }
        }
        {
            u32 index = 0;
            if (first_expense_marker->y + 48 < scroll_position) {
                do {
                    ++index;
                } while (expense_markers[index].y + 48 < scroll_position);
            }
            uptr const count_offset = reinterpret_cast<uptr>(&expense_markers.count)
                - reinterpret_cast<uptr>(this);
            u32 const initial_count = *reinterpret_cast<u32 const *>(
                reinterpret_cast<u8 const *>(this) + count_offset);
            if (index < initial_count) {
                uptr const loop_count_offset = count_offset + (index % 2u) / 2u;
                u32 const & count = *reinterpret_cast<u32 const *>(
                    reinterpret_cast<u8 const *>(this) + loop_count_offset);
                i16 const & scroll = scroll_position;
                uptr const first_row = reinterpret_cast<uptr>(expense_markers.storage)
                    - reinterpret_cast<uptr>(this);
                uptr const row_offset = index * sizeof(FarmStatusEarningsMarkerRow) + first_row;
                FarmStatusEarningsMarkerRow const * row = reinterpret_cast<FarmStatusEarningsMarkerRow const *>(
                    row_offset + reinterpret_cast<uptr>(this));
                do {
                    if (row->y <= scroll + 160) {
                        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
                            reinterpret_cast<void * const *>(menu));
                        i32 y = row->y - scroll;
                        HardwareSpriteOamEntry sprite = InitializeMosaicSpriteOam(
                            row->x, y, 5, 1, 1,
                            ST_OAM_SIZE_0, ST_OAM_SQUARE);
                        u32 sprite_index = buffer->sprite_count;
                        if (sprite_index < 128) {
                            HardwareSpriteOamRecord & destination = buffer->sprites[sprite_index];
                            memcpy(&destination, &sprite,
                                offsetof(HardwareSpriteOamEntry, affine_coefficient));
                            buffer->sprite_count = sprite_index + 1;
                        }
                    }
                    ++row;
                    ++index;
                } while (index < count);
            }
        }
        return 1;
    }
    NewGameTextTileBuffer<2> day_and_gold_unit;
    NewGameTextTileBuffer<2> plus_sign;
    NewGameTextTileBuffer<2> minus_sign;
    u8 unk_744[0x7C8 - 0x744];
#if defined(REGION_JP)
    enum { SEASON_LABEL_WIDTH = 2, INCOME_LABEL_WIDTH = 4, EXPENSE_LABEL_WIDTH = 4 };
#else
    enum { SEASON_LABEL_WIDTH = 6, INCOME_LABEL_WIDTH = 6, EXPENSE_LABEL_WIDTH = 8 };
    NewGameTextTileBuffer<4> year;
#endif
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> spring;
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> summer;
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> autumn;
    NewGameTextTileBuffer<SEASON_LABEL_WIDTH> winter;
#if defined(REGION_JP)
    NewGameTextTileBuffer<4> month;
    NewGameTextTileBuffer<4> year;
#endif
    NewGameTextTileBuffer<INCOME_LABEL_WIDTH> income;
    NewGameTextTileBuffer<EXPENSE_LABEL_WIDTH> expenses;
    FarmStatusEntries<FarmStatusEarningsMarkerRow, 61> income_markers;
    FarmStatusEntries<FarmStatusEarningsMarkerRow, 60> expense_markers;
};

struct FarmStatusToolsPage : ScrollMenuPage {
    FarmStatusToolsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        return 1;
    }
    NewGameTextTileBuffer<2> percent_sign;
    NewGameTextTileBuffer<6> upgrade_status_label;
    NewGameTextTileBuffer<8> upgrade_offer_label;
    IndexedResourceArchive archive;
};

#if defined(REGION_JP)
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
#endif


extern char const gText_FarmStatus_OverviewTitle[];
extern char const gText_FarmStatus_GoldUnit[];
extern char const gText_FarmStatus_Healthy[];
extern char const gText_FarmStatus_Unhappy[];
extern char const gText_FarmStatus_Sick[];
extern char const gText_FarmStatus_Spring[];
extern char const gText_FarmStatus_Summer[];
extern char const gText_FarmStatus_Autumn[];
extern char const gText_FarmStatus_Winter[];
extern char const gText_FarmStatus_AgeUnit[];
extern char const gText_FarmStatus_ChickenList[];
extern char const gText_FarmStatus_CattleList[];
extern char const gText_FarmStatus_SheepList[];
extern char const gText_FarmStatus_HarvestSpriteList[];
extern char const gText_FarmStatus_DaysRemaining[];
extern char const gText_FarmStatus_WorkAssignment[];
extern char const gText_FarmStatus_NotAssigned[];
extern char const gText_FarmStatus_EarningsReport[];
extern char const gText_FarmStatus_PlusSign[];
extern char const gText_FarmStatus_MinusSign[];
extern char const gText_FarmStatus_YearLabel[];
extern char const gText_FarmStatus_Income[];
extern char const gText_FarmStatus_Expenses[];
extern char const gText_FarmStatus_ToolLevelList[];
extern char const gText_FarmStatus_PercentSign[];

extern char const gText_FarmStatus_DayUnit[];
#if defined(REGION_JP)
extern char const gText_FarmStatus_CounterBirds[];
extern char const gText_FarmStatus_CounterHeads[];
extern char const gText_FarmStatus_CounterAnimals[];
extern char const gText_FarmStatus_CounterSheets[];
extern char const gText_FarmStatus_CounterPieces[];
extern char const gText_FarmStatus_CounterLongObjects[];
extern char const gText_FarmStatus_MonthSuffix[];
extern char const gText_FarmStatus_ToolUpgradeInProgress[];
extern char const gText_FarmStatus_ToolUpgradeAvailable[];
#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
extern char const gText_FarmStatus_CountFieldPadding[];
extern char const gText_FarmStatus_ToolShopLabel[];
extern char const gText_FarmStatus_ToolUpgradeQuestion[];
#endif

#endif // FARM_STATUS_SCREEN_HH
