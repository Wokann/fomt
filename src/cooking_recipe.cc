#include "cooking_recipe.hh"
#include "fomt_constants.hh"

extern "C" {

// When no recipe matches, the first selected utensil in this table chooses
// the failed dish. The last entry supplies the default result.
CookingRecipeInventoryMaskEntry const gCookingRecipeInventoryMaskEntries[] = {
    { COOKING_UTENSIL_MIXER,         ITEM_FOOD_FAILED_DRINK + 1 },
    { COOKING_UTENSIL_ROLLING_PIN,   ITEM_FOOD_FAILED_NOODLES + 1 },
    { COOKING_UTENSIL_OVEN,          ITEM_FOOD_FAILED_DESSERT + 1 },
    { COOKING_UTENSIL_POT,           ITEM_FOOD_FAILED_POT_DISH + 1 },
    { COOKING_UTENSIL_FRYING_PAN,    ITEM_FOOD_FAILED_BREAD + 1 },
    { COOKING_UTENSIL_KNIFE,         ITEM_FOOD_FAILED_DISH + 1 },
    { COOKING_UTENSIL_WHISK,         ITEM_FOOD_FAILED_DESSERT + 1 },
    { COOKING_UTENSIL_SEASONING_SET, ITEM_FOOD_FAILED_DISH + 1 },
    { 0,                             ITEM_FOOD_FAILED_DISH + 1 },
};

// The list contains 117 native definitions followed by this all-zero sentinel.
// EvaluateCookingRecipe and CookingRecipeInventory both stop when recipe_id is zero.
CookingRecipeDefinition const gCookingRecipeDefinitions[] = {
    /* 000 */ { 0x0017, 0x0001, -1    , 0x0210                                                                  , gCookingRecipeDefinitionPayload.recipe_000_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 001 */ { 0x0018, 0x0002, -1    , 0x0210                                                                  , gCookingRecipeDefinitionPayload.recipe_001_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_001_optional_ingredients , nullptr },
    /* 002 */ { 0x0019, 0x0003, -1    , 0x0210                                                                  , gCookingRecipeDefinitionPayload.recipe_002_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_002_optional_ingredients , nullptr },
    /* 003 */ { 0x001A, 0x0004, -2    , 0x0210                                                                  , gCookingRecipeDefinitionPayload.recipe_003_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_003_optional_ingredients , nullptr },
    /* 004 */ { 0x001B, 0x0005, -3    , 0x0210                                                                  , gCookingRecipeDefinitionPayload.recipe_004_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_004_optional_ingredients , nullptr },
    /* 005 */ { 0x001C, 0x0006, -3    , 0x0210                                                                  , gCookingRecipeDefinitionPayload.recipe_005_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_005_optional_ingredients , nullptr },
    /* 006 */ { 0x001C, 0x0006, -3    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_006_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_005_optional_ingredients , nullptr },
    /* 007 */ { 0x0015, 0x0006, -4    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_007_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 008 */ { 0x0022, 0x0007, -5    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_008_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 009 */ { 0x0028, 0x000A, -4    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_009_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 010 */ { 0x004C, 0x0001, -40   , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_010_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 011 */ { 0x0060, 0x0014, -7    , 0x0100                                                                  , gCookingRecipeDefinitionPayload.recipe_011_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_011_optional_utensils },
    /* 012 */ { 0x004D, 0x0014, -5    , 0x0001                                                                  , gCookingRecipeDefinitionPayload.recipe_012_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_012_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_012_optional_utensils },
    /* 013 */ { 0x004E, 0x001E, -2    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_013_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_013_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_013_optional_utensils },
    /* 014 */ { 0x004F, 0x001E, -2    , 0x0104                                                                  , gCookingRecipeDefinitionPayload.recipe_014_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_014_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_014_optional_utensils },
    /* 015 */ { 0x0050, 0x0005, -3    , 0x0804                                                                  , gCookingRecipeDefinitionPayload.recipe_015_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_015_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_015_optional_utensils },
    /* 016 */ { 0x0051, 0x0028, -1    , 0x0403                                                                  , gCookingRecipeDefinitionPayload.recipe_016_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_016_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_016_optional_utensils },
    /* 017 */ { 0x0052, 0x0028, -1    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_017_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_017_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_017_optional_utensils },
    /* 018 */ { 0x0053, 0x0032, -1    , 0x0003                                                                  , gCookingRecipeDefinitionPayload.recipe_018_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_018_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_018_optional_utensils },
    /* 019 */ { 0x0054, 0x0028, -5    , 0x0001                                                                  , gCookingRecipeDefinitionPayload.recipe_019_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_019_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_019_optional_utensils },
    /* 020 */ { 0x0055, 0x0014, -15   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_020_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_020_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_020_optional_utensils },
    /* 021 */ { 0x0058, 0x001E, -15   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_021_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_021_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_021_optional_utensils },
    /* 022 */ { 0x0056, 0x0014, -20   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_022_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_022_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_022_optional_utensils },
    /* 023 */ { 0x0059, 0x001E, -20   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_023_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_023_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_023_optional_utensils },
    /* 024 */ { 0x0057, 0x0032, -30   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_024_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_024_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_024_optional_utensils },
    /* 025 */ { 0x0057, 0x0032, -30   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_025_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_024_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_024_optional_utensils },
    /* 026 */ { 0x005A, 0x003C, -20   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_026_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_026_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_026_optional_utensils },
    /* 027 */ { 0x005A, 0x003C, -20   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_027_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_026_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_026_optional_utensils },
    /* 028 */ { 0x005A, 0x003C, -20   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_028_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_026_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_026_optional_utensils },
    /* 029 */ { 0x005E, 0x0014, -4    , 0x0201                                                                  , gCookingRecipeDefinitionPayload.recipe_029_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_029_optional_utensils },
    /* 030 */ { 0x005F, 0x001E, -2    , 0x0003                                                                  , gCookingRecipeDefinitionPayload.recipe_030_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_030_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_030_optional_utensils },
    /* 031 */ { 0x005C, 0x0005, -5    , 0x0084                                                                  , gCookingRecipeDefinitionPayload.recipe_031_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_031_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_031_optional_utensils },
    /* 032 */ { 0x005B, 0x001E, -15   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_032_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_032_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_032_optional_utensils },
    /* 033 */ { 0x005D, 0x0014, -20   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_033_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_033_optional_utensils },
    /* 034 */ { 0x0061, 0x0001, 0x0000, 0x0388                                                                  , gCookingRecipeDefinitionPayload.recipe_034_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 035 */ { 0x0062, 0x001E, -1    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_035_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_035_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_035_optional_utensils },
    /* 036 */ { 0x0063, 0x000A, -2    , COOKING_RECIPE_REQUIRE_FRYING_PAN_OR_OVEN | COOKING_UTENSIL_ROLLING_PIN , gCookingRecipeDefinitionPayload.recipe_036_required_ingredients,gCookingRecipeDefinitionPayload.recipe_036_optional_ingredients,gCookingRecipeDefinitionPayload.recipe_036_optional_utensils },
    /* 037 */ { 0x0064, 0x0007, -1    , 0x0040                                                                  , gCookingRecipeDefinitionPayload.recipe_037_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_037_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_037_optional_utensils },
    /* 038 */ { 0x0065, 0x0005, -15   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_038_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_038_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_038_optional_utensils },
    /* 039 */ { 0x0066, 0x0032, -10   , 0x00C4                                                                  , gCookingRecipeDefinitionPayload.recipe_039_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_039_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_039_optional_utensils },
    /* 040 */ { 0x0067, 0x0008, -1    , 0x0484                                                                  , gCookingRecipeDefinitionPayload.recipe_040_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_040_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_040_optional_utensils },
    /* 041 */ { 0x0068, 0x001E, -2    , 0x0C82                                                                  , gCookingRecipeDefinitionPayload.recipe_041_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_041_optional_utensils },
    /* 042 */ { 0x0069, 0x0028, -5    , 0x00C4                                                                  , gCookingRecipeDefinitionPayload.recipe_042_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_042_optional_ingredients , nullptr },
    /* 043 */ { 0x006A, 0x0028, -5    , 0x0040                                                                  , gCookingRecipeDefinitionPayload.recipe_043_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_043_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_043_optional_utensils },
    /* 044 */ { 0x006B, 0x0014, -1    , 0x0404                                                                  , gCookingRecipeDefinitionPayload.recipe_044_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_044_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_044_optional_utensils },
    /* 045 */ { 0x006C, 0x0028, -3    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_045_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_045_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_045_optional_utensils },
    /* 046 */ { 0x006D, 0x0032, -4    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_046_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_046_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_046_optional_utensils },
    /* 047 */ { 0x006E, 0x003C, -4    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_047_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_047_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_047_optional_utensils },
    /* 048 */ { 0x006F, 0x0014, -2    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_048_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_048_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_048_optional_utensils },
    /* 049 */ { 0x0095, 0x001E, -8    , 0x00C4                                                                  , gCookingRecipeDefinitionPayload.recipe_049_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_049_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_049_optional_utensils },
    /* 050 */ { 0x0070, 0x0014, -10   , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_050_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_050_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_050_optional_utensils },
    /* 051 */ { 0x0071, 0x0001, 0x0000, 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_051_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_051_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_051_optional_utensils },
    /* 052 */ { 0x0072, 0x0032, -5    , 0x00D4                                                                  , gCookingRecipeDefinitionPayload.recipe_052_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_052_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_052_optional_utensils },
    /* 053 */ { 0x0073, 0x0028, -3    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_053_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_053_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_053_optional_utensils },
    /* 054 */ { 0x0074, 0x0032, -8    , 0x00E5                                                                  , gCookingRecipeDefinitionPayload.recipe_054_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_054_optional_ingredients , nullptr },
    /* 055 */ { 0x0075, 0x0005, -5    , 0x0084                                                                  , gCookingRecipeDefinitionPayload.recipe_055_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_055_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_055_optional_utensils },
    /* 056 */ { 0x0076, 0x0008, -2    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_056_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_056_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_056_optional_utensils },
    /* 057 */ { 0x0078, 0x001E, -1    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_057_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_057_optional_utensils },
    /* 058 */ { 0x007E, 0x0005, -5    , 0x0084                                                                  , gCookingRecipeDefinitionPayload.recipe_058_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_058_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_058_optional_utensils },
    /* 059 */ { 0x003F, 0x0005, -5    , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_059_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_059_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_059_optional_utensils },
    /* 060 */ { 0x0077, 0x001E, -1    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_060_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_060_optional_utensils },
    /* 061 */ { 0x0079, 0x003C, -1    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_061_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_061_optional_utensils },
    /* 062 */ { 0x007A, 0x0028, -1    , 0x0200                                                                  , gCookingRecipeDefinitionPayload.recipe_062_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_062_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_062_optional_utensils },
    /* 063 */ { 0x007B, 0x0028, -5    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_063_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_063_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_063_optional_utensils },
    /* 064 */ { 0x007C, 0x0028, -2    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_064_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_064_optional_ingredients , nullptr },
    /* 065 */ { 0x007D, 0x001E, -4    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_065_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_065_optional_ingredients , nullptr },
    /* 066 */ { 0x007F, 0x001E, -2    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_066_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_066_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_066_optional_utensils },
    /* 067 */ { 0x0093, 0x0007, -1    , 0x0040                                                                  , gCookingRecipeDefinitionPayload.recipe_067_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_067_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_067_optional_utensils },
    /* 068 */ { 0x0094, 0x001E, -2    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_068_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_068_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_068_optional_utensils },
    /* 069 */ { 0x0080, 0x001E, -3    , 0x0001                                                                  , gCookingRecipeDefinitionPayload.recipe_069_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_069_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_069_optional_utensils },
    /* 070 */ { 0x0081, 0x001E, -1    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_070_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_070_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_070_optional_utensils },
    /* 071 */ { 0x0082, 0x0032, -1    , 0x0201                                                                  , gCookingRecipeDefinitionPayload.recipe_071_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_071_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_071_optional_utensils },
    /* 072 */ { 0x0083, 0x0028, -1    , 0x0060                                                                  , gCookingRecipeDefinitionPayload.recipe_072_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_072_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_072_optional_utensils },
    /* 073 */ { 0x0084, 0x0028, -3    , 0x0025                                                                  , gCookingRecipeDefinitionPayload.recipe_073_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_073_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_073_optional_utensils },
    /* 074 */ { 0x0085, 0x003C, -3    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_074_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_074_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_074_optional_utensils },
    /* 075 */ { 0x0085, 0x003C, -3    , 0x0025                                                                  , gCookingRecipeDefinitionPayload.recipe_075_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_074_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_074_optional_utensils },
    /* 076 */ { 0x0086, 0x003C, -3    , 0x0025                                                                  , gCookingRecipeDefinitionPayload.recipe_076_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_076_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_076_optional_utensils },
    /* 077 */ { 0x0086, 0x003C, -3    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_077_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_076_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_076_optional_utensils },
    /* 078 */ { 0x0087, 0x003C, -2    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_078_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_078_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_078_optional_utensils },
    /* 079 */ { 0x0088, 0x0028, -3    , 0x0025                                                                  , gCookingRecipeDefinitionPayload.recipe_079_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_079_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_079_optional_utensils },
    /* 080 */ { 0x0089, 0x003C, -3    , 0x0025                                                                  , gCookingRecipeDefinitionPayload.recipe_080_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_080_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_080_optional_utensils },
    /* 081 */ { 0x0089, 0x003C, -3    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_081_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_080_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_080_optional_utensils },
    /* 082 */ { 0x008A, 0x003C, -2    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_082_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_082_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_082_optional_utensils },
    /* 083 */ { 0x008B, 0x000F, -2    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_083_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_083_optional_utensils },
    /* 084 */ { 0x008E, 0x0014, -2    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_084_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_084_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_084_optional_utensils },
    /* 085 */ { 0x0096, 0x0028, -1    , 0x0485                                                                  , gCookingRecipeDefinitionPayload.recipe_085_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_085_optional_ingredients , nullptr },
    /* 086 */ { 0x0097, 0x0028, -3    , 0x0080                                                                  , gCookingRecipeDefinitionPayload.recipe_086_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 087 */ { 0x0099, 0x000A, -2    , COOKING_RECIPE_REQUIRE_FRYING_PAN_OR_OVEN                               ,  gCookingRecipeDefinitionPayload.recipe_087_required_ingredients                                                                                                                               ,  gCookingRecipeDefinitionPayload.recipe_087_optional_ingredients,  gCookingRecipeDefinitionPayload.recipe_087_optional_utensils },
    /* 088 */ { 0x00A4, 0x0005, -1    , 0x0040                                                                  , gCookingRecipeDefinitionPayload.recipe_088_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_088_optional_utensils },
    /* 089 */ { 0x00A7, 0x0005, -3    , 0x0104                                                                  , gCookingRecipeDefinitionPayload.recipe_089_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_089_optional_ingredients , nullptr },
    /* 090 */ { 0x00A5, 0x001E, -2    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_090_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_090_optional_utensils },
    /* 091 */ { 0x00A6, 0x0014, -1    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_091_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_091_optional_utensils },
    /* 092 */ { 0x00AA, 0x0008, -1    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_092_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_092_optional_utensils },
    /* 093 */ { 0x00AB, 0x0014, -2    , 0x0103                                                                  , gCookingRecipeDefinitionPayload.recipe_093_required_ingredients                                                                                                                                , nullptr                                                         , gCookingRecipeDefinitionPayload.recipe_093_optional_utensils },
    /* 094 */ { 0x00A9, 0x0005, -1    , 0x0108                                                                  , gCookingRecipeDefinitionPayload.recipe_094_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 095 */ { 0x008C, 0x000F, -5    , 0x00E0                                                                  , gCookingRecipeDefinitionPayload.recipe_095_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_095_optional_ingredients , nullptr },
    /* 096 */ { 0x008D, 0x001E, -5    , 0x00E0                                                                  , gCookingRecipeDefinitionPayload.recipe_096_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_096_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_096_optional_utensils },
    /* 097 */ { 0x008D, 0x001E, -5    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_097_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_096_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_096_optional_utensils },
    /* 098 */ { 0x008F, 0x001E, -20   , 0x0094                                                                  , gCookingRecipeDefinitionPayload.recipe_098_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_098_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_098_optional_utensils },
    /* 099 */ { 0x0090, 0x0028, -8    , 0x00D0                                                                  , gCookingRecipeDefinitionPayload.recipe_099_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_099_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_099_optional_utensils },
    /* 100 */ { 0x0091, 0x0046, -8    , 0x00D0                                                                  , gCookingRecipeDefinitionPayload.recipe_100_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_100_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_100_optional_utensils },
    /* 101 */ { 0x00A8, 0x0014, -3    , 0x0002                                                                  , gCookingRecipeDefinitionPayload.recipe_101_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_101_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_101_optional_utensils },
    /* 102 */ { 0x0092, 0x0032, -50   , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_102_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_102_optional_ingredients , gCookingRecipeDefinitionPayload.recipe_102_optional_utensils },
    /* 103 */ { 0x0048, 0x0002, -2    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_103_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 104 */ { 0x0049, 0x0002, -2    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_104_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 105 */ { 0x004A, 0x0002, -2    , 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_105_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 106 */ { 0x003A, 0x0032, -1    , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_106_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 107 */ { 0x003B, 0x0064, -1    , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_107_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 108 */ { 0x003C, 0x0000, -20   , 0x0004                                                                  , gCookingRecipeDefinitionPayload.recipe_108_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 109 */ { 0x003D, 0x0000, -50   , 0x0008                                                                  , gCookingRecipeDefinitionPayload.recipe_109_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 110 */ { 0x0047, 0x0002, -3    , 0x0003                                                                  , gCookingRecipeDefinitionPayload.recipe_110_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 111 */ { 0x009A, 0x0064, -50   , 0x0FC7                                                                  , gCookingRecipeDefinitionPayload.recipe_111_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_111_optional_ingredients , nullptr },
    /* 112 */ { 0x009A, 0x0064, -50   , 0x0FC7                                                                  , gCookingRecipeDefinitionPayload.recipe_112_required_ingredients                                                                                                                                , gCookingRecipeDefinitionPayload.recipe_111_optional_ingredients , nullptr },
    /* 113 */ { 0x00D4, 0x0000, 0x0000, 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_113_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 114 */ { 0x00D5, 0x0000, 0x0000, 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_114_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 115 */ { 0x00D6, 0x0000, 0x0000, 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_115_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    /* 116 */ { 0x00D7, 0x0000, 0x0000, 0x0000                                                                  , gCookingRecipeDefinitionPayload.recipe_116_required_ingredients                                                                                                                                , nullptr                                                         , nullptr },
    {},
};

// The definition table precedes this aggregate in ROM. Its aggregate
// layout supplies only the verified two-/four-byte alignment gaps between
// lists; no zero-filled gap is represented as an invented data object.
CookingRecipeDefinitionPayload const gCookingRecipeDefinitionPayload = {
    {
        0x0010, 0x0042, 0x0000,
    },
    {
        0x0011, 0x0042, 0x0000,
    },
    {
        { 0x0010, 0, 0 },
        {},
    },
    {
        0x0012, 0x0042, 0x0000,
    },
    {
        { 0x0010, 0, 0 },
        { 0x0011, 0, 0 },
        {},
    },
    {
        0x0013, 0x0042, 0x0000,
    },
    {
        { 0x0010, 0, 0 },
        { 0x0011, 0, 0 },
        { 0x0012, 0, 0 },
        {},
    },
    {
        0x0014, 0x0042, 0x0000,
    },
    {
        { 0x0010, 0, 0 },
        { 0x0011, 0, 0 },
        { 0x0012, 0, 0 },
        { 0x0013, 0, 0 },
        {},
    },
    {
        0x0015, 0x0042, 0x0000,
    },
    {
        0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x0000,
    },
    {
        { 0x0010, 0, 0 },
        { 0x0011, 0, 0 },
        { 0x0012, 0, 0 },
        { 0x0013, 0, 0 },
        { 0x0014, 0, 0 },
        {},
    },
    {
        0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0000,
    },
    {
        0x001D, 0x001E, 0x001F, 0x0020, 0x0021, 0x0000,
    },
    {
        0x0023, 0x0024, 0x0025, 0x0026, 0x0027, 0x0000,
    },
    {
        0x002C, 0x003E, 0x0035, 0x0000,
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CUCUMBER + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_TOMATO + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CARROT + 1),
        0x0005,
        0x0000,
    },
    {
        { 0x0003, 7, -3 },
        { 0x0006, 6, -5 },
        { 0x000C, 5, 0 },
        { 0x0005, 3, -2 },
        { 0x0008, 5, -3 },
        { 0x000E, 3, -3 },
        { 0x000F, 2, 0 },
        { 0x0002, 7, 0 },
        { 0x0007, 7, -2 },
        { 0x0001, 2, -1 },
        { 0x0023, 1, -1 },
        { 0x0024, 2, -1 },
        { 0x0025, 3, -1 },
        { 0x0026, 4, -1 },
        { 0x0027, 4, -1 },
        { 0x0028, 4, -2 },
        { 0x0004, 2, -5 },
        { 0x000A, 4, -4 },
        { 0x0029, 5, -5 },
        { 0x002D, 2, 1 },
        { 0x002E, -60, 20 },
        { 0x002F, 1, -3 },
        { 0x006F, 7, -1 },
        { 0x0048, 5, -5 },
        { 0x0049, 5, -5 },
        { 0x004A, 5, -5 },
        { 0x0042, 5, -3 },
        { 0x0017, 5, -1 },
        { 0x0018, 5, -1 },
        { 0x0019, 5, -1 },
        { 0x001A, 5, -2 },
        { 0x001B, 5, -2 },
        { 0x001C, 6, -3 },
        { 0x0064, 1, 0 },
        { 0x0076, 1, 0 },
        {},
    },
    {
        { 0x0100, 5, 0 },
        { 0x0200, 5, 0 },
        { 0x0400, 3, 0 },
        {},
    },
    {
        0x0044, 0x0040, 0x0000,
    },
    {
        { 0x0001, 2, 0 },
        { 0x0002, 7, 0 },
        { 0x0006, 5, -2 },
        { 0x0007, 7, 0 },
        { 0x0008, 6, 0 },
        { 0x0009, 4, 0 },
        { 0x000A, 7, -3 },
        { 0x000B, 6, 0 },
        { 0x000C, 7, 0 },
        { 0x000D, 5, 0 },
        { 0x000E, 2, 0 },
        { 0x000F, 3, 0 },
        { 0x0010, 3, 0 },
        { 0x0011, 3, 0 },
        { 0x0012, 3, 0 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -2 },
        { 0x0015, 6, -2 },
        { 0x006F, 4, 0 },
        { 0x0016, 5, 0 },
        { 0x001D, 3, 0 },
        { 0x001E, 3, 0 },
        { 0x001F, 3, 0 },
        { 0x0020, 4, -1 },
        { 0x0021, 5, -2 },
        { 0x0022, 5, -2 },
        { 0x0023, 4, 0 },
        { 0x0024, 4, 0 },
        { 0x0025, 4, 0 },
        { 0x0026, 5, -1 },
        { 0x0027, 6, -2 },
        { 0x0028, 6, -2 },
        { 0x0029, 7, -3 },
        { 0x0048, 7, -3 },
        { 0x0049, 7, -3 },
        { 0x004A, 7, -3 },
        { 0x002A, 7, -2 },
        { 0x002B, 5, 0 },
        { 0x002C, 3, -2 },
        { 0x002D, 5, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 4, 0 },
        { 0x00A1, 5, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 6, 0 },
        { 0x003E, 2, -1 },
        { 0x003F, 2, -1 },
        { 0x0046, 2, -1 },
        { 0x0042, 0, 0 },
        { 0x0056, 2, 0 },
        { 0x0064, 1, 0 },
        { 0x0076, 1, 0 },
        { 0x0098, 1, 0 },
        { 0x0099, 1, 0 },
        { 0x00AB, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 3, 0 },
        { 0x0001, 8, 0 },
        {},
    },
    {
        0x0043, COOKING_INGREDIENT_ANY_MILK, 0x0000,
    },
    {
        { 0x0001, 5, 0 },
        { 0x0002, 7, 0 },
        { 0x0006, 5, -2 },
        { 0x0007, 7, 0 },
        { 0x0008, 6, 0 },
        { 0x0009, 4, 0 },
        { 0x000A, 2, -3 },
        { 0x000B, 6, 0 },
        { 0x000C, 7, 0 },
        { 0x000D, 5, 0 },
        { 0x000E, 2, 0 },
        { 0x000F, 3, 0 },
        { 0x0010, 3, 0 },
        { 0x0011, 3, 0 },
        { 0x0012, 3, 0 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -2 },
        { 0x0015, 6, -2 },
        { 0x006F, 4, 0 },
        { 0x0016, 5, 0 },
        { 0x001D, 2, 0 },
        { 0x001E, 2, 0 },
        { 0x001F, 2, 0 },
        { 0x0020, 3, -1 },
        { 0x0021, 4, -2 },
        { 0x0022, 5, -2 },
        { 0x0023, 4, 0 },
        { 0x0024, 4, 0 },
        { 0x0025, 4, 0 },
        { 0x0026, 5, -1 },
        { 0x0027, 6, -2 },
        { 0x0028, 6, -2 },
        { 0x0029, 5, -3 },
        { 0x0048, 5, -3 },
        { 0x0049, 5, -3 },
        { 0x004A, 5, -3 },
        { 0x002A, 3, -2 },
        { 0x002B, 5, 0 },
        { 0x002C, 3, -2 },
        { 0x002D, 5, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 5, 0 },
        { 0x00A1, 5, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 6, 0 },
        { 0x003E, 2, -1 },
        { 0x003F, 2, -1 },
        { 0x0046, 2, -1 },
        { 0x0042, 0, 0 },
        { 0x0056, 2, 0 },
        { 0x0064, 1, 0 },
        { 0x0076, 1, 0 },
        { 0x0098, 1, 0 },
        { 0x0099, 1, 0 },
        { 0x00AB, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0001, 8, 0 },
        { 0x0080, -5, 0 },
        { 0x0200, 0, 3 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x0000,
    },
    {
        { 0x0001, 5, -1 },
        { 0x0002, 3, 0 },
        { 0x0005, 3, -1 },
        { 0x0006, -1, 0 },
        { 0x0007, 4, 0 },
        { 0x0008, 5, -1 },
        { 0x0009, 4, 0 },
        { 0x000B, 4, -1 },
        { 0x000C, 4, -1 },
        { 0x000D, 3, 0 },
        { 0x000E, 3, 0 },
        { 0x000F, -1, 0 },
        { 0x0010, 1, -1 },
        { 0x0011, 1, -1 },
        { 0x0012, 1, -1 },
        { 0x0013, 2, -1 },
        { 0x0014, 3, -1 },
        { 0x0015, 4, -2 },
        { 0x0016, 4, -1 },
        { 0x002B, 5, -1 },
        { 0x002D, 5, -1 },
        { 0x002E, -60, 20 },
        { 0x002F, 8, -2 },
        { 0x00A1, 5, -1 },
        { 0x008E, 3, -1 },
        { 0x0064, 1, 0 },
        { 0x0098, 1, -1 },
        { 0x0099, 1, -1 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0001, 8, 0 },
        { 0x0080, -3, 1 },
        { 0x0100, 7, 0 },
        { 0x0200, -3, 1 },
        { 0x0400, 5, 0 },
        {},
    },
    {
        0x0042, 0x0005, 0x0000,
    },
    {
        { 0x0001, 3, 0 },
        { 0x0002, 1, 0 },
        { 0x0003, 2, -1 },
        { 0x0006, 1, -1 },
        { 0x0007, 5, -1 },
        { 0x0008, 7, -2 },
        { 0x0009, 2, 0 },
        { 0x000B, 6, -1 },
        { 0x000C, 7, -1 },
        { 0x000D, 2, 0 },
        { 0x000E, 3, -1 },
        { 0x000F, 7, -2 },
        { 0x002B, 5, -1 },
        { 0x002D, 5, -1 },
        { 0x002E, -60, 20 },
        { 0x002F, 9, -1 },
        { 0x00A1, 1, -1 },
        { 0x0064, 1, 0 },
        {},
    },
    {
        { 0x0100, 7, 0 },
        { 0x0200, 1, 0 },
        { 0x0800, 3, 0 },
        {},
    },
    {
        0x0040, 0x0042, COOKING_INGREDIENT_ANY_EGG, 0x0000,
    },
    {
        { 0x0003, 1, -1 },
        { 0x0005, 5, -2 },
        { 0x0007, 5, -2 },
        { 0x0008, 3, -2 },
        { 0x000B, -1, -1 },
        { 0x000C, 5, -2 },
        { 0x000E, 1, -1 },
        { 0x000F, 3, -2 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x0016, 3, -1 },
        { 0x0023, -1, 0 },
        { 0x0024, -1, 0 },
        { 0x0025, -1, 0 },
        { 0x0026, -1, 0 },
        { 0x0027, -1, 0 },
        { 0x0028, -1, 0 },
        { 0x002B, 1, -1 },
        { 0x002D, 1, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 5, 0 },
        { 0x003E, 1, -1 },
        { 0x00A3, 3, 0 },
        { 0x00A2, 3, 0 },
        { 0x00A1, 3, 0 },
        { 0x0052, -5, 1 },
        { 0x0051, 1, 0 },
        { 0x006C, 1, -1 },
        { 0x006F, 1, -1 },
        { 0x0080, 3, 0 },
        { 0x0081, 2, 0 },
        { 0x00A4, 2, 0 },
        { 0x00AB, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0001, 3, 0 },
        { 0x0080, -1, 0 },
        { 0x0100, 5, 0 },
        { 0x0400, 5, 0 },
        {},
    },
    {
        0x0043, 0x0005, 0x0042, COOKING_INGREDIENT_ANY_EGG, 0x0000,
    },
    {
        { 0x0001, 2, 0 },
        { 0x0002, 1, 0 },
        { 0x0003, 1, 0 },
        { 0x0007, 4, -1 },
        { 0x0008, 5, 0 },
        { 0x0009, 2, 0 },
        { 0x000B, 3, 0 },
        { 0x000C, 4, 0 },
        { 0x000E, 3, 0 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x0017, 5, 0 },
        { 0x0018, 6, 0 },
        { 0x0019, 7, 0 },
        { 0x001A, 8, 0 },
        { 0x001B, 9, 0 },
        { 0x001C, 10, 0 },
        { 0x001D, 1, -1 },
        { 0x001E, 1, -1 },
        { 0x001F, 1, -1 },
        { 0x0020, 2, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0023, 3, 0 },
        { 0x0024, 3, 0 },
        { 0x0025, 3, 0 },
        { 0x0026, 4, 0 },
        { 0x0027, 5, 0 },
        { 0x0028, 6, 0 },
        { 0x002B, 5, 0 },
        { 0x002D, 5, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 7, 0 },
        { 0x00A1, 7, 0 },
        { 0x00A2, 7, 0 },
        { 0x00A3, 7, 0 },
        { 0x0098, 1, 0 },
        { 0x0099, 1, 0 },
        { 0x0064, 1, 0 },
        { 0x008A, 20, -2 },
        { 0x0087, 5, 0 },
        { 0x00AB, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0100, 3, 0 },
        { 0x0400, 5, 0 },
        {},
    },
    {
        0x0041,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CUCUMBER + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_TOMATO + 1),
        0x006F,
        0x0000,
    },
    {
        { 0x0071, 7, 0 },
        { 0x0002, 7, 0 },
        { 0x0004, 5, -3 },
        { 0x0005, 3, -2 },
        { 0x0007, 5, -2 },
        { 0x0008, 4, -2 },
        { 0x000A, 5, -3 },
        { 0x000C, 4, -2 },
        { 0x000D, 4, 0 },
        { 0x0017, 4, -1 },
        { 0x0018, 4, -1 },
        { 0x0019, 4, -1 },
        { 0x001A, 5, -1 },
        { 0x001B, 5, -1 },
        { 0x001C, 6, -2 },
        { 0x0023, 3, -1 },
        { 0x0024, 3, -1 },
        { 0x0025, 3, -1 },
        { 0x0026, 4, -1 },
        { 0x0027, 4, -1 },
        { 0x0028, 5, -2 },
        { 0x0029, 4, -3 },
        { 0x0048, 4, -3 },
        { 0x0049, 4, -3 },
        { 0x004A, 4, -3 },
        { 0x002C, 4, -3 },
        { 0x002D, 4, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 2, 0 },
        { 0x00A1, 3, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x002A, 3, -3 },
        { 0x003E, 3, -2 },
        { 0x0003, 5, -2 },
        { 0x0006, 6, -2 },
        { 0x006F, 7, -1 },
        { 0x0064, 1, 0 },
        { 0x0076, 1, 0 },
        { 0x008A, 8, 0 },
        { 0x00AB, 5, 0 },
        {},
    },
    {
        { 0x0080, 5, 0 },
        { 0x0100, 5, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_STRAWBERRY + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_SUGDW_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_HMSGB_APPLE + 1),
        0x004A,
        0x0000,
    },
    {
        { 0x0048, 3, -3 },
        { 0x0049, 3, -3 },
        { 0x004A, 3, -3 },
        { 0x003F, 3, -1 },
        { 0x002A, 1, -2 },
        { 0x0029, 3, -3 },
        { 0x002C, 3, -3 },
        { 0x000A, 3, -3 },
        { 0x0004, 3, -3 },
        { 0x0055, 1, -1 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 2, 0 },
        { 0x0100, 1, 0 },
        { 0x0200, -1, 1 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_MILK,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_PINEAPPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_WILD_GRAPES + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_SUGDW_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_HMSGB_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_AEPFE_APPLE + 1),
        0x0055,
        0x0000,
    },
    {
        { 0x0048, 3, -3 },
        { 0x0049, 3, -3 },
        { 0x004A, 3, -3 },
        { 0x003F, 3, -1 },
        { 0x002A, 1, -2 },
        { 0x0029, 3, -3 },
        { 0x002C, 3, -3 },
        { 0x000A, 3, -3 },
        { 0x0004, 3, -3 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0055, 1, -1 },
        { 0x0058, 1, -1 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 2, 0 },
        { 0x0100, 0, 0 },
        { 0x0200, -1, 1 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CUCUMBER + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CABBAGE + 1),
        0x000C,
        0x0000,
    },
    {
        { 0x002B, 3, -1 },
        { 0x002D, 3, -1 },
        { 0x002E, -60, 20 },
        { 0x002F, 1, -1 },
        { 0x0001, 3, -2 },
        { 0x0007, 2, -2 },
        { 0x0008, 4, -3 },
        { 0x000B, 3, -3 },
        { 0x000E, 7, -3 },
        { 0x000F, 5, -3 },
        { 0x0006, 5, -4 },
        { 0x0003, 5, -4 },
        { 0x0005, 4, -4 },
        { 0x000C, 4, -4 },
        { 0x0009, 1, -3 },
        { 0x0056, 1, -1 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 1, 0 },
        { 0x0100, 2, 0 },
        { 0x0200, -1, 1 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_MILK,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CUCUMBER + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CABBAGE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CARROT + 1),
        0x0056,
        0x0000,
    },
    {
        { 0x002B, 3, -1 },
        { 0x002D, 3, -1 },
        { 0x002E, -60, 20 },
        { 0x002F, 1, -1 },
        { 0x0001, 3, -2 },
        { 0x0007, 2, -2 },
        { 0x0008, 4, -3 },
        { 0x000B, 3, -3 },
        { 0x000E, 7, -3 },
        { 0x000F, 5, -3 },
        { 0x0006, 5, -4 },
        { 0x0003, 5, -4 },
        { 0x0005, 4, -4 },
        { 0x000C, 4, -4 },
        { 0x0009, 1, -3 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0056, 1, -1 },
        { 0x0059, 1, -1 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 2, 0 },
        { 0x0100, 2, 0 },
        { 0x0200, -1, 1 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_STRAWBERRY + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_PINEAPPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_SUGDW_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_HMSGB_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_AEPFE_APPLE + 1),
        0x002C,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CUCUMBER + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CABBAGE + 1),
        0x000C,
        0x0000,
    },
    {
        0x0055, 0x0056, 0x0000,
    },
    {
        { 0x0048, 3, -3 },
        { 0x0049, 3, -3 },
        { 0x004A, 3, -3 },
        { 0x003F, 3, -1 },
        { 0x002A, 1, -2 },
        { 0x002B, 3, -1 },
        { 0x002D, 3, -1 },
        { 0x002E, -60, 20 },
        { 0x002F, 1, -1 },
        { 0x0001, 3, -2 },
        { 0x0007, 2, -2 },
        { 0x0008, 4, -3 },
        { 0x000B, 3, -3 },
        { 0x000E, 7, -3 },
        { 0x000F, 5, -3 },
        { 0x0006, 5, -4 },
        { 0x0003, 5, -4 },
        { 0x0005, 4, -4 },
        { 0x000C, 4, -4 },
        { 0x0009, 1, -3 },
        { 0x0029, 3, -3 },
        { 0x002C, 3, -3 },
        { 0x000A, 3, -3 },
        { 0x0004, 3, -3 },
        { 0x0055, 1, -1 },
        { 0x0056, 1, -1 },
        { 0x0057, 1, -1 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 2, 0 },
        { 0x0100, 2, 0 },
        { 0x0200, -1, 1 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_MILK,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_STRAWBERRY + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_PINEAPPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_SUGDW_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_HMSGB_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_AEPFE_APPLE + 1),
        0x002C,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CUCUMBER + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_CABBAGE + 1),
        0x000C,
        0x0000,
    },
    {
        COOKING_INGREDIENT_ANY_MILK, 0x0057, 0x0000,
    },
    {
        COOKING_INGREDIENT_ANY_MILK, 0x0055, 0x0056, 0x0000,
    },
    {
        { 0x0048, 3, -3 },
        { 0x0049, 3, -3 },
        { 0x004A, 3, -3 },
        { 0x003F, 3, -1 },
        { 0x002A, 1, -2 },
        { 0x002B, 3, -1 },
        { 0x002D, 3, -1 },
        { 0x002E, -60, 20 },
        { 0x002F, 1, -1 },
        { 0x0001, 3, -2 },
        { 0x0007, 2, -2 },
        { 0x0008, 4, -3 },
        { 0x000B, 3, -3 },
        { 0x000E, 7, -3 },
        { 0x000F, 2, -3 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0055, 1, -1 },
        { 0x0056, 1, -1 },
        { 0x0058, 1, -1 },
        { 0x0059, 1, -1 },
        { 0x005A, 1, -1 },
        { 0x0006, 5, -4 },
        { 0x0003, 5, -4 },
        { 0x0005, 4, -4 },
        { 0x000C, 4, -4 },
        { 0x0009, 1, -3 },
        { 0x0029, 3, -3 },
        { 0x002C, 3, -3 },
        { 0x000A, 3, -3 },
        { 0x0004, 3, -3 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 2, 0 },
        { 0x0100, 2, 0 },
        { 0x0200, -1, 1 },
        {},
    },
    {
        0x0001, 0x0000,
    },
    {
        { 0x0080, 2, 0 },
        { 0x0100, 2, 0 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x0002, 0x0042, 0x0000,
    },
    {
        { 0x0061, 5, 0 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 5, 0 },
        {},
    },
    {
        0x0003, 0x0000,
    },
    {
        { 0x0001, 3, 0 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x0004, 0x0000,
    },
    {
        { 0x002A, 3, 0 },
        { 0x003E, 1, 0 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0100, -1, 1 },
        {},
    },
    {
        0x0004, COOKING_INGREDIENT_ANY_MILK, 0x0000,
    },
    {
        { 0x002A, 3, -2 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        {},
    },
    {
        { 0x0080, 3, -1 },
        { 0x0100, 0, 0 },
        {},
    },
    {
        0x0006, 0x0000,
    },
    {
        { 0x0001, 0, 0 },
        { 0x0100, 5, -1 },
        {},
    },
    {
        0x0006, 0x0008, 0x0000,
    },
    {
        0x0007, 0x0000,
    },
    {
        { 0x0071, 5, 0 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 5, 0 },
        {},
    },
    {
        0x0007, 0x0000,
    },
    {
        { 0x001D, 5, -1 },
        { 0x001E, 5, -1 },
        { 0x001F, 5, -1 },
        { 0x0020, 6, -1 },
        { 0x0021, 6, -1 },
        { 0x0022, 7, -2 },
        { 0x0004, 3, -3 },
        { 0x0029, 3, -3 },
        { 0x0048, 3, -3 },
        { 0x0049, 3, -3 },
        { 0x004A, 3, -3 },
        { 0x000A, 3, -3 },
        { 0x002C, 3, -3 },
        { 0x0046, 5, -1 },
        {},
    },
    {
        { 0x0001, 3, 0 },
        {},
    },
    {
        0x0007, 0x0000,
    },
    {
        { 0x0071, 5, 0 },
        { 0x0042, 2, 0 },
        {},
    },
    {
        { 0x0080, 2, 0 },
        { 0x0100, 2, 0 },
        { 0x0400, 3, 0 },
        {},
    },
    {
        0x000A, 0x0000,
    },
    {
        { 0x002A, 1, -2 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 2, 0 },
        { 0x0100, 1, 0 },
        { 0x0200, -1, 1 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, COOKING_INGREDIENT_ANY_MILK, 0x0009, 0x0000,
    },
    {
        { 0x002A, 1, -2 },
        { 0x003E, 1, -3 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x001D, 2, -2 },
        { 0x001E, 2, -2 },
        { 0x001F, 2, -2 },
        { 0x0020, 3, -2 },
        { 0x0021, 3, -2 },
        { 0x0022, 3, -3 },
        {},
    },
    {
        { 0x0001, 2, 0 },
        {},
    },
    {
        0x0009, 0x0000,
    },
    {
        { 0x002A, 1, -1 },
        { 0x003F, 1, -1 },
        { 0x003E, 1, -1 },
        {},
    },
    {
        { 0x0001, 2, 0 },
        { 0x0100, 1, 0 },
        { 0x0200, 1, 0 },
        {},
    },
    {
        0x000B, 0x0000,
    },
    {
        { 0x0001, 2, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x000D, 0x0071, 0x0000,
    },
    {
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        {},
    },
    {
        0x000D, 0x0000,
    },
    {
        { 0x00DD, 1, 0 },
        { 0x0071, 2, -1 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 1, 0 },
        {},
    },
    {
        0x000E, 0x0000,
    },
    {
        { 0x002A, 1, 0 },
        {},
    },
    {
        { 0x0001, 2, 0 },
        { 0x0080, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0042, 0x0000,
    },
    {
        { 0x0071, 3, 0 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x0017, 3, -1 },
        { 0x0018, 3, -1 },
        { 0x0019, 3, -1 },
        { 0x001A, 4, -1 },
        { 0x001B, 4, -1 },
        { 0x001C, 4, -2 },
        {},
    },
    {
        { 0x0010, 3, 0 },
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0400, 3, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, COOKING_INGREDIENT_ANY_MILK, 0x0042, 0x0000,
    },
    {
        { 0x0002, 7, -1 },
        { 0x0005, 3, -1 },
        { 0x0007, 7, -1 },
        { 0x0008, 6, -1 },
        { 0x0009, 3, -1 },
        { 0x000B, 3, -1 },
        { 0x000C, 4, -1 },
        { 0x000D, 4, -1 },
        { 0x000E, 5, -1 },
        { 0x000F, 4, -1 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x0017, 3, -1 },
        { 0x0018, 3, -1 },
        { 0x0019, 3, -1 },
        { 0x001A, 4, -1 },
        { 0x001B, 4, -1 },
        { 0x001C, 4, -2 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0023, 2, -1 },
        { 0x0024, 2, -1 },
        { 0x0025, 2, -1 },
        { 0x0026, 3, -1 },
        { 0x0027, 3, -1 },
        { 0x0028, 3, -2 },
        { 0x002B, 3, -1 },
        { 0x002D, 4, -1 },
        { 0x002F, 2, -1 },
        { 0x00A1, 5, -1 },
        { 0x00A2, 7, -1 },
        { 0x00A3, 5, -1 },
        { 0x0061, 5, 0 },
        {},
    },
    {
        { 0x0001, 2, 0 },
        { 0x0010, 3, 0 },
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0400, 3, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, COOKING_INGREDIENT_ANY_MILK, 0x0040, 0x0042, 0x0000,
    },
    {
        { 0x0002, 7, -1 },
        { 0x0005, 3, -1 },
        { 0x0007, 7, -1 },
        { 0x0008, 6, -1 },
        { 0x0009, 3, -1 },
        { 0x000B, 3, -1 },
        { 0x000C, 4, -1 },
        { 0x000D, 4, -1 },
        { 0x000E, 5, -1 },
        { 0x000F, 4, -1 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x0017, 3, -1 },
        { 0x0018, 3, -1 },
        { 0x0019, 3, -1 },
        { 0x001A, 4, -1 },
        { 0x001B, 4, -1 },
        { 0x001C, 4, -2 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0023, 2, -1 },
        { 0x0024, 2, -1 },
        { 0x0025, 2, -1 },
        { 0x0026, 3, -1 },
        { 0x0027, 3, -1 },
        { 0x0028, 3, -2 },
        { 0x002B, 3, -1 },
        { 0x002D, 4, -1 },
        { 0x002F, 2, -1 },
        { 0x00A1, 5, -1 },
        { 0x00A2, 7, -1 },
        { 0x00A3, 5, -1 },
        { 0x0061, 5, 0 },
        {},
    },
    {
        { 0x0001, 2, 0 },
        { 0x0010, 3, 0 },
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0400, 3, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0000,
    },
    {
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x0017, 1, 0 },
        { 0x0018, 1, 0 },
        { 0x0019, 1, 0 },
        { 0x001A, 2, 0 },
        { 0x001B, 2, 0 },
        { 0x001C, 2, 0 },
        {},
    },
    {
        { 0x0100, 3, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, COOKING_INGREDIENT_ANY_MILK, 0x0000,
    },
    {
        { 0x002A, 1, -2 },
        { 0x003E, 1, -2 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0004, 3, -3 },
        { 0x0029, 3, -3 },
        { 0x0048, 3, -3 },
        { 0x0049, 3, -3 },
        { 0x004A, 3, -3 },
        { 0x000A, 3, -3 },
        { 0x002C, 3, -4 },
        { 0x008F, 7, -10 },
        { 0x0046, 3, -2 },
        { 0x0063, 3, -1 },
        { 0x005C, 3, -3 },
        { 0x0075, 3, -3 },
        { 0x007E, 3, -3 },
        {},
    },
    {
        { 0x0001, 2, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_MILK, 0x0000,
    },
    {
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        {},
    },
    {
        { 0x0080, 4, -1 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_MILK, 0x0000,
    },
    {
        { 0x001D, 2, 0 },
        { 0x001E, 2, 0 },
        { 0x001F, 2, 0 },
        { 0x0020, 3, 0 },
        { 0x0021, 3, 0 },
        { 0x0022, 3, 0 },
        {},
    },
    {
        { 0x0100, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_CHEESE, COOKING_INGREDIENT_ANY_EGG, COOKING_INGREDIENT_ANY_MILK, 0x0000,
    },
    {
        { 0x003E, 5, -2 },
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0023, 2, -1 },
        { 0x0024, 2, -1 },
        { 0x0025, 2, -1 },
        { 0x0026, 3, -1 },
        { 0x0027, 3, -1 },
        { 0x0028, 3, -2 },
        { 0x002A, 2, -1 },
        { 0x0071, 2, 0 },
        { 0x005C, 5, -3 },
        { 0x0075, 5, -3 },
        { 0x007E, 5, -3 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_CHEESE, 0x0041, 0x0000,
    },
    {
        { 0x003E, 5, -2 },
        { 0x0023, 2, 0 },
        { 0x0024, 2, 0 },
        { 0x0025, 2, 0 },
        { 0x0026, 3, 0 },
        { 0x0027, 3, 0 },
        { 0x0028, 3, 0 },
        { 0x0002, 5, 0 },
        { 0x0008, 5, 0 },
        { 0x0009, 5, 0 },
        { 0x000B, 5, 0 },
        { 0x000C, 5, 0 },
        { 0x000F, 5, 0 },
        { 0x002B, 6, 0 },
        { 0x002D, 5, 0 },
        { 0x002F, 8, 0 },
        { 0x00A3, 4, 0 },
        { 0x00A2, 3, 0 },
        { 0x00A1, 2, 0 },
        {},
    },
    {
        { 0x0001, 3, 0 },
        { 0x0010, 5, 0 },
        { 0x0080, -5, 0 },
        { 0x0100, 5, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_SUGDW_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_HMSGB_APPLE + 1),
        0x004A,
        COOKING_INGREDIENT_ANY_EGG,
        0x0071,
        0x0043,
        0x0000,
    },
    {
        { 0x0010, 3, -1 },
        { 0x0011, 3, -1 },
        { 0x0012, 3, -1 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -1 },
        { 0x0015, 6, -2 },
        { 0x002A, 3, -2 },
        { 0x003E, 1, -2 },
        { 0x0029, 3, -2 },
        { 0x0048, 3, -2 },
        { 0x0049, 3, -2 },
        { 0x004A, 3, -2 },
        { 0x0075, 5, -2 },
        { 0x0076, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_SUGDW_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_HMSGB_APPLE + 1),
        0x004A,
        0x0000,
    },
    {
        { 0x002A, 3, 0 },
        { 0x003E, 1, 0 },
        { 0x0029, 3, 0 },
        { 0x0048, 3, 0 },
        { 0x0049, 3, 0 },
        { 0x004A, 3, 0 },
        { 0x0076, 1, 0 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0100, -1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_SUGDW_APPLE + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_HMSGB_APPLE + 1),
        0x004A,
        0x0000,
    },
    {
        { 0x0042, 1, 0 },
        { 0x0071, 1, 0 },
        {},
    },
    {
        { 0x0080, 1, -1 },
        { 0x0100, 1, 0 },
        {},
    },
    {
        0x002B, 0x0040, 0x0000,
    },
    {
        { 0x0001, 3, 0 },
        { 0x0004, 3, 0 },
        { 0x0100, 1, 0 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x002C, 0x0000,
    },
    {
        { 0x002A, 3, -2 },
        { 0x003E, 1, -1 },
        { 0x003F, 1, -1 },
        {},
    },
    {
        { 0x0100, -1, 0 },
        {},
    },
    {
        0x002C, 0x0000,
    },
    {
        { 0x002A, 1, -2 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        { 0x0080, 2, 0 },
        { 0x0100, 1, 0 },
        { 0x0200, 0, 0 },
        {},
    },
    {
        0x002D, 0x0040, 0x0000,
    },
    {
        { 0x0001, 3, 0 },
        { 0x0004, 3, 0 },
        { 0x0100, 1, 0 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x002F, 0x0040, 0x0000,
    },
    {
        { 0x0001, 3, 0 },
        { 0x0004, 3, 0 },
        { 0x0100, 1, 0 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x0040, 0x0080, 0x0000,
    },
    {
        { 0x006C, 5, -1 },
        {},
    },
    {
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x0041,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_APPLE_JAM + 1),
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_GRAPE_JAM + 1),
        0x005C,
        0x0000,
    },
    {
        { 0x002A, 2, -1 },
        { 0x0075, 5, -2 },
        { 0x007E, 5, -2 },
        { 0x005C, 5, -2 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 1, 0 },
        {},
    },
    {
        0x0041, 0x0071, 0x0000,
    },
    {
        { 0x002A, 2, -1 },
        {},
    },
    {
        0x0041, 0x002C, 0x0000,
    },
    {
        { 0x002A, 2, -1 },
        { 0x003F, 1, -1 },
        {},
    },
    {
        0x0041, 0x0044, 0x0042, 0x0000,
    },
    {
        { 0x0001, 2, 0 },
        { 0x0002, 7, 0 },
        { 0x0006, 5, -2 },
        { 0x0007, 7, 0 },
        { 0x0008, 6, 0 },
        { 0x0009, 4, 0 },
        { 0x000A, 7, -3 },
        { 0x000B, 6, 0 },
        { 0x000C, 7, 0 },
        { 0x000D, 5, 0 },
        { 0x000E, 2, 0 },
        { 0x000F, 3, 0 },
        { 0x0010, 3, 0 },
        { 0x0011, 3, 0 },
        { 0x0012, 3, 0 },
        { 0x0013, 4, -1 },
        { 0x0014, 5, -2 },
        { 0x0015, 6, -2 },
        { 0x006F, 4, 0 },
        { 0x0016, 5, 0 },
        { 0x001D, 3, 0 },
        { 0x001E, 3, 0 },
        { 0x001F, 3, 0 },
        { 0x0020, 4, -1 },
        { 0x0021, 5, -2 },
        { 0x0022, 5, -2 },
        { 0x0023, 4, 0 },
        { 0x0024, 4, 0 },
        { 0x0025, 4, 0 },
        { 0x0026, 5, -1 },
        { 0x0027, 6, -2 },
        { 0x0028, 6, -2 },
        { 0x0029, 7, -3 },
        { 0x0048, 7, -3 },
        { 0x0049, 7, -3 },
        { 0x004A, 7, -3 },
        { 0x002A, 7, -2 },
        { 0x002B, 5, 0 },
        { 0x002C, 3, -2 },
        { 0x002D, 5, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 4, 0 },
        { 0x00A1, 5, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 6, 0 },
        { 0x003E, 2, -1 },
        { 0x003F, 2, -1 },
        { 0x0046, 2, -1 },
        { 0x0056, 2, 0 },
        { 0x0064, 1, 0 },
        { 0x0076, 1, 0 },
        { 0x0098, 1, 0 },
        { 0x0099, 1, 0 },
        { 0x00AB, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0001, 8, 0 },
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 3, 0 },
        {},
    },
    {
        0x0041, 0x0000,
    },
    {
        { 0x0071, 1, 0 },
        { 0x002A, 1, -2 },
        { 0x0075, 5, -2 },
        { 0x007E, 5, -2 },
        { 0x005C, 5, -2 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0041, 0x0042, 0x0000,
    },
    {
        { 0x0010, 4, -1 },
        { 0x0011, 4, -1 },
        { 0x0012, 4, -1 },
        { 0x0013, 5, -1 },
        { 0x0014, 6, -1 },
        { 0x0015, 7, -2 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0071, 1, 0 },
        { 0x0061, 1, 0 },
        {},
    },
    {
        { 0x0010, 1, -1 },
        { 0x0080, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_MEDIUM_FISH + 1),
        0x00A3,
        0x0000,
    },
    {
        { 0x00A2, 5, 0 },
        { 0x00A3, 5, 0 },
        {},
    },
    {
        { 0x0400, 3, 0 },
        {},
    },
    {
        0x00A2, 0x0000,
    },
    {
        { 0x0042, 3, 0 },
        {},
    },
    {
        { 0x0100, 3, 0 },
        { 0x0400, 3, 0 },
        {},
    },
    {
        0x0040, 0x006C, 0x0080, 0x0000,
    },
    {
        { 0x0003, 2, -1 },
        { 0x000C, 3, -1 },
        { 0x002D, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x002B, 5, 0 },
        { 0x002F, 8, 0 },
        { 0x008A, 8, 0 },
        { 0x00A9, 2, 0 },
        {},
    },
    {
        { 0x0400, 3, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_CHEESE, 0x0043, 0x0061, 0x0000,
    },
    {
        { 0x0002, 7, 0 },
        { 0x0006, 8, -1 },
        { 0x0007, 7, -1 },
        { 0x0008, 6, -1 },
        { 0x0009, 2, 0 },
        { 0x000A, 3, -1 },
        { 0x000B, 3, 0 },
        { 0x000C, 3, 0 },
        { 0x000D, 2, 0 },
        { 0x000F, 6, -1 },
        { 0x0010, 4, 0 },
        { 0x0011, 4, 0 },
        { 0x0012, 4, 0 },
        { 0x0013, 5, 0 },
        { 0x0014, 6, 0 },
        { 0x0015, 7, 0 },
        { 0x0017, 3, 0 },
        { 0x0018, 3, 0 },
        { 0x0019, 3, 0 },
        { 0x001A, 4, 0 },
        { 0x001B, 4, 0 },
        { 0x001C, 4, 0 },
        { 0x0023, 2, -1 },
        { 0x0024, 2, -1 },
        { 0x0025, 2, -1 },
        { 0x0026, 3, -1 },
        { 0x0027, 3, -1 },
        { 0x0028, 3, -2 },
        { 0x002B, 2, 0 },
        { 0x002D, 5, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 3, 0 },
        { 0x00A1, 4, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        {},
    },
    {
        { 0x0001, 7, 0 },
        { 0x0080, 1, 0 },
        { 0x0100, 3, 0 },
        {},
    },
    {
        0x0043, 0x0000,
    },
    {
        { 0x0001, 1, 0 },
        { 0x0005, 1, -1 },
        { 0x0008, 3, -1 },
        { 0x000B, 3, 0 },
        { 0x000C, 3, -1 },
        { 0x000D, 2, -1 },
        { 0x000F, 3, 0 },
        { 0x0010, 7, -1 },
        { 0x0011, 7, -1 },
        { 0x0012, 7, -1 },
        { 0x0013, 8, -1 },
        { 0x0014, 8, -1 },
        { 0x0015, 9, -2 },
        { 0x002B, 3, 0 },
        { 0x002D, 3, 0 },
        { 0x002F, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x00A1, 6, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x0098, 5, 0 },
        { 0x0099, 5, 0 },
        { 0x008A, 8, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 7, 0 },
        { 0x0800, 5, 0 },
        {},
    },
    {
        0x0084, 0x0044, 0x0000,
    },
    {
        0x0043, 0x0044, 0x0000,
    },
    {
        { 0x0001, 1, 0 },
        { 0x0005, 1, -1 },
        { 0x0008, 3, -1 },
        { 0x000B, 3, 0 },
        { 0x000C, 3, -1 },
        { 0x000D, 2, -1 },
        { 0x000F, 3, 0 },
        { 0x0010, 2, -1 },
        { 0x0011, 2, -1 },
        { 0x0012, 2, -1 },
        { 0x0013, 3, -1 },
        { 0x0014, 3, -1 },
        { 0x0015, 4, -2 },
        { 0x002B, 3, 0 },
        { 0x002D, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 3, 0 },
        { 0x00A1, 6, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x0098, 5, 0 },
        { 0x0099, 5, 0 },
        { 0x00AB, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 3, 0 },
        { 0x0800, 2, 0 },
        {},
    },
    {
        0x0043, 0x008E, 0x0000,
    },
    {
        0x0084, 0x008E, 0x0000,
    },
    {
        { 0x0001, 1, 0 },
        { 0x0005, 1, -1 },
        { 0x0008, 3, -1 },
        { 0x000B, 3, 0 },
        { 0x000C, 3, -1 },
        { 0x000D, 2, -1 },
        { 0x000F, 3, 0 },
        { 0x0010, 2, -1 },
        { 0x0011, 2, -1 },
        { 0x0012, 2, -1 },
        { 0x0013, 3, -1 },
        { 0x0014, 3, -1 },
        { 0x0015, 4, -2 },
        { 0x002B, 3, 0 },
        { 0x002D, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 3, -5 },
        { 0x00A1, 6, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x0098, 5, 0 },
        { 0x0099, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 7, 0 },
        { 0x0800, 5, 0 },
        {},
    },
    {
        0x0084, 0x0042, 0x0000,
    },
    {
        { 0x0001, -2, 0 },
        { 0x0005, 1, -1 },
        { 0x0008, 3, -1 },
        { 0x000B, 1, 0 },
        { 0x000C, 3, -1 },
        { 0x000D, 2, -1 },
        { 0x000F, 3, 0 },
        { 0x0010, 7, -1 },
        { 0x0011, 7, -1 },
        { 0x0012, 7, -1 },
        { 0x0013, 8, -1 },
        { 0x0014, 8, -1 },
        { 0x0015, 9, -2 },
        { 0x002B, 3, 0 },
        { 0x002D, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 3, 0 },
        { 0x00A1, 6, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x0098, 5, 0 },
        { 0x0099, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 7, 0 },
        { 0x0800, 5, 0 },
        {},
    },
    {
        0x004B, 0x0000,
    },
    {
        { 0x0001, 1, 0 },
        { 0x0005, 1, -1 },
        { 0x0008, 3, -1 },
        { 0x000B, 3, 0 },
        { 0x000C, 3, -1 },
        { 0x000D, 2, -1 },
        { 0x000F, 3, 0 },
        { 0x0010, 7, -1 },
        { 0x0011, 7, -1 },
        { 0x0012, 7, -1 },
        { 0x0013, 8, -1 },
        { 0x0014, 8, -1 },
        { 0x0015, 9, -2 },
        { 0x002B, 3, 0 },
        { 0x002D, 3, 0 },
        { 0x002F, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x00A1, 6, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x0098, 5, 0 },
        { 0x0099, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 7, 0 },
        { 0x0800, 5, 0 },
        {},
    },
    {
        0x004B, 0x008E, 0x0000,
    },
    {
        0x0088, 0x008E, 0x0000,
    },
    {
        { 0x0001, 1, 0 },
        { 0x0005, 1, -1 },
        { 0x0008, 3, -1 },
        { 0x000B, 3, 0 },
        { 0x000C, 3, -1 },
        { 0x000D, 2, -1 },
        { 0x000F, 3, 0 },
        { 0x0010, 2, -1 },
        { 0x0011, 2, -1 },
        { 0x0012, 2, -1 },
        { 0x0013, 3, -1 },
        { 0x0014, 3, -1 },
        { 0x0015, 4, -2 },
        { 0x002B, 3, 0 },
        { 0x002D, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 3, -5 },
        { 0x00A1, 6, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x0098, 5, 0 },
        { 0x0099, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 3, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 7, 0 },
        { 0x0800, 5, 0 },
        {},
    },
    {
        0x0088, 0x0042, 0x0000,
    },
    {
        { 0x0001, -2, 0 },
        { 0x0005, 1, -1 },
        { 0x0008, 3, -1 },
        { 0x000B, 1, 0 },
        { 0x000C, 3, -1 },
        { 0x000D, 2, -1 },
        { 0x000F, 3, 0 },
        { 0x0010, 7, -1 },
        { 0x0011, 7, -1 },
        { 0x0012, 7, -1 },
        { 0x0013, 8, -1 },
        { 0x0014, 8, -1 },
        { 0x0015, 9, -2 },
        { 0x002B, 3, 0 },
        { 0x002D, 3, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 3, -1 },
        { 0x00A1, 6, 0 },
        { 0x00A2, 5, 0 },
        { 0x00A3, 4, 0 },
        { 0x0098, 5, 0 },
        { 0x0099, 5, 0 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0080, 1, 0 },
        { 0x0100, 3, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 7, 0 },
        { 0x0800, 5, 0 },
        {},
    },
    {
        0x004B, 0x0000,
    },
    {
        { 0x0010, 1, 0 },
        { 0x0020, 1, 0 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0043, 0x0042, 0x0000,
    },
    {
        { 0x0001, 3, -1 },
        { 0x0002, 6, -1 },
        { 0x0003, 3, -1 },
        { 0x0005, 4, -1 },
        { 0x0007, 5, -1 },
        { 0x0008, 6, -1 },
        { 0x0009, 5, -1 },
        { 0x000A, 5, 0 },
        { 0x000B, 7, -1 },
        { 0x000C, 5, -1 },
        { 0x000D, 6, -1 },
        { 0x000E, 5, 0 },
        { 0x000F, 6, -1 },
        { 0x0010, 4, 0 },
        { 0x0011, 4, 0 },
        { 0x0012, 4, 0 },
        { 0x0013, 5, 0 },
        { 0x0014, 5, 0 },
        { 0x0015, 5, 0 },
        { 0x0016, 4, 0 },
        { 0x006F, 5, 0 },
        { 0x002D, 6, 0 },
        { 0x002E, -60, 20 },
        { 0x002F, 2, 0 },
        { 0x00A1, 5, -1 },
        { 0x00A2, 7, -1 },
        { 0x00A3, 6, -1 },
        { 0x0046, -2, 1 },
        { 0x008F, -1, 1 },
        { 0x00A9, 3, 0 },
        {},
    },
    {
        { 0x0010, 1, 0 },
        { 0x0100, 1, 0 },
        { 0x0400, 1, 0 },
        {},
    },
    {
        0x000C, 0x002B, 0x002D, 0x0000,
    },
    {
        { 0x002A, 3, -1 },
        { 0x00A3, 3, 0 },
        { 0x00A2, 2, 0 },
        { 0x00A1, 1, 0 },
        { 0x002F, 8, 0 },
        { 0x002E, -60, 20 },
        { 0x0002, 5, 0 },
        { 0x0042, 2, 0 },
        {},
    },
    {
        0x0045, 0x0000,
    },
    {
        0x0098, 0x0000,
    },
    {
        { 0x0071, 1, 0 },
        { 0x0042, 1, 0 },
        {},
    },
    {
        { 0x0080, 1, -1 },
        { 0x0100, 1, 0 },
        { 0x0200, 1, 0 },
        { 0x0400, 1, 0 },
        { 0x0800, 1, 0 },
        {},
    },
    {
        0x0040, 0x0000,
    },
    {
        { 0x0080, -2, 0 },
        { 0x0100, 2, 0 },
        { 0x0400, 3, 0 },
        { 0x0800, 4, 0 },
        {},
    },
    {
        0x0040, 0x0000,
    },
    {
        { 0x0030, 2, 0 },
        { 0x0031, 0, -1 },
        { 0x0032, -2, 1 },
        { 0x0033, -1, -1 },
        { 0x0034, 0, 0 },
        { 0x0035, 1, -1 },
        { 0x0036, 4, 0 },
        { 0x0037, 1, -1 },
        { 0x0038, 2, -2 },
        {},
    },
    {
        0x0040, 0x008E, 0x0000,
    },
    {
        { 0x0080, 2, -1 },
        { 0x0100, 2, 0 },
        { 0x0400, 2, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0040, 0x0000,
    },
    {
        { 0x0080, 2, 0 },
        { 0x0100, 2, 0 },
        { 0x0400, 2, 0 },
        {},
    },
    {
        0x000D, 0x002A, 0x0000,
    },
    {
        { 0x0080, 2, 0 },
        { 0x0100, 1, 0 },
        {},
    },
    {
        0x0002, 0x0008, 0x0042, 0x0043, COOKING_INGREDIENT_ANY_EGG, 0x0000,
    },
    {
        { 0x0400, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_MEDIUM_FISH + 1),
        0x00A3,
        0x0000,
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0043, 0x0071, 0x0000,
    },
    {
        { 0x0010, 1, -1 },
        { 0x0011, 1, -1 },
        { 0x0012, 1, -1 },
        { 0x0013, 2, -1 },
        { 0x0014, 2, -1 },
        { 0x0015, 2, -2 },
        { 0x002A, 2, -1 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0043, 0x0071, 0x0046, 0x0000,
    },
    {
        0x0046, 0x008C, 0x0000,
    },
    {
        { 0x0010, 1, -1 },
        { 0x0011, 1, -1 },
        { 0x0012, 1, -1 },
        { 0x0013, 2, -1 },
        { 0x0014, 2, -1 },
        { 0x0015, 2, -2 },
        { 0x002A, 2, -1 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, COOKING_INGREDIENT_ANY_MILK, 0x0000,
    },
    {
        { 0x0010, 2, -1 },
        { 0x0011, 2, -1 },
        { 0x0012, 2, -1 },
        { 0x0013, 3, -1 },
        { 0x0014, 3, -1 },
        { 0x0015, 3, -2 },
        { 0x001D, 2, -1 },
        { 0x001E, 2, -1 },
        { 0x001F, 2, -1 },
        { 0x0020, 3, -1 },
        { 0x0021, 3, -1 },
        { 0x0022, 3, -2 },
        { 0x0004, 5, -3 },
        { 0x000A, 5, -3 },
        { 0x0029, 5, -3 },
        { 0x0048, 5, -3 },
        { 0x0049, 5, -3 },
        { 0x004A, 5, -3 },
        { 0x002A, 2, -2 },
        { 0x002C, 5, -3 },
        { 0x005C, 5, -5 },
        { 0x0075, 5, -5 },
        { 0x007E, 5, -5 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0043, 0x0071, 0x0000,
    },
    {
        { 0x003E, 5, -2 },
        { 0x0010, 2, -1 },
        { 0x0011, 2, -1 },
        { 0x0012, 2, -1 },
        { 0x0013, 3, -1 },
        { 0x0014, 3, -1 },
        { 0x0015, 3, -2 },
        { 0x0004, 5, -3 },
        { 0x000A, 5, -3 },
        { 0x0029, 5, -3 },
        { 0x0048, 5, -3 },
        { 0x0049, 5, -3 },
        { 0x004A, 5, -3 },
        { 0x002A, 2, -1 },
        { 0x002C, 5, -2 },
        { 0x008F, 7, -7 },
        { 0x005C, 5, -4 },
        { 0x0075, 5, -4 },
        { 0x007E, 5, -4 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        {},
    },
    {
        COOKING_INGREDIENT_ANY_EGG, 0x0043, 0x0071, 0x0046, 0x0000,
    },
    {
        { 0x003E, 5, -2 },
        { 0x0010, 2, -1 },
        { 0x0011, 2, -1 },
        { 0x0012, 2, -1 },
        { 0x0013, 3, -1 },
        { 0x0014, 3, -1 },
        { 0x0015, 3, -2 },
        { 0x0004, 5, -3 },
        { 0x000A, 5, -3 },
        { 0x0029, 5, -3 },
        { 0x0048, 5, -3 },
        { 0x0049, 5, -3 },
        { 0x004A, 5, -3 },
        { 0x002A, 2, -1 },
        { 0x002C, 5, -2 },
        { 0x008F, 7, -7 },
        { 0x005C, 5, -4 },
        { 0x0075, 5, -4 },
        { 0x007E, 5, -4 },
        {},
    },
    {
        { 0x0001, 1, 0 },
        {},
    },
    {
        0x0043,
        0x0042,
        COOKING_INGREDIENT_ANY_EGG,
        COOKING_INGREDIENT_ANY_MILK,
        COOKING_INGREDIENT_OR_NEXT | (ITEM_FOOD_BUTTER + 1),
        0x002A,
        0x0000,
    },
    {
        { 0x005C, 5, -1 },
        { 0x0075, 5, -1 },
        { 0x007E, 5, -1 },
        { 0x0071, 4, -1 },
        { 0x002A, 3, -1 },
        {},
    },
    {
        { 0x0010, 3, 0 },
        { 0x0080, 2, -1 },
        {},
    },
    {
        0x0047, 0x0000,
    },
    {
        { 0x000A, 3, -5 },
        { 0x0004, 3, -5 },
        { 0x002C, 3, -4 },
        { 0x0029, 3, -6 },
        { 0x0048, 3, -6 },
        { 0x0049, 3, -6 },
        { 0x004A, 3, -6 },
        { 0x002A, 2, -3 },
        { 0x003E, 5, -4 },
        { 0x001D, 5, -3 },
        { 0x001E, 5, -3 },
        { 0x001F, 5, -3 },
        { 0x0020, 6, -4 },
        { 0x0021, 6, -5 },
        { 0x0022, 7, -6 },
        { 0x0030, 10, -3 },
        { 0x0031, 2, -10 },
        { 0x0032, -10, -10 },
        { 0x0033, 5, -2 },
        { 0x0034, 2, -3 },
        { 0x0035, 7, -2 },
        { 0x0036, 5, 0 },
        { 0x0037, 3, 0 },
        { 0x0038, 1, -10 },
        {},
    },
    {
        { 0x0001, 3, 0 },
        { 0x0080, 3, 0 },
        {},
    },
    {
        0x0029, 0x0049, 0x004A, 0x0000,
    },
    {
        0x0029, 0x0048, 0x004A, 0x0000,
    },
    {
        0x0029, 0x0048, 0x0049, 0x0000,
    },
    {
        0x002A, 0x0034, 0x0037, 0x00AF, 0x0000,
    },
    {
        0x003A, 0x0030, 0x0000,
    },
    {
        0x002A, 0x0034, 0x0038, 0x00AF, 0x0000,
    },
    {
        0x003C, 0x0031, 0x0000,
    },
    {
        0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x00DC,
        0x0000,
    },
    {
        0x009B, 0x009C, 0x009D, 0x009E, 0x009F, 0x00A0, 0x003B, 0x003D,
        0x0000,
    },
    {
        0x009A, 0x0000,
    },
    {
        { 0x0030, 20, 0 },
        { 0x0031, 0, -1 },
        { 0x0032, 0, -10 },
        { 0x0033, 10, -5 },
        { 0x0034, 5, -6 },
        { 0x0035, 15, -4 },
        { 0x0036, 10, 0 },
        { 0x0037, 30, 0 },
        { 0x0038, 10, -25 },
        {},
    },
    {
        0x00AC, 0x00AD, 0x00AE, 0x00AF, 0x00B0, 0x0000,
    },
    {
        0x00A1, 0x00A2, 0x00A3, 0x00E2, 0x00E3, 0x0000,
    },
    {
        0x0015, 0x001C, 0x0022, 0x0028, 0x00B6, 0x00BC, 0x0000,
    },
    {
        0x00C4, 0x00C5, 0x00C6, 0x00C7, 0x00C8, 0x00C9, 0x00CA, 0x0000,
    },
};


}

// The evaluator reads the saved record layout directly. Its complete type
// and constructor implementation dependencies follow the earlier ROM tables.
#include "cooking_recipe_inventory.hh"

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
    "    .align 2, 0\n"
    "\n"
    "    .global EvaluateCookingRecipe\n"
    "    .thumb_func\n"
    "EvaluateCookingRecipe:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x30\n"
    "    str r0, [sp, #0x24]\n"
    "    str r1, [sp, #0x28]\n"
    "    ldr r0, .LRecipeDefinitions @ =gCookingRecipeDefinitions\n"
    "    mov r8, r0\n"
    "    add r1, sp, #0x10\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    ldr r2, [sp, #0x28]\n"
    "    ldrh r0, [r2, #0x12]\n"
    "    lsls r0, r0, #0x14\n"
    "    lsrs r0, r0, #0x14\n"
    "    strh r0, [r1, #6]\n"
    "    mov r3, r8\n"
    "    ldrh r0, [r3]\n"
    "    mov sl, r1\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_08099FF4\n"
    "    b .Ljp_0809A2C4\n"
    ".Ljp_08099FF4:\n"
    "    adds r2, #2\n"
    "    str r2, [sp, #0x2c]\n"
    ".Ljp_08099FF8:\n"
    "    movs r0, #0\n"
    "    mov r4, sl\n"
    "    strh r0, [r4, #2]\n"
    "    strh r0, [r4, #4]\n"
    "    ldr r1, [sp, #0x28]\n"
    "    ldrh r0, [r1, #0x12]\n"
    "    lsls r0, r0, #0x14\n"
    "    lsrs r4, r0, #0x14\n"
    "    ldr r2, [sp, #0x2c]\n"
    "    mov r1, sp\n"
    "    movs r3, #7\n"
    ".Ljp_0809A00E:\n"
    "    ldrh r0, [r2]\n"
    "    strh r0, [r1]\n"
    "    adds r2, #2\n"
    "    adds r1, #2\n"
    "    subs r3, #1\n"
    "    cmp r3, #0\n"
    "    bge .Ljp_0809A00E\n"
    "    movs r2, #0\n"
    "    mov ip, r2\n"
    "    mov r3, r8\n"
    "    ldrh r1, [r3, #6]\n"
    "    movs r0, #(" STRINGIFY(COOKING_RECIPE_REQUIRE_FRYING_PAN_OR_OVEN) " >> 5)\n"
    "    lsls r0, r0, #5\n"
    "    ands r0, r1\n"
    "    adds r5, r1, #0\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A048\n"
    "    movs r2, #0x42\n"
    "    ands r2, r4\n"
    "    cmp r2, #2\n"
    "    beq .Ljp_0809A044\n"
    "    movs r1, #0x40\n"
    "    eors r1, r2\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    lsrs r0, r0, #0x1f\n"
    "    mov ip, r0\n"
    ".Ljp_0809A044:\n"
    "    ldr r0, .LKeepNonAlternativeUtensils @ =0x0000FFBD\n"
    "    ands r4, r0\n"
    ".Ljp_0809A048:\n"
    "    movs r3, #0\n"
    "    movs r6, #1\n"
    "    adds r1, r5, #0\n"
    "    b .Ljp_0809A05A\n"
    "    .align 2, 0\n"
    ".LRecipeDefinitions: .word gCookingRecipeDefinitions\n"
    ".LKeepNonAlternativeUtensils: .word 0x0000FFBD\n"
    ".Ljp_0809A058:\n"
    "    adds r3, #1\n"
    ".Ljp_0809A05A:\n"
    "    cmp r3, #0xb\n"
    "    bgt .Ljp_0809A078\n"
    "    adds r2, r6, #0\n"
    "    lsls r2, r3\n"
    "    ands r2, r1\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0809A058\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r2\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A074\n"
    "    eors r4, r2\n"
    "    b .Ljp_0809A058\n"
    ".Ljp_0809A074:\n"
    "    movs r0, #1\n"
    "    mov ip, r0\n"
    ".Ljp_0809A078:\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_0809A0BC\n"
    "    mov r1, r8\n"
    "    ldr r0, [r1, #0x10]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A0B4\n"
    "    adds r2, r0, #0\n"
    "    ldrh r1, [r2]\n"
    "    cmp r1, #0\n"
    "    beq .Ljp_0809A0B4\n"
    "    mov r3, sl\n"
    ".Ljp_0809A08E:\n"
    "    adds r0, r4, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A0AC\n"
    "    eors r4, r1\n"
    "    movs r0, #2\n"
    "    ldrsb r0, [r2, r0]\n"
    "    ldrh r1, [r3, #2]\n"
    "    adds r1, r1, r0\n"
    "    strh r1, [r3, #2]\n"
    "    movs r0, #3\n"
    "    ldrsb r0, [r2, r0]\n"
    "    ldrh r1, [r3, #4]\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r3, #4]\n"
    ".Ljp_0809A0AC:\n"
    "    adds r2, #4\n"
    "    ldrh r1, [r2]\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_0809A08E\n"
    ".Ljp_0809A0B4:\n"
    "    cmp r4, #0\n"
    "    beq .Ljp_0809A0BC\n"
    "    movs r2, #1\n"
    "    mov ip, r2\n"
    ".Ljp_0809A0BC:\n"
    "    mov r3, r8\n"
    "    ldr r4, [r3, #8]\n"
    "    ldrh r0, [r4]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0809A0C8\n"
    "    b .Ljp_0809A214\n"
    ".Ljp_0809A0C8:\n"
    "    mov r7, sp\n"
    "    movs r0, #(" STRINGIFY(COOKING_INGREDIENT_OR_NEXT) " >> 8)\n"
    "    lsls r0, r0, #8\n"
    "    mov sb, r0\n"
    ".Ljp_0809A0D0:\n"
    "    ldr r6, .Ljp_0809A0E8 @ =0x0000FFFF\n"
    "    ldrh r1, [r4]\n"
    "    ldr r0, .LCookingIngredientAnyMilk\n"
    "    cmp r1, r0\n"
    "    beq .Ljp_0809A12A\n"
    "    cmp r1, r0\n"
    "    bgt .Ljp_0809A0F0\n"
    "    subs r0, #(" STRINGIFY(COOKING_INGREDIENT_ANY_MILK - COOKING_INGREDIENT_ANY_EGG) ")\n"
    "    cmp r1, r0\n"
    "    beq .Ljp_0809A104\n"
    "    b .Ljp_0809A1A4\n"
    "    .align 2, 0\n"
    ".Ljp_0809A0E8: .word 0x0000FFFF\n"
    ".LCookingIngredientAnyMilk: .word " STRINGIFY(COOKING_INGREDIENT_ANY_MILK) "\n"
    ".Ljp_0809A0F0:\n"
    "    ldr r0, .LCookingIngredientAnyCheese\n"
    "    cmp r1, r0\n"
    "    beq .Ljp_0809A150\n"
    "    adds r0, #(" STRINGIFY(COOKING_INGREDIENT_ANY_MAYONNAISE - COOKING_INGREDIENT_ANY_CHEESE) ")\n"
    "    cmp r1, r0\n"
    "    beq .Ljp_0809A176\n"
    "    b .Ljp_0809A1A4\n"
    "    .align 2, 0\n"
    ".LCookingIngredientAnyCheese: .word " STRINGIFY(COOKING_INGREDIENT_ANY_CHEESE) "\n"
    ".Ljp_0809A104:\n"
    "    movs r1, #0\n"
    "    ldrh r0, [r7]\n"
    "    subs r0, #0x10\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bls .Ljp_0809A184\n"
    ".Ljp_0809A112:\n"
    "    adds r1, #1\n"
    "    cmp r1, #7\n"
    "    bgt .Ljp_0809A1E4\n"
    "    lsls r0, r1, #1\n"
    "    add r0, sp\n"
    "    ldrh r0, [r0]\n"
    "    subs r0, #0x10\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bhi .Ljp_0809A112\n"
    "    b .Ljp_0809A19E\n"
    ".Ljp_0809A12A:\n"
    "    movs r1, #0\n"
    "    ldrh r0, [r7]\n"
    "    subs r0, #0x1d\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bls .Ljp_0809A184\n"
    ".Ljp_0809A138:\n"
    "    adds r1, #1\n"
    "    cmp r1, #7\n"
    "    bgt .Ljp_0809A1E4\n"
    "    lsls r0, r1, #1\n"
    "    add r0, sp\n"
    "    ldrh r0, [r0]\n"
    "    subs r0, #0x1d\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bhi .Ljp_0809A138\n"
    "    b .Ljp_0809A19E\n"
    ".Ljp_0809A150:\n"
    "    movs r1, #0\n"
    "    ldrh r0, [r7]\n"
    "    subs r0, #0x23\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bls .Ljp_0809A184\n"
    ".Ljp_0809A15E:\n"
    "    adds r1, #1\n"
    "    cmp r1, #7\n"
    "    bgt .Ljp_0809A1E4\n"
    "    lsls r0, r1, #1\n"
    "    add r0, sp\n"
    "    ldrh r0, [r0]\n"
    "    subs r0, #0x23\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bhi .Ljp_0809A15E\n"
    "    b .Ljp_0809A19E\n"
    ".Ljp_0809A176:\n"
    "    movs r1, #0\n"
    "    ldrh r0, [r7]\n"
    "    subs r0, #0x17\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bhi .Ljp_0809A188\n"
    ".Ljp_0809A184:\n"
    "    movs r6, #0\n"
    "    b .Ljp_0809A1E4\n"
    ".Ljp_0809A188:\n"
    "    adds r1, #1\n"
    "    cmp r1, #7\n"
    "    bgt .Ljp_0809A1E4\n"
    "    lsls r0, r1, #1\n"
    "    add r0, sp\n"
    "    ldrh r0, [r0]\n"
    "    subs r0, #0x17\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    cmp r0, #5\n"
    "    bhi .Ljp_0809A188\n"
    ".Ljp_0809A19E:\n"
    "    lsls r0, r1, #0x10\n"
    "    lsrs r6, r0, #0x10\n"
    "    b .Ljp_0809A1E4\n"
    ".Ljp_0809A1A4:\n"
    "    movs r2, #0\n"
    "    ldrh r1, [r4]\n"
    "    ldr r3, .LCookingIngredientItemMask\n"
    "    ands r3, r1\n"
    "    mov r0, sb\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r5, r0, #0x10\n"
    "    mov r1, sp\n"
    ".Ljp_0809A1B6:\n"
    "    ldrh r0, [r1]\n"
    "    cmp r0, r3\n"
    "    bne .Ljp_0809A1DC\n"
    "    lsls r0, r2, #0x10\n"
    "    lsrs r6, r0, #0x10\n"
    "    cmp r5, #0\n"
    "    beq .Ljp_0809A1E4\n"
    "    movs r2, #(" STRINGIFY(COOKING_INGREDIENT_OR_NEXT) " >> 8)\n"
    "    lsls r2, r2, #8\n"
    ".Ljp_0809A1C8:\n"
    "    adds r4, #2\n"
    "    ldrh r1, [r4]\n"
    "    adds r0, r2, #0\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0809A1C8\n"
    "    b .Ljp_0809A1E4\n"
    "    .align 2, 0\n"
    ".LCookingIngredientItemMask: .word " STRINGIFY(COOKING_INGREDIENT_ITEM_MASK) "\n"
    ".Ljp_0809A1DC:\n"
    "    adds r1, #2\n"
    "    adds r2, #1\n"
    "    cmp r2, #7\n"
    "    ble .Ljp_0809A1B6\n"
    ".Ljp_0809A1E4:\n"
    "    lsls r0, r6, #0x10\n"
    "    asrs r0, r0, #0x10\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    cmp r0, r1\n"
    "    bne .Ljp_0809A200\n"
    "    ldrh r1, [r4]\n"
    "    mov r0, sb\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0809A20A\n"
    "    movs r2, #1\n"
    "    mov ip, r2\n"
    "    b .Ljp_0809A214\n"
    ".Ljp_0809A200:\n"
    "    lsls r0, r0, #1\n"
    "    mov r3, sp\n"
    "    adds r1, r3, r0\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    ".Ljp_0809A20A:\n"
    "    adds r4, #2\n"
    "    ldrh r0, [r4]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A214\n"
    "    b .Ljp_0809A0D0\n"
    ".Ljp_0809A214:\n"
    "    movs r2, #0\n"
    "    mov r1, sp\n"
    "    movs r3, #7\n"
    ".Ljp_0809A21A:\n"
    "    ldrh r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A22A\n"
    "    lsls r0, r2, #0x10\n"
    "    movs r4, #0x80\n"
    "    lsls r4, r4, #9\n"
    "    adds r0, r0, r4\n"
    "    lsrs r2, r0, #0x10\n"
    ".Ljp_0809A22A:\n"
    "    adds r1, #2\n"
    "    subs r3, #1\n"
    "    cmp r3, #0\n"
    "    bge .Ljp_0809A21A\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0809A280\n"
    "    mov r1, r8\n"
    "    ldr r0, [r1, #0xc]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A280\n"
    "    adds r2, r0, #0\n"
    "    ldrh r0, [r2]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A280\n"
    "    mov r3, sl\n"
    "    movs r7, #0\n"
    ".Ljp_0809A24A:\n"
    "    movs r4, #0\n"
    "    adds r6, r2, #4\n"
    "    ldrh r5, [r2]\n"
    "    mov r1, sp\n"
    ".Ljp_0809A252:\n"
    "    ldrh r0, [r1]\n"
    "    cmp r0, r5\n"
    "    bne .Ljp_0809A270\n"
    "    strh r7, [r1]\n"
    "    movs r0, #2\n"
    "    ldrsb r0, [r2, r0]\n"
    "    ldrh r1, [r3, #2]\n"
    "    adds r1, r1, r0\n"
    "    strh r1, [r3, #2]\n"
    "    movs r0, #3\n"
    "    ldrsb r0, [r2, r0]\n"
    "    ldrh r2, [r3, #4]\n"
    "    adds r0, r0, r2\n"
    "    strh r0, [r3, #4]\n"
    "    b .Ljp_0809A278\n"
    ".Ljp_0809A270:\n"
    "    adds r1, #2\n"
    "    adds r4, #1\n"
    "    cmp r4, #7\n"
    "    ble .Ljp_0809A252\n"
    ".Ljp_0809A278:\n"
    "    adds r2, r6, #0\n"
    "    ldrh r0, [r2]\n"
    "    cmp r0, #0\n"
    "    bne .Ljp_0809A24A\n"
    ".Ljp_0809A280:\n"
    "    movs r2, #0\n"
    "    mov r1, sp\n"
    "    movs r3, #7\n"
    ".Ljp_0809A286:\n"
    "    ldrh r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A296\n"
    "    lsls r0, r2, #0x10\n"
    "    movs r4, #0x80\n"
    "    lsls r4, r4, #9\n"
    "    adds r0, r0, r4\n"
    "    lsrs r2, r0, #0x10\n"
    ".Ljp_0809A296:\n"
    "    adds r1, #2\n"
    "    subs r3, #1\n"
    "    cmp r3, #0\n"
    "    bge .Ljp_0809A286\n"
    "    cmp r2, #0\n"
    "    beq .Ljp_0809A2A6\n"
    "    movs r0, #1\n"
    "    mov ip, r0\n"
    ".Ljp_0809A2A6:\n"
    "    mov r1, ip\n"
    "    cmp r1, #0\n"
    "    bne .Ljp_0809A2B6\n"
    "    mov r2, r8\n"
    "    ldrh r0, [r2]\n"
    "    mov r3, sl\n"
    "    strh r0, [r3]\n"
    "    b .Ljp_0809A2C4\n"
    ".Ljp_0809A2B6:\n"
    "    movs r4, #0x14\n"
    "    add r8, r4\n"
    "    mov r1, r8\n"
    "    ldrh r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .Ljp_0809A2C4\n"
    "    b .Ljp_08099FF8\n"
    ".Ljp_0809A2C4:\n"
    "    ldr r1, [sp, #0x24]\n"
    "    mov r0, sl\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r0, [sp, #0x24]\n"
    "    add sp, #0x30\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
    "\n"
);
