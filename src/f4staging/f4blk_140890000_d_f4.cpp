// src/f4staging/f4blk_140890000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x14089d3b0
namespace f4m_14089d3b0 {
class Actor;
class CombatGroup;
class CombatBlackboard;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFile;

// src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied by value into the lookup proxy.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    bool IsValid() const { return this->iBits != 0; }
};

typedef BSPointerHandle<Actor> ActorHandle;

// The handle that names no object.
extern const ActorHandle DAT_1438cce04;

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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A cached object, or the handle to look it up by when nothing is cached.
template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    ActorHandle handle;

    CombatHandlePtrProxy(T* apCached, const ActorHandle& ahFallback)
        : pObject(apCached)
        , handle(apCached ? DAT_1438cce04 : ahFallback) {}
};

// Holds a reference to the looked-up object for as long as it is in scope.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) : spObject()
    {
        if (arProxy.handle.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.handle, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (CombatState, reduced)
class CombatState {
public:
    void Update();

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
    uint32_t unk68;
    bool unk6c;
};

class CombatInventory {
public:
    void Update();
};

class CombatBehaviorController {
public:
    void Update();
};

// src: PC_PDB_2019 COMBAT_STANCE
enum COMBAT_STANCE {
    COMBAT_STANCE_NONE = 0
};

// src: PC_PDB_2019 (CombatEventSource, reduced)
class CombatEventSource {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    BSSpinLock lock;  // +0x30
    uint64_t unk38;
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController : public CombatEventSource {
public:
    bool CheckShouldUpdate();
    void FirstUpdate();
    bool UpdateStance();
    void Update();

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle()); }

protected:
    void UpdateCombatArea();
    void UpdateAimControllers();
    void UpdateViewControllers();

public:
    CombatGroup* pCombatGroup;                    // +0x40
    CombatState* pCombatState;                    // +0x48
    CombatInventory* pCombatInventory;            // +0x50
    CombatBlackboard* pCombatBlackboard;          // +0x58
    CombatBehaviorController* pBehaviorController;  // +0x60
    ActorHandle hAttacker;                        // +0x68
    ActorHandle hTarget;                          // +0x6c
    ActorHandle hLastTarget;                      // +0x70
    COMBAT_STANCE eCurrentStance;                 // +0x74
    COMBAT_STANCE eDesiredStance;                 // +0x78
    TESCombatStyle* pCurrentCombatStyle;          // +0x80
    uint64_t UpdateTimer;                         // +0x88
    float fLowMovementDelta;                      // +0x90
    uint64_t AimControllerArray[3];               // +0x98
    CombatAimController* pActiveAimController;    // +0xb0
    CombatAimController* pCurrentAimController;   // +0xb8
    uint64_t ViewControllerArray[3];              // +0xc0
    CombatViewController* pActiveViewController;  // +0xd8
    uint64_t CombatAreaArray[3];                  // +0xe0
    CombatArea* pActiveCombatArea;                // +0xf8
    uint64_t TargetSelectorArray[3];              // +0x100
    CombatTargetSelector* spDefaultTargetSelector;  // +0x118
    CombatTargetSelector* pActiveTargetSelector;  // +0x120
    uint64_t CombatObjectArray[3];                // +0x128
    uint64_t BehaviorTreeMap[6];                  // +0x140
    uint32_t uiCacheCount;                        // +0x170
    NiPointer<Actor> spCachedAttacker;            // +0x178
    NiPointer<Actor> spCachedTarget;              // +0x180
    bool bFirstUpdate;                            // +0x188
    bool bStopCombat;                             // +0x189
    bool bStoppingCombat;                         // +0x18a
    bool bPaused;                                 // +0x18b
    bool bInactive;                               // +0x18c
};

// src: PC_PDB_2019 0x14089d3b0
void CombatController::Update()
{
    if (CheckShouldUpdate()) {
        BSAutoLock<BSSpinLock> locker(lock);
        CombatHandlePtr<Actor> spattacker(GetAttacker());
        const bool bWasFirstUpdate = !bFirstUpdate;
        if (!bFirstUpdate) {
            FirstUpdate();
            bFirstUpdate = true;
        }
        pCombatState->Update();
        if (!bStopCombat && !bPaused && !bWasFirstUpdate && !pCombatState->unk6c) {
            UpdateCombatArea();
            pCombatInventory->Update();
            pBehaviorController->Update();
            UpdateAimControllers();
            UpdateViewControllers();
            if (eCurrentStance != eDesiredStance && eDesiredStance) {
                UpdateStance();
            }
            hLastTarget = hTarget;
        }
    }
}
}   // namespace f4m_14089d3b0

