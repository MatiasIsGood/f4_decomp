// src/f4staging/f4blk_1408b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1408b12a0
namespace f4m_1408b12a0 {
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
void FUN_1411e6330(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e6330(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyCovered {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>* FUN_1408b12a0(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1408b12a0

// @f4 0x1408b1390
namespace f4m_1408b1390 {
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
class CombatPathingGoalPolicyStandard {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* FUN_1408b1390(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1408b1390

// @f4 0x1408b1830
namespace f4m_1408b1830 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class MovementMessage;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1408b1830Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class BSNavmeshInfo;
class BSPathingCell;

// A point on the navmesh a path goes through.  src: PC_PDB_2019 (BSPathingLocation layout)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);
    void ClearTriangleData();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// One node of a path.  src: PC_PDB_2019 (layout)
class BSPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// A BSScrapArray<BSPathingLocation>.
class Unknown1408b1830Locations {
public:
    BSPathingLocation& operator[](uint32_t index) { return static_cast<BSPathingLocation*>(allocator.data)[index]; }

    uint32_t Add(const BSPathingLocation& item)
    {
        Unknown1408b1830Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPathingLocation));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            BSPathingLocation* slot = static_cast<BSPathingLocation*>(allocator.data) + index;
            if (slot) {
                new (slot) BSPathingLocation(item);
            }
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The captures of the lambda: the array the node locations go to.
struct Unknown1408b1830Lambda {
    Unknown1408b1830Locations* pLocations;
};

// A BSTArray<BSPathingNode> on the heap allocator.  src: PC_PDB_2019 0x1408b1830
class Unknown1408b1830 {
public:
    const BSPathingNode* begin() const
    {
        const BSPathingNode* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSPathingNode*>(allocator.data);
        }
        return first;
    }
    const BSPathingNode* end() const
    {
        const BSPathingNode* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSPathingNode*>(allocator.data) + base.size;
        }
        return last;
    }

    // ForEach with the lambda that copies each node's location, without its triangle, into the target.
    BSContainer::ForEachResult FUN_1408b1830(const Unknown1408b1830Lambda& functor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x1408b1830
BSContainer::ForEachResult Unknown1408b1830::FUN_1408b1830(const Unknown1408b1830Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const BSPathingNode *it = begin(), *last = end(); it != last && result == BSContainer::kContinue; ++it) {
        uint32_t index = functor.pLocations->Add(it->Location);
        (*functor.pLocations)[index].ClearTriangleData();
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_1408b1830
