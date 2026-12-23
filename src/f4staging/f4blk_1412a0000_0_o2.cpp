// src/f4staging/f4blk_1412a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1412a05c0
namespace f4m_1412a05c0 {
struct MenuResource;
struct MenuResourceBinding
{
    MenuResource* resource;
    void* resourceSource;
    const char* resourceName;
};

struct MenuEventDispatcher;
struct MenuOpenCloseSink
{
    const void* vtable;
};

struct MenuEventRegistry;
struct MenuServices;
struct MenuCatalog;
struct MenuItemTable;

extern const void* DAT_142d8ad48;
extern const void* DAT_142d8ae18;
extern const void* DAT_142d8ae68;
extern const void* DAT_142cb9d28;
extern MenuServices* DAT_146593be8;
extern MenuCatalog* DAT_145a5f890;
extern MenuEventRegistry* DAT_1458d0898;

void FUN_1412a4cf0();
void FUN_1424841c0(MenuServices* services);
void FUN_140d0cdc0();
void FUN_1409e5ba0(MenuCatalog* catalog);
void FUN_142114450(MenuResourceBinding* binding, MenuResource* resource);
void FUN_1405d3ad0(MenuEventDispatcher* dispatcher, MenuOpenCloseSink* sink);
void FUN_142114350(MenuResourceBinding* binding);
void FUN_1400ab2d0(MenuItemTable* items);

struct MainMenu
{
    const void* vtable;
    void* referenceState;
    const void* inputHandlerVtable;

    MenuOpenCloseSink* OpenCloseSink() { return reinterpret_cast<MenuOpenCloseSink*>(Bytes() + 0x228); }
    MenuItemTable* Items() { return reinterpret_cast<MenuItemTable*>(Bytes() + 0x240); }
    MenuResourceBinding* Bindings() { return reinterpret_cast<MenuResourceBinding*>(Bytes() + 0x280); }

    void FUN_1412a05c0();

private:
    char* Bytes() { return reinterpret_cast<char*>(this); }
};

void FUN_140bbbbe0(MainMenu* menu);

void MainMenu::FUN_1412a05c0()
{
    vtable = &DAT_142d8ad48;
    inputHandlerVtable = &DAT_142d8ae18;
    OpenCloseSink()->vtable = &DAT_142d8ae68;

    FUN_1412a4cf0();
    if (DAT_146593be8)
        FUN_1424841c0(DAT_146593be8);
    FUN_140d0cdc0();
    FUN_1409e5ba0(DAT_145a5f890);

    FUN_142114450(Bindings(), 0);
    MenuEventDispatcher* dispatcher =
        reinterpret_cast<MenuEventDispatcher*>(reinterpret_cast<char*>(DAT_1458d0898) + 0x18);
    FUN_1405d3ad0(dispatcher, OpenCloseSink());

    const int childBindingCount = 14;
    MenuResourceBinding* binding = Bindings() + 1 + childBindingCount;
    for (int remaining = childBindingCount - 1; remaining >= 0; --remaining)
        FUN_142114350(--binding);

    FUN_142114350(Bindings());
    FUN_1400ab2d0(Items());
    OpenCloseSink()->vtable = &DAT_142cb9d28;
    FUN_140bbbbe0(this);
}
}   // namespace f4m_1412a05c0

// @f4 0x1412a06c0
namespace f4m_1412a06c0 {
void FUN_140bbc050();
void FUN_142110390(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a06c0(char* arg0)
{
    FUN_140bbc050();
    FUN_142110390(arg0, "ShowCreditMenu", 0x35);
    FUN_142110390(arg0, "ShowChangeUser", 0x36);
    FUN_142110390(arg0, "ShowPlatformHelp", 0x37);
    FUN_142110390(arg0, "IsDLCReady", 0x39);
    FUN_142110390(arg0, "PopulateDLCList", 0x3A);
    FUN_142110390(arg0, "PurchaseDLC", 0x3B);
    FUN_142110390(arg0, "DeleteDLC", 0x3C);
    FUN_142110390(arg0, "ReturnFromDLC", 0x3D);
    FUN_142110390(arg0, "InitLoginObject", 0x3E);
    FUN_142110390(arg0, "CClubBlockedByPermissions", 0x3F);
    FUN_142110390(arg0, "CClubBlockedByBnet", 0x40);
    FUN_142110390(arg0, "ModsBlockedByBnet", 0x41);
}
}   // namespace f4m_1412a06c0

// @f4 0x1412a0e20
namespace f4m_1412a0e20 {
// A Bink movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie plays.  src: PC_PDB_2019 (struct name); layout src: reasoned (32 bytes, flags at +18)
    struct PlaybackSettings {
        // Movie::PlaybackSettings::Create  // src: PC_PDB_2019 0x142483730
        static PlaybackSettings FUN_142483730(char* name, unsigned char type, char* suffix, unsigned int language);

        uint64_t unknown00[3];
        uint8_t unknownFlag0 : 1;
        uint8_t bLoop : 1;          // src: reasoned
        uint8_t unknownFlag2 : 1;
        uint8_t bSkippable : 1;     // src: reasoned
        uint8_t unknownFlags : 4;
        uint8_t pad19[7];
    };
};

// A movie being played.  src: reasoned (the state at +30)
struct PlayingMovie {
    uint8_t pad00[0x30];
    int state;                      // +30, 2 while it plays
};

// Plays Bink movies.  src: PC_PDB_2019 (class name); layout src: reasoned (the playing movie at +18)
class MoviePlayer {
public:
    // src: PC_PDB_2019 (bound name)
    bool PlayBackground(const Movie::PlaybackSettings& settings);

