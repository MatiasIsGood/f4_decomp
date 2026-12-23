#include "f4_common.h"

#include "TESObjectREFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "Actor.h"

class BGSExplosion;
class EffectItem;
class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>, m_pObject)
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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry
{
    unsigned int uiBits;   // 0x0: age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;   // 0x8
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        const unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge || (aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: reasoned (cell flag bit 0 = interior)
class TESObjectCELL : public TESForm
{
public:
    unsigned int uiUnknown20;
    unsigned int uiUnknown24;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    unsigned short sCellFlags;   // 0x40
};

// src: reasoned (BGSProjectile DATA, laid out as in the Fallout 3 / New Vegas projectile data)
struct BGSProjectileData
{
    unsigned int iFlags;   // 0x0
    float fGravity;   // 0x4
    float fSpeed;   // 0x8
    float fRange;   // 0xc
    void* pLight;   // 0x10
    void* pMuzzleFlashLight;   // 0x18
    float fExplosionProximity;   // 0x20
    float fExplosionTimer;   // 0x24
    BGSExplosion* pExplosionType;   // 0x28
};

class BGSProjectile
{
public:
    unsigned char cBaseComponents[0xc0];   // TESBoundObject .. BGSDestructibleObjectForm, not used here
    BGSProjectileData Data;   // 0xc0
    uint64_t uiUnknownF0;
    uint64_t uiUnknownF8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint64_t uiUnknown118;
    float fConeSpread;   // 0x120  src: reasoned (degrees, turned into radians)
    float fCollisionRadius;   // 0x124  src: reasoned
    bool HasAltTrigger() const { return ((Data.iFlags >> 2) & 1) != 0; }
};

class BGSExplosion
{
public:
    unsigned char cBaseComponents[0x120];   // TESBoundObject .. data start, not used here
    float fDamage;   // 0x120  src: reasoned
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (MagicItemTraversalFunctor; vftable 0x142c4fc10)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : kResult() {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffectItem) = 0;

    // src: reasoned name and type (the traversal's result slot: CombatMagicItemData's own fields start at 0x10 in the PDB, so
    // the base holds 8 bytes at 0x8; HealthDamageFunctor sums its damage there as a float).
    // Q14: a union value-initialised by the constructor gives the game's one 8-byte zero store through a register; a float
    // plus a 4-byte field, a 64-bit field or a value-initialised two-field struct give other stores.
    union Result
    {
        float fValue;
        void* pObject;
    } kResult;   // 0x8
};

// src: PC_PDB_2019 (HealthDamageFunctor; vftable 0x142d58768) fields reasoned
class HealthDamageFunctor : public MagicItemTraversalFunctor
{
public:
    HealthDamageFunctor() : pCaster(0), pTarget(0) {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffectItem);

    TESObjectREFR* pCaster;   // 0x10  src: reasoned name (second argument of EffectSetting::CheckConditions)
    TESObjectREFR* pTarget;   // 0x18  src: reasoned name (first argument of EffectSetting::CheckConditions)
};

class MagicItem
{
public:
    void Traverse(MagicItemTraversalFunctor& arFunctor) const;
};

class Projectile : public TESObjectREFR
{
public:
    virtual void UnknownVirtual74();   // slot 74 (+0x250)
    virtual void UnknownVirtual75();   // slot 75 (+0x258)
    virtual void UnknownVirtual76();   // slot 76 (+0x260)
    virtual void UnknownVirtual77();   // slot 77 (+0x268)
    virtual void UnknownVirtual78();   // slot 78 (+0x270)
    virtual void UnknownVirtual79();   // slot 79 (+0x278)
    virtual void UnknownVirtual80();   // slot 80 (+0x280)
    virtual void UnknownVirtual81();   // slot 81 (+0x288)
    virtual void UnknownVirtual82();   // slot 82 (+0x290)
    virtual void UnknownVirtual83();   // slot 83 (+0x298)
    virtual void UnknownVirtual84();   // slot 84 (+0x2a0)
    virtual void UnknownVirtual85();   // slot 85 (+0x2a8)
    virtual void UnknownVirtual86();   // slot 86 (+0x2b0)
    virtual void UnknownVirtual87();   // slot 87 (+0x2b8)
    virtual void UnknownVirtual88();   // slot 88 (+0x2c0)
    virtual void UnknownVirtual89();   // slot 89 (+0x2c8)
    virtual void UnknownVirtual90();   // slot 90 (+0x2d0)
    virtual void UnknownVirtual91();   // slot 91 (+0x2d8)
    virtual void UnknownVirtual92();   // slot 92 (+0x2e0)
    virtual void UnknownVirtual93();   // slot 93 (+0x2e8)
    virtual void UnknownVirtual94();   // slot 94 (+0x2f0)
    virtual void UnknownVirtual95();   // slot 95 (+0x2f8)
    virtual void UnknownVirtual96();   // slot 96 (+0x300)
    virtual void UnknownVirtual97();   // slot 97 (+0x308)
    virtual void UnknownVirtual98();   // slot 98 (+0x310)
    virtual void UnknownVirtual99();   // slot 99 (+0x318)
    virtual void UnknownVirtual100();   // slot 100 (+0x320)
    virtual void UnknownVirtual101();   // slot 101 (+0x328)
    virtual void UnknownVirtual102();   // slot 102 (+0x330)
    virtual void UnknownVirtual103();   // slot 103 (+0x338)
    virtual void UnknownVirtual104();   // slot 104 (+0x340)
    virtual void UnknownVirtual105();   // slot 105 (+0x348)
    virtual void UnknownVirtual106();   // slot 106 (+0x350)
    virtual void UnknownVirtual107();   // slot 107 (+0x358)
    virtual void UnknownVirtual108();   // slot 108 (+0x360)
    virtual void UnknownVirtual109();   // slot 109 (+0x368)
    virtual void UnknownVirtual110();   // slot 110 (+0x370)
    virtual void UnknownVirtual111();   // slot 111 (+0x378)
    virtual void UnknownVirtual112();   // slot 112 (+0x380)
    virtual void UnknownVirtual113();   // slot 113 (+0x388)
    virtual void UnknownVirtual114();   // slot 114 (+0x390)
    virtual void UnknownVirtual115();   // slot 115 (+0x398)
    virtual void UnknownVirtual116();   // slot 116 (+0x3a0)
    virtual void UnknownVirtual117();   // slot 117 (+0x3a8)
    virtual void UnknownVirtual118();   // slot 118 (+0x3b0)
    virtual void UnknownVirtual119();   // slot 119 (+0x3b8)
    virtual void UnknownVirtual120();   // slot 120 (+0x3c0)
    virtual void UnknownVirtual121();   // slot 121 (+0x3c8)
    virtual void UnknownVirtual122();   // slot 122 (+0x3d0)
    virtual void UnknownVirtual123();   // slot 123 (+0x3d8)
    virtual void UnknownVirtual124();   // slot 124 (+0x3e0)
    virtual void UnknownVirtual125();   // slot 125 (+0x3e8)
    virtual void UnknownVirtual126();   // slot 126 (+0x3f0)
    virtual void UnknownVirtual127();   // slot 127 (+0x3f8)
    virtual void UnknownVirtual128();   // slot 128 (+0x400)
    virtual void UnknownVirtual129();   // slot 129 (+0x408)
    virtual void UnknownVirtual130();   // slot 130 (+0x410)
    virtual void UnknownVirtual131();   // slot 131 (+0x418)
    virtual void UnknownVirtual132();   // slot 132 (+0x420)
    virtual void UnknownVirtual133();   // slot 133 (+0x428)
    virtual void UnknownVirtual134();   // slot 134 (+0x430)
    virtual void UnknownVirtual135();   // slot 135 (+0x438)
    virtual void UnknownVirtual136();   // slot 136 (+0x440)
    virtual void UnknownVirtual137();   // slot 137 (+0x448)
    virtual void UnknownVirtual138();   // slot 138 (+0x450)
    virtual void UnknownVirtual139();   // slot 139 (+0x458)
    virtual void UnknownVirtual140();   // slot 140 (+0x460)
    virtual void UnknownVirtual141();   // slot 141 (+0x468)
    virtual void UnknownVirtual142();   // slot 142 (+0x470)
    virtual void UnknownVirtual143();   // slot 143 (+0x478)
    virtual void UnknownVirtual144();   // slot 144 (+0x480)
    virtual void UnknownVirtual145();   // slot 145 (+0x488)
    virtual void UnknownVirtual146();   // slot 146 (+0x490)
    virtual void UnknownVirtual147();   // slot 147 (+0x498)
    virtual void UnknownVirtual148();   // slot 148 (+0x4a0)
    virtual void UnknownVirtual149();   // slot 149 (+0x4a8)
    virtual void UnknownVirtual150();   // slot 150 (+0x4b0)
    virtual void UnknownVirtual151();   // slot 151 (+0x4b8)
    virtual void UnknownVirtual152();   // slot 152 (+0x4c0)
    virtual void UnknownVirtual153();   // slot 153 (+0x4c8)
    virtual void UnknownVirtual154();   // slot 154 (+0x4d0)
    virtual void UnknownVirtual155();   // slot 155 (+0x4d8)
    virtual void UnknownVirtual156();   // slot 156 (+0x4e0)
    virtual void UnknownVirtual157();   // slot 157 (+0x4e8)
    virtual void UnknownVirtual158();   // slot 158 (+0x4f0)
    virtual void UnknownVirtual159();   // slot 159 (+0x4f8)
    virtual void UnknownVirtual160();   // slot 160 (+0x500)
    virtual void UnknownVirtual161();   // slot 161 (+0x508)
    virtual void UnknownVirtual162();   // slot 162 (+0x510)
    virtual void UnknownVirtual163();   // slot 163 (+0x518)
    virtual void UnknownVirtual164();   // slot 164 (+0x520)
    virtual void UnknownVirtual165();   // slot 165 (+0x528)
    virtual void UnknownVirtual166();   // slot 166 (+0x530)
    virtual void UnknownVirtual167();   // slot 167 (+0x538)
    virtual void UnknownVirtual168();   // slot 168 (+0x540)
    virtual void UnknownVirtual169();   // slot 169 (+0x548)
    virtual void UnknownVirtual170();   // slot 170 (+0x550)
    virtual void UnknownVirtual171();   // slot 171 (+0x558)
    virtual void UnknownVirtual172();   // slot 172 (+0x560)
    virtual void UnknownVirtual173();   // slot 173 (+0x568)
    virtual void UnknownVirtual174();   // slot 174 (+0x570)
    virtual void UnknownVirtual175();   // slot 175 (+0x578)
    virtual void UnknownVirtual176();   // slot 176 (+0x580)
    virtual void UnknownVirtual177();   // slot 177 (+0x588)
    virtual void UnknownVirtual178();   // slot 178 (+0x590)
    virtual void UnknownVirtual179();   // slot 179 (+0x598)
    virtual void UnknownVirtual180();   // slot 180 (+0x5a0)
    virtual void UnknownVirtual181();   // slot 181 (+0x5a8)
    virtual void UnknownVirtual182();   // slot 182 (+0x5b0)
    virtual void UnknownVirtual183();   // slot 183 (+0x5b8)
    virtual void UnknownVirtual184();   // slot 184 (+0x5c0)
    virtual void UnknownVirtual185();   // slot 185 (+0x5c8)
    virtual void UnknownVirtual186();   // slot 186 (+0x5d0)
    virtual void UnknownVirtual187();   // slot 187 (+0x5d8)
    virtual void UnknownVirtual188();   // slot 188 (+0x5e0)
    virtual void UnknownVirtual189();   // slot 189 (+0x5e8)
    virtual void UnknownVirtual190();   // slot 190 (+0x5f0)
    virtual void UnknownVirtual191();   // slot 191 (+0x5f8)
    virtual void UnknownVirtual192();   // slot 192 (+0x600)
    virtual void UnknownVirtual193();   // slot 193 (+0x608)
    virtual void UnknownVirtual194();   // slot 194 (+0x610)
    virtual void UnknownVirtual195();   // slot 195 (+0x618)
    virtual void UnknownVirtual196();   // slot 196 (+0x620)
    virtual void UnknownVirtual197();   // slot 197 (+0x628)
    virtual void UnknownVirtual198();   // slot 198 (+0x630)
    virtual void UnknownVirtual199();   // slot 199 (+0x638)
    virtual bool IsFlameProjectile() const;   // slot 200 (+0x640): src: reasoned (only FlameProjectile overrides it)
    virtual void UnknownVirtual201();   // slot 201 (+0x648)
    virtual void UnknownVirtual202();   // slot 202 (+0x650)
    virtual void UnknownVirtual203();   // slot 203 (+0x658)
    virtual void UnknownVirtual204();   // slot 204 (+0x660)
    virtual void UnknownVirtual205();   // slot 205 (+0x668)
    virtual void UnknownVirtual206();   // slot 206 (+0x670)
    virtual void UnknownVirtual207();   // slot 207 (+0x678)
    virtual void UnknownVirtual208();   // slot 208 (+0x680)
    virtual void UnknownVirtual209();   // slot 209 (+0x688)
    virtual void UnknownVirtual210();   // slot 210 (+0x690)
    virtual void UnknownVirtual211();   // slot 211 (+0x698)
    virtual void UnknownVirtual212();   // slot 212 (+0x6a0)
    virtual void UnknownVirtual213();   // slot 213 (+0x6a8)
    virtual void UnknownVirtual214();   // slot 214 (+0x6b0)
    virtual void UnknownVirtual215();   // slot 215 (+0x6b8)
    virtual void UnknownVirtual216();   // slot 216 (+0x6c0)
    virtual float GetGravity() const;   // slot 217 (+0x6c8): src: reasoned (ArrowProjectile overrides it)
    BGSProjectile* GetProjectileBase() const;
    float GetTotalDamage() const;
    float GetSpeed() const;

    unsigned char ImpactsA[0x20];   // 0x110 BSTArray<Projectile::ImpactData>
    unsigned char kFollowOffset[0x40];   // 0x130 NiTransform
    NiRefObject* spCollisionObject;   // 0x170
    NiPointer<TESObjectREFR> spDroppedRefr;   // 0x178
    float MovementDirection[3];   // 0x180
    float Velocity[3];   // 0x18c
    NiRefObject* spLight;   // 0x198
    NiRefObject* spActorCause;   // 0x1a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;   // 0x1ac
    uint64_t hSndHandle;   // 0x1b0
    uint64_t hSndCountdown;   // 0x1b8
    BGSExplosion* pExplosion;   // 0x1c0
    MagicItem* pSpell;   // 0x1c8
    int eCastingSource;   // 0x1d0
    void* pAVEffect;   // 0x1d8
    void* spProjectileDBFiles;   // 0x1e0
    void* hMuzzleFlashDBHandle;   // 0x1e8
    void* spMuzzleFlashArt;   // 0x1f0
    void* pParticles;   // 0x1f8
    int eTargetLimb;   // 0x200
    void* spTargetLimbObj;   // 0x208
    void* pClonePoolKey;   // 0x210
    float fPower;   // 0x218
    float fSpeedMult;   // 0x21c
    float fRange;   // 0x220
    float fAge;   // 0x224
    float fDamage;   // 0x228
    float fAlpha;   // 0x22c
    float fExplosionTimer;   // 0x230
    float fBlinkTimer;   // 0x234
    void* WeaponSourceObject;   // 0x238
    void* WeaponSourceData;   // 0x240
    void* pAmmoSource;   // 0x248
    unsigned int EquipIndex;   // 0x250
    float fDistanceMoved;   // 0x254
    float fMovementDelta;   // 0x258
    float fScale;   // 0x25c
    uint64_t uiFlags;   // 0x260
    bool bArtRequested;   // 0x268
    bool bAnimationsLoaded;   // 0x269
};

class FlameProjectile : public Projectile
{
public:
    float fUnknown270;
    float fFlameLength;   // 0x274  src: reasoned
};

class PlayerCharacter
{
public:
    float GetAutoAimDistance() const;
};

extern TESObjectREFR* DAT_1459d6fd0;   // the player as a reference
extern PlayerCharacter* DAT_145aa4388;   // the player character
extern const float DAT_145ad8748;   // DEG_1
extern float DAT_1437278f0;
extern const float DAT_142c48d60;
extern const float DAT_142c48d68;
extern float DAT_143723528;
extern float DAT_1437234b0;
extern float DAT_143723498;
extern float DAT_143723480;
extern float DAT_143723390;
extern unsigned int DAT_145ad87ac;
extern unsigned int DAT_145ad87a8;
extern unsigned int DAT_145ad87b4;
extern unsigned int DAT_145ad87b0;

class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

class CombatThreatProjectile : public CombatObjectBase
{
public:
    static unsigned int GetClassType()
    {
        if (!(DAT_145ad87ac & 1))
        {
            DAT_145ad87ac |= 1;
            DAT_145ad87a8 = GenerateClassType("CombatThreatProjectile");
        }
        return DAT_145ad87a8;
    }
};

class CombatThreatLOF : public CombatObjectBase
{
public:
    static unsigned int GetClassType()
    {
        if (!(DAT_145ad87b4 & 1))
        {
            DAT_145ad87b4 |= 1;
            DAT_145ad87b0 = GenerateClassType("CombatThreatLOF");
        }
        return DAT_145ad87b0;
    }
};

unsigned int FUN_1410ad500();

// src: reasoned field names (layout from the stores before the call)
class CombatThreatData
{
public:
    unsigned int uiClassType;   // 0x0
    TESObjectREFR* pSource;   // 0x8
    float fDamage;   // 0x10
    float fRadius;   // 0x14
    float fDangerTime;   // 0x18
    float fDuration;   // 0x1c
    float fRange;   // 0x20
    float fUnknown24;   // 0x24
    float fConeAngle;   // 0x28
    float fGravity;   // 0x2c
    unsigned int uiFlags;   // 0x30
};

class CombatThreatMap
{
public:
    void AddThreat(Projectile* apProjectile);
protected:
    void AddThreat(const CombatThreatData& arThreatData);
    float CalculateExplosionThreatRadius(BGSExplosion* apExplosion) const;
};

// src: PC_PDB_2019 0x1410a7e90
void CombatThreatMap::AddThreat(Projectile* apProjectile)
{
    unsigned int uiClassType = CombatThreatProjectile::GetClassType();
    float fConeAngle = 0.0f;
    TESObjectREFR* pSource = apProjectile;
    float fRange = 0.0f;
    float fSpeed;
    if (apProjectile->uiFlags & 1)
        fSpeed = DAT_142c48d68;
    else
        fSpeed = apProjectile->GetSpeed();

    if (fSpeed > DAT_143723528)
    {
        NiPointer<TESObjectREFR> spshooter;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(apProjectile->hShooter), spshooter);
        // Q14: the shooter read through spshooter's conversion at each use and the actor test as one select (a local copy of the pointer
        // or an if/else lets VS2012 thread the null paths), and fRange read after the auto-aim limit, as the game orders them.
        Actor* pShooter = spshooter ? (spshooter->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spshooter)) : 0) : 0;
        pSource = pShooter ? static_cast<TESObjectREFR*>(spshooter) : 0;
        float fMaxRange = (pSource && pSource == DAT_1459d6fd0) ? DAT_145aa4388->GetAutoAimDistance() : DAT_142c48d68;
        fRange = apProjectile->fRange;
        if (fRange >= fMaxRange)
            fRange = fMaxRange;
        uiClassType = CombatThreatLOF::GetClassType();
    }

    if (!pSource)
        return;

    float fRadius = apProjectile->GetProjectileBase()->fCollisionRadius;
    float fDamage = apProjectile->GetTotalDamage();
    float fDuration = DAT_142c48d68;
    float fDangerTime = 0.0f;
    BGSProjectile* pBase = apProjectile->GetProjectileBase();
    BGSExplosion* pExplosion = pBase->Data.pExplosionType;
    bool bExplodes = (pBase->Data.iFlags >> 1) & 1;
    if (bExplodes && pExplosion)
    {
        fDamage += pExplosion->fDamage;
        if (pBase->HasAltTrigger() && pBase->Data.fExplosionProximity > 0.0f)
        {
            fDuration = DAT_1437234b0;
            fRadius = pBase->Data.fExplosionProximity * ((apProjectile->pParentCell->sCellFlags & 1) ? DAT_142c48d60 : DAT_1437278f0);
            uiClassType = FUN_1410ad500();
        }
        else if (pBase->HasAltTrigger() && 0.0f < pBase->Data.fExplosionTimer)
        {
            fDuration = apProjectile->fExplosionTimer;
            fDangerTime = DAT_143723498;
            float fLeft = fDuration - fDangerTime;
            if (!(fLeft > 0.0f))
                fLeft = 0.0f;
            if (!(fDangerTime < fLeft))
                fDangerTime = fLeft;
            fRadius = CalculateExplosionThreatRadius(pExplosion);
            uiClassType = FUN_1410ad500();
        }
    }

    if (fRadius >= 0.0f)
    {
        if (apProjectile->pSpell)
        {
            HealthDamageFunctor functor;
            apProjectile->pSpell->Traverse(functor);
            fDamage += functor.kResult.fValue;
        }
        if (apProjectile->IsFlameProjectile())
        {
            pBase = apProjectile->GetProjectileBase();
            fConeAngle = static_cast<FlameProjectile*>(apProjectile)->fFlameLength;
            fRange = pBase->Data.fRange;
        }
        else if (apProjectile->cFormType == 0x47)
        {
            pBase = apProjectile->GetProjectileBase();
            fConeAngle = DAT_145ad8748 * pBase->fConeSpread;
        }
        if (fDuration == DAT_142c48d68)
            fDuration = DAT_143723480 / fSpeed;

        float fPadRadius = DAT_143723390;
        float fGravity = apProjectile->GetGravity();
        CombatThreatData threatData;
        threatData.uiClassType = uiClassType;
        threatData.pSource = pSource;
        threatData.fDamage = fDamage;
        threatData.fRadius = fPadRadius + fRadius;
        threatData.fDangerTime = fDangerTime;
        threatData.fDuration = fDuration;
        threatData.fRange = fRange;
        threatData.fUnknown24 = 0.0f;
        threatData.fConeAngle = fConeAngle;
        threatData.fGravity = fGravity;
        threatData.uiFlags = 4;
        AddThreat(threatData);
    }
}
