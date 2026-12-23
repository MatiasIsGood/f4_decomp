// src/f4staging/f4blk_1412a0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412aa4c0
namespace f4m_1412aa4c0 {
// Scaleform input identifiers used by the interface layer.
// src: PDB 1.10.155
namespace Scaleform
{
namespace Key
{
enum Code
{
    KeyCount = 0xe5
};
}

namespace GFx
{
class Event
{
public:
    enum EventType
    {
        None = 0,
        MouseDown = 1,
        MouseUp = 2,
        MouseMove = 3,
        MouseWheel = 4,
        KeyDown = 5,
        KeyUp = 6
    };

    EventType Type;   // 0x00
    int Modifiers;    // 0x04
};

class KeyEvent : public Event
{
};
}
}

// Input device kind handed to the device manager lookup.
// src: PC_PDB_2019 0x1412aa4c0
enum INPUT_DEVICE
{
    ID_KEYBOARD = 0
};

// src: PDB 1.10.155
class IDEvent
{
public:
    char unk00[0x30];
};

// src: PDB 1.10.155
class ButtonEvent : public IDEvent
{
public:
    int iIDCode;          // 0x30
    int unk34;            // 0x34
    float fValue;         // 0x38
    float fHeldDownSecs;  // 0x3c
};

class BSInputDeviceManager
{
public:
    bool GetKeyCodeFromID(INPUT_DEVICE aDevice, int aID, unsigned int& aKeyCode) const;
};

class BSGFxEventBuffer
{
public:
    Scaleform::GFx::KeyEvent* GetKeyEvent(Scaleform::GFx::Event::EventType aType, Scaleform::Key::Code aCode,
                                         unsigned char aArg4, unsigned long aArg5, unsigned char aArg6);
};

extern BSInputDeviceManager* DAT_145a5f668;
extern BSGFxEventBuffer* DAT_145aa46f8;
extern float DAT_145adc2cc;
extern float DAT_143809408;
extern float DAT_143809420;

class GFxConvertHandler
{
public:
    // src: PC_PDB_2019 0x1412aa4c0
    Scaleform::GFx::Event* GetGFxKeyboardEvent(unsigned int aKeyCode, const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x1412aa4c0
Scaleform::GFx::Event* GFxConvertHandler::GetGFxKeyboardEvent(unsigned int aKeyCode, const ButtonEvent* apEvent)
{
    if (aKeyCode == 0)
        DAT_145a5f668->GetKeyCodeFromID(ID_KEYBOARD, apEvent->iIDCode, aKeyCode);
    if (aKeyCode == 0 || aKeyCode > Scaleform::Key::KeyCount)
        return nullptr;

    if (apEvent->fValue != 0.0f)
    {
        if (apEvent->fHeldDownSecs == 0.0f)
        {
            return DAT_145aa46f8->GetKeyEvent(Scaleform::GFx::Event::KeyDown, (Scaleform::Key::Code)aKeyCode, 0, 0,
                                              0);
        }
    }
    if (apEvent->fValue == 0.0f)
    {
        if (apEvent->fHeldDownSecs >= 0.0f)
        {
            Scaleform::GFx::KeyEvent* pEvent =
                DAT_145aa46f8->GetKeyEvent(Scaleform::GFx::Event::KeyUp, (Scaleform::Key::Code)aKeyCode, 0, 0, 0);
            DAT_145adc2cc = 0.0f;
            return pEvent;
        }
    }

    float fNextTime = DAT_145adc2cc == 0.0f ? DAT_143809408 : DAT_143809420 + DAT_145adc2cc;
    if (fNextTime > apEvent->fHeldDownSecs)
        return nullptr;

    Scaleform::GFx::KeyEvent* pEvent =
        DAT_145aa46f8->GetKeyEvent(Scaleform::GFx::Event::KeyDown, (Scaleform::Key::Code)aKeyCode, 0, 0, 0);
    DAT_145adc2cc = apEvent->fHeldDownSecs;
    return pEvent;
}
}   // namespace f4m_1412aa4c0

// @f4 0x1412aa7d0
namespace f4m_1412aa7d0 {
struct BSFixedString
{
    const char* text;
};

struct ButtonEvent
{
    virtual ~ButtonEvent();
    virtual void vf08();
    virtual const BSFixedString* vf10() const;
    uint8_t pad18[0x30];
    float fValue;
    float fHeldDownSecs;
};

struct BSInputEnableLayer
{
    uint32_t value;
};

template<class T>
struct BSTSmartPointer
{
    T* ptr;
};

struct BSInputEventUser
{
    virtual ~BSInputEventUser();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

struct CameraZoomHandler : BSInputEventUser
{
    uint8_t pad8[8];
    float fDisablePipboyOnZoomTimer;
    uint8_t pad14[4];
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;
    virtual void HandleEvent(const ButtonEvent* apEvent) override;
};

extern uint32_t DAT_145a673a8;
extern BSFixedString DAT_145a673a0;
extern uint8_t DAT_142bcc7f0;
extern void* DAT_1458d0780;
extern const char DAT_142d1c0d0[];
extern const char DAT_142d8bb00[];

extern "C" int FUN_142936bcc(void (*func)());
extern "C" void FUN_141b41d40(BSFixedString* string, const char* value);
extern "C" const BSFixedString& FUN_140b3ba40();
extern "C" void FUN_141b20a70(void* manager, BSTSmartPointer<BSInputEnableLayer>* layer, const char* name);
extern "C" void FUN_141b21ea0(void* manager, uint32_t event, uint32_t a3, bool a4, uint32_t sender);

// src: PC_PDB_2019 0x1412aa7d0
void CameraZoomHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        uint32_t flags = DAT_145a673a8;
        if ((flags & 1) == 0)
        {
            DAT_145a673a8 = flags | 1;
            FUN_141b41d40(&DAT_145a673a0, DAT_142d1c0d0);
            FUN_142936bcc((void (*)())&DAT_142bcc7f0);
        }

