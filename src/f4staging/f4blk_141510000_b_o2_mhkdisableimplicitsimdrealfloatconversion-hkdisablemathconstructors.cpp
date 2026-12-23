// src/f4staging/f4blk_141510000_b_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14151bc20
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14151bc20 {
// hkcdSupportingVertexPoints2  // src: PC_PDB_2019 0x14151bc20
// Written after the Havok 2014.1.0 SDK headers: Geometry/Internal/Algorithms/SupportingVertex/hkcdSupportingVertex.inl
// Finds, four vertices at a time, the vertex of A furthest along directionA and the vertex of B furthest
// along the inverse-rotated negated direction, then combines the four-subvector winners pairwise.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PDB 1.10.155 (class hkcdVertex: public base hkVector4f at 0x0, size 0x10; member names and prototypes below); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
	public:

		const hkcdVertex& operator=( const hkcdVertex& p );

		void assign( const hkVector4f& p ) { m_quad = p.m_quad; }

		int getId() const;
};

// src: PC_PDB_2019 0x14151bc20
void hkcdSupportingVertexPoints2(
	const hkcdVertex* __restrict fvA, int numVerticesA,
	const hkcdVertex* __restrict fvB, int numVerticesB,
	const hkVector4f& directionA, const hkTransformf& aTb,
	hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut,
	hkVector4f* __restrict vertexBinAOut )
{
	hkVector4f negDir; negDir.setNeg<4>(directionA);
	hkVector4f directionB; directionB._setRotatedInverseDir( aTb.getRotation(), negDir );

	hkMxVectorf<4> bestVertA; bestVertA.moveLoad( fvA );
	hkMxVectorf<4> bestVertB; bestVertB.moveLoad( fvB );

	hkMxSinglef<4> directionAVec; directionAVec.setVector(directionA);
	hkMxSinglef<4> directionBVec; directionBVec.setVector(directionB);

	hkMxRealf<4> bestDotA; bestDotA.setDot<3>( directionAVec, bestVertA );
	hkMxRealf<4> bestDotB; bestDotB.setDot<3>( directionBVec, bestVertB );

	fvA += 4;
	fvB += 4;

	int a = numVerticesA-4;
	int b = numVerticesB-4;

	int maxNum = hkMath::min2( a, b );

	while ( maxNum > 0 )
	{
		hkMxVectorf<4> vertA; vertA.moveLoad(fvA);
		hkMxVectorf<4> vertB; vertB.moveLoad(fvB);

		hkMxRealf<4> dotA; dotA.setDot<3>( directionAVec, vertA );
		hkMxRealf<4> dotB; dotB.setDot<3>( directionBVec, vertB );

		hkMxVectorf<4> broadcastBestDotA; broadcastBestDotA.setBroadcast(bestDotA); // Q14: bestDotA broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxVectorf<4> broadcastBestDotB; broadcastBestDotB.setBroadcast(bestDotB); // Q14: bestDotB broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)

		hkMxMaskf<4> greaterMaskA; dotA.greater( broadcastBestDotA, greaterMaskA ); // Q14: the lanes of dotA greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxMaskf<4> greaterMaskB; dotB.greater( broadcastBestDotB, greaterMaskB ); // Q14: the lanes of dotB greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)

		bestDotA.setSelect( greaterMaskA, dotA, bestDotA );
		bestVertA.setSelect( greaterMaskA, vertA, bestVertA );
		bestDotB.setSelect( greaterMaskB, dotB, bestDotB );
		bestVertB.setSelect( greaterMaskB, vertB, bestVertB );

		fvA += 4;
		fvB += 4;
		a -= 4;
		b -= 4;
		maxNum -= 4;
	}

	while( a > 0 )
	{
		hkMxVectorf<4> vertA; vertA.moveLoad(fvA);
		hkMxRealf<4> dotA; dotA.setDot<3>( directionAVec, vertA );
		hkMxVectorf<4> broadcastBestDotA; broadcastBestDotA.setBroadcast(bestDotA); // Q14: bestDotA broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxMaskf<4> greaterMaskA; dotA.greater( broadcastBestDotA, greaterMaskA ); // Q14: the lanes of dotA greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)

		bestDotA.setSelect( greaterMaskA, dotA, bestDotA );
		bestVertA.setSelect( greaterMaskA, vertA, bestVertA );

		fvA += 4;
		a -= 4;
	}

	while( b > 0 )
	{
		hkMxVectorf<4> vertB; vertB.moveLoad(fvB);
		hkMxRealf<4> dotB; dotB.setDot<3>( directionBVec, vertB );
		hkMxVectorf<4> broadcastBestDotB; broadcastBestDotB.setBroadcast(bestDotB); // Q14: bestDotB broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxMaskf<4> greaterMaskB; dotB.greater( broadcastBestDotB, greaterMaskB ); // Q14: the lanes of dotB greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		bestDotB.setSelect( greaterMaskB, dotB, bestDotB );
		bestVertB.setSelect( greaterMaskB, vertB, bestVertB );

		fvB += 4;
		b -= 4;
	}

	hkVector4f bestA;
	{
		hkVector4fComparison cmp1gt0 = bestDotA.getReal<1>().greater( bestDotA.getReal<0>() );
		hkVector4fComparison cmp3gt2 = bestDotA.getReal<3>().greater( bestDotA.getReal<2>() );

		hkSimdFloat32 bestDotA01; bestDotA01.setSelect( cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>() );
		hkVector4f bestVertA01; bestVertA01.setSelect( cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>() );
		hkSimdFloat32 bestDotA23; bestDotA23.setSelect( cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>() );
		hkVector4f bestVertA23; bestVertA23.setSelect( cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>() );

		hkVector4fComparison a01GTa23 = bestDotA01.greater(bestDotA23);
		bestA.setSelect( a01GTa23, bestVertA01, bestVertA23 );
	}
	hkVector4f bestB;
	{
		hkVector4fComparison cmp1gt0 = bestDotB.getReal<1>().greater( bestDotB.getReal<0>() );
		hkVector4fComparison cmp3gt2 = bestDotB.getReal<3>().greater( bestDotB.getReal<2>() );

		hkSimdFloat32 bestDotB01; bestDotB01.setSelect( cmp1gt0, bestDotB.getReal<1>(), bestDotB.getReal<0>() );
		hkVector4f bestVertB01; bestVertB01.setSelect( cmp1gt0, bestVertB.getVector<1>(), bestVertB.getVector<0>() );
		hkSimdFloat32 bestDotB23; bestDotB23.setSelect( cmp3gt2, bestDotB.getReal<3>(), bestDotB.getReal<2>() );
		hkVector4f bestVertB23; bestVertB23.setSelect( cmp3gt2, bestVertB.getVector<3>(), bestVertB.getVector<2>() );

		hkVector4fComparison b01GTb23 = bestDotB01.greater(bestDotB23);
		bestB.setSelect( b01GTb23, bestVertB01, bestVertB23 );
	}

	vertexBinAOut->_setTransformedPos(aTb, bestB);
	vertexAinAOut->assign( bestA );
	vertexBinBOut->assign( bestB );
}
}   // namespace f4m_14151bc20
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
