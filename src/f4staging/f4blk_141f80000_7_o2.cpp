// src/f4staging/f4blk_141f80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f873a0
namespace f4m_141f873a0 {
struct hclBufferRange
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    unsigned long long m_unk20;
};

struct hclBuffer
{
    void* m_vtable;
    unsigned long long m_unk08;
    hclBufferRange m_positions;
    hclBufferRange m_normals;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    void* m_unk78;
    hkTransformf m_worldFromMesh;
};

struct hclLocalRangeConstraintSet
{
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

struct hclConstraintSet
{
    struct EmptyFunctor {};
};

struct NoOffsetCalc {};

struct hclFloatVectorAccessor
{
    const hkUint8* m_data;
    __forceinline hclFloatVectorAccessor(const hclBufferRange& r, int i) : m_data((const hkUint8*)r.m_bufferStart + r.m_stride * i) {}
    __forceinline void get(hkVector4f& v) const
    {
        v.m_quad = _mm_loadu_ps((const float*)m_data);
    }
};

template <typename PositionAccessor, typename NormalAccessor, typename OffsetCalc, typename ConstraintFunctor>
void _executeLocalRangePNCylinder(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f873a0
template <>
void _executeLocalRangePNCylinder<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hkMatrix3f& rotation = referenceBuffer.m_worldFromMesh.getRotation();

    hclFloatVectorAccessor positionAccessor(referenceBuffer.m_positions, referenceVertex);
    hclFloatVectorAccessor normalAccessor(referenceBuffer.m_normals, referenceVertex);

    hkVector4f localPosition; positionAccessor.get(localPosition);

    hkSimdFloat32 maximumDistance; maximumDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    hkVector4f localNormal; normalAccessor.get(localNormal);

    hkSimdFloat32 minNormalDistance; minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    hkVector4f referencePosition;
    {
        hkVector4f b0; b0.setBroadcast<0>(localPosition);
        hkVector4f b1; b1.setBroadcast<1>(localPosition);
        hkVector4f b2; b2.setBroadcast<2>(localPosition);
        referencePosition.setAddMul(referenceBuffer.m_worldFromMesh.getTranslation(), rotation.getColumn<0>(), b0);
        referencePosition.addMul(rotation.getColumn<1>(), b1);
        referencePosition.addMul(rotation.getColumn<2>(), b2);
    }
    const int particleIndex = localConstraint.m_particleIndex;
    const hkVector4f particle = particlePositions[particleIndex];
    hkVector4f referenceNormal; referenceNormal._setRotatedDir(rotation, localNormal);

    hkVector4f delta; delta.setSub(particle, referencePosition);
    const hkSimdFloat32 normalDistance = delta.dot<3>(referenceNormal);

    hkVector4f projected; projected.setAddMul(referencePosition, referenceNormal, normalDistance);
    hkVector4f radial; radial.setSub(particle, projected);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radial.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 radialError; radialError.setMin((maximumDistance - radialDistance) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 minError; minError.setMin(normalDistance - minNormalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 maxError; maxError.setMin(maxNormalDistance - normalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result; result.setAddMul(particle, radial, radialError);
    result.subMul(referenceNormal, minError);
    result.addMul(referenceNormal, maxError);
    particlePositions[particleIndex] = result;
}
}   // namespace f4m_141f873a0

// @f4 0x141f87570
namespace f4m_141f87570 {
// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform).

struct NoOffsetCalc {};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // particle the constraint acts on
        hkUint16 m_referenceVertex;     // vertex of the reference buffer the sphere is centred on
        hkReal m_maximumDistance;       // radius of the sphere
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation preserves the particle's velocity across the constraint
    // correction (velocity = position - prevPosition before, prevPosition = position - velocity after).
    struct PreserveVelocityFunctor {};
}

// The accessor names how the reference vertices are read (aligned hkVector4f per vertex).
struct hclSimdVectorAccessor {};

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

// A cloth buffer: reference vertices at m_positions (+0x10), m_worldFromMesh (+0x80) places them in world space.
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

template <typename taVectorAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87570
template <>
void _executeLocalRangeP<hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    const hkUlong referenceVertex = localConstraint.m_referenceVertex;
    const hkUlong refOffset = referenceVertex * referenceBuffer.m_positions.m_stride;
    const hkVector4f refVertex = *reinterpret_cast<const hkVector4f*>(refOffset + referenceBuffer.m_positions.m_bufferStart);

    // Q14: the particle index and its position are read after the reference vertex statement and the index is
    // kept in a 32 bit local that the stores reuse; this puts the index in rcx with the positions
    // pointer copied to r11, as in the game's code.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePrevPositions[particleIndex]);

    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refVertex, refPos);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, refPos);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength =
        lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 length = invLength * lengthSquared;
    direction.mul(invLength);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 correction = (maxDistance - length) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    position.addMul(correction, direction);
    particlePositions[particleIndex] = position;
    particlePrevPositions[particleIndex].setSub(position, velocity);
}
}   // namespace f4m_141f87570

