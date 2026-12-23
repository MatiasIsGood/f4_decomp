// src/f4staging/f4blk_140b20000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x140b22470
namespace f4m_140b22470 {
class BSFixedStringCS {
    const char* data;

public:
    const char* QString() const;
};

namespace Scaleform {
namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_String = 6 };

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        void* object;
        const char* string;
    } data;
    uint64_t dataAux;

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
    }

public:
    explicit Value(const char* text) : objectInterface(nullptr), type(VT_String)
    {
        data.string = text;
    }

    ~Value()
    {
        ReleaseManagedValue();
        type = VT_Undefined;
    }
};
}
}

class BSGFxObject {
    unsigned char objectState[0x38];

public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result,
                const Scaleform::GFx::Value* args, unsigned argc);

    template <class T> void InvokeT(const char* method, T value)
    {
        Scaleform::GFx::Value arg(value);
        Invoke(method, nullptr, &arg, 1);
    }
};

template <class T> class BSTOptional {
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;

    T& GetValue() { return *reinterpret_cast<T*>(&storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(&storage); }
    bool IsEqual(const T& value) const { return hasValue && value == GetValue(); }

public:
    BSTOptional& operator=(const T& value)
    {
        if (hasValue) {
            GetValue() = value;
        } else {
            new (&storage) T(value);
            hasValue = true;
        }
        return *this;
    }

    bool SetValueIfDifferent(const T& value)
    {
        const bool different = !IsEqual(value);
        if (different)
            *this = value;
        return different;
    }
};

class ShowingFeaturedItemVaultBoyEvent {
public:
    typedef bool ValueType;
};

template <class Event> class BSTValueEventSource {
    BSTOptional<typename Event::ValueType> currentValue;
    BSSpinLock lock;

public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    bool SetValueIfDifferent(const typename Event::ValueType& value)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool different = currentValue.SetValueIfDifferent(value);
        if (different)
            BroadcastEvent();
        return different;
    }
};

extern SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime;

class ExamineMenu {
public:
    class FXExamineMenu {
        struct FeaturedItemTimer {
            float remainingSeconds;
            float initialSeconds;
            bool active;
        };

        unsigned char menuState[0x378];
        BSGFxObject featuredItemVaultBoy;
        unsigned char examineState[0x540];
        FeaturedItemTimer waitTimer;
        FeaturedItemTimer displayTimer;
        FeaturedItemTimer unloadTimer;
        BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent> showingFeaturedItemVaultBoy;

    public:
        void ShowFeaturedItemVaultBoy(const BSFixedStringCS& swfPath);
    };
};

// src: PC_PDB_2019 0x140b22470
void ExamineMenu::FXExamineMenu::ShowFeaturedItemVaultBoy(const BSFixedStringCS& swfPath)
{
    showingFeaturedItemVaultBoy.SetValueIfDifferent(true);

    const float seconds = iFeaturedItemVaultboyWaitTime.uValue.u * 0.001f;
    waitTimer.active = true;
    waitTimer.remainingSeconds = seconds;
    waitTimer.initialSeconds = seconds;

    featuredItemVaultBoy.InvokeT("SWFLoad", swfPath.QString());
}
}   // namespace f4m_140b22470

// @f4 0x140b225b0
namespace f4m_140b225b0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad28[0x28];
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

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const T& item)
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
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// A source of one event, registered by the site under its address.  src: PC_PDB_2019 (bound name)
class EventSource_140b2ea10 {
public:
    // EventSource_140b2ea10::EventSource_140b2ea10  // src: PC_PDB_2019 0x140b2ea10
    EventSource_140b2ea10();
    void* unk00;  // src: reasoned (the member is 8-byte aligned)
    uint8_t pad08[0x50];
};

// The alpha of a shaded background (1.0).  src: reasoned
extern const float DAT_142c48d60;
// "Brackets_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1cac8[];

namespace ExamineMenu {
    // The examine menu's movie root.  src: PC_PDB_2019 (class name)
    class FXExamineMenu {
    public:
        // The menu's item list part.  src: PC_PDB_2019 (class name); layout src: reasoned (the constructor's stores)
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            FXExamineSubMenu(const Scaleform::GFx::Value& value);
            BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

            BSGFxShaderFXTarget brackets;  // +0B0
        };
    };
}

// Builds the brackets from the movie's clip and registers them for the shader effects.  src: PC_PDB_2019 0x140b225b0
ExamineMenu::FXExamineMenu::FXExamineSubMenu::FXExamineSubMenu(const Scaleform::GFx::Value& value)
    : BSGFxShaderFXTarget(value),
      brackets(*GetChildElement(this, GFxValue(), DAT_142d1cac8))
{
    brackets.EnableShadedBackground(kBackgroundColorStandard, DAT_142c48d60);
    shaderFXObjects.Add(&brackets);
}
}   // namespace f4m_140b225b0

// @f4 0x140b22b50
namespace f4m_140b22b50 {
namespace Scaleform
{
	namespace GFx
	{
		class Value;

		class ObjectInterface
		{
		public:
			void FUN_1420b9c80(Value* a_value, void* a_data);                                          // ObjectRelease
			bool FUN_1420d05e0(void* a_data, const char* a_name, const Value& a_value, bool a_isDObj);  // SetMember
			bool FUN_1420c2970(void* a_data, const Value& a_value);                                    // PushBack
		};

		class Value
		{
		public:
			enum ValueType
			{
				VT_String = 6,
				VT_DisplayObject = 10,
				VTC_ManagedBit = 0x40,
				VTC_TypeMask = 0x8F
			};

			Value() : pObjectInterface(0), Type(0) {}
			Value(const char* a_string) : pObjectInterface(0), Type(VT_String) { mValue.pString = a_string; }
			~Value()
			{
				if (IsManagedValue())
					ReleaseManagedValue();
			}

			bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
			bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
			void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

			bool SetMember(const char* a_name, const Value& a_value)
			{
				return pObjectInterface->FUN_1420d05e0(mValue.pData, a_name, a_value, IsDisplayObject());
			}
			bool PushBack(const Value& a_value) { return pObjectInterface->FUN_1420c2970(mValue.pData, a_value); }

			ObjectInterface* pObjectInterface;  // 00
			uint32_t         Type;              // 08
			union
			{
				const char* pString;
				void*       pData;
			} mValue;                           // 10
			uint64_t         DataAux;           // 18
		};

		class Movie
		{
		public:
			void FUN_1420ff480(Value* a_value, const char* a_className, const Value* a_args, uint32_t a_numArgs);  // CreateObject
		};
	}
}

using Scaleform::GFx::Value;

class ITextSource
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual const char* GetText();  // 40
};

struct TextOwner
{
	uint8_t     unk00[0x68];
	ITextSource text;  // 68
};

struct TextEntry
{
	TextOwner* owner;  // 00
};

struct MenuHolder
{
	uint8_t                    unk00[0x40];
	Scaleform::GFx::Movie*     movie;  // 40
};

// src: string "text" - visitor that appends one { text } object per entry to a Scaleform array.
struct TextArrayBuilder
{
	uint32_t FUN_140b22b50(TextEntry* a_entry);

	MenuHolder* menu;   // 00
	Value*      array;  // 08
};

uint32_t TextArrayBuilder::FUN_140b22b50(TextEntry* a_entry)
{
	Value object;
	menu->movie->FUN_1420ff480(&object, 0, 0, 0);
	{
		Value text(a_entry->owner->text.GetText());
		object.SetMember("text", text);
	}
	array->PushBack(object);
	return 1;
}
}   // namespace f4m_140b22b50
