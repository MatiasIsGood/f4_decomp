// src/f4staging/f4blk_141270000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x14127c020
namespace f4m_14127c020 {
class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            uint32_t uiLODFadeMult;
            uint32_t uiFade;
            uint8_t bBit0 : 1;
            uint8_t bBit1 : 1;
            uint8_t bBit2 : 1;
            uint8_t bBit3 : 1;
            uint8_t bBit4 : 1;
            uint8_t bBit5 : 1;
            uint8_t bBit67 : 2;

            ArgsType()
                : uiLODFadeMult(0)
                , uiFade(0)
                , bBit0(1)
                , bBit1(0)
                , bBit2(1)
                , bBit3(1)
                , bBit4(0)
                , bBit5(1)
            {}
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ErrorCode_None = 0
    };

    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        uint64_t data[3];
        void Push(EntryT* apEntry);
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiNode>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryT;
        uint8_t pad0[0x88700];
        EntryQueue<EntryT> queues[512];
        volatile uint32_t queueIdx;

        EntryQueue<EntryT>& GetQueue(uint32_t auiIndex)
        {
            return queues[auiIndex & 0x1ff];
        }

        void Release(EntryT* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                GetQueue(queueIdx + 0x1ff).Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
extern "C" ModelEntryDB* DAT_1458cd0a0;

namespace BSResource
{
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;

        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry)
        {
            arOther.pEntry = 0;
        }
        ~RHandleType()
        {
            EntryT* p = pEntry;
            if (p)
                DAT_1458cd0a0->Release(p);
        }
    };
}

typedef BSResource::RHandleType<ModelEntryDB::EntryT, ModelEntryDB> ModelHandle;

namespace BSModelDB
{
    BSResource::ErrorCode Request(const char* apPath, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void PushBack(T&& arVal)
    {
        uint32_t uiCap = capacity;
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), uiCap, sizeof(T));
        T* pSlot = static_cast<T*>(data) + idx;
        if (pSlot)
            new (pSlot) T(static_cast<T&&>(arVal));
    }
};

extern "C" const char* DAT_143806690;

class PowerArmorGeometry
{
public:
    uint8_t pad0[0x128];
    BSTArray<ModelHandle> Queued3D;
    uint8_t pad140[0x36];
    bool bInitialized;

private:
    // src: PC_PDB_2019 0x14127c020
    void RequestPowerArmorGeometry();
};

// src: PC_PDB_2019 0x14127c020
void PowerArmorGeometry::RequestPowerArmorGeometry()
{
    BSModelDB::DBTraits::ArgsType dbArgs;
    ModelHandle hPAHUDSource3D;
    ModelHandle hPAHUDRain3D;
    ModelHandle hPAHUDPipboyScreen3D;

    BSModelDB::Request(DAT_143806690, hPAHUDSource3D, dbArgs, 0);
    dbArgs.bBit4 = 1;
    BSModelDB::Request("Interface/Objects/PADashPipboyScreen.nif", hPAHUDPipboyScreen3D, dbArgs, 0);
    BSModelDB::Request("Effects/CameraAttachedFX/CameraAttach_WetArmorView.nif", hPAHUDRain3D, dbArgs, 0);

    Queued3D.PushBack(static_cast<ModelHandle&&>(hPAHUDSource3D));
    Queued3D.PushBack(static_cast<ModelHandle&&>(hPAHUDPipboyScreen3D));
    Queued3D.PushBack(static_cast<ModelHandle&&>(hPAHUDRain3D));
    bInitialized = true;
}
}   // namespace f4m_14127c020

// @f4 0x14127c450
namespace f4m_14127c450 {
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

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

protected:
    // HUDComponentBase::SetDisplayWarningColor  src: PC_PDB_2019 (bound name)
    void SetDisplayWarningColor(bool warning);

public:

    uint8_t padB0[0x48];
};

// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& FUN_140a4f7e0();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& FUN_140a4fa40();

// A sink that keeps the last value of an event.  src: PC_PDB_2019 (class name); size src: reasoned (0x18 between
// the sinks)
template <class Event>
class BSTValueEventSink {
public:
    // BSTValueEventSink::BSTValueEventSink  src: PC_PDB_2019 (bound name)
    BSTValueEventSink();

    uint8_t pad00[0x18];
};

// nsHUDModes::QExplosiveAmmoTextModesA  src: PC_PDB_2019 0x140a4f860
const HUDModeInitParams& FUN_140a4f860();

// The power armor light's state.  src: PC_PDB_2019 (struct name)
struct PowerArmorLightData;

