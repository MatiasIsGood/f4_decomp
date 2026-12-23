// src/f4staging/f4blk_141790000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x14179f0b0
namespace f4m_14179f0b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_14179f0b0 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_14179f0b0 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14179f0b0
template <>
hkResult hkArray<Elem_14179f0b0, Alloc_14179f0b0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14179f0b0::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f0b0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14179f0b0

// @f4 0x14179f110
namespace f4m_14179f110 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_14179f110
{
    uint32_t value;
};

struct HashTable_14179f110
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t DAT_14382a4c8;
void FUN_1414d7140(HashSlot_14179a7c0*, void*, HashTable_14179a7c0*, int, int);

HashSlot_14179f110* FUN_14179f110(HashTable_14179f110* table, HashSlot_14179f110* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_14179a7c0*>((HashSlot_1414e1450*)slot), &DAT_14382a4c8, reinterpret_cast<HashTable_14179a7c0*>((HashTable_1414e1450*)table), capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179f110

// @f4 0x14179f280
namespace f4m_14179f280 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_14179f280 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_14179f280 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f280
template <>
void hkArray<Elem_14179f280, Alloc_14179f280>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14179f280::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f280)));
    }
    m_size = n;
}
}   // namespace f4m_14179f280

// @f4 0x14179f2e0
namespace f4m_14179f2e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_14179f2e0 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_14179f2e0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f2e0
template <>
void hkArray<Elem_14179f2e0, Alloc_14179f2e0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14179f2e0::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f2e0)));
    }
    m_size = n;
}
}   // namespace f4m_14179f2e0

// @f4 0x14179f340
namespace f4m_14179f340 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_14179f340 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_14179f340 {
    uint8_t unk00[20];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f340
template <>
void hkArray<Elem_14179f340, Alloc_14179f340>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14179f340::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f340)));
    }
    m_size = n;
}
}   // namespace f4m_14179f340

// @f4 0x14179f3a0
namespace f4m_14179f3a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14179f3a0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14179f3a0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f3a0
template <>
void hkArray<Elem_14179f3a0, Alloc_14179f3a0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14179f3a0::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f3a0)));
    }
    m_size = n;
}
}   // namespace f4m_14179f3a0

// @f4 0x14179f9d0
namespace f4m_14179f9d0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[], DAT_142cbf210[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    // Each timestamp advances the stream by one complete timer command.
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

template <class I, class D, class Bounds> class hknpHybridAabbTree {
  public:
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned char alignmentPadding[8];
        Bounds m_aabbs[31];
    };
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void restoreAabb(const hkAabb16 &aabbI, hkAabb &aabbOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        hkVector4f mi, ma;
        lo.convertS32ToF32(mi);
        hi.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        aabbOut.m_min.setSub(mi, m_bitOffsetLow);
        aabbOut.m_max.setSub(ma, m_bitOffsetLow);
    }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody& body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { GET_CLOSEST_POINTS = 4 };
};
class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const;
};
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
extern const hkVector4f DAT_142c5b760;
struct hknpShapeQueryInfo {
    // The query copies each pointer at native width and loads the radius separately.
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const void *m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
    }
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = DAT_142c5b760;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
};
class hknpCollisionQueryDispatcherBase {
public:
    void getClosestPoints(hknpCollisionQueryContext*, const hknpClosestPointsQuery&,
        const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*) const;
};

class hknpShapeQueryInterface {
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) {
        hkMonitorStream& monitor = hkMonitorStream::getInstance();
        monitor.timer(DAT_142cbf210);
        hknpShapeQueryInfo queryInfo(queryShapeInfo);
        queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
        hknpShapeQueryInfo targetInfo(targetShapeInfo);
        targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
        const hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
        context->m_dispatcher->getClosestPoints(context, query, queryInfo, &targetShape,
            targetShapeFilterData, targetInfo, queryToTarget, false, collector);
        monitor.timer(DAT_142c630d0);
    }
};

static __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkVector4f& center, const hkVector4f& halfExtents, const hkAabb& box) {
    hkVector4f low, high, closest;
    low.setSub(box.m_min, halfExtents);
    high.setAdd(box.m_max, halfExtents);
    closest.setMin(high, center);
    closest.setMax(low, closest);
    return closest.distanceToSquared(center);
}

class ClosestPointVisitor {
    char m_traversalHeader[0x10];
    hkVector4f m_center, m_halfExtents;
    hkSimdFloat32 m_maxDistSquared;
    char m_traversalState[0x1e0];
    hknpCollisionQueryContext m_queryContext;
    const hknpClosestPointsQuery* m_query;
    const hknpBody* m_bodies;
    hknpCollisionQueryCollector* m_collector;
    hknpShapeQueryInfo m_queryShapeInfo;
    const hkIntSpaceUtil* m_intSpaceUtil;
public:
    void visit(const BroadPhaseTree::LeafData& leafData);
};

