#ifndef SCROLL_MENU_ROWS_HH
#define SCROLL_MENU_ROWS_HH

#include "scroll_menu.hh"
#include "allocation_failure.hh"
#include <algorithm>
#include <memory>

inline void * ScrollMenuSpriteRows::AllocateBytes(u32 bytes)
{
    void * memory = malloc(bytes);
    if (memory == nullptr)
        memory = RetryMemoryAllocation(bytes);
    return memory;
}

inline ScrollMenuSpriteRow * ScrollMenuSpriteRows::Allocate(u32 count)
{
    return count != 0
        ? static_cast<ScrollMenuSpriteRow *>(AllocateBytes(count * sizeof(ScrollMenuSpriteRow)))
        : nullptr;
}

inline ScrollMenuSpriteRow * ScrollMenuSpriteRows::CopyRows(ScrollMenuSpriteRow const * first,
    ScrollMenuSpriteRow const * last, ScrollMenuSpriteRow * destination)
{
    ScrollMenuSpriteRow * current = destination;
    for (; first != last; ++first, ++current)
        std::construct(current, *first);
    return current;
}

inline ScrollMenuSpriteRow * ScrollMenuSpriteRows::FillRows(ScrollMenuSpriteRow * first,
    u32 count, ScrollMenuSpriteRow const & value)
{
    ScrollMenuSpriteRow * current = first;
    for (; count != 0; --count, ++current)
        std::construct(current, value);
    return current;
}

inline void ScrollMenuSpriteRows::Grow(ScrollMenuSpriteRow * old_end, u32 count,
    ScrollMenuSpriteRow const & value)
{
    u32 old_size = old_end - first;
    u32 new_size = old_size + std::max(old_size, count);
    ScrollMenuSpriteRow * replacement = Allocate(new_size);
    ScrollMenuSpriteRow * current = replacement;
    current = CopyRows(first, old_end, current);
    if (count == 1) {
        std::construct(current, value);
        ++current;
    } else {
        current = FillRows(current, count, value);
    }
    std::destroy(first, last);
    if (first != nullptr)
        free(first);
    ScrollMenuSpriteRow * new_capacity_end = reinterpret_cast<ScrollMenuSpriteRow *>(
        new_size * sizeof(ScrollMenuSpriteRow) + reinterpret_cast<uptr>(replacement));
    first = replacement;
    last = current;
    allocation.end = new_capacity_end;
}

inline void ScrollMenuSpriteRows::PushBack(ScrollMenuSpriteRow const & value)
{
    if (last != allocation.end) {
        std::construct(last, value);
        ++last;
    } else {
        Grow(last, 1, value);
    }
}

#endif // SCROLL_MENU_ROWS_HH
