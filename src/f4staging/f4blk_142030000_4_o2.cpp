// src/f4staging/f4blk_142030000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x142034180
namespace f4m_142034180 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclRegularContactHandler;
extern void FUN_14202b8d0(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034180
template <>
void iterateParticles<hclSphereShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_14202b8d0(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142034180

// @f4 0x1420343e0
namespace f4m_1420343e0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclPinchedContactHandlerCPU;
extern void FUN_142027560(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420343e0
template <>
void iterateParticles<hclTaperedCapsuleShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_142027560(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420343e0

// @f4 0x142034640
namespace f4m_142034640 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclRegularContactHandler;
extern void FUN_142027c60(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034640
template <>
void iterateParticles<hclTaperedCapsuleShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_142027c60(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142034640

// @f4 0x142034a80
namespace f4m_142034a80 {
class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	float m_pinchDetectionRadius;
	const hclShape* m_shape;
};

class hclContactPointSet
{
public:
	class ContactPoint
	{
	public:
		hkVector4f m_contactPoint;
		hkVector4f m_contactNormal;
		hkVector4f m_contactVelocity;
	};
};

class hclPinchedContactHandlerCPU
{
public:
	void handle1Contact(unsigned short particleIndex, float signedDistance, hclCollidable const* pCollidable,
	                    hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                    hkSimdFloat32 const& particleRadius, hkSimdFloat32 const& particleFriction,
	                    hkVector4f* __restrict currentPositionPtr, hkVector4f* __restrict previousPositionPtr,
	                    hkSimdFloat32 const& timestep);

	inline void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance,
	                                hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                                hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius,
	                                hkInt8 pinchDetectionPriority)
	{
		const unsigned short index = particleIndex - m_minPinchedParticleIndex;
		hkInt8* pinchPriority = m_contactPinchPriorityInOut;
		hkBool& contactEnabled = m_contactEnabledInOut[index];
		m_particlePinchedInOut[index] = (pinchPriority[index] >= 0);

		if (pinchDetectionPriority > pinchPriority[index])
		{
			pinchPriority[index] = pinchDetectionPriority;
			hkSimdFloat32 dist;
			dist.setAdd(signedDistance, pinchDetectionRadius);
			hkVector4fComparison inside = dist.signBitSet();
			hclContactPointSet::ContactPoint& cp = m_contactPointsOut[index];
			cp.m_contactPoint.setSelect(inside, contactPoint, cp.m_contactPoint);
			cp.m_contactNormal.setSelect(inside, contactNormal, cp.m_contactNormal);
			cp.m_contactVelocity.setSelect(inside, contactVelocity, cp.m_contactVelocity);
			contactEnabled = inside.anyIsSet() != 0;
		}
		else if (pinchDetectionPriority == pinchPriority[index])
		{
			contactEnabled = false;
		}
	}

	hkBool* m_contactEnabledInOut;
	hkBool* m_particlePinchedInOut;
	hkInt8* m_contactPinchPriorityInOut;
	hclContactPointSet::ContactPoint* m_contactPointsOut;
	unsigned short m_minPinchedParticleIndex;
};

// src: PC_PDB_2019 0x142034a80
void hclPinchedContactHandlerCPU::handle1Contact(unsigned short particleIndex, float signedDistance,
                                                 hclCollidable const* pCollidable, hkVector4f const& contactPoint,
                                                 hkVector4f const& contactNormal, hkSimdFloat32 const& particleRadius,
                                                 hkSimdFloat32 const& particleFriction,
                                                 hkVector4f* __restrict currentPositionPtr,
                                                 hkVector4f* __restrict previousPositionPtr,
                                                 hkSimdFloat32 const& timestep)
{
	hkVector4f relPos;
	relPos.setSub(contactPoint, pCollidable->m_transform.getTranslation());
	hkVector4f contactVelocity;
	contactVelocity.setCross(pCollidable->m_angularVelocity, relPos);
	contactVelocity.add(pCollidable->m_linearVelocity);

	hkSimdFloat32 sd(signedDistance);
	hkSimdFloat32 pinchRadius(pCollidable->m_pinchDetectionRadius);

	pinchedContactLogic(particleIndex, sd, contactPoint, contactNormal, contactVelocity, pinchRadius,
	                    pCollidable->m_pinchDetectionPriority);
}
}   // namespace f4m_142034a80

// @f4 0x142034c90
namespace f4m_142034c90 {
class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkBool
{
public:
    bool m_value;
};

class hclContactPointSet
{
public:
    class ContactPoint
    {
    public:
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_velocity;
    };
};

class hclPinchedContactHandlerCPU
{
public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    char* m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint* m_contactPointsOut;
    unsigned short m_minPinchedParticleIndex;

    void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority);
};

// src: PC_PDB_2019 0x142034c90
void hclPinchedContactHandlerCPU::pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority)
{
    unsigned short index = static_cast<unsigned short>(particleIndex - m_minPinchedParticleIndex);
    hkBool* enabled = &m_contactEnabledInOut[index];
    char* priority = &m_contactPinchPriorityInOut[index];
    m_particlePinchedInOut[index].m_value = (*priority >= 0);
    if (currentCollidablePriority > *priority)
    {
        *priority = currentCollidablePriority;
        __m128 sum = _mm_add_ps(signedDistance.m_real, pinchDetectionRadius.m_real);
        __m128 mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(sum), 31));
        hclContactPointSet::ContactPoint* out = &m_contactPointsOut[index];
        out->m_position.m_quad = _mm_or_ps(_mm_and_ps(contactPoint.m_quad, mask), _mm_andnot_ps(mask, out->m_position.m_quad));
        out->m_normal.m_quad = _mm_or_ps(_mm_and_ps(contactNormal.m_quad, mask), _mm_andnot_ps(mask, out->m_normal.m_quad));
        out->m_velocity.m_quad = _mm_or_ps(_mm_and_ps(contactVelocity.m_quad, mask), _mm_andnot_ps(mask, out->m_velocity.m_quad));
        enabled->m_value = (_mm_movemask_ps(mask) != 0);
    }
    else if (currentCollidablePriority == *priority)
    {
        enabled->m_value = false;
    }
}
}   // namespace f4m_142034c90

