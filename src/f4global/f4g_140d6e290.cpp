#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

class ExtraDataList;
class TESObjectCELL;
class TESNPC;
class TES;
class Actor;
struct OBJ_REFR {
    char positionAndRotation[32];
    TESBoundObject* pObjectReference;
    char alignment[8];
};
class TESObjectREFR : public TESForm {
public:
    char referenceBases[152];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
};
class TESBoundObject : public TESForm {};
class CreatureSounds;
class TESNPC : public TESBoundObject {
public:
    const CreatureSounds* GetEffectiveCreatureSounds() const;
};
class Actor : public TESObjectREFR {};
class NiAVObject {
public:
    char localAndParent[112];
    struct WorldTransform {
        float m_Rotate[3][4];
        NiPoint3 m_Translate;
        float m_fScale;
    } m_kWorld;
};
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
class BSSoundHandle {
public:
    unsigned iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
struct BGSAwakeSoundData {
    BSSoundHandle hSound;
    unsigned uiSoundFormID;
    float fVolume;
    unsigned eState;
    BGSAwakeSoundData() : uiSoundFormID(0), fVolume(1.0f), eState(0) {}
};
extern TES* DAT_145aa4288;
extern unsigned short DAT_143792ad8;
extern class NiAVObject * FUN_140405e50(TESObjectREFR const *self);
extern bool FUN_1400f73a0(TES *self, class TESObjectCELL * apCell, bool abIgnorebuffered);
extern bool FUN_140dcd490(class Actor const & arActor, class CreatureSounds const & arCreatureSounds);
extern bool FUN_140dcd3c0(class Actor const & arActor);
extern class BGSKeyword const * FUN_140ca5cc0(class Actor const & arActor, int aeType);
extern class BSFixedString const & FUN_1405a1b40();
extern class BGSSoundDescriptorForm const * FUN_1405a1ae0(CreatureSounds const *self, class BSFixedString const & arTag, class BGSKeyword const * apFilterKeyword);
extern bool FUN_14008b4f0(ExtraDataList const *self, struct BGSAwakeSoundData & arData);
extern bool FUN_141ac8a60(BSSoundHandle *self, unsigned short ausMilliseconds);
extern unsigned int FUN_141ac81f0(BSSoundHandle const *self);
extern class BSAudio & FUN_141ac9a70();
extern float FUN_141accf10(BSAudioManager const *self, class NiPoint3 const & arEmitterPosition);
extern bool FUN_141aca5d0(BSAudioManager *self, class BSSoundHandle & arHandle, class BSISoundDescriptor const & arDescriptor, float afDistance, unsigned int auiUsageFlags, void * apData);
extern void FUN_141ac8720(BSSoundHandle *self, class NiAVObject * apObj);
extern bool FUN_141ac8450(BSSoundHandle *self, float aiNewVolume);
extern bool FUN_141ac8150(BSSoundHandle const *self);
extern bool FUN_141ac89f0(BSSoundHandle *self, unsigned short ausMilliseconds);
extern void FUN_1400875f0(ExtraDataList *self, struct BGSAwakeSoundData const * apNewData);

namespace ActorSounds {
    void UpdateAwakeSound(Actor& arActor);
}

// src: PC_PDB_2019 0x140d6e290
void ActorSounds::UpdateAwakeSound(Actor& arActor)
{
    const BGSSoundDescriptorForm* descriptor = 0;
    unsigned descriptorID = 0;
    NiAVObject* object = FUN_140405e50(&arActor);
    if (object && FUN_1400f73a0(DAT_145aa4288, arActor.pParentCell, true)) {
        const TESNPC* base = static_cast<const TESNPC*>(arActor.data.pObjectReference);
        if (base) {
            const CreatureSounds* sounds = base->GetEffectiveCreatureSounds();
            if (sounds && !FUN_140dcd490(arActor, *sounds) && !FUN_140dcd3c0(arActor)) {
                const BGSKeyword* filter = FUN_140ca5cc0(arActor, 7);
                descriptor = FUN_1405a1ae0(sounds, FUN_1405a1b40(), filter);
                descriptorID = descriptor ? descriptor->iFormID : 0;
            }
        }
    }

    BGSAwakeSoundData localData;
    bool hadSound = FUN_14008b4f0(arActor.spExtraList, localData);
    if (!descriptor && !hadSound)
        return;
    bool stopped = localData.eState != 0;
    if (hadSound && (localData.uiSoundFormID != descriptorID || !descriptor || stopped)) {
        FUN_141ac8a60(&localData.hSound, DAT_143792ad8);
        localData.hSound.iSoundID = ~0u;
        localData.hSound.bAssumeSuccess = false;
        localData.hSound.eState = 0;
        localData.uiSoundFormID = 0;
    }
    if (descriptor) {
        if (!stopped) {
            if (localData.uiSoundFormID != descriptorID || !static_cast<unsigned char>(FUN_141ac81f0(&localData.hSound))) {
                float distance = FUN_141accf10(&FUN_141ac9a70(), object->m_kWorld.m_Translate);
                FUN_141aca5d0(&FUN_141ac9a70(), localData.hSound, *descriptor, distance, 0, 0);
                FUN_141ac8720(&localData.hSound, object);
                localData.uiSoundFormID = descriptorID;
            }
            FUN_141ac8450(&localData.hSound, localData.fVolume);
            if (!FUN_141ac8150(&localData.hSound))
                FUN_141ac89f0(&localData.hSound, DAT_143792ad8);
        }
        if (!(localData.fVolume >= 1.0f) || localData.eState)
            arActor.AddChange(0x80000000);
    }
    FUN_1400875f0(arActor.spExtraList, &localData);
}
