// src/f4staging/f4blk_1403c0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403c8a90
namespace f4m_1403c8a90 {
extern unsigned char DAT_1436e9cd8[];
__int64 FUN_1403e1000(__int64, __int64, int);
__int64 FUN_1404949c0(__int64);
__int64 FUN_141cbcb60(__int64, __int64);

__int64 FUN_1403c8a90(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    float v1016;
    unsigned int v1017;
    __int64 v1018;
    __int64 v1031;
    __int64 v1044;
    __int64 v1045;
    unsigned char t9;
    unsigned char t23;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 208));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1006 = (__int64)((__int64)(a2));
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)((__int64)(a0));
    if (v1004 != (__int64)0) {
        v1010 = (__int64)(*(__int64*)((char*)(v1004) + 448));
        if (v1010 != (__int64)0) {
            v1011 = (unsigned int)((int)3);
            if ((unsigned short)(v1011) < (unsigned short)*(unsigned short*)((char*)(v1010) + 306)) {
                v1012 = (__int64)(*(__int64*)((char*)(v1010) + 296));
                v1013 = (__int64)(*(__int64*)((char*)(v1012) + 24));
                goto L1403c8ae5;
            }
        }
    }
    v1013 = (__int64)(v1007);
    L1403c8ae5:;
    v1014 = (__int64)(v1007);
    v1015 = (__int64)(((unsigned char)*(unsigned char*)((char*)(v1008) + 26) == (unsigned char)65) ? v1008 : v1014);
    if (v1015 != (__int64)0) {
        if (v1004 == (__int64)0) goto L1403c8b60;
        v1015 = (__int64)(*(__int64*)((char*)(v1004) + 448));
        if (v1015 == (__int64)0) goto L1403c8b60;
        if ((unsigned short)(v1007) >= (unsigned short)*(unsigned short*)((char*)(v1015) + 306)) goto L1403c8b60;
        v1015 = (__int64)(*(__int64*)((char*)(v1015) + 296));
        v1013 = (__int64)(*(__int64*)((char*)(v1015)));
        goto L1403c8b63;
    }
    t9 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1009) + 64) & (unsigned char)1);
    if (t9 != (unsigned char)0) goto L1403c8b63;
    v1016 = (float)((float)(*(float*)DAT_1436e9cd8));
    if (v1016 <= (float)*(float*)((char*)(v1006) + 188)) goto L1403c8b63;
    if (v1004 != (__int64)0) {
        v1015 = (__int64)(*(__int64*)((char*)(v1004) + 448));
        if (v1015 != (__int64)0) {
            v1017 = (unsigned int)((int)9);
            if ((unsigned short)(v1017) < (unsigned short)*(unsigned short*)((char*)(v1015) + 306)) {
                v1015 = (__int64)(*(__int64*)((char*)(v1015) + 296));
                v1013 = (__int64)(*(__int64*)((char*)(v1015) + 72));
                goto L1403c8b63;
            }
        }
    }
    L1403c8b60:;
    v1013 = (__int64)(v1007);
    L1403c8b63:;
    if (v1005 != v1013) {
        v1018 = (__int64)(v1008);
        v1015 = (__int64)FUN_1403e1000((__int64)(v1018), (__int64)(v1013), (int)((int)(v1007)));
    }
    if (v1005 == (__int64)0) {
        v1015 = (__int64)(*(__int64*)((char*)(v1009) + 208));
        if (v1015 != (__int64)0) {
            v1015 = (__int64)(*(__int64*)((char*)(v1015) + 440));
            if (v1015 != (__int64)0) goto L1403c8ba9;
        }
        t23 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1009) + 64) & (unsigned char)1);
        if (t23 != (unsigned char)0) goto L1403c8bb4;
        v1031 = (__int64)(*(__int64*)((char*)(v1009) + 200));
        if (v1031 == (__int64)0) goto L1403c8bb4;
        v1015 = (__int64)FUN_1404949c0((__int64)(v1031));
        if (v1015 == (__int64)0) goto L1403c8bb4;
        L1403c8ba9:;
        v1044 = (__int64)(v1006);
        v1045 = (__int64)(v1015);
        v1015 = (__int64)FUN_141cbcb60((__int64)(v1045), (__int64)(v1044));
    }
    L1403c8bb4:;
    return (__int64)(v1015);
}
}   // namespace f4m_1403c8a90
