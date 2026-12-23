// src/f4staging/f4blk_1414d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1414d1050
namespace f4m_1414d1050 {
struct ListNode_1414d1050;

struct ListNodeVtbl_1414d1050 {
    void* (*unk00)(ListNode_1414d1050* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d1050* self, void* a, void* b);
};

struct ListNode_1414d1050 {
    ListNodeVtbl_1414d1050* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d1050(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d1050* node = (ListNode_1414d1050*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d1050*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d1050

// @f4 0x1414d1120
namespace f4m_1414d1120 {
class hknpWorld;

struct ConstraintHandle
{
    uint32_t value;
};

// A connected receiver; the low two bits of next mark it for removal.
class SignalSlot
{
public:
    virtual ~SignalSlot();
    virtual void MatchesTarget();
    virtual void Call(hknpWorld* world, ConstraintHandle handle);

    bool IsRemoved() const { return (static_cast<uint8_t>(next) & 3) != 0; }

    uintptr_t next;  // 08
};

// The low bit of slots marks a signal that is firing, the second one a slot list changed while firing.
class ConstraintSignal
{
public:
    void FUN_1414d1120(hknpWorld* world, ConstraintHandle handle);

    uintptr_t slots;  // 00
};

void ConstraintSignal::FUN_1414d1120(hknpWorld* world, ConstraintHandle handle)
{
    slots &= ~uintptr_t(2);
    slots |= 1;
    uintptr_t* link = &slots;
    SignalSlot* slot = reinterpret_cast<SignalSlot*>(slots & ~uintptr_t(3));
    while (slot) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(slot->next & ~uintptr_t(3));
        if (slot->IsRemoved()) {
            delete slot;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        } else {
            slot->Call(world, handle);
            if (slot->IsRemoved()) {
                delete slot;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            } else {
                link = &slot->next;
            }
        }
        slot = next;
    }
    slots &= ~uintptr_t(3);
}
}   // namespace f4m_1414d1120

// @f4 0x1414d1200
namespace f4m_1414d1200 {
// FUN_1414d1200: fires a Havok two-argument signal: while the slot list is marked in use, each subscribed slot is
// called with the two arguments, and a slot that is unsubscribed, before or by its call, is deleted and unlinked.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them. The
// first argument is a world (RTTI name); the second is a 32-bit id passed by value as a small struct (an id handle in
// the SDK's style; which id it is cannot be told from this code), which is what keeps it in its stack slot.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }
    __forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<uintptr_t>(getPtr()) | static_cast<uintptr_t>(p); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline virtual ~hkSlot() {}
    __forceinline uint32_t hasNoSubscription() const { return (uint32_t)m_next.getInt(); }
    __forceinline hkSlot* getNext() const { return m_next.getPtr(); }
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    // Fires the signal (the SDK's fire, with its inline _fire).
    void FUN_1414d1200(P0 p0, P1 p1) { _fire(p0, p1); }

    __forceinline void _fire(P0 p0, P1 p1)
    {
        // lock the list so that a slot unsubscribed during a call is not deleted at once
        m_slots.setInt(1);

        SlotList* prev = &m_slots;
        for (hkSlot* slot = getSlots(); slot;)
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                prev->setPtr(next);
            }
            else
            {
                ((Slot*)slot)->call(p0, p1);

                // the slot may have been unsubscribed during the call
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    prev->setPtr(next);
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        }

        // unlock the list
        m_slots.setInt(0);
    }
};

// A 32-bit id passed by value (own stand-in).
struct ObjectId
{
    unsigned int m_value;
};

class hknpWorld;   // src: RTTI

template void hkSignal2<hknpWorld*, ObjectId>::FUN_1414d1200(hknpWorld* p0, ObjectId p1);
}   // namespace f4m_1414d1200

// @f4 0x1414d12e0
namespace f4m_1414d12e0 {
class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d12e0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace f4m_1414d12e0

// @f4 0x1414d13c0
namespace f4m_1414d13c0 {
class Observer;
struct TaggedLink
{
    uintptr_t value;

    Observer* Get() const { return reinterpret_cast<Observer*>(value & ~uintptr_t(3)); }
    bool IsMarked() const { return (*reinterpret_cast<const unsigned char*>(&value) & 3) != 0; }

