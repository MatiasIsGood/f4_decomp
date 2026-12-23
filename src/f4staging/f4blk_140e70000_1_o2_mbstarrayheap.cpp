// src/f4staging/f4blk_140e70000_1_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"

// @f4 0x140e71580
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140e71580 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// (layout from the 2019 PC symbols)
struct SubgraphIdentifier
{
    SubgraphIdentifier();

    unsigned __int64 ulIdentifier;   // 0x0
};

// SubgraphIdentifier::SubgraphIdentifier() (the default identifier; the shared map has no entry for the constructor).
SubgraphIdentifier FUN_1414a5bd0();

// One sub-graph idle manager root a middle-high process keeps; only the members used here are modelled.
struct SubGraphIdleRootData
{
    SubgraphIdentifier Identifier;   // 0x00
    void*              unk08;
    unsigned char      ucRefCount;      // 0x10 (name reasoned)
    unsigned char      ucActiveCount;   // 0x11 (name reasoned)
};

// The middle-high process data; only the array used here is modelled.
class MiddleHighProcessData
{
public:
    char unk000[0x268];
    BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> SubGraphIdleManagerRootsA;   // 0x268 (name reasoned)
};

// `anonymous namespace'::CompareSubGraphIdleRootDataByID: whether the root has the identifier. Its body is carried
// under its address: DeactivateSubGraphIdleManagerRoot's code depends on it being known.
bool FUN_140e86160(const SubGraphIdleRootData& arData, const SubgraphIdentifier& arIdentifier)
{
    return arData.Identifier.ulIdentifier == arIdentifier.ulIdentifier;
}

// BSTArray<SubGraphIdleRootData>::Remove (the shared array template does not declare it yet).
void FUN_140e8e280(BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex, unsigned int auiCount);

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// The item at an index (the array's inline accessor).
template <class T, class A>
inline T& ItemAt(BSTArray<T, A>& arArray, unsigned int auiIndex)
{
    return static_cast<T*>(arArray.QBuffer())[auiIndex];
}

class Actor;

class AIProcess
{
public:
    bool DeactivateSubGraphIdleManagerRoot(const Actor& arActor, const SubgraphIdentifier& arIdentifier);
    void SetupSubgraphData(const Actor& arActor, const SubgraphIdentifier& arIdentifier);

    void*                  pMiddleLow;    // 0x00
    MiddleHighProcessData* pMiddleHigh;   // 0x08
};


// Index of the first item the predicate accepts, or -1 (the array's inline search with a functor).
template <class T, class A, class P>
inline unsigned int FindIndexIf(BSTArray<T, A>& arArray, const P& arPred)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arPred(static_cast<T*>(arArray.QBuffer())[i]))
            uiIndex = i;
    }
    return uiIndex;
}

// Whether a root is in use and active.
struct IsActiveRoot
{
    bool operator()(const SubGraphIdleRootData& arData) const { return arData.ucRefCount && arData.ucActiveCount; }
};

// src: PC_PDB_2019 0x140e71580
bool AIProcess::DeactivateSubGraphIdleManagerRoot(const Actor& arActor, const SubgraphIdentifier& arIdentifier)
{
    bool bResult = false;
    if (pMiddleHigh)
    {
        const unsigned int uiIndex = FindIndexInArray(pMiddleHigh->SubGraphIdleManagerRootsA, &FUN_140e86160, arIdentifier);
        if (uiIndex < pMiddleHigh->SubGraphIdleManagerRootsA.size)
        {
            --ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucActiveCount;
            if (!ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucActiveCount)
            {
                // Set the sub-graph data up for the first root still in use and active, or for the default identifier.
                const unsigned int uiActive = FindIndexIf(pMiddleHigh->SubGraphIdleManagerRootsA, IsActiveRoot());
                SetupSubgraphData(arActor, uiActive < 0xFFFFFFFF ? ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiActive).Identifier : FUN_1414a5bd0());
            }
            if (!ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucRefCount && !ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucActiveCount)
                FUN_140e8e280(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex, 1);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140e71580
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140e71700
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140e71700 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// (layout from the 2019 PC symbols)
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;   // 0x0
};

// One sub-graph idle manager root a middle-high process keeps; only the members used here are modelled.
struct SubGraphIdleRootData
{
    SubgraphIdentifier Identifier;   // 0x00
    void*              unk08;
    unsigned char      ucRefCount;   // 0x10 (name reasoned)
    bool               bKeep;        // 0x11 (name reasoned)
};

// The middle-high process data; only the array used here is modelled.
class MiddleHighProcessData
{
public:
    char unk000[0x268];
    BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> SubGraphIdleManagerRootsA;   // 0x268 (name reasoned)
};

// `anonymous namespace'::CompareSubGraphIdleRootDataByID: whether the root has the identifier. Its body is carried
// under its address: RemoveSubGraphIdleManagerRoot's code depends on it being known.
bool FUN_140e86160(const SubGraphIdleRootData& arData, const SubgraphIdentifier& arIdentifier)
{
    return arData.Identifier.ulIdentifier == arIdentifier.ulIdentifier;
}

// BSTArray<SubGraphIdleRootData>::Remove (the shared array template does not declare it yet).
void FUN_140e8e280(BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex, unsigned int auiCount);

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// The item at an index (the array's inline accessor).
template <class T, class A>
inline T& ItemAt(BSTArray<T, A>& arArray, unsigned int auiIndex)
{
    return static_cast<T*>(arArray.QBuffer())[auiIndex];
}

class AIProcess
{
public:
    bool RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier& arIdentifier);

    void*                  pMiddleLow;    // 0x00
    MiddleHighProcessData* pMiddleHigh;   // 0x08
};

// src: PC_PDB_2019 0x140e71700
bool AIProcess::RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier& arIdentifier)
{
    bool bRemoved = false;
    if (pMiddleHigh)
    {
        const unsigned int uiIndex = FindIndexInArray(pMiddleHigh->SubGraphIdleManagerRootsA, &FUN_140e86160, arIdentifier);
        if (uiIndex < pMiddleHigh->SubGraphIdleManagerRootsA.size)
        {
            --ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucRefCount;
            if (!ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucRefCount &&
                !ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).bKeep)
                FUN_140e8e280(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace f4m_140e71700
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
