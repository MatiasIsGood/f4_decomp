// src/f4staging/f4blk_1412a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// @f4 0x1412a07e0
namespace f4m_1412a07e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class BSFixedString {
public:
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    void* data;
};

enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4,
    kScaleformEvent = 5,
    kUserEvent = 6,
    kInventoryUpdate = 7,
    kUserProfileChange = 8,
    kMUStatusChange = 9,
    kResumeCaching = 10
};

enum UI_MESSAGE_RESULTS {
    kHandled = 0,
    kIgnore = 1,
    kPassOn = 2
};

class IUIMessageData {
public:
    virtual ~IUIMessageData();

    BSFixedString unk08;
};

class BSUIMessageData : public IUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aType, const BSFixedString& arString);

    void* unk10;
    void* unk18;
    BSFixedString fsData;
    bool bData;
};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual const BSUIMessageData* QDataConst() const;
    virtual BSUIMessageData* QData();

    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

namespace InterfaceStrings {
const BSFixedString& QClosingAllMenus();
const BSFixedString& QCreationClubMenu();
const BSFixedString& QMainMenu();
const BSFixedString& QRefreshMenu();
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsBool() const { return (Type & 0x8F) == 2; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }
    bool GetBool() const { return mValue.BValue; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class BSISoundCategory;

class BSSoundCategoryHandle {
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, uint16_t aiFadeMS);

    BSISoundCategory* pCategory;
};

class BSSoundHandle {
public:
    bool FadeOutAndRelease(uint16_t aiMilliseconds);

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint32_t eState;
};

class BGSSoundCategory_FUN_14082fc20 {
public:
    char unk00[0x30];
    char category[8];

    BSISoundCategory* AsCategory() { return reinterpret_cast<BSISoundCategory*>(category); }
};

BGSSoundCategory_FUN_14082fc20* FUN_14082fc20();

class BackgroundScreenModel {
public:
    void Hide();
};

class UISaveLoadManager {
public:
    void ResetSaveList();
};

class BGSSaveLoadManager {
public:
    void QueueBuildSaveGameList(void (*apCallback)(bool));
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aType);
};

struct NoUserWarningCallback_FUN_1412a6c80 {
    NoUserWarningCallback_FUN_1412a6c80(const void* apVtbl) : pVtbl(apVtbl) { pImpl = this; }
    NoUserWarningCallback_FUN_1412a6c80(const NoUserWarningCallback_FUN_1412a6c80& arOther);

    const void* pVtbl;
    void* unk08[2];
    void* pImpl;
};

extern const void* const DAT_142d8b758[];

class BSSystemUtility {
public:
    static BSSystemUtility& QInstance();
    bool GetUserSignedIn() const;
    void AuthenticateUser();
    void SetNoUserWarningCallback_FUN_1412a6c80(NoUserWarningCallback_FUN_1412a6c80 aCallback);
    void FUN_14292c730();

    char unk00[0xa8];
    void (*pBasicAuthCallback)(int);
    char unkB0[0xe4 - 0xb0];
    bool bUserSignedIn;
};

class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility& QInstance();
    void FUN_14292c1e0(void (*apCallback)(unsigned __int64));
};

void FUN_1412a26f0(unsigned __int64 auiFreeSpace);
void FUN_1412a4dc0(bool abSuccess);
void FUN_140d0cdf0();

class DynamicMemoryManagementPol;
template <class T, class Allocator>
class BSTArray;
template <class CharT, int N, class Policy>
class BSStringT;

namespace BSPlatform {

enum BNetResult {};

class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

    void Initialize(bool abEditor, int aiUnk);
    unsigned __int64 GetBlacklistAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> aCallback);
    void FUN_142576c10();
    void FUN_142576c30();

    char cSingleton;
    bool bEnablePlatform;
    bool bInitialized;
};

}

namespace LoginFunctions {
void BeginLogin();
void OnLoginFinished();
void BasicAuthCallback(int aiResult);
}

