// src/f4staging/f4blk_140250000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1402570b0
namespace f4m_1402570b0 {
extern "C" void FUN_140259cd0(void* self, const char* name);
extern "C" void FUN_1402578a0(void* self, void* desc);
extern "C" void FUN_14025a620(void* self);
extern "C" const char DAT_1402570b0[];

struct Cls_1402570b0 {
    uint8_t unk00[0x80];
    uint8_t unk80;
};

extern "C" void FUN_1402570b0(Cls_1402570b0* self)
{
    uint8_t buf30[0x20];
    FUN_140259cd0(buf30, "TrimTriangleMeshes");
    struct {
        Cls_1402570b0* obj;
        uint32_t* value;
    } desc;
    uint32_t value = 0x258;
    desc.obj = self;
    desc.value = &value;
    FUN_1402578a0(&self->unk80, &desc);
    FUN_14025a620(buf30);
}
}   // namespace f4m_1402570b0

// @f4 0x140257120
namespace f4m_140257120 {
extern "C" {
    void FUN_142937efe(void* param);
}

int32_t FUN_140257120(void* param_rdi, void* param_rsi)
{
    FUN_142937efe(param_rsi);
    return 1;
}
}   // namespace f4m_140257120

// @f4 0x140257140
namespace f4m_140257140 {
uint32_t FUN_142937efe(void* first, void* second, void* third, void* fourth);

// Forward the incoming arguments to the queued worker and report success.
uint32_t FUN_140257140(void* first, void* second, void* third, void* fourth)
{
    FUN_142937efe(first, second, third, fourth);
    return 1;
}
}   // namespace f4m_140257140

// @f4 0x140257190
namespace f4m_140257190 {
// src: PC_PDB_2019 0x140257190

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

struct hknpBodyId
{
    unsigned int uiID;
    bool operator==(const hknpBodyId& arOther) const { return uiID == arOther.uiID; }
};

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.uiID, 0);
        const entry_type* pFound = 0;
        if (pTable) {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

struct CachedBody
{
    char pad00[0x18];
    bool bUsed;   // +0x18
    char pad19[0x1c - 0x19];
};

struct CollisionGeometryCache
{
    CachedBody* pBodies;                                  // +0x00 (BSTArray data)
    char pad08[0x18 - 0x08];
    BSTHashMap<hknpBodyId, unsigned int> kBodyMap;      // +0x18
};

struct MarkUsedBodiesClosure
{
    CollisionGeometryCache* pThis;
    unsigned int& ruiUsedCount;
};

int FUN_140257190(const MarkUsedBodiesClosure& arClosure, hknpBodyId aBodyId)
{
    unsigned int uiIndex;
    if (arClosure.pThis->kBodyMap.GetAt(aBodyId, uiIndex)) {
        arClosure.pThis->pBodies[uiIndex].bUsed = true;
        ++arClosure.ruiUsedCount;
    }
    return 1;
}
}   // namespace f4m_140257190

// @f4 0x140257250
namespace f4m_140257250 {
// Declarations of the two unnamed helpers used below.  Their addresses come from the pack's symbol map.
void FUN_141b10830(void* out, void* object, uint32_t flags);
void FUN_1402577d0(void* params, void* neighbor, uint32_t count, void* owner, void* result);

// The Flex triangle-array destructor is a named import in the game's symbol map.
extern "C" void flexDestroyTriangleMesh(void* mesh);

struct RefObject;

struct RefObjectVTable {
    void* unknown0;
    void* unknown8;
    void* unknown10;
    void (__fastcall* release)(RefObject* self);
};

// A word at +8 holds a 16-bit reference count and a 16-bit tag at +0xA.
union RefWord {
    volatile uint32_t value;
    struct {
        uint16_t count;
        uint16_t tag;
    } halves;
};

struct RefObject {
    RefObjectVTable* vtbl;
    RefWord refs;
    uint32_t trailing;
};

// Small parameter block reached at +0x50 of the generation object.
struct GenParams {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct GenState {
    int32_t f000;
    int32_t f004;
    int32_t f008;
    int32_t f00C;
    int32_t f010;
    int32_t f014;
    int32_t f018;
    int32_t f01C;
    int32_t f020;
    int32_t f024;
    int32_t f028;
    int32_t f02C;
    int32_t f030;
    int32_t f034;
    int32_t f038;
    int32_t f03C;
    int32_t f040;
    int32_t f044;
    int32_t f048;
    int32_t f04C;
    GenParams params;
    void* neighbor;

