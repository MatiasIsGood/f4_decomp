// src/f4staging/f4blk_140b90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140b95210
namespace f4m_140b95210 {
// src: PC_PDB_2019 (event hierarchy and thumbstick fields)
enum DIRECTION_VAL
{
    DIRECTION_NONE = 0
};

class InputEvent
{
public:
    virtual ~InputEvent();

    void* inputDevice;
    InputEvent* next;
    uint64_t eventData18;
    uint32_t eventData20;
    mutable uint32_t handled;
};

class IDEvent : public InputEvent
{
public:
    const char* userEvent;
    uint32_t idCode;
    uint32_t eventData34;
};

class ThumbstickEvent : public IDEvent
{
public:
    enum THUMBSTICK_ID
    {
        kLeftStick = 11,
        kRightStick = 12
    };

    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;

    DIRECTION_VAL GetDirection() const throw()
    {
        return ePrevDir == DIRECTION_NONE && eCurrDir != DIRECTION_NONE
                   ? eCurrDir
                   : DIRECTION_NONE;
    }
};

// src: PC_PDB_2019 (input callback names)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event);
    virtual void OnKinectEvent(const class KinectEvent* event);
    virtual void OnDeviceConnectEvent(const class DeviceConnectEvent* event);
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);
};

class BSInputDeviceManager;

// src: reasoned name (gamepad availability is queried before examining an item)
class BSGamepadDevice
{
public:
    virtual ~BSGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float timeDelta);
    virtual void Release();
    virtual void GetButtonNameFromID();
    virtual void GetButtonIDFromName();
    virtual void GetKeyCodeFromID();
    virtual void Reset();
    virtual void DeviceSlot08();
    virtual void DeviceSlot09();
    virtual void DeviceSlot10();
    virtual bool IsEnabled() const;
};

BSGamepadDevice* FUN_141b2bfd0(BSInputDeviceManager* manager);

// src: RTTI (event-sink and input-user bases)
class PipboyAnimationSink
{
public:
    virtual ~PipboyAnimationSink();
};

class PipboyManager : public PipboyAnimationSink, public BSInputEventUser
{
public:
    // The intervening manager state has not been identified.
    uint64_t state010;
    uint64_t state018;
    uint64_t state020;
    uint64_t state028;
    uint64_t state030;
    uint64_t state038;
    uint64_t state040;
    uint64_t state048;
    uint64_t state050;
    uint64_t state058;
    uint64_t state060;
    uint64_t state068;
    uint64_t state070;
    uint64_t state078;
    uint64_t state080;
    uint64_t state088;
    uint64_t state090;
    uint64_t state098;
    uint64_t state0A0;
    uint64_t state0A8;
    uint64_t state0B0;
    uint64_t state0B8;
    uint64_t state0C0;
    uint64_t state0C8;
    uint64_t state0D0;
    uint64_t state0D8;
    uint64_t state0E0;
    uint64_t state0E8;
    uint64_t state0F0;
    uint64_t state0F8;
    uint64_t state100;
    uint64_t state108;
    uint64_t state110;
    uint64_t state118;
    uint64_t state120;
    uint64_t state128;
    uint64_t state130;
    uint64_t state138;
    uint64_t state140;
    uint64_t state148;
    uint64_t state150;
    uint64_t state158;
    uint64_t state160;
    uint64_t state168;
    uint64_t state170;
    uint64_t state178;
    uint64_t state180;
    uint64_t state188;
    uint64_t state190;
    uint64_t state198;
    uint64_t state1A0;
    uint32_t examineMode;
};

namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 (class and called members)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Int = 4,
        VT_DisplayObject = 10,
        VTF_Managed = 0x40,
        VTF_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* object, Value* result, const char* name, const Value* args,
                    uint64_t argCount, bool isDisplayObject) throw(); // Q14: The call needs no cleanup frame.
        void ObjectRelease(Value* value, void* object) throw(); // Q14: The call needs no cleanup frame.
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union
    {
        void* pObject;
        int IValue;
    } Data;
    uintptr_t DataAux;

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}

    void SetInt(int value) throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
        Type = VT_Int;
        Data.IValue = value;
    }

    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
    }

    bool IsManagedValue() const throw()
    {
        return (Type & VTF_Managed) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTF_TypeMask) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount) const throw()
    {
        return pObjectInterface->Invoke(Data.pObject, result, name, args, argCount,
                                        IsDisplayObject());
    }
};
}
}

// src: RTTI (submenu classes) and PC_PDB_2019 (member names and layout)
class PipboySubMenu
{
public:
    virtual ~PipboySubMenu();
    Scaleform::GFx::Value* menuObj;
    Scaleform::GFx::Value* dataObj;
};

class PipboyStatsMenu : public PipboySubMenu
{
    void* statsState;
};

