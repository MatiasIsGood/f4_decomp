// src/f4staging/f4blk_1424e0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424e0880
namespace f4m_1424e0880 {
// src: PC_PDB_2019 (class name: the shared iterator recipe)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

extern const float DAT_142c48d68;  // the starting value (the largest float)

// Reasoned layout: an element with its distance at +0xE8.
struct NavmeshEntry {
    uint8_t pad00[0xe8];
    float fDistance;  // E8
};

// Reasoned layout: the dynamic navmesh owner with its entry array at +0xA8.
struct NavmeshOwner {
    uint8_t pad00[0xa8];
    BSTArray<NavmeshEntry*, BSTArrayHeapAllocator> Entries;  // A8
};

// Reasoned layout: the closure (captures the owner).
struct MinDistanceClosure {
    NavmeshOwner* pOwner;
};

// src: inferred 0x1424e0880 (BSDynamicNavmesh.cpp, no symbol): the smallest entry distance.
float FUN_1424e0880(const MinDistanceClosure* apClosure)
{
    float fMin = DAT_142c48d68;
    BSTArray<NavmeshEntry*, BSTArrayHeapAllocator>& rEntries = apClosure->pOwner->Entries;
    auto current = rEntries.begin();
    const auto last = rEntries.end();
    for (; current != last; ++current) {
        const float fDistance = (*current)->fDistance;
        if (fDistance < fMin)
            fMin = fDistance;
    }
    return fMin;
}
}   // namespace f4m_1424e0880
