// src/f4staging/f4blk_1414e0000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e4390
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414e4390 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpShapeSignals;
class hknpShapeProperties;
class hknpTriangleShape;
struct hknpSolverInfo;
class hkcdVertex;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpCollisionQueryCollector;
struct hknpRayCastQuery;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
struct hkGeometry;
struct hkDiagonalizedMassProperties;
template <typename T> class hkBlockStream { public: class Writer; };
namespace hkcdGsk { struct Cache; }


struct hknpShapeType { enum Enum : int; };

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig;
    struct SdfQuery;
    struct SdfContactPoint;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*,
                                  bool, hkUint32, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<hkUint32>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
    virtual void checkConsistency() const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hknpShapeProperties* m_properties;
};


template <typename T>
struct hknpSparseCompactMap
{
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_values;
    int m_numSecondaryKeyBits;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};


class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual int getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkUint32* diagonal) const;

private:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
};


struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeTagPathEntry
{
    hkUint16 m_shapeTag;
    const hknpShape* m_parentShape;
    const hknpShape* m_shape;
    hkUint32 m_shapeKey;
};

template <typename T, int Capacity>
struct hkFixedInplaceArray
{
    T m_data[Capacity];
    int m_size;
};


struct hknpShapeCollector
{
    enum
    {
        HAS_SCALE = 8,
        HAS_TRIANGLES = 16,
        TRIANGLE_SHAPE_FLAGS = 0x9c3,
        MAX_TRIANGLES = 10,
        VERTICES_PER_TRIANGLE = 4
    };

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[MAX_TRIANGLES * VERTICES_PER_TRIANGLE];
    hkUint16 m_shapeTags[MAX_TRIANGLES];
    hkUint16 m_trianglesFlags[MAX_TRIANGLES];
    float m_convexRadius;
};

namespace hknpHeightFieldShapeUtils
{
    
    struct NoCacheT {};

    template <typename Shape, typename Cache>
    struct TriangleEvaluator
    {
        const Shape* m_shape;
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkUint32 m_diagonal;

        explicit TriangleEvaluator(const Shape* shape) : m_shape(shape) {}

        void gatherHeightsAndInfo(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_diagonal);
        }
    };
}


int hknpHeightFieldShape::getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const
{
    collector->m_flags &= ~hknpShapeCollector::HAS_SCALE;
    collector->m_flags |= hknpShapeCollector::HAS_TRIANGLES;

    hkUint32 primitiveKey = *keys;
    const hkVector4f scale = collector->m_scaleOut;
    collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> evaluator(this);
    collector->m_parentShape = this;
    int numKeysProcessed = 0;
    const int maxKeys = hkMath::min2(numKeys, int(hknpShapeCollector::MAX_TRIANGLES));

    float* __restrict pConvex = &collector->m_convexRadius;
    *pConvex = 0.0f;
    primitiveKey >>= static_cast<hkUint8>(32 - m_numShapeKeyBits);
    for (;;)
    {
        const int x = (primitiveKey >> 1) & ((1u << m_numBitsX) - 1);
        int triangle = primitiveKey & 1;
        const int z = primitiveKey >> (m_numBitsX + 1);
        evaluator.gatherHeightsAndInfo(x, z);

        hkIntVector grid;
        grid.set(x, 0, z, 0);
        hkVector4f coord;
        grid.convertU32ToF32(coord);

        
        hkVector4f corn01, corn10, corn00, corn11;
        corn01.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_0010>());
        corn10.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_1000>());
        corn00 = coord;
        corn11.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_1010>());
        corn00.setComponent<1>(evaluator.m_heights.getComponent<0>());
        corn10.setComponent<1>(evaluator.m_heights.getComponent<1>());
        corn01.setComponent<1>(evaluator.m_heights.getComponent<2>());
        corn11.setComponent<1>(evaluator.m_heights.getComponent<3>());

        const hkVector4f intToFloatScale = m_intToFloatScale;

        do
        {
            hkVector4f v0, v2, v1;
            if (triangle == 0)
            {
                v0 = corn00;
                v2 = corn01;
                v1 = evaluator.m_diagonal ? corn11 : corn10;
            }
            else
            {
                v0 = corn11;
                v2 = corn10;
                v1 = evaluator.m_diagonal ? corn00 : corn01;
            }

            hkVector4f* __restrict vertices = &collector->m_vertices[hknpShapeCollector::VERTICES_PER_TRIANGLE * numKeysProcessed];
            v0.mul(intToFloatScale);
            v2.mul(intToFloatScale);
            v1.mul(intToFloatScale);
            v0.mul(scale);
            v2.mul(scale);
            v1.mul(scale);
            collector->m_trianglesFlags[numKeysProcessed] = hknpShapeCollector::TRIANGLE_SHAPE_FLAGS;
            collector->m_shapeTags[numKeysProcessed] = evaluator.m_shapeTag;
            vertices[0] = v0;
            vertices[1] = v2;
            vertices[2] = v1;

            ++numKeysProcessed;
            if (numKeysProcessed == maxKeys)
                return numKeysProcessed;

            const hkUint32 nextKeyShifted = keys[numKeysProcessed] >> static_cast<hkUint8>(32 - m_numShapeKeyBits);
            const bool nextKeySameQuad = ((nextKeyShifted ^ primitiveKey) & ~1u) == 0;
            primitiveKey = nextKeyShifted;
            if (!nextKeySameQuad)
                break;

            triangle = 1;
        } while (true);
    }
}
}   // namespace f4m_1414e4390
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
