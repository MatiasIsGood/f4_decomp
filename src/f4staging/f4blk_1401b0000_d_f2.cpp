// src/f4staging/f4blk_1401b0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1401bd480
namespace f4m_1401bd480 {
// src: RTTI for BGSPrimitiveSphere, reasoned uniform extents from the first
// coordinate.
void SetSphereExtents(void *sphere, const float *extents) {
  float *dimensions =
      reinterpret_cast<float *>(static_cast<uint8_t *>(sphere) + 0xC);
  dimensions[0] = dimensions[1] = dimensions[2] = fabsf(extents[0]);
}
}   // namespace f4m_1401bd480
