// src/f4staging/f4blk_140e70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140e701e0
namespace f4m_140e701e0 {
class Actor;
class HandleManager;

class TESPackage
{
public:
    bool GetShouldReserveTarget() const;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther)
    {
        uiHandle = arOther.uiHandle;
        return *this;
    }
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return uiHandle != arOther.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// The intrusive reference count every handle-managed object carries.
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
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;      // +0x08
    uint32_t uiFormFlags;    // +0x10
    uint32_t uiFormID;       // +0x14
    uint16_t usInGameFlags;  // +0x18
    uint8_t ucFormType;      // +0x1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned int SetFirstFreeMarkerReserved(Actor* apActor, bool abReserve);
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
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
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One slot of the global handle table.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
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
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }};

typedef BSPointerHandle<TESObjectREFR> RefHandle;

// The package an actor is running and the reference it is aimed at.
struct ActorPackage
{
    void SetTarget(RefHandle ahTarget) { hTarget = ahTarget; }

    uint64_t uiPackageLock;  // +0x00
    TESPackage* pPackage;    // +0x08
    void* pPackageData;      // +0x10
    RefHandle hTarget;       // +0x18
    int32_t iCurrentProcedureIndex;  // +0x1c
    float fPackageStartTime;         // +0x20
    uint32_t uiModifiedFlags;        // +0x24
    uint64_t uiPackageState;         // +0x28
};

struct MiddleHighProcessData;
class AIProcess;

namespace MiddleHighUtil
{
    void ClearReservation(AIProcess& arProcess, MiddleHighProcessData& arData);
}

struct MiddleHighProcessData
{
    uint8_t aDataBeforeRunOncePackage[0x60];  // +0x00, not used here
    ActorPackage RunOncePackage;            // +0x60
    uint8_t aDataBeforeMarkerIndex[0x3dc];  // +0x90, not used here
    unsigned int uiReservedMarkerIndex;     // +0x46c
};

class AIProcess
{
public:
    ActorPackage* GetRunningPackage()
    {
        if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage)
        {
            return &pMiddleHigh->RunOncePackage;
        }
        return &CurrentPackage;
    }

    void SetTarget_MiddleHigh(Actor* apActor, RefHandle ahRef);

    void* pMiddleLow;                    // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
    void* pHigh;                         // +0x10
    ActorPackage CurrentPackage;         // +0x18
    float fHourLastProcessed;            // +0x48
    float fTimeAdjustmentsMade;          // +0x4c
    unsigned int iDateLastProcessed;     // +0x50
    void* pCachedValues;                 // +0x58
    int iNumberItemsActivate;            // +0x60
    void* pObjectListItem;               // +0x68 ObjectList
    void* pObjectListNext;
    void* pGenericLocationsItem;         // +0x78 GenericLocationsList
    void* pGenericLocationsNext;
    void* pAcquireObject;                // +0x88
    void* pSavedAcquireObject;           // +0x90
    float fEssentialDownTimer;           // +0x98
    float fDeathTime;                    // +0x9c
    float fTrackedDamage;                // +0xa0
    void* pItemBeingUsed;                // +0xa8
    float fCombatDelayTimerStart;        // +0xb0 fCombatDelayTimer
    float fCombatDelayTimerDuration;     // +0xb4
    RefHandle hFollowTarget;             // +0xb8
    RefHandle hTarget;                   // +0xbc
};

// src: PC_PDB_2019 0x140e701e0
void AIProcess::SetTarget_MiddleHigh(Actor* apActor, RefHandle ahRef)
{
    if (ahRef != hTarget)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, spref);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, sptarget);

        if (spref)
        {
            MiddleHighUtil::ClearReservation(*this, *pMiddleHigh);
        }

        GetRunningPackage()->SetTarget(ahRef);
        hTarget = ahRef;

        if (sptarget)
        {
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetShouldReserveTarget())
            {
                pMiddleHigh->uiReservedMarkerIndex = sptarget->SetFirstFreeMarkerReserved(apActor, true);
            }
        }
    }
}
}   // namespace f4m_140e701e0

// @f4 0x140e70310
namespace f4m_140e70310 {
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


// The null handle.  Read by AIProcess::ClearTarget (PC_PDB_2019 0x140e2a310).
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

class TESPackage;
class ActorPackageData;

// A package an actor runs.  src: PC_PDB_2019 ActorPackage
class ActorPackage {
public:
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags;
    unsigned char ucPreferredSpeed;
};

// A BSTArray of event sinks on the heap allocator.
struct UnknownE70310SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    UnknownE70310SinkArray sinks;
    UnknownE70310SinkArray pendingRegisters;
    UnknownE70310SinkArray pendingUnregisters;
    int8_t notifying;
};

