// src/f4staging/f4blk_141fb0000_8_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fb8810
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace f4m_141fb8810 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

class hclSimClothData;
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_constraintId;
    hkUint8 m_type;
};

class hclStandardLinkConstraintSetMx : public hclConstraintSet
{
public:
    struct Batch
    {
        hkReal m_restLengths[16];
        hkReal m_stiffnessesA[16];
        hkReal m_stiffnessesB[16];
        hkUint16 m_particlesA[16];
        hkUint16 m_particlesB[16];
    };
    struct Single
    {
        hkReal m_restLength;
        hkReal m_stiffnessA;
        hkReal m_stiffnessB;
        hkUint16 m_particleA;
        hkUint16 m_particleB;
    };
    hkArray<Batch> m_batches;
    hkArray<Single> m_singles;
};

class hclLandscapeUtil
{
public:
    static void releaseStuckParticles(const hclSimClothInstance* __restrict simClothInstance,
        const hclStandardLinkConstraintSetMx* constraintSet, hkSimdFloat32Parameter stretchFactorSquared,
        hkVector4f* __restrict contactPlanes);
};

extern const hkVector4f DAT_142eaaf40;

// Q14: four links of a batch, as the Mx solvers process them; the parameter order (particlesA, positions,
// particlesB) decides the scheduling and spill slots of the batch loop
inline void findStretchedLinks(const hkUint16* particlesA, const hkVector4f* positions, const hkUint16* particlesB, const hkReal* restLengths, hkSimdFloat32Parameter stretchFactorSquared, hkVector4fComparison& stretchedOut)
{
    const hkVector4f& positionA0 = positions[particlesA[0]]; const hkVector4f& positionB0 = positions[particlesB[0]];
    const hkVector4f& positionA1 = positions[particlesA[1]]; const hkVector4f& positionB1 = positions[particlesB[1]];
    const hkVector4f& positionA2 = positions[particlesA[2]]; const hkVector4f& positionB2 = positions[particlesB[2]];
    const hkVector4f& positionA3 = positions[particlesA[3]]; const hkVector4f& positionB3 = positions[particlesB[3]];
    hkVector4f delta0; delta0.setSub(positionB0, positionA0);
    hkVector4f delta1; delta1.setSub(positionB1, positionA1);
    hkVector4f delta2; delta2.setSub(positionB2, positionA2);
    hkVector4f delta3; delta3.setSub(positionB3, positionA3);
    hkVector4f lengthsSquared;
    hkVector4fUtil::dot3_4vs4(delta0, delta0, delta1, delta1, delta2, delta2, delta3, delta3, lengthsSquared);
    hkVector4f maxLengthsSquared;
    maxLengthsSquared.load<4,HK_IO_NATIVE_ALIGNED>(restLengths);
    maxLengthsSquared.mul(maxLengthsSquared);
    maxLengthsSquared.mul(stretchFactorSquared);
    stretchedOut = lengthsSquared.greater(maxLengthsSquared);
}

// Q14: clears the contact planes of the stretched links among four
inline void releaseLinks(const hkUint16* particlesA, const hkUint16* particlesB,
    hkVector4fComparisonParameter stretched, hkVector4f* contactPlanes)
{
    const int mask = stretched.getMask();
    if (mask)
    {
        if (mask & 1) { contactPlanes[particlesA[0]].setZero(); contactPlanes[particlesB[0]].setZero(); }
        if (mask & 2) { contactPlanes[particlesA[1]].setZero(); contactPlanes[particlesB[1]].setZero(); }
        if (mask & 4) { contactPlanes[particlesA[2]].setZero(); contactPlanes[particlesB[2]].setZero(); }
        if (mask & 8) { contactPlanes[particlesA[3]].setZero(); contactPlanes[particlesB[3]].setZero(); }
    }
}

// src: PC_PDB_2019 0x141fb8810
void hclLandscapeUtil::releaseStuckParticles(const hclSimClothInstance* __restrict simClothInstance,
    const hclStandardLinkConstraintSetMx* constraintSet, hkSimdFloat32Parameter stretchFactorSquared,
    hkVector4f* __restrict contactPlanes)
{
    const hkVector4f* positions = simClothInstance->m_particlePositions.begin();

    const int numBatches = constraintSet->m_batches.getSize();
    const hclStandardLinkConstraintSetMx::Batch* batch = constraintSet->m_batches.begin();
    for (int b = 0; b < numBatches; b++, batch++)
    {
        const hkUint16* particlesB = batch->m_particlesB;
        const hkUint16* particlesA = batch->m_particlesA;
        const hkReal* restLengths = batch->m_restLengths;
        hkVector4fComparison stretched0; findStretchedLinks(particlesA + 0, positions, particlesB + 0, restLengths + 0, stretchFactorSquared, stretched0);
        hkVector4fComparison stretched1; findStretchedLinks(particlesA + 4, positions, particlesB + 4, restLengths + 4, stretchFactorSquared, stretched1);
        hkVector4fComparison stretched2; findStretchedLinks(particlesA + 8, positions, particlesB + 8, restLengths + 8, stretchFactorSquared, stretched2);
        hkVector4fComparison stretched3; findStretchedLinks(particlesA + 12, positions, particlesB + 12, restLengths + 12, stretchFactorSquared, stretched3);
        hkVector4fComparison stretched01; stretched01.setOr(stretched1, stretched0);
        hkVector4fComparison stretched23; stretched23.setOr(stretched3, stretched2);
        hkVector4fComparison anyStretched; anyStretched.setOr(stretched23, stretched01);
        if (anyStretched.anyIsSet())
        {
            releaseLinks(particlesA + 0, particlesB + 0, stretched0, contactPlanes);
            releaseLinks(particlesA + 4, particlesB + 4, stretched1, contactPlanes);
            releaseLinks(particlesA + 8, particlesB + 8, stretched2, contactPlanes);
            releaseLinks(particlesA + 12, particlesB + 12, stretched3, contactPlanes);
        }
    }

    const int numSingles = constraintSet->m_singles.getSize();
    const hclStandardLinkConstraintSetMx::Single* single = constraintSet->m_singles.begin();
    for (int s = 0; s < numSingles; s++, single++)
    {
        // Q14: copy then in-place sub (not setSub) gives the original's vector registers
        hkVector4f delta = positions[single->m_particleB]; delta.sub(positions[single->m_particleA]);
        hkVector4f lengthSquared; lengthSquared.setAll(delta.lengthSquared<3>());
        hkVector4f maxLengthSquared; maxLengthSquared.setAll(single->m_restLength * single->m_restLength);
        maxLengthSquared.mul(stretchFactorSquared);
        const hkVector4fComparison stretched = lengthSquared.greater(maxLengthSquared);
        hkVector4f& planeA = contactPlanes[single->m_particleA];
        hkVector4f& planeB = contactPlanes[single->m_particleB];
        planeA.setSelect(stretched, DAT_142eaaf40, planeA);
        planeB.setSelect(stretched, DAT_142eaaf40, planeB);
    }
}
}   // namespace f4m_141fb8810
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
