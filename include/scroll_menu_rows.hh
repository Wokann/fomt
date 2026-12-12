#ifndef SCROLL_MENU_ROWS_HH
#define SCROLL_MENU_ROWS_HH

#include "scroll_menu.hh"
#include "allocation_failure.hh"
#include <algorithm>
#include <memory>

template <class Row>
inline void * ScrollMenuRows<Row>::AllocateBytes(u32 bytes)
{
    void * memory = malloc(bytes);
    if (memory == nullptr)
        memory = RetryMemoryAllocation(bytes);
    return memory;
}

template <class Row>
inline Row * ScrollMenuRows<Row>::Allocate(u32 count)
{
    return count != 0 ? static_cast<Row *>(AllocateBytes(count * sizeof(Row))) : nullptr;
}

template <class Row>
inline Row * ScrollMenuRows<Row>::CopyRows(Row const * first,
    Row const * last, Row * destination)
{
    Row * current = destination;
    for (; first != last; ++first, ++current)
        std::construct(current, *first);
    return current;
}

template <class Row>
inline Row * ScrollMenuRows<Row>::FillRows(Row * first,
    u32 count, Row const & value)
{
    Row * current = first;
    for (; count != 0; --count, ++current)
        std::construct(current, value);
    return current;
}

template <class Row>
inline void ScrollMenuRows<Row>::Grow(Row * old_end, u32 count,
    Row const & value)
{
    u32 old_size = old_end - first;
    u32 new_size = old_size + std::max(old_size, count);
    Row * replacement = Allocate(new_size);
    Row * current = replacement;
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
    Row * new_capacity_end = replacement + new_size;
    first = replacement;
    last = current;
    allocation.end = new_capacity_end;
}

template <class Row>
inline void ScrollMenuRows<Row>::PushBack(Row const & value)
{
    if (last != allocation.end) {
        std::construct(last, value);
        ++last;
    } else {
        Grow(last, 1, value);
    }
}

#endif // SCROLL_MENU_ROWS_HH
