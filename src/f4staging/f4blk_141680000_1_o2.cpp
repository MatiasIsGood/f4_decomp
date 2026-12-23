// src/f4staging/f4blk_141680000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include "hkAabb16.h"

// @f4 0x141681080
namespace f4m_141681080 {
// Stand-ins for the Havok tree/query types; fields sit at the original offsets.

struct Codec3Axis6
{
    unsigned char reserved[3];   // 0x00
    unsigned char keyHigh;       // 0x03
    unsigned short keyLow;       // 0x04
};

struct NodeSlot
{
    unsigned char reserved[0x30];
};

struct NodeContext
{
    NodeSlot slot;               // 0x00
    const Codec3Axis6* node;     // 0x30
};

extern "C" const int DAT_142dbe8c0[];

extern void FUN_1414d7200(hkMemoryAllocator& mem, void* array, int sizeElem);
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ResultArray
{
    unsigned int* data;          // 0x00
    int size;                    // 0x08
    int capacityAndFlags;        // 0x0c
};

// Object at query+0x20.
struct MeshData
{
    void* first;                 // 0x00
    void* second;                // 0x08
    unsigned char reserved[0x18 - 0x10];
    unsigned int mask;           // 0x18
    int shiftBase;               // 0x1c
};

// Object reached through query+0x00; virtual slot 6 decodes a triangle.
struct MeshAccessor
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual unsigned int v06(unsigned int key);
};

// Object at query+0x00.
struct QueryState
{
    void* vtable;                // 0x00
    unsigned char reserved0[0x12 - 0x08];
    unsigned char depth;         // 0x12
    unsigned char reserved1[0x60 - 0x13];
    MeshAccessor* accessor;      // 0x60
};

// 16-byte compressed AABB read from query+0x30.
struct CompressedAabb
{
    unsigned short minLow;       // 0x00
    unsigned int minHigh;        // 0x04
    unsigned long long extent;   // 0x08
};

struct QueryHolder
{
    unsigned long long reserved; // 0x00
    unsigned long long present;  // 0x08
};

// Virtual slot 5 of the object at query+0x28.
struct BroadphaseCalls
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(unsigned short triangle, int count, void* first, void* second,
                     QueryState* state, int key, void* unused, const CompressedAabb* aabb);
};

// Virtual slot 5 of the callback held by the object at query+0x10.
struct LeafInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30

};

struct AabbInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30
};

struct CombinedInfo
{
    LeafInfo info;               // 0x00
    AabbInfo aabbInfo;           // 0x38
};

struct LeafCallback
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool v05(int count, bool earlyOut, const LeafInfo& info, const AabbInfo& aabbInfo);
};

struct CallbackHolder
{
    LeafCallback* callback;      // 0x00
    unsigned short short8;       // 0x08
    unsigned int intC;           // 0x0c
    void* ptr10;                 // 0x10
};

struct SourceData
{
    unsigned long long qword0;   // 0x00
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned int int18;          // 0x18
};

struct QueryObject
{
    QueryState* state;           // 0x00
    QueryHolder* holder;         // 0x08
    CallbackHolder* callbacks;   // 0x10
    SourceData* source;          // 0x18
    MeshData* mesh;              // 0x20
    BroadphaseCalls* calls;      // 0x28
    CompressedAabb* aabb;        // 0x30
    ResultArray* results;        // 0x38
};

struct Wrapper
{
    QueryObject* object;         // 0x00
    void FUN_141681080(NodeContext const& leaf);
};

