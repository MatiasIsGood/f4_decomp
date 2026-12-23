// src/f4staging/f4blk_1418f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418f2130
namespace f4m_1418f2130 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t DAT_145b02960;

struct JobQueueEntry
{
    uint8_t unknown000[0x10];
};

struct Queue
{
    JobQueueEntry* entries;
    uint32_t count;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t bytes);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void FUN_1418f2130(Queue* queue)
{
    uint32_t count = queue->count;
    if (count != 0)
    {
        JobQueueEntry* entries = queue->entries;
        ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
        uint32_t bytes = count << 8;
        Allocator* allocator = data->allocator;
        allocator->unknown010(entries, bytes);
    }
}
}   // namespace f4m_1418f2130

// @f4 0x1418f2170
namespace f4m_1418f2170 {
class hkJobQueue
{
public:
    struct __declspec(align(16)) JobQueueEntry
    {
        unsigned char m_jobData[256];
    };
};

template <class T>
class hkQueue
{
public:
    void setCapacity(int capacity);

private:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

// Copies bytes; the byte count is a 32-bit parameter.
extern "C" void FUN_1416550a0(void* destination, const void* source, int numBytes);

// src: PC_PDB_2019 0x1418f2170
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::setCapacity(int capacity)
{
    if (m_capacity >= capacity)
        return;

    const int doubledCapacity = m_capacity * 2;
    capacity = doubledCapacity >= capacity ? doubledCapacity : capacity;

    const int entryBytes = sizeof(hkJobQueue::JobQueueEntry);
    hkJobQueue::JobQueueEntry* data = static_cast<hkJobQueue::JobQueueEntry*>(
        hkMemoryRouter::getInstance().heap().blockAlloc(capacity * entryBytes));
    if (data && m_data)
    {
        if (m_size)
        {
            const int tail = m_tail;
            const int head = m_head;
            if (tail <= head)
            {
                const int firstRun = m_capacity - head;
                FUN_1416550a0(data, m_data + head, firstRun * entryBytes);
                FUN_1416550a0(data + firstRun, m_data, tail * entryBytes);
            }
            else
            {
                FUN_1416550a0(data, m_data + head, m_size * entryBytes);
            }
        }
        m_head = 0;
        m_tail = m_size;
    }
    const int oldCapacity = m_capacity;
    if (oldCapacity)
    {
        hkJobQueue::JobQueueEntry* oldData = m_data;
        hkMemoryRouter::getInstance().heap().blockFree(oldData, oldCapacity * entryBytes);
    }
    m_data = data;
    m_capacity = capacity;
}
}   // namespace f4m_1418f2170

// @f4 0x1418f2290
namespace f4m_1418f2290 {
struct Source_1418f2290
{
    uint8_t unk000[0x170];
    void* unk170;                    
    uint8_t unk178[0x1e0 - 0x178];
    uint8_t unk1e0[16];              
    uint8_t unk1f0[0x330 - 0x1f0];
    uint8_t unk330;                  
};

struct Result_1418f2290
{
    uint8_t unk00[8];
    void* unk08;                     
    uint8_t unk10[8];
    void* unk18;                     
    uint8_t unk20[16];               
};

void FUN_1418f2290(Result_1418f2290* result, Source_1418f2290* source)
{
    __m128 value = *(__m128*)source->unk1e0;
    result->unk18 = &source->unk330;
    result->unk08 = source->unk170;
    *(__m128*)result->unk20 = value;
}
}   // namespace f4m_1418f2290

// @f4 0x1418f22c0
namespace f4m_1418f22c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0xb8];
    void* me0; // +0xe0
    uint8_t pade8[0x88];
    void* m170; // +0x170
    uint8_t pad178[0x8];
    unsigned char m180; // +0x180
    uint8_t pad181[0x5f];
    __m128 m1e0; // +0x1e0
    uint8_t pad1f0[0x18];
    unsigned char m208; // +0x208
    uint8_t pad209[0x7];
    unsigned char m210; // +0x210
    uint8_t pad211[0x11f];
    unsigned char m330; // +0x330
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* __restrict m18; // +0x18
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    uint8_t pad48[0x20];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
};



Object2* FUN_1418f22c0(Object2* apArg1, Object* __restrict apArg2)
{
    __m128 value = apArg2->m1e0;
    apArg1->m18 = &apArg2->m330;
    void* value2 = apArg2->m170;
    apArg1->m20 = value;
    apArg1->m8 = value2;
    apArg1->m40 = &apArg2->m180;
    void* value3;
    auto t2 = apArg2->m208;
    auto t1 = t2 ? &apArg2->m210 : 0;
    value3 = t1;
    apArg1->m0 = value3;
    void* value4 = apArg2->m20;
    apArg1->m68 = 0xffffffff;
    apArg1->m30 = value4;
    void* value5 = apArg2->me0;
    apArg1->m6c = 0;
    apArg1->m38 = value5;
    return apArg1;
}
}   // namespace f4m_1418f22c0

// @f4 0x1418f2330
namespace f4m_1418f2330 {
// src: PC_PDB_2019 0x1418f2330  void hkPadSpu<hknpBody*>::operator=(hknpBody* e)
struct FUN_1418f2330
{
    void* ptr;                // 0x00
    void set(void* p);
};

void FUN_1418f2330::set(void* p)
{
    ptr = p;
}
}   // namespace f4m_1418f2330

// @f4 0x1418f2340
namespace f4m_1418f2340 {
// src: PC_PDB_2019 0x1418f2340  void hkPadSpu<hkIntSpaceUtil*>::operator=(hkIntSpaceUtil* e)
struct FUN_1418f2340
{
    void* ptr;                // 0x00
    void set(void* p);
};

void FUN_1418f2340::set(void* p)
{
    ptr = p;
}
}   // namespace f4m_1418f2340

// @f4 0x1418f2350
namespace f4m_1418f2350 {
// src: PC_PDB_2019 0x1418f2350  void hkPadSpu<hknpMotion*>::operator=(hknpMotion* e)
struct FUN_1418f2350
{
    void* ptr;                // 0x00
    void set(void* p);
};

void FUN_1418f2350::set(void* p)
{
    ptr = p;
}
}   // namespace f4m_1418f2350

// @f4 0x1418f2360
namespace f4m_1418f2360 {
// src: PC_PDB_2019 0x1418f2360  void hkPadSpu<hknpMotion*>::operator=(hknpMotion* e)
struct FUN_1418f2360
{
    void* ptr;                // 0x00
    void set(void* p);
};

void FUN_1418f2360::set(void* p)
{
    ptr = p;
}
}   // namespace f4m_1418f2360

// @f4 0x1418f2370
namespace f4m_1418f2370 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_1418f2370(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1418f2370

// @f4 0x1418f23a0
namespace f4m_1418f23a0 {
void FUN_1418f23a0(const void* p)
{
    _mm_prefetch((const char*)p, _MM_HINT_NTA);
}
}   // namespace f4m_1418f23a0

// @f4 0x1418f23b0
namespace f4m_1418f23b0 {
int FUN_1418f23b0(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1418f23b0
