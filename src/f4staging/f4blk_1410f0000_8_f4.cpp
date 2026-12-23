// src/f4staging/f4blk_1410f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <new>

// @f4 0x1410f8580
namespace f4m_1410f8580 {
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

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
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
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
class HandleManager;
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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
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

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned auiIndex) const { return static_cast<const T*>(this->GetBuffer())[auiIndex]; }
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const
    {
        return (uiCapacity & 0x80000000) ? (void*)kData.cLocalBuffer : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used when the capacity flag is set
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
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

// Scatter table field names are guesses from their use here; offsets are the real ones.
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
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred

        template <class T>
        T* Get() const;
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        return ContextPtr.Get<T>();
    }
};

template <class T>
T* CombatBehaviorThread::ObjectPtr::Get() const
{
    return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
}

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatTargetLocation : public NiRefObject {};
class CombatBehaviorContextCloseMovement
{
public:
    NiPointer<class CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatTargetMapUtilities
{
public:
    static bool ReserveCurrentLocation(Actor*, Actor*, NiPointer<CombatTargetLocation>&);
};

class CombatBehaviorAdvance
{
public:
    void Enter();
};

class CombatBehaviorReposition : public CombatBehaviorAdvance
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x1410f8580
void CombatBehaviorReposition::Enter()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    NiPointer<CombatTargetLocation> sptargetLocation;
    if (CombatTargetMapUtilities::ReserveCurrentLocation(spattacker.pPointer, sptarget.pPointer, sptargetLocation))
    {
        DAT_146a8c8f0->GetCurrentContext<CombatBehaviorContextCloseMovement>()->spTargetLocation = static_cast<CombatTargetLocation*>(sptargetLocation);
        DAT_146a8c8f0->Ascend();
    }
    else
    {
        CombatBehaviorAdvance::Enter();
    }
}
}   // namespace f4m_1410f8580

