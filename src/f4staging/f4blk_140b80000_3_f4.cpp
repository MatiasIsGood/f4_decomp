// src/f4staging/f4blk_140b80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <stdint.h>
#include <new>

// @f4 0x140b832b0
namespace f4m_140b832b0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : pObjectInterface(nullptr), Type(VT_Number) { mValue.number = number; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count) {
        return pObjectInterface->Invoke(mValue.object, result, name, args, count, IsDisplayObject());
    }

private:
    enum ValueType {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 1 << 6,
        VTC_TypeMask = 0x8f,
    };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
        bool Invoke(void* object, Value* result, const char* name, const Value* args, uint64_t count, bool displayObject);
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    virtual ~FunctionHandler();

private:
    unsigned int refCount;
};
}
}

class InputEvent {
public:
    virtual ~InputEvent();
    void SetHandled() const { handled = kHandled; }

private:
    enum HandleState { kUnhandled, kContinueProcessing, kHandled };
    unsigned int eventType;
    unsigned int device;
    InputEvent* next;
    unsigned char dispatchData[12];
    mutable HandleState handled;
};

class ThumbstickEvent : public InputEvent {
public:
    enum THUMBSTICK_ID { kLeft = 0xb, kRight = 0xc };

private:
    const char* userEvent;

public:
    THUMBSTICK_ID thumbstick;
    bool directionAvailable;
    float x;
    float y;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const ThumbstickEvent* event);

private:
    bool inputEventHandlingEnabled;
};

class IMenu : public Scaleform::GFx::FunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;
};

class HolotapeMenu : public IMenu {
public:
    void HandleEvent(const ThumbstickEvent* event) override;
};

extern float DAT_145b5b6d4;

// src: PC_PDB_2019 0x140b832b0
void HolotapeMenu::HandleEvent(const ThumbstickEvent* event) {
    Scaleform::GFx::Value args[] = {event->x, -event->y, DAT_145b5b6d4};
    menuObj.Invoke(event->thumbstick == ThumbstickEvent::kLeft ? "OnLeftStickInput" : "OnRightStickInput", nullptr,
                   args, 3);
    event->SetHandled();
}
}   // namespace f4m_140b832b0

// @f4 0x140b83410
namespace f4m_140b83410 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// A pooled string: equal strings share one entry.  src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

// Sent when a menu opens or closes.  src: PC_PDB_2019 (MenuOpenCloseEvent)
class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
}

namespace Scaleform {
namespace GFx {
class Movie;

// The base of the Flash callback handlers.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler
class FunctionHandler {
public:
    virtual ~FunctionHandler();

    void* pRefCountImpl;
};

// A user-interface value.  src: PC_PDB_2019 Scaleform::GFx::Value; f4decomp_symbols.json (ObjectInterface members)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    enum ValueType {
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    };
    uint64_t DataAux;
};
}
}

class BSGFxShaderFXTarget;
class ButtonHintBar;
struct UIShaderFXInfo;

// A BSTArray of pointers on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140b83410PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: PC_PDB_2019 SWFToCodeFunctionHandler
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
};

// The input handler part of a menu.  src: PC_PDB_2019 BSInputEventUser (layout)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    bool InputEventHandlingEnabled;
};

// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock (layout)
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown140b83410HUDMode {
    double AlignedBuffer;
    bool hasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    Unknown140b83410PointerArray ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    Unknown140b83410PointerArray CachedColorFXInfosA;
    Unknown140b83410PointerArray CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown140b83410HUDMode MenuHUDMode;
};

// The holotape menu.  src: PC_PDB_2019 HolotapeMenu (layout)
class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*);

    Unknown140b83410PointerArray RegisteredSoundsA;
    bool bUseOwnCursor;
    bool bIsMinigame;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(HolotapeMenu) == 264, "HolotapeMenu");

