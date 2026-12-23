// src/f4staging/f4blk_141f80000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f86280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f86280 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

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
    // The functor of this instantiation adds nothing: the type is only the tag of the instantiation.
    class EmptyFunctor;
}

// The accessors name how the reference vertices are read: the position as one aligned hkVector4f per
// vertex, the normal as four floats at a byte offset.
struct hclSimdVectorAccessor;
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

// src: PC_PDB_2019 0x141f86280
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    // Q14: the three distances are broadcast after the two vertex loads, and the particle index and its
    // position are read before the position is transformed; this statement order is what gives each value
    // the game's register (positions pointer in r11, index in rcx, matrix columns 0 and 1 in xmm5 and xmm3).
    const hkUint16 refVertex = localConstraint.m_referenceVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)referenceBuffer.m_positions.m_stride * (hkUlong)refVertex);
    hkVector4f meshNormal;
    meshNormal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_normals.m_bufferStart + (int)(referenceBuffer.m_normals.m_stride * refVertex)));
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = direction.dot3(worldNormal);
    position.addMul(direction, penetration);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its alignment
    // with the normal is scaled by the distance the particle ends up at.
    // Q14: the last terms are written on the SIMD registers directly; the SDK wrappers add temporaries that
    // move the copy of the direction made for the dot product.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorrection;
    maxCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, normalDistance.m_real), zero),
                                      worldNormal.m_quad);
    hkVector4f minCorrection;
    minCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_real, minNormalDistance.m_real), zero),
                                      worldNormal.m_quad);

    position.sub(minCorrection);
    position.add(maxCorrection);
    particlePositions[particleIndex] = position;
}
}   // namespace f4m_141f86280
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86630
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f86630 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

// The accessors name how the reference vertices are read: the position as four floats at a byte
// offset, the normal as one aligned hkVector4f per vertex.
struct hclFloatVectorAccessor;
struct hclSimdVectorAccessor;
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

class hclConstraintSet
{
public:
    // The functor of this instantiation keeps the particle's velocity: the previous position is
    // moved with the particle. The type is only the tag of the instantiation.
    class PreserveVelocityFunctor;
};

// Vertex buffer of the reference mesh: elements of fixed size starting at a byte offset.
struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;      // 0x00
    hkUint32 m_numElements;            // 0x08
    hkUint8 m_stride;                  // 0x0C
    hkUint32 m_flags;                  // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;         // 0x00
    hkUint32 m_numElements;            // 0x08
    hkUint8 m_stride;                  // 0x0C
    hkBool m_use16BitsIndices;         // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;       // 0x10
    hclTriangleBuffer m_triangles;     // 0x28
    hclVectorBuffer m_normals;         // 0x38
    hclVectorBuffer m_tangents;        // 0x50
    hclVectorBuffer m_biTangents;      // 0x68
    hkMatrix4f m_worldFromMesh;        // 0x80
    hkMatrix4f m_meshFromWorld;        // 0xC0
    hkUint32 m_currentShadowIndex;     // 0x100
};

template <class PositionAccessor, class NormalAccessor, class OffsetCalc, class VelocityFunctor>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86630
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc,
                          hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;

    // Q14: this statement order is what gives each value the game's register and schedule: the
    // reference vertex first, then the three distances in the order of the structure, and the
    // previous position's velocity read before the direction is formed.
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkMatrix4f& worldFromMesh = referenceBuffer.m_worldFromMesh;

    // Reference vertex in mesh space: four floats at a byte offset (16 bit vertex index times the stride).
    const hkFloat32* positionSource = hkAddByteOffsetConst(
        reinterpret_cast<const hkFloat32*>(positions.m_bufferStart),
        positions.m_stride * (hkUint16)referenceVertex);
    hkVector4f referencePosition;
    referencePosition.m_quad = _mm_loadu_ps(positionSource);

    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkVector4f maxNormalDistance;
    maxNormalDistance.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f minNormalDistance;
    minNormalDistance.setAll(localConstraint.m_minNormalDistance);

    // Reference normal in mesh space: one aligned vector per vertex.
    const hkVector4f referenceNormal = *reinterpret_cast<const hkVector4f*>(
        normals.m_bufferStart + (hkUlong)normals.m_stride * (hkUlong)referenceVertex);

    // Reference vertex in world space.
    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(referencePosition, worldPosition);

    const hkUint16 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f& position = particlePositions[particleIndex];

    // The particle's velocity of this step.
    // Q14: the 1-iteration loop around the velocity is shaped for the bytes: it forms a block
    // boundary before the direction, which keeps the matrix columns where the game has them
    // (column 0 folded into both products, column 1 in a register) and the particle's position,
    // direction and velocity in the game's registers.
    hkVector4f velocity;
    for (int i = 0; i < 1; ++i)
    {
        velocity.setSub(position, particlePrevPositions[particleIndex]);
    }

    // Direction from the reference position to the particle, epsilon so that it is never zero; its
    // approximate length and unit vector (12 bit reciprocal square root, zero when the squared
    // length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();

    // Reference normal in world space.
    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(referenceNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    const hkVector4f& zero = hkVector4f::getZero();
    hkSimdFloat32 correction;
    correction.setSub(maximumDistance, distance);
    correction.mul(constraintStiffness);
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    // Alignment of the direction with the normal.
    const hkSimdFloat32 alignment = direction.dot<3>(worldNormal);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its
    // alignment with the normal is scaled by the distance the particle ends up at.
    // Q14: written on the SIMD registers directly; the SDK wrappers add a temporary that moves the
    // copy of the direction made for the dot product.
    hkVector4f normalDistance;
    normalDistance.m_quad = _mm_add_ps(correction.m_real, distance.m_real);
    normalDistance.mul(alignment);

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    // Q14: the last terms are written on the SIMD registers directly (same reason as above).
    hkVector4f aboveMaximum;
    aboveMaximum.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_quad, normalDistance.m_quad), zero.m_quad),
                                      worldNormal.m_quad);
    hkVector4f belowMinimum;
    belowMinimum.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_quad, minNormalDistance.m_quad), zero.m_quad),
                                     worldNormal.m_quad);

    // The corrected position, and the previous position moved along so that the velocity is kept.
    direction.mul(correction);
    direction.add(position);
    direction.sub(belowMinimum);
    direction.add(aboveMaximum);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace f4m_141f86630
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86a20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f86a20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct NoOffsetCalc;

