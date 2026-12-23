// src/f4staging/f4blk_142520000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142528010
namespace f4m_142528010 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

namespace BSPathBuilderMeander {
struct NodeData {
    unsigned nodeIndex;
    NiPoint3 position;
};
}
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A aP0);
};

template<> template<>
// src: PC_PDB_2019 0x142528010
void BSTArray<BSPathBuilderMeander::NodeData, BSScrapArrayAllocator>::ConstructItems<const BSPathBuilderMeander::NodeData&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BSPathBuilderMeander::NodeData& aP0)
{
    typedef BSPathBuilderMeander::NodeData Item;
    Item* next = static_cast<Item*>(pData) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace f4m_142528010

// @f4 0x1425281a0
namespace f4m_1425281a0 {
extern uint8_t DAT_145c08da0[];
extern void FUN_1424891c0(uint64_t);
extern void FUN_1424cace0(uint64_t, uint64_t, uint64_t);

void FUN_1425281a0(int64_t argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8) + (argument2 & 0xffffffff) * 0x48;
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != 0) {
        FUN_1424cace0((uint64_t)(value1), (uint64_t)(argument4), (uint64_t)(DAT_145c08da0));
      }
      value1 = value1 + 0x48;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  FUN_1424891c0((uint64_t)(argument4));
  return;
}
}   // namespace f4m_1425281a0

