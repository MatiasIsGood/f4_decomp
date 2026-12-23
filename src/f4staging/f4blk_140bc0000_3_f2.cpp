// src/f4staging/f4blk_140bc0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140bc3910
namespace f4m_140bc3910 {
class BSInputDeviceManager {
public:
    char pad[0x33];
    bool bGamepadFlagA;
    bool bGamepadFlagB;
};
class BSAudio;
class BSAudioManager {
public:
    void SetMasterVolume(float afNewVol);
};
class BSISoundCategory;
class BSSoundCategoryHandle {
public:
    void SetVolume(float afVolume);
    unsigned long long h;
};
class TESForm {
public:
    static TESForm *GetFormByNumericID(unsigned int aiSearchID);
    char pad[0x1a];
    unsigned char formType;
    char pad2[0x30 - 0x1b];
    char category[8];
};
enum DifficultyLevel { DL_0 };
class PlayerCharacter {
public:
    DifficultyLevel ConstrainDifficultyLevel(DifficultyLevel aDifficulty) const;
};
namespace SettingHandlerMap { void SettingUpdated(const Setting &arSetting); }
namespace Rumble { void SetRumble(bool abOn); }
namespace SendHUDMessage { void UpdateHUDOpacity(); }
class TES { public: static void InitFadeOutMultipliers(); };
class BGSGrassManager { public: void UpdateGrassRadius(); };
void UpdateMeshLODFadeSettings();
namespace BSAudioUtil { float AudioSliderToVolume(float f); }
namespace TESAudio { SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting(); }
extern bool FUN_141b2bf70(BSInputDeviceManager const *self);
extern BSAudio &FUN_141ac9a70();
extern void FUN_141aee0e0(BSSoundCategoryHandle *self, BSISoundCategory *p);
extern void FUN_140a09d40(long long a);
extern void FUN_1412b34a0(void *o, bool b);
extern void FUN_1412b3480(void *o, bool b);

extern BSInputDeviceManager *DAT_145a5f668;
extern PlayerCharacter *DAT_145aa4388;
extern BGSGrassManager *DAT_1458d0a98;
extern void *DAT_1458d0ae0;
extern bool DAT_143846340;

extern SettingT<INIPrefSettingCollection> bInvertYValues_G;
extern SettingT<INIPrefSettingCollection> DAT_14379a6b8;
extern SettingT<INIPrefSettingCollection> DAT_14379a6e8;
extern SettingT<INIPrefSettingCollection> bGamePadRumble_G;
extern SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers;
extern SettingT<INIPrefSettingCollection> bSaveOnRest;
extern SettingT<INIPrefSettingCollection> bSaveOnWait;
extern SettingT<INIPrefSettingCollection> bSaveOnTravel;
extern SettingT<INIPrefSettingCollection> fAutosaveEveryXMins;
extern SettingT<INIPrefSettingCollection> bSaveOnPause;
extern SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled;
extern SettingT<INIPrefSettingCollection> DAT_143782620;
extern SettingT<INIPrefSettingCollection> DAT_143806730;
extern SettingT<INIPrefSettingCollection> DAT_143806748;
extern SettingT<INIPrefSettingCollection> DAT_143806760;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorR;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorG;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorB;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorR;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorG;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorB;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultActors;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultItems;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects;
extern SettingT<INIPrefSettingCollection> fMeshLODFadeScalar;
extern SettingT<INIPrefSettingCollection> DAT_1436d8b60;
extern SettingT<INIPrefSettingCollection> DAT_143782758;
extern SettingT<INIPrefSettingCollection> bDialogueCameraEnable;
extern float DAT_1437827c0, DAT_1437827a8, DAT_143782790, DAT_143782778;
extern float DAT_1437826e8, DAT_1437826d0, DAT_1437826b8, DAT_1437826a0;
extern float DAT_143782658, DAT_143782640, DAT_143782688, DAT_143782670;
extern float DAT_1436d8b20, DAT_1436d8b08, DAT_1436d8b68;
extern float DAT_1436d4d50, DAT_1436d4d68, DAT_1436d4d80, DAT_1438c4f48;
extern float DAT_1438ca2c8, DAT_1438ca310, DAT_1438ca2e0, DAT_1438ca328, DAT_1438ca2f8, DAT_1438ca340;
extern float DAT_1438ca440, DAT_1438ca458, DAT_1438ca470;
extern float DAT_143782628, DAT_14379a6c0, DAT_14379a6f0, DAT_143789d08;
extern int DAT_143806738, DAT_143806750, DAT_143806768;
extern bool DAT_14379a678, DAT_14379a660, DAT_1437825b0, DAT_1437825c8, DAT_1437825e0, DAT_1437825f8, DAT_143782610, DAT_14378e510, DAT_143782760, DAT_143796150;

class GameMenuBase { public: virtual ~GameMenuBase(); char base[0x1f0]; };
class StartMenuBase : public GameMenuBase {
public:
    DifficultyLevel CurrentDisplayDifficultyLevel;
    bool difficultyEngaged;
protected:
    void OnSettingsValueChange(unsigned int auiSettingID, double adNewValue);
};

// src: PC_PDB_2019 0x140bc3910
void StartMenuBase::OnSettingsValueChange(unsigned int auiSettingID, double adNewValue) {
    switch (auiSettingID) {
    case 1:
        { bool b = adNewValue == 1.0; DAT_14379a678 = b; }
        SettingHandlerMap::SettingUpdated(bInvertYValues_G);
        break;
    case 2: {
        if (FUN_141b2bf70(DAT_145a5f668)) {
            DAT_14379a6c0 = (DAT_1437827c0 - DAT_1437827a8) * (float)adNewValue + DAT_1437827a8;
            SettingHandlerMap::SettingUpdated(DAT_14379a6b8);
        } else {
            DAT_14379a6f0 = (DAT_143782790 - DAT_143782778) * (float)adNewValue + DAT_143782778;
            SettingHandlerMap::SettingUpdated(DAT_14379a6e8);
        }
        break;
    }
    case 3:
        { bool b = adNewValue == 1.0; DAT_14379a660 = b; }
        SettingHandlerMap::SettingUpdated(bGamePadRumble_G);
        if (DAT_143846340 && DAT_14379a660) Rumble::SetRumble(true);
        else Rumble::SetRumble(false);
        break;
    case 4: {
        bool b = adNewValue == 1.0;
        BSInputDeviceManager *m = DAT_145a5f668;
        m->bGamepadFlagA = b;
        m->bGamepadFlagB = true;
        if (adNewValue == 1.0) Rumble::SetRumble(DAT_14379a660);
        else Rumble::SetRumble(false);
        break;
    }
    case 0:
        CurrentDisplayDifficultyLevel = DAT_145aa4388->ConstrainDifficultyLevel((DifficultyLevel)(int)adNewValue);
        if (!difficultyEngaged) difficultyEngaged = true;
        break;
    case 18:
        { bool b = adNewValue == 1.0; DAT_1437825b0 = b; }
        SettingHandlerMap::SettingUpdated(bShowFloatingQuestMarkers);
        break;
    case 19:
        FUN_140a09d40((long long)adNewValue);
        break;
    case 5:
        { bool b = adNewValue == 1.0; DAT_1437825c8 = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnRest);
        break;
    case 6:
        { bool b = adNewValue == 1.0; DAT_1437825e0 = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnWait);
        break;
    case 7:
        { bool b = adNewValue == 1.0; DAT_1437825f8 = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnTravel);
        break;
    case 8:
        if (adNewValue == 0.0) DAT_143789d08 = 5.0f;
        else if (adNewValue == 1.0) DAT_143789d08 = 10.0f;
        else if (adNewValue == 2.0) DAT_143789d08 = 15.0f;
        else if (adNewValue == 3.0) DAT_143789d08 = 30.0f;
        else if (adNewValue == 4.0) DAT_143789d08 = 45.0f;
        else if (adNewValue == 5.0) DAT_143789d08 = 60.0f;
        else goto skip8;
        SettingHandlerMap::SettingUpdated(fAutosaveEveryXMins);
    skip8:
        DAT_143782610 = adNewValue < 6.0;
        SettingHandlerMap::SettingUpdated(bSaveOnPause);
        break;
    case 9:
        { bool b = adNewValue == 1.0; DAT_14378e510 = b; }
        SettingHandlerMap::SettingUpdated(bPipboyCompanionEnabled);
        break;
    case 20:
        DAT_143782628 = (float)adNewValue;
        SettingHandlerMap::SettingUpdated(DAT_143782620);
        SendHUDMessage::UpdateHUDOpacity();
        break;
    case 21: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_143806738 = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(DAT_143806730);
        DAT_1438ca2c8 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorR);
        DAT_1438ca310 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorR);
        break;
    }
    case 22: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_143806750 = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(DAT_143806748);
        DAT_1438ca2e0 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorG);
        DAT_1438ca328 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorG);
        break;
    }
    case 23: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_143806768 = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(DAT_143806760);
        DAT_1438ca2f8 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorB);
        DAT_1438ca340 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorB);
        break;
    }
    case 24: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_1438ca440 = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorR);
        break;
    }
    case 25: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_1438ca458 = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorG);
        break;
    }
    case 26: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_1438ca470 = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorB);
        break;
    }
    case 10:
        DAT_1436d4d50 = (DAT_1437826e8 - DAT_1437826d0) * (float)adNewValue + DAT_1437826d0;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultActors);
        TES::InitFadeOutMultipliers();
        break;
    case 11:
        DAT_1436d4d68 = (DAT_1437826b8 - DAT_1437826a0) * (float)adNewValue + DAT_1437826a0;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultItems);
        TES::InitFadeOutMultipliers();
        break;
    case 12: {
        float f = (float)adNewValue;
        DAT_1436d4d80 = (DAT_143782658 - DAT_143782640) * f + DAT_143782640;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultObjects);
        TES::InitFadeOutMultipliers();
        DAT_1438c4f48 = (DAT_143782688 - DAT_143782670) * f + DAT_143782670;
        SettingHandlerMap::SettingUpdated(fMeshLODFadeScalar);
        UpdateMeshLODFadeSettings();
        break;
    }
    case 13:
        DAT_1436d8b68 = (DAT_1436d8b20 - DAT_1436d8b08) * (float)adNewValue + DAT_1436d8b08;
        SettingHandlerMap::SettingUpdated(DAT_1436d8b60);
        DAT_1458d0a98->UpdateGrassRadius();
        break;
    case 14:
        { bool b = adNewValue == 1.0; DAT_143782760 = b; }
        SettingHandlerMap::SettingUpdated(DAT_143782758);
        break;
    case 15:
        { bool b = adNewValue == 1.0; DAT_143796150 = b; }
        SettingHandlerMap::SettingUpdated(bDialogueCameraEnable);
        break;
    case 16:
        FUN_1412b34a0(DAT_1458d0ae0, adNewValue == 1.0);
        break;
    case 17:
        FUN_1412b3480(DAT_1458d0ae0, adNewValue == 1.0);
        break;
    case 27: {
        float vol = BSAudioUtil::AudioSliderToVolume((float)adNewValue);
        ((BSAudioManager *)&FUN_141ac9a70())->SetMasterVolume(vol);
        TESAudio::QMasterAudioVolumeSetting().uValue.f = vol;
        break;
    }
    default: {
        TESForm *form = TESForm::GetFormByNumericID(auiSettingID);
        if (form && form->formType == 0x86) {
            BSSoundCategoryHandle h;
            FUN_141aee0e0(&h, (BSISoundCategory *)form->category);
            h.SetVolume(BSAudioUtil::AudioSliderToVolume((float)adNewValue));
        }
        break;
    }
    }
}
}   // namespace f4m_140bc3910
