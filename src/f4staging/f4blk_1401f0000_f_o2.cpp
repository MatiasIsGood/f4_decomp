// src/f4staging/f4blk_1401f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401ff360
namespace f4m_1401ff360 {
struct WorkshopReference;
struct ConnectionPoint;
struct ConnectionFilter;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const void* entry;
};

void FUN_141b41e60(FixedString* string);

struct ConnectionNames
{
    long references;
    FixedString source;
    FixedString destination;
};

struct ConnectionResult
{
    uint32_t status;
    ConnectionNames* names;

    ConnectionResult() : status(4), names(0) {}

    void ReleaseNames()
    {
        ConnectionNames* previous = names;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            FUN_141b41e60(&previous->destination);
            FUN_141b41e60(&previous->source);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, false);
        }
    }
};

WorkshopReference* FUN_1401fee00(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, ConnectionResult& result, float radius);

WorkshopReference* FUN_1401ff360(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, float radius)
{
    ConnectionResult result;
    WorkshopReference* target = FUN_1401fee00(source, point, filter, result, radius);
    result.ReleaseNames();
    return target;
}
}   // namespace f4m_1401ff360

// @f4 0x1401ff4e0
namespace f4m_1401ff4e0 {
uint64_t FUN_1401fc4e0(uint64_t);

bool FUN_1401ff4e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1401fc4e0(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1401ff4e0

// @f4 0x1401ff750
namespace f4m_1401ff750 {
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
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual __int64 s140();
};

extern unsigned char DAT_142b602d0[];
extern unsigned char DAT_142c63848[];
extern unsigned char DAT_1458e0b20[];
extern unsigned char DAT_1458e0b28[];
extern unsigned char DAT_146542bc0[];
unsigned char FUN_1401fc4e0(__int64);
void FUN_140222200(__int64, __int64);
void FUN_141b41d40(__int64, __int64);
__int64 FUN_141b97a10(__int64, __int64);
void FUN_142936bcc(__int64);

int FUN_1401ff750(__int64 a0, __int64 a1)
{
    struct { __int64 q[14]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned char v1011;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    unsigned int v1062;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1079;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v1113;
    unsigned int v1114;
    unsigned int v1115;
    __int64 v_l8;
    unsigned char t9;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a1));
    v1011 = (unsigned char)FUN_1401fc4e0((__int64)(v1005));
    v1020 = (unsigned int)((unsigned int)0);
    if (v1011 != (unsigned char)0) {
        v1021 = (__int64)(*(__int64*)((char*)(v1004) + 8));
        v1022 = (__int64)(*(__int64*)((char*)(v1004)));
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1021);
        v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1022);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1023);
        v1024 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        v_lh0 = (__int64)(v1020);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1024);
        v1025 = (__int64)(*(__int64*)((char*)(v1004) + 32));
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1025);
        v1026 = (__int64)(*(__int64*)((char*)(v1004) + 40));
        *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1026);
        v1027 = (__int64)(*(__int64*)((char*)(v1004) + 48));
        *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1027);
        v1028 = (__int64)(*(__int64*)((char*)(v1004) + 56));
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1028);
        v1029 = (__int64)(*(__int64*)((char*)(v1004) + 64));
        *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1029);
        v1030 = (__int64)(*(__int64*)((char*)(v1004) + 72));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1030);
        v1031 = (__int64)(*(__int64*)((char*)(v1004) + 80));
        *(__int64*)((char*)((__int64)&lframe) + 104) = (__int64)(v1031);
        if (v1022 != (__int64)0) {
            v1032 = (__int64)(*(__int64*)((char*)(v1022)));
            v1037 = (__int64)((vc0*)(v1022))->s140();
            if (v1037 != (__int64)0) {
                v1046 = (__int64)((__int64)DAT_146542bc0);
                v1047 = (__int64)(v1037);
                v1052 = (__int64)FUN_141b97a10((__int64)(v1047), (__int64)(v1046));
                v1061 = (__int64)(v1052);
                if (v1052 != (__int64)0) {
                    v1062 = (unsigned int)((int)(*(int*)DAT_1458e0b28));
                    t9 = (unsigned char)((unsigned char)(v1062) & (unsigned char)1);
                    if (t9 == (unsigned char)0) {
                        v1063 = (unsigned int)(v1062 | (unsigned int)1);
                        v1064 = (__int64)((__int64)DAT_142c63848);
                        *(int*)DAT_1458e0b28 = (int)(v1063);
                        v1065 = (__int64)((__int64)DAT_1458e0b20);
                        FUN_141b41d40((__int64)(v1065), (__int64)(v1064));
                        v1079 = (__int64)((__int64)DAT_142b602d0);
                        FUN_142936bcc((__int64)(v1079));
                    }
                    v1093 = (__int64)((__int64)&v_lh0);
                    v1094 = (__int64)(v1061 + (__int64)24);
                    v1095 = (__int64)((__int64)&lframe);
                    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1093);
                    v1096 = (__int64)((__int64)&lframe + (__int64)16);
                    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1096);
                    FUN_140222200((__int64)(v1094), (__int64)(v1095));
                }
            }
        }
    }
    v1110 = (__int64)(*(__int64*)((char*)(v1004) + 56));
    v1111 = (__int64)((__int64)&v_l8);
    v1112 = (__int64)(*(__int64*)((char*)(v1111) + 24));
    v1113 = (__int64)(*(__int64*)((char*)(v1111) + 32));
    v1114 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1110)) == (unsigned char)(v1020));
    v1115 = (unsigned int)(v1114);
    v_w_rsp = (__int64)(v1111);
    return (int)((int)(v1115));
}
}   // namespace f4m_1401ff750

// @f4 0x1401fff20
namespace f4m_1401fff20 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

void FUN_14008e4e0(unsigned __int64);

void FUN_1401fff20(Object* apThis)
{
	FUN_14008e4e0(apThis->u100);
	apThis->V13(0x200);
}
}   // namespace f4m_1401fff20

// @f4 0x1401fffc0
namespace f4m_1401fffc0 {
extern unsigned __int64 DAT_145ac64f0;
void FUN_140d5f120(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void FUN_1401fffc0(unsigned __int64 auiArg0, unsigned char auiArg1, unsigned __int64 auiArg2)
{
	FUN_140d5f120(DAT_145ac64f0, auiArg0, (unsigned char)auiArg1, auiArg2);
}
}   // namespace f4m_1401fffc0

// @f4 0x1401fffe0
namespace f4m_1401fffe0 {
// The first accepted kind.  src: reasoned name
extern "C" void* DAT_1458d5478;

// The second accepted kind.  src: reasoned name
extern "C" void* DAT_1458d5480;

// The default kind.  src: reasoned name
extern "C" void* DAT_1458d5470;

// The classified object.  src: reasoned name
struct ClassifiedObject {
    uint8_t m_pad000[0x10];
    void* m_pField10;   // +0x10
};

// Classifies the object and reports whether it is usable.  src: reasoned name
bool FUN_1401fffe0(ClassifiedObject** self, uint32_t* out)
{
    void* kind = (*self)->m_pField10;
    uint32_t v;

    if (kind == DAT_1458d5478)
        v = 1;
    else if (kind == DAT_1458d5480)
        v = 2;
    else
        v = 0;

    *out = v;
    return v != 0 || (*self)->m_pField10 == DAT_1458d5470;
}
}   // namespace f4m_1401fffe0
