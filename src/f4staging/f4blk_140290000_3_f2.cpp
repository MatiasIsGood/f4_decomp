// src/f4staging/f4blk_140290000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140293340
namespace f4m_140293340 {
class TESRegionNoiseFunction {
public:
    virtual ~TESRegionNoiseFunction();
    unsigned short sPersistence;
    unsigned short sOctaves;

private:
    static float CosineInterpolate(float afVal1, float afVal2, float afFrac);
};

// src: PC_PDB_2019 0x140293340
float TESRegionNoiseFunction::CosineInterpolate(float afVal1, float afVal2, float afFrac)
{
    if (afFrac <= 0.0f)
        return afVal1;
    if (afFrac >= 1.0f)
        return afVal2;
    float fFactor = (1.0f - cosf(afFrac * 3.1415927f)) * 0.5f;
    return afVal1 * (1.0f - fFactor) + afVal2 * fFactor;
}
}   // namespace f4m_140293340

// @f4 0x1402937a0
namespace f4m_1402937a0 {
extern const float DAT_142c48d60;
struct HomogeneousPoint {
  float x;
  float y;
  float z;
};
extern void FUN_140293870(void *owner, float x, float y, bool first,
                          bool second);
// src: reasoned — normalizes a homogeneous point before forwarding its planar
// coordinates.
void ForwardNormalizedPoint(void *owner, const HomogeneousPoint *point,
                            bool first, bool second) {
  if (point->z != 0.0f) {
    float inverse = DAT_142c48d60 / point->z;
    FUN_140293870(owner, inverse * point->x, inverse * point->y, first, second);
  } else {
    FUN_140293870(owner, point->x, point->y, first, second);
  }
}
}   // namespace f4m_1402937a0
