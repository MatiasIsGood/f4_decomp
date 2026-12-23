// src/f4staging/f4blk_1407f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>

// @f4 0x1407ff150
namespace f4m_1407ff150 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ff150(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ff150

// @f4 0x1407ff1d0
namespace f4m_1407ff1d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ff1d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ff1d0

// @f4 0x1407ff260
namespace f4m_1407ff260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407ff260(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ff260

// @f4 0x1407ff2b0
namespace f4m_1407ff2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407ff2b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ff2b0

// @f4 0x1407ff330
namespace f4m_1407ff330 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1407ff330(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1407ff330

// @f4 0x1407ff350
namespace f4m_1407ff350 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407ff350(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ff350

// @f4 0x1407ff420
namespace f4m_1407ff420 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_140006a20(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_1407ff420(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_1407ff420

// @f4 0x1407ff540
namespace f4m_1407ff540 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void FUN_1400041b0(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int FUN_1407ff540(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        FUN_1400041b0(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_1407ff540

// @f4 0x1407ff650
namespace f4m_1407ff650 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

namespace AnimationSystemUtils {

struct AnimationTargetHandle_1407ff650 {
    virtual void Slot0();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

struct AnimationTarget_1407ff650 {
    char unknown[0x20];
    AnimationTargetHandle_1407ff650 handle;
};

struct AnimationTargetPtr_1407ff650 {
    AnimationTarget_1407ff650* target;

    ~AnimationTargetPtr_1407ff650() throw()
    {
        if (target) {
            AnimationTargetHandle_1407ff650& handle = target->handle;
            if (((_InterlockedExchangeAdd(&handle.refCount, -1) - 1) & 0x3ff) == 0) {
                handle.DeleteThis();
            }
        }
    }
};

struct IAnimationGraphManagerLoadingTask_FUN_14081e2e0 {
    char unknown[0x318];
    ~IAnimationGraphManagerLoadingTask_FUN_14081e2e0() throw();
};

struct QueuedReferenceAnimationTask : IAnimationGraphManagerLoadingTask_FUN_14081e2e0 {
    AnimationTargetPtr_1407ff650 target;

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_1407ff650(uint32_t flags);
};

void* QueuedReferenceAnimationTask::FUN_1407ff650(uint32_t flags)
{
    this->QueuedReferenceAnimationTask::~QueuedReferenceAnimationTask();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

}
}   // namespace f4m_1407ff650

// @f4 0x1407ff740
namespace f4m_1407ff740 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ff740(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ff740

// @f4 0x1407ff790
namespace f4m_1407ff790 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407ff790 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407ff790 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407ff790* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1407ff790* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407ff790(void* context, Entry1407ff790** item)
{
    EntryManager1407ff790* manager = DAT_1458cd0a0;
    Entry1407ff790* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407ff790

// @f4 0x1407ff7e0
namespace f4m_1407ff7e0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18_1407ff7e0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_1407ff7e0

// @f4 0x1407ff800
namespace f4m_1407ff800 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
};
#pragma pack(pop)



Object* FUN_1407ff800(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0x3f800000;
	apThis->u14 = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1407ff800

// @f4 0x1407ff820
namespace f4m_1407ff820 {
// Two pointers followed by three floats.
struct Record {
    void* first;
    void* second;
    float x;
    float y;
    float z;
};

// FUN_1407ff820: fills a record and returns it.  src: reasoned name (placeholder kept)
Record* FUN_1407ff820(Record* self, void* first, void* second, float x, float y, float z)
{
    self->first = first;
    self->second = second;
    self->x = x;
    self->y = y;
    self->z = z;
    return self;
}
}   // namespace f4m_1407ff820

// @f4 0x1407ff850
namespace f4m_1407ff850 {
struct DataBlock
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" DataBlock* FUN_1407ff850(DataBlock* dest, const DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field08 = src->field08;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;

    return dest;
}
}   // namespace f4m_1407ff850

// @f4 0x1407ff880
namespace f4m_1407ff880 {
struct DataBlock
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" DataBlock* FUN_1407ff880(DataBlock* dest, const DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field08 = src->field08;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;

    return dest;
}
}   // namespace f4m_1407ff880

// @f4 0x1407ff8b0
namespace f4m_1407ff8b0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;

void FUN_1407ff8b0(Object* apThis)
{
	unsigned int v0 = DAT_146a8c9c0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1407ff8b0

// @f4 0x1407ffd20
namespace f4m_1407ffd20 {
struct StackObj38
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern void* DAT_1458d0770;
unsigned char FUN_14002aec0(void*, void*, void*);
unsigned char FUN_1408044f0(void*, void*, void*);
unsigned char FUN_14160ea00(void*, void*, void*, void*, void*);
void* FUN_141b41ca0(void*, void*, void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

int FUN_1407ffd20(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    unsigned char tmp[8];
    StackObj38 tmp2;
    unsigned char value7;
    void* result;
    unsigned char result2;
    void* result3;
    void* result4;
    unsigned char result5;
    unsigned char result6;
    void* result7;
    result = FUN_141b41ca0(tmp, apArg2, apArg3, apArg4);
    result2 = FUN_14002aec0(apArg3, apArg2, tmp);
    unsigned char value9;
    if (result2 != 0)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            result3 = FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            result4 = FUN_142936bcc(FUN_142b57d10);
        }
        tmp2.m0 = 0;
        tmp2.m8 = 0;
        result5 = FUN_14160ea00(DAT_1458d0770, apArg1, tmp, DAT_1458d4170, &tmp2);
        if (result5 == 0)
        {
            value7 = result5;
            goto L_bb;
        }
        result6 = FUN_1408044f0(apArg4, tmp2.m0, tmp2.m8);
        value9 = 1;
    }
    else
    {
        value7 = result2;
        L_bb: ;
        value9 = 0;
    }
    result7 = FUN_141b41e60(tmp);
    return value9;
}
}   // namespace f4m_1407ffd20

// @f4 0x1407ffe10
namespace f4m_1407ffe10 {
// A point (three floats), copied float by float.
struct P_FE10Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    P_FE10Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

// A rotation (four floats).
struct P_FE10Rotation {
    float w;   // 00
    float x;   // 04
    float y;   // 08
    float z;   // 0C
};

class P_FE10Source;

extern float DAT_145c08da0;              // the zero point's x
extern float DAT_145c08da4;              // the zero point's y
extern float DAT_145c08da8;              // the zero point's z
extern P_FE10Rotation DAT_143848c00;     // the identity rotation

bool FUN_140803da0(P_FE10Source* source, float time, P_FE10Point* point, P_FE10Rotation* rotation);  // samples
void FUN_1408067e0(P_FE10Rotation* rotation);                                        // inverts a rotation
P_FE10Rotation* FUN_141ba8e50(P_FE10Rotation* result, const P_FE10Rotation* rotation);  // normalises a rotation
void FUN_140805f60(P_FE10Rotation* rotation, const P_FE10Rotation* by);             // rotates by a rotation

// src: reasoned name (samples a pose relative to the start; the real name is not known yet).
// Samples the source at the time and at 0; makes the sampled pose relative to the start pose (offset taken off,
// rotation combined with the normalised inverse start rotation). Fails when either sample fails.
bool FUN_1407ffe10(P_FE10Source* source, float time, P_FE10Point* point, P_FE10Rotation* rotation)
{
    P_FE10Point startPoint(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    P_FE10Rotation startRotation = DAT_143848c00;
    if (FUN_140803da0(source, time, point, rotation) && FUN_140803da0(source, 0.0f, &startPoint, &startRotation)) {
        FUN_1408067e0(&startRotation);
        P_FE10Rotation normalised;
        startRotation = *FUN_141ba8e50(&normalised, &startRotation);
        point->x -= startPoint.x;
        point->y -= startPoint.y;
        point->z -= startPoint.z;
        FUN_140805f60(rotation, &startRotation);
        return true;
    }
    return false;
}
}   // namespace f4m_1407ffe10
