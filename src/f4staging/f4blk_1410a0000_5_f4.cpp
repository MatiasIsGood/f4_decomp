// src/f4staging/f4blk_1410a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1410a5040
namespace f4m_1410a5040 {
// Reference-counted object behind a pointer handle: the low 10 bits of the count are the references.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
};

class TESObjectREFR_Sink30 { public: virtual ~TESObjectREFR_Sink30(); };
class TESObjectREFR_Sink38 { public: virtual ~TESObjectREFR_Sink38(); };
class TESObjectREFR_Sink40 { public: virtual ~TESObjectREFR_Sink40(); };
class TESObjectREFR_Holder48 { public: virtual ~TESObjectREFR_Holder48(); };
class TESObjectREFR_Keyword50 { public: virtual ~TESObjectREFR_Keyword50(); };

class TESWorldSpace;
extern const NiPoint3 DAT_145c08da0;

static __forceinline void Assign(NiPoint3& d, const NiPoint3& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        kLocation.x = DAT_145c08da0.x;
        kLocation.y = DAT_145c08da0.y;
        kLocation.z = DAT_145c08da0.z;
        pWorldSpace = 0;
    }
    BGSWorldLocation& operator=(const BGSWorldLocation& arLocation)
    {
        Assign(kLocation, arLocation.kLocation);
        pWorldSpace = arLocation.pWorldSpace;
        return *this;
    }

    NiPoint3 kLocation;          // 0x00
    TESWorldSpace* pWorldSpace;  // 0x10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFR_Sink30, public TESObjectREFR_Sink38,
    public TESObjectREFR_Sink40, public TESObjectREFR_Holder48, public TESObjectREFR_Keyword50, public ActorValueOwner
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

enum ACTOR_INTELLIGENCE_LEVEL { };

class Actor : public TESObjectREFR
{
public:
    unsigned short GetLevel() const;
    bool CanMove() const;
    ACTOR_INTELLIGENCE_LEVEL GetIntelligenceLevel() const;
    float GetDamagePerSecond(Actor* apTarget);
};

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template<unsigned int A, unsigned int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& a) { this->uiHandle = a.uiHandle; }
    operator bool() const { return this->uiHandle != 0; }
};

class HandleManager;

template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspPointer);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

// A pointer that is either the cached object or, while nothing is cached, the object behind a handle.
template<class T> class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// Holds the object of a CombatHandlePtrProxy for as long as it lives.
template<class T> class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        }
        else
        {
            pPtr = arProxy.pPtr;
        }
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatTarget
{
public:
    unsigned char pad_0000[0xc8];
    unsigned short usAttackerCount;   // 0xc8
};

class CombatGroup
{
public:
    CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor);
};

class CombatState
{
public:
    bool CheckTargetEngaged() const;
};

class CombatInventory
{
public:
    unsigned char pad_0000[0x1b4];
    float fOptimalRange;                  // 0x1b4
    unsigned char pad_01b8[0x14];
    float fMaximumOffensiveRange;         // 0x1cc
    float fOptimalOffensiveRange;         // 0x1d0
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }

    unsigned char pad_0000[0x40];
    CombatGroup* pCombatGroup;            // 0x40
    CombatState* pCombatState;            // 0x48
    CombatInventory* pCombatInventory;    // 0x50
    unsigned char pad_0058[0x10];
    BSPointerHandle<Actor> hAttacker;     // 0x68
    BSPointerHandle<Actor> hTarget;       // 0x6c
    unsigned char pad_0070[0x108];
    NiPointer<Actor> spCachedAttacker;    // 0x178
    NiPointer<Actor> spCachedTarget;      // 0x180
};

class CombatUtilities
{
public:
    static bool IsActorUsingMelee(Actor* apActor);
};

class ActorValue
{
public:
    unsigned char pad_0000[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern Actor* DAT_1459d6fd0;
extern SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeMult;
extern SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeOffset;
extern SettingT<GameSettingCollection> iCombatTargetSelectorFocusTargetMinLevel;

class CombatTargetSelectorData
{
public:
    CombatTargetSelectorData(Actor* apAttacker, CombatController* apCombatController);

    BGSWorldLocation AttackerWorldLocation;     // 0x00
    float fOptimalRange;                        // 0x18
    float fAttackerOptimalOffensiveRange;       // 0x1c
    float fAttackerMaximumOffensiveRange;       // 0x20
    unsigned int uiCurrentTargetAttackerCount;  // 0x24
    bool bAttackerUsingMelee;                   // 0x28
    bool bAttackerCanMove;                      // 0x29
    bool bAttackerFocused;                      // 0x2a
};

__forceinline bool IsHighEnoughLevel(Actor* apTarget)
{
    int iMinLevel = iCombatTargetSelectorFocusTargetMinLevel.uValue.i;
    return apTarget->GetLevel() >= iMinLevel;
}

__forceinline bool OutdamagesHealth(Actor* apTarget, Actor* apAttacker)
{
    ActorValueInfo* pHealth = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    return apTarget->GetDamagePerSecond(apAttacker) > apAttacker->GetBaseActorValue(*pHealth);
}

// src: PC_PDB_2019 0x1410a5040
// Gathers what the target selector needs to know about the attacker.
CombatTargetSelectorData::CombatTargetSelectorData(Actor* apAttacker, CombatController* apCombatController)
{
    AttackerWorldLocation = apAttacker->GetWorldLocation();
    fAttackerOptimalOffensiveRange = apCombatController->pCombatInventory->fOptimalOffensiveRange;
    fAttackerMaximumOffensiveRange = apCombatController->pCombatInventory->fMaximumOffensiveRange;
    fOptimalRange = fCombatTargetSelectorOptimalRangeMult.uValue.f * apCombatController->pCombatInventory->fOptimalRange
        + fCombatTargetSelectorOptimalRangeOffset.uValue.f;
    bAttackerUsingMelee = CombatUtilities::IsActorUsingMelee(apAttacker);
    bAttackerCanMove = apAttacker->CanMove();
    CombatTarget* pTarget = apCombatController->pCombatGroup->GetCombatTargetForActor(apCombatController->hTarget);
    uiCurrentTargetAttackerCount = pTarget ? pTarget->usAttackerCount : 0;

    CombatHandlePtr<Actor> sptarget(apCombatController->GetTarget());
    bAttackerFocused = sptarget && sptarget != DAT_1459d6fd0 && IsHighEnoughLevel(sptarget)
        && apCombatController->pCombatState->CheckTargetEngaged() && apAttacker->GetIntelligenceLevel() >= 2
        && OutdamagesHealth(sptarget, apAttacker);
}
}   // namespace f4m_1410a5040
