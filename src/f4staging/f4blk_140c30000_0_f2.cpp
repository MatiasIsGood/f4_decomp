// src/f4staging/f4blk_140c30000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <math.h>

// @f4 0x140c30340
namespace f4m_140c30340 {
// addr: 0x140c304d0
// src: public symbol PC_PDB_2019 0x140c304d0
// PipboyPrimitiveThrottledValue<bool>::Update()

extern float DAT_142c4b1f0;
extern float DAT_143845850;

// BSPrecisionTimer::GetTimer
extern __int64 FUN_141b158f0();

class BSPrecisionTimer_140c304d0
{
public:
    __int64 iStart;
    __int64 iDelay;
};

class PipboyThrottleManager_140c304d0;

class PipboyValue_140c304d0
{
public:
    virtual ~PipboyValue_140c304d0();

    void* pParent;
    unsigned int uiID;
    bool bDirty;
};

void FUN_140c47be0(PipboyValue_140c304d0* pValue);

class PipboyPrimitiveValueBool_140c304d0 : public PipboyValue_140c304d0
{
public:
    bool Value;
};

class IPipboyThrottledValue_140c304d0
{
public:
    virtual void FUN_140c30340() = 0;
};

class BoolPredicateImpl_140c304d0
{
public:
    virtual void Copy();
    virtual void Move();
    virtual bool Call(bool& a, bool& b);
};

class BoolPredicate_140c304d0
{
public:
    bool operator()(bool a, bool b) const
    {
        if (!pImpl)
            std::_Xbad_function_call();
        return pImpl->Call(a, b);
    }
    bool IsSet() const { return pImpl != 0; }

    void* aSpace[3];
    BoolPredicateImpl_140c304d0* pImpl;
};

class PipboyPrimitiveThrottledValueBool_140c304d0 : public PipboyPrimitiveValueBool_140c304d0, public IPipboyThrottledValue_140c304d0
{
public:
    virtual void FUN_140c30340();

    PipboyThrottleManager_140c304d0* rManager;
    bool LastCleanValue;
    BSPrecisionTimer_140c304d0 LastUpdateTimer;
    float DelayMs;
    BoolPredicate_140c304d0 Predicate;
};

class TimerHelper_140c304d0
{
public:
    static void Start(BSPrecisionTimer_140c304d0& t, float fDelay)
    {
        t.iStart = FUN_141b158f0();
        t.iDelay = (__int64)(DAT_143845850 * fDelay);
    }
};

void PipboyPrimitiveThrottledValueBool_140c304d0::FUN_140c30340()
{
    bool bValue;
    if (DelayMs != DAT_142c4b1f0
        && FUN_141b158f0() - LastUpdateTimer.iStart > LastUpdateTimer.iDelay
        && LastCleanValue != Value) {
        LastCleanValue = Value;
        TimerHelper_140c304d0::Start(LastUpdateTimer, DelayMs);
        FUN_140c47be0(this);
    } else if (Predicate.IsSet() && Predicate(LastCleanValue, Value)) {
        bValue = Value;
        float fDelay = DelayMs;
        if (fDelay != DAT_142c4b1f0) {
            LastCleanValue = bValue;
            TimerHelper_140c304d0::Start(LastUpdateTimer, fDelay);
        } else {
            LastCleanValue = bValue;
        }
        FUN_140c47be0(this);
    }
}
}   // namespace f4m_140c30340

// @f4 0x140c30400
namespace f4m_140c30400 {
extern const float DAT_142c4b1f0;
extern float DAT_143845850;

uint64_t FUN_141b158f0();
void FUN_140c47be0(void* owner);

struct Inner {
    uint8_t gap0[0x10];
    union {
        float currentValue;
        uint32_t currentBits;
    };
    uint64_t position;
    uint64_t duration;
    float rate;
    uint8_t gap1[4];
    std::function<bool(float, float)> predicate;
};

// PipboyPrimitiveThrottledValue<float>::Update  // src: PC_PDB_2019 0x140c30400
void FUN_140c30400(Inner* self)
{
    float delay;

    if (self->rate != DAT_142c4b1f0 &&
        (int64_t)(FUN_141b158f0() - self->position) > (int64_t)self->duration)
    {
        float target = *(float*)((char*)self - 8);
        if (target != self->currentValue)
        {
            delay = self->rate;
            self->currentValue = target;
            goto updateTimer;
        }
    }

    if (self->predicate)
    {
        if (self->predicate(self->currentValue, *(float*)((char*)self - 8)))
        {
            uint32_t bits = *(uint32_t*)((char*)self - 8);
            delay = self->rate;
            if (delay == DAT_142c4b1f0)
            {
                self->currentBits = bits;
                goto markDirty;
            }
            self->currentBits = bits;
            goto updateTimer;
        }
    }
    goto done;

updateTimer:
    self->position = FUN_141b158f0();
    self->duration = (int64_t)(float)(DAT_143845850 * delay);

markDirty:
    FUN_140c47be0((char*)self - 0x20);

done:
    ;
}
}   // namespace f4m_140c30400

