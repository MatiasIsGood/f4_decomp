// src/f4staging/f4blk_141260000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14126b0e0
namespace f4m_14126b0e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14126b0e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126b0e0

// @f4 0x14126b130
namespace f4m_14126b130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14126b130(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14126b130

// @f4 0x14126b780
namespace f4m_14126b780 {
struct Object_14126b780;
bool FUN_14210f6f0(Object_14126b780* object, void* item); // base check
bool FUN_141b2bf40(void* manager);

extern void* DAT_145a5f668;

// An entry whose kind sits at 0x10.
struct Item_14126b780
{
    uint8_t  unk00[0x10];
    uint32_t kind; // 0x10
};

struct Object_14126b780
{
    bool FUN_14126b780(Item_14126b780* item);
};

bool Object_14126b780::FUN_14126b780(Item_14126b780* item)
{
    return FUN_14210f6f0(this, item) || (item->kind == 2 && !FUN_141b2bf40(DAT_145a5f668));
}
}   // namespace f4m_14126b780

// @f4 0x14126ba80
namespace f4m_14126ba80 {
void FUN_142110390(void*, const char*, int);

void FUN_14126ba80(void* apArg1)
{
    FUN_142110390(apArg1, "registerObjects", 0);
    FUN_142110390(apArg1, "onButtonRelease", 1);
    FUN_142110390(apArg1, "OnSpeechChallengeAnimComplete", 2);
}
}   // namespace f4m_14126ba80

// @f4 0x14126bad0
namespace f4m_14126bad0 {

namespace Scaleform {
namespace GFx {

class Movie;

// A value passed between the game and a Flash movie.  src: PC_PDB_2019 Scaleform::GFx::Value
class Value {
public:
    class ObjectInterface;

    enum ValueType {
        VT_UInt = 4,
        VTC_TypeMask = 0x8f
    };

    union ValueUnion {
        uint32_t UInt;
        void* pData;
    };

    bool IsUInt() const { return (Type & VTC_TypeMask) == VT_UInt; }
    uint32_t GetUInt() const { return mValue.UInt; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A call from a Flash movie into the game.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler::Params
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };
};

}
}

// A display object of a menu movie with shader effects.  src: PC_PDB_2019 BSGFxShaderFXTarget
class BSGFxShaderFXTarget;

// src: f4decomp_symbols.json (BSGFxObject::make_unique_ptr)
class BSGFxObject {
public:
    template <class T, class V>
    static void make_unique_ptr(std::unique_ptr<T>& arPtr, V& arValue);
};

enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {
};

// Runs the topics of the current conversation.  src: f4decomp_symbols.json (MenuTopicManager::OnMenuButtonPress)
class MenuTopicManager {
public:
    void OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType);
};

extern MenuTopicManager* DAT_1458ceb30;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14126bad0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSGFxShaderFXTarget*> on the heap allocator.
struct Unknown14126bad0Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(BSGFxShaderFXTarget* item)
    {
        Unknown14126bad0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSGFxShaderFXTarget*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<BSGFxShaderFXTarget**>(data) + index) BSGFxShaderFXTarget*(item);
    }
};

// The base of every menu (only the fields of GameMenuBase this function reaches are typed).  src: PC_PDB_2019 IMenu
class IMenu {
public:
    void* vtable;
    void* SWFToCodeFunctionHandlerData;
    void* BSInputEventUserVtable;
    bool bInputEventHandlingEnabled;
    Scaleform::GFx::Value MenuObj;
    void* pUIMovie;
    const char* CustomRendererName;
    const char* MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// src: PC_PDB_2019 GameMenuBase
class GameMenuBase : public IMenu {
public:
    Unknown14126bad0Array ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    void* pButtonHintBar_mc;
    uint8_t CachedColorFXInfosA[0x18];
    uint8_t CachedBackgroundFXInfosA[0x18];
    void* CachedQuadsLock;
    const char* MenuHUDMode;
    bool MenuHUDModeSet;
};

// The conversation menu.  src: PC_PDB_2019 DialogueMenu
class DialogueMenu : public GameMenuBase {
public:
    void Call(const Scaleform::GFx::FunctionHandler::Params& params);

protected:
    void OnSpeechChallengeAnimComplete();
    void SetClipColorByDifficulty(BSGFxShaderFXTarget& arTarget, uint8_t aucDifficulty, bool abSelected);

public:

