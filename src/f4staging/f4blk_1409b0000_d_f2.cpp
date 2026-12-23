// src/f4staging/f4blk_1409b0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409bdf80
namespace f4m_1409bdf80 {
extern "C" float FUN_142936c80(float x);
extern "C" float DAT_143757e54;
extern "C" float DAT_142c48d60;

extern "C" void FUN_1409bdf80(void* self, float* outSin, float* outCsc)
{
    float angle = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = FUN_142936c80(DAT_143757e54 * angle);
    *outSin = s;
    float csc = 0.0f;
    if (s != 0.0f) {
        csc = DAT_142c48d60 / s;
    }
    *outCsc = csc;
}
}   // namespace f4m_1409bdf80

// @f4 0x1409bdfd0
namespace f4m_1409bdfd0 {
extern "C" float FUN_142936c80(float x);

extern "C" float DAT_143757e54;
extern "C" float DAT_143757e3c;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143757e48;

extern "C" void FUN_1409bdfd0(void* self)
{
    float angle = DAT_143757e54 * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = FUN_142936c80(angle);
    DAT_143757e3c = s;
    if (s != 0.0f) {
        DAT_143757e48 = DAT_142c48d60 / s;
    } else {
        DAT_143757e48 = 0.0f;
    }
}
}   // namespace f4m_1409bdfd0
