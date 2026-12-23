// src/f4staging/f4blk_140a80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include <type_traits>
#include <new>
#include "Setting.h"

// @f4 0x140a84330
namespace f4m_140a84330 {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;
    const char* data;
};
template<class T,class Allocator=BSTArrayHeapAllocator>
class BSTArray : public Allocator,public BSTArrayBase {
public: ~BSTArray();
};
class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
public: BSTArray<std::unique_ptr<BSGFxFunctionBase> > pFunctionsA;
};
namespace Scaleform { namespace GFx {
class Movie;
class Value {
public:
    enum ValueType { VT_Undefined=0,VT_Boolean=2,VT_ManagedBit=64 };
    union ValueUnion { bool BValue; void* pData; double NValue; const char* pString; };
    class ObjectInterface {
    public: void ObjectRelease(Value*,void*);
    };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
    Value(bool value) : pObjectInterface(0),Type(VT_Boolean) { mValue.BValue=value; }
    bool IsManagedValue() const { return (Type & VT_ManagedBit)!=0; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this,mValue.pData);
            pObjectInterface=0;
        }
        Type=VT_Undefined;
    }
};
}}
class BSGFxObject : public Scaleform::GFx::Value,public UsesBSGFXFunctionHandler {
public:
    struct BSGFxObjectInit {
        BSFixedStringCS ActionScriptClass;
        Scaleform::GFx::Value* pConstructorParamsA;
        unsigned int ConstructorParamsCount;
        BSGFxObjectInit(const char*,Scaleform::GFx::Value*,unsigned int);
    };
    BSGFxObject(Scaleform::GFx::Movie&,const BSGFxObjectInit&);
    Scaleform::GFx::Value CreateManagedString(const char*);
    bool Invoke(const char*,Scaleform::GFx::Value*);
    void PushBack(const Scaleform::GFx::Value&);
    bool GetMemberBool(const char*) const;
    void SetMemberBool(const char*,bool);
    Scaleform::GFx::Movie& GetParentMovie();
};
template<class T> class BSTOptional {
public:
    typename std::aligned_storage<sizeof(T),__alignof(T)>::type AlignedBuffer;
    bool hasValue;
    T& value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& x) : hasValue(false) {
        if (x.hasValue) { ::new (&AlignedBuffer) T(x.value()); hasValue=true; }
    }
    ~BSTOptional() { Reset(); }
    void Reset() { if (hasValue) { value().~T(); hasValue=false; } }
    bool operator==(const T& x) const { return hasValue && value()==x; }
    bool operator!=(const T& x) const { return !(*this==x); }
    void operator=(const T& x) {
        if (hasValue) value()=x;
        else { ::new (&AlignedBuffer) T(x); hasValue=true; }
    }
};
namespace nsHUDTypes {
class ObjectiveData {
public:
    BSFixedStringCS strObjectiveName;
    bool bCompleted;
    bool OrWithPrevious;
};
}
class HUDObjectiveDisplayEvent;
class ShowingExperienceEvent;
class CanDisplayNextHUDObjective;
class ObjectivesInWayOfXP;
template<class E> struct EventValueType;
template<> struct EventValueType<HUDObjectiveDisplayEvent> { typedef nsHUDTypes::ObjectiveData Type; };
template<> struct EventValueType<ShowingExperienceEvent> { typedef bool Type; };
template<> struct EventValueType<CanDisplayNextHUDObjective> { typedef bool Type; };
template<> struct EventValueType<ObjectivesInWayOfXP> { typedef bool Type; };
enum BSEventNotifyControl { BSEvent_Continue=0 };
template<class E> class BSTEventSource;
template<class E> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const E&,BSTEventSource<E>*);
};
enum CopyEventDataAction { CopyOnly=0,ClearReceived=1,ResetValue=2 };
template<class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename EventValueType<E>::Type> OptionalValue;
        bool EventReceived;
    };
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
    BSTEventValueData CopyEventData(CopyEventDataAction action) {
        BSAutoLock<BSSpinLock> guard(DataLock);
        BSTEventValueData result(EventDataStruct);
        if (action & ClearReceived) EventDataStruct.EventReceived=false;
        if (action & ResetValue) EventDataStruct.OptionalValue.Reset();
        return result;
    }
};
template<class E> class BSTValueRequestEvent;
template<class E> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTOptional<typename EventValueType<E>::Type> OptionalValue;
    BSSpinLock DataLock;
    void BroadcastEvent();
    void SetValue(const typename EventValueType<E>::Type& value) {
        BSAutoLock<BSSpinLock> guard(DataLock);
        const bool changed=!(OptionalValue==value);
        if (changed & changed) { OptionalValue=value; BroadcastEvent(); }
    }
};
struct ApplyColorUpdateEvent;
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;
    enum InitialDisplayState { INITIAL_DEFAULT=0 } InitialState;
};
template<class T> class NiRect { public: T m_left,m_right,m_top,m_bottom; };
class NiColorA { public: float r,g,b,a; };
struct UIShaderColors {
    NiRect<float> BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int EnabledStates;
};
struct UIShaderFXInfo;
template<int Alignment> class BSTAlignedHeapArrayAllocator { public: class Allocator; };
class BSGFxShaderFXTarget : public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator>&,BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator>&) const;
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    int eHUDColorType;
    int eBackgroundColorType;
    bool ShouldProvideQuads() const;
};
class CountdownTimer { public: unsigned __int64 StartTime,EndTime; bool IsActive; };
class HUDModeType;
class HUDModes {
public:
    BSTArray<HUDModeType> ValidHUDModesA;
    int ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};
