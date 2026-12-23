// src/f4staging/f4blk_141600000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14160a4d0
namespace f4m_14160a4d0 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t a, uint32_t b, uint32_t itemSize);

struct BSScrapArrayAllocator
{
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    uint32_t Add(const T& item);
    void Clear()
    {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

typedef BSTTuple<BSFixedString, BSFixedString> Tuple;

// MoveTo<BSScrapArray<Tuple>, BSTArray<Tuple, BSTArrayHeapAllocator> > in an anonymous namespace
void FUN_14160a4d0(BSScrapArray<Tuple>& arSource, BSTArray<Tuple, BSTArrayHeapAllocator>& arDest)
{
    uint32_t newSize = arDest.size + arSource.size;
    if (newSize > arDest.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arDest);
        FUN_141b10f40(&arDest, allocator, arDest.capacity, newSize, 16);
    }
    Tuple* first = arSource.begin();
    Tuple* last = arSource.end();
    for (Tuple* it = first; it != last; ++it)
        arDest.Add(*it);
    arSource.Clear();
}
}   // namespace f4m_14160a4d0
