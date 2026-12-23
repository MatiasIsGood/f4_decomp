// src/f4staging/f4blk_140bb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140bbd0e0
namespace f4m_140bbd0e0 {
extern void* DAT_145aa4278;
void FUN_140d3b5c0(void*);

void FUN_140bbd0e0()
{
    FUN_140d3b5c0(DAT_145aa4278);
}
}   // namespace f4m_140bbd0e0

// @f4 0x140bbd100
namespace f4m_140bbd100 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);

class BSInputDeviceManager
{
public:
    void ProcessGamepadEnabledChange();
};
extern BSInputDeviceManager* DAT_145a5f668;   // BSInputDeviceManager::pInstance

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, uint64_t aArgCount, bool abIsDisplayObject);
    };

    enum { VTC_TypeMask = 0x8F, VT_DisplayObject = 0x0A };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* apName)
    {
        return pObjectInterface->Invoke(mValue, 0, apName, 0, 0, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
};
}
}

class GameMenuBase
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void SaveMenuSettings();

    char pad08[0x18];
    Scaleform::GFx::Value menuObj;   // 0x20
};

class StartMenuBase : public GameMenuBase
{
public:
    void SaveSettings();

protected:
    void SaveControls();

    char pad38[0x221 - 0x38];
public:
    bool bControlsChanged;
};

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

struct INIPrefWriter : INIPrefSettingCollection
{
    void WriteAll() { WriteSettings(); }
};

// SettingCollection::WriteSettingsToFile (0x140551a40), inlined here by the whole-program optimizer.
static void WriteSettingsToFile(INIPrefSettingCollection* apCollection, const char* apFile)
{
    if (apFile)
    {
        if (apFile != apCollection->pSettingFile)
            strcpy_s(apCollection->pSettingFile, 0x104, apFile);
    }
    else
        apCollection->pSettingFile[0] = 0;
    if (apCollection->Open(true))
    {
        static_cast<INIPrefWriter*>(apCollection)->WriteAll();
        apCollection->Close();
    }
}

extern const char DAT_142d21618[];   // "onSettingsSaved"

// src: PC_PDB_2019 0x140bbd100
void StartMenuBase::SaveSettings()
{
    DAT_145a5f668->ProcessGamepadEnabledChange();
    SaveMenuSettings();
    WriteSettingsToFile(INIPrefAccess::Get(), INIPrefAccess::Get()->pSettingFile);
    if (bControlsChanged)
        SaveControls();
    menuObj.Invoke(DAT_142d21618);
}
}   // namespace f4m_140bbd100

// @f4 0x140bbd1e0
namespace f4m_140bbd1e0 {
enum DifficultyLevel : int;

class PlayerCharacter {
public:
    DifficultyLevel GetDifficultyLevel() const;
};

extern PlayerCharacter* DAT_145aa4388;

class StartMenuBase {
protected:
    DifficultyLevel GetMenuDifficultyLevel();

private:
    struct CachedDifficulty {
        DifficultyLevel value;
        bool valid;

        void Set(DifficultyLevel level)
        {
            if (valid) {
                value = level;
            } else {
                value = level;
                valid = true;
            }
        }
    };

    char unknown00[0x1f8];
    CachedDifficulty menuDifficulty;
};

// src: PC_PDB_2019 0x140bbd1e0
DifficultyLevel StartMenuBase::GetMenuDifficultyLevel()
{
    if (!menuDifficulty.valid)
        menuDifficulty.Set(DAT_145aa4388->GetDifficultyLevel());
    return menuDifficulty.value;
}
}   // namespace f4m_140bbd1e0

