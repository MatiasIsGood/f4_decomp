// src/f4staging/f4blk_141710000_6_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x1417160e0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1417160e0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;               // 10
    hkArray<hkStringPtr> m_attributeNames;           // 20
    hkArray<hkStringPtr> m_variableNames;            // 30
    hkArray<hkStringPtr> m_characterPropertyNames;   // 40
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 68
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    class GlobalTransitionData : public hkReferencedObject
    {
    };

    const char* getName() const { return m_name.cString(); }
    void initializeGlobalTransitionData();
    void setGlobalTransitionData(GlobalTransitionData* apData);

    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    hkUlong m_userData;     // 30
    hkStringPtr m_name;     // 38
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    hkRefPtr<hkbBehaviorGraphData> m_data;   // c8
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;   // e8
};

// Q14: the engine's smart pointer over a Havok reference count
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->removeReference();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Acquire(arOther.pPtr);
            if (pOld)
                pOld->removeReference();
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Acquire(apPtr);
            if (pOld)
                pOld->removeReference();
        }
        return *this;
    }
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->addReference();
        return apPtr;
    }    operator T*() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

struct NoOpPreviousValueFunctor
{
};

struct NameToIDEntry
{
    BSFixedString key;
    int value;
    NameToIDEntry* pNext;
};

// Q14: the name-to-index scatter table with its inline insert loop and kernel entry points
class NameToIDTable
{
public:
    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    bool FUN_14170a7b0(NameToIDEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, const int& arValue,
        NoOpPreviousValueFunctor& arFunctor);
    void FUN_14170e690();
    NameToIDEntry* GetNewEntry(NameToIDEntry* apIdeal);

    __forceinline void Insert(const BSFixedString& arKey, const int& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!FUN_14170a7b0(pEntries, uiHash, arKey, arValue, kFunctor))
            FUN_14170e690();
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    NameToIDEntry* pSentinel;
    unsigned __int64 uiAllocatorPad;
    NameToIDEntry* pEntries;
};

// Q14: same-unit body of the table's insert (the kernel's SetAt): it only reads the key and the value it is given
bool NameToIDTable::FUN_14170a7b0(NameToIDEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey,
    const int& arValue, NoOpPreviousValueFunctor&)
{
    if (!apEntries)
        return false;
    NameToIDEntry* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
    if (!pIdeal->pNext)
    {
        NameToIDEntry* pEnd = pSentinel;
        new (&pIdeal->key) BSFixedString(arKey);
        pIdeal->value = arValue;
        pIdeal->pNext = pEnd;
        --uiFree;
        return true;
    }
    for (NameToIDEntry* pEntry = pIdeal; pEntry != pSentinel; pEntry = pEntry->pNext)
    {
        if (pEntry->key.pData == arKey.pData)
        {
            pEntry->value = arValue;
            return true;
        }
    }
    NameToIDEntry* pFree = GetNewEntry(pIdeal);
    if (!pFree)
        return false;
    NameToIDEntry* pHome = &apEntries[Hash(pIdeal->key) & (uiCapacity - 1)];
    if (pHome == pIdeal)
    {
        NameToIDEntry* pNext = pIdeal->pNext;
        new (&pFree->key) BSFixedString(arKey);
        pFree->value = arValue;
        pFree->pNext = pNext;
        pIdeal->pNext = pFree;
    }
    else
    {
        NameToIDEntry* pPrev = pHome;
        while (pPrev->pNext != pIdeal)
            pPrev = pPrev->pNext;
        memcpy(pFree, pIdeal, sizeof(NameToIDEntry));
        pPrev->pNext = pFree;
        NameToIDEntry* pEnd = pSentinel;
        new (&pIdeal->key) BSFixedString(arKey);
        pIdeal->value = arValue;
        pIdeal->pNext = pEnd;
    }
    return true;
}
class NameToIDMap
{
public:
    unsigned __int64 unk00;
    NameToIDTable kTable;
};

struct AnimationEntry
{
    BSFixedString key;
    BSTSmartPointer<hkbAnimationBindingWithTriggers> value;
    AnimationEntry* pNext;
};

