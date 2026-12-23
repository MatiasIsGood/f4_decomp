// src/f4staging/f4blk_140fe0000_4_f5_mnipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "hkPlanarPrelude.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include <float.h>

// @f4 0x140fe4140
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fe4140 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// Partial engine declarations. Field names and inline operations outside
// the PDB layouts are inferred from the access patterns in the launch path.
class NiBound
{
public:
    NiPoint3 m_kCenter; // 0x0
    float m_fRadius;    // 0xc
};

class NiNode;
class NiAVObject : public NiRefObject
{
public:
    unsigned char pad010[0x18];
    NiNode* m_pkParent; // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;  // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    unsigned char pad100[0x20];
};

class TESObjectWEAP;
struct WeaponFiringData
{
    unsigned char pad000[0x2c];
    unsigned char ucNumProjectiles;    // 0x2c
};

// Instance data viewed through its weapon-specific fields.
class TBO_InstanceData
{
public:
    virtual void Release(uint32_t auiFlags);
    uint32_t uiRefCount;    // 0x8
    unsigned char pad00c[0x8c];
    WeaponFiringData* pFiringData;   // 0x98
    unsigned char pad0a0[0x70];
    uint32_t uiWeaponFlags;    // 0x110
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& a);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && !_InterlockedDecrement((long*)&p->uiRefCount))
            p->Release(1);
    }
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class ReferencedFormType>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

template <class CountedObjectType>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(CountedObjectType* pObject);
};

template <class SmartPointerObjectType, template <class CountedObjectType> class RefCountPolicyType>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicyType<SmartPointerObjectType>::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        SmartPointerObjectType* pNew = arOther.pPtr;
        if (pNew != pPtr)
        {
            SmartPointerObjectType* pOld = pPtr;
            pPtr = pNew;
            if (pNew)
                pNew->IncRefCount();
            RefCountPolicyType<SmartPointerObjectType>::Release(pOld);
        }
        return *this;
    }
    void reset()
    {
        if (pPtr)
        {
            SmartPointerObjectType* pOld = pPtr;
            pPtr = 0;
            RefCountPolicyType<SmartPointerObjectType>::Release(pOld);
        }
    }
    SmartPointerObjectType* operator->() const { return pPtr; }
    SmartPointerObjectType* pPtr;
};

class HandleManager;
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };

};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

struct hknpBodyId
{
    uint32_t iBodyId;
};

class hknpBody
{
public:
    unsigned char pad000[0x40];
    unsigned char ucFlags;  // 0x40
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
    bool GetCenterOfMassInWorld(hkVector4f& arkCenterOfMass) const;
    bool GetLinearVelocity(hkVector4f& arkVelocity) const;
    bool GetAabb(hkAabb& arkAabb) const;
};

// The shared AIProcess layout omits this query.
class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class Actor;
class PlayerCamera
{
public:
    void Get1stPersonCameraPosition(NiPoint3& arkPosition);
};