// @f4 0x140bbd240
namespace f4m_140bbd240 {
struct MenuColorTarget;
extern const float DAT_143848c20[3];
extern uint32_t DAT_145a68afc;  // Menu movie data version.

void FUN_1420f1d90(MenuColorTarget* target, unsigned color, float amount);
void FUN_1420f1de0(MenuColorTarget* target, const float* rgb, float amount);
void FUN_1420f1c20(MenuColorTarget* target, unsigned mode, float amount);

struct PauseMenu {
    uint8_t unknown00[0x90];
    MenuColorTarget* primaryTarget;
    uint8_t unknown98[0x48];
    MenuColorTarget* mainPanel;
    MenuColorTarget* versionText;
    MenuColorTarget* mainPanelBackground;
    MenuColorTarget* loadPanelBackground;
    MenuColorTarget* loadPanelBrackets;
    MenuColorTarget* saveList;
    MenuColorTarget* playerInfo;
    MenuColorTarget* confirmText;
    MenuColorTarget* levelText;
    MenuColorTarget* saveTime;
    MenuColorTarget* locationText;
    MenuColorTarget* levelMeter;
    MenuColorTarget* modsLoaded;
    MenuColorTarget* settingsPanel;
    MenuColorTarget* optionsList;
    MenuColorTarget* dlcPanel;
    MenuColorTarget* spinner;
    MenuColorTarget* colorReference;
    MenuColorTarget* splashScreenText;
    MenuColorTarget* controlsPanel;
    MenuColorTarget* unknown180;
    MenuColorTarget* helpBackground;
    MenuColorTarget* gamerTag;
    MenuColorTarget* gamerTagText;
    MenuColorTarget* gamerIcon;
    MenuColorTarget* bethesdaLogo;
    MenuColorTarget* characterSelectList;
    MenuColorTarget* remapPrompt;
    MenuColorTarget* guideText;
    MenuColorTarget* blackLoading;
    MenuColorTarget* modManager;
    MenuColorTarget* dlcImageSizer;
    MenuColorTarget* dlcPanelBrackets;
    MenuColorTarget* loginHolder;
    MenuColorTarget* messageOfTheDay;

    void UpdateTargetColors();
};

// src: PauseMenu RTTI and the movie clip names bound during menu initialization.
void PauseMenu::UpdateTargetColors() {
    FUN_1420f1d90(mainPanel, 3, 1.0f);
    FUN_1420f1d90(versionText, 3, 1.0f);
    FUN_1420f1d90(loadPanelBrackets, 3, 1.0f);
    FUN_1420f1d90(saveList, 3, 1.0f);
    FUN_1420f1d90(playerInfo, 3, 1.0f);
    FUN_1420f1d90(confirmText, 3, 1.0f);
    FUN_1420f1d90(levelText, 3, 1.0f);
    FUN_1420f1d90(saveTime, 3, 1.0f);
    FUN_1420f1d90(locationText, 3, 1.0f);
    FUN_1420f1d90(levelMeter, 3, 1.0f);
    FUN_1420f1d90(settingsPanel, 3, 1.0f);
    FUN_1420f1d90(optionsList, 3, 1.0f);
    FUN_1420f1d90(spinner, 3, 1.0f);
    FUN_1420f1d90(colorReference, 3, 1.0f);
    FUN_1420f1d90(splashScreenText, 3, 1.0f);
    FUN_1420f1d90(controlsPanel, 3, 1.0f);
    FUN_1420f1d90(primaryTarget, 3, 1.0f);
    FUN_1420f1d90(gamerTag, 3, 1.0f);
    FUN_1420f1de0(gamerIcon, DAT_143848c20, 1.0f);
    FUN_1420f1d90(bethesdaLogo, 3, 1.0f);
    FUN_1420f1d90(characterSelectList, 3, 1.0f);
    FUN_1420f1d90(remapPrompt, 3, 1.0f);
    FUN_1420f1d90(guideText, 3, 1.0f);
    FUN_1420f1de0(blackLoading, DAT_143848c20, 1.0f);
    FUN_1420f1de0(loginHolder, DAT_143848c20, 1.0f);
    FUN_1420f1d90(messageOfTheDay, 3, 1.0f);

    if (DAT_145a68afc >= 4) {
        FUN_1420f1de0(dlcImageSizer, DAT_143848c20, 1.0f);
        FUN_1420f1d90(dlcPanelBrackets, 3, 1.0f);
    }
    FUN_1420f1c20(loadPanelBackground, 2, 1.0f);
    if (DAT_145a68afc >= 2)
        FUN_1420f1d90(dlcPanel, 3, 1.0f);
    if (DAT_145a68afc >= 3)
        FUN_1420f1de0(modManager, DAT_143848c20, 1.0f);
    if (DAT_145a68afc >= 7)
        FUN_1420f1d90(modsLoaded, 3, 1.0f);
}
}   // namespace f4m_140bbd240
