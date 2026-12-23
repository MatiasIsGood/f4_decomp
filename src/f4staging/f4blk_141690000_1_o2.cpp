// src/f4staging/f4blk_141690000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141691490
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141691490 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 DAT_142dbe8c0[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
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

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
    void* m_pad08;
};

struct ShapeCastQueryBase : public BaseQuery
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

// src: PC_PDB_2019 0x141691490
void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    const hkUint32 triangleIndex = leaf.m_node->getData();
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hkVector4f vertices[3];
    m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);

    hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
    targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

    hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = m_shape;
    targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

    if (m_queryContext->m_shapeTagCodec)
    {
        const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
            &targetChildShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData = m_query->m_filterData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            shapeFilterInputA.m_shape = m_query->m_shape;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData = targetChildShapeFilterData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = targetTriangleShape;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return;
            }
        }
    }

    m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
        targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector,
        m_startCollector);
}
}   // namespace f4m_141691490
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416918b0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416918b0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x1416918b0
class hknpBody;
class hknpShapeKeyMask;
class hkRefCountedProperties;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionDispatchType { enum Enum { CONVEX = 0 }; };
extern const unsigned int DAT_142dbe8c0[];

template<class T> class hkRelArray {
public:
    unsigned short m_size;
    unsigned short m_offset;
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum { IS_CONVEX = 1 };
    hkFlags<FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};
class hknpConvexShape : public hknpShape {
public: __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face;
    __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:

};
template<class T> class hknpSparseCompactMap {
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual bool isMutable() const;
    virtual void getTriangleVertices(int key,hkVector4f* vertices) const = 0;
    virtual unsigned short getTriangleShapeTag(int key) const = 0;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};
struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(0xffffffff),m_size(0) {}
    unsigned int makeKey(unsigned int key,int bits) const {
        return (m_key & DAT_142dbe8c0[m_size]) | (((key+1) << (sizeof(unsigned int)*8-(m_size+bits)))-1);
    }
    void appendSubKey(unsigned int key,int bits) {
        m_key = makeKey(key,bits);
        m_size += bits;
    }
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
    void operator=(const hknpShapeQueryInfo& other) {
        m_body=other.m_body; m_rootShape=other.m_rootShape; m_parentShape=other.m_parentShape;
        m_shapeKeyPath=other.m_shapeKeyPath; m_shapeToWorld=other.m_shapeToWorld;
        m_shapeKeyMask=0; m_shapeIsScaled=other.m_shapeIsScaled; m_shapeScaleMode=other.m_shapeScaleMode;
        m_shapeScale=other.m_shapeScale; m_shapeScaleOffset=other.m_shapeScaleOffset;
        m_shapeConvexRadius=other.m_shapeConvexRadius;
    }
};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() : hkHandle(65535) {} };
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
    void operator=(const hknpQueryFilterData& x) {
        m_materialId=x.m_materialId; m_collisionFilterInfo=x.m_collisionFilterInfo; m_userData=x.m_userData;
    }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const class hknpWorld&,struct hknpBodyIdPair*,int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const = 0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
    virtual void decode(unsigned short,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,const hknpShape*,unsigned int,const hknpShape*,hknpQueryFilterData*) const = 0;
};
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase {
public:
    void castShape(hknpCollisionQueryContext*,const hknpShapeCastQuery&,const hknpShapeQueryInfo&,const hknpShape*,const hknpQueryFilterData&,const hknpShapeQueryInfo&,const hkTransformf&,bool,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};
namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
struct ShapeCastQueryBase : BaseQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
    void processLeaf(int leafShapeKey);
};
}
void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(int leafShapeKey) {
    unsigned int targetShapeKey=m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hkVector4f vertices[3];
    m_targetShape->getGeometry()->getTriangleVertices(leafShapeKey,vertices);
    vertices[0].setInt24W(0); vertices[1].setInt24W(1); vertices[2].setInt24W(2);
    hknpTriangleShape* targetTriangleShape=m_queryContext->m_targetTriangle;
    {
        hkcdVertex* storedVertices = targetTriangleShape->m_vertices.begin();
        hkVector4f* planes = targetTriangleShape->m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1],vertices[0]);
        ac.setSub(vertices[2],vertices[0]);
        plane.setCross(ab,ac);
        hkSimdFloat32 inverseLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(inverseLength);
        static_cast<hkVector4f&>(storedVertices[0]) = vertices[0];
        static_cast<hkVector4f&>(storedVertices[1]) = vertices[1];
        static_cast<hkVector4f&>(storedVertices[2]) = vertices[2];
        static_cast<hkVector4f&>(storedVertices[3]) = vertices[0];
        storedVertices[0].setInt24W(0);
        storedVertices[1].setInt24W(1);
        storedVertices[2].setInt24W(2);
        storedVertices[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
    targetTriangleShape->m_convexRadius=m_targetShape->m_convexRadius;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo=*m_targetShapeInfo;
    targetShapeInfo.m_parentShape=m_targetShape;
    targetShapeInfo.m_shapeKeyPath.appendSubKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hknpQueryFilterData targetChildShapeFilterData=*m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
        unsigned short targetShapeTag=m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);
        m_targetShapeTagCodec->decode(targetShapeTag,hknpCollisionQueryType::SHAPE_CAST,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,m_targetShape,targetShapeKey,targetTriangleShape,&targetChildShapeFilterData);
        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData=m_query->m_filterData;
            shapeFilterInputA.m_body=m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape=m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape=m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape=m_query->m_shape;
            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData=targetChildShapeFilterData;
            shapeFilterInputB.m_body=m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape=m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape=m_targetShape;
            shapeFilterInputB.m_shapeKey=targetShapeKey;
            shapeFilterInputB.m_shape=targetTriangleShape;
            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,!m_queryAndTargetSwapped,shapeFilterInputA,shapeFilterInputB)) return;
        }
    }
    m_queryContext->m_dispatcher->castShape(m_queryContext,*m_query,*m_queryShapeInfo,targetTriangleShape,targetChildShapeFilterData,targetShapeInfo,m_queryToMesh,m_queryAndTargetSwapped,m_collector,m_startCollector);
}

