// src/f4staging/f4blk_141f80000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f871c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f871c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    class EmptyFunctor;
}

struct hclFloatVectorAccessor;

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f871c0
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    const int refVertex = localConstraint.m_referenceVertex;
    const hkFloat32* meshPosition = reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_positions.m_bufferStart + (int)(referenceBuffer.m_positions.m_stride * refVertex));
    const hkFloat32* meshNormal = reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_normals.m_bufferStart + (int)(referenceBuffer.m_normals.m_stride * refVertex));

    hkVector4f n;
    n.m_quad = _mm_loadu_ps(meshPosition);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkVector4f m;
    m.m_quad = _mm_loadu_ps(meshNormal);

    hkVector4f transformedPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(n, transformedPosition);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    // Q14: Copying transformedPosition after reading particleIndex places the folded
    // particlePositions[particleIndex] CSE web in xmm9 and delta in xmm10, matching the original.
    const hkVector4f refPos = transformedPosition;

    hkVector4f delta;
    delta.setSub(particlePositions[particleIndex], refPos);
    delta.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = delta.fastNormalizeWithLength3();

    hkVector4f transformedNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(m, transformedNormal);

    hkSimdFloat32 distanceError;
    distanceError.setMin((maxDistance - length) * constraintStiffness,
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 dotLength = delta.dot3(transformedNormal);

    delta.setAddMul(particlePositions[particleIndex], delta, distanceError);

    // Q14: Direct SSE intrinsics avoid hkSimdFloat32::convert temporaries, keeping newLength
    // in xmm0 (movaps xmm0, xmm12; addps xmm0, xmm4) and the early dot3 copy (movaps xmm1, xmm10).
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(distanceError.m_real, length.m_real);
    const hkSimdFloat32 dotTerm = dotLength * newLength;

    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorr;
    maxCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, dotTerm.m_real), zero),
                                transformedNormal.m_quad);
    hkVector4f minCorr;
    minCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(dotTerm.m_real, minNormalDistance.m_real), zero),
                                transformedNormal.m_quad);

    delta.sub(minCorr);
    delta.add(maxCorr);
    particlePositions[particleIndex] = delta;
}
}   // namespace f4m_141f871c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f878f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f878f0 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};


enum hclConstraintSetType
{
    HCL_CONSTRAINT_SET_TYPE_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject
{
public:
    class EmptyFunctor
    {
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, unsigned int> m_type;
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    enum ShapeType
    {
        SHAPE_STADIUM = 0
    };

    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;
    hkEnum<ShapeType, unsigned int> m_shapeType;
    hkBool m_applyNormalComponent;
};

struct hclFloatVectorAccessor
{
};



extern const __m128 DAT_143828680;
extern const __m128 DAT_143828470;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87820).
static void FUN_141f87820(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(particlePositions[pi].m_quad, x), DAT_143828680);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), DAT_143828470);
    particlePositions[pi].m_quad = _mm_add_ps(_mm_mul_ps(e, d), particlePositions[pi].m_quad);
}

// src: PC_PDB_2019 0x141f878f0
void FUN_141f878f0(
    const hclLocalRangeConstraintSet* self,
    hkVector4f* particlePositions,
    hkVector4f* particlePositionsPrev,
    const hclBuffer& referenceBuffer,
    const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 lrStiffness;
    lrStiffness.m_real = _mm_set1_ps(_mm_cvtss_f32(constraintStiffness.m_real) * self->m_stiffness);

    unsigned short oc = 0;
    for (int i = 0; i < self->m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = self->m_localConstraints[i];
        FUN_141f87820(
            particlePositions,
            particlePositionsPrev,
            lc,
            referenceBuffer,
            oc,
            lrStiffness);
    }
}
}   // namespace f4m_141f878f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87980
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87980 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};


class hclFloatVectorAccessor
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    class PreserveVelocityFunctor
    {
    };

    hkStringPtr m_name;
    hkEnum<int, unsigned int> m_type;
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;

    template<class Accessor, class Functor>
    void _applyCpu_P(hkVector4f*, hkVector4f*, const hclBuffer&, const hkSimdFloat32&) const;
};

extern const __m128 DAT_143828680;
extern const __m128 DAT_143828470;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87730).
static void FUN_141f87730(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 pos = particlePositions[pi].m_quad;
    __m128 vel = _mm_sub_ps(pos, particlePositionsPrev[pi].m_quad);
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(pos, x), DAT_143828680);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), DAT_143828470);
    __m128 np = _mm_add_ps(pos, _mm_mul_ps(e, d));
    particlePositions[pi].m_quad = np;
    particlePositionsPrev[pi].m_quad = _mm_sub_ps(np, vel);
}

