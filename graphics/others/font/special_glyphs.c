#include "font.hh"

#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
const u8 gFontSpecialGlyphBlocks[14][12] ALIGN(4) =
    INCBIN_U8("graphics/others/font/special_single_width.1bpp");
const u8 gFontSpecialGlyphC3[12] ALIGN(4) =
    INCBIN_U8("graphics/others/font/special_single_width_c3.1bpp");
#elif defined(REGION_JP)
const u8 gFontSpecialGlyph81CD[24] ALIGN(4) =
    INCBIN_U8("graphics/others/font/special_double_width_81cd.jp.1bpp");
#endif
