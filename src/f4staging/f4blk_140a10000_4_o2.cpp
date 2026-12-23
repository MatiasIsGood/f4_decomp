// src/f4staging/f4blk_140a10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>
#include "MemoryManager.h"

// @f4 0x140a14360
namespace f4m_140a14360 {
// Bethesda's optional value: the value storage and a flag. Assigning to an
// empty one constructs the value in place, otherwise it assigns.
template <class T>
struct BSTOptional
{
    T value;
    bool hasValue;

    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue)
            value = a_value;
        else
        {
            ::new (&value) T(a_value);
            hasValue = true;
        }
        return *this;
    }
};

struct Pair_140a14360
{
    uint32_t lo;
    uint32_t hi;
};

const Pair_140a14360& FUN_140a145c0(void* source);

struct InnerCalc_140a14360
{
    BSTOptional<Pair_140a14360> cache;
    void* source;

    const Pair_140a14360& operator()()
    {
        if (!cache.hasValue)
            cache = FUN_140a145c0(source);
        return cache.value;
    }
};

struct OuterCalc_140a14360
{
    BSTOptional<uint32_t> cache;
    InnerCalc_140a14360* inner;

    uint32_t& FUN_140a14360();
};

// BSTCachedCalculation<lambda>::operator(): computes the value once through the
// captured inner calculation, stores it and marks the cache valid.
uint32_t& OuterCalc_140a14360::FUN_140a14360()
{
    if (!cache.hasValue)
    {
        cache.value = (*inner)().hi;
        if (!cache.hasValue)
            cache.hasValue = true;
    }
    return cache.value;
}
}   // namespace f4m_140a14360

