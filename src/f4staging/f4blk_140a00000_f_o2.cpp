// src/f4staging/f4blk_140a00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140a0f010
namespace f4m_140a0f010 {
template <class T>
struct Optional
{
    T value;
    bool engaged;

    Optional& operator=(const T& other)
    {
        if (engaged)
            value = other;
        else
        {
            value = other;
            engaged = true;
        }
        return *this;
    }
};

const uint64_t& FUN_140a145c0(void* source);

// Value computed from its source on first use.
struct LazySourceValue
{
    Optional<uint64_t> cached;
    void* source;

    const uint64_t& Get()
    {
        if (!cached.engaged)
            cached = FUN_140a145c0(source);
        return cached.value;
    }
};

struct LazyCount
{
    Optional<uint32_t> cached;
    LazySourceValue* source;

    uint32_t Get()
    {
        if (!cached.engaged)
            cached = static_cast<uint32_t>(source->Get());
        return cached.value;
    }
};

struct CountQuery
{
    LazyCount* count;

    uint32_t FUN_140a0f010();
};

uint32_t CountQuery::FUN_140a0f010()
{
    uint32_t value = count->Get();
    return value > 999 ? 999 : value;
}
}   // namespace f4m_140a0f010

// @f4 0x140a0f090
namespace f4m_140a0f090 {
// src: PC_PDB_2019 0x140a0f090

template <class T>
struct Optional140a0f090 {
    Optional140a0f090& operator=(const T& v)
    {
        if (hasValue) {
            value = v;
        } else {
            ::new (&value) T(v);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct Value140a0f090 {
    uint32_t unk0;
    uint32_t count;
};

struct Source140a0f090;

const Value140a0f090& FUN_140a145c0(Source140a0f090* source);

struct Inner140a0f090 {
    const Value140a0f090& Get()
    {
        if (!cached.hasValue) {
            cached = FUN_140a145c0(source);
        }
        return cached.value;
    }

    Optional140a0f090<Value140a0f090> cached;
    Source140a0f090* source;
};

struct Outer140a0f090 {
    void SetCount(uint32_t v)
    {
        count = v;
        if (!hasCount) {
            hasCount = true;
        }
    }

    uint32_t GetCount()
    {
        if (!hasCount) {
            SetCount(inner->Get().count);
        }
        return count;
    }

    uint32_t count;
    bool hasCount;
    Inner140a0f090* inner;
};

uint32_t FUN_140a0f090(Outer140a0f090** a0)
{
    uint32_t count = (*a0)->GetCount();
    return count > 999 ? 999 : count;
}
}   // namespace f4m_140a0f090

// @f4 0x140a0f110
namespace f4m_140a0f110 {
// addr: 0x140a0f110
// src: public symbol name, PC_PDB_2019 0x140a0f110
// HUDAmmoCounter lambda: takes and clears the pending flag under the data lock.

struct HUDAmmoCounter_140a0f110
{
    char base[0x1e2];
    bool pendingUpdate;
    char pad[1];
    BSSpinLock dataLock;
};

struct Lambda_140a0f110
{
    bool FUN_140a0f110();

    HUDAmmoCounter_140a0f110* self;
};

bool Lambda_140a0f110::FUN_140a0f110()
{
    HUDAmmoCounter_140a0f110* owner = self;
    BSAutoLock<BSSpinLock> locker(owner->dataLock);
    bool result[3];
    result[2] = owner->pendingUpdate;
    owner->pendingUpdate = false;
    return result[2];
}
}   // namespace f4m_140a0f110

// @f4 0x140a0f1a0
namespace f4m_140a0f1a0 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct OutputRecord {
    uint32_t value;
    uint8_t found;
    uint8_t reserved[3];
    uint8_t extra;
};


uint32_t * FUN_140a0f1a0(int64_t *argument1,uint32_t *argument2)
{
  OutputRecord *out;
  uint32_t *value1;
  int64_t value2;
  uint8_t *foundSlot;

  value2 = *argument1;
  value1 = (uint32_t *)(value2 + 0x224);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out = (OutputRecord *)argument2;
  foundSlot = &out->found;
  *foundSlot = 0;
  if (*(char *)(value2 + 0x21c) != '\0') {
    out->value = *(uint32_t *)(value2 + 0x218);
    *foundSlot = 1;
  }
  out->extra = *(uint8_t *)(value2 + 0x220);
  *(uint8_t *)(value2 + 0x220) = 0;

  return argument2;
}
}   // namespace f4m_140a0f1a0

// @f4 0x140a0f250
namespace f4m_140a0f250 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* FUN_140a146d0(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t FUN_140a0f250(const LookupHolder* holder)
{
    return FUN_140a146d0(holder->key)->value;
}
}   // namespace f4m_140a0f250

// @f4 0x140a0f280
namespace f4m_140a0f280 {
class LookupKeyF280;
uint32_t* FUN_140a146d0(LookupKeyF280* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t FUN_140a0f280(LookupKeyF280* const* holder)
{
    return *FUN_140a146d0(*holder);
}
}   // namespace f4m_140a0f280

// @f4 0x140a0f2b0
namespace f4m_140a0f2b0 {
struct OptionalValue_140a0f2b0
{
    OptionalValue_140a0f2b0() throw() : hasValue(false) {}
    OptionalValue_140a0f2b0(const OptionalValue_140a0f2b0& other) throw() : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) uint32_t(other.value);
            hasValue = true;
        }
    }
    uint32_t value;
    bool hasValue;
};

struct Result_140a0f2b0
{
    Result_140a0f2b0(const OptionalValue_140a0f2b0& o) throw() : optional(o) {}
    OptionalValue_140a0f2b0 optional;   // 0x00
    bool flag;                          // 0x08
};

struct SharedData_140a0f2b0
{
    char pad00[0x1f8];
    OptionalValue_140a0f2b0 optional;   // 0x1f8
    bool flag;                  // 0x200
    char pad201[3];
    BSSpinLock lock;            // 0x204
};

struct BSAutoLock_140a0f2b0
{
    explicit BSAutoLock_140a0f2b0(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~BSAutoLock_140a0f2b0() throw()
    {
        if (lock)
            lock->Unlock();
    }
    BSSpinLock* lock;
};

// src: PC_PDB_2019 0x140a0f2b0 (HUDAmmoCounter.cpp lambda operator(); returns the optional value + flag under the lock)
struct Handle_140a0f2b0
{
    SharedData_140a0f2b0* data;

