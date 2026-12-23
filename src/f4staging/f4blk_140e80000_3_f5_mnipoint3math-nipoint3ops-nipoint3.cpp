// src/f4staging/f4blk_140e80000_3_f5_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>

// @f4 0x140e83a60
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e83a60 {
// src: PC_PDB_2019 0x140e83a60 AIProcess::DoKnockExplosion
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class Actor;
class BGSAction;
class HitData;
class NiAVObject;
class NiCamera;
class TESForm;
class bhkCharacterController;
class bhkRagdollPenetrationUtil;
class bhkWorld;
class hknpBSWorld;

enum COL_LAYER
{
    L_BIPED = 8
};

enum STAGGER_MAGNITUDE
{
    STAGGER_NONE = 0
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0
};

enum KNOCK_STATE_ENUM
{
    KNOCK_STATE_NORMAL = 0,
    KNOCK_STATE_EXPLODE = 1,
    KNOCK_STATE_EXPLODE_LEAD_IN = 2
};

enum DEFAULT_OBJECT
{
    DO_ACTION_STAGGER_START = 0x3f
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct hknpMotionPropertiesId
{
    enum Preset
    {
        PRESET_STATIC = 0,
        PRESET_DYNAMIC = 1
    };
};

__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
};

struct ClearMuzzleFlashesFunctor
{
};

struct ReleaseMuzzleFlashFunctor
{
    const ClearMuzzleFlashesFunctor& arFunctor;

    ReleaseMuzzleFlashFunctor(const ClearMuzzleFlashesFunctor& arF) : arFunctor(arF) {}
};

namespace RagdollSystemUtils
{
    struct HasRagdollFunctor
    {
        bool bSuccess;

        HasRagdollFunctor() : bSuccess(false) {}
    };

    struct SetPhysicsWorldFunctor
    {
        bhkWorld* pWorld;
        bool bSuccess;

        SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bSuccess(false) {}
    };

    struct RemoveAttachmentsFromWorldFunctor
    {
        bool bSuccess;

        RemoveAttachmentsFromWorldFunctor() : bSuccess(false) {}
    };

    struct AddRagdollToWorldFunctor
    {
        bool bSuccess;

        AddRagdollToWorldFunctor() : bSuccess(false) {}
    };
}

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    template <class TFunctor>
    void ForEachAnimationGraph(TFunctor& arFunctor);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            {
                delete apObject;
            }
        }
    }
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;

    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { TRefCount<T>::Release(pObject); }

    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arOut) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arOut) const
    {
        return GetAnimationGraphManagerImpl(arOut);
    }

    template <class TFunctor>
    void ForEachAnimationGraph(TFunctor& arFunctor) const
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spManager;
        if (GetAnimationGraphManager(spManager))
        {
            spManager->ForEachAnimationGraph(arFunctor);
        }
    }
};

class IKeywordFormBaseStub
{
public:
    virtual ~IKeywordFormBaseStub();
};

class MagicTargetStub
{
public:
    virtual ~MagicTargetStub();
    uint8_t pad_08[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04();
    virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08();
    virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12();
    virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16();
    virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20();
    virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23(); virtual void vfunc_24();
    virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27(); virtual void vfunc_28();
    virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31(); virtual void vfunc_32();
    virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;

    void SetKnockState(KNOCK_STATE_ENUM aeState) { nKnockState = aeState; }
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiFlags2;
};

class CFilter
{
public:
    unsigned int uiFilter;