// src: PC_PDB_2019 0x141f87980
template<>
void hclLocalRangeConstraintSet::_applyCpu_P<hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness;
    { __m128 t = _mm_mul_ss(constraintStiffness.m_real, _mm_load_ss(&m_stiffness)); lrStiffness.m_real = _mm_shuffle_ps(t, t, 0); }

    unsigned short oc = 0;
    for (int i = 0; i < m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = m_localConstraints[i];
        FUN_141f87730(particlePositions, particlePositionsPrev, lc, referenceBuffer, oc, lrStiffness);
    }
}
}   // namespace f4m_141f87980
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87a20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87a20 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};


enum hclConstraintSetType
{
    HCL_CONSTRAINT_SET_TYPE_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject
{
public:
    class EmptyFunctor
    {
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, unsigned int> m_type;
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    enum ShapeType
    {
        SHAPE_STADIUM = 0
    };

    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;
    hkEnum<ShapeType, unsigned int> m_shapeType;
    hkBool m_applyNormalComponent;
};

struct hclFloatVectorAccessor
{
};



extern const __m128 DAT_143828680;
extern const __m128 DAT_143828470;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87820).
static void FUN_141f87660(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(particlePositions[pi].m_quad, x), DAT_143828680);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), DAT_143828470);
    particlePositions[pi].m_quad = _mm_add_ps(_mm_mul_ps(e, d), particlePositions[pi].m_quad);
}

// src: PC_PDB_2019 0x141f878f0
void FUN_141f87a20(
    const hclLocalRangeConstraintSet* self,
    hkVector4f* particlePositions,
    hkVector4f* particlePositionsPrev,
    const hclBuffer& referenceBuffer,
    const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 lrStiffness;
    lrStiffness.m_real = _mm_set1_ps(_mm_cvtss_f32(constraintStiffness.m_real) * self->m_stiffness);

    unsigned short oc = 0;
    for (int i = 0; i < self->m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = self->m_localConstraints[i];
        FUN_141f87660(
            particlePositions,
            particlePositionsPrev,
            lc,
            referenceBuffer,
            oc,
            lrStiffness);
    }
}
}   // namespace f4m_141f87a20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87ab0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87ab0 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};


class hclSimdVectorAccessor
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    class PreserveVelocityFunctor
    {
    };

    hkStringPtr m_name;
    hkEnum<int, unsigned int> m_type;
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;

    template<class Accessor, class Functor>
    void _applyCpu_P(hkVector4f*, hkVector4f*, const hclBuffer&, const hkSimdFloat32&) const;
};

extern const __m128 DAT_143828680;
extern const __m128 DAT_143828470;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87730).
static void FUN_141f87570(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 pos = particlePositions[pi].m_quad;
    __m128 vel = _mm_sub_ps(pos, particlePositionsPrev[pi].m_quad);
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(pos, x), DAT_143828680);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), DAT_143828470);
    __m128 np = _mm_add_ps(pos, _mm_mul_ps(e, d));
    particlePositions[pi].m_quad = np;
    particlePositionsPrev[pi].m_quad = _mm_sub_ps(np, vel);
}

// src: PC_PDB_2019 0x141f87ab0
template<>
void hclLocalRangeConstraintSet::_applyCpu_P<hclSimdVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness;
    { __m128 t = _mm_mul_ss(constraintStiffness.m_real, _mm_load_ss(&m_stiffness)); lrStiffness.m_real = _mm_shuffle_ps(t, t, 0); }

    unsigned short oc = 0;
    for (int i = 0; i < m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = m_localConstraints[i];
        FUN_141f87570(particlePositions, particlePositionsPrev, lc, referenceBuffer, oc, lrStiffness);
    }
}
}   // namespace f4m_141f87ab0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87b50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87b50 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclFloatVectorAccessor
{
};

