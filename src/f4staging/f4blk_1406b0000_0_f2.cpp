// src/f4staging/f4blk_1406b0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406b0140
namespace f4m_1406b0140 {
class TESObjectREFR;
class TESBoundObject;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (name)
template <class T, class Handle>
class BSPointerHandle {
public:
    Handle hHandle;
};

// The AI world-location interface.  src: RTTI (vtable ??_7IAIWorldLocationHandle@@6B@)
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

// The package-data interface.  src: RTTI (vtable ??_7IAITarget@@6BIPackageData@@@)
class IPackageData {
public:
    virtual ~IPackageData();
};

// A package target: both interfaces.  src: RTTI (vtables ??_7IAITarget@@6BIAIWorldLocationHandle@@@ / 6BIPackageData@@@)
class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};

// One entry of a package's object list, kept sorted by acquire type, then by distance.  src: PC_PDB_2019 (layout)
class ObjectListItem : public IAITarget {
public:
    // Orders by acquire type, then by sort distance.
    bool operator>(const ObjectListItem& arRHS) const {
        return uiAcquireType == arRHS.uiAcquireType ? fSortDist > arRHS.fSortDist : uiAcquireType > arRHS.uiAcquireType;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 10
    TESBoundObject* pObject;                                                // 18
    int iAmount;                                                            // 20
    unsigned int uiAcquireType;                                             // 24
    float fSortDist;                                                        // 28
    float fRadius;                                                          // 2C
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T* QData() const { return static_cast<const T*>(this->data); }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when b > a, else 0.
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (b > a) return -1;
        return 0;
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor, bool& arbFoundExact);

// Binary search of a sorted array: the index of an element equal to arValue (arbFoundExact set), otherwise the index
// of the first element greater than arValue (the array's size when there is none).
// src: PC_PDB_2019 0x1406b0140
template <>
unsigned int FindFirstGreaterEqualSorted<ObjectListItem, ArrayQuickSortFunctor<ObjectListItem>, BSTArrayHeapAllocator, ObjectListItem>(
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& arArray, const ObjectListItem& arValue,
    const ArrayQuickSortFunctor<ObjectListItem>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiResult = (unsigned int)-1;
    if (arArray.GetSize() == 0) {
        uiResult = 0;
    } else {
        int iLow = 0;
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else if (iCmp == 0) {
                uiResult = uiMid;
                arbFoundExact = true;
            } else {
                iLow = uiMid + 1;
            }
        }
        if (uiResult == (unsigned int)-1) {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace f4m_1406b0140