// @f4 0x142528200
namespace f4m_142528200 {
struct FUN_142528200_Struct {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
};

extern "C" uint32_t FUN_142528200(FUN_142528200_Struct* self, uint8_t* value, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* data = self->data;
            uint8_t v = *value;
            if (data[i] == v) {
                idx = i;
            }
            ++i;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_142528200

// @f4 0x142528250
namespace f4m_142528250 {
struct Array_142528250 {
    void* unused0;
    uint8_t* data;
    void* unused10;
    uint32_t count;
};

// Returns the index of the first byte from `start` on that equals the key byte, or -1.
int FUN_142528250(const Array_142528250* array, const uint8_t* key, uint32_t start)
{
    int found = -1;
    for (uint32_t i = start; i < array->count && found == -1; ++i) {
        if (array->data[i] == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_142528250

// @f4 0x1425282a0
namespace f4m_1425282a0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_1425282a0(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1425282a0

// @f4 0x142528300
namespace f4m_142528300 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_142528300
{
    virtual ~SharedObject_142528300();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_142528300
{
    uint64_t unk00;                  // 0x00
    SharedObject_142528300* value;   // 0x08
    MapEntry_142528300* next;        // 0x10
};

// src: reasoned name
struct HashMap_142528300
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_142528300* buckets;     // 0x20
};

typedef void (*EntryCallback_142528300)(MapEntry_142528300* entry, SharedObject_142528300** value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_142528300(HashMap_142528300* map, EntryCallback_142528300 callback, bool freeBuckets)
{
    MapEntry_142528300* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    SharedObject_142528300* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_142528300

// @f4 0x1425283c0
namespace f4m_1425283c0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void* FUN_14028a4f0();
extern "C" bool FUN_140289100(void* table, void* buckets, uint32_t hash, const uint32_t* key, void** subject, uint8_t* result);
extern "C" void FUN_14028a780(void* table);

// The class virtual table installed by the factory.  src: RTTI (class key)
extern "C" uint8_t DAT_143031360[];

// The path builder registry: a header, then the counted table whose bucket block sits at 0x618.  src: reasoned name
struct PathRegistry {
    char pad00[0x618];
    void* buckets;  // 0x618
};

// The factory object registered by this constructor.  src: reasoned name
struct PathBuilderFactory {
    void* vtable;  // 0x00
};

// Registers the factory for the given class id, growing the table until it accepts it.  src: reasoned name
PathBuilderFactory* PathBuilderFactory_Init(PathBuilderFactory* self, uint32_t classId)
{
    *(void**)self = DAT_143031360;
    void* subject = self;
    __declspec(align(8)) uint32_t hash;
    // one-byte out flag of the table insert; only its address is passed
    uint8_t result;
    uint32_t key = classId;

    PathRegistry* registry = (PathRegistry*)((char*)FUN_14028a4f0() + 8);

    FUN_141b107a0(&hash, key, 0);
    uint32_t h = hash;

    while (!FUN_140289100(registry, registry->buckets, h, &classId, &subject, &result))
        FUN_14028a780(registry);

    return self;
}
}   // namespace f4m_1425283c0

// @f4 0x142528480
namespace f4m_142528480 {
void FUN_142528570(void* apThis);

void* FUN_142528480(void* apThis)
{
	FUN_142528570(apThis);
	return apThis;
}
}   // namespace f4m_142528480

// @f4 0x1425284a0
namespace f4m_1425284a0 {
struct InitializedOwner1425284a0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1425284a0* FUN_1425284a0(InitializedOwner1425284a0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1425284a0

// @f4 0x1425284d0
namespace f4m_1425284d0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1425284d0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1425284d0

// @f4 0x142528500
namespace f4m_142528500 {
void FUN_142528660(void* apThis);

void* FUN_142528500(void* apThis)
{
	FUN_142528660(apThis);
	return apThis;
}
}   // namespace f4m_142528500

// @f4 0x142528520
namespace f4m_142528520 {
struct InitializedOwner142528520 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142528520* FUN_142528520(InitializedOwner142528520* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142528520

// @f4 0x142528550
namespace f4m_142528550 {
void FUN_142528720(void* apThis);

void* FUN_142528550(void* apThis)
{
	FUN_142528720(apThis);
	return apThis;
}
}   // namespace f4m_142528550

// @f4 0x142528570
namespace f4m_142528570 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall FUN_141b10d00(void* scrap);
    bool __fastcall FUN_141b10d50(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _142528570_Functor {
    void* vtbl;
    void* target;
};

struct _142528570_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _142528570_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_142528570_Arr* __fastcall _142528570_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&size);
    _142528570_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (FUN_141b10d50(&size, &fn, (a > b) ? a : b, 4)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_142528570

// @f4 0x142528600
namespace f4m_142528600 {
struct InitializedOwner142528600 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142528600* FUN_142528600(InitializedOwner142528600* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142528600

// @f4 0x142528630
namespace f4m_142528630 {
struct InitializedOwner142528630 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142528630* FUN_142528630(InitializedOwner142528630* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142528630

// @f4 0x142528660
namespace f4m_142528660 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall FUN_141b10d00(void* scrap);
    bool __fastcall FUN_141b10d50(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _142528660_Functor {
    void* vtbl;
    void* target;
};

struct _142528660_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _142528660_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_142528660_Arr* __fastcall _142528660_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&size);
    _142528660_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (FUN_141b10d50(&size, &fn, (a > b) ? a : b, 12)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_142528660

// @f4 0x1425286f0
namespace f4m_1425286f0 {
struct InitializedOwner1425286f0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1425286f0* FUN_1425286f0(InitializedOwner1425286f0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1425286f0

// @f4 0x142528720
namespace f4m_142528720 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall FUN_141b10d00(void* scrap);
    bool __fastcall FUN_141b10d50(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _142528720_Functor {
    void* vtbl;
    void* target;
};

struct _142528720_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _142528720_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_142528720_Arr* __fastcall _142528720_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&size);
    _142528720_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (FUN_141b10d50(&size, &fn, (a > b) ? a : b, 1)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_142528720

// @f4 0x1425287b0
namespace f4m_1425287b0 {
void FUN_1425287f0(void* apThis);

void* FUN_1425287b0(void* apThis)
{
	FUN_1425287f0(apThis);
	return apThis;
}
}   // namespace f4m_1425287b0

// @f4 0x1425287d0
namespace f4m_1425287d0 {
struct WrappedMemberOwner;
void FUN_1425287f0(void* member);

struct WrappedMemberOwner
{
    void* unk00;
    void* member;

    WrappedMemberOwner* FUN_1425287d0();
};

// Initializes the member at +8 and returns the object; real name unknown.
WrappedMemberOwner* WrappedMemberOwner::FUN_1425287d0()
{
    FUN_1425287f0(&member);
    return this;
}
}   // namespace f4m_1425287d0

// @f4 0x1425287f0
namespace f4m_1425287f0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438a6c90;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1425287f0 {
    uint64_t payload[2];
    ScrapEntry_1425287f0* next;
};

struct ScrapStorage_1425287f0 {
    ScrapHeap* heap;
    ScrapEntry_1425287f0* entries;

    ScrapStorage_1425287f0() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1425287f0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1425287f0 storage;

    void ClearEntries() {
        ScrapEntry_1425287f0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_1425287f0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1425287f0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1425287f0::ScrapTable_1425287f0(uint32_t initialSize)
    : capacity(CalcPow2Cap_1425287f0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438a6c90),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1425287f0*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1425287f0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1425287f0

// @f4 0x142528930
namespace f4m_142528930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142528930(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142528930

// @f4 0x142528970
namespace f4m_142528970 {
void FUN_1425287f0(void*);

void* FUN_142528970(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1425287f0(ptr);
    return apArg1;
}
}   // namespace f4m_142528970

// @f4 0x1425289f0
namespace f4m_1425289f0 {
void FUN_142488da0(void* apThis);

void* FUN_1425289f0(void* apThis)
{
	FUN_142488da0(apThis);
	return apThis;
}
}   // namespace f4m_1425289f0

// @f4 0x142528a20
namespace f4m_142528a20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142528a20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142528a20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142528a20

// @f4 0x142528a50
namespace f4m_142528a50 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_142528a50(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_142528a50

// @f4 0x142528ab0
namespace f4m_142528ab0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142528ab0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142528ab0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142528ab0

// @f4 0x142528ae0
namespace f4m_142528ae0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142528ae0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142528ae0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142528ae0

// @f4 0x142528b10
namespace f4m_142528b10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142528b10();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142528b10()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142528b10

// @f4 0x142528b40
namespace f4m_142528b40 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_142528b40(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_142528b40

// @f4 0x142528ba0
namespace f4m_142528ba0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142528ba0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142528ba0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142528ba0

// @f4 0x142528bd0
namespace f4m_142528bd0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142528bd0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142528bd0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142528bd0

// @f4 0x142528c20
namespace f4m_142528c20 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_142528c20
{
    virtual ~SharedObject_142528c20();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_142528c20
{
    uint64_t unk00;                  // 0x00
    SharedObject_142528c20* value;   // 0x08
    MapEntry_142528c20* next;        // 0x10
};

// src: reasoned name
struct HashMap_142528c20
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_142528c20* buckets;     // 0x20
};

void FUN_141b14580(void* allocator, void* memory);
void FUN_142529d60(MapEntry_142528c20* entry, SharedObject_142528c20** value);

void FUN_142528c20(HashMap_142528c20* map)
{
    MapEntry_142528c20* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_142529d60(entry, &entry->value);
                    SharedObject_142528c20* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_142528c20

// @f4 0x142528e00
namespace f4m_142528e00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* FUN_142528e00(unsigned int flags);
};

void* IPathBuilderFactoryBase::FUN_142528e00(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142528e00

// @f4 0x142528e50
namespace f4m_142528e50 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* FUN_142528e50(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142528e50

// @f4 0x142528ed0
namespace f4m_142528ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425206a0(void*, int);

void* FUN_142528ed0(void* apArg1, int apArg2)
{
    FUN_1425206a0(apArg1, apArg2);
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
}   // namespace f4m_142528ed0

// @f4 0x142528f30
namespace f4m_142528f30 {
// The event sink's virtual table.
extern const void* const DAT_142d32b08[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_142528f30(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d32b08;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142528f30

// @f4 0x142528f80
namespace f4m_142528f80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424891c0(void*, int);

void* FUN_142528f80(void* apArg1, int apArg2)
{
    FUN_1424891c0(apArg1, apArg2);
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
}   // namespace f4m_142528f80

// @f4 0x142528fe0
namespace f4m_142528fe0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_142528fe0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_142528fe0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_142528fe0
