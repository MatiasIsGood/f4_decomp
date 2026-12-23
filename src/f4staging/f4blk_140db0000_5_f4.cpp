// src/f4staging/f4blk_140db0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140db50f0
namespace f4m_140db50f0 {
class TESObjectREFR;
class TESBoundObject;
class Actor;
class AIProcess;
class BGSKeyword;
class HandleManager;

enum FORM_TYPE
{
    FORM_TYPE_ACTOR = 0x41  // ACHR
};

// The base classes below are declared so that the fields this function reads are at their real offsets.
// The TESObjectREFR fields and the Actor bases follow the PC_PDB_2019 layouts; the small components are
// reasoned, and member names inside them are guesses where marked.

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;  // +08 in a class with a vtable
};

class RefrInteraction : public BSIntrusiveRefCounted
{
public:
    virtual ~RefrInteraction();
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement((long*)&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess

    BSTSmartPointer() : pPtr(0) {}
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};


class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};


class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    bool IsOnMount() const;
    bool IsMountable(const Actor* apMount, bool abCheckRider);  // parameter names are guesses
    void CreateAndAssignInteraction(Actor& arTarget, BSTSmartPointer<RefrInteraction>& arspInteraction);
    void FindHorsetoRideOnLoad();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)  /* NOT the original: the pdb operator= takes T* by value; see the give-up note */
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

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    NiPointer<T> get() const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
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

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetHorse() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abAllowSelf) const;  // parameter names are guesses
};

namespace InteractionUtils
{
    BGSKeyword* GetVehicleLinkedRefKeyword();
}

// Searches the high process actors for a horse the rider owns (fields are guesses from their use here).
class FindHorsetoRideFunctor
{
public:
    Actor* pRider;          // +00
    TESObjectREFR* pHorse;  // +08 result, set by the search
    bool bFound;            // +10

    FindHorsetoRideFunctor(Actor* apRider) : pRider(apRider), pHorse(0), bFound(false) {}
};

class ProcessLists
{
public:
    template <class Functor>
    void ForHighProcessArray(Functor& arFunctor) const;
};

extern ProcessLists* DAT_1458cee98;  // ProcessLists::pinstanceS

// src: PC_PDB_2019 0x140db50f0
void Actor::FindHorsetoRideOnLoad()
{
    if (IsOnMount())
        return;

    NiPointer<TESObjectREFR> sphorse = spExtraList->GetHorse().get();
    if (!sphorse)
    {
        TESObjectREFR* pLinkedHorse = spExtraList->GetLinkedRef(InteractionUtils::GetVehicleLinkedRefKeyword(), true);
        if (pLinkedHorse)
        {
            sphorse = pLinkedHorse;
        }
        else
        {
            FindHorsetoRideFunctor functor(this);
            DAT_1458cee98->ForHighProcessArray(functor);
            if (!functor.pHorse)
                return;
            sphorse = functor.pHorse;
        }
    }

    Actor* pHorse = sphorse->cFormType == FORM_TYPE_ACTOR ? static_cast<Actor*>(sphorse.m_pObject) : 0;
    if (pHorse && IsMountable(pHorse, true))
    {
        BSTSmartPointer<RefrInteraction> spinteraction;
        CreateAndAssignInteraction(*pHorse, spinteraction);
    }
}
}   // namespace f4m_140db50f0

// @f4 0x140db5250
namespace f4m_140db5250 {
class Actor;
class BGSKeyword;
class NiAVObject;
class TESObjectREFR;
class TESWorldSpace;
class TBO_InstanceData;

enum MEM_CONTEXT { kClearPathMemory = 0x4a, kActorPackageMemory = 0x6d };
class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class ActorMover {
public:
    void ClearPath();
    bool IsPathingComplete() const;
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(object); }

private:
    T* object;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
protected:
    unsigned int value;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Storage {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

enum PTYPE { kMount = 0x29 };
enum PACKAGE_PROCEDURE_TYPE { kMountProcedure = 0x15 };
enum PACK_TARG_TYPE { kReferenceTarget };

class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR*);

private:
    char locationData[0x18];
};

