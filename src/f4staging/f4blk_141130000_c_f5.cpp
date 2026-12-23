// src/f4staging/f4blk_141130000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x14113c7d0
namespace f4m_14113c7d0 {
// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the low bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }
};

class HandleManager;

template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle;

template <class T, class H>
class BSPointerHandle;

template <class T, class M>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 NiPointer<Actor>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    __forceinline NiPointer& operator=(T* apObject)
    {
        T* const pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    // Resolve a handle into this pointer: the handle is read after the object it names is made.
    __forceinline void Resolve(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        m_pObject = 0;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};


template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class TESObjectREFR;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry
{
    unsigned int uiBits;         // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject) throw()
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }
};



// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char ucFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    std::aligned_storage<0x88, 8>::type RefData;             // +0x030
    void* pParentCell;                                       // +0x0b8
};

class Actor : public TESObjectREFR
{
public:
    bool IsPlayerTeammate() const { return ((uiBoolBits >> 26) & 1) != 0; }

    std::aligned_storage<0x210, 8>::type ActorData;          // +0x0c0
    unsigned int uiBoolBits;                                 // +0x2d0
};

extern const ActorHandle DAT_1438cce04;
extern float DAT_145ac7a08;
extern Actor* DAT_145aa4388;

extern SettingT<GameSettingCollection> fCombatAnticipateTime;
extern SettingT<GameSettingCollection> fCombatHideFailedTargetLOSDistance;
extern SettingT<GameSettingCollection> fCombatHideFailedTargetDistance;
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax;
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMid;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    __forceinline bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    __forceinline void Reset(float afTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float GetTime() const { return fTimeStamp; }
    float fTimeStamp;
};

class NiPoint3;

class CombatState
{
public:
    // src: PC_PDB_2019 0x14108d7a0
    const NiPoint3& GetTargetLocation() const throw();
    AITimeStamp GetLastDamaged() const { return LastDamagedTimeStamp; }
    AITimeStamp GetLastAttacked() const { return LastAttackedTimeStamp; }

    std::aligned_storage<0x27, 1>::type StateData;           // +0x000
    bool bTargetLOS;                                         // +0x027
    std::aligned_storage<0x34, 4>::type StateData028;        // +0x028
    AITimeStamp LastAttackedTimeStamp;                       // +0x05c
    AITimeStamp LastDamagedTimeStamp;                        // +0x060
};

class CombatController
{
public:
    std::aligned_storage<0x48, 8>::type ControllerData;      // +0x000
    CombatState* pCombatState;                               // +0x048
    std::aligned_storage<0x18, 8>::type ControllerData050;   // +0x050
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type ControllerData070;  // +0x070
    Actor* pCachedAttacker;                                  // +0x178
    Actor* pCachedTarget;                                    // +0x180
};

class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;      // +0x000
    CombatController* pCombatController;                     // +0x068
};

class CombatBehaviorThread
{
public:
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend() throw();
    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed) throw();

    std::aligned_storage<0x158, 8>::type ThreadData;         // +0x000
    CombatBehaviorController* pController;                   // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatUtilities
{
public:
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef, TESObjectREFR* apTarget, float afTime) throw();
    static float GetAttackerTargetExtents(const Actor* apAttacker, const Actor* apTarget) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget) throw();
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const TESObjectREFR* apTarget) throw();
};

class CombatCoverLocation;

inline float Square(float afValue) { return afValue * afValue; }

struct CheckDistanceProxy
{
    CheckDistanceProxy(float afDistSq, float afExtents) : fDistSq(afDistSq), fExtents(afExtents) {}
    bool operator<(float afDist) const { float f = fExtents + afDist; return fDistSq < f * f; }
    float fDistSq;
    float fExtents;
};
inline CheckDistanceProxy CheckDist(const TESObjectREFR* a, const TESObjectREFR* b)
{
    return CheckDistanceProxy(
        CombatUtilities::CalculateDistanceSquared(a, b),
        CombatUtilities::GetAttackerTargetExtents(a, b));
}
inline bool operator>(float afDist, const CheckDistanceProxy& arProxy)
{
    float f = arProxy.fExtents + afDist;
    return arProxy.fDistSq < f * f;
}


