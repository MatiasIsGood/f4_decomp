// src/f4staging/f4blk_141770000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x141771c80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141771c80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpMotionProperties
{
public:
    enum FlagsEnum
    {
        NEVER_REBUILD_MASS_PROPERTIES = 2
    };

    unsigned int m_isExclusive;
    hkFlags<FlagsEnum, unsigned int> m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    float m_maxLinearSpeed;
    float m_maxAngularSpeed;
    float m_linearDamping;
    float m_angularDamping;
    float m_solverStabilizationSpeedThreshold;
    float m_solverStabilizationSpeedReduction;
    float m_maxDistSqrd;
    float m_maxRotSqrd;
    float m_invBlockSize;
    short m_pathingUpperThreshold;
    short m_pathingLowerThreshold;
    unsigned char m_numDeactivationFrequencyPasses;
    unsigned char m_deactivationVelocityScaleSquare;
    unsigned char m_minimumPathingVelocityScaleSquare;
    unsigned char m_spikingVelocityScaleThresholdSquared;
    unsigned char m_minimumSpikingVelocityScaleSquared;
};

struct hknpDeactivationState
{
    int checkMotionForDeactivation(hknpMotion& motion, hknpMotionProperties const* allMotionProperties, hkVector4f const& prevLinearVelocity);

    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};

// Packs a position into 10:10:10 bits, written through an out-reference
static inline void packPosition(hkVector4fParameter position, hkSimdFloat32Parameter invBlockSize, hkUint32& packedOut)
{
    static __declspec(align(16)) const hkUint32 mask0x3ff[4] = { 0x3ff, 0x3ff, 0x3ff, 0x3ff };
    hkVector4f p = position;
    p.zeroComponent<3>();
    hkSimdFloat32 scale; scale.setMul(hkSimdFloat32::fromFloat(1024.0f), invBlockSize);
    hkVector4f q; q.setMul(p, scale);
    hkIntVector mask; mask.load<4>(mask0x3ff);
    hkIntVector i; i.setConvertF32toS32(q);
    i.setAnd(i, mask);
    hkIntVector y; y.setShiftLeft32<10>(i);
    y.setPermutation<hkVectorPermutation::YZWX>(y);
    hkIntVector r; r.setOr(y, i);
    hkIntVector z; z.setShiftLeft32<20>(i);
    z.setPermutation<hkVectorPermutation::ZWXY>(z);
    r.setOr(r, z);
    r.store<1>(&packedOut);
}

// Unpacks a 10:10:10 position
static inline void unpackPosition(const hkUint32& packed, hkSimdFloat32Parameter invBlockSize, hkVector4f& positionOut)
{
    static __declspec(align(16)) const hkUint32 mask0x3ff[4] = { 0x3ff, 0x3ff, 0x3ff, 0x3ff };
    hkSimdFloat32 scale; scale.setDiv(hkSimdFloat32::fromFloat(1.0f / 1024.0f), invBlockSize);
    hkIntVector p; p.load<1>(&packed);
    const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(mask0x3ff);
    hkIntVector x; x.setAnd(p, mask);
    hkIntVector z; z.setShiftRight32<20>(p); z.setAnd(z, mask);
    hkIntVector y; y.setShiftRight32<10>(p); y.setAnd(y, mask);
    x.setMergeHead32(x, z);
    x.setMergeHead32(x, y);
    x.convertS32ToF32(positionOut);
    positionOut.mul(scale);
}

// Rounds a position to the packed grid
static inline void quantizePosition(hkVector4fParameter position, hkSimdFloat32Parameter invBlockSize, hkVector4f& positionOut)
{
    static __declspec(align(16)) const hkUint32 mask0x3ff[4] = { 0x3ff, 0x3ff, 0x3ff, 0x3ff };
    hkSimdFloat32 scale; scale.setMul(hkSimdFloat32::fromFloat(1024.0f), invBlockSize);
    hkSimdFloat32 invScale; invScale.setDiv(hkSimdFloat32::fromFloat(1.0f / 1024.0f), invBlockSize);
    hkVector4f p; p.load<4>(&position(0));
    p.mul(scale);
    hkIntVector mask; mask.load<4>(mask0x3ff);
    hkIntVector i; i.setConvertF32toS32(p);
    i.setAnd(i, mask);
    i.convertS32ToF32(positionOut);
    positionOut.mul(invScale);
}

// Packs a quaternion into four bytes
static inline void packOrientation(const hkQuaternionf& orientation, hkUint32& packedOut)
{
    static __declspec(align(16)) const hkUint32 offset0x80[4] = { 0x7f, 0x7f, 0x7f, 0x7f };
    hkVector4f range; range.set(1.1f, 1.1f, 1.1f, 1.1f);
    hkVector4f steps; steps.set(128.0f, 128.0f, 128.0f, 128.0f);
    hkVector4f scale; scale.setReciprocal(range); scale.setMul(steps, scale);
    hkVector4f q; q.setMul(scale, orientation.m_vec);
    hkIntVector offset; offset.load<4>(offset0x80);
    hkIntVector i; i.setConvertF32toS32(q);
    i.setAddU32(i, offset);
    i.setConvertSaturateS32ToS16(i, i);
    i.setConvertSaturateS16ToU8(i, i);
    i.store<1>(&packedOut);
}

