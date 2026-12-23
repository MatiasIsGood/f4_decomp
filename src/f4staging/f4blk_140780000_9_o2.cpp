// src/f4staging/f4blk_140780000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140789080
namespace f4m_140789080 {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void FUN_140789080(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable_140789080
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable_140789080* table = static_cast<SlotTable_140789080*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace f4m_140789080

// @f4 0x140789120
namespace f4m_140789120 {
extern "C" void FUN_141b11260(void* dest, void* src, void* out, uint32_t size);

extern "C" void FUN_140789120(void* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* dest = base + (static_cast<uint64_t>(destIndex) << 5);
    uint8_t* src = base + (static_cast<uint64_t>(srcIndex) << 5);
    uint8_t out[0x20];
    FUN_141b11260(dest, src, out, 0x20);
}
}   // namespace f4m_140789120

// @f4 0x140789170
namespace f4m_140789170 {
// src: reasoned name; flag predicate over two one-byte flag sets.
bool TraversalFlagsAreCompatible(uint8_t c, uint8_t d)
{
    bool notC4 = !((c >> 4) & 1);
    bool c3 = ((c >> 3) & 1) != 0;
    bool c1 = ((c >> 1) & 1) != 0;
    bool d0 = (d & 1) != 0;
    bool d2 = ((d >> 2) & 1) != 0;
    bool d4 = (d & 0x10) != 0;

    return (!d4 || c3) && (!d0 || notC4) && (!d2 || c1 || c3);
}
}   // namespace f4m_140789170

// @f4 0x1407891d0
namespace f4m_1407891d0 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 u168;
	char pad170[0x30];
	unsigned char u1a0;
};
extern void* DAT_142d00260[];
void FUN_140782b70(Object* apThis);

Object* FUN_1407891d0(Object* apThis)
{
	FUN_140782b70(apThis);
	apThis->pVtable = DAT_142d00260;
	apThis->u168 = 0;
	apThis->u1a0 = 0;
	return apThis;
}
}   // namespace f4m_1407891d0

// @f4 0x140789210
namespace f4m_140789210 {
extern "C" void* DAT_142d00260;
extern "C" void FUN_140783260(void* self);

struct RefObj_140789210 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140789210 {
    void* vtable;
    uint8_t unk08[0x160];
    RefObj_140789210* refObj;
};

extern "C" void FUN_140789210(Cls_140789210* self)
{
    self->vtable = &DAT_142d00260;
    RefObj_140789210* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    FUN_140783260(self);
}
}   // namespace f4m_140789210

// @f4 0x140789260
namespace f4m_140789260 {
extern float DAT_142c4b1d0;

struct NiBound {
    void SetCenter(const NiPoint3& c)
    {
        center.x = c.x;
        center.y = c.y;
        center.z = c.z;
    }

    NiPoint3 center;
    float radius;
};

struct NiRefObject {
    virtual void DeleteThis(uint32_t flags);

    uint32_t refCount;
};

struct TargetObject : NiRefObject {
    bool HasFlag(uint32_t mask) const { return (flags & mask) > 0; }

    NiPoint3 position;
    uint8_t field_1c[0x3c];
    NiPoint3 field_58;
    uint8_t field_64[0x1e];
    uint8_t flags;
    uint8_t field_83[0x15];
    void* parent;
    uint8_t field_a0[0x1a];
    uint8_t field_ba;
    uint8_t field_bb[0x85];
    float radius;
};

struct KeySource {
    virtual void vfunc_00();
    virtual uint32_t GetKey();
};

struct TrackInfo {
    KeySource* source;
    uint16_t id;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
};

struct TrackPoint {
    uint8_t field_00[0x10];
    NiPoint3 position;
    uint8_t field_1c[0x4];
};

struct TrackList {
    TrackPoint& operator[](uint32_t index) { return static_cast<TrackPoint*>(allocator.data)[index]; }

