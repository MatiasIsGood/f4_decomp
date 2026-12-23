// src/f4staging/f4blk_141020000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14102fc80
namespace f4m_14102fc80 {
class HandleManager;
class AIProcess;
class TESPackage;
class TESObjectCELL;
class ActorValueInfo;
class CombatController;
class DetectionListener;
class CombatController;
class BGSLoadGameBuffer;
class Actor;
int FUN_140db8920(const Actor*);

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_COMBAT = 3  // name guessed
};
class ScrapHeap;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name guessed: frees the object when the count reaches zero

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;               // +08 name guessed
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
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
    BSSpinLock mLock;                  // +00
    void* pSinksA;                     // +08 BSTArray, not used here
    uint64_t uiUnknown10;              // meaning unknown
    uint64_t uiUnknown18;              // meaning unknown
    void* pPendingRegistersA;          // +20 BSTArray, not used here
    uint64_t uiUnknown28;              // meaning unknown
    uint64_t uiUnknown30;              // meaning unknown
    void* pPendingUnregistersA;        // +38 BSTArray, not used here
    uint64_t uiUnknown40;              // meaning unknown
    uint64_t uiUnknown48;              // meaning unknown
    unsigned char cNotifying;          // +50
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
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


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
    TESObjectCELL* pParentCell;  // +B8
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // meaning unknown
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
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESFaction;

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
    int GetProcessLevel() const;
    bool AddDetectionListener(Actor* apTarget, DetectionListener* apListener, DETECTION_PRIORITY aePriority);

    unsigned int m_uFlags;                        // +2D0 NiTFlags<unsigned int, Actor>
    float fUpdateTargetTimer;                     // +2D4
    NiPoint3 EditorLocCoord;                      // +2D8
    NiPoint3 EditorLocRot;                        // +2E4
    TESForm* pEditorLocForm;                      // +2F0
    BGSLocation* pEditorLocation;                 // +2F8
    AIProcess* pCurrentProcess;                   // +300
    ActorMover* pActorMover;                      // +308
    BGSKeyword* pSpeakingAnimArchType;            // +310
    MovementControllerNPC* spMovementController;  // +318 BSTSmartPointer
    TESPackage* pInitialPackage;                  // +320
    CombatController* pCombatController;          // +328
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aspObject)
    {
        T* pObject = aspObject.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum  // names guessed
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int uiHandle;  // name guessed
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern BSPointerHandle<Actor> DAT_1438cce04;  // the invalid handle

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // No handle for an object that is not handle-counted (same body as the game's copy at 0x1400234e0).
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff))
            return DAT_1438cce04;
        return CreateHandle(apObject);
    }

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
                || (aspObject->uiRefCount >> 11) != uiIndex)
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

// Holds a reference to the object a handle names while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandle<T> h(ahHandle);
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};


class CombatCluster : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement((long*)&uiRefCount);
        if (!uiCount)
            DeleteSelf();
        return uiCount;
    }
};

class CombatGroup;

class CombatController
{
public:
    uint64_t uiUnknown00;        // meaning unknown
    uint64_t uiUnknown08;        // meaning unknown
    uint64_t uiUnknown10;        // meaning unknown
    uint64_t uiUnknown18;        // meaning unknown
    uint64_t uiUnknown20;        // meaning unknown
    uint64_t uiUnknown28;        // meaning unknown
    uint64_t uiUnknown30;        // meaning unknown
    uint64_t uiUnknown38;        // meaning unknown
    CombatGroup* pCombatGroup;   // +40
};

class CombatManager
{
public:
    void TargetLocalActor(Actor* apActor, CombatGroup* apGroup);
};

extern CombatManager* DAT_1459d9dc8;      // the combat manager
extern Actor* DAT_145aa4388;              // the player

struct CombatFlags
{
    uint32_t uiFlags;  // name guessed
};

struct CombatActor
{
    BSPointerHandle<Actor> hActor;  // +00
    float fWeightedDPS;             // +04
    float fCombatStrength;          // +08
    CombatFlags Flags;              // +0C
};

class CombatTarget : public CombatActor
{
public:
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
};

struct CombatMember : public CombatActor
{
    NiPointer<CombatCluster> spCluster;  // +10
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return ((T*)data)[auiIndex]; }
    void RemoveFast2(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiRemain = size - auiIndex - 1;
        if (uiRemain < auiCount)
            auiCount = uiRemain;
        ((T*)data)[auiIndex].~T();
        if (auiCount == size) MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        else MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiRemain = size - auiIndex - 1;
        if (uiRemain < auiCount)
            auiCount = uiRemain;
        ((T*)data)[auiIndex].~T();
        MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }
};

class CombatGroupDetectionListener;

class CombatGroup
{
public:
    void FinishLoadGame(BGSLoadGameBuffer*);

private:
    void UpdateCounts();
    void UpdateAttackerCounts();
    void RemoveMember(unsigned int auiIndex);

public:
    unsigned int uiGroupID;                                      // +00
    unsigned int uiGroupNum;                                     // +04
    BSTArray<CombatTarget> TargetArray;                          // +08
    BSTArray<CombatMember> MemberArray;                          // +20
    NiPointer<CombatGroupDetectionListener> spDetectionListener; // +38
};

// src: PC_PDB_2019 0x14102fc80
void CombatGroup::FinishLoadGame(BGSLoadGameBuffer*)
{
    uint32_t uiTargetCount = TargetArray.size;
    for (uint32_t i = 0; i < uiTargetCount; ++i)
    {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hActor);
        if (sptarget)
        {
            DAT_1459d9dc8->TargetLocalActor(sptarget, this);
        }
        else
        {
            TargetArray.RemoveFast(i, 1);
            --i;
            --uiTargetCount;
        }
    }

    uint32_t uiMemberCount = MemberArray.size;
    for (uint32_t i = 0; i < uiMemberCount; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (!spmember)
        {
            MemberArray.RemoveFast2(i, 1);
            --i;
            --uiMemberCount;
        }
    }

    UpdateCounts();
    UpdateAttackerCounts();

    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && spmember != DAT_145aa4388)
        {
            CombatController* pController = spmember->pCombatController;
            if (!pController || pController->pCombatGroup != this)
            {
                // Drop members that now belong to another group.
                BSPointerHandle<Actor> hMember = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(spmember);
                for (uint32_t j = 0; j < MemberArray.size; ++j)
                {
                    if (MemberArray[j].hActor.uiHandle == hMember.uiHandle)
                    {
                        RemoveMember(j);
                        break;
                    }
                }
                --i;
            }
        }
    }

    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && FUN_140db8920(spmember) == 0)
        {
            for (uint32_t j = 0; j < TargetArray.size; ++j)
            {
                CombatHandlePtr<Actor> sptarget(TargetArray[j].hActor);
                if (sptarget)
                    spmember->AddDetectionListener(sptarget, (DetectionListener*)spDetectionListener.m_pObject, DETECTION_PRIORITY_COMBAT);
            }
        }
    }
}
}   // namespace f4m_14102fc80
