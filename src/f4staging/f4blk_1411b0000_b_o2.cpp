// src/f4staging/f4blk_1411b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1411bb150
namespace f4m_1411bb150 {
float Lerp(float a, float b, float t);
extern float DAT_1437212a8;

class CombatAIFormulas
{
public:
    static float CalcCoverChangeCoverChance();
};

class CombatBehaviorContextCover
{
public:
    float CalcChangeCoverChance() const;

    void* pCoverLocation;
    char pad8[0x20 - 8];
    uint8_t uiCoverAttempts;
    uint8_t pad21;
    bool bCoverExposed;
};

// src: PC_PDB_2019 0x1411bb150
float CombatBehaviorContextCover::CalcChangeCoverChance() const
{
    float fResult = 0.0f;
    if (pCoverLocation)
    {
        float fChance = CombatAIFormulas::CalcCoverChangeCoverChance();
        if (fChance > fResult && (bCoverExposed || uiCoverAttempts > 0))
            fResult = Lerp(fChance, 1.0f, DAT_1437212a8);
        else
            fResult = fChance;
    }
    return fResult;
}
}   // namespace f4m_1411bb150

// @f4 0x1411bbbb0
namespace f4m_1411bbbb0 {
// Same code as 0x14042bb70 (matched). Original name unknown.

bool FUN_1411bbbb0(void *const *block)
{
    return block[0] != 0;
}
}   // namespace f4m_1411bbbb0

// @f4 0x1411bbbc0
namespace f4m_1411bbbc0 {
struct CombatCoverState
{
    uint64_t unk00, unk08, unk10, unk18;
    uint8_t unk20;
    bool coverLost;                     // 0x21
};
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    CombatCoverState* coverState;       // 0x48
};
struct CombatBehaviorOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    CombatController* controller;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorOwner* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;      // the combat behavior thread that runs now

class CombatBehaviorContextCover
{
public:
    bool FUN_1411bbbc0() const;

    uint64_t unk00, unk08, unk10, unk18;
    uint8_t coverPhase;                 // 0x20
};

// Condition of the "Check Should Fail" node of the cover behavior.
bool CombatBehaviorContextCover::FUN_1411bbbc0() const
{
    return coverPhase > 1 || (coverPhase != 0 && DAT_146a8c8f0->behavior->controller->coverState->coverLost);
}
}   // namespace f4m_1411bbbc0

// @f4 0x1411bbc10
namespace f4m_1411bbc10 {
class Actor;

template <uint32_t IDBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<Actor> ActorHandle;

extern const ActorHandle DAT_1438cce04;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long uiRefCount;
};

enum ACTOR_STANCE { ACTOR_STANCE_2 = 2, ACTOR_STANCE_3 = 3 };

class Actor {
public:
    void SetStance(ACTOR_STANCE aeStance);
    uint32_t GetStance() const { return uiFlags134 & 0x3800; }

    uint64_t pad00[4];
    BSHandleRefObject kRefObject;   // 0x20
    uint8_t pad30[0x104];
    uint32_t uiFlags134;            // 0x134
};

template <class T>
class NiPointer {
public:
    NiPointer() {}

    T* m_pObject;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arOut);
};
namespace CombatCoverActorUtilities { bool StartAttackFromCover(Actor* apActor); }

struct CachedActorRef {
    Actor* pCached;
    ActorHandle hActor;

    CachedActorRef(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached), hActor(arHandle) {}
};

struct ScopedActorPtr {
    NiPointer<Actor> spActor;
    Actor* pActor;

    ScopedActorPtr(const CachedActorRef& arRef) {
        spActor.m_pObject = 0;
        Actor* pRes = arRef.pCached;
        if (arRef.hActor.uiHandle != 0) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.hActor, spActor);
            pRes = spActor.m_pObject;
        }
        pActor = pRes;
    }

    Actor* const& GetPtr() const { return pActor; }
    Actor* operator->() const { return GetPtr(); }
};

struct CombatTargetLocation {
    uint8_t pad00[0x20];
    float fZ;   // 0x20
};

class CombatController {
public:
    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CachedActorRef GetAttacker() const {
        ActorHandle hLocal = GetAttackerHandle();
        Actor* pCached = pCachedAttacker;
        return CachedActorRef(pCached, pCached ? DAT_1438cce04 : hLocal);
    }

    uint64_t pad00[13];
    ActorHandle hAttacker;              // 0x68
    uint32_t pad6C;
    uint64_t pad70[8];
    CombatTargetLocation* pTargetLocation;  // 0xb0
    uint64_t padB8[24];
    Actor* pCachedAttacker;             // 0x178
};

class CombatBehaviorController {
public:
    uint64_t pad00[13];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread {
public:
    CombatController* GetCombatController() const { return pController->pCombatController; }

    uint64_t pad00[43];
    CombatBehaviorController* pController;  // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct CombatCoverEdge {
    uint8_t GetCoverHeight(float afOffset) const;
    uint8_t pad00[0x44];
    float fEdgeZ;   // 0x44
};

class CombatCoverLocation {
public:
    float GetCoverWorldHeight() const;
    uint8_t pad00[0x10];
    CombatCoverEdge kEdge;      // 0x10
    uint8_t pad58[0x30];
    float fZ;                   // 0x88
    uint8_t pad8C[0x1c];
    uint32_t eType;             // 0xa8
    uint32_t padAC;
    float fOffset;              // 0xb0
};

class CombatSuppressiveFireBehavior {
public:
    void StartedSuppression();
};

template <class T>
class NiPointerPlain {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct AITimer { uint8_t data[8]; };
struct AITimeStamp { float fTime; };

class CombatBehaviorContextCover {
public:
    bool StartAttackFromCover();

