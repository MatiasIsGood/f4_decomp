// src/f4staging/f4blk_141500000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14150e7d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14150e7d0 {
// hkcdGskBase::_checkTriangleBoundaries<1>  // src: PC_PDB_2019 0x14150e7d0
// Written after the Havok 2014.1.0 SDK: hkcdgskimpl.inl is not shipped, so the body follows the SDK's compiled
// hkcdInternal.lib (its debug build's line order and calls).
// Tests the point a against the three edges of triangle b: returns the mask of the edges a lies outside of and keeps the
// three edge dots. With the orientation check on, it also gives the triangle's normal in supportOut, and a point inside
// all three edges but behind the triangle flips the normal and swaps the first two vertices.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdVertex.h; a private stand-in until include/ has the class
class hkcdVertex : public hkVector4
{
	public:

		__forceinline const hkcdVertex& operator=( const hkcdVertex& p ) { assign(p); return *this; }

			/// Overwrite self with an hkVector4
		__forceinline void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }

			/// Extract the 16 bit id from the .w component.
		__forceinline int getId() const { return getInt16W(); }
};

// src: PC_PDB_2019 0x14150e7d0 (class hkcdGskBase: its layout and the members this function uses); a private stand-in
// until include/ has the class
class hkcdGskBase
{
	protected:

		template <int CHECK_ORIENTATION>
		int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut );

		hkVector4 m_checkTriangleDots;   // src: PC_PDB_2019 0x14150e7d0
		uint8_t unknown010[0x10];
		hkcdVertex m_verticesA[4];   // src: PC_PDB_2019 0x14150e7d0
		hkcdVertex m_verticesBinA[4];   // src: PC_PDB_2019 0x14150e7d0
		uint8_t unknown0A0[0x20];
};

// src: PC_PDB_2019 0x14150e7d0 (parameter and local names)
template <int CHECK_ORIENTATION>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut )
{
	hkVector4 edge0; edge0.setSub( b[2], b[1] );
	hkVector4 edge1; edge1.setSub( b[0], b[2] );
	hkVector4 edge2; edge2.setSub( b[1], b[0] );

	hkVector4 support; support.setCross( edge0, edge1 );

	hkVector4 dots;
	{
		hkVector4 pt0; pt0.setSub( a, b[1] );
		hkVector4 pt1; pt1.setSub( a, b[2] );
		hkVector4 pt2; pt2.setSub( a, b[0] );
		hkVector4 a0; a0.setCross( pt0, edge0 );
		hkVector4 a1; a1.setCross( pt1, edge1 );
		hkVector4 a2; a2.setCross( pt2, edge2 );

		hkVector4Util::dot3_3vs3( a0, support, a1, support, a2, support, dots );
	}

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();

	if ( CHECK_ORIENTATION )
	{
		hkVector4 pt0; pt0.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( support.dot<3>( pt0 ).isLessZero() )
			{
				support.setNeg<4>( support );
				hkMath::swapAligned( b[0], b[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*supportOut = support;
	}

	m_checkTriangleDots = dots;
	return mask;
}

template int hkcdGskBase::_checkTriangleBoundaries<1>( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut );
}   // namespace f4m_14150e7d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
