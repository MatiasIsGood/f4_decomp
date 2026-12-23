// src/f4staging/f4blk_141f90000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9f2c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9f2c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    struct MotionExtractionOptions
    {
        const hkQsTransformf* m_referenceFrameTransforms;
        int m_numReferenceFrameTransforms;
        float m_referenceFrameDuration;
        int m_numSamples;
        hkBool m_allowUpDown;
        hkBool m_allowFrontBack;
        hkBool m_allowRightLeft;
        hkBool m_allowTurning;
        hkVector4f m_up;
        hkVector4f m_forward;
    };

    static void project(const MotionExtractionOptions& options, const hkQsTransformf& transform, const hkVector4f& previousProjection, hkVector4f& projectionOut);

    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_referenceFrameSamples;
};

// src: PC_PDB_2019 0x141f9f2c0
void hkaDefaultAnimatedReferenceFrame::project(const MotionExtractionOptions& options, const hkQsTransformf& transform, const hkVector4f& previousProjection, hkVector4f& projectionOut)
{
    const hkVector4f& forward = options.m_forward;
    const hkVector4f& up = options.m_up;
    const hkVector4f& pos = transform.getTranslation();

    hkVector4f upComponent;
    upComponent.setMul(pos.dot<3>(up), up);

    hkVector4f right;
    right.setCross(up, forward);

    hkVector4f rightComponent;
    rightComponent.setMul(pos.dot<3>(right), right);

    hkVector4f forwardComponent;
    forwardComponent.setMul(pos.dot<3>(forward), forward);

    projectionOut.setZero();

    if (options.m_allowFrontBack)
    {
        projectionOut.add(forwardComponent);
    }
    if (options.m_allowUpDown)
    {
        projectionOut.add(upComponent);
    }
    if (options.m_allowRightLeft)
    {
        projectionOut.add(rightComponent);
    }

    if (options.m_allowTurning)
    {
        hkQuaternionf rest;
        hkSimdFloat32 angle;
        transform.m_rotation.decomposeRestAxis(options.m_up, rest, angle);

        hkSimdFloat32 prevAngle = previousProjection.getComponent<3>();
        if (angle.isOk())
        {
            const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
            const hkSimdFloat32 twoPi = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
            while ((angle - prevAngle) > pi)
            {
                angle = angle - twoPi;
            }
            while ((angle - prevAngle) < -pi)
            {
                angle = angle + twoPi;
            }
        }
        projectionOut.setComponent<3>(angle);
    }
    else
    {
        projectionOut.zeroComponent<3>();
    }
}
}   // namespace f4m_141f9f2c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9fb00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f9fb00 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
// src: PC_PDB_2019 0x141f9fb00
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Motion/Parameterized/hkaDirectionalReferenceFrame.h
// (declaration only; the SDK has no body). Length via hkVector4f::length3 from the shared prelude.
// ref: Ghidra decompile of the Havok 2014 prebuilt hkaAnimation (release), used for logic only.

class hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame();
    virtual hkReal getDistanceCovered() const = 0;

protected:
    unsigned char m_base[88];
};

class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual hkReal getDistanceCovered() const;

public:
    hkVector4f m_movementDir;
};

hkReal hkaDirectionalReferenceFrame::getDistanceCovered() const
{
    hkSimdFloat32 l = m_movementDir.length3();
    return _mm_cvtss_f32(_mm_add_ps(l.m_real, g_vectorfConstants[HK_QUADREAL_1]));
}
}   // namespace f4m_141f9fb00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
