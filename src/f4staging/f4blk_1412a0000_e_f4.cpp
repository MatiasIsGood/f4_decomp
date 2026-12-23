// src/f4staging/f4blk_1412a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1412ae500
namespace f4m_1412ae500 {
// UI sound played when a message box button is pressed, and its flags.
extern const char* DAT_1437823b8;
extern unsigned int DAT_143782400;

namespace UIUtils
{
void PlayMenuSound_PreESM(const char* soundName, unsigned int flags);
}

class IMessageBoxCallback
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned char buttonIndex);

    void IncRef() { _InterlockedIncrement(&refCount); }

    volatile long refCount;   // 08
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject && _InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* old = pObject;
        if (other.pObject)
        {
            pObject = other.pObject;
            pObject->IncRef();
        }
        else
            pObject = 0;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MessageBoxData
{
public:
    char pad0[0x50];
    int warningType;                                // 50
    BSTSmartPointer<IMessageBoxCallback> callback;  // 58
};

class MessageMenuManager
{
public:
    char pad0[0x28];
    int lastWarningType;   // 28
};

extern MessageMenuManager* DAT_1458d0ae8;

class MessageBoxMenu
{
public:
protected:
    void OnButtonPress(unsigned int buttonIndex);
    void ShowMessage();

public:

    char pad0[0xe8];
    MessageBoxData* pCurrentMessage;   // e8
};

// src: symbol map (?OnButtonPress@MessageBoxMenu@@IEAAXI@Z)
void MessageBoxMenu::OnButtonPress(unsigned int buttonIndex)
{
    BSTSmartPointer<IMessageBoxCallback> callback;
    unsigned char button = 0;
    if (pCurrentMessage)
    {
        DAT_1458d0ae8->lastWarningType = pCurrentMessage->warningType;
        callback = pCurrentMessage->callback;
        button = (unsigned char)buttonIndex;
        UIUtils::PlayMenuSound_PreESM(DAT_1437823b8, DAT_143782400);
    }
    ShowMessage();
    if (callback)
        (*callback)(button);
}
}   // namespace f4m_1412ae500

// @f4 0x1412ae5b0
namespace f4m_1412ae5b0 {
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
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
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

    virtual ~BSGFxDisplayObject();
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

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

    uint8_t padB0[0x48];
};

namespace MessageBoxMenu {
    // The message box's movie root.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
    class FXMessageBoxMenu : public BSGFxShaderFXTarget {
    public:
        FXMessageBoxMenu(const Scaleform::GFx::Value& arValue);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        BSGFxShaderFXTarget BGRect_mc;        // +0B0
        BSGFxShaderFXTarget BGRectBlack_mc;   // +160
    };
}

// Builds the message box's backgrounds, colours the box with the HUD colour and registers the backgrounds for the
// shader effects.  src: PC_PDB_2019 0x1412ae5b0
MessageBoxMenu::FXMessageBoxMenu::FXMessageBoxMenu(const Scaleform::GFx::Value& arValue)
    : BSGFxShaderFXTarget(arValue),
      BGRect_mc(*GetChildElement(this, GFxValue(), "BGRect_mc")),
      BGRectBlack_mc(*GetChildElement(this, GFxValue(), "BGRectBlack_mc"))
{
    CreateAndSetFiltersToHUD(kGameplayHUDColor, 1.0f);
    shaderFXObjects.Add(&BGRect_mc);
    shaderFXObjects.Add(&BGRectBlack_mc);
}
}   // namespace f4m_1412ae5b0

// @f4 0x1412aed80
namespace f4m_1412aed80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412aed80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1412aed80Functor& functor, uint32_t count, uint32_t itemSize);

class DynamicMemoryManagementPol;

// The engine's string.  src: PC_PDB_2019 0x1412aed80 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT(const BSStringT& aCopy) : pString(nullptr), sLen(0), sMaxLen(0) { Set(aCopy.c_str(), 0); }

    const T* c_str() const { return pString ? pString : ""; }
    bool Set(const T* apString, size_t aMaxLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A position in a BSTArray.
template <class T>
class Unknown1412aed80Iterator {
public:
    explicit Unknown1412aed80Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1412aed80Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1412aed80Iterator& other) const { return item != other.item; }

    T* item;
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1412aed80ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1412aed80 (BSTArray<T,BSScrapArrayAllocator>)
template <class T>
class Unknown1412aed80ScrapArray {
public:
    Unknown1412aed80Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.pBuffer);
        }
        return Unknown1412aed80Iterator<const T>(first);
    }
    Unknown1412aed80Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.pBuffer) + base.size;
        }
        return Unknown1412aed80Iterator<const T>(last);
    }

    Unknown1412aed80ScrapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray on the heap allocator.
template <class T, class Allocator>
class BSTArray {
public:
    Unknown1412aed80Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown1412aed80Iterator<const T>(first);
    }
    Unknown1412aed80Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown1412aed80Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown1412aed80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown1412aed80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // Copies a BSTArray on the scrap heap.  src: PC_PDB_2019 0x1412aed80
    BSTArray* FUN_1412aed80(const Unknown1412aed80ScrapArray<T>& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::FUN_1412aed80(const Unknown1412aed80ScrapArray<T>& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>;
}   // namespace f4m_1412aed80
