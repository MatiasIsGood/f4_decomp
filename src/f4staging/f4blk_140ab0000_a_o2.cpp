// src/f4staging/f4blk_140ab0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140aba120
namespace f4m_140aba120 {
struct TESObjectREFR;
struct ExtraDataList;

// Extra data flag that hides the activation prompt.
enum ExtraFlag // src: PDB 1.10.155
{
    EXTRA_FLAG_BLOCK_ACTIVATE_TEXT = 8
};

// Cached value of a calculation over a reference pointer.
struct CachedRef // src: PDB 1.10.155 (NiPointer<TESObjectREFR>)
{
    TESObjectREFR *m_pObject; // 0x00
};

struct TESObjectREFR // src: CommonLibF4
{
    unsigned char m_pad000[0x100];
    ExtraDataList *spExtraList; // 0x100 (BSTSmartPointer<ExtraDataList>)
};

// Functor of the inner boolean calculation.
struct BoolFunctor // src: PDB 1.10.155
{
    void *m_pCalc;  // 0x00
    void *m_pOther; // 0x08
};

// Boolean calculation result with a lazy value.
struct BoolCalculation // src: PDB 1.10.155 (BSTCachedCalculation)
{
    bool m_bValue;    // 0x00
    bool m_bHasValue; // 0x01
    unsigned char m_pad002[6];
    BoolFunctor m_functor; // 0x08
};

// The cached-calculation functor this operator() belongs to.
struct OuterFunctor // src: PDB 1.10.155
{
    void *m_pCalc;             // 0x00
    BoolCalculation *m_pCache; // 0x08
};

extern CachedRef *FUN_140ac6420(void *calculation);
extern bool FUN_140098530(ExtraDataList *extraData, ExtraFlag flag);
extern bool FUN_140aba060(BoolFunctor *functor);

// src: PDB 1.10.155 <lambda_803b14990a23ca92a2a5bba6fa0715c5>::operator()
bool FUN_140aba120(OuterFunctor *self)
{
    ExtraDataList *extraList = FUN_140ac6420(self->m_pCalc)->m_pObject->spExtraList;
    if ( !FUN_140098530(extraList, EXTRA_FLAG_BLOCK_ACTIVATE_TEXT) )
    {
        BoolCalculation *cache = self->m_pCache;
        if ( !cache->m_bHasValue )
        {
            bool value = FUN_140aba060(&cache->m_functor);
            cache->m_bValue = value;
            if ( !cache->m_bHasValue )
                cache->m_bHasValue = true;
        }
        if ( !cache->m_bValue )
            return false;
    }
    return true;
}
}   // namespace f4m_140aba120

// @f4 0x140aba1b0
namespace f4m_140aba1b0 {
extern "C" uint8_t* FUN_140ac8f00(void* self);
extern "C" void* FUN_140ac6420(void* self);
extern "C" void* FUN_140154ea0(void* self);

struct FUN_140aba1b0_Inner {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
};

struct FUN_140aba1b0_Outer {
    void* unk00;
    FUN_140aba1b0_Inner* unk08;
};

extern "C" bool FUN_140aba1b0(FUN_140aba1b0_Outer* self)
{
    uint8_t* p = FUN_140ac8f00(self->unk00);
    if (*p != 0) {
        FUN_140aba1b0_Inner* inner = self->unk08;
        if (inner->unk08 == 0) {
            void* r = FUN_140ac6420(inner->unk10);
            void* v = FUN_140154ea0(*(void**)r);
            inner->unk00 = v;
            if (inner->unk08 == 0) {
                inner->unk08 = 1;
            }
        }
        uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner->unk00) + 0x130);
        flags &= 0x1e0000;
        if (flags == 0xe0000) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140aba1b0

// @f4 0x140aba240
namespace f4m_140aba240 {
// The object the cached value points at.  src: reasoned name
struct CachedValue
{
    char pad0[0x130];
    unsigned int m_uiField130;  // +0x130
};

// The lazy source the value is cached in.  src: reasoned name
struct CachedSource
{
    CachedValue* m_pValue;    // +0x00
    unsigned char m_bReady;   // +0x08
    char pad09[7];            // +0x09
    void* m_pOwner;           // +0x10
};

// The object the check runs on.  src: reasoned name
struct CheckOwner
{
    void* m_pField0;        // +0x00
    CachedSource* m_pSource;  // +0x08
};

void* FUN_140ac8f00(void* aSelf);
void** FUN_140ac6420(void* aOwner);
CachedValue* FUN_140154ea0(void* aItem);

// True when the owner is enabled and the cached value has the expected kind.
// src: reasoned name
bool FUN_140aba240(CheckOwner* self)
{
    if (*(unsigned char*)FUN_140ac8f00(self->m_pField0) != 0)
    {
        CachedSource* source = self->m_pSource;
        if (!source->m_bReady)
        {
            source->m_pValue = FUN_140154ea0(*FUN_140ac6420(source->m_pOwner));
            if (!source->m_bReady)
                source->m_bReady = 1;
        }
        if ((source->m_pValue->m_uiField130 & 0x1E0000) == 0x100000)
            return true;
    }
    return false;
}
}   // namespace f4m_140aba240

// @f4 0x140aba2d0
namespace f4m_140aba2d0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* test;             // 00
    HeldLazyCache* cache;   // 08
};

