// src/f4staging/f4blk_140340000_a_f4_mbsfixedstring-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x14034a9d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14034a9d0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS


// src: PC_PDB_2019 TESObjectWEAP::EjectShellCasing 0x14034a9d0 (TESObjectWEAP.obj)

class TESObjectCELL;
class TESAmmo;
class TESObjectREFR;
class Actor;
class PlayerCharacter;
class AIProcess;
class NiNode;
class NiAVObject;
class TESBoundObject;

class TBO_InstanceData
{
};

// src: PC_PDB_2019 class NiPoint3A (16-byte aligned, size 0x10; kit header lacks align(16), copy ctor and SqrLength)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    NiPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    float SqrLength() const
    {
        __m128 v = _mm_mul_ps(*this, *this);
        __m128 t1 = _mm_shuffle_ps(v, v, 0x99);
        __m128 t2 = _mm_shuffle_ps(t1, t1, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(v, t1), t2));
    }

    unsigned char pad_000c[0x4];
};

// src: PC_PDB_2019 class NiMatrix3 (size 0x30)
class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];   // 0x00
};

// src: PC_PDB_2019 class NiTransform (size 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 0x00
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;         // 0x3c
};

// src: PC_PDB_2019 struct OBJ_REFR (size 0x30)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                    // 0x00
    NiPoint3A Location;                 // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};

// src: PC_PDB_2019 class BGSEquipIndex (size 0x4)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 template class NiPointer<T> (size 0x8)
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer(T* apObject = nullptr) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

// src: PC_PDB_2019 class TESModel (BaseFormComponent@0, cModel@0x8, GetModel at slot 7 +0x38)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    unsigned int GetModelLength() const { return cModel.QLength(); }

    BSFixedString cModel;           // 0x08
    unsigned char pad_0010[0x20];   // 0x10
};

// src: PC_PDB_2019 class TESAmmo (ShellCasing@0x180, size 0x1b0)
class TESAmmo
{
public:
    TESModel& QShellCasing() { return ShellCasing; }

    unsigned char pad_0000[0x180];  // 0x000
    TESModel ShellCasing;           // 0x180
};

// src: PC_PDB_2019 class NiAVObject (m_kWorld@0x70)
class NiAVObject
{
public:
    unsigned char pad_0000[0x70];   // 0x00
    NiTransform m_kWorld;           // 0x70
};

// src: PC_PDB_2019 class NiNode
class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 class TESObjectREFR (TESForm@0, pParentCell@0xb8, data@0xc0, size 0x110)
// Private stand-in needed for vtable slots 142 (+0x470), 163 (+0x518), 172 (+0x560) and private static pPlayerRefr.
class TESObjectREFR : public TESForm
{
public:
    virtual void pad_vfunc_074();
    virtual void pad_vfunc_075();
    virtual void pad_vfunc_076();
    virtual void pad_vfunc_077();
    virtual void pad_vfunc_078();
    virtual void pad_vfunc_079();
    virtual void pad_vfunc_080();
    virtual void pad_vfunc_081();
    virtual void pad_vfunc_082();
    virtual void pad_vfunc_083();
    virtual void pad_vfunc_084();
    virtual void pad_vfunc_085();
    virtual void pad_vfunc_086();
    virtual void pad_vfunc_087();
    virtual void pad_vfunc_088();
    virtual void pad_vfunc_089();
    virtual void pad_vfunc_090();
    virtual void pad_vfunc_091();
    virtual void pad_vfunc_092();
    virtual void pad_vfunc_093();
    virtual void pad_vfunc_094();
    virtual void pad_vfunc_095();
    virtual void pad_vfunc_096();
    virtual void pad_vfunc_097();
    virtual void pad_vfunc_098();
    virtual void pad_vfunc_099();
    virtual void pad_vfunc_100();
    virtual void pad_vfunc_101();
    virtual void pad_vfunc_102();
    virtual void pad_vfunc_103();
    virtual void pad_vfunc_104();
    virtual void pad_vfunc_105();
    virtual void pad_vfunc_106();
    virtual void pad_vfunc_107();
    virtual void pad_vfunc_108();
    virtual void pad_vfunc_109();
    virtual void pad_vfunc_110();
    virtual void pad_vfunc_111();
    virtual void pad_vfunc_112();
    virtual void pad_vfunc_113();
    virtual void pad_vfunc_114();
    virtual void pad_vfunc_115();
    virtual void pad_vfunc_116();
    virtual void pad_vfunc_117();
    virtual void pad_vfunc_118();
    virtual void pad_vfunc_119();
    virtual void pad_vfunc_120();
    virtual void pad_vfunc_121();
    virtual void pad_vfunc_122();
    virtual void pad_vfunc_123();
    virtual void pad_vfunc_124();
    virtual void pad_vfunc_125();
    virtual void pad_vfunc_126();
    virtual void pad_vfunc_127();
    virtual void pad_vfunc_128();
    virtual void pad_vfunc_129();
    virtual void pad_vfunc_130();
    virtual void pad_vfunc_131();
    virtual void pad_vfunc_132();
    virtual void pad_vfunc_133();
    virtual void pad_vfunc_134();
    virtual void pad_vfunc_135();
    virtual void pad_vfunc_136();
    virtual void pad_vfunc_137();
    virtual void pad_vfunc_138();
    virtual void pad_vfunc_139();
    virtual void pad_vfunc_140();
    virtual void pad_vfunc_141();
    virtual bool Is3rdPersonVisible() const;   // slot 142 (+0x470)
    virtual void pad_vfunc_143();
    virtual void pad_vfunc_144();
    virtual void pad_vfunc_145();
    virtual void pad_vfunc_146();
    virtual void pad_vfunc_147();
    virtual void pad_vfunc_148();
    virtual void pad_vfunc_149();
    virtual void pad_vfunc_150();
    virtual void pad_vfunc_151();
    virtual void pad_vfunc_152();
    virtual void pad_vfunc_153();
    virtual void pad_vfunc_154();
    virtual void pad_vfunc_155();
    virtual void pad_vfunc_156();
    virtual void pad_vfunc_157();
    virtual void pad_vfunc_158();
    virtual void pad_vfunc_159();
    virtual void pad_vfunc_160();
    virtual void pad_vfunc_161();
    virtual void pad_vfunc_162();
    virtual const BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>& GetBiped() const;   // slot 163 (+0x518)
    virtual void pad_vfunc_164();
    virtual void pad_vfunc_165();
    virtual void pad_vfunc_166();
    virtual void pad_vfunc_167();
    virtual void pad_vfunc_168();
    virtual void pad_vfunc_169();
    virtual void pad_vfunc_170();
    virtual void pad_vfunc_171();
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;   // slot 172 (+0x560)

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    const NiPoint3A& GetLocationOnReference() const { return data.Location; }
    bool QIsPlayer() const { return this == pPlayerRefr; }

