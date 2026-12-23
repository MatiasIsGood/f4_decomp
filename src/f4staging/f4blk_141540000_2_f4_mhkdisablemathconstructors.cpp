// src/f4staging/f4blk_141540000_2_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415421a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415421a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;
class hknpCdBody;
class hknpSolverInfo;
class hkDiagonalizedMassProperties;
class hkGeometry;

typedef hkUint32 hknpShapeKey;

extern const char DAT_142dbd810[];
extern const char DAT_142dbd860[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// src: PDB 1.10.155 (class and members)
struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

// src: PDB 1.10.155 (class and members)
struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

// src: PDB 1.10.155 (class and members)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeKeyPath
{
public:
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hknpShapeKey getKey() const { return m_key; }

    hknpShapeKey m_key;
    int m_size;
};

// src: PDB 1.10.155 (class and members)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo() {}

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (class and members)
struct hknpCollisionQuery
{
    hkPadSpu<const void*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (class and members)
struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

// src: PDB 1.10.155 (class and members)
class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig
    {
    };

    struct BuildSurfaceGeometryConfig
    {
    };

    struct SdfQuery
    {
    };

    struct SdfContactPoint
    {
    };

    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    bool isEnabled() const { return getFlags() & IS_ENABLED; }
    const hkTransformf& getTransform() const { return m_transform; }
    const hknpShape* getShape() const { return m_shape; }
    hkUint16 getShapeTag() const { return m_shapeTag; }

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

// src: PDB 1.10.155 (class and members)
class hknpCompoundShape : public hknpShape
{
public:
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& cdBody, int lod) const;
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massProperties) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& buildConfig, hkGeometry* geometry) const;
    virtual void checkConsistency() const;

    const hknpShapeInstance& getInstance(hknpShapeInstanceId instanceId) const { return m_instances[instanceId.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
    hkUint8 unknown070[0x10];
    hkAabb m_aabb;
    hkUint8 unknown0a0[0x20];
};

extern const hkIntVector DAT_143830df0;

// src: PDB 1.10.155 (class and members)
class hkcdStaticTree
{
public:
    // src: PDB 1.10.155 (class and members)
    struct Codec3Axis
    {
    public:
        static void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
        {
            hkVector4f extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4f::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>(reinterpret_cast<const hkUint32*>(&childA));
                bitsA.setSplit8To32(bytes);
                bytes.load<1>(reinterpret_cast<const hkUint32*>(&childB));
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32(bitsA, 4);
            imaxA.setAnd(bitsA, DAT_143830df0);
            iminB.setShiftRight32(bitsB, 4);
            imaxB.setAnd(bitsB, DAT_143830df0);

            hkVector4f minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbOutA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbOutA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbOutB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbOutB.m_max.setSubMul(parent.m_max, maxB, extent);
        }

        hkUint8 m_xyz[3];
    };

    // src: PDB 1.10.155 (class and members)
    struct Codec3Axis6 : public Codec3Axis
    {
    public:
        unsigned int isInternal() const { return m_hiData & 0x80; }
        int getData() const { return (m_hiData << 16) | m_loData; }
        int getDelta() const { return 2 * (((m_hiData & 0x7f) << 16) | m_loData); }

        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    // src: PDB 1.10.155 (class and members)
    template <typename StorageNode>
    struct DynamicStorage
    {
    public:
        const StorageNode* getNode(int index, bool useCache) const { return &m_nodes[index]; }

        hkArray<StorageNode, hkContainerHeapAllocator> m_nodes;
    };

    // src: PDB 1.10.155 (class and members)
    class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
    {
    public:
        typedef Codec3Axis6 Node;
    };

    // src: PDB 1.10.155 (class and members)
    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // src: PDB 1.10.155 (class and members)
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 unknown024[0xc];
        };

        // src: PDB 1.10.155 (class and members)
        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
            hkUint8 unknown038[8];
        };

        bool isEmpty() const { return this->m_nodes.getSize() == 0; }
        int getRoot() const { return 0; }
        void getDomain(hkAabb& domainOut) const { domainOut.m_min = m_domain.m_min; domainOut.m_max = m_domain.m_max; }

        void initializeRootContext(NodeContext& context, bool useCache) const
        {
            context.m_aabb = m_domain;
            context.m_node = this->getNode(getRoot(), useCache);
            context.m_index = getRoot();
        }

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
        {
            children[0].m_index = context.m_index + 1;
            children[1].m_index = context.m_index + context.m_node->getDelta();
            children[0].m_node = this->getNode(children[0].m_index, useCache);
            children[1].m_node = this->getNode(children[1].m_index, useCache);
            Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        hkAabb m_domain;
    };
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hknpStaticCompoundShapeTree;

// src: PDB 1.10.155 (class and members)
class hknpStaticCompoundShapeData : public hkReferencedObject
{
public:
    hknpStaticCompoundShapeTree m_aabbTree;
};

// src: PDB 1.10.155 (class and members)
class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    virtual bool updateAabb();
    virtual void getInstanceAabb(hknpShapeInstanceId id, hkAabb& aabbOut) const;

    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

// src: PDB 1.10.155 (class and members)
class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape
{
public:
    static const hknpStaticCompoundShapeTree& getTree(const hknpStaticCompoundShape& scs)
    {
        return scs.m_boundingVolumeData->m_aabbTree;
    }

    static hknpStaticCompoundShapeTree& getTree(hknpStaticCompoundShape& scs)
    {
        return scs.m_boundingVolumeData->m_aabbTree;
    }
};

// src: PC_PDB_2019 0x1415421a0
bool hknpStaticCompoundShape::updateAabb()
{
    hkAabb aabb;
    typedef hknpStaticCompoundShapeTree::NodeContext NodeContext;
    aabb.setEmpty();
    const hknpStaticCompoundShapeTree& tree = hknpStaticCompoundShapeInternals::getTree(*this);
    if (!tree.isEmpty())
    {
        hkInplaceArray<NodeContext, 32, hkContainerHeapAllocator> stack;
        tree.initializeRootContext(stack.expandOne(), true);
        while (stack.getSize() != 0)
        {
            NodeContext node = stack.back();
            stack.popBack();
            if (node.m_node->isInternal())
            {
                tree.fetchChildren(node, stack.expandBy(2), true);
            }
            else
            {
                const hknpShapeInstance& instance = this->getInstance(hknpShapeInstanceId(node.m_node->getData()));
                if (instance.isEnabled())
                {
                    aabb.includeAabb(node.m_aabb);
                }
            }
        }
        if (aabb.isEmpty())
        {
            hkStringBuf str;
            str.printf(DAT_142dbd810, this);
            hkAabb domain;
            tree.getDomain(domain);
            hkVector4f center;
            domain.getCenter(center);
            aabb.includePoint(center);
        }
    }
    else
    {
        hkStringBuf str;
        str.printf(DAT_142dbd860, this);
        aabb.includePoint(hkVector4f::getConstant<HK_QUADREAL_0>());
    }
    if (!aabb.equals(m_aabb))
    {
        m_aabb = aabb;
        return true;
    }
    return false;
}
}   // namespace f4m_1415421a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141542e30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141542e30 {

