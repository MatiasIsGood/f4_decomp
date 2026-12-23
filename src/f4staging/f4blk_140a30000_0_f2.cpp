// src/f4staging/f4blk_140a30000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140a30ef0
namespace f4m_140a30ef0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float w;
};

class BGSExplosion
{
public:
    float GetRadius() const { return *(const float*)((const char*)this + 0x128); }
};

class BGSProjectile;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0A0();
    virtual void Slot0A8();
    virtual void Slot0B0();
    virtual void Slot0B8();
    virtual void Slot0C0();
    virtual void Slot0C8();
    virtual void Slot0D0();
    virtual void Slot0D8();
    virtual void Slot0E0();
    virtual void Slot0E8();
    virtual void Slot0F0();
    virtual void Slot0F8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void Slot1E8();
    virtual void Slot1F0();
    virtual void Slot1F8();
    virtual void Slot200();
    virtual void Slot208();
    virtual void Slot210();
    virtual void Slot218();
    virtual void Slot220();
    virtual void Slot228();
    virtual void Slot230();
    virtual void Slot238();
    virtual void Slot240();
    virtual void Slot248();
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
    virtual void Slot2A0();
    virtual void Slot2A8();
    virtual void Slot2B0();
    virtual void Slot2B8();
    virtual void Slot2C0();
    virtual void Slot2C8();
    virtual void Slot2D0();
    virtual void Slot2D8();
    virtual void Slot2E0();
    virtual void Slot2E8();
    virtual void Slot2F0();
    virtual void Slot2F8();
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
    virtual void Slot3A0();
    virtual void Slot3A8();
    virtual void Slot3B0();
    virtual void Slot3B8();
    virtual void Slot3C0();
    virtual void Slot3C8();
    virtual void Slot3D0();
    virtual void Slot3D8();
    virtual void Slot3E0();
    virtual void Slot3E8();
    virtual void Slot3F0();
    virtual void Slot3F8();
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
    virtual void Slot4A0();
    virtual void Slot4A8();
    virtual void Slot4B0();
    virtual void Slot4B8();
    virtual void Slot4C0();
    virtual void Slot4C8();
    virtual void Slot4D0();
    virtual void Slot4D8();
    virtual void Slot4E0();
    virtual void Slot4E8();
    virtual void Slot4F0();
    virtual void Slot4F8();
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
    virtual void Slot5A0();
    virtual void Slot5A8();
    virtual void Slot5B0();
    virtual void Slot5B8();
    virtual void Slot5C0();
    virtual void Slot5C8();
    virtual void Slot5D0();
    virtual void Slot5D8();
    virtual void Slot5E0();
    virtual void Slot5E8();
    virtual void Slot5F0();
    virtual void Slot5F8();
    virtual void Slot600();
    virtual void Slot608();
    virtual void Slot610();
    virtual void Slot618();
    virtual void Slot620();
    virtual void Slot628();
    virtual void Slot630();
    virtual bool IsProjectile() const;
    virtual void Slot640();
    virtual void Slot648();
    virtual void Slot650();
    virtual void Slot658();
    virtual void Slot660();
    virtual void Slot668();
    virtual void Slot670();
    virtual void Slot678();
    virtual void Slot680();
    virtual void Slot688();
    virtual bool IsLiveGrenade() const;
};

// src: PC_PDB_2019 (Projectile)
class Projectile : public TESObjectREFR
{
public:
    BGSProjectile* GetProjectileBase() const;

    enum
    {
        kFlagBit_Destroyed = 9,
        kFlagBit_Disarmed = 25
    };

    const NiPoint3A& GetLocation() const { return *(const NiPoint3A*)((const char*)this + 0xd0); }
    float GetExplosionTimer() const { return *(const float*)((const char*)this + 0x230); }
    unsigned __int64 GetFlags() const { return *(const unsigned __int64*)((const char*)this + 0x260); }
    bool IsDestroyed() const { return ((unsigned char)(GetFlags() >> kFlagBit_Destroyed) & 1) != 0; }
    bool IsDisarmed() const { return ((unsigned char)(GetFlags() >> kFlagBit_Disarmed) & 1) != 0; }
};

class BGSProjectile
{
public:
    BGSExplosion* GetExplosion() const { return *(BGSExplosion* const*)((const char*)this + 0xe8); }
};

enum ExplosiveIndicatorType
{
    EIT_Explosive,
    EIT_Mine,
    EIT_Grenade
};

unsigned int FUN_140a31640(void* arData, ExplosiveIndicatorType aeType, float afDistanceSquared, float afHeading);

enum ForEachResult
{
    kStop,
    kContinue
};

extern const float DAT_142c48d68;

// Adds a HUD indicator for each live explosive near the player.  src: reasoned (lambda in the HUD explosives data model)
struct ExplosiveIndicatorCollector
{
    const NiPoint3A& kPlayerPos;
    const float& fExtraRadius;
    const float& fPlayerHeading;
    void* kIndicators;

    ForEachResult operator()(TESObjectREFR* const& apRef) const;
};

ForEachResult ExplosiveIndicatorCollector::operator()(TESObjectREFR* const& apRef) const
{
    if (!apRef || !apRef->IsProjectile())
        return kContinue;
    const Projectile* pProjectile = static_cast<const Projectile*>(apRef);
    if (pProjectile->IsDestroyed() || pProjectile->IsDisarmed())
        return kContinue;

    float fTimer = pProjectile->GetProjectileBase()->GetExplosion() == 0 ? 0.0f : pProjectile->GetExplosionTimer();
    if (!(fTimer > 0.0f) || fTimer >= DAT_142c48d68)
        return kContinue;

    __m128 kDelta = _mm_sub_ps(_mm_load_ps(&pProjectile->GetLocation().x), _mm_load_ps(&kPlayerPos.x));
    float fX = kDelta.m128_f32[0];
    float fY = kDelta.m128_f32[1];
    float fZ = kDelta.m128_f32[2];
    float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
    float fRadius = pProjectile->GetProjectileBase()->GetExplosion()->GetRadius() + fExtraRadius;
    if (fDistanceSquared > fRadius * fRadius)
        return kContinue;

    float fHeading = 0.0f;
    if (fDistanceSquared != 0.0f)
        fHeading = -atan2f(fY, fX) - fPlayerHeading;
    FUN_140a31640(kIndicators, pProjectile->IsLiveGrenade() ? EIT_Grenade : EIT_Explosive, fDistanceSquared, fHeading);
    return kContinue;
}
}   // namespace f4m_140a30ef0