// @f4 0x141f87660
namespace f4m_141f87660 {
// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform).

struct NoOffsetCalc {};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // particle the constraint acts on
        hkUint16 m_referenceVertex;     // vertex of the reference buffer the sphere is centred on
        hkReal m_maximumDistance;       // radius of the sphere
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation adds nothing: the particle is moved, its previous position is left alone.
    // The type is only the tag of the instantiation.
    struct EmptyFunctor {};
}

// The accessor names how the particle positions are read (one hkVector4f per particle).
struct hclSimdVectorAccessor {};

// A cloth buffer: reference vertices at m_data, m_stride bytes apart, in mesh space; m_transform places them in world space.
class hclBuffer
{
public:
    void* m_owner;
    void* m_buffer;
    const hkUint8* m_data;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkVector4f m_reserved[6];
    hkMatrix4f m_transform;
};

template <typename taVectorAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, hkUint32 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87660
template <>
void _executeLocalRangeP<hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint32 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    const hkUlong referenceVertex = localConstraint.m_referenceVertex;
    const hkUlong refOffset = referenceVertex * referenceBuffer.m_stride;
    const hkVector4f refVertex = *reinterpret_cast<const hkVector4f*>(refOffset + referenceBuffer.m_data);

    // Q14: the particle index and its position are read after the reference vertex statement and the index is
    // kept in a 32 bit local that the store reuses; this is what puts the index in rcx with the positions
    // pointer copied to r10, as in the game's code.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f position = particlePositions[particleIndex];

    hkVector4f refPos; referenceBuffer.m_transform.transformPosition(refVertex, refPos);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, refPos);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength =
        lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 length = invLength * lengthSquared;
    hkVector4f unitDirection;
    unitDirection.setMul(direction, invLength);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 correction = (maxDistance - length) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    particlePositions[particleIndex].addMul(correction, unitDirection);
}
}   // namespace f4m_141f87660

// @f4 0x141f87730
namespace f4m_141f87730 {
// The two constants of the local range constraint: HK_QUADREAL_EPS (added to the direction before it is
// normalised) and HK_QUADREAL_0 (the correction is never a push).
extern "C" const hkQuadReal DAT_143828680;
extern "C" const hkQuadReal DAT_143828470;

struct NoOffsetCalc
{
    hkUint16 m_offset;
};

struct hclLocalRangeConstraintSet
{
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
    // The functor of this instantiation keeps the particle's velocity when the constraint moves it:
    // velocity = position - prevPosition before the correction, prevPosition = position - velocity after it.
    // The bytes show that work written out in the body of _executeLocalRangeP, so the type is only the tag.
    struct PreserveVelocityFunctor {};
}

// The accessor names how the reference buffer is read (float vertices, one hkVector4f per vertex); the read
// itself is hclBuffer::getPosition below.
struct hclFloatVectorAccessor {};

// A cloth buffer: reference vertices at m_data, m_stride bytes apart, in mesh space; m_transform places them in world space.
struct hclBuffer
{
    void* m_owner;
    void* m_buffer;
    const hkUint8* m_data;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkVector4f m_reserved[6];
    hkMatrix4f m_transform;