class PipboySpecialMenu : public PipboySubMenu {};
class PipboyPerksMenu : public PipboySubMenu {};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    bool ExamineCurrentItem(int itemIndex);
};

class PipboyQuestMenu : public PipboySubMenu {};
class PipboyWorkshopMenu : public PipboySubMenu {};
class PipboyLogMenu : public PipboySubMenu {};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void OnLeftStickInput(float x, float y);
    void OnRightStickInput(float x, float y);
};

// src: RTTI (menu function handler)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    uint32_t refCount;
    Scaleform::GFx::Value menuObj;
};

// src: PC_PDB_2019 (size of the menu base)
class GameMenuBase : public SWFToCodeFunctionHandler
{
    // The intervening menu state has not been identified.
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint64_t state60;
    uint64_t state68;
    uint64_t state70;
    uint64_t state78;
    uint64_t state80;
    uint64_t state88;
    uint64_t state90;
    uint64_t state98;
    uint64_t stateA0;
    uint64_t stateA8;
    uint64_t stateB0;
    uint64_t stateB8;
    uint64_t stateC0;
    uint64_t stateC8;
    };

struct MenuOpenCloseEvent;
struct IdleInputEvent;

// src: PC_PDB_2019 (event-sink bases)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class PipboyMenu : public GameMenuBase,
                   public BSTEventSink<MenuOpenCloseEvent>,
                   public BSTEventSink<IdleInputEvent>
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    Scaleform::GFx::Value DataObj;
    PipboyStatsMenu StatsMenuObj;
    PipboySpecialMenu SpecialMenuObj;
    PipboyPerksMenu PerksMenuObj;
    PipboyInventoryMenu InventoryMenuObj;
    PipboyQuestMenu QuestMenuObj;
    PipboyWorkshopMenu WorkshopMenuObj;
    PipboyLogMenu LogMenuObj;
    PipboyMapMenu MapMenuObj;
};

enum MEM_CONTEXT
{
    kPipboyMenuMemContext = 0x44
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PC_PDB_2019 (memory-context scope)
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) throw() : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() throw()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

extern PipboyManager* DAT_1459d9dd0;
extern BSInputDeviceManager* DAT_145a5f668;
extern unsigned DAT_145a68260;
extern bool DAT_145a6833c;
extern const float DAT_143781628;
extern const __m128 DAT_142c48f30;
 
// src: reasoned name (clear the sign bit of the thumbstick axis)
static inline float StickMagnitude(float position)
{
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(position), DAT_142c48f30));
}

enum
{
    kInventoryPage = 1,
    kMapPage = 3,
    kEventHandled = 2
};

// src: PC_PDB_2019 0x140b95210
void PipboyMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (apEvent->idCode == ThumbstickEvent::kRightStick &&
        DAT_145a68260 == kInventoryPage && DAT_1459d9dd0->examineMode == 0 &&
        FUN_141b2bfd0(DAT_145a5f668) && FUN_141b2bfd0(DAT_145a5f668)->IsEnabled())
    {
        InventoryMenuObj.ExamineCurrentItem(-1);
    }

    if (DAT_1459d9dd0->ShouldHandleEvent(apEvent))
    {
        DAT_1459d9dd0->OnThumbstickEvent(apEvent);
        apEvent->handled = kEventHandled;
        return;
    }

    if (apEvent->idCode == ThumbstickEvent::kLeftStick)
    {
        if (DAT_145a68260 == kMapPage)
        {
            MapMenuObj.OnLeftStickInput(apEvent->fXValue, apEvent->fYValue);
        }
        else if (!DAT_145a6833c && StickMagnitude(apEvent->fXValue) > DAT_143781628)
        {
            AutoMemContext context(kPipboyMenuMemContext);
            menuObj.Invoke(!(apEvent->fXValue >= 0.0f) ? "gotoPrevTab" : "gotoNextTab", 0, 0, 0);
            DAT_145a6833c = true;
        }

        if (StickMagnitude(apEvent->fXValue) >= DAT_143781628)
        {
            apEvent->handled = kEventHandled;
            return;
        }

        apEvent->handled = kEventHandled;
        DAT_145a6833c = false;
        return;
    }
    else
    {
        if (DAT_145a68260 == kMapPage)
            MapMenuObj.OnRightStickInput(apEvent->fXValue, apEvent->fYValue);

        if (apEvent->ePrevDir == DIRECTION_NONE && apEvent->eCurrDir != DIRECTION_NONE &&
            menuObj.IsDisplayObject())
        {
            AutoMemContext context(kPipboyMenuMemContext);
            Scaleform::GFx::Value directionVal;
            directionVal.SetInt(apEvent->GetDirection());
            menuObj.Invoke("onRightThumbstickInput", 0, &directionVal, 1);
        }
    }

    apEvent->handled = kEventHandled;
}
}   // namespace f4m_140b95210