// Pauses or resumes a holotape minigame while the pause menu opens or closes.
// src: PC_PDB_2019 0x140b83410
BSEventNotifyControl HolotapeMenu::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*)
{
    if (bIsMinigame && arEvent.MenuName == InterfaceStrings::QPauseMenu()) {
        Scaleform::GFx::Value pauseArg(arEvent.bOpening);
        MenuObj.Invoke("Pause", nullptr, &pauseArg, 1);
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140b83410

// @f4 0x140b83550
namespace f4m_140b83550 {
class TESForm;

class BSFixedString
{
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    void* pData;
};

class ExtraTextDisplayData
{
public:
    const TESForm* GetTextPairValue(const BSFixedString& key) const;
};

class ExtraDataList
{
public:
    ExtraTextDisplayData* GetTextData() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

class TESObjectREFR
{
public:
    char pad00[0x100];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// Active terminal reference, retained until the terminal menu closes.
extern NiPointer<TESObjectREFR> DAT_145a68e40;

class HolotapeMenu
{
protected:
    const TESForm* GetTextReplaceForm(const char* apStringKey);
};

// src: PC_PDB_2019 0x140b83550
const TESForm* HolotapeMenu::GetTextReplaceForm(const char* apStringKey)
{
    ExtraTextDisplayData* textData = DAT_145a68e40 ? DAT_145a68e40->spExtraList->GetTextData() : nullptr;
    // Q14: Keep the result across the destruction of strKey.
    const TESForm* form = nullptr;
    if (textData) {
        BSFixedString strKey(apStringKey);
        form = textData->GetTextPairValue(strKey);
    }
    return form;
}
}   // namespace f4m_140b83550

// @f4 0x140b83650
namespace f4m_140b83650 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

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
        void ObjectRelease(Value* pval, void* pdata);
    };

    enum ValueType : uint32_t
    {
        VT_Number = 5,
        VT_String = 6
    };

    union ValueUnion
    {
        double NValue;
        const char* pString;
        void* pData;
    };

    void SetNumber(float val)
    {
        if ((static_cast<uint8_t>(Type >> 6) & 1) != 0)
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = nullptr;
        }
        Type = VT_Number;
        mValue.NValue = val;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

class TESForm
{
public:
    virtual void VFunc00() const;
    virtual void VFunc01() const;
    virtual void VFunc02() const;
    virtual void VFunc03() const;
    virtual void VFunc04() const;
    virtual void VFunc05() const;
    virtual void VFunc06() const;
    virtual void VFunc07() const;
    virtual void VFunc08() const;
    virtual void VFunc09() const;
    virtual void VFunc10() const;
    virtual void VFunc11() const;
    virtual void VFunc12() const;
    virtual void VFunc13() const;
    virtual void VFunc14() const;
    virtual void VFunc15() const;
    virtual void VFunc16() const;
    virtual void VFunc17() const;
    virtual void VFunc18() const;
    virtual void VFunc19() const;
    virtual void VFunc20() const;
    virtual void VFunc21() const;
    virtual void VFunc22() const;
    virtual void VFunc23() const;
    virtual void VFunc24() const;
    virtual void VFunc25() const;
    virtual void VFunc26() const;
    virtual void VFunc27() const;
    virtual void VFunc28() const;
    virtual void VFunc29() const;
    virtual void VFunc30() const;
    virtual void VFunc31() const;
    virtual void VFunc32() const;
    virtual void VFunc33() const;
    virtual void VFunc34() const;
    virtual void VFunc35() const;
    virtual void VFunc36() const;
    virtual void VFunc37() const;
    virtual void VFunc38() const;
    virtual void VFunc39() const;
    virtual void VFunc40() const;
    virtual void VFunc41() const;
    virtual void VFunc42() const;
    virtual void VFunc43() const;
    virtual void VFunc44() const;
    virtual void VFunc45() const;
    virtual void VFunc46() const;
    virtual void VFunc47() const;
    virtual void VFunc48() const;
    virtual void VFunc49() const;
    virtual void VFunc50() const;
    virtual void VFunc51() const;
    virtual void VFunc52() const;
    virtual const char* GetTextReplaceString(const BSFixedString& arKey) const;

    uint8_t aPad08[0x12];
    uint8_t cFormType;
    uint8_t aPad1B[0x15];
};

class TESGlobal : public TESForm
{
public:
    float fValue;
};

class HolotapeMenu
{
protected:
    const TESForm* GetTextReplaceForm(const char* apStringKey);
    void GetTextReplaceValue(const char* apStringKey, Scaleform::GFx::Value* apReturnVal);
};

static inline void AssignValueString(Scaleform::GFx::Value* apVal, const char* apText)
{
    if ((static_cast<uint8_t>(apVal->Type >> 6) & 1) != 0)
    {
        apVal->pObjectInterface->ObjectRelease(apVal, apVal->mValue.pData);
        apVal->pObjectInterface = nullptr;
    }
    apVal->Type = Scaleform::GFx::Value::VT_String;
    apVal->mValue.pString = apText;
}

// src: PC_PDB_2019 0x140b83650
void HolotapeMenu::GetTextReplaceValue(const char* apStringKey, Scaleform::GFx::Value* apReturnVal)
{
    const TESForm* pForm = GetTextReplaceForm(apStringKey);
    if (pForm)
    {
        if (pForm->cFormType == 0x0B)
        {
            apReturnVal->SetNumber(static_cast<const TESGlobal*>(pForm)->fValue);
        }
        else
        {
            AssignValueString(apReturnVal, pForm->GetTextReplaceString(BSFixedString(apStringKey)));
        }
    }
}
}   // namespace f4m_140b83650

// @f4 0x140b83dd0
namespace f4m_140b83dd0 {
// FUN_140b83dd0: fills a run of slots of an array of string pairs with copies of one pair, building each copy in
// place. BSFixedString's copy constructor is bound by name; the pair and the array are private stand-ins in own
// words.

class BSFixedString  // src: symbol map
{
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct StringPair
{
    BSFixedString first;
    BSFixedString second;
};

struct StringPairArray
{
    void FUN_140b83dd0(uint32_t start, uint32_t count, const StringPair& value);

    StringPair* entries;
};

void StringPairArray::FUN_140b83dd0(uint32_t start, uint32_t count, const StringPair& value)
{
    StringPair* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) StringPair(value);
}
}   // namespace f4m_140b83dd0