class PackageTarget {
public:
    PackageTarget();
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);

private:
    uint64_t targetData[3];
};

class TESPackage {
public:
    enum { kMustReachLocation = 2, kMustComplete = 4 };

    static TESPackage* CreatePackage(PTYPE);
    void SetPackageLocation(const PackageLocation*);
    void SetPackageTarget(PackageTarget*);
    void CopyAllFlags(TESPackage*);

    char formFields[0x20];
    uint32_t packFlags;
    char beforeTarget[0x40 - 0x24];
    PackageTarget* target;
    char beforeProcedure[0xc0 - 0x48];
    PACKAGE_PROCEDURE_TYPE procedureType;
};

struct ActorPackage {
    char beforePackage[8];
    TESPackage* pPackage;
};

enum SIT_SLEEP_STATE { kNotSittingOrSleeping };
enum PROCESS_LEVEL { kNoProcess = -1, kHighProcess, kMiddleHighProcess };

class AIProcess {
public:
    void SetFurniture(Actor&, ObjectRefHandle);
    bool CalculateMountPosition(Actor&, Actor&, float, float, float);
    void ComputeLastTimeProcessed();
    void StartMountDismountTimer();
    void ClearFurniture(Actor&, SIT_SLEEP_STATE);
    void LoadFurnitureSubGraph(const Actor&, TESObjectREFR&, bool);

    char beforeCurrentPackage[0x18];
    ActorPackage CurrentPackage;
    char beforeProcessLevel[0xdf - 0x28];
    unsigned char processLevel;
};

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword*, bool) const;
};

class IKeywordFormBase {
public:
    bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const
    {
        return methods->HasKeyword(this, keyword, instanceData);
    }

private:
    struct VTable {
        void* destructor;
        bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
    };
    const VTable* methods;
};

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return methods->GetSitSleepState(this); }
    bool IsFlying() const { return (stateFlags & (7u << 14)) != 0; }

private:
    struct VTable {
        void* beforeSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*GetSitSleepState)(const ActorState*);
    };
    const VTable* methods;
    uint32_t stateFlags;
    uint32_t otherFlags;
};

class TESObjectREFR {
public:
    enum FormType : unsigned char { kActorReference = 0x41 };

    ObjectRefHandle GetHandle();
    void SetLocationOnReference(const NiPoint3&);
    TESWorldSpace* GetWorldspace();
    void DisableInputForPlayer(const char*, unsigned int);
    NiAVObject* Get3D() const { return methods->Get3D(this); }

    FormType GetFormType() const { return formType; }
    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }

protected:
    struct VTable {
        void* beforeGet3D[0x460 / sizeof(void*)];
        NiAVObject* (*Get3D)(const TESObjectREFR*);
        void* beforeGetUpPackage[(0x7c8 - 0x468) / sizeof(void*)];
        void (*InitiateGetUpPackage)(Actor*);
        void (*PutCreatedPackage)(Actor*, TESPackage*, bool, bool, bool);
    };
    const VTable* methods;
    char beforeFormType[0x1a - sizeof(void*)];
    FormType formType;
    char afterFormType[0x20 - 0x1b];
    BSHandleRefObject handleRef;
    char beforeKeywordForm[0x50 - 0x30];
    IKeywordFormBase keywordForm;
    char beforeLocation[0xd0 - 0x58];
    NiPoint3 location;
    char beforeExtraList[0x100 - 0xdc];
    ExtraDataList* extraList;
    uint16_t usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class TESWorldSpace {
public:
    void AddToSky(TESObjectREFR*);
};

class Actor : public TESObjectREFR {
public:
    bool InitiateMountPackage(Actor* mount);
    ActorMover* GetCurrentActorMover() const;
    void ClearPath();
    bool IsMountable(const Actor*, bool);
    bool Mount(Actor*, bool);
    void CreateAndAssignInteraction(Actor&, BSTSmartPointer<RefrInteraction>&);

private:
    PROCESS_LEVEL GetProcessLevel() const
    {
        return pCurrentProcess ? static_cast<PROCESS_LEVEL>(pCurrentProcess->processLevel) : kNoProcess;
    }

