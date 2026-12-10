#include "font.hh"

#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
FontSingleWidthGlyph const gFontSpecialGlyphBlocks[14] ALIGN(4) =
    INCBIN_U32("graphics/others/font/special_single_width.1bpp");
FontSingleWidthGlyph const gFontSpecialGlyphC3 ALIGN(4) =
    INCBIN_U32("graphics/others/font/special_single_width_c3.1bpp");
#elif defined(REGION_JP)
FontDoubleWidthGlyph const gFontSpecialGlyph81CD ALIGN(4) =
    INCBIN_U32("graphics/others/font/special_double_width_81cd.jp.1bpp");
#endif
