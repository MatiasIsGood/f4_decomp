// src/f4staging/f4blk_1411b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "AITimeStamp.h"

// @f4 0x1411bb010
namespace f4m_1411bb010 {
class Actor;
class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

template <unsigned int IDBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;

    BSUntypedPointerHandle() : handle(0) {}
    explicit BSUntypedPointerHandle(uint32_t value) : handle(value) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<Actor> ActorHandle;

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }

    uint32_t GetQSType() const
    {
        return static_cast<uint32_t>(uiRefCount) >> 11;
    }
};

class Actor
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject refObj;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->refObj.DecRefCount();
        }
    }

    NiPointer& operator=(T* pObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != pObject)
        {
            if (pObject)
            {
                pObject->refObj.IncRefCount();
            }
            m_pObject = pObject;
            if (pPrevious)
            {
                pPrevious->refObj.DecRefCount();
            }
        }
        return *this;
    }

    T* Get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

struct BSHandleEntry
{
    uint32_t flagsAndAge;
    uint32_t pad04;
    BSHandleRefObject* object;
};

extern BSHandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& outPtr)
    {
        uint32_t raw = handle.handle;
        if (raw == 0)
        {
            outPtr = static_cast<T*>(0);
            return outPtr.m_pObject != 0;
        }

        uint32_t index = raw & 0x1FFFFF;
        uint32_t age = raw & 0x3E00000;
        BSHandleEntry& entry = DAT_1438cd030[index];
        BSHandleRefObject* refObj = entry.object;
        T* obj = refObj ? reinterpret_cast<T*>(reinterpret_cast<char*>(refObj) - 0x20) : static_cast<T*>(0);
        outPtr = obj;

        uint32_t entryFlags = entry.flagsAndAge;
        if ((entryFlags & 0x4000000) == 0 ||
            (entryFlags & 0x3E00000) != age ||
            outPtr.m_pObject->refObj.GetQSType() != index)
        {
            outPtr = static_cast<T*>(0);
        }
        return outPtr.m_pObject != 0;
    }
};

extern ActorHandle DAT_1438cce04;
extern float DAT_1437211b8;
extern float DAT_1437211a0;
extern float DAT_142c48d60;

float Lerp(float a, float b, float t);
float FUN_14123cf80(Actor* attacker);

struct CombatController
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    ActorHandle hAttacker;
    uint32_t unk6C;
    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint64_t unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128;
    uint64_t unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
    uint64_t unk170;
    Actor* pCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
};

struct CombatBehaviorController
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    CombatController* pCombatController;
};

struct CombatBehaviorThread
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct CachedActorSource
{
    Actor* pCached;
    ActorHandle hActor;

    CachedActorSource(Actor* cached, const ActorHandle& handle)
        : pCached(cached), hActor(handle)
    {}
};

struct CachedActorPointer
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    CachedActorPointer(const CachedActorSource& source)
        : spActor()
    {
        if (source.hActor.handle)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.hActor, spActor);
            pActor = spActor.Get();
        }
        else
        {
            pActor = source.pCached;
        }
    }

    Actor* Get() const { return pActor; }
};

struct AITimer
{
    float fTimer;
    float fCooldown;
};

struct AITimeStamp
{
    float fTimeStamp;
};

template <class T>
class CombatBehaviorContext
{
};

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    unsigned char ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;

    float CalcCoverFlankChance() const;
};

static inline CachedActorSource GetCurrentAttacker()
{
    CombatController* controller = DAT_146a8c8f0->pController->pCombatController;
    ActorHandle handle = controller->GetAttackerHandle();
    Actor* cached = controller->pCachedAttacker;
    return CachedActorSource(cached, cached ? DAT_1438cce04 : handle);
}

// src: PC_PDB_2019 0x1411bb010
float CombatBehaviorContextCover::CalcCoverFlankChance() const
{
    float flankChance = 0.0f;
    if (spCoverLocation.Get())
    {
        CachedActorPointer spattacker(GetCurrentAttacker());
        flankChance = FUN_14123cf80(spattacker.Get());
        if (flankChance > 0.0f)
        {
            if (bAttackLocationInvalid || ucAttackFromCoverFailedCount > 0)
            {
                flankChance = Lerp(flankChance, DAT_142c48d60, DAT_1437211a0);
            }
            else if (bAttackLocationThreatened)
            {
                flankChance = Lerp(flankChance, DAT_142c48d60, DAT_1437211b8);
            }
        }
    }
    return flankChance;
}
}   // namespace f4m_1411bb010

