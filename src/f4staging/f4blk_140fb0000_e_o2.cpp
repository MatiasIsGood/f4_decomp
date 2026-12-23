// src/f4staging/f4blk_140fb0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3A.h"
#include "TESForm.h"

// @f4 0x140fbe050
namespace f4m_140fbe050 {
struct BSTSmartPointerIntrusiveRefCount {};
class VATSCommand {
public:
    volatile long refCount;
    uint32_t actionID;
    uint32_t hTargetRef;
    uint8_t pad[0x121 - 0xc];
    uint8_t flags121;
};
template <class T, class Policy> struct BSTSmartPointer { T* pPtr; };

class TBOInstanceData {
public:
    virtual ~TBOInstanceData() throw() {}
    volatile long refCount;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT() throw()
    {
        TBOInstanceData* pending = spInstanceData;
        if (pending && !_InterlockedDecrement(&pending->refCount))
            delete pending;
    }
    void* pObject;
    TBOInstanceData* spInstanceData;
};
class BGSEquipIndex { public: uint32_t index; };
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw() {}
    virtual void DeleteThis() throw() {}
    volatile long refCount;
    __forceinline void DecRef() throw()
    {
        if (!((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1[5];
    BSHandleRefObject handleRef;
};
class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const throw();
};
template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

extern Actor* DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;
bool __declspec(noalias) FUN_14000ab60(uint32_t* hRef, NiPointer<TESObjectREFR>* out) throw();
void __declspec(noalias) FUN_1402bfcd0(VATSCommand* p) throw();
bool FUN_140699530(uint32_t actionID) throw();

class HitData {
public:
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& aWeapon, BGSEquipIndex aIndex, bool abIsMelee) throw();
    void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand) throw();

    uint8_t pad0[120];
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    uint8_t pad1[16];
    float fHealthDamage, fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage, fResistedTypedDamage;
    uint32_t eStagger;
    uint8_t pad2[20];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140fbe050
void HitData::InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand) throw()
{
    VATSCommand* command = aspVATSCommand.pPtr;
    if (!command || !command->hTargetRef)
        return;
    NiPointer<TESObjectREFR> spref;
    FUN_14000ab60(&command->hTargetRef, &spref);
    TESObjectREFR* refr = spref.m_pObject;
    if (!refr)
        return;
    VATSCommand* incoming = aspVATSCommand.pPtr;
    VATSCommand* previous = spVATSCommand.pPtr;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        spVATSCommand.pPtr = incoming;
        FUN_1402bfcd0(previous);
    }
    VATSCommand* current = spVATSCommand.pPtr;
    {
        BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
        Actor* target = refr->formType == 0x41 ? (Actor*)refr : 0;
        Actor* player = DAT_145aa4388;
        InitializeHitData(player, target, weapon, DAT_1458e2998, FUN_140699530(current->actionID));
    }
    if (!(aspVATSCommand.pPtr->flags121 & 0x80)) {
        uiFlags &= 0xfffffe07;
        *(uint64_t*)&fHealthDamage = 0;
        fTargetedLimbDamage = 0;
        *(uint64_t*)&fResistedPhysicalDamage = 0;
        eStagger = 0;
    }
    refr->handleRef.DecRef();
}
}   // namespace f4m_140fbe050

