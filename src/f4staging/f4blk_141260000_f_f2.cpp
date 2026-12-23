// src/f4staging/f4blk_141260000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14126f930
namespace f4m_14126f930 {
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
    unsigned char eventState[0x1c];
    mutable HandledState handled;
};

class IDInputEvent : public InputEvent {
    BSFixedString userEvent;
    unsigned idCode;
    unsigned char idState[4];
};

class ButtonEvent : public IDInputEvent {
public:
    bool IsUp() const { return 0.0f == value && 0.0f <= heldDownSecs; }

private:
    float value;
    float heldDownSecs;
};

namespace UserEvents {
const BSFixedString& QQuickkeyUp();
const BSFixedString& QQuickkeyDown();
const BSFixedString& QQuickkeyLeft();
const BSFixedString& QQuickkeyRight();
}
namespace InterfaceStrings { const BSFixedString& QFavoritesMenu(); }
namespace UIUtils { void PlayMenuSound(const char* sound); }

enum UI_MESSAGE_TYPE { kShow = 1 };
class BSUIMessageData {
public:
    static void SendUIMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, unsigned data);
};

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* queueHead) = 0;

private:
    unsigned currInputTimeCount;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const ButtonEvent* event);

private:
    bool inputEventHandlingEnabled;
};
class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {};

class FavoritesManager : public BSInputEventSingleUser {
public:
    void HandleEvent(const ButtonEvent* event) override;
    bool UseQuickkeyItem(int index);

private:
    enum FAVORITE_SLOT { kLeft = 2, kRight = 3, kUp = 8, kDown = 9, kInvalidSlot = 12 };
    FAVORITE_SLOT GetQuickkeyIndexFromString(const BSFixedString& userEvent);
};

// src: PC_PDB_2019 0x14126f930
void FavoritesManager::HandleEvent(const ButtonEvent* event)
{
    if (event->IsUp()) {
        if (GetQuickkeyIndexFromString(event->QUserEvent()) != kInvalidSlot) {
            if (!UseQuickkeyItem(GetQuickkeyIndexFromString(event->QUserEvent())))
                UIUtils::PlayMenuSound("UIMenuCancel");
        } else {
            FAVORITE_SLOT slot = kInvalidSlot;
            if (event->QUserEvent() == UserEvents::QQuickkeyUp())
                slot = kUp;
            else if (event->QUserEvent() == UserEvents::QQuickkeyDown())
                slot = kDown;
            else if (event->QUserEvent() == UserEvents::QQuickkeyLeft())
                slot = kLeft;
            else if (event->QUserEvent() == UserEvents::QQuickkeyRight())
                slot = kRight;
            BSUIMessageData::SendUIMessage(InterfaceStrings::QFavoritesMenu(), kShow, slot);
        }
    }
    event->SetHandled();
}
}   // namespace f4m_14126f930
