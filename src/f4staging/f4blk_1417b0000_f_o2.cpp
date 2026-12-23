// src/f4staging/f4blk_1417b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417bf060
namespace f4m_1417bf060 {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* FUN_1417bf060(void* value)
{
    return value;
}
}   // namespace f4m_1417bf060

// @f4 0x1417bf070
namespace f4m_1417bf070 {
extern "C" void FUN_1416550c0(void* destination, int value, int size);

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC,
        DYNAMIC,
        NO_GRAVITY,
        FROZEN,
        DEBRIS
    };
};

class hknpMotionProperties
{
public:
    enum FlagsEnum
    {
        NEVER_REBUILD_MASS_PROPERTIES = 2,
        ENABLE_GRAVITY_MODIFICATION = 0x20000000,
        ENABLE_TIME_FACTOR = 0x40000000,
        FLAGS_MASK = 0xe0000000,
        AUTO_FLAGS_MASK = 0x03f00000
    };

    enum SolverStabilizationType
    {
        SOLVER_STABILIZATION_OFF,
        SOLVER_STABILIZATION_LOW,
        SOLVER_STABILIZATION_MEDIUM,
        SOLVER_STABILIZATION_HIGH,
        SOLVER_STABILIZATION_AGGRESSIVE
    };

    enum DeactivationStrategy
    {
        DEACTIVATION_STRATEGY_AGGRESSIVE = 3,
        DEACTIVATION_STRATEGY_BALANCED,
        DEACTIVATION_STRATEGY_ACCURATE
    };

    void setPreset(hknpMotionPropertiesId::Preset preset, hkReal gravity, hkReal unitScale);
    void setSolverStabilization(SolverStabilizationType type, hkReal gravity);
    void setDeactivationParameters(hkReal linearThreshold, hkReal angularThreshold, DeactivationStrategy strategy);

    hkUint32 m_isExclusive;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkReal m_gravityFactor;
    hkReal m_timeFactor;
    hkReal m_maxLinearSpeed;
    hkReal m_maxAngularSpeed;
    hkReal m_linearDamping;
    hkReal m_angularDamping;
    hkReal m_solverStabilizationSpeedThreshold;
    hkReal m_solverStabilizationSpeedReduction;
    hkReal m_maxDistSqrd;
    hkReal m_maxRotSqrd;
    hkReal m_invBlockSize;
    hkInt16 m_pathingUpperThreshold;
    hkInt16 m_pathingLowerThreshold;
    hkUint8 m_numDeactivationFrequencyPasses;
    hkUint8 m_deactivationVelocityScaleSquare;
    hkUint8 m_minimumPathingVelocityScaleSquare;
    hkUint8 m_spikingVelocityScaleThresholdSquared;
    hkUint8 m_minimumSpikingVelocityScaleSquared;
};

// src: PC_PDB_2019 0x1417bf070
void hknpMotionProperties::setPreset(hknpMotionPropertiesId::Preset preset, hkReal gravity, hkReal unitScale)
{
    FUN_1416550c0(&m_flags, 0, sizeof(*this) - offsetof(hknpMotionProperties, m_flags));

    switch (preset)
    {
    case hknpMotionPropertiesId::STATIC:
        m_linearDamping = 0.0f;
        m_angularDamping = 0.0f;
        m_maxLinearSpeed = 0.0f;
        m_maxAngularSpeed = 0.0f;
        m_gravityFactor = 0.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravity);
        break;
    case hknpMotionPropertiesId::DYNAMIC:
        m_linearDamping = 0.0f;
        m_angularDamping = 0.0f;
        m_maxLinearSpeed = 200.0f * unitScale;
        m_maxAngularSpeed = 100.0f;
        m_gravityFactor = 1.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravity);
        break;
    case hknpMotionPropertiesId::NO_GRAVITY:
        m_linearDamping = 0.0f;
        m_angularDamping = 0.0f;
        m_maxLinearSpeed = 200.0f * unitScale;
        m_maxAngularSpeed = 100.0f;
        m_gravityFactor = 0.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravity);
        break;
    case hknpMotionPropertiesId::FROZEN:
        m_linearDamping = 30.0f;
        m_angularDamping = 30.0f;
        m_maxLinearSpeed = 0.0f;
        m_maxAngularSpeed = 0.0f;
        m_gravityFactor = 0.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravity);
        break;
    case hknpMotionPropertiesId::DEBRIS:
        m_linearDamping = 0.01f;
        m_angularDamping = 0.5f;
        m_maxLinearSpeed = 100.0f * unitScale;
        m_maxAngularSpeed = 10.0f;
        m_gravityFactor = 1.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_HIGH, gravity);
        break;
    }

    setDeactivationParameters(0.05f, 0.15707963705062866f, DEACTIVATION_STRATEGY_BALANCED);
}
}   // namespace f4m_1417bf070

