// src/f4staging/f4blk_141b00000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141b04da0
namespace f4m_141b04da0 {
struct ProcessBuffer {
  float *samples;
  unsigned flags;
  unsigned frames;
};

struct BSOverdrive_XAPO {
  void *effectState[6];
  unsigned channels;
  float inputGain, outputGain, lower, upper, curvature, linearGain;
  void Process(unsigned inputs, const ProcessBuffer *input, unsigned outputs,
               ProcessBuffer *output, int enabled);
};

// src: RTTI BSOverdrive_XAPO and its XAPO processing slot
void BSOverdrive_XAPO::Process(unsigned inputs, const ProcessBuffer *input,
                               unsigned outputs, ProcessBuffer *output,
                               int enabled) {
  if (!enabled || !inputs || !input || input->flags != 1)
    return;
  float *sample = input->samples;
  unsigned count = input->frames * channels;
  for (unsigned i = 0; i < count; ++i, ++sample) {
    float &current = *sample;
    float x = *sample; x *= inputGain;
    float magnitude = fabsf(x);
    float y;
    if (magnitude < lower) {
      y = x * linearGain;
    } else if (magnitude > upper) {
      y = x < 0.0f ? -1.0f : 1.0f;
    } else {
      magnitude -= lower;
      float curve = (magnitude * curvature - 2.0f) * magnitude - upper;
      y = x < 0.0f ? curve : -curve;
    }
    current = y * outputGain;
  }
}
}   // namespace f4m_141b04da0
