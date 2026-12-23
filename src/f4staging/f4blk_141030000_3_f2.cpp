// src/f4staging/f4blk_141030000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1410334c0
namespace f4m_1410334c0 {
class ScrapHeap;
class TESForm;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, BGSWorldLocation> LocationEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> LocationOrder;

template <>
// src: PC_PDB_2019 0x1410334c0
unsigned ArrayPartitionRecursive(BSTArray<LocationEntry, BSScrapArrayAllocator>& arArray,
                                 const LocationOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const LocationEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(LocationEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1410334c0

// @f4 0x1410336a0
namespace f4m_1410336a0 {
class SquaredLengthSource;

// src: reasoned layout from this function: the owner (the source first)
struct SquaredLengthOwner {
    SquaredLengthSource* source;   // 00
};

float FUN_1410b6b10(SquaredLengthSource* source);   // a squared length

// src: the function's name is not known. Returns the square root of FUN_1410b6b10 for the owner's source.
float FUN_1410336a0(SquaredLengthOwner* owner)
{
    return sqrtf(FUN_1410b6b10(owner->source));
}
}   // namespace f4m_1410336a0