    CFilter(unsigned int auiFilter = 0) : uiFilter(auiFilter) {}
    unsigned int GetGroup() const { return uiFilter >> 16; }
};

class bhkCharacterController
{
public:
    void GetPosition(NiPoint3& arOut) const;
    void SetVelocityModifier(const NiPoint3A& arVelocity, float afTime);
};

class bhkRagdollPenetrationUtil
{
public:
    bool Initialize(NiAVObject* apRoot, int aiCollisionGroup);
};

class bhkWorld
{
public:
    uint8_t pad_00[0x60];
    const hknpBSWorld* spWorldNP;

    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abUpdateChildren);
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class TESRace
{
public:
    uint8_t pad_000[0x1a0];
    uint32_t iFlags;

    bool GetNoKnockdowns() const { return ((iFlags >> 22) & 1) != 0; }
};

class TESObjectREFRBase
{
public:
    virtual void vfunc_000(); virtual void vfunc_001(); virtual void vfunc_002(); virtual void vfunc_003();
    virtual void vfunc_004(); virtual void vfunc_005(); virtual void vfunc_006(); virtual void vfunc_007();
    virtual void vfunc_008(); virtual void vfunc_009(); virtual void vfunc_010(); virtual void vfunc_011();
    virtual void vfunc_012(); virtual void vfunc_013(); virtual void vfunc_014(); virtual void vfunc_015();
    virtual void vfunc_016(); virtual void vfunc_017(); virtual void vfunc_018(); virtual void vfunc_019();
    virtual void vfunc_020(); virtual void vfunc_021(); virtual void vfunc_022(); virtual void vfunc_023();
    virtual void vfunc_024(); virtual void vfunc_025(); virtual void vfunc_026(); virtual void vfunc_027();
    virtual void vfunc_028(); virtual void vfunc_029(); virtual void vfunc_030(); virtual void vfunc_031();
    virtual void vfunc_032(); virtual void vfunc_033(); virtual void vfunc_034(); virtual void vfunc_035();
    virtual void vfunc_036(); virtual void vfunc_037(); virtual void vfunc_038(); virtual void vfunc_039();
    virtual void vfunc_040(); virtual void vfunc_041(); virtual void vfunc_042(); virtual void vfunc_043();
    virtual void vfunc_044(); virtual void vfunc_045(); virtual void vfunc_046(); virtual void vfunc_047();
    virtual void vfunc_048(); virtual void vfunc_049(); virtual void vfunc_050(); virtual void vfunc_051();
    virtual void vfunc_052(); virtual void vfunc_053(); virtual void vfunc_054(); virtual void vfunc_055();
    virtual void vfunc_056(); virtual void vfunc_057(); virtual void vfunc_058(); virtual void vfunc_059();
    virtual void vfunc_060(); virtual void vfunc_061(); virtual void vfunc_062(); virtual void vfunc_063();
    virtual void vfunc_064(); virtual void vfunc_065(); virtual void vfunc_066(); virtual void vfunc_067();
    virtual void vfunc_068(); virtual void vfunc_069(); virtual void vfunc_070(); virtual void vfunc_071();
    virtual void vfunc_072(); virtual void vfunc_073(); virtual void vfunc_074(); virtual void vfunc_075();
    virtual void vfunc_076(); virtual void vfunc_077(); virtual void vfunc_078(); virtual void vfunc_079();
    virtual void vfunc_080(); virtual void vfunc_081(); virtual void vfunc_082(); virtual void vfunc_083();
    virtual void vfunc_084(); virtual void vfunc_085(); virtual void vfunc_086(); virtual void vfunc_087();
    virtual void vfunc_088(); virtual void vfunc_089(); virtual void vfunc_090(); virtual void vfunc_091();
    virtual void vfunc_092(); virtual void vfunc_093(); virtual void vfunc_094(); virtual void vfunc_095();
    virtual void vfunc_096(); virtual void vfunc_097(); virtual void vfunc_098(); virtual void vfunc_099();
    virtual void vfunc_100(); virtual void vfunc_101(); virtual void vfunc_102(); virtual void vfunc_103();
    virtual void vfunc_104(); virtual void vfunc_105(); virtual void vfunc_106(); virtual void vfunc_107();
    virtual void vfunc_108(); virtual void vfunc_109(); virtual void vfunc_110(); virtual void vfunc_111();
    virtual void vfunc_112(); virtual void vfunc_113(); virtual void vfunc_114(); virtual void vfunc_115();
    virtual void vfunc_116(); virtual void vfunc_117(); virtual void vfunc_118(); virtual void vfunc_119();
    virtual void vfunc_120(); virtual void vfunc_121(); virtual void vfunc_122(); virtual void vfunc_123();
    virtual void vfunc_124(); virtual void vfunc_125(); virtual void vfunc_126(); virtual void vfunc_127();
    virtual void vfunc_128(); virtual void vfunc_129(); virtual void vfunc_130(); virtual void vfunc_131();
    virtual void vfunc_132(); virtual void vfunc_133(); virtual void vfunc_134(); virtual void vfunc_135();
    virtual void vfunc_136(); virtual void vfunc_137(); virtual void vfunc_138(); virtual void vfunc_139();
    virtual void vfunc_140(); virtual void vfunc_141(); virtual void vfunc_142(); virtual void vfunc_143();
    virtual void vfunc_144(); virtual void vfunc_145(); virtual void vfunc_146(); virtual void vfunc_147();
    virtual void vfunc_148(); virtual void vfunc_149(); virtual void vfunc_150(); virtual void vfunc_151();
    virtual void vfunc_152(); virtual void vfunc_153(); virtual void vfunc_154(); virtual void vfunc_155();
    virtual void vfunc_156(); virtual void vfunc_157(); virtual void vfunc_158(); virtual void vfunc_159();
    virtual void vfunc_160(); virtual void vfunc_161(); virtual void vfunc_162(); virtual void vfunc_163();
    virtual void vfunc_164(); virtual void vfunc_165(); virtual void vfunc_166(); virtual void vfunc_167();
    virtual void vfunc_168(); virtual void vfunc_169(); virtual void vfunc_170(); virtual void vfunc_171();
    virtual void vfunc_172(); virtual void vfunc_173(); virtual void vfunc_174(); virtual void vfunc_175();
    virtual void vfunc_176(); virtual void vfunc_177(); virtual void vfunc_178(); virtual void vfunc_179();
    virtual void vfunc_180(); virtual void vfunc_181(); virtual void vfunc_182(); virtual void vfunc_183();
    virtual void vfunc_184(); virtual void vfunc_185(); virtual void vfunc_186(); virtual void vfunc_187();
    virtual void vfunc_188(); virtual void vfunc_189(); virtual void vfunc_190(); virtual void vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;