struct NoOffsetCalc
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class EmptyFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void FUN_141f871c0(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void FUN_141f873a0(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87b50
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::EmptyFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f871c0(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f873a0(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace f4m_141f87b50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87c30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87c30 {
#define HK_DISABLE_MATH_CONSTRUCTORS





struct hclVectorBuffer

{

    void* m_bufferStart;

    unsigned int m_numElements;

    unsigned char m_stride;

    unsigned int m_flags;

};



struct hclTriangleBuffer

{

    void* m_bufferStart;

    unsigned int m_numElements;

    unsigned char m_stride;

};



class hclBuffer : public hkReferencedObject

{

public:

    hclVectorBuffer m_positions;

    hclTriangleBuffer m_triangles;

    hclVectorBuffer m_normals;

    hclVectorBuffer m_tangents;

    hclVectorBuffer m_biTangents;

    hkMatrix4f m_worldFromMesh;

    hkMatrix4f m_meshFromWorld;

    unsigned int m_currentShadowIndex;

};



struct hclFloatVectorAccessor

{

};



struct NoOffsetCalc

{

};



class hclConstraintSet : public hkReferencedObject

{

public:

    hkStringPtr m_name;

    hkUint32 m_type;



    class PreserveVelocityFunctor

    {

    };

};



class hclLocalRangeConstraintSet : public hclConstraintSet

{

public:

    struct LocalConstraint

    {

        hkUint16 m_particleIndex;

        hkUint16 m_referenceVertex;

        hkFloat32 m_maximumDistance;

        hkFloat32 m_maxNormalDistance;

        hkFloat32 m_minNormalDistance;

    };



    enum ShapeType

    {

        SHAPE_SPHERE = 0,

        SHAPE_CYLINDER = 1

    };



    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;

    unsigned int m_referenceMeshBufferIdx;

    hkFloat32 m_stiffness;

    hkEnum<ShapeType, hkUint32> m_shapeType;

    hkBool m_applyNormalComponent;



private:

    template<class PosAccessor, class PrevAccessor, class Functor>

    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;

};



// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the

// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).

static void FUN_141f86dd0(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)

{

    const int refVertex = localConstraint.m_referenceVertex;

    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));

    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));

    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);

    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);

    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);



    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];

    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);

    hkVector4f diff; diff.setSub(pos, refPos);

    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());

    const hkSimdFloat32 len2 = diff.lengthSquared<3>();

    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);

    diff.mul(invLen);

    const hkSimdFloat32 dist = invLen * len2;

    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;

    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);

    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);

    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    newPos.subMul(refNormal, under);

    newPos.addMul(refNormal, over);

    pos = newPos;

}



static void FUN_141f86fd0(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)

{

    const int refVertex = localConstraint.m_referenceVertex;

    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));

    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);

    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));

    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);

    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];

    const hkVector4f pos = posRef;

    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);

    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);

    hkVector4f diff; diff.setSub(pos, refPos);

    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);

    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);

    radial.sub(refPos);

    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());

    const hkSimdFloat32 len2 = radial.lengthSquared<3>();

    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    radial.mul(invLen);

    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);

    newPos.subMul(refNormal, under);

    newPos.addMul(refNormal, over);

    posRef = newPos;

}





// src: PC_PDB_2019 0x141f87c30

template<>

void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const

{

    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);



    switch (shape)

    {

        case SHAPE_SPHERE:

        {

            for (int i = 0; i < m_localConstraints.getSize(); i++)

            {

                const LocalConstraint& localConstraint = m_localConstraints[i];

                FUN_141f86dd0(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);

            }

            break;

        }

        case SHAPE_CYLINDER:

        {

            for (int i = 0; i < m_localConstraints.getSize(); i++)

            {

                const LocalConstraint& localConstraint = m_localConstraints[i];

                FUN_141f86fd0(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);

            }

            break;

        }

    }

}
}   // namespace f4m_141f87c30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87d10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87d10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclFloatVectorAccessor
{
};

struct NoOffsetCalc
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void FUN_141f86a20(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void FUN_141f86c00(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87d10
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f86a20(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f86c00(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace f4m_141f87d10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87df0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87df0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclFloatVectorAccessor
{
};

struct NoOffsetCalc
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor141f87df0
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void FUN_141f86630(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void FUN_141f86830(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87df0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor141f87df0>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f86630(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f86830(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace f4m_141f87df0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87ed0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87ed0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclFloatVectorAccessor
{
};

struct NoOffsetCalc
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor141f87ed0
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void FUN_141f85ac0(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void FUN_141f85ca0(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87ed0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor141f87ed0>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f85ac0(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f85ca0(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace f4m_141f87ed0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87fb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f87fb0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclFloatVectorAccessor
{
};

struct hclSimdVectorAccessor
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PreserveVelocityFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// _executeLocalRangePN<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the sphere constraint on one particle. The functor keeps the particle's velocity: the previous position moves with
// the new one (prev = prev - pos + newPos, i.e. the old velocity is kept).
static void FUN_141f856c0(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f prev; prev.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)(particlePositionsPrev + localConstraint.m_particleIndex));
    hkVector4f velocity; velocity.setSub(pos, prev);
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
    hkVector4f newPrev; newPrev.setSub(newPos, velocity);
    particlePositionsPrev[localConstraint.m_particleIndex] = newPrev;
}

// _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the cylinder constraint on one particle (the distance is measured from the axis through the reference vertex along
// its normal), with the same velocity preservation as the sphere version.
static void FUN_141f858d0(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f prev; prev.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)(particlePositionsPrev + localConstraint.m_particleIndex));
    hkVector4f velocity; velocity.setSub(pos, prev);
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setAddMul(refPos, refNormal, normalDist);
    radial.setSub(pos, radial);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
    hkVector4f newPrev; newPrev.setSub(newPos, velocity);
    particlePositionsPrev[localConstraint.m_particleIndex] = newPrev;
}

// src: PC_PDB_2019 0x141f87fb0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclSimdVectorAccessor, hclSimdVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                FUN_141f856c0(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                FUN_141f858d0(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace f4m_141f87fb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
