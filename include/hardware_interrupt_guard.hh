#ifndef HARDWARE_INTERRUPT_GUARD_HH
#define HARDWARE_INTERRUPT_GUARD_HH

#include "hardware_linked_list.hh"
#include "interrupt.h"

#ifdef __cplusplus
// Restore only the interrupt bits that were enabled on entry. SRAM writes
// and hardware command updates use the same scoped protection.
class InterruptGuard {
public:
    explicit InterruptGuard(u16 mask) : enabled(mask & DisableInterrupts(mask)) {}
    ~InterruptGuard()
    {
        if (enabled)
            EnableInterrupts(enabled);
    }

private:
    u16 enabled;
};

#pragma interface "hardware_interrupt_guard.hh"
struct HardwareInterruptList : HardwareLinkedList {
    virtual ~HardwareInterruptList() asm("DestroyHardwareInterruptList");
    virtual void Append(HardwareLinkBase * link) asm("AppendHardwareInterruptLink");
    virtual void Remove(HardwareLinkBase * link) asm("RemoveHardwareInterruptLink");
    virtual void Clear() asm("ClearHardwareInterruptList");
    virtual void Splice(HardwareLinkedList * source) asm("SpliceHardwareInterruptLists");
    virtual void Swap(HardwareLinkedList * other) asm("SwapHardwareInterruptLists");
};
#else
struct HardwareInterruptList {
    struct HardwareLinkedList list;
};
#endif

EXTERN_C

void ClearHardwareInterruptList(struct HardwareInterruptList * list);
void DestroyHardwareInterruptList(struct HardwareInterruptList * list, u32 flags);
void AppendHardwareInterruptLink(struct HardwareInterruptList * list, struct HardwareLinkBase * link);
void RemoveHardwareInterruptLink(struct HardwareInterruptList * list, struct HardwareLinkBase * link);
void SpliceHardwareInterruptLists(struct HardwareInterruptList * list, struct HardwareLinkedList * source);
void SwapHardwareInterruptLists(struct HardwareInterruptList * list, struct HardwareLinkedList * other);

EXTERN_C_END

#endif // HARDWARE_INTERRUPT_GUARD_HH