class Main {
public:
    static bool CheckForExit();
    static void DoBeforeNewOrLoad();
};

struct MainState {
    char unk00[0x24];
    bool bQuitGame;
    bool unk25;
    bool bResetGame;
};

struct InputState {
    char unk00[0xc5];
    bool unkC5;
    bool unkC6;
};

namespace SendHUDMessage {
void ShowHUD();
}

extern "C" const char DAT_142d21788[];
extern "C" const char DAT_142d21628[];
extern "C" const char DAT_142d21688[];
extern "C" const char DAT_142d25bf8[];
extern BackgroundScreenModel* DAT_145a5f890;
extern UISaveLoadManager* DAT_1459da208;
extern BGSSaveLoadManager* DAT_145a735c8;
extern UIMessageQueue* DAT_1458d0ac8;
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern MainState* DAT_145aa4278;
extern InputState* DAT_145aa4288;
extern uint16_t DAT_143808a48;
extern BSSoundHandle DAT_143808b48;
extern bool DAT_143808b38;
extern bool DAT_145adbf95;
extern bool DAT_145adbf97;
extern BSFixedString DAT_145adbfc8;
extern BSFixedString DAT_145adbfd0;
extern BSFixedString DAT_145adbfe0;
extern BSFixedString DAT_145adbfe8;

class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

    uint64_t unk08;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    uint64_t unk18;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void OnMenuInit();

    Scaleform::GFx::Value uiMovie;
    char unk40[0x230 - 0x40];
};

class StartMenuBase : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    static void InitialGetBlacklistCallback(BSPlatform::BNetResult aResult, unsigned __int64 auiRequestID, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arBlacklist);

protected:
    bool ShouldUpdateModManager();
    void AttemptCloseModManager();
    bool HasModPluginOrderChanged();
};

class MainMenu : public StartMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    void ShowLoading(bool abShow);

protected:
    void ShowGamerTagAndIcon(bool abShow);

private:
    void ShowMenu();
    void ShowEngagementPrompt();

public:
    uint32_t eMainMenuExitCondition;
    char unk234[0x274 - 0x234];
    bool bChoseContinue;
    bool bQueueStartNewGame;
    bool bQueueContinueGame;
    bool bCreditScreen;
    bool UserEngaged;
    bool bMainBinkShown;
    bool bAllowSkip;
    bool DebounceMainListPress;
    bool NativeConsolePanelIsOpen;
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t aContext) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiOld; }
    uint32_t uiOld;
};

