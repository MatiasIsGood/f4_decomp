// src/f4staging/f4blk_140ad0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <new>

// @f4 0x140adc040
namespace f4m_140adc040 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;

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
	char pad00[0xc0];
	unsigned char uc0;
};

unsigned char FUN_140adbdd0(void*);
unsigned char FUN_140adbf30(void*);

unsigned int FUN_140adc040(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140adbdd0(&v0->k8);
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
	unsigned char r1 = FUN_140adbf30(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	return v1->u0;
	}
	return apThis->p10->uc0;
}
}   // namespace f4m_140adc040

// @f4 0x140adc0e0
namespace f4m_140adc0e0 {
// Closure: 0 when the cached condition holds (FUN_140ade070); otherwise the value FUN_140d7a100 computes for the
// lazily cached object (looked up once via FUN_140adec60 and FUN_140154ea0) and the singleton's (FUN_14006b1f0)
// object at +0xd8. Real names unknown.

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return storedValue; }

    BSTOptional& operator=(const T& newValue)
    {
        storedValue = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T storedValue;
    bool hasValue;
};

struct Singleton140adc0e0
{
    char unk00[0xd8];
    void* object;   // d8
};

Singleton140adc0e0* FUN_14006b1f0();

struct Target140adc0e0;
float FUN_140d7a100(Target140adc0e0* target, void* object);
Target140adc0e0* FUN_140154ea0(void* handle);

struct Source140adc0e0;
void** FUN_140adec60(Source140adc0e0* source);

struct LazyCondition140adc0e0
{
    const bool& FUN_140ade070();
};

struct LazyTarget140adc0e0
{
    Target140adc0e0*& Get()
    {
        if (!cached.has_value())
            cached = FUN_140154ea0(*FUN_140adec60(source));
        return cached.value();
    }

    BSTOptional<Target140adc0e0*> cached;   // 00
    Source140adc0e0* source;                // 10
};

struct Closure140adc0e0
{
    float operator()() const;

    LazyCondition140adc0e0* condition;   // 00
    LazyTarget140adc0e0* target;         // 08
};

float Closure140adc0e0::operator()() const
{
    if (condition->FUN_140ade070())
        return 0.0f;
    void* object = FUN_14006b1f0()->object;
    return FUN_140d7a100(target->Get(), object);
}
}   // namespace f4m_140adc0e0

// @f4 0x140adc210
namespace f4m_140adc210 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x60.
struct ValueSource60 {
    char unk00[0x60];
    char value[1];  // 60
};

