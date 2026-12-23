// src/f4staging/f4blk_140ff0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <float.h>

// @f4 0x140ff50f0
namespace f4m_140ff50f0 {
extern uint32_t DAT_145ad729c;
extern const char DAT_142d595a0[];
extern uint32_t DAT_145ad7298;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff50f0()
{
    if ((DAT_145ad729c & 1) == 0) {
        DAT_145ad729c |= 1;
        DAT_145ad7298 = FUN_14108a550(DAT_142d595a0);
    }
    return DAT_145ad7298;
}
}   // namespace f4m_140ff50f0

// @f4 0x140ff5130
namespace f4m_140ff5130 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
	char pad20[0x4];
	unsigned int u24;
	unsigned int u28;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_140ff5130(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0;
	apThis->u24 = 0xff7fffff;
	apThis->u28 = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_140ff5130

// @f4 0x140ff5170
namespace f4m_140ff5170 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct NiPoint3Pair
{
    NiPoint3 first;
    NiPoint3 second;
};

class LocationArray_140ff5170 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~LocationArray_140ff5170() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct HandleRefObject_140ff5170
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08
};

struct Projectile_140ff5170
{
    char pad000[0x20];
    HandleRefObject_140ff5170 handleRef;   // 0x20
};

struct ProjectilePointer_140ff5170
{
    ~ProjectilePointer_140ff5170() throw()
    {
        if (pObject)
        {
            HandleRefObject_140ff5170* ref = &pObject->handleRef;
            if ((AtomicDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    Projectile_140ff5170* pObject;
};

struct ProjectileData
{
    ~ProjectileData() throw();

    LocationArray_140ff5170 LocationArray;      // 0x00
    ProjectilePointer_140ff5170 spProjectile;   // 0x18
    uint32_t eStatus;                           // 0x20
    uint32_t UpdateTimer;                       // 0x24
};

// src: PC_PDB_2019 0x140ff5170
ProjectileData::~ProjectileData() throw()
{
}
}   // namespace f4m_140ff5170

// @f4 0x140ff5a60
namespace f4m_140ff5a60 {
struct Reader;
struct MemoryManager;
class Projectile { };
struct CountedReference { virtual ~CountedReference(); virtual void Delete() = 0; long count; };
static CountedReference* GetReference(Projectile* projectile)
{
    return reinterpret_cast<CountedReference*>(reinterpret_cast<char*>(projectile) + 0x20);
}
struct Point { float x, y, z; };
struct Pair { float x, y; };
struct Segment { Point start, end; };
struct Samples { BSTArrayHeapAllocator storage; BSTArrayBase base; };
struct Trace {
    Samples segments;
    Projectile* projectile;
    unsigned status;
    Pair time;
};
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_141b10ff0(BSTArrayHeapAllocator*, unsigned, unsigned);
extern bool FUN_141b11070(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
extern void FUN_140ff9380(Samples*, unsigned);
extern void FUN_140d06e20(Reader*, void*, unsigned, unsigned);
extern void FUN_140009f10(Reader*, unsigned*);
extern void FUN_140e8f200(float*, Reader*);
extern void FUN_140e8f110(Pair*, Reader*);
extern unsigned FUN_140d06dc0(Reader*);
extern void FUN_140d06bc0(Reader*, unsigned*);
extern TESForm* FUN_140152c90(unsigned);
struct CombatProjectileDebugData {
    void* methods;
    void* owner;
    Samples traces;
    Point points[13];
    Pair pairs[3];
    float values[4];
    unsigned reference;
    float time;
};
extern void FUN_14108b4c0(CombatProjectileDebugData*, Reader*);
static inline Trace* InitializeTrace(Trace* trace)
{
    FUN_141b10fd0(&trace->segments.storage);
    FUN_141b10d00(&trace->segments.base);
    trace->projectile = 0;
    trace->time.x = -FLT_MAX;
    trace->time.y = -FLT_MAX;
    return trace;
}
static inline Trace* NewTrace()
{
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Trace* trace = static_cast<Trace*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(Trace), 0, false));
    return trace ? InitializeTrace(trace) : 0;
}
static inline void ResizeSegments(Samples& samples, unsigned count)
{
    if (count == 0) {
        if (samples.storage.data) samples.base.size = 0;
    } else if (count != samples.base.size) {
        unsigned capacity = samples.storage.capacity;
        if (count > capacity) {
            bool ok;
            if (capacity == 0)
                ok = FUN_141b10ff0(&samples.storage, count, sizeof(Segment));
            else
                ok = FUN_141b11070(&samples.storage, count, samples.base.size, 0, 0, sizeof(Segment));
            if (!ok) return;
        }
    }
    samples.base.size = count;
}
static inline void AssignProjectile(Projectile*& slot, Projectile* projectile)
{
    Projectile* previous = slot;
    if (previous != projectile) {
        if (projectile) _InterlockedIncrement(&GetReference(projectile)->count);
        slot = projectile;
        if (previous) {
            CountedReference* ref = GetReference(previous);
            if (!(_InterlockedDecrement(&ref->count) & 0x3ff)) ref->Delete();
        }
    }
}
void FUN_140ff5a60(CombatProjectileDebugData* data, Reader* reader)
{
    FUN_14108b4c0(data, reader);
    FUN_140d06e20(reader, &data->points[0], 12, 4);
    FUN_140d06e20(reader, &data->points[1], 12, 4);
    FUN_140d06e20(reader, &data->points[2], 12, 4);
    FUN_140d06e20(reader, &data->points[3], 12, 4);
    FUN_140d06e20(reader, &data->points[4], 12, 4);
    FUN_140d06e20(reader, &data->points[5], 12, 4);
    FUN_140d06e20(reader, &data->points[6], 12, 4);
    FUN_140d06e20(reader, &data->points[7], 12, 4);
    FUN_140d06e20(reader, &data->points[8], 12, 4);
    FUN_140d06e20(reader, &data->points[9], 12, 4);
    FUN_140d06e20(reader, &data->points[10], 12, 4);
    FUN_140d06e20(reader, &data->points[11], 12, 4);
    FUN_140d06e20(reader, &data->points[12], 12, 4);
    FUN_140d06e20(reader, &data->pairs[0], 8, 4);
    FUN_140d06e20(reader, &data->pairs[1], 8, 4);
    FUN_140d06e20(reader, &data->pairs[2], 8, 4);
    FUN_140d06e20(reader, &data->values[0], 4, 4);
    FUN_140d06e20(reader, &data->values[1], 4, 4);
    FUN_140d06e20(reader, &data->values[2], 4, 4);
    FUN_140d06e20(reader, &data->values[3], 4, 4);
    FUN_140009f10(reader, &data->reference);
    FUN_140e8f200(&data->time, reader);
    unsigned count = FUN_140d06dc0(reader);
    FUN_140ff9380(&data->traces, count);
    for (unsigned i = 0; i < count; ++i) {
        Trace*& trace = static_cast<Trace**>(data->traces.storage.data)[i];
        trace = NewTrace();
        unsigned segmentCount = FUN_140d06dc0(reader);
        ResizeSegments(trace->segments, segmentCount);
        for (unsigned j = 0; j < segmentCount; ++j) {
            Segment& segment = static_cast<Segment*>(trace->segments.storage.data)[j];
            FUN_140d06e20(reader, &segment.start, 12, 4);
            FUN_140d06e20(reader, &segment.end, 12, 4);
        }
        unsigned formId = 0;
        FUN_140d06bc0(reader, &formId);
        Projectile* projectile = dynamic_cast<Projectile*>(FUN_140152c90(formId));
        AssignProjectile(trace->projectile, projectile);
        FUN_140d06e20(reader, &trace->status, 4, 4);
        trace->status = !trace->status && !trace->projectile ? 2 : trace->status;
        FUN_140e8f110(&trace->time, reader);
    }
}
}   // namespace f4m_140ff5a60

// @f4 0x140ff5f00
namespace f4m_140ff5f00 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ff5f00(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140ff5f00

// @f4 0x140ff5f30
namespace f4m_140ff5f30 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ff5f30(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140ff5f30

// @f4 0x140ff5f50
namespace f4m_140ff5f50 {
extern "C" void* FUN_14040bcb0(void* self, void* out);

struct Out_140ff5f50 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" bool FUN_140ff5f50(void* self, Out_140ff5f50* out)
{
    uint8_t buf[0x20];
    void* result = FUN_14040bcb0(self, buf);
    uint8_t* src = reinterpret_cast<uint8_t*>(result);
    out->unk00 = *reinterpret_cast<uint32_t*>(src);
    out->unk04 = *reinterpret_cast<uint32_t*>(src + 4);
    uint32_t v = *reinterpret_cast<uint32_t*>(src + 8);
    uint64_t q = *reinterpret_cast<uint64_t*>(src + 0x10);
    out->unk10 = q;
    out->unk08 = v;
    return true;
}
}   // namespace f4m_140ff5f50

// @f4 0x140ff5fa0
namespace f4m_140ff5fa0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140ff5fa0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140ff5fa0