// The sinks of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource::RegisterSink  src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};

// Global events: one source for each event type.  src: PC_PDB_2019 (class name); layout src: RTTI (the KillSDM
// source at +0x10)
class BSTGlobalEvent {
public:
    // The source of one event type, made the first time a sink registers.  src: PC_PDB_2019 (class name); layout
    // src: RTTI (the event source at +0x10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* killSDMSource);

        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    // Adds a sink to the global source of its event type, making the source first if needed.  src: PC_PDB_2019
    // (class name, template)
    template <class Event>
    static void RegisterSink(BSTEventSink<Event>* sink);

    virtual ~BSTGlobalEvent();
    uint8_t pad08[0x8];
    uint8_t killSDMSource[0x58];   // +10
};

// The global event singleton.  src: reasoned
extern BSTGlobalEvent* DAT_1458cec18;
// The source of PowerArmorLightData events, and the static buffer it is made in.  src: reasoned
extern BSTGlobalEvent::EventSource<PowerArmorLightData>* DAT_145adbc50;
extern uint64_t DAT_145adbcd0[13];

template <>
inline void BSTGlobalEvent::RegisterSink<PowerArmorLightData>(BSTEventSink<PowerArmorLightData>* sink)
{
    if (!DAT_145adbc50) {
        DAT_145adbc50 = new (DAT_145adbcd0) EventSource<PowerArmorLightData>(DAT_1458cec18->killSDMSource);
    }
    DAT_145adbc50->source.RegisterSink(sink);
}

// The HUD's low battery warning text for power armor.  src: PC_PDB_2019 (class name, layout)
class HUDPowerArmorLowBatterWarningText : public HUDComponentBase, public BSTEventSink<PowerArmorLightData> {
public:
    HUDPowerArmorLowBatterWarningText(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);
    BSEventNotifyControl ProcessEvent(const PowerArmorLightData& event, BSTEventSource<PowerArmorLightData>* source);

    BSGFxDisplayObject WarningText_mc;   // +100
    bool bShown;                             // +150
};

// Builds the warning's text holder and registers it for the power armor light's state.  src: PC_PDB_2019 0x14127c450
HUDPowerArmorLowBatterWarningText::HUDPowerArmorLowBatterWarningText(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, FUN_140a4f860()),
      WarningText_mc(*GetChildElement(this, GFxValue(), "WarningTextHolder_mc")),
      bShown(false)
{
    BSTGlobalEvent::RegisterSink<PowerArmorLightData>(this);
}
}   // namespace f4m_14127c450

