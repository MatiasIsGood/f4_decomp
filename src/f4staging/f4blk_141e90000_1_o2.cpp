// src/f4staging/f4blk_141e90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141e912e0
namespace f4m_141e912e0 {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void setTransformedPos(const class hkMatrix4f& a, const hkVector4f& b);
    __forceinline void setRotatedDir(const class hkMatrix4f& a, const hkVector4f& b);
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

__forceinline void hkVector4f::setTransformedPos(const hkMatrix4f& a, const hkVector4f& b) {
    __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r0 = _mm_add_ps(_mm_mul_ps(b0, a.m_col0.m_quad), a.m_col3.m_quad);
    __m128 r1 = _mm_mul_ps(b1, a.m_col1.m_quad);
    __m128 r2 = _mm_mul_ps(b2, a.m_col2.m_quad);
    m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkVector4f::setRotatedDir(const hkMatrix4f& a, const hkVector4f& b) {
    __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r0 = _mm_mul_ps(b0, a.m_col0.m_quad);
    __m128 r1 = _mm_mul_ps(b1, a.m_col1.m_quad);
    __m128 r2 = _mm_mul_ps(b2, a.m_col2.m_quad);
    m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
}

struct hkPackedVector3 {
    int16_t m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const {
        __m128i zero = _mm_setzero_si128();
        __m128i raw = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, raw);
        __m128 mantissa = _mm_cvtepi32_ps(unpacked);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, mantissa);
    }
};

struct hclVectorBuffer {
    char* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

namespace hclNSObjectSpaceDeformer {

struct BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};

struct SIMDComponent : public BaseComponent {
    __forceinline void copy(uint16_t vertexIndex, const hkVector4f& v) const {
        char* p = m_vectorBuffer.m_bufferStart;
        size_t off = static_cast<size_t>(vertexIndex) * m_vectorBuffer.m_stride;
        *reinterpret_cast<__m128*>(p + off) = _mm_load_ps(reinterpret_cast<const float*>(&v));
    }
};

struct FloatComponent : public BaseComponent {
    __forceinline void copy(uint16_t vertexIndex, const hkVector4f& v) const {
        char* dst = m_vectorBuffer.m_bufferStart + vertexIndex * m_vectorBuffer.m_stride;
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(v.m_quad));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(v.m_quad, v.m_quad));
    }
};

struct IgnoreComponent {};

struct PackedBlockData {
    const hkPackedVector3* m_currentPacked;
    explicit PackedBlockData(const void* b) : m_currentPacked(static_cast<const hkPackedVector3*>(b)) {}
};

struct UnpackedBlockData {
    const hkVector4f* m_currentUnpacked;
    explicit UnpackedBlockData(const void* b) : m_currentUnpacked(static_cast<const hkVector4f*>(b)) {}
};

}  // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
public:
    struct LocalBlockP {
        hkPackedVector3 m_localPosition[16];
    };
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };

    template <class BlockT, class BlockDataT, class PosAccess, class NormAccess, class TanAccess, class BiTanAccess>
    static void _objectSpaceDeformOneBlendBlock(
        const BlockT* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const PosAccess& positionAccess,
        const NormAccess& normalAccess,
        const TanAccess& tangentAccess,
        const BiTanAccess& biTangentAccess);
};

// src: PC_PDB_2019 0x141e912e0
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN,
    hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent& ,
    const hclNSObjectSpaceDeformer::IgnoreComponent& ) {
    _mm_prefetch(reinterpret_cast<const char*>(current1BlendBlock), _MM_HINT_NTA);
    hclNSObjectSpaceDeformer::UnpackedBlockData data(currentBlendValues);
    const uint16_t* bonePtr = current1BlendBlock->m_boneIndices;
    for (int i = 0; i < 16; ++i, ++data.m_currentUnpacked, ++bonePtr) {
        const hkMatrix4f& m = compositeMatrices[*bonePtr];
        hkVector4f lp = data.m_currentUnpacked[0];
        hkVector4f ln = data.m_currentUnpacked[16];
        hkVector4f wsPos;
        wsPos.setTransformedPos(m, lp);
        hkVector4f wsNorm;
        wsNorm.setRotatedDir(m, ln);
        uint16_t vertIdx = current1BlendBlock->m_vertexIndices[i];
        positionAccess.copy(vertIdx, wsPos);
        normalAccess.copy(vertIdx, wsNorm);
    }
}
}   // namespace f4m_141e912e0

// @f4 0x141e916b0
namespace f4m_141e916b0 {
extern "C" {
    extern void* DAT_142e8a1b8[];
    void __fastcall FUN_141f89690(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141e916b0_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e916b0_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e916b0_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x90];
    _141e916b0_Base(uint32_t id) { FUN_141f89690(this, id); }
};

struct _141e916b0_Mid : public _141e916b0_Base {
    _141e916b0_Mid(uint32_t id) : _141e916b0_Base(id) {
        vtbl = DAT_142e8a1b8;
    }
};

struct _141e916b0_Op : public _141e916b0_Mid {
    _141e916b0_Arr a1;
    _141e916b0_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e916b0_Op();
};

_141e916b0_Op::_141e916b0_Op() : _141e916b0_Mid(0x18) {
    FUN_1414b01e0(nameSlot, "Object-Space Skin Operator (PNT)");
}
}   // namespace f4m_141e916b0

