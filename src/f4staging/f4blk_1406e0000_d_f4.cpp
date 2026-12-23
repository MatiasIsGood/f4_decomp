// src/f4staging/f4blk_1406e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1406ed110
namespace f4m_1406ed110 {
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
struct Unknown6ED110SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown6ED110SinkArray sinks;
    Unknown6ED110SinkArray pendingRegisters;
    Unknown6ED110SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// A form with bounds.  src: PC_PDB_2019 TESBoundObject
class TESBoundObject : public TESForm {
};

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


// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: f4decomp_symbols.json (AIProcess::SetIdleTimer)
    void SetIdleTimer(float afTime);
};

// A character; form type 0x41.  src: PC_PDB_2019 (Actor layout)
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::ClearLookAtTarget)
    void ClearLookAtTarget();

    // The bases and fields from 0x110 to 0x300 are not used here.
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
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* pCurrentProcess;
};

// The per-actor data of a running package.  src: PC_PDB_2019 ActorPackageData
class ActorPackageData {
public:
    virtual ~ActorPackageData();
};

// The per-actor data of a patrol package.  src: PC_PDB_2019 PatrolActorPackageData
class PatrolActorPackageData : public ActorPackageData {
public:
    // src: PC_PDB_2019 PatrolActorPackageData::PATROL_STATE
    enum PATROL_STATE {
    };

    // src: f4decomp_symbols.json (PatrolActorPackageData::GetCurrentReference)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentReference();

    PATROL_STATE eState;
    float fCurrentTimeAtReference;
};

class TESQuest;
class BGSPackageDataList;
class ActorPackage;
class IVisitProcedures;

// src: PC_PDB_2019 BGSProcessParams
struct BGSProcessParams {
    Actor& rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList& PackageData;
    ActorPackage& rActorPackage;
    IVisitProcedures& rVisitor;
};

// The state a procedure keeps while it runs.  src: PC_PDB_2019 IProcedureTreeExecState
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// src: PC_PDB_2019 BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>
template <class T, class Base>
class BGSTypedItem : public Base {
};

// The state of a running patrol.  src: PC_PDB_2019 BGSProcedurePatrolExecState
class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
};

// src: PC_PDB_2019 BGSProcessContext
class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// A patrol procedure.  src: PC_PDB_2019 BGSProcedurePatrol
class BGSProcedurePatrol {
protected:
    void StartAtRefBehavior(BGSProcessContext& arContext) const;
};

// Starts waiting at the current patrol point; the idle timer is cleared unless the point is a form of type 0x31.
// src: PC_PDB_2019 0x1406ed110
void BGSProcedurePatrol::StartAtRefBehavior(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.rParams.rProcessingActor;
    BGSProcedurePatrolExecState& rExecState = static_cast<BGSProcedurePatrolExecState&>(arContext.rExecState);
    AIProcess* pProcess = rActor.pCurrentProcess;
    if (pProcess) {
        rExecState.pPatrolData->fCurrentTimeAtReference = 0.0f;
        rExecState.pPatrolData->eState = static_cast<PatrolActorPackageData::PATROL_STATE>(3);
        rActor.ClearLookAtTarget();
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = rExecState.pPatrolData->GetCurrentReference();
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
        if (!spref || spref->data.pObjectReference->formType != 0x31) {
            pProcess->SetIdleTimer(0.0f);
        }
    }
}
}   // namespace f4m_1406ed110

// @f4 0x1406ed1d0
namespace f4m_1406ed1d0 {
class Actor;
class AIProcess;
class BGSPackageDataList;
class BGSProcedurePatrol;
class IProcedureTreeExecState;
class PatrolPathQueue;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

class TESBoundObject {};

class TESFurniture : public TESBoundObject {
public:
    bool CanSleepOn();
};

class TESObjectREFR {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    bool IsFurniture() const;

