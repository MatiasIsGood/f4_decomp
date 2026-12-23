// src/f4staging/f4blk_141680000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x141687980
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141687980 {
// src: PC_PDB_2019 0x141687980 (hknpExternMeshShape.obj, names/layouts/methods); kit headers f4_common.h, hkPlanarPrelude.h, hkcdRay.h; Havok 2014.1.0 SDK hkcdIntersectRayAabb.inl, hkRelArray.h/inl, hkcdVertex.h, hkTraitIsPod.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkIntVector DAT_143830df0;
extern const unsigned int DAT_142dbe8c0[];

// src: Havok 2014.1.0 SDK Common/Base/Container/RelArray/hkRelArray.h:12, hkRelArray.inl:53-62 (no SDK #include)
template<typename T>
class hkRelArray
{
public:
    __forceinline const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }
    __forceinline T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }
protected:
    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdVertex.h:14-28 (no SDK #include)
class hkcdVertex : public hkVector4f
{
public:
    __forceinline const hkcdVertex& operator=(const hkcdVertex& p) { assign(p); return *this; }
    __forceinline void assign(hkVector4fParameter p) { m_quad = p.m_quad; }
    __forceinline int getId() const { return getInt16W(); }
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75 (HK_FORCE_INLINE in SDK)
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;  dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdFloat32 fraction = *fractionInOut;

    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

namespace hkAabbUtil {
    void calcAabb(hkTransformf const& BvToWorld, hkAabb const& aabb, hkAabb& aabbOut);
}

// src: PC_PDB_2019 (hkLocalArray, hkcdTreeQueriesStacks layout/methods)
template<class T0> class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;

        __forceinline int getSize() const { return m_stack.getSize(); }
        __forceinline T1& push() { return m_stack.expandOne(); }
        __forceinline const T1& pop()
        {
            const T1& v = m_stack[m_stack.getSize() - 1];
            m_stack.popBack();
            return v;
        }
    };
};

namespace hkcdStaticTree {
    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:32, size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];

        static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& nodeA, const Codec3Axis& nodeB, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4f extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA; bitsA.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeA));
            bitsA.setSplit8To32(bitsA);
            hkIntVector bitsB; bitsB.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeB));
            bitsB.setSplit8To32(bitsB);

            hkIntVector iminA; iminA.setShiftRight32<4>(bitsA);
            hkIntVector iminB; iminB.setShiftRight32<4>(bitsB);
            hkIntVector imaxA; imaxA.setAnd(bitsA, DAT_143830df0);
            hkIntVector imaxB; imaxB.setAnd(bitsB, DAT_143830df0);

            hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
            hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
            hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
            hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, extent, minA);
            aabbA.m_max.setSubMul(parent.m_max, extent, maxA);
            aabbB.m_min.setAddMul(parent.m_min, extent, minB);
            aabbB.m_max.setSubMul(parent.m_max, extent, maxB);
        }
    };

    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:247, size 0x6)
    struct Codec3Axis6 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned short m_loData;

        __forceinline hkBool32 isInternal() const { return m_hiData & 0x80; }
        __forceinline int getDelta() const { return ((m_hiData & 0x7f) << 16) | m_loData; }
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
    };

    template<class T0> struct DynamicStorage
    {
        typedef T0 Codec;
        hkArray<T0, hkContainerHeapAllocator> m_nodes;

        __forceinline const T0* getNode(int index, bool) const { return &m_nodes[index]; }
    };

    class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

    template<class Storage> class Tree : public Storage
    {
    public:
        typedef typename Storage::Codec Codec;
        struct Slot
        {
            // src: Havok 2014.1.0 SDK Common/Base/Types/Traits/hkTraitIsPod.h:56 (HK_DECLARE_POD_TYPE)
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
            __forceinline const Slot& operator=(const Slot& other)
            {
                m_aabb.m_min = other.m_aabb.m_min;
                m_aabb.m_max = other.m_aabb.m_max;
                m_index = other.m_index;
                return *this;
            }
        };
        struct NodeContext : public Slot
        {
            const Codec* m_node;
            __forceinline const Codec* operator->() const { return m_node; }
            __forceinline const NodeContext& operator=(const NodeContext& other)
            {
                m_aabb = other.m_aabb;
                m_index = other.m_index;
                m_node = other.m_node;
                return *this;
            }
        };
        hkAabb m_domain;

        __forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

        __forceinline void initializeRootContext(NodeContext& context, bool) const
        {
            context.m_aabb = m_domain;
            context.m_node = this->getNode(0, false);
            context.m_index = 0;
        }

        __forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool) const
        {
            const int idx = context.m_index;
            children[0].m_index = idx + 1;
            children[1].m_index = idx + context->getDelta() * 2;
            children[0].m_node = this->getNode(children[0].m_index, false);
            children[1].m_node = this->getNode(children[1].m_index, false);
            Codec::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        __forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool) const
        {
            context.m_index = slot.m_index;
            context.m_node = this->getNode(slot.m_index, false);
            context.m_aabb = slot.m_aabb;
        }

        __forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
        {
            slot = context;
        }

        template<class Query>
        __forceinline void processLeaf(Query& query, const NodeContext& context) const
        {
            query.processLeaf(context);
        }
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