// src: Related local range constraint specialization and field usage.
class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

namespace hclConstraintSet
{
    class EmptyFunctor;
}

struct hclFloatVectorAccessor;
struct hclSimdVectorAccessor;

// src: Related local range constraint specialization and buffer field usage.
struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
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
    hkUint32 m_currentShadowIndex;
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86a20
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    const hkUint8* normalBase = referenceBuffer.m_normals.m_bufferStart;
    const size_t normalOffset = referenceBuffer.m_normals.m_stride * static_cast<size_t>(referenceVertex);

    const hkUint32 positionOffset = static_cast<hkUint32>(referenceVertex) * referenceBuffer.m_positions.m_stride;
    const hkFloat32* meshPosition = reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_positions.m_bufferStart + static_cast<hkInt32>(positionOffset));
    hkVector4f n;
    n.m_quad = _mm_loadu_ps(meshPosition);

    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    hkVector4f m;
    m.m_quad = *reinterpret_cast<const hkQuadFloat32*>(normalBase + normalOffset);

    hkVector4f transformedPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(n, transformedPosition);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    // Q14: Copy the reference position after obtaining the particle index.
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

    // Q14: Compute the normal limits from the packed distance values directly.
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
}   // namespace f4m_141f86a20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86dd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f86dd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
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
    hkUint32 m_currentShadowIndex;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

struct hclFloatVectorAccessor;
struct NoOffsetCalc;

class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