// @f4 0x140fbe1d0
namespace f4m_140fbe1d0 {
// src: PC_PDB_2019 0x140fbe1d0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle) {
        m_uiHandle = arHandle.m_uiHandle;
        return *this;
    }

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

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            m_pObject = pObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0) {
                pOld->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// Havok-to-game world scale.
extern __m128 DAT_145ad6e30;  // vHk2BSScaleSC

class NiPoint3A : public NiPoint3 {
public:
    float fPad;
};

inline void HkToNi(const hkVector4f& arVector, NiPoint3& arPoint) {
    const __m128 v = _mm_mul_ps(arVector.m_quad, DAT_145ad6e30);
    arPoint.x = _mm_cvtss_f32(v);
    arPoint.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    arPoint.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
}

inline void HkToNiPair(const hkVector4f& arVector, NiPoint3& arA, NiPoint3& arB) {
    const __m128 v = _mm_mul_ps(arVector.m_quad, DAT_145ad6e30);
    const float x = _mm_cvtss_f32(v);
    const float y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    const float z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
    arA.x = x;
    arA.y = y;
    arA.z = z;
    arB.x = x;
    arB.y = y;
    arB.z = z;
}

class bhkNPCollisionObject : public NiRefObject {};

struct DamageImpactData {
    NiPoint3A kLocation;   // 0x00
    NiPoint3A kNormal;     // 0x10
    NiPoint3A kVelocity;   // 0x20
    NiPointer<bhkNPCollisionObject> spCollisionObj;  // 0x30
    void* pUnknown38;
};

class Actor;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectREFRBases {
public:
    virtual ~TESObjectREFRBases();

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
};

class Actor : public TESObjectREFRBases, public ActorValueOwner {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

enum STAGGER_MAGNITUDE { STAGGER_NONE = 0 };

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStagger);
};

class TrapData {
public:
    BSPointerHandle<TESObjectREFRBases> hTrap;  // 0x00
    float fDamage;                         // 0x04
    float fLeveledDamage;                  // 0x08
    float fMinVelocity;                    // 0x0c
    float fPushBack;                       // 0x10
    float fDeathPushback;                  // 0x14
    float fStagger;                        // 0x18
    bool bContinuous;                      // 0x1c
    hkVector4f kPushbackVector;            // 0x20
    hkVector4f kHitLocation;               // 0x30
    unsigned int eMaterial;                // 0x40
};

class HitData {
public:
    void InitializeHitData(TrapData& arTrapData, Actor* apTarget);

private:
    void ReduceDamage(bool abUnknown);
    void SetSourceRef(BSPointerHandle<TESObjectREFRBases> ahSourceRef) { hSourceRef = ahSourceRef; }
    void DetermineOutcome();

public:
    DamageImpactData ImpactData;               // 0x00
    BSPointerHandle<Actor> hAggressor;         // 0x40
    BSPointerHandle<Actor> hTarget;            // 0x44
    BSPointerHandle<TESObjectREFRBases> hSourceRef;  // 0x48
    void* spAttackData;       // 0x50
    void* pWeaponObject;      // 0x58
    void* pWeaponData;        // 0x60
    void* pCriticalEffect;    // 0x68
    void* pHitEffect;         // 0x70
    void* spVATSCommand;      // 0x78
    const void* pAmmo;        // 0x80
    void* pDamageTypesA;      // 0x88
    float fHealthDamage;      // 0x90
    float fTotalDamage;       // 0x94
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;  // 0xac
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;          // 0xb8
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    unsigned int EquipIndex;  // 0xc8
    unsigned int uiMaterial;  // 0xcc
    unsigned int eDamageLimb; // 0xd0
};

// Fills the hit from a trap's damage, impact vectors (scaled from Havok space), push-back, stagger and material.
void HitData::InitializeHitData(TrapData& arTrapData, Actor* apTarget) {
    const float fDamage = arTrapData.fLeveledDamage + arTrapData.fDamage;
    if (apTarget) {
        hTarget = apTarget->GetActorHandle();
    }
    fHealthDamage = fDamage;
    fTotalDamage = fDamage;
    ReduceDamage(false);
    DetermineOutcome();
    SetSourceRef(arTrapData.hTrap);
    ImpactData.spCollisionObj = nullptr;
    HkToNi(arTrapData.kHitLocation, ImpactData.kLocation);
    HkToNiPair(arTrapData.kPushbackVector, ImpactData.kNormal, ImpactData.kVelocity);
    fPushBack = arTrapData.fPushBack;
    eStagger = CombatFormulas::CalcStagger(nullptr, apTarget, static_cast<int>(arTrapData.fStagger));
    uiMaterial = arTrapData.eMaterial;
}
}   // namespace f4m_140fbe1d0

