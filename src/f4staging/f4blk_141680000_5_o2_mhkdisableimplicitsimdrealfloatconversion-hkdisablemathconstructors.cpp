// src/f4staging/f4blk_141680000_5_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x141685250
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141685250 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: hknpExternMeshShape.cpp (Physics/Collide/Shape/Composite/Mesh/Extern) queries.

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

namespace hkcdTriangleUtil
{
__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
    hkVector4f& normalOut)
{
    hkVector4f vAB;
    vAB.setSub(vB, vA);
    hkVector4f vAC;
    vAC.setSub(vC, vA);
    normalOut.setCross(vAB, vAC);
}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkcdTriangleUtil::calcNonUnitNormal(a, b, c, normal);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        normal.setPlaneConstant(a);
        normal.mul(invLength);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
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

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

// An index into the world's material library.
struct hknpMaterialId : public hknpMaterialIdBase
{
    __forceinline hknpMaterialId() {}
    __forceinline explicit hknpMaterialId(hkUint16 i) : hknpMaterialIdBase(i) {}
    __forceinline hknpMaterialId(hknpMaterialIdBase b) : hknpMaterialIdBase(b.value()) {}
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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
        UNDEFINED,
        RAY_CAST,
        SHAPE_CAST,
        GET_CLOSEST_POINTS
    };
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// A body's index in the world's body array.
struct hknpBodyId : public hknpBodyIdBase
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 i) : hknpBodyIdBase(i) {}
    __forceinline hknpBodyId(hknpBodyIdBase b) : hknpBodyIdBase(b.value()) {}
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hknpBodyId m_id;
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


struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0
    };
};

struct hkcdRayCastResult
{
    __forceinline hkcdRayCastResult() {}
    __forceinline hkBool32 isHit() const { return m_value; }

    int m_value;
};

namespace hkcdRayCastTriangle
{
hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB,
    const hkVector4f& vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut,
    hkVector4f& nonUnitNormalOut);
}

struct hknpRayCastQuery : hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;

    __forceinline const hkSimdFloat32& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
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

    hkRefPtr<const Mesh> m_mesh;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkVector4f m_origin;
    hkVector4f m_direction;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) const;
};
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector DAT_143830df0;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getLeafData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, DAT_143830df0);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = this->m_domain;
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->m_nodes.begin() + slot.m_index;
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const int size = getSize();
			const T& value = m_stack.begin()[size - 1];
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryBase
{
    __forceinline void processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkcdVertex vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* triangleShape = m_queryContext->m_targetTriangle;
        triangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        triangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
        targetShapeInfo.m_parentShape = m_shape;
        targetShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, triangleShape, &targetShapeFilterData);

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
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = triangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, triangleShape,
            targetShapeFilterData, targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startPointCollector);
    }

    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        processLeaf(leaf.m_node->getLeafData());
    }

    const hknpExternMeshShape* m_shape;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startPointCollector;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray)
    {
        ShapeCastQueryBase::processLeaf(leaf);
    }

    // Per-child node filter the cast wrappers apply after their slab test; every node is enabled here.
    template <typename NODE_CONTEXT>
    __forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
    {
        return true;
    }
};
}

namespace hknpExternMeshShapeInternals
{
struct RayCastQuery
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf,
        const hkcdRay& ray)
    {
        processLeaf(leaf.m_node->getLeafData(), ray);
    }

    __forceinline void processLeaf(int leafShapeKey, const hkcdRay& ray)
    {
        const int triangleIndex = leafShapeKey;
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);

        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpTriangleShape* triangleShape = m_queryContext->m_targetTriangle;
            triangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
            triangleShape->m_convexRadius = m_shape->m_convexRadius;

            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, triangleShape, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = 0;
                shapeFilterInputA.m_rootShape = 0;
                shapeFilterInputA.m_parentShape = 0;
                shapeFilterInputA.m_shapeKey = 0xffffffff;
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = triangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
                        shapeFilterInputB))
                {
                    return;
                }
            }
        }

        hkSimdFloat32 fraction = m_collector->getEarlyOutHitFraction();
        hkVector4f normal;
        const hkcdRayCastResult rayResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, vertices[0],
            vertices[1], vertices[2], m_query->m_flags, fraction, normal);
        if (rayResult.isHit())
        {
            normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();

            hknpCollisionResult result;
            result.m_queryType = hknpCollisionQueryType::RAY_CAST;
            result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
            result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
            result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;

            result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
            result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
            result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
            result.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(m_targetShapeInfo->m_body);

            hkVector4f position;
            position.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction, fraction);
            result.m_normal.setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
            result.m_position.setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
            result.m_hitResult = rayResult.m_value;
            result.m_fraction = fraction.getReal();
            result.m_hitBodyInfo.m_shapeKey = shapeKey;

            m_collector->addHit(result);
        }
    }

    // Per-child node filter of the tree wrappers; every node is enabled here.
    template <typename NODE_CONTEXT>
    __forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
    {
        return true;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hknpCollisionQueryCollector* m_collector;
};
}


// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_max.setSub(aabb.m_max, ray.m_origin); local.m_min.setSub(aabb.m_min, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		hkPadSpu<QUERY*> m_query;
	};

	// Sweeps an AABB (m_ray.m_origin, grown by m_halfExtents) along the ray; visits the nodes it hits, the nearer child first.
	template <typename QUERY>
	struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkVector4 halfExtents = m_halfExtents;
			hkAabb expanded; expanded.m_min.setSub(context.m_aabb.m_min, halfExtents); expanded.m_max.setAdd(context.m_aabb.m_max, halfExtents);
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			hkAabb expanded0; expanded0.m_min.setSub(children[0].m_aabb.m_min, m_halfExtents); expanded0.m_max.setAdd(children[0].m_aabb.m_max, m_halfExtents);
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			hkAabb expanded1; expanded1.m_min.setSub(children[1].m_aabb.m_min, m_halfExtents); expanded1.m_max.setAdd(children[1].m_aabb.m_max, m_halfExtents);
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = ((hkcdIntersectRayAabb(m_ray, expanded0, &t0) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) | ((hkcdIntersectRayAabb(m_ray, expanded1, &t1) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		hkVector4 m_halfExtents;
		mutable int m_selectResult;
	};

	// Casts m_ray through the tree; visits the nodes it hits, the nearer child first.
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkcdStaticTreeDynamic6;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child is hit before the current best: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x141685250
template void hkcdTreeQueriesDynamic64::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTreeDynamic6::Slot>, hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTreeDynamic6::Slot>& stackInstance, hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& query);
}   // namespace f4m_141685250
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
