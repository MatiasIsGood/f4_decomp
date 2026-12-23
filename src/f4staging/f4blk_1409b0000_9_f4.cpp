// src/f4staging/f4blk_1409b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <float.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409b97a0
namespace f4m_1409b97a0 {
class CombatTargetSelector : public NiRefObject {};
class CombatPath;
class CombatEventSource;

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount() { if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) DeleteThis(); }
    volatile long refCount;
};

class CombatController;

class Actor {
public:
    char formData[0x20];
    BSHandleRefObject handleRef;
    char refrData[0x328 - 0x30];
    CombatController* pCombatController;
};

struct ActorHandle { unsigned int uiHandle; };
extern bool FUN_140023740(ActorHandle& aHandle, Actor*& spSmartPointerOut);

class BSPathingSolution {
public:
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            FUN_14249c4f0(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
    static void FUN_14249c4f0(BSPathingSolution* self);
    volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if (pObject) pObject->DecRefCount(); }
    T* pObject;
};

class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatPathController : public CombatObjectBase {
public:
    NiPointer<NiRefObject> spPath;
};

class CombatTunnelPathController;
struct CombatPtr {
    const void* pPointer;
    unsigned int uiOffset;
    CombatPtr(CombatTunnelPathController* apController);
};
extern void FUN_1409b3be0(CombatPtr* self, CombatTunnelPathController* apController);
inline CombatPtr::CombatPtr(CombatTunnelPathController* apController) { FUN_1409b3be0(this, apController); }

extern unsigned int DAT_145a5d178;
extern unsigned int DAT_145a5ccf0;
extern void FUN_14087ecd0(CombatController* self, unsigned int auiEventID, const CombatPtr& arObjectPtr);

class CombatTunnelPathController : public CombatPathController {
public:
    virtual ~CombatTunnelPathController();
protected:
    void ExitTunnel(Actor* apActor, CombatPath* apPath);
public:

    ActorHandle hActor;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    int Flags;
};

// src: PC_PDB_2019 0x1409b97a0
CombatTunnelPathController::~CombatTunnelPathController()
{
    // Q14: the 16-byte slot only keeps the out-param in a frame slot (an 8-byte local takes a parameter home here)
    struct { Actor* pActor; Actor* pSpare; } slot;
    slot.pActor = 0;
    Actor*& spactor = slot.pActor;
    ActorHandle hHandle = hActor;
    FUN_140023740(hHandle, spactor);
    Actor* pActor = spactor;
    if (pActor) {
        if ((Flags & 1) && pActor->pCombatController) {
            CombatPtr ptrDestroyed(this);
            FUN_14087ecd0(pActor->pCombatController, DAT_145a5d178, ptrDestroyed);
            CombatPtr ptrDeleted(this);
            FUN_14087ecd0(pActor->pCombatController, DAT_145a5ccf0, ptrDeleted);
        }
        if (!(-FLT_MAX >= TunnelTimer.fTargetTime))
            ExitTunnel(pActor, 0);
        pActor->handleRef.DecRefCount();
    }
}
}   // namespace f4m_1409b97a0

// @f4 0x1409b9910
namespace f4m_1409b9910 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    ~BSUntypedPointerHandle() { uiHandle = 0; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    T* m_pObject;
};

class TESFile;
class CombatController;
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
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
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


// Combat handles can cache a raw pointer or own a reference resolved from a handle.
template<class T> class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    NiPointer<T> spObject;  // inferred member names
    T* pObject;
};

// Event source base of CombatController; its first 0x40 bytes are not needed here.
class CombatEventSource {
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
};

class CombatGroup;
class CombatState;
class CombatInventory;

extern float DAT_145ac7a08;  // current time (guess)

class AITimer {
public:
    AITimer() {}
    float fStartTime;  // inferred
    float fDuration;   // inferred
    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fDuration; }
};

template <class T> class CombatBlackboardKey {};

