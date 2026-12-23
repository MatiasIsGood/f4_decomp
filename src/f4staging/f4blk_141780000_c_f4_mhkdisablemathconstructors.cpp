// src/f4staging/f4blk_141780000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hkAabb16.h"
#include "havok_base.h"

// @f4 0x14178c1d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178c1d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Query types of hknpHybridBroadPhase.cpp that the shared headers do not declare yet.

// src: PC_PDB_2019 (hkIntSpaceUtil, 0x60 bytes: the four vectors, then m_aabb at 0x40); the two transforms are Havok's
// inline members
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;    // +0x00
    hkVector4f m_bitOffsetHigh;   // +0x10
    hkVector4f m_bitScale;        // +0x20
    hkVector4f m_bitScaleInv;     // +0x30

    void transformPositionIntoIntSpace(const hkVector4f& vecWorldSpace, hkVector4f& vecIntSpaceOut) const
    {
        hkVector4f v;
        v.setAdd(m_bitOffsetLow, vecWorldSpace);
        v.mul(m_bitScale);
        vecIntSpaceOut = v;
    }

    void transformDirectionIntoIntSpace(const hkVector4f& vecWorldSpace, hkVector4f& vecIntSpaceOut) const
    {
        vecIntSpaceOut.setMul(m_bitScale, vecWorldSpace);
    }
};

// src: PC_PDB_2019 0x140027280 (hkcdRay_setDirection, Havok's inline ray direction setup; this body compiles to its kept copy)
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    invDirection.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
}

class hknpBody;
struct hknpShapeTagCodec;

class hknpWorld;
struct hknpBodyIdPair;
struct hknpBodyId;
struct hknpQueryFilterData;

// src: reasoned (Havok's hknpCollisionQueryType::Enum: the broad phase passes 1 for a ray cast)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1
    };
};

// src: PC_PDB_2019 (hknpCollisionFilter, 0x18 bytes: hkReferencedObject, m_type at 0x10); the virtual functions in
// the order of the vtable of hknpPairCollisionFilter (0x142dd4248): filterBodyPairs, then the four isCollisionEnabled
// overloads, which VS2012 lays out in reverse declaration order (the layer overload is slot 8, +0x40)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput;

    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData,
                                    const hknpBody& body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

    hkUint8 m_type;   // 0x10 (hkEnum<hknpCollisionFilter::Type, unsigned char>)
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector, 0x20 bytes)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;                         // 0x08
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// src: PC_PDB_2019 (hknpQueryFilterData, 0x10 bytes)
struct hknpQueryFilterData
{
    hkUint16 m_materialId;                       // 0x0 (hknpMaterialId)
    hkPadSpu<unsigned int> m_collisionFilterInfo;      // 0x4
    hkPadSpu<unsigned __int64> m_userData;             // 0x8
};

// src: PC_PDB_2019 (hknpCollisionQuery: the filter, its data and the level of detail, before hknpRayCastQuery::m_ray)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;                // 0x08
    hkUint8 m_levelOfDetail;                         // 0x18
};

// src: PC_PDB_2019 (hknpRayCastQuery, 0x60 bytes)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;                // 0x20
    hkUint32 m_flags;             // 0x50 (hkFlags<hkcdRayQueryFlags::Enum, unsigned int>)
};

// src: PC_PDB_2019 (hknpWorld, 0x6d0 bytes: hkReferencedObject, then m_shapeTagCodec at 0x638; the fields between are
// not used here)
class hknpWorld : public hkReferencedObject
{
public:
    hkUint8 pad_010[0x638 - 0x10];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
};

// src: PC_PDB_2019 (hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>, 0x58 bytes: m_nodeManager, then m_rootNodeIdx
// at 0x20)
template <class KeyType, class IndexType, class AabbType>
class hknpHybridAabbTree
{
public:
    hkUint8 m_nodeManager[0x20];   // 0x00 (NodeManager: its layout is not used here)
    hkUint32 m_rootNodeIdx;        // 0x20
};

// src: PC_PDB_2019 (hknpTriangleShape derives from hknpConvexPolytopeShape; the Havok shape chain down to
// hkReferencedObject: only the reference count is used here)
class hknpShape : public hkReferencedObject
{
};

