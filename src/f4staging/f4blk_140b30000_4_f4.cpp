// src/f4staging/f4blk_140b30000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140b34480
namespace f4m_140b34480 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class GenericMenu : public IMenu {
public:
    // GenericMenu::GenericMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    GenericMenu* FUN_140b33280(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pGenericMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a GenericMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<GenericMenu, &g_pGenericMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0xF0);  // sizeof(GenericMenu)
    if (memory) {
        return static_cast<GenericMenu*>(memory)->FUN_140b33280(message);
    }
    return 0;
}
}   // namespace f4m_140b34480

// @f4 0x140b34630
#pragma push_macro("SF_INLINE")
namespace f4m_140b34630 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ApplyColorUpdateEvent;

// The Scaleform callbacks an object takes.  src: PC_PDB_2019 (class name)
namespace Scaleform {
namespace GFx {
// A Scaleform callback.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of a callback.  src: PC_PDB_2019 (struct name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform
// The engine's shared string that ignores case.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedStringCS(const char* text);
    ~BSFixedStringCS();
    const char* data;
};
class UsesBSGFXFunctionHandler {
public:
    // Adds a callback the movie can call by name.  src: PC_PDB_2019 (bound name)
    template <class T>
    void AddFunction(T& object, void (T::*function)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name);
    uint8_t pad00[0x18];
};
// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
    void SetMemberString(const char* name, const char* value);
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    // src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    BSGFxDisplayObject* pParentDisplayObject;   // +40
    uint8_t InitialState[8];                    // +48
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);
    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB) 0x140a22ce0
    void FUN_140a22ce0();

    uint8_t padB0[0x38];
    float fadeTime;   // +E8  src: reasoned
    uint8_t padEC[0xC];
};

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // nsHUDModes::QHitIndicatorModesA  // src: PC_PDB_2019 0x140a4f930
    const HUDModeInitParams& FUN_140a4f930();
}

// The HUD's hit indicator.  src: PC_PDB_2019 (class name and base)
class FlashHitIndicator : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    FlashHitIndicator(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~FlashHitIndicator();
    // The movie's call when the hit animation ends.  src: reasoned
    void FUN_140b34760(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Builds the HUD's hit indicator with its HUD modes and the callback for the end of its animation.
// src: PC_PDB_2019 0x140b34630
FlashHitIndicator::FlashHitIndicator(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::FUN_140a4f930())
{
    fadeTime = 100000.0f;
    AddFunction(*this, &FlashHitIndicator::FUN_140b34760, BSFixedStringCS("onAnimationComplete"));
}
}   // namespace f4m_140b34630
#pragma pop_macro("SF_INLINE")

// @f4 0x140b347e0
namespace f4m_140b347e0 {
namespace Scaleform {
namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_Boolean = 2, VT_Number = 5, VT_String = 6 };
    ObjectInterface* objectInterface;
    ValueType type;
    union ValueUnion {
        const char* string;
        double number;
        bool boolean;
        void* object;
    } data;
    uint64_t dataAux;

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

public:
    Value() : objectInterface(nullptr), type(VT_Undefined) {}
    void SetString(const char* text)
    {
        ReleaseManagedValue();
        type = VT_String;
        data.string = text;
    }
    void SetNumber(double number)
    {
        ReleaseManagedValue();
        type = VT_Number;
        data.number = number;
    }
    void SetBoolean(bool boolean)
    {
        ReleaseManagedValue();
        type = VT_Boolean;
        data.boolean = boolean;
    }
    ~Value()
    {
        ReleaseManagedValue();
        type = VT_Undefined;
    }

private:
    void ReleaseManagedValue()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
    }
};
}
}

class BSGFxObject {
    unsigned char objectState[0x38];

public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count);
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
    virtual void AppendShaderFXInfos(class BSTArrayUIShaderFXInfo* hud, class BSTArrayUIShaderFXInfo* background);
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void OnHUDModeChanged();
    virtual void Update();
    virtual void UpdateDisplayObject();
    virtual void UpdateDisplayVisibility();
    virtual void UpdateDisplayColor();

protected:
    void SetDisplayWarningColor(bool warning);
};

class FlashStealth : public HUDComponentBase {
protected:
    void SetStealthMeterValues(const char* apSneakText, float afPercent, bool abForceValue, bool abInWarningMode);
};