// @f4 0x14089d540
namespace f4m_14089d540 {
class ExtraDataList
{
public:
    void AddBadPositionExtra();
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xd0];
    ExtraDataList* pExtraDataList;
};

bool FUN_140daf800(Actor* apActor);

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
};

extern float DAT_14371d0a8;
extern float DAT_145ac7a08;

struct AITimer
{
    float fStartTime;
    float fTargetTime;

    void SetTimer(float afDuration)
    {
        fTargetTime = (DAT_145ac7a08 + afDuration) - fStartTime;
    }

    float GetEndTime() const { return fStartTime + fTargetTime; }
    void SetLowTimer() { fTargetTime = (DAT_145ac7a08 + DAT_14371d0a8) - fStartTime; }
    bool IsExpired() const
    {
        return (DAT_145ac7a08 - fStartTime) >= fTargetTime;
    }
};

class CombatState
{
public:
    void UpdateLow();
};

class CombatBehaviorController
{
public:
    void Update();
};

class CombatController
{
public:
    unsigned char pad00[0x48];
    CombatState* pCombatState;
    unsigned char pad50[0x10];
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char pad70[0x18];
    AITimer UpdateTimer;
    float fLowMovementDelta;
    unsigned char pad94[0xe4];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }

    bool CheckShouldUpdate();
    void FirstUpdate();
    void UpdateLow();

protected:
    void UpdateCombatArea();
};

// src: PC_PDB_2019 0x14089d540
void CombatController::UpdateLow()
{
    if (!CheckShouldUpdate())
        return;

    if (!bFirstUpdate)
    {
        FirstUpdate();
        bFirstUpdate = true;
    }

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetTarget());

    if (fLowMovementDelta < 0.0f)
    {
        UpdateTimer.SetLowTimer();
        fLowMovementDelta = 0.0f;
    }

    if (UpdateTimer.IsExpired())
    {
        pCombatState->UpdateLow();
        UpdateCombatArea();
        pBehaviorController->Update();

        if (FUN_140daf800(spattacker.get()))
        {
            fLowMovementDelta = (DAT_145ac7a08 - UpdateTimer.GetEndTime()) + DAT_14371d0a8;
            spattacker->pExtraDataList->AddBadPositionExtra();
        }

        UpdateTimer.SetLowTimer();
    }
}
}   // namespace f4m_14089d540

// @f4 0x14089d990
namespace f4m_14089d990 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
struct Unknown14089d990HashMap {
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
class Unknown14089d990Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class EffectItem;

// The base of combat events.  src: PC_PDB_2019 CombatEventT
template <class T>
class CombatEventT {
};

// Sent when the actor is hit.  src: PC_PDB_2019 CombatActorHitEvent
class CombatActorHitEvent : public CombatEventT<CombatActorHitEvent> {
public:
    CombatActorHitEvent(Actor* apAttacker, Actor* apTarget) : pAttacker(apAttacker), pTarget(apTarget) {}

    Actor* pAttacker;
    Actor* pTarget;
};

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
protected:
    // src: f4decomp_symbols.json (CombatEventSource::NotifyInternal<const CombatActorHitEvent>)
    template <class T>
    bool NotifyInternal(T& arEvent);

public:
    Unknown14089d990HashMap Map;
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
    // src: f4decomp_symbols.json (CombatController::AttackedBy)
    void AttackedBy(Actor* apAttacker);
    void TakeHit(Actor* apAttacker, EffectItem*);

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
    Unknown14089d990Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown14089d990Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown14089d990Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown14089d990Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown14089d990Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown14089d990HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Notes the attacker and tells the listeners that this actor was hit.
// src: PC_PDB_2019 0x14089d990
void CombatController::TakeHit(Actor* apAttacker, EffectItem*)
{
    AttackedBy(apAttacker);
    NotifyInternal<const CombatActorHitEvent>(CombatActorHitEvent(apAttacker, CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker)));
}
}   // namespace f4m_14089d990

