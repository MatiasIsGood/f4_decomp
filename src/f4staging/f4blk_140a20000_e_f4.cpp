// src/f4staging/f4blk_140a20000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x140a2e380
namespace f4m_140a2e380 {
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

// The experience meter's label.  src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> sHUDXP;

// src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x3E0)
class BSTValueEventSink_ExperienceMeterDisplayEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_ExperienceMeterDisplayEvent();
    uint8_t pad00[0x28];
};

// The HUD's experience meter.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class HUDExperienceMeter : public HUDComponentBase {
public:
    HUDExperienceMeter(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    BSGFxShaderFXTarget XPLabel;            // +0F8
    BSGFxShaderFXTarget XPBar;        // +1A8
    BSGFxShaderFXTarget LevelUpText;   // +258
    BSGFxShaderFXTarget NumberText;        // +308
    BSTValueEventSink_ExperienceMeterDisplayEvent ExperienceDisplayData;  // +3B8
    bool ShowingSyncedXP;                       // +3E0
};

// Builds the meter's movie parts and sets its label.  src: PC_PDB_2019 0x140a2e380
HUDExperienceMeter::HUDExperienceMeter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, FUN_140a4f7e0()),
      XPLabel(*GetChildElement(this, GFxValue(), "xptext")),
      XPBar(*GetChildElement(this, GFxValue(), "LevelUPBar")),
      LevelUpText(*GetChildElement(this, GFxValue(), "LeveUpTextClip")),
      NumberText(*GetChildElement(this, GFxValue(), "NumberText")),
      ShowingSyncedXP(false)
{
    XPLabel.SetText(sHUDXP.uValue.str);
}
}   // namespace f4m_140a2e380

// @f4 0x140a2e5d0
namespace f4m_140a2e5d0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType
            {
                VT_String = 6,
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* val, void* pobj);
            };

            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            ~Value()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
            }

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            ObjectInterface* pObjectInterface;  // 00
            unsigned int Type;                  // 08
            union
            {
                const char* pString;
                void* pData;
            } mValue;                           // 10
            unsigned __int64 DataAux;           // 18
        };
    }
}

class BSGFxObject : public Scaleform::GFx::Value
{
public:
    void SetMemberFloat(const char* apMemberName, float afValue);
    bool Invoke(const char* apFunctionName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs,
                unsigned int auiNumArgs);
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
    bool SetText(const char* apText);

    BSGFxDisplayObject* pDisplayParent;  // 28
    float fOriginalWidth;                // 30
    float fOriginalHeight;               // 34
    float fOriginalX;                    // 38
    float fOriginalY;                    // 3c
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    float fBrightnessColorR;    // 40
    float fBrightnessColorG;    // 44
    float fBrightnessColorB;    // 48
    float fBrightnessColorA;    // 4c
    float fTargetColorR;        // 50
    float fTargetColorG;        // 54
    float fTargetColorB;        // 58
    float fTargetColorA;        // 5c
    float fBackgroundColorR;    // 60
    float fBackgroundColorG;    // 64
    float fBackgroundColorB;    // 68
    float fBackgroundColorA;    // 6c
    float fFadeStartColorR;     // 70
    float fFadeStartColorG;     // 74
    float fFadeStartColorB;     // 78
    float fFadeStartColorA;     // 7c
    void* pShaderFXEffects;     // 80
    unsigned int uiEffectCount; // 88
    unsigned int uiFxFlags;     // 8c
    float fBlinkTimer;          // 90
    float fFadeTimer;           // 94
    unsigned int eFxType;       // 98
    unsigned int eLastFxType;   // 9c
    void* pEventSinkVtable;     // a0
    bool bIsWarning;            // a8
    bool bIsAlternate;          // a9
};

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual void UpdateDisplayObject();

    void* pShaderFXInfos;       // b0
    unsigned int uiInfoCount;   // b8
    unsigned int uiInfoFlags;   // bc
    float fFadeTargetAlpha;     // c0
    float fFadeStartAlpha;      // c4
    float fFadeElapsed;         // c8
    float fFadeDuration;        // cc
    float fCurrentAlpha;        // d0
    float fDisplayTimer;        // d4
    float fDisplayTime;         // d8
    float fLastUpdate;          // dc
    float fShowTime;            // e0
    float fHideTime;            // e4
    float fFadePerSecond;       // e8
    unsigned int uiHUDMode;     // ec
    bool bIsVisible;            // f0
    bool bWidgetEnabled;        // f1
};

void FUN_140a22cc0(HUDComponentBase* apComponent);
void FUN_140a22ce0(HUDComponentBase* apComponent);