    unsigned char referenceBases[0x20];
    BSHandleRefObject handleRefObject;
    unsigned char referenceData[0xb0];
    TESBoundObject* baseObject;
};

class Actor : public TESObjectREFR {
public:
    unsigned char actorData[0x218];
    AIProcess* currentProcess;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRefCount() == 0)
            delete object;
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T>
class NiPointer {
public:
    template <class Handle>
    explicit NiPointer(const Handle& handle);
    ~NiPointer() {
        if (ptr)
            ptr->handleRefObject.DecRefCount();
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned int INDEX_BITS, unsigned int GENERATION_BITS>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class UntypedHandle>
class BSPointerHandle {
    UntypedHandle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>&, NiPointer<T>&);
};

template <class T>
template <class Handle>
NiPointer<T>::NiPointer(const Handle& handle) : ptr(nullptr) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

class PatrolActorPackageData {
public:
    ObjectRefHandle GetCurrentReference();
    bool SetNextReferenceForPatrol(bool repeatPatrol, bool skipQueuedPath);
};

class BGSAIWorldLocation {
public:
    virtual ~BGSAIWorldLocation();
    virtual bool IsRefAt(TESObjectREFR*) const;
};

class BGSAIWorldLocationRefRadius : public BGSAIWorldLocation {
public:
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>&, float radius, float height);
    bool IsRefAt(TESObjectREFR*) const override;

private:
    ObjectRefHandle reference;
    float radius;
    float height;
    float angleTolerance;
    bool checkHeading;
};

class IAITarget {
public:
    virtual ~IAITarget();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class BGSPackageDataBool : public IPackageData {
public:
    unsigned char valueFlags;
};

enum PACK_TARG_TYPE { PACK_TARG_REFERENCE };

class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);
};

class BGSPackageDataRef : public IAITarget, public IPackageData {
public:
    void* worldLocation;
    PackageTarget* target;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
public:
    void InitSit(IAITarget*);
    void InitSleep(IAITarget*);
};

class BGSProcedurePatrolExecState {
    friend class BGSProcedurePatrol;

public:
    virtual ~BGSProcedurePatrolExecState();

protected:
    float GetPatrolPointRadius() const;

private:
    float patrolPointRadius;
    PatrolActorPackageData* patrolData;
    IProcedureTreeExecState* travelState;
    BGSProcedureSitSleepExecState* furnitureState;
    BGSPackageDataRef furnitureTarget;
    BSTSmartPointer<BSPathingRequest> travelRequest;
    BSTSmartPointer<BSPathingRequest> queuedRequest;
    PatrolPathQueue* builtPathQueue;
    unsigned char otherPathingState[0x18];
    bool pathingActive;
    bool atReference;
};

struct BGSProcessContextData {
    Actor* actor;
    void* actorPackage;
    const BGSPackageDataList* packageDataList;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    BGSProcessContextData* data;
    BGSProcedurePatrolExecState* execState;
};

class BSFixedString {
public:
    const char* text;
};

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create();
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int&, uint64_t, unsigned int);
}

template <class K, class Creator, unsigned int Capacity, template <class> class Singleton>
class BSTFactoryManager {
public:
    struct Entry {
        K key;
        Creator* creator;
        Entry* next;
    };

    Entry* FindEntry(const K& key, unsigned int hash) const {
        if (entries) {
            Entry* entry = entries + ((entryCount - 1) & hash);
            if (entry && entry->next) {
                const char* name = key.text;
                do {
                    if (entry->key.text == name)
                        break;
                    entry = entry->next;
                    if (entry && entry == endEntry)
                        return nullptr;
                } while (entry);
                return entry;
            }
        }
        return nullptr;
    }

private:
    unsigned char tableData[0xc];
    unsigned int entryCount;
    unsigned char freeEntryData[8];
    Entry* endEntry;
    Entry inlineEntries[Capacity];
    Entry* entries;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit>
    ProcedureExecStateFactory;
extern const BSFixedString DAT_145a031f8;
extern const float DAT_14371c458;
extern const float DAT_142c54434;

void* PackageDataArray_GetAt_1406c09e0(void*, unsigned int, void*);

struct PackageDataArray {
    uint64_t* entries;
    unsigned char arrayData[0x10];
    bool usePointers;

