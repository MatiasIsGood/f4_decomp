// src: PC_PDB_2019 0x140c68790
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "MagicTarget.h"
#include <intrin.h>

class EffectItem;
class MagicItem;
class TESBoundObject;
class Projectile;

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

float FUN_14006d1d0(const EffectItem* apEffect);                       // EffectItem::GetMagnitude
int FUN_14006d230(const EffectItem* apEffect);                         // EffectItem::GetArea
float FUN_14040f5b0(const TESObjectREFR* apRef, const NiPoint3& arPoint); // TESObjectREFR::GetDistanceSqFromPoint
bool FUN_140d73f50(const Actor* apActor);                              // Actor::GetGhost
void FUN_140c6c310(void* apThis);                                      // MagicTarget::IPostCreationModification::~IPostCreationModification
extern NiPoint3 DAT_145c08da0;                                         // NiPoint3::ZERO
extern void* DAT_142d300e8;                                            // MagicCaster::PostCreationCallback vftable

struct REFRVirtuals_140c68790
{
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual void vf_3();
    virtual void vf_4();
    virtual void vf_5();
    virtual void vf_6();
    virtual void vf_7();
    virtual void vf_8();
    virtual void vf_9();
    virtual void vf_10();
    virtual void vf_11();
    virtual void vf_12();
    virtual void vf_13();
    virtual void vf_14();
    virtual void vf_15();
    virtual void vf_16();
    virtual void vf_17();
    virtual void vf_18();
    virtual void vf_19();
    virtual void vf_20();
    virtual void vf_21();
    virtual void vf_22();
    virtual void vf_23();
    virtual void vf_24();
    virtual void vf_25();
    virtual void vf_26();
    virtual void vf_27();
    virtual void vf_28();
    virtual void vf_29();
    virtual void vf_30();
    virtual void vf_31();
    virtual void vf_32();
    virtual void vf_33();
    virtual void vf_34();
    virtual void vf_35();
    virtual void vf_36();
    virtual void vf_37();
    virtual void vf_38();
    virtual void vf_39();
    virtual void vf_40();
    virtual void vf_41();
    virtual void vf_42();
    virtual void vf_43();
    virtual void vf_44();
    virtual void vf_45();
    virtual void vf_46();
    virtual void vf_47();
    virtual void vf_48();
    virtual void vf_49();
    virtual void vf_50();
    virtual void vf_51();
    virtual void vf_52();
    virtual void vf_53();
    virtual void vf_54();
    virtual void vf_55();
    virtual void vf_56();
    virtual void vf_57();
    virtual void vf_58();
    virtual void vf_59();
    virtual void vf_60();
    virtual void vf_61();
    virtual void vf_62();
    virtual void vf_63();
    virtual void vf_64();
    virtual void vf_65();
    virtual void vf_66();
    virtual void vf_67();
    virtual void vf_68();
    virtual void vf_69();
    virtual void vf_70();
    virtual void vf_71();
    virtual void vf_72();
    virtual void vf_73();
    virtual void vf_74();
    virtual void vf_75();
    virtual void vf_76();
    virtual void vf_77();
    virtual void vf_78();
    virtual void vf_79();
    virtual void vf_80();
    virtual void vf_81();
    virtual void vf_82();
    virtual void vf_83();
    virtual void vf_84();
    virtual void vf_85();
    virtual void vf_86();
    virtual void vf_87();
    virtual void vf_88();
    virtual void vf_89();
    virtual void vf_90();
    virtual void vf_91();
    virtual void vf_92();
    virtual void vf_93();
    virtual void vf_94();
    virtual void vf_95();
    virtual void vf_96();
    virtual void vf_97();
    virtual void vf_98();
    virtual void vf_99();
    virtual void vf_100();
    virtual void vf_101();
    virtual void vf_102();
    virtual void vf_103();
    virtual void vf_104();
    virtual void vf_105();
    virtual void vf_106();
    virtual void vf_107();
    virtual void vf_108();
    virtual void vf_109();
    virtual void vf_110();
    virtual void vf_111();
    virtual void vf_112();
    virtual void vf_113();
    virtual void vf_114();
    virtual void vf_115();
    virtual void vf_116();
    virtual void vf_117();
    virtual void vf_118();
    virtual void vf_119();
    virtual void vf_120();
    virtual void vf_121();
    virtual void vf_122();
    virtual void vf_123();
    virtual void vf_124();
    virtual MagicTarget* GetMagicTarget();   // slot 125 (+0x3e8)
    virtual void vf_126();
    virtual void vf_127();
    virtual void vf_128();
    virtual void vf_129();
    virtual void vf_130();
    virtual void vf_131();
    virtual void vf_132();
    virtual void vf_133();
    virtual void vf_134();
    virtual void vf_135();
    virtual void vf_136();
    virtual void vf_137();
    virtual void vf_138();
    virtual void vf_139();
    virtual void* GetCurrentProcess();       // slot 140 (+0x460)
};