// @f4 0x140fbea70
namespace f4m_140fbea70 {
// src: PC_PDB_2019 0x140fbea70 (function name and parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases, layouts and sizes of the
// stand-in types; ranges this function does not touch are gaps named by their offset)

// TESObjectWEAP::ucDefaultNumProjectiles (src: PDB 1.10.155): the shared map has no name at this address, so it is
// read through its address.
extern const unsigned char DAT_142c7f04c;

class Actor;
class BGSAttackData;
class bhkNPCollisionObject;
class SpellItem;
class TESAmmo;
class VATSCommand;
class BSTArrayHeapAllocator;
template <class TArrayElement, class TArrayAllocator>
class BSTArray;
template <class TTupleFirst, class TTupleSecond>
struct BSTTuple;
namespace BGSTypedFormValuePair
{
    union SharedVal;
}
enum STAGGER_MAGNITUDE : int;
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM : int;
}

// src: PDB 1.10.155 (class template, the member, the size, 0x8)
template <class TNiObject>
class NiPointer
{
public:
    TNiObject* m_pObject;
};

// src: PDB 1.10.155 (struct, members, the size, 0x40; 16-byte aligned like the shared OBJ_REFR over NiPoint3A)
struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
};

// src: PDB 1.10.155 (class, base over the shared TESForm, the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class, base, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x68 - 0x20];
};

// src: PDB 1.10.155 (class, the size, 0x10)
class TBO_InstanceData
{
public:
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class template over the shared BSUntypedPointerHandle<21,5>: base, the copy constructor and the
// copy assignment with their parameters, the bodies of their kept copies 0x14001ea00 and 0x140020520)
template <class THandleTarget, class THandleType>
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) { this->iBits = ahThat.iBits; }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class, GetHandle, the size, 0x110)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    unsigned char unknown000[0x110];
};

// src: PDB 1.10.155 (class, base, GetActorHandle, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    unsigned char unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (struct, empty)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template, the member, the size, 0x8)
template <class TSmartTarget, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    TSmartTarget* pPtr;
};

// src: PDB 1.10.155 (class, base, members, GetNumProjectiles with its parameter and its body, the size, 0x300)
class TESObjectWEAP : public TESBoundObject
{
public:
    // src: PDB 1.10.155 (struct, the member read here at its offset, the size, 0x30)
    struct RangedData
    {
        unsigned char unknown000[0x2c];
        unsigned char cNumProjectiles;
        unsigned char unknown02d[0x3];
    };

    // src: PDB 1.10.155 (struct, base, the member read here at its offset, the size, 0x138)
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char unknown010[0x98 - 0x10];
        RangedData* pRangedData;
        unsigned char unknown0a0[0x138 - 0xa0];
    };

    // src: PDB 1.10.155 (struct, base, the size, 0x138)
    struct Data : public InstanceData
    {
    };

    unsigned char GetNumProjectiles(const InstanceData* apData) const
    {
        unsigned char ucNumProjectiles = DAT_142c7f04c;
        if (apData && apData->pRangedData)
            ucNumProjectiles = apData->pRangedData->cNumProjectiles;
        else if (WeaponData.pRangedData)
            ucNumProjectiles = WeaponData.pRangedData->cNumProjectiles;
        return ucNumProjectiles;
    }

    unsigned char unknown068[0x198 - 0x68];
    Data WeaponData;
    unsigned char unknown2d0[0x300 - 0x2d0];
};

// src: PDB 1.10.155 (class, the member, the size, 0x4)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PDB 1.10.155 (class, members, the assignment, the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, QObject, QInstanceData, the size, 0x10)
template <class TInstanceForm>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    TInstanceForm* QObject() const { return static_cast<TInstanceForm*>(pObject); }
    const typename TInstanceForm::InstanceData* QInstanceData() const
    {
        return static_cast<const typename TInstanceForm::InstanceData*>(spInstanceData.pPtr);
    }
};

// src: PDB 1.10.155 (class, base, members, IsFlagSet with its parameter and its body, GetDistanceDamageMult, the
// size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    bool IsFlagSet(unsigned __int64 aeFlag) const { return (uiFlags & aeFlag) != 0; }
    float GetDistanceDamageMult(TESObjectREFR* apTarget) const;

    unsigned char unknown110[0x218 - 0x110];
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
    unsigned char unknown26a[0x270 - 0x26a];
};

