// src/f4staging/f4blk_140050000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400531b0
namespace f4m_1400531b0 {
struct Caps { float* d; void** b; int* e; void** a; float* c; };
extern float DAT_142c48d68;
void FUN_140053cb0(void*, const Caps&);
void FUN_1400531b0(void* a, void* b, float c, float d, int e) {
    if (a) {
        if (b || c != DAT_142c48d68 || d != DAT_142c48d68) {
            Caps caps = { &d, &b, &e, &a, &c };
            FUN_140053cb0(a, caps);
        }
    }
}
}   // namespace f4m_1400531b0
