// src/f4staging/f4blk_140250000_6_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "BSTArray_inst.h"

// @f4 0x1402567f0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402567f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};
static_assert(sizeof(hknpBodyId) == 4, "body handle");

class hknpShape;

// src: PC_PDB_2019 0x1414dc300
struct hknpCollisionFlags : public hkFlags<void, int> {};
// src: PC_PDB_2019 0x14175a0d0
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> {};
// src: PC_PDB_2019 0x1414b15c0
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> {};

// src: PC_PDB_2019 0x1414b8e70
class hknpBody {
public:
    enum Flags { kStatic = 1 };
    enum SpuFlagsEnum : unsigned char;
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    unsigned char m_qualityId; // hknpBodyQualityId occupies one byte.
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned __int64 m_userData;
};
static_assert(offsetof(hknpBody, m_flags) == 0x40, "collision flags");
static_assert(offsetof(hknpBody, m_shape) == 0x48, "shape pointer");

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpBSWorld {
public:
    void FUN_141d6d8d0() const; // Begin the read scope.
    void FUN_141d6d8f0() const; // unmarkForRead
    void FUN_141d6d8b0() const; // unmarkForWrite

    const hknpBody& getBody(hknpBodyId id) const {
        struct ScopedRead {
            hknpThreadSafetyCheck& check;
            explicit ScopedRead(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
            ~ScopedRead() { check.releaseReadAccess(); }
        } lock(threadCheck);
        const hknpBody& result = bodies[static_cast<int>(id.value())];
        return result;
    }

    // Partial view of the world storage used by the inlined body lookup.
    unsigned char worldData[32];
    const hknpBody* bodies;
    unsigned char simulationData[1640];
    mutable hknpThreadSafetyCheck threadCheck;
};

extern __declspec(thread) bool DAT_146a8d539;

class ScopedWorldAccess {
public:
    enum Mode { kRead, kWrite, kNone };

    explicit ScopedWorldAccess(const hknpBSWorld* inWorld) : world(inWorld), mode(kRead) {
        if (!DAT_146a8d539) {
            world->FUN_141d6d8d0();
        } else {
            world = 0;
            mode = kNone;
        }
    }

    ~ScopedWorldAccess() {
        if (world) {
            if (mode == kRead)
                world->FUN_141d6d8f0();
            else
                world->FUN_141d6d8b0();
        }
    }
private:
    const hknpBSWorld* world;
    Mode mode;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

struct BSTScatterTableDefaultKVStorage {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.value(), 0);
        return hash;
    }
};
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template<class Entry> struct BSTScatterTableHeapAllocator {
    Entry* entries;
};
template<class K, class V, class Storage, class Hash, class Alloc, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::HashPolicy HashPolicy;
    struct NoOpPreviousValueFunctor {};

    template<class Functor> bool SetAt(Entry*, unsigned int, const Key&, const Value&, Functor&);

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry;
        bool ok = Find(key, entry);
        if (ok) value = entry->value;
        return ok;
    }
    bool Find(const Key& key, const Entry*& result) const {
        const unsigned int hash = HashPolicy::Hash(key);
        result = 0;
        if (allocator.entries) {
            const Entry* entry = &allocator.entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result != 0;
    }

    unsigned int unknown00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned int minimumSize;
    typename Traits::Allocator allocator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void Set(const Key& key, const Value& value, unsigned int hash) {
        NoOpPreviousValueFunctor ignore;
        while (!SetAt(allocator.entries, hash, key, value, ignore))
            Rehash();
    }
private:
    void Rehash();
};

union FlexCollisionGeometry;
struct NiPoint3;
struct NiPoint4;

