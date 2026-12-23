// src/f4staging/f4blk_141290000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412906b0
namespace f4m_1412906b0 {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
struct RefPtr {
    RefPtr(const RefPtr& other) {
        NiRefObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }
    ~RefPtr() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;
};

struct EffectArray;
void FUN_141290f00(EffectArray* array, uint32_t index, uint32_t count, void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

struct EffectArray {
    uint32_t FUN_1412906b0(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a 0xa0-byte effect entry and initialises it; returns its index or -1.
uint32_t EffectArray::FUN_1412906b0(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, 0xa0);
    if (index != 0xffffffff) {
        FUN_141290f00(this, index, 1, first, second, pointer, strength, third, fourth);
    }
    return index;
}
}   // namespace f4m_1412906b0