// @f4 0x1411bb1b0
namespace f4m_1411bb1b0 {
class HandleManager;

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

// Only the members this function needs.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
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

extern BSPointerHandle<Actor> DAT_1438cce04;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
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
        if (arProxy.hObject)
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element storage of a small array (N bytes)
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatBehaviorTreeNode;
class CombatController;
class CombatBehaviorThread;

// Only the members this function needs.
class CombatBehaviorStack
{
public:
    char* pBuffer;          // guess
    uint64_t uiUnknown08;   // meaning unknown
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
    };

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    unsigned int eStatus;
    unsigned int eState;
    int Flags;
    unsigned int uiThreadID;
    class CombatBehaviorController* pController;
};

// The current behavior thread of this worker thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorController
{
public:
    // ResourceMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatMember;
class CombatTarget;

class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint32_t uiUnknown50;  // meaning unknown
    float fAttackerVisibility;  // guess: mapped through the paired rush visibility settings
};

class CombatEventSource
{
public:
    // Map (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSSpinLock Lock;                  // +30
    unsigned int uiRegisteredEvents;  // +38
    unsigned int uiModifiedCount;     // +3C
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    unsigned int eCurrentStance;
    unsigned int eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    uint64_t UpdateTimer;  // AITimer, not used here
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea> > CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    // BehaviorTreeMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    uint64_t uiUnknown158;  // meaning unknown
    uint64_t uiUnknown160;  // meaning unknown
    uint64_t uiUnknown168;  // meaning unknown
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatAIFormulas
{
public:
    static float CalcCoverPairedRushChance(Actor* apAttacker);
    static float Interpolate(float, float, float, float, float);
};

extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMin;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMax;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMin;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMax;

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

class CombatBehaviorContextCover
{
public:
    float CalcCoverPairedRushChance() const;

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
};

// src: PC_PDB_2019 0x1411bb1b0
float CombatBehaviorContextCover::CalcCoverPairedRushChance() const
{
    float fChance = 0.0f;
    if (spCoverLocation)
    {
        CombatController* pCombatController = DAT_146a8c8f0->pController->pCombatController;
        if (pCombatController->pCombatGroup->MemberArray.size > 1)
        {
            CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
                pCombatController->spCachedAttacker, pCombatController->hAttacker));
            fChance = CombatAIFormulas::CalcCoverPairedRushChance(spattacker);
            if (fChance > 0.0f)
            {
                fChance *= CombatAIFormulas::Interpolate(
                    DAT_146a8c8f0->pController->pCombatController->pCombatState->fAttackerVisibility,
                    fCombatCoverPairedRushVisibilityMin.uValue.f, fCombatCoverPairedRushVisibilityMax.uValue.f,
                    fCombatCoverPairedRushVisibilityMultMax.uValue.f, fCombatCoverPairedRushVisibilityMultMin.uValue.f);
            }
        }
    }
    return fChance;
}
}   // namespace f4m_1411bb1b0

// @f4 0x1411bb320
namespace f4m_1411bb320 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // +08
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

// Only the members this function needs.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char pad30[0xa0];
    NiPoint3 Location;  // +D0
};

class Actor : public TESObjectREFR
{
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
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

extern BSPointerHandle<Actor> DAT_1438cce04;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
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
        if (arProxy.hObject)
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element storage of a small array (N bytes)
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatBehaviorTreeNode;
class CombatController;
class CombatBehaviorThread;

// Only the members this function needs.
class CombatBehaviorStack
{
public:
    char* pBuffer;          // guess
    uint64_t uiUnknown08;   // meaning unknown
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
    };

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    unsigned int eStatus;
    unsigned int eState;
    int Flags;
    unsigned int uiThreadID;
    class CombatBehaviorController* pController;
};