class HUDDataBase;
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual bool ProcessHUDMessage(const HUDDataBase&);
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode(const BSTArray<HUDModeType>&);
    virtual void SetColor();
    virtual bool CanBeVisible() const;
    CountdownTimer FadeOutTimer;
    HUDModes ValidHUDModes;
    float fFadePerSecond;
    enum FADE_STATE { FADED_OUT=1 } eFadeState;
    bool bFlashElementsRegistered;
    bool bWidgetDisplayEnabled;
    bool DisplayWarningColor;
    void SetWidgetDisplayEnabled(bool);
    bool IsWidgetDisplayEnabled() const;
};
template<class T,unsigned int N> class BSTSmallArray {
public:
    unsigned int capacity;
    union Storage { void* heap; typename std::aligned_storage<sizeof(T)*N,__alignof(T)>::type local; } data;
    unsigned int size;
};
class HUDObjectiveUpdates : public HUDComponentBase {
public:
    BSGFxObject ObjectiveDataV;
    BSGFxObject ShownObjectivesV;
    BSGFxObject ObjectiveItemPoolV;
    BSTValueEventSource<CanDisplayNextHUDObjective> CanShowNextObjective;
    BSTValueEventSource<ObjectivesInWayOfXP> BlockingXPArea;
    BSTValueEventSink<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSink<ShowingExperienceEvent> ShowingExperience;
    BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget>,8> ObjectiveItemFXTargetsA;
    bool QueueClearObjectivesAfterFadeOut;
private:
    virtual void UpdateDisplayObject();
};
class UI { public: static UI* GetSingleton(); bool GetMenuOpen(const BSFixedString&); };
extern UI* DAT_1458d0898;
inline UI* UI::GetSingleton() { return DAT_1458d0898; }
namespace InterfaceStrings { const BSFixedString& QConsole(); }