// Q14: the scatter table's iterator
class AnimationIterator
{
public:
    AnimationIterator(AnimationEntry* apEntries, unsigned int auiCapacity)
    {
        AnimationEntry* pFirst = 0;
        AnimationEntry* pBound = 0;
        if (apEntries)
        {
            pBound = apEntries + auiCapacity;
            pFirst = apEntries;
            while (IsEmpty(pFirst, pBound))
                ++pFirst;
        }
        pEntry = pFirst;
        pEnd = pBound;
    }
    AnimationIterator(AnimationEntry* apEnd) : pEntry(apEnd), pEnd(apEnd) {}
    AnimationIterator(const AnimationIterator& arOther) : pEntry(arOther.pEntry), pEnd(arOther.pEnd) {}
    static bool IsEmpty(const AnimationEntry* apEntry, const AnimationEntry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    AnimationIterator& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }
    bool operator!=(const AnimationIterator& arOther) const { return pEntry != arOther.pEntry; }
    AnimationEntry* operator->() const { return pEntry; }

    AnimationEntry* pEntry;
    AnimationEntry* pEnd;
};
class AnimationMap
{
public:
    AnimationIterator begin() { return AnimationIterator(pEntries, uiCapacity); }
    AnimationIterator end() { return AnimationIterator(pEntries ? pEntries + uiCapacity : 0); }

    unsigned __int64 unk00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    unsigned __int64 uiAllocatorPad;
    AnimationEntry* pEntries;
};
class StateMachineTemplateMap
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
};

struct LoadedBehavior
{
    hkbBehaviorGraph* pGraph;
};

// Q14: the small array with one inline element
class LoadedBehaviorArray
{
public:
    LoadedBehavior* QBuffer() { return uiUsingInternalBuffer ? reinterpret_cast<LoadedBehavior*>(Buffer.InternalA) : Buffer.pExternal; }
    LoadedBehavior& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned int GetSize() const { return uiSize; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        LoadedBehavior* pExternal;
    } Buffer;
    unsigned int uiSize;
};

struct SubgraphIdentifier
{
    unsigned __int64 uiValue;
};

class AnimationSpeedInformation;

void FUN_141717930(LoadedBehaviorArray& arBehaviors);   // UniqueBehaviorServer::GetUniqueBehaviors
void FUN_1417039f0(hkbBehaviorGraph& arGraph, const LoadedBehaviorArray& arBehaviors, unsigned char aucID);   // BShkbUtils::LinkSubBehavior
const AnimationSpeedInformation* FUN_14164af10(const SubgraphIdentifier& arID);   // GetSpeedInformationForSubgraph
void FUN_141883f70(hkbBehaviorGraph& arGraph, const AnimationSpeedInformation& arInfo);   // SetupGraphForSpeedInformation
void FUN_1417060b0(hkbBehaviorGraph& arNode, StateMachineTemplateMap& arMap);   // BShkbUtils::SetupStateMachineTemplateMap
void FUN_141705430(const NameToIDMap& arEventMap, hkbAnimationBindingWithTriggers& arBinding, const char* apAnimationName,
    const char* apGraphName);   // BShkbUtils::ConvertAnimationAnnotations

struct SharedBehaviorGraphData
{
    AnimationMap AnimationBindingMap;                                    // 00
    NameToIDMap EventNameToIDMap;                                        // 30
    NameToIDMap VariableNameToIDMap;                                     // 60
    NameToIDMap CharacterPropertyNameToIDMap;                            // 90
    hkbBehaviorGraph* pRootGraph;                                        // c0
    LoadedBehaviorArray LoadedSubBehaviors;                              // c8
    StateMachineTemplateMap StateMachineTemplates;                       // e0
    BSTSmartPointer<hkbBehaviorGraph::GlobalTransitionData> spGlobalTransitionData;   // 110
};

