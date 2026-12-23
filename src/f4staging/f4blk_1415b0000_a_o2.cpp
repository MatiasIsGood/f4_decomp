// src/f4staging/f4blk_1415b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1415ba150
namespace f4m_1415ba150 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t FUN_1415ba150(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_1415ba150

// @f4 0x1415ba1c0
namespace f4m_1415ba1c0 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t FUN_1415ba1c0(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_1415ba1c0

// @f4 0x1415ba3f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415ba3f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdStaticMeshTreeBase { struct Section; };
namespace hkcdStaticTree {
    
    class DynamicStorage4;
    struct Codec3Axis4;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis4* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpCompressedMeshShapeInternals {
    struct GetClosestPointsToConvexQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[296];
        hknpCollisionQueryCollector* m_collector;
    };
    struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkTransformf m_targetToWorldWithScale;
        hkAabb m_queryAabb;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Compare the closest possible distance between the two bounds to the collector threshold.
// src: PC_PDB_2019 0x1415ba3f0
template<> unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled::processNode<hkcdStaticMeshTreeBase::Section, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const
{
    hkSimdFloat32 threshold;
    threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
    hkAabb targetAabbWS;
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWS);
    hkVector4f center, halfExtent;
    m_queryAabb.getCenter(center);
    m_queryAabb.getHalfExtents(halfExtent);
    hkVector4f lower, upper;
    lower.setSub(targetAabbWS.m_min, halfExtent);
    upper.setAdd(targetAabbWS.m_max, halfExtent);
    hkVector4f closest;
    closest.setMax(lower, center);
    closest.setMin(upper, closest);
    hkVector4f delta;
    delta.setSub(center, closest);
    const hkSimdFloat32 squaredDistance = delta.lengthSquared<3>();
    return squaredDistance.isLessEqual(threshold * threshold);
}
}   // namespace f4m_1415ba3f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415ba4a0
namespace f4m_1415ba4a0 {
extern __m128 DAT_143828470;
uint32_t FUN_1414e7600(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void FUN_1417c3bd0(uint8_t *, uint8_t *, uint8_t *);

uint32_t FUN_1415ba4a0(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    __m128 v2;
    __m128 s48;
    uint8_t s38[16];
    uint8_t s28[32];

    v2 = _mm_max_ps(DAT_143828470, *(__m128 *)(*(int64_t *)(self + 0xe0) + 0x10));
    s48 = _mm_mul_ps(v2, v2);
    FUN_1417c3bd0(*(uint8_t **)(*(int64_t *)(self + 0xd8) + 0x20),(uint8_t *)a1,s28);
    v1 = FUN_1414e7600 (*(uint8_t **)(self + 0xb0),(uint8_t *)(self + 0x1b0), (uint8_t *)(self + 0x1f0),s28,(uint8_t *)&s48,s38);
    return v1;
}
}   // namespace f4m_1415ba4a0

// @f4 0x1415ba520
namespace f4m_1415ba520 {
extern const __m128 DAT_143828470;

class hkSimdFloat32 { public: __m128 m_real; };
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };
class hkTransformf { public: hkVector4f m_rot[3]; hkVector4f m_translation; };

namespace hkAabbUtil {
void calcAabb(const hkTransformf& localToWorld, const hkAabb& aabbIn, hkAabb& aabbOut);
}

class hknpHeightFieldShape
{
public:
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& distanceSquared, hkSimdFloat32* __restrict out) const;
};

struct hkcdStaticMeshTreeBase { struct Section {}; };

namespace hkcdStaticTree {
class DynamicStorage4 {};
struct Codec3Axis4;
template <class S>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
    };
    struct NodeContext : Slot
    {
        const Codec3Axis4* m_node;
    };
};
}

struct QueryParams
{
    char pad00[0x10];
    hkVector4f m_value;
};

namespace hknpCompressedMeshShapeInternals {

struct GetClosestPointsToHeightFieldQueryBase
{
    char pad00[0xb0];
    const hknpHeightFieldShape* m_heightField;  // 0xb0
    char padb8[0x28];
    const QueryParams* m_params;                // 0xe0
    char pade8[0x1b0 - 0xe8];
};

struct GetClosestPointsToHeightFieldQueryScaled1 : GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_targetToQueryWithScale;      // 0x1b0

    template <class Section, class NodeContext>
    unsigned int processNode(const NodeContext& node) const;
};

// src: PC_PDB_2019 0x1415ba520
template <class Section, class NodeContext>
unsigned int GetClosestPointsToHeightFieldQueryScaled1::processNode(const NodeContext& node) const
{
    hkSimdFloat32 squaredDistance;
    hkAabb aabb;
    hkSimdFloat32 d0;
    d0.m_real = _mm_max_ps(DAT_143828470, m_params->m_value.m_quad);
    d0.m_real = _mm_mul_ps(d0.m_real, d0.m_real);
    hkAabbUtil::calcAabb(m_targetToQueryWithScale, node.m_aabb, aabb);
    return m_heightField->calcClosestDistanceSquaredLowerEstimate(aabb, d0, &squaredDistance);
}

template unsigned int GetClosestPointsToHeightFieldQueryScaled1::processNode<hkcdStaticMeshTreeBase::Section, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext&) const;

}
}   // namespace f4m_1415ba520

// @f4 0x1415ba580
namespace f4m_1415ba580 {
// src: PC_PDB_2019 0x1415ba580

extern "C" {
extern const __m128 DAT_143828470;
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
public:
    char pad[0x40];
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 r) : m_real(r) {}

    __forceinline void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_max_ps(a.m_real, b.m_real);
    }

    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& b) const {
        return _mm_mul_ps(m_real, b.m_real);
    }

    __forceinline void operator=(const hkSimdFloat32& b) {
        m_real = b.m_real;
    }
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf&, const hkAabb&, hkAabb&);
}

class hknpHeightFieldShape {
public:
    unsigned int calcClosestDistanceSquaredLowerEstimateWithScale(
        const hkTransformf&,
        const hkTransformf&,
        const hkAabb&,
        const hkSimdFloat32&,
        hkSimdFloat32* __restrict
    ) const;
};

class hknpCollisionQueryCollector {
public:
    char pad0[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hkcdStaticMeshTreeBase {
    struct Section {};
};

namespace hkcdStaticTree {
    class DynamicStorage4;
    template <typename Storage>
    struct Tree {
        struct Slot : public hkAabb {
            char pad[16];
        };
        struct NodeContext : public Slot {
            const void* m_node;
            char pad2[8];
        };
    };
}

namespace hknpCompressedMeshShapeInternals {
    struct GetClosestPointsToHeightFieldQueryBase {
        char pad0[0xb0];
        const hknpHeightFieldShape* m_shape;
        char pad1[0x28];
        hknpCollisionQueryCollector* m_collector;
    };

    struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase {
        char pad_base[432 - sizeof(GetClosestPointsToHeightFieldQueryBase)];
        hkTransformf m_heightfieldToWorld;
        hkTransformf m_worldToHeightfield;
        hkTransformf m_targetToWorldWithScale;

        template <typename Section, typename NodeContext>
        unsigned int processNode(const NodeContext& node) const;
    };

    template <typename Section, typename NodeContext>
    unsigned int GetClosestPointsToHeightFieldQueryScaled2::processNode(const NodeContext& node) const {
        hkSimdFloat32 squaredDistance;
        squaredDistance.setMax(DAT_143828470, m_collector->m_earlyOutThreshold);
        squaredDistance = squaredDistance * squaredDistance;

        hkAabb aabb;
        hkAabbUtil::calcAabb(m_targetToWorldWithScale, node, aabb);

        hkSimdFloat32 d0;
        return m_shape->calcClosestDistanceSquaredLowerEstimateWithScale(
            m_heightfieldToWorld,
            m_worldToHeightfield,
            aabb,
            squaredDistance,
            &d0
        );
    }
}

template unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2::processNode<
    hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext
>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext&) const;
}   // namespace f4m_1415ba580

// @f4 0x1415ba5f0
namespace f4m_1415ba5f0 {
class hkVector4f {
    __m128 m_quad;
};

class hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hkSimdFloat32 {
public:
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_max_ps(a.m_real, b.m_real);
    }

    hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        hkSimdFloat32 result;
        result.m_real = _mm_mul_ps(m_real, other.m_real);
        return result;
    }

private:
    __m128 m_real;
};

extern const hkSimdFloat32 DAT_143828470;

namespace hkAabbUtil {
void calcAabb(const hkTransformf& transform, const hkAabb& source, hkAabb& destination);
}

class hknpHeightFieldShape {
public:
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb,
        const hkSimdFloat32& squaredDistance, hkSimdFloat32* __restrict estimate) const;
};

namespace hkcdStaticMeshTreeBase {
struct Section;
}

namespace hkcdStaticTree {
class DynamicStorage4;
struct Codec3Axis4;

template <class Storage>
class Tree {
public:
    struct Slot {
        hkAabb m_aabb;
        hkVector4f m_site;
    };

    struct NodeContext : Slot {
        const Codec3Axis4* m_node;
    };
};
}

namespace hknpCompressedMeshShapeInternals {
struct ClosestPointsSettings {
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_maxDistance;
};

struct GetClosestPointsToHeightFieldQueryBase {
    hkVector4f m_traversalState[11];
    const hknpHeightFieldShape* m_heightField;
    uintptr_t m_queryState[5];
    const ClosestPointsSettings* m_settings;
    hkVector4f m_closestPointsState[7];
    hkTransformf m_meshToHeightField;
    hkVector4f m_tailState;
};

struct GetClosestPointsToHeightFieldQueryUnscaled : GetClosestPointsToHeightFieldQueryBase {
    template <class Section, class Node>
    unsigned int processNode(const Node& node) const;
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext MeshNode;

// src: PC_PDB_2019 0x1415ba5f0
template <>
unsigned int GetClosestPointsToHeightFieldQueryUnscaled::processNode<hkcdStaticMeshTreeBase::Section, MeshNode>(
    const MeshNode& node) const {
    hkSimdFloat32 squaredDistance;
    squaredDistance.setMax(DAT_143828470, m_settings->m_maxDistance);
    squaredDistance = squaredDistance * squaredDistance;

    hkAabb aabb;
    hkAabbUtil::calcAabb(m_meshToHeightField, node.m_aabb, aabb);

    hkSimdFloat32 d0;
    return m_heightField->calcClosestDistanceSquaredLowerEstimate(aabb, squaredDistance, &d0);
}
}
}   // namespace f4m_1415ba5f0

// @f4 0x1415ba7a0
namespace f4m_1415ba7a0 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t FUN_1415ba7a0(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_1415ba7a0

// @f4 0x1415ba810
namespace f4m_1415ba810 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t FUN_1415ba810(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_1415ba810

// @f4 0x1415baa40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415baa40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};
struct hknpCompressedMeshShapeTree;
namespace hkcdStaticTree {
    
    class DynamicStorage5;
    struct Codec3Axis5;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis5* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpCompressedMeshShapeInternals {
    struct GetClosestPointsToConvexQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[296];
        hknpCollisionQueryCollector* m_collector;
    };
    struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkTransformf m_targetToWorldWithScale;
        hkAabb m_queryAabb;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Compare the closest possible distance between the two bounds to the collector threshold.
// src: PC_PDB_2019 0x1415baa40
template<> unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled::processNode<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& node) const
{
    hkSimdFloat32 threshold;
    threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
    hkAabb targetAabbWS;
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWS);
    hkVector4f center, halfExtent;
    m_queryAabb.getCenter(center);
    m_queryAabb.getHalfExtents(halfExtent);
    hkVector4f lower, upper;
    lower.setSub(targetAabbWS.m_min, halfExtent);
    upper.setAdd(targetAabbWS.m_max, halfExtent);
    hkVector4f closest;
    closest.setMax(lower, center);
    closest.setMin(upper, closest);
    hkVector4f delta;
    delta.setSub(center, closest);
    const hkSimdFloat32 squaredDistance = delta.lengthSquared<3>();
    return squaredDistance.isLessEqual(threshold * threshold);
}
}   // namespace f4m_1415baa40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415baaf0
namespace f4m_1415baaf0 {
extern __m128 DAT_143828470;
uint32_t FUN_1414e7600(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void FUN_1417c3bd0(uint8_t *, uint8_t *, uint8_t *);

uint32_t FUN_1415baaf0(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    __m128 v2;
    __m128 s48;
    uint8_t s38[16];
    uint8_t s28[32];

    v2 = _mm_max_ps(DAT_143828470, *(__m128 *)(*(int64_t *)(self + 0xe0) + 0x10));
    s48 = _mm_mul_ps(v2, v2);
    FUN_1417c3bd0(*(uint8_t **)(*(int64_t *)(self + 0xd8) + 0x20),(uint8_t *)a1,s28);
    v1 = FUN_1414e7600 (*(uint8_t **)(self + 0xb0),(uint8_t *)(self + 0x1b0), (uint8_t *)(self + 0x1f0),s28,(uint8_t *)&s48,s38);
    return v1;
}
}   // namespace f4m_1415baaf0

// @f4 0x1415bab70
namespace f4m_1415bab70 {
class hkVector4f {
    __m128 m_quad;
};

class hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hkSimdFloat32 {
public:
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_max_ps(a.m_real, b.m_real);
    }

    hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        hkSimdFloat32 result;
        result.m_real = _mm_mul_ps(m_real, other.m_real);
        return result;
    }

private:
    __m128 m_real;
};