class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    float GetLooking() const;
    // Slots following TESForm up to the virtual query for the actor's heading.
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Slot290();
    virtual void Slot298();
    virtual void Slot2a0();
    virtual void Slot2a8();
    virtual void Slot2b0();
    virtual void Slot2b8();
    virtual void Slot2c0();
    virtual void Slot2c8();
    virtual void Slot2d0();
    virtual void Slot2d8();
    virtual void Slot2e0();
    virtual void Slot2e8();
    virtual void Slot2f0();
    virtual void Slot2f8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual void Slot360();
    virtual void Slot368();
    virtual void Slot370();
    virtual void Slot378();
    virtual void Slot380();
    virtual void Slot388();
    virtual void Slot390();
    virtual void Slot398();
    virtual void Slot3a0();
    virtual void Slot3a8();
    virtual void Slot3b0();
    virtual void Slot3b8();
    virtual void Slot3c0();
    virtual void Slot3c8();
    virtual void Slot3d0();
    virtual void Slot3d8();
    virtual void Slot3e0();
    virtual void Slot3e8();
    virtual void Slot3f0();
    virtual void Slot3f8();
    virtual void Slot400();
    virtual void Slot408();
    virtual void Slot410();
    virtual void Slot418();
    virtual void Slot420();
    virtual void Slot428();
    virtual void Slot430();
    virtual void Slot438();
    virtual void Slot440();
    virtual void Slot448();
    virtual void Slot450();
    virtual void Slot458();
    virtual void Slot460();
    virtual void Slot468();
    virtual void Slot470();
    virtual void Slot478();
    virtual void Slot480();
    virtual void Slot488();
    virtual void Slot490();
    virtual void Slot498();
    virtual void Slot4a0();
    virtual void Slot4a8();
    virtual void Slot4b0();
    virtual void Slot4b8();
    virtual void Slot4c0();
    virtual void Slot4c8();
    virtual void Slot4d0();
    virtual void Slot4d8();
    virtual void Slot4e0();
    virtual void Slot4e8();
    virtual void Slot4f0();
    virtual void Slot4f8();
    virtual void Slot500();
    virtual void Slot508();
    virtual void Slot510();
    virtual void Slot518();
    virtual void Slot520();
    virtual void Slot528();
    virtual void Slot530();
    virtual void Slot538();
    virtual void Slot540();
    virtual void Slot548();
    virtual void Slot550();
    virtual void Slot558();
    virtual void Slot560();
    virtual void Slot568();
    virtual void Slot570();
    virtual void Slot578();
    virtual void Slot580();
    virtual void Slot588();
    virtual void Slot590();
    virtual void Slot598();
    virtual void Slot5a0();
    virtual void Slot5a8();
    virtual void Slot5b0();
    virtual void Slot5b8();
    virtual void Slot5c0();
    virtual void Slot5c8();
    virtual void Slot5d0();
    virtual void Slot5d8();
    virtual void Slot5e0();
    virtual void Slot5e8();
    virtual void Slot5f0();
    virtual void Slot5f8();
    virtual void Slot600();
    virtual void Slot608();
    virtual void Slot610();
    virtual void Slot618();
    virtual void Slot620();
    virtual void Slot628();
    virtual void Slot630();
    virtual float GetHeading() const; // slot 199 (+0x638) reads data.Angle.z
    unsigned char pad110[0x1f0];
    AIProcess* pCurrentProcess; // 0x300
};

extern const unsigned char DAT_142c7f04c;
class TESObjectWEAP : public TESForm
{
public:
    unsigned char pad020[0x210];
    WeaponFiringData* pFiringData;  // 0x230
    unsigned char pad238[0x70];
    uint32_t uiWeaponFlags;    // 0x2a8
    unsigned char GetNumProjectiles(const TBO_InstanceData* info) const
    {
        const WeaponFiringData* data;
        unsigned char count = DAT_142c7f04c;
        if (info && (data = info->pFiringData) != 0)
            count = data->ucNumProjectiles;
        else if ((data = pFiringData) != 0)
            count = data->ucNumProjectiles;
        return count;
    }
    bool QBit(uint32_t v, unsigned bit) const { return ((v >> bit) & 1u) != 0; }
    bool QForceConeOfFire(const TBO_InstanceData* info) const
    {
        if (info)
            return QBit(info->uiWeaponFlags, 15);
        return QBit(uiWeaponFlags, 15);
    }
};

class BGSProjectile
{
public:
    float GetGravity() const { return QFlag(17) ? 1.0f : fGravity; }
    float GetSpeed() const { return fSpeed; }
    unsigned char pad000[0xc0];
    bool QFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    uint32_t uiFlags;   // 0xc0
    float fGravity; // 0xc4
    float fSpeed; // 0xc8
    unsigned char pad0cc[0x74];
    BGSProjectile* pAltProjectile;  // 0x140
    unsigned char ucField148;   // 0x148
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kEntryPointPenetration = 105
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class CombatUtilities
{
public:
    static void GetAimAnglesFromVector(const NiPoint3& arkAimVec, float& afZAngle, float& afXAngle);
    static float FindAngleOfProjectile(NiPoint3 akAimVec, float afSpeed, float afGravity, bool abFlag);
};

class VATSCommand
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    uint32_t uiRefCount;    // 0x0
    uint32_t eType; // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget; // 0x8
    uint32_t eLimb; // 0xc
    NiPointer<NiAVObject> spAimAtObj;   // 0x10
    unsigned char pad018[0x108];
    unsigned char ucFireShots;  // 0x120
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bSpendCriticalCharge : 1;
    bool bNextShotCausesCritical : 1;
    bool bShotFired : 1;
    bool bAttackChanceHit : 1;  // 0x121 bit 7
};

