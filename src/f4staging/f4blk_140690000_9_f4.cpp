// src/f4staging/f4blk_140690000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x140699380
namespace f4m_140699380 {
class PlayerCharacter : public Actor
{
public:
    static bool IsGodMode();
};

template<class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther)
    {
        // Q14: copy through a local; the member-initializer form does not match
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class VATSCommand;
class VATSCameraContext;
class Projectile;
class TESIdleForm;
class BSLight;
struct WeaponFiredEvent;
struct ProjectileBeginUpdateEvent;
struct TESHitEvent;
struct TESDeathEvent;

// src: PC_PDB_2019 VATS layout through spVATSAttacker
class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent>
{
public:
    enum VATS_MODE_ENUM : int {};

    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;
    VATS_MODE_ENUM eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    TESIdleForm* pMeleeAttack;
    NiPointer<BSLight> spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> spVATSTarget;
    NiPointer<Actor> spVATSAttacker;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT : int {};
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

extern VATS* DAT_1458e2a30;
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fActionPointsPowerAttackMult;
extern SettingT<GameSettingCollection> fActionPointsVATSMeleeMult;
extern SettingT<GameSettingCollection> fActionPointsRunAndGunMult;

class ActionPoints
{
public:
    enum Action : int {};
    static float AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack);
};

// src: PC_PDB_2019 0x140699380
float ActionPoints::AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack)
{
    float freloadAdjust;
    float fResult = afBaseActionPoints;
    if (PlayerCharacter::IsGodMode())
        fResult = 0.0f;
    else
    {
        switch (aeAction)
        {
        case static_cast<Action>(5):
            if (abVATS)
            {
                freloadAdjust = 1.0f;
                // Q14: named attacker temporaries; the ternary inline in the call does not match
                const NiPointer<Actor>& rspAttacker = DAT_1458e2a30->spVATSAttacker;
                Actor* pAttacker = rspAttacker ? rspAttacker : NiPointer<Actor>(pPlayer);
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x75), pAttacker, &freloadAdjust);
                fResult = freloadAdjust * fResult;
            }
            break;
        case static_cast<Action>(0):
        case static_cast<Action>(1):
        case static_cast<Action>(2):
            if (abSpecialAttack)
                fResult = fActionPointsPowerAttackMult.Float() * fResult;
            if (abVATS)
                fResult *= fActionPointsVATSMeleeMult.Float();
            break;
        }

        if (!abVATS)
            fResult *= fActionPointsRunAndGunMult.Float();
    }
    return fResult;
}
}   // namespace f4m_140699380

// @f4 0x140699d50
namespace f4m_140699d50 {
// addr: 0x140699d50

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: reasoned from PC_PDB_2019 0x140699d50 (ActorCause::GetActorCauseByID, Shared/AI/ActorCause.cpp)
// ActorCause::GetActorCauseByID: under the cause lock, finds the registered cause with this ID (none for a negative ID).

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock_140699d50
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// src: reasoned (empty iterator base with a user-declared destructor)
class BSTArrayIteratorBase_140699d50
{
public:
    ~BSTArrayIteratorBase_140699d50() {}
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class ActorCauseArray_140699d50
{
public:
    struct iterator_140699d50 : BSTArrayIteratorBase_140699d50 {
        iterator_140699d50(T* a) : p(a) {}
        T* p;
        T& operator*() const { return *p; }
        iterator_140699d50& operator++() { ++p; return *this; }
        bool operator!=(T* o) const { return p != o; }
    };
    T* beginptr() { T* p = pData; if (!uiSize) p = 0; return p; }
    T* end() { if (!uiSize) return 0; return pData + uiSize; }

    T* pData;               // 00
    uint32_t uiCapacity;    // 08
    uint32_t uiPad;         // 0C
    uint32_t uiSize;        // 10
};

// src: PC_PDB_2019 (ActorCause)
class ActorCause_140699d50
{
public:
    static ActorCause_140699d50* FUN_140699d50(int aiActorCauseID);

    uint32_t hActor;        // 00
    float kOrigin[3];       // 04
    int iActorCauseID;      // 10
    int iRefCount;          // 14
};

extern BSNonReentrantSpinLock_140699d50 DAT_145a01384;          // kCauseLock
extern ActorCauseArray_140699d50<ActorCause_140699d50*> DAT_145a01388;    // kCauseList

ActorCause_140699d50* ActorCause_140699d50::FUN_140699d50(int aiActorCauseID)
{
    if (aiActorCauseID < 0)
        return 0;

    BSAutoLock<BSNonReentrantSpinLock_140699d50> kLock(DAT_145a01384);
    ActorCauseArray_140699d50<ActorCause_140699d50*>::iterator_140699d50 it(DAT_145a01388.beginptr());
    ActorCause_140699d50** last = DAT_145a01388.end();
    for (; it != last; ++it)
    {
        ActorCause_140699d50* pCause = *it;
        if (pCause->iActorCauseID == aiActorCauseID)
            return pCause;
    }
    return 0;
}
}   // namespace f4m_140699d50