// @f4 0x141e91720
namespace f4m_141e91720 {
// The engine's memory manager virtual table; Deallocate is its fifth slot.  src: reasoned name
struct MemoryManagerVtbl {
    void (*unknown00)();  // 0x00
    void (*unknown08)();  // 0x08
    void (*unknown10)();  // 0x10
    void (*unknown18)();  // 0x18
    void (*Deallocate)(void* self, void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t DAT_14382a4d0[];  // the memory manager object (its vtable pointer comes first)
extern "C" uint8_t DAT_142e8a1b8[];  // the class vtable
extern "C" void FUN_141f89770(void* self);

// A heap block with its element count and a capacity whose top bit marks an owned block.  src: reasoned name
struct Buffer {
    void* data;        // 0x00
    int32_t count;     // 0x08
    int32_t capacity;  // 0x0c

    // Releases the block when the capacity says it is owned.  src: reasoned name
    void Destroy(uint32_t shift)
    {
        count = 0;
        if (capacity >= 0)
            (*(MemoryManagerVtbl**)DAT_14382a4d0)->Deallocate(DAT_14382a4d0, data,
                                                             ((capacity & 0x3fffffff) * 3) << shift);
        data = NULL;
        capacity = (int32_t)0x80000000u;
    }
};

// The skin operator: two buffers, then the base class state.  src: RTTI (class key)
struct SkinOperator {
    char pad00[0xa0];
    Buffer buf0;  // 0xa0
    Buffer buf1;  // 0xb0
};

// Releases both buffers and hands the remaining members to the base destructor.  src: reasoned name
void SkinOperator_Destroy(SkinOperator* self)
{
    *(void**)self = DAT_142e8a1b8;

    self->buf1.Destroy(8);
    self->buf0.Destroy(7);

    FUN_141f89770(self);
}
}   // namespace f4m_141e91720

// @f4 0x141e917e0
namespace f4m_141e917e0 {
class hclObjectSpaceSkinPNTOperator;

unsigned int FUN_141e917e0(const hclObjectSpaceSkinPNTOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e917e0

// @f4 0x141e917f0
namespace f4m_141e917f0 {
unsigned char* FUN_141e917f0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e917f0

// @f4 0x141e91800
namespace f4m_141e91800 {
struct Object;

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
};

void FUN_141fb2930(void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141e91800(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb2930(&apThis->k48, auiArg1, apThis->u40, 0);
	FUN_141fb2930(&apThis->k48, auiArg1, apThis->u40, 1);
	FUN_141fb2930(&apThis->k48, auiArg1, apThis->u40, 2);
}
}   // namespace f4m_141e91800

// @f4 0x141e91b70
namespace f4m_141e91b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t DAT_145b02960;
extern uint32_t DAT_145b02f18;
extern char DAT_142c630d0;
extern Heap DAT_14382a4d0;

char* FUN_141506f20(StackBlock* block, int32_t byteCount);
void FUN_141507190(StackBlock* block, char* memory, int32_t byteCount);
void FUN_141e971d0(void* target, void* argument, char* memory, Output* output);
void FUN_141fb2c50(void* target, void* input, void* first, uint32_t count, char* memory);
void FUN_141fb4ca0(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(DAT_145b02960);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return FUN_141506f20(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(DAT_145b02960);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        FUN_141507190(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void FUN_141e91b70(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        FUN_141fb4ca0(output->field_c0, input, worker->field_30, first, count, memory);
    else
        FUN_141fb2c50(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    FUN_141e971d0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e91b70

// @f4 0x141e91d30
namespace f4m_141e91d30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t DAT_145b02960;
extern uint32_t DAT_145b02f18;
extern char DAT_142c630d0;
extern Heap DAT_14382a4d0;

char* FUN_141506f20(StackBlock* block, int32_t byteCount);
void FUN_141507190(StackBlock* block, char* memory, int32_t byteCount);
void FUN_141e97f00(void* target, void* argument, char* memory, Output* output);
void FUN_141fb2c50(void* target, void* input, void* first, uint32_t count, char* memory);
void FUN_141fb4ca0(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(DAT_145b02960);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return FUN_141506f20(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(DAT_145b02960);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        FUN_141507190(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void FUN_141e91d30(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        FUN_141fb4ca0(output->field_c0, input, worker->field_30, first, count, memory);
    else
        FUN_141fb2c50(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    FUN_141e97f00(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e91d30

// @f4 0x141e91ef0
namespace f4m_141e91ef0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t DAT_145b02960;
extern uint32_t DAT_145b02f18;
extern char DAT_142c630d0;
extern Heap DAT_14382a4d0;

char* FUN_141506f20(StackBlock* block, int32_t byteCount);
void FUN_141507190(StackBlock* block, char* memory, int32_t byteCount);
void FUN_141e98b90(void* target, void* argument, char* memory, Output* output);
void FUN_141fb2c50(void* target, void* input, void* first, uint32_t count, char* memory);
void FUN_141fb4ca0(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(DAT_145b02960);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return FUN_141506f20(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(DAT_145b02960);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        FUN_141507190(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void FUN_141e91ef0(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        FUN_141fb4ca0(output->field_c0, input, worker->field_30, first, count, memory);
    else
        FUN_141fb2c50(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    FUN_141e98b90(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e91ef0
