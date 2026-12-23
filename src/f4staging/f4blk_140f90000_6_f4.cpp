// src/f4staging/f4blk_140f90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f96490
namespace f4m_140f96490 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
void FUN_140f97b30(void* target, uint64_t* entry);

struct Owner_140804e60_140f96490 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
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
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804e60_140f96490 {
    ContextScope_140804e60_140f96490(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_140804e60_140f96490() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_140804e60_140f96490 {
    Locker_140804e60_140f96490(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140804e60_140f96490()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_140f96490(Owner_140804e60_140f96490* self, void* target)
{
    ContextScope_140804e60_140f96490 context(0x73);
    Locker_140804e60_140f96490 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        FUN_140f97b30(target, &entries[index]);
    }
}
}   // namespace f4m_140f96490

// @f4 0x140f96550
namespace f4m_140f96550 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // the thread's memory-context id

// Saves the thread's memory-context id, sets a new one and restores it on exit.
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiSavedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSavedContext; }

    uint32_t uiSavedContext;
};

class hkbCharacter;

namespace BSBehaviorGraphSwapUtils {
bool IsCharacterInReferencePoseState(hkbCharacter& arCharacter);
}

extern void* DAT_145b02e50;

class BShkbAnimationGraph {
public:
    uint8_t auiData[0x1c8];
    uint8_t kCharacter[8];  // +0x1C8: hkbCharacter

    hkbCharacter& GetCharacter() { return *reinterpret_cast<hkbCharacter*>(kCharacter); }
};

void** FUN_1416269a0(BShkbAnimationGraph* apGraph);

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// Array with room for N elements inline (here N is 1, so the inline element shares pHeap's slot); bit 31 of the capacity word marks the inline storage.
template <class T, uint32_t N>
class BSTSmallArray {
public:
    uint32_t size() const { return uiSize; }
    const T* data() const { return (uiCapacity & 0x80000000) ? reinterpret_cast<const T*>(&pHeap) : pHeap; }
    const T& operator[](uint32_t auiIndex) const { return data()[auiIndex]; }

    uint32_t uiCapacity;  // +0x00
    uint32_t uiPad04;
    T* pHeap;             // +0x08, or the first inline element
    uint32_t uiSize;      // +0x10
};

class BSAnimationGraphEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    template <class T>
    void VisitActiveGraph(const T& arFunctorC) const;

    uint8_t auiData10[0x30];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;  // +0x40
    uint8_t auiData58[0x70];
    mutable BSSpinLock slUpdateLock;  // +0xC8
    BSSpinLock slDependentManagerLock;  // +0xD0
    uint32_t uiActiveGraph;  // +0xD8
    uint32_t uiGenerateDepth;  // +0xDC
};

// The closure of the lambda in the caller: captures the result by reference. Its call sets the result to
// whether the character is in its reference pose.
struct Unknown140f96550Lambda {
    bool* pbResult;
};

namespace AnimationSystemUtils {
// Calls the wrapped functor with the character of a behavior graph (written out in VisitActiveGraph).
template <class F>
class VisithkbGraphFunctor {
public:
    F* pFunctor;
};
}

// src: PC_PDB_2019 0x140f96550
template <>
void BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::VisithkbGraphFunctor<Unknown140f96550Lambda> >(const AnimationSystemUtils::VisithkbGraphFunctor<Unknown140f96550Lambda>& arFunctorC) const
{
    MemoryContextScope kScope(0x73);
    BSAutoLock<BSSpinLock> kAutoLock(slUpdateLock);
    if (uiActiveGraph < spGraphA.size()) {
        const BSTSmartPointer<BShkbAnimationGraph>& rspGraph = spGraphA[uiActiveGraph];
        if (rspGraph) {
            if (*FUN_1416269a0(rspGraph) == DAT_145b02e50) {
                hkbCharacter& rCharacter = rspGraph->GetCharacter();
                Unknown140f96550Lambda* pFunctor = arFunctorC.pFunctor;
                *pFunctor->pbResult = BSBehaviorGraphSwapUtils::IsCharacterInReferencePoseState(rCharacter);
            }
        }
    }
}
}   // namespace f4m_140f96550

