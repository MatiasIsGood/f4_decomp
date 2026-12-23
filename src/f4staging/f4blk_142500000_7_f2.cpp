// src/f4staging/f4blk_142500000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142507e30
namespace f4m_142507e30 {
struct Point3 { float x, y, z; };
extern const Point3 DAT_145c08da0;
struct __declspec(align(16)) PathVector {
    float x, y, z, w;
    PathVector(const Point3& p) : x(p.x), y(p.y), z(p.z) {}
    __m128 packed() const { return _mm_load_ps(&x); }
};
struct MovementPath {
    char pathState[0xa0];
    unsigned count;
    bool FUN_14249df60(float parameter, float distance, bool forward, float* sampledParameter,
                       PathVector* position, float scale);
};
struct PathRequest {
    char requestState[0x83];
    unsigned char flags;
    bool isDirect() const { return (flags & 3) == 1; }
};
struct Endpoint;
struct EndpointOps {
    void* baseMethods[8];
    bool (*get)(Endpoint*, PathVector&, float&);
};
struct Endpoint { EndpointOps* ops; };
struct PathParameters {
    char state[8];
    float parameter;
};
struct PathFollower {
    char baseState[0x10];
    void* agent;
    char movementState[0x10];
    Endpoint endpoint;
    char queryState[0x90-0x30];
    char step[0x138-0x90];
    PathParameters parameters;
    char followState[0x1a8-0x144];
    unsigned mode;
    PathRequest* request;
    MovementPath* path;
    char cache[0x18];
    void* activeStep;
    char stepState[4];
    float parameter, speed;
    char speeds[0xc];
    bool enabled;
};
extern bool FUN_1424cbb70(void*);
extern void FUN_142568190(void*, const PathVector&, float, bool, float, PathParameters*, bool);

static float distanceSquared(__m128 difference) {
    __m128 squares = _mm_mul_ps(difference, difference);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    return _mm_cvtss_f32(_mm_shuffle_ps(squares, squares, 0));
}

void FUN_142507e30(PathFollower* follower, const PathVector& position) {
    float parameter = follower->parameter;
    if (follower->request && follower->path && !follower->request->isDirect()) {
        PathVector sampled(DAT_145c08da0), end(DAT_145c08da0);
        float tolerance = 10.f;
        float result = parameter;
        if (follower->path->FUN_14249df60(parameter, 10.f, false, &result, &sampled, 1.f)) {
            parameter = result;
        } else if (follower->endpoint.ops->get(&follower->endpoint, end, tolerance)) {
            float distance;
            if (FUN_1424cbb70(follower->agent)) {
                __m128 delta = _mm_sub_ps(end.packed(), position.packed());
                float y = delta.m128_f32[1];
                float x = delta.m128_f32[0];
                distance = y * y + x * x;
            } else {
                distance = distanceSquared(_mm_sub_ps(end.packed(), position.packed()));
            }
            if (distance < (tolerance + 10.f) * (tolerance + 10.f))
                parameter = 0.f;
        }
    }
    follower->parameters.parameter = parameter;
    float limit = float(follower->path->count - 1);
    if (follower->request && !follower->request->isDirect())
        limit = follower->parameter;
    FUN_142568190(follower->step, position, follower->speed, follower->enabled, limit, &follower->parameters, true);
    follower->activeStep = follower->step;
    follower->mode = 13;
}
}   // namespace f4m_142507e30
