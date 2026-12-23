// src/f4staging/f4blk_1416f0000_1_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x1416f12e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416f12e0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace AnimationSpeedInformationTypes {
    // A requested movement speed (4 bytes: BSTTuple<float, RequestedSpeed> is 8 bytes in PC_PDB_2019).
    struct RequestedSpeed {
        unsigned int uiSpeed;
    };
}

// src: PC_PDB_2019 (layout)
template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

namespace TupleUtils {
    // Orders tuples by their first object.
    template <class T1, class T2>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const
        {
            return arRight.First > arLeft.First;
        }
    };
}

// The index of the first element of the sorted array that is not less than arValue (binary search).
template <class T, class F, class A, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, A>& arArray, const V& arValue, const F& arFunctor)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size) {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh) {
            if (iFound != -1)
                return iFound;
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            const T& rItem = static_cast<const T*>(arArray.QBuffer())[uiMid];
            if (!arFunctor(rItem, arValue)) {
                if (arFunctor(arValue, rItem))
                    iHigh = uiMid - 1;
                else
                    iFound = uiMid;
            } else {
                iLow = uiMid + 1;
            }
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}

// src: PC_PDB_2019 0x1416f12e0
template unsigned int FindFirstGreaterEqualSorted<
    BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>,
    TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>,
    BSTArrayHeapAllocator,
    BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> >(
    const BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>& arArray,
    const BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor);
}   // namespace f4m_1416f12e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
