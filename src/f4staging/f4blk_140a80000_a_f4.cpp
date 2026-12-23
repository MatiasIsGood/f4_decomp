// src/f4staging/f4blk_140a80000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140a8a090
#pragma push_macro("SF_INLINE")
namespace f4m_140a8a090 {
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480
    void FUN_1420ff480(Value* value, const char* className, const Value* args, unsigned int argCount);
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
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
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
class UsesBSGFXFunctionHandler {
public:
    uint8_t pad00[0x18];
};
// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    Scaleform::GFx::Movie& GetParentMovie();
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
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
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);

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

    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // nsHUDModes::QActivatePromptModesA  // src: PC_PDB_2019 0x140a4fb10
    const HUDModeInitParams& FUN_140a4fb10();
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);

// A BSTArray block with room for N bytes inside the array itself.  src: PC_PDB_2019 (class name); layout src:
// modding community (CommonLibF4: the local flag in the capacity's top bit)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacityAndFlags(0x80000000) {}
    uint32_t capacityAndFlags;
    union {
        void* heapBuffer;
        uint8_t localBuffer[N];
    };
};
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { FUN_141b10d00(&base); }
    // src: PC_PDB_2019 (bound name)
    template <class U>
    uint32_t Add(U item);

    Allocator allocator;
    BSTArrayBase base;
};

// The bar of button hints of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned
class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    ButtonHintBar(const Scaleform::GFx::Value& value);
    uint8_t padB0[0x28];
};
// One button hint of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned
class ButtonHintData {
public:
    // src: PC_PDB_2019 (bound name)
    ButtonHintData(const Scaleform::GFx::Value& value);
    uint8_t pad00[0x98];
};

// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[0xD8];
};
class QuickContainerStateEvent;
class ControlsRemappedEvent;

// The HUD's quick container: the list shown when the player looks at a container.  src: PC_PDB_2019 (class name,
// base and field names)
class HUDQuickContainer : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDQuickContainer(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDQuickContainer();

private:
    // src: PC_PDB_2019 (bound name)
    void RefreshRolloverIconsFromMappings();

public:
    BSGFxShaderFXTarget ListHeaderAndBracket_mc;                                  // +F8
    BSGFxShaderFXTarget BracketPairHolder_mc;                                     // +1A8
    BSGFxShaderFXTarget ListItems_mc;                                             // +258
    ButtonHintBar ButtonHintbar_mc;                                               // +308
    BSGFxObject ItemDataA;                                                        // +3E0
    ButtonHintData AButton;                                                       // +418
    ButtonHintData XButton;                                                       // +4B0
    ButtonHintData YButton;                                                       // +548
    // BSTSmallArray<BSGFxObject,5>: the BSTArray its Add is bound under.
    BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<0x118> > ItemDataPoolA;       // +5E0
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;              // +708
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;             // +7E0
};

// Builds the HUD's quick container: its movie objects and button hints, the value events, and five item objects
// made in the movie; then sets the button icons.
// src: PC_PDB_2019 0x140a8a090
HUDQuickContainer::HUDQuickContainer(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::FUN_140a4fb10()),
      ListHeaderAndBracket_mc(GetMember("ListHeaderAndBracket_mc")),
      BracketPairHolder_mc(GetMemberObjectByPath("ListHeaderAndBracket_mc.BracketPairHolder_mc")),
      ListItems_mc(GetMember("ListItems_mc")),
      ButtonHintbar_mc(GetMember("ButtonHintBar_mc")),
      ItemDataA(GetMember("ItemDataA")),
      AButton(GetMember("AButton")),
      XButton(GetMember("XButton")),
      YButton(GetMember("YButton"))
{
    ShaderFXObjectsA.push_back(&ListHeaderAndBracket_mc);
    ShaderFXObjectsA.push_back(&BracketPairHolder_mc);
    ShaderFXObjectsA.push_back(&ListItems_mc);
    ShaderFXObjectsA.Add(&ButtonHintbar_mc);
    Scaleform::GFx::Movie& movie = GetParentMovie();
    for (int i = 0; i < 5; ++i) {
        Scaleform::GFx::Value gfxNewValue;
        movie.FUN_1420ff480(&gfxNewValue, "QuickContainerItemData", 0, 0);
        ItemDataPoolA.Add(gfxNewValue);
    }
    RefreshRolloverIconsFromMappings();
}
}   // namespace f4m_140a8a090
#pragma pop_macro("SF_INLINE")

