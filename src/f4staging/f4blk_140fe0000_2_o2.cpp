// src/f4staging/f4blk_140fe0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140fe2070
namespace f4m_140fe2070 {
// addr: 0x140fe2070
// src: PC_PDB_2019 0x140fe2070
// src: reasoned from disassembly

struct Action_140fe2070 {
    long m_uiRefCount;
};

struct ActionArray_140fe2070 : public BSTArrayHeapAllocator {
    BSTArrayBase base;
};

class VATS_140fe2070 {
public:
    void FUN_140fe2070(Action_140fe2070* arCommand);

    char pad0[0x28];
    ActionArray_140fe2070 kActions;
};

void VATS_140fe2070::FUN_140fe2070(Action_140fe2070* arCommand)
{
    ActionArray_140fe2070* pArray = &kActions;
    uint32_t uiCapacity = pArray->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(pArray);
    uint32_t uiIndex = pArray->base.AddUninitialized(kFunctor, uiCapacity, 8);
    if (uiIndex != 0xFFFFFFFF) {
        Action_140fe2070** ppSlot = static_cast<Action_140fe2070**>(pArray->data) + uiIndex;
        if (ppSlot) {
            *ppSlot = arCommand;
            if (arCommand)
                _InterlockedIncrement(&arCommand->m_uiRefCount);
        }
    }
}
}   // namespace f4m_140fe2070

// @f4 0x140fe2290
namespace f4m_140fe2290 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Ref_140fe2290 {
    volatile long refCount;
};

struct Inner_140fe2290 {
    Ref_140fe2290* ptr0;
};

struct Obj_140fe2290 {
    uint8_t unk00[0x28];
    Inner_140fe2290* ptr28;
    uint8_t unk30[8];
    uint32_t count38;
    uint8_t unk3c[0x94];
    BSSpinLock lock;
};

extern "C" void FUN_1402bfcd0(Ref_140fe2290* p);

bool FUN_140fe2290(Obj_140fe2290* self, Ref_140fe2290** out) {
    LockGuard guard(&self->lock);
    if (*out) {
        Ref_140fe2290* old = *out;
        *out = 0;
        FUN_1402bfcd0(old);
    }
    if (self->count38) {
        Ref_140fe2290* p = self->ptr28->ptr0;
        Ref_140fe2290* cur = *out;
        if (p != cur) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            *out = p;
            FUN_1402bfcd0(cur);
        }
    }
    return *out != 0;
}
}   // namespace f4m_140fe2290
