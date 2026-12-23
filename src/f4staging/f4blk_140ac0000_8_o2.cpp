// src/f4staging/f4blk_140ac0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <utility>

// @f4 0x140ac8030
namespace f4m_140ac8030 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8030();
};

uint8_t FUN_140ab8d10(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8030()
{
    if (!ready) {
        value = FUN_140ab8d10(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8030

// @f4 0x140ac8070
namespace f4m_140ac8070 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8070();
};

uint8_t FUN_140ab9a10(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8070()
{
    if (!ready) {
        value = FUN_140ab9a10(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8070

// @f4 0x140ac80b0
namespace f4m_140ac80b0 {
extern "C" void* FUN_140ac6420(void* self);
extern "C" bool FUN_140eba720(void* self, void* key);
extern "C" void* DAT_145aa4388;

struct FUN_140ac7500_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac7500_Struct* FUN_140ac80b0(FUN_140ac7500_Struct* self)
{
    if (self->unk01 == 0) {
        void* obj = FUN_140ac6420(self->unk08);
        bool result = FUN_140eba720(DAT_145aa4388, *reinterpret_cast<void**>(obj));
        self->unk00 = static_cast<uint8_t>(result);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac80b0

// @f4 0x140ac8130
namespace f4m_140ac8130 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8130();
};

uint8_t FUN_140ab91c0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8130()
{
    if (!ready) {
        value = FUN_140ab91c0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8130

// @f4 0x140ac8170
namespace f4m_140ac8170 {
// _lambda_b74c8fcc508ca4ea192195472335efb7_: computes the value (its type has no name in C++).
struct Calculationb74c8fcc508ca4ea192195472335efb7 {
    void* owner;  // the captured object

    // _lambda_b74c8fcc508ca4ea192195472335efb7_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140ab9ea0();
};

// BSTCachedCalculation<_lambda_b74c8fcc508ca4ea192195472335efb7_>: a value computed on first use.
struct CachedCalculationb74c8fcc508ca4ea192195472335efb7 {
    bool value;
    bool cached;
    Calculationb74c8fcc508ca4ea192195472335efb7 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140ac8170();
};

// Computes the value the first time and returns it.
bool& CachedCalculationb74c8fcc508ca4ea192195472335efb7::FUN_140ac8170()
{
    if (!cached) {
        value = calculation.FUN_140ab9ea0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140ac8170

// @f4 0x140ac81b0
namespace f4m_140ac81b0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac81b0();
};

uint8_t FUN_140aba6b0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac81b0()
{
    if (!ready) {
        value = FUN_140aba6b0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac81b0

// @f4 0x140ac81f0
namespace f4m_140ac81f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac81f0();
};

uint8_t FUN_140abce20(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac81f0()
{
    if (!ready) {
        value = FUN_140abce20(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac81f0

// @f4 0x140ac8230
namespace f4m_140ac8230 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8230();
};

uint8_t FUN_140aba360(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8230()
{
    if (!ready) {
        value = FUN_140aba360(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8230

// @f4 0x140ac8270
namespace f4m_140ac8270 {
struct Object;
struct Local8;

struct Object
{
	float f0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Local8
{
	float f0;
	char pad04[0x4];
};

extern unsigned __int64 DAT_145aa4388;
unsigned __int64 FUN_140ac8840(unsigned __int64);
void FUN_140560d00(unsigned int, unsigned __int64, unsigned __int64, void*);

Object* FUN_140ac8270(Object* apThis)
{
	Local8 kLocal8;
	if (!apThis->u4)
	{
	unsigned __int64 r0 = FUN_140ac8840(apThis->u8);
	unsigned __int64 v0 = DAT_145aa4388;
	kLocal8.f0 = 0.0f;
	FUN_140560d00(0x4a, v0, r0, &kLocal8);
	float v1 = kLocal8.f0;
	apThis->f0 = v1;
	if (apThis->u4)
	{
	return apThis;
	}
	apThis->u4 = 1;
	return apThis;
	}
	return apThis;
}
}   // namespace f4m_140ac8270

// @f4 0x140ac82d0
namespace f4m_140ac82d0 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0xc.
struct CacheRecord_c {
    char unk00[0xc];
    uint32_t field;  // c
};

CacheRecord_c* FUN_140ac8a30(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_c {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_c* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_c* FUN_140ac82d0(CachedFieldU32_c* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140ac8a30(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ac82d0

// @f4 0x140ac8310
namespace f4m_140ac8310 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8310();
};

uint8_t FUN_140abc690(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8310()
{
    if (!ready) {
        value = FUN_140abc690(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8310

// @f4 0x140ac8350
namespace f4m_140ac8350 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TextValue_140ac8350 {
    char* text;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0a

    TextValue_140ac8350() {}
    TextValue_140ac8350(const TextValue_140ac8350& other)
    {
        length = other.length;
        capacity = other.capacity;
        text = other.text;
    }
};

struct TextSource_140ac8350;

struct CachedText_140ac8350 {
    TextValue_140ac8350 value;      // 00
    uint8_t hasValue;               // 10
    uint8_t unk11[7];
    TextSource_140ac8350* source;   // 18
};

void FUN_140abc080(TextSource_140ac8350* source, TextValue_140ac8350* out);

CachedText_140ac8350* FUN_140ac8350(CachedText_140ac8350* cache)
{
    if (!cache->hasValue) {
        TextValue_140ac8350 fresh;
        FUN_140abc080(cache->source, &fresh);
        if (cache->hasValue) {
            char* old = cache->value.text;
            cache->value.text = fresh.text;
            cache->value.length = fresh.length;
            cache->value.capacity = fresh.capacity;
            if (old) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        } else {
            new (&cache->value) TextValue_140ac8350(fresh);
            cache->hasValue = 1;
        }
    }
    return cache;
}
}   // namespace f4m_140ac8350

// @f4 0x140ac8410
namespace f4m_140ac8410 {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* DAT_1458d0780;  // the object asked

bool FUN_141b20ce0(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* FUN_140ac8410(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_141b20ce0(DAT_1458d0780, 12));
    }
    return cache;
}
}   // namespace f4m_140ac8410

// @f4 0x140ac8470
namespace f4m_140ac8470 {
class LazySource;
// src: reasoned name. What the lookup returns; its 16-bit count at +8 is tested.
struct LazyCounted {
    char unk00[8];
    uint16_t count;  // 08
};

LazyCounted* FUN_140ac7e70(LazySource* source);  // the record for the source

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b_src {
    bool value;  // 00
    bool present;  // 1
    char unk2[0x6];
    LazySource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b_src* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b_src* FUN_140ac8470(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140ac7e70(cache->source)->count != 0);
    }
    return cache;
}
}   // namespace f4m_140ac8470

// @f4 0x140ac84b0
namespace f4m_140ac84b0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac84b0();
};

uint8_t FUN_140ab9db0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac84b0()
{
    if (!ready) {
        value = FUN_140ab9db0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac84b0

// @f4 0x140ac84f0
namespace f4m_140ac84f0 {
class LazyGlobalSource;
extern LazyGlobalSource* DAT_145aa4388;  // the object the value comes from

void* FUN_140eb5ce0(LazyGlobalSource* owner);  // computes the value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140eb5ce0(DAT_145aa4388));
    }
    return cache->value;
}

// src: reasoned name. The flags word the test reads.
struct FlagsView_43c {
    char unk[0x43c];
    uint32_t flags;  // 43c
};

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_G {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    GlobalLazyCache* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_G* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Tests flag bit 9 of the global-sourced object the
// first time and returns the cache.
LazyTestOver_G* FUN_140ac84f0(LazyTestOver_G* test)
{
    if (!test->present) {
        GlobalLazyCache* cache = test->inner;
        AssignCached(test, ((reinterpret_cast<FlagsView_43c*>(GetCached(cache))->flags >> 9) & 1) != 0);
    }
    return test;
}
}   // namespace f4m_140ac84f0

// @f4 0x140ac8560
namespace f4m_140ac8560 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* FUN_140ac8a30(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* FUN_140ac8560(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140ac8a30(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ac8560

// @f4 0x140ac85a0
namespace f4m_140ac85a0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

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

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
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

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* FUN_140ac85a0(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0);
    }
    return test;
}
}   // namespace f4m_140ac85a0

// @f4 0x140ac8610
namespace f4m_140ac8610 {
uint64_t FUN_141b20ce0(uint64_t, uint32_t);

extern uint64_t DAT_1458d0780;

uint64_t FUN_140ac8610(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x1);
        if (!(value241 != 0)) {
            const uint64_t value301 = DAT_1458d0780;
            const uint64_t callResult421 = FUN_141b20ce0(value301, 12);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value201 + 0x1);
            *reinterpret_cast<uint8_t*>(value201) = static_cast<uint8_t>(callResult421);
            if (!(value471 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x1) = 1;
            }
        }
        const uint8_t value591 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        const uint8_t value631 = *reinterpret_cast<const uint8_t*>(value201);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(static_cast<uint32_t>(value631));
        if (!(value591 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140ac8610

// @f4 0x140ac8680
namespace f4m_140ac8680 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    uint8_t pad0[0xc];
    int mc;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* FUN_14000ab60(void*, void*);
Object3* FUN_140ac8a30(void*);

Object* FUN_140ac8680(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    Object6* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = (Object3*)FUN_140ac8a30(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->mc;
            }
            else
            {
                value->m0 = result->mc;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = FUN_14000ab60(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_b5;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b5;
            }
            sub = (Object6*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m8);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b5: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ac8680

// @f4 0x140ac8780
namespace f4m_140ac8780 {
extern "C" uint32_t FUN_140ab8f30(void* self, uint32_t* out);

struct Cls_140a9eec0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls_140a9eec0* FUN_140ac8780(Cls_140a9eec0* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        FUN_140ab8f30(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac8780

// @f4 0x140ac87c0
namespace f4m_140ac87c0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t FUN_140abcd70(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* FUN_140ac87c0(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140abcd70(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140ac87c0

// @f4 0x140ac8800
namespace f4m_140ac8800 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8800();
};

uint8_t FUN_140abab90(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8800()
{
    if (!ready) {
        value = FUN_140abab90(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8800

// @f4 0x140ac8840
namespace f4m_140ac8840 {
uint64_t FUN_140ac6420(uint64_t);
uint64_t FUN_1402f7b50(uint64_t, uint64_t, uint32_t);
uint64_t FUN_1402f7bf0(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140ac8840_5e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1402f7c20(uint64_t, uint64_t);

uint64_t FUN_140ac8840(uint64_t arg1)
{
    struct LocalRecord1 {
        uint8_t unusedData0[8];
        uint64_t value8;
    };
    LocalRecord1 localRecord1;
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
    if (!(value61 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t callResult191 = FUN_140ac6420(value151);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(callResult191);
        FUN_1402f7b50(reinterpret_cast<uintptr_t>(&localRecord1), value321, 0);
        const uint8_t value401 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
        if (!(value401 == 0)) {
            FUN_1402f7c20(arg1, reinterpret_cast<uintptr_t>(&localRecord1));
        } else {
            FUN_1402f7bf0(arg1, reinterpret_cast<uintptr_t>(&localRecord1));
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
        }
        const uint64_t value701 = localRecord1.value8;
        if (!(value701 == 0)) {
            const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value));
            if (!(atomicValue801 != 0)) {
                const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
                reinterpret_cast<DispatchInterface140ac8840_5e*>(value701)->Invoke(1);
            }
        }
    }
    return arg1;
}
}   // namespace f4m_140ac8840

// @f4 0x140ac88b0
namespace f4m_140ac88b0 {
class LazyGlobalSource;

extern LazyGlobalSource* DAT_145aa4388;  // the object the value comes from

uint8_t FUN_1409cc980(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_u8_1 {
    uint8_t value;  // 00
    bool present;  // 1
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_u8_1* cache, uint8_t const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_u8_1* FUN_140ac88b0(LazyGlobalValue_u8_1* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_1409cc980(DAT_145aa4388));
    }
    return cache;
}
}   // namespace f4m_140ac88b0

// @f4 0x140ac88f0
namespace f4m_140ac88f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
    Object3* m10;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object4
{
    void* m0;
};

void* FUN_140154ea0(void*);
Object4* FUN_140ac6420(void*);
Object2* FUN_140ac8f00(void*);
unsigned char FUN_140ca55d0(void*);

Object* FUN_140ac88f0(Object* apArg1)
{
    Object2* result;
    Object3* value5;
    Object3* value2;
    Object4* result2;
    void* result3;
    unsigned char result4;
    if (apArg1->m1 == 0)
    {
        result = (Object2*)FUN_140ac8f00(apArg1->m8);
        unsigned char value7;
        if (result->m0 != 0)
        {
            value5 = apArg1->m10;
            if (apArg1->m10->m8 == 0)
            {
                value2 = apArg1->m10;
                result2 = (Object4*)FUN_140ac6420(apArg1->m10->m10);
                result3 = FUN_140154ea0(result2->m0);
                value2->m0 = result3;
                if (value2->m8 == 0)
                {
                    value2->m8 = 1;
                }
                value5 = value2;
            }
            result4 = FUN_140ca55d0(value5->m0);
            if (result4 == 0)
            {
                goto L_5f;
            }
            value7 = 1;
        }
        else
        {
            L_5f: ;
            value7 = 0;
        }
        apArg1->m0 = value7;
        if (apArg1->m1 == 0)
        {
            apArg1->m1 = 1;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ac88f0

// @f4 0x140ac8970
namespace f4m_140ac8970 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TextValue_140ac8970 {
    char* text;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0a

    TextValue_140ac8970() {}
    TextValue_140ac8970(const TextValue_140ac8970& other)
    {
        length = other.length;
        capacity = other.capacity;
        text = other.text;
    }
};

struct TextSource_140ac8970;

struct CachedText_140ac8970 {
    TextValue_140ac8970 value;      // 00
    uint8_t hasValue;               // 10
    uint8_t unk11[7];
    TextSource_140ac8970* source;   // 18
};

void FUN_140abc240(TextSource_140ac8970* source, TextValue_140ac8970* out);

CachedText_140ac8970* FUN_140ac8970(CachedText_140ac8970* cache)
{
    if (!cache->hasValue) {
        TextValue_140ac8970 fresh;
        FUN_140abc240(cache->source, &fresh);
        if (cache->hasValue) {
            char* old = cache->value.text;
            cache->value.text = fresh.text;
            cache->value.length = fresh.length;
            cache->value.capacity = fresh.capacity;
            if (old) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        } else {
            new (&cache->value) TextValue_140ac8970(fresh);
            cache->hasValue = 1;
        }
    }
    return cache;
}
}   // namespace f4m_140ac8970

// @f4 0x140ac8a30
namespace f4m_140ac8a30 {
// A handle to a reference.
class ObjectRefHandle {
public:
    ObjectRefHandle() : m_uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& aOther) : m_uiHandle(aOther.m_uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& aOther)
    {
        m_uiHandle = aOther.m_uiHandle;
        return *this;
    }

    uint32_t m_uiHandle;
};

// What the view caster currently points at.
struct ViewCasterData {
    ObjectRefHandle unk00;
    ObjectRefHandle unk04;
    ObjectRefHandle unk08;
    ObjectRefHandle unk0C;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

class ViewCasterUpdateEvent;

// A value that may be absent.
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return m_bHasValue; }
    T& GetValue() { return m_Value; }

    void SetValue(T&& aValue)
    {
        if (m_bHasValue) {
            m_Value = aValue;
        } else {
            new (&m_Value) T(aValue);
            m_bHasValue = true;
        }
    }

    T m_Value;
    bool m_bHasValue;
};

// Receives an event and keeps the last value it carried.
template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        ViewCasterData m_Data;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };

    BSTEventValueData CopyEventData() const;
};

typedef BSTValueEventSink<ViewCasterUpdateEvent>::BSTEventValueData ViewCasterEventValue;

template <>
void BSTOptional<ViewCasterEventValue>::SetValue(ViewCasterEventValue&& aValue);

// The object that owns the view caster's event sink.
struct ViewCasterSinkOwner {
    char unk000[0x3B0];
    BSTValueEventSink<ViewCasterUpdateEvent> m_ViewCasterSink;
};

// The last view caster event value, copied from the sink the first time it is asked for.
struct ViewCasterEventReader {
    const ViewCasterEventValue& GetValue()
    {
        if (!m_Value.HasValue()) {
            ViewCasterEventValue kValue = m_pOwner->m_ViewCasterSink.CopyEventData();
            m_Value.SetValue(static_cast<ViewCasterEventValue&&>(kValue));
        }
        return m_Value.GetValue();
    }

    BSTOptional<ViewCasterEventValue> m_Value;
    ViewCasterSinkOwner* m_pOwner;
};

// Stands for the unnamed function object of the game: gives the view caster data of the reader it was made with.
struct ViewCasterDataGetter {
    ViewCasterData operator()() const { return m_pReader->GetValue().m_Data; }

    ViewCasterEventReader* m_pReader;
};

// A value worked out by a function the first time it is asked for, then kept.
template <class Function>
class BSTCachedCalculation {
public:
    // src: PC_PDB_2019 0x140ac8a30
    ViewCasterData& operator()()
    {
        if (!m_Cache.HasValue()) {
            m_Cache.SetValue(m_Function());
        }
        return m_Cache.GetValue();
    }

    BSTOptional<ViewCasterData> m_Cache;
    Function m_Function;
};

template class BSTCachedCalculation<ViewCasterDataGetter>;
}   // namespace f4m_140ac8a30

// @f4 0x140ac8ad0
namespace f4m_140ac8ad0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8ad0();
};

uint8_t FUN_140abb130(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8ad0()
{
    if (!ready) {
        value = FUN_140abb130(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8ad0

// @f4 0x140ac8b10
namespace f4m_140ac8b10 {
// src: reasoned
struct Cached_140ac8b10 {
    bool value;
    bool computed;
    uint8_t pad[6];
    void* pCapture;
};
struct Flags_140ac76c0 { bool a; bool b; };
Flags_140ac76c0* FUN_140ac76c0(void* p);
bool& FUN_140ac8b10(Cached_140ac8b10* self)
{
    if (!self->computed) {
        bool result;
        if (FUN_140ac76c0(self->pCapture)->b && FUN_140ac76c0(self->pCapture)->a)
            result = true;
        else
            result = false;
        self->value = result;
        if (!self->computed)
            self->computed = true;
    }
    return self->value;
}
}   // namespace f4m_140ac8b10

// @f4 0x140ac8b60
namespace f4m_140ac8b60 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8b60();
};

uint8_t FUN_140abb050(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8b60()
{
    if (!ready) {
        value = FUN_140abb050(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8b60

// @f4 0x140ac8ba0
namespace f4m_140ac8ba0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac8ba0();
};

uint8_t FUN_140abcb50(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac8ba0()
{
    if (!ready) {
        value = FUN_140abcb50(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8ba0

// @f4 0x140ac8be0
namespace f4m_140ac8be0 {
extern void* DAT_145aa4388;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void* FUN_140ac8840(void* source);
extern bool FUN_140560d00(uint32_t entryPoint, void* actor, ...);
extern void FUN_141b0f450(char* buffer, uint32_t* initFence);
extern void FUN_141b0f2e0(char* buffer, void* ptr, bool aligned);

inline void FreeStringBuffer(void* ptr) {
    if (ptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, ptr, false);
    }
}

struct BSStringT_140ac8be0 {
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSStringT_140ac8be0() : data(0), length(0), capacity(0) {}
    BSStringT_140ac8be0(BSStringT_140ac8be0&& other)
        : length(other.length), capacity(other.capacity) {
        data = other.data;
    }
};

struct CachedCalculation_140ac8be0 {
    BSStringT_140ac8be0 value;
    bool hasValue;
    void* source;

    BSStringT_140ac8be0& operator()();
};

// src: PC_PDB_2019 0x140ac8be0
BSStringT_140ac8be0& CachedCalculation_140ac8be0::operator()() {
    if (!hasValue) {
        void* resolved = FUN_140ac8840(source);

        BSStringT_140ac8be0 temp;
        temp.data = 0;
        temp.length = 0;
        temp.capacity = 0;

        FUN_140560d00(0x51, DAT_145aa4388, resolved, &temp);

        if (hasValue) {
            std::swap(temp.data, value.data);
            std::swap(temp.length, value.length);
            std::swap(temp.capacity, value.capacity);
            FreeStringBuffer(temp.data);
        } else {
            new (&value) BSStringT_140ac8be0(std::move(temp));
            hasValue = true;
        }
    }
    return value;
}
}   // namespace f4m_140ac8be0

// @f4 0x140ac8dc0
namespace f4m_140ac8dc0 {
struct Provider1Arg_140ac8dc0 {
    uint64_t unk00;                    
};

struct Provider1_140ac8dc0 {
    uint8_t value;                     
    uint8_t computed;                  
    Provider1Arg_140ac8dc0 arg;        
};

struct EventData_140ac8dc0 {
    uint32_t unk00;                    
};

struct Provider2_140ac8dc0 {
    uint32_t value;                    
    uint8_t computed;                  
    void* arg;                         
};

struct Provider3Result_140ac8dc0 {
    const char* text;                  
};

struct BSString_140ac8dc0 {
    char* data;                        
    uint16_t length;                   
    uint16_t capacity;                 
};

struct Args_140ac8dc0 {
    Provider1_140ac8dc0* first;        
    Provider2_140ac8dc0* second;       
    void* third;                       
};

struct CachedCalculation_140ac8dc0 {
    BSString_140ac8dc0 value;          
    uint8_t initialized;               
    Args_140ac8dc0* args;              
};

extern "C" {
extern char DAT_142c4bb73[0x10];
extern char DAT_1438cc970[0x10];
extern char DAT_1438ccdf0[0x10];
char FUN_140abada0(Provider1Arg_140ac8dc0* arg);
const EventData_140ac8dc0& FUN_140ac6640(void* arg);
Provider3Result_140ac8dc0* FUN_140ac7b10(void* provider);
BSString_140ac8dc0& FUN_14006e150(BSString_140ac8dc0* str, const char* suffix);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* block, int freeAll);
}

const BSString_140ac8dc0& FUN_140ac8dc0(CachedCalculation_140ac8dc0* self)
{
    if (!self->initialized) {
        BSString_140ac8dc0 result;
        char* newData = 0;
        Args_140ac8dc0* args = self->args;
        (&result.data)[0] = 0;
        uint16_t newLength = 0;
        Provider1_140ac8dc0* __restrict first = args->first;
        ((uint32_t*)&result.length)[0] = 0;
        uint16_t newCapacity = 0;

        if (!first->computed) {
            first->value = FUN_140abada0(&first->arg);
            if (!first->computed)
                first->computed = 1;
        }

        if (first->value) {
            Provider2_140ac8dc0* second = args->second;
            if (!second->computed) {
                second->value = FUN_140ac6640(second->arg).unk00;
                if (!second->computed)
                    second->computed = 1;
            }
            if (second->value == 1) {
                auto thirdArg = args->third;
                Provider3Result_140ac8dc0* third = FUN_140ac7b10(thirdArg);
                auto text = third->text;
                const char* suffix = third->text != 0 ? text : (char*)(DAT_142c4bb73 + 0x10);
                FUN_14006e150(&result, suffix);
                newCapacity = result.capacity;
                newLength = result.length;
                newData = result.data;
            }
        }

        if (self->initialized) {
            char* old = self->value.data;
            self->value.data = newData;
            (&self->value.length)[0] = newLength;
            (&self->value.capacity)[0] = newCapacity;
            if (old != 0) {
                if (*(int32_t*)(DAT_1438ccdf0 + 0x10) != 2)
                    FUN_141b0f450((void*)(DAT_1438cc970 + 0x10), (int*)(DAT_1438ccdf0 + 0x10));
                FUN_141b0f2e0((void*)(DAT_1438cc970 + 0x10), old, 0);
            }
        } else {
            (&self->value.length)[0] = newLength;
            (&self->value.capacity)[0] = newCapacity;
            self->value.data = newData;
            self->initialized = 1;
        }
    }

    return self->value;
}
}   // namespace f4m_140ac8dc0

// @f4 0x140ac8f00
namespace f4m_140ac8f00 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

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

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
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

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* FUN_140ac8f00(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, GetCached(cache) != 0);
    }
    return test;
}
}   // namespace f4m_140ac8f00

// @f4 0x140ac8f70
namespace f4m_140ac8f70 {
class ValueSource {
public:
    virtual void v00();
    virtual float GetValue(void* key);
};

struct PlayerData {
    uint8_t unk00[0x58];
    ValueSource source;
};

extern PlayerData* DAT_145aa4388;

struct GlobalKeys {
    uint8_t unk00[0x258];
    void* key;
};

GlobalKeys* FUN_14006b1f0();

struct CachedFlag {
    CachedFlag* FUN_140ac8f70();

    bool value;
    bool initialized;
};

// Lazily computes whether the player's value is positive.
CachedFlag* CachedFlag::FUN_140ac8f70() {
    if (!initialized) {
        PlayerData* player = DAT_145aa4388;
        void* key = FUN_14006b1f0()->key;
        value = player->source.GetValue(key) > 0.0f;
        if (!initialized) {
            initialized = true;
        }
    }
    return this;
}
}   // namespace f4m_140ac8f70

// @f4 0x140ac8fd0
namespace f4m_140ac8fd0 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x8.
struct CacheRecord_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

CacheRecord_8* FUN_140ac8a30(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_8 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_8* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_8* FUN_140ac8fd0(CachedFieldU32_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140ac8a30(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ac8fd0
