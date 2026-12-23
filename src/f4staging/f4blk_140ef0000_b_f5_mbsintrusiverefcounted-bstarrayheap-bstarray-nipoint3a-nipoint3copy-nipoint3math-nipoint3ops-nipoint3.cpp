// src/f4staging/f4blk_140ef0000_b_f5_mbsintrusiverefcounted-bstarrayheap-bstarray-nipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "Setting.h"
#include "NiTransform.h"
#include <float.h>
#include "hkcdRay.h"
#include "havok_base.h"

// @f4 0x140efb120
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140efb120 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140efb120 (function name, parameters and locals)

// The auxiliary methods below reconstruct the same translation unit. Their
// field names and the partial scene, detection, and ray-query layouts are
// inferred from the calls and offsets in GetAutoAimActor (0x140efe5b0),
// ActorTargetFinder (0x140f00900), its actor visitor (0x140f00bd0), and
// CalculateMagnetism (0x140f014f0). The handle lookup follows 0x14000ab60.
class HandleManager;
class TESObjectCELL;
class NiNode;
class AIProcess;
class ActorKnowledge;
class CFilter;

// Partial reference layout including the virtual queries used by magnetism.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    virtual ~TESObjectREFR();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiNode* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();

    unsigned char pad030[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;  // c0
    unsigned char pad0f0[0x20];
};

// Q14: the weapon type enumeration with our enumerator names (values -1 to 6 are the melee range the code tests)
enum WEAPON_TYPE
{
    WEAPON_TYPE_NONE = -1,
    WEAPON_TYPE_HAND_TO_HAND = 0,
    WEAPON_TYPE_ONE_HAND_SWORD = 1,
    WEAPON_TYPE_ONE_HAND_DAGGER = 2,
    WEAPON_TYPE_ONE_HAND_AXE = 3,
    WEAPON_TYPE_ONE_HAND_MACE = 4,
    WEAPON_TYPE_TWO_HAND_SWORD = 5,
    WEAPON_TYPE_TWO_HAND_AXE = 6,
    WEAPON_TYPE_GUN = 9
};

class TESObjectWEAP
{
public:
    unsigned char pad000[0x2cf];
    signed char cWeaponType;  // 2cf

    // Q14: our helpers, the weapon type as its enumeration and the melee test written as a switch
    WEAPON_TYPE GetWeaponType() const { return static_cast<WEAPON_TYPE>(cWeaponType); }
    bool IsMelee() const
    {
        switch (GetWeaponType())
        {
        case WEAPON_TYPE_NONE:
        case WEAPON_TYPE_HAND_TO_HAND:
        case WEAPON_TYPE_ONE_HAND_SWORD:
        case WEAPON_TYPE_ONE_HAND_DAGGER:
        case WEAPON_TYPE_ONE_HAND_AXE:
        case WEAPON_TYPE_ONE_HAND_MACE:
        case WEAPON_TYPE_TWO_HAND_SWORD:
        case WEAPON_TYPE_TWO_HAND_AXE:
            return true;
        default:
            return false;
        }
    }
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    T0* pPtr;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class BGSEquipIndex
{
public:
    unsigned int iIndex;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual void unknown7A8();
    virtual void unknown7B0();
    virtual void unknown7B8();
    virtual void unknown7C0();
    virtual void unknown7C8();
    virtual void unknown7D0();
    virtual void unknown7D8();
    virtual void unknown7E0();
    virtual void unknown7E8();
    virtual void unknown7F0();
    virtual void unknown7F8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual void unknown858();
    virtual void unknown860();
    virtual void unknown868();
    virtual void unknown870();
    virtual void unknown878();
    virtual void unknown880();
    virtual void unknown888();
    virtual void unknown890();
    virtual NiPoint3 GetPoint(int which) const;
    ActorKnowledge* GetActorKnowledge(Actor* actor);
    float GetHeight() const;
    CFilter GetCollisionFilter() const;
    float FUN_140d86590() const;
    bool GetHostileToActor(Actor* apActor);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;

    // Q14: our helpers, the gun state test (sighted or firing sighted) and the weapon state as its enumeration
    bool IsInSights() const { return nGunState == 6 || nGunState == 8; }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }

