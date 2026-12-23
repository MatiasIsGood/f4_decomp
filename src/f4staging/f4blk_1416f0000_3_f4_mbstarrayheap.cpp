// src/f4staging/f4blk_1416f0000_3_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "havok_base.h"

// @f4 0x1416f3a80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416f3a80 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hkbStateMachine;
class hkbBehaviorGraph;
enum IO_TASK_PRIORITY {};

// (layout from the 2019 PC symbols)
struct SubgraphHandle
{
    unsigned __int64 ulHandle;   // 0x0
};

namespace
{
// One sub-graph swap entry (0x48 bytes); only the members used here are modelled, and their names are reasoned.
struct BehaviorGraphSwapData
{
    SubgraphHandle Handle;        // 0x00
    void*          pSharedData;   // 0x08: set once the sub-graph's shared data is set up
    char           unk10[0x38];
};
}

// A graph's swapped-in sub-graphs; only the members used here are modelled, and their names are reasoned.
struct BShkbAnimationGraphSwapData
{
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SwapDataA;   // 0x00
    hkRefPtr<hkbStateMachine>                              spRoot;      // 0x18
    hkRefPtr<hkbBehaviorGraph>                             spGraph;     // 0x20
    BSSpinLock*                                            pLock;       // 0x28
};

// Only the swap data pointer is modelled (layout from the 2019 PC symbols).
class BShkbAnimationGraph
{
public:
    char                         unk000[0x3A0];
    BShkbAnimationGraphSwapData* pSwapData;   // 0x3A0
};

namespace
{
// `anonymous namespace'::BehaviorGraphSwapDataIdentifierComparisonFunctor: whether the entry has the handle. Its
// body is carried under its address: the caller's code depends on it being known.
bool FUN_1416f5420(const BehaviorGraphSwapData& arData, const SubgraphHandle& arHandle)
{
    return arData.Handle.ulHandle == arHandle.ulHandle;
}

bool RetrieveAndSetupSharedData(const BShkbAnimationGraph& arGraph, int aiIndex, BehaviorGraphSwapData& arData, hkbStateMachine* apRoot, hkbBehaviorGraph* apGraph, const IO_TASK_PRIORITY& arePriority);
void RelinkGlobalTransitions(const BShkbAnimationGraph& arGraph, const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arSwapDataA, hkRefPtr<hkbStateMachine>& arspRoot);
}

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

class BSBehaviorGraphSwapSingleton
{
public:
    enum SubGraphLoadedResponse
    {
        SGLR_NOT_FOUND,   // the names are reasoned
        SGLR_LOADING,
        SGLR_LOADED
    };

    SubGraphLoadedResponse IsSubGraphLoaded(BShkbAnimationGraph& arAnimationGraphC, const SubgraphHandle& arHandleC, const IO_TASK_PRIORITY& arePriorityC) const;
};

// src: PC_PDB_2019 0x1416f3a80
BSBehaviorGraphSwapSingleton::SubGraphLoadedResponse BSBehaviorGraphSwapSingleton::IsSubGraphLoaded(BShkbAnimationGraph& arAnimationGraphC, const SubgraphHandle& arHandleC, const IO_TASK_PRIORITY& arePriorityC) const
{
    SubGraphLoadedResponse eResult = SGLR_NOT_FOUND;
    BShkbAnimationGraphSwapData* pSwapData = arAnimationGraphC.pSwapData;
    if (pSwapData)
    {
        BSAutoLock<BSSpinLock> lock(*pSwapData->pLock);
        const unsigned int uiIndex = FindIndexInArray(pSwapData->SwapDataA, &FUN_1416f5420, arHandleC);
        if (uiIndex != 0xFFFFFFFF)
        {
            if (!ItemAt(pSwapData->SwapDataA, uiIndex).pSharedData)
            {
                if (RetrieveAndSetupSharedData(arAnimationGraphC, uiIndex + 1, ItemAt(pSwapData->SwapDataA, uiIndex), pSwapData->spRoot, pSwapData->spGraph, arePriorityC))
                    RelinkGlobalTransitions(arAnimationGraphC, pSwapData->SwapDataA, pSwapData->spRoot);
            }
            eResult = ItemAt(pSwapData->SwapDataA, uiIndex).pSharedData ? SGLR_LOADED : SGLR_LOADING;
        }
    }
    return eResult;
}
}   // namespace f4m_1416f3a80
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f3bc0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416f3bc0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1416f3bc0 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: QSize and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (struct, the handle member)
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