static_assert(sizeof(hknpShape)==48,"Shape size");
static_assert(sizeof(hknpConvexShape)==64,"Convex shape size");
static_assert(sizeof(hknpConvexPolytopeShape)==80,"Polytope shape size");
static_assert(sizeof(hknpTriangleShape)==80,"Triangle shape size");
static_assert(offsetof(hknpConvexShape,m_vertices)==48,"Vertices offset");
static_assert(offsetof(hknpConvexPolytopeShape,m_planes)==64,"Planes offset");
static_assert(sizeof(hknpCompositeShape)==96,"Composite shape size");
static_assert(sizeof(hknpExternMeshShape)==112,"Mesh shape size");
static_assert(offsetof(hknpExternMeshShape,m_geometry)==96,"Geometry offset");
static_assert(sizeof(hknpShapeKeyPath)==8,"Key path size");
static_assert(sizeof(hknpShapeQueryInfo)==96,"Shape query info size");
static_assert(sizeof(hknpQueryFilterData)==16,"Query filter data size");
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56,"Filter input size");
static_assert(sizeof(hknpCollisionQueryContext)==40,"Query context size");
static_assert(offsetof(hknpShapeCastQuery,m_shape)==32,"Query shape offset");
static_assert(sizeof(hknpExternMeshShapeInternals::ShapeCastQueryBase)==160,"Leaf query size");
}   // namespace f4m_1416918b0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141691cc0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141691cc0 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 DAT_142dbe8c0[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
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

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
    void* m_pad08;
};

struct ShapeCastQueryBase : public BaseQuery
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};

struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray);
};
}

// src: PC_PDB_2019 0x141691cc0
void hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray)
{
    const hkUint32 triangleIndex = leaf.m_node->getData();
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hkVector4f vertices[3];
    m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);

    hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
    targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

    hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = m_shape;
    targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

    if (m_queryContext->m_shapeTagCodec)
    {
        const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
            &targetChildShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData = m_query->m_filterData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            shapeFilterInputA.m_shape = m_query->m_shape;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData = targetChildShapeFilterData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = targetTriangleShape;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return;
            }
        }
    }

    m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
        targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector,
        m_startCollector);
}
}   // namespace f4m_141691cc0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