// Unpacks a four-byte quaternion
static inline void unpackOrientation(const hkUint32& packed, hkVector4f& orientationOut)
{
    static __declspec(align(16)) const hkUint32 offset0x80[4] = { 0x7f, 0x7f, 0x7f, 0x7f };
    hkVector4f steps; steps.set(128.0f, 128.0f, 128.0f, 128.0f);
    hkVector4f range; range.set(1.1f, 1.1f, 1.1f, 1.1f);
    hkVector4f scale; scale.setReciprocal(steps); scale.mul(range);
    hkIntVector i; i.load<1>(&packed);
    i.setSplit8To32(i);
    hkIntVector offset; offset.load<4>(offset0x80);
    i.setSubS32(i, offset);
    i.convertS32ToF32(orientationOut);
    orientationOut.mul(scale);
}

// Rounds a quaternion to the packed grid
static inline void quantizeOrientation(const hkQuaternionf& orientation, hkVector4f& orientationOut)
{
    hkSimdFloat32 rangeS;
    {
        const hkReal range = 1.1f;
        rangeS = hkSimdFloat32::fromFloat(range);
    }
    hkSimdFloat32 scale;
    hkSimdFloat32 invScale;
    {
        const hkReal steps = 128.0f;
        hkSimdFloat32 stepsS = hkSimdFloat32::fromFloat(steps);
        scale.setDiv(stepsS, rangeS);
        invScale.setDiv(rangeS, stepsS);
    }
    hkVector4f q; q.setMul(orientation.m_vec, scale);
    hkIntVector i; i.setConvertF32toS32(q);
    i.convertS32ToF32(orientationOut);
    orientationOut.mul(invScale);
}

