// src/f4staging/f4blk_140ac0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x140ac63e0
namespace f4m_140ac63e0 {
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

    CachedByte* FUN_140ac63e0();
};

uint8_t FUN_140abac90(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac63e0()
{
    if (!ready) {
        value = FUN_140abac90(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac63e0

// @f4 0x140ac6420
namespace f4m_140ac6420 {
// addr: 0x140a9e540
// src: reasoned from disassembly; PC_PDB_2019 0x140a9e540 (cached calculation call operator)

struct BSHandleRefObject_140a9e540 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140a9e540 {
    char pad00[0x20];
    BSHandleRefObject_140a9e540 handleRef;
};

struct NiPointer_140a9e540 {
    TESObjectREFR_140a9e540* m_pObject;
};

struct CachedHandle_140a9e540 {
    uint32_t value;
    bool valid;
    void* source;
};

struct CachedCalc_140a9e540 {
    NiPointer_140a9e540 result;
    bool initialized;
    CachedHandle_140a9e540* cache;
};

uint32_t FUN_140ab8f30(void* source, uint32_t* out) throw();
bool FUN_14000ab60(CachedHandle_140a9e540* handle, NiPointer_140a9e540& out) throw();

CachedCalc_140a9e540* FUN_140ac6420(CachedCalc_140a9e540* self)
{
    if (!self->initialized) {
        CachedHandle_140a9e540* c = self->cache;
        if (!c->valid) {
            uint32_t v;
            FUN_140ab8f30(c->source, &v);
            uint8_t* raw = reinterpret_cast<uint8_t*>(c);
            if (!raw[4]) {
                c->value = v;
                raw[4] = 1;
            } else {
                c->value = v;
            }
        }
        NiPointer_140a9e540 np;
        np.m_pObject = 0;
        FUN_14000ab60(c, np);
        if (self->initialized) {
            TESObjectREFR_140a9e540* old = self->result.m_pObject;
            if (old != np.m_pObject) {
                if (np.m_pObject)
                    _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
                self->result.m_pObject = np.m_pObject;
                if (old) {
                    BSHandleRefObject_140a9e540* r = &old->handleRef;
                    if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
        } else {
            self->result.m_pObject = np.m_pObject;
            if (np.m_pObject)
                _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
            self->result.m_pObject = np.m_pObject;
            self->initialized = true;
        }
        if (np.m_pObject) {
            BSHandleRefObject_140a9e540* r = &np.m_pObject->handleRef;
            if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                r->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140ac6420

// @f4 0x140ac6510
namespace f4m_140ac6510 {
extern "C" void* FUN_140ac6420(void* source);
extern "C" int32_t FUN_140aba8c0(void* global);
extern "C" void* FUN_1412be630(uint32_t value, void* source);

struct LazyCache
{
    uint32_t m_uValue;   // 0x00
    uint8_t m_bReady;    // 0x04
    uint8_t m_auGap05[3];
    void* m_pGlobal;     // 0x08
};

struct SourcePayload
{
    void* m_pField0;  // 0x00
};

struct CachedTarget
{
    void* m_pField0;       // 0x00
    uint8_t m_bReady;      // 0x08
    uint8_t m_auGap09[7];
    LazyCache* m_pCache;   // 0x10
    void* m_pSource;       // 0x18
};

CachedTarget* FUN_140ac6510(CachedTarget* self)
{
    CachedTarget* result;
    if (self->m_bReady)
    {
        result = self;
    }
    else
    {
        SourcePayload* payload = (SourcePayload*)FUN_140ac6420(self->m_pSource);
        void* source = payload->m_pField0;
        LazyCache* cache = self->m_pCache;
        if (!cache->m_bReady)
        {
            cache->m_uValue = FUN_140aba8c0(&cache->m_pGlobal);
            if (!cache->m_bReady)
                cache->m_bReady = 1;
        }
        self->m_pField0 = FUN_1412be630(cache->m_uValue, source);
        if (!self->m_bReady)
            self->m_bReady = 1;
        result = self;
    }
    return result;
}
}   // namespace f4m_140ac6510

// @f4 0x140ac6590
namespace f4m_140ac6590 {
// src: RTTI
struct FlagSource
{
    char pad0[0x43C];
    unsigned int m_uiFlags;  // +0x43C
};

struct CachedSource
{
    FlagSource* m_pValue;    // +0x00
    unsigned char m_bReady;  // +0x08
    char pad09[7];           // +0x09
    void* m_pOwner;          // +0x10
};

struct CachedFlag
{
    unsigned char m_bValue;  // +0x00
    unsigned char m_bReady;  // +0x01
    char pad02[6];           // +0x02
    CachedSource* m_pSource; // +0x08
};

void** FUN_140ac6420(void* owner);
FlagSource* FUN_140154ea0(void* item);

CachedFlag* FUN_140ac6590(CachedFlag* self)
{
    if (!self->m_bReady)
    {
        CachedSource* source = self->m_pSource;
        if (!source->m_bReady)
        {
            source->m_pValue = FUN_140154ea0(*FUN_140ac6420(source->m_pOwner));
            if (!source->m_bReady)
                source->m_bReady = 1;
        }
        self->m_bValue = (unsigned char)((source->m_pValue->m_uiFlags >> 1) & 1);
        if (!self->m_bReady)
            self->m_bReady = 1;
    }
    return self;
}
}   // namespace f4m_140ac6590

// @f4 0x140ac6600
namespace f4m_140ac6600 {
// src: PC_PDB_2019 0x140ac6600
// ---------------------------------------------------------------------------
// Types used by this function (stand-ins at their real sizes and offsets).
// ---------------------------------------------------------------------------

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_Handle;      // 00
};

class TESObjectREFR;

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle const& rhs)
    {
        m_Handle = rhs.m_Handle;
        return *this;
    }

    H m_Handle;             // 00
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace BuildABot
{
    RefHandle QBuildRobot();
}

// A cached calculation: the value is produced on first use and kept afterwards.
struct CachedRefHandle
{
    RefHandle m_Value;      // 00
    bool m_bValid;          // 04

    RefHandle& FUN_140ac6600();
};

RefHandle& CachedRefHandle::FUN_140ac6600()
{
    if (!m_bValid) {
        RefHandle value = BuildABot::QBuildRobot();
        // Re-check the flag: the call may already have filled the cache.
        if (m_bValid)
            m_Value = value;
        else {
            m_Value = value;
            m_bValid = true;
        }
    }
    return m_Value;
}
}   // namespace f4m_140ac6600

// @f4 0x140ac6740
namespace f4m_140ac6740 {
template <class T>
struct Optional
{
	void Assign(const T& a_value)
	{
		if (has) {
			value = a_value;
		} else {
			new (&value) T(a_value);
			has = true;
		}
	}

	T    value;
	bool has;
};

void* FindEntryInType35Collection(void* a_collection);

struct CollectionOwner
{
	uint8_t unk000[0x100];
	void*   collection;  // 100
};

struct OwnerSource
{
	CollectionOwner** FUN_140ac6420();
};

struct LazyHasEntry
{
	const bool& FUN_140ac6740();

	Optional<bool> cache;   // 00
	uint8_t        pad02[6];
	OwnerSource*   source;  // 08
};

const bool& LazyHasEntry::FUN_140ac6740()
{
	if (!cache.has)
		cache.Assign(*source->FUN_140ac6420() && FindEntryInType35Collection((*source->FUN_140ac6420())->collection));
	return cache.value;
}
}   // namespace f4m_140ac6740

// @f4 0x140ac67a0
namespace f4m_140ac67a0 {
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
Object3* FUN_140ac8a30(void*);

Object* FUN_140ac67a0(Object* apArg1)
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
}   // namespace f4m_140ac67a0

// @f4 0x140ac68b0
namespace f4m_140ac68b0 {
class LazySource;
void* const* FUN_140ac8cd0(LazySource* source);  // the slot for the source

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
LazyFlag_1_b_src* FUN_140ac68b0(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, *FUN_140ac8cd0(cache->source) != 0);
    }
    return cache;
}
}   // namespace f4m_140ac68b0

// @f4 0x140ac68f0
namespace f4m_140ac68f0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140ac68f0 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140ac68f0* cache, CachedObject* const& value)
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
CachedLookup_140ac68f0* FUN_140ac68f0(CachedLookup_140ac68f0* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140ac68f0

// @f4 0x140ac6930
namespace f4m_140ac6930 {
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

struct PointerView_300 {
    char unk[0x300];
    void* pointer;  // 300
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
LazyObjectTest* FUN_140ac6930(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, reinterpret_cast<PointerView_300*>(GetCached(cache))->pointer != 0);
    }
    return test;
}
}   // namespace f4m_140ac6930

// @f4 0x140ac69a0
namespace f4m_140ac69a0 {
extern "C" uint8_t FUN_140abaa70(void* self);

struct FUN_140ac69a0_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac69a0_Struct* FUN_140ac69a0(FUN_140ac69a0_Struct* self)
{
    if (self->unk01 == 0) {
        uint8_t result = FUN_140abaa70(self->unk08);
        self->unk00 = result;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac69a0

// @f4 0x140ac69e0
namespace f4m_140ac69e0 {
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

    CachedByte* FUN_140ac69e0();
};

uint8_t FUN_140aba4b0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac69e0()
{
    if (!ready) {
        value = FUN_140aba4b0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac69e0

// @f4 0x140ac6a20
namespace f4m_140ac6a20 {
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

    CachedByte* FUN_140ac6a20();
};

uint8_t FUN_140aba1b0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac6a20()
{
    if (!ready) {
        value = FUN_140aba1b0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6a20

// @f4 0x140ac6b60
namespace f4m_140ac6b60 {
extern "C" void FUN_140abb730(void* source, void* result);
extern "C" void FUN_141b42770(void* self, void* other);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b42850(void* self, void* other);

// The value produced by the resolver.  src: reasoned name
struct ResolvedValue
{
    void* m_pObject;   // 0x00
    bool m_bEngaged;   // 0x08
    uint8_t m_auGap09[7];
};

// The cached optional value.  src: reasoned name
struct Optional
{
    void* m_pObject;      // 0x00
    bool m_bEngaged;      // 0x08
    uint8_t m_auGap09[7];
    bool m_bResolved;     // 0x10
    uint8_t m_auGap11[7];
    void* m_pSource;      // 0x18

    Optional& operator=(const ResolvedValue& other)
    {
        if ((const void*)&other == (const void*)this)
            return *this;

        if (other.m_bEngaged)
        {
            if (m_bEngaged)
            {
                FUN_141b42850(this, (void*)&other);
            }
            else
            {
                FUN_141b42770(this, (void*)&other);
                m_bEngaged = true;
            }
        }
        else if (m_bEngaged)
        {
            FUN_141b427e0(this);
            m_bEngaged = false;
        }

        return *this;
    }
};

// src: reasoned name — resolves the optional once.
Optional* FUN_140ac6b60(Optional* self)
{
    if (self->m_bResolved)
        return self;

    ResolvedValue value;
    FUN_140abb730(self->m_pSource, &value);

    if (self->m_bResolved)
    {
        *self = value;
    }
    else
    {
        self->m_bEngaged = false;
        if (value.m_bEngaged)
        {
            FUN_141b42770(self, &value);
            self->m_bEngaged = true;
        }
        self->m_bResolved = true;
    }

    if (value.m_bEngaged)
        FUN_141b427e0(&value);

    return self;
}
}   // namespace f4m_140ac6b60

// @f4 0x140ac6dc0
namespace f4m_140ac6dc0 {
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

    CachedByte* FUN_140ac6dc0();
};

uint8_t FUN_140abcac0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac6dc0()
{
    if (!ready) {
        value = FUN_140abcac0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6dc0

// @f4 0x140ac6e00
namespace f4m_140ac6e00 {
class LazyWordSource;

uint32_t FUN_140abccb0(LazyWordSource* source);  // computes the value from the source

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
LazySourcedWord* FUN_140ac6e00(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140abccb0(cache->source));
    }
    return cache;
}
}   // namespace f4m_140ac6e00

// @f4 0x140ac6e40
namespace f4m_140ac6e40 {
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

    CachedByte* FUN_140ac6e40();
};

uint8_t FUN_140ab9610(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac6e40()
{
    if (!ready) {
        value = FUN_140ab9610(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6e40

// @f4 0x140ac6e80
namespace f4m_140ac6e80 {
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

    CachedByte* FUN_140ac6e80();
};

uint8_t FUN_140ab9bb0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac6e80()
{
    if (!ready) {
        value = FUN_140ab9bb0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6e80

// @f4 0x140ac6ec0
namespace f4m_140ac6ec0 {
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

    CachedByte* FUN_140ac6ec0();
};

uint8_t FUN_140abada0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac6ec0()
{
    if (!ready) {
        value = FUN_140abada0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6ec0

// @f4 0x140ac6f00
namespace f4m_140ac6f00 {
// The lazy-init worker; lives in another unit.
unsigned int FUN_140abbe90(void* source);

// An entry with a lazily computed value and its initialized flag.
struct TheType {
    unsigned int field00;       // +0x00
    bool field04;               // +0x04
    void* field08;              // +0x08

    TheType* FUN_140ac6f00();
};

// Computes the value on first use (the worker may recursively set the flag), stores it,
// marks the entry initialized unless the recursive path already did, and returns the entry.
TheType* TheType::FUN_140ac6f00() {
    if (field04 == 0) {
        field00 = FUN_140abbe90(field08);
        if (field04 == 0) {
            field04 = 1;
        }
    }
    return this;
}
}   // namespace f4m_140ac6f00

// @f4 0x140ac6f40
namespace f4m_140ac6f40 {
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

    CachedByte* FUN_140ac6f40();
};

uint8_t FUN_140aba9d0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac6f40()
{
    if (!ready) {
        value = FUN_140aba9d0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6f40

// @f4 0x140ac6f80
namespace f4m_140ac6f80 {
struct Lookup_140ac6f80
{
    uint32_t dummy08;
    uint32_t pad04;
    int id;
};

struct Source_140ac6f80
{
    int cachedValue;            // 0x00
    bool cachedValid;           // 0x04
    char pad05[3];
    void* provider;             // 0x08
    const int& Get();
    void Assign(const int& v) { if (cachedValid) cachedValue = v; else { cachedValue = v; cachedValid = true; } }
};

struct Releasable_140ac6f80
{
    virtual void v0();
    virtual void Destroy();
    long refs;                      // 0x08
};

struct Resolved_140ac6f80
{
    char pad00[0x20];
    Releasable_140ac6f80 owner;     // 0x20
};

struct Cache_140ac6f80
{
    Resolved_140ac6f80* value;  // 0x00
    bool valid;                 // 0x08
    char pad09[7];
    Source_140ac6f80* source;   // 0x10
};

Lookup_140ac6f80* FUN_140ac8a30(void* provider);
void FUN_14000ab60(const int& id, Resolved_140ac6f80** result);
inline const int& Source_140ac6f80::Get()
{
    if (!cachedValid)
        Assign(FUN_140ac8a30(provider)->id);
    return cachedValue;
}

static inline void Release_140ac6f80(Resolved_140ac6f80* p)
{
    Releasable_140ac6f80* r = &p->owner;
    if (((_InterlockedExchangeAdd((long*)&r->refs, -1) - 1) & 0x3ff) == 0)
        r->Destroy();
}

Cache_140ac6f80* FUN_140ac6f80(Cache_140ac6f80* self)
{
    if (!self->valid)
    {
        Source_140ac6f80* source = self->source;
        const int& id = source->Get();
        Resolved_140ac6f80* result = 0;
        FUN_14000ab60(id, &result);
        Resolved_140ac6f80* newValue = result;
        if (self->valid)
        {
            Resolved_140ac6f80* old = self->value;
            if (old != newValue)
            {
                if (newValue)
                {
                    _InterlockedIncrement((long*)&newValue->owner.refs);
                    newValue = result;
                }
                self->value = newValue;
                if (old)
                    Release_140ac6f80(old);
            }
        }
        else
        {
            self->value = newValue;
            if (newValue)
            {
                _InterlockedIncrement((long*)&newValue->owner.refs);
                newValue = result;
            }
            self->value = newValue;
            self->valid = true;
        }
        if (result)
            Release_140ac6f80(result);
    }
    return self;
}
}   // namespace f4m_140ac6f80