// src: PDB 1.10.155 (class, members, Flag with its enumerators, IsFlagSet and SetFlag with their parameters and
// bodies, the called members with their parameters, the size, 0xe0)
class HitData
{
public:
    enum Flag
    {
        HD_BLOCKED = 1,
        HD_BLOCK_WITH_WEAPON = 2,
        HD_BLOCK_CANDIDATE = 4,
        HD_CRITICAL = 8,
        HD_CRITICAL_ON_DEATH = 0x10,
        HD_FATAL = 0x20,
        HD_DISMEMBER_LIMB = 0x40,
        HD_EXPLODE_LIMB = 0x80,
        HD_CRIPPLE_LIMB = 0x100,
        HD_DISARM = 0x200,
        HD_DISABLE_WEAPON = 0x400,
        HD_SNEAK_ATTACK = 0x800,
        HD_IGNORE_CRITICAL = 0x1000,
        HD_PREDICT_DAMAGE = 0x2000,
        HD_PREDICT_BASE_DAMAGE = 0x4000,
        HD_BASH = 0x8000,
        HD_TIMED_BASH = 0x10000,
        HD_POWER_ATTACK = 0x20000,
        HD_MELEE_ATTACK = 0x40000,
        HD_RICOCHET = 0x80000,
        HD_EXPLOSION = 0x100000
    };

    void InitializeHitData(Actor* apAggressor, Actor* apTarget, Projectile* apProjectile);

    bool IsFlagSet(Flag aeFlag) const { return (uiFlags & aeFlag) != 0; }
    void SetFlag(Flag aeFlag, bool abValue)
    {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    void MultLimbDamage();

private:
    float DetermineCriticalDamage();
    void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDamageMult);
    void AdjustAttackDamage();
    void SetTargetedLimb(Projectile* apProjectile);
    void ReduceDamage(bool abIgnoreBlocking);
    void DetermineOutcome();

public:
    DamageImpactData ImpactData;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    const TESAmmo* pAmmo;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    BGSEquipIndex EquipIndex;
    unsigned int uiMaterial;
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
    unsigned char unknown0d4[0xe0 - 0xd4];
};

// src: PC_PDB_2019 0x140fbea70
void HitData::InitializeHitData(Actor* apAggressor, Actor* apTarget, Projectile* apProjectile)
{
    SetFlag(HD_RICOCHET, apProjectile->IsFlagSet(0x1000000000ull)); // the projectile's flag bit 36
    if (apAggressor)
        hAggressor = apAggressor->GetActorHandle();
    if (apTarget)
        hTarget = apTarget->GetActorHandle();
    Weapon = apProjectile->WeaponSource;
    EquipIndex = apProjectile->EquipIndex;
    pAmmo = apProjectile->pAmmoSource;
    hSourceRef = apProjectile->GetHandle();
    fHealthDamage = apProjectile->fDamage;
    float fProjectileCount;
    if (Weapon.QObject())
        fProjectileCount = (float)Weapon.QObject()->GetNumProjectiles(Weapon.QInstanceData());
    else
        fProjectileCount = 1.0f;
    float fPower = 0.0f;
    if (apProjectile->fPower >= 0.0f)
        fPower = apProjectile->fPower;
    float fDamageMult = apProjectile->GetDistanceDamageMult(apTarget) * fPower * fProjectileCount;
    fHealthDamage *= fDamageMult;
    float fCriticalHealthDamage = DetermineCriticalDamage();
    float fCriticalPhysicalDamage = fCriticalHealthDamage;
    float fBaseHealthDamage = fHealthDamage;
    float fBasePhysicalDamage = fHealthDamage; // Q14: the physical damage before the weapon damage is collected, kept for the bytes (the PDB lists no such local); without it (fBaseHealthDamage used in its place) the function is the same 789 B with 8 B differing, the float register choices in the critical-damage sums
    fPhysicalDamage = fBasePhysicalDamage;
    CollectDamage(Weapon, fDamageMult);
    fCriticalHealthDamage += (fHealthDamage - fBaseHealthDamage) * (fCriticalDamageMult - 1.0f);
    fCriticalPhysicalDamage += (fPhysicalDamage - fBasePhysicalDamage) * (fCriticalDamageMult - 1.0f);
    fTotalDamage = fHealthDamage;
    AdjustAttackDamage();
    SetFlag(HD_BLOCK_CANDIDATE, apProjectile->IsFlagSet(0x8000000ull)); // the projectile's flag bit 27
    fHealthDamage += fCriticalHealthDamage;
    fPhysicalDamage += fCriticalPhysicalDamage;
    SetTargetedLimb(apProjectile);
    ReduceDamage(!IsFlagSet(HD_BLOCK_CANDIDATE));
    if (fProjectileCount > 1.0f)
    {
        float fInverseCount = 1.0f / fProjectileCount;
        fHealthDamage *= fInverseCount;
        fPhysicalDamage *= fInverseCount;
        fTotalDamage *= fInverseCount;
        fTargetedLimbDamage *= fInverseCount;
        fResistedTypedDamage *= fInverseCount;
        fResistedPhysicalDamage *= fInverseCount;
    }
    MultLimbDamage();
    DetermineOutcome();
}
}   // namespace f4m_140fbea70