    void Replace(Observer* observer)
    {
        value = (value & 3) | reinterpret_cast<uintptr_t>(observer);
    }
};

struct EventSender;
struct EventData;
struct EventReason { uint32_t code; };

class Observer
{
public:
    virtual ~Observer();
    virtual void Reset();
    virtual void Notify(EventSender* sender, EventData* event, EventReason reason);
    TaggedLink next;
};

struct ObserverList
{
    TaggedLink head;

    void FUN_1414d13c0(EventSender* sender, EventData* event, EventReason reason);
};

void ObserverList::FUN_1414d13c0(EventSender* sender, EventData* event, EventReason reason)
{
    head.value &= ~uintptr_t(2);
    head.value |= 1;

    TaggedLink* link = &head;
    Observer* observer = head.Get();
    while (observer)
    {
        Observer* next = observer->next.Get();
        if (observer->next.IsMarked())
        {
            delete observer;
            link->Replace(next);
        }
        else
        {
            const EventReason& eventReason = reason;
            observer->Notify(sender, event, eventReason);
            if (observer->next.IsMarked())
            {
                delete observer;
                link->Replace(next);
            }
            else
            {
                link = &observer->next;
            }
        }
        observer = next;
    }
    head.value &= ~uintptr_t(3);
}
}   // namespace f4m_1414d13c0

// @f4 0x1414d14a0
namespace f4m_1414d14a0 {
// FUN_1414d14a0: fires a Havok three-argument signal: while the slot list is marked in use, each subscribed slot is
// called with the three arguments, and a slot that is unsubscribed, before or by its call, is deleted and unlinked.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them. The
// signal is taken as the three-argument one the RTTI names (a world, a constraint description and a constraint id
// handle, hkHandle.h); the id's by-value handle is what keeps the third argument in memory.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }
    __forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<uintptr_t>(getPtr()) | static_cast<uintptr_t>(p); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline virtual ~hkSlot() {}
    __forceinline uint32_t hasNoSubscription() const { return (uint32_t)m_next.getInt(); }
    __forceinline hkSlot* getNext() const { return m_next.getPtr(); }
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the three-argument signal)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    // Fires the signal (the SDK's fire, with its inline _fire).
    void FUN_1414d14a0(P0 p0, P1 p1, P2 p2) { _fire(p0, p1, p2); }

    __forceinline void _fire(P0 p0, P1 p1, P2 p2)
    {
        // lock the list so that a slot unsubscribed during a call is not deleted at once
        m_slots.setInt(1);

        SlotList* prev = &m_slots;
        for (hkSlot* slot = getSlots(); slot;)
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                prev->setPtr(next);
            }
            else
            {
                ((Slot*)slot)->call(p0, p1, p2);

                // the slot may have been unsubscribed during the call
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    prev->setPtr(next);
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        }

