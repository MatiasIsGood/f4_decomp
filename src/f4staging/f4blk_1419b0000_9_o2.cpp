// src/f4staging/f4blk_1419b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1419b9160
namespace f4m_1419b9160 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1419b9830(void*, void*, int);
void FUN_1419b98c0(void*, int, int);

void FUN_1419b9160(Object* apArg1, void* apArg2, int apArg3)
{
    FUN_1419b98c0(apArg1, apArg3, apArg3);
    if (apArg3 > 0)
    {
        FUN_1419b9830(apArg1->m0, apArg2, apArg3);
    }
}
}   // namespace f4m_1419b9160

// @f4 0x1419b91b0
namespace f4m_1419b91b0 {
void FUN_1419b91e0(void*);
void FUN_1419b98c0(void*);

void FUN_1419b91b0(void* apArg1)
{
    FUN_1419b98c0(apArg1);
    FUN_1419b91e0(apArg1);
}
}   // namespace f4m_1419b91b0

// @f4 0x1419b91e0
namespace f4m_1419b91e0 {
struct Object_1419b91e0
{
    uint8_t* data;   
    uint32_t size;   
};

void FUN_1419b91e0(Object_1419b91e0* buffer)
{
    uint8_t* begin = buffer->data;
    int count = buffer->size + 3;
    uint8_t* end = begin + ((int64_t)count >> 2) * 16;
    if (begin != end)
    {
        __m128 zero = _mm_setzero_ps();
        do
        {
            _mm_store_ps((float*)begin, zero);
            begin += 16;
        } while (begin != end);
    }
}
}   // namespace f4m_1419b91e0

// @f4 0x1419b9220
namespace f4m_1419b9220 {
class hkVector4f {
public:
    __m128 m_quad;
};
class hkVectorNf {
public:
    void negate();
    hkVector4f* m_elements;   // 00
    int m_size;               // 08
    int m_flags;              // 0c
};

// src: PC_PDB_2019 0x1419b9220
void hkVectorNf::negate() {
    hkVector4f* v = m_elements;
    hkVector4f* end = v + ((m_size + 3) >> 2);
    if (v != end) {
        const __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
        for (; v != end; v++)
            v->m_quad = _mm_xor_ps(v->m_quad, signMask);
    }
}
}   // namespace f4m_1419b9220

// @f4 0x1419b9360
namespace f4m_1419b9360 {
extern "C" void* (__stdcall* DAT_142c175d0)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator;
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    static void* alignedAlloc(hkMemoryAllocator& b, int nbytes, int align);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkVector4f { public: void setZero() { m_quad = _mm_setzero_ps(); } __m128 m_quad; };
class hkVectorNf {
public:
    enum { IS_ALLOCATED = 0x80000000 };
    hkVectorNf(int size);
    hkVector4f* m_elements;   // 00
    int m_size;               // 08
    int m_flags;              // 0c
};

// src: PC_PDB_2019 0x1419b9360
hkVectorNf::hkVectorNf(int size) : m_size(size), m_flags(0) {
    if (size > 0) {
        const int numVecs = (size + 3) >> 2;
        m_elements = static_cast<hkVector4f*>(hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numVecs * static_cast<int>(sizeof(hkVector4f)), 16));
        m_elements[numVecs - 1].setZero();
        m_flags = IS_ALLOCATED;
    }
}
}   // namespace f4m_1419b9360

// @f4 0x1419b9460
namespace f4m_1419b9460 {
struct hkVector4f {
    __m128 m_quad;
};

class hkVectorNf {
public:
    hkVector4f* m_elements;
    int m_size;
    int m_flags;

