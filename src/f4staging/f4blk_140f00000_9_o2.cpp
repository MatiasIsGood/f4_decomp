// src/f4staging/f4blk_140f00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140f093c0
namespace f4m_140f093c0 {
extern "C" float DAT_145ac8e84;

// src: reasoned — getter for a global float
float FUN_140f093c0()
{
    return DAT_145ac8e84;
}
}   // namespace f4m_140f093c0

// @f4 0x140f094e0
namespace f4m_140f094e0 {
uint64_t FUN_141084dc0(uint64_t);
uint64_t FUN_140e2cc70(uint64_t, uint8_t);
uint64_t FUN_140eb5740(uint64_t, uint32_t, uint32_t);
uint64_t FUN_140e43f70(uint64_t, uint32_t);
uint64_t FUN_140f095a0(uint64_t);

extern uint64_t DAT_1459d9dc8;
extern uint64_t DAT_1459d6fd0;
extern uint64_t DAT_145aa4388;

void FUN_140f094e0(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    if (!(arg2 == 0)) {
        const uint64_t value271 = DAT_1459d9dc8;
        FUN_141084dc0(value271);
        const uint64_t value461 = DAT_1459d6fd0;
        if (!(arg2 != value461)) {
            FUN_140f095a0(arg1);
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
        if (!(value631 == 0)) {
            FUN_140e43f70(value631, 0);
        }
        const uint64_t value821 = DAT_145aa4388;
        if (!(arg2 != value821)) {
            *reinterpret_cast<uint64_t*>(value821 + 0xcf8) = 0;
            const uint64_t value1051 = DAT_145aa4388;
            *reinterpret_cast<uint8_t*>(value1051 + 0xdff) = (*reinterpret_cast<const uint8_t*>(value1051 + 0xdff) & 0xfb);
            const uint64_t value1221 = DAT_145aa4388;
            FUN_140eb5740(value1221, 0, 0);
        }
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(arg3)) != 0)) {
            const uint64_t value1411 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
            if (!(value1411 == 0)) {
                FUN_140e2cc70(value1411, 1);
            }
        }
    }
}
}   // namespace f4m_140f094e0

// @f4 0x140f095a0
namespace f4m_140f095a0 {
// ---- the objects the handle lists point at ------------------------------------------------------------

class Actor;

// The reference-counting base of every object a handle points at: the table pointer at 0x00, the count at
// 0x08, and the count's low 10 bits keeping the handle references.  src: PDB 1.10.155
class NiRefObject {
public:
    virtual ~NiRefObject();      // 0x00
    virtual void DeleteThis();   // 0x08

    volatile long uiRefCount;    // 0x08
};

// src: PDB 1.10.155 (BSHandleRefObject, Constants)
class BSHandleRefObject : public NiRefObject {
public:
    enum Constants {
        REFCOUNT_BITS = 0xA,
        REFCOUNT_MASK = 0x3FF,
    };
};

// Actor's own virtual table: the slot this routine calls.  src: reasoned (call through [rax+0x800])
struct ActorVtbl {
    void* pfnReserved[0x100];                     // 0x000
    void (*StopCombat)(Actor* apActor);           // 0x800
};

// A word of named bits, as the engine keeps them.  src: PDB 1.10.155 (NiTFlags)
template <class Integral, class T>
class NiTFlags {
public:
    Integral Flags;   // 0x00
};

// Only the members this routine touches: the handle reference object at 0x20 and the flags word at 0x2D0.
// src: PDB 1.10.155 (Actor : TESObjectREFR, whose bases hold the reference object at 0x20)
class Actor {
public:
    enum {
        kFlagShift_Teammate = 26,   // src: reasoned (bit index of F4SE's Actor::kFlag_Teammate)
    };

    const ActorVtbl* pVtbl;                   // 0x000
    uint8_t pad008[0x18];                     // 0x008
    BSHandleRefObject HandleRefObject;        // 0x020
    uint8_t pad030[0x2A0];                    // 0x030
    NiTFlags<unsigned int, Actor> m_uFlags;   // 0x2D0
};

// ---- handles and smart pointers -----------------------------------------------------------------------

// A handle to an object of type T: an index into the handle manager's table.  src: PDB 1.10.155
template <uint32_t SIZE, uint32_t FREE_LIST_SIZE>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;   // 0x00
};

template <class T, class Handle>
class BSPointerHandle {
public:
    Handle _handle;   // 0x00
};

// A counted pointer to an object.  src: PDB 1.10.155
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    T* m_pObject;   // 0x00
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& a_handle, NiPointer<T>& a_smartPointerOut);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// A cursor into the handle lists.  src: PDB 1.10.155 (BSTArrayIterator<ActorHandle> holds pCurrent)
struct ActorHandleIterator {
    const ActorHandle* pCurrent;   // 0x00
};

