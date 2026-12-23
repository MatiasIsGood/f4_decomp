// src/f4staging/f4blk_141710000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141710dc0
namespace f4m_141710dc0 {
// src: PC_PDB_2019 0x141710dc0
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

inline bool operator==(const SubgraphHandle& arLeft, const SubgraphHandle& arRight)
{
    return arLeft.ulHandle == arRight.ulHandle;
}

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_HIGH = 2
};

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& arOutCRC, unsigned __int64 aKey, unsigned int aSeed);
}

// src: PC_PDB_2019 0x141ca4bd0
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    unsigned int IncRefCount() { return _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            delete this;
        return uiCount;
    }

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long iRefCount;
    uint32_t unk34;
    bool bPausable;
};

// src: PC_PDB_2019 0x141713200
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    void* pQueuedHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> unk160;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> unk178;
    BSFixedString unk190;
    uint64_t unk198;
    unsigned __int16 usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;
    bool unk1A4;
};

template <>
class NiPointer<BSSubBehaviorGraphSingletonData>
{
public:
    NiPointer(BSSubBehaviorGraphSingletonData* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }

    NiPointer(const NiPointer& arOther)
    {
        m_pObject = arOther.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        BSSubBehaviorGraphSingletonData* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    NiPointer& operator=(BSSubBehaviorGraphSingletonData* apObject)
    {
        BSSubBehaviorGraphSingletonData* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    BSSubBehaviorGraphSingletonData* operator->() const { return m_pObject; }

    BSSubBehaviorGraphSingletonData* m_pObject;
};

// src: PC_PDB_2019 0x142dc1fc8
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask : public IOTask
{
public:
    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(const NiPointer<BSSubBehaviorGraphSingletonData>& arData);

    virtual ~BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask();

    NiPointer<BSSubBehaviorGraphSingletonData> spDataToDelete;
};

template <>
class NiPointer<BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask>
{
public:
    NiPointer(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* m_pObject;
};

namespace
{
// src: PC_PDB_2019 0x141711380
void AddSubBehaviorGraphSingletonDataToQueue(NiPointer<BSSubBehaviorGraphSingletonData> apData);
}

// src: PC_PDB_2019 0x141ca3220, 0x141ca3420
class IOManager
{
public:
    bool AddTask(IOTask* apTask);
    void CancelTask(IOTask* apTask, void* apUserData);
};

extern "C"
{
extern IOManager* DAT_145fff088;
}

template <class K, class V>
struct BSTDefaultScatterTable
{
    struct Entry
    {
        K Key;
        V Value;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t unk20;
    Entry* pTable;
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits::table_type
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;
    typedef typename Traits::table_type::Entry Entry;

    // src: PC_PDB_2019 0x141716e50
    bool Remove(const K& arKey);
};

template <>
class BSTArray<unsigned char, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x141714fc0
    unsigned int Add(const unsigned char& arItem);
};

// src: PC_PDB_2019 0x141710dc0
class BSSubBehaviorGraphSingleton
    : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandleC);

private:
    typedef BSTHashMapBase<BSTHashMapTraits<
        SubgraphHandle,
        NiPointer<BSSubBehaviorGraphSingletonData>,
        BSTDefaultScatterTable<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData> > > >
        MapType;

    bool FindData(unsigned int uiHash, const SubgraphHandle& arKey, NiPointer<BSSubBehaviorGraphSingletonData>& arValue);

    MapType SubBehaviorMap;
    BSTArray<unsigned char, BSTArrayHeapAllocator> SubBehaviorIDSetA;
    BSSpinLock InternalsLock;
};

void BSSubBehaviorGraphSingleton::RemoveSubGraph(const SubgraphHandle& arHandleC)
{
    BSAutoLock<BSSpinLock> autoLock(InternalsLock);

    // Q14: folded branch before first read of arHandleC keeps arHandleC$ reserved for rbp spill
    bool bSkip = false;
    if (bSkip)
        return;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, arHandleC.ulHandle, 0);

    NiPointer<BSSubBehaviorGraphSingletonData> spData;
    bool bFoundEntry = FindData(uiHash, arHandleC, spData);
    if (bFoundEntry)
    {
        if (spData.m_pObject != nullptr)
        {
            if (--spData->usUseCount == 0)
            {
                if (!spData->bFinishedLoading)
                    DAT_145fff088->CancelTask(spData.m_pObject, nullptr);

                SubBehaviorMap.Remove(arHandleC);
                SubBehaviorIDSetA.Add(spData->ucID);

                if (DAT_145fff088 != nullptr)
                {
                    NiPointer<BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask> spTask(
                        new BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(spData));
                    DAT_145fff088->AddTask(spTask.m_pObject);
                }
                else
                {
                    AddSubBehaviorGraphSingletonDataToQueue(spData.m_pObject);
                }
            }
        }
    }
}

inline bool BSSubBehaviorGraphSingleton::FindData(
    unsigned int uiHash,
    const SubgraphHandle& arKey,
    NiPointer<BSSubBehaviorGraphSingletonData>& arValue)
{
    MapType::Entry* pEntry = nullptr;
    MapType::Entry* pTable = SubBehaviorMap.pTable;
    if (pTable != nullptr)
    {
        MapType::Entry* pCandidate = &pTable[uiHash & (SubBehaviorMap.uiSize - 1)];
        if (pCandidate != nullptr && pCandidate->pNext != nullptr)
        {
            do
            {
                if (pCandidate->Key == arKey)
                {
                    pEntry = pCandidate;
                    break;
                }
                pCandidate = pCandidate->pNext;
            } while (pCandidate != nullptr && pCandidate != SubBehaviorMap.pTerminator);
        }
    }
    bool bFoundEntry = (pEntry != nullptr);
    if (bFoundEntry)
        arValue = pEntry->Value.m_pObject;
    return bFoundEntry;
}