// @f4 0x140b954e0
namespace f4m_140b954e0 {
extern "C" void* DAT_1459d9dd0;

struct Vtbl_140b954e0 {
    void* unk00;
    bool (*fn08)(void*);
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void (*fn30)(void*, void*);
};

extern "C" void FUN_140b954e0(void* self, void* arg)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(DAT_1459d9dd0);
    Vtbl_140b954e0* vtbl = *reinterpret_cast<Vtbl_140b954e0**>(obj + 8);
    if (!vtbl->fn08(obj + 8)) {
        return;
    }
    uint8_t* obj2 = reinterpret_cast<uint8_t*>(DAT_1459d9dd0);
    Vtbl_140b954e0* vtbl2 = *reinterpret_cast<Vtbl_140b954e0**>(obj2 + 8);
    vtbl2->fn30(obj2 + 8, arg);
}
}   // namespace f4m_140b954e0

// @f4 0x140b95530
namespace f4m_140b95530 {
void FUN_141b41d40(char**, const char*);
void FUN_142936bcc(char*);
char* FUN_14204bd30();
void FUN_14204cb90(char*, char*, uint32_t);
extern char DAT_142bcb9e0[];
extern char DAT_142bcc7e0[];
extern char* DAT_1458d0ac8;
extern char* DAT_145a66d70;
extern char* DAT_145a67390;
extern uint32_t DAT_145a66d78;
extern uint32_t DAT_145a67398;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140b95530(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a66d78;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a66d78 = value2;
        FUN_141b41d40(&DAT_145a66d70, "Cancel");
        FUN_142936bcc(DAT_142bcb9e0);
    }
    char* value6 = DAT_145a66d70;
    char* value7 = *reinterpret_cast<char**>(arg1);
    if (value7 != value6) {
        uint32_t value8 = DAT_145a67398;
        if ((value8 & 1) == 0) {
            uint32_t value9 = value8 | 1;
            DAT_145a67398 = value9;
            FUN_141b41d40(&DAT_145a67390, "Pipboy");
            FUN_142936bcc(DAT_142bcc7e0);
        }
        char* value13 = DAT_145a67390;
        char* value14 = *reinterpret_cast<char**>(arg1);
        if (value14 != value13) {
            return false;
        }
        char* value15 = DAT_1458d0ac8;
        char* result16 = FUN_14204bd30();
        FUN_14204cb90(value15, result16, 3);
        return true;
    }
    char* value18 = DAT_1458d0ac8;
    char* result19 = FUN_14204bd30();
    FUN_14204cb90(value18, result19, 3);
    return true;
}
}   // namespace f4m_140b95530

// @f4 0x140b955f0
namespace f4m_140b955f0 {
extern void* DAT_1459da218;
void FUN_140f42fe0(void* dispatcher, int command, int argument);

class PipboyMenu  // src: RTTI
{
public:
    int FUN_140b955f0(const bool& state);
};

int PipboyMenu::FUN_140b955f0(const bool& state)
{
    if (state) {
        FUN_140f42fe0(DAT_1459da218, 53, 2);
    } else {
        FUN_140f42fe0(DAT_1459da218, 70, 2);
    }
    return 0;
}
}   // namespace f4m_140b955f0

// @f4 0x140b95620
namespace f4m_140b95620 {
// src: PC_PDB_2019 0x140b95620
// Real name: PipboyMenu::ProcessEvent

extern "C" void FUN_140b8e950(void*);
extern "C" bool FUN_140c1ffd0(void*);
extern "C" void FUN_14128b670(void*, void*);
extern "C" void FUN_14128b720(void*, void*);
extern "C" void* FUN_141b41d40(void*, const char*);
extern "C" void* FUN_14204a890();
extern "C" void* FUN_14204aad0();
extern "C" void* FUN_14204b130();
extern "C" void* FUN_14204b670();
extern "C" void* FUN_14204bcd0();
extern "C" void* FUN_14204c570();
extern "C" void FUN_14210f6c0(void*, bool);
extern "C" int atexit(void (*)());

template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue = 0 };
class MenuOpenCloseEvent { public: BSFixedString MenuName; bool bOpening; };
template <class T> class BSTEventSource { public: char pad[88]; };
class PipboyMenu {
public:
    virtual BSEventNotifyControl ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>*);
    unsigned char pad[608];
};

// The menu base this event sink is embedded in, seen from PipboyMenu::this - 0xe0.
struct MenuBaseView {
    unsigned char pad0[0x258];
    unsigned char DisableInputCounter;        // +0x258
    unsigned char pad1[2];
    bool bPipboyHiddenByAnotherMenu;          // +0x25b
};

// The player-facing part of the menu object, from the PipboyMenu pointer.
struct PipboyMenuView {
    unsigned char pad0[0x17b];
    bool bPipboyHidden;                       // +0x17b
};