    char beforeActorState[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
    char beforeCurrentProcess[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    char beforeMountFlags[0x43c - 0x308];
    enum { kMountDismountInProgress = 8 };
    uint32_t uiFlags;
};

class PlayerCharacter : public Actor {
public:
    void SetAIControlledToPosition(bool);
};

class PlayerCamera {
public:
    void StartFurnitureMode(const TESObjectREFR*);
};

class FindHorsetoRideFunctor {
public:
    explicit FindHorsetoRideFunctor(Actor* actor) : rider(actor), horse(nullptr), allowUnowned(false) {}
    TESObjectREFR* const& GetHorse() const { return horse; }

private:
    Actor* rider;
    TESObjectREFR* horse;
    bool allowUnowned;
};

class ProcessLists {
public:
    template <class Functor> void ForHighProcessArray(Functor&) const;
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(nullptr) {}
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);
unsigned int* CopyExtraData7BValue(void* list, unsigned int* handle);

namespace InteractionUtils {
BGSKeyword* GetVehicleLinkedRefKeyword();
const BGSKeyword* GetPassengerSeatKeyword();
}

extern "C" Actor* DAT_1459d6fd0;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" ProcessLists* DAT_1458cee98;

// src: PC_PDB_2019 0x140db5250
bool Actor::InitiateMountPackage(Actor* requestedMount)
{
    Actor* mount = requestedMount;
    bool initiated = false;
    {
        AutoMemContext context(kClearPathMemory);
        GetCurrentActorMover()->ClearPath();
    }
    if (!requestedMount) {
        unsigned int savedMountHandle;
        const unsigned int* handle = CopyExtraData7BValue(extraList, &savedMountHandle);
        SmartPtr_14000ac90 reference;
        ResolveHandle_14000ac90(handle, reference);
        TESObjectREFR* resolved = reference.object;
        if (!resolved) {
            ExtraDataList* data = extraList;
            resolved = data->GetLinkedRef(InteractionUtils::GetVehicleLinkedRefKeyword(), true);
            if (resolved) {
                resolved->IncRefCount();
            } else {
                if (!Get3D())
                    goto checkMount;
                FindHorsetoRideFunctor findHorse(this);
                DAT_1458cee98->ForHighProcessArray(findHorse);
                if (!findHorse.GetHorse())
                    goto checkMount;
                findHorse.GetHorse()->IncRefCount();
                resolved = findHorse.GetHorse();
            }
            reference.object = resolved;
        }
        mount = resolved->GetFormType() == kActorReference ? static_cast<Actor*>(resolved) : nullptr;
        resolved->DecRefCount();
    checkMount:
        if (!mount)
            goto done;
    }
    {
        const PROCESS_LEVEL level = GetProcessLevel();
        if (!mount->Get3D() && mount->eModelState == 1) {
            initiated = true;
        } else if (IsMountable(mount, level > kMiddleHighProcess) && mount->Get3D()) {
            if (level <= kMiddleHighProcess) {
                if (actorState.GetSitSleepState() == kNotSittingOrSleeping) {
                    AIProcess* process = pCurrentProcess;
                    process->SetFurniture(*this, mount->GetHandle());
                    if (level == kMiddleHighProcess) {
                        BSTSmartPointer<RefrInteraction> interaction;
                        CreateAndAssignInteraction(*mount, interaction);
                        Mount(mount, true);
                        if (mount->keywordForm.HasKeyword(InteractionUtils::GetPassengerSeatKeyword(), nullptr))
                            initiated = true;
                    } else if (pCurrentProcess->CalculateMountPosition(*this, *mount, 0.0f, 0.0f, 0.0f)) {
                        if (this == DAT_1459d6fd0) {
                            if (mount->keywordForm.HasKeyword(InteractionUtils::GetPassengerSeatKeyword(), nullptr))
                                DAT_1458ceb28->StartFurnitureMode(mount);
                            DAT_145aa4388->GetCurrentActorMover()->IsPathingComplete();
                            DAT_145aa4388->SetAIControlledToPosition(true);
                            mount->DisableInputForPlayer("BeginMountState", 0x964);
                        }
                        AutoMemContext context(kActorPackageMemory);
                        TESPackage* package = TESPackage::CreatePackage(kMount);
                        package->packFlags &= ~(TESPackage::kMustReachLocation | TESPackage::kMustComplete);
                        PackageLocation packageLocation;
                        packageLocation.SetLocReference(mount);
                        package->SetPackageLocation(&packageLocation);
                        PackageTarget target;
                        package->SetPackageTarget(&target);
                        package->procedureType = kMountProcedure;
                        package->target->SetTargType(kReferenceTarget);
                        package->target->SetTargReference(mount);
                        if (TESPackage* currentPackage = pCurrentProcess->CurrentPackage.pPackage)
                            package->CopyAllFlags(currentPackage);
                        pCurrentProcess->ComputeLastTimeProcessed();
                        methods->PutCreatedPackage(this, package, true, true, false);
                        mount->ClearPath();
                        AIProcess* mountProcess = mount->pCurrentProcess;
                        mount->uiFlags |= kMountDismountInProgress;
                        if (mountProcess && mount->GetProcessLevel() <= kMiddleHighProcess &&
                            mount->GetProcessLevel() >= kHighProcess)
                            mountProcess->StartMountDismountTimer();
                        AIProcess* riderProcess = pCurrentProcess;
                        uiFlags |= kMountDismountInProgress;
                        if (riderProcess && GetProcessLevel() <= kMiddleHighProcess &&
                            GetProcessLevel() >= kHighProcess)
                            riderProcess->StartMountDismountTimer();
                        pCurrentProcess->LoadFurnitureSubGraph(*this, *mount, true);
                        initiated = true;
                    } else {
                        pCurrentProcess->ClearFurniture(*this, kNotSittingOrSleeping);
                    }
                } else {
                    methods->InitiateGetUpPackage(this);
                    initiated = true;
                }
            } else if (mount->actorState.IsFlying()) {
                SetLocationOnReference(mount->location);
                if (TESWorldSpace* world = GetWorldspace())
                    world->AddToSky(this);
                initiated = true;
            } else {
                BSTSmartPointer<RefrInteraction> interaction;
                CreateAndAssignInteraction(*mount, interaction);
            }
        }
    }
done:
    return initiated;
}
}   // namespace f4m_140db5250

// @f4 0x140db5b90
namespace f4m_140db5b90 {
class AIProcess;
class Actor;
enum PACK_TARG_TYPE {};
enum PTYPE {};
class PackageLocation;
class PackageTarget;
class TESObjectREFR;
class TESPackage;
unsigned char * InitializeFields0And8And10(unsigned char *);
class AIProcess {
public:
    void ComputeLastTimeProcessed();
};
class Actor {
public:
    void InitiateClearMountPosition();
};
class PackageLocation {
public:
    void SetLocReference(TESObjectREFR *);
};
class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR *);
};
class TESPackage {
public:
    static TESPackage * CreatePackage(PTYPE);
    void CopyAllFlags(TESPackage *);
    void SetPackageLocation(PackageLocation const *);
    void SetPackageTarget(PackageTarget *);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_1407264f0(uint8_t *);
void FUN_1407265f0(uint8_t *);

void FUN_1407293e0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140db5b90
void Actor::InitiateClearMountPosition()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t s48[24];
    uint8_t s30[40];