    uint8_t pad00[0x18];
    PlayingMovie* currentMovie;     // +18
};
// The movie player.  src: reasoned
extern MoviePlayer* DAT_146593be8;

// System information.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +E4)
class BSSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    uint8_t pad00[0xe4];
    bool unknownE4;                 // +E4
};

// A sound category.  src: PC_PDB_2019 (class name)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};
// A form.  src: PC_PDB_2019 (class name); layout src: reasoned (0x20 bytes)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};
// A form's name.  src: PC_PDB_2019 (class name); layout src: reasoned (0x10 bytes)
class TESFullName {
public:
    virtual ~TESFullName();
    const char* fullName;
};
// A sound category form.  src: PC_PDB_2019 (class name); bases src: reasoned (the category at +30)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
};
// The game's audio.  src: PC_PDB_2019 (namespace name)
namespace BGSAudio {
    // BGSAudio::QMasterSoundCategory  // src: PC_PDB_2019 0x14082fc20
    BGSSoundCategory* FUN_14082fc20();
}

// A handle on a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSSoundHandle {
public:
    // BSSoundHandle::IsValid  // src: PC_PDB_2019 0x141ac81f0
    bool FUN_141ac81f0() const;
    // src: PC_PDB_2019 (bound name)
    void SetSoundCategory(const BSISoundCategory* category, unsigned short fadeTime);

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};
// The main menu's music.  src: reasoned
extern BSSoundHandle DAT_143808b48;
// The music's category was set.  src: reasoned
extern bool DAT_145adbf96;

// src: PC_PDB_2019 (bound names)
extern SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip;
extern SettingT<INISettingCollection> bTEMPEnableMainMenuBink;
extern SettingT<INISettingCollection> bPlayMainMenuMusic;

// The main menu's music.  src: PC_PDB_2019 (namespace name)
namespace nsMainMenu {
    // src: PC_PDB_2019 (bound name)
    void TriggerMainMenuMusic();
}
// The Bethesda.net login.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // src: PC_PDB_2019 (bound name)
    void Update();
}
// The game's main loop.  src: PC_PDB_2019 (class name)
class Main {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetCanLoad();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the main and pause menus.  src: PC_PDB_2019 (class name and virtual order)
class StartMenuBase : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void DoLoadGame(int saveIndex);

    uint8_t pad08[0x218];
    bool unknown220;                 // +220, src: reasoned
    uint8_t pad221[7];
};

struct MenuOpenCloseEvent;

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The main menu.  src: PC_PDB_2019 (class name and layout)
class MainMenu : public StartMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    // src: PC_PDB_2019 (bound names)
    void StartNewGame();
    void ContinueLastSavedGame();

private:
    void InvokeSetAllowSkip(bool allowSkip, bool binkPlaying);
    void ShowMenu();

public:
    uint8_t pad230[0x38];
    unsigned __int64 CreationTime;   // +268
    int iQueuedLoadIndex;            // +270
    bool bChoseContinue;             // +274
    bool bQueueStartNewGame;         // +275
    bool bQueueContinueGame;         // +276
    bool bCreditScreen;              // +277
    bool UserEngaged;                // +278
    bool bMainBinkShown;             // +279
    bool bAllowSkip;                 // +27A
};

// Advances the main menu: lets the intro be skipped after a delay, starts the looping background movie and the music,
// then starts a pending load, new game or continue, and sets the music's sound category once.
// src: PC_PDB_2019 0x1412a0e20
void MainMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    StartMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (CreationTime == 0) {
        CreationTime = auiTime;
    } else if (!BSSystemUtility::QInstance().unknownE4 && !bAllowSkip
               && auiTime - CreationTime >= uMainMenuDelayBeforeAllowSkip.uValue.u) {
        bAllowSkip = true;
        InvokeSetAllowSkip(true, bMainBinkShown);
    }
    if (bTEMPEnableMainMenuBink.uValue.b
        && !(DAT_146593be8->currentMovie && DAT_146593be8->currentMovie->state == 2) && !bMainBinkShown) {
        Movie::PlaybackSettings settings;
        settings = Movie::PlaybackSettings::FUN_142483730(const_cast<char*>("MainMenuLoop.bk2"), 0x30, 0, 1);
        settings.bLoop = 1;
        settings.unknownFlag2 = 1;
        DAT_146593be8->PlayBackground(settings);
        bMainBinkShown = true;
        if (!BSSystemUtility::QInstance().unknownE4) {
            InvokeSetAllowSkip(true, true);
        }
    }
    if (bMainBinkShown && bPlayMainMenuMusic.uValue.b && !DAT_143808b48.FUN_141ac81f0()) {
        nsMainMenu::TriggerMainMenuMusic();
    }
    LoginFunctions::Update();
    if (Main::GetCanLoad()) {
        if (iQueuedLoadIndex >= 0) {
            DoLoadGame(iQueuedLoadIndex);
            iQueuedLoadIndex = -1;
            ShowMenu();
        } else if (bQueueStartNewGame) {
            bQueueStartNewGame = false;
            StartNewGame();
        } else if (bQueueContinueGame) {
            bQueueContinueGame = false;
            ContinueLastSavedGame();
        }
    }
    if (unknown220 && !DAT_145adbf96) {
        DAT_143808b48.SetSoundCategory(BGSAudio::FUN_14082fc20(), 1000);
        DAT_145adbf96 = true;
    }
}
}   // namespace f4m_1412a0e20