extern "C" void* DAT_1459d9dd0;               // PipboyManager* pinstanceS
extern "C" BSFixedString DAT_145a68330;       // BSFixedString strExamineMenuDisable
extern "C" unsigned int DAT_145a68338;        // init guard
extern "C" char DAT_142d23188[];              // "ExamineMenuDisable"
extern "C" void DAT_142bcf3b0();              // exit-time destructor



BSEventNotifyControl PipboyMenu::ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>* /*formal*/) {
    void* const pEvent = (void*)&arEvent;
    void* r8 = *(void**)FUN_14204a890();
    if (*(void**)pEvent != r8) {
        r8 = *(void**)FUN_14204aad0();
        if (*(void**)pEvent != r8) {
            void* rcx = *(void**)FUN_14204b130();
            if (*(void**)pEvent != rcx) {
                rcx = *(void**)FUN_14204b670();
                if (*(void**)pEvent != rcx) {
                    rcx = *(void**)FUN_14204bcd0();
                    if (*(void**)pEvent != rcx) {
                        rcx = *(void**)FUN_14204c570();
                        if (*(void**)pEvent != rcx) return kContinue;
                    }
                }
            }
        }
    }
    MenuBaseView* const pMenu = (MenuBaseView*)((char*)this - 0xe0);
    PipboyMenuView* const pView = (PipboyMenuView*)this;
    if (arEvent.bOpening)
        pMenu->DisableInputCounter++;
    else if (pMenu->DisableInputCounter)
        pMenu->DisableInputCounter--;

    if (*(void**)pEvent != *(void**)FUN_14204b130() &&
        *(void**)pEvent != *(void**)FUN_14204bcd0())
        return kContinue;

    if (!(DAT_145a68338 & 1)) {
        DAT_145a68338 |= 1;
        FUN_141b41d40(&DAT_145a68330, DAT_142d23188);
        atexit(&DAT_142bcf3b0);
    }

    if (arEvent.bOpening && *(void**)pEvent == *(void**)FUN_14204bcd0()) {
        FUN_14128b720((char*)DAT_1459d9dd0 + 0x40, &DAT_145a68330);
        FUN_140b8e950((char*)this + 0x80);
        pView->bPipboyHidden = 1;
        FUN_14210f6c0(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && FUN_140c1ffd0(DAT_1459d9dd0));
    } else if (!arEvent.bOpening) {
        FUN_14128b670((char*)DAT_1459d9dd0 + 0x40, &DAT_145a68330);
        pView->bPipboyHidden = 0;
        FUN_14210f6c0(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && FUN_140c1ffd0(DAT_1459d9dd0));
    }
    return kContinue;
}
}   // namespace f4m_140b95620

// @f4 0x140b957c0
namespace f4m_140b957c0 {
void FUN_141b41d40(char**, const char*);
void FUN_142936bcc(char*);
char* FUN_140b97d40();
char* FUN_140b97e00(char*);
char* FUN_140b97e60(char*);
extern char DAT_142bcf180[];
extern char DAT_142bcf1b0[];
extern char* DAT_145a682e0;
extern char* DAT_145a68310;
extern uint32_t DAT_145a68260;
extern uint32_t DAT_145a682e8;
extern uint32_t DAT_145a68318;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b957c0(char* arg0)
{
    uint32_t value1 = DAT_145a68318;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a68318 = value2;
        FUN_141b41d40(&DAT_145a68310, "QuickStats");
        FUN_142936bcc(DAT_142bcf1b0);
    }
    char* value6 = DAT_145a68310;
    char* value7 = *reinterpret_cast<char**>(arg0);
    if (value7 == value6) {
        DAT_145a68260 = 0;
        return;
    }
    uint32_t value8 = DAT_145a682e8;
    if ((value8 & 1) == 0) {
        uint32_t value9 = value8 | 1;
        DAT_145a682e8 = value9;
        FUN_141b41d40(&DAT_145a682e0, "QuickInventory");
        FUN_142936bcc(DAT_142bcf180);
    }
    char* value13 = DAT_145a682e0;
    char* value14 = *reinterpret_cast<char**>(arg0);
    if (value14 == value13) {
        DAT_145a68260 = 1;
        return;
    }
    char* result15 = FUN_140b97d40();
    char* value16 = *reinterpret_cast<char**>(result15);
    char* value17 = *reinterpret_cast<char**>(arg0);
    if (value17 == value16) {
        DAT_145a68260 = 2;
        return;
    }
    char* result18 = FUN_140b97e00(value16);
    char* value19 = *reinterpret_cast<char**>(result18);
    char* value20 = *reinterpret_cast<char**>(arg0);
    if (value20 == value19) {
        DAT_145a68260 = 3;
        return;
    }
    char* result21 = FUN_140b97e60(value19);
    uint32_t value22 = DAT_145a68260;
    char* value23 = *reinterpret_cast<char**>(result21);
    char* value24 = *reinterpret_cast<char**>(arg0);
    uint32_t value25 = value24 == value23 ? 4 : value22;
    DAT_145a68260 = value25;
}
}   // namespace f4m_140b957c0

