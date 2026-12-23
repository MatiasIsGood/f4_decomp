// src/f4staging/f4blk_141510000_7_o2_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142dbd2f0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbd2f0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141517420
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141517420 {
// hkcdGskBase::findClosestTriangle  // src: PC_PDB_2019 0x141517420
// Written after the Havok 2014.1.0 SDK: the GSK implementation file is not shipped; the body follows the SDK's own
// compiled hkcdInternal.lib (statement order, calls and variable names of its debug build).
// For the tetrahedron 'tetra' and the point a0 (outside it), finds which of the three faces around the apex tetra[3]
// a0 is closest to, by the squared distances to their planes: returns 3 for the base triangle when a0 is inside its
// prism, -1 when a0 is too close to every face, the face's index when it is clearly the closest, and otherwise asks the
// slower backup search.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F DAT_142dbd2f0   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// src: PDB 1.10.155 (class and member names; the class layout is not needed here); a private stand-in until include/ has
// the class
class hkcdGskBase
{
	protected:

		static int __cdecl findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticOjbects );

		static int __cdecl findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign );
};

// src: PC_PDB_2019 0x1415178b0 (function name)
// @f4-second-body 0x1415178b0
// The backup search the game inlines here, written as its own function; src: Havok 2014.1.0 SDK, hkcdInternal.lib (variable records of hkcdGsk.obj)
__forceinline int __cdecl hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign )
{
	int ip = 1;
	int i = 2;

	int mask = oldDots.greaterEqualZero().getMask();

	for ( int in = 0; in < 3; ip = i, i = in, in++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( in ) & mask ) && ( hkVector4Comparison::getMaskForComponent( ip ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[in], tetra[i] );
			hkVector4 edge1; edge1.setSub( tetra[ip], tetra[i] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[i] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[i] );

			hkSimdReal da0 = diffA0.dot<3>( edge0 );
			hkSimdReal da1 = diffA0.dot<3>( edge1 );

			hkSimdReal dT0 = diffT3.dot<3>( edge0 );
			hkSimdReal dT1 = diffT3.dot<3>( edge1 );

			if ( ( da0 * dT1 ).isLess( da1 * dT0 ) )
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( ip );
			}
			else
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( in );
			}
		}
	}

	if ( mask & hkVector4ComparisonMask::MASK_XYZ ) return hkVector4Comparison_maskToFirstIndex[mask];

	return -1;
}

// src: Havok 2014.1.0 SDK, hkcdInternal.lib (variable records of hkcdGsk.obj)
int __cdecl hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticOjbects )
{
	hkVector4 edge0; edge0.setSub( tetra[2], tetra[1] );
	hkVector4 edge1; edge1.setSub( tetra[0], tetra[2] );
	hkVector4 edge2; edge2.setSub( tetra[1], tetra[0] );

	if ( !assumeStaticOjbects )
	{
		hkVector4 support; support.setCross( edge0, edge1 );
		hkVector4 dots;
		{
			hkVector4 pt0; pt0.setSub( a0, tetra[1] );
			hkVector4 pt1; pt1.setSub( a0, tetra[2] );
			hkVector4 pt2; pt2.setSub( a0, tetra[0] );
			hkVector4 n0; n0.setCross( pt0, edge0 );
			hkVector4 n1; n1.setCross( pt1, edge1 );
			hkVector4 n2; n2.setCross( pt2, edge2 );

			hkVector4Util::dot3_3vs3( n0, support, n1, support, n2, support, dots );
		}
		if ( !dots.allLessZero<3>() )
		{
			return 3;
		}
	}

	hkVector4 ne0; ne0.setSub( tetra[3], tetra[0] );
	hkVector4 ne1; ne1.setSub( tetra[3], tetra[1] );
	hkVector4 ne2; ne2.setSub( tetra[3], tetra[2] );

	hkVector4 normal0; normal0.setCross( edge0, ne1 );
	hkVector4 normal1; normal1.setCross( edge1, ne2 );
	hkVector4 normal2; normal2.setCross( edge2, ne0 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );
	hkVector4 dots; hkVector4Util::dot3_3vs3( normal0, relA, normal1, relA, normal2, relA, dots );
	hkVector4 normalLengths2; hkVector4Util::dot3_3vs3( normal0, normal0, normal1, normal1, normal2, normal2, normalLengths2 );

	hkVector4Comparison isZero = normalLengths2.equalZero();

	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );

	hkVector4 dotsAbs; dotsAbs.setAbs( dots );
	hkVector4 dotsSquared; dotsSquared.setMul( dots, dotsAbs );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	hkSimdReal maxDistanceSquared; maxDistanceSquared.setFromFloat( 0.001f * 0.001f );

	if ( bestDot.isLess( maxDistanceSquared ) )
	{
		return -1;
	}

	hkSimdReal scale; scale.setFromFloat( 1.1f );
	dotsSquared.setComponent( bestIndex, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>() );
	if ( bestDot.isGreater( dotsSquared.horizontalMax<3>() * scale ) )
	{
		return bestIndex;
	}

	hkVector4 dotsInMemory = dots;   // Q14: kept for the SDK's x86 bytes (the game's x64 bytes are the same without it; the PDB and the SDK's variable records list no such local)
	int bestTri = findClosestTriangleBackup( a0, tetra, dotsInMemory, sign );
	return bestTri;
}
}   // namespace f4m_141517420
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
