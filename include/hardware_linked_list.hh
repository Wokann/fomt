#ifndef HARDWARE_LINKED_LIST_HH
#define HARDWARE_LINKED_LIST_HH

#include "prelude.h"

#ifndef __cplusplus
struct HardwareLinkedList;
struct HardwareLinkBase;

// C ABI view of the compiler-owned HardwareLinkedList virtual methods.
// C++ callers use the corresponding declarations on the classes below.
struct HardwareLinkedListVTable {
    void const * metadata[2];
    u8 (*run)(struct HardwareLinkedList *);
    void (*destroy)(struct HardwareLinkedList *, u32);
    void (*append)(struct HardwareLinkedList *, struct HardwareLinkBase *);
    void (*remove)(struct HardwareLinkedList *, struct HardwareLinkBase *);
    void (*clear)(struct HardwareLinkedList *);
    void (*splice)(struct HardwareLinkedList *, struct HardwareLinkedList *);
    void (*swap)(struct HardwareLinkedList *, struct HardwareLinkedList *);
};

#endif

#ifdef __cplusplus
// The class owner emits the tables and the implicit HardwareLink destructor.
#pragma interface "hardware_linked_list_lifetimes.hh"
#endif

struct HardwareLinkBase {
    struct HardwareLinkBase ** previous_slot;
    struct HardwareLinkBase * next;
#ifdef __cplusplus
    HardwareLinkBase() asm("InitializeHardwareLinkBase");
    u32 IsLinked() const asm("IsHardwareLinkAttached");
    // The native list consumes the boolean result from the low byte.
    virtual bool Run() = 0;
    virtual ~HardwareLinkBase() asm("DestroyHardwareLinkBase");
#else
    void ** vtable;
#endif
};

struct HardwareLink
#ifdef __cplusplus
    : HardwareLinkBase
#endif
{
#ifndef __cplusplus
    struct HardwareLinkBase ** previous_slot;
    struct HardwareLinkBase * next;
    void ** vtable;
#else
    virtual bool Run() asm("RunHardwareSentinelLink");
#endif
};

struct HardwareLinkedList
#ifdef __cplusplus
    : HardwareLinkBase
#endif
{
#ifndef __cplusplus
    struct HardwareLinkBase ** previous_slot;
    struct HardwareLinkBase * next;
    struct HardwareLinkedListVTable const * vtable;
#endif
    struct HardwareLinkBase * first;
    struct HardwareLink sentinel;
#ifdef __cplusplus
    HardwareLinkedList() asm("InitializeHardwareLinkedList");
    virtual bool Run() asm("RunHardwareLinkedList");
    virtual ~HardwareLinkedList() asm("DestroyHardwareLinkedList");
    virtual void Append(HardwareLinkBase * link) asm("AppendHardwareLink");
    virtual void Remove(HardwareLinkBase * link) asm("RemoveHardwareLink");
    virtual void Clear() asm("ClearHardwareLinkedList");
    virtual void Splice(HardwareLinkedList * source) asm("SpliceHardwareLinkedLists");
    virtual void Swap(HardwareLinkedList * other) asm("SwapHardwareLinkedLists");
#endif
};

EXTERN_C

typedef void (*HardwareLinkVirtualFunction)(void);

// Direct native entry points for the remaining C and assembly callers.
void DestroyHardwareLinkBase(struct HardwareLinkBase * link, u32 flags);
void DestroyHardwareLinkedList(struct HardwareLinkedList * list, u32 flags);
#ifndef __cplusplus
u8 RunHardwareSentinelLink(struct HardwareLink * link);
u8 RunHardwareLinkedList(struct HardwareLinkedList * list);
#endif
void AppendHardwareLink(struct HardwareLinkedList * list, struct HardwareLinkBase * link);
void RemoveHardwareLink(struct HardwareLinkedList * list, struct HardwareLinkBase * link);
void ClearHardwareLinkedList(struct HardwareLinkedList * list);
void SpliceHardwareLinkedLists(struct HardwareLinkedList * destination, struct HardwareLinkedList * source);
void SwapHardwareLinkedLists(struct HardwareLinkedList * first, struct HardwareLinkedList * second);
u32 IsHardwareLinkedListEmpty(struct HardwareLinkedList * list);
u32 IsHardwareLinkAttached(struct HardwareLinkBase const * link);
void InitializeHardwareLinkBase(struct HardwareLinkBase * link);

EXTERN_C_END

#ifdef __cplusplus
#pragma interface "hardware_linked_list.hh"
// The retained constructors and query belong to the earlier list code.
inline HardwareLinkBase::HardwareLinkBase()
    : previous_slot(0), next(0)
{
}

inline u32 HardwareLinkBase::IsLinked() const
{
    u32 value = (u32)previous_slot;
    return ((0 - value) | value) >> 31;
}

static inline u32 HardwareLinkedListIsEmpty(HardwareLinkedList const & list)
{
    return list.first == static_cast<HardwareLinkBase const *>(&list.sentinel);
}

inline HardwareLinkedList::HardwareLinkedList()
    : HardwareLinkBase(), first(&sentinel), sentinel()
{
    sentinel.previous_slot = &first;
    sentinel.next = &sentinel;
}
#endif


#ifdef __cplusplus
#include "hardware_linked_list_lifetimes.hh"

// The build preprocesses headers into one stream. Restore ordinary linkage
// inference for subsequent classes instead of exporting their inline bodies.
#endif

#endif // HARDWARE_LINKED_LIST_HH