// @f4 0x1410f8750
namespace f4m_1410f8750 {
class Actor;
class CombatController;
class CombatPath;
class CombatNavmeshSearch;
class TESForm;

// src: PDB 1.10.155
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : HandleBits(other.HandleBits) {}
    bool IsNull() const { return HandleBits.iBits == 0; }
    Handle HandleBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;
extern long DAT_145c08e70;
extern const float DAT_142c4b1a0;
extern SettingT<GameSettingCollection> fCombatSurroundDistanceMin;
extern SettingT<GameSettingCollection> fCombatSurroundDistanceMax;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const unsigned int count = _InterlockedDecrement(
            reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& pointer) : m_pObject(pointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    NiPointer& operator=(T* object)
    {
        T* oldObject = m_pObject;
        if (oldObject != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class TESObjectREFR {
public:
    BGSWorldLocation GetWorldLocation() const;

    unsigned char reservedBeforeHandle[0x20];
    BSHandleRefObject HandleReference;
    unsigned char reservedBeforeLocation[0xa0];
    NiPoint3 Location;
};

class Actor : public TESObjectREFR {
public:
    void IncRefCount() { HandleReference.IncRefCount(); }
    void DecRefCount() { HandleReference.DecRefCount(); }
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const ActorHandle& handle, NiPointer<T>& result);
};

template <class T> class CombatHandlePtr {
public:
    struct Lookup {
        Lookup(T* cached, const ActorHandle& source) : object(cached), handle(source) {}
        T* object;
        ActorHandle handle;
    };

    CombatHandlePtr() {}

    CombatHandlePtr(Lookup lookup)
    {
        pObject = Resolve(lookup);
    }

    T* Resolve(const Lookup& lookup)
    {
        if (lookup.handle.IsNull())
            return lookup.object;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(lookup.handle, spObject);
        return spObject.m_pObject;
    }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatInventory {
public:
    unsigned char reservedBeforeOptimalRange[0x1b4];
    float fOptimalMinRange;
};

class CombatController {
public:
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtr<Actor> GetAttacker() const
    {
        ActorHandle handle = hAttacker;
        Actor* cached = spCachedAttacker.m_pObject;
        return CombatHandlePtr<Actor>(CombatHandlePtr<Actor>::Lookup(cached, cached ? DAT_1438cce04 : handle));
    }

    CombatHandlePtr<Actor>::Lookup GetTargetLookup() const
    {
        ActorHandle handle = hTarget;
        Actor* cached = spCachedTarget.m_pObject;
        return CombatHandlePtr<Actor>::Lookup(cached, cached ? DAT_1438cce04 : handle);
    }

    unsigned char reservedBeforeInventory[0x50];
    CombatInventory* pCombatInventory;
    unsigned char reservedBeforeHandles[0x10];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char reservedBeforeCachedActors[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

bool FUN_1408a1120(const CombatController* controller, const BGSWorldLocation& location, float distance);

class CombatBehaviorController {
public:
    unsigned char reservedBeforeCombatController[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread {
public:
    void SetFailed(bool failed);
    void Ascend();
    unsigned char reservedBeforeController[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatRange {
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    float fMinRange;
    float fMaxRange;
};

class CombatAIFormulas {
public:
    static void CalcAdvanceRanges(Actor* attacker, Actor* target, CombatRange& ranges);
};

class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* attacker, const TESObjectREFR* target);
};

struct BSPathingLocation {
    unsigned char reservedBeforeClientData[0x23];
    unsigned char uiClientData;
};

struct BSPathingGoal {
    unsigned char reservedBeforeLocation[0x10];
    BSPathingLocation Location;
    unsigned char reservedAfterLocation[0x14];
};

struct BSPathingSearchParameters {
    enum FLAGS { ALLOW_INCOMPLETE_PATH = 1 };
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class CombatPathingRequest {
public:
    unsigned char reservedBeforeGoal[0x50];
    BSPathingGoal Goal;
    unsigned char Restrictions[0x18];
    BSPathingSearchParameters SearchParameters;
};

class CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicy() : pSearch(nullptr) {}
    CombatNavmeshSearch* pSearch;
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyRetreat(const TESObjectREFR& target, float distance)
        : Location(target.Location), fMinDistance(distance) {}

    NiPoint3 Location;
    float fMinDistance;
};

class CombatPathController;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class __declspec(novtable) CombatObject : public NiRefObject {
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    CombatObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer*);
    virtual void LoadGame(BGSLoadGameBuffer*);
};

class CombatPath : public CombatObject {
public:
    enum SPEED { SPEED_RUN = 5, SPEED_SPRINT = 7 };

    void AddPathController(CombatPathController* controller);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int);
    virtual bool GetPathDestination(BSPathingLocation*);
    virtual bool GetPathDistance(float*);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float, NiPoint3*);
    virtual void SetSpeed(float);
    virtual void SetSpeed(SPEED);
    virtual void SetAccelerationDecelerationMult(float);
    virtual void* GetPathRequest(unsigned int);
    virtual CombatPathingRequest* GetRequest();
};

template <class T> class CombatFlagsT {
public:
    CombatFlagsT(T flags) : Flags(flags) {}
    T Flags;
};

class CombatPathUtilities {
public:
    static CombatPath* CreatePath(Actor* attacker, Actor* target, float distance,
                                  CombatFlagsT<__int64> flags);
    template <class Goal>
    static CombatPath* CreateGenericPath(Actor* actor, const Goal& policy,
                                         CombatFlagsT<__int64> flags);
};

struct AITimer {
    float fStartTime;
    float fTargetTime;
};

class __declspec(novtable) CombatPathController : public CombatObject {
public:
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*);
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Shutdown(CombatPath*);

    NiPointer<CombatPathController> spNextController;
};

class CombatApproachTargetPathController : public CombatPathController {
public:
    __forceinline CombatApproachTargetPathController(ActorHandle target, float innerRadius, float outerRadius, float offset)
        : hTarget(target)
    {
        fPathingDistance = FLT_MAX;
        eSpeed = CombatPath::SPEED_SPRINT;
        fInnerRadius = innerRadius + offset;
        fOuterRadius = outerRadius + offset;
        UpdateTimer.fStartTime = -FLT_MAX;
        UpdateTimer.fTargetTime = -FLT_MAX;
        Flags = 0;
    }

    virtual ~CombatApproachTargetPathController();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer*);
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*);
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Shutdown(CombatPath*);

    ActorHandle hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    CombatPath::SPEED eSpeed;
    AITimer UpdateTimer;
    unsigned int Flags;
};

class CombatBehaviorSurround {
public:
    void Enter();
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1410f8750
void CombatBehaviorSurround::Enter()
{
    CombatHandlePtr<Actor> spattacker = DAT_146a8c8f0->pController->pCombatController->GetAttacker();
    Actor* attacker = spattacker.pObject;
    CombatBehaviorThread* __restrict pTgtThread = DAT_146a8c8f0;
    CombatBehaviorController* __restrict pTgtBeh = pTgtThread->pController;
    CombatController* __restrict pTgtCC = pTgtBeh->pCombatController;
    CombatHandlePtr<Actor>::Lookup targetLookup = pTgtCC->GetTargetLookup();
    CombatHandlePtr<Actor> sptarget;
    Actor* target = sptarget.Resolve(targetLookup);
    CombatBehaviorController* behavior = DAT_146a8c8f0->pController;
    sptarget.pObject = target;
    CombatController* controller = behavior->pCombatController;

    CombatRange advanceRanges;
    CombatAIFormulas::CalcAdvanceRanges(attacker, target, advanceRanges);
    const float optimalMinRange = controller->pCombatInventory->fOptimalMinRange;
    const float minDistance = advanceRanges.fMinRange + optimalMinRange + fCombatSurroundDistanceMin.uValue.f;
    const float maxDistance = advanceRanges.fMinRange + optimalMinRange + fCombatSurroundDistanceMax.uValue.f;
    const float desiredDistance = (maxDistance + minDistance) * DAT_142c4b1a0;

    if (!FUN_1408a1120(controller, target->GetWorldLocation(), desiredDistance))
        goto checkPath;

    {
        const float distanceSquared = CombatUtilities::CalculateDistanceSquared(attacker, target);
        if (distanceSquared > maxDistance * maxDistance) {
            spPath = CombatPathUtilities::CreatePath(attacker, target, desiredDistance, CombatPath::SPEED_RUN);
            CombatPathingRequest* request = spPath->GetRequest();
            request->Goal.Location.uiClientData &= ~1;
            request->Goal.Location.uiClientData |= 2;
            spPath->GetRequest()->SearchParameters.uiFlags |= BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH;
            spPath->AddPathController(new CombatApproachTargetPathController(
                DAT_146a8c8f0->pController->pCombatController->GetTargetHandle(),
                advanceRanges.fMinRange, advanceRanges.fMaxRange, optimalMinRange));
            spPath->Start();
        } else if (!(distanceSquared >= minDistance * minDistance)) {
            CombatPathingGoalPolicyRetreat retreatPolicy(*target, desiredDistance);
            spPath = CombatPathUtilities::CreateGenericPath(attacker, retreatPolicy, CombatPath::SPEED_RUN);
            spPath->GetRequest()->SearchParameters.uiFlags |= BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH;
            spPath->AddPathController(new CombatApproachTargetPathController(
                DAT_146a8c8f0->pController->pCombatController->GetTargetHandle(),
                advanceRanges.fMinRange, advanceRanges.fMaxRange, optimalMinRange));
            spPath->Start();
        }
    }

checkPath:
    if (!spPath.m_pObject) {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        thread->SetFailed(true);
        thread->Ascend();
    }
}
}   // namespace f4m_1410f8750