LazyBoolValue* FUN_140ac8f00(void* test);  // fills the lazy test on first use
CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
};

// Whether flag bit 26 is set.
inline bool HasFlag26(CachedObject* object)
{
    return (reinterpret_cast<FlagsView_2d0*>(object)->flags >> 26) & 1;
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool FUN_140aba2d0(LazyTestAndObject* functor)
{
    if (FUN_140ac8f00(functor->test)->value && HasFlag26(GetCached(functor->cache))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aba2d0

// @f4 0x140aba360
namespace f4m_140aba360 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* test;             // 00
    HeldLazyCache* cache;   // 08
};

LazyBoolValue* FUN_140ac8f00(void* test);  // fills the lazy test on first use
CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct FlagsView_43c {
    char unk[0x43c];
    uint32_t flags;  // 43c
};

// Whether flag bit 9 is set.
inline bool HasFlag9(CachedObject* object)
{
    return (reinterpret_cast<FlagsView_43c*>(object)->flags >> 9) & 1;
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool FUN_140aba360(LazyTestAndObject* functor)
{
    if (FUN_140ac8f00(functor->test)->value && HasFlag9(GetCached(functor->cache))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aba360

// @f4 0x140aba3f0
namespace f4m_140aba3f0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* test;             // 00
    HeldLazyCache* cache;   // 08
};

LazyBoolValue* FUN_140ac8f00(void* test);  // fills the lazy test on first use
CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

bool FUN_140ca55d0(CachedObject* object);  // the further test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool FUN_140aba3f0(LazyTestAndObject* functor)
{
    if (FUN_140ac8f00(functor->test)->value && FUN_140ca55d0(GetCached(functor->cache))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aba3f0

// @f4 0x140aba460
namespace f4m_140aba460 {
class TaskManager;
extern TaskManager* DAT_145aa4388;  // the object the event is sent to

void FUN_140560d00(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event
void* FUN_140ac8840(void* source);  // the subject for the source

// src: reasoned name. Holds the source.
struct SubjectSourceHolder {
    void* source;  // 00
};

// src: reasoned name. Asks for a float about the holder's subject with event 0x4a (zero when unanswered).
float FUN_140aba460(SubjectSourceHolder* holder)
{
    void* subject = FUN_140ac8840(holder->source);
    float result = 0.0f;
    FUN_140560d00(0x4a, DAT_145aa4388, subject, &result);
    return result;
}
}   // namespace f4m_140aba460

// @f4 0x140aba570
namespace f4m_140aba570 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned __int64 DAT_145aa4388;
unsigned __int64 FUN_140ac8840(unsigned __int64);
void FUN_140560d00(unsigned int, unsigned __int64, unsigned __int64, Arg1*);

Arg1* FUN_140aba570(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	unsigned __int64 r0 = FUN_140ac8840(v0);
	unsigned __int64 v1 = r0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	FUN_140560d00(0x51, DAT_145aa4388, v1, apArg1);
	return apArg1;
}
}   // namespace f4m_140aba570

// @f4 0x140aba5d0
namespace f4m_140aba5d0 {
uint64_t FUN_140ac8be0(uint64_t);

uint8_t FUN_140aba5d0(uint64_t *argument1)



{

  char *value1;

  int64_t value2;

  

  value1 = (char *)*argument1;

  if (value1[1] == '\0') {

    value1[0] = '\x01';

    value1[1] = '\x01';

  }

  if (*value1 != '\0') {

    value2 = FUN_140ac8be0((uint64_t)(argument1[1]));

    if (*(short *)(value2 + 8) != 0) {

      return static_cast<uint8_t>(1);

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace f4m_140aba5d0

// @f4 0x140aba620
namespace f4m_140aba620 {
struct Object;
struct Result0;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

Result0* FUN_140ac6420(unsigned __int64);
void FUN_14040bb30(unsigned __int64, Arg1*);

Arg1* FUN_140aba620(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = FUN_140ac6420(apThis->u0);
	unsigned __int64 v0 = r0->u0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	FUN_14040bb30(v0, apArg1);
	return apArg1;
}
}   // namespace f4m_140aba620

// @f4 0x140aba670
namespace f4m_140aba670 {
class LookupKeyA670;
// src: reasoned name. What the lookup returns; its 16-bit value at +8 is tested.
struct LookupValueA670 {
    char unk00[8];
    uint16_t value;  // 08
};

LookupValueA670* FUN_140ac7e70(LookupKeyA670* key);  // finds the value for the key

// src: reasoned name. Whether the held key's value is not zero.
bool FUN_140aba670(LookupKeyA670* const* holder)
{
    return FUN_140ac7e70(*holder)->value != 0;
}
}   // namespace f4m_140aba670

// @f4 0x140aba6b0
namespace f4m_140aba6b0 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Result1;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Type2_8
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

struct Result1
{
	unsigned __int64 u0;
};

unsigned char FUN_140ab9bb0(void*);
Result1* FUN_140ac6420(unsigned __int64);
unsigned __int64 FUN_140154ea0(unsigned __int64);
unsigned char FUN_140ca5690(unsigned __int64);

unsigned char FUN_140aba6b0(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140ab9bb0(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u8)
	{
	Result1* r1 = FUN_140ac6420(v1->u10);
	unsigned __int64 r2 = FUN_140154ea0(r1->u0);
	v1->u0 = r2;
	if (!v1->u8)
	{
	v1->u8 = 1;
	}
	}
	unsigned char r3 = FUN_140ca5690(v1->u0);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140aba6b0

// @f4 0x140aba770
namespace f4m_140aba770 {
// src: PDB 1.10.155 0x140aba770 (function name)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by
// their offset)

class Actor;
class HandleManager;

// src: PDB 1.10.155 (class, the first base)
class TESObjectREFR : public TESForm
{
};

// src: PDB 1.10.155 0x140154ea0 (GetAsActor, the shared map has no name at this address)
Actor* FUN_140154ea0(TESForm* apForm);

namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca55d0
    bool PlayerCanCommandHealTarget(const Actor& arActor);
}

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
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

    std::_Align_type<T, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class T, class TManager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the dereference and the conversion)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    operator TESObjectREFR*() const { return pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_074410dcc3ce31d6802da231c5da58b1;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_f1836b7b055ebbb1e533311ab360df81;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_074410dcc3ce31d6802da231c5da58b1
{
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;

    BSTCachedCalculation<class lambda_d0d58322d3b4799b11583f63f6222ee9>& activatePickRefHandle; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& FUN_140ac6420();

    lambda_074410dcc3ce31d6802da231c5da58b1 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_1ee2024255ac0b03dad68359438f6a67
{
public:
    Actor* operator()() const { return FUN_140154ea0(spPickRef.FUN_140ac6420()); }

    BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>& spPickRef; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67> : protected BSTOptional<Actor*>
{
public:
    Actor*& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_1ee2024255ac0b03dad68359438f6a67 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_f1836b7b055ebbb1e533311ab360df81
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81> : protected BSTOptional<bool>
{
public:
    // BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    bool& FUN_140ac8f00();

    lambda_f1836b7b055ebbb1e533311ab360df81 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_de2e78296680cee40c0ba07f7abfa906
{
public:
    bool operator()() const
    {
        return pickRefIsActor.FUN_140ac8f00() && ActorUtils::PlayerCanCommandHealTarget(*pickRefActor());
    }

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_de2e78296680cee40c0ba07f7abfa906 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9c60 (the shared map has no name at this address)
bool FUN_140ab9c60(const class lambda_6a9bf61a07403d15e32d451c0a13a74c* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_6a9bf61a07403d15e32d451c0a13a74c
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140ab9c60(&Functor));
        return this->QValue();
    }

    lambda_6a9bf61a07403d15e32d451c0a13a74c Functor; // 08
};

// src: PDB 1.10.155 0x140ab9f30 (the shared map has no name at this address)
bool FUN_140ab9f30(const class lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140ab9f30(&Functor));
        return this->QValue();
    }

    lambda_46d9b811a0317e3fbecbfe2986656634 Functor; // 08
};

// src: PDB 1.10.155 0x140aba6b0 (the shared map has no name at this address)
bool FUN_140aba6b0(const class lambda_b9f595b149132af044412d54a73e03d1* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;                     // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140aba6b0(&Functor));
        return this->QValue();
    }

    lambda_b9f595b149132af044412d54a73e03d1 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9db0 (the shared map has no name at this address)
bool FUN_140ab9db0(const class lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;              // 00
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;         // 08
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak; // 10
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140ab9db0(&Functor));
        return this->QValue();
    }

    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;             // 00
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;              // 08
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;           // 10
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;       // 18
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;       // 20
};

// src: PDB 1.10.155 0x140aba770 (the lambda's call operator)
bool lambda_ffd5fc989af2362490fe5078ce0c7b78::operator()() const
{
    return targetActorCanDoFavor() || (playerShouldActivate() ? (targetActorNeedsStimpak() || inRoboticsExpertCommandMode()) : hasActorDoingPlayerCommand());
}
}   // namespace f4m_140aba770

// @f4 0x140aba8c0
namespace f4m_140aba8c0 {
// addr: 0x140aba8c0
// src: public symbols, PC_PDB_2019 0x140aba8c0
// HUDRolloverModel.cpp lambda: reads the cached value under the model's lock.

struct HUDRolloverModel_140aba8c0
{
    uint8_t pad000[0x440];
    uint32_t value;
    bool hasValue;
    uint8_t pad445[7];
    BSSpinLock lock;
};

struct Lambda_140aba8c0
{
    uint32_t FUN_140aba8c0();

    HUDRolloverModel_140aba8c0* self;
};

uint32_t Lambda_140aba8c0::FUN_140aba8c0()
{
    HUDRolloverModel_140aba8c0* model = self;
    uint32_t result[3];
    BSAutoLock<BSSpinLock> guard(model->lock);
    if (model->hasValue)
    {
        result[0] = model->value;
    }
    return result[0];
}
}   // namespace f4m_140aba8c0

// @f4 0x140aba960
namespace f4m_140aba960 {
int FUN_140aba8c0(void* src);
void** FUN_140ac6420(void* p);
void FUN_1412be630(int a, void* b);

struct LazyInt_140aba960 {
    int value;
    bool valid;
    char pad[3];
    char src[8];

    int Get()
    {
        if (!valid) {
            int v = FUN_140aba8c0(src);
            value = v;
            if (!valid)
                valid = true;
        }
        return value;
    }
};

struct Holder_140aba960 {
    LazyInt_140aba960* lazy;
    void* other;
};

void FUN_140aba960(Holder_140aba960* self)
{
    void* b = *FUN_140ac6420(self->other);
    FUN_1412be630(self->lazy->Get(), b);
}
}   // namespace f4m_140aba960

// @f4 0x140aba9d0
namespace f4m_140aba9d0 {
// A lazily filled character cached in a stream reader.  src: layout from the
// read pattern (value at +0, ready flag at +4, source pointer at +8).
struct CachedCharReader {
    int32_t value;
    bool ready;
    void* source;
};

struct CharReaderHolder {
    CachedCharReader* reader;
};

int FUN_140aba8c0(void** source);

bool FUN_140aba9d0(CharReaderHolder* holder)
{
    CachedCharReader* reader = holder->reader;
    if (!reader->ready)
    {
        reader->value = FUN_140aba8c0(&reader->source);
        if (!reader->ready)
            reader->ready = true;
    }
    if (reader->value == 0)
        goto fail;

    reader = holder->reader;
    if (!reader->ready)
    {
        reader->value = FUN_140aba8c0(&reader->source);
        if (!reader->ready)
            reader->ready = true;
    }
    if (reader->value == 13)
        goto fail;
    return true;

fail:
    return false;
}
}   // namespace f4m_140aba9d0

// @f4 0x140abaa70
namespace f4m_140abaa70 {
// addr: 0x140abaa70
// src: reasoned name, PC_PDB_2019 0x140abaa70 lambda in HUDRolloverModel

struct Process_140abaa70;

struct Form_140abaa70
{
    char pad00[0x32];
    unsigned short formType;  // 0x32
};

struct Topic_140abaa70
{
    char pad00[0x20];
    Form_140abaa70* owner;  // 0x20
    char pad28[0x1c];
    unsigned char flags;  // 0x44
};

struct Greeting_140abaa70
{
    char pad00[0x18];
    Topic_140abaa70* topic;  // 0x18
};

struct Actor_140abaa70
{
    char pad000[0x300];
    Process_140abaa70* currentProcess;  // 0x300
};

struct Lazy_140abaa70
{
    Actor_140abaa70* value;
    bool init;
    void* src;
};

struct Lambda_140abaa70
{
    void* first;
    Lazy_140abaa70* lazy;
};

extern bool* FUN_140ac8f00(void* p);
extern void** FUN_140ac6420(void* p);
extern Actor_140abaa70* FUN_140154ea0(void* p);
extern void* FUN_140e3ab30(Process_140abaa70* p);  // AIProcess::GetGreetingInfo

bool FUN_140abaa70(Lambda_140abaa70* self)
{
    if (*FUN_140ac8f00(self->first))
    {
    Lazy_140abaa70* lazy = self->lazy;
    if (!lazy->init)
    {
        Actor_140abaa70* v = FUN_140154ea0(*FUN_140ac6420(lazy->src));
        if (lazy->init)
        {
            lazy->value = v;
        }
        else
        {
            lazy->value = v;
            lazy->init = true;
        }
    }
        Process_140abaa70* proc = lazy->value->currentProcess;
        if (proc)
        {
            Greeting_140abaa70* g = (Greeting_140abaa70*)FUN_140e3ab30(proc);
            if (g && g->topic)
            {
                Topic_140abaa70* t = g->topic;
                if ((t->flags & 1) || (t->owner && t->owner->formType == 0x17))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140abaa70

// @f4 0x140abab90
namespace f4m_140abab90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object4* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object5
{
    uint8_t pad0[0x4c];
    unsigned char m4c; // +0x4c
};

extern Object5* DAT_1458ceb30;
unsigned char FUN_140aba9d0(void*);
unsigned char FUN_140abaa70(void*);

bool FUN_140abab90(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = FUN_140aba9d0(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    void* value8 = value2;
    if (value2->m0 != 0)
    {
        Object3* value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value3 = apArg1->m8;
            value3->m0 = FUN_140abaa70(apArg1->m8->m8);
            if (value3->m1 == 0)
            {
                value3->m1 = 1;
            }
            value4 = value3;
        }
        if (value4->m0 == 0)
        {
            Object4* value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object4* value5 = apArg1->m10;
                apArg1->m10->m0 = DAT_1458ceb30->m4c;
                value5->m1 = 1;
                value7 = value5;
            }
            if (value7->m0 == 0)
            {
                return false;
            }
        }
        value8 = value4;
    }
    return true;
}
}   // namespace f4m_140abab90

// @f4 0x140abac40
namespace f4m_140abac40 {
class TaskLookupKey;
class TaskLookupValue;
class TaskManager;

extern TaskManager* DAT_145aa4388;  // the manager the call goes to

TaskLookupValue** FUN_140ac6420(TaskLookupKey* key);  // the slot for the key
void FUN_140eb71f0(TaskManager* manager, TaskLookupValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Looks the held key up and passes what its slot
// holds to 0x140eb71f0 on the manager.
void FUN_140abac40(TaskLookupKey** holder)
{
    FUN_140eb71f0(DAT_145aa4388, *FUN_140ac6420(*holder));
}
}   // namespace f4m_140abac40

// @f4 0x140abac90
namespace f4m_140abac90 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Result2;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	unsigned __int64 u8;
};

struct Result2
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_140ab9db0(void*);
unsigned char FUN_140ab9bb0(void*);
Result2* FUN_140ac6420(unsigned __int64);
unsigned char FUN_140eb71f0(unsigned __int64, unsigned __int64);

unsigned char FUN_140abac90(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140ab9db0(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = FUN_140ab9bb0(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (v1->u0)
	{
	Type3_10* v2 = apThis->p10;
	if (!v2->u1)
	{
	Result2* r2 = FUN_140ac6420(apThis->p10->u8);
	unsigned char r3 = FUN_140eb71f0(DAT_145aa4388, r2->u0);
	v2->u0 = (unsigned char)r3;
	if (!v2->u1)
	{
	v2->u1 = 1;
	}
	}
	if (v2->u0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140abac90

// @f4 0x140abad50
namespace f4m_140abad50 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x458.
struct ValueSource458 {
    char unk00[0x458];
    char value[1];  // 458
};

void FUN_140acbb20(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder458 {
    ValueSource458* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* FUN_140abad50(const ValueSourceHolder458* holder, CopiedValue* out)
{
    FUN_140acbb20(holder->source->value, out);
    return out;
}
}   // namespace f4m_140abad50

// @f4 0x140abada0
namespace f4m_140abada0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object3
{
    uint8_t pad0[0xce8];
    int mce8; // +0xce8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

extern Object3* DAT_145aa4388;
unsigned char FUN_140abac90(void*, void*);
Object5* FUN_140ac6640(void*);

bool FUN_140abada0(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0->m0 = (DAT_145aa4388->mce8 == 1);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object4* value5 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value4 = apArg1->m8;
            value4->m0 = FUN_140abac90(&apArg1->m8->m8, value3);
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value5 = value4;
        }
        if (value5->m0 == 0 && FUN_140ac6640(apArg1->m10)->m4 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140abada0

// @f4 0x140abae40
namespace f4m_140abae40 {
extern const char DAT_142c4bb83[];

extern "C" bool FUN_140044040(void* str, const char* text, size_t length) throw();

struct HUDRolloverNameEntry
{
    char* text;
    uint16_t length;
    uint16_t capacity;
    void* refCounted;
    uint32_t value18;
    uint8_t flag1c;

    HUDRolloverNameEntry(const HUDRolloverNameEntry& other) throw()
    {
        text = 0;
        length = 0;
        capacity = 0;
        const char* src = DAT_142c4bb83;
        if (other.text)
            src = other.text;
        FUN_140044040(this, src, 0);
        refCounted = other.refCounted;
        if (other.refCounted)
            _InterlockedIncrement((long*)((uint8_t*)other.refCounted + 8));
        value18 = other.value18;
        flag1c = other.flag1c;
    }
};

struct HUDRolloverSource
{
    uint32_t flags;
    uint32_t unk04;
    HUDRolloverNameEntry inlineEntry;
};

struct HUDRolloverHolder
{
    HUDRolloverSource* source;
};

struct lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b
{
    HUDRolloverNameEntry operator()() const;
};

// src: PC_PDB_2019 0x140abae40
// src: PC_PDB_2019 0x140abae40
HUDRolloverNameEntry lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b::operator()() const
{
    HUDRolloverSource* source = ((HUDRolloverHolder*)this)->source;
    const HUDRolloverNameEntry* entry;
    if ((source->flags & 0x80000000u) != 0)
        entry = &source->inlineEntry;
    else
        entry = *(HUDRolloverNameEntry**)((uint8_t*)source + 8);
    return *entry;
}
}   // namespace f4m_140abae40

// @f4 0x140abaed0
namespace f4m_140abaed0 {
// Returns a copy of the info block (+0x20) of the first entry in the referenced small array (BSTSmallArray layout:
// top bit of the capacity word marks the inline buffer): its BSString text (set via FUN_140044040, "" when empty),
// counted object, value and flag. Real names unknown.

extern const char DAT_142c4bb83[];   // ""

// src: modding community (BSStringT<char>)
struct BSString140abaed0
{
    BSString140abaed0(const BSString140abaed0& other) : data(0), length(0), capacity(0)
    {
        FUN_140044040(other.data ? other.data : DAT_142c4bb83, 0);
    }
    void FUN_140044040(const char* text, uint32_t length) throw();

    char* data;         // 00
    uint16_t length;    // 08
    uint16_t capacity;  // 0a
};

// src: Gamebryo (NiRefObject)
struct NiRefObject140abaed0
{
    void* vtable;                 // 00
    volatile long m_uiRefCount;   // 08
};

// src: Gamebryo (NiPointer<T> copy)
struct NiPointer140abaed0
{
    NiPointer140abaed0(const NiPointer140abaed0& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uiRefCount);
    }

    NiRefObject140abaed0* m_pObject;
};

struct Info140abaed0
{
    BSString140abaed0 text;          // 00
    NiPointer140abaed0 object;       // 10
    uint32_t value;                  // 18
    bool flag;                       // 1c
};

struct Entry140abaed0
{
    char unk00[0x20];
    Info140abaed0 info;              // 20
};

struct EntrySmallArray140abaed0
{
    const Entry140abaed0& front() const
    {
        const Entry140abaed0* items = (capacity & 0x80000000) ? (const Entry140abaed0*)local : (const Entry140abaed0*)heap;
        return items[0];
    }

    uint32_t capacity;   // 00
    union
    {
        void* heap;      // 08
        char local[8];
    };
};

struct Owner140abaed0
{
    Info140abaed0 GetFirstInfo() const;

    EntrySmallArray140abaed0* entries;   // 00
};

Info140abaed0 Owner140abaed0::GetFirstInfo() const
{
    return entries->front().info;
}
}   // namespace f4m_140abaed0

// @f4 0x140abaf60
namespace f4m_140abaf60 {
class LookupKeyAF60;
uint32_t* FUN_140ac6640(LookupKeyAF60* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t FUN_140abaf60(LookupKeyAF60* const* holder)
{
    return *FUN_140ac6640(*holder);
}
}   // namespace f4m_140abaf60

// @f4 0x140abafe0
namespace f4m_140abafe0 {
extern "C" uint8_t FUN_141b20ce0(void* self, uint32_t value);
extern "C" void* DAT_1458d0780;

struct FUN_140abafe0_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" uint8_t FUN_140abafe0(FUN_140abafe0_Struct** self)
{
    FUN_140abafe0_Struct* obj = *self;
    if (obj->unk01 == 0) {
        uint8_t result = FUN_141b20ce0(DAT_1458d0780, 0xC);
        obj->unk00 = result;
        if (obj->unk01 == 0) {
            obj->unk01 = 1;
            return result;
        }
    }
    return obj->unk00;
}
}   // namespace f4m_140abafe0