    NiPointerPlain<CombatCoverLocation> spCoverLocation;
    NiPointerPlain<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

// src: PC_PDB_2019 0x1411bbc10
bool CombatBehaviorContextCover::StartAttackFromCover()
{
    ScopedActorPtr spattacker(DAT_146a8c8f0->GetCombatController()->GetAttacker());
    Actor* pAttacker = spattacker.pActor;
    Actor* pOwned = spattacker.spActor.m_pObject;
    CombatTargetLocation* pTarget = DAT_146a8c8f0->GetCombatController()->pTargetLocation;

    if (pAttacker->GetStance() == 0x1000 && pTarget) {
        CombatCoverLocation* pLoc = spCoverLocation;
        float fBase = pLoc->kEdge.fEdgeZ * 0.0f + pLoc->fZ;
        uint8_t ucHeight = pLoc->kEdge.GetCoverHeight(pLoc->fOffset);
        if (ucHeight + fBase > pTarget->fZ) {
            pAttacker->SetStance(ACTOR_STANCE_3);
            goto start;
        }
    }
    if (pAttacker->GetStance() == 0x1800 && spCoverLocation->eType == 2 && pTarget &&
        !(spCoverLocation->GetCoverWorldHeight() >= pTarget->fZ)) {
        pAttacker->SetStance(ACTOR_STANCE_2);
    }
start:
    bool bStarted = CombatCoverActorUtilities::StartAttackFromCover(pAttacker);
    if (bStarted && spSuppressiveFireBehavior) {
        spSuppressiveFireBehavior->StartedSuppression();
    }
    if (pOwned) {
        pOwned->kRefObject.DecRefCount();
    }
    return bStarted;
}
}   // namespace f4m_1411bbc10

// @f4 0x1411bbdc0
namespace f4m_1411bbdc0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatCoverActorUtilities::StopAttackFromCover)
namespace CombatCoverActorUtilities
{
    void StopAttackFromCover(Actor* apActor) throw();
}

// src: PC_PDB_2019 (CombatBehaviorContextCover)
class CombatBehaviorContextCover
{
public:
    void StopAttackFromCover();
};

// Ends the attacker's attack from cover.
// src: PC_PDB_2019 0x1411bbdc0
void CombatBehaviorContextCover::StopAttackFromCover()
{
    CombatTargetPtr spattacker(DAT_146a8c8f0->pContext->pController->GetAttacker());
    if (spattacker)
        CombatCoverActorUtilities::StopAttackFromCover(spattacker);
}
}   // namespace f4m_1411bbdc0

// @f4 0x1411bbe90
namespace f4m_1411bbe90 {
extern "C" float DAT_145ac7a08; // Current AI time.

class AITimeStamp {
public:
    explicit AITimeStamp(float value) : time(value) {}

private:
    float time;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    T* get() const { return object; }
    T* operator->() const { return object; }

    void Reset()
    {
        if (T* previous = object) {
            object = 0;
            previous->DecRefCount();
        }
    }

private:
    T* object;
};

class CombatCoverEdgeSegment {
public:
    bool AllowsAttackOverCover() const { return (static_cast<uint32_t>(flags) >> 2 & 1) != 0; }

private:
    uint32_t type;
    uint16_t coverRange;
    int16_t flags;
    char remainingSegmentData[0x20 - 8];
};

class CombatCoverLocation : public NiRefObject {
public:
    bool AllowsAttackFromCover() const { return (flags >> 10 & 1) != 0; }
    bool AllowsAttackOverCover() const { return segment.AllowsAttackOverCover(); }

private:
    char coverEdge[0x58];
    CombatCoverEdgeSegment segment;
    char locationData[0xac - 0x88];
    uint32_t flags;
};

class CombatSuppressiveFireBehavior : public NiRefObject {
public:
    void ClearSuppressor();
};

class CombatBehaviorContextCover {
public:
    void SetAttackFromCoverResult(bool success);

private:
    NiPointer<CombatCoverLocation> coverLocation;
    NiPointer<CombatSuppressiveFireBehavior> suppressiveFireBehavior;
    AITimeStamp lastStanceChangeTime;
    AITimeStamp lastPositionChangeTime;
    AITimeStamp enteredCoverTime;
    AITimeStamp lastAttackFromCoverTime;
    uint8_t consecutiveAttackFailures;
};

// src: PC_PDB_2019 0x1411bbe90
void CombatBehaviorContextCover::SetAttackFromCoverResult(bool success)
{
    consecutiveAttackFailures = success ? 0 : consecutiveAttackFailures + 1;
    lastAttackFromCoverTime = AITimeStamp(DAT_145ac7a08);

    if (suppressiveFireBehavior.get() &&
        (!coverLocation.get() || !coverLocation->AllowsAttackFromCover() || coverLocation->AllowsAttackOverCover())) {
        suppressiveFireBehavior->ClearSuppressor();
        suppressiveFireBehavior.Reset();
    }
}
}   // namespace f4m_1411bbe90
