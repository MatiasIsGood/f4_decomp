// src/f4staging/f4blk_1408a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1408a0000
namespace f4m_1408a0000 {
// How an actor stands.  src: PC_PDB_2019 ActorStance
class ActorStance {
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::CombatStateActiveChange)
    void CombatStateActiveChange(bool abActive);
    // src: f4decomp_symbols.json (Actor::GetFullStance)
    ActorStance GetFullStance() const;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The handle that points at nothing.
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    operator T*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this);
}

// A BSTHashMap with the default scatter table; its members are not used here.  src: PC_PDB_2019 (BSTScatterTable layout, 48 bytes)
struct Unknown1408a0000HashMap {
    uint64_t uiTraits;
    uint32_t uiUnused08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorState;
    void* pEntries;
};

// A BSTArray<T> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown1408a0000Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class NiPoint3;

// A group of actors in combat.  src: PC_PDB_2019 CombatGroup
class CombatGroup {
public:
    // src: f4decomp_symbols.json (CombatGroup::NotifyMemberAttacked)
    void NotifyMemberAttacked(Actor* apMember, Actor* apAttacker);
};

// The combat state of an actor.  src: PC_PDB_2019 CombatState
class CombatState {
public:
    // src: f4decomp_symbols.json (CombatState::DamagedByAttacker)
    void DamagedByAttacker(Actor*, float afDamage);
};
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
public:
    Unknown1408a0000HashMap Map;
    uint32_t uiLockOwningThread;
    uint32_t uiLockCount;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;
};

// A timer of AI time.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// The combat state of one actor.  src: PC_PDB_2019 CombatController (layout)
class CombatController : public CombatEventSource {
public:
    void SetInactive(bool abValue);

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    int32_t eCurrentStance;
    int32_t eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    Unknown1408a0000Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown1408a0000Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown1408a0000Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown1408a0000Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown1408a0000Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown1408a0000HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Marks the controller inactive or active and tells the attacker its combat state changed.
// src: PC_PDB_2019 0x1408a0000
void CombatController::SetInactive(bool abValue)
{
    if (bInactive != abValue) {
        bInactive = abValue;
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker));
        spattacker.pObject->CombatStateActiveChange(!bInactive);
    }
}
}   // namespace f4m_1408a0000

// @f4 0x1408a00c0
namespace f4m_1408a00c0 {
struct CombatAimController;

// Stand-in for the owning object: only the members this function touches, at their real offsets.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct OwnerStub {
    char pad_head[0x30];
    BSSpinLock lock;
    char pad_mid[0x98 - 0x38];
    PointerArray aimControllers;
};

// Scoped guard: takes the lock now and releases it when the scope ends.
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

// Locks the owner, appends the controller to its array under the lock.
void FUN_1408a00c0(OwnerStub* self, CombatAimController* item) {
    SpinLockGuard guard(&self->lock);
    PointerArray* array = &self->aimControllers;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
}
}   // namespace f4m_1408a00c0

// @f4 0x1408a0420
namespace f4m_1408a0420 {
// How an actor stands.  src: PC_PDB_2019 ActorStance
class ActorStance {
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::CombatStateActiveChange)
    void CombatStateActiveChange(bool abActive);
    // src: f4decomp_symbols.json (Actor::GetFullStance)
    ActorStance GetFullStance() const;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The handle that points at nothing.
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    operator T*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this);
}

// A BSTHashMap with the default scatter table; its members are not used here.  src: PC_PDB_2019 (BSTScatterTable layout, 48 bytes)
struct Unknown1408a0420HashMap {
    uint64_t uiTraits;
    uint32_t uiUnused08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorState;
    void* pEntries;
};

// A BSTArray<T> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown1408a0420Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class NiPoint3;

// A group of actors in combat.  src: PC_PDB_2019 CombatGroup
class CombatGroup {
public:
    // src: f4decomp_symbols.json (CombatGroup::NotifyMemberAttacked)
    void NotifyMemberAttacked(Actor* apMember, Actor* apAttacker);
};

// The combat state of an actor.  src: PC_PDB_2019 CombatState
class CombatState {
public:
    // src: f4decomp_symbols.json (CombatState::DamagedByAttacker)
    void DamagedByAttacker(Actor*, float afDamage);
};
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
public:
    Unknown1408a0420HashMap Map;
    uint32_t uiLockOwningThread;
    uint32_t uiLockCount;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;
};

// A timer of AI time.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// The combat state of one actor.  src: PC_PDB_2019 CombatController (layout)
class CombatController : public CombatEventSource {
public:
    bool CheckAim(const NiPoint3& arLocation) const;
    // src: f4decomp_symbols.json (CombatController::CheckAim)
    bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const;

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    int32_t eCurrentStance;
    int32_t eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    Unknown1408a0420Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown1408a0420Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown1408a0420Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown1408a0420Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown1408a0420Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown1408a0420HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Whether the attacker, in its current stance, can aim at the location.
// src: PC_PDB_2019 0x1408a0420
bool CombatController::CheckAim(const NiPoint3& arLocation) const
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker));
    return CheckAim(spattacker.pObject->GetFullStance(), arLocation);
}
}   // namespace f4m_1408a0420

