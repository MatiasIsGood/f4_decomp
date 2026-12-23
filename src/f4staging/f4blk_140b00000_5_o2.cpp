// src/f4staging/f4blk_140b00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>

// @f4 0x140b05080
namespace f4m_140b05080 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

extern char DAT_142d1ad68[];
unsigned __int64 FUN_141b42850(void*);
unsigned __int64 FUN_141b42900(void*);
void FUN_1420f10c0(Object*, void*, unsigned __int64);

void FUN_140b05080(Object* apThis)
{
	unsigned __int64 r0 = FUN_141b42850(&apThis->k40);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141b42900(&apThis->k40);
	FUN_1420f10c0(apThis, DAT_142d1ad68, r1);
}
}   // namespace f4m_140b05080

// @f4 0x140b050d0
namespace f4m_140b050d0 {
void FUN_1420f1130(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b050d0(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x91)) = p1;
    FUN_1420f1130(p0, "ButtonDisabled", p1);
}
}   // namespace f4m_140b050d0

// @f4 0x140b050f0
namespace f4m_140b050f0 {
void FUN_1420f1130(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b050f0(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x92)) = p1;
    FUN_1420f1130(p0, "SecondaryButtonDisabled", p1);
}
}   // namespace f4m_140b050f0

// @f4 0x140b05110
namespace f4m_140b05110 {
void FUN_1420f1130(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b05110(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x93)) = p1;
    FUN_1420f1130(p0, "ButtonVisible", p1);
}
}   // namespace f4m_140b05110

// @f4 0x140b05130
namespace f4m_140b05130 {
// FUN_140b05130: sets the button-flashing state and forwards it to the movie's
// "ButtonFlashing" property.

struct FlashingWidget
{
    void FUN_140b05130(bool a_flashing);
    void FUN_1420f1130(const char* a_property, bool a_value);

    unsigned char pad00[0x94];
    bool flashing;
};

void FlashingWidget::FUN_140b05130(bool a_flashing)
{
    flashing = a_flashing;
    FUN_1420f1130("ButtonFlashing", a_flashing);
}
}   // namespace f4m_140b05130

// @f4 0x140b05390
namespace f4m_140b05390 {
void FUN_140b04d90(char*);
void FUN_140b04fb0(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b05390(char* p0)
{
    FUN_140b04d90(p0);
    FUN_140b04fb0((p0 + 0x98), p0);
}
}   // namespace f4m_140b05390

// @f4 0x140b053c0
namespace f4m_140b053c0 {
namespace Scaleform { namespace GFx {
class Value;
class FunctionHandler
{
public:
    struct Params;
};
} }

class BSGFxObject
{
public:
    bool Invoke(const char* methodName, Scaleform::GFx::Value* result);
};

class ButtonHintDataWithClone : public BSGFxObject
{
public:
    void FUN_140b053c0(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Handler registered under the name "onTextClick": passes the click on to the movie object.
void ButtonHintDataWithClone::FUN_140b053c0(const Scaleform::GFx::FunctionHandler::Params&)
{
    Invoke("onTextClick", nullptr);
}
}   // namespace f4m_140b053c0

// @f4 0x140b056d0
namespace f4m_140b056d0 {
struct Localm28;
struct Object;

struct Localm28
{
	char pad00[0x20];
};

struct Member58_Object
{
	char data[0x10];
};

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
	char pad44[0x14];
	Member58_Object k58;
	Member68_Object k68;
};

extern char DAT_142d1aee8[];
unsigned __int64 FUN_1420f0690(void*, void*, unsigned int, unsigned int);
void FUN_1420f0710(Object*, unsigned __int64, unsigned __int64);
void FUN_141b427e0(void*);
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);

Object* FUN_140b056d0(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 r0 = FUN_1420f0690(&kLocalm28, DAT_142d1aee8, 0, 0);
	FUN_1420f0710(apThis, auiArg1, r0);
	FUN_141b427e0(&kLocalm28);
	apThis->u38 = 0;
	apThis->u40 = 0;
	FUN_141b10fd0(&apThis->k58);
	FUN_141b10d00(&apThis->k68);
	return apThis;
}
}   // namespace f4m_140b056d0

// @f4 0x140b05a20
namespace f4m_140b05a20 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a5b50(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->FUN_1420a5b50(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool FUN_1420f0a60(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);
    // BSGFxObject::ClearElements  // src: modding community (Buffout 4 PDB)
    void FUN_1420f0c80();
};

// One button hint.  src: modding community (Buffout 4 PDB)
struct ButtonHintDataWithClone;

// The button hints of a menu: a movie array of buttons.  src: modding community (Buffout 4 PDB)
class ButtonHintDataVector : public BSGFxObject {
public:
    // The hints, each owned by the array.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct HintArray {
        // BSTArray<std::unique_ptr<ButtonHintDataWithClone>,BSTArrayHeapAllocator>::Clear  // src: modding community (Buffout 4 PDB)
        void FUN_140b080b0(bool freeMemory);

        uint8_t storage[0x18];
    };

    // ButtonHintDataVector::ClearSourceButtons  // src: modding community (Buffout 4 PDB)
    void ClearSourceButtons();

    uint8_t pad020[0x18];  // src: reasoned (the source buttons start at +0x38)
    Scaleform::GFx::Value sourceButtons;
    HintArray hints;  // src: reasoned (+0x58)
};

// Forgets the source buttons and every hint, then empties the movie array.
void ButtonHintDataVector::ClearSourceButtons()
{
    sourceButtons.SetUndefined();
    hints.FUN_140b080b0(false);
    FUN_1420f0c80();
}
}   // namespace f4m_140b05a20

