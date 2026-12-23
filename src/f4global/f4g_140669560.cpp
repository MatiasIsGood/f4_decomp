#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;

extern SettingT<GameSettingCollection> DAT_143733360;   // fBlinkDownTime
extern SettingT<GameSettingCollection> DAT_143733378;   // fBlinkUpTime
extern SettingT<GameSettingCollection> DAT_143733390;   // fBlinkDelayMin
extern SettingT<GameSettingCollection> DAT_1437333a8;   // fBlinkDelayMax
extern bool DAT_14373300c;   // blinking is possible with the present settings
extern float DAT_1459de790;   // the speed that goes with fBlinkDownTime

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlinkDownTime)
void OnBlinkDownTimeChanged(const Setting& setting)
{
    const float time = setting.Float();
    DAT_1459de790 = time > 0.001f ? 1.0f / time : 0.0f;
    DAT_14373300c = DAT_143733360.Float() > 0.0f && DAT_143733378.Float() > 0.0f &&
        DAT_143733390.Float() > 0.0f && DAT_1437333a8.Float() >= DAT_143733390.Float();
}