class VATSCameraContext
{
public:
    struct CameraField
    {
        unsigned char pad000[0x6c];
        bool QFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
        uint32_t uiFlags;   // 0x6c
    };
    unsigned char pad000[0x18];
    CameraField* pField18;  // 0x18
};

class CombatController;
class TESAmmo;
class TESObjectCELL;
class MagicItem;
class AlchemyItem;
class Projectile;
class BSLight;
class TESIdleForm;
class ProjectileLaunchData
{
public:
    NiPoint3 Origin;    // 0x0
    NiPoint3 ContactNormal; // 0xc
    BGSProjectile* pProjectileBase; // 0x18
    TESObjectREFR* pShooter;    // 0x20
    CombatController* pShooterCombatController; // 0x28
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;   // 0x30
    TESAmmo* pFromAmmo; // 0x40
    BGSEquipIndex EquipIndex;   // 0x48
    float fZAngle;  // 0x4c
    float fXAngle;  // 0x50
    float fYAngle;  // 0x54
    TESObjectREFR* pHomingTarget;   // 0x58
    TESObjectCELL* pParentCell; // 0x60
    MagicItem* pSpell;  // 0x68
    uint32_t eCastingSource;    // 0x70: MagicSystem::CastingSource
    AlchemyItem* pPoison;   // 0x78
    int iArea;  // 0x80
    float fPower;   // 0x84
    float fScale;   // 0x88
    float fConeOfFireRadiusMult;    // 0x8c
    uint32_t eTargetLimb;   // 0x90: BGSBodyPartDefs::LIMB_ENUM
    bool bAlwaysHit;    // 0x94
    bool bNoDamageOutsideCombat;    // 0x95
    bool bAutoAim;  // 0x96
    bool bUseOrigin;    // 0x97
    bool bDeferInitialization;  // 0x98
    bool bTracer;   // 0x99
    bool bForceConeOfFire;  // 0x9a
    bool bIntentionalMiss;  // 0x9b
    bool bAllow3D;  // 0x9c
    bool bPenetrates;   // 0x9d
    bool bIgnoreNearCollisions; // 0x9e
};

class VATS
{
public:
    void SetProjectileLaunchData(ProjectileLaunchData& arLaunchData, NiAVObject* apFireObject);
    typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> CommandPtr;
    // The current action is the head of the queue while the VATS lock is held.
    bool GetCurrentAction(CommandPtr& arCommand) const
    {
        BSAutoLock<BSSpinLock> kAutoLock(kSpinLock);
        arCommand.reset();
        if (CommandsA.size != 0)
            arCommand = static_cast<const CommandPtr*>(CommandsA.data)[0];
        return arCommand.pPtr != 0;
    }
    unsigned char pad000[0x28];
    BSTArray<CommandPtr, BSTArrayHeapAllocator> CommandsA; // 0x28
    uint32_t eMode; // 0x40: VATS::VATS_MODE_ENUM
    VATSCameraContext& rCameraContext;  // 0x48
    float fCastingAfterKillDelay;   // 0x50
    NiPointer<Projectile> spFirstProjectile;    // 0x58
    NiPointer<Projectile> spLastProjectile; // 0x60
    float fFakeShotCounter; // 0x68
    TESIdleForm* pMeleeAttack;  // 0x70
    NiPointer<BSLight> spVATSLight; // 0x78
    int iKillCount; // 0x80
    float fMagicTimeSlowdown;   // 0x84
    float fPlayerMagicTimeSlowdown; // 0x88
    NiPointer<TESObjectREFR> spVATSTarget;  // 0x90
    NiPointer<Actor> spVATSAttacker;    // 0x98
    NiPointer<Actor> spStranger;    // 0xa0
    NiPointer<Projectile> spPredictionProjectile;   // 0xa8
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand; // 0xb0
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spSightedCommand;    // 0xb8
    float fVATSPlaybackTimer;   // 0xc0
    float fVATSCommandTimer;    // 0xc4
    bool bProjectileNearTarget; // 0xc8
    bool bApplyCritical;    // 0xc9
    bool bFirstAttackExecuted;  // 0xca
    bool bFirstAttackFired; // 0xcb
    bool bReadyForShutdown; // 0xcc
    bool bWantsStranger;    // 0xcd
    mutable BSSpinLock kSpinLock;   // 0xd0
};