    bool GetRepeatPatrol(const BGSPackageDataList* dataList) {
        const BGSPackageDataBool* repeat = static_cast<const BGSPackageDataBool*>(
            PackageDataArray_GetAt_1406c09e0(this, 2, const_cast<BGSPackageDataList*>(dataList)));
        return repeat ? (repeat->valueFlags & 2) != 0 : false;
    }
};

bool FUN_140dae8e0(const Actor*, BSTSmartPointer<BSPathingRequest>&); // GetCurrentPathingRequest
bool FUN_140daf860(const Actor*); // DidPathingFail
bool FUN_140daf7c0(const Actor*); // IsPathingComplete
void FUN_1406f0fe0(Actor*, AIProcess*, BSPathingRequest*, float distanceSq, float arrivalRadius); // UpdateMovementMode

class BGSProcedurePatrol {
public:
    virtual ~BGSProcedurePatrol();

protected:
    void TravelingToNextRef(BGSProcessContext&, bool) const;
    void StartTravelToRef(BGSProcessContext&, bool, bool) const;
    void StartAtRefBehavior(BGSProcessContext&) const;
    bool UpdateBuildQueue(BGSProcessContext&, const TESObjectREFR&, bool) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext&, bool) const;
    void ClearBuildQueueAndRequests(BGSProcessContext&) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext&, bool) const;

private:
    mutable PackageDataArray packageData;
};

// src: reasoned name from the patrol procedure and its travel-phase callees
void BGSProcedurePatrol::TravelingToNextRef(BGSProcessContext& context, bool allowPathing) const {
    BGSProcedurePatrolExecState& state = *context.execState;
    Actor* actor = context.data->actor;
    BSTSmartPointer<BSPathingRequest> currentRequest;
    FUN_140dae8e0(actor, currentRequest);
    if (state.travelRequest.get() == currentRequest.get() && FUN_140daf860(actor)) {
        StartTravelToRef(context, allowPathing, false);
    } else if (AIProcess* process = actor->currentProcess) {
        NiPointer<TESObjectREFR> reference(state.patrolData->GetCurrentReference());

        if (TESObjectREFR* patrolPoint = reference.get()) {
            const float radius = state.GetPatrolPointRadius();
            const float distanceSq = actor->GetDistanceSqFromReference(patrolPoint, false, false, true);
            FUN_1406f0fe0(actor, process, nullptr, distanceSq, radius);
            if (reference.get() && reference.get()->IsFurniture() && !state.furnitureState) {
                TESFurniture* furniture = static_cast<TESFurniture*>(reference.get()->baseObject);
                ProcedureExecStateFactory& factory = BSTSingletonImplicit<ProcedureExecStateFactory>::QInstance();
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(DAT_145a031f8.text), 0);
                ProcedureExecStateFactory::Entry* entry = factory.FindEntry(DAT_145a031f8, hash);
                IBSTCreator<IProcedureTreeExecState>* creator = entry ? entry->creator : nullptr;
                BGSProcedureSitSleepExecState* furnitureState =
                    creator ? static_cast<BGSProcedureSitSleepExecState*>(creator->Create()) : nullptr;
                PackageTarget* target = state.furnitureTarget.target;
                state.furnitureState = furnitureState;
                target->SetTargType(PACK_TARG_REFERENCE);
                target->SetTargReference(reference.get());
                if (furniture->CanSleepOn())
                    state.furnitureState->InitSleep(&state.furnitureTarget);
                else
                    state.furnitureState->InitSit(&state.furnitureTarget);
            }
        }

        if (!state.furnitureState) {
            if (reference.get() && state.pathingActive) {
                PackageDataArray& patrolParameters = packageData;
                const bool repeatPatrol = patrolParameters.GetRepeatPatrol(context.data->packageDataList);
                const bool clearQueue = !UpdateBuildQueue(context, *reference.get(), repeatPatrol);
                bool startedTravel = false;
                const bool pathingComplete = FUN_140daf7c0(actor);

                if (pathingComplete) {
                    if (state.builtPathQueue && state.patrolData->SetNextReferenceForPatrol(repeatPatrol, false)) {
                        StartUsingQueuedBuiltPath(context, allowPathing);
                        startedTravel = true;
                        goto rebuildQueue;
                    }
                    if (!state.builtPathQueue)
                        goto advancePatrol;
                } else {
                    bool atReference;
                    {
                        const float arrivalPadding = DAT_14371c458;
                        const float radius = state.GetPatrolPointRadius() + arrivalPadding;
                        BGSAIWorldLocationRefRadius location(reference, radius, DAT_142c54434);
                        atReference = location.IsRefAt(actor);
                    }
                    if (!atReference)
                        goto finishPatrol;
                }

                if (!state.queuedRequest.get()) {
                advancePatrol:
                    const bool repeat = patrolParameters.GetRepeatPatrol(context.data->packageDataList);
                    if (state.patrolData->SetNextReferenceForPatrol(repeat, true)) {
                        StartTravelToRef(context, allowPathing, false);
                        startedTravel = true;
                        goto rebuildQueue;
                    } else if (pathingComplete) {
                        state.atReference = true;
                        context.SetNodeSucceeded();
                        goto rebuildQueue;
                    }
                }

            finishPatrol:
                if (clearQueue) {
                rebuildQueue:
                    ClearBuildQueueAndRequests(context);
                    if (startedTravel)
                        CreateQueueAndBuildPathToNextAndPathToFuture(context, repeatPatrol);
                }
            } else if (FUN_140daf7c0(actor)) {
                StartAtRefBehavior(context);
            }
        }
    }
}
}   // namespace f4m_1406ed1d0