    Result_140a0f2b0 FUN_140a0f2b0();
};

Result_140a0f2b0 Handle_140a0f2b0::FUN_140a0f2b0()
{
    SharedData_140a0f2b0* d = data;
    BSAutoLock_140a0f2b0 guard(&d->lock);
    Result_140a0f2b0 result(d->optional);
    result.flag = d->flag;
    d->flag = false;
    return result;
}
}   // namespace f4m_140a0f2b0

// @f4 0x140a0f360
namespace f4m_140a0f360 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* FUN_140a144c0(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t FUN_140a0f360(const LookupHolder* holder)
{
    return FUN_140a144c0(holder->key)->value;
}
}   // namespace f4m_140a0f360

// @f4 0x140a0f390
namespace f4m_140a0f390 {
class LookupKeyF390;
uint32_t* FUN_140a144c0(LookupKeyF390* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t FUN_140a0f390(LookupKeyF390* const* holder)
{
    return *FUN_140a144c0(*holder);
}
}   // namespace f4m_140a0f390

// @f4 0x140a0f3d0
namespace f4m_140a0f3d0 {
// Template matching BSTOptional<T> layout in HUDAmmoCounter (0x140a0e530 / 0x140a13e60).
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return value; }
    T& GetValue() { return value; }

    void SetValue(const T& arValue) {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
    }

    bool operator==(const T& arOther) const {
        return bHasValue && value == arOther;
    }

    bool operator!=(const T& arOther) const {
        return !(*this == arOther);
    }

    bool SetValueIfDifferent(const T& arValue) {
        const bool bChanged = (*this != arValue);
        if (bChanged) {
            SetValue(arValue);
        }
        return bChanged;
    }

private:
    T value;
    bool bHasValue;
};

struct PlayerAmmoCountEvent {};

template <class T>
struct BSTValueEventSink {
    struct BSTEventValueData {
        uint32_t clipCount;
        uint32_t reserveCount;
        bool bShowAmmo;
    };
};

struct PlayerAmmoCountCalculation {
    typedef BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ResultType;
};

template <class Func>
class BSTCachedCalculation {
public:
    typedef typename Func::ResultType ValueType;