// src: PC_PDB_2019 0x1412a07e0
UI_MESSAGE_RESULTS MainMenu::ProcessMessage(UIMessage& arMessage)
{
    MemoryContextScope context(0x42);
    UI_MESSAGE_RESULTS result = StartMenuBase::ProcessMessage(arMessage);
    switch (arMessage.eType) {
    case kShow:
        bCreditScreen = false;
        break;
    case kHide: {
        ShowGamerTagAndIcon(false);
        uint16_t fadeTime = DAT_143808a48;
        DAT_143808b48.FadeOutAndRelease(fadeTime);
        if (eMainMenuExitCondition == 1) {
            BGSSoundCategory_FUN_14082fc20* master = FUN_14082fc20();
            if (master) {
                BSSoundCategoryHandle catHndl(master->AsCategory());
                catHndl.Pause(false, fadeTime + 1000);
            }
        }
        if (arMessage.QData() && arMessage.QData()->fsData == InterfaceStrings::QClosingAllMenus())
            DAT_145a5f890->Hide();
        InputState* input = DAT_145aa4288;
        bool inputBusy = input && (input->unkC5 || input->unkC6);
        bool exiting = DAT_145aa4278->bQuitGame || Main::CheckForExit() || DAT_145aa4278->bResetGame;
        if (eMainMenuExitCondition == 0 && !inputBusy && !exiting) {
            Main::DoBeforeNewOrLoad();
            SendHUDMessage::ShowHUD();
        }
        break;
    }
    case kUpdate:
        if (bCreditScreen == true) {
            bCreditScreen = false;
            ShowMenu();
            BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(), kUserEvent, DAT_145adbfd0);
        }
        if (arMessage.QData() && arMessage.QData()->bData) {
            if (arMessage.QData()->fsData == InterfaceStrings::QRefreshMenu()) {
                uiMovie.Invoke(DAT_142d21788);
                eMainMenuExitCondition = 0;
                DAT_145adbf97 = true;
                if (bChoseContinue) {
                    DAT_1459da208->ResetSaveList();
                    bChoseContinue = false;
                    DAT_145a735c8->QueueBuildSaveGameList(FUN_1412a4dc0);
                    ShowLoading(false);
                }
            } else {
                result = kPassOn;
            }
        }
        break;
    case kScaleformEvent:
        if (BSSystemUtility::QInstance().bUserSignedIn && !NativeConsolePanelIsOpen) {
            Scaleform::GFx::Value ignoreInput;
            uiMovie.GetMember(DAT_142d21628, &ignoreInput);
            if (ignoreInput.IsBool() && ignoreInput.GetBool())
                result = kHandled;
            else
                result = IMenu::ProcessMessage(arMessage);
        }
        break;
    case kUserEvent:
        if (arMessage.QData()) {
            BSUIMessageData* data = arMessage.QData();
            if (data->fsData == DAT_145adbfc8) {
                bool unchanged = !HasModPluginOrderChanged();
                if (ShouldUpdateModManager())
                    AttemptCloseModManager();
                if (unchanged)
                    BSSystemUtility::QInstance().SetNoUserWarningCallback_FUN_1412a6c80(NoUserWarningCallback_FUN_1412a6c80(DAT_142d8b758));
                if (data->bData) {
                    BSSaveDataSystemUtility::QInstance().FUN_14292c1e0(FUN_1412a26f0);
                } else {
                    DAT_145a679f0->FUN_142576c30();
                    if (BSSystemUtility::QInstance().bUserSignedIn) {
                        BSSystemUtility::QInstance().FUN_14292c730();
                        UIMessageQueue* queue = DAT_1458d0ac8;
                        queue->AddMessage(InterfaceStrings::QCreationClubMenu(), kHide);
                    }
                }
            } else if (data->fsData == DAT_145adbfe0) {
                if (!DAT_145a679f0->bInitialized)
                    DAT_145a679f0->Initialize(false, 0);
                DAT_145a679f0->GetBlacklistAsync(StartMenuBase::InitialGetBlacklistCallback);
                if (data->bData) {
                    DAT_145a679f0->FUN_142576c10();
                } else if (BSSystemUtility::QInstance().bUserSignedIn) {
                    DAT_145adbf97 = true;
                    if (!DAT_143808b38 && !DAT_145adbf95) {
                        LoginFunctions::BeginLogin();
                    } else {
                        BSSystemUtility::QInstance().pBasicAuthCallback = LoginFunctions::BasicAuthCallback;
                        BSSystemUtility::QInstance().AuthenticateUser();
                        LoginFunctions::OnLoginFinished();
                    }
                } else {
                    uiMovie.Invoke(DAT_142d21688);
                    ShowEngagementPrompt();
                }
            } else if (data->fsData == DAT_145adbfe8) {
                uiMovie.Invoke(DAT_142d25bf8);
                OnMenuInit();
                DAT_145adbf97 = true;
                if (!DAT_143808b38 && !DAT_145adbf95) {
                    LoginFunctions::BeginLogin();
                } else {
                    BSSystemUtility::QInstance().pBasicAuthCallback = LoginFunctions::BasicAuthCallback;
                    BSSystemUtility::QInstance().AuthenticateUser();
                    LoginFunctions::OnLoginFinished();
                }
            } else if (data->fsData == DAT_145adbfd0) {
                ShowGamerTagAndIcon(BSSystemUtility::QInstance().GetUserSignedIn());
            }
        }
        break;
    case kResumeCaching:
        FUN_140d0cdf0();
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_1412a07e0