static_assert(sizeof(VATS) == 0xd8, "VATS layout");
static_assert(sizeof(ProjectileLaunchData) == 0xa0, "Projectile launch data layout");
static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");

extern Actor* DAT_1459d6fd0; // TESObjectREFR::pPlayerRefr (shared map name)
extern PlayerCamera* DAT_1458ceb28;
extern BGSEquipIndex DAT_1458e2998;
extern float DAT_1437b302c; // degrees to radians
extern float DAT_1437b32b8;
extern float DAT_1437b32a0;
extern float DAT_143726d38; // fVATSConeOfFireMultShotgun
extern float DAT_143726d20; // fVATSConeOfFireMult
extern float DAT_145b5b6d0;
extern __m128 DAT_145ad7110; // Havok to world units
extern __m128 DAT_143828570;
extern NiPoint3 DAT_1438487a0;
extern const __m128 DAT_142c4a520;           // positive infinity
extern const __m128 DAT_142c49380;           // mask to clear lane W

class __declspec(align(16)) AlignedPoint : public NiPoint3A
{
public:
    AlignedPoint() {}
    AlignedPoint(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint(const __m128& vec) : NiPoint3A(vec) {}
    using NiPoint3A::operator=;
};

inline __m128 Dot3(const __m128& a, const __m128& b)
{
    __m128 prod = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(prod, prod, _MM_SHUFFLE(2,1,2,1));
    prod = _mm_add_ss(prod, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1,1,1,1));
    prod = _mm_add_ss(prod, yz);
    return _mm_shuffle_ps(prod, prod, 0);
}

inline __m128 Cross3(const __m128& a, const __m128& b)
{
    __m128 ayzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3,0,2,1));
    __m128 bzxy = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3,1,0,2));
    __m128 p = _mm_mul_ps(ayzx, bzxy);
    __m128 azxy = _mm_shuffle_ps(ayzx, ayzx, _MM_SHUFFLE(3,0,2,1));
    __m128 byzx = _mm_shuffle_ps(bzxy, bzxy, _MM_SHUFFLE(3,1,0,2));
    return _mm_and_ps(_mm_sub_ps(p, _mm_mul_ps(azxy, byzx)), DAT_142c49380);
}

// Length of the three spatial components. Infinite distances contribute zero.
inline float AimDistance(const __m128& v)
{
    __m128 squared = _mm_mul_ps(v, v);
    __m128 zy = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1,2,1,2));
    squared = _mm_add_ss(squared, zy);
    squared = _mm_add_ss(squared, _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1,1,1,1)));
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
    return _mm_cvtss_f32(_mm_and_ps(length, _mm_cmpneq_ps(length, DAT_142c4a520)));
}

inline __m128 SafeNormalize3(const __m128& akVector)
{
    __m128 kLength = _mm_sqrt_ps(Dot3(akVector, akVector));
    __m128 kResult = _mm_div_ps(akVector, kLength);
    kResult = _mm_and_ps(kResult, _mm_cmpneq_ps(kLength, _mm_setzero_ps()));
    return _mm_and_ps(kResult, _mm_cmpneq_ps(kLength, DAT_142c4a520));
}