    uint8_t pad_008[0x40];
};

class TESObjectREFR
    : public TESObjectREFRBase
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBaseStub
    , public ActorValueOwner
{
public:
    virtual NiAVObject* Get3D() const;

    uint8_t pad_060[0x58];
    TESObjectCELL* pParentCell;
    uint8_t pad_0c0[0x50];
};

class Actor
    : public TESObjectREFR
    , public MagicTargetStub
    , public ActorState
{
public:
    bool CanKnockDown(bool abForce);
    bhkCharacterController* GetCharController() const;
    void StopInteractingQuick(bool abImmediate, bool abForce, bool abClear);
    NiAVObject* GetRoot3D() const;
    CFilter GetCollisionFilter() const;
    bool IsImmobile() const;
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHitData);

    uint8_t pad_138[0x2e0];
    TESRace* pRace;
};

struct MiddleHighProcessData
{
    uint8_t pad_000[0x3e8];
    bhkRagdollPenetrationUtil* spPenetrationDetectUtil;
};

class AIProcess
{
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    template <class TFunctor>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aucFormType, const TFunctor& arFunctor) const;
    void ForEachMuzzleFlash(const ClearMuzzleFlashesFunctor& arFunctor) const
    {
        ForEachEquippedItem(0x2b, ReleaseMuzzleFlashFunctor(arFunctor));
    }
    void ClearMuzzleFlashes() const
    {
        ForEachMuzzleFlash(ClearMuzzleFlashesFunctor());
    }
    void ComputeLastTimeProcessed();

private:
    void DoKnockExplosion(Actor* apActor, const NiPoint3& arLocation, float afForce);
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    uint8_t pad_000[0x20];
    TESForm* pObjectArray[394];

    TESForm* QDefaultObject(DEFAULT_OBJECT aeObject) { return pObjectArray[aeObject]; }
};

class CombatFormulas
{
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apSource, ActorValueOwner* apTarget, int aiForce);
};

namespace bhkUtilFunctions
{
    void SetLayer(NiAVObject* apObject, COL_LAYER aeLayer);
}

namespace TESHavokUtilities
{
    void AddExplosionImpulse(NiAVObject* apObject, hkVector4f& arOrigin, float afForce, const HitData* const apHitData);
}

namespace
{
    void DoKnockAction(Actor& arActor);
}

class NiUpdateData
{
public:
    NiUpdateData()
        : fTime(0.0f)
        , pCamera(0)
        , Flags(0)
        , RenderObjects(0)
        , FadeNodeDepth(0)
    {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

void ProcessForwardableRequest(void* apObject, void* apData);

extern SettingT<GameSettingCollection> fMagicExplosionPowerMax;
extern SettingT<GameSettingCollection> fMagicExplosionIncorporealMult;
extern SettingT<GameSettingCollection> fMagicExplosionIncorporealTime;
extern __declspec(thread) unsigned char DAT_146a8d539;
extern BSFixedString DAT_1458d5248;
extern float DAT_145ac7990;

void FUN_141d6d890(const hknpBSWorld* apWorld);
void FUN_141d6d8b0(const hknpBSWorld* apWorld);
void FUN_141d6d8d0(const hknpBSWorld* apWorld);
void FUN_141d6d8f0(const hknpBSWorld* apWorld);
bool FUN_14081d3f0(IAnimationGraphManagerHolder* apHolder, const BSFixedString& arVarName, int aiValue);

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        Read = 0,
        Write = 1,
        Empty = 2
    };