    const ValueType& operator()() {
        if (!cachedValue.HasValue()) {
            cachedValue.SetValue(func());
        }
        return cachedValue.GetValue();
    }

private:
    BSTOptional<ValueType> cachedValue;
    Func func;
};

template <>
class BSTCachedCalculation<PlayerAmmoCountCalculation> {
public:
    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData& operator()();
};

struct ShowAmmoCalculation {
    typedef bool ResultType;
    BSTCachedCalculation<PlayerAmmoCountCalculation>* pAmmoCalc;

    bool operator()() const {
        return (*pAmmoCalc)().bShowAmmo;
    }
};

extern "C" uint32_t FUN_140a0f010(const void* apCalculation);

struct AmmoCountCalculation {
    typedef uint32_t ResultType;
    void* pSource;

    uint32_t operator()() const {
        return FUN_140a0f010(this);
    }
};

// Base UI display object (0x50 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct BSGFxDisplayObject {
    void* vftable;
    uint64_t movieImpl;
    uint64_t gfxValue[5];
    uint64_t parentObject;
    uint64_t displayState[2];
};

// Base HUD component (0xf8 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct HUDComponentBase : public BSGFxDisplayObject {
    void* applyColorSinkVftable;
    uint64_t componentFields[20];
};

class HUDAmmoCounter : public HUDComponentBase {
public:
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<uint32_t> cachedClipCount;
};

struct AmmoDisplayCheckFunctor {
    BSTCachedCalculation<ShowAmmoCalculation>* pbShowAmmo;
    HUDAmmoCounter* pCounter;
    BSTCachedCalculation<AmmoCountCalculation>* puAmmoCount;
};

// src: PC_PDB_2019 0x140a0f3d0
extern "C" bool FUN_140a0f3d0(const AmmoDisplayCheckFunctor* apContext) {
    return (*apContext->pbShowAmmo)() &&
           apContext->pCounter->cachedClipCount.SetValueIfDifferent((*apContext->puAmmoCount)());
}
}   // namespace f4m_140a0f3d0

// @f4 0x140a0f4c0
namespace f4m_140a0f4c0 {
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

    bool operator==(const T& arValue) const { return hasValue && QValue() == arValue; }

    bool SetValueIfDifferent(const T& arValue)
    {
        bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool                           hasValue;
};

template <class T, class F>
class BSTCachedCalculation
{
public:
    const T& operator()()
    {
        if (!Value.HasValue())
            Value.SetValue(Function());
        return Value.QValue();
    }

    BSTOptional<T> Value;
    F              Function;
};

// Stand-in for BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData: only the flag at +8 is read here.
struct PlayerAmmoCountEventValueData
{
    void* pad00;
    bool  bValue;   // 08
};

// Stand-in for BSTCachedCalculation<PlayerAmmoCountCalculation> (0x140a145c0).
struct PlayerAmmoCountCachedCalculation;
PlayerAmmoCountEventValueData& FUN_140a145c0(PlayerAmmoCountCachedCalculation* apCalc);

// Stand-in for <lambda_8a64afcbe7eaa393d672becf32ca09da> (0x140a0f090).
struct AmmoCountLambda
{
    uint32_t FUN_140a0f090() const;
    uint32_t operator()() const { return FUN_140a0f090(); }

    void* pCapture;
};

// Stand-in for the lambda the cached flag is built on.
struct ShownLambda
{
    bool operator()() const { return FUN_140a145c0(pCalc).bValue; }

    PlayerAmmoCountCachedCalculation* pCalc;
};

struct HUDAmmoCounterData
{
    char                  pad000[0x1a0];
    BSTOptional<uint32_t> optAmmoCount;   // 1a0
};

// Stand-in for <lambda_2a04e074e365a5cb3761d51edc823ce2> (HUDAmmoCounter.cpp): captures by reference.
struct UpdateAmmoCountLambda
{
    bool FUN_140a0f4c0() const;

    BSTCachedCalculation<bool, ShownLambda>&         rShown;
    HUDAmmoCounterData&                              rData;
    BSTCachedCalculation<uint32_t, AmmoCountLambda>& rAmmoCount;
};

// src: PC_PDB_2019 0x140a0f4c0 (<lambda_2a04e074e365a5cb3761d51edc823ce2>::operator())
bool UpdateAmmoCountLambda::FUN_140a0f4c0() const
{
    return rShown() && rData.optAmmoCount.SetValueIfDifferent(rAmmoCount());
}
}   // namespace f4m_140a0f4c0