// src: PC_PDB_2019 0x14179f9d0
void ClosestPointVisitor::visit(const BroadPhaseTree::LeafData& leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16& packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        if (!hkcdAabbAabbDistanceSquared(m_center, m_halfExtents, box).isLessEqual(m_maxDistSquared))
            continue;
        const unsigned targetBodyId = packed.m_key | (unsigned(packed.m_key1) << 16);
        const hknpBody& body = m_bodies[targetBodyId];
        if (m_query->m_body && body.m_id == m_query->m_body->m_id)
            continue;
        if (m_query->m_filter) {
            if (m_query->m_body && !m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_body->m_id, body.m_id))
                continue;
            if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_filterData, body))
                continue;
        }
        const hknpShape* targetShape = body.m_shape;
        targetShapeFilterData.setFromBody(body);
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec* codec = m_queryContext.m_shapeTagCodec;
        codec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, &body, targetShape, &targetShapeFilterData);

        hknpShapeQueryInterface::getClosestPoints(&m_queryContext, *m_query, m_queryShapeInfo,
            *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);
        const hkSimdFloat32 maxDist = m_collector->m_earlyOutThreshold;
        m_maxDistSquared = maxDist * maxDist;
    }
}
}   // namespace f4m_14179f9d0

// @f4 0x14179fe60
#pragma push_macro("g_vectorfConstants")
namespace f4m_14179fe60 {
#define g_vectorfConstants DAT_143828450

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->ticks = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

template <class I, class D, class Bounds> class hknpHybridAabbTree {
  public:
    struct LeafData {
        int m_numAabbs;
        unsigned m_age, m_reserved[2];
        Bounds m_aabbs[31];
    };
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    void restoreAabb(const hkAabb16 &aabb, hkAabb &out) const {
        hkVector4f minimum, maximum;
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabb));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(minimum);
        hi.convertS32ToF32(maximum);
        minimum.mul(m_bitScaleInv);
        out.m_min.setSub(minimum, m_bitOffsetLow);
        maximum.mul(m_bitScaleInv);
        out.m_max.setSub(maximum, m_bitOffsetLow);
    }
};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    short m_motionToBodyRotation[4];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUlong m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionFilter {
    struct Methods {
        void *beforeQuery[7];
        bool (*isCollisionEnabled)(const hknpCollisionFilter *, int, const hknpQueryFilterData &,
                                   const hknpBody &);
    } *vtable;
};
struct hknpPointQuery {
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
struct hknpShapeTagCodec {
    struct Methods {
        void *beforeQuery[4];
        void (*overrideBodyCollisionFilterInfo)(const hknpShapeTagCodec *, int, const hknpBody &,
                                                const hknpShape &, hknpQueryFilterData &);
    } *vtable;
};
struct hknpCollisionQueryContext {
    void *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    void *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(o.m_shapeKeyMask),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale.m_quad = _mm_set1_ps(1.0f);
        m_shapeScaleOffset.setZero();
    }
};
struct hknpCollisionQueryCollector {
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape {
  public:
    struct Methods {
        void *beforeQuery[23];
        void (*queryPoint)(const hknpShape *, hknpCollisionQueryContext *, const hknpPointQuery &,
                           const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *);
    } *vtable;
    char referenceAndShapeFlags[12];
    float m_convexRadius;
};
static __forceinline void queryPoint(const hknpShape &shape, hknpCollisionQueryContext &m_queryContext,
    const hknpPointQuery &query, const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector) {
    const hknpShape *targetShape = &shape;
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtQueryPoint");
    hknpShapeQueryInfo info(targetShapeInfo);
    info.m_shapeConvexRadius = targetShape->m_convexRadius;

    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                          hkSimdFloat32::fromFloat(query.m_maxDistance));
    targetShape->vtable->queryPoint(targetShape, &m_queryContext, query, targetShapeFilterData,
                                    info, collector);
    monitor.timer(DAT_142c630d0);
}
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    char traversalState[480];
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    void visit(const BroadPhaseTree::LeafData &leafData);
};
// src: PC_PDB_2019 0x14179fe60
void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        hkVector4f closest;
        closest.setMin(box.m_max, m_query->m_point);
        closest.setMax(box.m_min, closest);
        closest.sub(m_query->m_point);
        if (!closest.lengthSquared<3>().isLessEqual(m_maxDistSquared))
            continue;
        const unsigned targetBodyId = packed.m_key | (unsigned(packed.m_key1) << 16);
        const hknpBody &body = m_bodies[targetBodyId];
        if (m_query->m_filter && !m_query->m_filter->vtable->isCollisionEnabled(
                                     m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape,
                                                       targetShapeFilterData);
        const hknpPointQuery &query = *m_query;
        hknpCollisionQueryCollector *collector = m_collector;
        queryPoint(*targetShape, m_queryContext, query, targetShapeFilterData,
                   targetShapeInfo, collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}
}   // namespace f4m_14179fe60
#pragma pop_macro("g_vectorfConstants")