void HUDObjectiveUpdates::UpdateDisplayObject() {
    BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData showingXP=ShowingExperience.CopyEventData(ClearReceived);
    if (showingXP.EventReceived)
        SetMemberBool("isShowingXP",showingXP.OptionalValue.hasValue && showingXP.OptionalValue.value());
    BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData topObjective=CurrentObjective.CopyEventData(ClearReceived);
    const bool hasObjective=topObjective.OptionalValue.hasValue;
    if (topObjective.EventReceived) {
        SetWidgetDisplayEnabled(hasObjective);
        if (hasObjective) {
            QueueClearObjectivesAfterFadeOut=false;
            Scaleform::GFx::Value initParams[3]={CreateManagedString(topObjective.OptionalValue.value().strObjectiveName.QString()),topObjective.OptionalValue.value().bCompleted,topObjective.OptionalValue.value().OrWithPrevious};
            BSGFxObject::BSGFxObjectInit initObj("HUDObjectiveItemData",initParams,3);
            BSGFxObject newData(GetParentMovie(),initObj);
            ObjectiveDataV.PushBack(newData);
        } else QueueClearObjectivesAfterFadeOut=true;
    }
    if (QueueClearObjectivesAfterFadeOut && eFadeState==FADED_OUT && !IsWidgetDisplayEnabled()) {
        QueueClearObjectivesAfterFadeOut=false;
        Invoke("ClearObjectives",0);
    }
    if (CanBeVisible() && !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QConsole())) Invoke("Update",0);
    BlockingXPArea.SetValue(ShouldProvideQuads() && !GetMemberBool("CanShowXP"));
    CanShowNextObjective.SetValue(!QueueClearObjectivesAfterFadeOut && GetMemberBool("CanAddMessage"));
    HUDComponentBase::UpdateDisplayObject();
}
static_assert(sizeof(Scaleform::GFx::Value)==32,"Value size");
static_assert(sizeof(BSGFxObject)==56,"UI object size");
static_assert(sizeof(BSGFxDisplayObject)==80,"Display object size");
static_assert(sizeof(BSGFxShaderFXTarget)==176,"Shader target size");
static_assert(sizeof(HUDComponentBase)==248,"HUD component size");
static_assert(sizeof(HUDObjectiveUpdates)==624,"Objectives size");
static_assert(offsetof(HUDObjectiveUpdates,CurrentObjective)==464,"Current objective offset");
static_assert(offsetof(HUDObjectiveUpdates,ShowingExperience)==512,"XP sink offset");
static_assert(offsetof(HUDObjectiveUpdates,QueueClearObjectivesAfterFadeOut)==616,"Clear flag offset");
}   // namespace f4m_140a84330

// @f4 0x140a84740
namespace f4m_140a84740 {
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
    // BSGFxObject::SetMemberString  src: PC_PDB_2019 (bound name)
    void SetMemberString(const char* name, const char* value);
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

    uint8_t padB0[0x38];
    float fadePerSecond;   // +E8
    uint8_t padEC[0xc];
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

// How fast quest updates fade.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> fQuestFadePerSecond;

// src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x128)
class BSTValueEventSink_HUDNotificationDisplayEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_HUDNotificationDisplayEvent();
    uint8_t pad00[0x30];
};

// The HUD's quest update notices.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class HUDQuestUpdates : public HUDComponentBase {
public:
    HUDQuestUpdates(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    BSTValueEventSink_HUDNotificationDisplayEvent QuestUpdateDisplayData;  // +0F8
    BSGFxShaderFXTarget UpdateType_tf;      // +128
    BSGFxShaderFXTarget QuestName_tf;       // +1D8
};

// Builds the notice's texts, sizes them from the left and clears them.  src: PC_PDB_2019 0x140a84740
HUDQuestUpdates::HUDQuestUpdates(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, FUN_140a4fa40()),
      UpdateType_tf(*GetChildElement(this, GFxValue(), "UpdateType_tf")),
      QuestName_tf(*GetChildElement(this, GFxValue(), "QuestName_tf"))
{
    fadePerSecond = fQuestFadePerSecond.uValue.f;
    UpdateType_tf.SetMemberString("autoSize", "left");
    QuestName_tf.SetMemberString("autoSize", "left");
    UpdateType_tf.SetText(0);
    QuestName_tf.SetText(0);
}
}   // namespace f4m_140a84740

