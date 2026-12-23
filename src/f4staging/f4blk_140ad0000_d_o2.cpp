// src/f4staging/f4blk_140ad0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140add640
namespace f4m_140add640 {
void FUN_141b41ca0(void* apThis);

void* FUN_140add640(void* apThis)
{
	FUN_141b41ca0(apThis);
	return apThis;
}
}   // namespace f4m_140add640

// @f4 0x140add830
namespace f4m_140add830 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140add830(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140add830

// @f4 0x140add900
namespace f4m_140add900 {
// FUN_140add900: resets an optional reference: when it holds one, drops the reference and
// marks it empty.

struct HandleRefCount
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct HandleTarget
{
    unsigned char pad00[0x20];
    HandleRefCount handleRef;
};

struct OptionalTarget
{
    void FUN_140add900();

    HandleTarget* target;
    bool hasValue;
};

void OptionalTarget::FUN_140add900()
{
    if (hasValue) {
        HandleTarget* held = target;
        if (held) {
            HandleRefCount* ref = &held->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
        hasValue = false;
    }
}
}   // namespace f4m_140add900

// @f4 0x140add950
namespace f4m_140add950 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140add950(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140add950

// @f4 0x140add9a0
namespace f4m_140add9a0 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140add9a0(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140add9a0

// @f4 0x140adda60
namespace f4m_140adda60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140adda60(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140adda60

// @f4 0x140addd10
namespace f4m_140addd10 {
class LazyWordSource;

uint32_t FUN_140adb300(LazyWordSource* source);  // computes the value from the source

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
LazySourcedWord* FUN_140addd10(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140adb300(cache->source));
    }
    return cache;
}
}   // namespace f4m_140addd10

// @f4 0x140addd50
namespace f4m_140addd50 {
extern "C" unsigned char FUN_140adaee0(void *obj);

// src: reasoned name - lazily computes the cached byte once, marking the object initialized.
struct ObjStub
{
    unsigned char field0;
    unsigned char field1;

    void *EnsureInitialized();
};

void *ObjStub::EnsureInitialized()
{
    if (this->field1 == 0) {
        this->field0 = FUN_140adaee0((char *)this + 8);
        if (this->field1 == 0)
            this->field1 = 1;
    }
    return this;
}
}   // namespace f4m_140addd50

// @f4 0x140addd90
namespace f4m_140addd90 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t FUN_140adb820(CacheKey* key);  // computes the value for the key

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
CachedWord* FUN_140addd90(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140adb820(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140addd90

// @f4 0x140adddd0
namespace f4m_140adddd0 {
struct HealthInfo { char pad0[4]; bool bFlag4; char pad5[3]; bool bValid; };
struct HealthCalc;
HealthInfo& FUN_140ade770(HealthCalc* apCalc);

struct TargetData { char pad0[0xa0]; uint32_t uiCount; };

struct HiddenCalc
{
    bool bValue;
    bool bCached;
    TargetData* pTarget;
    HealthCalc* pHealth;

    bool& FUN_140adddd0();
};

bool& HiddenCalc::FUN_140adddd0()
{
    if (!bCached)
    {
        bool bHidden;
        if (pTarget->uiCount == 0 && FUN_140ade770(pHealth).bValid && !FUN_140ade770(pHealth).bFlag4)
            bHidden = true;
        else
            bHidden = false;
        bValue = bHidden;
        if (!bCached)
            bCached = true;
    }
    return bValue;
}
}   // namespace f4m_140adddd0

// @f4 0x140adde30
namespace f4m_140adde30 {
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

    CachedByte* FUN_140adde30();
};

uint8_t FUN_140adb050(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adde30()
{
    if (!ready) {
        value = FUN_140adb050(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adde30

// @f4 0x140adde70
namespace f4m_140adde70 {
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

    CachedByte* FUN_140adde70();
};

uint8_t FUN_140adb250(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adde70()
{
    if (!ready) {
        value = FUN_140adb250(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adde70

// @f4 0x140addeb0
namespace f4m_140addeb0 {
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

    CachedByte* FUN_140addeb0();
};

uint8_t FUN_140ada940(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140addeb0()
{
    if (!ready) {
        value = FUN_140ada940(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140addeb0

// @f4 0x140addef0
namespace f4m_140addef0 {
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

    CachedByte* FUN_140addef0();
};

uint8_t FUN_140adb180(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140addef0()
{
    if (!ready) {
        value = FUN_140adb180(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140addef0

// @f4 0x140addf30
namespace f4m_140addf30 {
struct LazyProbe {
    bool cached;      // +0x00
    bool computed;    // +0x01
    void* source08;   // +0x08
    void* source10;   // +0x10
};

struct ProbeA {
    unsigned char pad0[4];
    bool ready;       // +0x04
};

struct ProbeB {
    void* first;      // +0x00
};

ProbeA* FUN_140ade770(void* p);
ProbeB* FUN_140ade990(void* p);

static bool ProbeCheck(LazyProbe* self)
{
    ProbeA* a = FUN_140ade770(self->source08);
    if (a->ready) {
        ProbeB* b = FUN_140ade990(self->source10);
        if (b->first != 0) {
            return true;
        }
    }
    return false;
}

LazyProbe* FUN_140addf30(LazyProbe* self)
{
    if (!self->computed) {
        self->cached = ProbeCheck(self);
        if (!self->computed) {
            self->computed = true;
        }
    }
    return self;
}
}   // namespace f4m_140addf30

// @f4 0x140addf90
namespace f4m_140addf90 {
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

    CachedByte* FUN_140addf90();
};

uint8_t FUN_140adbdd0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140addf90()
{
    if (!ready) {
        value = FUN_140adbdd0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140addf90

// @f4 0x140addfd0
namespace f4m_140addfd0 {
extern "C" void* FUN_140ade860(void* self);
extern "C" uint32_t DAT_1438cce04;

struct Cls_140addfd0 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    void* ptr08;
};

extern "C" Cls_140addfd0* FUN_140addfd0(Cls_140addfd0* self)
{
    if (self->flag1 == 0) {
        void* p = FUN_140ade860(self->ptr08);
        uint8_t result;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 4) != 0
            && *reinterpret_cast<uint32_t*>(FUN_140ade860(self->ptr08)) != DAT_1438cce04) {
            result = 1;
        } else {
            result = 0;
        }
        self->flag0 = result;
        if (self->flag1 == 0) {
            self->flag1 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140addfd0