    hkVectorNf(hkVectorNf const& rhs);
};

extern uint32_t DAT_145b02960;
extern void* DAT_142c175d0;

void* FUN_1414ae960(void* allocator, int size, int alignment);

// src: PC_PDB_2019 0x1419b9460
hkVectorNf::hkVectorNf(hkVectorNf const& rhs)
{
    int size = rhs.m_size;
    m_flags = 0;
    m_size = size;

    int count = rhs.m_size;
    if (count == 0)
        return;

    int chunks = (count + 3) >> 2;

    void* tls = reinterpret_cast<void* (*)(uint32_t)>(DAT_142c175d0)(DAT_145b02960);
    void* allocator = *reinterpret_cast<void**>(static_cast<uint8_t*>(tls) + 0x58);
    hkVector4f* buffer = reinterpret_cast<hkVector4f*>(FUN_1414ae960(allocator, chunks << 4, 0x10));

    m_elements = buffer;

    __m128* src = reinterpret_cast<__m128*>(rhs.m_elements);
    __m128* dst = reinterpret_cast<__m128*>(buffer);
    __m128* end = dst + chunks;

    while (dst != end) {
        __m128 v = *src;
        __m128* cur = dst;
        ++dst;
        *cur = v;
        ++src;
    }

    m_flags = 0x80000000;
}
}   // namespace f4m_1419b9460

// @f4 0x1419b9510
namespace f4m_1419b9510 {
struct DestArray_1419b9510 {
    __m128* data;                 
};

struct SourceArray_1419b9510 {
    __m128* data;                 
    int count;                    
};

void FUN_1419b98c0(DestArray_1419b9510* dest, int count);

void FUN_1419b9510(DestArray_1419b9510* dest, SourceArray_1419b9510* source)
{
    FUN_1419b98c0(dest, source->count);

    __m128* out = dest->data;
    int count = source->count;
    __m128* in = source->data;
    __m128* end = out + ((int64_t)(count + 3) >> 2);

    while (out != end)
    {
        __m128 value = *in;
        __m128* current = out;
        ++out;
        *current = value;
        ++in;
    }
}
}   // namespace f4m_1419b9510

// @f4 0x1419b9580
namespace f4m_1419b9580 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_1419b9580(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  uint64_t value1;
  int64_t value2;

  if ((*(uint32_t *)((int64_t)argument1 + 0xc) & 0x80000000) != 0) {
    value1 = *argument1;
    value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  }
  *argument1 = argument2;
  *(uint32_t *)(argument1 + 1) = argument3;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  return;
}
}   // namespace f4m_1419b9580

// @f4 0x1419b95f0
namespace f4m_1419b95f0 {
extern "C" unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern "C" void* FUN_1414ae960(void* allocator, int bytes, int alignment);

struct TLSData
{
    char gap[0x58];
    void* allocator;
};

struct hkVectorNf
{
    __m128* m_elements;
    int m_size;
    int m_flags;
    void unalias();
};

// src: PC_PDB_2019 0x1419b95f0
void hkVectorNf::unalias()
{
    if (m_flags & 0x80000000)
        return;
    int count = m_size;
    if (count <= 0)
        return;
    int vectors = (count + 3) >> 2;
    __m128* oldElements = m_elements;
    TLSData* tls = (TLSData*)TlsGetValue(DAT_145b02960);
    __m128* fresh = (__m128*)FUN_1414ae960(tls->allocator, vectors << 4, 0x10);
    for (int i = 0; i < vectors; ++i)
        fresh[i] = oldElements[i];
    m_flags |= 0x80000000;
    m_elements = fresh;
}
}   // namespace f4m_1419b95f0

