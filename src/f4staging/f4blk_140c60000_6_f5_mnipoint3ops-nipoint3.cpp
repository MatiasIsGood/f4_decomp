// src/f4staging/f4blk_140c60000_6_f5_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140c66e70
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140c66e70 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class TESForm {};
class TESObjectREFR : public TESForm {};
class Actor;
class AIProcess {
public:
    void SetActorsDetectionEvent(Actor* actor, const NiPoint3& position, int level, TESObjectREFR* source);
};
class Actor : public TESObjectREFR {
public:
    void SetActionSoundValue(int level);

private:
    char referenceData[0xd0];

public:
    NiPoint3 position;

private:
    char actorData[0x224];

public:
    AIProcess* currentProcess;
};

enum SOUND_LEVEL { kLoud, kNormal, kSilent, kVeryLoud, kQuiet };
class EffectSetting {
    char effectData[0x160];

public:
    SOUND_LEVEL castingSoundLevel;
};
class MagicItem : public TESForm {
public:
    EffectSetting* GetAVEffect();
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};
class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModSpellCastingSound = 0x37 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};
class AiFormulas {
public:
    static int GetSoundLevelValue(SOUND_LEVEL level, float scale);
};
class MagicCaster {
public:
    void SendCastingDetectionEvent(MagicItem* spell);

private:
    typedef Actor* (*GetCasterActorFn)(MagicCaster*);
    struct VTable {
        void* precedingFunctions[13];
        GetCasterActorFn getCasterActor;
    };
    const VTable* vtable;
    Actor* GetCasterAsActor() { return vtable->getCasterActor(this); }
};

// src: PC_PDB_2019 0x140c66e70
void MagicCaster::SendCastingDetectionEvent(MagicItem* spell)
{
    Actor* caster = GetCasterAsActor();
    if (spell && caster && caster->currentProcess) {
        float soundScale = 1.0f;
        BGSObjectInstance instance(spell, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModSpellCastingSound, caster, &instance, &soundScale);
        if (soundScale != 0.0f) {
            EffectSetting* effect = spell->GetAVEffect();
            if (effect) {
                const int level = AiFormulas::GetSoundLevelValue(effect->castingSoundLevel, 1.0f);
                caster->currentProcess->SetActorsDetectionEvent(caster, caster->position, level, caster);
                caster->SetActionSoundValue(level);
            }
        }
    }
}
}   // namespace f4m_140c66e70
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
