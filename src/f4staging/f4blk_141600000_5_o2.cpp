// src/f4staging/f4blk_141600000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141605d70
namespace f4m_141605d70 {
namespace hknpExternMeshShapeInternals
{
    struct hkSimdFloat32
    {
        __m128 m_real;
    };

    struct GetClosestPointsToConvexQueryBase
    {
        virtual ~GetClosestPointsToConvexQueryBase();
        unsigned int processLeaf(int leafData);
    };

    namespace GetClosestPointsToConvexQueryUnscaled
    {
        struct QueryVec
        {
            __m128 f00;
            __m128 v10;
        };

        struct QueryNode
        {
            unsigned char pad00[0x88];
            QueryVec* field88;
        };

        struct Query : GetClosestPointsToConvexQueryBase
        {
            unsigned int processLeaf(int leafData, hkSimdFloat32& distanceSquaredOut);
        };
    }
}

extern "C" __m128 DAT_143828470;

// src: PC_PDB_2019 0x141605d70
unsigned int hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::Query::processLeaf(int leafData, hkSimdFloat32& distanceSquaredOut)
{
    unsigned int result = GetClosestPointsToConvexQueryBase::processLeaf(leafData);
    QueryVec* node = ((QueryNode*)this)->field88;
    __m128 value = _mm_max_ps(DAT_143828470, node->v10);
    distanceSquaredOut.m_real = _mm_mul_ps(value, value);
    return result;
}
}   // namespace f4m_141605d70

// @f4 0x141605ef0
namespace f4m_141605ef0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf& arTransform, const hkAabb& arAabbIn, hkAabb& arAabbOut);
}

extern const __m128 DAT_143828470;   // zero
extern const __m128 DAT_143828570;   // 0.5

struct QueryCollector {
    uint64_t unk00;
    uint64_t unk08;
    hkSimdFloat32 m_earlyOutDistance;   // 10
};

namespace hknpExternMeshShapeInternals {
struct GetClosestPointsToConvexQueryScaled {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    QueryCollector* m_collector;   // 88
    uint64_t unk90;
    uint64_t unk98;
    hkTransformf m_targetToWorldWithScale;   // a0
    hkAabb m_queryAabb;                      // e0
    int m_selectResult;                      // 100
};
}
using hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled;

namespace hkcdStaticTree {
struct Codec3Axis6;
struct DefaultTreeStorage6;
struct DynamicStorage6;
template <class Storage>
class Tree {
public:
    struct Slot {
        hkAabb m_aabb;       // 00
        uint64_t unk20;
        uint64_t unk28;
    };
    struct NodeContext : public Slot {
        const Codec3Axis6* m_node;   // 30
        uint64_t unk38;
    };
};
}
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class Stack, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    enum IfProcessChildrenResult { PROCESS_NONE = 0, PROCESS_FIRST = 1, PROCESS_SECOND = 2 };
    template <class Query, class Storage>
    struct IfProcessChildren {
        template <class Context>
        static IfProcessChildrenResult call(Query& q, const Context* c);
    };
};

__forceinline __m128 HorizontalAdd3(__m128 v) {
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0))), _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)));
}

__forceinline bool ProcessChild(GetClosestPointsToConvexQueryScaled& q, const NodeContext& c) {
    __m128 maxDistance = _mm_max_ps(DAT_143828470, q.m_collector->m_earlyOutDistance.m_real);
    hkAabb aabb;
    hkAabbUtil::calcAabb(q.m_targetToWorldWithScale, c.m_aabb, aabb);
    __m128 center = _mm_mul_ps(_mm_add_ps(q.m_queryAabb.m_min.m_quad, q.m_queryAabb.m_max.m_quad), DAT_143828570);
    __m128 halfExtents = _mm_mul_ps(_mm_sub_ps(q.m_queryAabb.m_max.m_quad, q.m_queryAabb.m_min.m_quad), DAT_143828570);
    __m128 lo = _mm_sub_ps(aabb.m_min.m_quad, halfExtents);
    __m128 hi = _mm_add_ps(aabb.m_max.m_quad, halfExtents);
    __m128 clamped = _mm_min_ps(hi, _mm_max_ps(lo, center));
    __m128 diff = _mm_sub_ps(center, clamped);
    __m128 distanceSquared = HorizontalAdd3(_mm_mul_ps(diff, diff));
    return _mm_ucomile_ss(distanceSquared, _mm_mul_ps(maxDistance, maxDistance)) != 0;
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> DynamicTreeQueries;

// src: PC_PDB_2019 0x141605ef0
template <>
template <>
template <>
DynamicTreeQueries::IfProcessChildrenResult DynamicTreeQueries::IfProcessChildren<GetClosestPointsToConvexQueryScaled, hkcdStaticTree::DefaultTreeStorage6>::call<NodeContext>(GetClosestPointsToConvexQueryScaled& q, const NodeContext* c) {
    int result = (ProcessChild(q, c[0]) ? 1 : 0) | (ProcessChild(q, c[1]) ? 2 : 0);
    return static_cast<IfProcessChildrenResult>(result);
}
}   // namespace f4m_141605ef0
