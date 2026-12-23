// src/f4staging/f4blk_142010000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142013260
namespace f4m_142013260 {
// src: PC_PDB_2019 0x142013260

namespace hkaDefaultAnimatedReferenceFrame {
struct MotionExtractionOptions {
    const hkQsTransformf* m_referenceFrameTransforms; // +0
    int m_numReferenceFrameTransforms;                // +8
    float m_referenceFrameDuration;                   // +12
    int m_numSamples;                                 // +16
    hkBool m_allowUpDown;                             // +20
    hkBool m_allowFrontBack;                          // +21
    hkBool m_allowRightLeft;                          // +22
    hkBool m_allowTurning;                            // +23
    char pad0[8];                                     // +24
    hkVector4f m_up;                                  // +32
    hkVector4f m_forward;                             // +48
};
}

extern const hkQuadFloat32 DAT_143828650;

class hkaParameterizeAnimationUtil {
public:
    static void project(hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions const& options,
                        hkQsTransformf const& rootMotion,
                        hkQsTransformf& projectionOut);
};

// src: PC_PDB_2019 0x142013260
void hkaParameterizeAnimationUtil::project(
    hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions const& options,
    hkQsTransformf const& rootMotion,
    hkQsTransformf& projectionOut)
{
    const hkVector4f& translation = rootMotion.m_translation;

    hkVector4f upProjection;
    upProjection.setMul(options.m_up, translation.dot<3>(options.m_up));

    hkVector4f cross;
    cross.setCross(options.m_up, options.m_forward);
    hkVector4f crossProjection;
    crossProjection.setMul(cross, translation.dot<3>(cross));

    hkVector4f forwardProjection;
    forwardProjection.setMul(options.m_forward, translation.dot<3>(options.m_forward));

    projectionOut.m_translation.setZero();
    if (options.m_allowFrontBack)
        projectionOut.m_translation.add(forwardProjection);
    if (options.m_allowUpDown)
        projectionOut.m_translation.add(upProjection);
    if (options.m_allowRightLeft)
        projectionOut.m_translation.add(crossProjection);

    if (options.m_allowTurning) {
        hkQuaternionf rest;
        hkSimdFloat32 angle;
        rootMotion.m_rotation.decomposeRestAxis(options.m_up, rest, angle);
        projectionOut.m_rotation.setAxisAngle(options.m_up, angle);
    } else {
        projectionOut.m_rotation.m_vec = DAT_143828650;
    }
}
}   // namespace f4m_142013260

// @f4 0x142013390
namespace f4m_142013390 {
// src: Havok 2014.1 SDK Animation/Animation/Motion/Parameterized/hkaParameterizeAnimationUtil.h:29 (declaration) and Motion/hkaAnimatedReferenceFrame.h:36-42 (virtual order); body rebuilt from the listing and PDB layouts

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& motionOut) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& deltaMotionOut, float cropStartAmount, float cropEndAmount) const = 0;
    virtual float getDuration() const = 0;
};

class hkaParameterizeAnimationUtil
{
public:
    static void computeLinearSpeed(const hkaAnimatedReferenceFrame* referenceFrame, float& linearSpeedOut);
};

void hkaParameterizeAnimationUtil::computeLinearSpeed(const hkaAnimatedReferenceFrame* referenceFrame, float& linearSpeedOut)
{
    hkQsTransformf start;
    referenceFrame->getReferenceFrame(0.0f, start);
    hkQsTransformf end;
    referenceFrame->getReferenceFrame(referenceFrame->getDuration(), end);
    hkVector4f diff;
    diff.setSub(end.m_translation, start.m_translation);
    hkSimdFloat32 speed = diff.length<3>() / hkSimdFloat32::fromFloat(referenceFrame->getDuration());
    linearSpeedOut = speed.getReal();
}
}   // namespace f4m_142013390

// @f4 0x142013490
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_142013490 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& out) const = 0;
    virtual void getDeltaReferenceFrame(float start, float end, int loops, hkQsTransformf& out, float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;
};
class hkaParameterizeAnimationUtil {
public:
    static void computeLinearDirection(const hkaAnimatedReferenceFrame*, const hkVector4f&, const hkVector4f&, float&);
};

// src: PC_PDB_2019 0x142013490
void hkaParameterizeAnimationUtil::computeLinearDirection(const hkaAnimatedReferenceFrame* referenceFrame,
        const hkVector4f& forwardAxis, const hkVector4f& upAxis, float& linearDirectionOut) {
    hkQsTransformf start, end;
    referenceFrame->getReferenceFrame(0.0f, start);
    referenceFrame->getReferenceFrame(referenceFrame->getDuration(), end);
    hkVector4f direction;
    direction.setSub(end.m_translation, start.m_translation);
    direction.normalize<3>();
    hkQuaternionf rotation, rest;
    hkQuaternionUtilImpl<float>::_computeShortestRotation(forwardAxis, direction, rotation);
    hkSimdFloat32 angle;
    rotation.decomposeRestAxis(upAxis, rest, angle);
    linearDirectionOut = angle.getReal();
}
}   // namespace f4m_142013490
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x142013cf0
namespace f4m_142013cf0 {
class hkaParameterizeAnimationUtil {
public:
    static void computeTurnSpeed(float rotationAngleR, float radiusR, float durationR,
                                 float& outLinearSpeed, float& outAngularSpeed);
};

// src: PC_PDB_2019 0x142013cf0
void hkaParameterizeAnimationUtil::computeTurnSpeed(float rotationAngleR, float radiusR,
                                                    float durationR, float& outLinearSpeed,
                                                    float& outAngularSpeed)
{
    hkSimdFloat32 epsilon;
    epsilon.setFromFloat(0.001f);
    hkSimdFloat32 angle;
    angle.setFromFloat(rotationAngleR);
    hkSimdFloat32 absAngle;
    absAngle.setAbs(angle);

    if (absAngle.isGreaterEqual(epsilon)) {
        hkSimdFloat32 radius;
        radius.setFromFloat(radiusR);
        hkSimdFloat32 duration;
        duration.setFromFloat(durationR);
        hkSimdFloat32 reciprocal;
        reciprocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(duration);

        const hkSimdFloat32 linearSpeed = (radius * absAngle) * reciprocal;
        const hkSimdFloat32 angularSpeed = reciprocal * angle;
        angularSpeed.store<1>(&outAngularSpeed);
        linearSpeed.store<1>(&outLinearSpeed);
    } else {
        outAngularSpeed = 0.0f;
        outLinearSpeed = radiusR;
    }
}
}   // namespace f4m_142013cf0