// @f4 0x140b958d0
namespace f4m_140b958d0 {
namespace UserEvents
{
    enum INPUT_CONTEXT_ID { kContextPipboy = 5 };
}

class ControlMap
{
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};

class UI
{
public:
    void RefreshCursor();
};

class MenuCursor
{
public:
    void CenterCursor();
};

class BSInputDeviceManager;
bool FUN_141b2bf40(BSInputDeviceManager* self);

extern UI* DAT_1458d0898;
extern ControlMap* DAT_1459da210;
extern BSInputDeviceManager* DAT_145a5f668;
extern MenuCursor* DAT_145a67210;
extern unsigned DAT_145a68260;

class GameMenuBase
{
public:
    char pad00[0x58];
    unsigned int uiMenuFlags;           // 0x58
};

class PipboyMenu : public GameMenuBase
{
public:
    void RefreshCursor();

    char pad5c[0x259 - 0x5c];
    bool PipboyCursorEnabled;           // 0x259
    bool ShowingModalMessage;           // 0x25a
};

// src: PC_PDB_2019 0x140b958d0
void PipboyMenu::RefreshCursor()
{
    bool bShowCursor = false;
    if (DAT_145a68260 == 3 && !ShowingModalMessage)
        bShowCursor = true;
    if (!FUN_141b2bf40(DAT_145a5f668))
        bShowCursor = true;

    if (bShowCursor != PipboyCursorEnabled)
    {
        PipboyCursorEnabled = bShowCursor;
        if (bShowCursor)
        {
            if (FUN_141b2bf40(DAT_145a5f668))
                DAT_1459da210->PushInputContext(UserEvents::kContextPipboy);
            uiMenuFlags |= 4;
        }
        else
        {
            uiMenuFlags &= ~4u;
            if (FUN_141b2bf40(DAT_145a5f668))
                DAT_1459da210->PopInputContext(UserEvents::kContextPipboy);
        }
        DAT_1458d0898->RefreshCursor();
        if (PipboyCursorEnabled && FUN_141b2bf40(DAT_145a5f668))
            DAT_145a67210->CenterCursor();
    }
}
}   // namespace f4m_140b958d0

// @f4 0x140b959f0
namespace f4m_140b959f0 {
struct GlobalState_140b959f0 {
    uint8_t unk000[0x1a8];
    int unk1a8;
    uint8_t unk1ac[0x1c6 - 0x1ac];
    uint8_t flag1c6;
    uint8_t flag1c7;
};

struct ObjectState_140b959f0 {
    uint8_t unk000[0x258];
    uint8_t field258;
};

extern GlobalState_140b959f0* DAT_1459d9dd0;

bool FUN_140b959f0(ObjectState_140b959f0* obj)
{
    if (obj->field258 > 0)
        goto fail;

    {
        GlobalState_140b959f0* g = DAT_1459d9dd0;
        if (g->flag1c6 != 0)
            goto fail;
        if (g->flag1c7 != 0)
            goto fail;
        if (g->unk1a8 != 0)
            goto fail;
    }

    return true;

fail:
    return false;
}
}   // namespace f4m_140b959f0

// @f4 0x140b95a30
namespace f4m_140b95a30 {
void FUN_140b958d0(char*);
void FUN_1420b1d20(char*, char*, uint32_t, const char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b95a30(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x110));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x110)))[2]((arg0 + 0x110));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x130));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x130)))[2]((arg0 + 0x130));
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x148));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x148)))[2]((arg0 + 0x148));
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x160));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x160)))[2]((arg0 + 0x160));
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x178));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x178)))[2]((arg0 + 0x178));
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x190));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x190)))[2]((arg0 + 0x190));
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x1A8));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x1A8)))[2]((arg0 + 0x1A8));
    char* value15 = *reinterpret_cast<char**>((arg0 + 0x1C0));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x1C0)))[2]((arg0 + 0x1C0));
    char* value17 = *reinterpret_cast<char**>((arg0 + 0x220));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x220)))[2]((arg0 + 0x220));
    char* value19 = *reinterpret_cast<char**>((arg0 + 0x240));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x240)))[2]((arg0 + 0x240));
    FUN_140b958d0(arg0);
    uint32_t value22 = *reinterpret_cast<uint32_t*>((arg0 + 0x28));
    char* value23 = *reinterpret_cast<char**>((arg0 + 0x30));
    char* value24 = *reinterpret_cast<char**>((arg0 + 0x20));
    uint32_t value25 = value22 & 0x8f;
    bool value26 = value25 == 0xA;
    FUN_1420b1d20(value24, value23, 0, "InvalidateData", 0, 0, value26);
}
}   // namespace f4m_140b95a30