    const hknpBSWorld* pWorld;
    MarkType eMark;

    bhkAutoWorldMark(const bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
            {
                if (eMark == Read)
                {
                    FUN_141d6d8d0(pWorld);
                }
                else
                {
                    FUN_141d6d890(pWorld);
                }
            }
        }
        else
        {
            eMark = Empty;
            pWorld = 0;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == Read)
            {
                FUN_141d6d8f0(pWorld);
            }
            else
            {
                FUN_141d6d8b0(pWorld);
            }
        }
    }
};

void AIProcess::DoKnockExplosion(Actor* apActor, const NiPoint3& arLocation, float afForce)
{
    if (!pMiddleHigh)
    {
        return;
    }

    if (apActor->CanKnockDown(false))
    {
        ClearMuzzleFlashes();

        RagdollSystemUtils::HasRagdollFunctor hasRagdoll;
        apActor->ForEachAnimationGraph(hasRagdoll);
        if (!hasRagdoll.bSuccess)
        {
            bhkCharacterController* pCharController = apActor->GetCharController();
            if (pCharController)
            {
                NiPoint3 pos;
                pCharController->GetPosition(pos);
                NiPoint3 dir = pos - arLocation;
                dir.z = 0.0f;
                dir.Unitize();
                float fScale = afForce / fMagicExplosionPowerMax.Float();
                dir *= fMagicExplosionIncorporealMult.Float() * fScale;
                NiPoint3A vel(dir);
                pCharController->SetVelocityModifier(vel, fMagicExplosionIncorporealTime.Float() * fScale);
            }
            return;
        }

        apActor->SetKnockState(KNOCK_STATE_EXPLODE_LEAD_IN);
        if (apActor->GetSitSleepState() != SIT_SLEEP_NORMAL)
        {
            apActor->StopInteractingQuick(true, true, true);
        }

        ComputeLastTimeProcessed();
        NiAVObject* pRoot3D = apActor->GetRoot3D();
        if (!pRoot3D)
        {
            return;
        }

        if (pMiddleHigh->spPenetrationDetectUtil)
        {
            pMiddleHigh->spPenetrationDetectUtil->Initialize(pRoot3D, apActor->GetCollisionFilter().GetGroup());
        }

        bhkWorld* pWorld = apActor->pParentCell ? apActor->pParentCell->GetHavokWorld() : 0;
        bhkAutoWorldMark worldMark(pWorld, bhkAutoWorldMark::Write);

        if (hasRagdoll.bSuccess)
        {
            bhkUtilFunctions::SetLayer(apActor->TESObjectREFR::Get3D(), L_BIPED);

            RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunctor(pWorld);
            apActor->ForEachAnimationGraph(setWorldFunctor);

            RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor removeAttachmentsFunctor;
            apActor->ForEachAnimationGraph(removeAttachmentsFunctor);

            RagdollSystemUtils::AddRagdollToWorldFunctor addRagdollFunctor;
            apActor->ForEachAnimationGraph(addRagdollFunctor);

            FUN_14081d3f0(apActor, DAT_1458d5248, 1);
            DoKnockAction(*apActor);
        }
        else
        {
            bhkWorld::SetMotion(pRoot3D, hknpMotionPropertiesId::PRESET_DYNAMIC, true, false, true);
        }

        NiUpdateData updateData;
        ProcessForwardableRequest(pRoot3D, &updateData);

        hkVector4f hkLocation;
        hkLocation.m_quad.m128_f32[0] = DAT_145ac7990 * arLocation.x;
        hkLocation.m_quad.m128_f32[1] = DAT_145ac7990 * arLocation.y;
        hkLocation.m_quad.m128_f32[2] = DAT_145ac7990 * arLocation.z;
        hkLocation.m_quad.m128_f32[3] = 0.0f;

        if (afForce > 0.0f)
        {
            TESHavokUtilities::AddExplosionImpulse(pRoot3D, hkLocation, afForce, 0);
        }
    }
    else if (apActor->pRace && apActor->pRace->GetNoKnockdowns() && !apActor->IsDead(true) && !apActor->IsImmobile())
    {
        apActor->Stagger(
            CombatFormulas::CalcStagger(0, apActor, static_cast<int>(afForce)),
            reinterpret_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().QDefaultObject(DO_ACTION_STAGGER_START)),
            0);
    }
}
}   // namespace f4m_140e83a60
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