// @f4 0x14127c900
namespace f4m_14127c900 {
struct BSFixedString {
    void* data;
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
};

struct NameEntry {
    void* name;
    uint64_t first;
    uint64_t second;
};

struct NameChunk {
    NameEntry entries[8];
    NameChunk* next;
};

struct NameSet {
    NameChunk* head;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    NameEntry* cursor;
    uint32_t count;
};

struct AddRecord {
    void* name;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

extern void* DAT_145a60c48;
extern uint32_t DAT_1438068a0;

const char* FUN_141b42900(void* text);
BSFixedString* FUN_140a2dfb0(AddRecord* out, BSFixedString* name, uint32_t flags);
void FUN_140a4b670(NameSet* set, BSFixedString* name);
void FUN_140b34a40(void* self, const char* text);

bool FUN_14127c900(uint8_t* self, uint8_t* event)
{
    if (*(void**)(event + 0x18) == DAT_145a60c48) {
        uint8_t* text = event + 0x28;
        BSFixedString name(FUN_141b42900(text));
        bool matched = *(void**)(self + 0x108) == name.data;
        if (!matched) {
            NameSet* set = (NameSet*)(self + 0x110);
            NameChunk* chunk = set->head;
            NameEntry* cur = set->cursor;
            NameEntry* end = chunk->entries + 8;
            uint32_t n = set->count;
            int notFound = 1;
            if (n) {
                do {
                    --n;
                    if (notFound != 1) {
                        break;
                    }
                    matched = cur->name == name.data;
                    notFound = matched ? 0 : 1;
                    ++cur;
                    if (cur >= end) {
                        chunk = chunk->next;
                        if (chunk) {
                            cur = chunk->entries;
                            end = chunk->entries + 8;
                        }
                    }
                } while (n);
            }
            if (!matched) {
                AddRecord added;
                BSFixedString* result = FUN_140a2dfb0(&added, &name, DAT_1438068a0);
                FUN_140a4b670(set, result);
                ((BSFixedString*)&added)->~BSFixedString();
                FUN_140b34a40(self, FUN_141b42900(text));
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14127c900

// @f4 0x14127cc30
namespace f4m_14127cc30 {
// The Scaleform object a HUD component draws itself through; its members are not used here.
class BSGFxShaderFXTarget {
public:
	virtual ~BSGFxShaderFXTarget();

private:
	uint8_t m_scaleformTarget[0xA8];
};

// The HUD's shared base for its components.  src: modding community (CommonLibF4)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
	virtual void UpdateDisplayObject();   // 0x140a22b10

	uint64_t unkB0;       // 0xB0
	uint64_t unkB8;       // 0xB8
	bool     unkC0;       // 0xC0
	uint64_t unkC8[4];    // 0xC8  the component's HUD modes
	float    unkE8;       // 0xE8
	float    unkEC;       // 0xEC
	bool     unkF0;       // 0xF0
	bool     unkF1;       // 0xF1
	bool     unkF2;       // 0xF2
};

// The base classes' destructors, which the shared header does not declare yet.
void FUN_141b10fc0(BSTArrayBase* base);               // 0x141b10fc0
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // 0x141b11250

// The engine's dynamic array of T.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	BSTArray() {}                      // 0x141b10fd0
	BSTArray(const BSTArray& other);   // 0x140a28840
};

// One directional hit indicator's data.
struct HUDDirectionalHitIndicatorData;

// The hit indicators the component currently holds.  src: PC_PDB_2019 (declaration of ProcessActiveDirectionalHits)
class HUDDirectionalHitIndicatorDataArray
	: public BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> {};

// The HUD's directional hit indicators, before the results of a hit are known.
class FlashDirectionalHitIndicators : public HUDComponentBase {
protected:
	void ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray& hits);   // 0x140b35790

	HUDDirectionalHitIndicatorDataArray m_activeHits;   // 0xF8
};

// The directional hit indicators: the hit data, and the last hit result.  src: PC_PDB_2019
class DirectionalHitIndicators : public FlashDirectionalHitIndicators {
public:
	virtual void UpdateDisplayObject();   // 0x14127cc30

	uint8_t  unk110[0x8];                                 // 0x110  the last DirectionalHitIndicatorResultEvent
	HUDDirectionalHitIndicatorDataArray m_indicatorData;  // 0x118
	bool     m_bIndicatorsChanged;                        // 0x130
	uint32_t unk134;                                      // 0x134
	bool     m_bShowIndicators;                           // 0x138
	uint32_t unk13C;                                      // 0x13C
	BSSpinLock m_lock;                                    // 0x140
};

static_assert(sizeof(HUDComponentBase) == 0xF8, "HUDComponentBase layout");
static_assert(sizeof(FlashDirectionalHitIndicators) == 0x110, "FlashDirectionalHitIndicators layout");
static_assert(sizeof(DirectionalHitIndicators) == 0x148, "DirectionalHitIndicators layout");

void FUN_140a22cc0(HUDComponentBase* component);   // shows the component's widget
void FUN_140a22ce0(HUDComponentBase* component);   // hides the component's widget

// The hit data one update carries: the array itself, whether it was copied out at all, and the
// indicator flag the update consumed.
struct DirectionalHitUpdate {
	HUDDirectionalHitIndicatorDataArray data;   // 0x00
	bool bHaveData;                             // 0x18
	__declspec(align(8)) bool bShow;            // 0x20
};

// src: PC_PDB_2019 0x14127cc30
void DirectionalHitIndicators::UpdateDisplayObject()
{
	DirectionalHitUpdate update;

	{
		BSAutoLock<BSSpinLock> lock(m_lock);

		update.bHaveData = false;
		if (m_bIndicatorsChanged) {
			new (&update.data) HUDDirectionalHitIndicatorDataArray(m_indicatorData);
			update.bHaveData = true;
		}

		update.bShow = m_bShowIndicators;
		m_bShowIndicators = false;
	}

	if (update.bShow) {
		if (update.bHaveData) {
			FUN_140a22cc0(this);
			ProcessActiveDirectionalHits(update.data);
		} else {
			FUN_140a22ce0(this);
		}
	}

	HUDComponentBase::UpdateDisplayObject();

	if (update.bHaveData) {
		if (update.data.data) {
			update.data.Deallocate();
			update.data.size = 0;
		}
		FUN_141b10fc0(&update.data);
		FUN_141b11250(&update.data);
	}
}
}   // namespace f4m_14127cc30