    unsigned char pad138[0x1c8];
    AIProcess* process;
    unsigned char pad308[0x188];
};

class PlayerCharacter : public Actor
{
public:
    void GetAutoAimActor(NiPointer<Actor>&) const;
    NiPoint3 UpdateMagnetism(const NiPoint3&, const NiPoint3& arAngleDeltaRad);

    unsigned char pad490[0x6cc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGrabbedObject;  // b5c
    unsigned char padb60[0xf8];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > autoAimActor;
    unsigned char padc5c[0xfc];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMagnetismActor;  // d58
    NiPoint3 kMagnetismActorPos;  // d5c
    unsigned char padd68[0x98];
    unsigned char ucFlagsE00;  // e00
    unsigned char ucFlagsE01;  // e01
    unsigned char pade02[0x0e];
};

extern NiPointer<PlayerCharacter> pPlayer;

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { T* pbuffer = static_cast<T*>(QBuffer()); return pbuffer[auiIndex]; }
};

class ProcessLists
{
public:
    unsigned char pad000[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> highActorHandles;  // 40
};

class MenuTopicManager
{
public:
    unsigned char pad000[0x14];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSpeaker;  // 14
    unsigned char pad018[0x14];
    float fTimer2c;  // 2c
    unsigned char pad030[0x1c];
    bool bFlag4c;  // 4c
};

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QMagnetismRef() const;
};

class ViewCaster : public ViewCasterBase
{
};

class BSInputDeviceManager
{
public:
    bool FUN_141b2bf70();  // IsGamepadConnected
};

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

namespace PlayerMagnetismUtil
{
    // src: PC_PDB_2019 class layout (size 0x50)
    class ActorTargetFinder
    {
    public:
        ActorTargetFinder();
        bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor);
        void CalculateMagnetism(float& arfFalloffMult, const NiPoint3& arAngleDelta, Actor* apActor, float afBorderWidth);

        NiPointer<Actor> spActorTarget;   // 00
        NiPointer<Actor> spAutoAimActor;  // 08
        NiPoint3 AimingPos;               // 10
        NiPoint3 AimingDir;               // 1c
        NiPoint3 AimingDirPerpXY;         // 28
        NiPoint3 AimingDirUp;             // 34
        float fBestTargetScore;           // 40
        float fAimingPosProjUp;           // 44
        bool bIsValid;                    // 48
    };
}

namespace MovementUtils
{
    float ComputeHeadingOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo);
}

extern SettingT<INISettingCollection> fMagnetismZeroInputFalloffSec;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderWidth;
extern SettingT<INISettingCollection> fMagnetismSightsFalloffBorderWidth;
extern SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder;
extern SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYaw;
extern SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYawLimit;
extern SettingT<INISettingCollection> fMagnetismObjHeadingMult;
extern SettingT<INISettingCollection> fMagnetismObjLookingMult;
extern SettingT<INISettingCollection> fMagnetismStrafeMinDistance;
extern SettingT<INISettingCollection> fDialogueMagnetismInputRotationLimit;
extern SettingT<INISettingCollection> fDialogueMagnetismInputMovementLimit;
extern SettingT<INISettingCollection> fMagnetismMeleeMovementLimit;
extern SettingT<INISettingCollection> fMagnetismMeleeRotationPitchLimit;
extern SettingT<INISettingCollection> fMagnetismMeleeRotationYawLimit;
extern SettingT<INISettingCollection> fMagnetismSightsInputRotationTargetMoveYaw;
extern SettingT<INISettingCollection> fMagnetismSightsMovementLimit;
extern SettingT<INISettingCollection> fMagnetismSightsRotationPitchLimit;
extern SettingT<INISettingCollection> fMagnetismSightsRotationYawLimit;
extern SettingT<INISettingCollection> fMagnetismInputMovementLimit;
extern SettingT<INISettingCollection> fMagnetismInputRotationPitchLimit;
extern SettingT<INISettingCollection> fMagnetismInputRotationYawLimit;