// BSTArray<ActorHandle, BSTArrayHeapAllocator>: the allocator's block, then the element count.  src: PDB 1.10.155
struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    ActorHandleIterator begin() const
    {
        ActorHandleIterator it;
        it.pCurrent = size == 0 ? nullptr : static_cast<const ActorHandle*>(data);
        return it;
    }

    const ActorHandle* end() const
    {
        return size == 0 ? nullptr : static_cast<const ActorHandle*>(data) + size;
    }
};

// ---- the owning class ---------------------------------------------------------------------------------

class ProcessLists {
public:
    void StopCombatandAlarmonPlayerTeammates();
    void StopCombatandAlarmonActor(Actor* apActor, bool abAlarm);

    uint8_t pad000[0x40];                    // 0x000: the bases and the scalar members before the lists
    ActorHandleArray HighActorHandleArray;   // 0x040
};

// ---- the routine --------------------------------------------------------------------------------------

// src: PC_PDB_2019 0x140f095a0
void ProcessLists::StopCombatandAlarmonPlayerTeammates()
{
    ActorHandleIterator it[1];
    it[0] = HighActorHandleArray.begin();
    const ActorHandle* itEnd = HighActorHandleArray.end();

    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
        ActorHandle hactor = *it[0].pCurrent;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);

        Actor* const pActor = spactor.m_pObject;
        if (pActor) {
            const unsigned int uiFlags = pActor->m_uFlags.Flags;
            if ((unsigned char)(uiFlags >> Actor::kFlagShift_Teammate) & 1) {
                StopCombatandAlarmonActor(pActor, false);
                pActor->pVtbl->StopCombat(pActor);
            }

            BSHandleRefObject* const pRefObject = &pActor->HandleRefObject;
            if ((_InterlockedDecrement(&pRefObject->uiRefCount) & BSHandleRefObject::REFCOUNT_MASK) == 0) {
                pRefObject->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140f095a0

// @f4 0x140f09940
namespace f4m_140f09940 {
struct IdList_140f09940 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    void* ids;                       
    uint32_t unk170;
    uint32_t unk174;
    uint32_t count;                  
};

struct Target_140f09940 {
    uint8_t unk00[0x2d0];
    uint32_t flags;                  
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t mode);
uint32_t* FUN_140411410(void* source, void* out);

extern BSSpinLock DAT_145ac8ec8;

void FUN_140f09940(IdList_140f09940* list, Target_140f09940* target)
{
    FUN_1400244d0(&DAT_145ac8ec8, 0);

    uint32_t id;
    uint32_t* found = FUN_140411410(target, &id);

    uint32_t count = list->count;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<uint32_t*>(list->ids)[i] == *found)
            index = i;
    }

    if (index != ~0u) {
        if (list->count == 1) {
            if (list->ids != 0)
                list->count = 0;
        } else {
            list->count = list->count;
            BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(&list->count);
            base->MoveItems(list->ids, index, index + 1, list->count - index - 1, sizeof(uint32_t));
            --list->count;
        }
    }

    if (target != 0)
        target->flags &= 0xfffffdff;

    uint32_t previous = DAT_145ac8ec8.lockCount;
    uint32_t remaining = previous - 1;
    if (remaining == 0) {
        DAT_145ac8ec8.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145ac8ec8.lockCount, remaining, previous);
    } else {
        _InterlockedDecrement((long*)&DAT_145ac8ec8.lockCount);
    }
}
}   // namespace f4m_140f09940

// @f4 0x140f09a60
namespace f4m_140f09a60 {
// The engine's global lock that also stands for the empty reference.
// src: reasoned name
extern "C" BSSpinLock DAT_145ac8ec8;

// The global lock's acquire side.  src: traced callee
extern "C" void FUN_1400244d0(void* lock, uint32_t flags);

// The locked reference target: the owner word and the count at 0x04.
// src: reasoned name
struct LockedRef {
    uint32_t owner;  // 0x00
    uint32_t count;  // 0x04
};

// Points the slot at the empty reference, releasing the old target under the
// global lock.
// src: reasoned name
void RefSlot_Clear(void* unused, LockedRef** slot)
{
    LockedRef* empty = (LockedRef*)&DAT_145ac8ec8;
    if (empty == *slot)
        return;

    FUN_1400244d0(&DAT_145ac8ec8, 0);

    LockedRef* old = *slot;
    if (old != NULL) {
        uint32_t count = old->count;
        if (count - 1 == 0) {
            old->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&old->count, 0, count);
        } else {
            _InterlockedDecrement((long*)&old->count);
        }
    }

    *slot = empty;
}
}   // namespace f4m_140f09a60
