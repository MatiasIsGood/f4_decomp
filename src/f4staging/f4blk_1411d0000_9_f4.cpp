// src/f4staging/f4blk_1411d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1411d9a10
namespace f4m_1411d9a10 {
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
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

// The reference policy of BSTSmartPointer for BSIntrusiveRefCounted objects.
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(&apObject->uiRefCount);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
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

class CombatEventSource
{
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
public:
    template <class Event>
    void Notify(const Event& arEvent) { NotifyInternal(arEvent); }  // name inferred (public wrapper)
};

class CombatController : public CombatEventSource
{
};



extern char DAT_1438cc980[];        // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;  // its init fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

// Only the parts this function needs.
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    ~BSActorPathingMessageQueue();
};
class BSPathingStreamWrite;
class BSPathingStreamRead;
class CombatNavmeshSearch;
class CombatPathBuilder;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual bool UpdateRequest();
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58(const BSTSmartPointer<BSPathingSolution>& arspPath);  // takes the solved path
    virtual void FinishedSearch(CombatNavmeshSearch* apSearch);
    virtual void FinishedBuilding(CombatPathBuilder* apBuilder);
};

class CombatObject : public NiRefObject
{
};

class AITimer
{
public:
    float fStartTime;  // inferred
    float fDuration;   // inferred
};

template <class T>
class CombatFlagsT
{
public:
    // Tests one flag by its bit number (name is a guess).
    bool IsSet(int aiBit) const { return (((unsigned int)Flags >> aiBit) & 1) != 0; }

    T Flags;
};

class CombatPathController;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;

class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        STATE_PATH_SET = 8  // name is a guess
    };
    enum SPEED
    {
    };

    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual bool GetPathDestination(BSPathingLocation& aLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& aLocation) const;
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual CombatPathingRequest* UnknownVirtual88();  // returns the path's pathing request

    void SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath);

    BSPointerHandle<Actor> hActor;               // +10
    STATE eState;                                // +14
    STATE eLastState;                            // +18
    SPEED eSpeed;                                // +1C
    AITimer RetryTimer;                          // +20
    AITimer WaitTimer;                           // +28
    NiPointer<CombatPathController> spPathController;  // +30
    CombatFlagsT<int> Flags;                     // +38
};

class CombatPathStateChangeEvent
{
public:
    CombatPathStateChangeEvent(Actor* apActor, CombatPath* apPath, CombatPath::STATE aeOldState, CombatPath::STATE aeNewState)
        : pActor(apActor), pPath(apPath), eOldState(aeOldState), eNewState(aeNewState)
    {
    }

    Actor* pActor;                 // names inferred
    CombatPath* pPath;
    CombatPath::STATE eOldState;
    CombatPath::STATE eNewState;
};

class CombatPathManager
{
public:
    struct QueuedPathData
    {
        BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;  // names inferred
        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spPath;
    };

    // Inline in the header; the game keeps one out-of-line copy of it.
    bool SetPath(const CombatPath* apPath, const BSTSmartPointer<BSPathingRequest>& arspRequest,
                 const BSTSmartPointer<BSPathingSolution>& arspPath)
    {
        QueuedPathData Data;
        Data.spRequest = arspRequest;
        Data.spPath = arspPath;
        SetPathData(apPath, Data);
        return true;
    }


protected:
    void SetPathData(const CombatPath* apPath, const QueuedPathData& arData);
};

extern CombatPathManager* DAT_145a5c770;  // CombatPathManager::pinstanceS (not bound in the symbol map)

// src: PC_PDB_2019 0x1411d9a10
void CombatPath::SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath)
{
    CombatPathingRequest* pRequest = UnknownVirtual88();
    BSTSmartPointer<CombatPathingRequest> spRequest(pRequest);
    pRequest->UnknownVirtual58(arspPath);
    pRequest->FinishedBuilding(0);
    DAT_145a5c770->SetPath(this, pRequest, arspPath);

    STATE eOldState = eState;
    if (eOldState != STATE_PATH_SET)
    {
        eState = STATE_PATH_SET;
        CombatHandlePtr<Actor> spActor(hActor);
        if (spActor && spActor->pCombatController && !Flags.IsSet(4))
        {
            spActor->pCombatController->Notify(CombatPathStateChangeEvent(spActor, this, eOldState, eState));
        }
    }
}
}   // namespace f4m_1411d9a10