// src: PC_PDB_2019 0x141681080
void Wrapper::FUN_141681080(NodeContext const& leaf)
{
    QueryObject* s = object;
    const Codec3Axis6* node = leaf.node;
    unsigned int key = ((unsigned int)node->keyHigh << 16) | (unsigned int)node->keyLow;
    int base = s->mesh->shiftBase;
unsigned int sum = (unsigned int)s->state->depth + (unsigned int)base;
    unsigned __int64 shift = 0x20ull - sum;
    unsigned int leafKey = ((key + 1) << shift) - 1;
    leafKey |= (unsigned int)DAT_142dbe8c0[base] & s->mesh->mask;

    if (s->holder->present != 0)
    {
        void* zero = nullptr;
        CompressedAabb aabb = *s->aabb;
        unsigned int triangle = s->state->accessor->v06(key);
        s->calls->v05((unsigned short)triangle, 5, s->mesh->first,
                             s->mesh->second, s->state, (int)leafKey, zero, &aabb);

        CallbackHolder* holder = s->callbacks;
        LeafCallback* cb = holder->callback;
        if (cb == nullptr) goto mainAppend;
        CombinedInfo combined;
        LeafInfo& info = combined.info;
        AabbInfo& aabbInfo = combined.aabbInfo;
        info.int4 = 0;
        info.qword8 = 0;
        info.short0 = 0xffff;
        info.short0 = holder->short8;
        info.int4 = holder->intC;
        info.qword8 = (unsigned long long)holder->ptr10;
        info.qword10 = s->source->qword0;
        info.qword18 = s->source->qword8;
        info.qword20 = s->source->qword10;
        info.int28 = s->source->int18;
        info.ptr30 = zero;

        aabbInfo.short0 = aabb.minLow;
        aabbInfo.int4 = aabb.minHigh;
        aabbInfo.qword8 = aabb.extent;
        aabbInfo.qword10 = (unsigned long long)s->mesh->first;
        aabbInfo.qword18 = (unsigned long long)s->mesh->second;
        aabbInfo.qword20 = (unsigned long long)s->state;
        aabbInfo.int28 = (unsigned int)leafKey;
        aabbInfo.ptr30 = zero;

        if (cb->v05((int)(unsigned long long)zero + 5, true, info, aabbInfo))
        {
        mainAppend:
            ResultArray* results = s->results;
            if (results->size == (results->capacityAndFlags & 0x3fffffff))
                FUN_1414d7200(DAT_14382a4d0, results, 4);
            results->data[results->size] = leafKey;
            ++results->size;
        }
        return;
    }

    ResultArray* results = s->results;
    if (results->size == (results->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, results, 4);
    results->data[results->size] = leafKey;
    ++results->size;
}
}   // namespace f4m_141681080

// @f4 0x141681290
namespace f4m_141681290 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 DAT_142dbe8c0[];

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
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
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
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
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
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141681290
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<
//     hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<
//     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void FUN_141681290(
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace f4m_141681290

// @f4 0x1416815c0
namespace f4m_1416815c0 {
// src: PC_PDB_2019 0x1416815c0
// Stand-ins for the Havok tree/query types; fields sit at the original offsets.

struct Codec3Axis6
{
    unsigned char reserved[3];   // 0x00
    unsigned char keyHigh;       // 0x03
    unsigned short keyLow;       // 0x04
};

struct NodeSlot
{
    unsigned char reserved[0x30];
};

struct NodeContext
{
    NodeSlot slot;               // 0x00
    const Codec3Axis6* node;     // 0x30
};

extern "C" const int DAT_142dbe8c0[];

class hkMemoryAllocator
{
};
class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;

struct ResultArray
{
    unsigned int* data;          // 0x00
    int size;                    // 0x08
    int capacityAndFlags;        // 0x0c
};

// Object at query+0x20.
struct MeshData
{
    void* first;                 // 0x00
    void* second;                // 0x08
    unsigned char reserved[0x18 - 0x10];
    unsigned int mask;           // 0x18
    int shiftBase;               // 0x1c
};

// Object reached through query+0x00; virtual slot 6 decodes a triangle.
struct MeshAccessor
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual unsigned int v06(unsigned int key);
};

// Object at query+0x00.
struct QueryState
{
    void* vtable;                // 0x00
    unsigned char reserved0[0x12 - 0x08];
    unsigned char depth;         // 0x12
    unsigned char reserved1[0x60 - 0x13];
    MeshAccessor* accessor;      // 0x60
};

// 16-byte compressed AABB read from query+0x30.
struct CompressedAabb
{
    unsigned short minLow;       // 0x00
    unsigned int minHigh;        // 0x04
    unsigned long long extent;   // 0x08
};

struct QueryHolder
{
    unsigned long long reserved; // 0x00
    unsigned long long present;  // 0x08
};

// Virtual slot 5 of the object at query+0x28.
struct BroadphaseCalls
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(unsigned short triangle, int count, void* first, void* second,
                     QueryState* state, int key, void* unused, const CompressedAabb* aabb);
};

// Virtual slot 5 of the callback held by the object at query+0x10.
struct LeafInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30

};

struct AabbInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30
};

struct CombinedInfo
{
    LeafInfo info;               // 0x00
    AabbInfo aabbInfo;           // 0x38
};

struct LeafCallback
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool v05(int count, bool earlyOut, const LeafInfo& info, const AabbInfo& aabbInfo);
};

struct CallbackHolder
{
    LeafCallback* callback;      // 0x00
    unsigned short short8;       // 0x08
    unsigned int intC;           // 0x0c
    void* ptr10;                 // 0x10
};

struct SourceData
{
    unsigned long long qword0;   // 0x00
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned int int18;          // 0x18
};