// @f4 0x14089da50
namespace f4m_14089da50 {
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
struct Unknown14089da50HashMap {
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
class Unknown14089da50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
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
    Unknown14089da50HashMap Map;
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
    void AttackedBy(Actor* apAttacker);
    // src: f4decomp_symbols.json (CombatController::SetInactive)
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
    Unknown14089da50Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown14089da50Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown14089da50Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown14089da50Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown14089da50Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown14089da50HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Makes the controller active, tells the combat state about the attacker and tells the group that its member was
// attacked.
// src: PC_PDB_2019 0x14089da50
void CombatController::AttackedBy(Actor* apAttacker)
{
    SetInactive(false);
    pCombatState->DamagedByAttacker(apAttacker, 0.0f);
    if (pCombatGroup) {
        pCombatGroup->NotifyMemberAttacked(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker), apAttacker);
    }
}
}   // namespace f4m_14089da50

// @f4 0x14089df70
namespace f4m_14089df70 {
class HandleManager;

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        enum
        {
            INDEX_MASK = (1u << 21) - 1,
            AGE_MASK = ((1u << 5) - 1) << 21,
            IN_USE_BIT = 1u << 26
        };
        unsigned int iHandle = ahHandle.iBits;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & INDEX_MASK;
            unsigned int uiAge = iHandle & AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & IN_USE_BIT) || (rEntry.iBits & AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                                             // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        // with a cached pointer the handle is left empty
        hObject.iBits = (apObject ? DAT_1438cce04 : ahObject).iBits;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};

class CombatGroup
{
public:
    bool IsTarget(Actor* apActor) const;
};

class CombatUtilities
{
public:
    static float CalculateBoundDistanceSquared(const TESObjectREFR& arRef, const NiPoint3& arPoint);
};

extern SettingT<GameSettingCollection> fCombatTargetRefValidMinDistance;

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*, BSTDefaultScatterTable> delegates; // name and value type inferred
    BSSpinLock Lock; // name inferred from Register
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    bool CheckValidTarget(TESObjectREFR& arRef) const;

    CombatGroup* pCombatGroup;                                                   // +40
    class CombatState* pCombatState;                                             // +48
    class CombatInventory* pCombatInventory;                                     // +50
    class CombatBlackboard* pCombatBlackboard;                                   // +58
    class CombatBehaviorController* pBehaviorController;                         // +60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;            // +68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;              // +6C
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;          // +70
    COMBAT_STANCE eCurrentStance;                                                // +74
    COMBAT_STANCE eDesiredStance;                                                // +78
    class TESCombatStyle* pCurrentCombatStyle;                                   // +80
    AITimer UpdateTimer;                                                         // +88
    float fLowMovementDelta;                                                     // +90
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;     // +98
    class CombatAimController* pActiveAimController;                             // +B0
    class CombatAimController* pCurrentAimController;                            // +B8
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;   // +C0
    class CombatViewController* pActiveViewController;                           // +D8
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;       // +E0
    class CombatArea* pActiveCombatArea;                                         // +F8
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;   // +100
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;               // +118
    class CombatTargetSelector* pActiveTargetSelector;                           // +120
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;   // +128
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;      // +140
    unsigned int uiCacheCount;                                                   // +170
    NiPointer<Actor> spCachedAttacker;                                           // +178
    NiPointer<Actor> spCachedTarget;                                             // +180
};

// src: PC_PDB_2019 0x14089df70
bool CombatController::CheckValidTarget(TESObjectREFR& arRef) const
{
    bool bValid = false;
    Actor* pActor = arRef.cFormType == 0x41 ? static_cast<Actor*>(&arRef) : 0;
    if (pActor)
    {
        if (pCombatGroup)
            bValid = pCombatGroup->IsTarget(pActor);
    }
    else
    {
        float fMinDistance = fCombatTargetRefValidMinDistance.uValue.f;
        Actor* pAttacker = CombatHandlePtr<Actor>(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker));
        bValid = CombatUtilities::CalculateBoundDistanceSquared(arRef, pAttacker->data.Location) > fMinDistance * fMinDistance;
    }
    return bValid;
}
}   // namespace f4m_14089df70
