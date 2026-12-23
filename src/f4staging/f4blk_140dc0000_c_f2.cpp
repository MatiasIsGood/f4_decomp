// src/f4staging/f4blk_140dc0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140dccfe0
namespace f4m_140dccfe0 {
extern unsigned char DAT_14372a9c8[];
extern unsigned char DAT_14372a9f8[];
extern unsigned char DAT_14372aa10[];
extern unsigned char DAT_14372aa28[];
extern unsigned char DAT_14372aa40[];
extern unsigned char DAT_14372aa58[];
extern unsigned char DAT_14372aa70[];
extern unsigned char DAT_1459d6fd0[];
void FUN_140560d00(int, __int64, __int64);
float FUN_140d86f30(float, __int64, __int64, int);
float FUN_142936d92(float, float);

float FUN_140dccfe0(__int64 a0, float a1, float a2)
{
    float v1005;
    float v1006;
    __int64 v1007;
    float v1008;
    float v_lh1;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    float v1012;
    float v1020;
    float v1027;
    float v1028;
    float v1029;
    float v1030;
    float v1031;
    float v1032;
    float v1033;
    float v1034;
    float v1042;
    __int64 v1048;
    __int64 v1049;
    unsigned int v1050;
    v1005 = (float)((float)0);
    v1006 = (float)((float)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (float)((float)(a2));
    v_lh1 = (float)(v1005);
    if (!(v1006 <= v1005)) {
        v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 184));
        v1010 = (__int64)((__int64)(a0) + (__int64)208);
        v1011 = (unsigned int)((unsigned int)0);
        v1012 = (float)((float)(*(float*)DAT_14372a9c8));
        v1020 = (float)FUN_140d86f30((float)(v1005), (__int64)(v1010), (__int64)(v1009), (int)((int)(v1011)));
        if (!(v1020 >= v1012)) {
            if (v1007 == (__int64)(*(__int64*)DAT_1459d6fd0)) {
                v1027 = (float)((float)(*(float*)DAT_14372a9f8));
                v1028 = (float)((float)(*(float*)DAT_14372aa28));
                v1029 = (float)((float)(*(float*)DAT_14372aa10));
            } else {
                v1027 = (float)((float)(*(float*)DAT_14372aa40));
                v1028 = (float)((float)(*(float*)DAT_14372aa70));
                v1029 = (float)((float)(*(float*)DAT_14372aa58));
            }
            v1030 = (float)(v1027 * v1008);
            if (!(v1006 <= v1030)) {
                v1031 = (float)(v1006 - v1030);
                v1032 = (float)(v1031 * v1028);
                v1033 = (float)(v1029);
                v1034 = (float)(v1032);
                v1042 = (float)FUN_142936d92((float)(v1034), (float)(v1033));
                v1048 = (__int64)((__int64)&v_lh1);
                v1049 = (__int64)(v1007);
                v1050 = (unsigned int)((int)58);
                v_lh1 = (float)(v1042);
                FUN_140560d00((int)((int)(v1050)), (__int64)(v1049), (__int64)(v1048));
            }
        }
    }
    v1005 = (float)(v_lh1);
    return (float)(v1005);
}
}   // namespace f4m_140dccfe0
