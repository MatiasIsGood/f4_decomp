// src/f4staging/f4blk_140ab0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140abb730
namespace f4m_140abb730 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

void FUN_1400244d0(__int64, int);

struct MyLock {
    void Lock() { FUN_1400244d0((__int64)this, 0); }
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

struct Guard {
    MyLock* p;
    Guard(MyLock& l) : p(&l) { p->Lock(); }
    ~Guard() { if (p) ((BSSpinLock*)p)->Unlock(); }
};

void FUN_14000ab60(__int64, __int64);
void FUN_1400244d0(__int64, int);
int FUN_140acb490(__int64);
int FUN_141b42770(__int64, __int64);
void FUN_141b427e0(__int64);
int FUN_141b42850(__int64, __int64);

__int64 FUN_140abb730(__int64 a0, __int64 a1)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1025;
    __int64 v1027;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1058;
    __int64 v1059;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int v1065;
    __int64 v_lh0;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1086;
    __int64 v1095;
    __int64 v1096;
    int v1101;
    __int64 v1122;
    __int64 v1123;
    __int64 v1136;
    unsigned int v1137;
    unsigned int v1139;
    __int64 v1140;
    __int64 v1154;
    __int64 v1172;
    __int64 t30;
    unsigned int t32;
    *(unsigned char*)((char*)((__int64)(a1)) + 8) = (unsigned char)((unsigned char)0);
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1007 = (__int64)((__int64)(a1));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)(v1006 + (__int64)1072);
    {
        MyLock* lp1 = (MyLock*)v1009;
        Guard g1(*lp1);
        v1025 = (__int64)(*(__int64*)((char*)(v1008)));
        v1027 = (__int64)(v1025 + (__int64)1072);
        {
            MyLock* lp2 = (MyLock*)v1027;
        Guard g2(*lp2);
        *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)0);
    if ((unsigned char)*(unsigned char*)((char*)(v1025) + 1056) != (unsigned char)0) {
        v1042 = (unsigned int)(*(int*)((char*)(v1025) + 1040));
        v1043 = (__int64)(v1025 + (__int64)1048);
        v1044 = (__int64)((__int64)&lframe + (__int64)24);
        *(int*)((char*)((__int64)&lframe) + 16) = (int)(v1042);
        FUN_141b42770((__int64)(v1044), (__int64)(v1043));
        *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)1);
    }
    v1058 = (unsigned int)(*(unsigned char*)((char*)(v1025) + 1064));
    v1059 = (unsigned int)((unsigned int)0);
    *(unsigned char*)((char*)((__int64)&lframe) + 40) = (unsigned char)((unsigned char)(v1058));
    }
    if ((unsigned char)*(unsigned char*)((char*)((__int64)&lframe) + 32) != (unsigned char)(v1059)) {
        v1062 = (__int64)((__int64)&lframe + (__int64)16);
        v1063 = (__int64)((__int64)&v_lh0);
        v1064 = (__int64)((__int64)&lframe);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1062);
        v1065 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 16));
        *(unsigned char*)((char*)((__int64)&lframe) + 4) = (unsigned char)((unsigned char)1);
        *(int*)((char*)((__int64)&lframe)) = (int)(v1065);
        v_lh0 = (__int64)(v1059);
        FUN_14000ab60((__int64)(v1064), (__int64)(v1063));
        v1079 = (__int64)(v_lh0);
        if (v1079 != (__int64)0) {
            v1080 = (__int64)(*(__int64*)((char*)(v1079)));
            v1081 = (__int64)(v1079);
            v1086 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1080) + 1120)))((__int64)(v1081));
            if (v1086 != (__int64)0) {
                v1095 = (__int64)((__int64)&lframe + (__int64)24);
                v1096 = (__int64)(v1007);
                if ((unsigned char)*(unsigned char*)((char*)(v1007) + 8) != (unsigned char)(v1059)) {
                    v1101 = (int)FUN_141b42850((__int64)(v1096), (__int64)(v1095));
                    goto L140abb84e;
                }
                v1101 = (int)FUN_141b42770((__int64)(v1096), (__int64)(v1095));
                *(unsigned char*)((char*)(v1007) + 8) = (unsigned char)((unsigned char)1);
                goto L140abb84e;
            }
        }
        v1122 = (__int64)(*(__int64*)((char*)(v1008)));
        v1123 = (__int64)(v1122 + (__int64)1032);
        v1101 = (int)FUN_140acb490((__int64)(v1123));
        L140abb84e:;
        if (v1079 != (__int64)0) {
            v1136 = (__int64)(v1079 + (__int64)32);
            v1137 = (unsigned int)((int)(-1));
            t30 = (__int64)((__int64)&*(int*)((char*)(v1136) + 8));
            v1139 = (int)_InterlockedDecrement((long*)(t30));
            t32 = (unsigned int)(v1139 & (unsigned int)1023);
            if (t32 == (unsigned int)0) {
                v1140 = (__int64)(*(__int64*)((char*)(v1136)));
                ((vc0*)(v1136))->s1();
            }
        }
        if ((unsigned char)*(unsigned char*)((char*)((__int64)&lframe) + 32) != (unsigned char)(v1059)) {
            v1154 = (__int64)((__int64)&lframe + (__int64)24);
            FUN_141b427e0((__int64)(v1154));
            *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)(v1059));
        }
    }
    }
    v1172 = (__int64)(v1007);
    return v1172;
}
}   // namespace f4m_140abb730
