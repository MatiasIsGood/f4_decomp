// src/f4staging/f4blk_141f10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141f16430
namespace f4m_141f16430 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void FUN_141f21140(void*, void*, void*);

void FUN_141f16430(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    FUN_141f21140(apArg1, apArg2, apArg3);
    FUN_141f21140(&apArg1->m10, &apArg2->m10, &apArg3->m10);
    FUN_141f21140(&apArg1->m20, &apArg2->m20, &apArg3->m20);
}
}   // namespace f4m_141f16430

// @f4 0x141f16480
namespace f4m_141f16480 {
// The low 32 bits of each 64-bit lane.
static inline __m128i lowHalves(__m128i v)
{
    return _mm_srli_epi64(_mm_slli_epi64(v, 32), 32);
}

// Full 128-bit products of the unsigned 64-bit lanes 1 and 3 of origA and origB: lane 3 goes to zw, lane 1 to xy,
// each as (high, low).
// hkInt64Vector4::setUnsignedMul_128<2> (PC_PDB_2019): hkInt64Vector4 is only declared in the shared header, so the
// vectors are taken as their hkQuadUlong storage.
void FUN_141f16480(hkQuadUlong* result, const hkQuadUlong& origA, const hkQuadUlong& origB)
{
    const __m128i a = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origA.zw), _mm_castsi128_pd(origA.xy)));
    const __m128i b = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origB.zw), _mm_castsi128_pd(origB.xy)));

    const __m128i ll = _mm_mul_epu32(b, a);
    const __m128i aHi = _mm_srli_epi64(a, 32);
    const __m128i bHi = _mm_srli_epi64(b, 32);
    const __m128i hh = _mm_mul_epu32(bHi, aHi);
    const __m128i hl = _mm_mul_epu32(aHi, b);
    const __m128i lh = _mm_mul_epu32(bHi, a);

    const __m128i mid = _mm_add_epi64(_mm_add_epi64(lowHalves(lh), lowHalves(hl)), _mm_srli_epi64(ll, 32));
    const __m128i high = _mm_add_epi64(_mm_add_epi64(_mm_add_epi64(hh, _mm_srli_epi64(hl, 32)), _mm_srli_epi64(lh, 32)),
                                       _mm_srli_epi64(mid, 32));
    const __m128i low = _mm_or_si128(lowHalves(ll), _mm_slli_epi64(mid, 32));

    result->xy = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0xee));
    result->zw = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0x44));
}
}   // namespace f4m_141f16480

// @f4 0x141f16620
namespace f4m_141f16620 {
extern void FUN_141f1ff10(uint64_t, uint64_t, uint64_t);
extern void FUN_141f21140(uint64_t, uint64_t, uint64_t);

void FUN_141f16620(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint8_t buffer48 [16];
  uint8_t buffer38 [16];
  uint8_t buffer28 [32];

  FUN_141f1ff10((uint64_t)(buffer48), (uint64_t)(argument2), (uint64_t)(*argument3));
  FUN_141f1ff10((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(argument3[1]));
  FUN_141f1ff10((uint64_t)(buffer28), (uint64_t)(argument2), (uint64_t)(argument3[2]));
  FUN_141f21140((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(buffer48));
  FUN_141f21140((uint64_t)(argument1 + 0x10), (uint64_t)(argument1 + 0x10), (uint64_t)(buffer38));
  FUN_141f21140((uint64_t)(argument1 + 0x20), (uint64_t)(argument1 + 0x20), (uint64_t)(buffer28));
  return;
}
}   // namespace f4m_141f16620

// @f4 0x141f166e0
namespace f4m_141f166e0 {
class Allocator;
struct HashSlot_141f17e60;
struct HashTable_141f17e60;

struct Scratch_141f166e0
{
    __m128i* data;                    
    int count;                        
    union {
        uint32_t initFlags;           
        int flags;                    
    };
    __m128i unk10;                    
    void* unk20;                      
};

extern __m128i DAT_142ea1ad0;
extern __m128i DAT_142ea1b10;
extern Allocator DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141f17e60*,void*,HashTable_141f17e60*,int,int);

Scratch_141f166e0* FUN_141f166e0(Scratch_141f166e0* scratch)
{
    uint32_t local;
    __m128i initialValue = DAT_142ea1ad0;
    scratch->initFlags = 0x80000000;
    (&scratch->data)[0] = 0;
    scratch->count = 0;
    scratch->unk20 = 0;
    __m128i pattern = DAT_142ea1b10;
    scratch->unk10 = initialValue;

    int masked = scratch->flags & 0x3fffffff;
    if (masked < 0x1000)
    {
        int doubled = masked + masked;
        int capacity = doubled > 0x1000 ? doubled : 0x1000;
        FUN_1414d7140((HashSlot_141f17e60*)&local, reinterpret_cast<uint8_t*>(&DAT_14382a4d0), (HashTable_141f17e60*)scratch, capacity, 16);
    }

    int index = scratch->count;
    int remaining = 0x1000 - index;
    __m128i* p = scratch->data + index;
    int64_t n = remaining;
    if (remaining > 0)
    {
        do
        {
            if (p)
                *p = pattern;
            ++p;
            --n;
        } while (n != 0);
    }
    scratch->count = 0x1000;
    return scratch;
}
}   // namespace f4m_141f166e0

// @f4 0x141f167c0
namespace f4m_141f167c0 {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator DAT_14382a4d0;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141f167c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141f167c0 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141f167c0& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141f167c0* FUN_141f167c0(ItemArray_141f167c0* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141f167c0::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141f167c0::Allocate(*reinterpret_cast<BufferHeap_141f167c0*>(&DAT_14382a4d0), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141f167c0::kNotOwned);
    return array;
}
}   // namespace f4m_141f167c0

// @f4 0x141f16a60
namespace f4m_141f16a60 {
// src: PC_PDB_2019 0x141f16a60
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* FUN_141f16a60(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace f4m_141f16a60

// @f4 0x141f16ac0
namespace f4m_141f16ac0 {
// src: PC_PDB_2019 0x141f16ac0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* FUN_141f16ac0(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace f4m_141f16ac0

// @f4 0x141f16b20
namespace f4m_141f16b20 {
// src: PC_PDB_2019 0x141f16b20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* FUN_141f16b20(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace f4m_141f16b20

// @f4 0x141f16ef0
namespace f4m_141f16ef0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141f16ef0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f16ef0

// @f4 0x141f16f50
namespace f4m_141f16f50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16f50)

struct hkMemoryAllocator_141f16f50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f16f50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f16f50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f16f50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f16f50<Elem_141f16f50>;
}   // namespace f4m_141f16f50

// @f4 0x141f16fb0
namespace f4m_141f16fb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16fb0)

struct hkMemoryAllocator_141f16fb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f16fb0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141f16fb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f16fb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f16fb0<Elem_141f16fb0>;
}   // namespace f4m_141f16fb0
