// src/f4staging/f4blk_142030000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1420372d0
namespace f4m_1420372d0 {
// src: PC_PDB_2019 0x1420372d0

extern "C" __m128i FUN_1420372d0(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}
}   // namespace f4m_1420372d0

// @f4 0x142037ad0
namespace f4m_142037ad0 {
typedef uint64_t code_t(...);
typedef void *LPVOID;

extern int DAT_145b02960;
extern uint64_t PTR_FUN_142e62670;
extern uint64_t PTR_FUN_142eae028;
extern "C" __declspec(dllimport) uint64_t TlsGetValue(...);
uint64_t * FUN_141f062d0(uint64_t *a1,int64_t a2,int32_t a3,int64_t a4);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = ((1 + oldVal) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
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

uint64_t * FUN_142037ad0(uint64_t *a1,int64_t a2)
{

  int64_t *pl2;
  LPVOID pv3;
  int64_t l4;
  int64_t *pl5;


  
  l4 = *(int64_t *)(a2 + 0x10);
  *(uint32_t *)(1 + a1) = 0xffff0001;
  *a1 = (uint64_t)(&PTR_FUN_142e62670);
  if ((l4 != 0)) {
    HkAddReference(((void *)l4));
  }
  a1[2] = l4;
  pl5 = (int64_t *)0x0;
  *a1 = (uint64_t)(&PTR_FUN_142eae028);
  *(3 + a1) = 0;
  HkAddReference((void *)a2);
  a1[4] = a2;
  pv3 = (LPVOID)(TlsGetValue(DAT_145b02960));
  l4 = (**(code_t **)(**(int64_t **)(0x58 + (int64_t)pv3) + 8)) (*(int64_t **)((int64_t)pv3 + 0x58),0x30);
  if (l4 != 0) {
    pl5 = (int64_t *)FUN_141f062d0((uint64_t *)(l4),0,0,0);
  }
  pl2 = (int64_t *)a1[3];
  if (((pl2 != (int64_t *)0x0) && (pl2 != pl5))) {
    HkRemoveReference((void *)pl2);
  }
  a1[3] = (uint64_t)(pl5);
  return a1;
}
}   // namespace f4m_142037ad0

// @f4 0x142037c00
namespace f4m_142037c00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_142037c00(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_142037c00

// @f4 0x142037c50
namespace f4m_142037c50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_142037c50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_142037c50

// @f4 0x142037ca0
namespace f4m_142037ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ff0770(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_142037ca0(hkObj* self, uint32_t flags) {
    FUN_141ff0770(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_142037ca0

// @f4 0x142037d00
namespace f4m_142037d00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ff0770(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_142037d00(hkObj* self, uint32_t flags) {
    FUN_141ff0770(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_142037d00