template <class PositionAccessor, class NormalAccessor, class OffsetCalc, class Functor>
void _executeLocalRangePN(hkVector4f*, hkVector4f*,
    const hclLocalRangeConstraintSet::LocalConstraint&, const hclBuffer&, hkUint16,
    const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f86dd0
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc,
    hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkMatrix4f& worldFromMesh = referenceBuffer.m_worldFromMesh;
    const hkFloat32* positionSource = hkAddByteOffsetConst(
        static_cast<const hkFloat32*>(positions.m_bufferStart), positions.m_stride * referenceVertex);
    const hkFloat32* normalSource = hkAddByteOffsetConst(
        static_cast<const hkFloat32*>(normals.m_bufferStart), normals.m_stride * referenceVertex);

    hkVector4f referencePosition;
    referencePosition.m_quad = _mm_loadu_ps(positionSource);
    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkVector4f minNormalDistance;
    minNormalDistance.setAll(localConstraint.m_minNormalDistance);
    hkVector4f maxNormalDistance;
    maxNormalDistance.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f referenceNormal;
    referenceNormal.m_quad = _mm_loadu_ps(normalSource);

    hkVector4f worldPosition;
    worldFromMesh.transformPosition(referencePosition, worldPosition);

    const hkUint16 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f& position = particlePositions[particleIndex];

    // Q14: 1-iteration loop around velocity capture forms a pre-RA block boundary before direction
    // so col0 folds into the xmm6 hole and pos/dir/vel color into xmm9/xmm10/xmm11.
    hkVector4f velocity;
    for (int i = 0; i < 1; ++i)
    {
        velocity.setSub(position, particlePrevPositions[particleIndex]);
    }

    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    worldFromMesh.transformDirection(referenceNormal, worldNormal);

    const hkVector4f& zero = hkVector4f::getZero();
    hkSimdFloat32 correction;
    correction.setSub(maximumDistance, distance);
    correction.mul(constraintStiffness);
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 alignment = worldNormal.dot<3>(direction);
    // Q14: direct _mm_add_ps preserves movaps xmm0, xmm13; addps xmm0, xmm4 without a convert temporary.
    hkVector4f normalDistance;
    normalDistance.m_quad = _mm_add_ps(correction.m_real, distance.m_real);
    normalDistance.mul(alignment);

    hkVector4f aboveMaximum;
    aboveMaximum.setSub(maxNormalDistance, normalDistance);
    aboveMaximum.setMin(aboveMaximum, zero);
    aboveMaximum.mul(worldNormal);

    hkVector4f belowMinimum;
    belowMinimum.setSub(normalDistance, minNormalDistance);
    belowMinimum.setMin(belowMinimum, zero);
    belowMinimum.mul(worldNormal);

    direction.mul(correction);
    direction.add(position);
    direction.sub(belowMinimum);
    direction.add(aboveMaximum);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace f4m_141f86dd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86fd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f86fd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern hkVector4f DAT_143828470;
extern hkVector4f DAT_143828680;

struct LC_141f86fd0 {
    uint16_t index;
    uint16_t stride;
    float o0;
    float o1;
    float o2;
};

struct RB_141f86fd0 {
    uint8_t pad0[0x10];
    const uint8_t* t1;
    uint8_t pad18[4];
    uint8_t i1;
    uint8_t pad1d[0x1b];
    const uint8_t* t2;
    uint8_t pad40[4];
    uint8_t i2;
    uint8_t pad45[0x3b];
    hkMatrix4f mat;
};

// src: PC_PDB_2019 0x141f86fd0
void FUN_141f86fd0(hkVector4f* positions, hkVector4f* previousPositions, const LC_141f86fd0* lc,
                   const RB_141f86fd0* rb, uint32_t indexOffset, const hkVector4f* stiffness)
{
    int stride = lc->stride;
    const float* s1 = (const float*)(rb->t1 + (int)rb->i1 * stride);
    const float* s2 = (const float*)(rb->t2 + (int)rb->i2 * stride);

    hkVector4f n;
    n.m_quad = _mm_loadu_ps(s1);
    hkVector4f o0;
    o0.setAll(lc->o0);
    hkVector4f o1;
    o1.setAll(lc->o1);
    hkVector4f o2;
    o2.setAll(lc->o2);
    hkVector4f m;
    m.m_quad = _mm_loadu_ps(s2);


    hkVector4f xn;
    xn.setAddMul(rb->mat.getColumn<3>(), rb->mat.getColumn<0>(), n.getComponent<0>());
    const hkMatrix4f* matPtr = &rb->mat;
    xn.addMul(matPtr->getColumn<1>(), n.getComponent<1>());
    xn.addMul(rb->mat.getColumn<2>(), n.getComponent<2>());

    unsigned idx = lc->index;
    hkVector4f pos;
    pos = positions[idx];
    hkVector4f vel;
    vel.setSub(pos, previousPositions[idx]);

    hkVector4f xm;
    xm.setMul(matPtr->getColumn<1>(), m.getComponent<1>());
    xm.addMul(rb->mat.getColumn<0>(), m.getComponent<0>());
    xm.addMul(rb->mat.getColumn<2>(), m.getComponent<2>());

    hkVector4f dir;
    dir.setSub(pos, xn);
    hkSimdFloat32 dot;
    dot = dir.dot<3>(xm);

    hkVector4f projected;
    projected.m_quad = _mm_add_ps(xn.m_quad, _mm_mul_ps(xm.m_quad, dot.m_real));
    hkVector4f delta;
    delta.setSub(pos, projected);
    delta.add(DAT_143828680);
    hkSimdFloat32 len;
    len = delta.fastNormalizeWithLength3();

    hkVector4f a1;
    a1.setSub(o1, dot);
    a1.setMin(a1, DAT_143828470);
    a1.mul(xm);

    hkVector4f a2;
    a2.setAll(dot);
    a2.setSub(a2, o2);
    a2.setMin(a2, DAT_143828470);
    a2.mul(xm);

    hkVector4f result;
    result.setSub(o0, len);
    result.mul(*stiffness);
    result.setMin(result, DAT_143828470);
    result.mul(delta);
    result.add(pos);
    result.sub(a2);
    result.add(a1);
    positions[idx] = result;
    result.sub(vel);
    previousPositions[idx] = result;
}
}   // namespace f4m_141f86fd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
