// src/f4staging/f4blk_140aa0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140aa7360
namespace f4m_140aa7360 {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void FUN_1420b9c80(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        FUN_1420b9c80(interface, this, object);
}

GFxValue* FUN_1420f0dc0(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_FUN_1420f1770;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_FUN_1420f1770* display) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_FUN_1420f1770** data =
            static_cast<BSGFxShaderFXTarget_FUN_1420f1770**>(allocator.data);
        BSGFxShaderFXTarget_FUN_1420f1770** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_FUN_1420f1770
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};



typedef BSGFxShaderFXTarget_FUN_1420f1770 DisplayTarget;

class HUDMeterBase;

void* FUN_140a4fac0(HUDMeterBase*) throw();
void FUN_140a22a70(HUDMeterBase*, const GFxValue&, void*, void*) throw();

class __declspec(novtable) HUDMeterBase : public BSGFxDisplayObject,
                                        public BSTEventSink<ApplyColorUpdateEvent> {
public:
    HUDMeterBase(const GFxValue& parent, void* flags) throw() {
        void* initialization = FUN_140a4fac0(this);
        FUN_140a22a70(this, parent, flags, initialization);
    }

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    unsigned char meterState[0x50];
};

struct CurrentRadsDisplayMagnitude;
class ShowingWideSubtitleEvent;

template <class Event>
struct BSTValueEventSink {
    BSTValueEventSink() throw();
    void* sinkState; unsigned char state[0x18];
};

class HUDRadiationMeter;
void FUN_140a22e20(HUDRadiationMeter*, bool);
void FUN_14210d680(DisplayTarget*, const char*);
extern const char DAT_142c50118[], DAT_142d18e48[], DAT_142d18e58[], DAT_142d18e60[], DAT_142d18e6c[];

class HUDRadiationMeter : public HUDMeterBase { // src: named vtables
public:
    HUDRadiationMeter(const GFxValue& parent, void* flags);
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    DisplayTarget radiationValue;
    DisplayTarget radiationLabel;
    DisplayTarget radiationIcon;
    unsigned char valueState[0x10];
    void* currentValue;
    uint32_t displayState;
    BSTValueEventSink<CurrentRadsDisplayMagnitude> radiationEvents;
    BSTValueEventSink<ShowingWideSubtitleEvent> subtitleEvents;
};

HUDRadiationMeter::HUDRadiationMeter(const GFxValue& parent, void* flags)
    : HUDMeterBase(parent, flags),
      radiationValue(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d18e48)),
      radiationLabel(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d18e58)),
      radiationIcon(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d18e60)),
      currentValue(0), displayState(0) {
    FUN_140a22e20(this, true);
    children.Add(&radiationValue);
    children.Add(&radiationLabel);
    children.Add(&radiationIcon);
    FUN_14210d680(&radiationLabel, DAT_142d18e6c);
    FUN_14210d680(&radiationValue, DAT_142c50118);
}
}   // namespace f4m_140aa7360

// @f4 0x140aa75c0
namespace f4m_140aa75c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

template <class T>
struct BSTOptional {
    T m_value;
    bool m_hasValue;

    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& a_rhs) : m_hasValue(false) {
        if (a_rhs.m_hasValue) {
            m_value = a_rhs.m_value;
            m_hasValue = true;
        }
    }
    void Reset() {
        if (m_hasValue) {
            m_hasValue = false;
        }
    }
};

extern uint32_t DAT_143775cd8;
extern uint32_t DAT_143775cf0;
extern float DAT_142c553b0;

struct RadState {
    BSTOptional<float> rad;
    bool flag;
};

class HUDRadiationMeter {
public:
    uint64_t unk00[0xe8 / 8];
    float m_unkE8;
    uint32_t unkEC;
    uint64_t unkF0[(0x330 - 0xf0) / 8];
    BSTOptional<float> m_rad;
    bool m_flag;
    uint8_t unk339;
    uint8_t unk33a;
    uint8_t unk33b;
    BSSpinLock m_lock;

    void FUN_140a22cc0();
    void FUN_140a22ce0();
    void Update();

private:
    void OnDamagedByRadiation(float a_rad);

    RadState ReadAndClear() {
        LockGuard guard(&m_lock);
        RadState res;
        if (m_rad.m_hasValue) {
            res.rad.m_value = m_rad.m_value;
            res.rad.m_hasValue = true;
        }
        res.flag = m_flag;
        m_flag = false;
        m_rad.Reset();
        return res;
    }
};

void HUDRadiationMeter::Update() {
    RadState s = ReadAndClear();
    if (s.flag) {
        if (s.rad.m_hasValue) {
            if (s.rad.m_value > 0.0f) {
                m_unkE8 = DAT_142c553b0 / static_cast<float>(DAT_143775cd8);
                FUN_140a22cc0();
                OnDamagedByRadiation(s.rad.m_value);
            }
        } else {
            m_unkE8 = DAT_142c553b0 / static_cast<float>(DAT_143775cf0);
            FUN_140a22ce0();
        }
    }
}
}   // namespace f4m_140aa75c0
