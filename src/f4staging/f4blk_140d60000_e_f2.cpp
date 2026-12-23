// src/f4staging/f4blk_140d60000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d6e4c0
namespace f4m_140d6e4c0 {
class BSSoundHandle {
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    BSSoundHandle():iSoundID(~0u),bAssumeSuccess(false),eState(0){}
    bool FadeVolume(float,unsigned short,unsigned short,unsigned short);
};
struct BGSAwakeSoundData {
    enum State { NORMAL=0 };
    BSSoundHandle hSound;
    unsigned int uiSoundFormID;
    float fVolume;
    State eState;

};
class ExtraDataList { public: bool GetCreatureAwakeSound(BGSAwakeSoundData&) const; void SetCreatureAwakeSound(const BGSAwakeSoundData*); };
class TESObjectREFR {
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void AddChange(unsigned int flags);
    unsigned char unknown08[248];
    ExtraDataList* spExtraList;
};
class Actor : public TESObjectREFR {};
namespace ActorSounds { void FadeAwakeSound(Actor&,float,unsigned short); }
extern float DAT_142c48d60;
// src: PC_PDB_2019 0x140d6e4c0
void ActorSounds::FadeAwakeSound(Actor& arActor,float afVolume,unsigned short auiFadeMS) {
    BGSAwakeSoundData data={BSSoundHandle(),0,1.0f,BGSAwakeSoundData::NORMAL};
    if(arActor.spExtraList->GetCreatureAwakeSound(data) || afVolume<1.0f) {
        data.fVolume=afVolume;
        if(afVolume<1.0f) arActor.AddChange(0x80000000u);
        if(data.eState==BGSAwakeSoundData::NORMAL) data.hSound.FadeVolume(afVolume,auiFadeMS,0,0);
        arActor.spExtraList->SetCreatureAwakeSound(&data);
    }
}


}   // namespace f4m_140d6e4c0
