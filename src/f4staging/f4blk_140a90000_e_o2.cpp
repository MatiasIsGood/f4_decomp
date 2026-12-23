// src/f4staging/f4blk_140a90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <atomic>

// @f4 0x140a9e350
namespace f4m_140a9e350 {
uint64_t FUN_140a9e8b0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140a9e350(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult1 = FUN_140a9e8b0(value2, arg2, arg3, arg4);
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0xe0);
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6 + 0x1a);
        *reinterpret_cast<uint32_t*>(arg1) = static_cast<uint32_t>(value7);
        if (!(value4 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = 1;
            return arg1;
        }
        return arg1;
    }
    return arg1;
}
}   // namespace f4m_140a9e350

// @f4 0x140a9e3a0
namespace f4m_140a9e3a0 {
// _lambda_0bc2ddeec78ea1263cd251be689ab170_: computes the value (its type has no name in C++).
struct Calculation0bc2ddeec78ea1263cd251be689ab170 {
    void* owner;  // the captured object

    // _lambda_0bc2ddeec78ea1263cd251be689ab170_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a93ce0();
};

// BSTCachedCalculation<_lambda_0bc2ddeec78ea1263cd251be689ab170_>: a value computed on first use.
struct CachedCalculation0bc2ddeec78ea1263cd251be689ab170 {
    bool value;
    bool cached;
    Calculation0bc2ddeec78ea1263cd251be689ab170 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a9e3a0();
};

// Computes the value the first time and returns it.
bool& CachedCalculation0bc2ddeec78ea1263cd251be689ab170::FUN_140a9e3a0()
{
    if (!cached) {
        value = calculation.FUN_140a93ce0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9e3a0

// @f4 0x140a9e410
namespace f4m_140a9e410 {
// addr: 0x140a9e410
// src: reasoned, PC_PDB_2019 0x140a9e410
// BSTCachedCalculation<lambda>::operator() from HUDQuickContainerDataModel.

struct BSHandleRefObject_140a9e410 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140a9e410 {
    char pad00[0x20];
    BSHandleRefObject_140a9e410 handleRef;
};

struct NiPointer_140a9e410 {
    TESObjectREFR_140a9e410* m_pObject;

    NiPointer_140a9e410() throw() : m_pObject(0) {}
    NiPointer_140a9e410(const NiPointer_140a9e410& a_rhs) throw() : m_pObject(a_rhs.m_pObject) {
        if (a_rhs.m_pObject) {
            _InterlockedIncrement(&a_rhs.m_pObject->handleRef.m_uiRefCount);
        }
        m_pObject = a_rhs.m_pObject;
    }
    ~NiPointer_140a9e410() throw() {
        if (m_pObject) {
            BSHandleRefObject_140a9e410* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    NiPointer_140a9e410& operator=(const NiPointer_140a9e410& a_rhs) throw() {
        if (m_pObject != a_rhs.m_pObject) {
            TESObjectREFR_140a9e410* old = m_pObject;
            if (a_rhs.m_pObject) {
                _InterlockedIncrement(&a_rhs.m_pObject->handleRef.m_uiRefCount);
            }
            m_pObject = a_rhs.m_pObject;
            if (old) {
                BSHandleRefObject_140a9e410* ref = &old->handleRef;
                if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                    ref->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct Source_140a9e410 {
    char pad00[0x88];
    uint32_t handle;
};

Source_140a9e410* FUN_140a9f040(void* a_source);

struct HandleCalc_140a9e410 {
    uint32_t value;
    bool cached;
    void* source;

    uint32_t& operator()() {
        if (!cached) {
            const uint32_t& result = FUN_140a9f040(source)->handle;
            if (cached) {
                value = result;
            } else {
                new (&value) uint32_t(result);
                cached = true;
            }
        }
        return value;
    }
};

bool FUN_14000ab60(const uint32_t& a_handle, NiPointer_140a9e410& a_out) throw();

struct RefCalc_140a9e410 {
    NiPointer_140a9e410 value;
    bool cached;
    HandleCalc_140a9e410* source;

    NiPointer_140a9e410& FUN_140a9e410();
};

NiPointer_140a9e410& RefCalc_140a9e410::FUN_140a9e410()
{
    if (!cached) {
        const uint32_t& handle = (*source)();
        NiPointer_140a9e410 result;
        FUN_14000ab60(handle, result);
        if (cached) {
            value = result;
        } else {
            new (&value) NiPointer_140a9e410(result);
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9e410

// @f4 0x140a9e500
namespace f4m_140a9e500 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x8c.
struct CacheRecord_8c {
    char unk00[0x8c];
    uint32_t field;  // 8c
};

CacheRecord_8c* FUN_140a9f040(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_8c {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_8c* cache, const uint32_t& value)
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
CachedFieldU32_8c* FUN_140a9e500(CachedFieldU32_8c* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a9f040(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140a9e500

// @f4 0x140a9e540
namespace f4m_140a9e540 {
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

uint32_t FUN_140a93640(void* source, uint32_t* out) throw();
bool FUN_14000ab60(CachedHandle_140a9e540* handle, NiPointer_140a9e540& out) throw();

CachedCalc_140a9e540* FUN_140a9e540(CachedCalc_140a9e540* self)
{
    if (!self->initialized) {
        CachedHandle_140a9e540* c = self->cache;
        if (!c->valid) {
            uint32_t v;
            FUN_140a93640(c->source, &v);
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
}   // namespace f4m_140a9e540

// @f4 0x140a9e650
namespace f4m_140a9e650 {
extern "C" void* FUN_140a9e540(void* self);
extern "C" void* FUN_140480070(void* self);
extern "C" void* FUN_14047fee0(void* self);

struct Cls_140a9e650 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[6];
    void* unk08;
};

extern "C" Cls_140a9e650* FUN_140a9e650(Cls_140a9e650* self)
{
    if (self->unk01 == 0) {
        void* p = FUN_140a9e540(self->unk08);
        void* rdi = *static_cast<void**>(p);
        void* rax = FUN_140480070(rdi);
        if (rax != nullptr) {
            rax = FUN_140480070(rdi);
            rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x18);
        } else {
            rax = FUN_14047fee0(rdi);
        }
        uint8_t al;
        if (rax != nullptr && (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x10) & 1) != 0) {
            al = 1;
        } else {
            al = 0;
        }
        self->unk00 = al;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9e650

// @f4 0x140a9e6d0
namespace f4m_140a9e6d0 {
// _lambda_1da150df81d4fdeeaf99c21bc593b428_: computes the value (its type has no name in C++).
struct Calculation1da150df81d4fdeeaf99c21bc593b428 {
    void* owner;  // the captured object

    // _lambda_1da150df81d4fdeeaf99c21bc593b428_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a957a0();
};

// BSTCachedCalculation<_lambda_1da150df81d4fdeeaf99c21bc593b428_>: a value computed on first use.
struct CachedCalculation1da150df81d4fdeeaf99c21bc593b428 {
    bool value;
    bool cached;
    Calculation1da150df81d4fdeeaf99c21bc593b428 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a9e6d0();
};

// Computes the value the first time and returns it.
bool& CachedCalculation1da150df81d4fdeeaf99c21bc593b428::FUN_140a9e6d0()
{
    if (!cached) {
        value = calculation.FUN_140a957a0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9e6d0

// @f4 0x140a9e710
namespace f4m_140a9e710 {
uint64_t FUN_14204c270();
uint64_t FUN_142042160(uint64_t, uint64_t);

extern uint64_t DAT_1458d0898;

uint64_t FUN_140a9e710(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = DAT_1458d0898;
        const uint64_t callResult271 = FUN_14204c270();
        const uint64_t callResult381 = FUN_142042160(value201, callResult271);
        const uint8_t value431 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(callResult381);
        if (!(value431 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140a9e710

// @f4 0x140a9e760
namespace f4m_140a9e760 {
class CachedByteKey;

uint8_t FUN_140a946c0(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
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
LookupCachedByteV* FUN_140a9e760(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, FUN_140a946c0(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9e760

// @f4 0x140a9e7a0
namespace f4m_140a9e7a0 {
extern void** FUN_140a9e540(void* holder);
extern bool FUN_14047c9a0(void* item);

struct LazyResult {
    bool value;
    bool computed;
    uint8_t reserved02[6];
    void* source;
};

LazyResult* FUN_140a9e7a0(LazyResult* self) {
    if (!self->computed) {
        bool result;
        if (*FUN_140a9e540(self->source) != nullptr && FUN_14047c9a0(*FUN_140a9e540(self->source))) {
            result = true;
        } else {
            result = false;
        }
        self->value = result;
        if (!self->computed) {
            self->computed = true;
        }
    }
    return self;
}
}   // namespace f4m_140a9e7a0

// @f4 0x140a9e800
namespace f4m_140a9e800 {
// src: reasoned name. The object asked (virtual slot 192).
class FlagSource192 {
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
    virtual bool GetFlag(bool option);  // C0 (reasoned name)
};

// src: reasoned name. A bool computed on first use.
struct LazyFlagSrc {
    bool value;    // 00
    bool present;  // 01
    char unk02[6];
    FlagSource192** source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlagSrc* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Asks the source (with the option set) the first time
// and returns the cache.
LazyFlagSrc* FUN_140a9e800(LazyFlagSrc* cache)
{
    if (!cache->present) {
        AssignCached(cache, (*cache->source)->GetFlag(true));
    }
    return cache;
}
}   // namespace f4m_140a9e800

// @f4 0x140a9e840
namespace f4m_140a9e840 {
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

    CachedByte* FUN_140a9e840();
};

uint8_t FUN_140a94000(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9e840()
{
    if (!ready) {
        value = FUN_140a94000(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9e840

// @f4 0x140a9e8b0
namespace f4m_140a9e8b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object3* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void FUN_14000ab60(void*, void*);

Object* FUN_140a9e8b0(Object* apArg1)
{
    Object2* tmp;
    void* value;
    void* result;
    Object3* value4;
    void* value3;
    Object4* sub;
    long result2;
    void* result3;
    Object5* sub2;
    if (apArg1->m8 == 0)
    {
        value = apArg1->m10;
        tmp = 0;
        FUN_14000ab60(value, &tmp);
        result = (void*)0;
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_94;
            }
            value4 = apArg1->m0;
            if (tmp != 0)
            {
                value3 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value4 = (Object3*)value3;
            }
            apArg1->m0 = (Object3*)tmp;
            if (value4 == 0)
            {
                goto L_94;
            }
            sub = (Object4*)&value4->m20;
            result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result2 - 1) & 0x3ff) == 0)
            {
                result3 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object3*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object3*)tmp;
            apArg1->m8 = 1;
        }
L_94:
        if (tmp != 0)
        {
            sub2 = (Object5*)&tmp->m20;
            if (((_InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1) & 0x3ff) == 0)
            {
                sub2->vf1();
            }
        }
    }
    return apArg1;
}
}   // namespace f4m_140a9e8b0

// @f4 0x140a9e980
namespace f4m_140a9e980 {
class CachedByteKey;

uint8_t FUN_140a945f0(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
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
LookupCachedByteV* FUN_140a9e980(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, FUN_140a945f0(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9e980

// @f4 0x140a9e9c0
namespace f4m_140a9e9c0 {
// addr: 0x140a9e9c0
// src: reasoned from PC_PDB_2019 0x140a9e9c0
// BSTCachedCalculation<<lambda_547025661f76f7e43c054b6dfb7c0651> >::operator()

extern "C" bool FUN_140a949d0(void* self);

struct NestedCalc_140a9e9c0 {
    bool value;
    bool calculated;
    char pad[6];
    char lambda;
};

struct OwnerData_140a9e9c0 {
    char pad[0x280];
    bool flag;
};

struct CachedCalc_140a9e9c0 {
    bool value;
    bool calculated;
    char pad[6];
    OwnerData_140a9e9c0* owner;
    NestedCalc_140a9e9c0* nested;
};

bool& FUN_140a9e9c0(CachedCalc_140a9e9c0* self) {
    if (!self->calculated) {
        // inlined nested cached calculation: compute once, then read its value
        NestedCalc_140a9e9c0* n;
        bool result = self->owner->flag
            || (n = self->nested,
                n->calculated
                    || (n->value = FUN_140a949d0(&n->lambda),
                        n->calculated || (n->calculated = true)),
                n->value);
        self->value = result;
        if (!self->calculated)
            self->calculated = true;
    }
    return self->value;
}
}   // namespace f4m_140a9e9c0

// @f4 0x140a9ea30
namespace f4m_140a9ea30 {
// FUN_140a9ea30: BSTCachedCalculation<lambda>::operator() (PDB 1.10.155)

struct TESObjectREFR {
    bool IsActivationBlocked() const;
};
struct ActivationSource {};
struct RefrResult {
    TESObjectREFR* refr;
};
RefrResult* FUN_140a9e8b0(ActivationSource* source);

struct InnerSource {};
struct InnerCached {
    bool value;
    bool cached;
    char reserved[6];
    InnerSource source;
};
bool FUN_140a95090(InnerSource* source);

struct OuterCached {
    bool value;
    bool cached;
    char reserved[6];
    ActivationSource* source;
    InnerCached* inner;
};

OuterCached* FUN_140a9ea30(OuterCached* self) {
    if (self->cached)
        goto done;

    bool result;
    if (FUN_140a9e8b0(self->source)->refr->IsActivationBlocked()) {
        InnerCached* inner = self->inner;
        if (!inner->cached) {
            inner->value = FUN_140a95090(&inner->source);
            if (!inner->cached)
                inner->cached = true;
        }
        if (inner->value != 0)
            goto set_false;
        result = true;
    } else {
    set_false:
        result = false;
    }

    self->value = result;
    if (!self->cached)
        self->cached = true;

done:
    return self;
}
}   // namespace f4m_140a9ea30

// @f4 0x140a9eab0
namespace f4m_140a9eab0 {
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

    CachedByte* FUN_140a9eab0();
};

uint8_t FUN_140a95380(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9eab0()
{
    if (!ready) {
        value = FUN_140a95380(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9eab0

// @f4 0x140a9eaf0
namespace f4m_140a9eaf0 {
extern "C" void* FUN_140a9e8b0(void* self);
extern "C" void* FUN_1404011f0(void* self);

struct FUN_140a9eaf0_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    uint64_t unk08;
};

extern "C" FUN_140a9eaf0_Struct* FUN_140a9eaf0(FUN_140a9eaf0_Struct* self)
{
    if (self->unk01 == 0) {
        void* p = FUN_140a9e8b0(reinterpret_cast<void*>(self->unk08));
        void* r = FUN_1404011f0(*reinterpret_cast<void**>(p));
        self->unk00 = (r != nullptr) ? 1 : 0;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9eaf0

// @f4 0x140a9eb40
namespace f4m_140a9eb40 {
class CachedByteKey;

uint8_t FUN_140a948f0(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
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
LookupCachedByteV* FUN_140a9eb40(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, FUN_140a948f0(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9eb40

// @f4 0x140a9eb80
namespace f4m_140a9eb80 {
extern "C" void* DAT_1458d0ac8;
extern "C" uint8_t FUN_14204cd20(void* self, void* ptr, uint32_t flag);

struct Cls_140a9eb80 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[6];
    void* unk08;
};

extern "C" Cls_140a9eb80* FUN_140a9eb80(Cls_140a9eb80* self)
{
    if (self->unk01 == 0) {
        void* p = static_cast<uint8_t*>(self->unk08) + 0x250;
        self->unk00 = FUN_14204cd20(DAT_1458d0ac8, p, 1);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9eb80

// @f4 0x140a9ebf0
namespace f4m_140a9ebf0 {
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

    CachedByte* FUN_140a9ebf0();
};

uint8_t FUN_140a93930(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9ebf0()
{
    if (!ready) {
        value = FUN_140a93930(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ebf0

// @f4 0x140a9ec30
namespace f4m_140a9ec30 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t FUN_140a94850(CacheKey* key);  // computes the value for the key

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
CachedWord* FUN_140a9ec30(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a94850(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9ec30

// @f4 0x140a9ec70
namespace f4m_140a9ec70 {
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

    CachedByte* FUN_140a9ec70();
};

uint8_t FUN_140a94240(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9ec70()
{
    if (!ready) {
        value = FUN_140a94240(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ec70

// @f4 0x140a9ecb0
namespace f4m_140a9ecb0 {
class LazySource;
void* const* FUN_140a9e8b0(LazySource* source);  // the slot for the source
bool FUN_14047c9a0(void* object);  // the test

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
LazyFlag_1_b_src* FUN_140a9ecb0(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_14047c9a0(*FUN_140a9e8b0(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140a9ecb0

// @f4 0x140a9ecf0
namespace f4m_140a9ecf0 {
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

    CachedByte* FUN_140a9ecf0();
};

uint8_t FUN_140a93e90(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9ecf0()
{
    if (!ready) {
        value = FUN_140a93e90(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ecf0

// @f4 0x140a9ed30
namespace f4m_140a9ed30 {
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

    CachedByte* FUN_140a9ed30();
};

uint8_t FUN_140a93d70(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9ed30()
{
    if (!ready) {
        value = FUN_140a93d70(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ed30

// @f4 0x140a9ed70
namespace f4m_140a9ed70 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140a9ed70 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140a9e540(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_14040b760(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140a9ed70* cache, CachedObject* const& value)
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
CachedLookup_140a9ed70* FUN_140a9ed70(CachedLookup_140a9ed70* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_14040b760(*FUN_140a9e540(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140a9ed70

// @f4 0x140a9edb0
namespace f4m_140a9edb0 {
extern "C" void* FUN_140a9e8b0(void* self);
extern "C" uint8_t FUN_14008ef30(void* self);

struct FUN_140a9edb0_Struct
{
    uint8_t unk00;
    uint8_t unk01;
    uint64_t unk08;
};

extern "C" FUN_140a9edb0_Struct* FUN_140a9edb0(FUN_140a9edb0_Struct* self)
{
    if (self->unk01 == 0)
    {
        void* p = FUN_140a9e8b0(reinterpret_cast<void*>(self->unk08));
        void* q = *reinterpret_cast<void**>(p);
        void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x100);
        uint8_t result = FUN_14008ef30(r);
        self->unk00 = result;
        if (self->unk01 == 0)
        {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9edb0

// @f4 0x140a9ee00
namespace f4m_140a9ee00 {
// addr: 0x140a9ee00
// src: reasoned, PC_PDB_2019 0x140a9ee00
// BSTCachedCalculation<lambda>::operator() from HUDQuickContainerDataModel.

struct Container_140a9ee00;
Container_140a9ee00** FUN_140a9e540(void* a_source);

struct ContainerScanFunctor_140a9ee00
{
    ContainerScanFunctor_140a9ee00(Container_140a9ee00* a_container, bool& a_result) : container(a_container), result(&a_result) {}
    Container_140a9ee00* container;
    bool* result;
};

struct ItemList_140a9ee00
{
    void FUN_140a98470(const ContainerScanFunctor_140a9ee00& a_functor);
};

struct Container_140a9ee00
{
    char pad[0x100];
    ItemList_140a9ee00* list;   // 100
};

struct CachedQuickContainerCalc_140a9ee00
{
    bool value;     // 00
    bool cached;    // 01
    char pad02[0xE];
    void* source;   // 10

    // operator()
    bool& FUN_140a9ee00();
};

inline bool HasQuickItems(Container_140a9ee00* a_container)
{
    bool found = false;
    a_container->list->FUN_140a98470(ContainerScanFunctor_140a9ee00(a_container, found));
    return found;
}

bool& CachedQuickContainerCalc_140a9ee00::FUN_140a9ee00()
{
    if (!cached) {
        value = HasQuickItems(*FUN_140a9e540(source));
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9ee00

// @f4 0x140a9ee70
namespace f4m_140a9ee70 {
extern "C" void* FUN_140a9e540(void* self);
extern "C" int FUN_140a91cd0(void* self, void* key);

extern "C" void* FUN_140a9ee70(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[4] == 0) {
        void* result = FUN_140a9e540(*reinterpret_cast<void**>(p + 0x10));
        int value = FUN_140a91cd0(*reinterpret_cast<void**>(p + 8), *reinterpret_cast<void**>(result));
        *reinterpret_cast<int*>(p) = value;
        if (p[4] == 0) {
            p[4] = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9ee70

// @f4 0x140a9eec0
namespace f4m_140a9eec0 {
extern "C" uint32_t FUN_140a93760(void* self, uint32_t* out);

struct Cls_140a9eec0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls_140a9eec0* FUN_140a9eec0(Cls_140a9eec0* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        FUN_140a93760(self->unk08, &val);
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
}   // namespace f4m_140a9eec0

// @f4 0x140a9ef30
namespace f4m_140a9ef30 {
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

    CachedByte* FUN_140a9ef30();
};

uint8_t FUN_140a939e0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9ef30()
{
    if (!ready) {
        value = FUN_140a939e0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ef30

// @f4 0x140a9ef70
namespace f4m_140a9ef70 {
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

    CachedByte* FUN_140a9ef70();
};

uint8_t FUN_140a93bd0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9ef70()
{
    if (!ready) {
        value = FUN_140a93bd0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ef70

// @f4 0x140a9efb0
namespace f4m_140a9efb0 {
struct FixedName
{
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

struct NameSource;

const FixedName& FUN_140a9e1a0(NameSource* source);

// Value plus an engaged flag: assignment overwrites an engaged value, otherwise constructs it and sets the flag.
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

// Name fetched from its source on first use and kept.
struct CachedName
{
    Optional<const char*> name;
    NameSource* source;

    CachedName* FUN_140a9efb0();
};

CachedName* CachedName::FUN_140a9efb0()
{
    if (!name.engaged)
        name = FUN_140a9e1a0(source).c_str();
    return this;
}
}   // namespace f4m_140a9efb0
