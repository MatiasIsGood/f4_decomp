// src/f4staging/f4blk_140be0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140be0710
namespace f4m_140be0710 {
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
void FUN_140be0710(Container* self, void* source, int count, Object** objectSlot)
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
}   // namespace f4m_140be0710

// @f4 0x140be0af0
namespace f4m_140be0af0 {
struct Element_140be0af0
{
    uint8_t data[0xb8];
};

struct Iterator_140be0af0
{
    Iterator_140be0af0(Element_140be0af0* p) : ptr(p) {}
    ~Iterator_140be0af0() {}
    bool operator!=(const Iterator_140be0af0& other) const { return ptr != other.ptr; }

    Element_140be0af0* ptr;
};

struct Visitor_140be0af0;

int FUN_140bdeb90(Visitor_140be0af0* visitor, Element_140be0af0* element, bool* remove);

// Small array with inline storage (flag bit 31 of the first word), 0xB8-byte elements.
struct ElementArray_140be0af0
{
    Element_140be0af0* Data() { return (capacityAndFlags & 0x80000000) ? storage.local : storage.heap; }
    Element_140be0af0* data()
    {
        if (capacityAndFlags & 0x80000000)
            return storage.local;
        return storage.heap;
    }
    Iterator_140be0af0 begin() { return Iterator_140be0af0(size == 0 ? 0 : data()); }
    Iterator_140be0af0 end() { return Iterator_140be0af0(size == 0 ? 0 : data() + size); }

    void FUN_140be83d0(uint32_t index, uint32_t count);
    void FUN_140be85e0(uint32_t index, uint32_t count);
    void FUN_140be0af0(Visitor_140be0af0* visitor, bool keepOrder);

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        Element_140be0af0* heap;
        Element_140be0af0 local[16];
    } storage;                          // 0x08
    uint32_t size;                      // 0xB88
};

void ElementArray_140be0af0::FUN_140be0af0(Visitor_140be0af0* visitor, bool keepOrder)
{
    Iterator_140be0af0 it = begin();
    int result = 1;
    while (it != end() && result == 1)
    {
        bool remove = false;
        result = FUN_140bdeb90(visitor, it.ptr, &remove);
        if (remove)
        {
            int64_t offset;
            if (keepOrder)
            {
                offset = it.ptr - ((capacityAndFlags & 0x80000000) ? storage.local : storage.heap);
                FUN_140be85e0((uint32_t)offset, 1);
            }
            else
            {
                offset = it.ptr - ((capacityAndFlags & 0x80000000) ? storage.local : storage.heap);
                FUN_140be83d0((uint32_t)offset, 1);
            }
            it = Iterator_140be0af0(size == 0 ? 0 : ((capacityAndFlags & 0x80000000) ? storage.local : storage.heap) + (uint32_t)offset);
        }
        else
            ++it.ptr;
    }
}
}   // namespace f4m_140be0af0