    MemoryContextScope ctx0(0x6d);
    if (*(int64_t *)(self + 0x300) != 0) {
        this_00 = ((uint8_t *)(TESPackage::CreatePackage((PTYPE)(0x2b))));
        *(uint32_t *)(this_00 + 0x20) = *(uint32_t *)(this_00 + 0x20) & 0xfffffff9;
        FUN_1407264f0(s30);
        ((PackageLocation *)(s30))->SetLocReference((TESObjectREFR *)((uint8_t *)self));
        ((TESPackage *)(this_00))->SetPackageLocation((PackageLocation const *)(s30));
        InitializeFields0And8And10((uint8_t *)s48);
        ((TESPackage *)(this_00))->SetPackageTarget((PackageTarget *)(s48));
        *(uint32_t *)(this_00 + 0xc0) = 0x20;
        ((PackageTarget *)(*(uint8_t **)(this_00 + 0x40)))->SetTargType((PACK_TARG_TYPE)(0));
        ((PackageTarget *)(*(uint8_t **)(this_00 + 0x40)))->SetTargReference((TESObjectREFR *)((uint8_t *)self));
        if (*(uint8_t **)(*(int64_t *)(self + 0x300) + 0x20) != (uint8_t *)0x0) {
            ((TESPackage *)(this_00))->CopyAllFlags((TESPackage *)(*(uint8_t **)(*(int64_t *)(self + 0x300) + 0x20)));
        }
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ComputeLastTimeProcessed();
        (*(void (**)(uint8_t *, uint8_t *, uint8_t, bool, bool))(*(int64_t *)self + 2000))(self,this_00,true,true,false);
        FUN_1407293e0(s48);
        FUN_1407265f0(s30);
    }
    return;
}
}   // namespace f4m_140db5b90

