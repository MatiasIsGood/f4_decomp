// src/f4staging/f4blk_1409d0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x1409d06a0
namespace f4m_1409d06a0 {
// addr: 0x1409d06a0

class ActorValueInfo_1409d06a0;

class ActorValueOwner_1409d06a0 {
public:
    virtual ~ActorValueOwner_1409d06a0();
    virtual float GetActorValue(const ActorValueInfo_1409d06a0& arInfo) const;
};

class ActorValue_1409d06a0 {
public:
    char pad000[0xa8];
    ActorValueInfo_1409d06a0* pDamageResistance;  // +0xa8
};

class Actor_1409d06a0 {
public:
    char pad000[0x58];
    ActorValueOwner_1409d06a0 kValueOwner;  // +0x58
};

class HitData_1409d06a0 {
public:
    char pad000[0x94];
    float fTotalDamage;  // +0x94
};

class TESObjectARMO_1409d06a0;
class ArmorInstanceData_1409d06a0;

extern ActorValue_1409d06a0& FUN_14006b1f0();
extern float FUN_1409d0500(const HitData_1409d06a0& arHitData, TESObjectARMO_1409d06a0& arArmorObj,
                           const ArmorInstanceData_1409d06a0& arArmorInstance);

extern SettingT<GameSettingCollection> DAT_143758948;
extern SettingT<GameSettingCollection> DAT_143758960;
extern SettingT<GameSettingCollection> DAT_143758978;
extern SettingT<GameSettingCollection> DAT_143758990;
extern SettingT<GameSettingCollection> DAT_1437589a8;
extern SettingT<GameSettingCollection> DAT_1437589c0;
extern SettingT<GameSettingCollection> DAT_1437589d8;

// src: public symbol name, PC_PDB_2019 0x1409d06a0
// CalculateLimbArmorDamage(arHitActor, arHitData, arArmorObj, arArmorInstance)
float FUN_1409d06a0(Actor_1409d06a0& arHitActor, const HitData_1409d06a0& arHitData,
                    TESObjectARMO_1409d06a0& arArmorObj, const ArmorInstanceData_1409d06a0& arArmorInstance) {
    float fArmorResist = FUN_1409d0500(arHitData, arArmorObj, arArmorInstance);
    ActorValueInfo_1409d06a0* pValueInfo = FUN_14006b1f0().pDamageResistance;
    float fResist = arHitActor.kValueOwner.GetActorValue(*pValueInfo) + fArmorResist;

    float fDamage = arHitData.fTotalDamage;
    float fDenom = DAT_143758978.uValue.f * fResist + DAT_143758990.uValue.f;
    if (fDenom == 0.0f)
        fDenom = 1.0f;
    float fReduction =
        1.0f - powf((DAT_143758948.uValue.f * fDamage + DAT_143758960.uValue.f) / fDenom, DAT_1437589a8.uValue.f);
    if (fResist != 0.0f) {
        if (fReduction > DAT_1437589d8.uValue.f)
            fReduction = DAT_1437589d8.uValue.f;
        else if (fReduction < DAT_1437589c0.uValue.f)
            fReduction = DAT_1437589c0.uValue.f;
        return (1.0f - fReduction) * arHitData.fTotalDamage;
    }
    return arHitData.fTotalDamage;
}
}   // namespace f4m_1409d06a0
