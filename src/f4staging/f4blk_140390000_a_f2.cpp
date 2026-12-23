// src/f4staging/f4blk_140390000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14039a430
namespace f4m_14039a430 {
struct Color { float r, g, b, a;  };
struct Tint { float amount, r, g, b; };
struct Point { float x, y; };
struct ImageParameters {
    float hdr[9], cinema[3];
    Tint tint;
    float depthOfField[6];
};
void FUN_14284c680(ImageParameters*);
struct ImageLayer : ImageParameters {
    ImageLayer() { FUN_14284c680(this); }
};
struct Track;
struct TrackMethods {
    void* base[41];
    bool (*ColorAt)(Track*, float, void*, Color*);
    void* other[2];
    bool (*FloatAt)(Track*, float, void*, float*);
};
struct Track {
    TrackMethods* methods;
    static void Sample(Track* track, float time, float& value) {
        if (track) track->methods->FloatAt(track, time, 0, &value);
        else value = 0.0f;
    }
};
struct Projection { float position[3], scale; };
struct Camera;
struct CameraMethods { void* base[51]; void (*Update)(Camera*); };
struct Camera { CameraMethods* methods; char state[0x98]; Projection view, projection; };
struct Modifier {
    char form[0x20]; bool animated; float duration;
    char trackInfo[0xc0]; bool useTarget; Point center; char settings[0xc]; bool useFocusTarget; unsigned char flags;
    char data[0x1e];
    Track* hdr[9][2]; Track* unusedHdr[16]; Track* cinema[3][2]; Track* unusedCinema[2];
    Track *blur, *doubleVision, *tint, *fade, *radialStrength, *rampUp, *startRadius, *rampDown, *downStart;
    Track *focusStrength, *focusX, *focusY, *focusDistance, *focusRange, *focusRadius;
};
struct Effects {
    Tint fade; float blur, doubleVision, radialStrength, rampUp, startRadius, rampDown, downStart;
    Point center; float focusStrength; Point focus; float focusDistance, focusRange, flags, focusRadius;
};
extern const float DAT_1436e95e0[2];
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
extern void* DAT_1458ceb28;
extern void* DAT_1467220e8;
bool FUN_14124e7f0(void*, unsigned);
void FUN_1427daf50(Projection*, Point*);
void FUN_1427daf70(Projection*, Point*);
void FUN_1427dafc0(Projection*, Point*);
void FUN_1427dace0(void*, ImageParameters*, ImageParameters*, Effects*, float);

inline void SampleTint(Track* track, float time, float weight, Color& color, Tint& tint) {
    if (track) track->methods->ColorAt(track, time, 0, &color);
    else {
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 0.0f;
    }
    color.a *= weight;
    if (color.a > 1.0f) color.a = 1.0f;
    else if (color.a < 0.0f) color.a = 0.0f;
    tint.amount = color.a;
    tint.r = color.r;
    tint.g = color.g;
    tint.b = color.b;
}

// Samples the two image-space modifier layers and applies their weighted camera effects.
// src: reasoned from the HDR, tint, radial blur and focus tracks
void FUN_14039a430(Modifier* modifier, float elapsed, float weight, Camera* camera) {
    if (modifier->animated) {
        elapsed /= modifier->duration;
        if (elapsed > 1.0f) elapsed = 1.0f;
        else if (elapsed < 0.0f) elapsed = 0.0f;
    } else elapsed = 0.0f;
    ImageLayer layers[2];
    for (int i = 0; i < 9; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            Track* track = modifier->hdr[i][layer];
            if (track) track->methods->FloatAt(track, elapsed, 0, &layers[layer].hdr[i]);
            else layers[layer].hdr[i] = DAT_1436e95e0[layer];
        }
    }
    for (int i = 0; i < 3; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            Track* track = modifier->cinema[i][layer];
            if (track) track->methods->FloatAt(track, elapsed, 0, &layers[layer].cinema[i]);
            else layers[layer].cinema[i] = DAT_1436e95e0[layer];
        }
    }
    Color color = {0.0f, 0.0f, 0.0f, 0.0f};
    Effects effects;
    SampleTint(modifier->tint, elapsed, weight, color, layers[0].tint);
    SampleTint(modifier->fade, elapsed, weight, color, effects.fade);
    float blur, doubleVision, radialStrength, rampUp, startRadius, rampDown, downStart;
    float focusStrength, focusX, focusY, focusDistance, focusRange, focusRadius;
    Track::Sample(modifier->blur, elapsed, blur);
    Track::Sample(modifier->doubleVision, elapsed, doubleVision);
    Track::Sample(modifier->radialStrength, elapsed, radialStrength);
    Track::Sample(modifier->rampUp, elapsed, rampUp);
    Track::Sample(modifier->startRadius, elapsed, startRadius);
    Track::Sample(modifier->rampDown, elapsed, rampDown);
    Track::Sample(modifier->downStart, elapsed, downStart);
    Track::Sample(modifier->focusStrength, elapsed, focusStrength);
    Track::Sample(modifier->focusX, elapsed, focusX);
    Track::Sample(modifier->focusY, elapsed, focusY);
    Track::Sample(modifier->focusDistance, elapsed, focusDistance);
    Track::Sample(modifier->focusRange, elapsed, focusRange);
    Track::Sample(modifier->focusRadius, elapsed, focusRadius);
    blur *= weight;
    if (blur > 7.0f) blur = 7.0f;
    else if (blur < 0.0f) blur = 0.0f;
    effects.blur = blur;
    effects.doubleVision = doubleVision * weight;
    Point center = modifier->center;
    if (modifier->useTarget && camera) {
        camera->methods->Update(camera);
        FUN_1427daf50(&camera->projection, &center);
    } else if (modifier->useTarget) {
        Point middle = {0.5f, 0.5f};
        center = middle;
    }
    effects.radialStrength = radialStrength * weight;
    effects.rampUp = rampUp;
    effects.startRadius = startRadius;
    effects.rampDown = rampDown;
    effects.downStart = downStart;
    effects.center.x = center.x;
    effects.center.y = center.y;
    Point focus = {focusX, focusY};
    center = focus;
    if (modifier->useFocusTarget && camera) {
        camera->methods->Update(camera);
        Projection& p = camera->projection;
        if ((p.position[0] != DAT_145c08da0 || p.position[1] != DAT_145c08da4 || p.position[2] != DAT_145c08da8)
            && p.scale != 0.0f && !FUN_14124e7f0(DAT_1458ceb28, 12)) FUN_1427dafc0(&p, &center);
        else FUN_1427daf70(&camera->view, &center);
    } else if (modifier->useFocusTarget) {
        Point bottom = {0.0f, 1.0f};
        center = bottom;
        focusStrength = 0.0f;
    }
    effects.focusStrength = focusStrength * weight;
    effects.flags = static_cast<float>(modifier->flags);
    effects.focus.x = center.x;
    effects.focus.y = center.y;
    effects.focusDistance = focusDistance;
    effects.focusRange = focusRange;
    effects.focusRadius = focusRadius;
    FUN_1427dace0(DAT_1467220e8, &layers[0], &layers[1], &effects, weight);
}
}   // namespace f4m_14039a430
