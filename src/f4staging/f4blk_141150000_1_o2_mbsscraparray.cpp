// src/f4staging/f4blk_141150000_1_o2_mbsscraparray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x141151750
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace f4m_141151750 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: RTTI BSHandleRefObject
// The low ten bits hold the reference count.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>
template <class T>
class NiPointer
{
public:
    explicit NiPointer(T* object = 0) : m_pObject(object) {}

    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 AITimer
class AITimer
{
public:
    float fStartTime;
    float fTargetTime;
};

// src: RTTI TESObjectREFR
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI Actor
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// src: PC_PDB_2019 BSPointerHandleSmartPointer<M>: the handle
// manager's own smart pointer, the element type of the collected perch list.
template <class M>
class BSPointerHandleSmartPointer
{
public:
    typename M::ObjectType* m_pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    ObjectRefSmartPointer;

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 CombatFlagsT<T>
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: reasoned name for the scatter table headers used by the combat and reference maps.
class ScatterTableStorageBase
{
public:
    unsigned int uiFilled;          // +0x00
    unsigned int uiCapacity;        // +0x04
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pEntries;                 // +0x20
};

class ScatterTableStorage
{
public:
    void* pBuffer;                        // +0x00
    ScatterTableStorageBase Base;       // +0x08
};

// src: PC_PDB_2019 BSTArrayConstIterator
template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : item(other.item) {}
    BSTArrayConstIterator& operator++() { ++item; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }
    const T& operator*() const { return *item; }

private:
    const T* item;
};

void FUN_141b10d00(BSTArrayBase* base);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    BSTArray() { FUN_141b10d00(this); }

    unsigned int QSize() const { return this->size; }

    BSTArrayConstIterator<T> begin() const
    {
        const T* first = QItems();
        if (size == 0)
            first = 0;
        return BSTArrayConstIterator<T>(first);
    }

    BSTArrayConstIterator<T> end() const
    {
        const T* last = 0;
        if (size != 0)
            last = QItems() + size;
        return BSTArrayConstIterator<T>(last);
    }

    template <class Visitor>
    void ForEach(const Visitor& visit) const
    {
        VisitRange(begin(), visit);
    }

    template <class Visitor>
    void VisitRange(BSTArrayConstIterator<T> first, const Visitor& visit) const
    {
        const BSTArrayConstIterator<T> last = end();
        for (; first != last; ++first)
        {
            if (visit(*first) != 1)
                return;
        }
    }

    T* QItems() { return static_cast<T*>(this->QBuffer()); }
    const T* QItems() const { return static_cast<const T*>(this->data); }

    T& QItemAt(size_t anOffset)
    {
        return *reinterpret_cast<T*>(anOffset + static_cast<char*>(this->QBuffer()));
    }
};

class CombatObject;
class CombatPath;
class CombatDisableActionController;
class CombatInventory;
class CombatGroup;
class CombatState;
class CombatBlackboard;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatController
class CombatController
{
public:
    uint64_t unk000;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;                       // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    BSTArray<NiPointer<CombatAimController>, BSTArrayHeapAllocator> AimControllerArray;                  // +0x098
    CombatAimController* pActiveAimController;       // +0x0b0
    CombatAimController* pCurrentAimController;      // +0x0b8
    BSTArray<NiPointer<CombatViewController>, BSTArrayHeapAllocator> ViewControllerArray;                 // +0x0c0
    CombatViewController* pActiveViewController;     // +0x0d8
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;                     // +0x0e0
    CombatArea* pActiveCombatArea;                   // +0x0f8
    BSTArray<NiPointer<CombatTargetSelector>, BSTArrayHeapAllocator> TargetSelectorArray;                 // +0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;   // +0x118
    CombatTargetSelector* pActiveTargetSelector;     // +0x120
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;                   // +0x128
    ScatterTableStorage BehaviorTreeMap;                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
    bool bStopCombat;                                // +0x189
    bool bStoppingCombat;                            // +0x18a
    bool bPaused;                                    // +0x18b
    bool bInactive;                                  // +0x18c
};

// src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

// src: PC_PDB_2019 CombatBehaviorController
class CombatBehaviorController
{
public:
    ScatterTableStorage ResourceMap;                     // +0x000
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;                     // +0x030
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
// src: reasoned name for the cached actor and its fallback handle.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
template <class T>
class CombatHandlePtrProxy
{
public:
    explicit CombatHandlePtrProxy(const CombatActorRef& actor) : spActor(0)
    {
        if (actor.hActor.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(actor.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = actor.pActor;
        }
    }

    NiPointer<T> spActor;
    T* pActor;
};

// src: PC_PDB_2019 CombatBehaviorAccessors
class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

// src: PC_PDB_2019 BSReadWriteLock
class BSReadWriteLock
{
public:
    void LockForRead();        // 0x141b10930
    void UnlockRead();         // 0x141b10bf0

    unsigned int uiWriterThread;
    unsigned int uiLockValue;
};

struct FindPerchFunctor;

// src: PC_PDB_2019 0x1411567e0
void FUN_1411567e0(const ScatterTableStorageBase* apTable, FindPerchFunctor& arFunctor);

// src: PC_PDB_2019 LoadedReferenceMap
class LoadedReferenceMap
{
public:
    // src: PC_PDB_2019 0x141156730 (LoadedReferenceMap::ForEach<FindPerchFunctor>)
    void ForEach(FindPerchFunctor& arFunctor) const
    {
        BSReadWriteLock* lock = &Lock;
        lock->LockForRead();
        FUN_1411567e0(&ReferenceMap.Base, arFunctor);
        if (lock)
            lock->UnlockRead();
    }