extern const hkSimdFloat32 DAT_143828470;

namespace hkAabbUtil {
void calcAabb(const hkTransformf& transform, const hkAabb& source, hkAabb& destination);
}

class hknpHeightFieldShape {
public:
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb,
        const hkSimdFloat32& squaredDistance, hkSimdFloat32* __restrict estimate) const;
};

struct hknpCompressedMeshShapeTree;

namespace hkcdStaticTree {
class DynamicStorage5;
struct Codec3Axis5;

template <class Storage>
class Tree {
public:
    struct Slot {
        hkAabb m_aabb;
        hkVector4f m_site;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
}

namespace hknpCompressedMeshShapeInternals {
struct ClosestPointsSettings {
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_maxDistance;
};

struct GetClosestPointsToHeightFieldQueryBase {
    hkVector4f m_traversalState[11];
    const hknpHeightFieldShape* m_heightField;
    uintptr_t m_queryState[5];
    const ClosestPointsSettings* m_settings;
    hkVector4f m_closestPointsState[7];
    hkTransformf m_meshToHeightField;
    hkVector4f m_tailState;
};

struct GetClosestPointsToHeightFieldQueryScaled1 : GetClosestPointsToHeightFieldQueryBase {
    hkTransformf m_targetToQueryWithScale;

    template <class Section, class Node>
    unsigned int processNode(const Node& node) const;
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNode;

// src: PC_PDB_2019 0x1415bab70
template <>
unsigned int GetClosestPointsToHeightFieldQueryScaled1::processNode<hknpCompressedMeshShapeTree, MeshNode>(
    const MeshNode& node) const {
    hkSimdFloat32 squaredDistance;
    squaredDistance.setMax(DAT_143828470, m_settings->m_maxDistance);
    squaredDistance = squaredDistance * squaredDistance;

    hkAabb aabb;
    hkAabbUtil::calcAabb(m_targetToQueryWithScale, node.m_aabb, aabb);

    hkSimdFloat32 d0;
    return m_heightField->calcClosestDistanceSquaredLowerEstimate(aabb, squaredDistance, &d0);
}
}
}   // namespace f4m_1415bab70

// @f4 0x1415babd0
namespace f4m_1415babd0 {
extern const __m128 DAT_143828470;

class hkSimdFloat32 { public: __m128 m_real; };
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };
class hkTransformf { public: hkVector4f m_rot[3]; hkVector4f m_translation; };

namespace hkAabbUtil {
void calcAabb(const hkTransformf& localToWorld, const hkAabb& aabbIn, hkAabb& aabbOut);
}

class hknpHeightFieldShape
{
public:
    unsigned int calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& distanceSquared, hkSimdFloat32* __restrict out) const;
};

struct hknpCompressedMeshShapeTree {};

namespace hkcdStaticTree {
class DynamicStorage5 {};
struct Codec3Axis5;
template <class S>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
    };
    struct NodeContext : Slot
    {
        const Codec3Axis5* m_node;
    };
};
}

struct QueryParams
{
    char pad00[0x10];
    hkVector4f m_value;
};

namespace hknpCompressedMeshShapeInternals {

struct GetClosestPointsToHeightFieldQueryBase
{
    char pad00[0xb0];
    const hknpHeightFieldShape* m_heightField;  // 0xb0
    char padb8[0x28];
    const QueryParams* m_params;                // 0xe0
    char pade8[0x1b0 - 0xe8];
};

struct GetClosestPointsToHeightFieldQueryScaled2 : GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_heightfieldToWorld;          // 0x1b0
    hkTransformf m_worldToHeightfield;          // 0x1f0
    hkTransformf m_targetToWorldWithScale;      // 0x230

    template <class Section, class NodeContext>
    unsigned int processNode(const NodeContext& node) const;
};

// src: PC_PDB_2019 0x1415babd0
template <class Section, class NodeContext>
unsigned int GetClosestPointsToHeightFieldQueryScaled2::processNode(const NodeContext& node) const
{
    hkSimdFloat32 squaredDistance;
    hkAabb aabb;
    hkSimdFloat32 d0;
    d0.m_real = _mm_max_ps(DAT_143828470, m_params->m_value.m_quad);
    d0.m_real = _mm_mul_ps(d0.m_real, d0.m_real);
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, aabb);
    return m_heightField->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb, d0, &squaredDistance);
}

template unsigned int GetClosestPointsToHeightFieldQueryScaled2::processNode<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&) const;

}
}   // namespace f4m_1415babd0

// @f4 0x1415bac40
namespace f4m_1415bac40 {
extern "C" void FUN_1417c3bd0(void*, void*, void*);
extern "C" unsigned int FUN_1414e7410(void*, void*, void*, void*);
extern "C" __m128 DAT_143828470;

struct Vec
{
    char m_pad[0x10];
    float m_v[4];
};

struct Obj
{
    char m_pad[0xe0];
    Vec* m_vec;
    char m_pad2[0x60];
    void* m_transform;
    void* m_shape;
};

struct Res
{
    __declspec(align(16)) unsigned int m_value;
};

// src: PC_PDB_2019 0x1415bac40
unsigned int FUN_1415bac40(Obj* self, void* aabb)
{
    Vec* v = self->m_vec;
    __m128 x = _mm_max_ps(DAT_143828470, _mm_load_ps(v->m_v));
    x = _mm_mul_ps(x, x);
    __m128 extent;
    _mm_store_ps((float*)&extent, x);

    Res result;
    __m128 aabbOut[2];
    FUN_1417c3bd0((char*)self + 0x160, aabb, aabbOut);
    return FUN_1414e7410(*(void**)((char*)self + 0xb0), aabbOut, &extent, &result);
}
}   // namespace f4m_1415bac40

