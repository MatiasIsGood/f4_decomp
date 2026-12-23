// src/f4staging/f4blk_140ca0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140cad1b0
namespace f4m_140cad1b0 {
class NiPoint2 {
public:
    float x;
    float y;
};

extern unsigned DAT_145a6bcb4;
extern float DAT_145a6bcb0;
extern NiPoint2 DAT_145a6bcb8;
extern NiPoint2 DAT_145a6bcc0;
extern NiPoint2 DAT_145a6bcc8;

class BGSChargenUtils {
public:
    static bool ConvertWeightToTriangleCoord(NiPoint2& arkOutCoords, const NiPoint3& arkInWeight);
};

// src: PC_PDB_2019 0x140cad1b0
bool BGSChargenUtils::ConvertWeightToTriangleCoord(NiPoint2& arkOutCoords, const NiPoint3& arkInWeight)
{
    float fHeight;
    if (!(DAT_145a6bcb4 & 1)) {
        DAT_145a6bcb4 |= 1;
        fHeight = 3.0f / (sqrtf(3.0f) * 2.0f);
        DAT_145a6bcb0 = fHeight;
    } else {
        fHeight = DAT_145a6bcb0;
    }
    if (!(DAT_145a6bcb4 & 2)) {
        DAT_145a6bcb4 |= 2;
        DAT_145a6bcb8.x = 0.0f;
        DAT_145a6bcb8.y = fHeight;
    }
    if (!(DAT_145a6bcb4 & 4)) {
        DAT_145a6bcb4 |= 4;
        DAT_145a6bcc0.x = 0.5f;
        DAT_145a6bcc0.y = 0.0f;
    }
    if (!(DAT_145a6bcb4 & 8)) {
        DAT_145a6bcb4 |= 8;
        DAT_145a6bcc8.x = 1.0f;
        DAT_145a6bcc8.y = fHeight;
    }
    arkOutCoords.x = DAT_145a6bcb8.x * arkInWeight.x + DAT_145a6bcc0.x * arkInWeight.y + DAT_145a6bcc8.x * arkInWeight.z;
    arkOutCoords.y = DAT_145a6bcb8.y * arkInWeight.x + DAT_145a6bcc0.y * arkInWeight.y + DAT_145a6bcc8.y * arkInWeight.z;
    return arkOutCoords.x >= -0.0001f && arkOutCoords.x <= 1.0001f && arkOutCoords.y >= -0.0001f && arkOutCoords.y <= fHeight + 0.0001f;
}
}   // namespace f4m_140cad1b0

// @f4 0x140cad300
namespace f4m_140cad300 {
typedef uint64_t code_t(...);




float FUN_140cad300(float *a1)
{
  float f1;
  float f2;
  
  f2 = *a1;
  if (!(0.5 < f2)) {
    f2 = (float)(f2 - a1[1] * 0.25);
  } else {
    f2 = (float)((f2 * 1.5 - a1[1] * 0.25) - 0.25);
  }
  f1 = 1.0;
  if ((f2 <= 1.0) && (f1 = 0.0, 0.0 <= f2)) {
    f1 = f2;
  }
  return f1;
}
}   // namespace f4m_140cad300
