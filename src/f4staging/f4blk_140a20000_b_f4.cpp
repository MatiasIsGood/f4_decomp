// src/f4staging/f4blk_140a20000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x140a2b1e0
namespace f4m_140a2b1e0 {
// HUDDirectionalHitIndicatorDataModel.cpp: BSTOptional<T>::SetValueIfDifferent.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arRhs);

    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    BSTArray& operator=(const BSTArray& arRhs)
    {
        arRhs.CopyTo(*this);
        return *this;
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDest) const;
};

template <class T1, class T2>
struct ArrayEqualFunctor
{
    ArrayEqualFunctor() {}

    bool operator()(const T1& arLeft, const T2& arRight) const { return arLeft == arRight; }
};

// The header template's body (out of line in the game, 0x140a318f0). Its body being visible in the unit is what gives
// SetValueIfDifferent the game's register choice (this in rdi, the result in bl).
template <class T, class Functor, class Allocator1, class Allocator2>
bool CompareArrays(const BSTArray<T, Allocator1>& arLeft, const BSTArray<T, Allocator2>& arRight, const Functor& arFunctor)
{
    uint32_t uiSize = arLeft.size;
    if (arRight.size != uiSize)
        return false;
    bool bEqual = true;
    for (uint32_t i = 0; i < uiSize && bEqual; ++i)
        bEqual = arFunctor(arLeft[i], arRight[i]);
    return bEqual;
}

struct HUDDirectionalHitIndicatorData
{
    bool operator==(const HUDDirectionalHitIndicatorData& arRhs) const { return fX == arRhs.fX && fY == arRhs.fY; }

    float fX;   // 00
    float fY;   // 04
};

class HUDDirectionalHitIndicatorDataArray
{
public:
    bool operator==(const HUDDirectionalHitIndicatorDataArray& arRhs) const
    {
        return CompareArrays(ActiveDirectionalHitsA, arRhs.ActiveDirectionalHitsA, ArrayEqualFunctor<HUDDirectionalHitIndicatorData, HUDDirectionalHitIndicatorData>());
    }

    BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> ActiveDirectionalHitsA;   // 00
};

template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && arValue == QValue(); }

    bool SetValueIfDifferent(const T& arValue);

    std::_Align_type<double, sizeof(T)> AlignedBuffer;   // 00
    bool                                 hasValue;        // 18
};

// src: PC_PDB_2019 0x140a2b1e0
template <>
bool BSTOptional<HUDDirectionalHitIndicatorDataArray>::SetValueIfDifferent(const HUDDirectionalHitIndicatorDataArray& arValue)
{
    bool bDifferent = !(*this == arValue);
    if (bDifferent)
        SetValue(arValue);
    return bDifferent;
}
}   // namespace f4m_140a2b1e0

// @f4 0x140a2b780
namespace f4m_140a2b780 {
class GFxValue;

// The Scaleform object interface that owns managed values.
class ObjectInterface {
public:
    void FUN_1420b9c80(GFxValue* value, void* data);
};

// A Scaleform value: the object interface, the type and the data.
class GFxValue {
public:
    ~GFxValue()
    {
        if (IsManaged()) {
            objectInterface->FUN_1420b9c80(this, data);
        }
    }

    bool IsManaged() const { return (type >> 6) & 1; }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
};

// Finds the named child of a display object; the result is written to (and returned from) child.
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

float FUN_1420f1020(GFxValue* object, const char* member);
void FUN_1420f10c0(GFxValue* object, const char* member, const char* text);
void* FUN_140a4f7a0();

extern const char DAT_142c50118[];

struct ApplyColorUpdateEvent;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

// A heap-allocated array of pointers.
template <class T>
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
};

// src: RTTI
class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();

    GFxValue value;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// src: RTTI (BSGFxShaderFXTarget); its constructor from a value is FUN_1420f1770.
class BSGFxShaderFXTarget_FUN_1420f1770 : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue& value);
    virtual ~BSGFxShaderFXTarget_FUN_1420f1770();

    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    PointerArray<BSGFxShaderFXTarget_FUN_1420f1770*> shaderTargets;
    uint64_t unkA8;
};