// src: PDB 1.10.155 (struct, the identifier member)
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

struct BShkbAnimationGraphSwapData;
class BShkbAnimationGraph;
class hkbBehaviorGraph;
class hkbStateMachine;
struct SharedBehaviorGraphData;

namespace
{
    // src: PDB 1.10.155 (struct, the members at their offsets)
    struct BehaviorGraphSwapData
    {
        SubgraphHandle SubgraphHandle;
        const SharedBehaviorGraphData* pSharedData;
        uint8_t unknown010[0x30];
        unsigned char ucUseCount;
        bool bWaitingForRemove;
    };

    // `anonymous namespace'::BehaviorGraphSwapDataIdentifierComparisonFunctor (src: PDB 1.10.155): the shared map has no name
    // at this address.
    bool FUN_1416f5420(const BehaviorGraphSwapData& arSwapData, const SubgraphHandle& arHandle);

    // src: PC_PDB_2019 0x1416f5450
    unsigned int TryRemoveBehaviorGraphSwap(const BShkbAnimationGraph& arAnimationGraph, BShkbAnimationGraphSwapData& arSwapData, unsigned int auiIndex);

    // src: PC_PDB_2019 0x1416f56f0
    void RelinkGlobalTransitions(const BShkbAnimationGraph& arAnimationGraphC, const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                                 hkRefPtr<hkbStateMachine>& aspStateMachineClone);
}

// src: PDB 1.10.155 (struct, the members at their offsets)
struct BShkbAnimationGraphSwapData
{
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;
    BSSpinLock& rInstanceDataLock;
};

// src: PDB 1.10.155 (class, the members at their offsets)
class BShkbAnimationGraph
{
public:
    BShkbAnimationGraphSwapData*& QSwapData() { return pSwapData; }

    uint8_t unknown000[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
    uint8_t unknown3a8[0x22];
    bool bQueuedRelinkGlobalTransitions;
};

// src: PC_PDB_2019 0x141710dc0 (RemoveSubGraph); src: PDB 1.10.155 (class)
class BSSubBehaviorGraphSingleton
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandle);
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// loads where the code calls QInstance().
extern BSSubBehaviorGraphSingleton* DAT_145b03590;

class BSBehaviorGraphSwapSingleton;

namespace BSBehaviorGraphSwapUtils
{
    // src: PC_PDB_2019 0x1416fce30
    bool ConvertFromSubGraphHandleToID(const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier);
}

// src: PDB 1.10.155 (class BSBehaviorGraphSwapSingleton: the member ReleaseSubGraph with its parameters; the bases, the size 0x18 and the rest of the layout are left out)
class BSBehaviorGraphSwapSingleton
{
public:
    // src: PC_PDB_2019 0x1416f3bc0
    bool ReleaseSubGraph(BShkbAnimationGraph& arAnimationGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier, const bool abShouldPerformRelinkC);
};