// @f4 0x1415bad60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bad60 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext> (0x1415bad60, 198 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$processNodes@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@GetClosestPointsToMeshQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@0@Z
// signature:  public: unsigned int __cdecl hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage4>::NodeContext>(struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage4>::NodeContext const &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage4>::NodeContext const &)const
// params:     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & b
// locals:     squaredDistance  (names only: the PDB facts carry no local types)
// inlined:    isLessEqual, distanceSquared, operator*, setMax
//   inlined callee candidates (same object file, by name): hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::distanceSquared, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::distanceSquared
// callee:     0x1417c3bd0 hkAabbUtil::calcAabb
// lines:      16 statement groups from the dev PDB line table (1.10.155 rva 0x15baed0, relocations only)
//   +0x00..+0x03 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x04..+0x0f hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x10..+0x13 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x14..+0x16 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x17..+0x33 hknpcompressedmeshshapeinternalsqueries.inl:806  6 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x34..+0x40 hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x41..+0x74 hknpcompressedmeshshapeinternalsqueries.inl:806  11 ins  calls ?calcAabb@hkAabbUtil@@YAXAEBVhkTransformf@@AEBVhkAabb@@AEAV3  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x75..+0x78 hknpcompressedmeshshapeinternalsqueries.inl:805  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x79..+0x7e hknpcompressedmeshshapeinternalsqueries.inl:806  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x7f..+0x83 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x84..+0x90 hknpcompressedmeshshapeinternalsqueries.inl:806  3 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x91..+0x95 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x96..+0xb7 hknpcompressedmeshshapeinternalsqueries.inl:806  10 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xb8..+0xbd hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xbe..+0xc0 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xc1..+0xc5 hknpcompressedmeshshapeinternalsqueries.inl:807  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   statement order: 802 804 806 802 806 804 806 805 806 807 806 807 806 807 806 807
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCompressedMeshShape.obj  (module hknpCompressedMeshShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544
// types:      74 defined here, 4 forward-declared, 6 enums
// notes:      written generically to break a definition cycle: hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >, hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >, hkRelArray<hkcdVertex>, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>, hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>, hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>, hknpSparseCompactMap<unsigned short>
// enums:      hknpBody::SpuFlagsEnum, hknpCollisionDispatchType::Enum, hknpCollisionFilter::Type, hknpCollisionQueryDispatcherBase::BaseType, hknpShape::FlagsEnum, hknpShapeTagCodec::Type (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis4;
}
namespace hkcdStaticTree {
    struct Codec3Axis5;
}
namespace hkcdStaticTree {
    class DynamicStorage4;
}
namespace hkcdStaticTree {
    class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:178  (size 0x4)
    struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_data;   // 0x3
    };
}
namespace hkcdStaticTree {
    // generic: one definition for 2 instance(s) here (hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>; hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>)
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<class T0> struct DynamicStorage
    {
        hkArray<T0,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:81  (size 0x10)
    class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:212  (size 0x5)
    struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned char m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:91  (size 0x10)
    class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
    {
    public:
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot
        {
            const hkcdStaticTree::Codec3Axis5* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:31  (size 0x2)
struct hknpCompressedMeshShapeTreeDataRunData
{
    unsigned short m_data;   // 0x0
};
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:40  (size 0x70)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters;
    struct Primitive;
    struct Section;
    // generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>)
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:99  (size 0x4)
    template<class T0> struct PrimitiveDataRunBase
    {
        T0 m_value;   // 0x0
        unsigned char m_index;   // 0x2
        unsigned char m_count;   // 0x3
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:122  (size 0x60)
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct DataRuns;
        struct Primitives;
        struct SharedVertices;
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:146  (size 0x4)
        struct SharedVertices
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:149  (size 0x4)
        struct Primitives
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:152  (size 0x4)
        struct DataRuns
        {
            unsigned int m_data;   // 0x0
        };
        float m_codecParms[6];   // 0x30
        unsigned int m_firstPackedVertex;   // 0x48
        hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;   // 0x4c
        hkcdStaticMeshTreeBase::Section::Primitives m_primitives;   // 0x50
        hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;   // 0x54
        unsigned char m_numPackedVertices;   // 0x58
        unsigned char m_numSharedIndices;   // 0x59
        unsigned short m_leafIndex;   // 0x5a
        unsigned char m_page;   // 0x5c
        unsigned char m_flags;   // 0x5d
        unsigned char m_layerData;   // 0x5e
        unsigned char m_unusedData;   // 0x5f
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:181  (size 0x4)
    struct Primitive
    {
        unsigned char m_indices[4];   // 0x0
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:86  (size 0x20)
    struct CodecParameters
    {
        hkVector4f m_origin;   // 0x0
        hkVector4f m_scale;   // 0x10
    };
    int m_numPrimitiveKeys;   // 0x30
    int m_bitsPerKey;   // 0x34
    unsigned int m_maxKeyValue;   // 0x38
    hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;   // 0x40
    hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;   // 0x50
    hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;   // 0x60
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:985  (size 0x1)
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:45  (size 0x4)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:551  (size 0xa0)
template<class T0, class T1> struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct BaseBinaryQuery;
    struct Decoder;
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:589  (size 0x90)
    struct Decoder
    {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;   // 0x0
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;   // 0x20
        const hkcdStaticMeshTree* m_mesh;   // 0x40
        const hkcdStaticMeshTreeBase::Section* m_section;   // 0x48
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;   // 0x50
        const unsigned int* m_packedVertices;   // 0x58
        const unsigned __int64* m_sharedVertices;   // 0x60
        const unsigned short* m_sharedVerticesIndex;   // 0x68
        const T1* m_primitiveDataRuns;   // 0x70
        int m_firstSharedIndex;   // 0x78
        int m_sectionIndex;   // 0x7c
        int m_nodeSectionIndex;   // 0x80
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:872  (size 0x120)
    struct BaseBinaryQuery
    {
        typename hkcdStaticMeshTree::Decoder m_decoders[2];   // 0x0
    };
    hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;   // 0x70
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;   // 0x80
    hkArray<T1,hkContainerHeapAllocator> m_primitiveDataRuns;   // 0x90
};
// generic: one definition for 1 instance(s) here (hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >)
// havok/source/common/base/container/bitfield/hkbitfield.h:43  (size 0x18)
template<class T0> struct hkBitFieldStorage
{
    T0 m_words;   // 0x0
    int m_numBits;   // 0x10
};
// generic: one definition for 1 instance(s) here (hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >)
// havok/source/common/base/container/bitfield/hkbitfield.h:231  (size 0x18)
template<class T0> class hkBitFieldBase
{
public:
    T0 m_storage;   // 0x0
};
// havok/source/common/base/container/bitfield/hkbitfield.h:455  (size 0x18)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
// havok/source/physics/physics/collide/shape/hknpshapetype.h:62  (size 0x1)
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/shape/hknpshape.h:45  (size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
// generic: one definition for 1 instance(s) here (hknpSparseCompactMap<unsigned short>)
// havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h:32  (size 0x28)
template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<T0,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<T0,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
// havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h:20  (size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
// havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h:31  (size 0xa0)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hknpCompressedMeshShapeData* m_data;   // 0x60
    hkBitField m_quadIsFlat;   // 0x68
    hkBitField m_triangleIsInterior;   // 0x80
    int m_numTriangles;   // 0x98
    int m_numConvexShapes;   // 0x9c
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:100  (size 0xa0)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
    struct BaseBinaryQuery;
    struct GetClosestPointsToMeshQueryBase;
    struct GetClosestPointsToMeshQueryScaled;
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:490  (size 0x130)
    struct BaseBinaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
    {
        int m_bitsShiftA;   // 0x120
        int m_bitsShiftB;   // 0x124
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:510  (size 0x210)
    struct GetClosestPointsToMeshQueryBase : public hknpCompressedMeshShapeInternals::BaseBinaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;   // 0x130
        const hknpClosestPointsQuery* m_query;   // 0x138
        const hknpCompressedMeshShape* m_queryShape;   // 0x140
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x148
        const hknpShapeTagCodec* m_queryShapeTagCodec;   // 0x150
        const hknpCompressedMeshShape* m_targetShape;   // 0x158
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x160
        const hknpShapeTagCodec* m_targetShapeTagCodec;   // 0x168
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x170
        hkTransformf m_queryToTarget;   // 0x180
        hkTransformf m_targetToQuery;   // 0x1c0
        bool m_queryAndTargetSwapped;   // 0x200
        hknpCollisionQueryCollector* m_collector;   // 0x208
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544  (size 0x210)
    struct GetClosestPointsToMeshQueryScaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase
    {
        // the target is a member template instance: unsigned int processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext const & b) const
        unsigned int FUN_1415baee0(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const;
    };
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    // havok/source/common/base/types/properties/hkrefcountedproperties.h:33  (size 0x10)
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;   // 0x0
        unsigned short m_key;   // 0x8
        unsigned short m_flags;   // 0xa
    };
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// Havok/geometry/internal/types/hkcdfouraabb.h:17  (size 0x60)
struct hkcdFourAabb
{
    hkVector4f m_lx;   // 0x0
    hkVector4f m_hx;   // 0x10
    hkVector4f m_ly;   // 0x20
    hkVector4f m_hy;   // 0x30
    hkVector4f m_lz;   // 0x40
    hkVector4f m_hz;   // 0x50
};
// Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:30  (size 0x18)
struct hkcdSimdTree : public hkBaseObject
{
    struct Node;
    // Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:37  (size 0x70)
    struct Node : public hkcdFourAabb
    {
        unsigned int m_data[4];   // 0x60
    };
    hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator> m_nodes;   // 0x8
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:69  (size 0xa0)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:83  (size 0xd0)
struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    hknpCompressedMeshShapeTree m_meshTree;   // 0x10
    hkcdSimdTree m_simdTree;   // 0xb0
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:65  (size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x0
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x8
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};
// havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:21  (size 0x7e0)
class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType {};   // enumerators are not in the PDB facts
    // generic: one definition for 2 instance(s) here (hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)>; hknpCollisionQuery)
    // havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:73  (size 0x3c8)
    template<class T0> struct DispatchTable
    {
        void* m_dispatchTable[11][11];   // 0x0; function pointer of unrecorded signature
    };
    hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];   // 0x0
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;   // 0x50
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;   // 0x418
};
// havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h:24  (size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
// generic: one definition for 4 instance(s) here (hkRelArray<hkcdVertex>; hkRelArray<hkVector4f>; hkRelArray<hknpConvexPolytopeShape::Face>; hkRelArray<unsigned char>)
// havok/source/common/base/container/relarray/hkrelarray.h:13  (size 0x4)
template<class T0> class hkRelArray
{
public:
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkcdVertex : public hkVector4f
{
public:
};
// havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h:27  (size 0x40)
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
// havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:20  (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    // havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:33  (size 0x4)
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
// havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h:29  (size 0x50)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/hknptypes.h:397  (size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:160  (size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter *> m_filter;   // 0x0
    hknpQueryFilterData m_filterData;   // 0x8
    unsigned char m_levelOfDetail;   // 0x18
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:292  (size 0x38)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;   // 0x28
    hkPadSpu<hknpBody const *> m_body;   // 0x30
};
// havok/source/physics/physics/collide/filter/hknpcollisionfilter.h:18  (size 0x18)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:17  (size 0x1)
struct hknpMaterialIdBaseDiscriminant
{
};
// havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19  (size 0x10)
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:18  (size 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbody.h:33  (size 0x90)
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
// havok/source/physics/physics/hknptypes.h:138  (size 0x8)
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;   // 0x4
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:111  (size 0x60)
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const *> m_body;   // 0x0
    hkPadSpu<hknpShape const *> m_rootShape;   // 0x8
    hkPadSpu<hknpShape const *> m_parentShape;   // 0x10
    hknpShapeKeyPath m_shapeKeyPath;   // 0x18
    hkPadSpu<hkTransformf const *> m_shapeToWorld;   // 0x20
    hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;   // 0x28
    hkPadSpu<float> m_shapeConvexRadius;   // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;   // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;   // 0x38
    hkVector4f m_shapeScale;   // 0x40
    hkVector4f m_shapeScaleOffset;   // 0x50
};
// havok/source/physics/physics/collide/shape/hknpshapekeymask.h:16  (size 0x8)
struct hknpShapeKeyMask : public hkBaseObject
{
};
// havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h:17  (size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};
namespace hkAabbUtil {
    void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);   // callee 0x1417c3bd0
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 528 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 160 ? 1 : -1];
typedef hknpCompressedMeshShape hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 160 ? 1 : -1];
typedef char hkl_off2_m_data[offsetof(hkl_t2, m_data) == 96 ? 1 : -1];
typedef char hkl_off2_m_quadIsFlat[offsetof(hkl_t2, m_quadIsFlat) == 104 ? 1 : -1];
typedef char hkl_off2_m_triangleIsInterior[offsetof(hkl_t2, m_triangleIsInterior) == 128 ? 1 : -1];
typedef char hkl_off2_m_numTriangles[offsetof(hkl_t2, m_numTriangles) == 152 ? 1 : -1];
typedef char hkl_off2_m_numConvexShapes[offsetof(hkl_t2, m_numConvexShapes) == 156 ? 1 : -1];
typedef hknpCompositeShape hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 96 ? 1 : -1];
typedef char hkl_off3_m_edgeWeldingMap[offsetof(hkl_t3, m_edgeWeldingMap) == 48 ? 1 : -1];
typedef char hkl_off3_m_shapeTagCodecInfo[offsetof(hkl_t3, m_shapeTagCodecInfo) == 88 ? 1 : -1];
typedef hknpShape hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef char hkl_off4_m_flags[offsetof(hkl_t4, m_flags) == 16 ? 1 : -1];
typedef char hkl_off4_m_numShapeKeyBits[offsetof(hkl_t4, m_numShapeKeyBits) == 18 ? 1 : -1];
typedef char hkl_off4_m_dispatchType[offsetof(hkl_t4, m_dispatchType) == 19 ? 1 : -1];
typedef char hkl_off4_m_convexRadius[offsetof(hkl_t4, m_convexRadius) == 20 ? 1 : -1];
typedef char hkl_off4_m_userData[offsetof(hkl_t4, m_userData) == 24 ? 1 : -1];
typedef char hkl_off4_m_properties[offsetof(hkl_t4, m_properties) == 32 ? 1 : -1];
typedef hknpCollisionDispatchType hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 1 ? 1 : -1];
typedef hkRefCountedProperties hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_entries[offsetof(hkl_t6, m_entries) == 0 ? 1 : -1];
typedef hkRefCountedProperties::Entry hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 16 ? 1 : -1];
typedef char hkl_off7_m_object[offsetof(hkl_t7, m_object) == 0 ? 1 : -1];
typedef char hkl_off7_m_key[offsetof(hkl_t7, m_key) == 8 ? 1 : -1];
typedef char hkl_off7_m_flags[offsetof(hkl_t7, m_flags) == 10 ? 1 : -1];
typedef hknpSparseCompactMap<unsigned short> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 40 ? 1 : -1];
typedef char hkl_off8_m_secondaryKeyMask[offsetof(hkl_t8, m_secondaryKeyMask) == 0 ? 1 : -1];
typedef char hkl_off8_m_sencondaryKeyBits[offsetof(hkl_t8, m_sencondaryKeyBits) == 4 ? 1 : -1];
typedef char hkl_off8_m_primaryKeyToIndex[offsetof(hkl_t8, m_primaryKeyToIndex) == 8 ? 1 : -1];
typedef char hkl_off8_m_valueAndSecondaryKeys[offsetof(hkl_t8, m_valueAndSecondaryKeys) == 24 ? 1 : -1];
typedef hknpCompressedMeshShapeData hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 208 ? 1 : -1];
typedef char hkl_off9_m_meshTree[offsetof(hkl_t9, m_meshTree) == 16 ? 1 : -1];
typedef char hkl_off9_m_simdTree[offsetof(hkl_t9, m_simdTree) == 176 ? 1 : -1];
typedef hknpCompressedMeshShapeTree hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 160 ? 1 : -1];
typedef hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 1 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRun hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 4 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRunData hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 2 ? 1 : -1];
typedef char hkl_off13_m_data[offsetof(hkl_t13, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 4 ? 1 : -1];
typedef char hkl_off14_m_value[offsetof(hkl_t14, m_value) == 0 ? 1 : -1];
typedef char hkl_off14_m_index[offsetof(hkl_t14, m_index) == 2 ? 1 : -1];
typedef char hkl_off14_m_count[offsetof(hkl_t14, m_count) == 3 ? 1 : -1];
typedef hkcdStaticMeshTreeBase hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 112 ? 1 : -1];
typedef char hkl_off15_m_numPrimitiveKeys[offsetof(hkl_t15, m_numPrimitiveKeys) == 48 ? 1 : -1];
typedef char hkl_off15_m_bitsPerKey[offsetof(hkl_t15, m_bitsPerKey) == 52 ? 1 : -1];
typedef char hkl_off15_m_maxKeyValue[offsetof(hkl_t15, m_maxKeyValue) == 56 ? 1 : -1];
typedef char hkl_off15_m_sections[offsetof(hkl_t15, m_sections) == 64 ? 1 : -1];
typedef char hkl_off15_m_primitives[offsetof(hkl_t15, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off15_m_sharedVerticesIndex[offsetof(hkl_t15, m_sharedVerticesIndex) == 96 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage5 hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis5 hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 5 ? 1 : -1];
typedef char hkl_off17_m_hiData[offsetof(hkl_t17, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off17_m_loData[offsetof(hkl_t17, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 3 ? 1 : -1];
typedef char hkl_off18_m_xyz[offsetof(hkl_t18, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 16 ? 1 : -1];
typedef char hkl_off19_m_nodes[offsetof(hkl_t19, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 48 ? 1 : -1];
typedef char hkl_off20_m_domain[offsetof(hkl_t20, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 96 ? 1 : -1];
typedef char hkl_off21_m_codecParms[offsetof(hkl_t21, m_codecParms) == 48 ? 1 : -1];
typedef char hkl_off21_m_firstPackedVertex[offsetof(hkl_t21, m_firstPackedVertex) == 72 ? 1 : -1];
typedef char hkl_off21_m_sharedVertices[offsetof(hkl_t21, m_sharedVertices) == 76 ? 1 : -1];
typedef char hkl_off21_m_primitives[offsetof(hkl_t21, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off21_m_dataRuns[offsetof(hkl_t21, m_dataRuns) == 84 ? 1 : -1];
typedef char hkl_off21_m_numPackedVertices[offsetof(hkl_t21, m_numPackedVertices) == 88 ? 1 : -1];
typedef char hkl_off21_m_numSharedIndices[offsetof(hkl_t21, m_numSharedIndices) == 89 ? 1 : -1];
typedef char hkl_off21_m_leafIndex[offsetof(hkl_t21, m_leafIndex) == 90 ? 1 : -1];
typedef char hkl_off21_m_page[offsetof(hkl_t21, m_page) == 92 ? 1 : -1];
typedef char hkl_off21_m_flags[offsetof(hkl_t21, m_flags) == 93 ? 1 : -1];
typedef char hkl_off21_m_layerData[offsetof(hkl_t21, m_layerData) == 94 ? 1 : -1];
typedef char hkl_off21_m_unusedData[offsetof(hkl_t21, m_unusedData) == 95 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage4 hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis4 hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 4 ? 1 : -1];
typedef char hkl_off23_m_data[offsetof(hkl_t23, m_data) == 3 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 16 ? 1 : -1];
typedef char hkl_off24_m_nodes[offsetof(hkl_t24, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef char hkl_off25_m_domain[offsetof(hkl_t25, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::SharedVertices hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 4 ? 1 : -1];
typedef char hkl_off26_m_data[offsetof(hkl_t26, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::Primitives hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 4 ? 1 : -1];
typedef char hkl_off27_m_data[offsetof(hkl_t27, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::DataRuns hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 4 ? 1 : -1];
typedef char hkl_off28_m_data[offsetof(hkl_t28, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Primitive hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 4 ? 1 : -1];
typedef char hkl_off29_m_indices[offsetof(hkl_t29, m_indices) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 160 ? 1 : -1];
typedef char hkl_off30_m_packedVertices[offsetof(hkl_t30, m_packedVertices) == 112 ? 1 : -1];
typedef char hkl_off30_m_sharedVertices[offsetof(hkl_t30, m_sharedVertices) == 128 ? 1 : -1];
typedef char hkl_off30_m_primitiveDataRuns[offsetof(hkl_t30, m_primitiveDataRuns) == 144 ? 1 : -1];
typedef hkcdSimdTree hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 24 ? 1 : -1];
typedef char hkl_off31_m_nodes[offsetof(hkl_t31, m_nodes) == 8 ? 1 : -1];
typedef hkcdSimdTree::Node hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 112 ? 1 : -1];
typedef char hkl_off32_m_data[offsetof(hkl_t32, m_data) == 96 ? 1 : -1];
typedef hkcdFourAabb hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 96 ? 1 : -1];
typedef char hkl_off33_m_lx[offsetof(hkl_t33, m_lx) == 0 ? 1 : -1];
typedef char hkl_off33_m_hx[offsetof(hkl_t33, m_hx) == 16 ? 1 : -1];
typedef char hkl_off33_m_ly[offsetof(hkl_t33, m_ly) == 32 ? 1 : -1];
typedef char hkl_off33_m_hy[offsetof(hkl_t33, m_hy) == 48 ? 1 : -1];
typedef char hkl_off33_m_lz[offsetof(hkl_t33, m_lz) == 64 ? 1 : -1];
typedef char hkl_off33_m_hz[offsetof(hkl_t33, m_hz) == 80 ? 1 : -1];
typedef hkBitField hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 24 ? 1 : -1];
typedef hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 24 ? 1 : -1];
typedef char hkl_off35_m_words[offsetof(hkl_t35, m_words) == 0 ? 1 : -1];
typedef char hkl_off35_m_numBits[offsetof(hkl_t35, m_numBits) == 16 ? 1 : -1];
typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > > hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 24 ? 1 : -1];
typedef char hkl_off36_m_storage[offsetof(hkl_t36, m_storage) == 0 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 528 ? 1 : -1];
typedef char hkl_off37_m_queryContext[offsetof(hkl_t37, m_queryContext) == 304 ? 1 : -1];
typedef char hkl_off37_m_query[offsetof(hkl_t37, m_query) == 312 ? 1 : -1];
typedef char hkl_off37_m_queryShape[offsetof(hkl_t37, m_queryShape) == 320 ? 1 : -1];
typedef char hkl_off37_m_queryShapeInfo[offsetof(hkl_t37, m_queryShapeInfo) == 328 ? 1 : -1];
typedef char hkl_off37_m_queryShapeTagCodec[offsetof(hkl_t37, m_queryShapeTagCodec) == 336 ? 1 : -1];
typedef char hkl_off37_m_targetShape[offsetof(hkl_t37, m_targetShape) == 344 ? 1 : -1];
typedef char hkl_off37_m_targetShapeInfo[offsetof(hkl_t37, m_targetShapeInfo) == 352 ? 1 : -1];
typedef char hkl_off37_m_targetShapeTagCodec[offsetof(hkl_t37, m_targetShapeTagCodec) == 360 ? 1 : -1];
typedef char hkl_off37_m_targetShapeFilterData[offsetof(hkl_t37, m_targetShapeFilterData) == 368 ? 1 : -1];
typedef char hkl_off37_m_queryToTarget[offsetof(hkl_t37, m_queryToTarget) == 384 ? 1 : -1];
typedef char hkl_off37_m_targetToQuery[offsetof(hkl_t37, m_targetToQuery) == 448 ? 1 : -1];
typedef char hkl_off37_m_queryAndTargetSwapped[offsetof(hkl_t37, m_queryAndTargetSwapped) == 512 ? 1 : -1];
typedef char hkl_off37_m_collector[offsetof(hkl_t37, m_collector) == 520 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::BaseBinaryQuery hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 304 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftA[offsetof(hkl_t38, m_bitsShiftA) == 288 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftB[offsetof(hkl_t38, m_bitsShiftB) == 292 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery hkl_t39;
typedef char hkl_size39[sizeof(hkl_t39) == 288 ? 1 : -1];
typedef char hkl_off39_m_decoders[offsetof(hkl_t39, m_decoders) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder hkl_t40;
typedef char hkl_size40[sizeof(hkl_t40) == 144 ? 1 : -1];
typedef char hkl_off40_m_sharedParms[offsetof(hkl_t40, m_sharedParms) == 0 ? 1 : -1];
typedef char hkl_off40_m_packedParms[offsetof(hkl_t40, m_packedParms) == 32 ? 1 : -1];
typedef char hkl_off40_m_mesh[offsetof(hkl_t40, m_mesh) == 64 ? 1 : -1];
typedef char hkl_off40_m_section[offsetof(hkl_t40, m_section) == 72 ? 1 : -1];
typedef char hkl_off40_m_primitives[offsetof(hkl_t40, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off40_m_packedVertices[offsetof(hkl_t40, m_packedVertices) == 88 ? 1 : -1];
typedef char hkl_off40_m_sharedVertices[offsetof(hkl_t40, m_sharedVertices) == 96 ? 1 : -1];
typedef char hkl_off40_m_sharedVerticesIndex[offsetof(hkl_t40, m_sharedVerticesIndex) == 104 ? 1 : -1];
typedef char hkl_off40_m_primitiveDataRuns[offsetof(hkl_t40, m_primitiveDataRuns) == 112 ? 1 : -1];
typedef char hkl_off40_m_firstSharedIndex[offsetof(hkl_t40, m_firstSharedIndex) == 120 ? 1 : -1];
typedef char hkl_off40_m_sectionIndex[offsetof(hkl_t40, m_sectionIndex) == 124 ? 1 : -1];
typedef char hkl_off40_m_nodeSectionIndex[offsetof(hkl_t40, m_nodeSectionIndex) == 128 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::CodecParameters hkl_t41;
typedef char hkl_size41[sizeof(hkl_t41) == 32 ? 1 : -1];
typedef char hkl_off41_m_origin[offsetof(hkl_t41, m_origin) == 0 ? 1 : -1];
typedef char hkl_off41_m_scale[offsetof(hkl_t41, m_scale) == 16 ? 1 : -1];
typedef hknpCollisionQueryContext hkl_t42;
typedef char hkl_size42[sizeof(hkl_t42) == 40 ? 1 : -1];
typedef char hkl_off42_m_dispatcher[offsetof(hkl_t42, m_dispatcher) == 0 ? 1 : -1];
typedef char hkl_off42_m_shapeTagCodec[offsetof(hkl_t42, m_shapeTagCodec) == 8 ? 1 : -1];
typedef char hkl_off42_m_queryTriangle[offsetof(hkl_t42, m_queryTriangle) == 16 ? 1 : -1];
typedef char hkl_off42_m_targetTriangle[offsetof(hkl_t42, m_targetTriangle) == 24 ? 1 : -1];
typedef char hkl_off42_m_externallyAllocatedTriangles[offsetof(hkl_t42, m_externallyAllocatedTriangles) == 32 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase hkl_t43;
typedef char hkl_size43[sizeof(hkl_t43) == 2016 ? 1 : -1];
typedef char hkl_off43_m_baseTypeMap[offsetof(hkl_t43, m_baseTypeMap) == 0 ? 1 : -1];
typedef char hkl_off43_m_closestPointsDispatchTable[offsetof(hkl_t43, m_closestPointsDispatchTable) == 80 ? 1 : -1];
typedef char hkl_off43_m_shapeCastDispatchTable[offsetof(hkl_t43, m_shapeCastDispatchTable) == 1048 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> hkl_t44;
typedef char hkl_size44[sizeof(hkl_t44) == 968 ? 1 : -1];
typedef char hkl_off44_m_dispatchTable[offsetof(hkl_t44, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> hkl_t45;
typedef char hkl_size45[sizeof(hkl_t45) == 968 ? 1 : -1];
typedef char hkl_off45_m_dispatchTable[offsetof(hkl_t45, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpShapeTagCodec hkl_t46;
typedef char hkl_size46[sizeof(hkl_t46) == 24 ? 1 : -1];
typedef char hkl_off46_m_type[offsetof(hkl_t46, m_type) == 16 ? 1 : -1];
typedef hknpTriangleShape hkl_t47;
typedef char hkl_size47[sizeof(hkl_t47) == 80 ? 1 : -1];
typedef hknpConvexPolytopeShape hkl_t48;
typedef char hkl_size48[sizeof(hkl_t48) == 80 ? 1 : -1];
typedef char hkl_off48_m_planes[offsetof(hkl_t48, m_planes) == 64 ? 1 : -1];
typedef char hkl_off48_m_faces[offsetof(hkl_t48, m_faces) == 68 ? 1 : -1];
typedef char hkl_off48_m_indices[offsetof(hkl_t48, m_indices) == 72 ? 1 : -1];
typedef hknpConvexShape hkl_t49;
typedef char hkl_size49[sizeof(hkl_t49) == 64 ? 1 : -1];
typedef char hkl_off49_m_vertices[offsetof(hkl_t49, m_vertices) == 48 ? 1 : -1];
typedef hkcdVertex hkl_t50;
typedef char hkl_size50[sizeof(hkl_t50) == 16 ? 1 : -1];
typedef hkRelArray<hkcdVertex> hkl_t51;
typedef char hkl_size51[sizeof(hkl_t51) == 4 ? 1 : -1];
typedef char hkl_off51_m_size[offsetof(hkl_t51, m_size) == 0 ? 1 : -1];
typedef char hkl_off51_m_offset[offsetof(hkl_t51, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<hkVector4f> hkl_t52;
typedef char hkl_size52[sizeof(hkl_t52) == 4 ? 1 : -1];
typedef char hkl_off52_m_size[offsetof(hkl_t52, m_size) == 0 ? 1 : -1];
typedef char hkl_off52_m_offset[offsetof(hkl_t52, m_offset) == 2 ? 1 : -1];
typedef hknpConvexPolytopeShape::Face hkl_t53;
typedef char hkl_size53[sizeof(hkl_t53) == 4 ? 1 : -1];
typedef char hkl_off53_m_firstIndex[offsetof(hkl_t53, m_firstIndex) == 0 ? 1 : -1];
typedef char hkl_off53_m_numIndices[offsetof(hkl_t53, m_numIndices) == 2 ? 1 : -1];
typedef char hkl_off53_m_minHalfAngle[offsetof(hkl_t53, m_minHalfAngle) == 3 ? 1 : -1];
typedef hkRelArray<hknpConvexPolytopeShape::Face> hkl_t54;
typedef char hkl_size54[sizeof(hkl_t54) == 4 ? 1 : -1];
typedef char hkl_off54_m_size[offsetof(hkl_t54, m_size) == 0 ? 1 : -1];
typedef char hkl_off54_m_offset[offsetof(hkl_t54, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<unsigned char> hkl_t55;
typedef char hkl_size55[sizeof(hkl_t55) == 4 ? 1 : -1];
typedef char hkl_off55_m_size[offsetof(hkl_t55, m_size) == 0 ? 1 : -1];
typedef char hkl_off55_m_offset[offsetof(hkl_t55, m_offset) == 2 ? 1 : -1];
typedef hknpClosestPointsQuery hkl_t56;
typedef char hkl_size56[sizeof(hkl_t56) == 56 ? 1 : -1];
typedef char hkl_off56_m_shape[offsetof(hkl_t56, m_shape) == 32 ? 1 : -1];
typedef char hkl_off56_m_maxDistance[offsetof(hkl_t56, m_maxDistance) == 40 ? 1 : -1];
typedef char hkl_off56_m_body[offsetof(hkl_t56, m_body) == 48 ? 1 : -1];
typedef hknpCollisionQuery hkl_t57;
typedef char hkl_size57[sizeof(hkl_t57) == 32 ? 1 : -1];
typedef char hkl_off57_m_filter[offsetof(hkl_t57, m_filter) == 0 ? 1 : -1];
typedef char hkl_off57_m_filterData[offsetof(hkl_t57, m_filterData) == 8 ? 1 : -1];
typedef char hkl_off57_m_levelOfDetail[offsetof(hkl_t57, m_levelOfDetail) == 24 ? 1 : -1];
typedef hknpCollisionFilter hkl_t58;
typedef char hkl_size58[sizeof(hkl_t58) == 24 ? 1 : -1];
typedef char hkl_off58_m_type[offsetof(hkl_t58, m_type) == 16 ? 1 : -1];
typedef hknpQueryFilterData hkl_t59;
typedef char hkl_size59[sizeof(hkl_t59) == 16 ? 1 : -1];
typedef char hkl_off59_m_materialId[offsetof(hkl_t59, m_materialId) == 0 ? 1 : -1];
typedef char hkl_off59_m_collisionFilterInfo[offsetof(hkl_t59, m_collisionFilterInfo) == 4 ? 1 : -1];
typedef char hkl_off59_m_userData[offsetof(hkl_t59, m_userData) == 8 ? 1 : -1];
typedef hknpMaterialId hkl_t60;
typedef char hkl_size60[sizeof(hkl_t60) == 2 ? 1 : -1];
typedef hknpMaterialIdBaseDiscriminant hkl_t61;
typedef char hkl_size61[sizeof(hkl_t61) == 1 ? 1 : -1];
typedef hknpBody hkl_t62;
typedef char hkl_size62[sizeof(hkl_t62) == 144 ? 1 : -1];
typedef char hkl_off62_m_transform[offsetof(hkl_t62, m_transform) == 0 ? 1 : -1];
typedef char hkl_off62_m_flags[offsetof(hkl_t62, m_flags) == 64 ? 1 : -1];
typedef char hkl_off62_m_collisionFilterInfo[offsetof(hkl_t62, m_collisionFilterInfo) == 68 ? 1 : -1];
typedef char hkl_off62_m_shape[offsetof(hkl_t62, m_shape) == 72 ? 1 : -1];
typedef char hkl_off62_m_aabb[offsetof(hkl_t62, m_aabb) == 80 ? 1 : -1];
typedef char hkl_off62_m_id[offsetof(hkl_t62, m_id) == 96 ? 1 : -1];
typedef char hkl_off62_m_nextAttachedBodyId[offsetof(hkl_t62, m_nextAttachedBodyId) == 100 ? 1 : -1];
typedef char hkl_off62_m_motionId[offsetof(hkl_t62, m_motionId) == 104 ? 1 : -1];
typedef char hkl_off62_m_broadPhaseId[offsetof(hkl_t62, m_broadPhaseId) == 108 ? 1 : -1];
typedef char hkl_off62_m_materialId[offsetof(hkl_t62, m_materialId) == 112 ? 1 : -1];
typedef char hkl_off62_m_qualityId[offsetof(hkl_t62, m_qualityId) == 114 ? 1 : -1];
typedef char hkl_off62_m_timAngle[offsetof(hkl_t62, m_timAngle) == 115 ? 1 : -1];
typedef char hkl_off62_m_maxTimDistance[offsetof(hkl_t62, m_maxTimDistance) == 116 ? 1 : -1];
typedef char hkl_off62_m_maxContactDistance[offsetof(hkl_t62, m_maxContactDistance) == 118 ? 1 : -1];
typedef char hkl_off62_m_indexIntoActiveListOrDeactivatedIslandId[offsetof(hkl_t62, m_indexIntoActiveListOrDeactivatedIslandId) == 120 ? 1 : -1];
typedef char hkl_off62_m_radiusOfComCenteredBoundingSphere[offsetof(hkl_t62, m_radiusOfComCenteredBoundingSphere) == 124 ? 1 : -1];
typedef char hkl_off62_m_spuFlags[offsetof(hkl_t62, m_spuFlags) == 126 ? 1 : -1];
typedef char hkl_off62_m_shapeSizeDiv16[offsetof(hkl_t62, m_shapeSizeDiv16) == 127 ? 1 : -1];
typedef char hkl_off62_m_motionToBodyRotation[offsetof(hkl_t62, m_motionToBodyRotation) == 128 ? 1 : -1];
typedef char hkl_off62_m_userData[offsetof(hkl_t62, m_userData) == 136 ? 1 : -1];
typedef hknpCollisionFlags hkl_t63;
typedef char hkl_size63[sizeof(hkl_t63) == 4 ? 1 : -1];
typedef hkAabb16 hkl_t64;
typedef char hkl_size64[sizeof(hkl_t64) == 16 ? 1 : -1];
typedef char hkl_off64_m_min[offsetof(hkl_t64, m_min) == 0 ? 1 : -1];
typedef char hkl_off64_m_key[offsetof(hkl_t64, m_key) == 6 ? 1 : -1];
typedef char hkl_off64_m_max[offsetof(hkl_t64, m_max) == 8 ? 1 : -1];
typedef char hkl_off64_m_key1[offsetof(hkl_t64, m_key1) == 14 ? 1 : -1];
typedef hknpBodyId hkl_t65;
typedef char hkl_size65[sizeof(hkl_t65) == 4 ? 1 : -1];
typedef hknpMotionId hkl_t66;
typedef char hkl_size66[sizeof(hkl_t66) == 4 ? 1 : -1];
typedef hknpBodyQualityId hkl_t67;
typedef char hkl_size67[sizeof(hkl_t67) == 1 ? 1 : -1];
typedef hknpShapeQueryInfo hkl_t68;
typedef char hkl_size68[sizeof(hkl_t68) == 96 ? 1 : -1];
typedef char hkl_off68_m_body[offsetof(hkl_t68, m_body) == 0 ? 1 : -1];
typedef char hkl_off68_m_rootShape[offsetof(hkl_t68, m_rootShape) == 8 ? 1 : -1];
typedef char hkl_off68_m_parentShape[offsetof(hkl_t68, m_parentShape) == 16 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyPath[offsetof(hkl_t68, m_shapeKeyPath) == 24 ? 1 : -1];
typedef char hkl_off68_m_shapeToWorld[offsetof(hkl_t68, m_shapeToWorld) == 32 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyMask[offsetof(hkl_t68, m_shapeKeyMask) == 40 ? 1 : -1];
typedef char hkl_off68_m_shapeConvexRadius[offsetof(hkl_t68, m_shapeConvexRadius) == 48 ? 1 : -1];
typedef char hkl_off68_m_shapeIsScaled[offsetof(hkl_t68, m_shapeIsScaled) == 52 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleMode[offsetof(hkl_t68, m_shapeScaleMode) == 56 ? 1 : -1];
typedef char hkl_off68_m_shapeScale[offsetof(hkl_t68, m_shapeScale) == 64 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleOffset[offsetof(hkl_t68, m_shapeScaleOffset) == 80 ? 1 : -1];
typedef hknpShapeKeyPath hkl_t69;
typedef char hkl_size69[sizeof(hkl_t69) == 8 ? 1 : -1];
typedef char hkl_off69_m_key[offsetof(hkl_t69, m_key) == 0 ? 1 : -1];
typedef char hkl_off69_m_size[offsetof(hkl_t69, m_size) == 4 ? 1 : -1];
typedef hknpShapeKeyMask hkl_t70;
typedef char hkl_size70[sizeof(hkl_t70) == 8 ? 1 : -1];
typedef hknpCollisionQueryCollector hkl_t71;
typedef char hkl_size71[sizeof(hkl_t71) == 32 ? 1 : -1];
typedef char hkl_off71_m_hints[offsetof(hkl_t71, m_hints) == 8 ? 1 : -1];
typedef char hkl_off71_m_earlyOutThreshold[offsetof(hkl_t71, m_earlyOutThreshold) == 16 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext hkl_t72;
typedef char hkl_size72[sizeof(hkl_t72) == 64 ? 1 : -1];
typedef char hkl_off72_m_node[offsetof(hkl_t72, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot hkl_t73;
typedef char hkl_size73[sizeof(hkl_t73) == 48 ? 1 : -1];
typedef char hkl_off73_m_aabb[offsetof(hkl_t73, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off73_m_index[offsetof(hkl_t73, m_index) == 32 ? 1 : -1];
unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::FUN_1415baee0(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const
{
	hkSimdFloat32 squaredDistance;
	squaredDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
	squaredDistance = squaredDistance * squaredDistance;
	hkAabb aScaled;
	aScaled.m_min.setMul(a.m_aabb.m_min, m_queryShapeInfo->m_shapeScale);
	aScaled.m_max.setMul(a.m_aabb.m_max, m_queryShapeInfo->m_shapeScale);
	hkAabb bq;
	hkAabbUtil::calcAabb(m_targetToQuery, b.m_aabb, bq);
	hkVector4f ctr;
	bq.getCenter(ctr);
	hkVector4f halfExt;
	bq.getHalfExtents(halfExt);
	hkVector4f lo;
	lo.setSub(aScaled.m_min, halfExt);
	hkVector4f hi;
	hi.setAdd(aScaled.m_max, halfExt);
	hkVector4f cl;
	cl.setMax(lo, ctr);
	cl.setMin(hi, cl);
	hkVector4f d;
	d.setSub(ctr, cl);
	hkSimdFloat32 distSq = d.lengthSquared<3>();
	return distSq.isLessEqual(squaredDistance);
}
}   // namespace f4m_1415bad60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bae30
namespace f4m_1415bae30 {
extern "C" const __m128 DAT_143828470;
extern "C" const __m128 DAT_143828570;

struct Vec4x { __m128 q; };

struct AabbX {
    Vec4x m_min;
    Vec4x m_max;
};

struct TransformX {
    Vec4x m_rotation[3];
    Vec4x m_translation;
};

struct CollectorX {
    char pad00[0x10];
    Vec4x m_earlyOutThreshold;
};

struct QueryX {
    char pad00[0x1c0];
    TransformX m_targetToQuery;
    char pad200[8];
    CollectorX* m_collector;
};

struct SlotX {
    AabbX m_aabb;
    char pad20[0x10];
    const void* m_node;
};

extern "C" void FUN_1417c3bd0(const TransformX* transform, const AabbX* aabb, AabbX* out);

// hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>  // src: PC_PDB_2019 0x1415bae30
unsigned int FUN_1415bae30(QueryX* self, const SlotX* a, const SlotX* b)
{
    __m128 threshold = _mm_max_ps(DAT_143828470, self->m_collector->m_earlyOutThreshold.q);

    AabbX aabbOut;
    FUN_1417c3bd0(&self->m_targetToQuery, &b->m_aabb, &aabbOut);

    __m128 center = _mm_mul_ps(_mm_add_ps(aabbOut.m_min.q, aabbOut.m_max.q), DAT_143828570);
    __m128 extent = _mm_mul_ps(_mm_sub_ps(aabbOut.m_max.q, aabbOut.m_min.q), DAT_143828570);
    __m128 aMin = a->m_aabb.m_min.q;
    __m128 aMax = a->m_aabb.m_max.q;
    __m128 lower = _mm_max_ps(_mm_sub_ps(aMin, extent), center);
    __m128 upper = _mm_min_ps(_mm_add_ps(aMax, extent), lower);
    __m128 delta = _mm_sub_ps(center, upper);
    __m128 squared = _mm_mul_ps(delta, delta);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55),
                                      _mm_shuffle_ps(squared, squared, 0x00)),
                            _mm_shuffle_ps(squared, squared, 0xAA));
    __m128 thresholdSquared = _mm_mul_ps(threshold, threshold);

    return _mm_ucomile_ss(sum, thresholdSquared);
}
}   // namespace f4m_1415bae30

// @f4 0x1415baee0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415baee0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext> (0x1415baee0, 198 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$processNodes@UNodeContext@?$Tree@VDynamicStorage5@hkcdStaticTree@@@hkcdStaticTree@@@GetClosestPointsToMeshQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage5@hkcdStaticTree@@@hkcdStaticTree@@0@Z
// signature:  public: unsigned int __cdecl hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage5>::NodeContext>(struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage5>::NodeContext const &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage5>::NodeContext const &)const
// params:     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & b
// locals:     squaredDistance  (names only: the PDB facts carry no local types)
// inlined:    isLessEqual, distanceSquared, operator*, setMax
//   inlined callee candidates (same object file, by name): hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::distanceSquared, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::distanceSquared
// callee:     0x1417c3bd0 hkAabbUtil::calcAabb
// lines:      16 statement groups from the dev PDB line table (1.10.155 rva 0x15baed0, relocations only)
//   +0x00..+0x03 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x04..+0x0f hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x10..+0x13 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x14..+0x16 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x17..+0x33 hknpcompressedmeshshapeinternalsqueries.inl:806  6 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x34..+0x40 hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x41..+0x74 hknpcompressedmeshshapeinternalsqueries.inl:806  11 ins  calls ?calcAabb@hkAabbUtil@@YAXAEBVhkTransformf@@AEBVhkAabb@@AEAV3  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x75..+0x78 hknpcompressedmeshshapeinternalsqueries.inl:805  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x79..+0x7e hknpcompressedmeshshapeinternalsqueries.inl:806  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x7f..+0x83 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x84..+0x90 hknpcompressedmeshshapeinternalsqueries.inl:806  3 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x91..+0x95 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x96..+0xb7 hknpcompressedmeshshapeinternalsqueries.inl:806  10 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xb8..+0xbd hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xbe..+0xc0 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xc1..+0xc5 hknpcompressedmeshshapeinternalsqueries.inl:807  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   statement order: 802 804 806 802 806 804 806 805 806 807 806 807 806 807 806 807
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCompressedMeshShape.obj  (module hknpCompressedMeshShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544
// types:      74 defined here, 4 forward-declared, 6 enums
// notes:      written generically to break a definition cycle: hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >, hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >, hkRelArray<hkcdVertex>, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>, hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>, hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>, hknpSparseCompactMap<unsigned short>
// enums:      hknpBody::SpuFlagsEnum, hknpCollisionDispatchType::Enum, hknpCollisionFilter::Type, hknpCollisionQueryDispatcherBase::BaseType, hknpShape::FlagsEnum, hknpShapeTagCodec::Type (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis4;
}
namespace hkcdStaticTree {
    struct Codec3Axis5;
}
namespace hkcdStaticTree {
    class DynamicStorage4;
}
namespace hkcdStaticTree {
    class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:178  (size 0x4)
    struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_data;   // 0x3
    };
}
namespace hkcdStaticTree {
    // generic: one definition for 2 instance(s) here (hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>; hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>)
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<class T0> struct DynamicStorage
    {
        hkArray<T0,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:81  (size 0x10)
    class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:212  (size 0x5)
    struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned char m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:91  (size 0x10)
    class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
    {
    public:
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot
        {
            const hkcdStaticTree::Codec3Axis5* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:31  (size 0x2)
struct hknpCompressedMeshShapeTreeDataRunData
{
    unsigned short m_data;   // 0x0
};
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:40  (size 0x70)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters;
    struct Primitive;
    struct Section;
    // generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>)
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:99  (size 0x4)
    template<class T0> struct PrimitiveDataRunBase
    {
        T0 m_value;   // 0x0
        unsigned char m_index;   // 0x2
        unsigned char m_count;   // 0x3
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:122  (size 0x60)
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct DataRuns;
        struct Primitives;
        struct SharedVertices;
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:146  (size 0x4)
        struct SharedVertices
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:149  (size 0x4)
        struct Primitives
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:152  (size 0x4)
        struct DataRuns
        {
            unsigned int m_data;   // 0x0
        };
        float m_codecParms[6];   // 0x30
        unsigned int m_firstPackedVertex;   // 0x48
        hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;   // 0x4c
        hkcdStaticMeshTreeBase::Section::Primitives m_primitives;   // 0x50
        hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;   // 0x54
        unsigned char m_numPackedVertices;   // 0x58
        unsigned char m_numSharedIndices;   // 0x59
        unsigned short m_leafIndex;   // 0x5a
        unsigned char m_page;   // 0x5c
        unsigned char m_flags;   // 0x5d
        unsigned char m_layerData;   // 0x5e
        unsigned char m_unusedData;   // 0x5f
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:181  (size 0x4)
    struct Primitive
    {
        unsigned char m_indices[4];   // 0x0
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:86  (size 0x20)
    struct CodecParameters
    {
        hkVector4f m_origin;   // 0x0
        hkVector4f m_scale;   // 0x10
    };
    int m_numPrimitiveKeys;   // 0x30
    int m_bitsPerKey;   // 0x34
    unsigned int m_maxKeyValue;   // 0x38
    hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;   // 0x40
    hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;   // 0x50
    hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;   // 0x60
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:985  (size 0x1)
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:45  (size 0x4)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:551  (size 0xa0)
template<class T0, class T1> struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct BaseBinaryQuery;
    struct Decoder;
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:589  (size 0x90)
    struct Decoder
    {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;   // 0x0
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;   // 0x20
        const hkcdStaticMeshTree* m_mesh;   // 0x40
        const hkcdStaticMeshTreeBase::Section* m_section;   // 0x48
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;   // 0x50
        const unsigned int* m_packedVertices;   // 0x58
        const unsigned __int64* m_sharedVertices;   // 0x60
        const unsigned short* m_sharedVerticesIndex;   // 0x68
        const T1* m_primitiveDataRuns;   // 0x70
        int m_firstSharedIndex;   // 0x78
        int m_sectionIndex;   // 0x7c
        int m_nodeSectionIndex;   // 0x80
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:872  (size 0x120)
    struct BaseBinaryQuery
    {
        typename hkcdStaticMeshTree::Decoder m_decoders[2];   // 0x0
    };
    hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;   // 0x70
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;   // 0x80
    hkArray<T1,hkContainerHeapAllocator> m_primitiveDataRuns;   // 0x90
};
// generic: one definition for 1 instance(s) here (hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >)
// havok/source/common/base/container/bitfield/hkbitfield.h:43  (size 0x18)
template<class T0> struct hkBitFieldStorage
{
    T0 m_words;   // 0x0
    int m_numBits;   // 0x10
};
// generic: one definition for 1 instance(s) here (hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >)
// havok/source/common/base/container/bitfield/hkbitfield.h:231  (size 0x18)
template<class T0> class hkBitFieldBase
{
public:
    T0 m_storage;   // 0x0
};
// havok/source/common/base/container/bitfield/hkbitfield.h:455  (size 0x18)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
// havok/source/physics/physics/collide/shape/hknpshapetype.h:62  (size 0x1)
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/shape/hknpshape.h:45  (size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
// generic: one definition for 1 instance(s) here (hknpSparseCompactMap<unsigned short>)
// havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h:32  (size 0x28)
template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<T0,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<T0,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
// havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h:20  (size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
// havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h:31  (size 0xa0)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hknpCompressedMeshShapeData* m_data;   // 0x60
    hkBitField m_quadIsFlat;   // 0x68
    hkBitField m_triangleIsInterior;   // 0x80
    int m_numTriangles;   // 0x98
    int m_numConvexShapes;   // 0x9c
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:100  (size 0xa0)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
    struct BaseBinaryQuery;
    struct GetClosestPointsToMeshQueryBase;
    struct GetClosestPointsToMeshQueryScaled;
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:490  (size 0x130)
    struct BaseBinaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
    {
        int m_bitsShiftA;   // 0x120
        int m_bitsShiftB;   // 0x124
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:510  (size 0x210)
    struct GetClosestPointsToMeshQueryBase : public hknpCompressedMeshShapeInternals::BaseBinaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;   // 0x130
        const hknpClosestPointsQuery* m_query;   // 0x138
        const hknpCompressedMeshShape* m_queryShape;   // 0x140
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x148
        const hknpShapeTagCodec* m_queryShapeTagCodec;   // 0x150
        const hknpCompressedMeshShape* m_targetShape;   // 0x158
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x160
        const hknpShapeTagCodec* m_targetShapeTagCodec;   // 0x168
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x170
        hkTransformf m_queryToTarget;   // 0x180
        hkTransformf m_targetToQuery;   // 0x1c0
        bool m_queryAndTargetSwapped;   // 0x200
        hknpCollisionQueryCollector* m_collector;   // 0x208
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544  (size 0x210)
    struct GetClosestPointsToMeshQueryScaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase
    {
        // the target is a member template instance: unsigned int processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & b) const
        unsigned int FUN_1415baee0(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const;
    };
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    // havok/source/common/base/types/properties/hkrefcountedproperties.h:33  (size 0x10)
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;   // 0x0
        unsigned short m_key;   // 0x8
        unsigned short m_flags;   // 0xa
    };
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// Havok/geometry/internal/types/hkcdfouraabb.h:17  (size 0x60)
struct hkcdFourAabb
{
    hkVector4f m_lx;   // 0x0
    hkVector4f m_hx;   // 0x10
    hkVector4f m_ly;   // 0x20
    hkVector4f m_hy;   // 0x30
    hkVector4f m_lz;   // 0x40
    hkVector4f m_hz;   // 0x50
};
// Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:30  (size 0x18)
struct hkcdSimdTree : public hkBaseObject
{
    struct Node;
    // Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:37  (size 0x70)
    struct Node : public hkcdFourAabb
    {
        unsigned int m_data[4];   // 0x60
    };
    hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator> m_nodes;   // 0x8
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:69  (size 0xa0)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:83  (size 0xd0)
struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    hknpCompressedMeshShapeTree m_meshTree;   // 0x10
    hkcdSimdTree m_simdTree;   // 0xb0
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:65  (size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x0
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x8
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};
// havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:21  (size 0x7e0)
class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType {};   // enumerators are not in the PDB facts
    // generic: one definition for 2 instance(s) here (hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)>; hknpCollisionQuery)
    // havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:73  (size 0x3c8)
    template<class T0> struct DispatchTable
    {
        void* m_dispatchTable[11][11];   // 0x0; function pointer of unrecorded signature
    };
    hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];   // 0x0
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;   // 0x50
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;   // 0x418
};
// havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h:24  (size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
// generic: one definition for 4 instance(s) here (hkRelArray<hkcdVertex>; hkRelArray<hkVector4f>; hkRelArray<hknpConvexPolytopeShape::Face>; hkRelArray<unsigned char>)
// havok/source/common/base/container/relarray/hkrelarray.h:13  (size 0x4)
template<class T0> class hkRelArray
{
public:
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkcdVertex : public hkVector4f
{
public:
};
// havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h:27  (size 0x40)
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
// havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:20  (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    // havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:33  (size 0x4)
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
// havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h:29  (size 0x50)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/hknptypes.h:397  (size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:160  (size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter *> m_filter;   // 0x0
    hknpQueryFilterData m_filterData;   // 0x8
    unsigned char m_levelOfDetail;   // 0x18
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:292  (size 0x38)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;   // 0x28
    hkPadSpu<hknpBody const *> m_body;   // 0x30
};
// havok/source/physics/physics/collide/filter/hknpcollisionfilter.h:18  (size 0x18)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:17  (size 0x1)
struct hknpMaterialIdBaseDiscriminant
{
};
// havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19  (size 0x10)
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:18  (size 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbody.h:33  (size 0x90)
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
// havok/source/physics/physics/hknptypes.h:138  (size 0x8)
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;   // 0x4
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:111  (size 0x60)
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const *> m_body;   // 0x0
    hkPadSpu<hknpShape const *> m_rootShape;   // 0x8
    hkPadSpu<hknpShape const *> m_parentShape;   // 0x10
    hknpShapeKeyPath m_shapeKeyPath;   // 0x18
    hkPadSpu<hkTransformf const *> m_shapeToWorld;   // 0x20
    hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;   // 0x28
    hkPadSpu<float> m_shapeConvexRadius;   // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;   // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;   // 0x38
    hkVector4f m_shapeScale;   // 0x40
    hkVector4f m_shapeScaleOffset;   // 0x50
};
// havok/source/physics/physics/collide/shape/hknpshapekeymask.h:16  (size 0x8)
struct hknpShapeKeyMask : public hkBaseObject
{
};
// havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h:17  (size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};
namespace hkAabbUtil {
    void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);   // callee 0x1417c3bd0
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 528 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 160 ? 1 : -1];
typedef hknpCompressedMeshShape hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 160 ? 1 : -1];
typedef char hkl_off2_m_data[offsetof(hkl_t2, m_data) == 96 ? 1 : -1];
typedef char hkl_off2_m_quadIsFlat[offsetof(hkl_t2, m_quadIsFlat) == 104 ? 1 : -1];
typedef char hkl_off2_m_triangleIsInterior[offsetof(hkl_t2, m_triangleIsInterior) == 128 ? 1 : -1];
typedef char hkl_off2_m_numTriangles[offsetof(hkl_t2, m_numTriangles) == 152 ? 1 : -1];
typedef char hkl_off2_m_numConvexShapes[offsetof(hkl_t2, m_numConvexShapes) == 156 ? 1 : -1];
typedef hknpCompositeShape hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 96 ? 1 : -1];
typedef char hkl_off3_m_edgeWeldingMap[offsetof(hkl_t3, m_edgeWeldingMap) == 48 ? 1 : -1];
typedef char hkl_off3_m_shapeTagCodecInfo[offsetof(hkl_t3, m_shapeTagCodecInfo) == 88 ? 1 : -1];
typedef hknpShape hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef char hkl_off4_m_flags[offsetof(hkl_t4, m_flags) == 16 ? 1 : -1];
typedef char hkl_off4_m_numShapeKeyBits[offsetof(hkl_t4, m_numShapeKeyBits) == 18 ? 1 : -1];
typedef char hkl_off4_m_dispatchType[offsetof(hkl_t4, m_dispatchType) == 19 ? 1 : -1];
typedef char hkl_off4_m_convexRadius[offsetof(hkl_t4, m_convexRadius) == 20 ? 1 : -1];
typedef char hkl_off4_m_userData[offsetof(hkl_t4, m_userData) == 24 ? 1 : -1];
typedef char hkl_off4_m_properties[offsetof(hkl_t4, m_properties) == 32 ? 1 : -1];
typedef hknpCollisionDispatchType hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 1 ? 1 : -1];
typedef hkRefCountedProperties hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_entries[offsetof(hkl_t6, m_entries) == 0 ? 1 : -1];
typedef hkRefCountedProperties::Entry hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 16 ? 1 : -1];
typedef char hkl_off7_m_object[offsetof(hkl_t7, m_object) == 0 ? 1 : -1];
typedef char hkl_off7_m_key[offsetof(hkl_t7, m_key) == 8 ? 1 : -1];
typedef char hkl_off7_m_flags[offsetof(hkl_t7, m_flags) == 10 ? 1 : -1];
typedef hknpSparseCompactMap<unsigned short> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 40 ? 1 : -1];
typedef char hkl_off8_m_secondaryKeyMask[offsetof(hkl_t8, m_secondaryKeyMask) == 0 ? 1 : -1];
typedef char hkl_off8_m_sencondaryKeyBits[offsetof(hkl_t8, m_sencondaryKeyBits) == 4 ? 1 : -1];
typedef char hkl_off8_m_primaryKeyToIndex[offsetof(hkl_t8, m_primaryKeyToIndex) == 8 ? 1 : -1];
typedef char hkl_off8_m_valueAndSecondaryKeys[offsetof(hkl_t8, m_valueAndSecondaryKeys) == 24 ? 1 : -1];
typedef hknpCompressedMeshShapeData hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 208 ? 1 : -1];
typedef char hkl_off9_m_meshTree[offsetof(hkl_t9, m_meshTree) == 16 ? 1 : -1];
typedef char hkl_off9_m_simdTree[offsetof(hkl_t9, m_simdTree) == 176 ? 1 : -1];
typedef hknpCompressedMeshShapeTree hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 160 ? 1 : -1];
typedef hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 1 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRun hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 4 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRunData hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 2 ? 1 : -1];
typedef char hkl_off13_m_data[offsetof(hkl_t13, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 4 ? 1 : -1];
typedef char hkl_off14_m_value[offsetof(hkl_t14, m_value) == 0 ? 1 : -1];
typedef char hkl_off14_m_index[offsetof(hkl_t14, m_index) == 2 ? 1 : -1];
typedef char hkl_off14_m_count[offsetof(hkl_t14, m_count) == 3 ? 1 : -1];
typedef hkcdStaticMeshTreeBase hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 112 ? 1 : -1];
typedef char hkl_off15_m_numPrimitiveKeys[offsetof(hkl_t15, m_numPrimitiveKeys) == 48 ? 1 : -1];
typedef char hkl_off15_m_bitsPerKey[offsetof(hkl_t15, m_bitsPerKey) == 52 ? 1 : -1];
typedef char hkl_off15_m_maxKeyValue[offsetof(hkl_t15, m_maxKeyValue) == 56 ? 1 : -1];
typedef char hkl_off15_m_sections[offsetof(hkl_t15, m_sections) == 64 ? 1 : -1];
typedef char hkl_off15_m_primitives[offsetof(hkl_t15, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off15_m_sharedVerticesIndex[offsetof(hkl_t15, m_sharedVerticesIndex) == 96 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage5 hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis5 hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 5 ? 1 : -1];
typedef char hkl_off17_m_hiData[offsetof(hkl_t17, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off17_m_loData[offsetof(hkl_t17, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 3 ? 1 : -1];
typedef char hkl_off18_m_xyz[offsetof(hkl_t18, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 16 ? 1 : -1];
typedef char hkl_off19_m_nodes[offsetof(hkl_t19, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 48 ? 1 : -1];
typedef char hkl_off20_m_domain[offsetof(hkl_t20, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 96 ? 1 : -1];
typedef char hkl_off21_m_codecParms[offsetof(hkl_t21, m_codecParms) == 48 ? 1 : -1];
typedef char hkl_off21_m_firstPackedVertex[offsetof(hkl_t21, m_firstPackedVertex) == 72 ? 1 : -1];
typedef char hkl_off21_m_sharedVertices[offsetof(hkl_t21, m_sharedVertices) == 76 ? 1 : -1];
typedef char hkl_off21_m_primitives[offsetof(hkl_t21, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off21_m_dataRuns[offsetof(hkl_t21, m_dataRuns) == 84 ? 1 : -1];
typedef char hkl_off21_m_numPackedVertices[offsetof(hkl_t21, m_numPackedVertices) == 88 ? 1 : -1];
typedef char hkl_off21_m_numSharedIndices[offsetof(hkl_t21, m_numSharedIndices) == 89 ? 1 : -1];
typedef char hkl_off21_m_leafIndex[offsetof(hkl_t21, m_leafIndex) == 90 ? 1 : -1];
typedef char hkl_off21_m_page[offsetof(hkl_t21, m_page) == 92 ? 1 : -1];
typedef char hkl_off21_m_flags[offsetof(hkl_t21, m_flags) == 93 ? 1 : -1];
typedef char hkl_off21_m_layerData[offsetof(hkl_t21, m_layerData) == 94 ? 1 : -1];
typedef char hkl_off21_m_unusedData[offsetof(hkl_t21, m_unusedData) == 95 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage4 hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis4 hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 4 ? 1 : -1];
typedef char hkl_off23_m_data[offsetof(hkl_t23, m_data) == 3 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 16 ? 1 : -1];
typedef char hkl_off24_m_nodes[offsetof(hkl_t24, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef char hkl_off25_m_domain[offsetof(hkl_t25, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::SharedVertices hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 4 ? 1 : -1];
typedef char hkl_off26_m_data[offsetof(hkl_t26, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::Primitives hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 4 ? 1 : -1];
typedef char hkl_off27_m_data[offsetof(hkl_t27, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::DataRuns hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 4 ? 1 : -1];
typedef char hkl_off28_m_data[offsetof(hkl_t28, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Primitive hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 4 ? 1 : -1];
typedef char hkl_off29_m_indices[offsetof(hkl_t29, m_indices) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 160 ? 1 : -1];
typedef char hkl_off30_m_packedVertices[offsetof(hkl_t30, m_packedVertices) == 112 ? 1 : -1];
typedef char hkl_off30_m_sharedVertices[offsetof(hkl_t30, m_sharedVertices) == 128 ? 1 : -1];
typedef char hkl_off30_m_primitiveDataRuns[offsetof(hkl_t30, m_primitiveDataRuns) == 144 ? 1 : -1];
typedef hkcdSimdTree hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 24 ? 1 : -1];
typedef char hkl_off31_m_nodes[offsetof(hkl_t31, m_nodes) == 8 ? 1 : -1];
typedef hkcdSimdTree::Node hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 112 ? 1 : -1];
typedef char hkl_off32_m_data[offsetof(hkl_t32, m_data) == 96 ? 1 : -1];
typedef hkcdFourAabb hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 96 ? 1 : -1];
typedef char hkl_off33_m_lx[offsetof(hkl_t33, m_lx) == 0 ? 1 : -1];
typedef char hkl_off33_m_hx[offsetof(hkl_t33, m_hx) == 16 ? 1 : -1];
typedef char hkl_off33_m_ly[offsetof(hkl_t33, m_ly) == 32 ? 1 : -1];
typedef char hkl_off33_m_hy[offsetof(hkl_t33, m_hy) == 48 ? 1 : -1];
typedef char hkl_off33_m_lz[offsetof(hkl_t33, m_lz) == 64 ? 1 : -1];
typedef char hkl_off33_m_hz[offsetof(hkl_t33, m_hz) == 80 ? 1 : -1];
typedef hkBitField hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 24 ? 1 : -1];
typedef hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 24 ? 1 : -1];
typedef char hkl_off35_m_words[offsetof(hkl_t35, m_words) == 0 ? 1 : -1];
typedef char hkl_off35_m_numBits[offsetof(hkl_t35, m_numBits) == 16 ? 1 : -1];
typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > > hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 24 ? 1 : -1];
typedef char hkl_off36_m_storage[offsetof(hkl_t36, m_storage) == 0 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 528 ? 1 : -1];
typedef char hkl_off37_m_queryContext[offsetof(hkl_t37, m_queryContext) == 304 ? 1 : -1];
typedef char hkl_off37_m_query[offsetof(hkl_t37, m_query) == 312 ? 1 : -1];
typedef char hkl_off37_m_queryShape[offsetof(hkl_t37, m_queryShape) == 320 ? 1 : -1];
typedef char hkl_off37_m_queryShapeInfo[offsetof(hkl_t37, m_queryShapeInfo) == 328 ? 1 : -1];
typedef char hkl_off37_m_queryShapeTagCodec[offsetof(hkl_t37, m_queryShapeTagCodec) == 336 ? 1 : -1];
typedef char hkl_off37_m_targetShape[offsetof(hkl_t37, m_targetShape) == 344 ? 1 : -1];
typedef char hkl_off37_m_targetShapeInfo[offsetof(hkl_t37, m_targetShapeInfo) == 352 ? 1 : -1];
typedef char hkl_off37_m_targetShapeTagCodec[offsetof(hkl_t37, m_targetShapeTagCodec) == 360 ? 1 : -1];
typedef char hkl_off37_m_targetShapeFilterData[offsetof(hkl_t37, m_targetShapeFilterData) == 368 ? 1 : -1];
typedef char hkl_off37_m_queryToTarget[offsetof(hkl_t37, m_queryToTarget) == 384 ? 1 : -1];
typedef char hkl_off37_m_targetToQuery[offsetof(hkl_t37, m_targetToQuery) == 448 ? 1 : -1];
typedef char hkl_off37_m_queryAndTargetSwapped[offsetof(hkl_t37, m_queryAndTargetSwapped) == 512 ? 1 : -1];
typedef char hkl_off37_m_collector[offsetof(hkl_t37, m_collector) == 520 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::BaseBinaryQuery hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 304 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftA[offsetof(hkl_t38, m_bitsShiftA) == 288 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftB[offsetof(hkl_t38, m_bitsShiftB) == 292 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery hkl_t39;
typedef char hkl_size39[sizeof(hkl_t39) == 288 ? 1 : -1];
typedef char hkl_off39_m_decoders[offsetof(hkl_t39, m_decoders) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder hkl_t40;
typedef char hkl_size40[sizeof(hkl_t40) == 144 ? 1 : -1];
typedef char hkl_off40_m_sharedParms[offsetof(hkl_t40, m_sharedParms) == 0 ? 1 : -1];
typedef char hkl_off40_m_packedParms[offsetof(hkl_t40, m_packedParms) == 32 ? 1 : -1];
typedef char hkl_off40_m_mesh[offsetof(hkl_t40, m_mesh) == 64 ? 1 : -1];
typedef char hkl_off40_m_section[offsetof(hkl_t40, m_section) == 72 ? 1 : -1];
typedef char hkl_off40_m_primitives[offsetof(hkl_t40, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off40_m_packedVertices[offsetof(hkl_t40, m_packedVertices) == 88 ? 1 : -1];
typedef char hkl_off40_m_sharedVertices[offsetof(hkl_t40, m_sharedVertices) == 96 ? 1 : -1];
typedef char hkl_off40_m_sharedVerticesIndex[offsetof(hkl_t40, m_sharedVerticesIndex) == 104 ? 1 : -1];
typedef char hkl_off40_m_primitiveDataRuns[offsetof(hkl_t40, m_primitiveDataRuns) == 112 ? 1 : -1];
typedef char hkl_off40_m_firstSharedIndex[offsetof(hkl_t40, m_firstSharedIndex) == 120 ? 1 : -1];
typedef char hkl_off40_m_sectionIndex[offsetof(hkl_t40, m_sectionIndex) == 124 ? 1 : -1];
typedef char hkl_off40_m_nodeSectionIndex[offsetof(hkl_t40, m_nodeSectionIndex) == 128 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::CodecParameters hkl_t41;
typedef char hkl_size41[sizeof(hkl_t41) == 32 ? 1 : -1];
typedef char hkl_off41_m_origin[offsetof(hkl_t41, m_origin) == 0 ? 1 : -1];
typedef char hkl_off41_m_scale[offsetof(hkl_t41, m_scale) == 16 ? 1 : -1];
typedef hknpCollisionQueryContext hkl_t42;
typedef char hkl_size42[sizeof(hkl_t42) == 40 ? 1 : -1];
typedef char hkl_off42_m_dispatcher[offsetof(hkl_t42, m_dispatcher) == 0 ? 1 : -1];
typedef char hkl_off42_m_shapeTagCodec[offsetof(hkl_t42, m_shapeTagCodec) == 8 ? 1 : -1];
typedef char hkl_off42_m_queryTriangle[offsetof(hkl_t42, m_queryTriangle) == 16 ? 1 : -1];
typedef char hkl_off42_m_targetTriangle[offsetof(hkl_t42, m_targetTriangle) == 24 ? 1 : -1];
typedef char hkl_off42_m_externallyAllocatedTriangles[offsetof(hkl_t42, m_externallyAllocatedTriangles) == 32 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase hkl_t43;
typedef char hkl_size43[sizeof(hkl_t43) == 2016 ? 1 : -1];
typedef char hkl_off43_m_baseTypeMap[offsetof(hkl_t43, m_baseTypeMap) == 0 ? 1 : -1];
typedef char hkl_off43_m_closestPointsDispatchTable[offsetof(hkl_t43, m_closestPointsDispatchTable) == 80 ? 1 : -1];
typedef char hkl_off43_m_shapeCastDispatchTable[offsetof(hkl_t43, m_shapeCastDispatchTable) == 1048 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> hkl_t44;
typedef char hkl_size44[sizeof(hkl_t44) == 968 ? 1 : -1];
typedef char hkl_off44_m_dispatchTable[offsetof(hkl_t44, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> hkl_t45;
typedef char hkl_size45[sizeof(hkl_t45) == 968 ? 1 : -1];
typedef char hkl_off45_m_dispatchTable[offsetof(hkl_t45, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpShapeTagCodec hkl_t46;
typedef char hkl_size46[sizeof(hkl_t46) == 24 ? 1 : -1];
typedef char hkl_off46_m_type[offsetof(hkl_t46, m_type) == 16 ? 1 : -1];
typedef hknpTriangleShape hkl_t47;
typedef char hkl_size47[sizeof(hkl_t47) == 80 ? 1 : -1];
typedef hknpConvexPolytopeShape hkl_t48;
typedef char hkl_size48[sizeof(hkl_t48) == 80 ? 1 : -1];
typedef char hkl_off48_m_planes[offsetof(hkl_t48, m_planes) == 64 ? 1 : -1];
typedef char hkl_off48_m_faces[offsetof(hkl_t48, m_faces) == 68 ? 1 : -1];
typedef char hkl_off48_m_indices[offsetof(hkl_t48, m_indices) == 72 ? 1 : -1];
typedef hknpConvexShape hkl_t49;
typedef char hkl_size49[sizeof(hkl_t49) == 64 ? 1 : -1];
typedef char hkl_off49_m_vertices[offsetof(hkl_t49, m_vertices) == 48 ? 1 : -1];
typedef hkcdVertex hkl_t50;
typedef char hkl_size50[sizeof(hkl_t50) == 16 ? 1 : -1];
typedef hkRelArray<hkcdVertex> hkl_t51;
typedef char hkl_size51[sizeof(hkl_t51) == 4 ? 1 : -1];
typedef char hkl_off51_m_size[offsetof(hkl_t51, m_size) == 0 ? 1 : -1];
typedef char hkl_off51_m_offset[offsetof(hkl_t51, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<hkVector4f> hkl_t52;
typedef char hkl_size52[sizeof(hkl_t52) == 4 ? 1 : -1];
typedef char hkl_off52_m_size[offsetof(hkl_t52, m_size) == 0 ? 1 : -1];
typedef char hkl_off52_m_offset[offsetof(hkl_t52, m_offset) == 2 ? 1 : -1];
typedef hknpConvexPolytopeShape::Face hkl_t53;
typedef char hkl_size53[sizeof(hkl_t53) == 4 ? 1 : -1];
typedef char hkl_off53_m_firstIndex[offsetof(hkl_t53, m_firstIndex) == 0 ? 1 : -1];
typedef char hkl_off53_m_numIndices[offsetof(hkl_t53, m_numIndices) == 2 ? 1 : -1];
typedef char hkl_off53_m_minHalfAngle[offsetof(hkl_t53, m_minHalfAngle) == 3 ? 1 : -1];
typedef hkRelArray<hknpConvexPolytopeShape::Face> hkl_t54;
typedef char hkl_size54[sizeof(hkl_t54) == 4 ? 1 : -1];
typedef char hkl_off54_m_size[offsetof(hkl_t54, m_size) == 0 ? 1 : -1];
typedef char hkl_off54_m_offset[offsetof(hkl_t54, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<unsigned char> hkl_t55;
typedef char hkl_size55[sizeof(hkl_t55) == 4 ? 1 : -1];
typedef char hkl_off55_m_size[offsetof(hkl_t55, m_size) == 0 ? 1 : -1];
typedef char hkl_off55_m_offset[offsetof(hkl_t55, m_offset) == 2 ? 1 : -1];
typedef hknpClosestPointsQuery hkl_t56;
typedef char hkl_size56[sizeof(hkl_t56) == 56 ? 1 : -1];
typedef char hkl_off56_m_shape[offsetof(hkl_t56, m_shape) == 32 ? 1 : -1];
typedef char hkl_off56_m_maxDistance[offsetof(hkl_t56, m_maxDistance) == 40 ? 1 : -1];
typedef char hkl_off56_m_body[offsetof(hkl_t56, m_body) == 48 ? 1 : -1];
typedef hknpCollisionQuery hkl_t57;
typedef char hkl_size57[sizeof(hkl_t57) == 32 ? 1 : -1];
typedef char hkl_off57_m_filter[offsetof(hkl_t57, m_filter) == 0 ? 1 : -1];
typedef char hkl_off57_m_filterData[offsetof(hkl_t57, m_filterData) == 8 ? 1 : -1];
typedef char hkl_off57_m_levelOfDetail[offsetof(hkl_t57, m_levelOfDetail) == 24 ? 1 : -1];
typedef hknpCollisionFilter hkl_t58;
typedef char hkl_size58[sizeof(hkl_t58) == 24 ? 1 : -1];
typedef char hkl_off58_m_type[offsetof(hkl_t58, m_type) == 16 ? 1 : -1];
typedef hknpQueryFilterData hkl_t59;
typedef char hkl_size59[sizeof(hkl_t59) == 16 ? 1 : -1];
typedef char hkl_off59_m_materialId[offsetof(hkl_t59, m_materialId) == 0 ? 1 : -1];
typedef char hkl_off59_m_collisionFilterInfo[offsetof(hkl_t59, m_collisionFilterInfo) == 4 ? 1 : -1];
typedef char hkl_off59_m_userData[offsetof(hkl_t59, m_userData) == 8 ? 1 : -1];
typedef hknpMaterialId hkl_t60;
typedef char hkl_size60[sizeof(hkl_t60) == 2 ? 1 : -1];
typedef hknpMaterialIdBaseDiscriminant hkl_t61;
typedef char hkl_size61[sizeof(hkl_t61) == 1 ? 1 : -1];
typedef hknpBody hkl_t62;
typedef char hkl_size62[sizeof(hkl_t62) == 144 ? 1 : -1];
typedef char hkl_off62_m_transform[offsetof(hkl_t62, m_transform) == 0 ? 1 : -1];
typedef char hkl_off62_m_flags[offsetof(hkl_t62, m_flags) == 64 ? 1 : -1];
typedef char hkl_off62_m_collisionFilterInfo[offsetof(hkl_t62, m_collisionFilterInfo) == 68 ? 1 : -1];
typedef char hkl_off62_m_shape[offsetof(hkl_t62, m_shape) == 72 ? 1 : -1];
typedef char hkl_off62_m_aabb[offsetof(hkl_t62, m_aabb) == 80 ? 1 : -1];
typedef char hkl_off62_m_id[offsetof(hkl_t62, m_id) == 96 ? 1 : -1];
typedef char hkl_off62_m_nextAttachedBodyId[offsetof(hkl_t62, m_nextAttachedBodyId) == 100 ? 1 : -1];
typedef char hkl_off62_m_motionId[offsetof(hkl_t62, m_motionId) == 104 ? 1 : -1];
typedef char hkl_off62_m_broadPhaseId[offsetof(hkl_t62, m_broadPhaseId) == 108 ? 1 : -1];
typedef char hkl_off62_m_materialId[offsetof(hkl_t62, m_materialId) == 112 ? 1 : -1];
typedef char hkl_off62_m_qualityId[offsetof(hkl_t62, m_qualityId) == 114 ? 1 : -1];
typedef char hkl_off62_m_timAngle[offsetof(hkl_t62, m_timAngle) == 115 ? 1 : -1];
typedef char hkl_off62_m_maxTimDistance[offsetof(hkl_t62, m_maxTimDistance) == 116 ? 1 : -1];
typedef char hkl_off62_m_maxContactDistance[offsetof(hkl_t62, m_maxContactDistance) == 118 ? 1 : -1];
typedef char hkl_off62_m_indexIntoActiveListOrDeactivatedIslandId[offsetof(hkl_t62, m_indexIntoActiveListOrDeactivatedIslandId) == 120 ? 1 : -1];
typedef char hkl_off62_m_radiusOfComCenteredBoundingSphere[offsetof(hkl_t62, m_radiusOfComCenteredBoundingSphere) == 124 ? 1 : -1];
typedef char hkl_off62_m_spuFlags[offsetof(hkl_t62, m_spuFlags) == 126 ? 1 : -1];
typedef char hkl_off62_m_shapeSizeDiv16[offsetof(hkl_t62, m_shapeSizeDiv16) == 127 ? 1 : -1];
typedef char hkl_off62_m_motionToBodyRotation[offsetof(hkl_t62, m_motionToBodyRotation) == 128 ? 1 : -1];
typedef char hkl_off62_m_userData[offsetof(hkl_t62, m_userData) == 136 ? 1 : -1];
typedef hknpCollisionFlags hkl_t63;
typedef char hkl_size63[sizeof(hkl_t63) == 4 ? 1 : -1];
typedef hkAabb16 hkl_t64;
typedef char hkl_size64[sizeof(hkl_t64) == 16 ? 1 : -1];
typedef char hkl_off64_m_min[offsetof(hkl_t64, m_min) == 0 ? 1 : -1];
typedef char hkl_off64_m_key[offsetof(hkl_t64, m_key) == 6 ? 1 : -1];
typedef char hkl_off64_m_max[offsetof(hkl_t64, m_max) == 8 ? 1 : -1];
typedef char hkl_off64_m_key1[offsetof(hkl_t64, m_key1) == 14 ? 1 : -1];
typedef hknpBodyId hkl_t65;
typedef char hkl_size65[sizeof(hkl_t65) == 4 ? 1 : -1];
typedef hknpMotionId hkl_t66;
typedef char hkl_size66[sizeof(hkl_t66) == 4 ? 1 : -1];
typedef hknpBodyQualityId hkl_t67;
typedef char hkl_size67[sizeof(hkl_t67) == 1 ? 1 : -1];
typedef hknpShapeQueryInfo hkl_t68;
typedef char hkl_size68[sizeof(hkl_t68) == 96 ? 1 : -1];
typedef char hkl_off68_m_body[offsetof(hkl_t68, m_body) == 0 ? 1 : -1];
typedef char hkl_off68_m_rootShape[offsetof(hkl_t68, m_rootShape) == 8 ? 1 : -1];
typedef char hkl_off68_m_parentShape[offsetof(hkl_t68, m_parentShape) == 16 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyPath[offsetof(hkl_t68, m_shapeKeyPath) == 24 ? 1 : -1];
typedef char hkl_off68_m_shapeToWorld[offsetof(hkl_t68, m_shapeToWorld) == 32 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyMask[offsetof(hkl_t68, m_shapeKeyMask) == 40 ? 1 : -1];
typedef char hkl_off68_m_shapeConvexRadius[offsetof(hkl_t68, m_shapeConvexRadius) == 48 ? 1 : -1];
typedef char hkl_off68_m_shapeIsScaled[offsetof(hkl_t68, m_shapeIsScaled) == 52 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleMode[offsetof(hkl_t68, m_shapeScaleMode) == 56 ? 1 : -1];
typedef char hkl_off68_m_shapeScale[offsetof(hkl_t68, m_shapeScale) == 64 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleOffset[offsetof(hkl_t68, m_shapeScaleOffset) == 80 ? 1 : -1];
typedef hknpShapeKeyPath hkl_t69;
typedef char hkl_size69[sizeof(hkl_t69) == 8 ? 1 : -1];
typedef char hkl_off69_m_key[offsetof(hkl_t69, m_key) == 0 ? 1 : -1];
typedef char hkl_off69_m_size[offsetof(hkl_t69, m_size) == 4 ? 1 : -1];
typedef hknpShapeKeyMask hkl_t70;
typedef char hkl_size70[sizeof(hkl_t70) == 8 ? 1 : -1];
typedef hknpCollisionQueryCollector hkl_t71;
typedef char hkl_size71[sizeof(hkl_t71) == 32 ? 1 : -1];
typedef char hkl_off71_m_hints[offsetof(hkl_t71, m_hints) == 8 ? 1 : -1];
typedef char hkl_off71_m_earlyOutThreshold[offsetof(hkl_t71, m_earlyOutThreshold) == 16 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext hkl_t72;
typedef char hkl_size72[sizeof(hkl_t72) == 64 ? 1 : -1];
typedef char hkl_off72_m_node[offsetof(hkl_t72, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot hkl_t73;
typedef char hkl_size73[sizeof(hkl_t73) == 48 ? 1 : -1];
typedef char hkl_off73_m_aabb[offsetof(hkl_t73, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off73_m_index[offsetof(hkl_t73, m_index) == 32 ? 1 : -1];
unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::FUN_1415baee0(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const
{
	hkSimdFloat32 squaredDistance;
	squaredDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
	squaredDistance = squaredDistance * squaredDistance;
	hkAabb aScaled;
	aScaled.m_min.setMul(a.m_aabb.m_min, m_queryShapeInfo->m_shapeScale);
	aScaled.m_max.setMul(a.m_aabb.m_max, m_queryShapeInfo->m_shapeScale);
	hkAabb bq;
	hkAabbUtil::calcAabb(m_targetToQuery, b.m_aabb, bq);
	hkVector4f ctr;
	bq.getCenter(ctr);
	hkVector4f halfExt;
	bq.getHalfExtents(halfExt);
	hkVector4f lo;
	lo.setSub(aScaled.m_min, halfExt);
	hkVector4f hi;
	hi.setAdd(aScaled.m_max, halfExt);
	hkVector4f cl;
	cl.setMax(lo, ctr);
	cl.setMin(hi, cl);
	hkVector4f d;
	d.setSub(ctr, cl);
	hkSimdFloat32 distSq = d.lengthSquared<3>();
	return distSq.isLessEqual(squaredDistance);
}
}   // namespace f4m_1415baee0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bafb0
namespace f4m_1415bafb0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" const __m128 DAT_143828470;
extern "C" const __m128 DAT_143828570;

struct Vec4x { __m128 q; };

struct AabbX {
    Vec4x m_min;
    Vec4x m_max;
};

struct TransformX {
    Vec4x m_rotation[3];
    Vec4x m_translation;
};

struct CollectorX {
    char pad00[0x10];
    Vec4x m_earlyOutThreshold;
};

struct QueryX {
    char pad00[0x1c0];
    TransformX m_targetToQuery;
    char pad200[8];
    CollectorX* m_collector;
};

struct SlotX {
    AabbX m_aabb;
    char pad20[0x10];
    const void* m_node;
};

extern "C" void FUN_1417c3bd0(const TransformX* transform, const AabbX* aabb, AabbX* out);

// hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>  // src: PC_PDB_2019 0x1415bae30
// hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext> in the 2019 PC symbols; placeholder name kept (template: hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdS)
unsigned int FUN_1415bafb0(QueryX* self, const SlotX* a, const SlotX* b)
{
    __m128 threshold = _mm_max_ps(DAT_143828470, self->m_collector->m_earlyOutThreshold.q);

    AabbX aabbOut;
    FUN_1417c3bd0(&self->m_targetToQuery, &b->m_aabb, &aabbOut);

    __m128 center = _mm_mul_ps(_mm_add_ps(aabbOut.m_min.q, aabbOut.m_max.q), DAT_143828570);
    __m128 extent = _mm_mul_ps(_mm_sub_ps(aabbOut.m_max.q, aabbOut.m_min.q), DAT_143828570);
    __m128 aMin = a->m_aabb.m_min.q;
    __m128 aMax = a->m_aabb.m_max.q;
    __m128 lower = _mm_max_ps(_mm_sub_ps(aMin, extent), center);
    __m128 upper = _mm_min_ps(_mm_add_ps(aMax, extent), lower);
    __m128 delta = _mm_sub_ps(center, upper);
    __m128 squared = _mm_mul_ps(delta, delta);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55),
                                      _mm_shuffle_ps(squared, squared, 0x00)),
                            _mm_shuffle_ps(squared, squared, 0xAA));
    __m128 thresholdSquared = _mm_mul_ps(threshold, threshold);

    return _mm_ucomile_ss(sum, thresholdSquared);
}
}   // namespace f4m_1415bafb0