    // Q14: the reference vertex is read through an inlined member taking the vertex pointer; the pointer itself
    // is formed by the caller (see _executeLocalRangeP), which is what fixes the register of the loaded vertex.
    __forceinline void getPosition(const hkFloat32* referenceVertex, hkVector4f& referencePosition) const
    {
        hkVector4f vertex; vertex.load<4, HK_IO_NATIVE_ALIGNED>(referenceVertex);
        m_transform.transformPosition(vertex, referencePosition);
    }
};

// Q14: the particle's position and its velocity are fetched by two plain inline helpers that the compiler
// inlines late (argument 1 is the particle index, the buffers follow); this is what puts the index in rcx
// and the positions pointer in r11, as in the game's code. They are declared before their use.
inline void fetchLocalRange(hkUint32 particleIndex, hkVector4f* particlePositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                            const hclBuffer& referenceBuffer, hkVector4f* particlePrevPositions, hkVector4f& position)
{
    position = particlePositions[particleIndex];
}

inline void fetchVelocity(int particleIndex, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkVector4f* particlePositions, const hkVector4f& position, hkVector4f& velocity)
{
    velocity.setSub(position, particlePrevPositions[particleIndex]);
}

template <typename taBufferAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, const taOffsetCalc& indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87730
template <>
void _executeLocalRangeP<hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, const NoOffsetCalc& indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkUint16 referenceIndex = localConstraint.m_referenceVertex;
    const hkFloat32* referenceVertex = reinterpret_cast<const hkFloat32*>(referenceBuffer.m_data + referenceIndex * referenceBuffer.m_stride);
    const hkUlong particleIndex = localConstraint.m_particleIndex;
    hkVector4f position; hkVector4f velocity;
    fetchLocalRange(localConstraint.m_particleIndex, particlePositions, localConstraint, referenceBuffer, particlePrevPositions, position);
    fetchVelocity(localConstraint.m_particleIndex, particlePrevPositions, localConstraint, referenceBuffer, particlePositions, position, velocity);
    hkVector4f referencePosition; referenceBuffer.getPosition(referenceVertex, referencePosition);
    hkVector4f direction; direction.setSub(position, referencePosition);
    direction.add(hkVector4f::getConstant(HK_QUADREAL_EPS));
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    direction.mul(invLength);
    const hkSimdFloat32 length = invLength * lengthSquared;
    hkSimdFloat32 correction = maxDistance - length;
    correction = correction * constraintStiffness;
    correction.m_real = _mm_min_ps(correction.m_real, DAT_143828470);
    position.addMul(correction, direction);
    particlePositions[particleIndex] = position;
    particlePrevPositions[particleIndex].setSub(position, velocity);
}
}   // namespace f4m_141f87730

// @f4 0x141f87820
namespace f4m_141f87820 {
// src: PC_PDB_2019
struct hclFloatVectorAccessor;
struct NoOffsetCalc;

class hclConstraintSet
{
public:
    class EmptyFunctor;
};

// src: PC_PDB_2019 for the type, reasoned names for its members.
class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertexIndex;
        float m_maxDistance;
    };
};

// src: RTTI for the type, inferred layout and reasoned names for accessed members.
class hclBuffer : public hkReferencedObject
{
public:
    const char* m_positionData;
    uint32_t m_unknown18;
    uint8_t m_positionStride;
    uint64_t m_unknown20;
    uint64_t m_unknown28;
    uint64_t m_unknown30;
    uint64_t m_unknown38;
    uint64_t m_unknown40;
    uint64_t m_unknown48;
    uint64_t m_unknown50;
    uint64_t m_unknown58;
    uint64_t m_unknown60;
    uint64_t m_unknown68;
    uint64_t m_unknown70;
    uint64_t m_unknown78;
    hkMatrix4f m_transform;
};

template <class VectorAccessor, class IndexOffset, class VelocityFunctor>
void _executeLocalRangeP(hkVector4f*, hkVector4f*,
                         const hclLocalRangeConstraintSet::LocalConstraint&,
                         const hclBuffer&, const IndexOffset&, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f87820
template <>
void _executeLocalRangeP<hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* /*particlePrevPositions*/,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, const NoOffsetCalc& /*indexOffset*/,
    const hkSimdFloat32& constraintStiffness)
{
    const int referenceByteOffset = localConstraint.m_referenceVertexIndex * referenceBuffer.m_positionStride;
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(localConstraint.m_maxDistance);
    hkVector4f referencePosition;
    referencePosition.load<4, HK_IO_NATIVE_ALIGNED>(
        reinterpret_cast<const float*>(referenceBuffer.m_positionData + referenceByteOffset));
    referenceBuffer.m_transform.transformPosition(referencePosition, referencePosition);

    const int particleIndex = localConstraint.m_particleIndex;
    hkVector4f separation;
    separation.setSub(particlePositions[particleIndex], referencePosition);
    separation.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = separation.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 correction = (maxDistance - distance) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    particlePositions[particleIndex].addMul(separation, correction);
}
}   // namespace f4m_141f87820
