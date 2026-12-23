// src/f4staging/f4blk_141590000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415947f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415947f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1415947f0
namespace hkAabbUtil {
    void calcAabb(const hkTransformf&, const hkAabb&, hkAabb&);
}

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdStaticTree {
    class DynamicStorage4;
    class Codec3Axis4;
    template<class Storage> class Tree {
    public:
        struct Slot {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };
        struct NodeContext : Slot {
            const Codec3Axis4* m_node;
        };
    };
}

class hkcdStaticMeshTreeBase {
public:
    struct Section;
    struct Primitive;
    struct CodecParameters {
        hkVector4f m_origin, m_scale;
    };
};

struct hknpCompressedMeshShapeTreeDataRun;
template<class Key, class Vertex, int SectionBits, int PrimitiveBits> struct hkcdStaticMeshTreeCommonConfig;
template<class Config, class Run> class hkcdStaticMeshTree {
public:
    struct Decoder {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const Run* m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    };
    struct BaseUnaryQuery {
        Decoder m_decoder;
    };
};

class hknpCollisionQueryContext;
class hknpShapeCastQuery;
class hknpShapeQueryInfo;
class hknpQueryFilterData;
class hknpShapeTagCodec;
class hknpCompositeShape;
namespace hknpCompressedMeshShapeInternals {
    struct KeyMask;
    struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery {
        int m_bitsShift;
        const KeyMask* m_mask;
    };
    struct ShapeCastQueryBase : BaseUnaryQuery {
        hkTransformf m_queryToMesh;
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpCompositeShape* m_targetShape;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
    };
    struct ShapeCastQueryScaled : ShapeCastQueryBase {
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

namespace hkcdTreeQueriesStacks { struct Dynamic; }
template<class Stack, int Capacity, int Flags> class hkcdTreeQueries {
public:
    template<class Query, class Section> struct IfProcessChildren {
        struct Member {
            template<class Node> static int call(Query& q, const Node* children);
        };
    };
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryScaled ScaledQuery;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfProcessChildren<ScaledQuery, hkcdStaticMeshTreeBase::Section>::Member QueryMember;

static_assert(offsetof(ScaledQuery, m_collector) == 0x120, "collector offset");
static_assert(sizeof(NodeContext) == 0x40, "child stride");

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:59 (HK_FORCE_INLINE),
// with hkcdRayDirectionAabbIntersect from the same file, line 14 (HK_FORCE_INLINE), folded in
static inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& box, hkSimdFloat32& fraction) {
    hkAabb relAabb;
    relAabb.m_min.setSub(box.m_min, ray.m_origin);
    relAabb.m_max.setSub(box.m_max, ray.m_origin);
    hkVector4f dNearTemp, dFarTemp;
    dNearTemp.setMul(relAabb.m_min, ray.m_invDirection);
    dFarTemp.setMul(relAabb.m_max, ray.m_invDirection);
    hkVector4f dNear, dFar;
    dNear.setMin(dNearTemp, dFarTemp);
    dFar.setMax(dNearTemp, dFarTemp);
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    fraction = nearMax;
    return nearMax.isLessEqual(farMin);
}

// src: PC_PDB_2019 0x1415947f0
template<> template<> template<> int QueryMember::call<NodeContext>(ScaledQuery& q, const NodeContext* children)
{
    hkAabb targetAabb0Ws, targetAabb1Ws;
    hkAabbUtil::calcAabb(q.m_targetToWorldWithScale, children[0].m_aabb, targetAabb0Ws);
    hkAabbUtil::calcAabb(q.m_targetToWorldWithScale, children[1].m_aabb, targetAabb1Ws);
    hkAabb expanded0, expanded1;
    expanded0.m_min.setSub(targetAabb0Ws.m_min, q.m_halfExtent);
    expanded0.m_max.setAdd(targetAabb0Ws.m_max, q.m_halfExtent);
    expanded1.m_min.setSub(targetAabb1Ws.m_min, q.m_halfExtent);
    expanded1.m_max.setAdd(targetAabb1Ws.m_max, q.m_halfExtent);

    hkSimdFloat32 frac0 = q.m_collector->m_earlyOutThreshold;
    hkSimdFloat32 frac1 = frac0;
    const int ret = (hkcdIntersectRayAabb(q.m_ray, expanded0, frac0) ? 1 : 0)
                  | (hkcdIntersectRayAabb(q.m_ray, expanded1, frac1) ? 2 : 0);
    if (ret == 3)
    {
        const bool secondFirst = frac1 < frac0;
        q.m_selectResult = secondFirst;
    }
    return ret;
}




}   // namespace f4m_1415947f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
