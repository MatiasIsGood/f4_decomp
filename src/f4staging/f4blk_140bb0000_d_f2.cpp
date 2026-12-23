// src/f4staging/f4blk_140bb0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140bbd520
namespace f4m_140bbd520 {
// Main menu set-up: loads the "MainMenu" movie, reads its data version, sizes the black loading
// clip on 16:9 screens, binds every child clip and text field, then calls the movie's InitMenu.
// src: strings "MainMenu", "root1.Menu_mc", "InitMenu" in the executable

// A Scaleform value as the menu code uses it (facts only: field offsets and the managed flag).
struct ScaleformValue {
    ScaleformValue() : objectInterface(0), type(0) {}
    ScaleformValue(double v) : objectInterface(0), type(5) { data.number = v; }

    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
    bool IsManaged() const { return (bool)((type >> 6) & 1); }

    void* objectInterface;
    uint32_t type;
    union {
        double number;
        uint32_t uintValue;
        void* object;
    } data;
    void* dataAux;
};

// Scaleform object interface calls (this = the value's object interface).
bool FUN_1420a8060(void* iface, void* data, const char* name, ScaleformValue* out, bool isDisplayObject);
bool FUN_1420d05e0(void* iface, void* data, const char* name, const ScaleformValue* value, bool isDisplayObject);
bool FUN_1420b1d20(void* iface, void* data, ScaleformValue* result, const char* name, const ScaleformValue* args, uint64_t argCount, bool isDisplayObject);
void FUN_1420b9c80(void* iface, ScaleformValue* value, void* data);

static inline bool GetMember(ScaleformValue* obj, const char* name, ScaleformValue* out)
{
    return FUN_1420a8060(obj->objectInterface, obj->data.object, name, out, obj->IsDisplayObject());
}

static inline bool SetMember(ScaleformValue* obj, const char* name, const ScaleformValue& value)
{
    return FUN_1420d05e0(obj->objectInterface, obj->data.object, name, &value, obj->IsDisplayObject());
}

static inline void ReleaseValue(ScaleformValue* v)
{
    if (v->IsManaged())
        FUN_1420b9c80(v->objectInterface, v, v->data.object);
}

static inline void SetNumber(ScaleformValue* obj, const char* name, double number)
{
    ScaleformValue value(number);
    SetMember(obj, name, value);
    ReleaseValue(&value);
}

struct MenuClipArray : BSTArrayHeapAllocator, BSTArrayBase {
    void PushBack(void* clip)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        new ((void**)data + index) void*(clip);
    }
};

extern void* DAT_1458de410;
extern uint32_t DAT_145a68afc;
extern uint32_t DAT_146541f68;
extern uint32_t DAT_146541f6c;
extern const float DAT_142d13540;
extern const float DAT_142c4caf0;
extern const double DAT_142d25fc0;
extern const double DAT_142d25fc8;
extern "C" const char DAT_142c7b714[];
extern "C" const char DAT_142d25a80[];

class MainMenu;

bool FUN_142110ad0(void* manager, MainMenu* menu, void** movie, const char* name, const char* root, int scaleMode, float depth);
void FUN_140b3b300(void* buttonBar, void* movie, const char* root);
void FUN_140bbe220(MainMenu* menu, void* clip);
void FUN_140b326d0(MainMenu* menu, void* buttonBar, const char* name, int count);

