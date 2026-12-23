// src/f4staging/f4blk_141760000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141766040
namespace f4m_141766040 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_quad;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void sub(const hkMatrix3f& other);
    void mul(const hkSimdFloat32& scale);
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

enum hkResultEnum
{
    HK_FAILURE = 1,
    HK_SUCCESS = 0
};

struct hkResult
{
    hkResultEnum m_enum;
    hkResult(hkResultEnum e) : m_enum(e) {}
};

extern "C" {
extern const __m128 DAT_1438284f0;
void FUN_14169ce20(hkMatrix3f* dst, const hkMatrix3f* src);
}

class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxSurfaceMassProperties(const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result);
};

// src: PC_PDB_2019 0x141766040
hkResult hkInertiaTensorComputer::computeBoxSurfaceMassProperties(
    const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 massSimd = _mm_set1_ps(mass);
    if (!_mm_ucomigt_ss(massSimd, zero))
        return hkResult(HK_FAILURE);

    const __m128 thicknessSimd = _mm_set1_ps(surfaceThickness);
    const __m128 he = halfExtents.m_quad;
    if ((_mm_movemask_ps(_mm_cmplt_ps(thicknessSimd, he)) & 7) != 7)
        return hkResult(HK_FAILURE);
    if (_mm_movemask_ps(_mm_cmple_ps(thicknessSimd, zero)) != 0)
        return hkResult(HK_FAILURE);

    hkMassProperties resultSmall;
    hkMassProperties resultBig;
    hkVector4f halfExtentsSmall;

    resultSmall.m_volume = 0.0f;
    resultSmall.m_mass = 0.0f;
    resultSmall.m_centerOfMass.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col0.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col1.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col2.m_quad = zero;

    resultBig.m_volume = 0.0f;
    resultBig.m_mass = 0.0f;
    resultBig.m_centerOfMass.m_quad = zero;
    resultBig.m_inertiaTensor.m_col0.m_quad = zero;
    resultBig.m_inertiaTensor.m_col1.m_quad = zero;
    resultBig.m_inertiaTensor.m_col2.m_quad = zero;

    const __m128 heX = _mm_shuffle_ps(he, he, 0);
    const __m128 heY = _mm_shuffle_ps(he, he, 0x55);
    const __m128 heZ = _mm_shuffle_ps(he, he, 0xaa);
    halfExtentsSmall.m_quad = _mm_sub_ps(he, thicknessSimd);

    const __m128 smallX = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0);
    const __m128 smallY = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0x55);
    const __m128 smallZ = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0xaa);

    const __m128 bigVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(heX, heY), heZ), DAT_1438284f0);
    const __m128 smallVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(smallX, smallY), smallZ), DAT_1438284f0);

    if (computeBoxVolumeMassProperties(halfExtents, _mm_cvtss_f32(bigVolume), resultSmall).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    if (computeBoxVolumeMassProperties(halfExtentsSmall, _mm_cvtss_f32(smallVolume), resultBig).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    _mm_store_ps(reinterpret_cast<float*>(&result.m_centerOfMass), zero);
    result.m_inertiaTensor.m_col0.m_quad = resultSmall.m_inertiaTensor.m_col0.m_quad;
    result.m_inertiaTensor.m_col1.m_quad = resultSmall.m_inertiaTensor.m_col1.m_quad;
    result.m_inertiaTensor.m_col2.m_quad = resultSmall.m_inertiaTensor.m_col2.m_quad;
    FUN_14169ce20(&result.m_inertiaTensor, &resultBig.m_inertiaTensor);

    result.m_mass = resultSmall.m_mass - resultBig.m_mass;
    result.m_volume = resultSmall.m_volume - resultBig.m_volume;

    const __m128 massDelta = _mm_sub_ps(bigVolume, smallVolume);
    massSimd = _mm_div_ps(massSimd, massDelta);
    const __m128 storedMass = _mm_load_ss(&result.m_mass);
    const __m128 scaledMass = _mm_mul_ps(_mm_shuffle_ps(storedMass, storedMass, 0), massSimd);
    result.m_inertiaTensor.mul(reinterpret_cast<const hkSimdFloat32&>(massSimd));
    result.m_mass = _mm_cvtss_f32(scaledMass);

    return hkResult(HK_SUCCESS);
}
}   // namespace f4m_141766040

