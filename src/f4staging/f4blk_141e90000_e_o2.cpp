// src/f4staging/f4blk_141e90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141e9e380
namespace f4m_141e9e380 {
// hclObjectSpaceSkinPNTBOperator::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142e8a0b8[];
extern const char DAT_142e9c100[];  // "Object-Space Skin Operator (PNTB)"

// hkStringPtr::operator=  // src: PDB 1.10.155
void FUN_1414b01e0(void* apString, const char* apValue);

// hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator  // src: PDB 1.10.155
void FUN_141f89690(void* apThis, unsigned int auiType);

struct LocalBlockPNTB;
struct LocalBlockUnpackedPNTB;

// src: PDB 1.10.155
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Init()
    {
        m_capacityAndFlags = (int)0x80000000;
        m_data = nullptr;
        m_size = 0;
    }
};

// src: PDB 1.10.155
template <typename T>
struct hkUnpackedArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Init()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

// hkStringPtr holds one pointer to a ref-counted string buffer.  // src: PDB 1.10.155
struct hkStringPtr
{
    const char* m_string;
};

// src: PDB 1.10.155
struct hclObjectSpaceSkinPNTBOperator
{
    const void* __vftable;                                // 0x000
    unsigned char _pad0[0x10 - 0x08];                     // 0x008
    hkStringPtr m_name;                                   // 0x010
    unsigned char _pad1[0xa0 - 0x18];                     // 0x018
    hkArray<LocalBlockPNTB> m_localPNTBs;                 // 0x0a0
    hkUnpackedArray<LocalBlockUnpackedPNTB> m_localUnpackedPNTBs; // 0x0b0
};

// hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator  // src: PDB 1.10.155
hclObjectSpaceSkinPNTBOperator* FUN_141e9e380(hclObjectSpaceSkinPNTBOperator* apThis)
{
    FUN_141f89690(apThis, 0x19);
    apThis->__vftable = DAT_142e8a0b8;
    apThis->m_localPNTBs.Init();
    apThis->m_localUnpackedPNTBs.Init();
    FUN_1414b01e0(&apThis->m_name, DAT_142e9c100);
    return apThis;
}
}   // namespace f4m_141e9e380

// @f4 0x141e9e4b0
namespace f4m_141e9e4b0 {
class hclObjectSpaceSkinPNTBOperator;

unsigned int FUN_141e9e4b0(const hclObjectSpaceSkinPNTBOperator*)
{
    return 1u;
}
}   // namespace f4m_141e9e4b0

// @f4 0x141e9e4c0
namespace f4m_141e9e4c0 {
unsigned char* FUN_141e9e4c0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e9e4c0

// @f4 0x141e9e4d0
namespace f4m_141e9e4d0 {
struct SkinAccessTracker;
template<class Entry>
struct ClothArray
{
    Entry* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct ClothBufferAccess;
struct ClothTransformAccess;
struct SkinBatch;
struct SkinBatchLists
{
    ClothArray<SkinBatch> fourInfluences;
    ClothArray<SkinBatch> threeInfluences;
    ClothArray<SkinBatch> twoInfluences;
    ClothArray<SkinBatch> oneInfluence;
};

struct ObjectSpaceSkinOperator
{
    const void* dispatch;
    uint32_t referenceState;
    uint32_t operatorId;
    const char* name;
    ClothArray<ClothBufferAccess> bufferAccess;
    ClothArray<ClothTransformAccess> transformAccess;
    uint64_t executionFlags;
    int32_t transformSetIndex;
    SkinBatchLists batches;
};

void FUN_141fb2930(const SkinBatchLists* batches, SkinAccessTracker* tracker,
                  int32_t transformSetIndex, uint32_t channel);

void FUN_141e9e4d0(const ObjectSpaceSkinOperator* skin, SkinAccessTracker* tracker)
{
    FUN_141fb2930(&skin->batches, tracker, skin->transformSetIndex, 0);
    FUN_141fb2930(&skin->batches, tracker, skin->transformSetIndex, 1);
    FUN_141fb2930(&skin->batches, tracker, skin->transformSetIndex, 2);
    FUN_141fb2930(&skin->batches, tracker, skin->transformSetIndex, 3);
}
}   // namespace f4m_141e9e4d0

// @f4 0x141e9e550
namespace f4m_141e9e550 {
extern "C" DWORD DAT_145b02f18;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timerBegin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclObjectSpaceDeformer {
struct LocalBlockPNTB;
struct LocalBlockUnpackedPNTB;
}
namespace hclNSObjectSpaceDeformer {
struct PackedBlockData;
struct UnpackedBlockData;
struct FloatComponent;
struct SIMDComponent;
}

class hclTransformSet;
class hclBuffer;

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclObjectSpaceSkinOperator
{
protected:
    char m_baseData[160];

    template<class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclTransformSet const&, hclBuffer const&) const;
};

class hclObjectSpaceSkinPNTBOperator : public hclObjectSpaceSkinOperator
{
public:
    BlockArray<hclObjectSpaceDeformer::LocalBlockPNTB> m_localPNTBs;
    BlockArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB> m_localUnpackedPNTBs;

    void executeCpu(hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut) const;
};

class hclTransformSet { char m_data[48]; };
class hclBuffer { char m_data[272]; };

// src: PC_PDB_2019 0x141e9e550
void hclObjectSpaceSkinPNTBOperator::executeCpu(
    hclTransformSet const& transformSetIn, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    timerBegin(tls, "TtObject-Space Skin (PNTB)");

    int t = ((const char*)&bufferOut)[0x60] & 1;
    int n = ((const char*)&bufferOut)[0x48] & 1;
    int p = ((const char*)&bufferOut)[0x20] & 1;
    int b = ((const char*)&bufferOut)[0x78] & 1;
    int component = (t ? 16 : 0) + (n ? 256 : 0) + (p ? 4096 : 0) + b;
    if (m_localPNTBs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1111:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1000:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1111:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1000:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        }
    }

    timerBegin(tls, DAT_142c630d0);
}
}   // namespace f4m_141e9e550

// @f4 0x141e9e880
namespace f4m_141e9e880 {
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
void FUN_141ea5fd0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9e880(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141ea5fd0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e9e880

// @f4 0x141e9ea40
namespace f4m_141e9ea40 {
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
void FUN_141ea6ea0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9ea40(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141ea6ea0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e9ea40

// @f4 0x141e9ec00
namespace f4m_141e9ec00 {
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
void FUN_141ea7cc0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9ec00(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141ea7cc0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e9ec00

// @f4 0x141e9edc0
namespace f4m_141e9edc0 {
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
void FUN_141ea8b40(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9edc0(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141ea8b40(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e9edc0

// @f4 0x141e9ef80
namespace f4m_141e9ef80 {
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
void FUN_141ea99f0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9ef80(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141ea99f0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e9ef80