// @f4 0x1419b9690
namespace f4m_1419b9690 {
// src: PC_PDB_2019 0x1419b9690 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
uint64_t FUN_1419b8e10(uint8_t*, uint8_t*, uint64_t);
void FUN_1414ae9c0(uint8_t*, uint8_t*);
void FUN_1419b8b90(uint8_t*, uint8_t*, uint8_t*);
void FUN_1419b8d00(uint8_t*, uint8_t*);
void FUN_1419b8d50(uint8_t*, uint8_t*, uint8_t*);
void FUN_1419b9040(uint8_t*, uint8_t*);

void FUN_1419b9690(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t l28[2];
    uint64_t l18[2];
    uint64_t r0;
    uint32_t t1;
    uint64_t r2;
    FUN_1419b8b90(a3, a1, a0);
    FUN_1419b9040(a3, ((uint8_t*)l28));
    FUN_1419b8b90((uint8_t*)a4, a2, a0);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
    r0 = FUN_1419b8e10(a3, ((uint8_t*)l18), (uint64_t)a4);
    FUN_1419b8d50(((uint8_t*)l28), (uint8_t*)r0, a3);
    FUN_1419b8d00((uint8_t*)a4, ((uint8_t*)l28));
    FUN_1419b9040((uint8_t*)a4, ((uint8_t*)l18));
    if (((*(uint32_t*)((uint8_t*)l28 + 0xc) & 0x80000000u) != 0)) {
        t1 = DAT_145b02960;
        r2 = TlsGetValue(t1);
        FUN_1414ae9c0((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x58), (uint8_t*)*(uint64_t*)((uint8_t*)l28));
    }
}
}   // namespace f4m_1419b9690

// @f4 0x1419b9760
namespace f4m_1419b9760 {
// src: PC_PDB_2019 0x1419b9760 (Havok/Common/Base/Math/Vector/hkVectorNf.cpp)
// hkVectorNf::calcPlaneDistanceSquared: squared distance of p from the plane through planePoint spanned by the
// orthonormal e1, e2 (|u|^2 - (u.e1)^2 - (u.e2)^2 with u = p - planePoint).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

class hkMemoryAllocator;

// src: Havok (hkMemoryRouter, reduced: the heap allocator at +0x58)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    static void alignedFree(hkMemoryAllocator& b, void* p);

    char unk00[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

// src: Havok (hkSimdFloat32: one float broadcast over an SSE register)
class hkSimdFloat32
{
public:
    void setSubMul(const hkSimdFloat32& a, const hkSimdFloat32& b, const hkSimdFloat32& c)
    {
        m_real = _mm_sub_ps(a.m_real, _mm_mul_ps(b.m_real, c.m_real));
    }

    __m128 m_real;
};

class hkVector4f;

// src: PC_PDB_2019 (hkVectorNf)
class hkVectorNf
{
public:
    enum
    {
        IS_ALLOCATED = 0x80000000
    };

    hkVectorNf() : m_elements(0), m_size(0), m_flags(0) {}
    ~hkVectorNf()
    {
        if (m_flags & IS_ALLOCATED)
            hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), m_elements);
    }

    void setSub(const hkVectorNf& a, const hkVectorNf& b);
    hkSimdFloat32 dot(const hkVectorNf& v) const;
    hkSimdFloat32 lengthSquared() const;

    static hkSimdFloat32 calcPlaneDistanceSquared(const hkVectorNf& p, hkVectorNf& e1, hkVectorNf& e2,
                                                  const hkVectorNf& planePoint) throw();

    hkVector4f* m_elements;
    int m_size;
    int m_flags;
};

hkSimdFloat32 hkVectorNf::calcPlaneDistanceSquared(const hkVectorNf& p, hkVectorNf& e1, hkVectorNf& e2,
                                                   const hkVectorNf& planePoint) throw()
{
    hkVectorNf u;
    u.setSub(p, planePoint);

    hkSimdFloat32 t0 = u.dot(e1);
    hkSimdFloat32 t1 = u.dot(e2);

    hkSimdFloat32 distanceSquared;
    distanceSquared.setSubMul(u.lengthSquared(), t0, t0);
    distanceSquared.setSubMul(distanceSquared, t1, t1);
    return distanceSquared;
}
}   // namespace f4m_1419b9760

