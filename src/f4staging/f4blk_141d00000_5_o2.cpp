// src/f4staging/f4blk_141d00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d05150
namespace f4m_141d05150 {
extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern "C" int FUN_141b10d80(__int64, __int64, int, int);
extern "C" unsigned char FUN_141b10f40(__int64, __int64, int, int, int);
extern "C" void FUN_141d05210();

unsigned char FUN_141d05150(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1007;
    __int64 v1008;
    uint32_t v1022;
    uint32_t v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1031;
    uint32_t v1040;
    __int64 v1041;
    __int64 v1043;
    __int64 v1044;
    uint32_t v1050;
    __int64 v1059;
    __int64 v1060;
    unsigned char v1064;
    __int64 t11;
    v1007 = (__int64)((__int64)(a3));
    v1008 = (__int64)((__int64)(a1));
    FUN_141d05210();
    v1022 = (uint32_t)(*(int*)((char*)(v1008) + 24));
    v1023 = (uint32_t)(*(int*)((char*)(v1007) + 16));
    v1024 = (__int64)((__int64)DAT_142c49db8);
    v1025 = (__int64)((__int64)&lframe);
    v1026 = (__int64)(v1007 + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1024);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1007);
    v1031 = (unsigned char)FUN_141b10f40((__int64)(v1026), (__int64)(v1025), (int)(v1023), (int)(v1022), (int)2);
    v1040 = (uint32_t)((uint32_t)0);
    if ((uint32_t)*(int*)((char*)(v1008) + 24) > v1040) {
        v1041 = (__int64)((__int64)DAT_142c496c8);
        do {
            v1043 = (__int64)((__int64)&lframe);
            v1044 = (__int64)(v1007 + (__int64)24);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1024);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1007);
            v1050 = FUN_141b10d80((__int64)(v1044), (__int64)(v1043), (int)(*(int*)((char*)(v1026) - 8)), (int)2);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1041);
            v1059 = (uint32_t)(v1050);
            v1031 = (__int64)(*(__int64*)((char*)(v1007) + 8));
            t11 = (__int64)(v1059 << (int)1);
            v1060 = (__int64)(v1031 + t11);
            if (v1060 != (__int64)0) {
                *(uint16_t*)((char*)(v1060)) = (uint16_t)((uint16_t)(v1040));
            }
            v1040 = (uint32_t)(v1040 + (uint32_t)1);
        } while (v1040 < (uint32_t)*(int*)((char*)(v1008) + 24));
    }
    v1064 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1064);
}
}   // namespace f4m_141d05150
