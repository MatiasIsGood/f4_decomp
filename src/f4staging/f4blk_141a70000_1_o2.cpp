// src/f4staging/f4blk_141a70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141a71080
namespace f4m_141a71080 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __declspec(align(16)) float DAT_142db9dd0[4];
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __declspec(align(16)) float DAT_142db9eb0[4];
extern __m128 DAT_142db9e80;
extern __declspec(align(16)) float DAT_142db9da0[4];
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 FUN_141a71080(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, value);
    __m128i two = _mm_add_epi32(DAT_142db9ec0, DAT_142db9ec0);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, magnitude));
    count = _mm_add_epi32(count, DAT_142db9ec0);
    count = _mm_andnot_si128(DAT_142db9ec0, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(DAT_142db9e60, countF);
    __m128 stepC = _mm_mul_ps(DAT_142db9e70, countF);
    __m128 stepA = _mm_mul_ps(DAT_142db9e50, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(DAT_142db9eb0), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(DAT_142db9dd0), square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9de0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9df0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, DAT_142db9e80);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(DAT_142db9da0), square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9db0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9dc0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141a71080

// @f4 0x141a711b0
namespace f4m_141a711b0 {
struct VectorConstant_141a711b0
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant_141a711b0 DAT_142db9e00;  // sign mask (-0.0f)
extern const VectorConstant_141a711b0 DAT_142db9e40;  // 4 / pi
extern const VectorConstant_141a711b0 DAT_142db9e50;  // -pi/4 extended-precision part 1
extern const VectorConstant_141a711b0 DAT_142db9e60;  // -pi/4 extended-precision part 2
extern const VectorConstant_141a711b0 DAT_142db9e70;  // -pi/4 extended-precision part 3
extern const VectorConstant_141a711b0 DAT_142db9e80;  // 1.0f
extern const VectorConstant_141a711b0 DAT_142db9eb0;  // 0.5f
extern const VectorConstant_141a711b0 DAT_142db9dd0;  // cosine coefficient 0
extern const VectorConstant_141a711b0 DAT_142db9de0;  // cosine coefficient 1
extern const VectorConstant_141a711b0 DAT_142db9df0;  // cosine coefficient 2
extern const VectorConstant_141a711b0 DAT_142db9da0;  // sine coefficient 0
extern const VectorConstant_141a711b0 DAT_142db9db0;  // sine coefficient 1
extern const VectorConstant_141a711b0 DAT_142db9dc0;  // sine coefficient 2
extern const __m128i DAT_142db9ec0; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 FUN_141a711b0(float angle)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(DAT_142db9e40, x);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(DAT_142db9e50, y), x), _mm_mul_ps(DAT_142db9e60, y)),
                   _mm_mul_ps(DAT_142db9e70, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, DAT_142db9eb0);
    __m128 cosPoly = _mm_mul_ps(z, DAT_142db9dd0);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9de0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9df0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9e80);

    __m128 sinPoly = _mm_mul_ps(z, DAT_142db9da0);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9db0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9dc0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141a711b0

// @f4 0x141a712f0
namespace f4m_141a712f0 {
// src: PC_PDB_2019 0x141a712f0

class hknpCharacterRigidBodyCinfo : public hkReferencedObject {
public:
	virtual ~hknpCharacterRigidBodyCinfo();
	hknpCharacterRigidBodyCinfo();

	hkUint32 m_collisionFilterInfo;
	const void *m_shape;
	void *m_world;
	void *m_pad40;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFloat32 m_mass;
	hkFloat32 m_dynamicFriction;
	hkFloat32 m_staticFriction;
	hkFloat32 m_weldingTolerance;
	hkInt32 m_reservedBodyId;
	hkUint8 m_additionMode;
	hkUint8 m_additionFlags;
	hkUint8 m_pad102[10];
	hkVector4f m_up;
	hkFloat32 m_maxSlope;
	hkFloat32 m_maxForce;
	hkFloat32 m_maxSpeedForSimplexSolver;
	hkFloat32 m_supportDistance;
	hkFloat32 m_hardSupportDistance;
	hkUint8 m_pad148[12];
};

struct MassPairSetter {
	volatile unsigned long long* pMass;
	MassPairSetter(hknpCharacterRigidBodyCinfo& self) : pMass(reinterpret_cast<volatile unsigned long long*>(&self.m_mass)) {}
	void operator()() const { *pMass = 0x42960000ULL; }
};

hknpCharacterRigidBodyCinfo::hknpCharacterRigidBodyCinfo()
{
	m_up.set(0.0f, 1.0f, 0.0f, 0.0f);
	m_staticFriction = 0.0f;
	m_collisionFilterInfo = 0;
	{
		MassPairSetter setter(*this);
		setter();
	}
	m_maxForce = 1000.0f;
	m_weldingTolerance = 0.1f;
	m_maxSlope = 1.0471976f;
	m_maxSpeedForSimplexSolver = 10.0f;
	m_position.setZero();
	hkVector4f qIdentity = hkVector4f::getConstant<HK_QUADREAL_0001>();
	m_orientation.m_vec = qIdentity;
	m_shape = 0;
	m_world = 0;
	m_supportDistance = 0.1f;
	m_hardSupportDistance = 0.0f;
	m_reservedBodyId = 0x7fffffff;
	m_additionMode = 2;
	m_additionFlags = 0;
}
}   // namespace f4m_141a712f0

// @f4 0x141a71f90
namespace f4m_141a71f90 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hknpCharacterRigidBodyListener : public hkReferencedObject
{
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setListener(hknpCharacterRigidBodyListener* listener);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
};

// src: PC_PDB_2019 0x141a71f90
void hknpCharacterRigidBody::setListener(hknpCharacterRigidBodyListener* listener)
{
    m_listener = listener;
}
}   // namespace f4m_141a71f90
