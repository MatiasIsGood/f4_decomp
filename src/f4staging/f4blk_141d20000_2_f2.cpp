// src/f4staging/f4blk_141d20000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141d22af0
namespace f4m_141d22af0 {
// Radical inverse (van der Corput) of index in the given base.
float FUN_141d22af0(float base, float index)
{
    float result = 0.0f;
    float step = 1.0f / base;
    float scale = step;
    while (index > 0.0f)
    {
        result += fmodf(index, base) * scale;
        index = floorf(index * step);
        scale *= step;
    }
    return result;
}
}   // namespace f4m_141d22af0

// @f4 0x141d22bd0
namespace f4m_141d22bd0 {
struct CameraPoint {
    float x, y, z;
    CameraPoint& operator=(const CameraPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct CameraAxis {
    float x, y, z, w;
    CameraPoint point() const {
        CameraPoint result = {x, y, z};
        return result;
    }
    __m128 direction() const { return _mm_setr_ps(x, y, z, 0.0f); }
};
struct CameraFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
};
struct Camera {
    char nodeState[0x70];
    CameraAxis rotation[3];
    CameraPoint position;
    char transformState[0x160 - 0xac];
    CameraFrustum frustum;
};
struct Matrix {
    __m128 row[4];
    Matrix& operator=(const Matrix& other) {
        row[0] = other.row[0];
        row[1] = other.row[1];
        row[2] = other.row[2];
        row[3] = other.row[3];
        return *this;
    }
};
struct CameraState {
    float viewport[4], depthRange[2];
    __m128 up, right, direction;
    Matrix view, projection, viewProjection, unjittered;
    Matrix currentUnjittered, previousUnjittered, inverseFirstPerson;
    CameraPoint posAdjust, currentPosAdjust, previousPosAdjust;
    const Camera* referenceCamera;
    bool useJitter;
};
struct GraphicsState {
    unsigned frame;
    float offsetX, offsetY;
    char frameState[0x78 - 12];
    unsigned width, height;
    char screenState[0xa8 - 0x80];
    unsigned taaState;
};
extern const __m128 DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0;
extern float DAT_143850cb8, DAT_143850cbc;
extern Matrix FUN_140189d30(const Matrix&, const Matrix&);
extern void FUN_141d216f0(GraphicsState*, Matrix&, Matrix&, Matrix&, const CameraPoint&,
                          const CameraPoint&, const CameraPoint&, const CameraFrustum&);

// src: reasoned from the graphics camera state fields and temporal jitter update.
void UpdateCameraState(GraphicsState* state, CameraState& output, const Camera& camera, bool useJitter) {
    output.up = camera.rotation[1].direction();
    output.right = camera.rotation[2].direction();
    output.direction = camera.rotation[0].direction();
    FUN_141d216f0(state, output.view, output.projection, output.viewProjection,
                  camera.rotation[0].point(), camera.rotation[1].point(),
                  camera.rotation[2].point(), camera.frustum);
    output.unjittered = output.viewProjection;
    if (state->taaState && useJitter) {
        Matrix shift = {{DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0,
                         _mm_set_ps(1.0f, 0.0f,
                                    (float(state->height) / floorf(float(state->height) * DAT_143850cbc)) * state->offsetY,
                                    (float(state->width) / floorf(float(state->width) * DAT_143850cb8)) * state->offsetX)}};
        output.projection = FUN_140189d30(output.projection, shift);
        output.viewProjection = FUN_140189d30(output.view, output.projection);
    }
    output.posAdjust = camera.position;
    output.referenceCamera = &camera;
    output.useJitter = useJitter;
}
}   // namespace f4m_141d22bd0
