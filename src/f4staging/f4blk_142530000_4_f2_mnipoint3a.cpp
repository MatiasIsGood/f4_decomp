// src/f4staging/f4blk_142530000_4_f2_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include <math.h>

// @f4 0x142534790
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_142534790 {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DAT_142c4a520;
static inline float VectorLength(__m128 vector) {
    __m128 squares = _mm_mul_ps(vector, vector);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x66);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    __m128 sum = _mm_add_ss(squares, yz);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 result = _mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length);
    return result.m128_f32[0];
}

struct BSPathingFaceTarget {
    void ComputeTargetAngle(const NiPoint3A &, const NiPoint3A &, const NiPoint3A &,
                            const NiPoint3A &, NiPoint3 &, bool) const;
    enum FACE_TARGET_TYPE { None, Angle, FacePoint, FacePointXY };
    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
};

extern float DAT_1438a7da8;
extern const float DAT_142c49dd8;
extern float NiASin(float);
extern void BSWrap(float &, float, float);

// src: PC_PDB_2019 0x142534790
void BSPathingFaceTarget::ComputeTargetAngle(const NiPoint3A &arSourceLocationC,
                                             const NiPoint3A &arSourceOrientationC,
                                             const NiPoint3A &arActorLocationC,
                                             const NiPoint3A &arActorEulerC, NiPoint3 &arRetAngle,
                                             bool abAllowRoll) const {
    float initialHeading = arActorEulerC.z;
    arRetAngle.x = 0;
    arRetAngle.y = 0;
    arRetAngle.z = initialHeading;
    switch (eType) {
    case FacePoint:
    case FacePointXY: {
        __declspec(align(16)) NiPoint3A sourcLocAdj;
        sourcLocAdj = _mm_load_ps(&arSourceLocationC.x);
        float dx = Point.x - arActorLocationC.x;
        __m128 actor = _mm_load_ps(&arActorLocationC.x);
        __m128 separation = _mm_sub_ps(arSourceLocationC, actor);
        __declspec(align(16)) NiPoint3A sourceOrientAdj;
        sourceOrientAdj = _mm_load_ps(&arSourceOrientationC.x);
        float dy = Point.y - arActorLocationC.y;
        float distance = sqrtf(dx * dx + dy * dy);
        float y = separation.m128_f32[1];
        float x = separation.m128_f32[0];
        float limit = sqrtf(y * y + x * x) * DAT_1438a7da8;
        if (!(distance > limit)) {
            sourcLocAdj = actor;
            sourceOrientAdj = arActorEulerC;
        }

        __declspec(align(16)) NiPoint3A vec;
        vec.x = Point.x - sourcLocAdj.x;
        vec.y = Point.y - sourcLocAdj.y;
        vec.z = Point.z - sourcLocAdj.z;
        float length = VectorLength(_mm_load_ps(&vec.x));
        if (length >= 0.1f) {
            float angle = arActorEulerC.z - sourceOrientAdj.z;
            float pi;
            if (vec.x != 0 || vec.y != 0) {
                float yaw = vec.GetZAngleFromVector();
                pi = DAT_142c49dd8;
                arRetAngle.z = angle + yaw;
                BSWrap(arRetAngle.z, -3.14159265f, pi);
            } else {
                pi = DAT_142c49dd8;
            }
            const unsigned &type = eType;
            if (type == FacePoint) {
                float pitch = -NiASin(vec.z / length);
                if (abAllowRoll) {
                    arRetAngle.x = fabsf(cosf(angle)) * pitch;
                    arRetAngle.y = fabsf(sinf(angle)) * pitch;
                    BSWrap(arRetAngle.y, -3.14159265f, pi);
                } else {
                    arRetAngle.x = pitch;
                }
                BSWrap(arRetAngle.x, -3.14159265f, pi);
            }
        }
    } break;
    case Angle:
        arRetAngle.z = fAngle;
        break;
    }
}
}   // namespace f4m_142534790
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