class hknpConvexShape : public hknpShape
{
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

class hknpCollisionQueryDispatcherBase;

// src: PC_PDB_2019 (hknpInplaceTriangleShape: an aligned buffer holding a hknpTriangleShape; its constructor is bound in the
// map at 0x14151ea40)
class hknpInplaceTriangleShape
{
public:
    explicit hknpInplaceTriangleShape(float radius);
    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    hkVector4f m_buffer[15];   // 0x00 (0xf0 bytes, 16-byte aligned)
};

// src: PC_PDB_2019 (hknpCollisionQueryContext: the dispatcher, the shape tag codec and the two triangles; the destructor
// releases the triangles unless they are external, as the kept RayCastVisitor destructor 0x141799b40 does)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(NULL), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(1)
    {
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;               // 0x08
    hknpTriangleShape* m_queryTriangle;                     // 0x10
    hknpTriangleShape* m_targetTriangle;                    // 0x18
    hkUint32 m_externallyAllocatedTriangles;                // 0x20
};

namespace
{
struct RayCastVisitor;
}

struct hknpHybridBroadPhaseUtils   // src: PC_PDB_2019
{
    static void castRay(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, unsigned int rootIdx,
                        const hknpRayCastQuery& query, const hkcdRay& rayInTreeSpace,
                        const hknpWorld& world, RayCastVisitor& visitor,
                        hknpCollisionQueryCollector* collector);
};

namespace
{
struct RayCastVisitor   // src: symbol map (anonymous-namespace visitor of hknpHybridBroadPhase.cpp); fields: reasoned from the stores
{
    RayCastVisitor(const hknpRayCastQuery& query, const hkcdRay& rayInTreeSpace, const hknpBody* bodies,
                   hknpCollisionQueryCollector* collector)
        : m_triangleShape(0.0f),
          m_queryContext(NULL, m_triangleShape.getTriangleShape()),
          m_query(query),
          m_rayInTreeSpace(&rayInTreeSpace),
          m_bodies(bodies),
          m_collector(collector)
    {
        m_hitsOnlyOne = collector->m_hints & 1;
        m_rayOrigin = query.m_ray.m_origin;
        m_rayDirection = query.m_ray.m_direction;
    }

    ~RayCastVisitor()
    {
        if (!m_queryContext.m_externallyAllocatedTriangles)
        {
            m_queryContext.m_queryTriangle->removeReference();
            m_queryContext.m_targetTriangle->removeReference();
        }
    }

    hkVector4f m_rayOrigin;              // +0x00
    hkVector4f m_rayDirection;           // +0x10
    hkSimdFloat32 m_hitFraction;         // +0x20 (written by the tree walk)
    hkUint32 m_hitsOnlyOne;              // +0x30
    hknpInplaceTriangleShape m_triangleShape;   // +0x40
    hknpCollisionQueryContext m_queryContext;   // +0x130
    hknpRayCastQuery m_query;            // +0x160
    const hkcdRay* m_rayInTreeSpace;     // +0x1c0
    const hknpBody* m_bodies;            // +0x1c8
    hknpCollisionQueryCollector* m_collector;  // +0x1d0
};

}

class hknpBroadPhaseConfig;

// src: PC_PDB_2019 (hknpBroadPhase: no base class, a vtable only)
class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
};

// src: PC_PDB_2019 (hknpHybridBroadPhase, 0xa0 bytes: the fields up to m_numLayers)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual ~hknpHybridBroadPhase();   // 0x14178a510
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world,
                         const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                    // 0x08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];       // 0x10
    hkBool m_isTreeVolatile[8];                                                 // 0x50
    hkBool m_isTreeDirty[8];                                                    // 0x58
    int m_numLayers;                                                            // 0x60
};

// src: PC_PDB_2019 0x14178c1d0
void hknpHybridBroadPhase::castRay(const hknpRayCastQuery& query, const hknpBody* bodies,
                                   const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil,
                                   hknpCollisionQueryCollector* collector) const
{
    hkVector4f startIntSpace;
    intSpaceUtil.transformPositionIntoIntSpace(query.m_ray.m_origin, startIntSpace);
    // Q14: the ray direction is copied into a local before the transform; the game multiplies the bit scale (held in a
    // register for both transforms) by the direction in memory, which a direct const reference does not give (10 rows)
    const hkVector4f rayDirection = query.m_ray.m_direction;
    hkVector4f dirIntSpace;
    intSpaceUtil.transformDirectionIntoIntSpace(rayDirection, dirIntSpace);

    // the body of hkcdRay::setOriginDirection (kept copy 0x14042fcf0: the direction, then the origin)
    hkcdRay rayIntSpace;
    hkcdRay_setDirection(dirIntSpace, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), &rayIntSpace);
    rayIntSpace.m_origin = startIntSpace;

    RayCastVisitor visitor(query, rayIntSpace, bodies, collector);
    visitor.m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec.val();

    for (hkUint8 layer = 0; layer < m_numLayers; ++layer)
    {
        if (query.m_filter == NULL ||
            query.m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, layer))
        {
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree = m_trees[layer];
            hknpHybridBroadPhaseUtils::castRay(tree, tree->m_rootNodeIdx,
                                               query, rayIntSpace, world, visitor, collector);
        }
    }
}
}   // namespace f4m_14178c1d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