namespace CombatCoverActorUtilities
{
    CombatCoverLocation* GetCoverLocation(const Actor& arActor) throw();
    bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCover, const NiPoint3& arLocation) throw();
}

// An actor named by the controller: its cached pointer, and the handle to resolve when there is none.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, ActorHandle ahHandle)
        : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle)
    {
    }

    T* pPointer;
    ActorHandle hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer.m_pObject;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    ~CombatHandlePtr()
    {
        T* const p = spPointer.m_pObject;
        if (p)
            p->DecRefCount();
    }

    NiPointer<T> spPointer;
    T* pPointer;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController() { return DAT_146a8c8f0->pController->pCombatController; }
    static CombatHandlePtrProxy<Actor> GetAttacker()
    {
        CombatController* const pController = DAT_146a8c8f0->pController->pCombatController;
        return CombatHandlePtrProxy<Actor>(pController->pCachedAttacker, pController->hAttacker);
    }
    static CombatHandlePtrProxy<Actor> GetTarget()
    {
        CombatController* const pController = DAT_146a8c8f0->pController->pCombatController;
        return CombatHandlePtrProxy<Actor>(pController->pCachedTarget, pController->hTarget);
    }
};

class CombatBehaviorAction;

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
};

template <class TContext>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatBehaviorContextFlee;

// src: PC_PDB_2019 CombatBehaviorHide  (game/ai/combat/combatbehaviorflee.h)
class CombatBehaviorHide : public CombatBehaviorContextAction<CombatBehaviorContextFlee>
{
public:
    void Update();

    AITimer HideTimer;                // +0x000
    AITimer CheckHideTimer;           // +0x008
};

// src: PC_PDB_2019 0x14113c7d0
void CombatBehaviorHide::Update()
{
    if (HideTimer.Elapsed())
    {
        DAT_146a8c8f0->Ascend();
    }
    else if (CheckHideTimer.Elapsed())
    {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorAccessors::GetAttacker());
        CombatHandlePtr<Actor> sptarget(CombatBehaviorAccessors::GetTarget());
        CombatState* const pState = CombatBehaviorAccessors::GetCombatController()->pCombatState;

        bool bFailed = false;
        if (sptarget.pPointer)
        {
            if (pState->bTargetLOS)
            {
                const float fDistance = CombatUtilities::CalculateAnticipatedDistanceSquared(
                    spattacker.pPointer, sptarget.pPointer, fCombatAnticipateTime.uValue.f);
                const float fBuffer = fCombatHideFailedTargetLOSDistance.uValue.f;
                const float fMin = CombatUtilities::GetAttackerTargetExtents(spattacker.pPointer, sptarget.pPointer) + fBuffer;
                if (!(fDistance >= fMin * fMin))
                    bFailed = true;
            }
            else
            {
                const float fBuffer = fCombatHideFailedTargetDistance.uValue.f;
                if (CheckDist(spattacker.pPointer, sptarget.pPointer) < fBuffer)
                    bFailed = true;
            }
        }

        if (!bFailed)
        {
            CombatCoverLocation* const pCover = CombatCoverActorUtilities::GetCoverLocation(*spattacker.pPointer);
            if (spattacker.pPointer->IsPlayerTeammate())
            {
                const float fMax = pCover ? fCombatHidePlayerTeammateDistanceMax.uValue.f
                                          : fCombatHidePlayerTeammateDistanceMid.uValue.f;
                if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, DAT_145aa4388) > fMax * fMax)
                    bFailed = true;
            }
            if (!bFailed)
            {
                if (pState->GetLastDamaged().GetTime() > HideTimer.fStartTime)
                {
                    bFailed = true;
                }
                else
                {
                    if (pState->GetLastAttacked().GetTime() > HideTimer.fStartTime)
                    {
                        if (!pCover
                            || !CombatCoverActorUtilities::CheckCoverSafe(spattacker.pPointer, pCover,
                                                                          pState->GetTargetLocation()))
                            bFailed = true;
                    }
                }
            }
        }

        if (bFailed)
        {
            CombatBehaviorThread* const pThread = DAT_146a8c8f0;
            pThread->SetFailed(true);
            pThread->Ascend();
        }
        CheckHideTimer.Reset(0.5f);
    }
}
}   // namespace f4m_14113c7d0