extern BSInputDeviceManager* DAT_145a5f668;  // BSInputDeviceManager singleton
extern ViewCaster* DAT_1458e2b30;            // ViewCaster singleton
extern ProcessLists* DAT_1458cee98;          // ProcessLists singleton
extern MenuTopicManager* DAT_1458ceb30;      // MenuTopicManager singleton
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;  // BSUntypedPointerHandle<21, 5>::hNull
extern BGSEquipIndex DAT_1458e2998;          // the default equip index
extern float DAT_145ac8d70;                  // the zero-input falloff timer
extern float DAT_145b5b6d0;                  // the frame time
extern float DAT_145b5b6d4;                  // the frame time
extern const NiPoint3 DAT_1438487e0;         // the no-target position
extern const __m128 DAT_142c4a520;           // DirectX::g_XMInfinity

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

// XYZ length used by the target search. Infinite distances contribute zero.
inline float AimDistance(const __m128& v)
{
    __m128 squared = _mm_mul_ps(v, v);
    __m128 zy = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1,2,1,2));
    squared = _mm_add_ss(squared, zy);
    squared = _mm_add_ss(squared, _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1,1,1,1)));
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
    return _mm_cvtss_f32(_mm_and_ps(length, _mm_cmpneq_ps(length, DAT_142c4a520)));
}

// Q14: our helper, a value limited to a range (the upper bound tested first)
inline float Clamp(float fValue, float fMin, float fMax)
{
    if (fValue > fMax)
        return fMax;
    if (fValue < fMin)
        return fMin;
    return fValue;
}

// Q14: our helper, a value limited to a range, adjusted in place
inline float ClampValue(float fValue, float fMin, float fMax)
{
    if (fValue > fMax)
        fValue = fMax;
    else if (fValue < fMin)
        fValue = fMin;
    return fValue;
}

inline float NiASin(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return asinf(fValue);
        return 1.5707964f;
    }
    return -1.5707964f;
}


class NiNode : public NiRefObject
{
public:
    unsigned char pad010[0x60];
    NiTransform world;
};

class TESCamera
{
public:
    bool GetCameraRoot(NiPointer<NiNode>& root);
};
extern TESCamera* DAT_1458ceb28;

template<> class BSPointerHandleManagerInterface<Actor, HandleManager>
{
public:
    static bool GetSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >&, NiPointer<Actor>&);
};

inline void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& out) const
{
    NiPointer<Actor> actor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(autoAimActor, actor);
    if (actor && actor->Get3D())
        out = actor;
    else
        out = 0;
}

inline PlayerMagnetismUtil::ActorTargetFinder::ActorTargetFinder()
    : fBestTargetScore(FLT_MAX)
{
    NiPointer<NiNode> root;
    DAT_1458ceb28->GetCameraRoot(root);
    if (root)
    {
        AimingPos = root->world.m_Translate;
        const NiPoint4& forward = root->world.m_Rotate.m_pEntry[1];
        AimingDir = NiPoint3(forward.v.x, forward.v.y, forward.v.z);
        AimingDirPerpXY = NiPoint3(-AimingDir.y, AimingDir.x, 0.0f);
        AimingDirPerpXY.Unitize();
        const NiPoint4& up = root->world.m_Rotate.m_pEntry[2];
        AimingDirUp = NiPoint3(up.v.x, up.v.y, up.v.z);
        fAimingPosProjUp = AimingPos.Dot(AimingDirUp);
        pPlayer->GetAutoAimActor(spAutoAimActor);
    }
    else
    {
        AimingPos = AimingDir = AimingDirPerpXY = AimingDirUp = NiPoint3::ZERO;
        fAimingPosProjUp = 0.0f;
    }
    bIsValid = AimingDir != NiPoint3::ZERO;
}

extern float DAT_143796ec8;
extern float DAT_143796ef8;
extern float DAT_143796e38;
extern float DAT_143796f10;
extern float DAT_143796ee0;
extern float DAT_143796f28;

