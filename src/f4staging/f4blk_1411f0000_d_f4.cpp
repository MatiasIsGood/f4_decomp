// src/f4staging/f4blk_1411f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1411fd020
namespace f4m_1411fd020 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c543e0[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> >, its vtable set by hand.
struct Unknown1411fd020Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

class BSNavmeshInfo;
class Unknown1411fd020NavmeshArray;
class BSPathingCell;
class MovementMessage;

// A position on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& rhs);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown1411fd020NavmeshArray* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a virtual path.  src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode {
public:
    BSVirtualPathingNode(const BSPathingLocation& aLocation, uint8_t aFlags);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};

// A BSTArray on BSTSmallArrayHeapAllocator<112>.
template <class T>
class Unknown1411fd020Array {
public:
    T* Data()
    {
        T* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<T*>(local);
        } else {
            pData = static_cast<T*>(heap);
        }
        return pData;
    }

    template <class A0, class A1>
    void Construct(uint32_t index, A0 aArg0, A1 aArg1)
    {
        new (Data() + index) T(aArg0, aArg1);
    }

    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1411fd020 (BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSPathingLocation,unsigned char>)
    uint32_t FUN_1411fd020(BSPathingLocation aP0, uint8_t aP1)
    {
        Unknown1411fd020Functor functor;
        functor.vtable = DAT_142c543e0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Construct(index, aP0, aP1);
        }
        return index;
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[112];
    };
    BSTArrayBase base;
};

template class Unknown1411fd020Array<BSVirtualPathingNode>;
}   // namespace f4m_1411fd020

// @f4 0x1411fdc20
namespace f4m_1411fdc20 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e5170(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e5170(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyFollow {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>* FUN_1411fdc20(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1411fdc20