// Saturated 16-bit add into the low half of the accumulator word
static inline void accumulateVelocityDiff(short& accum, hkSimdFloat32Parameter diff)
{
    static __declspec(align(16)) const hkUint32 offset0xFFFFMask[4] = { 0xffff, 0xffff, 0xffff, 0xffff };
    hkIntVector old; old.load<1>((const hkUint32*)&accum);
    hkVector4f diffAll; diffAll.setAll(diff);
    const hkReal maxDiff = 32767.0f;
    hkVector4f d; d.setMul(hkSimdFloat32::fromFloat(maxDiff), diffAll);
    const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(offset0xFFFFMask);
    hkIntVector sum; sum.setAnd(old, mask);
    d.add(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    sum.setSignExtendS16ToS32(sum);
    hkIntVector delta; delta.setConvertF32toS32(d);
    sum.setAddS32(sum, delta);
    sum.setConvertSaturateS32ToS16(sum, sum);
    old.setAndNot(old, mask);
    sum.setAnd(sum, mask);
    sum.setOr(sum, old);
    sum.store<1>((hkUint32*)&accum);
}

// Float exponent bits of a scalar
static inline hkUint32 getExponent(hkSimdFloat32Parameter x)
{
    static __declspec(align(16)) const hkUint32 exponentIntMask[4] = { 0x7f800000, 0x7f800000, 0x7f800000, 0x7f800000 };
    hkVector4f v; v.setAll(x);
    hkIntVector i; i.loadAsFloat32BitRepresentation(v);
    i.setAnd(i, *reinterpret_cast<const hkIntVector*>(exponentIntMask));
    i.setShiftRight32<23>(i);
    hkUint32 e; i.store<1>(&e);
    return e;
}

// src: PC_PDB_2019 0x141771c80
int hknpDeactivationState::checkMotionForDeactivation(hknpMotion& motion, hknpMotionProperties const* allMotionProperties, hkVector4f const& prevLinearVelocity)
{
    const hkUint8 storedNumChecks = m_numDeactivationChecks;
    if (storedNumChecks == 0xff)
    {
        return 0;
    }

    hkUint32 numChecks = storedNumChecks;
    int frameCounter = m_frameCounter + 1;
    const hknpMotionProperties& props = allMotionProperties[motion.m_motionPropertiesId.value()];
    hkUint8 maxNumChecks = hkUint8(props.m_numDeactivationFrequencyPasses << 2);
    int period = 4;
    int frequencyPass = 0;

    if (numChecks)
    {
        int checkPass = (numChecks - 1u) >> 2;
        frequencyPass = hkMath::min2(checkPass, props.m_numDeactivationFrequencyPasses);
        period = 4 << frequencyPass;
        int accumScale = 16 << frequencyPass;
        bool restartMaximum = (frameCounter - 1) == 2 * period;

        hkSimdFloat32 velocitySquared = motion.m_previousStepLinearVelocity.lengthSquared<3>();
        hkUint32 currentVelocityScaleSquared = getExponent(velocitySquared);
        if (velocitySquared.isNotEqualZero())
        {
            hkVector4f direction = motion.m_previousStepLinearVelocity;
            direction.mul(velocitySquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>());
            hkSimdFloat32 numFrames = hkSimdFloat32::fromInt32(accumScale);
            hkVector4f prevDirection = prevLinearVelocity;
            prevDirection.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
            hkSimdFloat32 cosAngle = prevDirection.dot<3>(direction);
            cosAngle.div<HK_ACC_12_BIT, HK_DIV_IGNORE>(numFrames);
            accumulateVelocityDiff(m_accumVelocityDiff, cosAngle);
        }

        int index = ((numChecks - 1u) >> 1) & 1;
        hkUint32 maxScale = m_velocityScaleSquared[index];
        hkUint32 otherMaxScale = m_velocityScaleSquared[1 - index];
        if (numChecks <= maxNumChecks)
        {
            if (restartMaximum)
            {
                maxScale = currentVelocityScaleSquared;
            }
            else
            {
                maxScale = hkMath::max2(maxScale, currentVelocityScaleSquared);
            }
        }
        if (numChecks > 2 && currentVelocityScaleSquared > props.m_minimumSpikingVelocityScaleSquared &&
            currentVelocityScaleSquared > props.m_spikingVelocityScaleThresholdSquared + otherMaxScale)
        {
            numChecks = 0;
        }
        m_velocityScaleSquared[index] = hkUint8(maxScale);
    }

    if ((frameCounter & (period - 1)) == 0)
    {
        hkSimdFloat32 invBlockSize = hkSimdFloat32::fromFloat(props.m_invBlockSize);
        hkVector4f blockSize; blockSize.setAll(invBlockSize); blockSize.setReciprocal(blockSize);

        hkVector4f referencePosition; unpackPosition(m_referencePosition, invBlockSize, referencePosition);
        hkVector4f currentPosition; quantizePosition(motion.m_centerOfMassAndMassFactor, invBlockSize, currentPosition);
        hkVector4f currentOrientation; quantizeOrientation(motion.m_orientation, currentOrientation);

        hkSimdFloat32 maxDistSqrd = hkSimdFloat32::fromFloat(props.m_maxDistSqrd);
        hkVector4f distance; distance.setSub(referencePosition, currentPosition);
        distance.setAbs(distance);
        hkVector4f halfBlock; halfBlock.setMul(blockSize, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
        hkVector4f wrapped; wrapped.setSub(blockSize, distance);
        distance.setSelect(distance.less(halfBlock), distance, wrapped);

        if (distance.lengthSquared<3>().isGreater(maxDistSqrd))
        {
            goto resetReference;
        }
        {
            hkSimdFloat32 maxRotSqrd = hkSimdFloat32::fromFloat(props.m_maxRotSqrd);
            hkVector4f referenceOrientation; unpackOrientation(m_referenceOrientation, referenceOrientation);
            hkVector4f rotation; rotation.setSub(referenceOrientation, currentOrientation);
            if (rotation.lengthSquared<4>().isGreater(maxRotSqrd))
            {
                goto resetReference;
            }
        }
        if (numChecks == 0)
        {
            m_accumVelocityDiff = 0;
            m_velocityScaleSquared[0] = 0;
            m_velocityScaleSquared[1] = 0;
            frameCounter = 0;
        }
        else if ((numChecks & 3) == 0)
        {
            int upperThreshold = props.m_pathingUpperThreshold;
            hkUint32 deactivationScale = props.m_deactivationVelocityScaleSquare;
            hkUint32 scale0 = m_velocityScaleSquared[0];
            hkUint32 pathingScale = props.m_minimumPathingVelocityScaleSquare;
            int lowerThreshold = props.m_pathingLowerThreshold;
            int accumVelocityDiff = m_accumVelocityDiff;
            hkUint32 scale1 = m_velocityScaleSquared[1];
            bool slow = scale0 < deactivationScale && scale1 < deactivationScale;
            bool slowForPathing = scale0 < pathingScale && scale1 < pathingScale;
            int upperLimit = 0x7fff - ((0x7fff - upperThreshold) >> frequencyPass);
            if (accumVelocityDiff > upperLimit)
            {
                if (numChecks == maxNumChecks && !slowForPathing)
                {
                    goto resetReference;
                }
            }
            else if (accumVelocityDiff < lowerThreshold || slow)
            {
                numChecks = maxNumChecks;
            }
            packPosition(motion.m_centerOfMassAndMassFactor, invBlockSize, m_referencePosition);
            packOrientation(motion.m_orientation, m_referenceOrientation);
            frameCounter = 0;
            m_velocityScaleSquared[0] = (numChecks >= maxNumChecks) ? hkUint8(scale1) : 0;
            m_accumVelocityDiff = 0;
        }
        numChecks = hkMath::min2(numChecks + 1u, 0xfeu);
        goto done;

resetReference:
        numChecks = 0;
        packPosition(motion.m_centerOfMassAndMassFactor, invBlockSize, m_referencePosition);
        packOrientation(motion.m_orientation, m_referenceOrientation);
    }

done:
    m_frameCounter = hkUint8(frameCounter);
    m_numDeactivationChecks = hkUint8(numChecks);
    return (props.m_numDeactivationFrequencyPasses * 4 - m_numDeactivationChecks) >> 31;
}
}   // namespace f4m_141771c80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