// PlayerMagnetismUtil::ActorTargetFinder::CalculateMagnetism, 0x140f014f0
inline void PlayerMagnetismUtil::ActorTargetFinder::CalculateMagnetism(
    float& arfFalloffMult, const NiPoint3& arAngleDelta, Actor* apActor, float afBorderWidth)
{
    arfFalloffMult = 1.0f;
    if (!apActor || !bIsValid)
        return;

    AlignedPoint delta(_mm_sub_ps(apActor->data.Location, AlignedPoint(AimingPos)));
    float distance = Clamp(sqrtf(delta.Dot(delta)), DAT_143796ec8, DAT_143796ef8);
    float t = (distance - DAT_143796ec8) / (DAT_143796ef8 - DAT_143796ec8);
    float scale = t * (DAT_143796f10 - DAT_143796ee0) + DAT_143796ee0;
    float width = apActor->FUN_140d86590();
    float border = ((width < DAT_143796e38 ? DAT_143796e38 : width) * 0.5f + afBorderWidth) * scale;

    if (border > 0.0f)
    {
        NiMatrix3 rotation;
        rotation.FromEulerAnglesZXY(arAngleDelta.z, arAngleDelta.x, 0.0f);
        float side = delta.Dot(rotation * AimingDirPerpXY);
        arfFalloffMult = 1.0f - powf(fabsf(Clamp(side, -border, border)) / border, DAT_143796f28);
    }
}


class AIProcess
{
public:
    NiNode* FUN_140e78520();
};

class ActorKnowledge
{
public:
    struct Detection
    {
        unsigned char pad00[0x50];
        unsigned int flags;
    };
    unsigned char pad00[0x28];
    Detection* detection;
};

class CFilter
{
public:
    CFilter() : value(0) {}
    unsigned int value;
};

struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle() : value(-1) {}
    __int64 value;
};
struct bhkCollisionQueryResult
{
    bhkCollisionQueryResult() : data(0), size(0), flags(7) {}
    bool HasHit() const;
    void* data;
    int size, flags;
};

// Ray input and request use the constructor names in the shared symbol map.
struct Object_141dbedf0
{
    void* filter;
    unsigned short material;
    unsigned int filterInfo;
    void* userData;
    unsigned char flags;
    hkcdRay ray;
    unsigned int type;
};
class Object2_141dbedf0
{
public:
    Object2_141dbedf0(const Object_141dbedf0&, unsigned char);
    ~Object2_141dbedf0() { if (object) object->removeReference(); }
    unsigned char pad00[0x30];
    unsigned __int64 mask;
    hkReferencedObject* object;
    unsigned int type, flags;
};
class bhkCollisionQueryRequest : public Object2_141dbedf0
{
public:
    bhkCollisionQueryRequest(const Object_141dbedf0& ray) : Object2_141dbedf0(ray, 1) {}
};
namespace bhkCollisionQuery
{
    enum ResultsState { READY = 1, EXPIRED = 3 };
    ResultsState GetResults(const bhkCollisionQueryResultHandle&, bhkCollisionQueryResult&, bhkCollisionQueryRequest*);
    bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest&);
}