// src: PC_PDB_2019 0x140b347e0
void FlashStealth::SetStealthMeterValues(const char* apSneakText, float afPercent, bool abForceValue, bool abInWarningMode)
{
    SetDisplayWarningColor(abInWarningMode);
    UpdateDisplayColor();
    Scaleform::GFx::Value args[3];
    args[0].SetString(apSneakText);
    if (afPercent > 100.0f)
        afPercent = 100.0f;
    else if (!(afPercent >= 0.0f))
        afPercent = 0.0f;
    args[1].SetNumber(afPercent * 0.7f);
    args[2].SetBoolean(abForceValue);
    FlashObject.Invoke("SetStealthMeter", nullptr, args, 3);
}
}   // namespace f4m_140b347e0

// @f4 0x140b34b60
namespace f4m_140b34b60 {
extern SettingT<INISettingCollection> uVaultBoyConditionDisplayTime;

template<class T> struct BSTEventSink { virtual ~BSTEventSink(); };
template<class T> struct BSTOptional
{
    BSTOptional(const BSTOptional& rhs) : hasValue(false)
    {
        if (rhs.hasValue)
        {
            value = rhs.value;
            hasValue = true;
        }
    }
    void Reset()   // name is a guess
    {
        if (hasValue)
            hasValue = false;
    }
    T value;
    bool hasValue;
};

struct ConditionBoyEventData
{
    unsigned int BodyFlags;   // named from the Flash member it sets
    unsigned int HeadFlags;   // named from the Flash member it sets
};
class ConditionBoyEvent { public: typedef ConditionBoyEventData Value; };

// Bit flags; enumerator names are guesses.
enum CopyEventDataAction
{
    COPY_ONLY = 0,
    CLEAR_CHANGED = 1,
    CLEAR_DATA = 2,
    CLEAR_ALL = 3
};

template<class E> struct BSTValueEventSink : BSTEventSink<E>
{
    class BSTEventValueData
    {
    public:
        BSTOptional<typename E::Value> data;
        bool changed;
    };
    BSTEventValueData CopyEventData(CopyEventDataAction action)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData current(eventData);
        if (action & CLEAR_CHANGED)
            eventData.changed = false;
        if (action & CLEAR_DATA)
            eventData.data.Reset();
        return current;
    }
    BSTEventValueData eventData;   // field name is a guess
    mutable BSSpinLock lock;
};

class BSGFxObject
{
public:
    void SetMemberUInt(const char* name, unsigned int value);
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;
    uint64_t InitialState;   // BSGFxDisplayObject::InitialDisplayState, layout unknown
};

struct ApplyColorUpdateEvent;

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    uint64_t ShaderFX;           // UIShaderColors (+0x58, 56 bytes), layout unknown
    uint64_t uiUnknown60;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown68;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown70;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown78;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown80;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown88;        // rest of ShaderFX, meaning unknown
    uint64_t ShaderFXObjectsA;   // BSTArray<BSGFxShaderFXTarget*> (+0x90, 24 bytes), layout unknown
    uint64_t uiUnknown98;        // rest of ShaderFXObjectsA, meaning unknown
    uint64_t uiUnknownA0;        // rest of ShaderFXObjectsA, meaning unknown
    int eHUDColorType;
    int eBackgroundColorType;
};

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual void UpdateDisplayObject();
    bool IsWidgetDisplayEnabled() const;
    void EnableWidgetDisplayMS(unsigned int ms);
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
};

// HUDComponentBase::DisableWidgetDisplay: two overloads, not bound in the symbol map.
void FUN_140a22cc0(HUDComponentBase* component);
void FUN_140a22ce0(HUDComponentBase* component);

class FlashVaultBoyCondition : public HUDComponentBase
{
    BSGFxDisplayObject ConditionBoy_mc;
    BSTValueEventSink<ConditionBoyEvent> ConditionBoy;
    virtual void UpdateDisplayObject();
};

// src: PC_PDB_2019 0x140b34b60
void FlashVaultBoyCondition::UpdateDisplayObject()
{
    BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData conditionBoyEvent = ConditionBoy.CopyEventData(CLEAR_ALL);
    if (conditionBoyEvent.changed)
    {
        if (conditionBoyEvent.data.hasValue)
        {
            ConditionBoy_mc.SetMemberUInt("BodyFlags", conditionBoyEvent.data.value.BodyFlags);
            ConditionBoy_mc.SetMemberUInt("HeadFlags", conditionBoyEvent.data.value.HeadFlags);
            if (conditionBoyEvent.data.value.BodyFlags == 0 && (conditionBoyEvent.data.value.HeadFlags & 0x10) == 0)
            {
                if (IsWidgetDisplayEnabled())
                    EnableWidgetDisplayMS(uVaultBoyConditionDisplayTime.uValue.u);
            }
            else
            {
                FUN_140a22cc0(this);
            }
        }
        else
        {
            FUN_140a22ce0(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140b34b60
