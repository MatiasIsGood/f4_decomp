// src/f4staging/f4blk_1401e0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1401e2570
namespace f4m_1401e2570 {
struct Offset2 {
    float x, y;
};
struct AnimatedOffsets {
    Offset2 offset;
    float impulseOutput, scale, phase, phaseRate, waveAmplitude, waveFrequency;
    float shortMin, shortMax, longMin, longMax, extraFrequency, extraBias;
    float intervalMin, intervalMax, reserved, impulse, decay, waveTime;
    float interval, toggleTime, delay, amplitude, duration, delayRate, elapsed;
    bool alternate;
};
extern float DAT_145b5b6d4;
extern float FUN_141b12e50(float minimum, float maximum);
extern float FUN_141b12ec0();
extern float FUN_141cd3650(float angle);

void FUN_1401e2570(AnimatedOffsets *state) {
    const float dt = DAT_145b5b6d4;
    state->elapsed += dt;
    if (state->impulse > 0.0f)
        state->impulse -= dt * state->decay;
    if (state->impulse < 0.0f)
        state->impulse = 0.0f;
    if (state->interval <= 0.0f) {
        state->interval = FUN_141b12e50(state->intervalMin, state->intervalMax);
        state->phase = -0.5f;
    }
    if (state->phase >= -0.5f) {
        state->phase += dt * state->phaseRate;
        if (state->phase > 1.5f)
            state->phase = -1.0f;
    } else {
        state->interval -= dt;
    }
    state->toggleTime -= dt;
    if (state->toggleTime <= 0.0f) {
        state->alternate = !state->alternate;
        state->toggleTime = state->alternate ? FUN_141b12e50(state->longMin, state->longMax)
                                              : FUN_141b12e50(state->shortMin, state->shortMax);
        if (!state->alternate && FUN_141b12ec0() < 0.15f) {
            state->impulse = 0.25f;
            state->decay = 2.0f;
        }
    }
    if (state->waveTime >= 0.0f)
        state->waveTime += dt * 64.0f;
    if (state->waveTime >= state->duration)
        state->waveTime = -1.0f;
    if (state->delay > 0.0f) {
        state->delay -= dt * state->delayRate;
        if (state->delay <= 0.0f) {
            state->waveTime = 0.0f;
            state->amplitude = 0.2f;
            state->duration = 16.0f;
            state->delay = 0.0f;
        }
    }
    state->impulseOutput = state->impulse * 4.0f;
    float y = fmodf(state->delay, 1.0f);
    if (state->waveTime >= 0.0f)
        y -= sinf(state->waveTime) * (state->duration - state->waveTime) / state->duration * state->amplitude;
    Offset2 offset = {0.0f, y};
    state->offset = offset;
    state->scale = 1.0f + FUN_141cd3650(state->waveFrequency * state->elapsed) * state->waveAmplitude;
    if (state->alternate)
        state->scale += FUN_141cd3650(state->extraFrequency * state->elapsed) + state->extraBias;
}
}   // namespace f4m_1401e2570