template<class T> class NiPointer_140c68790
{
public:
    NiPointer_140c68790(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    ~NiPointer_140c68790() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class MagicCaster
{
public:
    struct FindTargetsInAreaFunctor;
    struct PostCreationCallback
    {
        PostCreationCallback(MagicCaster& arCaster, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, float afEffectivenessMult, bool abAdjust, bool abTargetLoc, const NiPoint3& arLocation, Projectile* apProjectile)
            : pVTable(&DAT_142d300e8), rCaster(arCaster), pEffectItem(apEffectItem), pDominantEffect(apDominantEffect), pProjectile(apProjectile), fEffectivenessMult(afEffectivenessMult), rLocation(arLocation), bLoadCast(abLoadCast), bAdjustOnlyHostileEffectiveness(abAdjust), bTargetLocationEffectAppliedToCaster(abTargetLoc), bApplied(false), bApplied2(false)
        {
            pCasterActor = arCaster.GetCasterAsActor();
        }
        ~PostCreationCallback() { FUN_140c6c310(this); }
        void* pVTable;                  // 0x0
        MagicCaster& rCaster;           // 0x8
        EffectItem* pEffectItem;        // 0x10
        EffectItem* pDominantEffect;    // 0x18
        Actor* pCasterActor;            // 0x20
        Projectile* pProjectile;        // 0x28
        float fEffectivenessMult;       // 0x30
        const NiPoint3& rLocation;      // 0x38
        bool bLoadCast;                 // 0x40
        bool bAdjustOnlyHostileEffectiveness;      // 0x41
        bool bTargetLocationEffectAppliedToCaster; // 0x42
        bool bApplied;                  // 0x43
        bool bApplied2;                 // 0x44
    };

    virtual ~MagicCaster();
    virtual void vf_1();
    virtual void vf_2();
    virtual void vf_3();
    virtual void vf_4();
    virtual void vf_5();
    virtual void vf_6();
    virtual void vf_7();
    virtual void vf_8();
    virtual void vf_9();
    virtual void vf_10();
    virtual void vf_11();
    virtual void vf_12();
    virtual Actor* GetCasterAsActor();        // slot 13 (+0x68)
    virtual void vf_14();
    virtual void vf_15();
    virtual void vf_16();
    virtual void vf_17();
    virtual void vf_18();
    virtual void vf_19();
    virtual void vf_20();
    virtual void vf_21();
    virtual unsigned int GetCastingSource();  // slot 22 (+0xb0)
    virtual bool GetIsDualCasting();          // slot 23 (+0xb8)

    bool CheckWillKill(TESObjectREFR* apTarget, MagicItem* apSpell);
    void ExplodeActor(Actor* apActor, NiPoint3 aLocation, EffectItem* apEffectItem);

    unsigned char pad_0008[0x34];
    float fCurrentMagnitude;   // 0x3c
};

struct MagicTarget::AddTargetData
{
    Actor* pCaster;                 // 0x0
    MagicItem* pSpell;              // 0x8
    EffectItem* pEffectItem;        // 0x10
    TESBoundObject* pSource;        // 0x18
    MagicCaster::PostCreationCallback* pCallback;   // 0x20
    void* pExtra;                   // 0x28
    NiPoint3 kExplosionLocation;    // 0x30
    float fMagnitude;               // 0x3c
    unsigned int eCastingSource;    // 0x40
    bool bAreaTarget;               // 0x44
    bool bDualCast;                 // 0x45
};

struct MagicCaster::FindTargetsInAreaFunctor
{
    BSContainer::ForEachResult operator()(TESObjectREFR* apObject);

    MagicCaster& rCaster;           // 0
    MagicTarget* pTarget;           // 8
    EffectItem* pEffectItem;        // 16
    EffectItem* pDominantEffect;    // 24
    MagicItem* pSpell;              // 32
    TESBoundObject* pSource;        // 40
    Actor* pActorCaster;            // 48
    float fEffectivenessMult;       // 56
    const NiPoint3& rLocation;      // 64
    float fAreaSq;                  // 72
    Projectile* pProjectile;        // 80
    unsigned int uiTargetCount;     // 88
    bool bLoadCast;                 // 92
    bool bAdjustOnlyHostileEffectiveness;      // 93
    bool bTargetLocationEffectAppliedToCaster; // 94
    bool bSkipAreaCheck;            // 95
    bool bProjectileCollision;      // 96
};

BSContainer::ForEachResult MagicCaster::FindTargetsInAreaFunctor::operator()(TESObjectREFR* apObject)
{
    NiPointer_140c68790<Actor> spActor(apObject->cFormType == 0x41 ? static_cast<Actor*>(apObject) : 0);
    MagicTarget* pMagicTarget = reinterpret_cast<REFRVirtuals_140c68790*>(apObject)->GetMagicTarget();
    bool bIsCaster = spActor && spActor == pActorCaster;
    if (pMagicTarget && !bIsCaster && pMagicTarget != pTarget)
    {
        if (!spActor || (reinterpret_cast<REFRVirtuals_140c68790*>(static_cast<Actor*>(spActor))->GetCurrentProcess() && !FUN_140d73f50(spActor)))
        {
            if (bSkipAreaCheck || !(FUN_14040f5b0(apObject, rLocation) > fAreaSq))
            {
                float fMagnitude = FUN_14006d1d0(pEffectItem);
                if (rCaster.fCurrentMagnitude != 0.0f)
                    fMagnitude = rCaster.fCurrentMagnitude;
                MagicCaster::PostCreationCallback callback(rCaster, bLoadCast, pEffectItem, pDominantEffect, fEffectivenessMult, bAdjustOnlyHostileEffectiveness, bTargetLocationEffectAppliedToCaster, rLocation, pProjectile);
                TESBoundObject* pSourceLocal = pSource;
                EffectItem* pEffectLocal = pEffectItem;
                MagicItem* pSpellLocal = pSpell;
                unsigned int eSource = rCaster.GetCastingSource();
                MagicTarget::AddTargetData data;
                data.pCaster = pActorCaster;
                data.eCastingSource = eSource;
                data.kExplosionLocation = DAT_145c08da0;
                data.pSpell = pSpellLocal;
                data.fMagnitude = fMagnitude;
                data.pEffectItem = pEffectLocal;
                data.pSource = pSourceLocal;
                data.pExtra = 0;
                data.bAreaTarget = true;
                data.bDualCast = false;
                data.pCallback = &callback;
                data.kExplosionLocation = rLocation;
                data.bDualCast = rCaster.GetIsDualCasting();
                if (pMagicTarget->AddTarget(data))
                    ++uiTargetCount;
                if (FUN_14006d230(pEffectItem) > 0 && rCaster.CheckWillKill(apObject, pSpell) && spActor)
                    rCaster.ExplodeActor(spActor, spActor->data.Location, pEffectItem);
            }
        }
    }
    return BSContainer::kContinue;
}
