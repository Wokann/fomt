#ifndef FONT_HH
#define FONT_HH

#include "prelude.h"

#ifdef __cplusplus
extern "C" {
#endif

// Packed 1bpp glyphs, with one byte or two consecutive bytes per row.
typedef u8 FontSingleWidthGlyph[12];
typedef u8 FontDoubleWidthGlyph[12][2];

// Four 4bpp tiles in upper-left, upper-right, lower-left, lower-right order.
typedef u32 FontGlyphTiles[4][8];

// These native glyph expanders run in ARM IWRAM. Thumb callers use the
// compiler's normal interworking long call to their real entry points.
void DrawGlyph2Tile(FontDoubleWidthGlyph const *glyph, FontGlyphTiles *destination) __attribute__((long_call));
void DrawGlyph1Tile(FontSingleWidthGlyph const *glyph, FontGlyphTiles *destination) __attribute__((long_call));

// Converts one Shift-JIS two-byte code to the index used by the font's
// double-width glyph map. Returns -1 for a code outside that map.
i32 GetShiftJisGlyphMapIndex(i32 character);
i32 DrawCharacterGlyph(FontGlyphTiles *destination, i32 character);

// Native runtime literal retained until its original emission is recovered.

// Fourteen uncompressed 4bpp UI numeral/symbol tiles. The native DMA users
// select their own character-RAM slot and runtime palette.
extern u32 const gUiNumberGlyphTiles[];

extern FontSingleWidthGlyph const gFontSingleWidthGlyphData[];
extern i16 const gFontSingleByteGlyphIndices[256];
extern FontDoubleWidthGlyph const gFontDoubleWidthGlyphData[];
extern i16 const gFontShiftJisGlyphIndices[7938];

#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
extern FontSingleWidthGlyph const gFontSpecialGlyphBlocks[14];
extern FontSingleWidthGlyph const gFontSpecialGlyphC3;
#elif defined(REGION_JP)
extern FontDoubleWidthGlyph const gFontSpecialGlyph81CD;
#endif

#ifdef __cplusplus
}
#endif

#endif // FONT_HH
