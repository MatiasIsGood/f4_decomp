// src: rebuilt from the listing and PDB layouts (hkaPoseMatchingUtility.cpp is not in the 2014 SDK or projectanarchy_2013; header decls hkaPoseMatchingUtility.h); prelude constant tables bound to the game copies by #define (g_intVectorConstants = DAT_142dcccf0, as HK_MASKTOCMP_F and hkSse_*)
#define HK_MASKTOCMP_F DAT_142dcdfe0
extern "C" __declspec(align(16)) const int DAT_142dcdfe0[16*4];
#define hkVector4Comparison_maskToLastIndex DAT_142dcab90
#define g_intVectorConstants DAT_142dcccf0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?findBestCandidatePoseIndex@hkaPoseMatchingUtility@@QEBAHPEBVhkQsTransformf@@AEAM@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// source: Havok/Animation/Animation/Rig/hkaPoseMatchingUtility.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnimationBinding;
class hkaAnnotationTrack;
class hkaPoseMatchingUtility;
class hkaPoseMatchingUtility
{
public:
	struct CandidatePoseInfo;
	struct CandidatePoseInfo
	{
		hkQuaternionf m_reference;
		const hkaAnimationBinding* m_binding;
		float m_time;
	};
	int findBestCandidatePoseIndex(hkQsTransformf const * poseModelSpace, float & error) const;
private:
	void computeOrientation(hkQsTransformf const * poseModelSpace, hkQuaternionf & frameOut) const;
public:
	hkArray<hkaPoseMatchingUtility::CandidatePoseInfo,hkContainerHeapAllocator> m_candidatePoses;
	hkVector4f m_rotationAxis;
	short m_rootBoneIdx;
	short m_otherBoneIdx;
	short m_anotherBoneIdx;
};

int hkaPoseMatchingUtility::findBestCandidatePoseIndex(const hkQsTransformf* poseModelSpace, float& error) const
{
    hkQuaternionf frame;
    computeOrientation(poseModelSpace, frame);

    const hkVector4f& axis = m_rotationAxis;
    const int k = axis.getIndexOfMaxAbsComponent<3>();
    const int c1 = (1 << k) & 3;
    const hkVector4f unit = hkVector4f::getConstant((hkVectorConstant)(c1 + (int)HK_QUADREAL_1000));

    hkVector4f rotated;
    rotated._setRotatedDir(frame, unit);
    hkVector4f n;
    n.setCross(rotated, axis);
    n.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();

    hkVector4f c0;
    c0.setCross(axis, n);
    hkRotationf rot;
    rot.setCols(c0, axis, n);
    hkQuaternionf axisFrame;
    axisFrame.set(rot);
    hkQuaternionf inv;
    inv.setInverse(axisFrame);
    frame.setMul(inv, frame);

    hkSimdFloat32 bestError = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkIntVector bestIndex;
    bestIndex.splatImmediate32<-1>();
    hkIntVector current;
    current.setZero();
    const hkIntVector inc = hkIntVector::getConstant<HK_QUADINT_1>();
    const __int64 n2 = m_candidatePoses.getSize();
    if (n2 > 0)
    {
        const hkaPoseMatchingUtility::CandidatePoseInfo* p = m_candidatePoses.begin();
        for (__int64 i = 0; i < n2; ++i, ++p)
        {
            const hkVector4f ref = p->m_reference.m_vec;
            const hkSimdFloat32 d = ref.dot<4>(frame.m_vec);
            hkSimdFloat32 a;
            a.setAbs(d);
            const hkSimdFloat32 err = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - a;
            const hkVector4fComparison better = err.less(bestError);
            bestIndex.setSelect(better, current, bestIndex);
            bestError.setSelect(better, err, bestError);
            current.setAddU32(inc, current);
        }
    }
    error = bestError.getReal();
    return bestIndex.getU32<0>();
}
