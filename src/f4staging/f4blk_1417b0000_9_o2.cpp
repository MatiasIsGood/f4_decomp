// src/f4staging/f4blk_1417b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417b9c00
namespace f4m_1417b9c00 {
class hkFourTransposedPointsf
{
public:
    void setCross(const hkVector4f& n, const hkFourTransposedPointsf& v);

private:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x1417b9c00
void hkFourTransposedPointsf::setCross(const hkVector4f& n, const hkFourTransposedPointsf& v)
{
    const hkSimdFloat32 nx = n.getComponent<0>();
    const hkSimdFloat32 ny = n.getComponent<1>();
    const hkSimdFloat32 nz = n.getComponent<2>();

    // Each lane represents a separate cross product with n.
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(v.m_vertices[2], ny);
    x.subMul(v.m_vertices[1], nz);
    y.setMul(v.m_vertices[0], nz);
    y.subMul(v.m_vertices[2], nx);
    z.setMul(v.m_vertices[1], nx);
    z.subMul(v.m_vertices[0], ny);

    m_vertices[0] = x;
    m_vertices[1] = y;
    m_vertices[2] = z;
}
}   // namespace f4m_1417b9c00

// @f4 0x1417b9d20
namespace f4m_1417b9d20 {
// src: PC_PDB_2019 0x1417b9d20
// Havok/Common/GeometryUtilities/Classes/Reflections/hkCompressedInertiaTensorReflection.cpp
void cleanupLoadedObjecthkCompressedMassProperties(void* p) {}
}   // namespace f4m_1417b9d20

// @f4 0x1417b9d30
namespace f4m_1417b9d30 {
extern unsigned char DAT_145b06e30[];

void* FUN_1417b9d30()
{
    return DAT_145b06e30;
}
}   // namespace f4m_1417b9d30

// @f4 0x1417b9d40
namespace f4m_1417b9d40 {
extern uint8_t DAT_142c4c910;

void FUN_1417b9d40(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142c4c910;
    }
}
}   // namespace f4m_1417b9d40

// @f4 0x1417b9d60
namespace f4m_1417b9d60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1417b9d60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1417b9d60

// @f4 0x1417b9d70
namespace f4m_1417b9d70 {
extern unsigned char DAT_142c4c910[];

void* FUN_1417b9d70()
{
    return DAT_142c4c910;
}
}   // namespace f4m_1417b9d70

