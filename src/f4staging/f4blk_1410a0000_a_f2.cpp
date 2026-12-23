// src/f4staging/f4blk_1410a0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1410aae30
namespace f4m_1410aae30 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    // Field names inferred from the allocator layout.
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->pData)[index];
    }
};

// Only the field this function reads; its offset is real, the other members are unknown.
class CombatThreat {
public:
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    float fThreatValue;   // name inferred: the value threats are sorted by
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct SortThreatFunctor {
    int operator()(const NiPointer<CombatThreat>& akLeft, const NiPointer<CombatThreat>& akRight) const {
        return akLeft.m_pObject->fThreatValue > akRight.m_pObject->fThreatValue ? -1 : 1;
    }
};

// src: PC_PDB_2019 0x1410aae30
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison > 0)
                low = mid + 1;
            else if (comparison < 0)
                high = mid - 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

template unsigned int FindFirstGreaterEqualSorted<NiPointer<CombatThreat>, SortThreatFunctor, BSScrapArrayAllocator,
    NiPointer<CombatThreat> >(const BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>&,
    const NiPointer<CombatThreat>&, const SortThreatFunctor&, bool&);
}   // namespace f4m_1410aae30
