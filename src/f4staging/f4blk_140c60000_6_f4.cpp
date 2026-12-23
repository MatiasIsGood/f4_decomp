// src/f4staging/f4blk_140c60000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140c66750
namespace f4m_140c66750 {
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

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

// An intrusively counted object (count at 0x08) deleted through its virtual destructor.
class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0 in place of the destructor below

    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            DeleteThis(1);
    }

    unsigned int uiRefCount;   // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    T* pObject;
};

class TESObjectREFR;
class BGSProjectile;

// src: PC_PDB_2019 (EffectSetting)
class EffectSetting
{
public:
    BGSProjectile* GetProjectile(bool abDualCast);
};

// src: PC_PDB_2019 (MagicItem: GetCastingType in slot 105, GetDelivery in slot 107)
class MagicItem : public TESForm
{
public:
    virtual void unresolved_vfunc_074();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_075();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_076();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_077();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_078();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_079();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_080();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_081();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_082();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_083();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_084();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_085();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_086();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_087();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_088();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_089();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_090();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_091();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_092();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_093();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_094();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_095();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_096();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_097();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_098();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_099();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual int GetCastingType() const;   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual int GetDelivery() const;   // slot 107 (+0x358)
    EffectSetting* GetAVEffect();
};

// src: PC_PDB_2019 (ProjectileLaunchData, 0xa0 bytes: the projectile at 0x18, the shooter at 0x20, a counted
// reference at 0x38, the casting source at 0x70)
class ProjectileLaunchData
{
public:
    ProjectileLaunchData();

    char cData00[0x18];
    BGSProjectile* pProjectileBase;                     // 0x18
    TESObjectREFR* pShooter;                            // 0x20
    char cData28[0x38 - 0x28];
    BSTSmartPointer<BSIntrusiveRefCounted> spData;      // 0x38
    char cData40[0x70 - 0x40];
    int eCastingSource;                                 // 0x70
    char cData74[0xa0 - 0x74];
};

class Projectile : public TESForm, public BSHandleRefObject
{
public:
    void Kill();

    // The functor that matches a launch data to a live projectile.
    class FindMatchingProjectileFunctor
    {
    };

    class Manager
    {
    public:
        template <class Functor>
        __declspec(noalias) NiPointer<Projectile> Find(const ProjectileLaunchData& arData, const Functor& arFunctor);
    };
};

extern Projectile::Manager* DAT_1458d32f0;   // Projectile::Manager singleton
extern unsigned int DAT_1438cce04;           // the null handle

// src: PC_PDB_2019 (MagicCaster)
class MagicCaster
{
public:
    enum State
    {
        kState_None = 0
    };

    virtual ~MagicCaster();
    virtual void unresolved_vfunc_001();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_002();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_003();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_004();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_005();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_006();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_007();   // slot 7 (+0x38)
    virtual void ClearSounds();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_009();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_010();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_011();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_012();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_013();   // slot 13 (+0x68)
    virtual TESObjectREFR* GetCasterStatsObject(bool abAllowNone) const;   // slot 14 (+0x70)
    virtual void unresolved_vfunc_015();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_016();   // slot 16 (+0x80)
    virtual void SetCurrentState(State aeState);   // slot 17 (+0x88)
    virtual void unresolved_vfunc_018();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_019();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_020();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_021();   // slot 21 (+0xa8)
    virtual int GetCastingSource() const;   // slot 22 (+0xb0)
    virtual bool GetIsDualCasting() const;   // slot 23 (+0xb8)
    virtual void SetDualCasting(bool abDualCasting);   // slot 24 (+0xc0)

    void FinishCast();

    char hSounds[0x20 - 0x08];      // 0x08 BSTArray<BSSoundHandle>
    unsigned int hDesiredTarget;    // 0x20
    char cData24[0x28 - 0x24];
    MagicItem* pCurrentSpell;       // 0x28
    State eState;                   // 0x30
    float fCastingTimer;            // 0x34
    float fCurrentSpellCost;        // 0x38
    float fMagnitudeOverride;       // 0x3c
    float fNextTargetUpdate;        // 0x40
    float fProjectileTimer;         // 0x44
};

// Ends the current cast: a concentration spell fired as a projectile stops the projectile it launched; then the
// caster's sounds, spell, timers, state, target and dual casting are reset.
// src: PC_PDB_2019 0x140c66750
void MagicCaster::FinishCast()
{
    MagicItem* pSpell = pCurrentSpell;
    if (DAT_1458d32f0 && pSpell && pSpell->GetCastingType() == 2 && pSpell->GetDelivery() == 2)
    {
        ProjectileLaunchData kData;
        kData.pShooter = GetCasterStatsObject(false);
        const bool bDualCasting = GetIsDualCasting();
        kData.pProjectileBase = pSpell->GetAVEffect()->GetProjectile(bDualCasting);
        kData.eCastingSource = GetCastingSource();
        Projectile::FindMatchingProjectileFunctor kFunctor;
        NiPointer<Projectile> spProjectile = DAT_1458d32f0->Find(kData, kFunctor);
        if (spProjectile)
            spProjectile->Kill();
    }
    ClearSounds();
    pCurrentSpell = 0;
    fNextTargetUpdate = 0.0f;
    fCastingTimer = 0.0f;
    fCurrentSpellCost = 1.0f;
    eState = kState_None;
    SetCurrentState(kState_None);
    hDesiredTarget = DAT_1438cce04;
    eState = kState_None;
    SetDualCasting(false);
}
}   // namespace f4m_140c66750
