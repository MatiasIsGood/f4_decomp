// src/f4staging/f4blk_140d70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d7f1f0
namespace f4m_140d7f1f0 {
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


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct UnknownLZSinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    UnknownLZSinkArray sinks;
    UnknownLZSinkArray pendingRegisters;
    UnknownLZSinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
class TESWorldSpace;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    // src: PC_PDB_2019 TESObjectREFR::GetWorldspace
    TESWorldSpace* GetWorldspace();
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


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// Extra data attached to a reference.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x140097fc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetForcedLandingMarker();
};

// A worldspace.  src: PC_PDB_2019 TESWorldSpace
class TESWorldSpace {
public:
    // src: PC_PDB_2019 TESWorldSpace::FindClosestLandingZone
    TESObjectREFR* FindClosestLandingZone(const NiPoint3& arLocation, bool abLand, bool abCrash);
    // src: PC_PDB_2019 TESWorldSpace::FindClosestLandingZones
    void FindClosestLandingZones(const NiPoint3& arLocation, TESObjectREFR*& arpClosestLandMarker, TESObjectREFR*& arpClosestCrashMarker);
};

// An actor.  src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    TESObjectREFR* FindClosestLandingZone(const NiPoint3& arLocation, bool abLand, bool abCrash);
    void FindClosestLandingZones(const NiPoint3& arLocation, TESObjectREFR*& arpClosestLandMarker, TESObjectREFR*& arpClosestCrashMarker);
};
// Both markers are the forced landing marker if the actor has one, else the closest ones of its worldspace.
// src: PC_PDB_2019 0x140d7f1f0
void Actor::FindClosestLandingZones(const NiPoint3& arLocation, TESObjectREFR*& arpClosestLandMarker, TESObjectREFR*& arpClosestCrashMarker)
{
    arpClosestLandMarker = nullptr;
    arpClosestCrashMarker = nullptr;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > splandingMarker(spExtraList->GetForcedLandingMarker());
    if (splandingMarker) {
        arpClosestLandMarker = arpClosestCrashMarker = splandingMarker;
    } else {
        TESWorldSpace* pWorldSpace = GetWorldspace();
        if (pWorldSpace) {
            pWorldSpace->FindClosestLandingZones(arLocation, arpClosestLandMarker, arpClosestCrashMarker);
        }
    }
}
}   // namespace f4m_140d7f1f0

// @f4 0x140d7f980
namespace f4m_140d7f980 {
class Actor;
class ActorValueInfo;
class BGSScene;
class Calendar;
class IAIWorldLocation;
class NiAVObject;
class TESObjectCELL;
struct PackageTarget;

class TESForm
{
public:
    bool IsCreated() const;
};

class TESPackage : public TESForm
{
public:
    bool GetUnlockDoorsAtEnd();
    bool IsInterruptPackage();
    int GetInitialTargetCount();