// @f4 0x140b95b10
namespace f4m_140b95b10 {
// Leaves a Pip-Boy page: notifies the page change, then releases the data bindings of that page's sub-menus.

// src: PC_PDB_2019 (class name)
class PipboySubMenu {
public:
    virtual ~PipboySubMenu();

    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class PipboyStatsMenu : public PipboySubMenu {
public:
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class PipboySpecialMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyPerksMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyInventoryMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyQuestMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyWorkshopMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyLogMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyMapMenu : public PipboySubMenu {
public:
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: PC_PDB_2019 (class name)
class PipboyRadioMenu : public PipboySubMenu {
public:
    // src: PC_PDB_2019 0x140b9b250
    void ToggleRadioMode();

    // Set while the radio page shows the alternate mode.  src: reasoned name
    bool radioModeActive;
};

// src: PC_PDB_2019 (class name)
class PipboyDataManager;

// Releases the data bindings registered for a sub-menu of the given page slot.
void FUN_140c064e0(PipboyDataManager* manager, PipboySubMenu* menu, uint32_t slot);

// Sends the page-change event for the given page.
void FUN_140b960f0(uint32_t page);

extern PipboyDataManager* DAT_1458d0af0;

// src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 0x14128c6e0
    void ClearModel();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint8_t unkE8;
};

// src: PC_PDB_2019 (class name)
class PipboyManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inventory3DManager inventory3DManager;
};

extern PipboyManager* DAT_1459d9dd0;

// src: PC_PDB_2019 (class name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}

// src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 0x141b28690
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};

extern ControlMap* DAT_1459da210;

// src: PC_PDB_2019 (class name)
class PipboyMenu {
private:
    void OnLeavePage(uint32_t page);

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    PipboyStatsMenu statsMenu;
    PipboySpecialMenu specialMenu;
    PipboyPerksMenu perksMenu;
    PipboyInventoryMenu inventoryMenu;
    PipboyQuestMenu questMenu;
    PipboyWorkshopMenu workshopMenu;
    PipboyLogMenu logMenu;
    PipboyMapMenu mapMenu;
    PipboyRadioMenu radioMenu;
};

// src: PC_PDB_2019 0x140b95b10
void PipboyMenu::OnLeavePage(uint32_t page)
{
    FUN_140b960f0(page);
    switch (page) {
    case 0:
        FUN_140c064e0(DAT_1458d0af0, &statsMenu, 0);
        FUN_140c064e0(DAT_1458d0af0, &specialMenu, 1);
        FUN_140c064e0(DAT_1458d0af0, &perksMenu, 2);
        DAT_1459da210->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(0x17));
        break;
    case 1:
        ++DAT_1459d9dd0->inventory3DManager.unkE8;
        DAT_1459d9dd0->inventory3DManager.ClearModel();
        FUN_140c064e0(DAT_1458d0af0, &inventoryMenu, 3);
        break;
    case 2:
        FUN_140c064e0(DAT_1458d0af0, &questMenu, 4);
        FUN_140c064e0(DAT_1458d0af0, &workshopMenu, 5);
        FUN_140c064e0(DAT_1458d0af0, &logMenu, 6);
        break;
    case 3:
        FUN_140c064e0(DAT_1458d0af0, &mapMenu, 7);
        break;
    case 4:
        if (radioMenu.radioModeActive) {
            radioMenu.ToggleRadioMode();
        }
        FUN_140c064e0(DAT_1458d0af0, &radioMenu, 8);
        break;
    }
}
}   // namespace f4m_140b95b10

// @f4 0x140b95ca0
namespace f4m_140b95ca0 {
// Stand-in for the menu base classes (GameMenuBase and two event sinks), 0xf0 bytes.
struct PipboyMenuBases
{
    void* vtbl;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    uint64_t unk30;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t unk40;  // +0x40
    uint64_t unk48;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    uint64_t unk60;  // +0x60
    uint64_t unk68;  // +0x68
    uint64_t unk70;  // +0x70
    uint64_t unk78;  // +0x78
    uint64_t unk80;  // +0x80
    uint64_t unk88;  // +0x88
    uint64_t unk90;  // +0x90
    uint64_t unk98;  // +0x98
    uint64_t unka0;  // +0xa0
    uint64_t unka8;  // +0xa8
    uint64_t unkb0;  // +0xb0
    uint64_t unkb8;  // +0xb8
    uint64_t unkc0;  // +0xc0
    uint64_t unkc8;  // +0xc8
    uint64_t unkd0;  // +0xd0
    uint64_t unkd8;  // +0xd8
    uint64_t unke0;  // +0xe0
    uint64_t unke8;  // +0xe8
};

namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;  // +0x00
    uint32_t Type;  // +0x08
    void* pData;  // +0x10
    void* DataAux;  // +0x18
};
} }