    unsigned char pad_0020[0x98];   // 0x020
    TESObjectCELL* pParentCell;     // 0x0b8
    OBJ_REFR data;                  // 0x0c0
    unsigned char pad_00f0[0x20];   // 0x0f0

private:
    static TESObjectREFR* pPlayerRefr;   // 0x1459d6fd0
};

// src: PC_PDB_2019 class Actor (pCurrentProcess@0x300)
class Actor : public TESObjectREFR
{
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

    unsigned char pad_0110[0x1f0];  // 0x110
    AIProcess* pCurrentProcess;     // 0x300
};

// src: PC_PDB_2019 class PlayerCharacter
class PlayerCharacter : public Actor
{
};

// src: PC_PDB_2019 class AIProcess
class AIProcess
{
public:
    NiNode* GetWeaponBone(
        const Actor& arActor,
        const BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>& aspBiped,
        BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 class BGSObjectInstance / BGSObjectInstanceT<T>
class BGSObjectInstance
{
public:
    TESForm* pObject;                 // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(pInstanceData);
    }
};

// src: PC_PDB_2019 class TESObjectWEAP (TESForm@0, WeaponData@0x198, InstanceData::pAmmo@0x68)
class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char pad_0000[0x68];   // 0x00
        TESAmmo* pAmmo;                 // 0x68
        unsigned char pad_0070[0xc8];   // 0x70
    };

    struct Data : InstanceData
    {
    };

    TESAmmo* QAmmo(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->pAmmo : WeaponData.pAmmo;
    }

    static void EjectShellCasing(
        TESObjectREFR& arShooter,
        const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        BGSEquipIndex aEquipIndex);

    unsigned char pad_0020[0x178];  // 0x020
    Data WeaponData;                // 0x198
};

void* AllocateDefaultAlignedBytes(size_t auiSize);

// src: PC_PDB_2019 class BSTempEffectDebris (size 0x48)
class BSTempEffectDebris : public NiRefObject
{
public:
    static void* operator new(size_t auiSize)
    {
        return AllocateDefaultAlignedBytes(auiSize);
    }

    BSTempEffectDebris(
        TESObjectCELL* apCell,
        float afLifetime,
        const char* apFilename,
        TESObjectREFR* apShooter,
        const NiPoint3& arPosition,
        const NiMatrix3& arRotation,
        const NiPoint3& arLinearVelocity,
        const NiPoint3& arAngularVelocity,
        float afScale,
        bool abUseDebrisCounter,
        bool abForceDelete,
        bool ab1stPerson);

