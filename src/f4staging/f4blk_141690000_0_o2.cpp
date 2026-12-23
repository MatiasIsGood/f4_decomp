// src/f4staging/f4blk_141690000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x141690020
namespace f4m_141690020 {
// src: PC_PDB_2019 (hkcdSimdTree), 48-byte build context
class hkcdSimdTree {
public:
    class BuildContext {
    public:
        virtual void onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes);
    };
};

// src: PC_PDB_2019 0x141690020
void hkcdSimdTree::BuildContext::onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes)
{
}
}   // namespace f4m_141690020

// @f4 0x141690030
namespace f4m_141690030 {
// src: reasoned
struct Boxes4 {
    __m128 minX, maxX, minY, maxY, minZ, maxZ;  // src: reasoned
};

// src: reasoned
struct Mask4 {
    __m128 mask;  // src: reasoned
};

// src: reasoned
Mask4 FUN_141690030(const Boxes4& a, const Boxes4& b) {
    __m128 x = _mm_and_ps(_mm_cmple_ps(a.minX,b.maxX), _mm_cmple_ps(b.minX,a.maxX));
    __m128 y = _mm_and_ps(_mm_cmple_ps(a.minY,b.maxY), _mm_cmpge_ps(a.maxY,b.minY));
    __m128 z = _mm_and_ps(_mm_cmple_ps(a.minZ,b.maxZ), _mm_cmpge_ps(a.maxZ,b.minZ));
    Mask4 r;
    r.mask = _mm_and_ps(_mm_and_ps(x, y), z);
    return r;
}
}   // namespace f4m_141690030

// @f4 0x141690080
namespace f4m_141690080 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
void FUN_141690080(UnknownRecord* record, int value)
{
    record->unk08 -= value;
}
}   // namespace f4m_141690080

// @f4 0x141690090
namespace f4m_141690090 {
class hkMemoryAllocator
{
public:
    virtual void allocatorFn0();
    virtual void allocatorFn1();
    virtual void allocatorFn2();
    virtual void allocatorFn3();
    virtual void deallocate(void* ptr, int numBytes);
};

extern char DAT_14382a4d0[8];

template <class Element, class Allocator>
class hkArray
{
public:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            ((hkMemoryAllocator*)(void*)DAT_14382a4d0)->deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(Element));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkcdDynamicTree
{
    struct DynamicStorage32
    {
    };

    template <class Storage>
    class Tree
    {
    public:
        struct SAHTask
        {
            hkArray<int, DynamicStorage32> m_children;
            char m_padding[8];
        };
    };
}

namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x141690090
template <>
void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::popBack(int numToRemove)
{
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask SAHTask;
    hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove);
    m_size -= numToRemove;
}
}   // namespace f4m_141690090

// @f4 0x141690860
namespace f4m_141690860 {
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

    hkUint32 processLeaf(int triangleIndex);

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

// src: PC_PDB_2019 0x141690860
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf(int triangleIndex)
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
}   // namespace f4m_141690860

// @f4 0x141690b40
namespace f4m_141690b40 {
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
  void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
// src: PC_PDB_2019 0x141690b40
void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(
    const LeafContext &leaf, const hkcdRay &ray) {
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
}   // namespace f4m_141690b40

// @f4 0x141690ff0
namespace f4m_141690ff0 {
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
    // The triangle normal, as hkVector4Util::setNormalOfTriangle computes it; the game's cross product multiplies
    // the shuffled second edge by the first (the shared header has the operands the other way round).
    hkVector4f ba; ba.setSub(b, a);
    hkVector4f ca; ca.setSub(c, a);
    {
      const hkQuadFloat32 cross0 = _mm_mul_ps(_mm_shuffle_ps(ca.m_quad, ca.m_quad, 0xc9), ba.m_quad);
      const hkQuadFloat32 cross1 = _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(ba.m_quad, ba.m_quad, 0xc9));
      const hkQuadFloat32 diff = _mm_sub_ps(cross0, cross1);
      normal.m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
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
  void processLeaf(int leafShapeKey, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
// src: PC_PDB_2019 0x141690ff0
void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(int leafShapeKey,
                                                             const hkcdRay &ray) {
  const unsigned leafData = leafShapeKey;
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
}   // namespace f4m_141690ff0