// @f4 0x140a8a670
namespace f4m_140a8a670 {
class BSFixedString {
public:
    ~BSFixedString();
private:
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
private:
    const char* data;
};

class InventoryItemDisplayData;
class _SmallArr_140a8c770 {
public:
    ~_SmallArr_140a8c770() { Clear_140a8c770(); }
    void Clear_140a8c770();
private:
    unsigned int capacity;
    void* inlineStorage[15];
    unsigned int size;
};

// src: reasoned layout of the quick-container snapshot
struct QuickContainerStateData {
    _SmallArr_140a8c770 items;
    unsigned int itemListState[2];
    BSFixedStringCS activateButtonText;
    BSFixedString containerName;
    BSFixedStringCS transferButtonText;
    unsigned int selectedIndex;
    unsigned int interactionMode;
    bool interactionFlags[8];
};

struct CopyObject : QuickContainerStateData {
    CopyObject(const CopyObject&);
};

template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class QuickContainerEventState {
public:
    struct Snapshot {
        BSTOptional<CopyObject> value;
        bool eventReceived;
    };

    Snapshot Consume() {
        BSAutoLock<BSSpinLock> guard(lock);
        Snapshot result = data;
        data.eventReceived = false;
        return result;
    }

private:
    virtual void ReceiveEvent();
    Snapshot data;
    BSSpinLock lock;
};

class RolloverMappingsEventState {
public:
    struct Snapshot {
        BSTOptional<bool> value;
        bool eventReceived;
    };

    Snapshot Consume() {
        BSAutoLock<BSSpinLock> guard(lock);
        Snapshot result = data;
        data.eventReceived = false;
        return result;
    }

private:
    virtual void ReceiveEvent();
    Snapshot data;
    BSSpinLock lock;
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();
private:
    unsigned char componentState[0x2B8];
};

class HUDQuickContainer : public HUDComponentBase {
private:
    virtual void UpdateDisplayObject();
    void PopulateItemList(const QuickContainerStateData&);
    void RefreshRolloverIconsFromMappings();
    unsigned char quickContainerState[0x448];
    QuickContainerEventState containerEvents;
    RolloverMappingsEventState rolloverEvents;
};

void FUN_140a22cc0(HUDComponentBase*); // Request the component be shown.
void FUN_140a22ce0(HUDComponentBase*); // Request the component be hidden.

// src: PC_PDB_2019 0x140a8a670
void HUDQuickContainer::UpdateDisplayObject() {
    const auto snapshot = containerEvents.Consume();
    if (snapshot.eventReceived) {
        if (snapshot.value.HasValue()) {
            const CopyObject state(snapshot.value.Get());
            FUN_140a22cc0(this);
            PopulateItemList(state);
        } else {
            FUN_140a22ce0(this);
        }
    }
    const auto mappings = rolloverEvents.Consume();
    if (mappings.eventReceived) {
        RefreshRolloverIconsFromMappings();
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a8a670

// @f4 0x140a8a830
namespace f4m_140a8a830 {
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();

private:
    const char* data;
};

class InventoryItemDisplayData;

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacity;
    void* inlineStorage[Bytes / sizeof(void*)];
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    ~BSTArray();

private:
    unsigned int size;
};

struct QuickContainerStateData {
    QuickContainerStateData(const QuickContainerStateData&);
    bool IsStealingMode() const;

    BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> > items;
    unsigned int itemListState[2];
    BSFixedStringCS activateButtonText;
    BSFixedString containerName;
    BSFixedStringCS transferButtonText;
    unsigned int selectedIndex;
    unsigned int interactionMode;
    bool interactionFlags[8];
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class QuickContainerStateEvent {
public:
    typedef QuickContainerStateData ValueType;
};

template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename Event::ValueType> value;
        bool eventReceived;
    };

    BSTEventValueData CopyEventData() const {
        BSAutoLock<BSSpinLock> guard(lock);
        return eventData;
    }

private:
    void* vtable;
    BSTEventValueData eventData;
    mutable BSSpinLock lock;
};

class BSGFxShaderFXTarget {
public:
    void SetToHUDColor(bool warning);

private:
    void* state[0xB0 / sizeof(void*)];
};

class ButtonHintBar : public BSGFxShaderFXTarget {
    void* buttonBarState[5];
};

class HUDQuickContainer {
    virtual void SetColor();

    unsigned char hudBase[0xF8 - sizeof(void*)];
    BSGFxShaderFXTarget ListHeaderAndBracket_mc;
    BSGFxShaderFXTarget BracketPairHolder_mc;
    BSGFxShaderFXTarget ListItems_mc;
    ButtonHintBar ButtonHintbar_mc;
    unsigned char ItemDataA[0x38];
    unsigned char AButton[0x98];
    unsigned char XButton[0x98];
    unsigned char YButton[0x98];
    unsigned char ItemDataPoolA[0x128];
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
};

// src: PC_PDB_2019 0x140a8a830
void HUDQuickContainer::SetColor() {
    bool stealing = false;
    const auto copyEvent = QuickContainerState.CopyEventData();
    if (copyEvent.value.HasValue()) {
        stealing = copyEvent.value.Get().IsStealingMode();
    }

    ListHeaderAndBracket_mc.SetToHUDColor(false);
    ListItems_mc.SetToHUDColor(stealing);
    ButtonHintbar_mc.SetToHUDColor(false);
}
}   // namespace f4m_140a8a830