template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            new (AlignedBuffer) T(arOther.Value());
            hasValue = true;
        }
    }

    const T& Value() const { return *reinterpret_cast<const T*>(AlignedBuffer); }

    union
    {
        char AlignedBuffer[sizeof(T)];
        unsigned int uiAlign;
    };
    bool hasValue;
};

struct ExperienceMeterDisplayData
{
    unsigned int XPAmount;   // 00
    float ProgressPercent;   // 04
    bool ShowLevelUp;        // 08
    bool SyncedXP;           // 09
};

struct ExperienceMeterDisplayEvent;

template <class T>
class BSTValueEventSink
{
public:
    virtual ~BSTValueEventSink();

    // The last value received and whether a new event arrived since it was read.
    struct ValueState
    {
        ValueState() : EventReceived(false) {}
        ValueState(const ValueState& arOther) : OptionalValue(arOther.OptionalValue), EventReceived(arOther.EventReceived) {}

        BSTOptional<ExperienceMeterDisplayData> OptionalValue;  // 00
        bool EventReceived;                                     // 10
    };

    ValueState State;      // 08
    BSSpinLock DataLock;   // 1c
};

class HUDExperienceMeter : public HUDComponentBase
{
public:
    virtual void UpdateDisplayObject();

    BSGFxShaderFXTarget XPLabel;                                          // 0f8
    BSGFxShaderFXTarget XPBar;                                            // 1a8
    BSGFxShaderFXTarget LevelUpText;                                      // 258
    BSGFxShaderFXTarget NumberText;                                       // 308
    BSTValueEventSink<ExperienceMeterDisplayEvent> ExperienceDisplayData; // 3b8
    bool ShowingSyncedXP;                                                 // 3e0
};

// A string with a fixed 260-character buffer.
struct FixedString260
{
    FixedString260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }

    char Buffer[260];         // 000
    char* pString;            // 108
    unsigned short sLen;      // 110
    unsigned short sMaxLen;   // 112
};

int FUN_140046b70(FixedString260* apString, const char* apFormat, ...);

class Actor;
unsigned short FUN_140d79e90(const Actor* apActor);
extern Actor* DAT_145aa4388;

void FUN_140ae1e90(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
void FUN_1412be320(const char* apSoundName);
void FUN_140b3a6c0();

extern bool DAT_143761c78;
extern const char* DAT_14372fe78;
extern float DAT_14375fdb0;
extern float DAT_14376bec8;

// src: PC_PDB_2019 0x140a2e5d0
void HUDExperienceMeter::UpdateDisplayObject()
{
    BSTValueEventSink<ExperienceMeterDisplayEvent>::ValueState xpData;
    {
        BSAutoLock<BSSpinLock> lock(ExperienceDisplayData.DataLock);
        new (&xpData) BSTValueEventSink<ExperienceMeterDisplayEvent>::ValueState(ExperienceDisplayData.State);
        ExperienceDisplayData.State.EventReceived = false;
    }

    if (xpData.EventReceived)
    {
        if (xpData.OptionalValue.hasValue)
        {
            FixedString260 numberText;
            FUN_140046b70(&numberText, "%04u", xpData.OptionalValue.Value().XPAmount);
            NumberText.SetText(numberText.c_str());

            float fPercent = xpData.OptionalValue.Value().ProgressPercent;
            if (DAT_143761c78)
            {
                if (fPercent > 1.0f)
                {
                    fPercent = fmodf(fPercent, 1.0f);
                }
                else if (!(fPercent >= 0.0f))
                {
                    fPercent = fmodf(fPercent, 1.0f) + 1.0f;
                }
            }
            else if (fPercent > 1.0f)
            {
                fPercent = 1.0f;
            }
            else if (!(fPercent >= 0.0f))
            {
                fPercent = 0.0f;
            }
            XPBar.SetMemberFloat("Percent", fPercent);

            ShowingSyncedXP = xpData.OptionalValue.Value().SyncedXP;
            if (xpData.OptionalValue.Value().ShowLevelUp)
            {
                FixedString260 youveReachedLevel;
                FUN_140046b70(&youveReachedLevel, "$$YOU'VE_REACHED_LEVEL %u.", FUN_140d79e90(DAT_145aa4388));
                FUN_140ae1e90(youveReachedLevel.c_str(), 0, true, true);

                Scaleform::GFx::Value gfxLevelUpString(DAT_14372fe78);
                LevelUpText.Invoke("AnimateText", 0, &gfxLevelUpString, 1);
                FUN_1412be320("UILevelUpText");
                FUN_140b3a6c0();
            }
            fFadePerSecond = DAT_14375fdb0;
            FUN_140a22cc0(this);
        }
        else
        {
            fFadePerSecond = ShowingSyncedXP ? DAT_14376bec8 : DAT_14375fdb0;
            FUN_140a22ce0(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a2e5d0