// Common shape of the page objects: vtable, then two pointers.
class PipboySubMenu
{
public:
    void* vtbl;  // +0x00
    void* unk08;  // +0x08
    void* unk10;  // +0x10
};

class PipboyStatsMenu : public PipboySubMenu
{
public:
    void* unk18;  // +0x18
};

class PipboySpecialMenu : public PipboySubMenu
{
};

class PipboyPerksMenu : public PipboySubMenu
{
};

class PipboyInventoryMenu : public PipboySubMenu
{
};

class PipboyQuestMenu : public PipboySubMenu
{
};

class PipboyWorkshopMenu : public PipboySubMenu
{
};

class PipboyLogMenu : public PipboySubMenu
{
};

class PipboyPlayerInfoMenu : public PipboySubMenu
{
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    uint64_t unk30;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t unk40;  // +0x40
    uint64_t unk48;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    bool CheckFastTravel(unsigned int aiIndex);
};

class PipboyRadioMenu : public PipboySubMenu
{
public:
    bool unk18;  // +0x18
    void ToggleRadioMode();
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_PIPBOY_STATS = 0x7e,
    DEFAULT_OBJECT_PIPBOY_INVENTORY = 0x7f,
    DEFAULT_OBJECT_PIPBOY_DATA = 0x80,
    DEFAULT_OBJECT_PIPBOY_MAP = 0x81
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_0 = 0,
        ACTIONPRIORITY_1 = 1,
        ACTIONPRIORITY_2 = 2
    };
};

class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class PipboyManager
{
public:
    void* vtbl;  // +0x000

    uint64_t unk008;  // +0x008
    uint64_t unk010;  // +0x010
    uint64_t unk018;  // +0x018
    uint64_t unk020;  // +0x020
    uint64_t unk028;  // +0x028
    uint64_t unk030;  // +0x030
    uint64_t unk038;  // +0x038
    uint64_t unk040;  // +0x040
    uint64_t unk048;  // +0x048
    uint64_t unk050;  // +0x050
    uint64_t unk058;  // +0x058
    uint64_t unk060;  // +0x060
    uint64_t unk068;  // +0x068
    uint64_t unk070;  // +0x070
    uint64_t unk078;  // +0x078
    uint64_t unk080;  // +0x080
    uint64_t unk088;  // +0x088
    uint64_t unk090;  // +0x090
    uint64_t unk098;  // +0x098
    uint64_t unk0a0;  // +0x0a0
    uint64_t unk0a8;  // +0x0a8
    uint64_t unk0b0;  // +0x0b0
    uint64_t unk0b8;  // +0x0b8
    uint64_t unk0c0;  // +0x0c0
    uint64_t unk0c8;  // +0x0c8
    uint64_t unk0d0;  // +0x0d0
    uint64_t unk0d8;  // +0x0d8
    uint64_t unk0e0;  // +0x0e0
    uint64_t unk0e8;  // +0x0e8
    uint64_t unk0f0;  // +0x0f0
    uint64_t unk0f8;  // +0x0f8
    uint64_t unk100;  // +0x100
    uint64_t unk108;  // +0x108
    uint64_t unk110;  // +0x110
    uint64_t unk118;  // +0x118
    uint64_t unk120;  // +0x120
    uint8_t unk128;  // +0x128
};

class PipboyDataManager;

extern PlayerControls* DAT_1459da218;
extern PipboyDataManager* DAT_1458d0af0;
extern PipboyManager* DAT_1459d9dd0;

// PipboyDataManager::UnregisterSink(rSink, aeGroup)
void FUN_140c064b0(PipboyDataManager* apManager, PipboySubMenu& rSink, unsigned int aeGroup);
// anonymous-namespace ProcessTutorialEvent(auiPageLeft)
void FUN_140b960f0(unsigned int auiPageLeft);

class PipboyMenu : public PipboyMenuBases
{
public:
    Scaleform::GFx::Value DataObj;  // +0xf0
    PipboyStatsMenu StatsMenuObj;  // +0x110
    PipboySpecialMenu SpecialMenuObj;  // +0x130
    PipboyPerksMenu PerksMenuObj;  // +0x148
    PipboyInventoryMenu InventoryMenuObj;  // +0x160
    PipboyQuestMenu QuestMenuObj;  // +0x178
    PipboyWorkshopMenu WorkshopMenuObj;  // +0x190
    PipboyLogMenu LogMenuObj;  // +0x1a8
    PipboyMapMenu MapMenuObj;  // +0x1c0
    PipboyRadioMenu RadioMenuObj;  // +0x220
    PipboyPlayerInfoMenu PlayerInfoMenuObj;  // +0x240
    uint8_t DisableInputCounter;  // +0x258
    bool PipboyCursorEnabled;  // +0x259
    bool ShowingModalMessage;  // +0x25a
    bool bPipboyHiddenByAnotherMenu;  // +0x25b
    bool PerformFastTravelCheck;  // +0x25c

private:
    void OnEnterPage(unsigned int aPage);
};

