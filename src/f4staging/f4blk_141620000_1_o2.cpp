// src/f4staging/f4blk_141620000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141621380
namespace f4m_141621380 {
// src: PC_PDB_2019 0x141621380

class BSFixedString {
public:
    BSFixedString(const BSFixedString& src) throw();
    ~BSFixedString() throw();
    const char* data;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSScrapArray {
public:
    char pad00[8];
    T* m_data;
    char pad10[8];
    unsigned int m_count;
    char pad1c[4];
};

struct BSAnimationGraphEvent {
    void* type;
    BSFixedString name;
    BSFixedString argument;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& event);
    char pad[0x58];
};

class BShkbAnimationGraph {
private:
    void BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw();
    void* vptr;
    char pad08[0x68 - 8];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
    char padc0[0x380 - 0x68 - 0x58];
    void* type380;
};

void BShkbAnimationGraph::BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw()
{
    for (unsigned int i = 0; i < arEvents.m_count; ++i) {
        const BSTTuple<BSFixedString, BSFixedString>& tuple = arEvents.m_data[i];
        BSAnimationGraphEvent animEvent = { type380, tuple.first, tuple.second };
        eventSource.Notify(animEvent);
    }
}
}   // namespace f4m_141621380

// @f4 0x141621430
namespace f4m_141621430 {
// The server's unit declares these two globals.
extern unsigned __int64 DAT_145a58600;   // BSBehaviorGraphSwapSingleton* pinstanceS
extern unsigned DAT_1467347b4;           // _tls_index (DAT_146a8c9c0 comes from Setting.h)

class hkaSkeleton;
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    AutoMemContext() {}

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        const MEM_CONTEXT previous = static_cast<MEM_CONTEXT>(DAT_146a8c9c0); iOldMemContext = previous;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class hkbCharacterSetup;
class hkbBehaviorGraph;
class bhkWorld;
class BSFlattenedBoneRef;
class hkbPhysicsInterface;

// hkbCharacter: m_generatorOutput at 0x30, m_setup at 0x78, size 0xD8 (BoneMappingA follows at 0x2A0-0x1C8).
// src: PDB 1.10.155
class hkbCharacter
{
public:
    uint8_t pad00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    uint8_t pad38[0x78 - 0x38];
    void* m_setup;                            // 0x78  (hkRefPtr<hkbCharacterSetup>::m_pntr)
    uint8_t pad80[0xD8 - 0x80];
};

// hkbCharacterSetup: m_animationSkeleton at 0x20.  src: PDB 1.10.155
class hkbCharacterSetup
{
public:
    uint8_t pad00[0x20];
    void* m_animationSkeleton;                // 0x20  (hkRefPtr<hkaSkeleton const>::m_pntr)
};

// hkbBehaviorGraph: m_isActive at 0x1AA.  src: PDB 1.10.155
class hkbBehaviorGraph
{
public:
    uint8_t pad000[0x1AA];
    bool m_isActive;                          // 0x1AA
};

// bhkWorld: spBehaviorInterface at 0x30.  src: reasoned
class bhkWorld
{
public:
    uint8_t pad00[0x30];
    hkbPhysicsInterface* spBehaviorInterface; // 0x30
};

// The tracks block hkbGeneratorOutput points at: the pose track's header carries its data offset at 0x34.
// src: reasoned (disassembly)
struct GeneratorOutputTracks
{
    uint8_t pad00[0x34];
    short m_dataOffset;                       // 0x34: signed byte offset of the pose data in this block
};

// BSTTuple: the pair the event queue holds.  src: PC_PDB_2019 (decorated name)
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

// BSScrapArray<T>: a BSTArray on the scrap-heap allocator.  src: PC_PDB_2019 (decorated name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// ---------------------------------------------------------------------------------------------------------------
// BShkbAnimationGraph.  The vtable is BSIRagdollDriver's: IsPhysicsDrivenImpl sits at slot 19 (0x98).  Fields at
// their PC_PDB_2019 offsets.
// ---------------------------------------------------------------------------------------------------------------
class BShkbAnimationGraph
{
public:
    virtual ~BShkbAnimationGraph();           // slot 0
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual void vf09(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18();
    virtual bool IsPhysicsDrivenImpl() const;  // slot 19 -> 0x98

    uint8_t pad008[0x1C8 - 0x08];
    hkbCharacter CharacterInstance;                                  // 0x1C8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA; // 0x2A0
    uint8_t pad2B8[0x360 - 0x2B8];
    BSFixedString ProjectName;                                       // 0x360
    uint8_t pad368[0x378 - 0x368];
    hkbBehaviorGraph* sphkbBehaviorGraph;                            // 0x378
    uint8_t pad380[0x3B8 - 0x380];
    bhkWorld* pPhysicsWorld;                                         // 0x3B8
    unsigned short usNumBones;                                       // 0x3C0
    uint8_t pad3C2[0x3C6 - 0x3C2];
    bool bGenerate;                                                  // 0x3C6
    uint8_t pad3C7[0x3CA - 0x3C7];
    bool bQueuedRelinkGlobalTransitions;                              // 0x3CA

    void GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue);
};

// ---------------------------------------------------------------------------------------------------------------
// Callees (real names from the pack's callee_names).
// ---------------------------------------------------------------------------------------------------------------
void FUN_14161cb60();   // BShkbAnimationGraph::GenerateHavokBones
void FUN_14161d9a0(BShkbAnimationGraph* apThis, unsigned short ausNumBones, void* apDeferredMove);   // BShkbAnimationGraph::InterpPose
void FUN_14161e580(BShkbAnimationGraph* apThis, hkbContext* apContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue);   // BShkbAnimationGraph::UseContextEventQueue
void FUN_1416f4250(void* apSingleton, BShkbAnimationGraph* apThis);   // BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink
void FUN_141704940(const hkQsTransformf* apPose, BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>* arBoneMappingA, int aiNumBones, const BSFixedString* arProjectName);   // BShkbUtils::SyncSceneGraphs
void FUN_141720530(hkbContext* apContext, hkbCharacter* apCharacter, hkbPhysicsInterface* apPhysics, void* apAttachments);   // hkbContext::hkbContext
void FUN_1417205b0(hkbContext* apContext);   // hkbContext::~hkbContext

// src: PC_PDB_2019 0x141621430
void BShkbAnimationGraph::GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue)
{
    AutoMemContext memContext;
    memContext.Enter(MC_HAVOK_BEHAVIOR, false, __FILE__, __LINE__);
    float fLocal = 1.0f;
    (void)fLocal;

    hkbCharacterSetup* pSetup = static_cast<hkbCharacterSetup*>(CharacterInstance.m_setup);
    if (pSetup && pSetup->m_animationSkeleton)
    {
        hkbBehaviorGraph* pGraph = sphkbBehaviorGraph;
        if (pGraph && pGraph->m_isActive)
        {
            if (bGenerate)
            {
                FUN_14161cb60();
            }
            else
            {
                FUN_14161d9a0(this, usNumBones, 0);
                if (!IsPhysicsDrivenImpl() && usNumBones != 0)
                {
                    GeneratorOutputTracks* pTracks = reinterpret_cast<GeneratorOutputTracks*>(CharacterInstance.m_generatorOutput->m_tracks);
                    const hkQsTransformf* pPose = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(pTracks) + pTracks->m_dataOffset);
                    FUN_141704940(pPose, &BoneMappingA, usNumBones, &ProjectName);
                }
            }

            hkbPhysicsInterface* pPhysics = pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0;
            // The context lives in a raw block: its real constructor and destructor are the FUN_ calls, so the
            // compiler emits no hkRefPtr member code of its own.  src: reasoned
            __declspec(align(16)) char contextStorage[0x60];
            hkbContext* pContext = reinterpret_cast<hkbContext*>(contextStorage);
            FUN_141720530(pContext, &CharacterInstance, pPhysics, 0);
            FUN_14161e580(this, pContext, apEventQueue);
            if (bQueuedRelinkGlobalTransitions)
            {
                FUN_1416f4250(reinterpret_cast<void*>(DAT_145a58600), this);
                bQueuedRelinkGlobalTransitions = false;
            }
            FUN_1417205b0(pContext);
        }
    }

    memContext.Leave();
}
}   // namespace f4m_141621430