// ours: the first index whose entry the predicate accepts, or the all-ones sentinel when none does: the array search the caller
// inlines, calling the predicate through a copy of the function pointer.
template <class TArrayItem, class TArrayAllocator, class TSearchKey>
inline unsigned int FindIndexInArray(BSTArray<TArrayItem, TArrayAllocator>& arArray, bool (*apFunc)(const TArrayItem&, const TSearchKey&), const TSearchKey& arKey)
{
    bool (*pFunc)(const TArrayItem&, const TSearchKey&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.QSize();
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(arArray[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

bool BSBehaviorGraphSwapSingleton::ReleaseSubGraph(BShkbAnimationGraph& arAnimationGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier,
                                                   const bool abShouldPerformRelinkC)
{
    bool bRemovedSwap = false; // whether the entry was removed from the swap array, read after the lock scope by the relink handling (the PDB lists no such local)
    bool bFound = false; // Q14: whether an entry matched the handle, kept for the bytes (the PDB lists no such local); declared inside the swap-data block it is 393 B with a tail jump, at function scope 387 B
    BShkbAnimationGraphSwapData* pSwapData = arAnimationGraph.QSwapData();
    if (pSwapData)
    {
        {
            BSAutoLock<BSSpinLock> lock(pSwapData->rInstanceDataLock);
            const unsigned int uiIndex = FindIndexInArray(pSwapData->SubBehaviorA, &FUN_1416f5420, arHandle);
            if (uiIndex != 0xFFFFFFFF)
            {
                bFound = true;
                --pSwapData->SubBehaviorA[uiIndex].ucUseCount;
                if (!pSwapData->SubBehaviorA[uiIndex].ucUseCount)
                {
                    pSwapData->SubBehaviorA[uiIndex].bWaitingForRemove = true;
                    TryRemoveBehaviorGraphSwap(arAnimationGraph, *pSwapData, uiIndex);
                    bRemovedSwap = true;
                }
                else
                {
                    DAT_145b03590->RemoveSubGraph(pSwapData->SubBehaviorA[uiIndex].SubgraphHandle);
                }
            }
        }
        if (bRemovedSwap)
        {
            if (abShouldPerformRelinkC)
            {
                BSAutoLock<BSSpinLock> lock(pSwapData->rInstanceDataLock);
                RelinkGlobalTransitions(arAnimationGraph, pSwapData->SubBehaviorA, pSwapData->spSwapStateMachineClone);
            }
            else
            {
                arAnimationGraph.bQueuedRelinkGlobalTransitions = true;
            }
        }
    }
    return bFound ? static_cast<unsigned char>(BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(arHandle, arIdentifier)) : false;
}
}   // namespace f4m_1416f3bc0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f3ed0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416f3ed0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* apString);
    ~BSFixedString();

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitial = 0);
}

template <class T, uint32_t N>
class FixedLengthMemoryManagementPol {
public:
    T m_buffer[N];
};

template <class T, uint32_t N, template <class, uint32_t> class Allocator>
class BSStringT : public Allocator<T, N> {
public:
    BSStringT() : m_data(0), m_size(0), m_max(0) {}
    ~BSStringT() { m_data = 0; }

    bool Set(const char* apText, size_t auiMaxLen = 0);

    const char* c_str() const { return m_data ? m_data : ""; }
    operator const char*() const { return c_str(); }

    T* m_data;
    uint16_t m_size;
    uint16_t m_max;
};

template <uint32_t N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
public:
    BSStaticStringT() {}
    explicit BSStaticStringT(const char* apText) { this->Set(apText, 0); }
};

namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arDir, BSStaticStringT<260>& arFile);
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

template <class T, class Pred, class Alloc, class Key>
uint32_t FindInArray(const BSTArray<T, Alloc>& arArray, const Key& arKey, uint32_t auiStartIndex, Pred apPred) {
    const uint32_t count = arArray.size;
    uint32_t result = static_cast<uint32_t>(-1);
    for (uint32_t i = auiStartIndex; i < count && result == static_cast<uint32_t>(-1); ++i) {
        if (apPred(static_cast<const T*>(arArray.QBuffer())[i], arKey)) {
            result = i;
        }
    }
    return result;
}

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    void* m_binding;
    void* m_triggersData;
    int m_triggersSize;
    int m_triggersCapacityAndFlags;
    const char* m_name;
};

