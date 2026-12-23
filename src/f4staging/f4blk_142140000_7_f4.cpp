// src/f4staging/f4blk_142140000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142147430
namespace f4m_142147430 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* ptr);
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
class RefCountVImplStandIn {
public:
    void FUN_14210ec90();   // RefCountVImpl::Release
};
class VirtualRefObject {
public:
    virtual ~VirtualRefObject();
    virtual void AddRef();
    virtual void Release();
};
template <class C> class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <> class Ptr<RefCountVImplStandIn> {
public:
    ~Ptr() { if (pObject) pObject->FUN_14210ec90(); }
    RefCountVImplStandIn* pObject;
};
namespace Render { namespace HAL {
struct BlendStackEntry {
    Ptr<RefCountVImplStandIn> pPrimitive;   // 00
    Ptr<VirtualRefObject> pRenderTarget;    // 08
    Ptr<VirtualRefObject> pLayerTarget;     // 10
    uint64_t unk18;
};
}}
template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* pobj, size_t count) {
        T* p = pobj + count - 1;
        for (; count; --count) {
            p->~T();
            --p;
        }
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
template <int A, int B, int C>
struct ArrayConstPolicy {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef Render::HAL::BlendStackEntry BlendEntry;

// src: PC_PDB_2019 0x142147430
template <>
ArrayDataBase<BlendEntry, AllocatorLH<BlendEntry, 2>, ArrayConstPolicy<0, 8, 1> >::~ArrayDataBase() {
    AllocatorLH<BlendEntry, 2>::DestructArray(Data, Size);
    AllocatorLH<BlendEntry, 2>::Free(Data);
}
}   // namespace f4m_142147430
