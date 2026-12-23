// src/f4staging/f4blk_1407e0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407e0a20
namespace f4m_1407e0a20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

void FUN_1407e34c0(__int64, __int64);

void FUN_1407e0a20(__int64 a0, unsigned char a1, float a2)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1009;
    unsigned char v1010;
    unsigned int v1011;
    float v1012;
    __int64 v1013;
    float v1014;
    float v_lh1;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1037;
    __int64 v1038;
    __int64 v1052;
    __int64 v1053;
    unsigned char v1054;
    __int64 v1068;
    __int64 v1069;
    __int64 t7;
    unsigned char t10;
    __int64 t13;
    int t15;
    unsigned char t18;
    __int64 t21;
    int t23;
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (unsigned int)((unsigned char)(a1));
    v1011 = (unsigned int)((unsigned int)(v1009));
    v1012 = (float)((float)(a2));
    v1013 = (__int64)((__int64)(a0));
    v1014 = (float)((float)0);
    v_lh1 = (float)0;
    if ((unsigned char)(a1) != (unsigned char)0) {
        if (!(v1012 <= v1014)) {
            *(unsigned char*)((char*)((__int64)(a0)) + 191) = (unsigned char)((unsigned char)1);
            goto L1407e0a6e;
        }
    }
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 191) == (unsigned char)(v1011)) goto L1407e0b50;
    *(unsigned char*)((char*)((__int64)(a0)) + 191) = (unsigned char)((unsigned char)(v1011));
    v1012 = (float)(v1014);
    L1407e0a6e:;
    v1015 = (unsigned int)((unsigned int)(v1009));
    if ((unsigned int)*(int*)((char*)((__int64)(a0)) + 40) > v1011) {
        do {
            v1016 = (__int64)(*(__int64*)((char*)(v1013) + 24));
            v1017 = (unsigned int)(v1015);
            v1018 = (__int64)(*(__int64*)((char*)(v1016) + (v1017)*8));
            if (v1018 != (__int64)0) {
                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 40));
                v1011 = (unsigned int)(v1011 | (unsigned int)1);
                if (v1019 != (__int64)0) {
                    t7 = (__int64)((__int64)&*(int*)((char*)(v1019) + 8));
                    _InterlockedIncrement((long*)(t7));
                }
                *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1019);
                v1020 = (__int64)((__int64)&lframe + (__int64)8);
            } else {
                v1011 = (unsigned int)(v1011 | (unsigned int)2);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1009);
                v1020 = (__int64)((__int64)&lframe);
            }
            v1021 = (__int64)(*(__int64*)((char*)(v1020)));
            t10 = (unsigned char)((unsigned char)(v1011) & (unsigned char)2);
            if (t10 != (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
                v1011 = (unsigned int)(v1011 & (unsigned int)(-3));
                if (v1022 != (__int64)0) {
                    t13 = (__int64)((__int64)&*(int*)((char*)(v1022) + 8));
                    t15 = (int)_InterlockedDecrement((long*)(t13));
                    if (t15 == (int)0) {
                        v1023 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
                        (*(__int64*)((char*)(v1023)));
                        ((vc0*)(v1023))->s1();
                    }
                }
            }
            t18 = (unsigned char)((unsigned char)(v1011) & (unsigned char)1);
            if (t18 != (unsigned char)0) {
                v1037 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
                v1011 = (unsigned int)(v1011 & (unsigned int)(-2));
                if (v1037 != (__int64)0) {
                    t21 = (__int64)((__int64)&*(int*)((char*)(v1037) + 8));
                    t23 = (int)_InterlockedDecrement((long*)(t21));
                    if (t23 == (int)0) {
                        v1038 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
                        (*(__int64*)((char*)(v1038)));
                        ((vc1*)(v1038))->s1();
                    }
                }
            }
            if (v1021 != (__int64)0) {
                v1052 = (__int64)(*(__int64*)((char*)(v1021)));
                v1053 = (__int64)(v1021);
                v1054 = (unsigned char)((unsigned char)(v1010) == (unsigned char)0);
                ((void (*)(__int64, unsigned char))(*(__int64*)((char*)(v1052) + 360)))((__int64)(v1053), (unsigned char)(v1054));
                v1068 = (__int64)((__int64)&v_lh1);
                v1069 = (__int64)(v1021);
                v_lh1 = (float)(v1012);
                FUN_1407e34c0((__int64)(v1069), (__int64)(v1068));
            }
            v1015 = (unsigned int)(v1015 + (unsigned int)1);
        } while (v1015 < (unsigned int)*(int*)((char*)(v1013) + 40));
    }
    L1407e0b50:;
    return;
}
}   // namespace f4m_1407e0a20