// The current behavior thread of this worker thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorController
{
public:
    // ResourceMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatMember;
class CombatTarget;

class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint16_t uiUnknown18;  // meaning unknown
    bool bUnknown1A;
    bool bUnknown1B;
    uint32_t uiUnknown1C;
    uint16_t uiUnknown20;
    bool bCanBlindFire;    // +22 guess
};

class CombatEventSource
{
public:
    // Map (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSSpinLock Lock;                  // +30
    unsigned int uiRegisteredEvents;  // +38
    unsigned int uiModifiedCount;     // +3C
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    unsigned int eCurrentStance;
    unsigned int eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    uint64_t UpdateTimer;  // AITimer, not used here
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea> > CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    // BehaviorTreeMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    uint64_t uiUnknown158;  // meaning unknown
    uint64_t uiUnknown160;  // meaning unknown
    uint64_t uiUnknown168;  // meaning unknown
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
};

class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();
    unsigned int uiRefCount;   // +08 name is a guess
    unsigned int uiUnknown0C;  // meaning unknown
};

class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    NiPoint3 ThreatLocation;            // +10
    BSPointerHandle<Actor> hSuppressor;            // +1C
    BSPointerHandle<Actor> hRequester;             // +20
};

class CombatCoverLocation;

class CombatAIFormulas
{
public:
    static float CalcCoverBlindFireChance(Actor* apActor);
    static float Approach(float afFrom, float afTo, float afAmount);
};

template <class T>
class CombatBehaviorContext
{
};

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    bool CanBlindFire() const;
    float CalcBlindFireChance() const;

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    unsigned char ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

bool FUN_140dab700(Actor* apActor, const NiPoint3& arPoint, float afAngle);  // Actor::IsPointInAimCone

extern const float DAT_145ada214;  // DEG_30
extern const float DAT_143720c00;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x1411bb320
float CombatBehaviorContextCover::CalcBlindFireChance() const
{
    float fChance = 0.0f;
    if (!(ucAttackFromCoverFailedCount > 0 && !bAttackLocationThreatened))
    {
    CombatSuppressiveFireBehavior* pSuppressiveFire = spSuppressiveFireBehavior;
    if ((!pSuppressiveFire || !pSuppressiveFire->hSuppressor.iHandle
         || pSuppressiveFire->uiRefCount < (pSuppressiveFire->hSuppressor.iHandle != pSuppressiveFire->hRequester.iHandle ? 2u : 1u))
        && DAT_146a8c8f0->pController->pCombatController->pCombatState->bCanBlindFire && CanBlindFire())
    {
        CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
        CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
        if (FUN_140dab700(sptarget.pObject, spattacker.pObject->Location, DAT_145ada214))
        {
            fChance = CombatAIFormulas::CalcCoverBlindFireChance(spattacker.pObject);
            if (bAttackLocationThreatened)
                fChance = CombatAIFormulas::Approach(fChance, DAT_142c48d60, DAT_143720c00);
        }
    }
    }
    return fChance;
}
}   // namespace f4m_1411bb320

// @f4 0x1411bb590
namespace f4m_1411bb590 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (a value stored next
    // to the smart pointer is read back from the stack after later calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> DAT_1438cce04;

// A handle lookup's smart pointer together with the raw pointer it yields.
template <class T>
struct LookupResult {
    NiPointer<T> spPtr;
    T* pPtr;
};

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    operator T*() const {
        LookupResult<T> result;
        if (hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hHandle, result.spPtr);
            result.pPtr = result.spPtr;
        } else {
            result.pPtr = pPtr;
        }
        return result.pPtr;
    }

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

class CombatState;

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    CombatState* pCombatState;                // +0x048
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return DAT_146a8c8f0->pController->pCombatController;
}

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

// The AI clock read by AI timers (bss, set at runtime).
extern float DAT_145ac7a08;

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class AITimeStamp {
public:
    float GetElapsedTime() const { return DAT_145ac7a08 - fTime; }

    float fTime;
};

class CombatAIFormulas {
public:
    static float CalcCoverWaitTime(Actor* apActor);
};

template <class T>
class CombatBehaviorContext {
};

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    float CalcCoverWaitTime() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