// @f4 0x1417bf360
namespace f4m_1417bf360 {
// src: PC_PDB_2019 0x1417bf360
// hknpMotionProperties::setAdvancedDeactivationParameters

struct hknpMotionProperties
{
    char pad0[0x34];
    short m_pathingUpperThreshold;
    short m_pathingLowerThreshold;
    unsigned char m_numDeactivationFrequencyPasses;
    unsigned char m_deactivationVelocityScaleSquare;
    unsigned char m_minimumPathingVelocityScaleSquare;
    unsigned char m_spikingVelocityScaleThresholdSquared;
    unsigned char m_minimumSpikingVelocityScaleSquared;

    void setAdvancedDeactivationParameters(
        float deactivationVelocity, float pathingUpperThreshold,
        float pathingLowerThreshold, unsigned char spikingVelocityThreshold,
        float minimumSpikingVelocity);
};

void hknpMotionProperties::setAdvancedDeactivationParameters(
    float deactivationVelocity, float pathingUpperThreshold,
    float pathingLowerThreshold, unsigned char spikingVelocityThreshold,
    float minimumSpikingVelocity)
{
    float upper = pathingUpperThreshold * 32767.0f;
    float lower = pathingLowerThreshold * 32767.0f;
    float dsq = deactivationVelocity * deactivationVelocity;
    unsigned int dlim = *(unsigned int*)&dsq >> 23;
    unsigned char mt = m_minimumPathingVelocityScaleSquare;
    m_deactivationVelocityScaleSquare = ((unsigned char)dlim < mt) ? (unsigned char)dlim : mt;
    m_pathingUpperThreshold = (short)(long long)upper;
    m_pathingLowerThreshold = (short)(long long)lower;
    unsigned char doubled = spikingVelocityThreshold + spikingVelocityThreshold;
    m_spikingVelocityScaleThresholdSquared = doubled;
    float msq = minimumSpikingVelocity * minimumSpikingVelocity; m_minimumSpikingVelocityScaleSquared = (unsigned char)(*(unsigned int*)&msq >> 23);
}
}   // namespace f4m_1417bf360

// @f4 0x1417bf3e0
namespace f4m_1417bf3e0 {
// src: PC_PDB_2019 (class layout)
class hknpMotionProperties
{
public:
    // Enumerators are not used here.
    enum FlagsEnum
    {
    };

    void mergeWith(const hknpMotionProperties& other);

    hkUint32 m_isExclusive;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkReal m_gravityFactor;
    hkReal m_timeFactor;
    hkReal m_maxLinearSpeed;
    hkReal m_maxAngularSpeed;
    hkReal m_linearDamping;
    hkReal m_angularDamping;
    hkReal m_solverStabilizationSpeedThreshold;
    hkReal m_solverStabilizationSpeedReduction;
    hkReal m_maxDistSqrd;
    hkReal m_maxRotSqrd;
    hkReal m_invBlockSize;
    hkInt16 m_pathingUpperThreshold;
    hkInt16 m_pathingLowerThreshold;
    hkUint8 m_numDeactivationFrequencyPasses;
    hkUint8 m_deactivationVelocityScaleSquare;
    hkUint8 m_minimumPathingVelocityScaleSquare;
    hkUint8 m_spikingVelocityScaleThresholdSquared;
    hkUint8 m_minimumSpikingVelocityScaleSquared;
};

// src: PC_PDB_2019 0x1417bf3e0
void hknpMotionProperties::mergeWith(const hknpMotionProperties& other)
{
    m_isExclusive = m_isExclusive || other.m_isExclusive;
    m_flags.orWith(other.m_flags.get());

    // Bodies with different time factors fall back to the default factor.
    if (!hkMath::equal(m_timeFactor, other.m_timeFactor, 1.192092896e-07f))
    {
        m_timeFactor = 1.0f;
    }

    m_maxLinearSpeed = hkMath::min2(m_maxLinearSpeed, other.m_maxLinearSpeed);
    m_maxAngularSpeed = hkMath::min2(m_maxAngularSpeed, other.m_maxAngularSpeed);
    m_linearDamping = hkMath::max2(m_linearDamping, other.m_linearDamping);
    m_angularDamping = hkMath::max2(m_angularDamping, other.m_angularDamping);

    if (other.m_solverStabilizationSpeedThreshold > m_solverStabilizationSpeedThreshold)
    {
        m_solverStabilizationSpeedThreshold = other.m_solverStabilizationSpeedThreshold;
        m_solverStabilizationSpeedReduction = other.m_solverStabilizationSpeedReduction;
        m_gravityFactor = other.m_gravityFactor;
    }

    if (other.m_numDeactivationFrequencyPasses > m_numDeactivationFrequencyPasses)
    {
        m_numDeactivationFrequencyPasses = other.m_numDeactivationFrequencyPasses;
        m_spikingVelocityScaleThresholdSquared = other.m_spikingVelocityScaleThresholdSquared;
        m_minimumPathingVelocityScaleSquare = other.m_minimumPathingVelocityScaleSquare;
        m_minimumSpikingVelocityScaleSquared = other.m_minimumSpikingVelocityScaleSquared;
        m_deactivationVelocityScaleSquare = other.m_deactivationVelocityScaleSquare;
        m_pathingUpperThreshold = other.m_pathingUpperThreshold;
        m_pathingLowerThreshold = other.m_pathingLowerThreshold;
        m_maxDistSqrd = other.m_maxDistSqrd;
        m_maxRotSqrd = other.m_maxRotSqrd;
        m_invBlockSize = other.m_invBlockSize;
    }
}
}   // namespace f4m_1417bf3e0

