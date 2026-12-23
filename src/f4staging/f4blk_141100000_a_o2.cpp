// src/f4staging/f4blk_141100000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x14110a010
namespace f4m_14110a010 {
struct Resource;
struct ResourceQueue {};
struct ResourceManager
{
    uint8_t managerState[0x200];
    ResourceQueue queue;
};

extern ResourceManager* DAT_1438ccfd8;
void FUN_140006840(ResourceQueue* queue, Resource* resource, uint32_t priority);

struct RaisePriority
{
    uint32_t priority;
    bool FUN_14110a010(Resource* const& resource) const;
};

bool RaisePriority::FUN_14110a010(Resource* const& resource) const
{
    Resource* requested = resource;
    if (requested)
        FUN_140006840(&DAT_1438ccfd8->queue,
                      requested, priority);
    return false;
}
}   // namespace f4m_14110a010

// @f4 0x14110a090
namespace f4m_14110a090 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14110a090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14110a090

// @f4 0x14110a120
namespace f4m_14110a120 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14110a120(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14110a120

// @f4 0x14110a140
namespace f4m_14110a140 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14110a140(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14110a140

// @f4 0x14110a190
namespace f4m_14110a190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14110a190(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14110a190

// @f4 0x14110a1e0
namespace f4m_14110a1e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14110a1e0(ManagedObject* const& object)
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
}   // namespace f4m_14110a1e0

// @f4 0x14110a250
namespace f4m_14110a250 {
struct Object_14110a250 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14110a250 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14110a250 handleRef;
};

struct PathSource_14110a250 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14110a250 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14110a250* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14110a250 {
    Params_14110a250* params;
};

struct __declspec(align(16)) ReferenceHolder_14110a250 {
    Reference_14110a250* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_14110a250** reference);
float FUN_1410b6b10(Reference_14110a250* reference, const void* points);

static inline const void* PointsOrNull_14110a250(const PathSource_14110a250* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14110a250(const Filter_14110a250* self, Reference_14110a250* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_14110a250(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14110a250
int FUN_14110a250(Filter_14110a250* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14110a250 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_14110a250* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14110a250(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14110a250

// @f4 0x14110a320
namespace f4m_14110a320 {
// Distance check against a looked-up reference; the result is written through the out pointer.
struct CountedPart {
    virtual void Slot0();
    virtual void Destroy();
    uint32_t refCount;
};

struct Reference {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    CountedPart part;
};

struct PointTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* data;
    void* unk98;
    uint32_t count;
};

struct CheckOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    PointTable* table;
    void* unk0x80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    float radius;
};

struct DistanceCheck {
    CheckOwner* owner;
    int FUN_14110a320(uint32_t* id, uint8_t* result);
};

struct RefHolder {
    Reference* p;
    void* extra;
    RefHolder() : p(0) {}
};

void FUN_140023740(uint32_t* id, RefHolder* out);
float FUN_1410b6b10(Reference* ref, void* point);

int DistanceCheck::FUN_14110a320(uint32_t* id, uint8_t* result)
{
    uint32_t outside = 0;
    uint32_t handle = *id;
    RefHolder held;
    FUN_140023740(&handle, &held);
    Reference* ref = held.p;
    if (ref) {
        PointTable* table = owner->table;
        void* point = table->count == 0 ? 0 : table->data;
        float dist = FUN_1410b6b10(ref, point);
        float radius = owner->radius;
        if (dist > radius * radius) {
            outside = 1;
        }
    } else {
        outside = 1;
    }
    *result = outside;
    if (ref) {
        CountedPart* part = &ref->part;
        uint32_t remaining = _InterlockedExchangeAdd((long*)&part->refCount, -1) - 1;
        if ((remaining & 0x3ff) == 0) {
            part->Destroy();
        }
    }
    return 1;
}
}   // namespace f4m_14110a320

// @f4 0x14110a480
namespace f4m_14110a480 {
struct ValueTable
{
    void FUN_14088a670(const uint32_t& key, const float& value);
};

struct ProcessLists
{
    uint8_t unk00[0x58];
    ValueTable* unk58;
};

struct ProcessManager
{
    uint8_t unk00[0x68];
    ProcessLists* unk68;
};

struct ThreadData
{
    uint8_t unk000[0x158];
    ProcessManager* unk158;
};

extern __declspec(thread) ThreadData* DAT_146a8c8f0;

class CallResult
{
public:
    CallResult() {}
};

typedef float (*ValueGetter)();

CallResult FUN_14110a480(const uint32_t& key, const ValueGetter& getter)
{
    ValueTable* table = DAT_146a8c8f0->unk158->unk68->unk58;
    table->FUN_14088a670(key, getter());
    return CallResult();
}
}   // namespace f4m_14110a480

// @f4 0x14110a4f0
namespace f4m_14110a4f0 {
// src: reasoned layout from this function: an object whose first field is a function taking it
struct FloatCallback {
    float (*compute)(FloatCallback* self);   // 00
};

// src: the function's name is not known. Stores the callback's result through the second argument and returns it.
float* FUN_14110a4f0(FloatCallback* callback, float* result)
{
    *result = callback->compute(callback);
    return result;
}
}   // namespace f4m_14110a4f0

// @f4 0x14110a510
namespace f4m_14110a510 {
// src: reasoned layout from this function: an object whose first field is a function taking it
struct FloatCallback {
    float (*compute)(FloatCallback* self);   // 00
};

// src: the function's name is not known. Stores the callback's result through the second argument and returns it.
float* FUN_14110a510(FloatCallback* callback, float* result)
{
    *result = callback->compute(callback);
    return result;
}
}   // namespace f4m_14110a510

// @f4 0x14110a530
namespace f4m_14110a530 {
// A point in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// Where something is and what it relates to.
struct Placement {
    NiPoint3 position;
    void* reference;
};

// A placement with a size.
struct SizedPlacement {
    SizedPlacement(const Placement& placement, float size) throw()
        : position(placement.position), reference(placement.reference), size(size)
    {
    }

    NiPoint3 position;
    void* reference;
    float size;
};

struct SizedPlacementArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_14110a530(const Placement& placement, float size);
};

// Appends the placement with the given size and returns its index, or 0xFFFFFFFF when the array cannot grow.
uint32_t SizedPlacementArray::FUN_14110a530(const Placement& placement, float size)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(SizedPlacement));
    if (index != 0xFFFFFFFF) {
        SizedPlacement item(placement, size);
        new (&static_cast<SizedPlacement*>(data)[index]) SizedPlacement(item);
    }
    return index;
}
}   // namespace f4m_14110a530

// @f4 0x14110a630
namespace f4m_14110a630 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void FUN_14086c050(uint32_t newSize);
    RangeStreamRef AppendEntry_14110a630();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry_14110a630()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    FUN_14086c050(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_14110a630

// @f4 0x14110a690
namespace f4m_14110a690 {
// FUN_14110a690: appends a new 24-byte record to a byte buffer: makes room for it (FUN_14086c050), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle FUN_14110a690();
    void FUN_14086c050(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::FUN_14110a690()
{
    uint32_t newSize = size + sizeof(Record);
    FUN_14086c050(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_14110a690

// @f4 0x14110a6f0
namespace f4m_14110a6f0 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void FUN_14086c050(uint32_t newSize);
    RangeStreamRef AppendEntry_14110a6f0();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry_14110a6f0()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    FUN_14086c050(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_14110a6f0

// @f4 0x14110a750
namespace f4m_14110a750 {
// FUN_14110a750: appends a new 24-byte record to a byte buffer: makes room for it (FUN_14086c050), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle FUN_14110a750();
    void FUN_14086c050(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::FUN_14110a750()
{
    uint32_t newSize = size + sizeof(Record);
    FUN_14086c050(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_14110a750

// @f4 0x14110a7b0
namespace f4m_14110a7b0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_14110a7b0(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_14110a7b0

// @f4 0x14110a800
namespace f4m_14110a800 {
// Appends a 4-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `context` (FUN_14110a480, skipped for a null address
// like a placement new). Real names unknown.

struct Source14110a800;
struct Context14110a800;

struct Record14110a800
{
    void FUN_14110a480(Source14110a800* source, Context14110a800* context);   // constructor

    char data[4];
};

struct ByteBuffer14110a800;

struct RecordRef14110a800
{
    ByteBuffer14110a800* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer14110a800
{
    RecordRef14110a800 Append(Source14110a800* const& source, Context14110a800* context);
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef14110a800 ByteBuffer14110a800::Append(Source14110a800* const& source, Context14110a800* context)
{
    uint32_t newSize = size + sizeof(Record14110a800);
    FUN_14086c050(newSize);
    RecordRef14110a800 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record14110a800* record = (Record14110a800*)(data + ref.offset);
    if (record)
        record->FUN_14110a480(source, context);
    return ref;
}
}   // namespace f4m_14110a800

// @f4 0x14110a890
namespace f4m_14110a890 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    float m0; // +0x0
    int m4; // +0x4
};

struct StackObj20
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};


void* FUN_140023870(void*, void*, void*);
float FUN_1410b6b10(void*, void*);

void* FUN_14110a890(Object4* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    void* value6;
    void* result;
    Object3* sub;
    long result2;
    void* result3;
    float result4;
    tmp.m0 = 0;
    void* value5;
    if (apArg2->m8 != 0)
    {
        result = FUN_140023870(&apArg2->m8, &tmp, apArg3);
        tmp.m8 = tmp.m0;
        if (tmp.m0 == 0)
        {
            value6 = tmp.m0;
            goto L_61;
        }
        sub = (Object3*)&tmp.m0->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            result3 = sub->vf1();
        }
        value5 = tmp.m8;
    }
    else
    {
        value5 = apArg2->m0;
    }
    value6 = value5;
    L_61: ;
    result4 = FUN_1410b6b10(value6, apArg3);
    apArg1->m4 = 0;
    apArg1->m0 = result4;
    return apArg1;
}
}   // namespace f4m_14110a890

// @f4 0x14110a920
namespace f4m_14110a920 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = FUN_1410b6b10(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_14110a920(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14110a920

// @f4 0x14110ab30
namespace f4m_14110ab30 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x78];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = FUN_1410b6b10(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_14110ab30(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14110ab30

// @f4 0x14110ad40
namespace f4m_14110ad40 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class TESForm;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};
typedef BSTTuple<BGSWorldLocation, float> LocationTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P, class Q> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

template<> template<>
// src: PC_PDB_2019 0x14110ad40
void BSTArray<LocationTuple, BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation, float>(
    unsigned aiStartIndex, unsigned aiCount, BGSWorldLocation aP0, float aP1)
{
    LocationTuple* next = static_cast<LocationTuple*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LocationTuple(aP0, aP1);
}
}   // namespace f4m_14110ad40
