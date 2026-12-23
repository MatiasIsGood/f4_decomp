// src/f4staging/f4blk_142140000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14214f600
namespace f4m_14214f600 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

class RefCountVImpl
{
public:
    void Release() const;
};

extern "C" void FUN_14210ec90(const RefCountVImpl* p);

class IFace
{
public:
    virtual void Method00() = 0;
    virtual void Method08() = 0;
    virtual void Method10() = 0;
};

class IFacePtr
{
public:
    ~IFacePtr()
    {
        if (m_ptr)
            m_ptr->Method10();
    }

private:
    IFace* m_ptr;
};

class RefCountPtr
{
public:
    ~RefCountPtr()
    {
        if (m_ptr)
            FUN_14210ec90(m_ptr);
    }

private:
    RefCountVImpl* m_ptr;
};

namespace Render
{
namespace HAL
{
struct BlendStackEntry
{
    RefCountPtr m_field0;
    IFacePtr m_field8;
    IFacePtr m_field10;
    unsigned char m_pad[8];
};
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

template <int Min, int Grow, int Step>
struct ArrayConstPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x14214f600
template <>
void ArrayDataBase<Render::HAL::BlendStackEntry, AllocatorLH<Render::HAL::BlendStackEntry, 2>,
                   ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<Render::HAL::BlendStackEntry, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_14214f600