// @f4 0x1408a06f0
namespace f4m_1408a06f0 {
// src: PC_PDB_2019 0x1408a06f0

extern uint32_t DAT_1438cce04;

class ActorStance;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
    uint64_t unk30;
    uint64_t unk38;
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
    NiPoint3 kLocation;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->handleRefObject.DecRefCount();
    }
};

class HandleManager
{
public:
    static bool Lookup(uint32_t handle, Actor** out);
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        T* pObj = 0;
        bool bRes = Manager::Lookup(arHandle.uiHandle, &pObj);
        if (arSmartPointer.pObject != pObj)
        {
            if (pObj)
                _InterlockedIncrement(&pObj->handleRefObject.m_uiRefCount);
            if (arSmartPointer.pObject)
                arSmartPointer.pObject->handleRefObject.DecRefCount();
            arSmartPointer.pObject = pObj;
        }
        return bRes;
    }
};

struct CachedActorDesc
{
    Actor* pCached;
    BSPointerHandle<Actor> hHandle;
};

struct CachedActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    CachedActorPtr(const CachedActorDesc& aDesc)
    {
        if (aDesc.hHandle.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aDesc.hHandle, spActor);
            pActor = spActor.pObject;
        }
        else
        {
            pActor = aDesc.pCached;
        }
    }
};

class CombatController
{
public:
    bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation) const;
    bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation) const;

    CachedActorDesc GetCachedTarget() const
    {
        uint32_t uiHandle = hTarget;
        Actor* pCached = pCachedTarget;
        const uint32_t& rHandle = pCached ? DAT_1438cce04 : uiHandle;
        CachedActorDesc kDesc;
        kDesc.pCached = pCached;
        kDesc.hHandle.uiHandle = rHandle;
        return kDesc;
    }

    uint64_t unk00[13];
    uint32_t unk68;
    uint32_t hTarget;
    uint64_t unk70[34];
    Actor* pCachedTarget;
};

bool CombatController::CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation) const
{
    CachedActorPtr sptarget(GetCachedTarget());
    return CheckLOS(arStance, arLocation, sptarget.pActor->kLocation);
}
}   // namespace f4m_1408a06f0

// @f4 0x1408a0c10
namespace f4m_1408a0c10 {
// Starts holding position for a package: builds the three hold areas and, if any of them is set, adds a new
// CombatAreaHoldPosition to the controller's areas.

class TESPackage;
class IAIWorldLocation;
class CombatController;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // src: modding community
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;  // src: modding community
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : object(apObject)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    T* object;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 (member template, e.g. 0x1403e5360)
    template <class A1>
    uint32_t Add(A1 item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
        return index;
    }
};

// src: RTTI
class CombatObjectBase : public NiRefObject {
};

// src: RTTI
template <class T, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: RTTI
class CombatArea : public CombatObject {
public:
    uint64_t unk10;
    TESPackage* package;  // 18  src: reasoned name
};

// src: RTTI
class CombatAreaShape : public CombatArea {
};

// src: RTTI
class CombatAreaReference : public CombatAreaShape {
};

// src: RTTI
class CombatAreaHoldPosition : public CombatAreaReference {
public:
    // src: PC_PDB_2019 (class name)
    class Area {
    public:
        // src: PC_PDB_2019 0x140ffc6f0
        Area(const IAIWorldLocation* apLocation);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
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
        void* location;  // A0  src: reasoned name
        uint64_t unkA8;
    };

    // src: PC_PDB_2019 0x140ffca60
    CombatAreaHoldPosition(CombatController* apController, Area aAreas[3]);

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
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
};

// src: PC_PDB_2019 (class name)
class CombatController {
public:
    // src: PC_PDB_2019 0x1408a0c10
    void StartHoldPosition(TESPackage* apPackage, const IAIWorldLocation* apHoldLocation,
                           const IAIWorldLocation* apHoldPreferredLocation,
                           const IAIWorldLocation* apHoldUntilEngagedLocation);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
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
    BSTArray<NiPointer<CombatAreaHoldPosition>, BSTArrayHeapAllocator> holdPositionAreas;  // E0  src: reasoned name
};

// src: PC_PDB_2019 0x1408a0c10
void CombatController::StartHoldPosition(TESPackage* apPackage, const IAIWorldLocation* apHoldLocation,
                                         const IAIWorldLocation* apHoldPreferredLocation,
                                         const IAIWorldLocation* apHoldUntilEngagedLocation)
{
    CombatAreaHoldPosition::Area areas[3] = {
        CombatAreaHoldPosition::Area(apHoldLocation),
        CombatAreaHoldPosition::Area(apHoldPreferredLocation),
        CombatAreaHoldPosition::Area(apHoldUntilEngagedLocation),
    };
    if (areas[0].location || areas[1].location || areas[2].location) {
        CombatAreaHoldPosition* area =
            new (MemoryManager::GetSingleton().Allocate(sizeof(CombatAreaHoldPosition), 0, false)) CombatAreaHoldPosition(this, areas);
        area->package = apPackage;
        holdPositionAreas.Add(area);
    }
}
}   // namespace f4m_1408a0c10
