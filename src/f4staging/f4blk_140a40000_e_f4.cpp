// src/f4staging/f4blk_140a40000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include "Setting.h"

// @f4 0x140a4e550
namespace f4m_140a4e550 {
// src: PC_PDB_2019 0x140a4e550
class BSFixedStringCS {
public:
    const char* data;
    BSFixedStringCS(const char*);
    BSFixedStringCS(const BSFixedStringCS&);
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;
};
namespace Scaleform { namespace GFx { class Value { char state[32]; }; } }
namespace UIUtils { void SetText(Scaleform::GFx::Value&,const char*,bool,bool); }
struct CachedLabel {
    BSFixedStringCS label;
    bool present;
    bool Set(const BSFixedStringCS& incoming) {
        unsigned unchanged = present && label.data == incoming.data ? 1u : 0u;
        bool changed = !static_cast<unsigned char>(unchanged);
        if (changed) {
            if (present) label = incoming;
            else { new (&label) BSFixedStringCS(incoming); present = true; }
        }
        return changed;
    }
};
class HUDMeterBase {
    char meterState[0x100];
    Scaleform::GFx::Value text;
    char otherValues[0x210-sizeof(Scaleform::GFx::Value)];
    CachedLabel cached;
protected:
    void SetLabel(const char*,bool);
};
void HUDMeterBase::SetLabel(const char* label,bool upperCase) {
    BSFixedStringCS nextLabel(label);
    if (cached.Set(nextLabel)) UIUtils::SetText(text,cached.label.QString(),false,upperCase);
}
}   // namespace f4m_140a4e550

// @f4 0x140a4e9b0
namespace f4m_140a4e9b0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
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

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::HasMember  src: PC_PDB_2019 (bound name)
    bool HasMember(const char* name) const;
    // Makes a T from the named member if the movie has it.  src: PC_PDB_2019 (bound name)
    template <class T>
    std::unique_ptr<T> AcquireOptionalMember(const char* name);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// src: PC_PDB_2019 0x140a4e9b0
template <>
std::unique_ptr<BSGFxShaderFXTarget> BSGFxObject::AcquireOptionalMember<BSGFxShaderFXTarget>(const char* name)
{
    std::unique_ptr<BSGFxShaderFXTarget> member;
    if (name && *name && HasMember(name)) {
        member = std::unique_ptr<BSGFxShaderFXTarget>(new BSGFxShaderFXTarget(*GetChildElement(this, GFxValue(), name)));
    }
    return member;
}
}   // namespace f4m_140a4e9b0

// @f4 0x140a4eef0
namespace f4m_140a4eef0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* QString() const;

    const char* pString;
};

// A HUD mode: its name.  src: PC_PDB_2019 (HUDModeType layout)
class HUDModeType {
public:
    explicit HUDModeType(const char* apModeString) : ModeString(apModeString) {}

    BSFixedString ModeString;
};

// When the power armor HUD may be shown.  src: PC_PDB_2019 (enum name)
enum POWER_ARMOR_HUD_VISIBILITY_RULE {
};

// What a HUDModes is built from.  src: PC_PDB_2019 (HUDModeInitParams layout)
struct HUDModeInitParams {
    const HUDModeType* pValidHUDModes;
    uint32_t NumHUDModes;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4eef0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140a4eef0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<HUDModeType> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140a4eef0Array {
public:

    void InitialReserve(uint32_t auiCount)
    {
        Unknown140a4eef0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, auiCount, sizeof(HUDModeType));
    }

    void Add(const HUDModeType& arItem)
    {
        Unknown140a4eef0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(HUDModeType));
        functor.vtable = DAT_142c496c8;
        new (static_cast<HUDModeType*>(allocator.data) + index) HUDModeType(arItem);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The HUD modes an element is shown in.  src: PC_PDB_2019 (HUDModes layout)
class HUDModes {
public:
    HUDModes(const HUDModeInitParams& arInitParams);

    Unknown140a4eef0Array ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

// Copies the valid modes and the power armor rule of the parameters.  src: PC_PDB_2019 0x140a4eef0
HUDModes::HUDModes(const HUDModeInitParams& arInitParams)
{
    uint32_t uiReserve = arInitParams.NumHUDModes;
    FUN_141b10fd0(&ValidHUDModesA.allocator);
    FUN_141b10d00(&ValidHUDModesA.base);
    ValidHUDModesA.InitialReserve(uiReserve);
    ePowerArmorHUDVisibilityRule = arInitParams.ePowerArmorHUDVisibilityRule;
    bCanBeVisible = false;
    for (uint32_t i = 0; i < arInitParams.NumHUDModes; ++i) {
        ValidHUDModesA.Add(HUDModeType(arInitParams.pValidHUDModes[i].ModeString.QString()));
    }
}
}   // namespace f4m_140a4eef0

// @f4 0x140a4eff0
namespace f4m_140a4eff0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* QString() const;

    const char* data;
};

// A named HUD mode.  src: PC_PDB_2019 (HUDModeType layout)
class HUDModeType {
public:
    HUDModeType(const char* apName) : ModeString(apName) {}

    BSFixedString ModeString;
};

// When the power armor HUD may show.  src: PC_PDB_2019 (POWER_ARMOR_HUD_VISIBILITY_RULE)
enum POWER_ARMOR_HUD_VISIBILITY_RULE {
};

// The setup of a HUD element's modes.  src: PC_PDB_2019 (HUDModeInitParams layout)
struct HUDModeInitParams {
    const HUDModeType* pValidHUDModes;
    uint32_t NumHUDModes;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4eff0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown140a4eff0Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<HUDModeType> on the heap allocator.
class Unknown140a4eff0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            HUDModeType* item = static_cast<HUDModeType*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~HUDModeType();
                ++item;
            }
            size = 0;
        }
    }

    void SetAllocSize(uint32_t newSize)
    {
        Unknown140a4eff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        FUN_141b10f40(this, functor, capacity, newSize, sizeof(HUDModeType));
    }

    void Add(const HUDModeType& item)
    {
        Unknown140a4eff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HUDModeType));
        functor.vtable = DAT_142c496c8;
        new (static_cast<HUDModeType*>(data) + index) HUDModeType(item);
    }
};

// The HUD modes an element shows in.  src: PC_PDB_2019 (HUDModes layout)
class HUDModes {
public:
    void Init(const HUDModeInitParams& arInitParams);

    Unknown140a4eff0Array ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

// src: PC_PDB_2019 0x140a4eff0
void HUDModes::Init(const HUDModeInitParams& arInitParams)
{
    ValidHUDModesA.Clear();
    ValidHUDModesA.SetAllocSize(arInitParams.NumHUDModes);
    ePowerArmorHUDVisibilityRule = arInitParams.ePowerArmorHUDVisibilityRule;
    for (uint32_t i = 0; i < arInitParams.NumHUDModes; ++i) {
        ValidHUDModesA.Add(HUDModeType(arInitParams.pValidHUDModes[i].ModeString.QString()));
    }
}
}   // namespace f4m_140a4eff0