inline BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(
    const NiPointer<BSSubBehaviorGraphSingletonData>& arData)
    : IOTask(IO_TASK_PRIORITY_HIGH, true)
    , spDataToDelete(arData)
{
    // Q14: the game re-stores the member after the copy constructor's refcount increment
    spDataToDelete.m_pObject = arData.m_pObject;
}
}   // namespace f4m_141710dc0

// @f4 0x141710fa0
namespace f4m_141710fa0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_INVALID = 7
};

// src: PC_PDB_2019 (IOTask: vtable, the scheduling key at 0x08, the count at 0x30)
class IOTask
{
public:
    virtual ~IOTask();
    virtual void GetDescription();
    virtual void Process();
    virtual void Run() = 0;
    virtual void Cancel();
    virtual void PostProcess();
    virtual void PostProcess2();
    virtual void Requeue(IO_TASK_PRIORITY aePriority);   // slot 7

    // The priority is the top byte of the scheduling key.
    IO_TASK_PRIORITY GetPriority() const { return static_cast<IO_TASK_PRIORITY>(iKey >> 56); }

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    long iRefCount;                     // 0x30
    int eState;                         // 0x34
    bool bPausable;                     // 0x38
};

template <class T>
struct ArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};

// src: PC_PDB_2019 (SharedBehaviorGraphData)
struct SharedBehaviorGraphData
{
    // Only the layout of the embedded containers is needed here.
    struct MapStorage
    {
        unsigned __int64 allocator;
        unsigned int reserved, capacity, freeCount, lastFree;
        void* sentinel;
        unsigned __int64 allocatorState;
        void* entries;
    };
    MapStorage AnimationBindingMap;
    MapStorage mNameToEventID;
    MapStorage mNameToVariableID;
    MapStorage mNameToCharacterPropertyID;
    class hkbBehaviorGraph* pRootSubGraph;
    unsigned char LoadedSubBehaviorA[0x18];
    MapStorage StateMachineTemplateMap;
    class BShkbGlobalTransitionData* spGlobalTransitionData;
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData)
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    SharedBehaviorGraphData SharedData;   // 0x40
    class QueuedSubBehaviorHandles* spSubBehaviorHandles;
    ArrayLayout<BSFixedString> LoadedBehaviorFileA;
    ArrayLayout<BSFixedString> AnimationPathA;
    const BSFixedString GraphNameC;
    const unsigned __int64 IdentifierC;
    unsigned short usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;                // 0x1a3
    bool bFoundSubgraphFilenames;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            m_pObject = arOther.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTScatterTableDefaultKVStorage>)
struct SubBehaviorEntry
{
    SubgraphHandle key;                              // 0x00
    NiPointer<BSSubBehaviorGraphSingletonData> value;   // 0x08
    SubBehaviorEntry* pNext;                         // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableKernel: the capacity at 0x04, the sentinel at 0x10)
class SubBehaviorKernel
{
public:
    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::GetAt<NiPointer<BSSubBehaviorGraphSingletonData> >, kept copy 0x141711ef0)
    bool GetAt(const SubBehaviorEntry* apTable, unsigned int auiHashValue, const SubgraphHandle& aKey,
        NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const
    {
        const SubBehaviorEntry* pFound = 0;
        if (apTable)
        {
            const SubBehaviorEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                const SubgraphHandle key = aKey; // Q14: Copy the search key once before walking the chain.
                do
                {
                    if (pEntry->key.ulHandle == key.ulHandle)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;                // 0x00
    unsigned int uiCapacity;             // 0x04
    unsigned int uiFree;                 // 0x08
    unsigned int uiLastFree;             // 0x0c
    SubBehaviorEntry* pSentinel;         // 0x10
};

// src: PC_PDB_2019 (BSTHashMap<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTDefaultScatterTable>)
class SubBehaviorMap
{
public:
    bool GetAt(const SubgraphHandle& aKey, NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.ulHandle, 0);
        return kKernel.GetAt(pEntries, uiHash, aKey, aValue);
    }

    unsigned __int64 uiPad00;            // 0x00
    SubBehaviorKernel kKernel;           // 0x08
    unsigned __int64 uiAllocatorPad;     // 0x20
    SubBehaviorEntry* pEntries;          // 0x28
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingleton)
class BSSubBehaviorGraphSingleton
{
public:
    const SharedBehaviorGraphData* GetDataIfLoaded(const SubgraphHandle& arHandleC, const IO_TASK_PRIORITY& arePriorityC) const;

    unsigned __int64 uiSingletonPad;     // 0x00
    SubBehaviorMap SubBehaviorMap;       // 0x08
    ArrayLayout<unsigned char> ucIDSetA;
    mutable BSSpinLock InternalsLock;    // 0x50
};

// src: PC_PDB_2019 0x141710fa0
const SharedBehaviorGraphData* BSSubBehaviorGraphSingleton::GetDataIfLoaded(const SubgraphHandle& arHandleC,
    const IO_TASK_PRIORITY& arePriorityC) const
{
    const SharedBehaviorGraphData* pData = 0;
    BSAutoLock<BSSpinLock> kLock(InternalsLock);
    NiPointer<BSSubBehaviorGraphSingletonData> spData;
    if (SubBehaviorMap.GetAt(arHandleC, spData))
    {
        // Q14: Select the loaded data or null before checking priority.
        pData = spData && spData->bFinishedLoading ? &spData->SharedData : 0;
        if (!pData && spData && arePriorityC != IO_TASK_PRIORITY_INVALID && spData->GetPriority() > arePriorityC)
            spData->Requeue(arePriorityC);
    }
    return pData;
}
}   // namespace f4m_141710fa0