// @f4 0x1416215a0
namespace f4m_1416215a0 {
namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};

class hkbBehaviorGraph
{
public:
    unsigned char pad00[0x110];
    hkbVariableValueSet* m_variableValueSet; // +0x110
    unsigned char pad118[0x92];
    bool m_isActive; // +0x1aa
};

namespace BShkbHkxDB {
struct VariableEntry
{
    BSStringPool::Entry* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;

    bool GetVariableIndex(const BSFixedString& arName, int& arIndex) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arName.pData), 0);
        VariableEntry* found = 0;
        if (entries)
        {
            VariableEntry* it = entries + (hash & (capacity - 1));
            if (it && it->next)
            {
                do
                {
                    if (it->name == arName.pData) { found = it; break; }
                    it = it->next;
                } while (it && it != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
        {
            arIndex = found->index;
        }
        return ok;
    }
};
}

class BSAnimationGraphChannel
{
public:
    unsigned char pad00[0x10];
    BSFixedString kName; // +0x10
    int iValue;          // +0x18
};

template<class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int idx) const { return static_cast<const T*>(this->data)[idx]; }
};

class BShkbAnimationGraph
{
public:
    void ReceiveChannelsImpl(const BSTArray<NiPointer<BSAnimationGraphChannel> >& arChannels);

private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x1416215a0
void BShkbAnimationGraph::ReceiveChannelsImpl(const BSTArray<NiPointer<BSAnimationGraphChannel> >& arChannels)
{
    hkbBehaviorGraph* pGraph = sphkbBehaviorGraph.val();
    if (!pGraph || !pGraph->m_isActive || !pGraph->m_variableValueSet)
        return;

    for (unsigned int i = 0; i < arChannels.size; ++i)
    {
        int iIndex;
        unsigned int uiIdx = i;
        if (pProjectDBData->GetVariableIndex(arChannels[uiIdx]->kName, iIndex))
        {
            sphkbBehaviorGraph.val()->m_variableValueSet->words[iIndex] = arChannels[uiIdx]->iValue;
        }
    }
}
}   // namespace f4m_1416215a0