// @f4 0x141766d80
namespace f4m_141766d80 {
extern void* DAT_145b06c88;

uint32_t __stdcall FUN_141766dc0();

struct OutputSlot_141766d80 {
    uint32_t value;
};

OutputSlot_141766d80* FUN_141766d80(OutputSlot_141766d80* output)
{
    void* local[2];
    void* (*getter)(void*) = (void* (*)(void*))DAT_145b06c88;
    if (getter != 0) {
        uint32_t result = *(uint32_t*)getter(&local[0]);
        output->value = result;
    } else {
        FUN_141766dc0();
    }
    return output;
}
}   // namespace f4m_141766d80

// @f4 0x141766dc0
namespace f4m_141766dc0 {
struct hkStridedVertices
{
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    float m_padding[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor[3];
};

struct InternalInertiaTensorComputer
{
    static void compGeometryAabb(const float* vertices, int numVertices, int striding,
                                 hkVector4f& aabbCenter, hkVector4f& aabbExtents);
};

struct hkInertiaTensorComputer
{
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float density,
                                                   hkMassProperties& result);
    static hkResult computeApproximateConvexHullMassProperties(const hkStridedVertices& vertices,
                                                               float radius, hkMassProperties& result);
};

extern __declspec(align(16)) const float DAT_143828570[4];
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x141766dc0
hkResult hkInertiaTensorComputer::computeApproximateConvexHullMassProperties(
    const hkStridedVertices& vertices, float radius, hkMassProperties& result)
{
    hkVector4f aabbCenter;
    hkVector4f paddedHalfExtents;

    InternalInertiaTensorComputer::compGeometryAabb(vertices.m_vertices, vertices.m_numVertices,
                                                    vertices.m_striding, aabbCenter,
                                                    paddedHalfExtents);

    __m128 scale = _mm_load_ps(DAT_143828570);
    __m128 offset = _mm_set1_ps(radius);
    paddedHalfExtents.m_quad = _mm_add_ps(_mm_mul_ps(scale, paddedHalfExtents.m_quad), offset);

    hkResult status = hkInertiaTensorComputer::computeBoxVolumeMassProperties(
        paddedHalfExtents, DAT_142c48d60, result);
    result.m_mass = 1.0f;
    result.m_centerOfMass = aabbCenter;
    return status;
}
}   // namespace f4m_141766dc0

// @f4 0x141766e60
namespace f4m_141766e60 {
struct hkResult
{
    int m_value;
};

struct hkSimdFloat32
{
    __m128 m_value;
};

class hkMassProperties
{
};

struct hkStridedVertices
{
    char m_padding[8];
    const float* m_vertices;
    int m_count;
    int m_stride;
};

extern "C" void FUN_141766d80(hkResult* result, const float** vertices, float scale, hkMassProperties* mass);
extern "C" void FUN_141765270(hkMassProperties* mass, const hkSimdFloat32& density);

struct Frame
{
    hkResult local;
    char m_padding1[4];
    const float* vertices;
    int count;
    int stride;
    char m_padding2[8];
    hkSimdFloat32 packed;
};

// src: PC_PDB_2019 0x141766e60
hkResult& FUN_141766e60(hkResult& result, const float* vertices, int stride, int count, float density, hkMassProperties& mass)
{
    Frame frame;
    frame.packed.m_value = _mm_shuffle_ps(_mm_load_ss(&density), _mm_load_ss(&density), 0);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(frame.packed.m_value, zero))
    {
        result.m_value = 1;
        return result;
    }
    if (count < 1)
    {
        result.m_value = 1;
        return result;
    }
    frame.vertices = vertices;
    frame.count = count;
    frame.stride = stride;
    FUN_141766d80(&frame.local, &frame.vertices, 0.0f, &mass);
    FUN_141765270(&mass, frame.packed);
    result.m_value = frame.local.m_value;
    return result;
}
}   // namespace f4m_141766e60
