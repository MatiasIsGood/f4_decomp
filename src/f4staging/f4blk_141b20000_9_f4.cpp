// src/f4staging/f4blk_141b20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x141b29e90
namespace f4m_141b29e90 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;   // 0x0
};

extern BSFixedString DAT_145a591e0;
extern unsigned int DAT_145a591e8;
extern const char DAT_142ca2d0c[];
void FUN_142bc3aa0();

enum INPUT_DEVICE { };

namespace UserEvents {
    enum INPUT_CONTEXT_ID { };
}

class ControlMap {
public:
    struct UserEventMapping {
        UserEventMapping() : byIndexInContext(0), bRemappable(0), bLinked(0), iLinkedMappingIndex(-1) {}

        BSFixedString strEventID;        // 0x0
        unsigned int uiInputKey;         // 0x8
        unsigned char byIndexInContext;  // 0xc
        bool bRemappable;                // 0xd
        bool bLinked;                    // 0xe
        int iLinkedMappingIndex;         // 0x10
    };

    struct InputContext {
        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappingsA[7];   // 0x0
    };

protected:
    bool DoRemapButton(const BSFixedString& aEventID, INPUT_DEVICE aeDevice, int aiButtonID, BSFixedString& arNameMatch, int& arIDMatch);
    static bool MappingsNameEqualsFunc(const UserEventMapping& arMapping, const BSFixedString& arName);
    static int MappingsValueCompFunc(const UserEventMapping& arLeft, const UserEventMapping& arRight);

public:
    char cSingletonUnk00;                                                           // 0x0
    InputContext* pControlMapA[33];                                                 // 0x8
    BSTArray<void*, BSTArrayHeapAllocator> LinkedMappingsA;                         // 0x110
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> ContextPriorityStack;   // 0x128
    unsigned char byTextEntryCount;                                                 // 0x140
    bool bIgnoreKeyboardMouse;                                                      // 0x141
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Allocator>
inline T& ArrayAt(BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    T* pData = static_cast<T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare, bool& abFound)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    abFound = false;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                abFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t SortedFind(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    bool bFound;
    const uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, aKey, aCompare, bFound);
    return bFound ? uiIndex : 0xFFFFFFFF;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t Find(const BSTArray<T, Allocator>& arArray, const Key& aKey, uint32_t auiStart, const Compare& aCompare)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (aCompare(ArrayAt(arArray, i), aKey))
            uiIndex = i;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh);

template <class T, class Compare, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh)
{
    if (auiLow < auiHigh)
    {
        const uint32_t uiPivot = ArrayPartitionRecursive(arArray, aCompare, auiLow, auiHigh);
        if (uiPivot)
            ArrayQuickSortRecursive(arArray, aCompare, auiLow, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, aCompare, uiPivot + 1, auiHigh);
    }
}

template <class T, class Compare, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, Compare aCompare)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, aCompare, 0, arArray.size - 1);
}

// src: PC_PDB_2019 0x141b29e90
bool ControlMap::DoRemapButton(const BSFixedString& aEventID, INPUT_DEVICE aeDevice, int aiButtonID, BSFixedString& arNameMatch, int& arIDMatch)
{
    bool bResult = false;
    uint32_t iMapping = 0xFFFFFFFF;
    uint32_t iMatch = 0xFFFFFFFF;
    BSTArray<UserEventMapping, BSTArrayHeapAllocator>* pMappings = 0;
    for (int i = 0; iMapping == 0xFFFFFFFF && i < 33; ++i) {
        pMappings = &pControlMapA[i]->DeviceMappingsA[aeDevice];
        iMapping = Find(*pMappings, aEventID, 0, MappingsNameEqualsFunc);
        if (iMapping != 0xFFFFFFFF && aiButtonID != 0xFF) {
            UserEventMapping matchItem;
            matchItem.uiInputKey = aiButtonID;
            iMatch = SortedFind(*pMappings, matchItem, MappingsValueCompFunc);
        }
    }

    if (pMappings && iMapping != 0xFFFFFFFF) {
        if (ArrayAt(*pMappings, iMapping).bRemappable && (iMatch == 0xFFFFFFFF || ArrayAt(*pMappings, iMatch).bRemappable))
            bResult = true;
        if (iMatch != 0xFFFFFFFF) {
            // Q14: the game's function-local static BSFixedString("Look") (0x145a591e0, guard 0x145a591e8, exit destructor
            // 0x142bc3aa0, literal 0x142ca2d0c) is not in the shared map yet, so its lazy initialisation is written out here.
            if (!(DAT_145a591e8 & 1)) {
                DAT_145a591e8 |= 1;
                new (&DAT_145a591e0) BSFixedString(DAT_142ca2d0c);
                atexit(FUN_142bc3aa0);
            }
            if (ArrayAt(*pMappings, iMatch).strEventID == DAT_145a591e0)
                bResult = true;
        }
        if (bResult) {
            if (iMatch != 0xFFFFFFFF) {
                ArrayAt(*pMappings, iMatch).uiInputKey = ArrayAt(*pMappings, iMapping).uiInputKey;
                arNameMatch = ArrayAt(*pMappings, iMatch).strEventID;
            }
            arIDMatch = ArrayAt(*pMappings, iMapping).uiInputKey;
            ArrayAt(*pMappings, iMapping).uiInputKey = aiButtonID;
            ArrayQuickSort(*pMappings, MappingsValueCompFunc);
        }
    }
    return bResult;
}
}   // namespace f4m_141b29e90