// src: PC_PDB_2019 (hknp types, layouts, and member methods)
class hkRefCountedProperties;
class hknpBody;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
class hknpShape;
class hknpTriangleShape;
class hknpCollisionFilter;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpCollisionQueryCollector;
struct hknpExternMeshShapeData;

struct hknpCollisionQueryType
{
    enum Enum { CAST_RAY = 0, CLOSEST_POINTS = 1, SHAPE_CAST = 2 };
};

struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    virtual ~hknpShape();
    virtual void slot4();
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];

    // @f4-second-body 0x140068fa0
    __forceinline unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    __forceinline hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }
    unsigned char pad_0034[0xc];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    hkRelArray<hkVector4f> m_planes;
    __forceinline hkRelArray<hkVector4f>& accessPlanes() { return m_planes; }
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
    unsigned char pad_004c[0x4];
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // src: PC_PDB_2019 (hknptriangleshape.inl:53)
    // @f4-second-body 0x1414f9010
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* __restrict verts = accessVertices().begin();   // src: PC_PDB_2019 0x1414f9010 listing (a, b, c loaded once before the vertex stores: Havok HK_RESTRICT local)
        hkVector4f* planes = accessPlanes().begin();

        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
        normal.setXYZ_W(normal, -a.dot<3>(normal));
        normal.mul(invNormalLen);

        verts[0].assign(a);
        verts[1].assign(b);
        verts[2].assign(c);
        verts[3].assign(a);
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(0);

        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T0, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T0, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
    unsigned char pad_005c[0x4];
};

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* verticesOut) const = 0;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const = 0;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;

    __forceinline const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    // @f4-second-body 0x14001fa20
    __forceinline hknpMaterialId() {}
    // @f4-second-body 0x140237970
    explicit __forceinline hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(static_cast<unsigned short>(value)) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    // @f4-second-body 0x14001fa30
    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId(65535);
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    // @f4-second-body 0x1400650c0
    __forceinline hknpShapeKeyPath() { reset(); }
    __forceinline int getKeySize() const { return m_size; }
    __forceinline void reset() { m_key = 0xffffffffu; m_size = 0; }

    // @f4-second-body 0x140069570
    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const
    {
        const int size = getKeySize() + numBits;
        const unsigned int shiftedSubkey = ((subKey + 1u) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1u;
        const unsigned int maskedOldKey = m_key & DAT_142dbe8c0[getKeySize()];
        return maskedOldKey | shiftedSubkey;
    }

    // @f4-second-body 0x140067bf0
    __forceinline void appendSubKey(unsigned int subKey, int numBits)
    {
        m_key = makeKey(subKey, numBits);
        m_size += numBits;
    }
};