void FUN_140adf7b0(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder60 {
    ValueSource60* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* FUN_140adc210(const ValueSourceHolder60* holder, CopiedValue* out)
{
    FUN_140adf7b0(holder->source->value, out);
    return out;
}
}   // namespace f4m_140adc210

// @f4 0x140adc250
namespace f4m_140adc250 {
class LookupKeyC250;
float* FUN_140adeec0(LookupKeyC250* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the float found.
float FUN_140adc250(LookupKeyC250* const* holder)
{
    return *FUN_140adeec0(*holder);
}
}   // namespace f4m_140adc250

// @f4 0x140adc280
namespace f4m_140adc280 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* FUN_140adeec0(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t FUN_140adc280(const LookupHolder* holder)
{
    return FUN_140adeec0(holder->key)->value;
}
}   // namespace f4m_140adc280

// @f4 0x140adc2c0
namespace f4m_140adc2c0 {
struct Object_140adc2c0;
struct Object2_140adc2c0;
struct Object3_140adc2c0;
struct Object4_140adc2c0;
struct Object5_140adc2c0;

struct Object_140adc2c0
{
    Object2_140adc2c0* m0; // +0x0
    Object4_140adc2c0* m8; // +0x8
};

struct Object2_140adc2c0
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3_140adc2c0* m8; // +0x8
};

struct Object3_140adc2c0
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object4_140adc2c0
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object5_140adc2c0
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

Object5_140adc2c0* FUN_140adeec0(void*, void*);

bool FUN_140adc2c0(Object_140adc2c0* apArg1)
{
    Object2_140adc2c0* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140adc2c0* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->ma0 == 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 != 0)
    {
        Object4_140adc2c0* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4_140adc2c0* value4 = apArg1->m8;
            Object5_140adc2c0* result = (Object5_140adc2c0*)(FUN_140adeec0(apArg1->m8->m8, value3));
            value4->m0 = result->m4;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        if (value7->m0 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140adc2c0

// @f4 0x140adc350
namespace f4m_140adc350 {
struct Value
{
    volatile float m0; // +0x0
    volatile unsigned char m4; // +0x4
};

struct Flags
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

float FUN_140adc170(uint64_t *a1);
uint64_t FUN_140adc2c0(uint64_t *a1);
uint32_t * FUN_140adeec0(uint32_t *a1);

float FUN_140adc350(uint64_t *a1)
{
  char *pc1;
  Value *pf2;
  char c3;
  Value *pf4;
  float f5;

  pc1 = (char *)*a1;
  if (pc1[1] == '\0') {
    c3 = (char)(FUN_140adc2c0((uint64_t *)(pc1 + 8)));
    *pc1 = c3;
    if (pc1[1] == '\0') {
      pc1[1] = '\x01';
    }
  }
  if (!(*pc1 == '\0')) {
    pf4 = (Value *)a1[1];
    if (((Flags *)pf4)->m4 != '\0') goto LAB_140adc3ba;
    pf2 = (Value *)FUN_140adeec0((uint32_t *)(*(uint64_t *)((char *)pf4 + 8)));
    f5 = pf2->m0;
  } else {
    pf4 = (Value *)a1[2];
    if (((Flags *)pf4)->m4 != '\0') goto LAB_140adc3ba;
    f5 = FUN_140adc170((uint64_t *)((char *)pf4 + 8));
  }
  (&pf4->m0)[0] = f5;
  std::atomic_signal_fence(std::memory_order_seq_cst);
  if (((Flags *)pf4)->m4 == '\0') {
    pf4->m4 = 1;
  }
LAB_140adc3ba:
  return pf4->m0;
}
}   // namespace f4m_140adc350

// @f4 0x140adc3f0
namespace f4m_140adc3f0 {
struct Object;
struct Type1_0;
struct Type2_8;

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

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	float f0;
	unsigned char u4;
	char pad05[0x3];
	Member8_Type2_8 k8;
};

unsigned char FUN_140adc2c0(void*);
float FUN_140adc170(void*);

float FUN_140adc3f0(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140adc2c0(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u4)
	{
	float r1 = FUN_140adc170(&v1->k8);
	v1->f0 = r1;
	if (!v1->u4)
	{
	v1->u4 = 1;
	}
	}
	return v1->f0;
	}
	return 0.0f;
}
}   // namespace f4m_140adc3f0

// @f4 0x140adc4a0
namespace f4m_140adc4a0 {
// addr: 0x140adc4a0
// src: public symbol PC_PDB_2019 0x140adc4a0
// <lambda_ede42fd1b33188d4439000a6405fdf7e>::operator()
// HUDTargetHealthModel: combines four lazily evaluated, cached conditions.

struct HUDTargetHealthSource_140adc4a0
{
    uint8_t pad0[0xa0];
    int m_a0;
};

struct HUDTargetHealthValue_140adc4a0
{
    bool m0;
    uint8_t pad1[0x3];
    bool m4;
    uint8_t pad5[0x3];
    bool m8;
};

extern "C" bool FUN_140adbc20(void*);
extern "C" HUDTargetHealthValue_140adc4a0* FUN_140ade860(void*);
extern "C" void** FUN_140ade540(void*);

// Optional-style cache: the value is constructed on first assignment.
struct CachedBool_140adc4a0
{
    bool value;
    bool hasValue;

    void Assign(bool v) {
        if (hasValue) {
            value = v;
        } else {
            new (&value) bool(v);
            hasValue = true;
        }
    }
};

struct LazyBoolA_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    uint8_t capture[1];

    bool Compute() { return FUN_140adbc20(capture); }
};

struct LazyBoolB_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    HUDTargetHealthSource_140adc4a0* source;

    bool Compute() { return source->m_a0 == 0; }
};

struct LazyBoolC_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    void* m8;
    void* m10;
};

struct LazyBoolD_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    void* m8;

    bool Compute() { return FUN_140ade860(m8)->m8; }
};

struct HUDTargetHealthLambda_140adc4a0
{
    LazyBoolA_140adc4a0* m0;
    LazyBoolB_140adc4a0* m8;
    HUDTargetHealthSource_140adc4a0* m10;
    LazyBoolC_140adc4a0* m18;
    LazyBoolD_140adc4a0* m20;

    bool FUN_140adc4a0();
};

