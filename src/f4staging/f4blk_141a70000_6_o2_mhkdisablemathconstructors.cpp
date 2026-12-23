// src/f4staging/f4blk_141a70000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a76650
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141a76650 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?clipVector@?A0xaba01f8b@hknpRagdollKeyFrameHierarchyUtility@@YAXAEBVhkSimdFloat32@@AEAVhkVector4f@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/PhysicsBridge/hkaPhysicsBridge.h -Gd -TP
// source: Havok/Animation/PhysicsBridge/Ragdoll/Controller/KeyFrameHierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
namespace hknpRagdollKeyFrameHierarchyUtility
{
namespace
{
void clipVector(const hkSimdFloat32& maxLen, hkVector4f& vec)
{
	hkSimdFloat32 lenSq = vec.lengthSquared<3>();
	if (lenSq.isGreater(maxLen * maxLen))
	{
		hkSimdFloat32 inv = lenSq.sqrtInverse();
		vec.mul(inv * maxLen);
	}
}
}
}
}   // namespace f4m_141a76650
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