// @f4 0x140a0f5b0
namespace f4m_140a0f5b0 {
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

    bool operator==(const T& arValue) const { return hasValue && QValue() == arValue; }

    bool SetValueIfDifferent(const T& arValue)
    {
        bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool                           hasValue;
};

template <class T, class F>
class BSTCachedCalculation
{
public:
    const T& operator()()
    {
        if (!Value.HasValue())
            Value.SetValue(Function());
        return Value.QValue();
    }

    BSTOptional<T> Value;
    F              Function;
};

// Stand-in for BSTCachedCalculation<<lambda_4010ab3c44c4d08979c12be5f16558a0> > (0x140a146d0): returns an optional count.
struct AmmoEventCachedCalculation;
const BSTOptional<uint32_t>& FUN_140a146d0(AmmoEventCachedCalculation* apCalc);

// Stand-in for the lambda the cached flag is built on.
struct HasCountLambda
{
    bool operator()() const { return FUN_140a146d0(pCalc).HasValue(); }

    AmmoEventCachedCalculation* pCalc;
};

// Stand-in for the lambda the cached count is built on.
struct CountLambda
{
    uint32_t operator()() const { return FUN_140a146d0(pCalc).QValue(); }

    AmmoEventCachedCalculation* pCalc;
};

struct HUDAmmoCounterData
{
    char                  pad000[0x1b0];
    BSTOptional<uint32_t> optAmmoCount;   // 1b0
};

// Stand-in for <lambda_f729c8d81003cfa60821a82fa9c49dc2> (HUDAmmoCounter.cpp): captures by reference.
struct UpdateAmmoCountLambda
{
    bool FUN_140a0f5b0() const;

    BSTCachedCalculation<bool, HasCountLambda>&      rShown;
    HUDAmmoCounterData&                              rData;
    BSTCachedCalculation<uint32_t, CountLambda>&     rAmmoCount;
};

// src: PC_PDB_2019 0x140a0f5b0 (<lambda_f729c8d81003cfa60821a82fa9c49dc2>::operator())
bool UpdateAmmoCountLambda::FUN_140a0f5b0() const
{
    return rShown() && rData.optAmmoCount.SetValueIfDifferent(rAmmoCount());
}
}   // namespace f4m_140a0f5b0

// @f4 0x140a0f6a0
namespace f4m_140a0f6a0 {
// Template matching BSTOptional<T> layout in HUDAmmoCounter (0x140a0e530 / 0x140a13e60).
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return value; }
    T& GetValue() { return value; }

    void SetValue(const T& arValue) {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
    }

    bool operator==(const T& arOther) const {
        return bHasValue && value == arOther;
    }

    bool operator!=(const T& arOther) const {
        return !(*this == arOther);
    }

    bool SetValueIfDifferent(const T& arValue) {
        const bool bChanged = (*this != arValue);
        if (bChanged) {
            SetValue(arValue);
        }
        return bChanged;
    }

private:
    T value;
    bool bHasValue;
};

struct EventData_140a144c0 {
    uint32_t value;
    bool bFlag;
};

template <class T>
struct BSTOptional_140a144c0 : public T {};

class EventSink_140a144c0 {
public:
    const BSTOptional_140a144c0<EventData_140a144c0>& GetEventData_140a144c0();
};

template <class Func>
class BSTCachedCalculation {
public:
    typedef typename Func::ResultType ValueType;

    const ValueType& operator()() {
        if (!cachedValue.HasValue()) {
            cachedValue.SetValue(func());
        }
        return cachedValue.GetValue();
    }

private:
    BSTOptional<ValueType> cachedValue;
    Func func;
};

struct ShowFlagCalculation {
    typedef bool ResultType;
    EventSink_140a144c0* pEventSink;

    bool operator()() const {
        return pEventSink->GetEventData_140a144c0().bFlag;
    }
};

struct ValueCalculation {
    typedef uint32_t ResultType;
    EventSink_140a144c0* pEventSink;

    uint32_t operator()() const {
        return pEventSink->GetEventData_140a144c0().value;
    }
};

// Base UI display object (0x50 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct BSGFxDisplayObject {
    void* vftable;
    uint64_t movieImpl;
    uint64_t gfxValue[5];
    uint64_t parentObject;
    uint64_t displayState[2];
};