bool HUDTargetHealthLambda_140adc4a0::FUN_140adc4a0()
{
    LazyBoolA_140adc4a0* a = m0;
    if (!a->cache.hasValue)
        a->cache.Assign(a->Compute());
    if (a->cache.value)
    {
        LazyBoolB_140adc4a0* b = m8;
        if (!b->cache.hasValue)
            b->cache.Assign(b->Compute());
        if (!b->cache.value)
        {
            if (m10->m_a0 == 1)
            {
                LazyBoolC_140adc4a0* c = m18;
                if (!c->cache.hasValue)
                {
                    bool r;
                    if (FUN_140ade860(c->m8)->m4 && *FUN_140ade540(c->m10) != 0)
                        r = true;
                    else
                        r = false;
                    c->cache.Assign(r);
                }
                if (c->cache.value)
                {
                    LazyBoolD_140adc4a0* d = m20;
                    if (!d->cache.hasValue)
                        d->cache.Assign(d->Compute());
                    if (d->cache.value)
                        return true;
                }
            }
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140adc4a0

// @f4 0x140adc5b0
namespace f4m_140adc5b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object6* m10; // +0x10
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
    Object4* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object6
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char FUN_140ada870(void*);
int FUN_140adb300(void*);
unsigned char FUN_140adc4a0(void*);

bool FUN_140adc5b0(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = FUN_140adc4a0(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    if (value2->m0 == 0)
    {
        Object3* value9 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value5 = apArg1->m8;
            Object4* value6 = apArg1->m8->m8;
            if (apArg1->m8->m8->m4 == 0)
            {
                void* value3 = apArg1->m8;
                Object4* value4 = apArg1->m8->m8;
                value4->m0 = FUN_140adb300(apArg1->m8->m8->m8);
                if (value4->m4 == 0)
                {
                    value4->m4 = 1;
                }
                value5 = (Object3*)value3;
                value6 = value4;
            }
            value5->m0 = (value6->m0 <= value5->m10->ma0);
            if (value5->m1 == 0)
            {
                value5->m1 = 1;
            }
            value9 = value5;
        }
        void* value12 = value9;
        if (value9->m0 == 0)
        {
            Object6* value11 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object6* value10 = apArg1->m10;
                value10->m0 = FUN_140ada870(&apArg1->m10->m8);
                if (value10->m1 == 0)
                {
                    value10->m1 = 1;
                }
                value11 = value10;
            }
            if (value11->m0 == 0)
            {
                return false;
            }
            value12 = value11;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140adc5b0

// @f4 0x140adc690
namespace f4m_140adc690 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds
bool FUN_140ca5380(CachedObject* object);  // the call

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
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140adc690(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return FUN_140ca5380(GetCached(cache));
}
}   // namespace f4m_140adc690

// @f4 0x140adc6e0
namespace f4m_140adc6e0 {
class StampSource;
class StampKey;

StampKey** FUN_140adec60(void* owner);       // the key slot of the owner
StampSource* FUN_140154ea0(StampKey* key);   // the source for the key
uint16_t FUN_140d79e90(StampSource* source);  // the source's 16-bit stamp

extern StampSource* DAT_145aa4388;  // the reference source the stamps are measured against
extern int32_t DAT_143730040;       // how far ahead a stamp must be

// src: reasoned name. A source looked up on first use from the owner at +0x10.
struct CachedStampSource {
    StampSource* value;  // 00
    bool present;        // 08
    char unk09[7];       // 09
    void* owner;         // 10
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCachedSource(CachedStampSource* cache, StampSource* value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name. Holds the cached source.
struct StampSourceHolder {
    CachedStampSource* cache;  // 00
};

// src: reasoned name. Looks up the cached source on first use, then whether its stamp is at least the
// threshold ahead of the reference source's stamp.
bool FUN_140adc6e0(StampSourceHolder* holder)
{
    CachedStampSource* cache = holder->cache;
    if (!cache->present) {
        AssignCachedSource(cache, FUN_140154ea0(*FUN_140adec60(cache->owner)));
    }
    StampSource* reference = DAT_145aa4388;
    int32_t threshold = DAT_143730040;
    int32_t ahead = FUN_140d79e90(cache->value);
    return ahead - FUN_140d79e90(reference) >= threshold;
}
}   // namespace f4m_140adc6e0

// @f4 0x140adc770
namespace f4m_140adc770 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140adc770(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140adc770

// @f4 0x140adc7f0
namespace f4m_140adc7f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140adc7f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140adc7f0

// @f4 0x140adc880
namespace f4m_140adc880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140adc880(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140adc880

// @f4 0x140adc8d0
namespace f4m_140adc8d0 {
struct QueuedForm140adc8d0 {
    char pad00[0xC];
    volatile uint32_t flags;
};

struct FormQueue140adc8d0 {
    void FUN_1400041b0(QueuedForm140adc8d0* form);
};

struct FormQueueOwner140adc8d0 {
    char pad000[0x100];
    FormQueue140adc8d0 queue;
};

extern FormQueueOwner140adc8d0* DAT_1438ccfd0;

// src: reasoned name (queues the form when its state bits are 1 or 2)
bool FUN_140adc8d0(QueuedForm140adc8d0** formRef)
{
    FormQueueOwner140adc8d0* owner = DAT_1438ccfd0;
    QueuedForm140adc8d0* form = *formRef;
    uint32_t state = form->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        owner->queue.FUN_1400041b0(form);
        form->flags;
    }
    return true;
}
}   // namespace f4m_140adc8d0

// @f4 0x140adc950
namespace f4m_140adc950 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140adc950(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140adc950

// @f4 0x140adc970
namespace f4m_140adc970 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140adc970(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140adc970