namespace NVFlex {
struct Quaternion;
struct Triangle;

namespace timer { class CPU; }
template<class T> class Timer {
public:
    explicit Timer(const char*);
    ~Timer();
private:
    const char* name;
    double start;
    bool profiling;
};

const hknpBSWorld* getHavokWorld();

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo {
    unsigned int ng;
    unsigned int ns;
    unsigned int g0;
    unsigned int s0;
    unsigned int idx;
    hknpBodyId bodyId;
    bool keepInCache;
    bool isStatic;
};
static_assert(__alignof(CollisionObjectInfo) == 4, "collision alignment");
static_assert(offsetof(CollisionObjectInfo, ng) == 0, "ng");
static_assert(offsetof(CollisionObjectInfo, ns) == 4, "ns");
static_assert(offsetof(CollisionObjectInfo, g0) == 8, "g0");
static_assert(offsetof(CollisionObjectInfo, s0) == 12, "s0");
static_assert(offsetof(CollisionObjectInfo, idx) == 16, "idx");
static_assert(offsetof(CollisionObjectInfo, bodyId) == 20, "bodyId");
static_assert(offsetof(CollisionObjectInfo, keepInCache) == 24, "keepInCache");
static_assert(offsetof(CollisionObjectInfo, isStatic) == 25, "isStatic");

typedef BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage> BodyEntry;
typedef BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BodyEntry>, 8> BodyTraits;

// src: PC_PDB_2019 0x14026ad90
class PinnedArrayAllocator {
public:
    void* pBuffer;
    unsigned int uiAllocSize;
};
static_assert(sizeof(PinnedArrayAllocator) == 16, "pinned buffer");
static_assert(offsetof(PinnedArrayAllocator, uiAllocSize) == 8, "capacity");
struct BodyMap {
    uint64_t unknown00;
    BSTScatterTableBase<BodyTraits> table;
};
static_assert(sizeof(BodyMap) == 0x30, "body map");
static_assert(sizeof(CollisionObjectInfo) == 0x1c, "collision record");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
static_assert(offsetof(hknpBody, m_timAngle) == 0x73, "angular motion");
static_assert(offsetof(hknpBody, m_maxTimDistance) == 0x74, "linear motion");
static_assert(offsetof(hknpBSWorld, threadCheck) == 0x690, "read check");
class CollisionGeometryCache {
public:
    void GetCollisionGeometry(const hknpShape&, float, const hkTransformf&, float, bool, CollisionObjectInfo&);
    void GetCollisionGeometries(float flexRadius, const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd);

private:
    BSTArray<CollisionObjectInfo, BSTArrayHeapAllocator> objectInfoArray;
    BodyMap objectMap;
    unsigned char meshMaps[0xa8 - 0x48]; // meshMap and meshUsage are unused here.
    BSTArray<Triangle, PinnedArrayAllocator> triangleIndices;
    BSTArray<NiPoint3, PinnedArrayAllocator> triangleVertices;
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> shapeGeometries;
    BSTArray<int, PinnedArrayAllocator> shapeFlags;
    BSTArray<int, PinnedArrayAllocator> shapeOffsets;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMins;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMaxs;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapeRotations;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePrevPositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapePrevRotations;
    int updateCounter;
};

// src: PC_PDB_2019 0x1402567f0
void CollisionGeometryCache::GetCollisionGeometries(float flexRadius,
    const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd)
{
    static_assert(sizeof(CollisionGeometryCache) == 0x1b8, "cache");
    static_assert(offsetof(CollisionGeometryCache, objectMap) == 0x18, "object map");
    static_assert(offsetof(CollisionGeometryCache, shapeGeometries) == 0xd8, "geometry");
    static_assert(offsetof(CollisionGeometryCache, shapeFlags) == 0xf0, "flags");
    static_assert(offsetof(CollisionGeometryCache, updateCounter) == 0x1b0, "update counter");
    Timer<timer::CPU> t("NVFlex::CollisionGeometryCache::GetCollisionGeometries");
    const hknpBSWorld* world = getHavokWorld();
    if (!world)
        return;

    for (ptrdiff_t i = 0, count = bodiesToAdd.size; i < count; ++i) {
        hknpBodyId current = static_cast<const hknpBodyId*>(bodiesToAdd.QBuffer())[i];
        // Q14: Keep the by-reference insertion key separate from the body lookup value.
        const hknpBodyId aBodyId = current;
        ScopedWorldAccess access(world);
        const hknpBody& body = world->getBody(current);

        unsigned int infoIdx;
        const bool found = objectMap.table.GetAt(current, infoIdx);
        bool cached;
        CollisionObjectInfo* object;

        bool skipProcess = false;
        if (found) {
            cached = true;
            object = static_cast<CollisionObjectInfo*>(objectInfoArray.QBuffer()) + infoIdx;
            const bool moved = body.m_timAngle > 0 || body.m_maxTimDistance > 0;
            skipProcess = object->isStatic || !moved;
        } else {
            cached = false;
            unsigned int position;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&objectInfoArray);
                position = objectInfoArray.AddUninitialized(allocator,
                    objectInfoArray.QAllocSize(), sizeof(CollisionObjectInfo));
            }
            const unsigned int keyIndex = position;
            // Begin the record lifetime in the uninitialized array slot.
            CollisionObjectInfo* slot = static_cast<CollisionObjectInfo*>(objectInfoArray.QBuffer()) + keyIndex;
            object = new (slot) CollisionObjectInfo;

            // Q14: The two field references and assignment order preserve the MSVC 2012 schedule.
            // The keepInCache reference writes a separate field never accessed through record.
            bool& keepInCache = object->keepInCache;
            {
                CollisionObjectInfo* __restrict record = object;
                unsigned int& geometryCount = record->ng;
                record->bodyId = current;
                record->idx = position;
                record->g0 = shapeGeometries.size;
                geometryCount = 0;
                record->s0 = shapeFlags.size;
                keepInCache = false;
                record->isStatic = body.m_flags.anyIsSet(hknpBody::kStatic) != 0;
            }

            const unsigned int hash = BodyTraits::HashPolicy::Hash(current);
            objectMap.table.Set(aBodyId, keyIndex, hash);
        }

        if (!skipProcess) {
            object->ns = 0;
            hkTransformf trans(body.m_transform);
            GetCollisionGeometry(*body.m_shape, flexRadius, trans, 1.0f, cached, *object);
        }
    }
}

} // namespace NVFlex
}   // namespace f4m_1402567f0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