// @f4 0x140a143c0
namespace f4m_140a143c0 {
extern "C" void* FUN_140a145c0(void* self);

struct FUN_140a143c0_Struct {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    void* unk10;
};

extern "C" FUN_140a143c0_Struct* FUN_140a143c0(FUN_140a143c0_Struct* self)
{
    if (self->unk08 == 0) {
        void* result = FUN_140a145c0(self->unk10);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk00 = *reinterpret_cast<void**>(result);
        if (self->unk08 == 0) {
            self->unk08 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a143c0

// @f4 0x140a14400
namespace f4m_140a14400 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0ef90(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a14400(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0ef90(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14400

// @f4 0x140a14440
namespace f4m_140a14440 {
// src: reasoned name. The record the lookup returns; its byte at +4 is cached.
struct CachedByteSourceRecord {
    uint32_t unk00;  // 00
    uint8_t value;   // 04
};

class CachedByteKey;

CachedByteSourceRecord* FUN_140a146d0(CachedByteKey* key);  // the record for the key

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
LookupCachedByte* FUN_140a14440(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140a146d0(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a14440

// @f4 0x140a14480
namespace f4m_140a14480 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0f4c0(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a14480(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f4c0(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14480

// @f4 0x140a147d0
namespace f4m_140a147d0 {
// src: reasoned name. The record the lookup returns; its byte at +0x4 is cached.
struct CachedByteSourceRecord4 {
    char unk00[0x4];
    uint8_t value;   // 4
};

class CachedByteKey;

CachedByteSourceRecord4* FUN_140a144c0(CachedByteKey* key);  // the record for the key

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
LookupCachedByte* FUN_140a147d0(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140a144c0(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a147d0

// @f4 0x140a14810
namespace f4m_140a14810 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0f3d0(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a14810(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f3d0(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14810

// @f4 0x140a14850
namespace f4m_140a14850 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0f6a0(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a14850(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f6a0(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14850

// @f4 0x140a14890
namespace f4m_140a14890 {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* FUN_140a145c0(CachedByteKey* key);  // the record for the key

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
LookupCachedByte* FUN_140a14890(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140a145c0(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a14890

// @f4 0x140a148d0
namespace f4m_140a148d0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0fa70(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a148d0(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0fa70(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a148d0

// @f4 0x140a14910
namespace f4m_140a14910 {
class LazySource;

uint32_t* FUN_140a144c0(LazySource* source);  // the value slot for the source

// src: reasoned name. A 32-bit value read on first use through the source held at +8.
struct LazyDerefWord {
    uint32_t value;        // 00
    bool present;          // 04
    char unk05[3];
    LazySource* source;    // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyDerefWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns its value.
inline uint32_t GetCached(LazyDerefWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, *FUN_140a144c0(cache->source));
    }
    return cache->value;
}

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_W {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    LazyDerefWord* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_W* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Whether the inner value is between 1 and 6, computed
// the first time; returns the cache.
LazyTestOver_W* FUN_140a14910(LazyTestOver_W* test)
{
    if (!test->present) {
        LazyDerefWord* cache = test->inner;
        AssignCached(test, GetCached(cache) - 1 <= 5);
    }
    return test;
}
}   // namespace f4m_140a14910

// @f4 0x140a14980
namespace f4m_140a14980 {
class LazySource;

uint32_t* FUN_140a146d0(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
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
LazyValue_u32_4_ptr8* FUN_140a14980(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *FUN_140a146d0(cache->source));
    }
    return cache;
}
}   // namespace f4m_140a14980

// @f4 0x140a14a00
namespace f4m_140a14a00 {
class LazySource;

uint32_t* FUN_140a144c0(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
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
LazyValue_u32_4_ptr8* FUN_140a14a00(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *FUN_140a144c0(cache->source));
    }
    return cache;
}
}   // namespace f4m_140a14a00

// @f4 0x140a14a40
namespace f4m_140a14a40 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t FUN_140a0f090(CacheKey* key);  // computes the value for the key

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
CachedWord* FUN_140a14a40(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f090(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14a40

// @f4 0x140a14a80
namespace f4m_140a14a80 {
class HUDComponentBase {
public:
    bool IsWidgetDisplayEnabled() const;
};

struct InnerLambda;
extern "C" bool FUN_140a0f930(InnerLambda* self);

struct InnerLambda {
    void* capture;
    bool operator()() {
        return FUN_140a0f930(this);
    }
};

template <typename Fn>
class BSTCachedCalculation {
public:
    bool value;
    bool bCalculated;
    Fn fn;

    bool& operator()() {
        if (!bCalculated) {
            value = fn();
            if (!bCalculated) {
                bCalculated = true;
            }
        }
        return value;
    }
};

struct OuterLambda {
    BSTCachedCalculation<InnerLambda>* inner;
    const HUDComponentBase* hud;

    bool operator()() {
        if ((*inner)() && hud->IsWidgetDisplayEnabled()) {
            return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 0x140a14a80
template bool& BSTCachedCalculation<OuterLambda>::operator()();
}   // namespace f4m_140a14a80

// @f4 0x140a14af0
namespace f4m_140a14af0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0f820(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a14af0(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f820(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14af0

// @f4 0x140a14b30
namespace f4m_140a14b30 {
// src: reasoned name. The record the lookup returns; its byte at +0xc is cached.
struct CachedByteSourceRecordc {
    char unk00[0xc];
    uint8_t value;   // c
};

class CachedByteKey;

CachedByteSourceRecordc* FUN_140a145c0(CachedByteKey* key);  // the record for the key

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
LookupCachedByte* FUN_140a14b30(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140a145c0(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a14b30

// @f4 0x140a14b70
namespace f4m_140a14b70 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0f930(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a14b70(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f930(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14b70

// @f4 0x140a14bb0
namespace f4m_140a14bb0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t FUN_140a0f010(CacheKey* key);  // computes the value for the key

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
CachedWord* FUN_140a14bb0(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f010(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14bb0

// @f4 0x140a14bf0
namespace f4m_140a14bf0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t FUN_140a0f110(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* FUN_140a14bf0(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a0f110(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14bf0

// @f4 0x140a14c30
namespace f4m_140a14c30 {
struct CachedCondition;
struct CachedState;
struct EvaluationTarget;

struct ConditionEvaluator
{
    CachedCondition* prerequisite;
    EvaluationTarget* target;
    CachedState* state;
};

struct CachedCondition
{
    bool value;
    bool evaluated;
    ConditionEvaluator evaluator;
};

bool FUN_140a0f5b0(ConditionEvaluator* evaluator);

CachedCondition* FUN_140a14c30(CachedCondition* condition)
{
    if (!condition->evaluated)
    {
        condition->value = FUN_140a0f5b0(&condition->evaluator);
        if (!condition->evaluated)
            condition->evaluated = true;
    }
    return condition;
}
}   // namespace f4m_140a14c30

// @f4 0x140a14c70
namespace f4m_140a14c70 {
extern "C" void* FUN_140a145c0(void* self);

struct Cls_140a14c70 {
    uint32_t value;
    uint8_t flag04;
    uint8_t unk_field_1[3];
    void* ptr08;
};

struct Node_140a14c70 {
    uint64_t value;
    uint8_t flag08;
    uint8_t unk_field_3[7];
    void* ptr10;
};

extern "C" Cls_140a14c70* FUN_140a14c70(Cls_140a14c70* self)
{
    if (self->flag04 == 0) {
        Node_140a14c70* node = static_cast<Node_140a14c70*>(self->ptr08);
        if (node->flag08 == 0) {
            void* p = FUN_140a145c0(node->ptr10);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            node->value = *static_cast<uint64_t*>(p);
            if (node->flag08 == 0) {
                node->flag08 = 1;
            }
        }
        self->value = static_cast<uint32_t>(node->value);
        if (self->flag04 == 0) {
            self->flag04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a14c70

// @f4 0x140a14cf0
namespace f4m_140a14cf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HUDExplosiveAmmoCounterData;

// src: RTTI (BSTEventSink<HUDExplosiveAmmoCounterData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a14cf0(unsigned int flags);
};

template <>
void* BSTEventSink<HUDExplosiveAmmoCounterData>::FUN_140a14cf0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14cf0

// @f4 0x140a14d40
namespace f4m_140a14d40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class PlayerAmmoCountEvent;

// src: RTTI (BSTEventSink<PlayerAmmoCountEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a14d40(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerAmmoCountEvent>::FUN_140a14d40(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14d40

// @f4 0x140a14d90
namespace f4m_140a14d90 {
class PlayerCrosshairModeEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct CrosshairModeEventSink : BSTEventSink<PlayerCrosshairModeEvent>
{
    CrosshairModeEventSink* FUN_140a14d90(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

CrosshairModeEventSink* CrosshairModeEventSink::FUN_140a14d90(uint32_t deletionFlags)
{
    BSTEventSink<PlayerCrosshairModeEvent>::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a14d90

// @f4 0x140a14de0
namespace f4m_140a14de0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class PlayerSetWeaponStateEvent;

// src: RTTI (BSTEventSink<PlayerSetWeaponStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a14de0(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerSetWeaponStateEvent>::FUN_140a14de0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14de0

// @f4 0x140a14e30
namespace f4m_140a14e30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class PlayerWeaponReloadEvent;

// src: RTTI (BSTEventSink<PlayerWeaponReloadEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a14e30(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerWeaponReloadEvent>::FUN_140a14e30(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14e30

// @f4 0x140a14e80
namespace f4m_140a14e80 {
extern "C" void* DAT_142d13f08;
extern "C" void* DAT_142d13ef0;
extern "C" void* DAT_145a60560;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_140a19200(void* self, void* sink);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct BSTValueEventSink_140a14e80 {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" BSTValueEventSink_140a14e80* FUN_140a14e80(BSTValueEventSink_140a14e80* self, uint32_t flags)
{
    self->vtable = &DAT_142d13f08;
    void* reg = DAT_145a60560;
    if (reg != nullptr) {
        FUN_140a19200(reinterpret_cast<uint8_t*>(reg) + 0x10, self);
    }
    if (self->unk10 != 0) {
        self->unk10 = 0;
    }
    self->vtable = &DAT_142d13ef0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140a14e80

// @f4 0x140a14f10
namespace f4m_140a14f10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerCrosshairModeEvent): the event; its value is four bytes.
class PlayerCrosshairModeEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<PlayerCrosshairModeEvent>* DAT_145a60580;  // the event's value source

void FUN_140a193a0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink()
{
    if (DAT_145a60580) {
        FUN_140a193a0(DAT_145a60580->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerCrosshairModeEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerCrosshairModeEvent>* FUN_140a14f10(BSTValueEventSink<PlayerCrosshairModeEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a14f10

// @f4 0x140a14fa0
namespace f4m_140a14fa0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

extern const void* DAT_142d13f98[];
extern const void* DAT_142d13f80[];

struct WeaponStateSink
{
    const void* dispatch;
    uint32_t weaponState;
    bool hasValue;
};

struct WeaponStateListeners;
struct WeaponStateEventSource
{
    void* dispatch;
    void* eventContext;
    WeaponStateListeners& GetListeners()
    {
        return *reinterpret_cast<WeaponStateListeners*>(this + 1);
    }
};

extern WeaponStateEventSource* DAT_145a60590;
void FUN_140a19540(WeaponStateListeners* listeners, WeaponStateSink* sink);

WeaponStateSink* FUN_140a14fa0(WeaponStateSink* sink, uint32_t flags)
{
    sink->dispatch = DAT_142d13f98;
    WeaponStateEventSource* source = DAT_145a60590;
    if (source)
        FUN_140a19540(&source->GetListeners(), sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->dispatch = DAT_142d13f80;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140a14fa0
