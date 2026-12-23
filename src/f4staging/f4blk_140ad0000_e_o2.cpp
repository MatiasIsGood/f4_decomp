// src/f4staging/f4blk_140ad0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x140ade030
namespace f4m_140ade030 {
// src: reasoned name. The record the lookup returns; its byte at +0x4 is cached.
struct CachedByteSourceRecord4 {
    char unk00[0x4];
    uint8_t value;   // 4
};

class CachedByteKey;

CachedByteSourceRecord4* FUN_140adeec0(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* FUN_140ade030(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140adeec0(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140ade030

// @f4 0x140ade070
namespace f4m_140ade070 {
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

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

class VirtualView_192 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool Call(bool flag);  // C0 (reasoned name)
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
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* FUN_140ade070(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, reinterpret_cast<VirtualView_192*>(GetCached(cache))->Call(true));
    }
    return test;
}
}   // namespace f4m_140ade070

// @f4 0x140ade0e0
namespace f4m_140ade0e0 {
class LazySource;

float FUN_140adc3f0(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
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
LazyValue_f32_4_addr8* FUN_140ade0e0(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140adc3f0(cache->key));
    }
    return cache;
}
}   // namespace f4m_140ade0e0

// @f4 0x140ade120
namespace f4m_140ade120 {
// A bool that may not have been set yet.
struct OptionalBool {
    OptionalBool& operator=(bool newValue)
    {
        value = newValue;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    bool value;
    bool hasValue;
};

struct StateSource;
struct ItemSource;

struct State {
    uint32_t unk00;
    bool ready;
};

State* FUN_140ade860(StateSource* source);
void** FUN_140ade540(ItemSource* source);

// A condition that is worked out the first time it is asked for.
struct CachedCondition {
    CachedCondition* FUN_140ade120();

    OptionalBool cached;
    StateSource* state;
    ItemSource* item;
};

// Makes sure the condition has been worked out (the state is ready and the item is present) and returns it.
CachedCondition* CachedCondition::FUN_140ade120()
{
    if (!cached.hasValue) {
        cached = FUN_140ade860(state)->ready && *FUN_140ade540(item) != 0;
    }
    return this;
}
}   // namespace f4m_140ade120

// @f4 0x140ade180
namespace f4m_140ade180 {
unsigned char FUN_140adbae0(void* source);

// Caches a lazily computed byte result: computes it from the data at +8 on the
// first call and marks the cache as filled.
struct CachedFlag
{
    unsigned char value;
    bool valid;
    char pad[6];
    char source[8];