        const BSFixedString* name = apEvent->vf10();
        if (name->text != DAT_145a673a0.text)
        {
            const BSFixedString& zoomOut = FUN_140b3ba40();
            name = apEvent->vf10();
            if (name->text != zoomOut.text)
                return;
        }

        fDisablePipboyOnZoomTimer = 0.0f;
        FUN_141b20a70(DAT_1458d0780, &spInputLayer, DAT_142d8bb00);
        BSInputEnableLayer* layer = spInputLayer.ptr;
        if (layer != 0)
            FUN_141b21ea0(DAT_1458d0780, layer->value, 0x100, false, 2);
    }
}
}   // namespace f4m_1412aa7d0

// @f4 0x1412aa8c0
namespace f4m_1412aa8c0 {
class BSFixedString;

namespace Scaleform {
namespace GFx {
class Event {
public:
    enum EventType {
        None = 0,
        MouseMove = 1,
        MouseDown = 2,
        MouseUp = 3
    };
};

class MouseEvent : public Event {};
} // namespace GFx
} // namespace Scaleform

class BSGFxEventBuffer {
public:
    Scaleform::GFx::MouseEvent* GetMouseEvent(
        Scaleform::GFx::Event::EventType aeType,
        unsigned int auiButton,
        int aiX,
        int aiY,
        float afScrollDelta,
        unsigned int auiMouseIndex) throw();
};

namespace InterfaceStrings {
const BSFixedString& QTopMenu() throw();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& arMenuName, Scaleform::GFx::Event* apEvent) throw();
};

struct MenuCursor {
    uint8_t pad[0x24];
    int32_t iCursorX;
    int32_t iCursorY;
};

extern "C" {
extern MenuCursor* DAT_145a67210;
extern BSGFxEventBuffer* DAT_145aa46f8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
}

struct ScopedContextGuard {
    uint32_t uiPrev;
    ScopedContextGuard(uint32_t auiContext) : uiPrev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = auiContext;
    }
    ~ScopedContextGuard() {
        DAT_146a8c9c0 = uiPrev;
    }
};

class InputEvent {
public:
    virtual ~InputEvent();
    uint8_t pad08[0x1C];
    mutable int32_t iHandled;
};

class IDEvent : public InputEvent {
public:
    uint8_t pad28[0x10];
};

class ButtonEvent : public IDEvent {
public:
    float fValue;
    float fHeldDownSecs;

    bool QJustPressed() const {
        return fValue != 0.0f && fHeldDownSecs == 0.0f;
    }

    bool QJustReleased() const {
        return fValue == 0.0f && fHeldDownSecs >= 0.0f;
    }
};

struct BSInputEventUser {
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void OnKinectEvent(const InputEvent* apEvent);
    virtual void OnDeviceConnectEvent(const InputEvent* apEvent);
    virtual void OnThumbstickEvent(const InputEvent* apEvent);
    virtual void OnCursorMoveEvent(const InputEvent* apEvent);
    virtual void OnMouseMoveEvent(const InputEvent* apEvent);
    virtual void OnCharacterEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);
    uint8_t pad08[8];
};

struct ClickHandler : public BSInputEventUser {
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x1412aa8c0
void ClickHandler::HandleEvent(const ButtonEvent* apEvent) {
    ScopedContextGuard guard(0x42);
    if (apEvent->QJustPressed() || apEvent->QJustReleased()) {
        int iCursorY = DAT_145a67210->iCursorY;
        int iCursorX = DAT_145a67210->iCursorX;
        Scaleform::GFx::Event::EventType type = apEvent->QJustPressed()
            ? Scaleform::GFx::Event::MouseDown
            : Scaleform::GFx::Event::MouseUp;
        BSUIScaleformData::SendUIScaleformEvent(
            InterfaceStrings::QTopMenu(),
            DAT_145aa46f8->GetMouseEvent(type, 0, iCursorX, iCursorY, 0.0f, 0));
        apEvent->iHandled = 1;
    }
}
}   // namespace f4m_1412aa8c0