struct BSTSmartPointerHavokRefCount {
    static void Acquire(hkbAnimationBindingWithTriggers* apObj) {
        if (apObj) {
            apObj->addReference();
        }
    }
    static void Release(hkbAnimationBindingWithTriggers* apObj) {
        if (apObj) {
            apObj->removeReference();
        }
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pData(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pData(arOther.pData) {
        RefCountPolicy::Acquire(pData);
    }
    ~BSTSmartPointer() {
        RefCountPolicy::Release(pData);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        if (pData != arOther.pData) {
            if (pData) {
                RefCountPolicy::Release(pData);
            }
            pData = arOther.pData;
            if (pData) {
                RefCountPolicy::Acquire(pData);
            }
        }
        return *this;
    }

    T* get() const { return pData; }
    operator T*() const { return pData; }

    T* pData;
};

template <class Key, class Val>
struct ClipBindingEntry {
    Key key;
    Val value;
    ClipBindingEntry* next;
};

template <class Key, class Val>
class ClipBindingTable {
public:
    typedef ClipBindingEntry<Key, Val> Entry;

    const Entry* GetAt(const Entry* apEntries, uint32_t auiHash, const Key& arKey) const {
        const Entry* found = 0;
        if (apEntries) {
            const Entry* entry = &apEntries[auiHash & (capacity - 1)];
            if (entry && entry->next != 0) {
                do {
                    if (entry->key == arKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        return found;
    }

    bool GetAt(const Key& arKey, Val& arValue) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* entry = GetAt(pEntries, hash, arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

struct BehaviorGraphSwapSubData {
    void* unk00;
    ClipBindingTable<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> > clipBindings;
};

struct BehaviorGraphSwapData {
    uint64_t handle;
    BehaviorGraphSwapSubData* pSubData;
    uint64_t unk10[7];
};

bool FUN_1416f5430(const BehaviorGraphSwapData& arSwapData, unsigned __int64 auiRootSubGraph);

struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> swapDataA;
    void* pSwapStateMachine;
    void* pUnk20;
    BSSpinLock* pLock;
};

class BSIRagdollDriver {
public:
    void* vftable;
};

class BSIntrusiveRefCounted {
public:
    uint64_t m_refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;
class hkbEventPayload;

class hkbCharacterStub {
public:
    uint64_t fields[27];
};

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
public:
    hkbCharacterStub CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    uint64_t LoadedEventPayloadA[3];
    uint64_t iStateQueueA[5];
    uint64_t SpeedContourQueueA[5];
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    uint64_t ProjectHandle;
    void* pProjectDBData;
    void* sphkbBehaviorGraph;
    uint64_t uiHolderID;
    void* spSkeletonRoot;
    void* pOutput;
    void* pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
};

class IBehaviorGraphSwapSingleton {
public:
    void* vftable;
};

class IBehaviorGraphSymbolSwapSingleton {
public:
    void* vftable;
};

template <class T>
class BSTSingletonSDMOpStaticBuffer {};

template <class T, template <class> class Alloc>
class BSTSingletonSDM : public Alloc<T> {
public:
    uint64_t sdmPad;
};

class BSBehaviorGraphSwapSingleton :
    public IBehaviorGraphSwapSingleton,
    public IBehaviorGraphSymbolSwapSingleton,
    public BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    hkbAnimationBindingWithTriggers* GetClipGeneratorBinding(
        BShkbAnimationGraph& arAnimationGraph,
        unsigned __int64 auiRootSubGraph,
        char const* apAnimationName);
};

// src: PC_PDB_2019 0x1416f3ed0
hkbAnimationBindingWithTriggers* BSBehaviorGraphSwapSingleton::GetClipGeneratorBinding(
    BShkbAnimationGraph& arAnimationGraph,
    unsigned __int64 auiRootSubGraph,
    char const* apAnimationName) {
    BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> result;
    BShkbAnimationGraphSwapData* swapData = arAnimationGraph.pSwapData;
    if (swapData) {
        BSAutoLock<BSSpinLock> lock(*swapData->pLock);
        uint32_t idx = FindInArray(swapData->swapDataA, auiRootSubGraph, 0, FUN_1416f5430);
        if (idx != static_cast<uint32_t>(-1)) {
            BSStaticStringT<260> animationPath;
            BSStaticStringT<260> animationFile;
            animationFile.Set(apAnimationName, 0);
            FilePathUtilities::SplitPath(animationFile, animationPath, animationFile);
            FilePathUtilities::SplitExt(animationFile, animationFile, animationPath);
            BSFixedString animationName(animationFile);
            static_cast<const BehaviorGraphSwapData*>(swapData->swapDataA.QBuffer())[idx].pSubData->clipBindings.GetAt(animationName, result);
        }
    }
    return result;
}
}   // namespace f4m_1416f3ed0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