        // unlock the list
        m_slots.setInt(0);
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

template void hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId>::FUN_1414d14a0(hknpWorld* p0, const hknpConstraintCinfo* p1, hknpConstraintId p2);
}   // namespace f4m_1414d14a0

// @f4 0x1414d1580
namespace f4m_1414d1580 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d1580(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d1580(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d1580
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d1580(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire_1414d1580(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d1580

// @f4 0x1414d1650
namespace f4m_1414d1650 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d1650(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d1650(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d1650
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d1650(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire_1414d1650(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d1650

// @f4 0x1414d17d0
namespace f4m_1414d17d0 {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char DAT_1414c2590;
extern char FUN_1414c2f30;
extern char FUN_1414c2f50;
extern char FUN_1414c2f90;
extern char FUN_1414c2fb0;
extern char FUN_1414c2f70;
extern char FUN_1414c2fd0;
extern char FUN_1414c2ff0;
extern char FUN_1414c3010;
extern char DAT_1414c25a0;
extern char FUN_1414c25d0;
extern char FUN_1414c5f60;
extern char FUN_1414c6260;
extern char FUN_1414c6560;
extern char FUN_1414c60e0;
extern char FUN_1414c63e0;
extern char FUN_1414c6860;
extern char FUN_1414c3030;
extern char FUN_1414c66e0;
extern char FUN_1414c3270;
extern char FUN_1414c5de0;
extern char FUN_1414c35b0;
extern char FUN_1414c9010;
extern char FUN_1414c8af0;
extern char FUN_1414c7ec0;
extern char FUN_1414c78c0;
extern char FUN_1414ca0b0;
extern char FUN_1414c9ad0;
extern char FUN_1414c8d80;
extern char FUN_1414c7b90;
extern char FUN_1414c9d90;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void FUN_1414d17d0(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &DAT_1414c2590);
        }
        table->entry[row][0] = &DAT_1414c25a0;
        table->entry[0][row] = &DAT_1414c25a0;
    }
    RegisterEntry(mask, table, 1, 1, &FUN_1414c25d0);
    RegisterEntry(mask, table, 1, 2, &FUN_1414c2f30);
    RegisterEntry(mask, table, 2, 1, &FUN_1414c5f60);
    RegisterEntry(mask, table, 1, 3, &FUN_1414c2f50);
    RegisterEntry(mask, table, 3, 1, &FUN_1414c6260);
    RegisterEntry(mask, table, 1, 4, &FUN_1414c2f90);
    RegisterEntry(mask, table, 4, 1, &FUN_1414c6560);
    RegisterEntry(mask, table, 1, 5, &FUN_1414c2fb0);
    RegisterEntry(mask, table, 5, 1, &FUN_1414c60e0);
    RegisterEntry(mask, table, 1, 6, &FUN_1414c2f70);
    RegisterEntry(mask, table, 6, 1, &FUN_1414c63e0);
    RegisterEntry(mask, table, 2, 2, &FUN_1414c2fd0);
    RegisterEntry(mask, table, 6, 2, &FUN_1414c2ff0);
    RegisterEntry(mask, table, 2, 6, &FUN_1414c6860);
    RegisterEntry(mask, table, 6, 6, &FUN_1414c3010);
    RegisterEntry(mask, table, 3, 3, &FUN_1414c3030);
    RegisterEntry(mask, table, 3, 2, &FUN_1414c3030);
    RegisterEntry(mask, table, 2, 3, &FUN_1414c66e0);
    RegisterEntry(mask, table, 3, 6, &FUN_1414c3030);
    RegisterEntry(mask, table, 6, 3, &FUN_1414c66e0);
    RegisterEntry(mask, table, 4, 2, &FUN_1414c3270);
    RegisterEntry(mask, table, 2, 4, &FUN_1414c5de0);
    RegisterEntry(mask, table, 4, 3, &FUN_1414c3270);
    RegisterEntry(mask, table, 3, 4, &FUN_1414c5de0);
    RegisterEntry(mask, table, 4, 6, &FUN_1414c3270);
    RegisterEntry(mask, table, 6, 4, &FUN_1414c5de0);
    RegisterEntry(mask, table, 4, 4, &FUN_1414c35b0);
    RegisterEntry(mask, table, 4, 5, &FUN_1414c35b0);
    RegisterEntry(mask, table, 5, 2, &FUN_1414c3270);
    RegisterEntry(mask, table, 2, 5, &FUN_1414c5de0);
    RegisterEntry(mask, table, 5, 3, &FUN_1414c3270);
    RegisterEntry(mask, table, 3, 5, &FUN_1414c5de0);
    RegisterEntry(mask, table, 5, 4, &FUN_1414c35b0);
    RegisterEntry(mask, table, 5, 5, &FUN_1414c35b0);
    RegisterEntry(mask, table, 5, 6, &FUN_1414c3270);
    RegisterEntry(mask, table, 6, 5, &FUN_1414c5de0);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &FUN_1414c9010);
        RegisterEntry(mask, table, index, 8, &FUN_1414c8af0);
        RegisterEntry(mask, table, 7, index, &FUN_1414c7ec0);
        RegisterEntry(mask, table, index, 7, &FUN_1414c78c0);
        RegisterEntry(mask, table, 9, index, &FUN_1414ca0b0);
        RegisterEntry(mask, table, index, 9, &FUN_1414c9ad0);
    }
    RegisterEntry(mask, table, 8, 8, &FUN_1414c8d80);
    RegisterEntry(mask, table, 7, 7, &FUN_1414c7b90);
    RegisterEntry(mask, table, 9, 9, &FUN_1414c9d90);
}
}   // namespace f4m_1414d17d0

// @f4 0x1414d1ba0
namespace f4m_1414d1ba0 {
extern "C" {
void FUN_1414c25b0();
void FUN_1414c25c0();
void FUN_1414c3620();
void FUN_1414c71c0();
void FUN_1414c5b20();
void FUN_1414c6b30();
void FUN_1414c5a30();
void FUN_1414c6f90();
void FUN_1414c5ad0();
void FUN_1414c73f0();
void FUN_1414c5b70();
void FUN_1414c6d60();
void FUN_1414c5a80();
void FUN_1414c9810();
void FUN_1414c9290();
void FUN_1414c87e0();
void FUN_1414c8190();
void FUN_1414ca9b0();
void FUN_1414ca370();
void FUN_1414c9540();
void FUN_1414c8480();
void FUN_1414ca660();
}

typedef void (*DispatchFn_1414d1ba0)();

struct DispatchTable_1414d1ba0 {
    DispatchFn_1414d1ba0 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_1414d1ba0 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_1414d1ba0 fnAB, DispatchFn_1414d1ba0 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& table, int col, DispatchFn_1414d1ba0 fnPair1, DispatchFn_1414d1ba0 fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, FUN_1414c25b0);
        }
        table.set(-1, i, 0, FUN_1414c25c0);
        table.set(-1, 0, i, FUN_1414c25c0);
    }
    table.set(shapeMask, 1, 1, FUN_1414c3620);

    SetCastBlock_1414d1ba0(shapeMask, table, 6, FUN_1414c71c0, FUN_1414c5b20);
    SetCastBlock_1414d1ba0(shapeMask, table, 2, FUN_1414c6b30, FUN_1414c5a30);
    SetCastBlock_1414d1ba0(shapeMask, table, 3, FUN_1414c6f90, FUN_1414c5ad0);
    SetCastBlock_1414d1ba0(shapeMask, table, 4, FUN_1414c73f0, FUN_1414c5b70);
    SetCastBlock_1414d1ba0(shapeMask, table, 5, FUN_1414c6d60, FUN_1414c5a80);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, FUN_1414c9810, FUN_1414c9290);
        table.setSymmetric(shapeMask, 7, i, FUN_1414c87e0, FUN_1414c8190);
        table.setSymmetric(shapeMask, 9, i, FUN_1414ca9b0, FUN_1414ca370);
    }
    table.set(shapeMask, 8, 8, FUN_1414c9540);
    table.set(shapeMask, 7, 7, FUN_1414c8480);
    table.set(shapeMask, 9, 9, FUN_1414ca660);
}
}   // namespace f4m_1414d1ba0

