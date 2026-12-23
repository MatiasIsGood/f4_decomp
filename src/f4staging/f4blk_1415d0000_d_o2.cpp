// src/f4staging/f4blk_1415d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1415dd570
namespace f4m_1415dd570 {
extern "C" unsigned char DAT_142c68178[];
extern "C" unsigned char DAT_14382a4d0[];
extern "C" __int64 FUN_141811850(__int64);
extern "C" void FUN_1418118c0(__int64);
extern "C" void FUN_141811930(__int64);
extern "C" int FUN_141811b40(__int64, __int64, int, __int64);
extern "C" void FUN_14181b350(__int64, int, __int64, int, unsigned char);
extern "C" void FUN_14182f1f0(__int64, __int64, __int64, int);

void FUN_1415dd570(__int64 a0, int a1, int a2, __int64 a3)
{
    struct { __int64 q[14]; } lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1025;
    __int64 v1030;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1047;
    __int64 v1056;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1061;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1077;
    __int64 v1078;
    unsigned int v1092;
    __int64 v1093;
    __int64 v1094;
    unsigned int v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned int v1111;
    __int64 v1112;
    __int64 v1113;
    unsigned int v1114;
    __int64 v1115;
    unsigned int v1116;
    __int64 v1130;
    __int64 v1144;
    __int64 v1145;
    __int64 v1146;
    __int64 v1147;
    __int64 v1148;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)&lframe + (__int64)24);
    v1009 = (__int64)((__int64)(a3));
    v1010 = (unsigned int)((unsigned int)(a2));
    v1011 = (unsigned int)((unsigned int)(a1));
    FUN_1418118c0((__int64)(v1008));
    v1025 = (__int64)((__int64)&lframe + (__int64)4);
    v1030 = (__int64)FUN_141811850((__int64)(v1025));
    v1039 = (__int64)((__int64)&lframe + (__int64)24);
    v1040 = (unsigned int)(v1011);
    v1041 = (__int64)(v1030);
    v1042 = (__int64)(v1007);
    v1047 = (int)FUN_141811b40((__int64)(v1039), (__int64)(v1042), (int)((int)(v1040)), (__int64)(v1041));
    if ((int)(v1047) >= (int)2) {
        v1056 = (unsigned int)((unsigned int)0);
        v1057 = (__int64)((__int64)DAT_142c68178);
        v1058 = (__int64)((__int64)&lframe + (__int64)64);
        v1059 = (__int64)((__int64)&lframe + (__int64)24);
        v1060 = (unsigned int)(v1010);
        v1061 = (unsigned int)((unsigned int)0);
        *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1057);
        *(int*)((char*)((__int64)&lframe) + 72) = (int)((int)(-65535));
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1056);
        *(int*)((char*)((__int64)&lframe) + 88) = (int)((unsigned int)(v1056));
        *(int*)((char*)((__int64)&lframe) + 92) = (int)((int)((-2147483647 - 1)));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1056);
        *(int*)((char*)((__int64)&lframe) + 104) = (int)((unsigned int)(v1056));
        *(int*)((char*)((__int64)&lframe) + 108) = (int)((int)((-2147483647 - 1)));
        FUN_14181b350((__int64)(v1059), (int)((int)(v1061)), (__int64)(v1058), (int)((int)(v1060)), (unsigned char)((unsigned char)1));
        v1075 = (__int64)((__int64)&lframe + (__int64)64);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (unsigned int)((unsigned int)0);
        v1078 = (__int64)(v1009);
        FUN_14182f1f0((__int64)(v1078), (__int64)(v1076), (__int64)(v1075), (int)((int)(v1077)));
        v1092 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 108));
        *(int*)((char*)((__int64)&lframe) + 104) = (int)((unsigned int)(v1056));
        if ((int)(v1092) >= (int)0) {
            v1093 = (__int64)((__int64)(*(__int64*)DAT_14382a4d0));
            v1094 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 96));
            v1095 = (unsigned int)(v1092 & (unsigned int)1073741823);
            v1096 = (__int64)((__int64)DAT_14382a4d0);
            v1097 = v1095 * (unsigned int)16;
            ((void (*)(__int64, __int64, int))(*(__int64*)((char*)(v1093) + 32)))((__int64)(v1096), (__int64)(v1094), (int)((int)(v1097)));
        }
        v1111 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 92));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1056);
        *(int*)((char*)((__int64)&lframe) + 108) = (int)((int)((-2147483647 - 1)));
        *(int*)((char*)((__int64)&lframe) + 88) = (int)((unsigned int)(v1056));
        if ((int)(v1111) >= (int)0) {
            v1112 = (__int64)((__int64)(*(__int64*)DAT_14382a4d0));
            v1113 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 80));
            v1114 = (unsigned int)(v1111 & (unsigned int)1073741823);
            v1115 = (__int64)((__int64)DAT_14382a4d0);
            v1116 = v1114 * (unsigned int)16;
            ((void (*)(__int64, __int64, int))(*(__int64*)((char*)(v1112) + 32)))((__int64)(v1115), (__int64)(v1113), (int)((int)(v1116)));
        }
    }
    v1130 = (__int64)((__int64)&lframe + (__int64)24);
    FUN_141811930((__int64)(v1130));
    v1144 = (__int64)((__int64)&v_l8);
    v1145 = (__int64)(*(__int64*)((char*)(v1144) + 16));
    v1146 = (__int64)(*(__int64*)((char*)(v1144) + 24));
    v1147 = (__int64)(*(__int64*)((char*)(v1144) + 32));
    v1148 = (__int64)(*(__int64*)((char*)(v1144) + 40));
    v_w_rsp = (__int64)(v1144);
    return;
}
}   // namespace f4m_1415dd570
