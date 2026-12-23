// src/f4staging/f4blk_140780000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14078b630
namespace f4m_14078b630 {
struct Point { volatile float x; volatile float y; volatile float z; };

struct vc0 {
    virtual void s0();
    virtual int s1();
};

extern "C" char FUN_14078bf30(__int64, int, int);

__forceinline void Help_1(float& v1048, float v1046, float& v1049, float v1047, float& v1050)
{
    v1048 = (float)(v1046 * v1046);
    v1049 = (float)(v1047 * v1047);
    v1050 = (float)(v1048 + v1049);
}

static inline bool Cond_1(float v1075, __int64 v1004)
{
    return !(v1075 >= (float)*(float*)((char*)(v1004) + 480));
}

static __forceinline void Help_2(float& v1068, float v1066, __int64 v1006, float& v1069, float v1065)
{
    v1068 = (float)(v1066 - (float)*(float*)((char*)(v1006) + 28));
    v1069 = (float)(v1065 - (float)*(float*)((char*)(v1006) + 24));
}

bool FUN_14078b630(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1013;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    unsigned int v1038;
    unsigned int v1039;
    float v1040;
    float v1041;
    float v1042;
    float v1043;
    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    bool v1051;
    bool v1055;
    bool v1059;
    unsigned int v1063;
    __int64 v1064;
    float v1065;
    float v1066;
    float v1067;
    float v1068;
    float v1069;
    float v1070;
    float v1071;
    float v1072;
    float v1073;
    float v1074;
    float v1075;
    bool v1078;
    char vGet;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)(*(__int64*)((char*)(v1005)));
    v1008 = (__int64)(*(__int64*)((char*)(v1004) + 400));
    v1013 = (int)((vc0*)(v1005))->s1();
    v1022 = (unsigned int)(*(unsigned short*)((char*)(v1006) + 16));
    v1023 = (__int64)(v1008);
    v1024 = (unsigned int)(v1013);
    vGet = FUN_14078bf30((__int64)(v1023), (int)((int)(v1024)), (int)((int)(v1022)));
    if (vGet < 0) {
        v1029 = (__int64)(*(__int64*)((char*)(v1004) + 360));
        v1038 = (unsigned int)((unsigned int)0);
        v1039 = (unsigned int)(*(int*)((char*)(v1029) + 344));
        if (v1039 != (unsigned int)0) {
            v1040 = (float)(*(float*)((char*)(v1029) + 352));
            v1041 = (float)(*(float*)((char*)(v1006) + 24));
            v1042 = (float)(*(float*)((char*)(v1006) + 28));
            v1029 = (__int64)(*(__int64*)((char*)(v1029) + 328));
            v1043 = (float)(v1040 * v1040);
            do {
                v1044 = (float)(v1041);
                v1045 = (float)(v1042);
                v1046 = (float)(v1044 - (float)*(float*)((char*)(v1029)));
                v1047 = (float)(v1045 - (float)*(float*)((char*)(v1029) + 4));
                Help_1(v1048, v1046, v1049, v1047, v1050);
                if (v1050 < v1043) goto L14078b6dc;
                v1038 = (unsigned int)(v1038 + (unsigned int)1);
                v1029 = (__int64)(v1029 + (__int64)12);
            } while (v1038 < v1039);
        }
        v1051 = true;
        return v1051;
        L14078b6dc:;
        if ((__int64)*(__int64*)((char*)(v1004) + 456) != (__int64)0) goto L14078b798;
        *(__int64*)((char*)(v1004) + 456) = (__int64)(v1006);
        v1055 = false;
        return v1055;
    }
    if (vGet != 127) {
        *(__int64*)((char*)(v1004) + 464) = (__int64)(v1006);
        v1059 = false;
        return v1059;
    }
    if ((__int64)*(__int64*)((char*)(v1004) + 464) == (__int64)0) {
        v1063 = (unsigned int)(*(unsigned short*)((char*)(v1004) + 376));
        if ((unsigned short)*(unsigned short*)((char*)(v1006) + 16) == (unsigned short)(v1063)) {
            v1029 = (__int64)(*(__int64*)((char*)(v1004) + 368));
            if ((__int64)*(__int64*)((char*)(v1006) + 8) == v1029) goto L14078b798;
        }
        v1064 = (__int64)(*(__int64*)((char*)(v1004) + 400));
        v1029 = (__int64)(v1064 + (__int64)96);
        Point* pt = (Point*)(v1029);
        v1065 = (float)(pt->x);
        v1066 = (float)(pt->y);
        v1067 = (float)(pt->z);
        Help_2(v1068, v1066, v1006, v1069, v1065);
        v1070 = (float)(v1067 - (float)*(float*)((char*)(v1006) + 32));
        v1071 = (float)(v1068 * v1068);
        v1072 = (float)(v1069 * v1069);
        v1073 = (float)(v1070 * v1070);
        v1074 = (float)(v1071 + v1072);
        v1075 = (float)(v1074 + v1073);
        if (Cond_1(v1075, v1004)) {
            *(float*)((char*)(v1004) + 480) = (float)(v1075);
            *(__int64*)((char*)(v1004) + 472) = (__int64)(v1006);
        }
    }
    L14078b798:;
    v1078 = false;
    return v1078;
}
}   // namespace f4m_14078b630
