// src/f4staging/f4blk_142020000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142027c60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142027c60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape {
  public:
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};
class hclTaperedCapsuleShape : public hclShape {
  public:
    hclTaperedCapsuleShape *createTransformedShape(const hkTransformf &, hclShapeBufferStorage &) const;
    void getClosestPoint4(const hkVector4f *const, const hkVector4f &, const hkUint16 *const, hkVector4f *const,
                          hkVector4f *const, hkVector4f &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, hkUint16, hkVector4f &, hkVector4f &,
                         hkSimdFloat32 &) const;
};
template <class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;
};

class hclCollidable : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape *m_shape;
};
class hclSimClothData : public hkReferencedObject {
  public:
    struct ParticleData {
        float m_mass, m_invMass, m_radius, m_friction;
    };
    char m_simulationInfo[32];
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};
class hclSimClothInstance : public hkReferencedObject {
  public:
    const hclSimClothData *m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious;
};

class hclRegularContactHandler {
  public:
    static __forceinline void solve_142027c60(const hclCollidable &pCollidable, hkVector4f &position,
                                    hkVector4f &previous, hkVector4f surface, const hkVector4f &normal,
                                    const hkSimdFloat32 &radius, float frictionValue,
                                    const hkSimdFloat32 &timestepf) {
        const hkSimdFloat32 friction = hkSimdFloat32::convert(_mm_load1_ps(&frictionValue));
        hkVector4f offset, arm, velocity, corrected, displacement;
        offset.setSub(position, surface);
        const hkSimdFloat32 depth = radius - offset.dot<3>(normal);
        corrected.setAddMul(position, normal, depth);
        arm.setSub(surface, pCollidable.m_transform.getTranslation());
        const hkVector4f &angular = pCollidable.m_angularVelocity;
        velocity.setCross(angular, arm);
        velocity.add(pCollidable.m_linearVelocity);
        displacement.setSub(corrected, previous);
        displacement.subMul(timestepf, velocity);
        displacement.subMul(displacement.dot<3>(normal), normal);
        previous.addMul(friction, displacement);
        position = corrected;
    }
};
template <class Shape, class Handler>
void _collideAndSolveSingleCollidable(const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles,
                                      const hkLocalArray<float> &radii, const hkLocalArray<float> &frictions,
                                      hclSimClothInstance *simClothInstance, float timestepf,
                                      Handler &contactHandler);

template <>
// src: PC_PDB_2019 0x142027c60
void _collideAndSolveSingleCollidable<hclTaperedCapsuleShape, hclRegularContactHandler>(
    const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles, const hkLocalArray<float> &radii,
    const hkLocalArray<float> &frictions, hclSimClothInstance *simClothInstance, float timestepf,
    hclRegularContactHandler &contactHandler) {
    hkSimdFloat32 dt;
    dt.load<1>(&timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclTaperedCapsuleShape *shape =
        static_cast<const hclTaperedCapsuleShape *>(pCollidable->m_shape)
            ->createTransformedShape(pCollidable->m_transform, buffer);
    const hkUint16 *cursor = particles.begin();
    hkVector4f *positions = simClothInstance->m_particlePositions.begin();
    hkVector4f *__restrict previous = simClothInstance->m_particlePositionsPrevious.begin();
    const int numBatches = hkUint16(particles.getSize() / 4);
    for (hkUint16 batch = 0; batch < numBatches; ++batch) {
        hkVector4f particlePositions[4], contactPoints[4], contactNormals[4], signedDistances, particleRadii,
            particleFrictions;
        const hkReal *__restrict radiusValues = &radii[batch * 4];
        particleRadii.load<4>(radiusValues);
        hkVector4f *sources[4];
        const hkUint16 particleIndices[4] = {cursor[0], cursor[1], cursor[2], cursor[3]};
        cursor += 4;
        hkUint16 indices[4];
        for (int lane = 0; lane < 4; ++lane) {
            indices[lane] = particleIndices[lane];
            sources[lane] = &positions[indices[lane]];
        }
        particlePositions[0].load<4>(&(*sources[0])(0));
        particlePositions[1].load<4>(&(*sources[1])(0));
        particlePositions[2].load<4>(&(*sources[2])(0));
        particlePositions[3].load<4>(&(*sources[3])(0));
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints,
                                contactNormals, signedDistances);
        signedDistances.sub(particleRadii);
        const hkVector4fComparison contacts = signedDistances.lessZero();
        const hkReal *frictionValues = &frictions[batch * 4];
        particleFrictions.load<4>(frictionValues);
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_X)) {
            hkVector4f &pos = *sources[0];
            hkVector4f old = previous[indices[0]];
            contactHandler.solve_142027c60(*pCollidable, pos, old, contactPoints[0], contactNormals[0],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(0))), particleFrictions(0),
                                 dt);
            previous[indices[0]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Y)) {
            hkVector4f &pos = *sources[1];
            hkVector4f old = previous[indices[1]];
            contactHandler.solve_142027c60(*pCollidable, pos, old, contactPoints[1], contactNormals[1],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(1))), particleFrictions(1),
                                 dt);
            previous[indices[1]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Z)) {
            hkVector4f &pos = *sources[2];
            hkVector4f old = previous[indices[2]];
            contactHandler.solve_142027c60(*pCollidable, pos, old, contactPoints[2], contactNormals[2],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(2))), particleFrictions(2),
                                 dt);
            previous[indices[2]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_W)) {
            hkVector4f &pos = *sources[3];
            hkVector4f old = previous[indices[3]];
            contactHandler.solve_142027c60(*pCollidable, pos, old, contactPoints[3], contactNormals[3],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(3))), particleFrictions(3),
                                 dt);
            previous[indices[3]] = old;
        }
    }
    const hkUint16 count = hkUint16(particles.getSize());
    const hkUint16 &remaining = count & 3;
    for (hkUint16 i = 0; i < remaining; ++i) {
        const hkUint16 index = *cursor++;
        hkVector4f &position = simClothInstance->m_particlePositions[index];
        hkSimdFloat32 particleRadius = hkSimdFloat32::convert(
            _mm_load1_ps(&simClothInstance->m_simClothData->m_particleDatas[index].m_radius));
        hkVector4f contactPoint, contactNormal;
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(position, particleRadius, index, contactPoint, contactNormal, signedDistance);
        signedDistance.sub(particleRadius);
        if (_mm_comilt_ss(signedDistance.m_real, _mm_setzero_ps())) {
            hkVector4f &oldPosition = simClothInstance->m_particlePositionsPrevious[index];
            hkVector4f old = oldPosition;
            hkVector4f pos = position;
            contactHandler.solve_142027c60(*pCollidable, pos, old, contactPoint, contactNormal, particleRadius,
                                 simClothInstance->m_simClothData->m_particleDatas[index].m_friction, dt);
            position = pos;
            oldPosition = old;
        }
    }
}
}   // namespace f4m_142027c60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
