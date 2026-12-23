// src/f4staging/f4blk_1412a0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412a1b20
namespace f4m_1412a1b20 {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum HandledState { kHandled = 2 };
    void SetHandled() const { handled = kHandled; }

private:
    unsigned char eventState[0x1C];
    mutable HandledState handled;
};

class ButtonEvent : public InputEvent {
public:
    bool IsUp() const { return value == 0.0f && heldDownSecs >= 0.0f; }

private:
    unsigned char idState[0x10];
    float value;
    float heldDownSecs;
};

namespace UserEvents {
const BSFixedString& QAccept();
}

namespace UIUtils {
void PlayMenuSound_PreESM(const char* sound, unsigned int context);
}

class BinkMovieQueue {
public:
    void Clear();
};

extern BinkMovieQueue* DAT_146593be8;
extern const char* DAT_143808af0;
extern unsigned int DAT_143782400;

class BSSystemUtility {
public:
    static BSSystemUtility& QInstance();
    bool IsUserEngaged() const { return userEngaged; }

private:
    unsigned char systemState[0xE4];
    bool userEngaged;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const ButtonEvent* event);

private:
    bool inputEnabled;
};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    unsigned int refCount;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    void HandleEvent(const ButtonEvent* event) override;
    void RefreshPlatform();

protected:
    enum MenuFlag { kInputEnabled = 0x400 };
    unsigned char menuState[0x38];
    unsigned int menuFlags;
};

class MainMenu : public IMenu {
public:
    void HandleEvent(const ButtonEvent* event) override;
    void ShowLoading(bool showSpinner);

private:
    void InvokeSetAllowSkip(bool allowSkip, bool showEngagementPrompt);
    void RefreshUser();

    bool CanHandleMenuInput() {
        struct VTable {
            void* precedingMethods[22];
            bool (*CanHandleMenuInput)(MainMenu* menu);
        };
        return (*reinterpret_cast<const VTable* const*>(this))->CanHandleMenuInput(this);
    }

    unsigned char mainMenuState[0x219];
    bool introFinished;
    bool allowSkip;
    bool acceptEngagement;
    bool pendingEngagement;
    bool engagementPrompt;
};

// src: PC_PDB_2019 0x1412a1b20
void MainMenu::HandleEvent(const ButtonEvent* event) {
    if (BSSystemUtility::QInstance().IsUserEngaged()) {
        if (CanHandleMenuInput()) {
            return IMenu::HandleEvent(event);
        }
    } else if (event->IsUp() && allowSkip) {
        if (!introFinished) {
            DAT_146593be8->Clear();
        } else {
            UIUtils::PlayMenuSound_PreESM(DAT_143808af0, DAT_143782400);
            InvokeSetAllowSkip(allowSkip, false);
            ShowLoading(false);
            menuFlags |= kInputEnabled;
            RefreshPlatform();
            RefreshUser();
            const BSFixedString& accept = UserEvents::QAccept();
            if (event->QUserEvent() == accept && engagementPrompt) {
                acceptEngagement = true;
            }
        }
    }
    event->SetHandled();
}
}   // namespace f4m_1412a1b20
