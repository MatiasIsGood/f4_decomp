// src/f4staging/f4blk_141da0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <emmintrin.h>
#include <utility>

// @f4 0x141da0650
namespace f4m_141da0650 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_141da0650(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_141da0650

// @f4 0x141da06c0
namespace f4m_141da06c0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141da06c0: hash a 64-bit value with the supplied seed.
uint32_t FUN_141da06c0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141da06c0

// @f4 0x141da06e0
namespace f4m_141da06e0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_141da06e0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141da06e0

// @f4 0x141da07b0
namespace f4m_141da07b0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_141da07b0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_141da07b0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141da07b0

// @f4 0x141da0870
namespace f4m_141da0870 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141da0870(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141da0870

// @f4 0x141da0930
namespace f4m_141da0930 {
extern void FUN_141b0f450(void* mgr, uint32_t* initState);
extern void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_141da0930(void* p, bool aligned) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, p, aligned);
}

struct RefObj_141da0930 {
    virtual ~RefObj_141da0930();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ImpactData_141da0930 {
    uint8_t unk00[0x30];
    RefObj_141da0930* obj;
};

struct ScatterEntry_141da0930 {
    void* key;
    ImpactData_141da0930* value;
    ScatterEntry_141da0930* next;
};

struct Deleter_141da0930 {};

struct ScatterTableBase_141da0930 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141da0930* sentinel;
    uint64_t unk18;
    ScatterEntry_141da0930* entries;

    void KillTable(Deleter_141da0930& fn, bool freeMem);
};

// src: PC_PDB_2019 0x141da0930
void ScatterTableBase_141da0930::KillTable(Deleter_141da0930& fn, bool freeMem) {
    ScatterEntry_141da0930* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                ImpactData_141da0930* d = cur->value;
                if (d) {
                    RefObj_141da0930* o = d->obj;
                    if (o) {
                        long c = _InterlockedDecrement(&o->refCount);
                        if (c == 0) {
                            o->DeleteThis();
                        }
                    }
                    BSFree_141da0930(d, true);
                }
                cur->next = 0;
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_141da0930(entries, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_141da0930

// @f4 0x141da0a40
namespace f4m_141da0a40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_141da4480(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141da0a40(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141da0a40(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_141da4480(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141da0a40

// @f4 0x141da0bb0
namespace f4m_141da0bb0 {
// Owner of the concurrent lookup table.  src: reasoned name — the routine reads a
// table pointer at +0x20 and waits on the owner between lookup attempts.
struct LookupOwner {
    uint8_t pad0[0x20];
    void* table;
};

// Compute a 32-bit hash of the key into out.  src: modding community.
void FUN_141b10830(uint32_t* out, void* key, int flags);

// Try one lookup attempt with the given hash; returns true when it succeeds.
// src: reasoned name (callee of FUN_141da0bb0).
bool FUN_141da0a40(void* owner, void* table, uint32_t hash, void* key, uint64_t arg3, uint64_t arg4);

// Wait for the table to become available for another attempt.  src: reasoned name.
void FUN_141da4e30(void* owner);

// Repeatedly try the table lookup for a key, waiting between attempts until it succeeds.
// src: reasoned name (FUN_141da0bb0; no RTTI or string binds this address, Q9).
void FUN_141da0bb0(LookupOwner* self, void** key, uint64_t arg3, uint64_t arg4)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    uint32_t bucketHash = hash;
    while (!FUN_141da0a40(self, self->table, bucketHash, key, arg3, arg4))
        FUN_141da4e30(self);
}
}   // namespace f4m_141da0bb0

// @f4 0x141da0c40
namespace f4m_141da0c40 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_141da28f0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_141da0c40(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_141da28f0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_141da0c40(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141da0c40

// @f4 0x141da0e00
namespace f4m_141da0e00 {
struct hkVector4_141da0e00
{
    __m128 m_quad;
};

struct hkTransform_141da0e00
{
    hkVector4_141da0e00 m_col0;
    hkVector4_141da0e00 m_col1;
    hkVector4_141da0e00 m_col2;
    hkVector4_141da0e00 m_translation;
};

struct QueryFilterData_141da0e00
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_141da0e00 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_141da0e00 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_141da0e00 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_141d9ea80(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_141da0e00* queryFilterData, void* targetShape, hkTransform_141da0e00* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_141da0e00(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_141da0e00* targetFilterData, void* queryInfo, const hkTransform_141da0e00* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_141da0e00 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_141d9ea80(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_141da0e00

// @f4 0x141da0f80
namespace f4m_141da0f80 {
struct hknpBodyId
{
    uint32_t value;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        void* pad00;                // 0x00
        uint32_t* bitWords;         // 0x08
        char pad10[8];
        uint32_t numBits;           // 0x18
        uint32_t pad1c;
        void* data;                 // 0x20
    };

    template <class T>
    T* getProperty(hknpBodyId bodyId, unsigned short key) const;

    char pad00[0x48];
    char propertyMap[0x10];         // 0x48
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
};

// src: PC_PDB_2019 0x141da0f80
template <class T>
T* hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    typedef hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > Map;
    PropertyBuffer* buffer = ((const Map*)propertyMap)->getWithDefault(key, 0);
    uint32_t id = bodyId.value;
    if (buffer && buffer->numBits > id)
    {
        if ((buffer->bitWords[(int)id >> 5] >> (id & 31)) & 1)
            return (T*)buffer->data + id;
    }
    return 0;
}

template void** hknpBodyManager::getProperty<void*>(hknpBodyId, unsigned short) const;
}   // namespace f4m_141da0f80

// @f4 0x141da0ff0
namespace f4m_141da0ff0 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void FUN_1414b2700(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_141da1060(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void FUN_141da0ff0(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063fbd0() { FUN_1414b28c0(&check); }
};

void World_14063fbd0::FUN_141da0ff0(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    FUN_141da1060(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_141da0ff0
