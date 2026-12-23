// src/f4staging/f4blk_1418f0000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418ffc70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418ffc70 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdWeldingUtil::applyModifiedNormal (0x1418ffc70, 266 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?applyModifiedNormal@hkcdWeldingUtil@@SAXAEBVhkVector4f@@AEBVhkSimdFloat32@@PEIAUhkcdManifold4@@@Z
// signature:  public: static void __cdecl hkcdWeldingUtil::applyModifiedNormal(class hkVector4f const &,class hkSimdFloat32 const &,struct hkcdManifold4 * __restrict)
// params:     hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    _applyModifiedNormal
// lines:      3 statement groups from the dev PDB line table (1.10.155 rva 0x18ffc60, relocations only)
//   +0x00..+0x03 hkcdweldingutil.cpp:22  1 ins
//   +0x04..+0x100 hkcdweldingutil.cpp:23  66 ins  INLINED hkcdWeldingUtil::_applyModifiedNormal (hkcdweldingutil.inl)
//   +0x101..+0x109 hkcdweldingutil.cpp:24  3 ins
//   statement order: 22 23 24
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdWeldingUtil.obj  (module hkcdWeldingUtil.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/welding/hkcdweldingutil.h:21
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdManifold4;
struct hkcdWeldingUtil;
// Havok/geometry/internal/algorithms/welding/hkcdweldingutil.h:21  (size 0x1)
struct hkcdWeldingUtil
{
    static void applyModifiedNormal(hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut);   // the target
};
// havok/source/geometry/internal/types/hkcdmanifold4.h:19  (size 0x80)
struct hkcdManifold4
{
    int m_numPoints;   // 0x0
    float m_minimumDistance;   // 0x4
    hkVector4f m_normal;   // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];   // 0x30
    hkVector4f m_positions[4];   // 0x40
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdWeldingUtil hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdManifold4 hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 128 ? 1 : -1];
typedef char hkl_off1_m_numPoints[offsetof(hkl_t1, m_numPoints) == 0 ? 1 : -1];
typedef char hkl_off1_m_minimumDistance[offsetof(hkl_t1, m_minimumDistance) == 4 ? 1 : -1];
typedef char hkl_off1_m_normal[offsetof(hkl_t1, m_normal) == 16 ? 1 : -1];
typedef char hkl_off1_m_weldNormal[offsetof(hkl_t1, m_weldNormal) == 32 ? 1 : -1];
typedef char hkl_off1_m_distances[offsetof(hkl_t1, m_distances) == 48 ? 1 : -1];
typedef char hkl_off1_m_positions[offsetof(hkl_t1, m_positions) == 64 ? 1 : -1];

void hkcdWeldingUtil::applyModifiedNormal(hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut)
{
	const int numPoints = manifoldBInOut->m_numPoints;
	hkVector4f minDist4; minDist4.setConstant<HK_QUADREAL_MAX>();
	hkVector4f projDirection;
	hkSimdFloat32 product = newNormal.dot<3>(manifoldBInOut->m_normal);
	projDirection.setAddMul(manifoldBInOut->m_normal, newNormal, -product);
	product.setAbs(product);
	if (numPoints > 0)
	{
	hkVector4f* d = (hkVector4f*)manifoldBInOut->m_distances;
	for (int i = 0; i < numPoints; i += 4, d++)
	{
		hkVector4f newDistances;
		newDistances.setAll(radiusA);
		newDistances.add(*d);
		hkVector4f p0 = manifoldBInOut->m_positions[0];
		hkVector4f p1 = manifoldBInOut->m_positions[1];
		p0.addMul(newDistances.getComponent<0>(), projDirection);
		p1.addMul(newDistances.getComponent<1>(), projDirection);
		manifoldBInOut->m_positions[0] = p0;
		manifoldBInOut->m_positions[1] = p1;
		manifoldBInOut->m_positions[2].addMul(newDistances.getComponent<2>(), projDirection);
		manifoldBInOut->m_positions[3].addMul(newDistances.getComponent<3>(), projDirection);
		hkVector4f radiusCorrectedDistance;
		radiusCorrectedDistance.setMul(newDistances, product);
		hkVector4f r4; r4.setAll(radiusA);
		radiusCorrectedDistance.sub(r4);
		minDist4.setMin(minDist4, radiusCorrectedDistance);
		*d = radiusCorrectedDistance;
	}
	}
	minDist4.horizontalMin<4>().store<1>(&manifoldBInOut->m_minimumDistance);
	manifoldBInOut->m_normal = newNormal;
}
}   // namespace f4m_1418ffc70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