// Base HUD component (0xf8 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct HUDComponentBase : public BSGFxDisplayObject {
    void* applyColorSinkVftable;
    uint64_t componentFields[20];
};

class HUDAmmoCounter : public HUDComponentBase {
public:
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<uint32_t> cachedClipCount;
    BSTOptional<uint32_t> cachedReserveCount;
    BSTOptional<uint32_t> cachedAmmoDisplay;
};

struct AmmoReserveCheckFunctor {
    BSTCachedCalculation<ShowFlagCalculation>* pbShouldShow;
    HUDAmmoCounter* pCounter;
    BSTCachedCalculation<ValueCalculation>* puValue;
};

// src: PC_PDB_2019 0x140a0f6a0
extern "C" bool FUN_140a0f6a0(const AmmoReserveCheckFunctor* apContext) {
    return (*apContext->pbShouldShow)() &&
           apContext->pCounter->cachedAmmoDisplay.SetValueIfDifferent((*apContext->puValue)());
}
}   // namespace f4m_140a0f6a0

// @f4 0x140a0f7c0
namespace f4m_140a0f7c0 {
struct Object;
struct Type1_0;
struct Result0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Result0
{
	unsigned int u0;
};

Result0* FUN_140a144c0(unsigned __int64);

unsigned char FUN_140a0f7c0(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u4)
	{
	Result0* r0 = FUN_140a144c0(v0->u8);
	v0->u0 = r0->u0;
	if (!v0->u4)
	{
	v0->u4 = 1;
	}
	}
	return (v0->u0 - 1) <= 5;
}
}   // namespace f4m_140a0f7c0

// @f4 0x140a0f820
namespace f4m_140a0f820 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object5* m10;
    Object6* m18;
};

struct Object2
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x1a8];
    int m1a8;
    unsigned char m1ac;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object6
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object7* m8;
};

struct Object7
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object8
{
    int m0;
};

extern "C" unsigned char FUN_140a0f6a0(void*);
extern "C" Object8* FUN_140a144c0(void*);

bool FUN_140a0f820(Object* apArg1)
{
    Object3* value3;
    Object3* value2;
    Object5* value6;
    Object5* value4;
    Object6* value15;
    Object7* value11;
    Object6* value12;
    Object7* value7;
    Object8* result2;
    if (apArg1->m0->m1ac != 0)
    {
        value3 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            unsigned char value;
            if (apArg1->m8->m8->m1ac == 0 || ((unsigned int)(apArg1->m8->m8->m1a8 - 1)) > 5)
            {
                value = 0;
            }
            else
            {
                value = 1;
            }
            value2 = apArg1->m8;
            apArg1->m8->m0 = value;
            value2->m1 = 1;
            value3 = value2;
        }
        if (value3->m0 == 0)
        {
            goto L_c5;
        }
    }
    value6 = apArg1->m10;
    if (apArg1->m10->m1 == 0)
    {
        value4 = apArg1->m10;
        value4->m0 = FUN_140a0f6a0(&apArg1->m10->m8);
        if (value4->m1 == 0)
        {
            value4->m1 = 1;
        }
        value6 = value4;
    }
    if (value6->m0 == 0)
    {
        goto L_c5;
    }
    value15 = apArg1->m18;
    if (apArg1->m18->m1 == 0)
    {
        value11 = apArg1->m18->m8;
        value12 = apArg1->m18;
        if (apArg1->m18->m8->m4 == 0)
        {
            value7 = apArg1->m18->m8;
            result2 = FUN_140a144c0(apArg1->m18->m8->m8);
            value7->m0 = result2->m0;
            if (value7->m4 == 0)
            {
                value7->m4 = 1;
            }
            value11 = value7;
        }
        value12->m0 = (((unsigned int)(value11->m0 - 1)) <= 5);
        if (value12->m1 == 0)
        {
            value12->m1 = 1;
        }
        value15 = value12;
    }
    if (value15->m0 == 0)
    {
        goto L_c5;
    }
    return true;
    L_c5: ;
    return false;
}
}   // namespace f4m_140a0f820

// @f4 0x140a0f930
namespace f4m_140a0f930 {
struct CachedResult4 {
    int32_t value0;
    bool flag4;
};

struct CachedResult8 {
    char pad0[8];
    bool flag8;
};

extern CachedResult4* FUN_140a144c0(void* ctx);
extern CachedResult8* FUN_140a145c0(void* ctx);
extern CachedResult4* FUN_140a146d0(void* ctx);

template <typename T>
struct CachedValue {
    T value;
    bool valid;
    void* ctx;

