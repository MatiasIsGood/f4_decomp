// src/f4staging/f4blk_1428a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x1428a5010
namespace f4m_1428a5010 {
extern const void* const DAT_14309b3c0[];
extern const void* const DAT_14309b3e8[];
extern const void* const DAT_14309b400[];

namespace Umbra
{
class Allocator;
Allocator* FUN_1428e39d0();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(DAT_14309b3e8), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(DAT_14309b400), m_buffer(buffer), m_size(size)
    {
    }

    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_initialized(false), m_ownsResult(false)
    {
    }

    ImpTomeCollection(void* buffer, size_t size)
        : m_allocator(0), m_bufferAllocator(buffer, size), m_initialized(false), m_ownsResult(false)
    {
    }

    ~ImpTomeCollection()
    {
        RuntimeTomeGenerator::Result::FUN_1428e7690(&m_result, m_ownsResult);
        m_ownsResult = false;
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    void init(void* buffer, size_t size);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a5010 (Umbra::TomeCollection::init(void*, size_t))
void TomeCollection::init(void* buffer, size_t size)
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    imp->~ImpTomeCollection();
    new (m_mem) ImpTomeCollection(buffer, size);
}
}
}   // namespace f4m_1428a5010

// @f4 0x1428a5300
namespace f4m_1428a5300 {
extern const void* const DAT_14309b418[];

namespace Umbra
{
class Allocator;
class Tome;

class MemInputStream
{
 public:
    MemInputStream(const void* buffer, unsigned int size) : m_vtable(DAT_14309b418), m_buffer(buffer), m_size(size)
    {
    }

    ~MemInputStream()
    {
        m_vtable = DAT_14309b418;
    }

 private:
    const void* const* m_vtable;
    const void* m_buffer;
    unsigned int m_size;
};

class TomeLoader
{
 public:
    static const Tome* loadFromBuffer(const unsigned char* buffer, size_t size, Allocator* allocator);
    static const Tome* FUN_1428a5140(MemInputStream& stream, Allocator* allocator);
};

// src: PDB 1.10.155 0x1428a5300 (Umbra::TomeLoader::loadFromBuffer)
const Tome* TomeLoader::loadFromBuffer(const unsigned char* buffer, size_t size, Allocator* allocator)
{
    MemInputStream stream(buffer, (unsigned int)size);
    return FUN_1428a5140(stream, allocator);
}
}
}   // namespace f4m_1428a5300

// @f4 0x1428a53f0
namespace f4m_1428a53f0 {
// Variable-width slot table: each slot holds a run of 32-bit values (reasoned name).
struct SlotTable
{
    int32_t pad0;
    uint32_t stamp;       // 0x4
    char pad8[0x38];
    int32_t slotCount;    // 0x40
    char pad44[8];
    uint32_t offsetsRel;  // 0x4c
    uint32_t dataRel;     // 0x50

    uint32_t* At(uint32_t rel)
    {
        uint32_t* p = 0;
        if (rel)
            p = (uint32_t*)((char*)this + rel);
        return p;
    }
    uint32_t* AtWide(uint64_t rel) { return rel ? (uint32_t*)((char*)this + rel) : 0; }
};

// SlotTable::SetSlot  // src: reasoned name
bool FUN_1428a53f0(SlotTable* table, int slot, const uint32_t* values, int count)
{
    if (slot < 0 || slot >= table->slotCount || !values)
        return false;

    uint32_t rel = table->offsetsRel;
    uint32_t* first = (rel ? table->AtWide(rel) : 0);
    int width = first ? first[slot + 1] - first[slot] : 1;
    if (width != count)
        return false;

    uint32_t* offsets = (rel ? table->AtWide(rel) : 0);
    if (offsets) {
        uint32_t* data = table->At(table->dataRel);
        uint32_t dst = 0;
        for (int64_t i = 0; i < count; i++)
            data[offsets[slot] + dst++] = values[i];
    } else {
        (!table->dataRel ? 0 : (uint32_t*)((char*)table + table->dataRel))[slot] = values[0];
    }
    table->stamp = 0xd15ab1ed;
    return true;
}
}   // namespace f4m_1428a53f0