// src: PC_PDB_2019 0x1411bb590
float CombatBehaviorContextCover::CalcCoverWaitTime() const
{
    if (!(fEnteredCoverTimeStamp.GetElapsedTime() >= 1.0f)) {
        return 0.5f;
    }
    if (ucAttackFromCoverFailedCount > 0) {
        return 2.0f;
    }
    return CombatAIFormulas::CalcCoverWaitTime(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
}
}   // namespace f4m_1411bb590

// @f4 0x1411bb680
namespace f4m_1411bb680 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the handle is copied through other
    // registers and the function comes out 3 bytes shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();                 // 00

    void* sourceFiles;                  // 08  container of the files that define or change the form
    uint32_t formFlags;                 // 10
    uint32_t formID;                    // 14
    uint16_t inGameFormFlags;           // 18
    uint8_t formType;                   // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
};

class AIProcess;

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
// src: reasoned layout (the state flags at 134, bits 11 to 13 the gun state; the current process at 300)
class Actor : public TESObjectREFR
{
public:
    // src: reasoned name (the gun state kept in bits 11 to 13 of the state flags)
    uint32_t GetGunState() const { return (uiStateFlags >> 11) & 7; }

    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint32_t unk130;                    // 130
    uint32_t uiStateFlags;              // 134
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    uint64_t unk178;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t unk198;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t unk1a8;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t unk1c8;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t unk1d8;                    // 1d8
    uint64_t unk1e0;                    // 1e0
    uint64_t unk1e8;                    // 1e8
    uint64_t unk1f0;                    // 1f0
    uint64_t unk1f8;                    // 1f8
    uint64_t unk200;                    // 200
    uint64_t unk208;                    // 208
    uint64_t unk210;                    // 210
    uint64_t unk218;                    // 218
    uint64_t unk220;                    // 220
    uint64_t unk228;                    // 228
    uint64_t unk230;                    // 230
    uint64_t unk238;                    // 238
    uint64_t unk240;                    // 240
    uint64_t unk248;                    // 248
    uint64_t unk250;                    // 250
    uint64_t unk258;                    // 258
    uint64_t unk260;                    // 260
    uint64_t unk268;                    // 268
    uint64_t unk270;                    // 270
    uint64_t unk278;                    // 278
    uint64_t unk280;                    // 280
    uint64_t unk288;                    // 288
    uint64_t unk290;                    // 290
    uint64_t unk298;                    // 298
    uint64_t unk2a0;                    // 2a0
    uint64_t unk2a8;                    // 2a8
    uint64_t unk2b0;                    // 2b0
    uint64_t unk2b8;                    // 2b8
    uint64_t unk2c0;                    // 2c0
    uint64_t unk2c8;                    // 2c8
    uint64_t unk2d0;                    // 2d0
    uint64_t unk2d8;                    // 2d8
    uint64_t unk2e0;                    // 2e0
    uint64_t unk2e8;                    // 2e8
    uint64_t unk2f0;                    // 2f0
    uint64_t unk2f8;                    // 2f8
    AIProcess* pCurrentProcess;         // 300
};

// src: PC_PDB_2019 (NiPointer<T>)
// Q14: this stand-in has no destructor; the looked-up reference is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint32_t uiFlags;                   // 150  state flags
    uint32_t unk154;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;


// src: PC_PDB_2019 (CombatSharedObject)
// src: reasoned layout (the reference count at 08)
// src: PC_PDB_2019 (CombatCoverLocation)
// src: reasoned layout (the reference count at 08, the cover flags at ac)
class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();

    // src: reasoned name (bit 10 of the cover flags: the cover does not allow blind fire)
    bool IsNoBlindFire() const { return ((uiFlags >> 10) & 1) != 0; }

    uint32_t uiRefCount;                // 08
    uint32_t unkc;                      // 0c
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint32_t unka8;                     // a8
    uint32_t uiFlags;                   // ac
};

class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 (AITimer; 8 bytes)
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    float fTime;                // 00
};

// src: reasoned name (what the equipped-weapon visitor in CanBlindFire captures: its result)
struct CanBlindFireCaptures
{
    bool* pbResult;             // 00
};

