// src/f4staging/f4blk_1408a0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <math.h>
#include <intrin.h>

// @f4 0x1408ad160
namespace f4m_1408ad160 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual __int64 s17();
};

extern unsigned char DAT_1437218c0[];
void FUN_1408c84e0(__int64, __int64, __int64);
void FUN_14249e9d0(__int64, float, float, __int64, __int64);

struct U_lframe_1408ad160 { __int64 q[6]; U_lframe_1408ad160() {} }; __int64 FUN_1408ad160(__int64 a0, __int64 a1, __int64 a2)
{
    float* vp9000;
    float* vp9001;
    U_lframe_1408ad160 lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1015;
    __int64 v1024;
    __int64 v1025;
    unsigned int v1026;
    unsigned int v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1031;
    unsigned int v1032;
    __int64 v1033;
    unsigned int v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;

    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    float v1051;
    float v1052;
    float v1053;

    float v1055;


    float v1071;
    float v1072;
    float v1073;
    float v1074;
    float v1075;
    float v_lh0;


    float v1078;
    float v1079;
    float v1080;
    float v1081;
    float v1082;
    float v1083;
    float v1084;
    float v1085;
    float v1086;
    float v1087;
    float v1088;
    float v1089;
    float v1090;
    float v1091;
    __int64 v1092;
    __int64 v1093;
    float v1094;
    __int64 v1095;
    float v1096;
    float v1097;
    float v1098;
    float v1099;
    float v1100;
    float v1101;
    float v1102;
    float v1103;
    float v1104;


