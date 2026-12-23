// src/f4staging/f4blk_140ac0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x140ac7070
namespace f4m_140ac7070 {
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

    CachedByte* FUN_140ac7070();
};

uint8_t FUN_140ab9370(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7070()
{
    if (!ready) {
        value = FUN_140ab9370(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7070

// @f4 0x140ac70b0
namespace f4m_140ac70b0 {
class LazySource;

void* FUN_140abc8f0(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_ptr_8_addr10 {
    void* value;  // 00
    bool present;  // 8
    char unk9[0x7];
    char key[8];  // 10
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_ptr_8_addr10* cache, void* const& value)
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
LazyValue_ptr_8_addr10* FUN_140ac70b0(LazyValue_ptr_8_addr10* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140abc8f0(cache->key));
    }
    return cache;
}
}   // namespace f4m_140ac70b0

// @f4 0x140ac70f0
namespace f4m_140ac70f0 {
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

    CachedByte* FUN_140ac70f0();
};

uint8_t FUN_140aba060(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac70f0()
{
    if (!ready) {
        value = FUN_140aba060(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac70f0

// @f4 0x140ac7130
namespace f4m_140ac7130 {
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
LazyGlobalValue_ptr_8* FUN_140ac7130(LazyGlobalValue_ptr_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140eb5ce0(DAT_145aa4388));
    }
    return cache;
}
}   // namespace f4m_140ac7130

// @f4 0x140ac7170
namespace f4m_140ac7170 {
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

    CachedByte* FUN_140ac7170();
};

uint8_t FUN_140ab9f30(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7170()
{
    if (!ready) {
        value = FUN_140ab9f30(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7170

// @f4 0x140ac71b0
namespace f4m_140ac71b0 {
uint64_t FUN_140ac6420(uint64_t);

uint64_t FUN_140ac71b0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t callResult1 = FUN_140ac6420(value2);
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0xe0);
        *reinterpret_cast<uint64_t*>(arg1) = value6;
        if (!(value4 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
            return arg1;
        }
        return arg1;
    }
    return arg1;
}
}   // namespace f4m_140ac71b0

// @f4 0x140ac7200
namespace f4m_140ac7200 {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* FUN_140ac6b60(CachedByteKey* key);  // the record for the key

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
LookupCachedByte* FUN_140ac7200(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140ac6b60(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140ac7200

// @f4 0x140ac7240
namespace f4m_140ac7240 {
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

    CachedByte* FUN_140ac7240();
};

uint8_t FUN_140ab92a0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7240()
{
    if (!ready) {
        value = FUN_140ab92a0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7240

// @f4 0x140ac7280
namespace f4m_140ac7280 {
class LazySource;

uint32_t* FUN_140ac6640(LazySource* source);  // computes the value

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
LazyValue_u32_4_ptr8* FUN_140ac7280(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *FUN_140ac6640(cache->source));
    }
    return cache;
}
}   // namespace f4m_140ac7280

// @f4 0x140ac72c0
namespace f4m_140ac72c0 {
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

    CachedByte* FUN_140ac72c0();
};

uint8_t FUN_140ab8e50(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac72c0()
{
    if (!ready) {
        value = FUN_140ab8e50(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac72c0

// @f4 0x140ac7300
namespace f4m_140ac7300 {
// An optional value.
template <class T>
struct Optional {
    Optional& operator=(const T& other) {
        value = other;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct HandleSource;
void* FUN_140abc8f0(HandleSource* source);

struct LazyHandle {
    void* Get() {
        if (!cached.hasValue) {
            cached = FUN_140abc8f0(reinterpret_cast<HandleSource*>(source));
        }
        return cached.value;
    }

    Optional<void*> cached;
    uint8_t source[8];
};

struct OwnerInfo;
struct ActorManager;
void** FUN_140ac6420(OwnerInfo* owner);
bool FUN_1412707b0(ActorManager* manager, void* handle);
extern ActorManager* DAT_145a5fc90;

struct LazyActiveCheck {
    LazyActiveCheck& FUN_140ac7300();

    Optional<bool> result;
    OwnerInfo* owner;
    LazyHandle* handle;
};

// Computes once whether the owner's handle refers to an active actor.
LazyActiveCheck& LazyActiveCheck::FUN_140ac7300() {
    if (!result.hasValue) {
        bool active;
        if (*FUN_140ac6420(owner) && FUN_1412707b0(DAT_145a5fc90, handle->Get())) {
            active = true;
        } else {
            active = false;
        }
        result = active;
    }
    return *this;
}
}   // namespace f4m_140ac7300

// @f4 0x140ac7380
namespace f4m_140ac7380 {
uint8_t FUN_1409e6e10();  // computes the value

// src: reasoned name. A lazily computed byte: the value and whether it is set.
struct LazyByte {
    uint8_t value;  // 00
    bool isSet;     // 01
};

// src: reasoned name. Computes the value the first time.
LazyByte* FUN_140ac7380(LazyByte* lazy)
{
    if (!lazy->isSet) {
        uint8_t value = FUN_1409e6e10();
        lazy->value = value;
        if (!lazy->isSet) {
            lazy->isSet = true;
        }
    }
    return lazy;
}
}   // namespace f4m_140ac7380

// @f4 0x140ac73c0
namespace f4m_140ac73c0 {
extern "C" void FUN_140acbcb0(void* self, void* out);
extern "C" void FUN_140ad3210(void* self, void* in);

struct Cls_140ac73c0 {
    uint8_t unk00[0x48];
    uint8_t flag48;
    uint8_t unk49[0x7];
    void* ptr50;
};

extern "C" Cls_140ac73c0* FUN_140ac73c0(Cls_140ac73c0* self)
{
    if (self->flag48 == 0) {
        uint8_t buf[0x50];
        FUN_140acbcb0(static_cast<uint8_t*>(self->ptr50) + 0x3B0, buf);
        FUN_140ad3210(self, buf);
    }
    return self;
}
}   // namespace f4m_140ac73c0

// @f4 0x140ac7400
namespace f4m_140ac7400 {
struct Source_140ac7400 { char pad[8]; };

bool FUN_140abc7a0(Source_140ac7400* source);

struct Lazy_140ac7400
{
    Lazy_140ac7400* FUN_140ac7400();

    bool value;             // 0x00
    bool initialized;       // 0x01
    char pad02[6];
    Source_140ac7400 source;    // 0x08
};

Lazy_140ac7400* Lazy_140ac7400::FUN_140ac7400()
{
    if (!initialized)
    {
        value = FUN_140abc7a0(&source);
        if (!initialized)
            initialized = true;
    }
    return this;
}
}   // namespace f4m_140ac7400

// @f4 0x140ac7440
namespace f4m_140ac7440 {
struct CachedValue_140ac7440
{
    uint8_t value;
    uint8_t valid;
};

struct CalculationCache_140ac7440
{
    bool value;
    uint8_t initialized;
    uint8_t pad02[0x6];
    void* source;
};

extern "C" CachedValue_140ac7440* FUN_140ac6a60(void* source);

// src: PC_PDB_2019 0x140ac7440
bool& BSTCachedCalculation_lambda_5a817c840c9f9d8a8a0880b297b4e4ed_operator(CalculationCache_140ac7440* obj)
{
    if (obj->initialized == 0)
    {
        bool result;
        if (FUN_140ac6a60(obj->source)->valid != 0 && FUN_140ac6a60(obj->source)->value != 0)
            result = true;
        else
            result = false;
        obj->value = result;
        if (obj->initialized == 0)
            obj->initialized = 1;
    }
    return obj->value;
}
}   // namespace f4m_140ac7440

// @f4 0x140ac7490
namespace f4m_140ac7490 {
extern "C" void* FUN_140ac6420(void* self);

struct Cls_140ac7490 {
    uint32_t value;
    uint8_t valid;
    uint8_t unk_field_1[3];
    void* inner;
};

struct Inner_140ac7490 {
    void* ptr;
    uint8_t flag;
    uint8_t unk_field_2[7];
    void* owner;
};

extern "C" Cls_140ac7490* FUN_140ac7490(Cls_140ac7490* self)
{
    if (self->valid == 0) {
        Inner_140ac7490* inner = static_cast<Inner_140ac7490*>(self->inner);
        if (inner->flag == 0) {
            void* r = FUN_140ac6420(inner->owner);
            void* v = *static_cast<void**>(r);
            inner->ptr = *reinterpret_cast<void**>(static_cast<uint8_t*>(v) + 0xe0);
            if (inner->flag == 0) {
                inner->flag = 1;
            }
        }
        uint8_t* p = static_cast<uint8_t*>(inner->ptr);
        self->value = p[0x1a];
        if (self->valid == 0) {
            self->valid = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7490

// @f4 0x140ac7500
namespace f4m_140ac7500 {
extern "C" void* FUN_140ac6420(void* self);
extern "C" bool FUN_140eb71f0(void* self, void* key);
extern "C" void* DAT_145aa4388;

struct FUN_140ac7500_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac7500_Struct* FUN_140ac7500(FUN_140ac7500_Struct* self)
{
    if (self->unk01 == 0) {
        void* obj = FUN_140ac6420(self->unk08);
        bool result = FUN_140eb71f0(DAT_145aa4388, *reinterpret_cast<void**>(obj));
        self->unk00 = static_cast<uint8_t>(result);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7500

// @f4 0x140ac7550
namespace f4m_140ac7550 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t FUN_140aba8c0(CacheKey* key);  // computes the value for the key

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
CachedWord* FUN_140ac7550(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140aba8c0(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140ac7550

// @f4 0x140ac7590
namespace f4m_140ac7590 {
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

    CachedByte* FUN_140ac7590();
};

uint8_t FUN_140abca30(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7590()
{
    if (!ready) {
        value = FUN_140abca30(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7590

// @f4 0x140ac75d0
namespace f4m_140ac75d0 {
uint64_t FUN_14040b760(uint64_t);
uint64_t FUN_140eb5ce0(uint64_t);

extern uint64_t DAT_145aa4388;

uint64_t FUN_140ac75d0(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
        if (!(value241 != 0)) {
            const uint64_t value301 = DAT_145aa4388;
            const uint64_t callResult371 = FUN_140eb5ce0(value301);
            const uint8_t value421 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
            *reinterpret_cast<uint64_t*>(value201) = callResult371;
            if (!(value421 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x8) = 1;
            }
        }
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value201);
        const uint64_t callResult581 = FUN_14040b760(value551);
        const uint8_t value631 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = callResult581;
        if (!(value631 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140ac75d0

// @f4 0x140ac7640
namespace f4m_140ac7640 {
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
struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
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

// src: reasoned name (one instance of a lazy cache template). Tests the global-sourced object's kind bits the first
// time and returns the cache.
LazyTestOver_G* FUN_140ac7640(LazyTestOver_G* test)
{
    if (!test->present) {
        GlobalLazyCache* cache = test->inner;
        AssignCached(test, (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xe0000);
    }
    return test;
}
}   // namespace f4m_140ac7640

// @f4 0x140ac77c0
namespace f4m_140ac77c0 {
// src: reasoned
struct Cached_140ac77c0 {
    bool value;
    bool computed;
    uint8_t pad[6];
    void* pFirst;
    void* pSecond;
};
void** FUN_140ac6420(void* p);
int32_t* FUN_140ac7490(void* p);
bool& FUN_140ac77c0(Cached_140ac77c0* self)
{
    if (!self->computed) {
        bool result;
        if (*FUN_140ac6420(self->pFirst) != 0 && *FUN_140ac7490(self->pSecond) == 0x32)
            result = true;
        else
            result = false;
        self->value = result;
        if (!self->computed)
            self->computed = true;
    }
    return self->value;
}
}   // namespace f4m_140ac77c0

// @f4 0x140ac7810
namespace f4m_140ac7810 {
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

    CachedByte* FUN_140ac7810();
};

uint8_t FUN_140ab9c60(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7810()
{
    if (!ready) {
        value = FUN_140ab9c60(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7810

// @f4 0x140ac7850
namespace f4m_140ac7850 {
extern "C" void* FUN_140ac7490(void* self);

struct FUN_140ac7850_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac7850_Struct* FUN_140ac7850(FUN_140ac7850_Struct* self)
{
    if (self->unk01 == 0) {
        void* result = FUN_140ac7490(self->unk08);
        self->unk00 = (*reinterpret_cast<uint32_t*>(result) == 0x29) ? 1 : 0;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7850

// @f4 0x140ac78b0
namespace f4m_140ac78b0 {
struct FUN_140ac78b0_Form {
    uint8_t base[0x130];
    uint32_t flags;
};

struct FUN_140ac78b0_Source;

struct FUN_140ac78b0_Cache {
    FUN_140ac78b0_Form* form;
    uint8_t hasForm;
    uint8_t pad[7];
    FUN_140ac78b0_Source* source;
};

struct FUN_140ac78b0_Lazy {
    uint8_t value;
    uint8_t hasValue;
    uint8_t pad[6];
    FUN_140ac78b0_Cache* cache;
};

FUN_140ac78b0_Form** FUN_140ac6420(FUN_140ac78b0_Source* source);
FUN_140ac78b0_Form* FUN_140154ea0(FUN_140ac78b0_Form* form);

// Evaluates the lazily cached flag test (form flags masked equal to 0xc0000) once and returns the holder.
FUN_140ac78b0_Lazy* FUN_140ac78b0(FUN_140ac78b0_Lazy* lazy)
{
    if (!lazy->hasValue) {
        FUN_140ac78b0_Cache* cache = lazy->cache;
        if (!cache->hasForm) {
            cache->form = FUN_140154ea0(*FUN_140ac6420(cache->source));
            if (!cache->hasForm) {
                cache->hasForm = 1;
            }
        }
        lazy->value = (cache->form->flags & 0x1e0000) == 0xc0000;
        if (!lazy->hasValue) {
            lazy->hasValue = 1;
        }
    }
    return lazy;
}
}   // namespace f4m_140ac78b0

// @f4 0x140ac7930
namespace f4m_140ac7930 {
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

    CachedByte* FUN_140ac7930();
};

uint8_t FUN_140aba120(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7930()
{
    if (!ready) {
        value = FUN_140aba120(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7930

// @f4 0x140ac7970
namespace f4m_140ac7970 {
class LazyWordSource;

uint32_t FUN_140abcec0(LazyWordSource* source);  // computes the value from the source

// src: reasoned name. A 32-bit value computed on first use from the source held at +8.
struct LazySourcedWord {
    uint32_t value;           // 00
    bool present;             // 04
    char unk05[3];
    LazyWordSource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySourcedWord* cache, uint32_t value)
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
LazySourcedWord* FUN_140ac7970(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140abcec0(cache->source));
    }
    return cache;
}
}   // namespace f4m_140ac7970

// @f4 0x140ac79b0
namespace f4m_140ac79b0 {
// src: PC_PDB_2019 (BSTCachedCalculation: computes a value on first use and keeps it)
// src: PC_PDB_2019 (BSTOptional: a value plus a has-value flag)
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& operator*() { return value; }
    BSTOptional& operator=(const T& arValue)
    {
        if (!bHasValue)
        {
            new (&value) T(arValue);
            bHasValue = true;
        }
        else
        {
            value = arValue;
        }
        return *this;
    }

    T value;          // 00
    bool bHasValue;   // 01
};

template <class F>
class BSTCachedCalculation
{
public:
    bool& operator()()
    {
        if (!Cache.HasValue())
            Cache = Calculation();
        return *Cache;
    }

    BSTOptional<bool> Cache;  // 00
    F Calculation;            // 08
};

struct AlwaysTrueCalculation
{
    bool operator()() const { return true; }
};

struct RolloverData
{
    char unk00[8];
    unsigned short usCount;  // 08
};

// BSTCachedCalculation<lambda>::operator() of the cached rollover data (the original's lambda type can't be named)
class RolloverDataCache
{
public:
    RolloverData& FUN_140ac8be0();
};

// Reasoned: the rollover is shown when the first cached check holds and the cached data has entries.
struct ShowRolloverCalculation
{
    bool operator()() const
    {
        return (*pFirstCheck)() && pData->FUN_140ac8be0().usCount != 0;
    }

    BSTCachedCalculation<AlwaysTrueCalculation>* pFirstCheck;  // 00
    RolloverDataCache* pData;                                  // 08
};

// src: PC_PDB_2019 0x140ac79b0 (BSTCachedCalculation<lambda>::operator(); the lambda is written as a named functor)
template class BSTCachedCalculation<ShowRolloverCalculation>;
}   // namespace f4m_140ac79b0

// @f4 0x140ac7a10
namespace f4m_140ac7a10 {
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

struct FlagsView_70 {
    char unk[0x70];
    uint32_t flags;  // 70
};

FlagsView_70* FUN_140da4320(CachedObject* object);  // the record for the object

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
LazyObjectTest* FUN_140ac7a10(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ((FUN_140da4320(GetCached(cache))->flags >> 23) & 1) != 0);
    }
    return test;
}
}   // namespace f4m_140ac7a10

// @f4 0x140ac7a80
namespace f4m_140ac7a80 {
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

    CachedByte* FUN_140ac7a80();
};

uint8_t FUN_140abb210(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7a80()
{
    if (!ready) {
        value = FUN_140abb210(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7a80

// @f4 0x140ac7ac0
namespace f4m_140ac7ac0 {
extern "C" void* DAT_1459d9dd0;
extern "C" bool FUN_140c1ffd0(void* self);

struct FUN_140ac7ac0_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" FUN_140ac7ac0_Struct* FUN_140ac7ac0(FUN_140ac7ac0_Struct* self)
{
    if (self->unk01 == 0) {
        uint8_t result;
        void* obj = DAT_1459d9dd0;
        if (obj != nullptr && FUN_140c1ffd0(obj)) {
            result = 1;
        } else {
            result = 0;
        }
        self->unk00 = result;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7ac0

// @f4 0x140ac7cc0
namespace f4m_140ac7cc0 {
struct Object;
struct Type1_10;
struct Result0;
struct Type3_0;
struct Type4_0;

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	Type1_10* p10;
};

struct Type1_10
{
	Type4_0* p0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

struct Result0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

struct Type4_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* FUN_140ac6420(unsigned __int64);

Object* FUN_140ac7cc0(Object* apThis)
{
	if (!apThis->u8)
	{
	Type1_10* v0 = (Type1_10*)apThis->p10;
	if (!v0->u8)
	{
	Result0* r0 = FUN_140ac6420(v0->u10);
	v0->p0 = (Type4_0*)r0->p0->ue0;
	if (!v0->u8)
	{
	v0->u8 = 1;
	}
	}
	Type4_0* v1 = (Type4_0*)v0->p0;
	Type4_0* v2;
	v2 = (Type4_0*)v1;
	if (!v1 || v1->u1a != 0x29)
	{
	v2 = 0;
	}
	apThis->u0 = (unsigned __int64)v2;
	if (apThis->u8)
	{
	return apThis;
	}
	apThis->u8 = 1;
	return apThis;
	}
	return apThis;
}
}   // namespace f4m_140ac7cc0

// @f4 0x140ac7d40
namespace f4m_140ac7d40 {
struct Object
{
    void* m0;
    unsigned short m8;
    unsigned short ma;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    unsigned short m8;
    unsigned short ma;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern "C" void FUN_140044040(void*, void*, int);
extern "C" Object2* FUN_140ac6c10(void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);
extern "C" void FUN_141b0f450(void*, void*);

Object* FUN_140ac7d40(Object* apArg1)
{
    if (apArg1->m10 == 0)
    {
        Object2* __restrict result = FUN_140ac6c10(apArg1->m18);
        StackObj20 tmp;
        (&tmp.m0)[0] = 0;
        tmp.m8 = 0;
        tmp.ma = 0;
        void* value = result->m0;
        void* name = DAT_142c4bb83;
        if (value != 0)
        {
            name = value;
        }
        FUN_140044040(&tmp, name, 0);
        if (apArg1->m10 != 0)
        {
            void* old = apArg1->m0;
            (&apArg1->m0)[0] = tmp.m0;
            unsigned short a = tmp.m8;
            unsigned short b = tmp.ma;
            (&apArg1->m8)[0] = a;
            (&apArg1->ma)[0] = b;
            if (old != 0)
            {
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, old, 0);
            }
        }
        else
        {
            unsigned short a = tmp.m8;
            unsigned short b = tmp.ma;
            (&apArg1->m8)[0] = a;
            (&apArg1->ma)[0] = b;
            (&apArg1->m0)[0] = tmp.m0;
            apArg1->m10 = 1;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ac7d40

// @f4 0x140ac7e20
namespace f4m_140ac7e20 {
class LazySource;

// src: reasoned name. The object found through the slot: its flags word at +0x10.
struct SlotFlags {
    char unk00[0x10];
    uint32_t flags;  // 10
};

SlotFlags** FUN_140ac6420(LazySource* source);  // the slot for the source

// src: reasoned name. A bool computed on first use from the source held at +8.
struct LazySlotBit {
    bool value;           // 00
    bool present;         // 01
    char unk02[6];
    LazySource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySlotBit* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads bit 23 of the found object's flags the first
// time and returns the cache.
LazySlotBit* FUN_140ac7e20(LazySlotBit* cache)
{
    if (!cache->present) {
        AssignCached(cache, ((*FUN_140ac6420(cache->source))->flags >> 23) & 1);
    }
    return cache;
}
}   // namespace f4m_140ac7e20

// @f4 0x140ac7e70
#pragma push_macro("BSStringT_140ac7e70")
#pragma push_macro("MemoryManager_140ac7e70")
#pragma push_macro("TESObjectREFR_140ac7e70")
namespace f4m_140ac7e70 {
// addr: 0x140ac7e70
// src: public symbol PC_PDB_2019 0x140ac7e70, cached activate text calculation

class DynamicMemoryManagementPol;

#define BSStringT_140ac7e70 BSStringT
template <class CharT, int MaxSize, class Alloc>
class BSStringT_140ac7e70 {
public:
    CharT* data;
    unsigned short len;
    unsigned short cap;
};

typedef BSStringT_140ac7e70<char, -1, DynamicMemoryManagementPol> Str_140ac7e70;

struct Calc_140ac7e70;

#define MemoryManager_140ac7e70 MemoryManager
class MemoryManager_140ac7e70 {
    friend struct Calc_140ac7e70;
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void Deallocate(void* a_mem, bool a_aligned);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140ac7e70 DAT_1438cc980;

template <class T>
inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct Ref_140ac7e70 {
    char pad[8];
};
Ref_140ac7e70** FUN_140ac6420(void* a_source);

#define TESObjectREFR_140ac7e70 TESObjectREFR
class TESObjectREFR_140ac7e70 {
public:
    bool GetActivateText(Str_140ac7e70& a_out);
};

struct Calc_140ac7e70 {
    Str_140ac7e70 value;
    bool cached;
    void* source;

    Str_140ac7e70& FUN_140ac7e70();
};

Str_140ac7e70& Calc_140ac7e70::FUN_140ac7e70()
{
    if (!cached) {
        TESObjectREFR_140ac7e70* ref = (TESObjectREFR_140ac7e70*)*FUN_140ac6420(source);
        Str_140ac7e70 tmp;
        tmp.data = 0;
        tmp.len = 0;
        tmp.cap = 0;
        ref->GetActivateText(tmp);
        if (cached) {
            Swap(tmp.data, value.data);
            Swap(tmp.len, value.len);
            Swap(tmp.cap, value.cap);
            char* old = tmp.data;
            if (old) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_140ac7e70::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        } else {
            value.len = tmp.len;
            value.cap = tmp.cap;
            Str_140ac7e70* p = &value;
            p->data = tmp.data;
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140ac7e70
#pragma pop_macro("BSStringT_140ac7e70")
#pragma pop_macro("MemoryManager_140ac7e70")
#pragma pop_macro("TESObjectREFR_140ac7e70")

// @f4 0x140ac7f60
namespace f4m_140ac7f60 {
struct TextSource;
struct TextPredicate
{
    TextSource* source;
};

struct OptionalBool
{
    bool value;
    bool initialized;

    void Assign(bool result)
    {
        if (initialized)
            value = result;
        else
        {
            value = result;
            initialized = true;
        }
    }
};

struct CachedTextCheck
{
    OptionalBool cached;
    TextPredicate predicate;

    const OptionalBool& FUN_140ac7f60();
};

bool FUN_140abbc90(TextPredicate* predicate);

const OptionalBool& CachedTextCheck::FUN_140ac7f60()
{
    OptionalBool& result = cached;
    if (!result.initialized)
        result.Assign(FUN_140abbc90(&predicate));
    return result;
}
}   // namespace f4m_140ac7f60

// @f4 0x140ac7fa0
namespace f4m_140ac7fa0 {
extern "C" void* FUN_140ac6420(void* self);

struct Cls_140ac7fa0 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    void* ptr08;
};

extern "C" Cls_140ac7fa0* FUN_140ac7fa0(Cls_140ac7fa0* self)
{
    if (self->flag1 == 0) {
        void* p = FUN_140ac6420(self->ptr08);
        void* obj = *static_cast<void**>(p);
        void** vtbl = *static_cast<void***>(obj);
        typedef uint8_t (*Fn)(void*);
        uint8_t result = reinterpret_cast<Fn>(vtbl[0x188 / 8])(obj);
        self->flag0 = result;
        if (self->flag1 == 0) {
            self->flag1 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7fa0

// @f4 0x140ac7ff0
namespace f4m_140ac7ff0 {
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

    CachedByte* FUN_140ac7ff0();
};

uint8_t FUN_140ab8db0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac7ff0()
{
    if (!ready) {
        value = FUN_140ab8db0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7ff0