    std::unique_ptr<BSGFxShaderFXTarget> DialogueButtonObjs[4];
    std::unique_ptr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;
};

// Handles the calls of the dialogue movie: 0 registers the four buttons and the speech challenge animation, 1 presses
// a response button, 2 ends the speech challenge animation.  src: PC_PDB_2019 0x14126bad0
void DialogueMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 5) {
            std::unique_ptr<BSGFxShaderFXTarget>* button = DialogueButtonObjs;
            for (uint32_t i = 0; i < 4; ++button, ++i) {
                BSGFxObject::make_unique_ptr(*button, params.pArgs[i]);
                SetClipColorByDifficulty(**button, 0, false);
                ShaderFXObjectsA.Add(button->get());
            }
            BSGFxObject::make_unique_ptr(SpeechChallengeAnimObj, params.pArgs[4]);
            SetClipColorByDifficulty(*SpeechChallengeAnimObj, 0, false);
            ShaderFXObjectsA.Add(SpeechChallengeAnimObj.get());
        }
        break;
    case 1:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < 4) {
            DAT_1458ceb30->OnMenuButtonPress(static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(params.pArgs[0].GetUInt()));
        }
        break;
    case 2:
        OnSpeechChallengeAnimComplete();
        break;
    }
}
}   // namespace f4m_14126bad0

// @f4 0x14126bc80
namespace f4m_14126bc80 {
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

// A HUD mode.  src: modding community (Buffout 4 PDB)
struct HUDModeType;

namespace HUDMode {
// HUDMode::QDialogueMode  // src: modding community (Buffout 4 PDB)
HUDModeType& FUN_140a4ff60();
}

namespace SendHUDMessage {
// SendHUDMessage::SetHUDMode  // src: modding community (Buffout 4 PDB)
void FUN_140ae2070(HUDModeType& mode, bool on);
}

// The dialogue menu.  src: RTTI
class DialogueMenu {
public:
    // DialogueMenu::SetIsLookingAtSpeaker  // src: modding community (Buffout 4 PDB)
    void SetIsLookingAtSpeaker(bool looking);
    // DialogueMenu::UpdateInputContext  // src: modding community (Buffout 4 PDB)
    void FUN_14126be00();

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    uint8_t pad040[0x124];  // src: reasoned (the flag is at +0x164)
    bool isLookingAtSpeaker;
};

// The menu is usable only while the player looks at the speaker; the dialogue HUD mode follows it.
void DialogueMenu::SetIsLookingAtSpeaker(bool looking)
{
    if (isLookingAtSpeaker != looking) {
        isLookingAtSpeaker = looking;
        menuObj.Invoke(looking ? "EnableMenu" : "DisableMenu", 0, 0, 0);
        SendHUDMessage::FUN_140ae2070(HUDMode::FUN_140a4ff60(), isLookingAtSpeaker);
        FUN_14126be00();
    }
}
}   // namespace f4m_14126bc80

// @f4 0x14126bd10
namespace f4m_14126bd10 {
struct ColorEffect;

extern uint32_t DAT_143805f80;
extern uint32_t DAT_143805f98;
extern uint32_t DAT_143805fb0;
extern uint32_t DAT_143806010;
extern uint32_t DAT_143806028;
extern uint32_t DAT_143806040;
extern uint32_t DAT_1438060a0;
extern uint32_t DAT_1438060b8;
extern uint32_t DAT_1438060d0;

void FUN_1420f1d90(ColorEffect* effect, uint32_t preset, float strength);
void FUN_1420f1e00(ColorEffect* effect, uint32_t red, uint32_t green, uint32_t blue, float strength);

struct EffectController
{
    void FUN_14126bd10(ColorEffect* effect, uint8_t palette, bool dimmed);
};

void EffectController::FUN_14126bd10(ColorEffect* effect, uint8_t palette, bool dimmed)
{
    const float strength = dimmed ? 0.4f : 1.0f;
    switch (palette)
    {
        case 0:
            return FUN_1420f1d90(effect, 2, strength);
        case 1:
        case 4:
        case 5:
            FUN_1420f1e00(effect, DAT_143805f80, DAT_143805f98, DAT_143805fb0, strength);
            break;
        case 2:
        case 6:
            FUN_1420f1e00(effect, DAT_143806010, DAT_143806028, DAT_143806040, strength);
            break;
        case 3:
        case 7:
            FUN_1420f1e00(effect, DAT_1438060a0, DAT_1438060b8, DAT_1438060d0, strength);
            break;
    }
}
}   // namespace f4m_14126bd10

// @f4 0x14126bf00
namespace f4m_14126bf00 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_14126bf00
{
    explicit BSAutoLock_14126bf00(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_14126bf00() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct State_14126bf00
{
    void FUN_14126c730() throw();

    char pad00[8];
    union
    {
        struct
        {
            uint8_t flagA;      // 0x08
            uint8_t flagB;      // 0x09
        };
        uint16_t flags;
    };
    char pad0a[2];
    BSSpinLock lock;            // 0x0c
};

class Owner_14126bf00
{
public:
    void FUN_14126bf00();

    char pad00[0x140];
    State_14126bf00 state;      // 0x140
};

void Owner_14126bf00::FUN_14126bf00()
{
    State_14126bf00* s = &state;
    BSAutoLock_14126bf00 guard(&s->lock);
    if (s->flagB)
        s->flagA = 0;
    else
        { s->flagA = 0; s->flagB = 1; }
    s->FUN_14126c730();
}
}   // namespace f4m_14126bf00