// @f4 0x1406ed620
namespace f4m_1406ed620 {
// src: PC_PDB_2019 0x1406ed620

class TESObjectREFR;
class BGSPackageDataList;
class AIProcess;
class HandleManager;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    const char* pData;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspPointer);
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x12];
    uint8_t cFormType;
    char pad1b[0x5];
};

class TESBoundObject : public TESForm {};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xE0 - 0x30];
    TESBoundObject* pObjectReference;
    char pade8[0x110 - 0xE8];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char pad08[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual void Vf38();
    virtual void Vf40();
    virtual void Vf48();
    virtual void Vf50();
    virtual void Vf58();
    virtual void Vf60();
    virtual void Vf68();
    virtual void Vf70();
    virtual void Vf78();
    virtual void Vf80();
    virtual void Vf88();
    virtual void Vf90();
    virtual void Vf98();
    virtual void VfA0();
    virtual void VfA8();
    virtual void VfB0();
    virtual void VfB8();
    virtual void VfC0();
    virtual void VfC8();
    virtual void VfD0();
    virtual void VfD8();
    virtual void VfE0();
    virtual void VfE8();
    virtual void VfF0();
    virtual void VfF8();
    virtual void Vf100();
    virtual void Vf108();
    virtual void Vf110();
    virtual void Vf118();
    virtual int GetFurnitureState() const; // +0x120
    uint32_t uiStateFlags;
    uint32_t pad0c;
    unsigned int GetSitSleepState() const { return (uiStateFlags >> 14) & 7; }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool IsCloseTo(const BSPathingLocation& arOther, float afDistance) const;
    char pad00[0x2A];
    uint8_t ucFlags;
    char pad2b[0x5];
};

class PathingRequest
{
public:
    virtual ~PathingRequest();
    long uiRefCount;
    char pad0c[0x58 - 0xC];
    BSPathingLocation kGoal;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
    const BSTSmartPointer& operator=(T* apPtr);
    void Reset()
    {
        T* p = pPtr;
        if (p) {
            pPtr = 0;
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                delete p;
            }
        }
    }
    T* get() const { return pPtr; }
    T* pPtr;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

class BGSProcessParams
{
public:
    Actor* pActor;
    void* pad08;
    BGSPackageDataList* pDataList;
    void* pCleanUp;
    void* pad20;
    float fTimeDelta;
};

class PatrolActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentReference();
    bool SetNextReferenceForPatrol(bool abLoop, bool abReverse);
    char pad00[0xC];
    float fTimeAtPoint;
};

struct ProcedureCleanUpContext
{
    Actor* pActor;
    void* pCleanUp;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(ProcedureCleanUpContext& arContext);
};

class BGSProcessContext;

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<TESObjectREFR> ahMarker, bool abFlag);
    void Process(BGSProcessContext& arContext);
};