    mutable BSReadWriteLock Lock;        // +0x00
    ScatterTableStorage ReferenceMap;  // +0x08
};

// src: PC_PDB_2019 BGSLoadedReferenceCollection
class BGSLoadedReferenceCollection
{
public:
    LoadedReferenceMap ItemsMap;                  // +0x000
    LoadedReferenceMap WeaponsMap;                // +0x038
    LoadedReferenceMap AmmoMap;                   // +0x070
    LoadedReferenceMap ContainersMap;             // +0x0a8
    LoadedReferenceMap ActorsMap;                 // +0x0e0
    LoadedReferenceMap AttractionMap;             // +0x118
    LoadedReferenceMap TeleportDoorMap;           // +0x150
    LoadedReferenceMap FurnitureMap;              // +0x188
    LoadedReferenceMap IdleMarkerMap;             // +0x1c0
    LoadedReferenceMap MovableStaticsMap;         // +0x1f8
    LoadedReferenceMap HeadtrackTargetsMap;       // +0x230
    LoadedReferenceMap PoweredItemsMap;           // +0x268
    LoadedReferenceMap DestructibleObjectsMap;    // +0x2a0
};

extern BGSLoadedReferenceCollection* DAT_1459d64c8;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

void FUN_140238870(BSTArray<ObjectRefSmartPointer, BSScrapArrayAllocator>* array);

// src: PC_PDB_2019 FindPerchFunctor
struct FindPerchFunctor
{
    BSScrapArray<ObjectRefSmartPointer> PerchArray;
};

namespace BSTArrayInternal
{
    template <class Manager>
    void SwapElements(BSPointerHandleSmartPointer<Manager>& first,
                      BSPointerHandleSmartPointer<Manager>& second)
    {
        typename Manager::ObjectType* saved = first.m_pObject;
        first.m_pObject = second.m_pObject;
        second.m_pObject = saved;
    }
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiLimit);     // 0x141b12c80
}

// src: PC_PDB_2019 0x141156bc0
template <class T, class A>
void Shuffle(BSTArray<T, A>& array)
{
    const unsigned int uiPerchCount = array.QSize();
    if (uiPerchCount > 1)
    {
        unsigned int i = uiPerchCount - 1;
        // Q14: Track a pointer-sized index alongside the random bound.
        size_t nPerch = i;
        while (i != 0)
        {
            const unsigned int j = BSRandom::UnsignedInt(i + 1);
            T& perch = array.QItemAt(nPerch * sizeof(T));
            T& swap = array.QItems()[j];
            --nPerch;
            BSTArrayInternal::SwapElements(perch, swap);
            --i;
        }
    }
}

class CombatBehaviorPerchAttack;

// src: PC_PDB_2019 0x1411544f0
class FindPerchClosure;
int FUN_1411544f0(const FindPerchClosure& closure, const ObjectRefSmartPointer& perch);

// src: reasoned name for the perch-search closure.
class FindPerchClosure
{
public:
    FindPerchClosure(CombatBehaviorPerchAttack* behavior, CombatHandlePtrProxy<Actor>& target,
                    CombatInventory*& inventory, CombatHandlePtrProxy<Actor>& attacker)
        : pBehavior(behavior)
    {
        psptarget = &target;
        ppinventory = &inventory;
        pspattacker = &attacker;
    }

    int operator()(const ObjectRefSmartPointer& perch) const
    {
        return FUN_1411544f0(*this, perch);
    }

    CombatHandlePtrProxy<Actor>* psptarget;             // +0x00
    CombatInventory** ppinventory;         // +0x08
    CombatBehaviorPerchAttack* pBehavior;  // +0x10
    CombatHandlePtrProxy<Actor>* pspattacker;           // +0x18
};

// src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction
{
};

// src: PC_PDB_2019 CombatBehaviorPerchAttack
class CombatBehaviorPerchAttack : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatDisableActionController> spDisableActionController;  // +0x08
    AITimer WaitTimer;                                                  // +0x10
    AITimer CheckTargetTimer;                                           // +0x18
};

// src: PC_PDB_2019 0x141151750
void CombatBehaviorPerchAttack::Enter()
{
    const CombatController* attackerController = CombatBehaviorAccessors::GetCombatController();
    // Q14: Copy the handles before selecting the cached actor.
    const ActorHandle hattacker = attackerController->hAttacker;
    CombatActorRef attacker;
    attacker.pActor = attackerController->spCachedAttacker.m_pObject;
    attacker.hActor = attacker.pActor ? DAT_1438cce04 : hattacker;
    CombatHandlePtrProxy<Actor> spattacker(attacker);

    const CombatController* targetController = CombatBehaviorAccessors::GetCombatController();
    const ActorHandle htarget = targetController->hTarget;
    CombatActorRef target;
    target.pActor = targetController->spCachedTarget.m_pObject;
    target.hActor = target.pActor ? DAT_1438cce04 : htarget;
    CombatHandlePtrProxy<Actor> sptarget(target);

    FindPerchFunctor findPerchFunctor;
    DAT_1459d64c8->FurnitureMap.ForEach(findPerchFunctor);

    const unsigned int uiPerchCount = findPerchFunctor.PerchArray.QSize();
    if (uiPerchCount != 0)
    {
        Shuffle(findPerchFunctor.PerchArray);

        CombatInventory* pinventory =
            CombatBehaviorAccessors::GetCombatController()->pCombatInventory;
        findPerchFunctor.PerchArray.ForEach(FindPerchClosure(this, sptarget, pinventory, spattacker));
    }

    if (!spPath.m_pObject)
        CombatBehaviorAccessors::Fail();

    FUN_140238870(&findPerchFunctor.PerchArray);
    sptarget.spActor.Release();
    spattacker.spActor.Release();
}
}   // namespace f4m_141151750
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
