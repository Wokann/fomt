#include "obj_tile_collection.hh"

#include <placement_new.h>
#include <stdlib.h>

extern void __builtin_delete(void * pointer);

inline ObjTileCollectionEntry * ObjTileCollectionGroup::CopyEntries(
    ObjTileCollectionEntry const * first, ObjTileCollectionEntry const * last,
    ObjTileCollectionEntry * result)
{
    ObjTileCollectionEntry * current = result;
    for (; first != last; ++first, ++current)
        new (current) ObjTileCollectionEntry(*first);
    return current;
}

inline ObjTileCollectionEntry * ObjTileCollectionGroup::FillEntries(
    ObjTileCollectionEntry * first, u32 count, ObjTileCollectionEntry const & value)
{
    ObjTileCollectionEntry * current = first;
    for (; count != 0; --count, ++current)
        new (current) ObjTileCollectionEntry(value);
    return current;
}

static inline u32 const & GreaterCount(u32 const & lhs, u32 const & rhs)
{
    return lhs < rhs ? rhs : lhs;
}

static inline void DestroyEntries(ObjTileCollectionEntry * first, ObjTileCollectionEntry * last)
{
    ObjTileCollectionEntry * current = first;
    for (; current != last; ++current)
        current->~ObjTileCollectionEntry();
}

inline void ObjTileCollectionGroup::Grow(ObjTileCollectionEntry * old_end,
    u32 count, ObjTileCollectionEntry const & value)
{
    u32 old_bytes = reinterpret_cast<u32>(old_end) - reinterpret_cast<u32>(start);
    u32 old_size = static_cast<i32>(old_bytes) >> OBJ_TILE_COLLECTION_ENTRY_SHIFT;
    u32 growth = GreaterCount(old_size, count);
    u32 const & growth_count = growth;
    u32 new_size = old_size + growth_count;
    ObjTileCollectionEntry * replacement = Allocate(new_size);
    ObjTileCollectionEntry * current = replacement;
    current = CopyEntries(start, old_end, current);
    if (count == 1) {
        new (current) ObjTileCollectionEntry(value);
        ++current;
    } else {
        current = FillEntries(current, count, value);
    }
    DestroyEntries(start, end);
    if (start != nullptr)
        free(start);
    ObjTileCollectionEntry * new_capacity_end = replacement + new_size;
    start = replacement;
    end = current;
    allocation.end = new_capacity_end;
}

inline void ObjTileCollectionGroup::PushBack(ObjTileCollectionEntry const & value)
{
    if (end != allocation.end) {
        new (end) ObjTileCollectionEntry(value);
        ++end;
    } else {
        Grow(end, 1, value);
    }
}

inline void ObjTileCollectionGroup::Populate(u8 const & count, u32 group_index)
{
    u8 remaining = count;
    Reserve(remaining);
    --remaining;
    if (remaining != 0xFF) {
        do {
            ObjTileCollectionEntry const & entry = ObjTileCollectionEntry(group_index);
            PushBack(entry);
        } while (--remaining != 0xFF);
    }
    cursor = start;
}

inline ObjTileCollectionStorage::ObjTileCollectionStorage(u8 const * counts)
{
    for (u32 group_index = 0; group_index < OBJ_TILE_COLLECTION_GROUP_COUNT; ++group_index) {
        u8 const & count = counts[group_index];
        ptrdiff_t offset = static_cast<ptrdiff_t>(group_index)
            * static_cast<ptrdiff_t>(sizeof(ObjTileCollectionGroup));
        ObjTileCollectionGroup & group = *reinterpret_cast<ObjTileCollectionGroup *>(
            offset + reinterpret_cast<u32>(groups));
        group.Populate(count, group_index);
    }
}

ObjTileCollection::ObjTileCollection(u8 const * counts)
    : storage(new ObjTileCollectionStorage(counts))
{
}

ObjTileCollection::ObjTileCollection() : storage(0)
{
}

ObjTileCollection::~ObjTileCollection()
{
    if (storage != 0) {
        struct ObjTileCollectionStorage * saved = storage;
        struct ObjTileCollectionGroup * group = saved->groups + ARRAY_COUNT(saved->groups);
        while (saved->groups != group) {
            struct ObjTileCollectionEntry * entry;
            struct ObjTileCollectionEntry * end;
            --group;
            end = group->end;
            entry = group->start;
            if (entry != end) {
                do {
                    entry->~ObjTileCollectionEntry();
                    ++entry;
                } while (entry != end);
            }
            if (group->start != 0)
                free(group->start);
        }
        __builtin_delete(saved);
    }
}

ObjTileCollectionEntry ObjTileCollection::Get(u32 group_index) const
{
    ObjTileCollectionStorage * saved = storage;
    if (saved != 0) {
        ObjTileCollectionGroup * group = reinterpret_cast<ObjTileCollectionGroup *>(
            group_index * sizeof(ObjTileCollectionGroup) + reinterpret_cast<u32>(saved));
        struct ObjTileCollectionEntry * end = group->end;
        struct ObjTileCollectionEntry * current = group->cursor;
        if (current != end) {
            struct ObjTileCollectionEntry * first = current;
            do {
                struct ObjTileCollectionEntry * candidate = current;
                ++current;
                if (current == end)
                    current = group->start;
                if (GetObjTileHandleReferenceCount(candidate, candidate->handle) == 1) {
                    group->cursor = current;
                    current = candidate;
                    break;
                }
            } while (current != first);
        }
        return *current;
    }
    return ObjTileCollectionEntry(group_index);
}