    unsigned char t2;
    __int64 t5;
    __int64 t6;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 72));
    v1008 = (__int64)((__int64)(a2));
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)(*(__int64*)((char*)(v1007)));
    v1015 = (__int64)((vc0*)(v1007))->s17();
    v1024 = (__int64)(v1015);
    v1025 = (__int64)(*(__int64*)((char*)(v1015) + 360));
    v1026 = (unsigned int)(*(int*)((char*)(v1025) + 76));
    *(int*)((char*)(v1009)) = (int)(v1026);
    v1027 = (unsigned int)(*(int*)((char*)(v1025) + 80));
    *(int*)((char*)(v1009) + 4) = (int)(v1027);
    v1028 = (unsigned int)(*(int*)((char*)(v1025) + 84));
    *(int*)((char*)(v1009) + 8) = (int)(v1028);
    v1029 = (__int64)(*(__int64*)((char*)(v1015) + 360));
    v1030 = (unsigned int)(*(int*)((char*)(v1029) + 20));
    v1031 = (unsigned int)(v1030 >> (unsigned char)17);
    t2 = (unsigned char)((unsigned char)(v1031) & (unsigned char)1);
    if (t2 != (unsigned char)0) {
        v1032 = (unsigned int)(*(int*)((char*)(v1015) + 392));
        if (v1032 >= (unsigned int)(-1)) {
            v1033 = (__int64)(*(__int64*)((char*)(v1015) + 368));
            v1034 = (unsigned int)(*(int*)((char*)(v1033) + 160));
            v1032 = (unsigned int)(v1034 - (unsigned int)1);
        }
        v1035 = (__int64)(*(__int64*)((char*)(v1024) + 368));
        v1037 = (__int64)(*(__int64*)((char*)(v1035) + 144));
        v1036 = (__int64)((__int64)&lframe + (__int64)16);
        v1038 = (unsigned int)(v1032 + (unsigned int)(-1));
        t5 = (__int64)(v1038 << (int)3);
        v1039 = (__int64)(v1038 + t5);
        v1040 = (unsigned int)(v1032);
        v1041 = (__int64)((__int64)&lframe);
        t6 = (__int64)(v1040 << (int)3);
        v1042 = (__int64)(v1040 + t6);

        *(float*)((char*)((__int64)&lframe) + 16) = (float)(((float)(*(float*)((char*)(v1037) + (v1039)*8))));
        vp9000 = (float*)((char*)(v1037) + (v1039)*8 + 4);
        v1044 = (float)(*vp9000);
        *(float*)((char*)((__int64)&lframe) + 20) = (float)(v1044);
        vp9001 = (float*)((char*)(v1037) + (v1039)*8 + 8);
        v1045 = (float)(*vp9001);
        v1046 = (float)(*(float*)((char*)(v1037) + (v1042)*8 + 4));
        *(float*)((char*)((__int64)&lframe) + 24) = (float)(v1045);
        v1047 = (float)(*(float*)((char*)(v1037) + (v1042)*8));
        v1050 = (float)(*(float*)((char*)(v1037) + (v1042)*8 + 8));
        v1051 = (float)(v1050 - (float)*vp9001);
        v1049 = (float)(((float)(*(float*)((char*)(v1037) + (v1042)*8 + 4))) - (float)*vp9000);
        v1048 = (float)(v1047 - (float)*(float*)((char*)(v1037) + (v1039)*8));
        *(float*)((char*)((__int64)&lframe) + 28) = (float)(v1048);
        *(float*)(32 + (char*)((__int64)&lframe)) = (float)(v1049);
        v1052 = (float)(v1048 * v1048);
        v1053 = (float)(v1049 * v1049);

        *(float*)((char*)((__int64)&lframe) + 36) = (float)(v1051);
        v1055 = (float)(v1052 + v1053);


        *(float*)((char*)((__int64)&lframe) + 40) = (float)(((float)(v1055 + ((float)(v1051 * v1051)))));
        FUN_1408c84e0((__int64)(v1036), (__int64)(((__int64)(v1008))), (__int64)(v1041));
        v1071 = (float)((float)(*(float*)DAT_1437218c0));
        v1072 = (float)(*(float*)((char*)((__int64)&lframe)));
        v1073 = (float)((float)0);
        v1074 = (float)(*(float*)((char*)((__int64)&lframe) + 4));
        v1075 = (float)(*(float*)((char*)((__int64)&lframe) + 8));
        v_lh0 = (float)(v1073);


        v1078 = (float)(v1074);
        v1081 = (float)(((float)(v1072)) - (float)*(float*)((char*)(v1009)));
        v1079 = (float)(v1078 - (float)*(float*)((char*)(v1009) + 4));
        v1080 = (float)(((float)(v1075)) - (float)*(float*)((char*)(v1009) + 8));
        v1084 = (float)(v1081 * v1081);
        v1083 = (float)(v1079 * v1079);
        v1082 = (float)(v1080 * v1080);
        v1085 = (float)(v1083 + v1084);
        v1086 = (float)(v1085 + v1082);
        v1087 = (float)(v1071);
        v1088 = (float)(v1087 * v1071);
        if (!(v1086 >= v1088)) {
            v1090 = (float)(v1072 - (float)*(float*)((char*)(v1037) + (v1042)*8));
            v1089 = (float)(v1074 - (float)*(float*)((char*)(v1037) + (v1042)*8 + 4));
            v1091 = (float)(v1075 - (float)*(float*)((char*)(v1037) + (v1042)*8 + 8));
            v1092 = (unsigned int)(*(int*)((char*)(v1024) + 392));
            v1093 = (__int64)(*(__int64*)((char*)(v1024) + 368));
            v1094 = (float)((float)0);
            v1095 = (__int64)((__int64)&v_lh0);
            v1096 = (float)(v1089 * v1089);
            v1097 = (float)(v1090 * v1090);
            v1098 = (float)(v1091 * v1091);
            v1099 = (float)(v1096 + v1097);
            v1100 = (float)(v1092);
            v1101 = (float)(v1099 + v1098);
            v1102 = sqrtf(v1101);
            v1103 = (float)(v1071 - v1102);
            v1104 = (float)(v1103);
            FUN_14249e9d0((__int64)(v1093), (float)(v1100), (float)(v1104), (__int64)(v1095), (__int64)(v1009));
        }

        goto Lret;
    }
    Lret:;
    return v1009;
}
}   // namespace f4m_1408ad160