    CachedFlag* FUN_140ade180();
};

CachedFlag* CachedFlag::FUN_140ade180()
{
    if (!valid)
    {
        value = FUN_140adbae0(source);
        if (!valid)
            valid = true;
    }
    return this;
}
}   // namespace f4m_140ade180

// @f4 0x140ade1c0
namespace f4m_140ade1c0 {
class LazySource;

float FUN_140adc170(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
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
LazyValue_f32_4_addr8* FUN_140ade1c0(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140adc170(cache->key));
    }
    return cache;
}
}   // namespace f4m_140ade1c0

// @f4 0x140ade200
namespace f4m_140ade200 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* FUN_140ade770(CacheSource* source);  // finds the record for the source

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
CachedFieldU32_0* FUN_140ade200(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140ade770(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ade200

// @f4 0x140ade240
namespace f4m_140ade240 {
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

    CachedByte* FUN_140ade240();
};

uint8_t FUN_140adc5b0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ade240()
{
    if (!ready) {
        value = FUN_140adc5b0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ade240

// @f4 0x140ade280
namespace f4m_140ade280 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140ade280 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140ade280* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup_140ade280* FUN_140ade280(CachedLookup_140ade280* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140ade280

// @f4 0x140ade2c0
namespace f4m_140ade2c0 {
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

    CachedByte* FUN_140ade2c0();
};

uint8_t FUN_140adbf30(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ade2c0()
{
    if (!ready) {
        value = FUN_140adbf30(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ade2c0

// @f4 0x140ade300
namespace f4m_140ade300 {
struct Sink_140ade300 { uint64_t unk00; uint64_t unk08; };
const float* FUN_140adeec0(Sink_140ade300* source);

struct Cached_140ade300
{
    float value;
    uint8_t cached;
    Sink_140ade300* source;
};

Cached_140ade300* FUN_140ade300(Cached_140ade300* self)
{
    if (self->cached == 0)
    {
        self->value = _mm_cvtss_f32(_mm_load_ss(FUN_140adeec0(self->source)));
        if (self->cached == 0)
            self->cached = 1;
    }
    return self;
}
}   // namespace f4m_140ade300

// @f4 0x140ade340
namespace f4m_140ade340 {
class LazyGlobalSource;

extern LazyGlobalSource* DAT_145aa4388;  // the object the value comes from

void* FUN_140eb5ce0(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_ptr_8 {
    void* value;  // 00
    bool present;  // 8
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_ptr_8* cache, void* const& value)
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
LazyGlobalValue_ptr_8* FUN_140ade340(LazyGlobalValue_ptr_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140eb5ce0(DAT_145aa4388));
    }
    return cache;
}
}   // namespace f4m_140ade340

// @f4 0x140ade3a0
namespace f4m_140ade3a0 {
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

    CachedByte* FUN_140ade3a0();
};

uint8_t FUN_140adbc20(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ade3a0()
{
    if (!ready) {
        value = FUN_140adbc20(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ade3a0

// @f4 0x140ade3e0
namespace f4m_140ade3e0 {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* FUN_140ade860(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* FUN_140ade3e0(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140ade860(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140ade3e0

// @f4 0x140ade420
namespace f4m_140ade420 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* FUN_140aded30(CacheSource* source);  // finds the record for the source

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
CachedFieldU32_0* FUN_140ade420(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140aded30(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ade420

// @f4 0x140ade460
namespace f4m_140ade460 {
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

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

bool FUN_140da74b0(CachedObject* object, bool flag);  // the test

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
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* FUN_140ade460(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, FUN_140da74b0(GetCached(cache), true));
    }
    return test;
}
}   // namespace f4m_140ade460

// @f4 0x140ade4d0
namespace f4m_140ade4d0 {
typedef uint64_t (*MemberCallback140ade4d0_42)(uint64_t);
uint64_t FUN_140adec60(uint64_t);
uint64_t FUN_140154ea0(uint64_t);

uint64_t FUN_140ade4d0(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
        if (!(value241 != 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value201 + 0x10);
            const uint64_t callResult341 = FUN_140adec60(value301);
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(callResult341);
            const uint64_t callResult421 = FUN_140154ea0(value391);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
            *reinterpret_cast<uint64_t*>(value201) = callResult421;
            if (!(value471 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x8) = 1;
            }
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value201);
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value601);
        const uint64_t callResult661 = (*reinterpret_cast<const MemberCallback140ade4d0_42*>(value631 + 0x2e0))(value601);
        const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = callResult661;
        if (!(value721 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140ade4d0

// @f4 0x140ade540
namespace f4m_140ade540 {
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
    int m0;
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

void* FUN_14000ac90(void*, void*);
Object3* FUN_140ade860(void*);

Object* FUN_140ade540(Object* apArg1)
{
    Object4* tmp;
    int tmp2;
    Object2* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value8;
    void* value7;
    Object6* sub;
    long result3;
    void* result4;
    int value15;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = (Object3*)FUN_140ade860(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp2 = value4->m0;
        tmp = 0;
        result2 = FUN_14000ac90(&tmp2, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_bc;
            }
            value8 = apArg1->m0;
            if (tmp != 0)
            {
                value7 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value8 = (Object5*)value7;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value8 == 0)
            {
                goto L_bc;
            }
            sub = (Object6*)&value8->m20;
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
        L_bc: ;
        value15 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
            value15 = result5;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ade540

// @f4 0x140ade680
namespace f4m_140ade680 {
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

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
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
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* FUN_140ade680(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ((reinterpret_cast<FlagsView_2d0*>(GetCached(cache))->flags >> 26) & 1) != 0);
    }
    return test;
}
}   // namespace f4m_140ade680

// @f4 0x140ade6f0
namespace f4m_140ade6f0 {
struct OptionalFloat
{
    float value;
    bool hasValue;

    void Set(float newValue)
    {
        if (hasValue)
        {
            value = newValue;
        }
        else
        {
            value = newValue;
            hasValue = true;
        }
    }
};

struct FloatSource
{
    void* owner;
    void* settings;
};

struct CachedFloat
{
    OptionalFloat result;
    FloatSource source;
};

float FUN_140adc0e0(FloatSource* source);

const OptionalFloat& FUN_140ade6f0(CachedFloat* cache)
{
    if (!cache->result.hasValue)
        cache->result.Set(FUN_140adc0e0(&cache->source));
    return cache->result;
}
}   // namespace f4m_140ade6f0

// @f4 0x140ade730
namespace f4m_140ade730 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140ade730 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140ade730* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup_140ade730* FUN_140ade730(CachedLookup_140ade730* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140ade730

// @f4 0x140ade950
namespace f4m_140ade950 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* FUN_140ade860(CacheSource* source);  // finds the record for the source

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
CachedFieldU32_0* FUN_140ade950(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140ade860(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ade950

// @f4 0x140ade990
namespace f4m_140ade990 {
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
    int m0;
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
Object3* FUN_140ade770(void*);

Object* FUN_140ade990(Object* apArg1)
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
            result = (Object3*)FUN_140ade770(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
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
                goto L_b4;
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
                goto L_b4;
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
        L_b4: ;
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
}   // namespace f4m_140ade990

// @f4 0x140adea80
namespace f4m_140adea80 {
struct CachedValue
{
    int value;
    bool initialized;
    void *source;
};

struct CachedResult
{
    bool value;
    bool initialized;
    CachedValue *source;
};

extern int DAT_14377c550;
int FUN_140adb820(void **source);

CachedResult *FUN_140adea80(CachedResult *result)
{
    if (!result->initialized) {
        CachedValue *source = result->source;
        if (!source->initialized) {
            source->value = FUN_140adb820(&source->source);
            if (!source->initialized)
                source->initialized = true;
        }
        result->value = abs(source->value) > DAT_14377c550;
        if (!result->initialized)
            result->initialized = true;
    }
    return result;
}
}   // namespace f4m_140adea80

// @f4 0x140adeaf0
namespace f4m_140adeaf0 {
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
    int m0;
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
Object3* FUN_140aded30(void*);

Object* FUN_140adeaf0(Object* apArg1)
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
            result = (Object3*)FUN_140aded30(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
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
                goto L_b4;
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
                goto L_b4;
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
        L_b4: ;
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
}   // namespace f4m_140adeaf0

// @f4 0x140adebe0
namespace f4m_140adebe0 {
struct Form_140adebe0 {
    char pad[0x130];
    uint32_t flags;
};

struct Src_140adebe0 {};

Form_140adebe0** FUN_140adeaf0(Src_140adebe0* src);
Form_140adebe0* FUN_140154ea0(Form_140adebe0* form);

struct LazyForm_140adebe0 {
    Form_140adebe0* value;
    bool valid;
    Src_140adebe0* src;

    Form_140adebe0* Get()
    {
        if (!valid) {
            Form_140adebe0* v = FUN_140154ea0(*FUN_140adeaf0(src));
            value = v;
            if (!valid)
                valid = true;
        }
        return value;
    }
};

struct LazyFlag_140adebe0 {
    bool value;
    bool valid;
    LazyForm_140adebe0* form;
};

LazyFlag_140adebe0* FUN_140adebe0(LazyFlag_140adebe0* self)
{
    if (!self->valid) {
        self->value = (self->form->Get()->flags & 0x1e0000) == 0xe0000;
        if (!self->valid)
            self->valid = true;
    }
    return self;
}
}   // namespace f4m_140adebe0

// @f4 0x140adec60
namespace f4m_140adec60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x98];
    unsigned char m98;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* FUN_14000ab60(void*, void*);

Object* FUN_140adec60(Object* apArg1)
{
    Object3* tmp;
    void* value;
    void* result;
    Object4* value4;
    void* value3;
    Object5* sub;
    long result2;
    void* result3;
    Object6* sub2;
    void* result5;
    if (apArg1->m8 == 0)
    {
        value = &apArg1->m10->m98;
        tmp = 0;
        result = FUN_14000ab60(value, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_9b;
            }
            value4 = apArg1->m0;
            if (tmp != 0)
            {
                value3 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value4 = (Object4*)value3;
            }
            apArg1->m0 = (Object4*)tmp;
            if (value4 == 0)
            {
                goto L_9b;
            }
            sub = (Object5*)&value4->m20;
            result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result2 - 1) & 0x3ff) == 0)
            {
                result3 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object4*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object4*)tmp;
            apArg1->m8 = 1;
        }
        L_9b: ;
        if (tmp != 0)
        {
            sub2 = (Object6*)&tmp->m20;
            if (((_InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1) & 0x3ff) == 0)
            {
                result5 = sub2->vf1();
            }
        }
    }
    return apArg1;
}
}   // namespace f4m_140adec60

// @f4 0x140adee20
namespace f4m_140adee20 {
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

    CachedByte* FUN_140adee20();
};

uint8_t FUN_140adc6e0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adee20()
{
    if (!ready) {
        value = FUN_140adc6e0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adee20

// @f4 0x140adee80
namespace f4m_140adee80 {
class LazySource;

float FUN_140adc350(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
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
LazyValue_f32_4_addr8* FUN_140adee80(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140adc350(cache->key));
    }
    return cache;
}
}   // namespace f4m_140adee80

// @f4 0x140adefc0
namespace f4m_140adefc0 {
uint64_t FUN_140154ea0(uint64_t);
uint64_t FUN_14040b760(uint64_t);
uint64_t FUN_140adec60(uint64_t);
void FUN_141b41d40(uint64_t, uint64_t);
void FUN_141b41e40(uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);
void FUN_141b41fc0(uint64_t, uint64_t);

int64_t FUN_140adefc0(int64_t arg1)
{
  uint64_t *value1;
  uint64_t *value2;
  uint64_t value3;
  uint8_t value4 [8];
  
  if (*(char *)(arg1 + 8) == 0) {
    value1 = *(uint64_t **)(arg1 + 0x10);
    if (*(char *)(value1 + 1) == 0) {
      value2 = (uint64_t *)FUN_140adec60((uint64_t)(value1[2]));
      value3 = FUN_140154ea0((uint64_t)(*value2));
      *value1 = value3;
      if (*(char *)(value1 + 1) == 0) {
        *(uint8_t *)(value1 + 1) = 1;
      }
    }
    value3 = FUN_14040b760((uint64_t)(*value1));
    FUN_141b41d40((uint64_t)(value4), (uint64_t)(value3));
    if (*(char *)(arg1 + 8) != 0) {
      FUN_141b41fc0((uint64_t)(arg1), (uint64_t)(value4));
      FUN_141b41e60((uint64_t)(value4));
      return arg1;
    }
    FUN_141b41e40((uint64_t)(arg1), (uint64_t)(value4));
    *(uint8_t *)(arg1 + 8) = 1;
    FUN_141b41e60((uint64_t)(value4));
  }
  return arg1;
}
}   // namespace f4m_140adefc0