// @f4 0x140a848a0
namespace f4m_140a848a0 {
class BSFixedStringCS {const char* data;public:~BSFixedStringCS();};
struct HUDNotificationDisplayData {BSFixedStringCS PrefixText,MessageText;};
template<class T> class BSTOptional {
 typename std::aligned_storage<sizeof(T),__alignof(T)>::type storage;bool initialized;
public:~BSTOptional() {if(initialized){reinterpret_cast<T*>(&storage)->~T();initialized=false;}}
};
template<class T> class BSTValueEvent {BSTOptional<T> OptionalValue;};
class HUDNotificationDisplayEvent:public BSTValueEvent<HUDNotificationDisplayData> {};
template<class T> class BSTEventSink {public:virtual ~BSTEventSink(){};};
template<class T> class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T> class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>* DAT_145a64c38;
template<class T> class BSTValueEventSink:public BSTEventSink<T> {
public:
 struct BSTEventValueData {BSTOptional<HUDNotificationDisplayData> OptionalValue;bool EventReceived;} EventDataStruct;
 BSSpinLock DataLock;
 virtual ~BSTValueEventSink() {if(DAT_145a64c38)DAT_145a64c38->source.UnregisterSink(this);}
};
struct ApplyColorUpdateEvent;
class BSGFxDisplayObject {unsigned char storage[72];public:virtual ~BSGFxDisplayObject();};
class BSGFxShaderFXTarget:public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {unsigned char storage[88];public:virtual ~BSGFxShaderFXTarget();};
class HUDComponentBase:public BSGFxShaderFXTarget {unsigned char storage[72];public:virtual ~HUDComponentBase();};
class HUDQuestUpdates:public HUDComponentBase {
 BSTValueEventSink<HUDNotificationDisplayEvent> QuestUpdateDisplayData;
 BSGFxShaderFXTarget UpdateType_tf,QuestName_tf;
public:virtual ~HUDQuestUpdates();
};
// src: PC_PDB_2019 0x140a848a0
HUDQuestUpdates::~HUDQuestUpdates() {}
}   // namespace f4m_140a848a0

// @f4 0x140a84960
namespace f4m_140a84960 {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;

private:
    const char* data;
};

namespace Scaleform {
namespace GFx {
class Value;
}
}

namespace UIUtils {
void SetText(Scaleform::GFx::Value& object, const char* text, bool html, bool translate);
}

class BSGFxDisplayObject {
public:
    bool SetText(const char* text);

private:
    unsigned char displayState[0xB8];
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();
    void SetWidgetDisplayEnabled(bool enabled);

private:
    unsigned char componentState[0xF0];
};

struct HUDNotificationData {
    BSFixedStringCS title;
    BSFixedStringCS description;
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

class HUDNotificationDisplayEvent {
public:
    typedef HUDNotificationData ValueType;
};

template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename Event::ValueType> value;
        bool eventReceived;
    };

    BSTEventValueData CopyEventData() {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData snapshot = eventData;
        eventData.eventReceived = false;
        return snapshot;
    }

private:
    void* vtable;
    BSTEventValueData eventData;
    BSSpinLock lock;
};

namespace Scaleform {
namespace GFx {
class Value {
    void* state[4];
};
}
}

class HUDQuestUpdates : public HUDComponentBase {
    void UpdateDisplayObject() override;

    BSTValueEventSink<HUDNotificationDisplayEvent> notification;
    BSGFxDisplayObject titleText;
    Scaleform::GFx::Value descriptionText;
};

// src: PC_PDB_2019 0x140a84960
void HUDQuestUpdates::UpdateDisplayObject() {
    const auto copyEvent = notification.CopyEventData();
    if (copyEvent.eventReceived) {
        const bool hasNotification = copyEvent.value.HasValue();
        SetWidgetDisplayEnabled(hasNotification);
        if (hasNotification) {
            titleText.SetText(copyEvent.value.Get().title.QString());
            UIUtils::SetText(descriptionText, copyEvent.value.Get().description.QString(), false, true);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a84960
