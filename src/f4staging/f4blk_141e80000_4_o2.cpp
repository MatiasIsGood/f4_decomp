// src/f4staging/f4blk_141e80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e842a0
namespace f4m_141e842a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t DAT_145b02960;   // hkLifoAllocator TLS slot
extern "C" uint32_t DAT_145b02f18;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator DAT_14382a4d0;   // container heap allocator

extern "C" void* FUN_141506f20(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void FUN_141507190(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void FUN_141e7fdd0(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void FUN_141e842a0(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(FUN_141506f20(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    FUN_141e7fdd0(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        FUN_141507190(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &DAT_14382a4d0;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e842a0

// @f4 0x141e84770
namespace f4m_141e84770 {
extern "C" {
    extern void* DAT_142e8a2b8[];
    void __fastcall FUN_141f89690(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141e84770_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e84770_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e84770_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x90];
    _141e84770_Base(uint32_t id) { FUN_141f89690(this, id); }
};

struct _141e84770_Mid : public _141e84770_Base {
    _141e84770_Mid(uint32_t id) : _141e84770_Base(id) {
        vtbl = DAT_142e8a2b8;
    }
};

struct _141e84770_Op : public _141e84770_Mid {
    _141e84770_Arr a1;
    _141e84770_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e84770_Op();
};

_141e84770_Op::_141e84770_Op() : _141e84770_Mid(0x16) {
    FUN_1414b01e0(nameSlot, "Object-Space Skin Operator (P)");
}
}   // namespace f4m_141e84770

// @f4 0x141e848a0
namespace f4m_141e848a0 {
class hclObjectSpaceSkinPOperator;

unsigned int FUN_141e848a0(const hclObjectSpaceSkinPOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e848a0

// @f4 0x141e848b0
namespace f4m_141e848b0 {
// A one-byte result returned through memory.
struct Result_141e848b0
{
    Result_141e848b0(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object_141e848b0
{
    Result_141e848b0 FUN_141e848b0();
};

// Always returns 1.
Result_141e848b0 Object_141e848b0::FUN_141e848b0()
{
    return Result_141e848b0(1);
}
}   // namespace f4m_141e848b0

// @f4 0x141e848c0
namespace f4m_141e848c0 {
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

void FUN_141e848c0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb2930(&apThis->k48, auiArg1, apThis->u40, 0);
}
}   // namespace f4m_141e848c0

// @f4 0x141e848e0
namespace f4m_141e848e0 {
struct MonitorEvent {
    const char* name;
    uint32_t timestamp;
};

struct MonitorStream {
    MonitorEvent* begin;
    MonitorEvent* head;
    MonitorEvent* limit;
    MonitorEvent* end;

    void Record(const char* name) {
        MonitorEvent* entry = head;
        if (entry < end) {
            entry->name = name;
            entry->timestamp = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

struct SkinItem {
    char pad00[0x20];
    uint32_t flags;         // 0x20
};

struct SkinJob {
    char pad00[0xa0];
    void* listA;            // 0xa0
    int countA;             // 0xa8
    char pad0ac[4];
    void* listB;            // 0xb0

    void FUN_141e848e0(void* a, SkinItem* item);
};

extern uint32_t DAT_145b02f18;
extern const char DAT_142c630d0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void FUN_141e84b80(SkinJob*, void*, void*, SkinItem*);
void FUN_141e84d40(SkinJob*, void*, void*, SkinItem*);
void FUN_141e84f00(SkinJob*, void*, void*, SkinItem*);
void FUN_141e850c0(SkinJob*, void*, void*, SkinItem*);

void SkinJob::FUN_141e848e0(void* a, SkinItem* item) {
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18));
    {
        MonitorEvent* entry = stream->head;
        if (entry < stream->end) {
            entry->name = "TtObject-Space Skin (P)";
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            entry->timestamp = t;
            stream->head = entry + 1;
        }
    }
    if (countA > 0) {
        if (item->flags & 1)
            FUN_141e84d40(this, listA, a, item);
        else
            FUN_141e84b80(this, listA, a, item);
    } else {
        if (item->flags & 1)
            FUN_141e850c0(this, listB, a, item);
        else
            FUN_141e84f00(this, listB, a, item);
    }
    stream->Record(DAT_142c630d0);
}
}   // namespace f4m_141e848e0

// @f4 0x141e84b80
namespace f4m_141e84b80 {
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
void FUN_141e86c00(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e84b80(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141e86c00(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e84b80

// @f4 0x141e84d40
namespace f4m_141e84d40 {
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
void FUN_141e874f0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e84d40(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141e874f0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e84d40

// @f4 0x141e84f00
namespace f4m_141e84f00 {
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
void FUN_141e87dc0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e84f00(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141e87dc0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e84f00
