// src/f4staging/f4blk_1414d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1414d0030
namespace f4m_1414d0030 {
struct Result { char data[0x20]; };
struct Cache {
    int FUN_1416e4450();
    void FUN_1416e41c0(Result*);
};
struct Builder { void FUN_1414d36f0(void* owner, Cache* cache); };
struct Owner {
    char pad[0x10]; Cache cache; char pad2[0x23]; int state; char pad3[0x4c0 - 0x38]; Builder builder;
    Result FUN_1414d0030();
};
Result Owner::FUN_1414d0030() {
    if (state == 0x7fffffff) {
        if (cache.FUN_1416e4450() == 0) {
            builder.FUN_1414d36f0(this, &cache);
            cache.FUN_1416e4450();
        }
    }
    Result r;
    cache.FUN_1416e41c0(&r);
    return r;
}
}   // namespace f4m_1414d0030

// @f4 0x1414d00a0
namespace f4m_1414d00a0 {
extern void FUN_1414d37c0(uint64_t, uint64_t, uint64_t);
extern void FUN_141761b30(uint64_t, uint64_t);
extern uint32_t FUN_141761c10(uint64_t);

uint64_t FUN_1414d00a0(int64_t argument1,uint64_t argument2)
{
  int value1;

  if ((*(int *)(argument1 + 0x13c) == 0x7fffffff) &&
     (value1 = FUN_141761c10((uint64_t)(argument1 + 0x120)), value1 == 0)) {
    FUN_1414d37c0((uint64_t)(argument1 + 0x540), (uint64_t)(argument1), (uint64_t)(argument1 + 0x120));
    FUN_141761c10((uint64_t)(argument1 + 0x120));
  }
  FUN_141761b30((uint64_t)(argument1 + 0x120), (uint64_t)(argument2));
  return argument2;
}
}   // namespace f4m_1414d00a0

// @f4 0x1414d0120
namespace f4m_1414d0120 {
class World;

// Index of a motion slot; 0x7fffffff marks an invalid index.
struct MotionId
{
    uint32_t value;

    MotionId() {}
};

struct MotionManager
{
    void* unk00;
    void* motions;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t firstFree;

    int FUN_14175f480();
    MotionId FUN_14175f1b0();
};

struct MotionBufferFullSignal
{
    void FUN_1414d3890(World* world, MotionManager* manager);
};

class World
{
public:
    MotionId FUN_1414d0120();

    MotionManager* GetMotionManager()
    {
        return reinterpret_cast<MotionManager*>(reinterpret_cast<uint8_t*>(this) + 0xd8);
    }
    MotionBufferFullSignal* GetMotionBufferFullSignal()
    {
        return reinterpret_cast<MotionBufferFullSignal*>(reinterpret_cast<uint8_t*>(this) + 0x4f0);
    }
};

// Allocates a motion slot; when none is free, compacts the buffer and, if nothing was reclaimed, fires the
// buffer-full signal so listeners can release motions before compacting again.
MotionId World::FUN_1414d0120()
{
    if (GetMotionManager()->firstFree == 0x7fffffff)
    {
        if (GetMotionManager()->FUN_14175f480() == 0)
        {
            GetMotionBufferFullSignal()->FUN_1414d3890(this, GetMotionManager());
            GetMotionManager()->FUN_14175f480();
        }
    }
    return GetMotionManager()->FUN_14175f1b0();
}
}   // namespace f4m_1414d0120