struct ActorInventoryEvent;
class bhkNPCollisionObject;

// Process data of actors in the middle-high and high process levels.  src: PC_PDB_2019 MiddleHighProcessData
struct MiddleHighProcessData {
    BSTEventSource<ActorInventoryEvent> InventoryEventSource;
    NiPointer<bhkNPCollisionObject> spPoseBound;
    ActorPackage RunOncePackage;
};

struct MiddleLowProcessData;
struct HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;

// A singly linked list.  src: PC_PDB_2019 BSSimpleList<T>
template <class T>
class BSSimpleList {
public:
    T item;
    BSSimpleList* pNext;
};

// A timer.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e72d30
    ActorPackage* GetActorPackageThatIsRunning()
    {
        if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
            return &pMiddleHigh->RunOncePackage;
        }
        return &CurrentPackage;
    }

    void ClearTarget_MiddleHigh();

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// src: PC_PDB_2019 MiddleHighUtil
namespace MiddleHighUtil {
// src: PC_PDB_2019 ClearReservation
void ClearReservation(AIProcess& arProcess, MiddleHighProcessData& arData);
}

// Clears the target of the process and of the running package.
// src: PC_PDB_2019 0x140e70310
void AIProcess::ClearTarget_MiddleHigh()
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
        MiddleHighUtil::ClearReservation(*this, *pMiddleHigh);
    }
    GetActorPackageThatIsRunning()->hTarget = DAT_1438cce04;
    hTarget = DAT_1438cce04;
}
}   // namespace f4m_140e70310

// @f4 0x140e708a0
namespace f4m_140e708a0 {
// Runs the queued equip and unequip requests of an actor whose files have finished loading.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class TESForm;
class Actor;
class BGSEquipSlot;

// Instance data of an object; reference counted.  src: PC_PDB_2019 (class name)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        return newRefCount;
    }

    long refCount;
};

// An object form together with its instance data.  src: PC_PDB_2019 (class name)
class BGSObjectInstance {
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// A file being loaded in the background.  src: PC_PDB_2019 (class name)
class QueuedFile {
public:
    virtual ~QueuedFile();

    // src: PC_PDB_2019 0x141ca7d20
    bool GetAllChildrenFinished() const;

    uint32_t DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        return newRefCount;
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// src: PC_PDB_2019 (class name)
class ActorEquipManager {
public:
    // src: PC_PDB_2019 0x140e1bcd0
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, uint32_t stackID, uint32_t number, const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, bool locked);
    // src: PC_PDB_2019 0x140e1c0b0
    bool UnequipObject(Actor* actor, const BGSObjectInstance& object, uint32_t number, const BGSEquipSlot* slot, uint32_t stackID, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, const BGSEquipSlot* slotBeingReplaced);
};

extern ActorEquipManager* DAT_1459d75c8;

// One queued equip or unequip request.
struct QueuedEquipment {
    ~QueuedEquipment()
    {
        QueuedFile* loadingFile = file;
        if (loadingFile && loadingFile->DecRef() == 0) {
            delete loadingFile;
        }
    }

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    QueuedEquipment* next;
    TESForm* object;
    uint32_t stackID;
    uint32_t number;
    const BGSEquipSlot* slot;
    const BGSEquipSlot* slotBeingReplaced;
    uint8_t unk28;
    bool forceEquip;
    bool playSounds;
    bool applyNow;
    bool locked;
    QueuedFile* file;
    bool equip;
};

struct MiddleHighProcessData {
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
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    QueuedEquipment* equipmentQueue;
};

// src: PC_PDB_2019 (class name)
class AIProcess {
public:
    void ResolveEquipmentQueue(Actor* actor);

    uint64_t unk00;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e708a0
void AIProcess::ResolveEquipmentQueue(Actor* actor)
{
    if (!middleHigh || !middleHigh->equipmentQueue) {
        return;
    }
    QueuedEquipment** link = &middleHigh->equipmentQueue;
    for (QueuedEquipment* entry = *link; entry; entry = *link) {
        if (entry->file && !entry->file->GetAllChildrenFinished()) {
            link = &entry->next;
            continue;
        }
        *link = entry->next;
        if (entry->equip) {
            BGSObjectInstance instance(entry->object, 0);
            DAT_1459d75c8->EquipObject(actor, instance, entry->stackID, entry->number, entry->slot, false, entry->forceEquip, entry->playSounds, entry->applyNow, entry->locked);
        } else {
            BGSObjectInstance instance(entry->object, 0);
            DAT_1459d75c8->UnequipObject(actor, instance, entry->number, entry->slot, 0xFFFFFFFF, false, entry->forceEquip, entry->playSounds, entry->applyNow, entry->slotBeingReplaced);
        }
        delete entry;
    }
}
}   // namespace f4m_140e708a0