// @f4 0x142034e10
namespace f4m_142034e10 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x142034e10

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char DAT_142e3d300[]; // the embedded keycode string
extern const char DAT_142eadb90[]; // the invalid-key message string
extern const char DAT_142eadc10[]; // the expired-key message string

// ours: reads one hexadecimal digit (inlined by the compiler at its call sites, as in the game)
static inline int hexDigit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

// ours: finds a character in a string (inlined by the compiler at its call sites, as in the game)
static inline const char* findChar(const char* s, char c) {
    while (s && *s && *s != c) {
        ++s;
    }
    return s;
}

// ours: a 64-bit absolute value (inlined by the compiler at its call sites, as in the game)
static inline int64_t hkAbs64(int64_t v) {
    return v < 0 ? -v : v;
}

extern "C" int hkaProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = DAT_142e3d300;

    flyingColors = false;
    int result = 0;

    uint32_t rawVal;
    uint32_t clientHash;
    bool keyValid = false;

    if (keycode[0] == '0' && keycode[1] == 'x') {
        clientHash = 0xffffffffu;
        rawVal = 0xffffffffu;
        int digit = hexDigit(keycode[2]);
        const char* cursor = keycode + 3;
        while (digit >= 0) {
            rawVal = rawVal * 16 + digit;
            digit = hexDigit(*cursor++);
        }

        char sep = cursor[-1];
        if (sep == ':' || (sep == '-' && cursor[0] == '0' && cursor[1] == 'x')) {
            digit = hexDigit(cursor[2]);
            cursor += 3;
            while (digit >= 0) {
                clientHash = clientHash * 16 + digit;
                digit = hexDigit(*cursor++);
            }
            keyValid = (rawVal != 0 && clientHash != 0);
        }
    }

    if (!keyValid) {
        hkErrorMessage(DAT_142eadb90);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(DAT_142eadb90);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(DAT_142eadb90);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0x25c5cf86u) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(DAT_142eadc10);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(DAT_142eadc10);
            return 2;
        }
        if (timeRemaining > 0 && timeRemaining < 3375) result = 3;
    }

    size_t dateOffset = 22;
    if (isEval) {
        dateOffset = 11;
    }
    int date[3] = { 0, 0, 0 };
    int64_t i = 0;
    int* cur = date;
    const char* dateStr = keycode + dateOffset;
    for (; i < 10; ++i) {
        if (dateStr[i] == '.') {
            break;
        }
        if (dateStr[i] == '-') {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + (dateStr[i] - '0');
    }

    date[0] -= 1970;

    int daysBeforeMonth[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] / 400 + date[0] * 365 - date[0] / 100 + date[0] / 4;
    int64_t totalDays = static_cast<int64_t>(days) + daysBeforeMonth[date[1] - 1] + (date[2] - 1);
    int64_t totalFromStr = (totalDays * 86400) >> 8;

    if (hkAbs64(totalFromStr - static_cast<int64_t>(expiryVal)) > 1012) {
        hkErrorMessage(DAT_142eadc10);
        return 2;
    }

    if (!isEval) {
        uint32_t total = 0;
        if (*clientID != '\0') {
            do {
                ++clientID;
                total = total * 23 + static_cast<int>(*clientID);
            } while (*clientID != '\0');
        }
        total ^= 0x25c5cf86u;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(DAT_142eadb90);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}
}   // namespace f4m_142034e10
