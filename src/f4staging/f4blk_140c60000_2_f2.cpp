// src/f4staging/f4blk_140c60000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c62ef0
namespace f4m_140c62ef0 {
class TESBoundObject;
class BGSProjectile {
public:
    static float GetRelaunchInterval(const BGSProjectile* apProjectile);
};

namespace MagicSystem {
enum SoundID { SOUND_DRAW = 0, SOUND_CHARGE = 1, SOUND_READY = 2, SOUND_RELEASE = 3 };
enum CastingType { CONSTANT_EFFECT = 0, FIRE_AND_FORGET = 1, CONCENTRATION = 2 };
enum Delivery { SELF = 0, TOUCH = 1, AIMED = 2 };
}

class MagicItem {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void VUnk065();
    virtual void VUnk066();
    virtual void VUnk067();
    virtual void VUnk068();
    virtual void VUnk069();
    virtual void VUnk070();
    virtual void VUnk071();
    virtual void VUnk072();
    virtual void VUnk073();
    virtual void VUnk074();
    virtual void VUnk075();
    virtual void VUnk076();
    virtual void VUnk077();
    virtual void VUnk078();
    virtual void VUnk079();
    virtual void VUnk080();
    virtual void VUnk081();
    virtual void VUnk082();
    virtual void VUnk083();
    virtual void VUnk084();
    virtual void VUnk085();
    virtual void VUnk086();
    virtual void VUnk087();
    virtual void VUnk088();
    virtual void VUnk089();
    virtual void VUnk090();
    virtual void VUnk091();
    virtual void VUnk092();
    virtual void VUnk093();
    virtual void VUnk094();
    virtual void VUnk095();
    virtual void VUnk096();
    virtual void VUnk097();
    virtual void VUnk098();
    virtual void VUnk099();
    virtual void VUnk100();
    virtual void VUnk101();
    virtual void VUnk102();
    virtual void VUnk103();
    virtual void VUnk104();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void VUnk106();
    virtual MagicSystem::Delivery GetDelivery() const;
    virtual void VUnk108();
    virtual float GetMaxConcentrationTime() const;
};

class MagicCaster {
public:
    enum State { STATE_NONE = 0, STATE_START = 1, STATE_CHARGING = 2, STATE_READY = 3, STATE_RELEASE = 4, STATE_STOP = 5, STATE_CONCENTRATING = 6 };

    virtual void VCaster000();
    virtual void VCaster001();
    virtual void VCaster002();
    virtual void VCaster003();
    virtual void VCaster004();
    virtual void VCaster005();
    virtual void SpellChargeComplete();
    virtual void Update(float afDelta);

    bool ReleaseCast(TESBoundObject* apSource, bool abFromLoop);
    void InterruptCast(bool abRefund);
    void PlaySound(MagicSystem::SoundID aeSound);
    void SendCastingDetectionEvent(MagicItem* apSpell);
    void SetNextTargetUpdate();

    uint64_t hSounds08;
    uint64_t hSounds10;
    uint64_t hSounds18;
    uint32_t hDesiredTarget;     // 20
    MagicItem* pCurrentSpell;    // 28
    State eState;                // 30
    float fCastingTimer;         // 34
    float fCurrentSpellCost;     // 38
    float fMagnitudeOverride;    // 3c
    float fNextTargetUpdate;     // 40
    float fProjectileTimer;      // 44

protected:
    BGSProjectile* FireProjectileFromSource();
};

// src: PC_PDB_2019 0x140c62ef0
void MagicCaster::Update(float afDelta) {
    switch (eState) {
    case STATE_CHARGING:
        fCastingTimer -= afDelta;
        if (fCastingTimer <= 0.0f) {
            eState = STATE_READY;
            fCastingTimer = 0.0f;
            fNextTargetUpdate = 0.0f;
            SpellChargeComplete();
            if (eState == STATE_READY)
                PlaySound(MagicSystem::SOUND_READY);
        }
        break;
    case STATE_CONCENTRATING: {
        MagicItem* pSpell = pCurrentSpell;
        if (pSpell) {
            fCastingTimer += afDelta;
            if (pSpell->GetCastingType() == MagicSystem::CONCENTRATION) {
                if (pSpell->GetDelivery() == MagicSystem::AIMED) {
                    fProjectileTimer -= afDelta;
                    if (fProjectileTimer <= 0.0f) {
                        fProjectileTimer = BGSProjectile::GetRelaunchInterval(FireProjectileFromSource());
                        SendCastingDetectionEvent(pSpell);
                    }
                }
                float fMaxTime = pSpell->GetMaxConcentrationTime();
                if (fMaxTime > 0.0f && fMaxTime < fCastingTimer) {
                    InterruptCast(false);
                } else if (fCastingTimer >= fNextTargetUpdate) {
                    ReleaseCast(0, true);
                    SetNextTargetUpdate();
                }
            }
        }
        break;
    }
    }
}
}   // namespace f4m_140c62ef0