// @f4 0x1416218d0
namespace f4m_1416218d0 {
// BShkbAnimationGraph::ClearCachedEventImpl (0x1416218d0): drops a queued behaviour event by name; true if one was
// queued.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    __forceinline bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool FUN_141352f40(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

struct hkbEventPayload;
class hkbNode;

class hkbEvent
{
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent& arEvent) : m_id(arEvent.m_id), m_payload(arEvent.m_payload), m_sender(arEvent.m_sender) {}

    int m_id;                       // 00
    hkbEventPayload* m_payload;     // 08
    hkbNode* m_sender;              // 10
};

template <class T>
class hkQueue
{
public:
    int getSize() const { return m_elementsInUse; }
    void dequeue(T& data)
    {
        data = m_data[m_head];
        if (++m_head == m_capacity)
            m_head = 0;
        m_elementsInUse--;
    }
    void enqueue(const T& element);

    T* m_data;              // 00
    int m_capacity;         // 08
    int m_head;             // 0c
    int m_tail;             // 10
    int m_elementsInUse;    // 14
};

class hkbBehaviorGraph
{
public:
    char cPad000[0x1aa];
    bool m_isActive;        // 1aa
};

class hkbCharacter
{
public:
    char cPad00[0xb8];
    hkQueue<hkbEvent>* m_eventQueue;    // b8
};

namespace BShkbHkxDB
{
    struct ProjectDBData
    {
        char cPad000[0xa8];
        BSTHashMap<BSFixedString, int> kEventNameToID;     // a8 (table at b0)
        char cPad0d8[0x78];
        void* pCharacterData;                               // 150
    };
}

class BShkbAnimationGraph
{
public:
    bool ClearCachedEventImpl(const BSFixedString& arEvent);

    char cPad000[0x1c8];
    hkbCharacter CharacterInstance;                 // 1c8
    char cPad288[0xe8];
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;           // 378
};

