// src/f4staging/f4blk_141890000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141891260
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141891260 {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct ClosestPointLineSegResult { hkVector4f m_pointOnEdge; };
// src: Havok 2013.2 hkLineSegmentUtil.h:25 (which end of segment B the closest point lies on)
enum ClosestLineSegLineSegResult { CLSLS_POINTA_START = 1, CLSLS_POINTA_END = 2, CLSLS_POINTB_START = 4, CLSLS_POINTB_END = 8 };
// src: Havok 2013.2 hkLineSegmentUtil.cpp closestPointLineSeg
int FUN_141891260(const hkVector4f& A, const hkVector4f& B, const hkVector4f& B2, ClosestPointLineSegResult& result)
{
    hkVector4f d12; d12.setSub(A, B);
    hkVector4f dB; dB.setSub(B2, B);
    hkSimdFloat32 S2 = dB.dot<3>(d12);
    hkSimdFloat32 D2 = dB.dot<3>(dB);
    if (S2.isLessEqualZero())
    {
        result.m_pointOnEdge = B;
        return CLSLS_POINTB_END;
    }
    else
    {
        if (S2 >= D2)
        {
            result.m_pointOnEdge = B2;
            return CLSLS_POINTB_START;
        }
        else
        {
            S2.div(D2);
            result.m_pointOnEdge.setAddMul(B, dB, S2);
            return 0;
        }
    }
}
}   // namespace f4m_141891260
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141891cf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141891cf0 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkPseudoRandomGenerator
{
public:
	hkFloat32 getRandReal01();

	// Q14: __forceinline is the SDK's own HK_FORCE_INLINE on these hkPseudoRandomGenerator.h inlines.
	__forceinline hkFloat32 getRandReal11()
	{
		return getRandReal01() * 2.0f - 1.0f;
	}

	__forceinline void getRandomVector11(hkVector4f& vecOut)
	{
		vecOut(0) = getRandReal11();
		vecOut(1) = getRandReal11();
		vecOut(2) = getRandReal11();
		vecOut(3) = getRandReal11();
	}

	__forceinline void getRandomRotation(hkQuaternionf& rotOut)
	{
		hkVector4f v;
		getRandomVector11(v);
		v.normalize<4>();
		rotOut.m_vec = v;
	}

	void getRandomRotation(hkRotationf& rotOut);

protected:
	hkUint32 m_seed;
	hkUint32 m_current;
};

// src: PC_PDB_2019 0x141891cf0
// Q14: the two sibling blocks reproduce the game's stack-slot sharing between v and q (the original inlines
// getRandomRotation(hkQuaternionf&) here, and q lands in v's slot at [rsp+0x20]); with q declared at function
// scope MSVC 2012 gives q its own slot (frame 0x60 instead of 0x50).
void hkPseudoRandomGenerator::getRandomRotation(hkRotationf& rotOut)
{
	hkVector4f n;
	{
		hkVector4f v;
		getRandomVector11(v);
		v.normalize<4>();
		n = v;
	}
	{
		hkQuaternionf q;
		q.m_vec = n;
		rotOut.set(q);
	}
}
}   // namespace f4m_141891cf0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