    void* field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct Tracker {
    float GetLimit() const
    {
        float limit = target->radius * 0.5f;
        if (limit >= DAT_142c4b1d0) {
            limit = DAT_142c4b1d0;
        }
        return limit;
    }

    uint8_t field_000[0x120];
    void* entry;
    uint8_t field_128[0x40];
    TargetObject* target;
    KeySource* source;
    uint16_t id;
    uint16_t field_17a;
    uint32_t field_17c;
    uint32_t field_180;
    uint32_t field_184;
    uint32_t field_188;
    uint32_t field_18c;
    NiBound bound;
    bool hasCenter;
    NiPoint3 center;
};

static inline float DistanceSquared(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

extern NiPoint3 DAT_145c08da0;

void FUN_1425197c0(void* node, NiPoint3* point, NiPoint3* center);
void* FUN_140783ea0(Tracker* tracker, uint32_t key, TrackInfo* info, float delay, float duration);
void FUN_1407894c0(Tracker* tracker, void* entry, KeySource* source, uint16_t id);
bool FUN_1407829c0(Tracker* tracker, TrackList* list, void* context, bool flag);

bool FUN_140789260(Tracker* tracker, TargetObject** targetRef, TrackInfo* info, TrackList* list, void* context)
{
    TargetObject* newTarget = *targetRef;
    TargetObject* oldTarget = tracker->target;
    if (newTarget != oldTarget) {
        if (newTarget) {
            _InterlockedIncrement(reinterpret_cast<long*>(&newTarget->refCount));
        }
        tracker->target = newTarget;
        if (oldTarget && _InterlockedDecrement(reinterpret_cast<long*>(&oldTarget->refCount)) == 0) {
            oldTarget->DeleteThis(1);
        }
    }

    tracker->source = info->source;
    tracker->id = info->id;
    tracker->field_180 = info->field_10;
    tracker->field_184 = info->field_14;
    tracker->field_188 = info->field_18;

    NiPoint3 position = (*targetRef)->position;
    tracker->bound.SetCenter(DAT_145c08da0);
    tracker->bound.radius = (*targetRef)->radius;
    if (tracker->target->parent) {
        FUN_1425197c0(tracker->target->parent, &position, &tracker->bound.center);
    }

    uint32_t typeBits = info->source->GetKey() << 16;
    uint32_t key = info->id | typeBits;
    void* entry = FUN_140783ea0(tracker, key, info, 0.0f, 0.0f);
    if (!tracker->entry) {
        tracker->entry = entry;
    }
    FUN_1407894c0(tracker, entry, info->source, info->id);

    if (!(*targetRef)->HasFlag(2)) {
        tracker->hasCenter = true;
        tracker->center = tracker->target->field_58;
    }

    bool result = FUN_1407829c0(tracker, list, context, tracker->target->field_ba & 1);
    if (!result && list->array.size != 0) {
        NiPoint3 last = (*list)[list->array.size - 1].position;
        float limit = tracker->GetLimit();
        if (DistanceSquared(position, last) > limit * limit) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140789260

// @f4 0x140789ef0
namespace f4m_140789ef0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140789ef0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140789ef0 {
    RefCounted140789ef0* object;

    SmartPointer140789ef0* FUN_140789ef0(const SmartPointer140789ef0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140789ef0* SmartPointer140789ef0::FUN_140789ef0(const SmartPointer140789ef0& other)
{
    RefCounted140789ef0* newObject = other.object;
    RefCounted140789ef0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140789ef0

// @f4 0x140789f40
namespace f4m_140789f40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x160];
    Object2* m168; // +0x168
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d00260[];
extern unsigned char DAT_1438cc980[];
void* FUN_140783260(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140789f40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d00260;
    if (apArg1->m168 != 0)
    {
        Object2* value = apArg1->m168;
        if (_InterlockedDecrement((long*)&apArg1->m168->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_140783260(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140789f40