class CombatBlackboard {
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class CombatController : public CombatEventSource {
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
};

class CombatTargetSelector : public NiRefObject {};
class BSPathingSolution;
class CombatObject : public NiRefObject {};
class CombatPathController : public CombatObject {
public:
    NiPointer<CombatPathController> spNext;  // inferred
};
template<class T> class CombatFlagsT {
public:
    T flags;  // inferred
};

// The pathing request a combat path owns (CombatPathT keeps it at +0x40). Only the flags word at +0x144 is used here.
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    uint64_t uiUnknown128;  // meaning unknown
    uint64_t uiUnknown130;  // meaning unknown
    uint64_t uiUnknown138;  // meaning unknown
    uint32_t uiUnknown140;  // meaning unknown
    uint32_t uiFlags;       // +0x144 (name is a guess)
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;

class CombatPath : public CombatObject {
public:
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();
    virtual bool GetPathDestination(BSPathingLocation& aLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& aLocation) const;
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();
    virtual CombatPathingRequest* UnknownVirtual88();   // returns the path's pathing request
};

extern CombatBlackboardKey<AITimer> DAT_145a5d130;

class CombatTunnelPathController : public CombatPathController {
public:
    virtual void Init(CombatPath* apPath);
    BSPointerHandle<Actor> hActor;
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b9910
void CombatTunnelPathController::Init(CombatPath* apPath)
{
    CombatHandlePtr<Actor> spactor(hActor);
    CombatPathingRequest* pRequest = apPath->UnknownVirtual88();
    pRequest->uiFlags |= 0xA0000;
    uint32_t uiMode;
    if (spactor && spactor->pCombatController && !spactor->pCombatController->pCombatBlackboard->GetValue(DAT_145a5d130).IsExpired())
        uiMode = 2;
    else
        uiMode = 1;
    pRequest->uiFlags &= 0x3FFFFFFF;
    pRequest->uiFlags |= uiMode << 30;
}
}   // namespace f4m_1409b9910

// @f4 0x1409b99e0
namespace f4m_1409b99e0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    ~BSUntypedPointerHandle() { uiHandle = 0; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    T* m_pObject;
};

class TESFile;
class CombatController;
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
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
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// Combat handles can cache a raw pointer or own a reference resolved from a handle.
template<class T> class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    NiPointer<T> spObject;  // inferred member names
    T* pObject;
};

class CombatPtr {
public:
    void* pObject;  // inferred
    uint32_t uiUnknown08;  // meaning unknown
};

class CombatTunnelPathController;
CombatPtr* FUN_1409b3be0(CombatPtr*, CombatTunnelPathController*);

class CombatDelegateBase {
public:
    typedef void (*Callback)();
    template<class Event>
    CombatDelegateBase(CombatTunnelPathController* object, void (*callback)(const CombatPtr&, const Event&))
    {
        FUN_1409b3be0(&Object, object);
        pCallback = reinterpret_cast<Callback>(callback);
    }

    CombatPtr Object;  // inferred
    Callback pCallback;  // inferred
};

class CombatPathTeleportEvent;
void FUN_1409baea0(const CombatPtr&, const CombatPathTeleportEvent&);
class CombatPathStartedEvent;
void FUN_1409bae80(const CombatPtr&, const CombatPathStartedEvent&);
extern unsigned int DAT_145a5d178;  // CombatPathTeleportEvent
extern unsigned int DAT_145a5ccf0;  // CombatPathStartedEvent

class CombatEventSource {
protected:
    void Register(unsigned int, const CombatDelegateBase&);
    friend class CombatTunnelPathController;
};
class CombatController : public CombatEventSource {};

class CombatPath;
class CombatTargetSelector : public NiRefObject {};
class BSPathingSolution;
class CombatObject : public NiRefObject {};
class CombatPathController : public CombatObject {
public:
    NiPointer<CombatPathController> spNext;  // inferred from AddPathController
};

class AITimer {
public:
    float fStartTime, fDuration;  // inferred
};
template<class T> class CombatFlagsT {
public:
    T flags;  // inferred
};

class CombatTunnelPathController : public CombatPathController {
public:
    virtual void Start(CombatPath*);
    BSPointerHandle<Actor> hActor;
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b99e0
void CombatTunnelPathController::Start(CombatPath*)
{
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor && spactor->pCombatController) {
        spactor->pCombatController->Register(DAT_145a5d178, CombatDelegateBase(this, FUN_1409baea0));
        spactor->pCombatController->Register(DAT_145a5ccf0, CombatDelegateBase(this, FUN_1409bae80));
        Flags.flags |= 1;
    }
}
}   // namespace f4m_1409b99e0