// @f4 0x1417bf560
namespace f4m_1417bf560 {
// src: PC_PDB_2019 0x1417bf560

namespace hkMath
{

// Returns the smaller of the two arguments, comparing them in their common type.
template <class T, class U>
T min2(T x, U y)
{
    return x < y ? x : y;
}

template unsigned char min2<unsigned char, unsigned char>(unsigned char x, unsigned char y);

}  // namespace hkMath
}   // namespace f4m_1417bf560

// @f4 0x1417bf570
namespace f4m_1417bf570 {
// FUN_1417bf570: adds a byte offset to a buffer pointer.
char* FUN_1417bf570(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1417bf570

// @f4 0x1417bf580
namespace f4m_1417bf580 {
namespace hknpMotionProperties
{
    enum FlagsEnum { kFlagNone = 0 };
}

template <class E, class T>
struct hkFlags
{
    T m_value;          // 0x00

    void orWith(T s);
};

template <class E, class T>
void hkFlags<E, T>::orWith(T s)
{
    m_value |= s;
}

// src: PC_PDB_2019 0x1417bf580
template void hkFlags<hknpMotionProperties::FlagsEnum, unsigned int>::orWith(unsigned int s);
}   // namespace f4m_1417bf580

// @f4 0x1417bf590
namespace f4m_1417bf590 {
// src: PC_PDB_2019 0x1417bf590
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128d DAT_142db9e00[1];
extern const __m128d DAT_142db9e30[1];
extern const __m128d DAT_142db9e80[1];
extern const __m128d DAT_142db9eb0[1];
extern const __m128d DAT_142dc6c30[1];
extern const __m128d DAT_142dc6c40[1];
extern const __m128d DAT_142dc6c50[1];
extern const __m128d DAT_142dc6c60[1];
extern const __m128d DAT_142dc6c70[1];
extern const __m128d DAT_142dc6c80[1];
}

namespace hkMath {

__m128 FUN_1417bf590(const __m128& xx)
{

	__m128 a = _mm_andnot_ps( *(__m128*)DAT_142db9e00, xx); a = _mm_min_ps(*(__m128*)DAT_142db9e80,a);
	__m128 sign = _mm_and_ps(*(__m128*)DAT_142db9e00, xx);


	__m128 lessLimit = _mm_cmplt_ps(a,*(__m128*)DAT_142dc6c30);


	__m128 zGT = _mm_mul_ps(*(__m128*)DAT_142db9eb0, _mm_sub_ps(*(__m128*)DAT_142db9e80, a));
	__m128 xGT = _mm_sqrt_ps(zGT);


	__m128 xLE = a;
	__m128 zLE = _mm_mul_ps(xLE,xLE);


	__m128 rangeMask = _mm_cmpgt_ps(a, *(__m128*)DAT_142db9eb0);



	__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE),_mm_and_ps(rangeMask, xGT));
	__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE),_mm_and_ps(rangeMask, zGT));


	__m128 zz = _mm_mul_ps(*(__m128*)DAT_142dc6c40, z);
	zz = _mm_add_ps(*(__m128*)DAT_142dc6c50, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)DAT_142dc6c60, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)DAT_142dc6c70, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)DAT_142dc6c80, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_mul_ps(zz,x);
	zz = _mm_add_ps(zz,x);


	__m128 zzGT = _mm_add_ps(zz,zz);
	zzGT = _mm_sub_ps(*(__m128*)DAT_142db9e30,zzGT);


	zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz),_mm_and_ps(rangeMask, zzGT));




	zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz),_mm_and_ps(lessLimit, a));


	zz = _mm_xor_ps(zz, sign);

	return zz;
}
}  // namespace hkMath
}   // namespace f4m_1417bf590

// @f4 0x1417bf690
namespace f4m_1417bf690 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142dc6c30;
extern "C" const __m128 DAT_142dc6c40;
extern "C" const __m128 DAT_142dc6c50;
extern "C" const __m128 DAT_142dc6c60;
extern "C" const __m128 DAT_142dc6c70;
extern "C" const __m128 DAT_142dc6c80;

namespace hkMath {

// src: PC_PDB_2019 0x1417bf690
__m128 quadAcos_1417bf690(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142dc6c30);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142dc6c40);
    p = _mm_add_ps(p, DAT_142dc6c50);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc6c60);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc6c70);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc6c80);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = DAT_142db9e30;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_1417bf690