// @f4 0x140b05a80
namespace f4m_140b05a80 {
class ButtonBarMenuUpdateEvent;
class BSGFxShaderFXTarget;
class BSGFxDisplayObject;

extern "C" {
extern void* DAT_1458de410;
extern void* DAT_1458cec18;
extern void* DAT_145a67030;
extern char DAT_145a67040[0x68];
}

void FUN_140b324e0(void* menu);
void FUN_140b07140(void* sink);
bool FUN_142110ad0(void* scaleformMgr, void* menu, void* moviePtr, const char* menuName, const char* rootPath, uint32_t scaleMode, float backgroundAlpha);
void FUN_140b06e50(void* targetPtr, void* movie);
void FUN_140b06da0(void* filterHolderPtr, void* menuObj);
void FUN_140b326d0(void* menu, void* filterHolder, const char* path, uint32_t colorType);
void FUN_140b06cd0(void* targetPtr, void* filterHolder, const char* path);
void FUN_1420f1d90(void* shaderFXTarget, uint32_t colorType, float alpha);
void* FUN_14210dbe0(void* displayInfo, void* displayObject);
void FUN_14210dfb0(void* displayInfo, bool visible);
void FUN_14210dd70(void* displayInfo);
void FUN_140b06c00(void* textFieldPtr, void* parentTarget, const char* path);
void FUN_14210d680(void* textField, const char* text);
void* FUN_140b07200(void* storage, void* globalEvent);
void FUN_140b08c20(void* eventSource, void* eventSink);

struct BSDisplayInfo {
    uint8_t data[0x1c8];
};

struct SaveLoadMessageSink {
    SaveLoadMessageSink() {
        FUN_140b07140(this);
    }

    uint8_t data[0x30];
};

struct BSTArrayShaderFXTarget {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void PushBack(BSGFxShaderFXTarget* const& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(BSGFxShaderFXTarget*));
        BSGFxShaderFXTarget** slot = static_cast<BSGFxShaderFXTarget**>(allocator.data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

class __declspec(novtable) GameMenuBase {
public:
    GameMenuBase() {
        FUN_140b324e0(this);
    }
    virtual void HandleSWFFunction();
    uint64_t refCountPad;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void HandleInputEvent();
    uint8_t inputEventHandlingEnabled;
    uint8_t pad19[7];
    uint8_t menuObj[0x20];
    void* uiMovie;
    uint64_t customRendererName;
    uint64_t menuName;
    uint32_t menuFlags;
    uint32_t pad5c;
    uint32_t pad60;
    uint8_t depthPriority;
    uint8_t pad65[0xb];
    BSTArrayShaderFXTarget shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    BSGFxShaderFXTarget* buttonHintBar;
    uint8_t pad98[0x48];
};

template <class T>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent();
};

class ButtonBarMenu : public GameMenuBase, public BSInputEventUser, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    ButtonBarMenu();

    void* codeObject;
    BSGFxShaderFXTarget* messageHolder;
    BSGFxDisplayObject* messageTextField;
    SaveLoadMessageSink saveLoadMessageSink;
    bool showingMessage;
};

// src: RTTI
ButtonBarMenu::ButtonBarMenu()
    : codeObject(0),
      messageHolder(0),
      messageTextField(0),
      saveLoadMessageSink()
{
    menuFlags |= 0x80c900;
    showingMessage = false;
    depthPriority = 0x10;
    FUN_142110ad0(DAT_1458de410, this, &uiMovie, "ButtonBarMenu", "root1", 2, 0.0f);
    FUN_140b06e50(&codeObject, uiMovie);
    FUN_140b06da0(&filterHolder, menuObj);
    BSGFxShaderFXTarget* holder = filterHolder;
    FUN_140b326d0(this, holder, "ButtonBarHolder_mc.ButtonHintBar_mc", 2);
    FUN_140b06cd0(&messageHolder, holder, "PromptMenuPanel_mc.MessageHolder_mc");

    BSGFxShaderFXTarget* msgHolder = messageHolder;
    shaderFXObjects.PushBack(msgHolder);

    FUN_1420f1d90(msgHolder, 2, 1.0f);

    BSDisplayInfo displayInfo;
    FUN_14210dfb0(FUN_14210dbe0(&displayInfo, msgHolder), false);
    FUN_14210dd70(&displayInfo);

    FUN_140b06c00(&messageTextField, msgHolder, "textField");
    FUN_14210d680(messageTextField, 0);

    void* eventSource = DAT_145a67030;
    if (!eventSource) {
        eventSource = FUN_140b07200(&DAT_145a67040, static_cast<char*>(DAT_1458cec18) + 0x10);
        DAT_145a67030 = eventSource;
    }
    FUN_140b08c20(static_cast<char*>(eventSource) + 0x10, static_cast<BSTEventSink<ButtonBarMenuUpdateEvent>*>(this));
}
}   // namespace f4m_140b05a80

