#ifndef SHOP_CATALOG_ROWS_HH
#define SHOP_CATALOG_ROWS_HH

#include "shop_common.hh"

// Empty the native range of trivial shop rows, preserving the old
// compiler's iterator and count lifetimes at inline call sites.
static inline void ClearNativeShopCatalogRows(ShopScreenCore & shop)
{
    u32 * count_address = &shop.rows.count;
    ShopScreenRow * first_row = shop.rows.Begin();
    ShopScreenRow * last_row = shop.rows.End();
    register ShopScreenRow * stop __asm__("r2") = last_row;
    register ShopScreenRow * cur __asm__("r1") = first_row;
    // Keep the row-count and range registers in the order used by agbcp.
    __asm__("" : "+r"(count_address));
    u32 size;
    do {
        size = *count_address;
    } while (0);
    __asm__ volatile ("" : : "r"(cur), "r"(stop));
    if (cur != stop) {
        do {
            ++cur;
        } while (cur != stop);
    }
    *count_address = size - (last_row - first_row);
}

#endif