// @f4 0x1414d0390
namespace f4m_1414d0390 {
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct PointerArray
{
    void** data;
    int count;
    int capacity;
    void FUN_1414d0390(Allocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void PointerArray::FUN_1414d0390(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0390

// @f4 0x1414d03f0
namespace f4m_1414d03f0 {
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct FloatArray
{
    float* data;
    int count;
    int capacity;
    void FUN_1414d03f0(Allocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void FloatArray::FUN_1414d03f0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d03f0

// @f4 0x1414d0450
namespace f4m_1414d0450 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void ReleaseMemory();
    virtual void GetClass();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void Release()
    {
        if (state.ownership)
        {
            long expected;
            long desired;
            do
            {
                expected = state.word;
                desired = (expected & ~0xffffL) | ((expected - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);

            if (!static_cast<uint16_t>(desired))
                DeleteThis();
        }
    }
};

struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* storage, uint32_t bytes);
};

struct ObjectEntry
{
    ReferencedObject* object;
    uint64_t userData;
};

struct ObjectArray
{
    ObjectEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_1414d0450(Allocator* allocator);
};

void ObjectArray::FUN_1414d0450(Allocator* allocator)
{
    int64_t index = count - 1;
    if (index >= 0)
    {
        ObjectEntry* entry = entries + index;
        do
        {
            ReferencedObject* object = entry->object;
            if (object)
                object->Release();
            entry->object = 0;
            --entry;
        } while (--index >= 0);
    }
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
        allocator->Free(entries, (capacity & 0x3fffffff) * sizeof(ObjectEntry));
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414d0450

// @f4 0x1414d0520
namespace f4m_1414d0520 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_1414d0520(MemoryInterface& memory);
};
void Buffer::FUN_1414d0520(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1414d0520

// @f4 0x1414d0570
namespace f4m_1414d0570 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_1414d0570(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1414d0570(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0570

// @f4 0x1414d05d0
namespace f4m_1414d05d0 {
// Empties an hkArray of 32-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

struct Element32
{
    unsigned char unknown000[0x20];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_1414d05d0(hkMemoryAllocator& allocator);

    Element32* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_1414d05d0(hkMemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element32));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_1414d05d0

// @f4 0x1414d0630
namespace f4m_1414d0630 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_1414d0630(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1414d0630(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0630

// @f4 0x1414d0690
namespace f4m_1414d0690 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_1414d0690(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1414d0690(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0690

// @f4 0x1414d06f0
namespace f4m_1414d06f0 {
struct hknpBodyId
{
    int value() const { return (int)m_serialAndIndex; }
    bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

class hknpBody
{
public:
    uint64_t m_transform0;
    uint64_t m_transform8;
    uint64_t m_transform10;
    uint64_t m_transform18;
    uint64_t m_transform20;
    uint64_t m_transform28;
    uint64_t m_transform30;
    uint64_t m_transform38;
    unsigned int m_flags;                  // 40
    unsigned int m_collisionFilterInfo;    // 44
    const void* m_shape;                   // 48
    uint64_t m_aabb0;                      // 50
    uint64_t m_aabb8;                      // 58
    hknpBodyId m_id;                       // 60
    hknpBodyId m_nextAttachedBodyId;       // 64
    unsigned int m_motionId;               // 68
    unsigned int m_broadPhaseId;           // 6c
    uint64_t unk70;
    uint64_t unk78;
    uint64_t m_motionToBodyRotation;       // 80
    uint64_t m_userData;                   // 88
};

class hknpMotion
{
public:
    float m_centerOfMassAndMassFactor[4];  // 00
    float m_orientation[4];                // 10
    uint64_t m_inverseInertia;             // 20
    hknpBodyId m_firstAttachedBodyId;      // 28
};

class hknpWorldEx
{
public:
    void _detachBodyFromMotion(hknpBody* __restrict body, hknpBodyId bodyId, hknpMotion* __restrict motion);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hknpBody* m_bodies;   // 20
};

// src: PC_PDB_2019 0x1414d06f0
void hknpWorldEx::_detachBodyFromMotion(hknpBody* __restrict body, hknpBodyId bodyId, hknpMotion* __restrict motion)
{
    hknpBodyId prevId = body->m_nextAttachedBodyId;
    while (m_bodies[prevId.value()].m_nextAttachedBodyId != bodyId)
        prevId = m_bodies[prevId.value()].m_nextAttachedBodyId;
    hknpBody* prev = &m_bodies[prevId.value()];
    if (prev == body)
    {
        motion->m_firstAttachedBodyId.m_serialAndIndex = 0x7fffffff;
    }
    else
    {
        prev->m_nextAttachedBodyId = body->m_nextAttachedBodyId;
        motion->m_firstAttachedBodyId = prevId;
    }
    body->m_nextAttachedBodyId = bodyId;
}
}   // namespace f4m_1414d06f0

// @f4 0x1414d0780
namespace f4m_1414d0780 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const void* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x1414d0780
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414d0780

// @f4 0x1414d0920
namespace f4m_1414d0920 {
void FUN_1414d0920(int64_t a1,int64_t *a2,int64_t *a3,uint64_t *a4, int64_t *a5,uint16_t *a6,uint64_t *a7,uint64_t a8, char a9,uint64_t a10,uint64_t a11)
{
    int v1;
    int64_t *v2;
    char v3;
    int v4;
    uint64_t v5;
    struct { uint16_t f0 [2]; uint32_t f1; uint64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t *f7; } m_s98;
    struct { uint16_t f0 [2]; uint32_t f1; int64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t f7; } m_s60;

    v2 = (int64_t *)*a3;
    if (v2 != (int64_t *)0x0) {
        m_s60.f0[0] = (uint16_t)a3[1];
        m_s60.f1 = *(uint32_t *)((int64_t)a3 + 0xc);
        m_s60.f2 = a3[2];
        m_s60.f3 = *a4;
        m_s60.f4 = a4[1];
        m_s60.f5 = a4[2];
        m_s60.f6 = *(uint32_t *)(a4 + 3);
        m_s60.f7 = a3[4];
        m_s98.f0[0] = *a6;
        m_s98.f1 = *(uint32_t *)(a6 + 2);
        m_s98.f2 = *(uint64_t *)(a6 + 4);
        m_s98.f3 = *a7;
        m_s98.f4 = a7[1];
        m_s98.f5 = a7[2];
        m_s98.f6 = *(uint32_t *)(a7 + 3);
        m_s98.f7 = a5;
        v3 = (*(char (**)(int64_t *, uint64_t, bool, uint16_t *, uint16_t *))(*v2 + 0x28))(v2,2,a9 == '\0',m_s60.f0,m_s98.f0);
        if (v3 == '\0') {
            return;
        }
    }
    v5 = (*(uint64_t (**)(int64_t *))(*(int64_t *)a3[4] + 0x20))((int64_t *)a3[4]);
    v1 = *(int *)(*a2 + (int64_t)(int)v5 * 4);
    v4 = (*(int (**)(int64_t *))(*a5 + 0x20))(a5);
    (*(void (**)(int64_t *, int64_t *, uint64_t *, int64_t *, uint16_t *, uint64_t *, uint64_t, char, uint64_t, uint64_t))(a1 + ((int64_t)*(int *)(*a2 + (int64_t)v4 * 4) + (int64_t)v1 * 0xb) * 8))(a2,a3,a4,a5,a6,a7,a8,a9,a10,a11);
    return;
}
}   // namespace f4m_1414d0920

// @f4 0x1414d0ad0
namespace f4m_1414d0ad0 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void FUN_1414d7140(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* FUN_1414d0ad0(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        FUN_1414d7140(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_1414d0ad0

// @f4 0x1414d0b40
namespace f4m_1414d0b40 {
struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1414d0b40(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(source, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_1414d0b40

// @f4 0x1414d0ba0
namespace f4m_1414d0ba0 {
// Reference: saved FNV Havok inertia-tensor expandOne helper. Target 144-byte record and vector constants independently bound; field8 remains untouched.
extern const __m128 DAT_143828620,DAT_143828630,DAT_143828640;
struct Vector {__m128 value;Vector(){}Vector(__m128 v):value(v){}Vector& operator=(const Vector& other){value=other.value;return *this;}};
struct Matrix {Vector first,second,third,translation;void Reset(){first=Vector(DAT_143828620);second=Vector(DAT_143828630);third=Vector(DAT_143828640);translation=Vector(_mm_setzero_ps());}};
struct Entry {void* field0;void* field8;__m128 field10,field20,field30,field40;Matrix matrix;Entry(){memset(&field0,0,sizeof(field0));__m128 zero=_mm_setzero_ps();field10=zero;field20=zero;field30=zero;field40=zero;matrix.Reset();}};
struct Heap;struct Array;extern void FUN_1414d7200(Heap*,Array*,int);
struct Array {Entry* data;int count,capacity;Entry& FUN_1414d0ba0(Heap&);};
Entry& Array::FUN_1414d0ba0(Heap& heap){if(count==(capacity&0x3fffffff))FUN_1414d7200(&heap,this,sizeof(Entry));Entry* p=data+count;::new(p)Entry;return data[count++];}
}   // namespace f4m_1414d0ba0

// @f4 0x1414d0c40
namespace f4m_1414d0c40 {
struct VisitContext;
struct TaggedNode;

struct TaggedLink {
    union {
        uintptr_t bits;
        uint8_t flags;
    };

    TaggedNode* Node() const {
        return reinterpret_cast<TaggedNode*>(bits & ~uintptr_t(3));
    }

    bool IsRemoved() const {
        return (flags & 3) != 0;
    }

    void SetNode(TaggedNode* node) {
        bits = reinterpret_cast<uintptr_t>(node) | (static_cast<uint32_t>(bits) & 3);
    }

    void BeginVisit() {
        bits &= ~uintptr_t(2);
        bits |= 1;
    }

    void EndVisit() {
        bits &= ~uintptr_t(3);
    }
};

struct TaggedNode {
    virtual ~TaggedNode();
    virtual void Reset();
    virtual void Visit(VisitContext* context);
    TaggedLink next;
};

struct TaggedList {
    TaggedLink head;
    void FUN_1414d0c40(VisitContext* context);
};

void TaggedList::FUN_1414d0c40(VisitContext* context) {
    head.BeginVisit();
    TaggedLink* link = &head;
    TaggedNode* node = link->Node();
    while (node) {
        TaggedNode* next = node->next.Node();
        if (node->next.IsRemoved()) {
            delete node;
            link->SetNode(next);
        } else {
            node->Visit(context);
            if (node->next.IsRemoved()) {
                delete node;
                link->SetNode(next);
            } else {
                link = &node->next;
            }
        }
        node = next;
    }
    head.EndVisit();
}
}   // namespace f4m_1414d0c40

// @f4 0x1414d0d10
namespace f4m_1414d0d10 {
struct ListNode_1414d0d10;

struct ListNodeVtbl_1414d0d10 {
    void* (*unk00)(ListNode_1414d0d10* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0d10* self, void* a, void* b);
};

struct ListNode_1414d0d10 {
    ListNodeVtbl_1414d0d10* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d0d10(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0d10* node = (ListNode_1414d0d10*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0d10*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0d10

// @f4 0x1414d0de0
namespace f4m_1414d0de0 {
struct ListNode_1414d0de0;

struct ListNodeVtbl_1414d0de0 {
    void* (*unk00)(ListNode_1414d0de0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0de0* self, void* a, void* b);
};

struct ListNode_1414d0de0 {
    ListNodeVtbl_1414d0de0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d0de0(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0de0* node = (ListNode_1414d0de0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0de0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0de0

// @f4 0x1414d0eb0
namespace f4m_1414d0eb0 {
struct ListNode_1414d0eb0;

struct ListNodeVtbl_1414d0eb0 {
    void* (*unk00)(ListNode_1414d0eb0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0eb0* self, void* a, void* b);
};

struct ListNode_1414d0eb0 {
    ListNodeVtbl_1414d0eb0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d0eb0(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0eb0* node = (ListNode_1414d0eb0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0eb0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0eb0

// @f4 0x1414d0f80
namespace f4m_1414d0f80 {
struct ListNode_1414d0f80;

struct ListNodeVtbl_1414d0f80 {
    void* (*unk00)(ListNode_1414d0f80* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0f80* self, void* a, void* b);
};

struct ListNode_1414d0f80 {
    ListNodeVtbl_1414d0f80* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d0f80(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0f80* node = (ListNode_1414d0f80*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0f80*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0f80
