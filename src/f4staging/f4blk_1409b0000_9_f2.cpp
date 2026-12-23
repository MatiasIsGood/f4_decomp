// src/f4staging/f4blk_1409b0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409b9dd0
namespace f4m_1409b9dd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual int s2(__int64);
    ~vc0() throw() {}
};

extern float DAT_142c4b1f4;
extern float DAT_143724860;
extern float DAT_145ac7a08;
void FUN_14000d7d0(void*, void*);
unsigned int FUN_1409bba50();

void FUN_1409b9dd0(__int64 a0, __int64 a1)
{
    __int64 self = a0;
    FUN_14000d7d0((void*)(self + 0x20), (void*)(a1 + 8));
    __int64 spPath = *(__int64*)(self + 0x20);
    unsigned int index = 0;
    unsigned char found = 0;
    if (*(unsigned int*)(spPath + 0xa0) > index) {
        for (;;) {
            if (found) goto L_77;
            __int64 array = *(__int64*)(spPath + 0x90);
            uint64_t offset = (uint64_t)index * 9;
            __int64 elem = *(__int64*)(array + offset * 8 + 0x30);
            if (elem != 0) {
                int r = ((vc0*)elem)->s2(spPath);
                unsigned int c = FUN_1409bba50();
                if (r == c) {
                    found = 1;
                    goto advance;
                }
            }
            found = 0;
        advance:
            spPath = *(__int64*)(self + 0x20);
            index++;
            if (index < *(unsigned int*)(spPath + 0xa0)) continue;
            break;
        }
    }
    if (!found) goto L_a7;
L_77:
    {
        float f = DAT_142c4b1f4;
        if (f < *(float*)(self + 0x3c)) goto end;
        if (f < *(float*)(self + 0x34)) goto end;
        float v1 = DAT_143724860;
        float v0 = DAT_145ac7a08;
        *(float*)(self + 0x38) = v0;
        *(float*)(self + 0x3c) = v1;
        goto end;
    }
L_a7:
    *(int*)(self + 0x38) = -8388609;
    *(int*)(self + 0x3c) = -8388609;
end:
    ;
}
}   // namespace f4m_1409b9dd0
