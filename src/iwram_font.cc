#include "font.hh"

// The bottom tile pair begins after both of the top tiles.
static inline u8 * NextGlyphTileRow(u8 * row, u32 line)
{
    asm ("cmp %1, #8\n"
         "add r3, %0, #32\n"
         "moveq %0, r3"
         : "+r"(row)
         : "r"(line)
         : "r3", "cc");
    return row;
}

extern "C" SECTION(".text.iwram") void DrawGlyph2Tile(FontDoubleWidthGlyph const * glyph, FontGlyphTiles * destination)
{
    u8 const * source = reinterpret_cast<u8 const *>(glyph);
    u8 * row = reinterpret_cast<u8 *>(destination);
    register u32 previous_right asm("r9") = 0;
    u32 previous_left = previous_right;
    register u32 line asm("r5") = previous_right;
    asm ("" : "+r"(line));
    u32 blank = line;

    do {
        *reinterpret_cast<u32 *>(row + sizeof((*destination)[0])) = blank;
        ++line;
        *reinterpret_cast<u32 *>(row) = blank;
        row += 4;
    } while (line <= 1);

    // Load each aligned word once, then shift out completed rows.
    u32 packet;
    u32 last_right_shift;
    u32 last_left_edge;
    do {
        register u32 pixel asm("r1") = 1;
        u32 bit = 0x80;
        u32 left = 0;
        register u32 right asm("r0") = left;
        if ((reinterpret_cast<uptr>(source) & 3) == 0)
            packet = *reinterpret_cast<u32 const *>(source);
        else
            packet >>= 16;
        source += 2;

        register u32 previous_left_edge asm("r7") = previous_left >> 28;
        previous_right <<= 4;
        u32 previous_left_shadow = previous_left << 4;

        register u32 composed_ink asm("r3");
        do {
            if ((packet & bit) != 0)
                left |= pixel;
            asm ("ands r2, %3, %4, lsl #8\n"
                 "orr %1, %0, %2\n"
                 "movne %0, %1"
                 : "+&r"(right), "=&r"(composed_ink)
                 : "r"(pixel), "r"(packet), "r"(bit)
                 : "r2", "cc");
            pixel <<= 4;
            bit >>= 1;
        } while (bit != 0);

        // Carry the overflow pixel from the left tile into the right tile.
        u32 spill = left >> 28;
        asm ("" : "+r"(spill));
        right = spill | (right << 4);
        left <<= 4;
        register u32 shifted_right asm("r8") = right << 4;
        asm ("" : "+r"(shifted_right));
        register u32 offset_right asm("r2") = shifted_right | previous_left_edge;

        previous_left_edge = left >> 28;
        register u32 offset_left asm("r3") = previous_left_edge | previous_right;
        register u32 right_shadow asm("r3") = (offset_right | offset_left) & ~right;
        register u32 composite_right asm("r1") = right | (right_shadow << 1);
        previous_right = right;
        ++line;
        register u32 left_bits asm("r2") = previous_left_shadow;

        // Store both rows before moving to the bottom tile pair.
        asm ("cmp %2, #8\n"
             "orr r3, %1, %4, lsl #4\n"
             "bic r3, r3, %4\n"
             "str %3, [%0, #32]\n"
             "orr r3, %4, r3, lsl #1\n"
             "str r3, [%0], #4\n"
             "mov %1, %4\n"
             "add r3, %0, #32\n"
             "moveq %0, r3"
             : "+&r"(row), "+&r"(left_bits)
             : "r"(line), "r"(composite_right), "r"(left)
             : "r3", "cc", "memory");
        previous_left = left_bits;
        last_right_shift = shifted_right;
        last_left_edge = previous_left_edge;
    } while (line <= 13);

    u32 right_bottom = last_right_shift | last_left_edge;
    register u32 fill asm("r9") = 0;
    right_bottom <<= 1;
    register u32 bottom_shadow asm("r2") = previous_left << 5;
    *reinterpret_cast<u32 *>(row + sizeof((*destination)[0])) = right_bottom;
    ++line;
    *reinterpret_cast<u32 *>(row) = bottom_shadow;
    row += 4;
    row = NextGlyphTileRow(row, line);
    if (line <= 15) {
        register u32 zero asm("r2") = fill;
        do {
            *reinterpret_cast<u32 *>(row + sizeof((*destination)[0])) = zero;
            ++line;
            *reinterpret_cast<u32 *>(row) = zero;
            row += 4;
            row = NextGlyphTileRow(row, line);
        } while (line <= 15);
    }
}

extern "C" SECTION(".text.iwram") void DrawGlyph1Tile(FontSingleWidthGlyph const * glyph, FontGlyphTiles * destination)
{
    u8 const * source = reinterpret_cast<u8 const *>(glyph);
    u8 * row = reinterpret_cast<u8 *>(destination);
    u32 line = 0;
    u32 previous = line;
    asm ("" : "+r"(previous));
    u32 blank = line;

    do {
        *reinterpret_cast<u32 *>(row + sizeof((*destination)[0])) = blank;
        ++line;
        *reinterpret_cast<u32 *>(row) = blank;
        row += 4;
    } while (line <= 1);

    // Load each aligned word once, then shift out completed rows.
    u32 packet;
    u32 edge;
    u32 consumed;
    do {
        register u32 pixel asm("r14") = 1;
        register u32 bit asm("r6") = 0x80;
        register u32 foreground asm("r12") = 0;
        if ((reinterpret_cast<uptr>(source) & 3) == 0)
            packet = *reinterpret_cast<u32 const *>(source);
        else
            packet >>= 8;
        ++source;

        u32 previous_edge = previous >> 28;
        u32 previous_shadow = previous << 4;

        do {
            if ((packet & bit) != 0)
                foreground |= pixel;
            pixel <<= 4;
            bit >>= 1;
        } while (bit != 0);

        // Leave one clear column and carry its shadow into the right tile.
        foreground <<= 4;
        register u32 shadow asm("r3") = (previous_shadow | (foreground << 4)) & ~foreground;
        previous = foreground;
        edge = foreground >> 28;
        asm ("" : "+r"(foreground));
        register u32 right asm("r2") = (edge | previous_edge) << 1;
        u32 mixed = foreground | (shadow << 1);
        asm ("str %2, [%0, #32]\n"
             "add %1, %1, #1\n"
             "str %3, [%0], #4"
             : "+&r"(row), "+&r"(line)
             : "r"(right), "r"(mixed)
             : "memory");
        row = NextGlyphTileRow(row, line);
        consumed = bit;
    } while (line <= 13);

    register u32 right_bottom asm("r3") = edge << 1;
    register u32 bottom_shadow asm("r2") = previous << 5;
    register u32 fill asm("r8") = consumed;
    asm ("" : "+r"(fill));
    *reinterpret_cast<u32 *>(row + sizeof((*destination)[0])) = right_bottom;
    ++line;
    *reinterpret_cast<u32 *>(row) = bottom_shadow;
    row += 4;
    row = NextGlyphTileRow(row, line);
    if (line <= 15) {
        register u32 zero asm("r2") = fill;
        do {
            *reinterpret_cast<u32 *>(row + sizeof((*destination)[0])) = zero;
            ++line;
            *reinterpret_cast<u32 *>(row) = zero;
            row += 4;
            row = NextGlyphTileRow(row, line);
        } while (line <= 15);
    }
}