// @f4 0x1419b9830
namespace f4m_1419b9830 {
struct hkVector4f
{
    __m128 m_quad;
};

extern const int DAT_142de8e00[];     // table of mask indices by (size & 3)
extern const unsigned int DAT_142de8d00[];     // table of 4-float masks

class hkVectorNf
{
public:
    static void _setValues(hkVector4f* dst, const float* v, int size);
};

// src: PC_PDB_2019 0x1419b9830
void hkVectorNf::_setValues(hkVector4f* dst, const float* v, int size)
{
    int numVecs = (size + 3) >> 2;
    hkVector4f* end = dst + numVecs;
    if (((uintptr_t)v & 0xf) == 0)
    {
        for (hkVector4f* p = dst; p != end; ++p, v += 4)
            p->m_quad = _mm_load_ps(v);
    }
    else
    {
        for (hkVector4f* p = dst; p != end; ++p, v += 4)
            p->m_quad = _mm_loadu_ps(v);
    }
    const __m128 mask = *(const __m128*)&DAT_142de8d00[DAT_142de8e00[size & 3] << 2];
    end[-1].m_quad = _mm_and_ps(mask, end[-1].m_quad);
}
}   // namespace f4m_1419b9830

// @f4 0x1419b98c0
namespace f4m_1419b98c0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t FUN_1414ae960(uint64_t, uint32_t, uint64_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_1419b98c0(uint64_t *argument1,int argument2)
{
  int value1;
  int64_t value2;
  uint64_t value3;
  int value4;

  value4 = (argument2 + 3) >> 2;
  value1 = (*(int *)(argument1 + 1) + 3) >> 2;
  if (value1 == value4) {
finish:
    *(int *)(argument1 + 1) = argument2;
    return;
  }
  if ((*(uint32_t *)((int64_t)argument1 + 0xc) & 0x80000000) == 0) {
    if (value4 <= value1) goto finish;
  }
  else {
    if (value1 != 0) {
      value3 = *argument1;
      value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
      FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value3));
      *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
    }
    if (value4 == 0) goto done;
  }
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value3 = FUN_1414ae960((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint32_t)(value4 << 4), (uint64_t)(0x10));
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0x80000000;
  *argument1 = value3;
done:
  *(int *)(argument1 + 1) = argument2;
  return;
}
}   // namespace f4m_1419b98c0

// @f4 0x1419b9980
namespace f4m_1419b9980 {
// Lane-mask bits that keep the first n lanes, indexed by n (0..3).
extern const int DAT_142de8e00[4];
// The 16 lane masks (four 32-bit words each), indexed by their bit pattern.
extern const unsigned int DAT_142de8d00[64];

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkVectorNf
{
protected:
    void _setSize(int size);

    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Resizes to size elements and clears the unused lanes of the last vector.
// src: PC_PDB_2019 0x1419b9980
void hkVectorNf::_setSizeAndZeroLast(int size)
{
    _setSize(size);
    if (size & 3)
    {
        hkVector4f& last = m_elements[((m_size + 3) >> 2) - 1];
        last.m_quad = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&DAT_142de8d00[DAT_142de8e00[size & 3] * 4])), last.m_quad);
    }
}
}   // namespace f4m_1419b9980

// @f4 0x1419b9a00
namespace f4m_1419b9a00 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_1419b9a00(uint64_t *argument1)
{
  uint64_t value1;
  int64_t value2;

  if ((*(uint32_t *)((int64_t)argument1 + 0xc) & 0x80000000) == 0) {
    return;
  }
  value1 = *argument1;
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1419b9a00

// @f4 0x1419b9c60
namespace f4m_1419b9c60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
};


extern unsigned char DAT_142dd0338[];
void FUN_1418baaa0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1419b9c60(Object* apArg1)
{
    apArg1->m0 = DAT_142dd0338;
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = 0;
    FUN_1418baaa0(apArg1);
}
}   // namespace f4m_1419b9c60

// @f4 0x1419b9cd0
namespace f4m_1419b9cd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38; // +0x38
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void FUN_1419b9cd0(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf4(apArg2);
    }
}
}   // namespace f4m_1419b9cd0

// @f4 0x1419b9ec0
namespace f4m_1419b9ec0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1419b9ec0)

struct hkRefObj_1419b9ec0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1419b9ec0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1419b9ec0 {
    const hkRefObj_1419b9ec0* m_pntr;

