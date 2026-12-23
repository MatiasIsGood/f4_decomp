// src/f4staging/f4blk_140c60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x140c67c60
namespace f4m_140c67c60 {
class BGSProjectile;

class EffectSetting
{
public:
    char pad000[0xE0];
    BGSProjectile* projectileBase;  // E0
    char pad0E8[0xF4 - 0xE8];
    int32_t delivery;  // F4
};

class EffectItem
{
public:
    float magnitude;               // 00
    uint32_t area;                 // 04
    uint32_t duration;             // 08
    EffectSetting* effectSetting;  // 10
};

class bhkPickData
{
public:
    bool HasHit() const;

    char pad000[0xAC];
    uint32_t collisionFilterInfo;  // AC
    char pad0B0[0xDE - 0xB0];
    bool ignoreHit;  // DE
};

class MagicCaster
{
protected:
    static bool TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pickData);
};

// src: PC_PDB_2019 0x140c67c60
bool MagicCaster::TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pickData)
{
    const EffectSetting* setting = effect.effectSetting;
    if (setting->delivery == 4 && setting->projectileBase) {
        if (pickData.ignoreHit || !pickData.HasHit()) {
            return false;
        }
        int32_t layer = pickData.collisionFilterInfo & 0x7F;
        switch (layer) {
        case 17:
        case 13:
        case 1:
            return true;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140c67c60

// @f4 0x140c67cd0
namespace f4m_140c67cd0 {
// Adjusts an active effect, when there is one, with a value and an option.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void FUN_140c4e780(float value, bool option);   // adjusts the effect
};

// src: RTTI (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    void FUN_140c67cd0(ActiveEffect* effect, float value, bool option);
};

void MagicCaster::FUN_140c67cd0(ActiveEffect* effect, float value, bool option)
{
    if (effect)
        effect->FUN_140c4e780(value, option);
}
}   // namespace f4m_140c67cd0

// @f4 0x140c67cf0
namespace f4m_140c67cf0 {
// Plays a caster's release sounds for a spell and sends the casting detection event: a concentration spell plays its
// cast loop, and the release too when the player casts it; any other spell plays its release.
// Paired with the matched Skyrim SE source of the same function (skyrim_decomp, CC0); Fallout 4's body differs and
// is written from the game's code.


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enum and enumerator names)
namespace MagicSystem
{
    enum CastingType
    {
        CONSTANT_EFFECT = 0,
        FIRE_AND_FORGET = 1,
        CONCENTRATION = 2
    };

    enum SoundID
    {
        ESSID_DRAWSHEATHE_LPM = 0,
        ESSID_CHARGE = 1,
        ESSID_READY_LOOP = 2,
        ESSID_RELEASE = 3,
        ESSID_CAST_LOOP = 4,
        ESSID_HIT = 5
    };
}

extern TESObjectREFR* DAT_1459d6fd0;  // the player's reference

// src: RTTI (MagicItem); slots 01-68 named by their offset, GetCastingType (69) from the PDB
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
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
    virtual MagicSystem::CastingType GetCastingType() const = 0;  // src: PDB 1.10.155 (function name)
};

// src: RTTI (MagicCaster); slots 01-0C named by their offset, GetCasterAsActor (0D) from the PDB
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual Actor* GetCasterAsActor() const;  // src: PDB 1.10.155 (function name)

    void FUN_140c66a70(MagicSystem::SoundID sound);  // MagicCaster::PlaySound (src: PDB 1.10.155)
    void FUN_140c66e70(MagicItem* spell);            // MagicCaster::SendCastingDetectionEvent (src: PDB 1.10.155)

    void PlayReleaseSound(MagicItem* spell);
};

// src: PDB 1.10.155 (function name)
void MagicCaster::PlayReleaseSound(MagicItem* spell)
{
    bool playRelease = true;
    if (spell->GetCastingType() == MagicSystem::CONCENTRATION) {
        FUN_140c66a70(MagicSystem::ESSID_CAST_LOOP);
        Actor* caster = GetCasterAsActor();
        playRelease = caster && caster == DAT_1459d6fd0;
    }
    if (playRelease) {
        FUN_140c66a70(MagicSystem::ESSID_RELEASE);
    }
    FUN_140c66e70(spell);
}
}   // namespace f4m_140c67cf0