// @f4 0x140fbed90
namespace f4m_140fbed90 {
struct Target_140fbed90 {
    uint8_t unk00[0x40];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c[0x44];
    float unk90;
    float unk94;
};

uint32_t* FUN_140d89690(void* source, void* out);
uint32_t* FUN_140411410(void* source, void* out);
void FUN_140fc00b0(Target_140fbed90* target, int flag);
void FUN_140fc17e0(Target_140fbed90* target);

void FUN_140fbed90(Target_140fbed90* target, void* sourceA, void* sourceB, float value)
{
    if (sourceA != 0) {
        uint32_t scratch;
        target->unk40 = *FUN_140d89690(sourceA, &scratch);
        target->unk48 = *FUN_140411410(sourceA, &scratch);
    }

    if (sourceB != 0) {
        uint32_t scratch;
        target->unk44 = *FUN_140d89690(sourceB, &scratch);
    }

    target->unk90 = value;
    target->unk94 = value;
    FUN_140fc00b0(target, 0);
    FUN_140fc17e0(target);
}
}   // namespace f4m_140fbed90

// @f4 0x140fbee30
namespace f4m_140fbee30 {
// Intrusively reference-counted object (count at +8, deleting destructor in slot 0).
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    long refCount;
};

// Object pointer plus a counted owner reference; released by hand.
struct SharedTarget {
    void* object;
    RefCountedObject* owner;

    SharedTarget* FUN_1402f7bf0(const SharedTarget& other);
    void Release() {
        RefCountedObject* current = owner;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class ObjectHandle {
public:
    ObjectHandle();
    uint32_t handle;
};

extern ObjectHandle DAT_1438cce04;

struct SourceObject {
    uint8_t unk000[0x5b0];
    SharedTarget unk5b0;
    uint8_t unk5c0[0x38];
    uint32_t unk5f8;

    bool IsFlag7Set() const { return (unk5f8 >> 7) & 1; }
    float FUN_140facf90();
    void* FUN_140fac5d0();
    ObjectHandle FUN_140411410();
};

struct TargetState {
    uint8_t unk00[0x40];
    ObjectHandle unk40;
    uint32_t unk44;
    ObjectHandle unk48;

    void FUN_140fbef10(void* first, void* second, SharedTarget* target, void* extra, float scale, float value);
    void FUN_140fbee30(void* first, void* second, SourceObject* source, float value);
};

void TargetState::FUN_140fbee30(void* first, void* second, SourceObject* source, float value) {
    SharedTarget target;
    target.FUN_1402f7bf0(source->unk5b0);
    FUN_140fbef10(first, second, &target, source->FUN_140fac5d0(), source->FUN_140facf90(), value);
    target.Release();
    unk48 = source->FUN_140411410();
    if (source->IsFlag7Set())
        unk40 = DAT_1438cce04;
}
}   // namespace f4m_140fbee30

// @f4 0x140fbef10
namespace f4m_140fbef10 {
enum STAGGER_MAGNITUDE { kNone };
template <int IndexBits, int GenerationBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &r) : value(r.value) {}
  BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &r) {
    value = r.value;
    return *this;
  }
};
template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  U handle;
  BSPointerHandle(const BSPointerHandle &rhs) : handle(rhs.handle) {}
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class ActorBase {
public:
  virtual ~ActorBase();
  char state[0x50];
};
class Actor : public ActorBase, public ActorValueOwner {
public:
  BSPointerHandle<Actor> GetActorHandle();
};
class TESObjectREFR;
class TESObjectWEAP;
class TESAmmo;
class BGSExplosion;
class BGSObjectInstance {
public:
  void *object;
  void *data;
  BGSObjectInstance &operator=(const BGSObjectInstance &);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatFormulas {
public:
  static STAGGER_MAGNITUDE CalcExplosionStagger(ActorValueOwner *apTarget,
                                                BGSExplosion *apExplosion,
                                                float afPower);
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT {};
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...);
};
extern Actor *DAT_1459d6fd0;

