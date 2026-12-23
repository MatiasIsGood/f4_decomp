// src/f4staging/f4blk_141e90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141e9f140
namespace f4m_141e9f140 {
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
void FUN_141eaa8c0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9f140(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141eaa8c0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e9f140

// @f4 0x141e9f300
namespace f4m_141e9f300 {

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
void FUN_141eab620(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9f300(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141eab620(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}












}   // namespace f4m_141e9f300

// @f4 0x141e9f4c0
namespace f4m_141e9f4c0 {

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
void FUN_141eac2c0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9f4c0(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141eac2c0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}












}   // namespace f4m_141e9f4c0

// @f4 0x141e9f680
namespace f4m_141e9f680 {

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
void FUN_141eacfe0(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9f680(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141eacfe0(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}












}   // namespace f4m_141e9f680

// @f4 0x141e9f840
namespace f4m_141e9f840 {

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
void FUN_141eadd00(void* target, void* argument, char* memory, Output* output);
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
void FUN_141e9f840(Worker* worker, void* argument, Source* source, Output* output)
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
    FUN_141eadd00(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        DAT_14382a4d0.table->release(&DAT_14382a4d0, memory, (flags & 0x3fffffff) * 64);
}












}   // namespace f4m_141e9f840