// @f4 0x1428a5a50
namespace f4m_1428a5a50 {
struct LinearAllocator;

void* FUN_1429034c0(LinearAllocator* allocator, size_t size, void* context);

void* FUN_1428a5a50(LinearAllocator* allocator, size_t size, uint32_t alignment, void* context)
{
    const uintptr_t boundary = alignment;
    void* allocation = FUN_1429034c0(allocator, size + sizeof(uint32_t) + boundary, context);
    if (!allocation)
        return allocation;

    const uintptr_t start = reinterpret_cast<uintptr_t>(allocation);
    const uintptr_t aligned = (start + (boundary + sizeof(uint32_t) - 1)) & ~(boundary - 1);
    uint32_t* header = reinterpret_cast<uint32_t*>(aligned) - 1;
    *header = static_cast<uint32_t>(aligned - start);
    return reinterpret_cast<void*>(aligned);
}
}   // namespace f4m_1428a5a50

// @f4 0x1428a5ac0
namespace f4m_1428a5ac0 {
// src: Umbra member destructor and allocator symbols
namespace Umbra {
class ArrayMapper {
    char mappingState[0x38];
public:
    ~ArrayMapper();
};
class StackAlloc { public: void deallocate(void* block); };
struct QueryContext { void* services; StackAlloc allocator; };
struct QueryStorage {
    QueryContext* context;
    void* mappedData;
    ArrayMapper firstMapper, secondMapper;
    char queryState[0x138b8];
    char* allocation;
    ~QueryStorage();
};
QueryStorage::~QueryStorage() {
    if (allocation)
        context->allocator.deallocate(allocation - 16);
}
}
}   // namespace f4m_1428a5ac0

// @f4 0x1428a5b10
namespace f4m_1428a5b10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class LineSegmentFinder_1428a5b10
{
 public:
    ~LineSegmentFinder_1428a5b10();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[0x1040 - 8];
    void* m_buffer;
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad10b8[0x10e0 - 0x10b8];
    ArrayMapper m_mapperC;
};

// src: PDB 1.10.155 0x1428a8a10 (Umbra::LineSegmentFinder_1428a5b10::~LineSegmentFinder_1428a5b10)
LineSegmentFinder_1428a5b10::~LineSegmentFinder_1428a5b10()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace f4m_1428a5b10

// @f4 0x1428a5de0
namespace f4m_1428a5de0 {
// Packed blend weights for a compressed pair of transforms (reasoned name).
struct PackedBlendWeights {
    uint32_t header;     // top bits select the first axis
    uint16_t baseWeight;
    uint16_t pad6;
    uint32_t weightsLow;
    uint32_t weightsHigh;
};

extern __m128 DAT_146733700;
extern float DAT_142c48d60;

// Blends two float triples with packed weights, writing the two offset results.
void FUN_1428a5de0(const PackedBlendWeights* packed, const float* from, const float* to, float offset,
                   float* outMinus, float* outPlus)
{
    __declspec(align(16)) float cleared[4];
    _mm_store_ps(cleared, _mm_setzero_ps());
    const float step = offset;
    int a = (int)(packed->header >> 29 & 6) >> 1;
    _mm_store_ss(&offset, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed->baseWeight)), DAT_146733700));
    __m128 w = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(packed->weightsHigh & 0xffff, packed->weightsHigh >> 16, packed->weightsLow & 0xffff, packed->weightsLow >> 16)), DAT_146733700);
    const float one = DAT_142c48d60;
    float base = offset;
    float r = (one - base) * from[a] + base * to[a];
    outPlus[a] = r;
    outMinus[a] = r;

    int b = (a + 1) % 3;
    int c = (b + 1) % 3;
    int idx = a;
    for (int k = 0; k < 2; k++) {
        idx = (idx + 1) % 3;
        float lo = w.m128_f32[2 * k];
        float hi = w.m128_f32[2 * k + 1];
        outMinus[idx] = (one - lo) * from[idx] + lo * to[idx] - step;
        outPlus[idx] = (one - hi) * from[idx] + hi * to[idx] + step;
    }
}
}   // namespace f4m_1428a5de0