// @f4 0x1414d1ec0
namespace f4m_1414d1ec0 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void FUN_1414c9010(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c8af0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c7ec0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c78c0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414ca0b0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c9ad0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c8d80(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c7b90(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c9d90(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ec0
void FUN_1414d1ec0(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, FUN_1414c9010);
        SetPairFunction(dispatchTable, shapeMask, i, 8, FUN_1414c8af0);
        SetPairFunction(dispatchTable, shapeMask, 7, i, FUN_1414c7ec0);
        SetPairFunction(dispatchTable, shapeMask, i, 7, FUN_1414c78c0);
        SetPairFunction(dispatchTable, shapeMask, 9, i, FUN_1414ca0b0);
        SetPairFunction(dispatchTable, shapeMask, i, 9, FUN_1414c9ad0);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, FUN_1414c8d80);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, FUN_1414c7b90);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, FUN_1414c9d90);
}
}
}   // namespace f4m_1414d1ec0

// @f4 0x1414d1ff0
namespace f4m_1414d1ff0 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void FUN_1414c9810(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c9290(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c87e0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c8190(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414ca9b0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414ca370(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c9540(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414c8480(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1414ca660(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ff0
void FUN_1414d1ff0(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, FUN_1414c9810);
        SetPairFunction(dispatchTable, shapeMask, i, 8, FUN_1414c9290);
        SetPairFunction(dispatchTable, shapeMask, 7, i, FUN_1414c87e0);
        SetPairFunction(dispatchTable, shapeMask, i, 7, FUN_1414c8190);
        SetPairFunction(dispatchTable, shapeMask, 9, i, FUN_1414ca9b0);
        SetPairFunction(dispatchTable, shapeMask, i, 9, FUN_1414ca370);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, FUN_1414c9540);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, FUN_1414c8480);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, FUN_1414ca660);
}
}
}   // namespace f4m_1414d1ff0