    int32_t f078;
    int32_t f07C;
    int32_t f080;
    int32_t f084;
    int32_t f088;
    int32_t f08C;
    int32_t f090;
    int32_t f094;
    int32_t f098;
    int32_t f09C;
    int32_t f0A0;
    int32_t f0A4;
    int32_t f0A8;
    int32_t f0AC;
    int32_t f0B0;
    int32_t f0B4;
    int32_t f0B8;
    int32_t f0BC;
    int32_t f0C0;
    int32_t f0C4;
    int32_t f0C8;
    int32_t f0CC;
    int32_t f0D0;
    int32_t f0D4;
    int32_t f0D8;
    int32_t f0DC;
    int32_t f0E0;
    int32_t f0E4;
    int32_t f0E8;
    int32_t f0EC;
    int32_t f0F0;
    int32_t f0F4;
    int32_t f0F8;
    int32_t f0FC;
    int32_t f100;
    int32_t f104;
    int32_t f108;
    int32_t f10C;
    int32_t f110;
    int32_t f114;
    int32_t f118;
    int32_t f11C;
    int32_t f120;
    int32_t f124;
    int32_t f128;
    int32_t f12C;
    int32_t f130;
    int32_t f134;
    int32_t f138;
    int32_t f13C;
    int32_t f140;
    int32_t f144;
    int32_t f148;
    int32_t f14C;
    int32_t f150;
    int32_t f154;
    int32_t f158;
    int32_t f15C;
    int32_t f160;
    int32_t f164;
    int32_t f168;
    int32_t f16C;
    int32_t f170;
    int32_t f174;
    int32_t f178;
    int32_t f17C;
    int32_t f180;
    int32_t f184;
    int32_t f188;
    int32_t f18C;
    int32_t f190;
    int32_t f194;
    int32_t f198;
    int32_t f19C;
    int32_t f1A0;
    int32_t f1A4;
    int32_t f1A8;
    int32_t f1AC;
    int32_t triangleLimit;

};

struct Counter {
    int32_t value;
};

struct TriangleOwner {
    RefObject* ref;
    int32_t refCount;
};

struct GenerationManager {
    GenState* state;
    Counter* counter;
};

// Reasoned name: it checks the triangle budget before releasing a Flex triangle mesh and its parameters.
// src: reasoned name from the flexDestroyTriangleMesh call and the generation-state layout
int32_t ReleaseFlexTriangles(GenerationManager* manager, void* mesh, TriangleOwner* owner, bool* succeeded)
{
    if ((int32_t)(manager->state->triangleLimit - owner->refCount) > manager->counter->value) {
        flexDestroyTriangleMesh(mesh);

        {
            RefObject* const ref = owner->ref;
            if (ref->refs.halves.tag != 0) {
                uint32_t oldValue;
                uint32_t newValue;
                do {
                    oldValue = ref->refs.value;
                    const uint32_t mixed = (oldValue - 1) ^ oldValue;
                    newValue = oldValue ^ (mixed & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&ref->refs.value, (long)newValue, (long)oldValue) != (long)oldValue);

                if ((uint16_t)newValue == 0)
                    ref->vtbl->release(ref);
            }
        }

        GenState* const state = manager->state;
        uint8_t outParams;
        uint32_t resultCount;
        FUN_141b10830(&resultCount, owner->ref, 0);

        FUN_1402577d0(&state->params, state->neighbor, resultCount, owner, &outParams);

        *succeeded = true;
    } else {
        *succeeded = false;
    }
    return 1;
}
}   // namespace f4m_140257250

// @f4 0x140257330
namespace f4m_140257330 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140257330(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140257330

// @f4 0x1402573b0
namespace f4m_1402573b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402573b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402573b0

// @f4 0x140257440
namespace f4m_140257440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140257440(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140257440

// @f4 0x140257490
namespace f4m_140257490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140257490(ManagedObject* const& object)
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
}   // namespace f4m_140257490

// @f4 0x140257510
namespace f4m_140257510 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140257510(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140257510

// @f4 0x140257530
namespace f4m_140257530 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140257530(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140257530

// @f4 0x140257700
namespace f4m_140257700 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140257700: hash a 64-bit value with the supplied seed.
uint32_t FUN_140257700(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140257700

// @f4 0x140257720
namespace f4m_140257720 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140257720(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140257720

// @f4 0x140257740
namespace f4m_140257740 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140257740: hash a 64-bit value with the supplied seed.
uint32_t FUN_140257740(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140257740

// @f4 0x140257760
namespace f4m_140257760 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140257760(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140257760

// @f4 0x140257780
namespace f4m_140257780 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_140257780(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140257780

// @f4 0x1402577a0
namespace f4m_1402577a0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_1402577a0(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1402577a0

// @f4 0x1402577d0
namespace f4m_1402577d0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402577d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402577d0

// @f4 0x1402578a0
namespace f4m_1402578a0 {
struct FlexTriangleMesh;
extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh*);
namespace BSCRC32 {
    void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
class hknpShape : public hkReferencedObject {};

namespace NVFlex {
class CollisionGeometryCache {
public:
    struct ShapeRef {
        const hknpShape* shape;
    };
    struct CachedShape {
        ShapeRef ref;
        int lastUsed;
    };
    struct MeshMap {
        struct Entry {
            ShapeRef key;
            FlexTriangleMesh* mesh;
            Entry* next;
        };
        unsigned metadata, capacity, freeCount, freeIndex;
        Entry* sentinel;
        void* allocator;
        Entry* entries;

        __forceinline void Remove(const ShapeRef& ref) {
            unsigned hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(ref.shape), 0);
            if (!entries)
                return;
            Entry* entry = entries + (hash & (capacity - 1));
            if (!entry->next)
                return;
            Entry* previous = 0;
            do {
                if (entry->key.shape == ref.shape) {
                    Entry* next = entry->next;
                    if (next == sentinel) {
                        if (previous)
                            previous->next = sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++freeCount;
                    return;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    };
    char objectInfoAndMap[72];
    void* meshMapState;
    MeshMap meshMap;
    char meshUsageAndArrays[312];
    int updateCounter;
};

struct TrimMeshes {
    CollisionGeometryCache* cache;
    const int* maxAge;

    __forceinline bool operator()(FlexTriangleMesh* mesh, CollisionGeometryCache::CachedShape shape) const {
        if (cache->updateCounter - shape.lastUsed <= *maxAge)
            return false;
        flexDestroyTriangleMesh(mesh);
        shape.ref.shape->removeReference();
        cache->meshMap.Remove(shape.ref);
        return true;
    }
};
}

struct BSTScatterTableDefaultKVStorage;
template<class Key> struct BSTScatterTableDefaultHashPolicy;
template<class Key, class Value, class Storage> struct BSTScatterTableEntry;
template<class Entry> struct BSTScatterTableHeapAllocator;
template<class Key, class Value, class Storage, class Hash, class Alloc, unsigned Alignment>
struct BSTScatterTableTraits;

typedef NVFlex::CollisionGeometryCache::CachedShape CachedShape;
typedef BSTScatterTableEntry<FlexTriangleMesh*, CachedShape, BSTScatterTableDefaultKVStorage> MeshEntry;
typedef BSTScatterTableTraits<FlexTriangleMesh*, CachedShape, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<FlexTriangleMesh*>, BSTScatterTableHeapAllocator<MeshEntry>, 8> MeshTraits;

template<class Traits> class BSTScatterTableBase;
template<> class BSTScatterTableBase<MeshTraits> {
    struct Entry {
        FlexTriangleMesh* key;
        CachedShape value;
        Entry* next;
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    struct Iterator {
        Entry* entry;
        Entry* last;
    };
    static bool IsEmpty(Entry* p, Entry* stop) {
        return p < stop && !p->next;
    }
    static Entry* Seek(Entry* p, Entry* stop) {
        while (IsEmpty(p, stop)) ++p;
        return p;
    }
protected:
    template<class Predicate> void ConditionalRemoveImpl(const Predicate& aFunctor);
};

// The two captured pointers supply the cache and age limit for the removal predicate.
template<>
// src: PC_PDB_2019 0x1402578a0
void BSTScatterTableBase<MeshTraits>::ConditionalRemoveImpl(const NVFlex::TrimMeshes& aFunctor)
{
    Entry* first = 0;
    Entry* bound = 0;
    if (entries) {
        bound = entries + capacity;
        first = Seek(entries, bound);
    }
    Iterator iter;
    iter.entry = first;
    iter.last = bound;
    Entry*& curr = iter.entry;
    Entry* limit = iter.last;
    Entry* end = entries ? entries + capacity : 0;
    while (curr != end) {
        if (aFunctor(curr->key, curr->value)) {
            Entry* following = curr;
            Entry* next = curr->next;
            if (next) {
                Entry* removed;
                if (next == sentinel) {
                    unsigned hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(curr->key), 0);
                    Entry* previous = entries + (hash & (capacity - 1));
                    if (previous != curr) {
                        while (previous->next != curr)
                            previous = previous->next;
                        previous->next = sentinel;
                    }
                    removed = curr;
                    ++following;
                } else {
                    curr->key = next->key;
                    curr->value = next->value;
                    curr->next = next->next;
                    removed = next;
                    if (next < curr)
                        ++following;
                }
                removed->next = 0;
                ++freeCount;
            }
            curr = Seek(following, limit);
        } else {
            do {
                ++curr;
            } while (IsEmpty(curr, limit));
        }
    }
}
}   // namespace f4m_1402578a0

// @f4 0x140257b30
namespace f4m_140257b30 {
class Visitor
{
public:
    uint32_t FUN_140257190(uint32_t value);
};

class ValueArray
{
public:
    uint32_t FUN_140257b30(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140257b30(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140257190(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140257b30

// @f4 0x140257ba0
namespace f4m_140257ba0 {
// addr: 0x140257ba0
// src: reasoned from PC_PDB_2019 0x140257ba0 (BSTScatterTableBase ForEachImpl, CollisionGeometryCache)
// Visits the used slots of a collision-geometry scatter table and destroys
// each cached triangle mesh.

struct FlexTriangleMesh;

struct CachedShape_140257ba0
{
    unsigned long long m_unk00;
    unsigned long long m_unk08;
};

struct FlexEntry_140257ba0
{   static bool IsSlotUnused(const FlexEntry_140257ba0* apEntry, const FlexEntry_140257ba0* apEnd) { return apEntry < apEnd && apEntry->next == nullptr; }
    FlexTriangleMesh* key;           // +0x00
    CachedShape_140257ba0 value;     // +0x08
    FlexEntry_140257ba0* next;       // +0x18
};  // size 0x20

struct FlexTable_140257ba0
{
    unsigned int m_unk00;              // +0x00
    unsigned int m_uiCapacity;         // +0x04
    unsigned int m_unk08;              // +0x08
    unsigned int m_unk0C;              // +0x0C
    unsigned int m_unk10;              // +0x10
    unsigned int m_unk14;              // +0x14
    unsigned int m_unk18;              // +0x18
    unsigned int m_unk1C;              // +0x1C
    const FlexEntry_140257ba0* m_pTable; // +0x20
};

extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh* apMesh);

void FUN_140257ba0(const FlexTable_140257ba0* apTable)
{
    const FlexEntry_140257ba0* pEntry = nullptr;
    const FlexEntry_140257ba0* pEnd = nullptr;
    if (apTable->m_pTable)
    {
        pEntry = apTable->m_pTable;
        pEnd = apTable->m_pTable + apTable->m_uiCapacity;
        while (FlexEntry_140257ba0::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const FlexEntry_140257ba0* pEnd2 = nullptr;
    if (apTable->m_pTable)
        pEnd2 = apTable->m_pTable + apTable->m_uiCapacity;
    while (pEntry != pEnd2)
    {
        flexDestroyTriangleMesh(pEntry->key);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
    }
}
}   // namespace f4m_140257ba0

// @f4 0x140257c90
namespace f4m_140257c90 {
struct Key;
struct Value;

struct HashEntry
{
    const Key* key;
    Value* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t entryCount;
    const HashEntry* chainEnd;

    const HashEntry* Find(const HashEntry* entries, uint32_t hash, const Key* const& key) const
    {
        const HashEntry* found = 0;
        if (entries)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
            const HashEntry* entry = entries + index;
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool FUN_140257c90(const HashTable* table, const HashEntry* entries, uint32_t hash,
                  const Key* const& key, Value*& value)
{
    const HashEntry* entry = table->Find(entries, hash, key);
    const bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140257c90

// @f4 0x140257d70
namespace f4m_140257d70 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* mgr, uint32_t* initFlag);
void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

struct ScatterValue {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
};

struct ScatterEntry {  // src: reasoned
    uint64_t key;
    ScatterValue value;
    ScatterEntry* next;
};

struct ScatterTable {  // src: reasoned
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSentinel;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    typedef void (*EntryCallback)(uint64_t* key, ScatterValue* value);

    void FreeBuffer(void* ptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    }

    void FUN_140257d70(EntryCallback callback, bool deallocate);  // src: reasoned
};

void ScatterTable::FUN_140257d70(EntryCallback callback, bool deallocate) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t remaining = capacity;
        while (remaining != 0) {
            --remaining;
            if (cur->next) {
                callback(&cur->key, &cur->value);
                cur->next = nullptr;
            }
            ++cur;
        }
        if (deallocate) {
            FreeBuffer(entries);
            capacity = 0;
            entries = nullptr;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeSentinel = capacity;
}
}   // namespace f4m_140257d70

// @f4 0x140257e30
namespace f4m_140257e30 {
struct Entry
{
    uint64_t key;
    uint64_t value;
    void* resource;
};

struct EntryTable
{
    uint32_t flags;
    uint32_t count;
    uint32_t firstFree;
    uint32_t nextFree;
    void* allocator;
    uint64_t generation;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeEntries(void* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_140257e30(EntryTable* table, void (*release)(Entry*, uint64_t*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->count;
        while (remaining)
        {
            --remaining;
            if (entry->resource)
            {
                release(entry, &entry->value);
                entry->resource = 0;
            }
            ++entry;
        }
        if (freeStorage)
        {
            FreeEntries(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->firstFree = table->count;
    table->nextFree = table->count;
}
}   // namespace f4m_140257e30

// @f4 0x140257ef0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140257ef0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140257ef0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140257ef0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140257fb0
namespace f4m_140257fb0 {
typedef const char* _Key_140257fb0;
struct _Val_140257fb0 { uint64_t a; uint64_t b; };
struct _Entry_140257fb0 { _Key_140257fb0 key; _Val_140257fb0 val; _Entry_140257fb0* next; };

extern "C" {
    _Entry_140257fb0* FUN_14025b9b0(void* table, _Entry_140257fb0* entries);
    void FUN_141b10830(uint32_t* outHash, _Key_140257fb0 key, uint32_t seed);
}

static inline void FillEntry_140257fb0(_Entry_140257fb0* dst, _Key_140257fb0 key, const _Val_140257fb0& val, _Entry_140257fb0* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_140257fb0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_140257fb0* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_140257fb0(_Entry_140257fb0* entries, uint32_t hash, const _Key_140257fb0& key, const _Val_140257fb0& val);
};

bool _Table_140257fb0::Insert_140257fb0(_Entry_140257fb0* entries, uint32_t hash, const _Key_140257fb0& key, const _Val_140257fb0& val) {
    bool inserted = false;
    if (entries) {
        _Entry_140257fb0* slot = &entries[(capacity - 1) & hash];
        _Key_140257fb0 k = key;
        if (!slot->next) {
            FillEntry_140257fb0(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_140257fb0* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_140257fb0* spare = FUN_14025b9b0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, slot->key, 0);
                    _Entry_140257fb0* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_140257fb0(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_140257fb0* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_140257fb0), slot, sizeof(_Entry_140257fb0));
                        prev->next = spare;
                        FillEntry_140257fb0(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140257fb0
