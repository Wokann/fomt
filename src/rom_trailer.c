#include "prelude.h"

// The first words match numeric_limits<T>::digits for the target integer types.
// The original source and the meaning of the remaining zero bytes are unknown.
struct
{
    u32 words[12];
    u8 trailing_bytes[84];
} const gRomTrailerData = {
    .words = { 1, 8, 7, 8, 15, 16, 31, 32, 31, 32, 63, 64 },
    .trailing_bytes = { 0 },
};
