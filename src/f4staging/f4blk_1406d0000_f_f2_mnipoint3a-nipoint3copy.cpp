// src/f4staging/f4blk_1406d0000_f_f2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "Actor.h"

// @f4 0x1406df3b0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1406df3b0 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float DAT_142c4b1b8, DAT_145a05380, DAT_14373dae0;
extern const __m128 DAT_142c4a520, DAT_142c5af30, DAT_142c5aed0;

// The movement interface leaves slots 5 and 8 untyped. They return speed and fill a rotation vector.
struct MotionMethods
{
    void* methods[5];
    float (*speed)(const IMovementState*);
    void* directionMethods[2];
    void (*angularVelocity)(const IMovementState*, NiPoint3&);
};

struct __declspec(align(16)) Velocity
{
    NiPoint3A angles;
    float speed;
};
// GetDirectionAngles takes the movement interface before its angle output and heading flag.
extern void FUN_1424cb2c0(const IMovementState*, NiPoint3&, bool);
namespace MovementUtils { void ComputeDirectionFromEulerAngles(const NiPoint3&, NiPoint3&); }
namespace DirectX { void XMScalarSinCos(float*, float*, float); }

static inline __m128 unitVector(__m128 v)
{
    __m128 sum = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(sum, sum, 0x99);
    sum = _mm_add_ss(sum, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    sum = _mm_add_ss(sum, yz);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    return _mm_and_ps(_mm_and_ps(_mm_div_ps(v, length), _mm_cmpneq_ps(length, _mm_setzero_ps())),
                      _mm_cmpneq_ps(length, DAT_142c4a520));
}

struct MotionVector {
    __m128 v;
    MotionVector(__m128 a) : v(a) {}
    operator __m128() const { return v; }
    MotionVector operator*(MotionVector b) const { return _mm_mul_ps(v, b.v); }
    MotionVector operator+(MotionVector b) const { return _mm_add_ps(v, b.v); }
};

// src: PC_PDB_2019 0x1406df3b0
void CalculateAnticipatedTargetLocation(const Actor& arTarget, float aTimeDelta, float aMinDistance,
                                        NiPoint3A& arAnticipatedLocation)
{
    arAnticipatedLocation = arTarget.data.Location;
    if (aTimeDelta > 0)
    {
        const IMovementState& motion = arTarget;
        const MotionMethods* const& methods = *reinterpret_cast<const MotionMethods* const*>(&motion);
        float speed = methods->speed(&motion);
        float required = aMinDistance / aTimeDelta;
        speed = speed > required ? speed : required;
        if (speed >= DAT_142c4b1b8)
        {
            __declspec(align(16)) NiPoint3A angular(NiPoint3::ZERO);
            methods->angularVelocity(&motion, angular);
            float rotationalSpeed = angular.z;
            Velocity movement_WS;
            {
                __declspec(align(16)) NiPoint3A targetDirection_WS;
                FUN_1424cb2c0(&motion, targetDirection_WS, true);
                movement_WS.speed = speed;
                movement_WS.angles = static_cast<const NiPoint3&>(targetDirection_WS);
            }
            __declspec(align(16)) NiPoint3A movementVector_WS(NiPoint3::ZERO);
            float moveX = movementVector_WS.x, moveY = movementVector_WS.y;
            if (speed > 0)
            {
                MovementUtils::ComputeDirectionFromEulerAngles(movement_WS.angles, movementVector_WS);
                moveX = movementVector_WS.x * movement_WS.speed;
                moveY = movementVector_WS.y * movement_WS.speed;
            }
            movementVector_WS.y = moveY;
            movementVector_WS.x = moveX;
            movementVector_WS.z = 0;
            float turn = fabsf(rotationalSpeed);
            if (turn < DAT_145a05380)
                arAnticipatedLocation = MotionVector(_mm_load_ps(&arAnticipatedLocation.x)) +
                    _mm_mul_ps(_mm_load_ps(&movementVector_WS.x), _mm_set1_ps(aTimeDelta));
            else
            {
                float angle = rotationalSpeed * aTimeDelta, period = DAT_14373dae0;
                if (period >= 0)
                {
                    if (angle > period)
                        angle = fmodf(angle, period);
                    else if (angle < 0)
                        angle = fmodf(angle, period) + period;
                }
                float radius = speed / turn;
                __declspec(align(16)) NiPoint3A accelerationVector;
                float ny = rotationalSpeed > 0 ? -movementVector_WS.x : movementVector_WS.x;
                float nx = rotationalSpeed > 0 ? movementVector_WS.y : -movementVector_WS.y;
                accelerationVector.y = ny;
                accelerationVector.x = nx;
                accelerationVector.z = 0;
                __m128 unit = unitVector(accelerationVector);
                NiPoint3A center;
                center = MotionVector(_mm_load_ps(&arAnticipatedLocation.x)) +
                         _mm_mul_ps(unit, _mm_set1_ps(radius));
                float sine, cosine;
                DirectX::XMScalarSinCos(&sine, &cosine, -angle);
                MotionVector x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
                MotionVector y = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DAT_142c5af30);
                __m128 radial = (MotionVector(_mm_shuffle_ps(unit, unit, 0x55)) * y +
                                 MotionVector(_mm_shuffle_ps(unit, unit, 0)) * x) +
                                MotionVector(_mm_shuffle_ps(unit, unit, 0xaa)) * MotionVector(DAT_142c5aed0);
                arAnticipatedLocation = _mm_add_ps(_mm_mul_ps(radial, _mm_set1_ps(-radius)), center);
            }
        }
    }
}
}   // namespace f4m_1406df3b0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