class HitData {
public:
  char ImpactData[64];
  BSPointerHandle<Actor> hAggressor, hTarget;
  BSPointerHandle<TESObjectREFR> hSourceRef;
  void *spAttackData;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  void *pCriticalEffect, *pHitEffect, *spVATSCommand;
  TESAmmo *pAmmo;
  void *pDamageTypesA;
  float fHealthDamage, fTotalDamage, fPhysicalDamage, fTargetedLimbDamage,
      fPercentBlocked, fResistedPhysicalDamage, fResistedTypedDamage;
  STAGGER_MAGNITUDE eStagger;
  float fSneakAttackBonus, fBonusHealthDamageMult, fPushBack, fReflectedDamage,
      fCriticalDamageMult;
  unsigned uiFlags, EquipIndex;
  bool HasFlag(unsigned i) const { return ((uiFlags >> i) & 1) != 0; }
  void InitializeExplosionData(Actor *apExplosionOwner, Actor *apTarget,
                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                               BGSExplosion &arExplosion, float afDamage,
                               float afPower);

private:
  float DetermineCriticalDamage();
  void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP> &, float);
  void AdjustAttackDamage();
  void ReduceDamage(bool);
  void DetermineOutcome();
};

// src: PC_PDB_2019 0x140fbef10
void HitData::InitializeExplosionData(
    Actor *apExplosionOwner, Actor *apTarget,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSExplosion &arExplosion,
    float afDamage, float afPower) {
  uiFlags |= 0x100000;
  if (apExplosionOwner)
    hAggressor = apExplosionOwner->GetActorHandle();
  if (apTarget)
    hTarget = apTarget->GetActorHandle();
  Weapon = arWeapon;
  fHealthDamage = afDamage * afPower;
  float criticalHealth = DetermineCriticalDamage();
  float criticalPhysical = criticalHealth;
  float base = fHealthDamage;
  fPhysicalDamage = base;
  CollectDamage(arWeapon, afPower);
  criticalHealth += (fHealthDamage - base) * (fCriticalDamageMult - 1.0f);
  criticalPhysical += (fPhysicalDamage - base) * (fCriticalDamageMult - 1.0f);
  eStagger = !HasFlag(14) ? CombatFormulas::CalcExplosionStagger(
                               apTarget, &arExplosion, afPower) : kNone;
  if (apExplosionOwner && apExplosionOwner == DAT_1459d6fd0)
    BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x63,
                                    apExplosionOwner, &Weapon, &fHealthDamage);
  BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x7c, apTarget,
                                  &fHealthDamage);
  AdjustAttackDamage();
  fHealthDamage += criticalHealth;
  fPhysicalDamage += criticalPhysical;
  ReduceDamage(true);
  DetermineOutcome();
}
}   // namespace f4m_140fbef10