// src: PC_PDB_2019 0x140fe4140
void VATS::SetProjectileLaunchData(ProjectileLaunchData& arLaunchData, NiAVObject* apFireObject)
{
    if (!spVATSAttacker)
        return;
    arLaunchData.fZAngle = FLT_MAX;
    arLaunchData.fXAngle = FLT_MAX;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCommand;
    if (GetCurrentAction(spCommand) && spCommand->spAimAtObj && arLaunchData.pProjectileBase)
    {
        if (rCameraContext.pField18 && rCameraContext.pField18->QFlag(4) &&
            arLaunchData.pProjectileBase->pAltProjectile)
        {
            arLaunchData.pProjectileBase = arLaunchData.pProjectileBase->pAltProjectile;
        }
        else if (arLaunchData.pProjectileBase->ucField148 > 0 && spCommand->bAttackChanceHit)
        {
            arLaunchData.bTracer = true;
        }
        const bool bFirstPersonAim = arLaunchData.pProjectileBase->QFlag(18);
        if (bFirstPersonAim && spVATSAttacker == DAT_1459d6fd0)
        {
            DAT_1458ceb28->Get1stPersonCameraPosition(arLaunchData.Origin);
            const NiPoint3& position = spVATSAttacker->data.Location;
            arLaunchData.Origin.x = position.x + arLaunchData.Origin.x;
            arLaunchData.Origin.y = position.y + arLaunchData.Origin.y;
            arLaunchData.Origin.z = position.z + arLaunchData.Origin.z;
        }
        if (spCommand->bAttackChanceHit)
        {
            const uint32_t uiProjectileFlags = arLaunchData.pProjectileBase->uiFlags;
            if (((uiProjectileFlags >> 16) & 1) || ((uiProjectileFlags >> 22) & 1))
                arLaunchData.bIgnoreNearCollisions = true;
        }
        if (arLaunchData.pProjectileBase->QFlag(11))
        {
            float fenablePenetration = 0.0f;
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPointPenetration, spVATSAttacker, &arLaunchData.FromWeapon, &fenablePenetration);
            if (fenablePenetration > 0.0f)
                arLaunchData.bPenetrates = true;
        }

        // Lead moving bodies and aim at the center of stationary bounds.
        AlignedPoint aimAtPos(spCommand->spAimAtObj->m_kWorld.m_Translate);
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(spCommand->spAimAtObj);
        const hknpBody* pBody = 0;
        if (pCollisionObject && pCollisionObject->GetBodyId().iBodyId != 0x7fffffff &&
            (pBody = pCollisionObject->GetBody()) != 0)
        {
            if (pBody->ucFlags & 2)
            {
                hkVector4f hkcenterOfMass;
                pCollisionObject->GetCenterOfMassInWorld(hkcenterOfMass);
                AlignedPoint kCenterOfMass(_mm_mul_ps(hkcenterOfMass.getQuad(), DAT_145ad7110));
                hkVector4f hkvelocity;
                pCollisionObject->GetLinearVelocity(hkvelocity);
                AlignedPoint velocity;
                _mm_store_ps(&velocity.x,
                    _mm_mul_ps(hkvelocity.getQuad(), DAT_145ad7110));
                AlignedPoint kLead;
                _mm_store_ps(&kLead.x,
                    _mm_mul_ps(_mm_load_ps(&velocity.x), _mm_set1_ps(DAT_145b5b6d0)));
                _mm_store_ps(&aimAtPos.x, _mm_add_ps(_mm_load_ps(&kLead.x), kCenterOfMass));
            }
            else
            {
                hkAabb hkbound;
                pCollisionObject->GetAabb(hkbound);
                _mm_store_ps(&aimAtPos.x,
                    _mm_mul_ps(_mm_mul_ps(_mm_add_ps(hkbound.m_max.getQuad(), hkbound.m_min.getQuad()), DAT_143828570), DAT_145ad7110));
            }
        }
        else if (spCommand->spAimAtObj->m_kWorldBound.m_fRadius > 0.0f)
        {
            aimAtPos = spCommand->spAimAtObj->m_kWorldBound.m_kCenter;
        }

        __declspec(align(16)) NiPoint3A kOrigin(arLaunchData.Origin);
        AlignedPoint aimVec;
        _mm_store_ps(&aimVec.x, _mm_sub_ps(_mm_load_ps(&aimAtPos.x), _mm_load_ps(&kOrigin.x)));
        const float fAimLength = AimDistance(aimVec);
        if (apFireObject && bFirstPersonAim)
        {
            const NiPoint4& forward = apFireObject->m_kWorld.m_Rotate.m_pEntry[1];
            AlignedPoint kFireDir(NiPoint3(forward.v.x, forward.v.y, forward.v.z));
            const float fCos = _mm_cvtss_f32(Dot3(_mm_load_ps(&kFireDir.x), _mm_load_ps(&aimVec.x))) / fAimLength;
            float fAngle;
            if (fCos > -1.0f)
            {
                if (fCos < 1.0f)
                    fAngle = acosf(fCos);
                else
                    fAngle = 0.0f;
            }
            else
            {
                fAngle = 3.14159274f;
            }
            if (fAngle > DAT_1437b302c * DAT_1437b32b8)
            {
                arLaunchData.bAllow3D = false;
                arLaunchData.bTracer = false;
            }
        }

        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(spCommand->hTarget, sptarget);
        arLaunchData.pHomingTarget = sptarget;
        if (spCommand->bAttackChanceHit)
        {
            CombatUtilities::GetAimAnglesFromVector(aimVec, arLaunchData.fZAngle, arLaunchData.fXAngle);
            arLaunchData.eTargetLimb = spCommand->eLimb;
            BGSObjectInstanceT<TESObjectWEAP> weapon = spVATSAttacker->GetCurrentWeapon(DAT_1458e2998);
            if (weapon.pObject)
            {
                const bool bMultiShot =
                    static_cast<TESObjectWEAP*>(weapon.pObject)->GetNumProjectiles(weapon.pInstanceData) > 1;
                arLaunchData.bForceConeOfFire =
                    static_cast<TESObjectWEAP*>(weapon.pObject)->QForceConeOfFire(weapon.pInstanceData) || bMultiShot;
                arLaunchData.fConeOfFireRadiusMult = bMultiShot ? DAT_143726d38 : DAT_143726d20;
            }
        }
        else
        {
            arLaunchData.bIntentionalMiss = true;
            Actor* pTargetActor = 0;
            if (sptarget)
                pTargetActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
            bhkNPCollisionObject* pPoseBound;
            hkAabb aabbHK;
            if (pTargetActor && pTargetActor->pCurrentProcess &&
                (pPoseBound = pTargetActor->pCurrentProcess->GetPoseBound()) != 0 &&
                pPoseBound->GetAabb(aabbHK))
            {
                AlignedPoint aabbExtents;
                _mm_store_ps(&aabbExtents.x,
                    _mm_mul_ps(_mm_sub_ps(aabbHK.m_max.getQuad(), aabbHK.m_min.getQuad()), DAT_145ad7110));
                AlignedPoint aabbMin;
                _mm_store_ps(&aabbMin.x,
                    _mm_mul_ps(aabbHK.m_min.getQuad(), DAT_145ad7110));
                AlignedPoint aimPlaneBasisVecs[2];
                __declspec(align(16)) NiPoint3A kUnitZ(NiPoint3::UNIT_Z);
                AlignedPoint axis0;
                _mm_store_ps(&axis0.x, SafeNormalize3(Cross3(aimVec, _mm_load_ps(&kUnitZ.x))));
                _mm_store_ps(&aimPlaneBasisVecs[0].x, _mm_load_ps(&axis0.x));
                if (aimPlaneBasisVecs[0] == NiPoint3::ZERO)
                    aimPlaneBasisVecs[0] = DAT_1438487a0;
                AlignedPoint axis1;
                _mm_store_ps(&axis1.x, SafeNormalize3(Cross3(aimPlaneBasisVecs[0], aimVec)));
                _mm_store_ps(&aimPlaneBasisVecs[1].x, _mm_load_ps(&axis1.x));

                // Project all eight corners onto the two axes perpendicular to the shot.
                float xprojBounds[2];
                float yprojBounds[2];
                yprojBounds[0] = xprojBounds[0] = FLT_MAX;
                yprojBounds[1] = xprojBounds[1] = -FLT_MAX;
                for (uint32_t i = 0; i < 8; ++i)
                {
                    AlignedPoint aabbPoint;
                    _mm_store_ps(&aabbPoint.x, _mm_load_ps(&aabbMin.x));
                    if (i & 1)
                        aabbPoint.x += aabbExtents.x;
                    if (i & 2)
                        aabbPoint.y += aabbExtents.y;
                    if (i & 4)
                        aabbPoint.z += aabbExtents.z;
                    const float fProjY = _mm_cvtss_f32(Dot3(aabbPoint, _mm_load_ps(&aimPlaneBasisVecs[1].x)));
                    const float fProjX = _mm_cvtss_f32(Dot3(aabbPoint, _mm_load_ps(&aimPlaneBasisVecs[0].x)));
                    xprojBounds[0] = xprojBounds[0] < fProjX ? xprojBounds[0] : fProjX;
                    xprojBounds[1] = xprojBounds[1] > fProjX ? xprojBounds[1] : fProjX;
                    yprojBounds[0] = yprojBounds[0] < fProjY ? yprojBounds[0] : fProjY;
                    yprojBounds[1] = yprojBounds[1] > fProjY ? yprojBounds[1] : fProjY;
                }

                // Offset the shot toward the nearer edge of the projected pose.
                float centerToAimObjProj[2];
                float aimObjToExtentProj[2];
                const float halfExtent0 = (xprojBounds[1] - xprojBounds[0]) * 0.5f;
                const float halfExtent1 = (yprojBounds[1] - yprojBounds[0]) * 0.5f;
                AlignedPoint poseCenter;
                _mm_store_ps(&poseCenter.x,
                    _mm_mul_ps(_mm_mul_ps(_mm_add_ps(aabbHK.m_max.getQuad(), aabbHK.m_min.getQuad()), DAT_143828570), DAT_145ad7110));
                NiPoint3 kCenterToAimObj = spCommand->spAimAtObj->m_kWorld.m_Translate - poseCenter;
                for (int i = 0; i < 2; ++i)
                    centerToAimObjProj[i] = kCenterToAimObj.Dot(aimPlaneBasisVecs[i]);
                aimObjToExtentProj[0] = halfExtent0 - fabsf(centerToAimObjProj[0]);
                aimObjToExtentProj[1] = halfExtent1 - fabsf(centerToAimObjProj[1]);
                const int uiAxis = aimObjToExtentProj[0] < aimObjToExtentProj[1] ? 0 : 1;
                const float fSign = centerToAimObjProj[uiAxis] < 0.0f ? -1.0f : 1.0f;
                AlignedPoint kOffset;
                _mm_store_ps(&kOffset.x,
                    _mm_mul_ps(_mm_load_ps(&aimPlaneBasisVecs[static_cast<uint32_t>(uiAxis)].x),
                        _mm_set1_ps(fSign * aimObjToExtentProj[uiAxis])));
                NiPoint3 aimVecMiss;
                aimVecMiss.x = kOffset.x;
                aimVecMiss.y = kOffset.y;
                aimVecMiss.z = kOffset.z;

                // Limit the angular deviation while preserving the miss direction.
                const float fMissLength = aimVecMiss.Length();
                const float fMaxMissAngle = DAT_1437b32a0 * DAT_1437b302c;
                if (fAimLength > 0.0f && fMissLength > 0.0f && atanf(fMissLength / fAimLength) > fMaxMissAngle)
                {
                    const float fScale = tanf(fMaxMissAngle) * fAimLength / fMissLength;
                    aimVecMiss *= fScale;
                }
                __declspec(align(16)) NiPoint3A kMiss(aimVecMiss);
                AlignedPoint kMissAimVec;
                _mm_store_ps(&kMissAimVec.x,
                    _mm_add_ps(_mm_load_ps(&kMiss.x), aimVec));
                CombatUtilities::GetAimAnglesFromVector(kMissAimVec, arLaunchData.fZAngle, arLaunchData.fXAngle);
            }
        }

        if (arLaunchData.pProjectileBase->GetGravity() > 0.0f)
        {
            arLaunchData.fXAngle = -CombatUtilities::FindAngleOfProjectile(
                aimVec, arLaunchData.pProjectileBase->GetSpeed(),
                arLaunchData.pProjectileBase->GetGravity(), false);
        }
    }

    if (arLaunchData.fXAngle == FLT_MAX && arLaunchData.fZAngle == FLT_MAX)
    {
        arLaunchData.fZAngle = spVATSAttacker->GetHeading();
        arLaunchData.fXAngle = spVATSAttacker->GetLooking();
    }
}
}   // namespace f4m_140fe4140
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