// @f4 0x140f96790
namespace f4m_140f96790 {
// src: PC_PDB_2019 0x140f96790
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> >,
//     BSFixedString, ResponseDefinitionMissPolicy, PreloadResponsesInitializationPolicy>::BSTObjectDictionary()
// (BGSAnimationSystemUtils.cpp): registers the singleton, constructs the empty definition map and its lock, then lets
// the initialization policy preload the responses.

class BSFixedString;
class Actor;
class DoNothingUnhandledPolicy;
struct BSTSmartPointerIntrusiveRefCount;
struct BSTDefaultScatterTable;
struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (BSResponse)
template <class Key, class Context, class Data, class UnhandledPolicy>
class BSResponse;

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCountPolicy>
class BSTSmartPointer;

extern const unsigned int DAT_1437b0260;   // 0xdeadbeef: end-of-chain sentinel of this map type

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced to its empty construction)
template <class Key, class Value, class Table>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(&DAT_1437b0260), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;   // 0c
    unsigned int uiFree;       // 10
    unsigned int uiLastFree;   // 14
    const void* pSentinel;     // 18
    char pad20[0x28 - 0x20];
    void* pEntries;            // 28
};

// src: PC_PDB_2019 (ResponseDefinitionMissPolicy<T, Key>)
template <class T, class Key>
class ResponseDefinitionMissPolicy
{
public:
    virtual ~ResponseDefinitionMissPolicy() {}
};

// src: PC_PDB_2019 (PreloadResponsesInitializationPolicy<T, Key>)
template <class T, class Key>
class PreloadResponsesInitializationPolicy
{
public:
    virtual ~PreloadResponsesInitializationPolicy() {}

protected:
    void Initialize(BSTHashMap<Key, T, BSTDefaultScatterTable>& arMap);
};

typedef BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>,
    BSTSmartPointerIntrusiveRefCount> ResponsePtr;

template <class T, class Key, template <class, class> class MissPolicy, template <class, class> class InitPolicy>
class BSTObjectDictionary;

typedef BSTObjectDictionary<ResponsePtr, BSFixedString, ResponseDefinitionMissPolicy, PreloadResponsesInitializationPolicy>
    ResponseDictionary;

extern ResponseDictionary* DAT_145ac6b68;   // BSTSingletonSDM<ResponseDictionary>::pinstanceS

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, reduced)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145ac6b68 = static_cast<T*>(this); }

    char bInitialized;   // 00
};

// BSSpinLock as the game constructs it (its inline constructor clears both fields; include/BSSpinLock.h has no
// constructor, so it is supplied here by a derived type with the same layout).
struct ConstructedSpinLock : public BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Key, template <class, class> class MissPolicy, template <class, class> class InitPolicy>
class BSTObjectDictionary :
    public BSTSingletonSDM<BSTObjectDictionary<T, Key, MissPolicy, InitPolicy>, BSTSingletonSDMOpStaticBuffer>,
    public MissPolicy<T, Key>,
    public InitPolicy<T, Key>
{
public:
    BSTObjectDictionary();

    BSTHashMap<Key, T, BSTDefaultScatterTable> mObjectDefinitions;   // 18
    ConstructedSpinLock slDefinitionLock;                            // 48
};

template <class T, class Key, template <class, class> class MissPolicy, template <class, class> class InitPolicy>
BSTObjectDictionary<T, Key, MissPolicy, InitPolicy>::BSTObjectDictionary()
{
    InitPolicy<T, Key>::Initialize(mObjectDefinitions);
}

template ResponseDictionary::BSTObjectDictionary();
}   // namespace f4m_140f96790