struct hknpShapeQueryInfo
{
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

    // @f4-second-body 0x1400650e0
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* info)
    {
        setFromInfo(*info);
    }

    // @f4-second-body 0x140069810
    __forceinline void setFromInfo(const hknpShapeQueryInfo& info)
    {
        m_body = info.m_body;
        m_rootShape = info.m_rootShape;
        m_parentShape = info.m_parentShape;
        m_shapeKeyPath = info.m_shapeKeyPath;
        m_shapeToWorld = info.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = info.m_shapeIsScaled;
        m_shapeScaleMode = info.m_shapeScaleMode;
        m_shapeScale = info.m_shapeScale;
        m_shapeScaleOffset = info.m_shapeScaleOffset;
        m_shapeConvexRadius = info.m_shapeConvexRadius;
    }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual ~hknpCollisionFilter();
    virtual void slot4() = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool queryAndTargetSwapped, const FilterInput& inputA, const FilterInput& inputB) const = 0;
    hkEnum<Type, unsigned char> m_type;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    virtual ~hknpShapeTagCodec();
    virtual void slot4() = 0;
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataOut) const = 0;
    hkEnum<Type, unsigned char> m_type;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
    // @f4-second-body 0x140068e80
    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpExternMeshShapeInternals : public hknpExternMeshShape
{
    struct BaseQuery
    {
        const hknpExternMeshShape* m_targetShape;
    };

    struct ShapeCastQueryBase : public BaseQuery
    {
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

        __forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

        // @f4-second-body 0x1416918b0
        __forceinline void processLeaf(int triangleIndex)
        {
            const unsigned int targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_targetShape->getNumShapeKeyBits());
            hkcdVertex vertices[3];
            m_targetShape->getGeometry()->getTriangleVertices(triangleIndex, vertices);
            vertices[0].setInt24W(0);
            vertices[1].setInt24W(1);
            vertices[2].setInt24W(2);

            hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
            targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
            targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;

            hknpShapeQueryInfo targetShapeInfo(m_targetShapeInfo);
            targetShapeInfo.m_parentShape = m_targetShape;
            targetShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_targetShape->getNumShapeKeyBits());

            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            if (m_queryContext->m_shapeTagCodec)
            {
                const unsigned short targetShapeTag = m_targetShape->getGeometry()->getTriangleShapeTag(triangleIndex);
                m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                    m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape,
                    targetShapeKey, targetTriangleShape, &targetChildShapeFilterData);

                if (m_query->m_filter != 0)
                {
                    hknpCollisionFilter::FilterInput shapeFilterInputA;
                    shapeFilterInputA.m_filterData = m_query->m_filterData;
                    shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                    shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                    shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                    shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
                    shapeFilterInputA.m_shape = m_query->m_shape;

                    hknpCollisionFilter::FilterInput shapeFilterInputB;
                    shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                    shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                    shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                    shapeFilterInputB.m_parentShape = m_targetShape;
                    shapeFilterInputB.m_shapeKey = targetShapeKey;
                    shapeFilterInputB.m_shape = targetTriangleShape;

                    if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
                    {
                        return;
                    }
                }
            }

            m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo,
                targetTriangleShape, targetChildShapeFilterData, targetShapeInfo,
                m_queryToMesh, m_queryAndTargetSwapped, m_collector, m_startCollector);
        }

        // @f4-second-body 0x141691490
        __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
        {
            processLeaf(context->getData());
        }
    };

    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;

        template<class NodeContext>
        __forceinline hkBool32 processNode(const NodeContext& context) const
        {
            hkSimdFloat32 fraction = getFraction();
            hkAabb targetAabbWs;
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, targetAabbWs);
            hkAabb extAabb;
            extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);
            extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);
            return hkcdIntersectRayAabb(m_ray, extAabb, &fraction);
        }

        template<class NodeContext>
        __forceinline int processChildren(const NodeContext* children)
        {
            hkAabb targetAabb0Ws, targetAabb1Ws;
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, targetAabb0Ws);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, targetAabb1Ws);

            hkAabb ext0, ext1;
            ext0.m_min.setSub(targetAabb0Ws.m_min, m_halfExtent);
            ext0.m_max.setAdd(targetAabb0Ws.m_max, m_halfExtent);
            ext1.m_min.setSub(targetAabb1Ws.m_min, m_halfExtent);
            ext1.m_max.setAdd(targetAabb1Ws.m_max, m_halfExtent);

            hkSimdFloat32 f0 = getFraction();
            hkSimdFloat32 f1 = f0;
            const int ret = (hkcdIntersectRayAabb(m_ray, ext0, &f0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, ext1, &f1) ? 2 : 0);
            if (ret == 3)
            {
                m_selectResult = (f1 < f0) ? 1 : 0;
            }
            return ret;
        }
    };
};

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { IPC_NONE = 0, IPC_LEFT = 1, IPC_RIGHT = 2, IPC_BOTH = 3 };

    template<class Q> struct IfGetFront
    {
        struct Default
        {
            template<class T, class NC> static __forceinline void call(Q&, int, const T& t, NC& c) { t.initializeRootContext(c, false); }
        };
        template<class T, class NC> static __forceinline void call(Q& q, int i, const T& t, NC& c) { Default::call(q, i, t, c); }
    };

    template<class Q, class T> struct IfProcessChildren
    {
        struct Member
        {
            template<class NC> static __forceinline int call(Q& q, const NC* c) { return q.processChildren(c); }
        };
        template<class NC> static __forceinline IfProcessChildrenResult call(Q& q, const NC* c) { return static_cast<IfProcessChildrenResult>(Member::call(q, c)); }
    };

    template<class TQ, int V> struct UnaryTrampoline
    {
        template<class T, class S, class Q, class NC> static __forceinline void processLeaf(const T& t, S&, Q& q, const NC& c)
        {
            t.processLeaf(q, c);
        }
    };

    template<class TreeT, class StackT, class QueryT>
    static void unary(const TreeT& tree, StackT& stackInstance, QueryT& query)
    {
        if (!tree.isEmpty())
        {
            typename TreeT::NodeContext context;
            const int stackBase = stackInstance.getSize();
            IfGetFront<QueryT>::call(query, 0, tree, context);
            if (query.processNode(context))
            {
                for (;;)
                {
                    if (context->isInternal())
                    {
                        typename TreeT::NodeContext children[2];
                        tree.fetchChildren(context, children, false);
                        switch (IfProcessChildren<QueryT, TreeT>::call(query, children))
                        {
                        case IPC_LEFT:
                            context = children[0];
                            continue;
                        case IPC_RIGHT:
                            context = children[1];
                            continue;
                        case IPC_BOTH:
                            {
                                const int first = query.m_selectResult;
                                tree.setSlotFromContext(children[1 - first], stackInstance.push());
                                context = children[first];
                            }
                            continue;
                        case IPC_NONE:
                            goto pop_label;
                        }
                    }
                    else
                    {
                        UnaryTrampoline<hkcdTreeQueries, V2>::processLeaf(tree, stackInstance, query, context);
                    }
                    pop_label:
                    if (stackInstance.getSize() <= stackBase)
                    {
                        return;
                    }
                    tree.setContextFromSlot(stackInstance.pop(), context, false);
                }
            }
        }
    }
};

typedef hkcdStaticTree::DefaultTreeStorage6 Tree6T;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> Stack6T;
typedef hknpExternMeshShapeInternals::ShapeCastQueryScaled Query6T;

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<Tree6T, Stack6T, Query6T>(
    const Tree6T&, Stack6T&, Query6T&);
}   // namespace f4m_141687980
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
