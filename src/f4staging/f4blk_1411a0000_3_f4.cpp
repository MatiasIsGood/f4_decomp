// src/f4staging/f4blk_1411a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411a3ca0
namespace f4m_1411a3ca0 {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingGoalPolicy() : pSearch(0) {}
};
class Actor;
template<int IndexBits,int GenerationBits> class BSUntypedPointerHandle {
public:
    unsigned int value;
};
template<class T,class Handle> class BSPointerHandle : public Handle {};
struct BSTSmartPointerIntrusiveRefCount {};
class BSPathingLOSGridMap {
public:
    void IncRefCount() {
        // PDB layout exposes this counter at byte 128; shared headers do not yet expose the class.
        unsigned int* count = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 128);
        _InterlockedIncrement(reinterpret_cast<long*>(count));
    }
};
class BSPathingLOSMap;
template<class T,class Policy> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
        if (other.pObject) other.pObject->IncRefCount();
    }
    ~BSTSmartPointer();
};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template<class T> class SearchArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SearchArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
extern NiPoint3 DAT_145c08da0;
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    SearchArray<NiPoint3> IgnoreLocationArray;
    NiPoint3 SearchLocation, GoalLocation;
    BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount> spLOSMap;
    CombatPathingGoalPolicySearch(const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >& arhActor,
        const BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>& arspLOSGridMap,
        const NiPoint3& arSearchLocation);
};
// src: PC_PDB_2019 0x1411a3ca0
CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch(
    const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >& arhActor,
    const BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>& arspLOSGridMap,
    const NiPoint3& arSearchLocation)
    : hActor(arhActor), spLOSGridMap(arspLOSGridMap), SearchLocation(arSearchLocation), GoalLocation(DAT_145c08da0)
{}
}   // namespace f4m_1411a3ca0