void FUN_140b599f0(void** out, ScaleformValue* parent, const char* name);
void FUN_140ba9930(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbf130(void** out, ScaleformValue* parent, const char* name);
void FUN_140b80ff0(void** out, ScaleformValue* parent, const char* name);
void FUN_140b43cc0(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbeb30(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbed70(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbee30(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbecb0(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbebf0(void** out, ScaleformValue* parent, const char* name);
void FUN_140b80e70(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbe530(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbefb0(void** out, ScaleformValue* parent, const char* name);
void FUN_140b80db0(void** out, ScaleformValue* parent, const char* name);
void FUN_140b59930(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbe5f0(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbe770(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbeef0(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbe8f0(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbe9b0(void** out, ScaleformValue* parent, const char* name);
void FUN_140b59870(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbe830(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbea70(void** out, ScaleformValue* parent, const char* name);
void FUN_140b80f30(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbf070(void** out, ScaleformValue* parent, const char* name);
void FUN_140bbe6b0(void** out, ScaleformValue* parent, const char* name);

struct ButtonHintBarHolder {
    void* bar;
    uint8_t unk08[0x50];
};

class MainMenu {
public:
    virtual void Vf00();
    virtual void Vf01();
    virtual void Vf02();
    virtual void Vf03();
    virtual void Vf04();
    virtual void Vf05();
    virtual void Vf06();
    virtual void Vf07();
    virtual void Vf08();
    virtual void Vf09();
    virtual void Vf0A();
    virtual void Vf0B();
    virtual void Vf0C();
    virtual void Vf0D();
    virtual void Vf0E();
    virtual void Vf0F();
    virtual void Vf10();
    virtual void Vf11();
    virtual void Vf12();
    virtual void Vf13();
    virtual void Vf14();
    virtual void Vf15();
    virtual void Vf16();
    virtual void Vf17();
    virtual void OnMenuReady();

    void FUN_140bbd520();

    uint8_t unk08[0x18];
    ScaleformValue menuObj;        // 0x20
    void* uiMovie;                 // 0x40
    uint8_t unk48[0x28];
    MenuClipArray clips;           // 0x70
    ButtonHintBarHolder buttonHintBar; // 0x88
    void* mainPanel;               // 0xe0
    void* versionText;             // 0xe8
    void* mainPanelBackground;     // 0xf0
    void* loadPanelBackground;     // 0xf8
    void* loadPanelBrackets;       // 0x100
    void* saveLoadList;            // 0x108
    void* playerInfoText;          // 0x110
    void* confirmText;             // 0x118
    void* levelText;               // 0x120
    void* saveTimeText;            // 0x128
    void* locationText;            // 0x130
    void* levelMeter;              // 0x138
    void* modsLoadedText;          // 0x140
    void* settingsPanel;           // 0x148
    void* optionsList;             // 0x150
    void* dlcPanel;                // 0x158
    void* spinner;                 // 0x160
    void* colorReference;          // 0x168
    void* splashScreenText;        // 0x170
    void* controlsPanel;           // 0x178
    void* helpPanel;               // 0x180
    void* helpPanelBackground;     // 0x188
    void* gamerTag;                // 0x190
    void* gamerTagText;            // 0x198
    void* gamerIcon;               // 0x1a0
    void* bethesdaLogo;            // 0x1a8
    void* characterSelectList;     // 0x1b0
    void* remapPrompt;             // 0x1b8
    void* guideText;               // 0x1c0
    void* blackLoading;            // 0x1c8
    void* modManager;              // 0x1d0
    void* dlcImageSizer;           // 0x1d8
    void* dlcPanelBrackets;        // 0x1e0
    void* loginHolder;             // 0x1e8
    void* messageOfTheDay;         // 0x1f0
};

void MainMenu::FUN_140bbd520()
{
    if (!FUN_142110ad0(DAT_1458de410, this, &uiMovie, "MainMenu", "root1.Menu_mc", 1, 0.0f))
        return;

    ScaleformValue version;
    bool gotVersion = GetMember(&menuObj, "dataVersion", &version);
    DAT_145a68afc = gotVersion ? version.data.uintValue : DAT_145a68afc;

    float aspect = (float)DAT_146541f68 / (float)DAT_146541f6c;
    if (fabsf(DAT_142d13540 - aspect) <= DAT_142c4caf0) {
        ScaleformValue loading;
        if (GetMember(&menuObj, "BlackLoading_mc", &loading)) {
            SetNumber(&loading, "height", DAT_142d25fc0);
            SetNumber(&loading, DAT_142c7b714, DAT_142d25fc8);
        }
        ReleaseValue(&loading);
    }

    FUN_140b3b300(&buttonHintBar, uiMovie, "root1.Menu_mc");

    FUN_140b599f0(&mainPanel, &menuObj, "MainPanel_mc");
    clips.PushBack(mainPanel);
    FUN_140ba9930(&mainPanelBackground, &menuObj, "MainPanel_mc.MainPanelBackground_mc");
    FUN_140bbe220(this, mainPanelBackground);
    FUN_140bbf130(&versionText, &menuObj, "VersionText_tf");
    clips.PushBack(versionText);
    FUN_140b80ff0(&loadPanelBackground, &menuObj, "BackgroundAndBrackets_mc.LoadPanelBackground_mc");
    FUN_140bbe220(this, loadPanelBackground);
    FUN_140b43cc0(&loadPanelBrackets, &menuObj, "BackgroundAndBrackets_mc.LoadPanelBrackets_mc");
    clips.PushBack(loadPanelBrackets);
    FUN_140bbeb30(&saveLoadList, &menuObj, "SaveLoadHolder_mc.Panel_mc.List_mc");
    clips.PushBack(saveLoadList);
    FUN_140bbed70(&playerInfoText, &menuObj, "SaveLoadHolder_mc.Panel_mc.PlayerInfo_tf");
    clips.PushBack(playerInfoText);
    FUN_140bbee30(&confirmText, &menuObj, "ConfirmPanel_mc.Text_mc.TextPulse_mc.textField");
    clips.PushBack(confirmText);
    FUN_140bbecb0(&levelText, &menuObj, "SaveLoadHolder_mc.Panel_mc.LevelText_tf");
    clips.PushBack(levelText);
    FUN_140bbebf0(&saveTimeText, &menuObj, "SaveLoadHolder_mc.Panel_mc.SaveTime_tf");
    clips.PushBack(saveTimeText);
    FUN_140b80e70(&locationText, &menuObj, "SaveLoadHolder_mc.Panel_mc.LocationText_tf");
    clips.PushBack(locationText);
    FUN_140bbed70(&levelMeter, &menuObj, "SaveLoadHolder_mc.Panel_mc.LevelMeter_mc");
    clips.PushBack(levelMeter);
    if (DAT_145a68afc >= 7) {
        FUN_140bbed70(&modsLoadedText, &menuObj, "SaveLoadHolder_mc.Panel_mc.ModsLoaded_tf");
        clips.PushBack(modsLoadedText);
    }
    FUN_140bbe530(&settingsPanel, &menuObj, "SettingsPanel_mc");
    clips.PushBack(settingsPanel);
    if (DAT_145a68afc >= 2) {
        FUN_140bbefb0(&dlcPanel, &menuObj, "DLCPanel_mc");
        clips.PushBack(dlcPanel);
    }
    FUN_140b80db0(&optionsList, &menuObj, "OptionsPanel_mc.Fader_mc.List_mc");
    clips.PushBack(optionsList);
    FUN_140b59930(&spinner, &menuObj, "Spinner_mc");
    clips.PushBack(spinner);
    FUN_140bbe5f0(&colorReference, &menuObj, "ColorReference_mc");
    clips.PushBack(colorReference);
    FUN_140bbe770(&splashScreenText, &menuObj, "SplashScreenText_tf");
    clips.PushBack(splashScreenText);
    FUN_140bbe530(&controlsPanel, &menuObj, "ControlsPanel_mc");
    clips.PushBack(controlsPanel);
    FUN_140bbeef0(&helpPanel, &menuObj, DAT_142d25a80);
    FUN_140bbe220(this, helpPanel);
    FUN_140bbe8f0(&helpPanelBackground, &menuObj, "HelpPanel_mc.background_mc");
    FUN_140bbe220(this, helpPanelBackground);
    FUN_140bbefb0(&gamerTag, &menuObj, "GamerTag_mc");
    clips.PushBack(gamerTag);
    FUN_140bbe9b0(&gamerTagText, &menuObj, "GamerTag_mc.GamerTagText_tf");
    clips.PushBack(gamerTagText);
    FUN_140b599f0(&gamerIcon, &menuObj, "GamerIcon_mc");
    clips.PushBack(gamerIcon);
    FUN_140b59870(&bethesdaLogo, &menuObj, "BethesdaLogo_mc");
    clips.PushBack(bethesdaLogo);
    FUN_140bbe830(&characterSelectList, &menuObj, "CharacterSelectList_mc");
    clips.PushBack(characterSelectList);
    FUN_140bbf130(&remapPrompt, &menuObj, "RemapPrompt_mc");
    clips.PushBack(remapPrompt);
    FUN_140bbea70(&guideText, &menuObj, "OptionsPanel_mc.GuideText_tf");
    clips.PushBack(guideText);
    FUN_140b59870(&blackLoading, &menuObj, "BlackLoading_mc");
    clips.PushBack(blackLoading);
    if (DAT_145a68afc >= 4) {
        FUN_140bbe530(&dlcImageSizer, &menuObj, "DLCImageSizer_mc");
        clips.PushBack(dlcImageSizer);
        FUN_140b80f30(&dlcPanelBrackets, &menuObj, "BackgroundAndBrackets_mc.DLCPanelBrackets_mc");
        clips.PushBack(dlcPanelBrackets);
    }
    if (DAT_145a68afc >= 3) {
        FUN_140bbf070(&modManager, &menuObj, "ModManager_mc");
        clips.PushBack(modManager);
    }
    FUN_140bbf130(&loginHolder, &menuObj, "LoginHolder_mc");
    clips.PushBack(loginHolder);
    FUN_140bbe6b0(&messageOfTheDay, &menuObj, "MessageOfTheDay_mc");
    clips.PushBack(messageOfTheDay);

    FUN_140b326d0(this, buttonHintBar.bar, "ButtonHintBar_mc", 3);
    OnMenuReady();
    FUN_1420b1d20(menuObj.objectInterface, menuObj.data.object, 0, "InitMenu", 0, 0, menuObj.IsDisplayObject());
    ReleaseValue(&version);
}
}   // namespace f4m_140bbd520