// src: RTTI
class HUDComponentBase : public BSGFxShaderFXTarget_FUN_1420f1770 {
public:
    virtual ~HUDComponentBase();
    void FUN_140a22ce0();

    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

// src: RTTI
class HUDMeterBase : public HUDComponentBase {
public:
    virtual ~HUDMeterBase();

    BSGFxShaderFXTarget_FUN_1420f1770 displayText;
    BSGFxShaderFXTarget_FUN_1420f1770 meterBar;
    BSGFxShaderFXTarget_FUN_1420f1770 bracket;
    BSGFxShaderFXTarget_FUN_1420f1770* optional;
    uint64_t unk310;
    bool unk318;
};

// src: RTTI (HUDMeter); its constructor is FUN_140a4e630.
class HUDMeter_FUN_140a4e630 : public HUDMeterBase {
public:
    HUDMeter_FUN_140a4e630(const GFxValue& value, void* arg2, void* arg3);
    virtual ~HUDMeter_FUN_140a4e630();
    void FUN_140a4e550(const char* name, uint32_t arg);
    void FUN_140a4e520(float percent);

    float unk320;
    uint32_t unk324;
    uint32_t unk328;
    bool unk32C;
};

// src: symbol map
class BSTValueEventSink_HUDEnemyHealthDisplayEvent {
public:
    BSTValueEventSink_HUDEnemyHealthDisplayEvent();

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: RTTI
class HUDEnemyHealthMeter : public HUDMeter_FUN_140a4e630 {
public:
    HUDEnemyHealthMeter(const GFxValue& value, void* arg2);
    virtual ~HUDEnemyHealthMeter();

    BSTValueEventSink_HUDEnemyHealthDisplayEvent displayEventSink;
    BSGFxShaderFXTarget_FUN_1420f1770 legendaryIcon;
    BSGFxShaderFXTarget_FUN_1420f1770 skullIcon;
    float legendaryIconWidth;
    float skullIconWidth;
};

// src: RTTI (vtable ??_7HUDEnemyHealthMeter@@6BBSGFxDisplayObject@@@)
HUDEnemyHealthMeter::HUDEnemyHealthMeter(const GFxValue& value, void* arg2)
    : HUDMeter_FUN_140a4e630(value, arg2, FUN_140a4f7a0()),
      legendaryIcon(*GetChildElement(&this->value, GFxValue(), "LegendaryIcon_mc")),
      skullIcon(*GetChildElement(&this->value, GFxValue(), "SkullIcon_mc"))
{
    legendaryIconWidth = FUN_1420f1020(&legendaryIcon.value, "width");
    skullIconWidth = FUN_1420f1020(&skullIcon.value, "width");
    FUN_140a22ce0();
    FUN_1420f10c0(&displayText.value, "autoSize", "center");
    unk328 = 2;
    FUN_140a4e550(DAT_142c50118, 0);
    FUN_140a4e520(0.0f);
    shaderTargets.push_back(&legendaryIcon);
    shaderTargets.push_back(&skullIcon);
}
}   // namespace f4m_140a2b780

// @f4 0x140a2b980
namespace f4m_140a2b980 {
// src: PC_PDB_2019 0x140a2b980
// virtual void HUDEnemyHealthMeter::UpdateDisplayObject()
// Takes the latest enemy health event under the sink's lock and, when it changed, shows or hides the meter, sets the
// name, health and background percentages and the warning colour, and lines the legendary and skull icons up after
// the label.

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

class BSGFxObject {
public:
    float GetMemberFloat(const char* name) const;
    void SetMemberBool(const char* name, bool value);
    void SetMemberFloat(const char* name, float value);

    uint8_t value[0x40];
};

class BSGFxShaderFXTarget {
public:
    void* vtable;          // 00
    BSGFxObject object;    // 08
    uint8_t unknown48[0x68];
};

struct HUDEnemyHealthDisplayEvent {
    BSFixedString sName;            // 00
    float fCurrentHealthPercent;    // 08
    float fBackgroundPercent;       // 0c
    bool bShowWarningColor;         // 10
    bool bLegendary;                // 11
    bool bShowSkull;                // 12
};

template <class T>
struct BSTOptional {
    uint64_t storage[(sizeof(T) + 7) / 8];
    bool hasValue;