#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-ins for the hknp types the compound shape cast touches (layouts from the 2019 PDB).
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;

// Per-thread Havok timer stream (hkMonitorStream::m_instance is a thread-local slot).
extern unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(DAT_145b02f18); }
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


// Scoped timer: begins a "Tt" block on construction and closes it with "Et" on destruction.
class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(const char* name) : m_stream(hkMonitorStream::getInstancePtr())
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = name;
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    __forceinline ~hkTimeBlock()
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    hkMonitorStream* m_stream;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint32 m_memSizeAndFlags;
    hkUint32 m_referenceCount;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    hkUint64 unk28;
};

class hknpCompoundShape : public hknpShape
{
public:
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint64 unk58;
    hkUint64 unk60;
    hkUint64 unk68;
    hkUint64 unk70;
    hkUint64 unk78;
    hkUint64 unk80;
    hkUint64 unk88;
    hkUint64 unk90;
    hkUint64 unk98;
    hkUint64 unkA0;
    hkUint64 unkA8;
    hkUint64 unkB0;
    hkUint64 unkB8;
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
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    __forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction)
    {
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_direction = dir;
        m_origin = origin;
        m_invDirection = invDir;
    }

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

struct hknpStaticCompoundShapeTree
{
    hkUint64 unk00;
};

