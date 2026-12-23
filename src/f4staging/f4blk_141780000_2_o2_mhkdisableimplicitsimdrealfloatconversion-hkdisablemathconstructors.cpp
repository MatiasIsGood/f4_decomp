// src/f4staging/f4blk_141780000_2_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141782280
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141782280 {
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS

// The class and parameters come from the PDB. The local names are ours.
class hknpConvexShapeUtil
{
public:
    static void getSupportingVertices2(
        const hkVector4f* fvA, int numA, const hkVector4f* fvB, int numB,
        const hkVector4f& directionA, const hkVector4f& directionB,
        hkVector4f* bestAOut, hkVector4f* bestBOut);
};

// src: PC_PDB_2019 0x141782280
void hknpConvexShapeUtil::getSupportingVertices2(
        const hkVector4f* fvA, int numA, const hkVector4f* fvB, int numB,
        const hkVector4f& directionA, const hkVector4f& directionB,
        hkVector4f* bestAOut, hkVector4f* bestBOut)
{
    // Q14: Load A before B here and load both groups before projecting in the paired loop.
    hkMxVectorf<4> bestA;
    bestA.moveLoad(fvA);
    hkMxVectorf<4> bestB;
    bestB.moveLoad(fvB);
    hkMxSinglef<4> axisA;
    axisA.setVector(directionA);
    hkMxSinglef<4> axisB;
    axisB.setVector(directionB);
    hkMxRealf<4> bestDotsA;
    bestDotsA.setDot<3>(axisA, bestA);
    hkMxRealf<4> bestDotsB;
    bestDotsB.setDot<3>(axisB, bestB);

    // Q14: Count down the input sizes and take their minimum directly.
    numA -= 4;
    numB -= 4;
    fvA += 4;
    fvB += 4;

    for (int remainingCommon = numA < numB ? numA : numB; remainingCommon > 0; remainingCommon -= 4)
    {
        hkMxVectorf<4> verticesA;
        verticesA.moveLoad(fvA);
        hkMxVectorf<4> verticesB;
        verticesB.moveLoad(fvB);
        hkMxRealf<4> dotsA;
        dotsA.setDot<3>(axisA, verticesA);
        hkMxRealf<4> dotsB;
        dotsB.setDot<3>(axisB, verticesB);

        // Q14: In all three loops, broadcast the winning dots and update the vertices in place.
        hkMxVectorf<4> broadcastA;
        broadcastA.setBroadcast(bestDotsA);
        hkMxMaskf<4> closerA;
        dotsA.greater(broadcastA, closerA);
        hkMxVectorf<4> broadcastB;
        broadcastB.setBroadcast(bestDotsB);
        hkMxMaskf<4> closerB;
        dotsB.greater(broadcastB, closerB);

        bestDotsA.setSelect(closerA, dotsA, bestDotsA);
        bestA.setSelect(closerA, verticesA, bestA);
        bestDotsB.setSelect(closerB, dotsB, bestDotsB);
        bestB.setSelect(closerB, verticesB, bestB);
        fvA += 4;
        fvB += 4;
        numA -= 4;
        numB -= 4;
    }

    for (; numA > 0; numA -= 4)
    {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvA);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisA, vertices);
        hkMxVectorf<4> broadcastA;
        broadcastA.setBroadcast(bestDotsA);
        hkMxMaskf<4> closer;
        dots.greater(broadcastA, closer);
        bestDotsA.setSelect(closer, dots, bestDotsA);
        bestA.setSelect(closer, vertices, bestA);
        fvA += 4;
    }

    for (; numB > 0; numB -= 4)
    {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvB);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisB, vertices);
        hkMxVectorf<4> broadcastB;
        broadcastB.setBroadcast(bestDotsB);
        hkMxMaskf<4> closer;
        dots.greater(broadcastB, closer);
        bestDotsB.setSelect(closer, dots, bestDotsB);
        bestB.setSelect(closer, vertices, bestB);
        fvB += 4;
    }

    // Q14: Keep the pair masks and winners in locals and store both final results together.
    // On a tie the lower lane wins each pair, then the second pair wins.
    hkVector4 bestSelectA;
    {
        hkVector4Comparison cmp1gt0 = bestDotsA.getReal<1>().greater(bestDotsA.getReal<0>());
        hkVector4Comparison cmp3gt2 = bestDotsA.getReal<3>().greater(bestDotsA.getReal<2>());

        hkSimdReal bestDotA01;
        bestDotA01.setSelect(cmp1gt0, bestDotsA.getReal<1>(), bestDotsA.getReal<0>());
        hkVector4 bestVertA01;
        bestVertA01.setSelect(cmp1gt0, bestA.getVector<1>(), bestA.getVector<0>());
        hkSimdReal bestDotA23;
        bestDotA23.setSelect(cmp3gt2, bestDotsA.getReal<3>(), bestDotsA.getReal<2>());
        hkVector4 bestVertA23;
        bestVertA23.setSelect(cmp3gt2, bestA.getVector<3>(), bestA.getVector<2>());

        hkVector4Comparison a01GTa23 = bestDotA01.greater(bestDotA23);
        bestSelectA.setSelect(a01GTa23, bestVertA01, bestVertA23);
    }

    hkVector4 bestSelectB;
    {
        hkVector4Comparison cmp1gt0 = bestDotsB.getReal<1>().greater(bestDotsB.getReal<0>());
        hkVector4Comparison cmp3gt2 = bestDotsB.getReal<3>().greater(bestDotsB.getReal<2>());

        hkSimdReal bestDotB01;
        bestDotB01.setSelect(cmp1gt0, bestDotsB.getReal<1>(), bestDotsB.getReal<0>());
        hkVector4 bestVertB01;
        bestVertB01.setSelect(cmp1gt0, bestB.getVector<1>(), bestB.getVector<0>());
        hkSimdReal bestDotB23;
        bestDotB23.setSelect(cmp3gt2, bestDotsB.getReal<3>(), bestDotsB.getReal<2>());
        hkVector4 bestVertB23;
        bestVertB23.setSelect(cmp3gt2, bestB.getVector<3>(), bestB.getVector<2>());

        hkVector4Comparison b01GTb23 = bestDotB01.greater(bestDotB23);
        bestSelectB.setSelect(b01GTb23, bestVertB01, bestVertB23);
    }

    *bestAOut = bestSelectA;
    *bestBOut = bestSelectB;
}
}   // namespace f4m_141782280
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