// @f4 0x140db5cc0
namespace f4m_140db5cc0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's context value for the lifetime of the scope.
struct ContextScope_140db5cc0 {
    ContextScope_140db5cc0(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_140db5cc0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Unknown140db5cc0Inner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Unknown140db5cc0Part;

struct Unknown140db5cc0Message {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    Unknown140db5cc0Part* unk40;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint32_t unkC0;
};

struct Unknown140db5cc0Temp1 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
};

struct Unknown140db5cc0Temp2 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
};

class Unknown140db5cc0Other;

class Unknown140db5cc0 {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4A0();
    virtual void Unk4A8();
    virtual void Unk4B0();
    virtual void Unk4B8();
    virtual void Unk4C0();
    virtual void Unk4C8();
    virtual void Unk4D0();
    virtual void Unk4D8();
    virtual void Unk4E0();
    virtual void Unk4E8();
    virtual void Unk4F0();
    virtual void Unk4F8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void Unk5B8();
    virtual void Unk5C0();
    virtual void Unk5C8();
    virtual void Unk5D0();
    virtual void Unk5D8();
    virtual void Unk5E0();
    virtual void Unk5E8();
    virtual void Unk5F0();
    virtual void Unk5F8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6A0();
    virtual void Unk6A8();
    virtual void Unk6B0();
    virtual void Unk6B8();
    virtual void Unk6C0();
    virtual void Unk6C8();
    virtual void Unk6D0();
    virtual void Unk6D8();
    virtual void Unk6E0();
    virtual void Unk6E8();
    virtual void Unk6F0();
    virtual void Unk6F8();
    virtual void Unk700();
    virtual void Unk708();
    virtual void Unk710();
    virtual void Unk718();
    virtual void Unk720();
    virtual void Unk728();
    virtual void Unk730();
    virtual void Unk738();
    virtual void Unk740();
    virtual void Unk748();
    virtual void Unk750();
    virtual void Unk758();
    virtual void Unk760();
    virtual void Unk768();
    virtual void Unk770();
    virtual void Unk778();
    virtual void Unk780();
    virtual void Unk788();
    virtual void Unk790();
    virtual void Unk798();
    virtual void Unk7A0();
    virtual void Unk7A8();
    virtual void Unk7B0();
    virtual void Unk7B8();
    virtual void Unk7C0();
    virtual void Unk7C8();
    virtual void Unk7D0(Unknown140db5cc0Message* message, bool arg1, bool arg2, bool arg3);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    Unknown140db5cc0Inner* unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    Unknown140db5cc0Other* unk328;