extern float DAT_143796e50;
extern float DAT_143796e80;
extern float DAT_143796eb0;
extern float DAT_143796d58;
extern float DAT_145ac8d90;
extern const __m128 DAT_145ac8dc0;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > DAT_145ac8da0;
extern bhkCollisionQueryResultHandle DAT_143797100;
// Check each high-process actor against the horizontal and vertical aim borders.
inline bool PlayerMagnetismUtil::ActorTargetFinder::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor)
{
    NiPointer<Actor> actor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, actor);
    if (!bIsValid || !actor || actor->IsDead(false) || !actor->Get3D())
        return true;

    AlignedPoint delta(_mm_sub_ps(actor->data.Location, AlignedPoint(AimingPos)));
    delta.z += actor->GetHeight() * 0.5f;
    float along = _mm_cvtss_f32(Dot3(AlignedPoint(AimingDir), delta));
    if (along <= 0.0f || delta.Dot(delta) > DAT_143796e50 * DAT_143796e50)
        return true;
    float side = _mm_cvtss_f32(Dot3(AlignedPoint(AimingDirPerpXY), delta));
    float width = actor->FUN_140d86590();
    float radius = (width < DAT_143796e38 ? DAT_143796e38 : width) * 0.5f;
    float distance = AimDistance(delta);
    float t = (Clamp(distance, DAT_143796ec8, DAT_143796ef8) - DAT_143796ec8) / (DAT_143796ef8 - DAT_143796ec8);
    float scale = t * (DAT_143796f10 - DAT_143796ee0) + DAT_143796ee0;
    float limit = (DAT_143796e80 + radius) * scale;
    if (side < -limit || side > limit)
        return true;

    NiPoint3 p = actor->data.Location;
    float margin = scale * DAT_143796eb0;
    p.z -= margin;
    float bottom = p.Dot(AimingDirUp);
    p.z += 2.0f * margin + actor->GetHeight();
    if (fAimingPosProjUp < bottom || fAimingPosProjUp > p.Dot(AimingDirUp))
        return true;

    // Only the auto-aim actor is eligible for a deferred line-of-sight test.
    ActorKnowledge* knowledge = pPlayer->GetActorKnowledge(actor);
    if (!knowledge || !knowledge->detection || !(knowledge->detection->flags & 8))
    {
        bool visible = false;
        if (actor != spAutoAimActor)
            return true;
        if (!(ahActor == DAT_145ac8da0))
        {
            DAT_145ac8da0 = ahActor;
            DAT_143797100.value = -1;
        }
        else if (DAT_143797100.value != -1)
        {
            bhkCollisionQueryResult result;
            bhkCollisionQuery::ResultsState state = bhkCollisionQuery::GetResults(DAT_143797100, result, 0);
            if (state == bhkCollisionQuery::READY)
            {
                visible = !result.HasHit();
                DAT_143797100.value = -1;
            }
            else if (state == bhkCollisionQuery::EXPIRED)
                DAT_143797100.value = -1;
        }
        if (DAT_143797100.value != -1)
            return true;
        {
            NiPointer<NiNode> node = actor->process ? actor->process->FUN_140e78520() : 0;
            AlignedPoint end(node ? node->world.m_Translate : actor->GetPoint(3));
            Object_141dbedf0 ray = {};
            ray.material = 0xffff;
            ray.ray.m_origin.set(AimingPos.x * DAT_145ac8d90, AimingPos.y * DAT_145ac8d90, AimingPos.z * DAT_145ac8d90, 0.0f);
            hkVector4f hit;
            hit.m_quad = _mm_and_ps(_mm_mul_ps(end, DAT_145ac8dc0), DAT_142c49380);
            ray.ray.m_direction.setSub(hit, ray.ray.m_origin);
            ray.ray.m_direction.setW(hkSimdReal::getConstant<HK_QUADREAL_1>());
            __m128 dir = ray.ray.m_direction.m_quad;
            ray.ray.m_direction.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(dir, _mm_setzero_ps()), dir);
            ray.ray.m_invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(ray.ray.m_direction);
            ray.ray.m_invDirection.setInt24W(_mm_movemask_ps(_mm_cmpge_ps(ray.ray.m_direction.m_quad, _mm_setzero_ps())) & 7);
            ray.filterInfo = actor->GetCollisionFilter().value & 0xffff0000;
            bhkCollisionQueryRequest request(ray);
            request.mask = 0x28026617;
            request.flags |= 128;
            DAT_143797100 = bhkCollisionQuery::RequestQuery(request);
        }
        if (!visible)
            return true;
    }

    float score = 0.0f;
    if (distance > 0.0f)
    {
        float c = along / distance;
        score = (c <= -1.0f ? 3.14159265f : c >= 1.0f ? 0.0f : acosf(c)) * DAT_143796d58;
    }
    if (score < fBestTargetScore)
    {
        fBestTargetScore = score;
        spActorTarget = actor;
    }
    return true;
}

// Keep both the magnitude and the direction for the strafe correction.
struct NormalizedDirection
{
    __m128 length;
    __m128 unit;
    explicit NormalizedDirection(const __m128& v)
    {
        length = _mm_sqrt_ps(Dot3(v, v));
        const __m128 inf = _mm_load_ps(DAT_142c4a520.m128_f32);
        __m128 valid = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 normalized = _mm_and_ps(_mm_div_ps(v, length), valid);
        __m128 mask = _mm_cmpneq_ps(inf, length);
        unit = _mm_and_ps(normalized, mask);
        length = _mm_and_ps(length, mask);
    }
    float GetLength() const { return _mm_cvtss_f32(length); }
};

