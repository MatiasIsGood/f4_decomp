// src/f4staging/f4blk_142320000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142321f90
namespace f4m_142321f90 {
// src: PC_PDB_2019 0x142321f90
// Scaleform ArrayDataBase<Render::StrokeStyleType, AllocatorGH>::ResizeNoConstruct: shrinking destroys the dropped stroke styles
// (last first) and gives memory back once under half the capacity; growing past the capacity reserves 25% extra;
// then the size is set.

namespace Scaleform
{
namespace Render
{
class StrokeStyleRef
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->FUN_14210ec90();
    }

    C* pObject;
};

struct StrokeStyleType
{
    uint8_t unk00[0x18];
    Ptr<StrokeStyleRef> pFill;
    Ptr<StrokeStyleRef> pImage;
};
}

template <class T, int SID>
struct AllocatorGH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef Render::StrokeStyleType StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorGH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorGH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_142321f90
