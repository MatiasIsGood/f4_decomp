// src/f4staging/f4blk_140ec0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "Setting.h"

// @f4 0x140ece840
namespace f4m_140ece840 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name).  Reasoned field: the "matches player level" flag.
class TESNPC {
public:
    bool MatchesPCLevel() const { return ((uiFlags >> 7) & 1) != 0; }

    uint8_t unk00[0x70];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class Actor {
public:
    virtual ~Actor();

    TESNPC* GetNPC() const;
    void HandleUpdatePlayerLevel();
    void DecRefCount() { kHandleRef.DecRefCount(); }

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer (bound in the shared symbol map; returns the
// actor with a count taken)
bool FUN_140023870(const BSPointerHandle<Actor>& arHandle, Actor*& arpActor);

// Updates every actor whose level follows the player's.  src: PC_PDB_2019 (class name)
class CheckGetMatchesPCLevelVisitor {
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& arHandle) const
    {
        Actor* pLookup = nullptr;
        FUN_140023870(arHandle, pLookup);
        NiPointer<Actor> spActor(pLookup, NiPointer<Actor>::Adopt());
        if (spActor) {
            TESNPC* pNPC = spActor->GetNPC();
            if (pNPC && pNPC->MatchesPCLevel()) {
                spActor->HandleUpdatePlayerLevel();
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140ece840
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    auto&& current = begin();
    auto&& last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>::ForEach(const CheckGetMatchesPCLevelVisitor&);
}   // namespace f4m_140ece840

// @f4 0x140ecea50
namespace f4m_140ecea50 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BShkbAnimationGraph;

struct BSMovementDataChangedEvent;

// src: PC_PDB_2019 (BSTEventSource<Event>, reduced)
template <class Event>
class BSTEventSource;

// src: PC_PDB_2019 (BSScrapArrayAllocator, reduced)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;           // 00
    void* pData;                // 08
    uint32_t uiCapacity;        // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    unsigned int Add(U aItem) throw();

    uint32_t uiSize;            // 18
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 (AnimationSystemUtils::GetEventSourcePointersFunctor<Event>): collects every graph as an event source
template <class Event>
struct GetEventSourcePointersFunctor
{
    BSContainer::ForEachResult operator()(BShkbAnimationGraph* apGraph)
    {
        if (apGraph) {
            rEventSourceA.Add(apGraph);
            bSuccessful = true;
        }
        return BSContainer::kContinue;
    }

    BSScrapArray<BSTEventSource<Event>*>& rEventSourceA;   // 00
    bool bSuccessful;                                      // 08
};
}

// src: PC_PDB_2019 0x140ecea50 (BSAnimationGraphManager::ForEachAnimationGraph<GetEventSourcePointersFunctor<BSMovementDataChangedEvent> >,
// Game/AI/PlayerCharacter.cpp): hands every behaviour graph to the functor under the update lock.
class BSAnimationGraphManager {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BShkbAnimationGraph* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

template <class Functor>
void BSAnimationGraphManager::ForEachAnimationGraph(Functor& arFunctor)
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < spGraphSize && result == BSContainer::kContinue; ++i) {
        BShkbAnimationGraph* const* graphs = (spGraphCapacity & 0x80000000) ? &spGraphData : (BShkbAnimationGraph* const*)spGraphData;
        result = arFunctor(graphs[i]);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent> >(
    AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent>&);
}   // namespace f4m_140ecea50

// @f4 0x140eceb50
namespace f4m_140eceb50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~MemTagGuard() { DAT_146a8c9c0 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_eceb50 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Fn_eceb50 {
    void* outArr;
    uint8_t added;
};

struct Obj_140eceb50 {
    uint8_t unk00[0x40];
    SmallArr_eceb50 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(Fn_eceb50* fn);
};

extern "C" uint32_t FUN_140ec9ea0(void* arr, void* graph);

void Obj_140eceb50::TargetFunc(Fn_eceb50* fn) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            FUN_140ec9ea0(fn->outArr, graph);
            fn->added = 1;
        }
    }
}
}   // namespace f4m_140eceb50

// @f4 0x140ecec50
namespace f4m_140ecec50 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the local element storage of the small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetData())[auiIndex]; }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class hkbFootIkDriver
{
public:
    void setDisabled(hkBool abDisabled);
};

// The Havok character embedded in each graph.  Only the field used here is known.
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    hkbFootIkDriver* pFootIkDriver;   // +0x58, name guessed from the call made on it
};

struct BSIntrusiveRefCounted
{
    volatile uint32_t uiRefCount;
};

class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

// BSTEventSource layout: lock, sinks, pending registers, pending unregisters, notifying flag.
template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<void*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<void*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<void*, BSTArrayHeapAllocator> pPendingUnregistersA;
    int8_t cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;

// Bases from the RTTI of the class; the character at +0x1C8 from its constructor.
class BShkbAnimationGraph : public BSIRagdollDriver,
                            public BSIntrusiveRefCounted,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent>
{
public:
    hkbCharacter Character;   // +0x1C8, name guessed
};

// Not named in the symbols: returns the address of a global that is compared with the global itself.
void** FUN_1416269a0(BShkbAnimationGraph* apGraph);
extern void* DAT_145b02e50;

namespace AnimationSystemUtils
{
    // Calls the wrapped functor for each graph that passes the check below (its meaning is not known).
    template <class Functor>
    struct VisithkbGraphFunctor
    {
        BSContainer::ForEachResult operator()(BSTSmartPointer<BShkbAnimationGraph>& aspGraph)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            if (aspGraph && *FUN_1416269a0(aspGraph.pPtr) == DAT_145b02e50) {
                eResult = rFunctor(*aspGraph.pPtr);
            }
            return eResult;
        }

        Functor& rFunctor;
    };
}

namespace
{
    // Disables foot IK while first person is active, on the first graph only.  Field name guessed.
    struct SetIsFirstPersonActiveVarFunctor
    {
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arGraph)
        {
            hkbFootIkDriver* pDriver = arGraph.Character.pFootIkDriver;
            if (pDriver) {
                pDriver->setDisabled(bIsFirstPersonActive);
            }
            return BSContainer::kStop;
        }

        bool bIsFirstPersonActive;
    };
}

class BSAnimationGraphChannel;
template <class T1, class T2> struct BSTTuple;
class BSFixedString;

// The variable cache; its layout is not known.
class BSAnimationGraphVariableCache
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (layout)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    struct DependentManagerSmartPtr;

    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x140ecec50
template <class Functor>
void BSAnimationGraphManager::ForEachAnimationGraph(Functor& arFunctor)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, 0, 0);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < spGraphA.size && eResult == BSContainer::kContinue; ++i) {
        eResult = arFunctor(spGraphA[i]);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor> >(
    AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor>& arFunctor);
}   // namespace f4m_140ecec50
