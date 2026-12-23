// src/f4staging/f4blk_140e20000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x140e2ee10
namespace f4m_140e2ee10 {
class TESWorldSpace;
class HandleManager;
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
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
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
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
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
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
    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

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

class BSPathingAvoidNodeArray;
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*);
};
class PlayerCharacter
{
public:
    bool IsPlayerFollower(Actor*);
    int GetNumberOfFollowers();
};
class AITimer
{
public:
    float fStartTime;   // name is a guess
    float fDuration;    // name is a guess
};


// TESPackage::Load restores the trailing fields individually.
struct PACKAGE_DATA
{
    unsigned int packageFlags; // inferred
    char packageType; // inferred
    unsigned char uiUnknown05; // meaning unknown
    unsigned char uiUnknown06; // meaning unknown
    unsigned short uiUnknown08; // meaning unknown
    unsigned short uiUnknown0A; // meaning unknown
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    bool GetIsCreated();
    void SetWaiting(bool);
    float GetPackageRadiusActorToRefTarget(Actor*, bool);
    PACKAGE_DATA PackData;
    class TESPackageData* pPackData;
    class PackageLocation* pPackLoc;
};
class ActorPackage
{
public:
    void Clear(Actor&);
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    class ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR> hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
};

class AIProcess
{
public:
    bool SetTargetForPackage(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);
    void ClearCurrentDataforProcess(Actor*);
    bool CheckforNewPackage(Actor*, bool);
private:
    void ProcessFollow_Low(Actor* apActor);

    class MiddleLowProcessData* pMiddleLow;
    class MiddleHighProcessData* pMiddleHigh;
    class HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    class CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<class ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer, fDeathTime, fTrackedDamage;
    class TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR> hFollowTarget, hTarget;
};

extern bool FUN_140daf800(Actor*);
extern PlayerCharacter* DAT_145aa4388;
extern int DAT_14371af28;
extern const float DAT_142c4b1f0;

// src: PC_PDB_2019 0x140e2ee10
void AIProcess::ProcessFollow_Low(Actor* apActor)
{
    if (CurrentPackage.pPackage && ((CurrentPackage.pPackage->PackData.packageFlags >> 16) & 1))
    {
        if (DAT_145aa4388->IsPlayerFollower(apActor))
            return;
        int followerLimit = DAT_14371af28;
        if (DAT_145aa4388->GetNumberOfFollowers() >= followerLimit)
            return;
        CurrentPackage.pPackage->SetWaiting(false);
    }
    NiPointer<TESObjectREFR> sptarget;
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
    RefHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        RefHandles::GetSmartPointer(hTarget, sptarget);
    }
    if (!sptarget || (CurrentPackage.pPackage->pPackLoc &&
        CurrentPackage.pPackage->IsActorAtLocation(apActor, false, DAT_142c4b1f0, false) &&
        CurrentPackage.pPackage->PackData.packageType == 1))
    {
        AddToProcedureIndexRunning(apActor, 1);
        if (CurrentPackage.pPackage->GetIsCreated())
        {
            ClearCurrentDataforProcess(apActor);
            CurrentPackage.Clear(*apActor);
            CheckforNewPackage(apActor, false);
        }
    }
    else
    {
        float radius = CurrentPackage.pPackage->GetPackageRadiusActorToRefTarget(apActor, false);
        bool sameWorld = true;
        TESWorldSpace* actorWorld = apActor->GetWorldspace();
        if (actorWorld != sptarget->GetWorldspace())
            sameWorld = false;
        if (!FUN_140daf800(apActor) && sptarget &&
            (!sameWorld || apActor->GetDistanceSqFromReference(sptarget, false, false, true) > radius * radius))
        {
            TESObjectCELL* cell = sptarget->pParentCell;
            apActor->SetPathfindingGoal(sptarget->data.Location, cell,
                                        sptarget->GetWorldspace(), radius, 0);
        }
    }
}
}   // namespace f4m_140e2ee10