// src: PC_PDB_2019 0x1416218d0
bool BShkbAnimationGraph::ClearCachedEventImpl(const BSFixedString& arEvent)
{
    bool bCleared = false;
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive)
    {
        BShkbHkxDB::ProjectDBData* pData = pProjectDBData;
        int iEventID;
        if (pData->pCharacterData && pData->kEventNameToID.GetValue(arEvent, iEventID))
        {
            hkQueue<hkbEvent>* pQueue = CharacterInstance.m_eventQueue;
            if (pQueue)
            {
                unsigned int uiCount = pQueue->getSize();
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    hkbEvent kEvent;
                    pQueue->dequeue(kEvent);
                    if (kEvent.m_id != iEventID)
                        pQueue->enqueue(hkbEvent(kEvent));
                    else
                        bCleared = true;
                }
            }
        }
    }
    return bCleared;
}
}   // namespace f4m_1416218d0

// @f4 0x141621a50
namespace f4m_141621a50 {
// src: PC_PDB_2019 0x141621a50
// BShkbAnimationGraph::PublishChannelsImpl releases the fixed-string arena and
// publishes the character's channels through the scatter table.

extern "C" void FUN_141b41e60(void* pItem);
extern "C" void FUN_14162aa60(void* pTable, void* pFunctor);

struct BSTObjectArenaScrapAlloc {
    void* allocatorData;
};

template <class T, class Alloc, int N>
class BSTObjectArena {
public:
    struct Page {
        char data[N * 8];
        Page* next;
    };

    Alloc scrapAlloc;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> ChannelArena;
typedef ChannelArena::Page ArenaPage;

struct PublishChannelsFunctor {
    ChannelArena* arena;
};

class BShkbAnimationGraph {
public:
    char pad[0x370];
    void* pProjectDBData;

private:
    void PublishChannelsImpl(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arChannelsA);
};

void BShkbAnimationGraph::PublishChannelsImpl(ChannelArena& arChannelsA)
{
    while (arChannelsA.Size != 0) {
        FUN_141b41e60(arChannelsA.pCurrHeadPos);
        ArenaPage* page = arChannelsA.pHead;
        arChannelsA.pCurrHeadPos = arChannelsA.pCurrHeadPos + 8;
        if (arChannelsA.pCurrHeadPos >= reinterpret_cast<char*>(&arChannelsA.pHead->next)) {
            ArenaPage* next = page->next;
            if (page == arChannelsA.pCurr) {
                arChannelsA.pCurrAddPos = 0;
                arChannelsA.pCurrHeadPos = 0;
                arChannelsA.ppTail = &arChannelsA.pHead;
                arChannelsA.pCurr = 0;
            } else {
                arChannelsA.pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            ArenaPage* available = arChannelsA.pAvail;
            page->next = available;
            ArenaPage* oldHead = arChannelsA.pHead;
            arChannelsA.pHead = next;
            arChannelsA.pAvail = oldHead;
        }
        --arChannelsA.Size;
    }

    ArenaPage** tail = &arChannelsA.pHead;
    if (arChannelsA.pHead != 0) {
        ArenaPage* next;
        do {
            ArenaPage* page = arChannelsA.pHead;
            ArenaPage* released = *tail;
            next = page->next;
            if (page == arChannelsA.pCurr) {
                arChannelsA.pCurrAddPos = 0;
                arChannelsA.pCurrHeadPos = 0;
                arChannelsA.ppTail = tail;
                arChannelsA.pCurr = 0;
            } else {
                arChannelsA.pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            ArenaPage* available = arChannelsA.pAvail;
            released->next = available;
            ArenaPage* oldHead = *tail;
            *tail = next;
            arChannelsA.pAvail = oldHead;
        } while (next != 0);
    }
    arChannelsA.pCurr = 0;
    arChannelsA.pCurrAddPos = 0;
    arChannelsA.pCurrHeadPos = 0;
    arChannelsA.ppTail = tail;

    if (pProjectDBData != 0) {
        PublishChannelsFunctor functor;
        functor.arena = &arChannelsA;
        FUN_14162aa60(reinterpret_cast<char*>(pProjectDBData) + 0x80, &functor);
    }
}
}   // namespace f4m_141621a50
