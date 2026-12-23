// src/f4staging/f4blk_1424d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1424df6b0
namespace f4m_1424df6b0 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_1438a3fb0[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_145aa4288[];
__int64 FUN_1400f5350(__int64);
__int64 FUN_1401d2d00(__int64, int, int);
__int64 FUN_14073dab0(__int64);
__int64 FUN_141b0e470(__int64);
void FUN_141b0f450(__int64, __int64);
int FUN_141b10d80(__int64, __int64, int, int);
int FUN_1424df8c0(__int64, __int64);
void FUN_1424e3b50(__int64);

struct AllocFunctor {
    void* vtable;    // +0x0
    void* allocator; // +0x8
    AllocFunctor(void* a) : vtable((void*)DAT_142c49db8), allocator(a) {}
};

struct ZeroPair {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    ZeroPair() : a(0), b(0), c(0) {}
};

struct HeapPair {
    void* heap;
    uint64_t z;
    HeapPair(void* h) : heap(h), z(0) {}
};

void FUN_1424df6b0(__int64 a0, __int64 a1)
{
    struct { __int64 q[12]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1012;
    unsigned int v1013;
    unsigned int v1018;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v_lh0;
    __int64 v1046;
    __int64 v1048;
    __int64 v1049;
    __int64 v1063;
    __int64 v1068;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1095;
    unsigned int v1096;
    unsigned int v1097;
    unsigned int v1098;
    unsigned int v1099;
    unsigned int v1100;
    unsigned int v1101;
    __int64 v1102;
    __int64 v1107;
    __int64 v1116;
    __int64 v1117;
    unsigned int v1122;
    __int64 v1131;
    __int64 v1136;
    __int64 v1145;
    __int64 v1146;
    __int64 v1162;
    __int64 t6;
    __int64 t9;
    int t11;
    unsigned char t14;
    v1007 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 16));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a1) + (__int64)24);
    new ((AllocFunctor*)&lframe) AllocFunctor((void*)a1);
    v1012 = (__int64)((__int64)&lframe);
    v1013 = (unsigned int)((int)8);
    v1018 = (int)FUN_141b10d80((__int64)(v1010), (__int64)(v1012), (int)((int)(v1007)), (int)((int)(v1013)));
    if (v1018 != (unsigned int)(-1)) {
        v1027 = (unsigned int)(v1018);
        v1028 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        t6 = (__int64)(v1027 << (int)3);
        v1029 = (__int64)(v1028 + t6);
        if (v1029 != (__int64)0) {
            v1030 = (__int64)(*(__int64*)((char*)(v1008)));
            *(__int64*)((char*)(v1029)) = (__int64)(v1030);
            v1031 = (__int64)(*(__int64*)((char*)(v1008)));
            if (v1031 != (__int64)0) {
                t9 = (__int64)((__int64)&*(int*)((char*)(v1031) + 48));
                t11 = (int)_InterlockedIncrement((long*)(t9));
            }
        }
    }
    v1032 = (__int64)(*(__int64*)((char*)(v1008)));
    v1037 = (__int64)FUN_14073dab0((__int64)(v1032));
    v_lh0 = (__int64)(v1037);
    if (v1037 != (__int64)0) {
        t14 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1037) + 64) & (unsigned char)1);
        if (t14 == (unsigned char)0) {
            v1046 = (__int64)((__int64)DAT_1438a3fb0);
            new ((ZeroPair*)((char*)&lframe + 60)) ZeroPair();
            *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1046);
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1048 = (__int64)((__int64)DAT_1438cce00);
                v1049 = (__int64)((__int64)DAT_1438cc980);
                FUN_141b0f450((__int64)(v1049), (__int64)(v1048));
            }
            v1063 = (__int64)((__int64)DAT_1438cc980);
            v1068 = (__int64)FUN_141b0e470((__int64)(v1063));
            v1077 = (__int64)((__int64)(*(__int64*)DAT_145aa4288));
            new ((HeapPair*)((char*)&lframe + 80)) HeapPair((void*)v1068);
            v1078 = (__int64)(*(__int64*)((char*)(v1077) + 88));
            v1079 = (__int64)((__int64)&v_lh0);
            *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1079);
            v1080 = (__int64)((__int64)&lframe + (__int64)48);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1008);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1009);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1080);
            if (v1078 != (__int64)0) {
                v1081 = (__int64)((__int64)&lframe + (__int64)16);
                FUN_1424df8c0((__int64)(v1081), (__int64)(v1078));
            } else {
                v1095 = (__int64)(*(__int64*)((char*)(v1077) + 24));
                v1096 = (unsigned int)(*(int*)((char*)(v1095) + 16));
                v1097 = (unsigned int)((int)1);
                v1098 = (unsigned int)((unsigned int)0);
                if (v1096 != (unsigned int)0) {
                    do {
                        if (v1097 != (unsigned int)1) goto L1424df861;
                        v1099 = (unsigned int)((unsigned int)0);
                        if (v1096 != (unsigned int)0) {
                            L1424df800:;
                            if (v1097 == (unsigned int)1) {
                                v1100 = (unsigned int)(v1099);
                                v1101 = (unsigned int)(v1098);
                                v1102 = (__int64)(v1095);
                                v1107 = (__int64)FUN_1401d2d00((__int64)(v1102), (int)((int)(v1101)), (int)((int)(v1100)));
                                v1116 = (__int64)(*(__int64*)((char*)(v1107)));
                                if (v1116 != (__int64)0) {
                                    if ((unsigned char)*(unsigned char*)((char*)(v1116) + 68) == (unsigned char)8) {
                                        v1117 = (__int64)((__int64)&lframe + (__int64)16);
                                        v1122 = (int)FUN_1424df8c0((__int64)(v1117), (__int64)(v1116));
                                        v1097 = (unsigned int)(v1122);
                                    }
                                }
                                v1099 = (unsigned int)(v1099 + (unsigned int)1);
                                if (v1099 < (unsigned int)*(int*)((char*)(v1095) + 16)) goto L1424df800;
                            }
                        }
                        v1096 = (unsigned int)(*(int*)((char*)(v1095) + 16));
                        v1098 = (unsigned int)(v1098 + (unsigned int)1);
                    } while (v1098 < v1096);
                    if (v1097 != (unsigned int)1) goto L1424df861;
                }
                v1131 = (__int64)(v1077);
                v1136 = (__int64)FUN_1400f5350((__int64)(v1131));
                if (v1136 != (__int64)0) {
                    if ((unsigned char)*(unsigned char*)((char*)(v1136) + 68) == (unsigned char)8) {
                        v1145 = (__int64)((__int64)&lframe + (__int64)16);
                        v1146 = (__int64)(v1136);
                        FUN_1424df8c0((__int64)(v1145), (__int64)(v1146));
                    }
                }
                L1424df861:;
            }
            v1162 = (__int64)((__int64)&lframe + (__int64)56);
            FUN_1424e3b50((__int64)(v1162));
        }
    }
    return;
}
}   // namespace f4m_1424df6b0
