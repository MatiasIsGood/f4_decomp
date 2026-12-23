// src/f4staging/f4blk_140fa0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <float.h>
#include <new>

// @f4 0x140fad140
namespace f4m_140fad140 {
class ActorCause {
public:
    void IncRefCount() {
        _InterlockedIncrement(&iRefCount);
    }
    void DecRefCount();

    uint32_t hActor;
    NiPoint3 kOrigin;
    int32_t iActorCauseID;
    volatile long iRefCount;
};

template <class T>
struct BSTSmartPointerGamebryoRefCount {
    static void Increment(T* apPtr) {
        apPtr->IncRefCount();
    }
    static void Decrement(T* apPtr) {
        apPtr->DecRefCount();
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer() {
        if (pPtr)
            RefCountPolicy<T>::Decrement(pPtr);
    }

    BSTSmartPointer& operator=(T* apPtr) {
        if (pPtr != apPtr) {
            if (pPtr)
                RefCountPolicy<T>::Decrement(pPtr);
            if (apPtr)
                RefCountPolicy<T>::Increment(apPtr);
            pPtr = apPtr;
        }
        return *this;
    }

    T* pPtr;
};

struct ClosestUniqueBodyIdHitCollectorData {
    uint64_t entries[130];
};

struct SoundHandleArrayData {
    uint64_t entries[6];
};

class Explosion : public TESObjectREFR {
public:
    virtual void SetActorCause(ActorCause* apActorCause);

    ClosestUniqueBodyIdHitCollectorData Collector;
    void* hExplosionDBHandle;
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    void* targetListItem;
    void* targetListNext;
    SoundHandleArrayData SoundHandleA;
    void* spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    uint32_t hCreatedRef;
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;
};

static inline void AcquireRef(ActorCause* apCause)
{
    if (apCause)
        apCause->IncRefCount();
}

static inline void ReleaseRef(ActorCause* apCause)
{
    if (apCause)
        apCause->DecRefCount();
}

static inline void CompareAndSwap(
    BSTSmartPointer<ActorCause>& arDest,
    ActorCause* apExchange,
    BSTSmartPointer<ActorCause>& arResult)
{
    AcquireRef(apExchange);
    ActorCause* pOld = arDest.pPtr;
    AcquireRef(pOld);
    arResult = static_cast<ActorCause*>(
        _InterlockedCompareExchangePointer(reinterpret_cast<void**>(&arDest.pPtr), apExchange, pOld));
    if (arResult.pPtr == pOld && pOld != apExchange) {
        AcquireRef(apExchange);
        ReleaseRef(pOld);
    }
    ReleaseRef(pOld);
    ReleaseRef(apExchange);
}

// src: PC_PDB_2019 0x140fad140
void Explosion::SetActorCause(ActorCause* apActorCause)
{
    BSTSmartPointer<ActorCause> spResult;
    AcquireRef(apActorCause);
    CompareAndSwap(spActorCause, apActorCause, spResult);
    ReleaseRef(apActorCause);
}
}   // namespace f4m_140fad140

// @f4 0x140fad790
namespace f4m_140fad790 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray();
};

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(void* apBase);

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(&this->size);
}

// The game's main heap (only what this unit uses).
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);

    uint8_t aUnknown[0x480];
};

// The current thread's memory context, set for the lifetime of the object.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class ScopedMemoryContext {
public:
    ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() { kHandle.uiHandle = 0; }

    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESObjectREFR {
public:
    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }

    uint8_t aUnknown[0x28];
    uint32_t uiRefCount;
};

extern uint32_t DAT_1438cce04;

class Explosion {
public:
    // One reference the explosion hits.
    class ExplosionTarget {
    public:
        ExplosionTarget() : uiFlags(0), fDistance(FLT_MAX) {}

        void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory);

        bool GetFlag1() const { return (uiFlags & 1) != 0; }
        bool GetFlag2() const { return ((uiFlags >> 1) & 1) != 0; }
        void SetFlag1(bool abValue) {
            if (abValue) {
                uiFlags |= 1;
            } else {
                uiFlags &= ~1;
            }
        }
        void SetFlag2(bool abValue) {
            if (abValue) {
                uiFlags |= 2;
            } else {
                uiFlags &= ~2;
            }
        }

        BSPointerHandle<TESObjectREFR> hRef;
        uint32_t uiFlags;
        float fDistance;
        BSTArray<void*> kLimbs;
    };

    ExplosionTarget* AddTarget(TESObjectREFR* apRef, bool abFlag1, bool abFlag2, float afDistance);

    uint8_t aUnknown[0x548];
    BSSimpleList<ExplosionTarget*> kTargets;
};

// A list node holding one target, with no successor yet.
struct ExplosionTargetNode : public BSSimpleList<Explosion::ExplosionTarget*> {
    ExplosionTargetNode(Explosion::ExplosionTarget* apItem) {
        m_item = apItem;
        m_pkNext = nullptr;
    }

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
};

inline BSSimpleList<Explosion::ExplosionTarget*>* InitNode(void* apMemory, Explosion::ExplosionTarget* apItem) {
    BSSimpleList<Explosion::ExplosionTarget*>* pNode = static_cast<BSSimpleList<Explosion::ExplosionTarget*>*>(apMemory);
    pNode->m_item = apItem;
    pNode->m_pkNext = nullptr;
    return pNode;
}

// Returns the target entry for the reference, adding one when the explosion has none yet.
// src: PC_PDB_2019 0x140fad790
Explosion::ExplosionTarget* Explosion::AddTarget(TESObjectREFR* apRef, bool abFlag1, bool abFlag2, float afDistance) {
    ScopedMemoryContext kContext(0x5d);
    BSSimpleList<ExplosionTarget*>* pList = &kTargets;
    BSSimpleList<ExplosionTarget*>* pNode = pList;
    BSPointerHandle<TESObjectREFR> hRef;
    if (apRef && apRef->QRefCount() == 0) {
        hRef.kHandle.uiHandle = DAT_1438cce04;
    } else {
        BSPointerHandle<TESObjectREFR> hNew = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
        hRef = hNew;
    }
    for (; pNode; pNode = pNode->m_pkNext) {
        if (!pNode->m_pkNext && !pNode->m_item) {
            break;
        }
        ExplosionTarget* pTarget = pNode->m_item;
        if (pTarget && pTarget->hRef.kHandle.uiHandle == hRef.kHandle.uiHandle) {
            if (abFlag1 && !pTarget->GetFlag1()) {
                pTarget->SetFlag1(true);
            }
            if (abFlag2 && !pTarget->GetFlag2()) {
                pTarget->SetFlag2(true);
            }
            if (!(afDistance >= pTarget->fDistance)) {
                pTarget->fDistance = afDistance;
            }
            return pTarget;
        }
    }
    ExplosionTarget* pTarget = new ExplosionTarget;
    pTarget->hRef = hRef;
    pTarget->SetFlag1(abFlag1);
    pTarget->SetFlag2(abFlag2);
    pTarget->fDistance = afDistance;
    if (pList->m_item) {
        BSSimpleList<ExplosionTarget*>* pNewNode = new ExplosionTargetNode(pList->m_item);
        pNewNode->m_pkNext = pList->m_pkNext;
        pList->m_pkNext = pNewNode;
        pList->m_item = pTarget;
    } else {
        pList->m_item = pTarget;
    }
    return pTarget;
}
}   // namespace f4m_140fad790