// @f4 0x140b05de0
namespace f4m_140b05de0 {
uint64_t FUN_1420f1d90(uint64_t, uint32_t, float);
uint64_t FUN_140b05740(uint64_t, uint64_t);
uint64_t FUN_1420f0a60(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1420b9c30(uint64_t, uint64_t, uint64_t);

extern float DAT_142c48d60;
extern unsigned char DAT_142d132c8[];

void FUN_140b05de0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    const float value2 = DAT_142c48d60;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    FUN_1420f1d90(value4, value3, value2);
    FUN_140b05740(value1, arg2 + 0xb0);
    localState1.value1 = 0;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    localState1.value2 = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    localState1.value3 = value10;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    localState1.value4 = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if ((static_cast<uint8_t>((value14 >> 6)) & 1) == 0) {
        const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
        const uint64_t callResult3 = FUN_1420f0a60((value15 + 8), reinterpret_cast<uintptr_t>(DAT_142d132c8), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
        const uint32_t value17 = localState1.value2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
        if ((static_cast<uint8_t>((value17 >> 6)) & 1) == 0) {
            return;
        }
        const uint64_t value19 = localState1.value3;
        const uint64_t value20 = localState1.value1;
        const uint64_t callResult4 = FUN_1420b9c80(value20, reinterpret_cast<uintptr_t>(&localState1), value19);
        return;
    }
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value1);
    localState1.value1 = value15;
    const uint64_t callResult3 = FUN_1420b9c30(value15, reinterpret_cast<uintptr_t>(&localState1), value10);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    const uint64_t callResult4 = FUN_1420f0a60((value18 + 8), reinterpret_cast<uintptr_t>(DAT_142d132c8), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value20 = localState1.value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
    if ((static_cast<uint8_t>((value20 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value22 = localState1.value3;
    const uint64_t value23 = localState1.value1;
    FUN_1420b9c80(value23, reinterpret_cast<uintptr_t>(&localState1), value22);
    return;
}
}   // namespace f4m_140b05de0

// @f4 0x140b05ed0
namespace f4m_140b05ed0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apVal, void* apData) throw();
        void ObjectRelease(Value* apVal, void* apData) throw();
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* mExtra;

    bool IsManaged() const { return (Type >> 6) & 1; }
    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), mExtra(other.mExtra) {
        if (IsManaged()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue);
        }
    }
    ~Value() {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue);
    }
    void SetUndefined() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    bool operator==(const Value& other) const throw();
};
}
}

class ButtonHintDataWithClone;

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool freeMem) throw();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    void* unknown20;
    void* unknown28;
    void* unknown30;
    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator> hints;

    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count) throw();
    void ClearElements() throw();
};

struct ButtonHintBar {
    char unused[0xb0];
    Scaleform::GFx::Value SourceButtons;
};

struct MovieHolder {
    void* header;
    BSGFxObject root;
};

struct GameMenuBase {
    char unused[0x58];
    unsigned int flags;
    char unused2[0x34];
    struct MovieHolder* movie;
};

struct ButtonBarMenu : GameMenuBase {
    char unused3[0x50];
    BSGFxObject* spButtonHintDataVector;
    char unused4[0x40];
    bool QueueCollectGarbage;
    void HideButtons(const ButtonHintBar& arSourceButtonBar);
};

// src: PC_PDB_2019 0x140b05ed0
void ButtonBarMenu::HideButtons(const ButtonHintBar& arSourceButtonBar) {
    BSGFxObject* hintObject = spButtonHintDataVector;
    if (hintObject->SourceButtons == arSourceButtonBar.SourceButtons) {
        hintObject->SourceButtons.SetUndefined();
        hintObject->hints.Clear(false);
        hintObject->ClearElements();
        Scaleform::GFx::Value gfxParamsA(*hintObject);
        movie->root.Invoke("SetButtonHintData", 0, &gfxParamsA, 1);
        flags &= 0xfffffbfb;
        QueueCollectGarbage = true;
    }
}
}   // namespace f4m_140b05ed0

// @f4 0x140b05ff0
namespace f4m_140b05ff0 {
struct A2
{
    uint8_t  m_auGap00[8];
    uint32_t m_uField8;
    uint8_t  m_auGap0c[4];
    uint32_t m_uField10;
};

struct Self
{
    uint8_t m_auGap00[0x48];
    uint8_t m_uFlags48;
};

extern "C" bool FUN_14210f6f0(void* self, A2* a2);

bool FUN_140b05ff0(Self* self, A2* a2)
{
    return (self->m_uFlags48 & 4) > 0
        && (FUN_14210f6f0(self, a2)
            || (a2->m_uField8 == 1 && a2->m_uField10 == 1));
}
}   // namespace f4m_140b05ff0
