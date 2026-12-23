// src/f4staging/f4blk_141150000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "Setting.h"

// @f4 0x141156460
namespace f4m_141156460 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
        return count;
    }

    volatile long refCount;
};

template <class T>
struct NiPointer {
    ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class CombatBehaviorFlyingAttack {
public:
    NiPointer<NiRefObject> unk00;
    NiPointer<NiRefObject> unk08;
    NiPointer<NiRefObject> unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BehaviorStack {
    char* data;
    uint32_t capacity;
    uint32_t size;

    template <class T>
    void Pop();
};

// src: reasoned
template <class T>
void BehaviorStack::Pop() {
    T* entry = reinterpret_cast<T*>(data + (size - static_cast<uint32_t>(sizeof(T))));
    entry->~T();
    size -= static_cast<uint32_t>(sizeof(T));
}

template void BehaviorStack::Pop<CombatBehaviorFlyingAttack>();
}   // namespace f4m_141156460

// @f4 0x141156890
namespace f4m_141156890 {
// src: PC_PDB_2019 (NiPointer<Actor>, the one member); the special members are the engine's usual intrusive
// reference counting, written out here.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther)
    {
        if (arOther.m_pObject)
        {
            arOther.m_pObject->IncRefCount();
        }
        m_pObject = arOther.m_pObject;
    }
    NiPointer(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
};

// One entry of the handle manager's table. src: reasoned from GetSmartPointer.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[]; // the handle manager's entry table

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function: it resolves a handle
    // to a counted pointer and clears a handle that has gone stale. It is defined here, not only declared,
    // because the caller below is compiled differently when the compiler can see what it does with the two
    // references it is handed; at this size it stays out of line, as in the game.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.iBits = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

struct PositionPlayerEvent;

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM
{
    Op Storage;
};

struct BSSemaphore
{
    void* pHandle;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern SettingT<GameSettingCollection> fCombatLandingAvoidActorRadius; // src: PC_PDB_2019

// src: PC_PDB_2019 0x140d864d0, Actor::GetRadius
float FUN_140d864d0(const Actor* apActor);

// src: PC_PDB_2019 (name); a counted pointer kept next to the plain one. Layout and constructors reasoned from
// 0x141156890: the copy handed to the array is 16 bytes, both halves filled from the counted pointer.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() {}
    CombatHandlePtr(const NiPointer<T>& arspObject) : spObject(arspObject), pObject(arspObject) {}

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 0x141154d20, BSTArray<Actor*, BSTSmallArrayHeapAllocator<1024> >::Add<CombatHandlePtr<Actor> >
uint32_t FUN_141154d20(void* apArray, CombatHandlePtr<Actor> aItem);

// src: PC_PDB_2019 (name, the one member, the size). The call operator is reasoned from 0x141156890.
struct FindLandingAvoidActorsFunctor
{
    bool operator()(const CombatHandlePtr<Actor>& arActor)
    {
        const float fMinRadius = fCombatLandingAvoidActorRadius.Float();
        if (fMinRadius < FUN_140d864d0(arActor.pObject))
        {
            FUN_141154d20(Array, CombatHandlePtr<Actor>(arActor.spObject));
        }
        return true;
    }

    char Array[1040];
};

// src: PC_PDB_2019 (bases and members up to the high-process array, at their offsets)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Visitor>
    void ForHighProcessArray(Visitor& aVisitor) const;

private:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x141156890
template <>
void ProcessLists::ForHighProcessArray<FindLandingAvoidActorsFunctor>(FindLandingAvoidActorsFunctor& aVisitor) const
{
    // Q14: the visitor's answer is kept in a continue flag and tested in the loop condition; this visitor always
    // answers true, so no test is left, but the flag and this way of updating it are what give the game's code
    // (the same form matches the instances of this template at 0x1413bc0c0 and 0x140c5bce0). In this instance
    // the looked-up actor is held as a counted and plain pointer pair, which is where the game's second store
    // after the lookup comes from.
    bool bContinue = true;
    for (uint32_t uiIndex = 0; uiIndex < HighActorHandleArray.size && bContinue; ++uiIndex)
    {
        ActorHandle hActor = static_cast<const ActorHandle*>(HighActorHandleArray.data)[uiIndex];
        CombatHandlePtr<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, actor.spObject);
        actor.pObject = actor.spObject;
        bContinue = !actor.pObject || aVisitor(actor);
    }
}
}   // namespace f4m_141156890