    T& Value() { return *reinterpret_cast<T*>(storage); }
    const T& Value() const { return *reinterpret_cast<const T*>(storage); }

    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (hasValue) {
            Value().~T();
        }
    }
};

template <class T>
struct BSTValueEventData {
    BSTOptional<T> optionalValue;   // 00
    bool valueChanged;              // 20
};

template <class T>
class BSTValueEventSink {
public:
    void* vtable;                    // 00
    BSTValueEventData<T> eventData;  // 08
    BSSpinLock dataLock;             // 30
};

struct BSAutoLock {
    BSSpinLock* lock;

    explicit BSAutoLock(BSSpinLock* spinLock) : lock(spinLock) { lock->Lock(); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();

protected:
    void SetDisplayWarningColor(bool warning);

public:
    uint8_t unknown08[0xf8];
    BSGFxObject displayObject;      // 100
};

void FUN_140a22cc0(HUDComponentBase* component);   // shows the widget
void FUN_140a22ce0(HUDComponentBase* component);   // hides the widget

class HUDMeterBase : public HUDComponentBase {
protected:
    void SetMeterPercent(float percent);
    void SetBackgroundPercent(float percent);
    void SetLabel(const char* label, bool show);

public:
    uint8_t unknown140[0x1f0];
};

class HUDMeter : public HUDMeterBase {
};

extern const char DAT_142c7b718[];   // "x"
extern const float DAT_143761390;    // gap between the label and an icon

class HUDEnemyHealthMeter : public HUDMeter {
public:
    virtual void UpdateDisplayObject();

    BSTValueEventSink<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;  // 330
    BSGFxShaderFXTarget LegendaryIcon_mc;                                  // 368
    BSGFxShaderFXTarget SkullIcon_mc;                                      // 418
    float LegendaryWidth;                                                  // 4c8
    float SkullWidth;                                                      // 4cc
};

static inline BSTValueEventData<HUDEnemyHealthDisplayEvent> TakeEventData(
    BSTValueEventSink<HUDEnemyHealthDisplayEvent>& sink)
{
    BSAutoLock locker(&sink.dataLock);
    BSTValueEventData<HUDEnemyHealthDisplayEvent> eventDataCopy(sink.eventData);
    sink.eventData.valueChanged = false;
    return eventDataCopy;
}

void HUDEnemyHealthMeter::UpdateDisplayObject()
{
    BSTValueEventData<HUDEnemyHealthDisplayEvent> eventDataCopy(TakeEventData(CurrentEnemyHealthData));
    if (eventDataCopy.valueChanged) {
        if (eventDataCopy.optionalValue.hasValue) {
            const HUDEnemyHealthDisplayEvent& data = eventDataCopy.optionalValue.Value();
            FUN_140a22cc0(this);
            SetLabel(data.sName.QString(), true);
            SetMeterPercent(data.fCurrentHealthPercent);
            SetBackgroundPercent(data.fBackgroundPercent);
            SetDisplayWarningColor(data.bShowWarningColor);
            LegendaryIcon_mc.object.SetMemberBool("visible", data.bLegendary);
            SkullIcon_mc.object.SetMemberBool("visible", data.bShowSkull);
            if (data.bLegendary || data.bShowSkull) {
                const float labelX = displayObject.GetMemberFloat(DAT_142c7b718);
                float iconX = displayObject.GetMemberFloat("width") + labelX;
                if (data.bLegendary) {
                    LegendaryIcon_mc.object.SetMemberFloat(DAT_142c7b718, iconX);
                    iconX += DAT_143761390 + LegendaryWidth;
                }
                if (data.bShowSkull) {
                    SkullIcon_mc.object.SetMemberFloat(DAT_142c7b718, iconX);
                }
            }
        } else {
            FUN_140a22ce0(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a2b980