class BGSProcedurePatrolExecState : public IProcedureTreeExecState
{
    friend class BGSProcedurePatrol;
protected:
    float GetPatrolPointRadius() const;
public:
    char pad08[0x8];
    PatrolActorPackageData* pPatrolData;              // +10
    BGSProcedureUseIdleMarkerExecState* pIdleState;   // +18
    char pad20[0x48 - 0x20];
    BSTSmartPointer<PathingRequest> spPathRequest;    // +48
    char pad50[0x8];
    void* pQueuedPath;                                // +58
    char pad60[0x70 - 0x60];
    void* pPendingRequest;                            // +70
    char pad78;
    bool bAtPatrolPoint;                              // +79
};

class BGSProcessContext
{
public:
    BGSPackageDataList* GetDataList() const { return rParams.pDataList; }
    BGSProcessParams& rParams;
    BGSProcedurePatrolExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key kKey;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xC];
    unsigned int uiCapacity;    // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;           // +18
    char pad20[0x1820 - 0x20];
    Entry* pEntries;            // +1820
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactory;

class BGSProcedureTreeExecStateFactory
{
public:
    static void DestroySafe(IProcedureTreeExecState* apState);
};

struct BGSPackageDataBool
{
    void* vtable;
    uint8_t bFlag0 : 1;
    uint8_t bLoop : 1;
};

// BGSProcedureBase::ParameterArray::GetParam
BGSPackageDataBool* FUN_1406c09e0(void* apArray, uint32_t auiIndex, BGSPackageDataList* apList);
// BGSProcessContext::SetNodeSucceeded
void FUN_1407170e0(BGSProcessContext* apContext);
// Actor::GetCurrentPathingSolution
void FUN_140dae8e0(Actor* apActor, BSTSmartPointer<PathingRequest>& arspRequest);
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e753a0();  // GetOccupiedFurniture
    void SetPickNewIdle(bool abPick);
};

extern "C" Pathing* DAT_1458cd038;
extern "C" float DAT_14371c458;
extern "C" BSFixedString DAT_145a03200;

class BGSProcedurePatrol
{
protected:
    void AtRef(BGSProcessContext& arContext, bool abRideHorse) const;
    void StartTravelToRef(BGSProcessContext& arContext, bool abRideHorse, bool abFlag) const;
    void StartAtRefBehavior(BGSProcessContext& arContext) const;
    bool UpdateBuildQueue(BGSProcessContext& arContext, const TESObjectREFR& arRef, bool abLoop) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext& arContext, bool abRideHorse) const;
    void ClearBuildQueueAndRequests(BGSProcessContext& arContext) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abRideHorse) const;
    float GetWaitTimeForPatrolPoint(const BGSPackageDataList& arList, const TESObjectREFR* apRef) const;
    __forceinline bool GetLoop(BGSProcessContext& arContext) const
    {
        BGSPackageDataBool* pLoop = FUN_1406c09e0((void*)ParamArray, 2, arContext.GetDataList());
        if (pLoop) {
            return pLoop->bLoop;
        }
        return false;
    }
    void* vtable;
    char ParamArray[0x30];
};

