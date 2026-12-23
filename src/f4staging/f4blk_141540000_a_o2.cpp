// src/f4staging/f4blk_141540000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14154a770
namespace f4m_14154a770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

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

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char DAT_142c630d0;
extern char DAT_142dbdb98;
extern char DAT_142c4a7c0;
extern __m128 DAT_143828670;
extern uint32_t DAT_145b02f18;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void FUN_14156ed70(void* table, void* source, ScaleAndTransformCollector* collector);
void FUN_141564520(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void FUN_14154a770(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &DAT_142dbdb98;
    collector.field_50 = DAT_143828670;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        FUN_14156ed70(target->table->field_10, source->field_20, &collector);
    else
        FUN_141564520(target->table->field_10, source->field_20, &collector);
    collector.vtable = &DAT_142c4a7c0;

    RecordTimer(timers, &DAT_142c630d0);
}
}   // namespace f4m_14154a770

// @f4 0x14154a8b0
namespace f4m_14154a8b0 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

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

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char DAT_142c630d0;
extern char DAT_142dbdb98;
extern char DAT_142c4a7c0;
extern __m128 DAT_143828670;
extern uint32_t DAT_145b02f18;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void FUN_14156eed0(void* table, void* source, ScaleAndTransformCollector* collector);
void FUN_141564680(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void FUN_14154a8b0(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &DAT_142dbdb98;
    collector.field_50 = DAT_143828670;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        FUN_14156eed0(target->table->field_10, source->field_20, &collector);
    else
        FUN_141564680(target->table->field_10, source->field_20, &collector);
    collector.vtable = &DAT_142c4a7c0;

    RecordTimer(timers, &DAT_142c630d0);
}





}   // namespace f4m_14154a8b0