    void FUN_1419b9ec0(const hkRefPtr_1419b9ec0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1419b9ec0(hkRefPtr_1419b9ec0* a, const hkRefPtr_1419b9ec0& b) {
    a->FUN_1419b9ec0(b);
}
}   // namespace f4m_1419b9ec0

// @f4 0x1419b9f60
namespace f4m_1419b9f60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
    virtual ~hkReferencedObject() {}

    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(numBytes)); }
    static void operator delete(void*, size_t) {}

    unsigned int m_memSizeAndRefCount;
};

template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBlenderGeneratorInternalState : public hkReferencedObject {
public:
    virtual ~hkbBlenderGeneratorInternalState();

    hkArray<unsigned char> m_childrenInternalStates;
    hkArray<short> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
    short m_beginIntervalIndex;
    short m_endIntervalIndex;
    bool m_initSync;
    bool m_doSubtractiveBlend;
};

class hkbBlenderGenerator {
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x1419b9f60
hkReferencedObject* hkbBlenderGenerator::createInternalState() {
    return new hkbBlenderGeneratorInternalState;
}
}   // namespace f4m_1419b9f60

// @f4 0x1419b9fd0
namespace f4m_1419b9fd0 {
typedef uint64_t code_t(...);


extern uint64_t PTR_PTR_14382a4d0;

void FUN_1419b9fd0(int64_t a1,int64_t a2)
{
  int i1;
  uint16_t *pu2;
  int64_t l3;
  uint64_t u4;
  int64_t l5;
  uint16_t *pu6;
  uint32_t u7;
  int h8 [2];
  
  u7 = *(uint32_t *)(a2 + 0x1c) & 0x3fffffff;
  if ((int)u7 < *(int *)(a1 + 0xb8)) {
    if ((int)*(uint32_t *)(a2 + 0x1c) >= 0) {
      (**(code_t **)(PTR_PTR_14382a4d0 + 0x20)) (&PTR_PTR_14382a4d0,*(uint64_t *)(a2 + 0x10),u7 * 2);
    }
    h8[0] = *(int *)(a1 + 0xb8) * 2;
    u4 = (**(code_t **)(PTR_PTR_14382a4d0 + 0x18))(&PTR_PTR_14382a4d0,h8);
    *(uint64_t *)(a2 + 0x10) = u4;
    *(int *)(a2 + 0x1c) = h8[0] / 2;
  }
  i1 = *(int *)(a1 + 0xb8);
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(a2 + 0x10);
  *(int *)(a2 + 0x18) = i1;
  l3 = *(int64_t *)(a1 + 0xb0);
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  u7 = *(uint32_t *)(a2 + 0x2c) & 0x3fffffff;
  if ((int)u7 < *(int *)(a1 + 200)) {
    if ((int)*(uint32_t *)(a2 + 0x2c) >= 0) {
      (**(code_t **)(PTR_PTR_14382a4d0 + 0x20)) (&PTR_PTR_14382a4d0,*(uint64_t *)(a2 + 0x20),u7 * 2);
    }
    h8[0] = *(int *)(a1 + 200) * 2;
    u4 = (**(code_t **)(PTR_PTR_14382a4d0 + 0x18))(&PTR_PTR_14382a4d0,h8);
    *(uint64_t *)(a2 + 0x20) = u4;
    *(int *)(a2 + 0x2c) = h8[0] / 2;
  }
  i1 = *(int *)(a1 + 200);
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(a2 + 0x20);
  *(int *)(a2 + 0x28) = i1;
  l3 = *(int64_t *)(a1 + 0xc0);
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  *(uint32_t *)(a2 + 0x30) = *(uint32_t *)(a1 + 0xd0);
  *(uint32_t *)(a2 + 0x34) = *(uint32_t *)(a1 + 0xd4);
  *(uint16_t *)(a2 + 0x38) = *(uint16_t *)(a1 + 0xd8);
  *(uint16_t *)(a2 + 0x3a) = *(uint16_t *)(a1 + 0xda);
  *(uint8_t *)(a2 + 0x3c) = *(uint8_t *)(a1 + 0xdc);
  *(uint8_t *)(a2 + 0x3d) = *(uint8_t *)(a1 + 0xdd);
  return;
}
}   // namespace f4m_1419b9fd0