class BSSubBehaviorGraphSingletonData
{
public:
    void OnLoadFinished();

    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    SharedBehaviorGraphData SharedData;            // 40
    void* spSubBehaviorHandles;                    // 158
    void* LoadedBehaviorFileData;                  // 160
    unsigned int uiLoadedBehaviorFileCapacity;     // 168
    unsigned int uiLoadedBehaviorFilePad;          // 16c
    unsigned int uiLoadedBehaviorFileCount;        // 170
    unsigned int uiLoadedBehaviorFilePad2;         // 174
    void* AnimationPathData;                       // 178
    unsigned int uiAnimationPathCapacity;          // 180
    unsigned int uiAnimationPathPad;               // 184
    unsigned int uiAnimationPathCount;             // 188
    unsigned int uiAnimationPathPad2;              // 18c
    const BSFixedString GraphNameC;                // 190
    const SubgraphIdentifier IdentifierC;          // 198
    unsigned short usUseCount;                     // 1a0
    unsigned char ucID;                            // 1a2
    bool bFinishedLoading;                         // 1a3
    bool bFoundSubgraphFilenames;                  // 1a4
};

// src: PC_PDB_2019 0x1417160e0
void BSSubBehaviorGraphSingletonData::OnLoadFinished()
{
    FUN_141717930(SharedData.LoadedSubBehaviors);
    if (SharedData.LoadedSubBehaviors.GetSize() > 0)
        SharedData.pRootGraph = SharedData.LoadedSubBehaviors[0].pGraph;

    if (SharedData.pRootGraph)
    {
        for (unsigned int i = 0; i < SharedData.LoadedSubBehaviors.GetSize(); ++i)
        {
            if (SharedData.LoadedSubBehaviors[i].pGraph)
                SharedData.LoadedSubBehaviors[i].pGraph->m_userData = (hkUlong)SharedData.pRootGraph;
        }
        FUN_1417039f0(*SharedData.pRootGraph, SharedData.LoadedSubBehaviors, ucID);

        const AnimationSpeedInformation* pSpeedInfo = FUN_14164af10(IdentifierC);
        if (pSpeedInfo)
            FUN_141883f70(*SharedData.pRootGraph, *pSpeedInfo);

        hkbBehaviorGraphStringData* pStringData =
            SharedData.pRootGraph->m_data ? SharedData.pRootGraph->m_data->m_stringData.val() : 0;

        for (int iEvent = 0; pStringData && iEvent < pStringData->m_eventNames.getSize(); ++iEvent)
            SharedData.EventNameToIDMap.kTable.Insert(BSFixedString(pStringData->m_eventNames[iEvent].cString()), iEvent);
        for (int iVariable = 0; pStringData && iVariable < pStringData->m_variableNames.getSize(); ++iVariable)
            SharedData.VariableNameToIDMap.kTable.Insert(BSFixedString(pStringData->m_variableNames[iVariable].cString()), iVariable);
        for (int iProperty = 0; pStringData && iProperty < pStringData->m_characterPropertyNames.getSize(); ++iProperty)
            SharedData.CharacterPropertyNameToIDMap.kTable.Insert(
                BSFixedString(pStringData->m_characterPropertyNames[iProperty].cString()), iProperty);

        FUN_1417060b0(*SharedData.pRootGraph, SharedData.StateMachineTemplates);
        SharedData.pRootGraph->initializeGlobalTransitionData();
        SharedData.spGlobalTransitionData = SharedData.pRootGraph->m_globalTransitionData;
        SharedData.pRootGraph->setGlobalTransitionData(0);
    }

    BSFixedString animationName;
    BSTSmartPointer<hkbAnimationBindingWithTriggers> spBinding;
    for (AnimationIterator it = SharedData.AnimationBindingMap.begin(); it != SharedData.AnimationBindingMap.end(); ++it)
    {
        // Q14: the entry read through a reference to the iterator's position keeps that position in its stack slot
        AnimationEntry* const& pEntry = it.pEntry;
        if (pEntry)
        {
            animationName = pEntry->key;
            spBinding = pEntry->value;
        }
        if (spBinding)
        {
            // Q14: the empty-name literal (not hoisted out of the loop)
            const char* pGraphName = SharedData.pRootGraph ? SharedData.pRootGraph->getName() : "";
            FUN_141705430(SharedData.EventNameToIDMap, *spBinding, animationName.QString(), pGraphName);
        }
    }
    bFinishedLoading = true;
}
}   // namespace f4m_1417160e0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