    unsigned char pad_0010[0x38];   // 0x10
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

struct ShellCasingConnectPointVisitor
{
    bool* pbFound;
    NiPoint3* pkPosition;
    NiMatrix3* pkRotation;
};

int FUN_140357c70(NiAVObject* apObject, const ShellCasingConnectPointVisitor& arVisitor);
NiAVObject* FUN_140d3c6b0();
void FUN_142b67b00();

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fGunShellCameraDistance;
extern SettingT<GameSettingCollection> fGunShellDirectionRandomize;
extern SettingT<GameSettingCollection> fGunShellEjectSpeed;
extern SettingT<GameSettingCollection> fGunShellRotateSpeed;
extern SettingT<GameSettingCollection> fGunShellLifetime;

extern uint32_t DAT_145aa4258;
extern BSFixedString DAT_1458e3f18;
extern uint32_t DAT_1458e3f20;
extern const NiPoint3 DAT_1438487e0;
extern const NiMatrix3 DAT_143848810;
extern const NiPoint3 DAT_145c08e30;

static_assert(offsetof(TESObjectREFR, pParentCell) == 0xb8, "pParentCell offset");
static_assert(offsetof(TESObjectREFR, data) == 0xc0, "data offset");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "pCurrentProcess offset");
static_assert(offsetof(TESAmmo, ShellCasing) == 0x180, "ShellCasing offset");
static_assert(offsetof(TESModel, cModel) == 0x8, "cModel offset");
static_assert(sizeof(BSTempEffectDebris) == 0x48, "BSTempEffectDebris size");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "m_kWorld offset");
static_assert(offsetof(TESObjectWEAP::InstanceData, pAmmo) == 0x68, "pAmmo offset");
static_assert(offsetof(TESObjectWEAP, WeaponData) == 0x198, "WeaponData offset");

void TESObjectWEAP::EjectShellCasing(
    TESObjectREFR& arShooter,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
    BGSEquipIndex aEquipIndex)
{
    TESObjectWEAP* pWeap = arWeapon.QObject();
    if (!pWeap)
    {
        return;
    }

    Actor* pActor = (arShooter.cFormType == 0x41) ? static_cast<Actor*>(&arShooter) : nullptr;
    TESAmmo* pAmmo = pActor ? pActor->GetCurrentAmmo(aEquipIndex) : pWeap->QAmmo(arWeapon.QInstanceData());
    if (!pAmmo || pAmmo->QShellCasing().GetModelLength() == 0 || DAT_145aa4258 != 0)
    {
        return;
    }

    if ((DAT_1458e3f20 & 1) == 0)
    {
        DAT_1458e3f20 |= 1;
        new (&DAT_1458e3f18) BSFixedString("P-Casing");
        atexit(FUN_142b67b00);
    }

    NiNode* pWeaponBone = nullptr;
    AIProcess* pProcess = pActor ? pActor->GetCurrentProcess() : nullptr;
    if (pProcess)
    {
        pWeaponBone = pProcess->GetWeaponBone(*pActor, pActor->GetBiped(), aEquipIndex);
    }

    bool bFound = false;
    NiPoint3 kCasingPos = DAT_1438487e0;
    NiMatrix3 kCasingRot = DAT_143848810;
    if (pWeaponBone)
    {
        ShellCasingConnectPointVisitor visitor = { &bFound, &kCasingPos, &kCasingRot };
        FUN_140357c70(pWeaponBone, visitor);
    }

    if (!bFound)
    {
        return;
    }

    bool bIsPlayer = pActor && pActor->QIsPlayer();
    if (bIsPlayer)
    {
        kCasingPos += DAT_145c08e30;
    }

    NiAVObject* pCamera = FUN_140d3c6b0();
    if ((arShooter.GetLocationOnReference() - NiPoint3A(pCamera->m_kWorld.m_Translate)).SqrLength() >
        fGunShellCameraDistance.Float() * fGunShellCameraDistance.Float())
    {
        return;
    }

    NiPoint3 kLinearVel(
        kCasingRot.m_pEntry[2].v.x,
        kCasingRot.m_pEntry[2].v.y,
        kCasingRot.m_pEntry[2].v.z);

    kLinearVel += NiPoint3(
        BSRandom::Float(-fGunShellDirectionRandomize.Float(), fGunShellDirectionRandomize.Float()),
        BSRandom::Float(-fGunShellDirectionRandomize.Float(), fGunShellDirectionRandomize.Float()),
        BSRandom::Float(-fGunShellDirectionRandomize.Float(), fGunShellDirectionRandomize.Float()));
    kLinearVel *= fGunShellEjectSpeed.Float();

    NiPoint3 kShooterVel;
    arShooter.GetLinearVelocity(kShooterVel);
    kLinearVel += kShooterVel;

    NiPoint3 kAngularVel(fGunShellRotateSpeed.Float(), 0.0f, 0.0f);
    kAngularVel = kCasingRot * kAngularVel;

    NiPointer<BSTempEffectDebris> spDebris(new BSTempEffectDebris(
        arShooter.GetParentCell(),
        fGunShellLifetime.Float(),
        pAmmo->QShellCasing().GetModel(),
        &arShooter,
        kCasingPos,
        kCasingRot,
        kLinearVel,
        kAngularVel,
        1.0f,
        false,
        true,
        bIsPlayer && !pPlayer->Is3rdPersonVisible()));
}
}   // namespace f4m_14034a9d0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
