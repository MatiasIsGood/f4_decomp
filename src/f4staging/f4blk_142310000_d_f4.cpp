// src/f4staging/f4blk_142310000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14231dc70
namespace f4m_14231dc70 {
namespace Scaleform {

typedef size_t UPInt;

class RefCountVImpl;

// RefCountVImpl::Release (PC_PDB_2019 name; not bound in the shared map, so called by address).
void FUN_14210ec90(RefCountVImpl* object);

// src: Scaleform (RefCountVImpl)
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    void Release() { FUN_14210ec90(this); }

    int RefCount;  // 08
};

// src: Scaleform (Ptr<C>)
template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

namespace Render {

class ComplexFill : public RefCountVImpl
{
};

// src: PC_PDB_2019 (Scaleform::Render::StrokeStyleType, 0x28 bytes)
struct StrokeStyleType
{
    float              Width;    // 00
    float              Units;    // 04
    float              Miter;    // 08
    unsigned           Flags;    // 0c
    unsigned           Color;    // 10
    Ptr<ComplexFill>   pFill;    // 18
    Ptr<RefCountVImpl> pExtra;   // 20
};

} // namespace Render

// src: Scaleform (AllocatorGH<T, SID>, the part used here)
template <class T, int SID>
struct AllocatorGH
{
    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: Scaleform (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

// src: PC_PDB_2019 (Scaleform::ArrayDataBase<T, Allocator, SizePolicy>)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T*         Data;    // 00
    UPInt      Size;    // 08
    SizePolicy Policy;  // 10
};

// src: PC_PDB_2019 0x14231dc70
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;

    if (newSize < oldSize)
    {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

template void ArrayDataBase<Render::StrokeStyleType, AllocatorGH<Render::StrokeStyleType, 259>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

} // namespace Scaleform
}   // namespace f4m_14231dc70