// src: PC_PDB_2019 0x140efb120
NiPoint3 PlayerCharacter::UpdateMagnetism(const NiPoint3&, const NiPoint3& arAngleDeltaRad)
{
    NiPoint3 result(NiPoint3::ZERO);
    uint32_t i = 0;
    if (DAT_145a5f668->FUN_141b2bf70())
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hmagnetismRef = DAT_1458e2b30->QMagnetismRef();
        NiPointer<TESObjectREFR> spmagnetismRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hmagnetismRef, spmagnetismRef);
        Actor* ptarget = 0;
        if (spmagnetismRef && spmagnetismRef->cFormType == 0x41)
            ptarget = static_cast<Actor*>(static_cast<TESObjectREFR*>(spmagnetismRef));
        PlayerMagnetismUtil::ActorTargetFinder targetFinder;
        if (!ptarget && !spmagnetismRef && targetFinder.bIsValid)
        {
            ProcessLists* pprocessLists = DAT_1458cee98;
            bool bcontinue = true;
            for (i = 0; i < pprocessLists->highActorHandles.size && bcontinue; ++i)
                bcontinue = targetFinder(pprocessLists->highActorHandles[i]);
            ptarget = targetFinder.spActorTarget;
            if (ptarget)
            {
                spmagnetismRef = targetFinder.spActorTarget;
                hmagnetismRef = targetFinder.spActorTarget->GetHandle();
            }
        }

        if (arAngleDeltaRad == NiPoint3::ZERO)
        {
            float fremaining = DAT_145ac8d70 - DAT_145b5b6d4;
            DAT_145ac8d70 = fremaining >= 0.0f ? fremaining : 0.0f;
        }
        else
        {
            DAT_145ac8d70 = fMagnetismZeroInputFalloffSec.Float();
        }

        if (ptarget)
        {
            MenuTopicManager* ptopicManager = DAT_1458ceb30;
            bool bdialogueTarget = ptopicManager->bFlag4c && ptopicManager->fTimer2c <= 0.0f &&
                ptarget->GetActorHandle() == BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(ptopicManager->hSpeaker) &&
                (pPlayer->ucFlagsE00 & 0x20);
            bool bsights = IsInSights() && !(ucFlagsE01 & 4);
            if (bdialogueTarget || (!ptarget->IsDead(false) && ptarget->GetHostileToActor(pPlayer) && GetWeaponState() >= 3))
            {
                float ffalloffMult = 0.0f;
                float fborderWidth = bdialogueTarget ? fDialogueMagnetismFalloffBorder.Float() :
                    (bsights ? fMagnetismSightsFalloffBorderWidth.Float() : fMagnetismFalloffBorderWidth.Float());
                targetFinder.CalculateMagnetism(ffalloffMult, arAngleDeltaRad, ptarget, fborderWidth);
                float fzeroInputMult = DAT_145ac8d70 / fMagnetismZeroInputFalloffSec.Float();
                ffalloffMult *= (fzeroInputMult > 0.0f ? (fzeroInputMult < 1.0f ? fzeroInputMult : 1.0f) : 0.0f);

                float ftargetMoveYaw = fMagnetismInputRotationTargetMoveYaw.Float();
                float fpitchLimit;
                float fyawLimit;
                float fmovementLimit;
                if (bdialogueTarget)
                {
                    fpitchLimit = fDialogueMagnetismInputRotationLimit.Float();
                    fmovementLimit = fDialogueMagnetismInputMovementLimit.Float();
                    fyawLimit = fDialogueMagnetismInputRotationLimit.Float();
                }
                else
                {
                    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(DAT_1458e2998);
                    if (weapon.pObject && weapon.pObject->IsMelee())
                    {
                        fmovementLimit = fMagnetismMeleeMovementLimit.Float();
                        fpitchLimit = fMagnetismMeleeRotationPitchLimit.Float();
                        fyawLimit = fMagnetismMeleeRotationYawLimit.Float();
                    }
                    else if (bsights)
                    {
                        ftargetMoveYaw = fMagnetismSightsInputRotationTargetMoveYaw.Float();
                        fmovementLimit = fMagnetismSightsMovementLimit.Float();
                        fpitchLimit = fMagnetismSightsRotationPitchLimit.Float();
                        fyawLimit = fMagnetismSightsRotationYawLimit.Float();
                    }
                    else
                    {
                        fmovementLimit = fMagnetismInputMovementLimit.Float();
                        fpitchLimit = fMagnetismInputRotationPitchLimit.Float();
                        fyawLimit = fMagnetismInputRotationYawLimit.Float();
                    }
                }

                AlignedPoint targetDir;
                _mm_store_ps(&targetDir.x, _mm_sub_ps(ptarget->data.Location, data.Location));
                targetDir.z = 0.0f;
                NormalizedDirection normalized(targetDir);
                AlignedPoint unitZ(NiPoint3::UNIT_Z);
                float fdistance = normalized.GetLength();
                targetDir = normalized.unit;
                AlignedPoint targetDirPerp;
                _mm_store_ps(&targetDirPerp.x, Cross3(_mm_load_ps(&targetDir.x), _mm_load_ps(&unitZ.x)));
                AlignedPoint playerMoveDelta;
                GetLinearVelocity(playerMoveDelta);
                playerMoveDelta.z = 0.0f;
                _mm_store_ps(&playerMoveDelta.x, _mm_mul_ps(_mm_load_ps(&playerMoveDelta.x), _mm_set_ps1(DAT_145b5b6d0)));
                __m128 vstrafe = Dot3(_mm_load_ps(&playerMoveDelta.x), _mm_load_ps(&targetDirPerp.x));
                float fangle = 0.0f;
                if (fdistance > 0.0f)
                {
                    float fminDistance = fMagnetismStrafeMinDistance.Float();
                    fangle = -NiASin(_mm_cvtss_f32(vstrafe) / (fminDistance > fdistance ? fminDistance : fdistance));
                }
                float fmaxMove = fabsf(fangle) * fmovementLimit;
                float fmove = fangle * ffalloffMult;
                result.z += Clamp(fmove, -fmaxMove, fmaxMove);

                if (hMagnetismActor == ptarget->GetActorHandle() && kMagnetismActorPos != DAT_1438487e0)
                {
                    NiPoint3 currentTargetDir;
                    NiPoint3 prevTargetDir = kMagnetismActorPos - targetFinder.AimingPos;
                    AlignedPoint kcurrentDelta;
                    __declspec(align(16)) NiPoint3A aimingPos;
                    aimingPos = targetFinder.AimingPos;
                    _mm_store_ps(&kcurrentDelta.x, _mm_sub_ps(ptarget->data.Location, _mm_load_ps(&aimingPos.x)));
                    currentTargetDir = kcurrentDelta;
                    float fheading = MovementUtils::ComputeHeadingOffsetBetweenVectors(prevTargetDir, currentTargetDir) * ftargetMoveYaw;
                    float flimit = fMagnetismInputRotationTargetMoveYawLimit.Float();
                    fheading = ClampValue(fheading, -flimit, flimit);
                    result.z += fheading * ffalloffMult;
                }
                result.z -= fyawLimit * ffalloffMult * arAngleDeltaRad.z;
                result.x -= fpitchLimit * ffalloffMult * arAngleDeltaRad.x;
            }
            hMagnetismActor = ptarget->GetActorHandle();
            kMagnetismActorPos = ptarget->data.Location;
        }
        else
        {
            if (spmagnetismRef && !(hmagnetismRef == hGrabbedObject))
            {
                result.z = -(fMagnetismObjHeadingMult.Float() * arAngleDeltaRad.z);
                result.x = -(fMagnetismObjLookingMult.Float() * arAngleDeltaRad.x);
            }
            hMagnetismActor = DAT_1438cce04;
            kMagnetismActorPos = DAT_1438487e0;
        }
    }
    return result;
}
}   // namespace f4m_140efb120
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