// @f4 0x1409b9ac0
namespace f4m_1409b9ac0 {
extern const unsigned DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern float DAT_145ac7a08;
extern float DAT_143724860;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool Running() const {
    if (fTargetTime <= -FLT_MAX)
      return false;
    return true;
  }
  bool IsForced() const {
    return fTargetTime > -FLT_MAX && !(fTargetTime >= 0.0f);
  }
  bool Expired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
  void Start(float seconds) {
    fStartTime = DAT_145ac7a08;
    fTargetTime = seconds;
  }
  void Clear() {
    fTargetTime = -FLT_MAX;
    fStartTime = -FLT_MAX;
  }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &) const;
};
extern CombatBlackboardKey<AITimer> DAT_145a5d130;
class CombatController {
public:
  char controllerState[0x58];
  CombatBlackboard *pCombatBlackboard;
};
class bhkCharacterController {
public:
  char supportState[0x41c];
  unsigned eSupportMaterial, eSupportLayer;
  unsigned QSupportMaterial() const { return eSupportMaterial; }
  unsigned QSupportLayer() const { return eSupportLayer; }
};
class TES {
public:
  unsigned GetLandMaterialType(const NiPoint3 &);
};
extern TES *DAT_145aa4288;
class BGSMaterialType : public TESForm {
public:
  char materialState[0x5c];
  unsigned uiFlags;
  static BGSMaterialType *GetMaterialFromID(unsigned);
  bool QCanTunnel() const { return ((uiFlags >> 2) & 1) != 0; }
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0xa0];
  NiPoint3 Location;
  char actorState[0x24c];
  CombatController *pCombatController;
  bool IsMovementAnimationDriven() const;
  bhkCharacterController *GetCharController() const;
};
class CombatPathingRequest {
public:
  char requestState[0x144];
  int Flags;
  unsigned char GetSearchType() const { return (Flags >> 30) & 3; }
  void SetSearchType(unsigned mode) {
    Flags = (Flags & 0x3fffffff) | (mode << 30);
  }
};
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void slot16();
  virtual CombatPathingRequest *GetPathingRequest();
  char pathState[12];
  unsigned eState;
  void Restart();
};
class CombatPathController : public NiRefObject {
public:
  CombatPath *spPath;
};
class CombatTunnelPathController : public CombatPathController {
public:
  virtual void Update(CombatPath *apPath);
  ActorHandle hActor;
  void *spPath;
  void *spTargetSelector;
  AITimer TunnelTimer, UpdateTimer;
  int Flags;

protected:
  void ExitTunnel(Actor *, CombatPath *);
  void EnterTunnel(Actor *, CombatPath *);
};

template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        handle, spObject);
    pObject = spObject.m_pObject;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};
// src: PC_PDB_2019 0x1409b9ac0
void CombatTunnelPathController::Update(CombatPath *apPath) {
  if (TunnelTimer.Running()) {
    if (TunnelTimer.Expired()) {
      CombatHandlePtr<Actor> spactor(hActor);
      if (spactor && apPath->eState != 1) {
        ExitTunnel(spactor, apPath);
        apPath->Restart();
      }
    }
  } else if (UpdateTimer.Running() && UpdateTimer.Expired()) {
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor) {
      bool resetTimer = UpdateTimer.IsForced();
      if (!resetTimer && !spactor->IsMovementAnimationDriven()) {
        const bhkCharacterController *controller = spactor->GetCharController();
        unsigned material =
            controller && controller->QSupportMaterial()
                ? controller->QSupportMaterial()
                : (controller && controller->QSupportLayer() == 17
                       ? DAT_145aa4288->GetLandMaterialType(spactor->Location)
                       : 0);
        BGSMaterialType *type =
            material ? BGSMaterialType::GetMaterialFromID(material) : 0;
        resetTimer = type && type->QCanTunnel();
      }
      if (resetTimer)
        UpdateTimer.Clear();
      if (!UpdateTimer.Running())
        EnterTunnel(spactor, apPath);
      else
        UpdateTimer.Start(DAT_143724860);
    }
  }
  CombatPathingRequest *request = apPath->GetPathingRequest();
  if (request->GetSearchType() == 2) {
    CombatHandlePtr<Actor> spactor(hActor);
    unsigned mode;
    if (spactor && spactor->pCombatController &&
        !spactor->pCombatController->pCombatBlackboard->GetValue(DAT_145a5d130)
             .Expired())
      mode = 2;
    else
      mode = 1;
    request->SetSearchType(mode);
  }
}
}   // namespace f4m_1409b9ac0