    void set(T v) {
        if (valid) {
            value = v;
        } else {
            value = v;
            valid = true;
        }
    }
};

struct HUDAmmoCounter {
    char pad0[0x1a8];
    uint32_t count;
    bool flag;
};

struct AmmoCounterLambda {
    CachedValue<bool>* check1;
    CachedValue<bool>* check2;
    CachedValue<bool>* check3;
    CachedValue<int32_t>* check4;
    HUDAmmoCounter* counter;
};

// src: PC_PDB_2019 0x140a0f930
bool FUN_140a0f930(AmmoCounterLambda* self) {
    CachedValue<bool>* c1 = self->check1;
    if (!c1->valid) {
        c1->set(FUN_140a145c0(c1->ctx)->flag8);
    }
    if (!c1->value) {
        return true;
    }

    CachedValue<bool>* c2 = self->check2;
    if (!c2->valid) {
        c2->set(FUN_140a144c0(c2->ctx)->flag4);
    }
    if (!c2->value) {
        return true;
    }

    CachedValue<bool>* c3 = self->check3;
    if (!c3->valid) {
        c3->set(FUN_140a146d0(c3->ctx)->flag4);
    }
    if (!c3->value) {
        return true;
    }

    CachedValue<int32_t>* c4 = self->check4;
    if (!c4->valid) {
        c4->set(FUN_140a146d0(c4->ctx)->value0);
    }
    if (c4->value == 5) {
        return true;
    }

    HUDAmmoCounter* hud = self->counter;
    if (!hud->flag || hud->count <= 3) {
        return true;
    }

    return false;
}
}   // namespace f4m_140a0f930

// @f4 0x140a0fa70
namespace f4m_140a0fa70 {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays

struct Object_140a0fa70;
struct Object2_140a0fa70;
struct Object3_140a0fa70;
struct Object4_140a0fa70;
struct Object5_140a0fa70;
struct Object6_140a0fa70;
struct Object7_140a0fa70;
struct Object8_140a0fa70;
struct Object9_140a0fa70;
struct Object10_140a0fa70;

struct Object_140a0fa70
{
    Object2_140a0fa70* m0; // +0x0
    Object3_140a0fa70* m8; // +0x8
    Object5_140a0fa70* m10; // +0x10
    Object6_140a0fa70* m18; // +0x18
    Object7_140a0fa70* m20; // +0x20
    Object8_140a0fa70* m28; // +0x28
    Object9_140a0fa70* m30; // +0x30
    Object10_140a0fa70* m38; // +0x38
};

struct Object2_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4_140a0fa70
{
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
};

struct Object5_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object6_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object7_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object9_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object10_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char FUN_140a0ef90(void*);
unsigned char FUN_140a0f110(void*);
unsigned char FUN_140a0f3d0(void*);
unsigned char FUN_140a0f4c0(void*);
unsigned char FUN_140a0f5b0(void*);
unsigned char FUN_140a0f820(void*);
unsigned char FUN_140a0f930(void*);
Object4_140a0fa70* FUN_140a145c0(void*);

bool FUN_140a0fa70(Object_140a0fa70* apArg1)
{
    Object2_140a0fa70* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140a0fa70* value = apArg1->m0;
        unsigned char result = FUN_140a0f930(&apArg1->m0->m8);
        value->m0 = result;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object3_140a0fa70* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3_140a0fa70* value4 = apArg1->m8;
            Object4_140a0fa70* result2 = (Object4_140a0fa70*)FUN_140a145c0(apArg1->m8->m8);
            value4->m0 = result2->mc;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        void* value31 = value7;
        if (value7->m0 == 0)
        {
            Object5_140a0fa70* value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5_140a0fa70* value8 = apArg1->m10;
                unsigned char result3 = FUN_140a0f110(&apArg1->m10->m8);
                value8->m0 = result3;
                if (value8->m1 == 0)
                {
                    value8->m1 = 1;
                }
                value10 = value8;
            }
            void* value30 = value10;
            if (value10->m0 == 0)
            {
                Object6_140a0fa70* value13 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6_140a0fa70* value11 = apArg1->m18;
                    unsigned char result4 = FUN_140a0f5b0(&apArg1->m18->m8);
                    value11->m0 = result4;
                    if (value11->m1 == 0)
                    {
                        value11->m1 = 1;
                    }
                    value13 = value11;
                }
                void* value29 = value13;
                if (value13->m0 == 0)
                {
                    Object7_140a0fa70* value16 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7_140a0fa70* value14 = apArg1->m20;
                        unsigned char result5 = FUN_140a0f820(&apArg1->m20->m8);
                        value14->m0 = result5;
                        if (value14->m1 == 0)
                        {
                            value14->m1 = 1;
                        }
                        value16 = value14;
                    }
                    void* value28 = value16;
                    if (value16->m0 == 0)
                    {
                        Object8_140a0fa70* value19 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object8_140a0fa70* value17 = apArg1->m28;
                            unsigned char result6 = FUN_140a0ef90(&apArg1->m28->m8);
                            value17->m0 = result6;
                            if (value17->m1 == 0)
                            {
                                value17->m1 = 1;
                            }
                            value19 = value17;
                        }
                        void* value27 = value19;
                        if (value19->m0 == 0)
                        {
                            Object9_140a0fa70* value22 = apArg1->m30;
                            if (apArg1->m30->m1 == 0)
                            {
                                Object9_140a0fa70* value20 = apArg1->m30;
                                unsigned char result7 = FUN_140a0f3d0(&apArg1->m30->m8);
                                value20->m0 = result7;
                                if (value20->m1 == 0)
                                {
                                    value20->m1 = 1;
                                }
                                value22 = value20;
                            }
                            void* value26 = value22;
                            if (value22->m0 == 0)
                            {
                                Object10_140a0fa70* value25 = apArg1->m38;
                                if (apArg1->m38->m1 == 0)
                                {
                                    Object10_140a0fa70* value23 = apArg1->m38;
                                    unsigned char result8 = FUN_140a0f4c0(&apArg1->m38->m8);
                                    value23->m0 = result8;
                                    if (value23->m1 == 0)
                                    {
                                        value23->m1 = 1;
                                    }
                                    value25 = value23;
                                }
                                if (value25->m0 == 0)
                                {
                                    return false;
                                }
                                value26 = value25;
                            }
                            value27 = value26;
                        }
                        value28 = value27;
                    }
                    value29 = value28;
                }
                value30 = value29;
            }
            value31 = value30;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140a0fa70