void BGSProcedurePatrol::AtRef(BGSProcessContext& arContext, bool abRideHorse) const
{
    Actor* pActor = arContext.rParams.pActor;
    BGSProcedurePatrolExecState& rExecState = arContext.rExecState;
    AIProcess* pProcess = pActor->pCurrentProcess;
    if (!pProcess) {
        return;
    }
    BSPointerHandle<TESObjectREFR> href = rExecState.pPatrolData->GetCurrentReference();
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
    if (!spref) {
        if (rExecState.pPatrolData->SetNextReferenceForPatrol(GetLoop(arContext), false)) {
            StartTravelToRef(arContext, abRideHorse, false);
        } else {
            rExecState.bAtPatrolPoint = true;
            FUN_1407170e0(&arContext);
        }
        return;
    }

    BSTSmartPointer<PathingRequest> spactorCurrentRequest;
    FUN_140dae8e0(pActor, spactorCurrentRequest);
    if (spactorCurrentRequest.get() != rExecState.spPathRequest.get()) {
        rExecState.spPathRequest.Reset();
    }

    bool bAtRef = false;
    if (rExecState.spPathRequest.get()) {
        ActorState& rState = *pActor;
        unsigned int uiState = rState.GetSitSleepState();
        if (uiState == 0 || uiState == 5) {
            if (rState.GetFurnitureState() && rExecState.pPatrolData->GetCurrentReference() == pProcess->FUN_140e753a0()) {
                bAtRef = true;
            } else {
                const BSPathingLocation& rGoal = rExecState.spPathRequest.get()->kGoal;
                if (!((rGoal.ucFlags & 2) > 0)) {
                    BSPathingLocation refLoc = DAT_1458cd038->MakePathingLocation(spref);
                    float fPad = DAT_14371c458;
                    bAtRef = rGoal.IsCloseTo(refLoc, rExecState.GetPatrolPointRadius() + fPad);
                }
            }
        }
    }

    if (bAtRef) {
        float fWaitTime = GetWaitTimeForPatrolPoint(*arContext.GetDataList(), spref);
        if (fWaitTime > 0.0f || rExecState.bAtPatrolPoint) {
            if (spref->pObjectReference->cFormType == 0x31) {
                if (!rExecState.pIdleState) {
                    IProcedureTreeExecState* pNew = 0;
                    const ExecStateFactory::Entry* pEntry = BSTSingletonImplicit<ExecStateFactory>::QInstance().Find(DAT_145a03200);
                    if (pEntry) {
                        const IBSTCreator<IProcedureTreeExecState>* pCreator = pEntry->pValue;
                        if (pCreator) {
                            pNew = pCreator->Create();
                        }
                    }
                    rExecState.pIdleState = static_cast<BGSProcedureUseIdleMarkerExecState*>(pNew);
                    rExecState.pIdleState->Init(href, false);
                }
                rExecState.pIdleState->Process(arContext);
                pProcess->SetPickNewIdle(false);
                BSTSmartPointer<PathingRequest> spactorCurrentRequest2;
                FUN_140dae8e0(pActor, spactorCurrentRequest2);
                rExecState.spPathRequest = spactorCurrentRequest2.get();
            }
            if (rExecState.bAtPatrolPoint) {
                FUN_1407170e0(&arContext);
                return;
            }
        }

        bool bClear = !UpdateBuildQueue(arContext, *spref, GetLoop(arContext));
        bool bCreate = !(rExecState.pPatrolData->fTimeAtPoint > 0.0f);
        rExecState.pPatrolData->fTimeAtPoint += arContext.rParams.fTimeDelta;
        if (!(fWaitTime > rExecState.pPatrolData->fTimeAtPoint) && !rExecState.pPendingRequest) {
            if (rExecState.pPatrolData->SetNextReferenceForPatrol(GetLoop(arContext), false)) {
                if (rExecState.pIdleState) {
                    ProcedureCleanUpContext cleanUpContext = { arContext.rParams.pActor, arContext.rParams.pCleanUp };
                    rExecState.pIdleState->CleanUp(cleanUpContext);
                    BGSProcedureTreeExecStateFactory::DestroySafe(rExecState.pIdleState);
                    rExecState.pIdleState = 0;
                }
                BSPointerHandle<TESObjectREFR> hnewRef = rExecState.pPatrolData->GetCurrentReference();
                if (href == hnewRef) {
                    StartAtRefBehavior(arContext);
                    rExecState.bAtPatrolPoint = true;
                } else if (rExecState.pQueuedPath) {
                    StartUsingQueuedBuiltPath(arContext, abRideHorse);
                    bCreate = true;
                } else {
                    StartTravelToRef(arContext, abRideHorse, false);
                }
            } else {
                rExecState.bAtPatrolPoint = true;
                FUN_1407170e0(&arContext);
            }
        }
        if (bCreate || bClear) {
            ClearBuildQueueAndRequests(arContext);
            if (bCreate) {
                CreateQueueAndBuildPathToNextAndPathToFuture(arContext, abRideHorse);
            }
        }
    } else {
        rExecState.bAtPatrolPoint = false;
        StartTravelToRef(arContext, abRideHorse, false);
    }
}
}   // namespace f4m_1406ed620