// src: PC_PDB_2019 0x140b95ca0
void PipboyMenu::OnEnterPage(unsigned int aPage)
{
    FUN_140b960f0(5);
    switch (aPage)
    {
    case 0:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_STATS, ActionInput::ACTIONPRIORITY_2);
        FUN_140c064b0(DAT_1458d0af0, StatsMenuObj, 0);
        FUN_140c064b0(DAT_1458d0af0, SpecialMenuObj, 1);
        FUN_140c064b0(DAT_1458d0af0, PerksMenuObj, 2);
        break;
    case 1:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_INVENTORY, ActionInput::ACTIONPRIORITY_2);
        if (DAT_1459d9dd0->unk128)
        {
            --DAT_1459d9dd0->unk128;
        }
        FUN_140c064b0(DAT_1458d0af0, InventoryMenuObj, 3);
        break;
    case 2:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_DATA, ActionInput::ACTIONPRIORITY_2);
        FUN_140c064b0(DAT_1458d0af0, QuestMenuObj, 4);
        FUN_140c064b0(DAT_1458d0af0, WorkshopMenuObj, 5);
        FUN_140c064b0(DAT_1458d0af0, LogMenuObj, 6);
        break;
    case 3:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_MAP, ActionInput::ACTIONPRIORITY_2);
        FUN_140c064b0(DAT_1458d0af0, MapMenuObj, 7);
        if (PerformFastTravelCheck)
        {
            MapMenuObj.CheckFastTravel((unsigned int)-1);
            PerformFastTravelCheck = false;
        }
        break;
    case 4:
        if (!RadioMenuObj.unk18)
        {
            RadioMenuObj.ToggleRadioMode();
        }
        FUN_140c064b0(DAT_1458d0af0, RadioMenuObj, 8);
        break;
    }
}
}   // namespace f4m_140b95ca0

// @f4 0x140b95e70
namespace f4m_140b95e70 {
extern uint32_t DAT_145a68260;
extern void* DAT_1459da218;

void FUN_140f42fe0(void* object, uint32_t value, uint32_t count);

void FUN_140b95e70()
{
    uint32_t value;

    switch (DAT_145a68260)
    {
    case 0:
        value = 0x7e;
        break;
    case 1:
        value = 0x7f;
        break;
    case 2:
        value = 0x80;
        break;
    case 3:
        value = 0x81;
        break;
    case 4:
        value = 0x85;
        break;
    default:
        return;
    }

    FUN_140f42fe0(DAT_1459da218, value, 2);
}
}   // namespace f4m_140b95e70

// @f4 0x140b95f60
namespace f4m_140b95f60 {
// The manager the slots are registered with (a global pointer); FUN_140c064e0 hands a slot to its list for an index
// below 11.
struct SlotManager;

extern SlotManager* DAT_1458d0af0;

// A registered slot of three pointers.
struct Slot
{
	void* m_first;   // 00
	void* m_second;  // 08
	void* m_third;   // 10
};

void FUN_140c064e0(SlotManager* a_manager, Slot* a_slot, int a_index);

// An object with ten slots: indices 0 to 6 at +0x110 to +0x1c0, index 8 at +0x220 and 9 at +0x240.
struct SlotOwner
{
	uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t unk100, unk108;                                                  // 100-10F
	Slot     m_slot0;   // 110
	uint64_t unk128;    // 128
	Slot     m_slot1;   // 130
	Slot     m_slot2;   // 148
	Slot     m_slot3;   // 160
	Slot     m_slot4;   // 178
	Slot     m_slot5;   // 190
	Slot     m_slot6;   // 1A8
	Slot     m_slot7;   // 1C0
	uint64_t unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218;  // 1D8-21F
	Slot     m_slot8;   // 220
	uint64_t unk238;    // 238
	Slot     m_slot9;   // 240

	void FUN_140b95f60();
};

// Registers the ten slots with the manager, 8 before 7.
void SlotOwner::FUN_140b95f60()
{
	FUN_140c064e0(DAT_1458d0af0, &m_slot0, 0);
	FUN_140c064e0(DAT_1458d0af0, &m_slot1, 1);
	FUN_140c064e0(DAT_1458d0af0, &m_slot2, 2);
	FUN_140c064e0(DAT_1458d0af0, &m_slot3, 3);
	FUN_140c064e0(DAT_1458d0af0, &m_slot4, 4);
	FUN_140c064e0(DAT_1458d0af0, &m_slot5, 5);
	FUN_140c064e0(DAT_1458d0af0, &m_slot6, 6);
	FUN_140c064e0(DAT_1458d0af0, &m_slot8, 8);
	FUN_140c064e0(DAT_1458d0af0, &m_slot7, 7);
	FUN_140c064e0(DAT_1458d0af0, &m_slot9, 9);
}
}   // namespace f4m_140b95f60