// @f4 0x140a0fbf0
namespace f4m_140a0fbf0 {
// FUN_140a0fbf0: computes a cached flag once (on first use) and returns it combined with a second check.
// src: reasoned (name unknown)

struct Source_140a0fbf0
{
	uint64_t unk00;  // 00
};
struct Target_140a0fbf0;

bool FUN_140a0f930(Source_140a0fbf0* a_source);
bool FUN_140a22d70(Target_140a0fbf0* a_target);

struct CachedFlag_140a0fbf0
{
	bool     value;     // 00
	bool     computed;  // 01
	uint16_t unk02;     // 02
	uint32_t unk04;     // 04
	Source_140a0fbf0 source;  // 08
};

struct Check_140a0fbf0
{
	CachedFlag_140a0fbf0* cache;   // 00
	Target_140a0fbf0*     target;  // 08

	bool FUN_140a0fbf0();
};

bool Check_140a0fbf0::FUN_140a0fbf0()
{
	CachedFlag_140a0fbf0* c = cache;
	if (!c->computed) {
		c->value = FUN_140a0f930(&c->source);
		if (!c->computed) {
			c->computed = true;
		}
	}
	return c->value && FUN_140a22d70(target);
}
}   // namespace f4m_140a0fbf0

// @f4 0x140a0fc60
namespace f4m_140a0fc60 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0fc60(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0fc60

// @f4 0x140a0fce0
namespace f4m_140a0fce0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0fce0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0fce0

// @f4 0x140a0fd70
namespace f4m_140a0fd70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a0fd70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a0fd70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a0fd70* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a0fd70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a0fd70(void* context, Entry140a0fd70** item)
{
    EntryManager140a0fd70* manager = DAT_1438ccfd0;
    Entry140a0fd70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a0fd70

// @f4 0x140a0fdc0
namespace f4m_140a0fdc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a0fdc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a0fdc0

// @f4 0x140a0fe40
namespace f4m_140a0fe40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a0fe40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a0fe40

// @f4 0x140a0fe60
namespace f4m_140a0fe60 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a0fe60(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a0fe60
