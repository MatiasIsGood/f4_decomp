// src/f4staging/f4blk_1416a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a7d40
namespace f4m_1416a7d40 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" BSReadWriteLock DAT_145b02f50;
extern "C" uint8_t DAT_145b02f58[];
extern "C" void FUN_1416a89b0(void* table, void* self, void* a, void* b, void* c, void* d);

struct AutoMemContext_1416a7d40 {
    explicit AutoMemContext_1416a7d40(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_1416a7d40() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

struct Target_1416a7d40 {
    void Fn(void* a, void* b, void* c, void* d);
};

void Target_1416a7d40::Fn(void* a, void* b, void* c, void* d) {
    AutoMemContext_1416a7d40 ctx(0x73);
    FUN_141b109b0(&DAT_145b02f50);
    FUN_1416a89b0(DAT_145b02f58, this, a, b, c, d);
    DAT_145b02f50.UnlockWrite();
}
}   // namespace f4m_1416a7d40

// @f4 0x1416a7f00
namespace f4m_1416a7f00 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {};
namespace BSStringPool { struct Entry; }
namespace BSResource { struct EntryBase; }

// Field names inferred from the constructor and destructor.
struct LoadedIdleAnimData
{
    BSFixedString name;
    BSResource::EntryBase* entry;
    hkRefPtr<hkbAnimationBindingWithTriggers> binding;
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> DAT_145b02f38; // LoadedHandleAndBindingA
extern BSReadWriteLock DAT_145b02f50; // LoadedIdleLock

namespace
{
// src: PC_PDB_2019 0x1416a7f00
void GetBindingWithTriggersAtIndex(unsigned int auiIndex,
    hkRefPtr<hkbAnimationBindingWithTriggers>& arOutBindingWithTrigger)
{
    DAT_145b02f50.LockForRead();
    arOutBindingWithTrigger = auiIndex < DAT_145b02f38.size
        ? DAT_145b02f38[auiIndex].binding
        : hkRefPtr<hkbAnimationBindingWithTriggers>();
    DAT_145b02f50.UnlockRead();
}
}
}   // namespace f4m_1416a7f00