// src: reasoned name (the visitor object handed to ForEachEquippedItem; it refers to its captures)
struct CanBlindFireVisitor
{
    CanBlindFireCaptures* pCaptures;    // 00
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x1411c8020 (AIProcess::ForEachEquippedItem, the instance for the CanBlindFire visitor)
    void FUN_1411c8020(unsigned char aucFormType, const CanBlindFireVisitor& arVisitor) const;

    // src: reasoned name (wraps the captures in the visitor object and visits the items)
    void VisitEquippedItems(unsigned char aucFormType, CanBlindFireCaptures& arCaptures) const
    {
        CanBlindFireVisitor visitor = { &arCaptures };
        FUN_1411c8020(aucFormType, visitor);
    }
};

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    bool CanBlindFire() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411bb680
bool CombatBehaviorContextCover::CanBlindFire() const
{
    bool bresult = false;
    // The attacker of the combat controller this behavior runs for.
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    // Blind fire needs a cover that allows it and an attacker whose gun is in states 2 to 5.
    if (spCoverLocation && !spCoverLocation->IsNoBlindFire() && spattacker->GetGunState() >= 2 && spattacker->GetGunState() <= 5) {
        // Any equipped weapon that can blind fire sets the result.
        CanBlindFireCaptures captures = { &bresult };
        spattacker->pCurrentProcess->VisitEquippedItems(0x2b, captures);
    }
    return bresult;
}
}   // namespace f4m_1411bb680

// @f4 0x1411bbf50
namespace f4m_1411bbf50 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> DAT_1438cce04;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatState {
public:
    const NiPoint3& GetTargetLocation() const;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    CombatState* pCombatState;                // +0x048
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return DAT_146a8c8f0->pController->pCombatController;
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared in BSTArray.h yet).
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (Allocator::data) {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(reinterpret_cast<BSTArrayBase*>(&this->size));
        FUN_141b11250(this);
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT(T aFlags = 0) : Flags(aFlags) {}

    T Flags;
};

template <class T>
class CombatEventT {
};

class CombatSuppressiveFireBehavior : public NiRefObject {
public:
    enum TYPE {
    };
};

class CombatSuppressiveFireRequest : public CombatEventT<CombatSuppressiveFireRequest> {
public:
    CombatSuppressiveFireRequest(Actor& arActor, const NiPoint3& arLocation, const NiPoint3& arThreatLocation, CombatFlagsT<int> aFlags = 0);

    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray;   // +0x00
    Actor* pActor;                                                                       // +0x18
    NiPoint3 ActorLocation;                                                              // +0x20
    NiPoint3 ThreatLocation;                                                             // +0x2c
    float fActorThreatAngle;                                                             // +0x38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;                                 // +0x40
    CombatSuppressiveFireBehavior::TYPE eType;                                           // +0x48
    CombatFlagsT<int> Flags;                                                             // +0x4c
};

class CombatTacticalUtilities {
public:
    static bool CanRequestSuppressiveFire(Actor* apActor);
    static bool CheckSuppressiveFireAvailable(CombatSuppressiveFireRequest& arRequest);
};

// A global point in uninitialized data (set at run time).
extern NiPoint3 DAT_145c08da0;

class CombatCoverLocation;

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class AITimeStamp {
public:
    float fTime;
};

template <class T>
class CombatBehaviorContext {
};

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    bool CheckSuppressiveFireAvailable() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

// src: PC_PDB_2019 0x1411bbf50
bool CombatBehaviorContextCover::CheckSuppressiveFireAvailable() const
{
    bool bAvailable = false;
    CombatHandlePtr<Actor> spattacker = CombatBehaviorController::GetCurrentCombatController()->GetAttacker();
    if (CombatTacticalUtilities::CanRequestSuppressiveFire(spattacker)) {
        CombatSuppressiveFireRequest request(*spattacker, CombatBehaviorController::GetCurrentCombatController()->GetCombatState()->GetTargetLocation(),
                                             DAT_145c08da0);
        bAvailable = CombatTacticalUtilities::CheckSuppressiveFireAvailable(request);
    }
    return bAvailable;
}
}   // namespace f4m_1411bbf50