struct hknpStaticCompoundShapeData
{
    void* unk00;
    hkUint64 unk08;
    hknpStaticCompoundShapeTree m_aabbTree;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);

    hknpStaticCompoundShapeData* m_boundingVolumeData;
    hkUint64 unkC8;
};

class hknpStaticCompoundShapeInternals
{
public:
    typedef hknpStaticCompoundShape CompoundShape;
    typedef hknpStaticCompoundShapeTree Tree;

    static __forceinline const Tree& getTree(const CompoundShape& shape) { return shape.m_boundingVolumeData->m_aabbTree; }
};

namespace hkcdTreeQueriesStacks
{
struct Dynamic
{
};
}

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename QUERY>
    static void aabbCastExternal(const TREE& tree, const hkcdRay& ray, const hkVector4f& halfExtents, QUERY& query);
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals : INTERNALS
{
    typedef typename INTERNALS::CompoundShape CompoundShape;

    template <int USE_INSTANCE_FILTER>
    struct ShapeCast
    {
        __forceinline void initialize(const CompoundShape* compoundShape, const hknpShapeKeyMask* shapeKeyMask,
            hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
            const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
            const hknpShapeQueryInfo* targetShapeInfo, bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
        {
            m_compoundShape = compoundShape;
            m_shapeKeyMask = shapeKeyMask;
            m_queryContext = queryContext;
            m_query = query;
            m_queryShapeInfo = queryShapeInfo;
            m_targetShapeFilterData = targetShapeFilterData;
            m_targetShapeInfo = targetShapeInfo;
            m_shapeTagCodec = queryContext->m_shapeTagCodec;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
            m_startCollector = startCollector;
        }

        const CompoundShape* m_compoundShape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
    };

    template <int USE_INSTANCE_FILTER>
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const CompoundShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

template <typename INTERNALS>
template <int USE_INSTANCE_FILTER>
__forceinline void hknpCompoundShapeInternals<INTERNALS>::castShapeImpl(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const CompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hkTimeBlock timeBlock("TtCompoundCastShape");

    hkTransformf queryToTargetWithScale;
    {
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        queryToTargetWithScale.getColumn(0).setMul(queryToTarget.getColumn(0), queryShapeInfo.m_shapeScale.getComponent<0>());
        queryToTargetWithScale.getColumn(1).setMul(queryToTarget.getColumn(1), queryShapeInfo.m_shapeScale.getComponent<1>());
        queryToTargetWithScale.getColumn(2).setMul(queryToTarget.getColumn(2), queryShapeInfo.m_shapeScale.getComponent<2>());
        queryToTargetWithScale.getColumn(3).setAdd(queryToTarget.getColumn(3), queryShapeInfo.m_shapeScaleOffset);
    }

    hkAabb localQueryAabb;
    query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);

    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
    localQueryAabb.expandBy(aabbExpansion);

    {
        hkVector4f rayStart;
        localQueryAabb.getCenter(rayStart);
        hkcdRay localRay;
        localRay.setOriginDirection(rayStart, query.m_ray.m_direction);
    
        hkVector4f localQueryAabbHalfExtents;
        localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);
    
        ShapeCast<USE_INSTANCE_FILTER> cmpQuery;
        cmpQuery.initialize(&targetShape, targetShapeInfo.m_shapeKeyMask, queryContext, &query, &queryShapeInfo,
            &targetShapeFilterData, &targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
    
        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbCastExternal(
            getTree(targetShape), localRay, localQueryAabbHalfExtents, cmpQuery);
    }

}

// src: PC_PDB_2019 0x141542e30
void hknpStaticCompoundShape::castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    const hknpStaticCompoundShape* compoundShape = static_cast<const hknpStaticCompoundShape*>(targetShape);
    if (targetShapeInfo.m_shapeKeyMask)
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::castShapeImpl<1>(queryContext, query,
            queryShapeInfo, *compoundShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector,
            startCollector);
    }
    else
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::castShapeImpl<0>(queryContext, query,
            queryShapeInfo, *compoundShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector,
            startCollector);
    }
}
}   // namespace f4m_141542e30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
