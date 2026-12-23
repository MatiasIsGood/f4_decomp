// src/f4staging/f4blk_141b10000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141b11d20
namespace f4m_141b11d20 {
// UnitTestBSTSmallArray: self-test of the small-buffer array (three floats kept inline): pushes, inserts, removes
// (ordered and unordered), grows, writes by index and front/back, then destroys the array.

void FUN_141b10d00(BSTArrayBase* p);
void FUN_141b10fc0(BSTArrayBase* p);
bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// The heap block of a small-buffer array: up to N bytes live inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void FUN_141b11be0();

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};

template <class T, class Allocator>
struct SmallArray : Allocator, BSTArrayBase {
    SmallArray()
    {
        this->capacity = 0;
        this->local = 1;
        FUN_141b10d00(this);
    }
    ~SmallArray()
    {
        Clear();
        FreeMemory();
        FreeMemory();
        FUN_141b10fc0(this);
    }
    T* Data()
    {
        if (this->local)
            return (T*)this->buffer;
        return (T*)this->heap;
    }
    void Clear()
    {
        if (Data())
            size = 0;
    }
    void FreeMemory()
    {
        if (Data()) {
            this->FUN_141b11be0();
            size = 0;
        }
    }
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        T* p = Data() + index;
        if (p)
            *p = value;
    }
    void Insert(uint32_t index, const T& value)
    {
        if (InsertSlot(this->capacity, index)) {
            T* p = Data() + index;
            if (p)
                *p = value;
        }
    }
    void Append(uint32_t count, const T& value)
    {
        if (Resize(this->capacity, size + count)) {
            T* p = Data() + size;
            for (uint32_t i = 0; i < count; ++i) {
                T* q = p + i;
                if (q)
                    *q = value;
            }
            size += count;
        }
    }
    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size) {
            Clear();
        } else {
            Move(index, index + count, size - index - count);
            size -= count;
        }
    }
    void RemoveUnordered(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        Move(index, size - moved, moved);
        size -= count;
    }
    void PopBack() { --size; }
    bool Resize(uint32_t capacity, uint32_t newSize)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return FUN_141b10f40(this, allocator, capacity, newSize, sizeof(T));
    }
    void Move(uint32_t dest, uint32_t src, uint32_t count) { MoveItems(Data(), dest, src, count, sizeof(T)); }
    bool InsertSlot(uint32_t capacity, uint32_t index)
    {
        T* data = Data();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return FUN_141b10e10(this, allocator, data, capacity, index, sizeof(T));
    }
    T& operator[](uint32_t index) { return Data()[index]; }
    T& Front() { return Data()[0]; }
    T& Back() { return Data()[size - 1]; }
};

void UnitTestBSTSmallArray()
{
    SmallArray<float, BSTSmallArrayHeapAllocator<12> > a;
    a.PushBack(1.0f);
    a.PushBack(2.0f);
    a.PushBack(3.0f);
    a.PushBack(4.0f);
    a.Remove(0, 1);
    a.Insert(0, 1.0f);
    a.RemoveUnordered(0, 2);
    a.Append(3, 5.0f);
    a[3] = 55.0f;
    a[4] = 55.0f;
    a[3] = 6.0f;
    a[4] = 7.0f;
    a.Remove(1, 3);
    a.Insert(0, 2.0f);
    a.Insert(0, 1.0f);
    a.Insert(3, 6.0f);
    a.Insert(3, 5.0f);
    a.Insert(3, 4.0f);
    a.PopBack();
    a.RemoveUnordered(0, 1);
    a.RemoveUnordered(0, 1);
    a.Front() = 7.0f;
    a.Back() = 2.0f;
}
}   // namespace f4m_141b11d20
