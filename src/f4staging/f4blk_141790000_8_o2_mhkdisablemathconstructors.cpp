// src/f4staging/f4blk_141790000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141798940
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141798940 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpBody;
class hknpCollisionQueryCollector;
class hknpTriangleShape;

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const class hknpCollisionFilter* filter; // inferred
    hknpQueryFilterData filterData; // inferred
    hkUint8 uiUnknown18; // meaning unknown
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpInplaceTriangleShape
{
public:
    explicit hknpInplaceTriangleShape(float radius);
    // The constructor copies fifteen vector blocks containing the triangle and its relative arrays.
    hkVector4f triangleStorage[15];
};

struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* query, hknpTriangleShape* target)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(query),
          m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}

    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const class hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : key(~0u), usedBits(0) {}

    hkUint32 key; // inferred
    hkUint32 usedBits; // inferred
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const class hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};



namespace {
class ShapeCastVisitor
{
public:
    ShapeCastVisitor(const hknpShapeCastQuery& query, const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace, const hknpBody* bodies,
        hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);

private:
    // Visitor field names are inferred from the traversal.
    hkVector4f origin;
    hkVector4f direction;
    hkVector4f halfExtent;
    hkSimdFloat32 clippedFraction;
    hknpInplaceTriangleShape queryTriangle;
    hknpInplaceTriangleShape targetTriangle;
    hknpCollisionQueryContext context;
    hknpShapeCastQuery castQuery;
    const hkcdRay& ray;
    const hknpBody* bodyArray;
    hknpCollisionQueryCollector* hitCollector;
    hknpCollisionQueryCollector* startHitCollector;
    hknpShapeQueryInfo queryInfo;
};

} // namespace

// src: PC_PDB_2019 0x141798940
ShapeCastVisitor::ShapeCastVisitor(const hknpShapeCastQuery& query, const hkcdRay& rayInTreeSpace,
    const hkVector4f& halfExtentInTreeSpace, const hknpBody* bodies,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
    : halfExtent(halfExtentInTreeSpace), queryTriangle(0.0f), targetTriangle(0.0f),
      context(reinterpret_cast<hknpTriangleShape*>(queryTriangle.triangleStorage),
              reinterpret_cast<hknpTriangleShape*>(targetTriangle.triangleStorage)),
      castQuery(query), ray(rayInTreeSpace), bodyArray(bodies), hitCollector(collector),
      startHitCollector(startCollector)
{
}
}   // namespace f4m_141798940
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
