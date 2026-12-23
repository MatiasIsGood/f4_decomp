// src/f4staging/f4blk_142010000_3_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142013880
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_142013880 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& motionOut) const = 0;
    virtual void getDeltaReferenceFrame(float start, float end, int loops, hkQsTransformf& delta, float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;
};

template<class T> class hkLocalBuffer {
public:
    __forceinline hkLocalBuffer(int count) : data(hkAllocateStack<T>(count)), size(count) {}
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(data, size); }
    T* data;
    int size;
};

// @f4-second-body 0x142014140
void FUN_142014140(const hkVector4f& pointIn, const hkVector4f& center, float radius, hkVector4f& pointOut)
{
    pointOut.setSub(pointIn, center);
    pointOut.normalize<3>();
    pointOut.mul(hkSimdFloat32::fromFloat(radius));
    pointOut.add(center);
}

class hkaParameterizeAnimationUtil {
protected:
    static hkResult fitCircle(const hkVector4f* points, int numPoints, const hkVector4f& sideAxis,
                              const hkVector4f& forwardAxis, hkVector4f& centerOut, float& radiusOut);
public:
    static hkBool computeTurnParameters(const hkaAnimatedReferenceFrame* motion, float step, const hkVector4f& side,
                                        const hkVector4f& forward, const hkVector4f& up, float& angleOut,
                                        float& radiusOut, hkVector4f& directionOut);
};

// src: shared symbol map, 0x142013880
hkBool hkaParameterizeAnimationUtil::computeTurnParameters(const hkaAnimatedReferenceFrame* motion, float step,
    const hkVector4f& side, const hkVector4f& forward, const hkVector4f& up, float& angleOut, float& radiusOut,
    hkVector4f& directionOut)
{
    int numPoints = static_cast<int>(motion->getDuration() / step);
    hkLocalBuffer<hkVector4f> points(numPoints);
    for (int i = 0; i < numPoints; ++i) {
        hkQsTransformf frame;
        motion->getReferenceFrame(i * step, frame);
        points.data[i] = frame.m_translation;
    }
    hkSimdFloat32 length;
    {
        hkVector4f center;
        center.setZero();
        if (fitCircle(points.data, numPoints, side, forward, center, radiusOut) == HK_FAILURE)
            return false;

        directionOut.setNormalizedEnsureUnitLength<3>(center);
        length.setZero();
        float radius = radiusOut;
        hkVector4f previous;
        FUN_142014140(points.data[0], center, radius, previous);
        for (int i = 1; i < numPoints; ++i) {
            hkVector4f point;
            FUN_142014140(points.data[i], center, radius, point);
            hkVector4f delta;
            delta.setSub(point, previous);
            length.add(delta.length<3>());
            previous = point;
        }
    }
    hkSimdFloat32 sum, previousAngle;
    sum.setZero();
    previousAngle.setZero();
    for (int i = 0; i < numPoints; ++i) {
        hkQsTransformf frame;
        motion->getReferenceFrame(i * step, frame);
        hkQuaternionf rest;
        hkSimdFloat32 angle;
        frame.m_rotation.decomposeRestAxis(up, rest, angle);
        const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
        const hkSimdFloat32 turn = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
        while ((angle - previousAngle).isGreater(pi))
            angle.sub(turn);
        while ((angle - previousAngle).isLess(-pi))
            angle.add(turn);
        sum.add(angle);
        previousAngle = angle;
    }
    hkSimdFloat32 sign;
    sign.setFlipSign(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), sum.lessEqualZero());
    angleOut = ((length / hkSimdFloat32::fromFloat(radiusOut)) * sign).getReal();
    return true;
}
}   // namespace f4m_142013880
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
