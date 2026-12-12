#ifndef SCROLL_MENU_ROWS_HH
#define SCROLL_MENU_ROWS_HH

#include "scroll_menu.hh"
#include "hardware_dma_queue.hh"
#include <algorithm>
#include <memory>

static inline void * AllocateScrollBytes(u32 bytes)
{
    void * result = malloc(bytes);
    if (result == nullptr)
        result = RetryMemoryAllocation(bytes);
    return result;
}

template <class Row>
static inline Row * AllocateScrollRows(u32 count)
{
    return count != 0
        ? static_cast<Row *>(AllocateScrollBytes(count * sizeof(Row)))
        : nullptr;
}

template <class Row>
static inline Row * CopyScrollRows(Row const * first,
    Row const * last, Row * result)
{
    Row * current = result;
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
    Row * replacement = AllocateScrollRows<Row>(new_size);
    Row * current = replacement;
    current = CopyScrollRows(first, old_end, current);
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

// The report pages insert at the end of the DMA range. The general insertion
// path preserves the address lifetimes of their labels in agbcp.
static inline void GrowReportTransfers(HardwareDmaQueue * queue, DmaTransferDescriptor * position,
    u32 count, DmaTransferDescriptor const & value, bool at_end)
{
    u32 old_size = queue->Size();
    u32 new_size = old_size + std::max(old_size, count);
    DmaTransferDescriptor * replacement = AllocateScrollRows<DmaTransferDescriptor>(new_size);
    DmaTransferDescriptor * end = replacement;
    end = CopyScrollRows(queue->first, position, end);
    if (count == 1) {
        std::construct(end, value);
        ++end;
    } else {
        end = std::uninitialized_fill_n(end, count, value);
    }
    if (!at_end) {
        u32 remaining = std::distance(position, queue->last);
        end = CopyScrollRows(position, position + remaining, end);
    }
    std::destroy(queue->first, queue->last);
    if (queue->first != nullptr)
        free(queue->first);
    DmaTransferDescriptor * capacity_end = replacement + new_size;
    queue->first = replacement;
    queue->last = end;
    queue->allocation.end = capacity_end;
}

static inline void AppendReportTransfer(HardwareDmaQueue * queue,
    DmaTransferDescriptor const & value)
{
    if (queue->last != queue->allocation.end) {
        std::construct(queue->last, value);
        std::advance(queue->last, 1);
    } else {
        GrowReportTransfers(queue, queue->last, 1, value, true);
    }
}

static inline void QueueReportTransfer(HardwareDmaQueue * queue, void const * source,
    void * destination, u32 byte_count)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, destination, byte_count);
    AppendReportTransfer(queue, transfer);
}

// Report rows advance the capacity iterator separately from the used range.
// The shorter ScrollMenuRows::Grow changes the page constructor stack layout.
template <class Row>
static inline void GrowReportRows(ScrollMenuRows<Row> * queue, Row * position,
    u32 count, Row const & value)
{
    u32 old_size = position - queue->first;
    u32 new_size = old_size + std::max(old_size, count);
    Row * replacement = AllocateScrollRows<Row>(new_size);
    Row * end = replacement;
    end = CopyScrollRows(queue->first, position, end);
    if (count == 1) {
        std::construct(end, value);
        ++end;
    } else {
        end = std::uninitialized_fill_n(end, count, value);
    }
    // Retain the old range start for destruction. Reusing it at free() changes
    // how agbcp allocates the page labels across this loop.
    Row * const old = queue->first;
    std::destroy(old, queue->last);
    if (queue->first != nullptr)
        free(queue->first);
    Row * capacity_end = replacement;
    std::advance(capacity_end, new_size);
    queue->first = replacement;
    queue->last = end;
    queue->allocation.end = capacity_end;
}

template <class Row>
static inline void AppendReportRow(ScrollMenuRows<Row> * queue,
    Row const & value)
{
    if (queue->last != queue->allocation.end) {
        std::construct(queue->last, value);
        ++queue->last;
    } else {
        GrowReportRows(queue, queue->last, 1, value);
    }
}

#endif // SCROLL_MENU_ROWS_HH