    unsigned char formData[0x24];
    unsigned char packageType;
    unsigned char packageData[0x1b];
    PackageTarget* target;
};

struct ActorValueOwner;
struct ActorValueOwnerVirtuals
{
    void* destructor;
    float (*getValue)(const ActorValueOwner*, const ActorValueInfo&);
    void* unused[7];
    void (*setValue)(ActorValueOwner*, const ActorValueInfo&, float);
};

struct ActorValueOwner
{
    const ActorValueOwnerVirtuals* virtuals;
};

class ActorValue
{
public:
    unsigned char values[0x278];
    ActorValueInfo* packageOverride;
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

struct BSHandleRefObject;
struct BSHandleRefObjectVirtuals
{
    void* destructor;
    void (*deleteThis)(BSHandleRefObject*);
};

struct BSHandleRefObject
{
    const BSHandleRefObjectVirtuals* virtuals;
    long refCount;
    void DecRef()
    {
        if ((static_cast<unsigned long>(_InterlockedDecrement(&refCount)) & 0x3ff) == 0)
            virtuals->deleteThis(this);
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle
{
public:
    unsigned bits;
};

template <class T, class Handle> class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class ExtraDataList
{
public:
    void RemoveFollower(ActorHandle);
};

enum FORM_TYPE : unsigned char
{
    kActorReference = 0x41,
};

struct ActorVirtuals
{
    void* formSlots[0x2e0 / sizeof(void*)];
    BGSScene* (*getCurrentScene)(Actor*);
    void* referenceSlots[(0x460 - 0x2e8) / sizeof(void*)];
    NiAVObject* (*get3D)(const Actor*);
    void* actorSlots[(0x600 - 0x468) / sizeof(void*)];
    bool (*isDead)(const Actor*, bool);
    void* processSlots[(0x800 - 0x608) / sizeof(void*)];
    void (*stopCombat)(Actor*);
};

class TESObjectREFR : public TESForm
{
public:
    const ActorVirtuals* virtuals;
    unsigned char formData[0x12];
    FORM_TYPE formType;
    unsigned char formTail[5];
    BSHandleRefObject handleRef;
    unsigned char referenceInterfaces[0x28];
    ActorValueOwner valueOwner;
    unsigned char referenceData[0x58];
    TESObjectCELL* parentCell;
    unsigned char angles[0x10];
    NiPoint3 position;
    unsigned char positionTail[0x24];
    ExtraDataList* extraList;
    unsigned char referenceTail[8];
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* reference;
};

bool ResolveHandle_14000ac90(const unsigned*, SmartPtr_14000ac90&);

class ResolvedReference
{
public:
    explicit ResolvedReference(const unsigned* handle) : reference(Resolve(handle)) {}
    ~ResolvedReference()
    {
        if (reference)
            reference->handleRef.DecRef();
    }

    TESObjectREFR* const reference;

private:
    static TESObjectREFR* Resolve(const unsigned* handle)
    {
        SmartPtr_14000ac90 result = {nullptr};
        ResolveHandle_14000ac90(handle, result);
        return result.reference;
    }
};

enum SIT_SLEEP_STATE
{
    kNormal = 0,
    kSitting = 3,
    kSleeping = 7,
};

struct ActorState;
struct ActorStateVirtuals
{
    void* slots[0x120 / sizeof(void*)];
    SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
};

struct ActorState
{
    const ActorStateVirtuals* virtuals;
};

class bhkCharacterController
{
public:
    unsigned char controllerData[0x300];
    unsigned flags;
};

enum COMMAND_TYPE
{
    kNoCommand = 0,
};

enum PROCESS_LEVEL : unsigned
{
    kHighProcess = 0,
    kMiddleHighProcess = 1,
    kMiddleLowProcess = 2,
    kLowProcess = 3,
    kNoProcess = 4,
};

class AIProcess
{
public:
    bool QBlockPackageEvalForCompanionCommand(Actor&);
    void SetLastTimeProcessed(float, bool);
    void SetCommandPackage(TESPackage*);
    void SetCommandType(COMMAND_TYPE);
    bool IsAFollower() const;
    void ClearCurrentPackage(Actor&);
    void ClearCurrentDataforProcess(Actor*);
    bool CheckforNewPackage(Actor*, bool);
    void ChangePackage(Actor*, TESPackage*);
    bhkCharacterController* GetCharController();
    void SetCurrentActionComplete(bool);
    void SetProcedureEvalTimer(float);
    void SetSandboxLocation(const IAIWorldLocation*);

    PROCESS_LEVEL GetProcessLevel() const { return static_cast<PROCESS_LEVEL>(level); }

    const unsigned char* processData[2];
    unsigned char lowProcessData[0x10];
    TESPackage* currentPackage;
    unsigned char packageState[0xb7];
    unsigned char level;
};

struct ActorRuntimeFlags
{
    enum Bit
    {
        kDeferredPackageBit = 2,
        kInteractionOverride = 0x10,
    };

    bool IsPackageEvaluationDeferred() const { return (bits >> kDeferredPackageBit) & 1; }
    void ClearPackageEvaluationDeferred() { bits &= ~(1u << kDeferredPackageBit); }
    void ClearInteractionOverride() { bits &= ~kInteractionOverride; }

    unsigned bits;
};

struct ActorPackageFlags
{
    enum
    {
        kEvaluationPending = 0x10000,
        kResetPending = 0x20000,
    };

    void QueueEvaluation(bool resetAI)
    {
        bits |= kEvaluationPending;
        bits = resetAI ? bits | kResetPending : bits & ~kResetPending;
    }

    void ClearPendingEvaluation() { bits &= ~(kEvaluationPending | kResetPending); }

    unsigned bits;
};

class Actor : public TESObjectREFR
{
public:
    void EvaluatePackage(bool immediate, bool resetAI);
    void SetCommandState(bool, bool);
    ActorHandle GetActorHandle();
    TESPackage* GetCurrentEditorPackage();
    void EndInterruptPackage(bool);
    void StopInteractingQuick(bool, bool, bool);

    PROCESS_LEVEL GetProcessLevel() const
    {
        return currentProcess ? currentProcess->GetProcessLevel() : kNoProcess;
    }
    bool IsMiddleHighProcess() const
    {
        return currentProcess && currentProcess->GetProcessLevel() == kMiddleHighProcess;
    }

    unsigned char magicTarget[0x18];
    ActorState actorState;
    unsigned char actorInterfaces[0x1a0];
    ActorPackageFlags packageFlags;
    unsigned char actorData[0x2c];
    AIProcess* currentProcess;
    unsigned char processData[0x20];
    Actor* combatTarget;
    unsigned char combatData[0x110];
    ActorRuntimeFlags stateFlags;
};

class PlayerCharacter
{
public:
    bool GetUnderAIControl();
};

class TESDataHandler
{
public:
    typedef bool (*ReferenceVisitor)(TESObjectREFR*, __int64);
    void EnumReferencesCloseToPoint(TESObjectCELL*, const NiPoint3&, float, const NiPoint3&, float,
                                    ReferenceVisitor, __int64);
};

namespace AIProcessUtils
{
    bool UnLockDoorsatLocation(TESObjectREFR*, __int64);
}

unsigned* AIProcess_GetCurrentFurnitureHandle(void*, unsigned*);
void SetByteBitAtDEMask1(unsigned char*, bool);
void SetByteBitAtDEMask20(unsigned char*, bool);
bool HasOptionalByteAt8Offset4B8(const unsigned char* const*);
extern "C" float FUN_140d1dae0(Calendar*);
extern "C" unsigned* FUN_140e2a230(AIProcess*, unsigned*);
extern "C" void FUN_140e2a380(AIProcess*, int);
extern "C" TESPackage* FUN_140e2a710(AIProcess*);

extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern Calendar* DAT_1458d0ac0;
extern TESDataHandler* DAT_1458cf080;
extern __declspec(thread) Actor* DAT_146a8c720;

static_assert(offsetof(TESObjectREFR, handleRef) == 0x20, "reference count layout");
static_assert(offsetof(TESObjectREFR, valueOwner) == 0x58, "actor values layout");
static_assert(offsetof(TESObjectREFR, parentCell) == 0xb8, "reference cell layout");
static_assert(offsetof(TESObjectREFR, position) == 0xd0, "reference position layout");
static_assert(offsetof(TESObjectREFR, extraList) == 0x100, "extra data layout");
static_assert(offsetof(Actor, actorState) == 0x128, "actor state layout");
static_assert(offsetof(Actor, packageFlags) == 0x2d0, "package flags layout");
static_assert(offsetof(Actor, currentProcess) == 0x300, "AI process layout");
static_assert(offsetof(Actor, combatTarget) == 0x328, "combat layout");
static_assert(offsetof(Actor, stateFlags) == 0x440, "actor flags layout");
static_assert(offsetof(AIProcess, level) == 0xdf, "process level layout");

// src: known actor package evaluation symbol
void Actor::EvaluatePackage(bool immediate, bool resetAI)
{
    const unsigned controllerInteraction = 0x800;
    const unsigned char preservedPackageType = 0x27;

    if (virtuals->isDead(this, true))
        return;

    if (!resetAI) {
        ActorValueInfo& overrideValue = *BSTSingletonImplicit<ActorValue>::QInstance().packageOverride;
        if (valueOwner.virtuals->getValue(&valueOwner, overrideValue) > 0.0f ||
            (currentProcess && currentProcess->QBlockPackageEvalForCompanionCommand(*this)))
            return;
    }

    if (this == DAT_1459d6fd0) {
        if (!DAT_145aa4388->GetUnderAIControl())
            return;
        unsigned furniture;
        if (currentProcess && *AIProcess_GetCurrentFurnitureHandle(currentProcess, &furniture) != DAT_1438cce04)
            return;
    }

    if (!immediate) {
        packageFlags.QueueEvaluation(resetAI);
        if (!currentProcess)
            return;
        return currentProcess->SetLastTimeProcessed(FUN_140d1dae0(DAT_1458d0ac0) - 1.0f, false);
    }

    if (stateFlags.IsPackageEvaluationDeferred()) {
        if (GetProcessLevel() == kHighProcess || IsMiddleHighProcess()) {
            if (this == DAT_146a8c720 || !virtuals->get3D(this))
                return;
        }
        stateFlags.ClearPackageEvaluationDeferred();
    }

    const SIT_SLEEP_STATE sitSleep = actorState.virtuals->getSitSleepState(&actorState);
    if (resetAI) {
        SetCommandState(false, false);
        ActorValueInfo& overrideValue = *BSTSingletonImplicit<ActorValue>::QInstance().packageOverride;
        valueOwner.virtuals->setValue(&valueOwner, overrideValue, 0.0f);
        stateFlags.ClearInteractionOverride();
        if (combatTarget)
            virtuals->stopCombat(this);

        if (currentProcess) {
            currentProcess->SetCommandPackage(nullptr);
            currentProcess->SetCommandType(kNoCommand);

            TESPackage* activePackage = currentProcess->currentPackage;
            if (activePackage && activePackage->GetUnlockDoorsAtEnd()) {
                const float radius = 5000.0f;
                DAT_1458cf080->EnumReferencesCloseToPoint(parentCell, position, radius, position, radius,
                                                           AIProcessUtils::UnLockDoorsatLocation,
                                                           reinterpret_cast<__int64>(this));
            }

            if (currentProcess->IsAFollower()) {
                unsigned leaderHandle;
                const unsigned* leader = FUN_140e2a230(currentProcess, &leaderHandle);
                const ResolvedReference leaderReference(leader);
                if (TESObjectREFR* reference = leaderReference.reference) {
                    Actor* leaderActor = reference->formType == kActorReference ? static_cast<Actor*>(reference) : nullptr;
                    if (leaderActor) {
                        ExtraDataList& leaderExtra = *leaderActor->extraList;
                        leaderExtra.RemoveFollower(GetActorHandle());
                    }
                }
            }

            TESPackage* editorPackage = GetCurrentEditorPackage();
            if (editorPackage && editorPackage->IsCreated())
                editorPackage = nullptr;
            EndInterruptPackage(false);
            if (currentProcess->currentPackage && !virtuals->getCurrentScene(this)) {
                currentProcess->ClearCurrentPackage(*this);
                currentProcess->ClearCurrentDataforProcess(this);
            }
            SetByteBitAtDEMask1(reinterpret_cast<unsigned char*>(currentProcess), false);
            currentProcess->CheckforNewPackage(this, true);
            AIProcess* evaluatedProcess = currentProcess;
            if (editorPackage && evaluatedProcess->currentPackage != editorPackage) {
                evaluatedProcess->ChangePackage(this, editorPackage);
                SetByteBitAtDEMask20(reinterpret_cast<unsigned char*>(currentProcess), false);
            }

            if (!HasOptionalByteAt8Offset4B8(currentProcess->processData) &&
                sitSleep != kNormal && sitSleep != kSitting && sitSleep != kSleeping) {
                bhkCharacterController* controller = currentProcess ? currentProcess->GetCharController() : nullptr;
                if (controller)
                    controller->flags &= ~controllerInteraction;
                StopInteractingQuick(false, true, true);
            }
        }

        if (currentProcess && currentProcess->GetProcessLevel() != kHighProcess) {
            const float time = FUN_140d1dae0(DAT_1458d0ac0);
            currentProcess->SetLastTimeProcessed(time - 1.0f, false);
        }
        if (currentProcess && currentProcess->currentPackage && currentProcess->currentPackage->target) {
            const int targetCount = currentProcess->currentPackage->GetInitialTargetCount();
            FUN_140e2a380(currentProcess, targetCount);
        }
    } else {
        if (sitSleep != kNormal && sitSleep != kSitting && sitSleep != kSleeping)
            return;
        if (!currentProcess)
            goto clearSandbox;
        TESPackage* activePackage = FUN_140e2a710(currentProcess);
        if ((activePackage && activePackage->packageType == preservedPackageType) ||
            (currentProcess->currentPackage && currentProcess->currentPackage->IsInterruptPackage()))
            goto clearSandbox;
        currentProcess->ClearCurrentDataforProcess(this);
        currentProcess->SetCurrentActionComplete(true);
        if (!currentProcess->CheckforNewPackage(this, true))
            currentProcess->SetProcedureEvalTimer(0.0f);
        if (GetProcessLevel() != kHighProcess) {
            const float time = FUN_140d1dae0(DAT_1458d0ac0);
            currentProcess->SetLastTimeProcessed(time - 1.0f, false);
        }
    }
    packageFlags.ClearPendingEvaluation();

clearSandbox:
    if (currentProcess)
        currentProcess->SetSandboxLocation(nullptr);
}
}   // namespace f4m_140d7f980
