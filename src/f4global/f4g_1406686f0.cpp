#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "Setting.h"

// The blink and lip sync game settings; their names are not in the symbol map. Their values are read as DAT_143733368,
// DAT_143733380, DAT_143733398, DAT_1437333b0 and DAT_143733458 (fBlinkDownTime, fBlinkUpTime, fBlinkDelayMin,
// fBlinkDelayMax and the lip blend-in time, after the handlers below and the uses in 0x140668170 and 0x140667e50).
extern Setting DAT_143733360;
extern Setting DAT_143733378;
extern Setting DAT_143733390;
extern Setting DAT_1437333a8;
extern Setting DAT_143733450;

namespace SettingHandlerMap {
    void InstallSettingHandler(Setting* apSetting, void (*apHandler)(const Setting&));   // 0x141c91bd0
}
void OnBlinkDelayChanged(const Setting& arSetting);   // 0x1406694e0
void OnBlinkDownTimeChanged(const Setting& arSetting);   // 0x140669560
void OnBlinkUpTimeChanged(const Setting& arSetting);   // 0x1406695e0
void OnBlendInTimeChanged(const Setting& arSetting);   // 0x140669660

// Installs the handlers that recompute the blink and lip sync timing when their settings change.
// src: PC_PDB_2019 (the name, as the callers' copies declare it); the handler names are the tree's definitions
void BSFaceGenAnimationData::InitSDM()
{
    SettingHandlerMap::InstallSettingHandler(&DAT_143733360, OnBlinkDownTimeChanged);
    SettingHandlerMap::InstallSettingHandler(&DAT_143733378, OnBlinkUpTimeChanged);
    SettingHandlerMap::InstallSettingHandler(&DAT_143733450, OnBlendInTimeChanged);
    SettingHandlerMap::InstallSettingHandler(&DAT_143733390, OnBlinkDelayChanged);
    SettingHandlerMap::InstallSettingHandler(&DAT_1437333a8, OnBlinkDelayChanged);
}
