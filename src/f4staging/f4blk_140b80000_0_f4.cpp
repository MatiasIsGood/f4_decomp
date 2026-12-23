// src/f4staging/f4blk_140b80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140b80020
namespace f4m_140b80020 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern float DAT_143780d10;
void FUN_1412b96c0(bool, float, void*, float);
void FUN_1420b1d20(void*, void*, void*, const char*, void*, int64_t, uint8_t);
extern "C" void* FUN_14210f6c0(void*, unsigned char);

struct TlsScope
{
    uint32_t prev;
    TlsScope(uint32_t value) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TlsScope() { DAT_146a8c9c0 = prev; }
};

void FUN_140b80020(void* self, bool aToMainState)
{
    TlsScope scope(0x42);
    FUN_14210f6c0(self, 1);
    *((uint8_t*)self + 0x261) = 1;
    FUN_1412b96c0(false, DAT_143780d10, (void*)0, 0.0f);
    const uint32_t& flags = *(uint32_t*)((uint8_t*)self + 0x28);
    void* obj30 = *(void**)((uint8_t*)self + 0x30);
    void* movie = *(void**)((uint8_t*)self + 0x20);
    if (aToMainState)
        FUN_1420b1d20(movie, obj30, (void*)0, "ReturnToMainState", (void*)0, 0,
                      (uint8_t)((flags & 0x8f) == 0xa));
    else
        FUN_1420b1d20(movie, obj30, (void*)0, "BackOutFromLoadGame", (void*)0, 0,
                      (uint8_t)((flags & 0x8f) == 0xa));
}
}   // namespace f4m_140b80020

// @f4 0x140b80ae0
namespace f4m_140b80ae0 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_140b80ae0(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_140b80ae0

// @f4 0x140b80bd0
namespace f4m_140b80bd0 {
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

class UIMessageBase_FUN_1420502b0 {
public:
    UIMessageBase_FUN_1420502b0();
    virtual ~UIMessageBase_FUN_1420502b0();
    uint64_t unk08;
    uint64_t unk10;
};

class FixedString_FUN_141b41ca0 {
public:
    FixedString_FUN_141b41ca0();
    const char* data;
};

class BSUIMessageData : public UIMessageBase_FUN_1420502b0 {
public:
    BSUIMessageData() : unk18(0), unk28(0) {}
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}
    virtual ~BSUIMessageData();
    uint64_t unk18;
    FixedString_FUN_141b41ca0 name;
    uint32_t unk28;
};

struct MessageResult {
    MessageResult(BSUIMessageData* d) : data(d) {}
    BSUIMessageData* data;
};

MessageResult FUN_140b80bd0()
{
    void* block = HeapAllocate(0x30);
    BSUIMessageData* msg = 0;
    if (block)
        msg = new (block) BSUIMessageData();
    return MessageResult(msg);
}
}   // namespace f4m_140b80bd0