    void FUN_140db5cc0();
};

Unknown140db5cc0Message* FUN_140717660(uint32_t kind);
void FUN_1407264f0(Unknown140db5cc0Temp1* temp);
void FUN_140726850(Unknown140db5cc0Temp1* temp, Unknown140db5cc0* object);
void FUN_1407265f0(Unknown140db5cc0Temp1* temp);
void FUN_1407186e0(Unknown140db5cc0Message* message, Unknown140db5cc0Temp1* temp);
void FUN_140729200(Unknown140db5cc0Temp2* temp);
void FUN_1407293e0(Unknown140db5cc0Temp2* temp);
void FUN_140718a60(Unknown140db5cc0Message* message, Unknown140db5cc0Temp2* temp);
void FUN_140729620(Unknown140db5cc0Part* part, uint32_t value);
void FUN_1407296a0(Unknown140db5cc0Part* part, Unknown140db5cc0* object);
void FUN_1407179d0(Unknown140db5cc0Message* message, void* value);
void FUN_140e29120(Unknown140db5cc0Inner* inner);
bool FUN_140e29f70(Unknown140db5cc0Inner* inner);
void FUN_140e29f80(Unknown140db5cc0Inner* inner, bool value);
void FUN_14089ff80(Unknown140db5cc0Other* other);
void FUN_140e04f60(Unknown140db5cc0* object, uint32_t id, uint32_t arg);

// Builds a message for the object, hands it to the object and finishes the inner state.
void Unknown140db5cc0::FUN_140db5cc0()
{
    ContextScope_140db5cc0 context(0x6d);
    if (unk300) {
        Unknown140db5cc0Message* message = FUN_140717660(0x2c);
        message->flags &= ~6u;
        message->flags |= 0x100000;
        Unknown140db5cc0Temp1 temp1;
        FUN_1407264f0(&temp1);
        FUN_140726850(&temp1, this);
        FUN_1407186e0(message, &temp1);
        Unknown140db5cc0Temp2 temp2;
        FUN_140729200(&temp2);
        FUN_140718a60(message, &temp2);
        message->unkC0 = 0x33;
        FUN_140729620(message->unk40, 0);
        FUN_1407296a0(message->unk40, this);
        if (unk300->unk20) {
            FUN_1407179d0(message, unk300->unk20);
        }
        FUN_140e29120(unk300);
        Unk7D0(message, true, true, false);
        if (!FUN_140e29f70(unk300)) {
            FUN_140e29f80(unk300, true);
            if (unk328) {
                FUN_14089ff80(unk328);
                FUN_140e04f60(this, 0x95, 0);
            }
        }
        FUN_1407293e0(&temp2);
        FUN_1407265f0(&temp1);
    }
}
}   // namespace f4m_140db5cc0

// @f4 0x140db5fd0
namespace f4m_140db5fd0 {
// src: Bethesda's BSReadWriteLock (UnlockWrite is a named function)
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint8_t unk00[8];
};

void FUN_141b109b0(BSReadWriteLock* lock); // LockForWrite
void FUN_1400804c0(void* list, uint8_t flags);

// Holds a write lock for its lifetime.
struct WriteLocker_140db5fd0
{
    WriteLocker_140db5fd0(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~WriteLocker_140db5fd0()
    {
        if (lock)
        {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Data_140db5fd0
{
    void*           unk00;
    uint8_t         list[0x18]; // 0x08
    BSReadWriteLock lock;       // 0x20
};

struct Object_140db5fd0
{
    void FUN_140db5fd0();

    uint8_t    unk000[0x100];
    Data_140db5fd0*   data; // 0x100
};

void Object_140db5fd0::FUN_140db5fd0()
{
    Data_140db5fd0* d = data;
    WriteLocker_140db5fd0 locker(&d->lock);
    FUN_1400804c0(d->list, 0x98);
}
}   // namespace f4m_140db5fd0