struct QueryObject
{
    QueryState* state;           // 0x00
    QueryHolder* holder;         // 0x08
    CallbackHolder* callbacks;   // 0x10
    SourceData* source;          // 0x18
    MeshData* mesh;              // 0x20
    BroadphaseCalls* calls;      // 0x28
    CompressedAabb* aabb;        // 0x30
    ResultArray* results;        // 0x38
};

struct Wrapper
{
    QueryObject* object;         // 0x00
    void FUN_1416815c0(NodeContext const& leaf);
};

void Wrapper::FUN_1416815c0(NodeContext const& leaf)
{
    QueryObject* s = object;
    const Codec3Axis6* node = leaf.node;
    unsigned int key = ((unsigned int)node->keyHigh << 16) | (unsigned int)node->keyLow;
    int base = s->mesh->shiftBase;
unsigned int sum = (unsigned int)s->state->depth + (unsigned int)base;
    unsigned __int64 shift = 0x20ull - sum;
    unsigned int leafKey = ((key + 1) << shift) - 1;
    leafKey |= (unsigned int)DAT_142dbe8c0[base] & s->mesh->mask;

    if (s->holder->present != 0)
    {
        void* zero = nullptr;
        CompressedAabb aabb = *s->aabb;
        unsigned int triangle = s->state->accessor->v06(key);
        s->calls->v05((unsigned short)triangle, 5, s->mesh->first,
                             s->mesh->second, s->state, (int)leafKey, zero, &aabb);

        CallbackHolder* holder = s->callbacks;
        LeafCallback* cb = holder->callback;
        if (cb == nullptr) goto mainAppend;
        CombinedInfo combined;
        LeafInfo& info = combined.info;
        AabbInfo& aabbInfo = combined.aabbInfo;
        info.int4 = 0;
        info.qword8 = 0;
        info.short0 = 0xffff;
        info.short0 = holder->short8;
        info.int4 = holder->intC;
        info.qword8 = (unsigned long long)holder->ptr10;
        info.qword10 = s->source->qword0;
        info.qword18 = s->source->qword8;
        info.qword20 = s->source->qword10;
        info.int28 = s->source->int18;
        info.ptr30 = zero;

        aabbInfo.short0 = aabb.minLow;
        aabbInfo.int4 = aabb.minHigh;
        aabbInfo.qword8 = aabb.extent;
        aabbInfo.qword10 = (unsigned long long)s->mesh->first;
        aabbInfo.qword18 = (unsigned long long)s->mesh->second;
        aabbInfo.qword20 = (unsigned long long)s->state;
        aabbInfo.int28 = (unsigned int)leafKey;
        aabbInfo.ptr30 = zero;

        if (cb->v05((int)(unsigned long long)zero + 5, true, info, aabbInfo))
        {
        mainAppend:
            ResultArray* results = s->results;
            if (results->size == (results->capacityAndFlags & 0x3fffffff))
                hkArrayUtil::_reserveMore(DAT_14382a4d0, results, 4);
            results->data[results->size] = leafKey;
            ++results->size;
        }
        return;
    }

    ResultArray* results = s->results;
    if (results->size == (results->capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, results, 4);
    results->data[results->size] = leafKey;
    ++results->size;
}
}   // namespace f4m_1416815c0

// @f4 0x1416817d0
namespace f4m_1416817d0 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 DAT_142dbe8c0[];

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
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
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
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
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
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x1416817d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<
//     hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<
//     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void FUN_1416817d0(
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace f4m_1416817d0

// @f4 0x141681b00
namespace f4m_141681b00 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned DAT_142dbe8c0[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void FUN_1416540a0(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void FUN_141654140(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float DAT_142cbf224;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void
hknpExternMeshShapeInternals::RayCastQuery::processLeaf(const LeafContext &leaf,
                                                        const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (DAT_142dbe8c0[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = DAT_142cbf224;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    FUN_1416540a0(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    FUN_141654140(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Query> struct RayCastWrapperExternal {
    Query *m_query;
    hkcdRay m_ray;
    template <class Context> void processLeaf(const Context &leaf) const {
      m_query->processLeaf(leaf, m_ray);
    }
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>
        RayWrapper;

// src: SYMBOL 0x141681b00
template void RayWrapper::processLeaf<LeafContext>(const LeafContext &) const;
}   // namespace f4m_141681b00

// @f4 0x141681fc0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141681fc0 {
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
struct ShapeCastQueryScaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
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
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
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

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141681fc0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hknpExternMeshShapeInternals::ShapeCastQueryScaled>
void FUN_141681fc0(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hknpExternMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace f4m_141681fc0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
