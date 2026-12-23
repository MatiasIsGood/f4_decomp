// src/f4staging/f4blk_1412a0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1412aaa00
namespace f4m_1412aaa00 {
extern SettingT<INISettingCollection> fKeyboardRepeatDelay_G;
extern SettingT<INISettingCollection> fKeyboardRepeatRate_G;

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace UserEvents {
const BSFixedString& QAccept();
const BSFixedString& QLand();
const BSFixedString& QPageUp();
const BSFixedString& QPageDown();
const BSFixedString& QCancel();
const BSFixedString& QUp();
const BSFixedString& QKeyUp();
const BSFixedString& QDown();
const BSFixedString& QKeyDown();
const BSFixedString& QLeft();
const BSFixedString& QRight();
const BSFixedString& QForward();
const BSFixedString& QBack();
const BSFixedString& QStrafeLeft();
const BSFixedString& QStrafeRight();
const BSFixedString& QActivate();
}

namespace InterfaceStrings {
const BSFixedString& QTopMenu();
}

namespace Scaleform {
namespace GFx {
class Event {
public:
    enum EventType { None };
};
class MouseEvent;
class KeyEvent;
}
namespace Key {
enum Code { None };
}
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& arMenuName, Scaleform::GFx::Event* apEvent);
};

class BSGFxEventBuffer {
public:
    Scaleform::GFx::MouseEvent* GetMouseEvent(Scaleform::GFx::Event::EventType aeType, unsigned int auiButton, int aiX, int aiY, float afDelta, unsigned int auiFlags);
    Scaleform::GFx::KeyEvent* GetKeyEvent(Scaleform::GFx::Event::EventType aeType, Scaleform::Key::Code aeCode, unsigned char aucAscii, unsigned long aulWchar, unsigned char aucFlags);
};

enum INPUT_DEVICE { INPUT_DEVICE_KEYBOARD = 0 };

class BSInputDeviceManager {
public:
    bool GetKeyCodeFromID(INPUT_DEVICE aeDevice, int aiID, unsigned int& auiKeyCode) const;
};
bool FUN_141b2bf40(BSInputDeviceManager* apThis);

class MenuCursor {
public:
    char pad[0x24];
    int iCursorX;
    int iCursorY;
};

class ControlMap {
public:
    char pad[0x140];
    unsigned char ucTextEntryCount;
};

class UI {
public:
    char pad[0x200];
    unsigned int uiMenuCount;
};

class ButtonEvent {
public:
    virtual ~ButtonEvent();
    virtual void Slot1();
    virtual const BSFixedString& QUserEvent() const;
    bool IsDown() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool IsHeld() const { return fValue != 0.0f && fHeldDownSecs != 0.0f; }
    bool IsUp() const { return fValue == 0.0f && !(0.0f > fHeldDownSecs); }

    unsigned int eType;
    char pad0C[0x18];
    unsigned int uiHandled;
    BSFixedString strUserEvent;
    unsigned int uiIDCode;
    char pad34[4];
    float fValue;
    float fHeldDownSecs;
};


class AutoMemContext {
public:
    AutoMemContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

extern BSInputDeviceManager* DAT_145a5f668;
extern MenuCursor* DAT_145a67210;
extern BSGFxEventBuffer* DAT_145aa46f8;
extern ControlMap* DAT_1459da210;
extern UI* DAT_1458d0898;
extern float DAT_145adc2cc;

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const ButtonEvent* apEvent);
};