// @f4 0x1417b9d80
namespace f4m_1417b9d80 {
// src: PC_PDB_2019 0x1417b9d80  static void* hkReferencedObject::operator new(unsigned __int64, void* p)
void* FUN_1417b9d80(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1417b9d80

// @f4 0x1417b9d90
namespace f4m_1417b9d90 {
extern unsigned char DAT_145b06f00[];

void* FUN_1417b9d90()
{
    return DAT_145b06f00;
}
}   // namespace f4m_1417b9d90

// @f4 0x1417b9da0
namespace f4m_1417b9da0 {
extern unsigned char DAT_145b06eb0[];

void* FUN_1417b9da0()
{
    return DAT_145b06eb0;
}
}   // namespace f4m_1417b9da0

// @f4 0x1417b9db0
namespace f4m_1417b9db0 {
// src: PC_PDB_2019 0x1417b9db0
extern "C" void FUN_1417b9db0(void* p, bool finishing)
{
}
}   // namespace f4m_1417b9db0

// @f4 0x1417b9dc0
namespace f4m_1417b9dc0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1417b9dc0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417b9dc0();
};

hkRefPtr_1417b9dc0::~hkRefPtr_1417b9dc0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1417b9dc0

// @f4 0x1417b9e30
namespace f4m_1417b9e30 {
void FUN_1414d73b0(void* param);

void FUN_1417b9e30(void* param)
{
    if (param != nullptr)
    {
        FUN_1414d73b0(param);
    }
}
}   // namespace f4m_1417b9e30

// @f4 0x1417b9e50
namespace f4m_1417b9e50 {
void FUN_1414d73c0();

void FUN_1417b9e50(void)
{
    FUN_1414d73c0();
    return;
}
}   // namespace f4m_1417b9e50

// @f4 0x1417b9e60
namespace f4m_1417b9e60 {
// src: PC_PDB_2019 0x1417b9e60  
struct FUN_1417b9e60
{
    FUN_1417b9e60();
};

FUN_1417b9e60::FUN_1417b9e60()
{
}
}   // namespace f4m_1417b9e60

// @f4 0x1417b9e70
namespace f4m_1417b9e70 {
// src: PC_PDB_2019 0x1417b9e70  static void* hkRefCountedProperties::Entry::operator new(unsigned __int64, void* p)
void* FUN_1417b9e70(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1417b9e70

// @f4 0x1417b9e80
namespace f4m_1417b9e80 {
// src: PC_PDB_2019 0x1417b9e80  static void* hkRefCountedProperties::operator new(unsigned __int64, void* p)
void* FUN_1417b9e80(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1417b9e80

// @f4 0x1417b9e90
namespace f4m_1417b9e90 {
extern unsigned char DAT_145b06fa0[];

void* FUN_1417b9e90()
{
    return DAT_145b06fa0;
}
}   // namespace f4m_1417b9e90

// @f4 0x1417b9ea0
namespace f4m_1417b9ea0 {
extern unsigned char DAT_145b06f50[];

void* FUN_1417b9ea0()
{
    return DAT_145b06f50;
}
}   // namespace f4m_1417b9ea0

// @f4 0x1417b9eb0
namespace f4m_1417b9eb0 {
// src: PC_PDB_2019 0x1417b9eb0
extern "C" void FUN_1417b9eb0(void* p)
{
}
}   // namespace f4m_1417b9eb0

// @f4 0x1417b9ec0
namespace f4m_1417b9ec0 {
// src: PC_PDB_2019 0x1417b9ec0
extern "C" void FUN_1417b9ec0(void* p)
{
}
}   // namespace f4m_1417b9ec0

// @f4 0x1417b9ed0
namespace f4m_1417b9ed0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_1417b9ed0(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1417b9ed0

// @f4 0x1417b9ef0
namespace f4m_1417b9ef0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_1417b9ef0(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1417b9ef0

// @f4 0x1417b9f20
namespace f4m_1417b9f20 {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad FUN_1417b9f20(const hkQuad& q);
}

// src: PC_PDB_2019 0x1417b9f20
hkQuad hkMath::FUN_1417b9f20(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace f4m_1417b9f20

// @f4 0x1417b9f40
namespace f4m_1417b9f40 {
extern const __m128 DAT_142dc27a0;

bool FUN_1417b9f40(float x, float y)
{
    __m128 d = _mm_sub_ss(_mm_load_ss(&x), _mm_load_ss(&y));
    d = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d), 1), 1));
    return _mm_ucomile_ss(d, DAT_142dc27a0) != 0;
}
}   // namespace f4m_1417b9f40

// @f4 0x1417b9f80
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417b9f80 {
#define g_vectorfConstants DAT_143828450

struct hkDiagonalizedMassProperties {
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertia;
    hkQuaternionf m_majorAxisSpace;
};

class hkInertiaTensorComputer {
public:
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f& halfExtents, float mass,
                                                                hkVector4f& inertia, float& volume);
};

class hknpShape {
public:
    struct MassConfig {
        enum Quality : int;
        Quality m_quality;
        float m_inertiaFactor;
        float m_mass;

        float calcMassFromVolume(float volume) const
        {
            return m_mass >= 0.0f ? m_mass : -(m_mass * volume);
        }
    };
};

class hknpShapeUtil {
public:
    static hkResult buildAabbMassProperties(const hknpShape::MassConfig& config, const hkAabb& aabb,
                                            hkDiagonalizedMassProperties& massProperties);
};

// src: PC_PDB_2019 0x1417b9f80
hkResult hknpShapeUtil::buildAabbMassProperties(const hknpShape::MassConfig& config, const hkAabb& aabb,
                                             hkDiagonalizedMassProperties& massProperties)
{
    hkVector4f halfExtents;
    aabb.getHalfExtents(halfExtents);
    hkVector4f minimumHalfExtents;
    minimumHalfExtents.setMul(hkVector4f::getConstant<HK_QUADREAL_4>(),
                              hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    minimumHalfExtents.zeroIfFalse(halfExtents.equalZero());
    halfExtents.add(minimumHalfExtents);
    hkInertiaTensorComputer::computeBoxVolumeMassPropertiesDiagonalized(
        halfExtents, 1.0f, massProperties.m_inertia, massProperties.m_volume);

    massProperties.m_centerOfMass.setInterpolate(aabb.m_max, aabb.m_min,
                                                 hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    massProperties.m_majorAxisSpace.setIdentity();
    const float mass = config.calcMassFromVolume(massProperties.m_volume);
    massProperties.m_inertia.mul(hkSimdFloat32::fromFloat(mass * config.m_inertiaFactor));
    massProperties.m_mass = mass;
    return HK_SUCCESS;
}
}   // namespace f4m_1417b9f80
#pragma pop_macro("g_vectorfConstants")
