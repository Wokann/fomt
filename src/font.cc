#include "font.hh"

#include <string.h>

// These native glyph expanders run in ARM IWRAM. Thumb callers use the
// compiler's normal interworking long call to their real entry points.
extern "C" void DrawGlyph2Tile(FontDoubleWidthGlyph const *glyph,
    FontGlyphTiles *destination) __attribute__((long_call));
extern "C" void DrawGlyph1Tile(FontSingleWidthGlyph const *glyph,
    FontGlyphTiles *destination) __attribute__((long_call));

// Converts one Shift-JIS two-byte code to the index used by the font's
// double-width glyph map. Returns -1 for a code outside that map.
i32 GetShiftJisGlyphMapIndex(i32 character)
{
    u32 low_byte;
    u32 high_byte;
    u32 row;

    if ((u32)character > 0xFFFF)
        return -1;

    low_byte = character & 0xFF;
    high_byte = (character & 0xFF00) >> 8;
    if ((u32)(low_byte - 0x40) > 0xBC
        || high_byte <= 0x80
        || high_byte > 0xEA
        || (u32)(high_byte - 0xA0) <= 0x3F) {
        return -1;
    }

    if (high_byte <= 0x9F)
        high_byte -= 0x81;
    else
        high_byte -= 0xC1;

    low_byte -= 0x40;
    row = high_byte * 3;
    return (row << 6) - row + low_byte;
}

// Resolves an encoded character to its glyph and writes it to the renderer's
// 16-by-16-pixel scratch buffer. The return value is the display width in tiles.
i32 DrawCharacterGlyph(FontGlyphTiles *destination, i32 character)
{
    i32 glyph_width = 0;
    i32 glyph_index = -1;

#if defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)
    switch (character - 0xB1) {
    // Preserve the original physical case order; the switch table still maps
    // each encoded character to its corresponding glyph.
    case 3:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[0], destination);
        return 1;
    case 5:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[1], destination);
        return 1;
    case 6:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[2], destination);
        return 1;
    case 0:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[3], destination);
        return 1;
    case 1:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[4], destination);
        return 1;
    case 2:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[5], destination);
        return 1;
    case 10:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[6], destination);
        return 1;
    case 11:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[7], destination);
        return 1;
    case 12:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[8], destination);
        return 1;
    case 13:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[9], destination);
        return 1;
    case 14:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[10], destination);
        return 1;
    case 15:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[11], destination);
        return 1;
    case 16:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[12], destination);
        return 1;
    case 17:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[13], destination);
        return 1;
    case 18:
        DrawGlyph1Tile(&gFontSpecialGlyphC3, destination);
        return 1;
    }
#elif defined(REGION_JP)
    if (character == 0x81CD) {
        FontDoubleWidthGlyph const *glyph = &gFontSpecialGlyph81CD;
        FontGlyphTiles *output = destination;

        DrawGlyph2Tile(glyph, output);
        return 2;
    }
#endif

    if (character > 0) {
        if (character <= 0xFF) {
            glyph_index = gFontSingleByteGlyphIndices[character];
            glyph_width = 1;
        } else if (character <= 0xFFFF) {
            i32 shift_jis_index = GetShiftJisGlyphMapIndex(character);

            if (shift_jis_index >= 0) {
                glyph_index = gFontShiftJisGlyphIndices[shift_jis_index];
                glyph_width = 2;
            }
        }
    }

    if (destination != nullptr) {
        if (glyph_index >= 0) {
            if (glyph_width != 1) {
                FontDoubleWidthGlyph const *glyph = &gFontDoubleWidthGlyphData[glyph_index];

                DrawGlyph2Tile(glyph, destination);
            } else {
                FontSingleWidthGlyph const *glyph = &gFontSingleWidthGlyphData[glyph_index];

                DrawGlyph1Tile(glyph, destination);
            }
        } else {
            memset(destination, 0, sizeof(*destination));
        }
    }

    i32 result = 0;

    if (glyph_index >= 0)
        result = glyph_width;
    return result;
}