class GFxConvertHandler : public BSInputEventUser {
public:
    Scaleform::GFx::Event* GetGFxKeyboardEvent(unsigned int auiCode, const ButtonEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

static inline Scaleform::GFx::Event* GetMouse(int t, unsigned int b, float d)
{
    int iX = DAT_145a67210->iCursorX;
    int iY = DAT_145a67210->iCursorY;
    return (Scaleform::GFx::Event*)DAT_145aa46f8->GetMouseEvent((Scaleform::GFx::Event::EventType)t, b, iX, iY, d, 0);
}

inline Scaleform::GFx::Event* GFxConvertHandler::GetGFxKeyboardEvent(unsigned int auiCode, const ButtonEvent* apEvent)
{
    if (auiCode == 0) {
        DAT_145a5f668->GetKeyCodeFromID(INPUT_DEVICE_KEYBOARD, apEvent->uiIDCode, auiCode);
        if (auiCode == 0)
            return 0;
    }
    if (auiCode > 0xE5)
        return 0;
    if (apEvent->IsDown())
        return (Scaleform::GFx::Event*)DAT_145aa46f8->GetKeyEvent((Scaleform::GFx::Event::EventType)5, (Scaleform::Key::Code)auiCode, 0, 0, 0);
    if (apEvent->IsUp()) {
        Scaleform::GFx::Event* pKey = (Scaleform::GFx::Event*)DAT_145aa46f8->GetKeyEvent((Scaleform::GFx::Event::EventType)6, (Scaleform::Key::Code)auiCode, 0, 0, 0);
        DAT_145adc2cc = 0.0f;
        return pKey;
    }
    float fNext = DAT_145adc2cc == 0.0f ? fKeyboardRepeatDelay_G.uValue.f : fKeyboardRepeatRate_G.uValue.f + DAT_145adc2cc;
    if (fNext > apEvent->fHeldDownSecs)
        return 0;
    Scaleform::GFx::Event* pKey = (Scaleform::GFx::Event*)DAT_145aa46f8->GetKeyEvent((Scaleform::GFx::Event::EventType)5, (Scaleform::Key::Code)auiCode, 0, 0, 0);
    DAT_145adc2cc = apEvent->fHeldDownSecs;
    return pKey;
}

// src: PC_PDB_2019 0x1412aaa00
void GFxConvertHandler::HandleEvent(const ButtonEvent* apEvent)
{
    AutoMemContext kContext(0x42);
    Scaleform::GFx::Event* pEvent = 0;

    if (apEvent->eType == 1 && !FUN_141b2bf40(DAT_145a5f668)) {
        if (apEvent->IsDown()) {
            unsigned int uiButton = apEvent->uiIDCode;
            if (uiButton - 1 <= 1) {
                pEvent = (Scaleform::GFx::Event*)GetMouse(2, uiButton, 0.0f);
            } else if ((uiButton - 0x800 & 0xfffffeff) == 0) {
                float fDelta = uiButton == 0x800 ? 1.0f : -1.0f;
                pEvent = (Scaleform::GFx::Event*)GetMouse(4, 0, fDelta);
            }
        } else if (apEvent->IsUp() && apEvent->uiIDCode - 1 <= 1) {
            pEvent = (Scaleform::GFx::Event*)GetMouse(3, apEvent->uiIDCode, 0.0f);
        }
    } else if ((apEvent->eType == 0 && (!FUN_141b2bf40(DAT_145a5f668) || DAT_1459da210->ucTextEntryCount > 0)) || apEvent->eType == 2) {
        unsigned int uiCode = 0;
        if (apEvent->QUserEvent() == BSShaderDataEmptyPath()) {
        } else if (apEvent->QUserEvent() == UserEvents::QAccept() || apEvent->QUserEvent() == UserEvents::QLand()) {
            uiCode = 0xD;
        } else if (apEvent->QUserEvent() == UserEvents::QPageUp()) {
            uiCode = 0x21;
        } else if (apEvent->QUserEvent() == UserEvents::QPageDown()) {
            uiCode = 0x22;
        } else if (apEvent->QUserEvent() == UserEvents::QCancel()) {
            uiCode = 0x1B;
        } else if (apEvent->QUserEvent() == UserEvents::QUp()) {
            uiCode = 0x26;
        } else if (apEvent->QUserEvent() == UserEvents::QKeyUp()) {
            uiCode = 0x26;
        } else if (apEvent->QUserEvent() == UserEvents::QDown()) {
            uiCode = 0x28;
        } else if (apEvent->QUserEvent() == UserEvents::QKeyDown()) {
            uiCode = 0x28;
        } else if (apEvent->QUserEvent() == UserEvents::QLeft()) {
            uiCode = 0x25;
        } else if (apEvent->QUserEvent() == UserEvents::QRight()) {
            uiCode = 0x27;
        }

        if (DAT_1458d0898->uiMenuCount > 0 && apEvent->eType == 0 && !(apEvent->strUserEvent == BSFixedString::QEmptyString()) && !(DAT_1459da210->ucTextEntryCount > 0)) {
            if (apEvent->strUserEvent == UserEvents::QForward())
                uiCode = 0x26;
            else if (apEvent->strUserEvent == UserEvents::QBack())
                uiCode = 0x28;
            else if (apEvent->strUserEvent == UserEvents::QStrafeLeft())
                uiCode = 0x25;
            else if (apEvent->strUserEvent == UserEvents::QStrafeRight())
                uiCode = 0x27;
        }

        if (!(DAT_1459da210->ucTextEntryCount > 0) && apEvent->strUserEvent == UserEvents::QActivate()) {
            Scaleform::GFx::Event* pKey = GetGFxKeyboardEvent(0xD, apEvent);
            if (pKey)
                BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), pKey);
        }

        pEvent = GetGFxKeyboardEvent(uiCode, apEvent);
    }
    if (pEvent)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), pEvent);
    const_cast<ButtonEvent*>(apEvent)->uiHandled = 1;
}
}   // namespace f4m_1412aaa00