// @f4 0x140c304d0
namespace f4m_140c304d0 {
// addr: 0x140c304d0
// src: public symbol PC_PDB_2019 0x140c304d0
// PipboyPrimitiveThrottledValue<bool>::Update()

extern float DAT_142c4b1f0;
extern float DAT_143845850;

// BSPrecisionTimer::GetTimer
extern __int64 FUN_141b158f0();

class BSPrecisionTimer_140c304d0
{
public:
    __int64 iStart;
    __int64 iDelay;
};

class PipboyThrottleManager_140c304d0;

class PipboyValue_140c304d0
{
public:
    virtual ~PipboyValue_140c304d0();

    void* pParent;
    unsigned int uiID;
    bool bDirty;
};

void FUN_140c47be0(PipboyValue_140c304d0* pValue);

class PipboyPrimitiveValueBool_140c304d0 : public PipboyValue_140c304d0
{
public:
    bool Value;
};

class IPipboyThrottledValue_140c304d0
{
public:
    virtual void FUN_140c304d0() = 0;
};

class BoolPredicateImpl_140c304d0
{
public:
    virtual void Copy();
    virtual void Move();
    virtual bool Call(bool& a, bool& b);
};

class BoolPredicate_140c304d0
{
public:
    bool operator()(bool a, bool b) const
    {
        if (!pImpl)
            std::_Xbad_function_call();
        return pImpl->Call(a, b);
    }
    bool IsSet() const { return pImpl != 0; }

    void* aSpace[3];
    BoolPredicateImpl_140c304d0* pImpl;
};

class PipboyPrimitiveThrottledValueBool_140c304d0 : public PipboyPrimitiveValueBool_140c304d0, public IPipboyThrottledValue_140c304d0
{
public:
    virtual void FUN_140c304d0();

    PipboyThrottleManager_140c304d0* rManager;
    bool LastCleanValue;
    BSPrecisionTimer_140c304d0 LastUpdateTimer;
    float DelayMs;
    BoolPredicate_140c304d0 Predicate;
};

class TimerHelper_140c304d0
{
public:
    static void Start(BSPrecisionTimer_140c304d0& t, float fDelay)
    {
        t.iStart = FUN_141b158f0();
        t.iDelay = (__int64)(DAT_143845850 * fDelay);
    }
};

void PipboyPrimitiveThrottledValueBool_140c304d0::FUN_140c304d0()
{
    bool bValue;
    if (DelayMs != DAT_142c4b1f0
        && FUN_141b158f0() - LastUpdateTimer.iStart > LastUpdateTimer.iDelay
        && LastCleanValue != Value) {
        LastCleanValue = Value;
        TimerHelper_140c304d0::Start(LastUpdateTimer, DelayMs);
        FUN_140c47be0(this);
    } else if (Predicate.IsSet() && Predicate(LastCleanValue, Value)) {
        bValue = Value;
        float fDelay = DelayMs;
        if (fDelay != DAT_142c4b1f0) {
            LastCleanValue = bValue;
            TimerHelper_140c304d0::Start(LastUpdateTimer, fDelay);
        } else {
            LastCleanValue = bValue;
        }
        FUN_140c47be0(this);
    }
}
}   // namespace f4m_140c304d0

// @f4 0x140c30970
namespace f4m_140c30970 {
extern float DAT_142c4b1b8;

bool FUN_140c30970(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > DAT_142c4b1b8;
}
}   // namespace f4m_140c30970

// @f4 0x140c30990
namespace f4m_140c30990 {
// FUN_140c30990: std::function call operator of a captured-threshold lambda: true when the two
// values differ by more than the threshold.

struct ThresholdLambda
{
    bool FUN_140c30990(const float& a_first, const float& a_second) const;

    void* vtable;
    float threshold;
};

bool ThresholdLambda::FUN_140c30990(const float& a_first, const float& a_second) const
{
    return fabsf(a_second - a_first) > threshold;
}
}   // namespace f4m_140c30990

// @f4 0x140c309b0
namespace f4m_140c309b0 {
extern float DAT_142c494e8;

bool FUN_140c309b0(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > DAT_142c494e8;
}
}   // namespace f4m_140c309b0

// @f4 0x140c309d0
namespace f4m_140c309d0 {
extern float DAT_142d2bb88;

bool FUN_140c309d0(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > DAT_142d2bb88;
}
}   // namespace f4m_140c309d0
