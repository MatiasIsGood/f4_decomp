// src/f4staging/f4blk_140d90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140d90010
namespace f4m_140d90010 {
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
    virtual void s13(int);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual void s1();
};
struct vc3 {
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
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual __int64 s161(int, __int64);
};

extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1438cce04[];
extern unsigned char DAT_1458cee98[];
extern unsigned char DAT_1458e2998[];
extern unsigned char DAT_1459d6fd0[];
extern unsigned char DAT_145aa4388[];
void FUN_14000a8a0(__int64, __int64, __int64);
void FUN_14000a8a0(__int64, __int64);
void FUN_14000ac90(__int64, __int64);
void FUN_140023740(__int64, __int64);
void FUN_140080790(__int64);
void FUN_140087dd0(__int64, __int64);
__int64 FUN_14008afa0(__int64);
__int64 FUN_14008b620(__int64, __int64);
void FUN_140094860(__int64);
void FUN_1403f9750(__int64, __int64, __int64, int, __int64);
void FUN_140dd7100(__int64, unsigned char, __int64);
void FUN_140dfd140(__int64, __int64, int, int);
void FUN_140e2a2a0(__int64, __int64, __int64);
__int64 FUN_140e70530(__int64, int);
void FUN_140e74920(__int64, int);
void FUN_140f069f0(__int64, int, __int64, __int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b10d00(__int64);
void FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);

struct U_lframe_140d90010 { __int64 q[11]; U_lframe_140d90010() {} }; struct U_v1065_140d90010 { __int64 v; U_v1065_140d90010() {} }; void FUN_140d90010(__int64 a0, __int64 a1, __int64 a2, int a3, __int64 a4, __int64 a5)
{
    U_lframe_140d90010 lframe;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1023;
    __int64 v1032;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    __int64 v1062;
    __int64 v1076;
    unsigned int v1077;
    unsigned int v1078;
    int v_lh0;
    __int64 v1079;
    __int64 v1080;
    U_v1065_140d90010 v1065;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v1111;
    __int64 v1125;
    __int64 v1139;
    __int64 v1140;
    __int64 v1141;
    unsigned int v1142;
    unsigned int v1156;
    __int64 v1157;
    __int64 v1158;
    __int64 v1159;
    __int64 v1160;
    __int64 v1161;
    __int64 v1175;
    __int64 v1176;
    unsigned int v1177;
    unsigned int v1178;
    __int64 v1179;
    __int64 v1180;
    int v_lh2;
    __int64 v1181;
    __int64 v1195;
    __int64 v1196;
    __int64 v1197;
    __int64 v1211;
    unsigned int v1212;
    unsigned int v1214;
    __int64 v1215;
    __int64 v1230;
    __int64 v1244;
    __int64 v1258;
    unsigned int v1259;
    unsigned int v1261;
    __int64 v1262;
    __int64 v1276;
    __int64 v1277;
    __int64 v1278;
    __int64 v1279;
    unsigned int v1280;
    __int64 v1281;
    __int64 v1295;
    __int64 v1296;
    __int64 v1297;
    __int64 v1298;
    unsigned int v1299;
    __int64 v1304;
    __int64 v1313;
    unsigned int v1314;
    __int64 v1315;
    __int64 v1320;
    unsigned int v1329;
    unsigned int v1330;
    __int64 v1331;
    __int64 v1332;
    __int64 v1346;
    __int64 v1348;
    __int64 v1349;
    unsigned char v1350;
    __int64 v1351;
    unsigned int v1365;
    unsigned int v1366;
    __int64 v1367;
    unsigned int v1368;
    unsigned int v1369;
    unsigned int v1370;
    unsigned int v1371;
    unsigned int v1372;
    unsigned int v1373;
    unsigned int v1374;
    unsigned int v1375;
    unsigned int v1376;
    __int64 v1377;
    __int64 v1378;
    unsigned int v1379;
    __int64 v1393;
    __int64 v1397;
    __int64 v1411;
    __int64 v1412;
    __int64 v1426;
    unsigned int v1427;
    __int64 v1428;
    int t13;
    int t35;
    __int64 t43;
    unsigned int t45;
    __int64 t52;
    unsigned int t54;
    __int64 t58;
    int t60;
    unsigned char t86;
    unsigned char t90;
    unsigned char t94;
    unsigned char t98;
    unsigned char t100;
    __int64 t109;
    int t111;
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (unsigned int)((int)(-1));
    v1013 = (__int64)((__int64)(a2));
    v1014 = (__int64)((__int64)(a0));
    v1015 = (unsigned int)((unsigned int)(a3));
    if ((__int64)(a0) == (__int64)(*(__int64*)DAT_1459d6fd0)) {
        v1016 = (__int64)(*(__int64*)((char*)((__int64)(a2))));
        if (v1016 == (__int64)0) goto L140d90220;
        v1017 = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
        v1018 = (__int64)(*(__int64*)((char*)(v1017) + 224));
        v1023 = (__int64)FUN_14008afa0((__int64)(v1016));
        if (v1023 == v1018) {
            v1032 = (__int64)(*(__int64*)((char*)(v1013)));
            FUN_140094860((__int64)(v1032));
        }
    }
    v1046 = (__int64)(*(__int64*)((char*)(v1013)));
    if (v1046 != (__int64)0) {
        v1047 = (__int64)((__int64)&lframe);
        v1052 = (__int64)FUN_14008b620((__int64)(v1046), (__int64)(v1047));
        v1061 = (__int64)((__int64)&lframe + (__int64)8);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1011);
        v1062 = (__int64)(v1052);
        FUN_14000ac90((__int64)(v1062), (__int64)(v1061));
        v1076 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
        if (v1076 != (__int64)0) {
            v1077 = (unsigned int)(*(int*)((char*)(v1076) + 20));
            if (v1014 != (__int64)0) {
                t13 = (int)((int)*(int*)((char*)(v1014) + 40) & (int)1023);
                if (t13 == (int)0) {
                    v1078 = (unsigned int)((int)(*(int*)DAT_1438cce04));
                    v_lh0 = (int)(v1078);
                    goto L140d900db;
                }
            }
            v1079 = (__int64)((__int64)&v_lh0);
            v1080 = (__int64)(v1014);
            FUN_14000a8a0((__int64)(v1079), (__int64)(v1080));
            L140d900db:;
            v1094 = (__int64)(*(__int64*)((char*)(v1076) + 256));
            v1095 = (__int64)((__int64)&v_lh0);
            FUN_140087dd0((__int64)(v1094), (__int64)(v1095));
            v1109 = (__int64)(*(__int64*)((char*)(v1076)));
            v1110 = (unsigned int)((int)1024);
            v1111 = (__int64)(v1076);
            ((vc0*)(v1111))->s13((int)((int)(v1110)));
            v1125 = (__int64)((__int64)&lframe + (__int64)80);
            *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1011);
            *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1011);
            *(int*)((char*)((__int64)&lframe) + 72) = (int)((unsigned int)(v1011));
            FUN_141b10d00((__int64)(v1125));
            v1139 = (__int64)((__int64)(*(__int64*)DAT_1458cee98));
            v1140 = (__int64)((__int64)&lframe + (__int64)56);
            v1141 = (__int64)(v1014);
            v1142 = (unsigned int)(v1077);
            FUN_140f069f0((__int64)(v1139), (int)((int)(v1142)), (__int64)(v1141), (__int64)(v1140));
            v1156 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 80));
            if (v1156 != (unsigned int)0) {
                v1157 = (__int64)(v1011);
                v1158 = (unsigned int)(v1156);
                do {
                    v1159 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 64));
                    v1160 = (__int64)((__int64)&lframe + (__int64)16);
                    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1011);
                    v1161 = (__int64)(v1159 + v1157);
                    FUN_140023740((__int64)(v1161), (__int64)(v1160));
                    v1175 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
                    if (v1175 != (__int64)0) {
                        v1176 = (__int64)(*(__int64*)((char*)(v1175) + 768));
                        v1177 = (unsigned int)((int)(*(int*)DAT_1438cce04));
                        v1178 = (unsigned int)(v1177);
                        if (v1176 != (__int64)0) {
                            v1178 = (unsigned int)(*(int*)((char*)(v1176) + 48));
                        }
                        v1179 = (__int64)(v1011);
                        v1180 = (__int64)((v1178 != (unsigned int)0) ? v1014 : v1179);
                        if (v1176 != (__int64)0) {
                            if (v1180 != (__int64)0) {
                                t35 = (int)((int)*(int*)((char*)(v1180) + 40) & (int)1023);
                                if (t35 == (int)0) {
                                    v_lh2 = (int)(v1177);
                                    goto L140d9019f;
                                }
                            }
                            v1181 = (__int64)((__int64)&v_lh2);
                            FUN_14000a8a0((__int64)(v1181), (__int64)(v1180), (__int64)(v1176));
                            L140d9019f:;
                            v1195 = (__int64)(*(__int64*)((char*)(v1175) + 768));
                            v1196 = (__int64)((__int64)&v_lh2);
                            v1197 = (__int64)(v1175);
                            FUN_140e2a2a0((__int64)(v1195), (__int64)(v1197), (__int64)(v1196));
                        }
                        v1211 = (__int64)(v1175 + (__int64)32);
                        v1212 = (unsigned int)(v1012);
                        t43 = (__int64)((__int64)&*(int*)((char*)(v1211) + 8));
                        v1214 = (int)_InterlockedDecrement((long*)(t43));
                        t45 = (unsigned int)(v1214 & (unsigned int)1023);
                        if (t45 == (unsigned int)0) {
                            v1215 = (__int64)(*(__int64*)((char*)(v1211)));
                            ((vc1*)(v1211))->s1();
                        }
                    }
                    v1157 = (__int64)(v1157 + (__int64)4);
                    v1158 = (__int64)(v1158 - (__int64)1);
                } while (v1158 != (__int64)0);
                v1076 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
            }
            if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 64) != v1011) {
                v1230 = (__int64)((__int64)&lframe + (__int64)56);
                FUN_141b114b0((__int64)(v1230));
                *(int*)((char*)((__int64)&lframe) + 80) = (int)((unsigned int)(v1011));
            }
            v1244 = (__int64)((__int64)&lframe + (__int64)80);
            FUN_141b10fc0((__int64)(v1244));
            v1258 = (__int64)(v1076 + (__int64)32);
            v1259 = (unsigned int)(v1012);
            t52 = (__int64)((__int64)&*(int*)((char*)(v1258) + 8));
            v1261 = (int)_InterlockedDecrement((long*)(t52));
            t54 = (unsigned int)(v1261 & (unsigned int)1023);
            if (t54 == (unsigned int)0) {
                v1262 = (__int64)(*(__int64*)((char*)(v1258)));
                ((vc2*)(v1258))->s1();
            }
            v1015 = (unsigned int)((int)(a3));
        }
    }
    L140d90220:;
    v1276 = (__int64)(*(__int64*)((char*)(v1013)));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1276);
    if (v1276 != (__int64)0) {
        t58 = (__int64)((__int64)&*(int*)((char*)(v1276)));
        t60 = (int)_InterlockedIncrement((long*)(t58));
    }
    v1277 = (__int64)((__int64)(a4));
    v1278 = (__int64)((__int64)(a1));
    v1279 = (__int64)((__int64)&lframe + (__int64)24);
    v1280 = (unsigned int)(v1015);
    v1281 = (__int64)(v1014);
    FUN_1403f9750((__int64)(v1281), (__int64)(v1278), (__int64)(v1279), (int)((int)(v1280)), (__int64)(v1277));
    v1295 = (__int64)((__int64)(*(__int64*)DAT_1459d6fd0));
    v1296 = (__int64)((__int64)(a1));
    if (v1014 == v1295) {
        if ((unsigned char)*(unsigned char*)((char*)(v1296) + 26) == (unsigned char)44) {
            std::atomic_signal_fence(std::memory_order_seq_cst); v1297 = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
            v1298 = (__int64)(*(__int64*)((char*)(v1297) + 768));
            if (v1298 != (__int64)0) {
                v1299 = (unsigned int)((int)(*(int*)DAT_1458e2998));
                v1304 = (__int64)FUN_140e70530((__int64)(v1298), (int)((int)(v1299)));
                v1296 = (__int64)((__int64)(a1));
                v1297 = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
                v1295 = (__int64)((__int64)(*(__int64*)DAT_1459d6fd0));
            } else {
                v1304 = (__int64)(v1011);
            }
            if (v1304 == v1296) {
                v1313 = (__int64)(*(__int64*)((char*)(v1014)));
                v1314 = (unsigned int)((unsigned int)0);
                v1315 = (__int64)(v1014);
                v1320 = (__int64)((vc3*)(v1315))->s161((int)((int)(v1314)), (__int64)(v1295));
                v1329 = (unsigned int)((int)(*(int*)DAT_1458e2998));
                v1330 = (unsigned int)((unsigned int)0);
                v1331 = (__int64)(v1320);
                v1332 = (__int64)(v1297);
                FUN_140dfd140((__int64)(v1332), (__int64)(v1331), (int)((int)(v1329)), (int)((int)(v1330)));
                v1296 = (__int64)((__int64)(a1));
                v1295 = (__int64)((__int64)(*(__int64*)DAT_1459d6fd0));
            }
        }
    }
    v1346 = (__int64)(*(__int64*)((char*)(v1014) + 768));
    if (v1346 != (__int64)0) {
        if ((unsigned char)*(unsigned char*)((char*)(v1296) + 26) == (unsigned char)44) {
            v1348 = (__int64)((__int64)&a1);
            v1349 = (__int64)((__int64)&lframe + (__int64)32);
            v1350 = (unsigned char)((unsigned char)43);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1348);
            v1351 = (__int64)((__int64)&lframe + (__int64)40);
            *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1014);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1351);
            FUN_140dd7100((__int64)(v1346), (unsigned char)(v1350), (__int64)(v1349));
            v1296 = (__int64)((__int64)(a1));
            v1295 = (__int64)((__int64)(*(__int64*)DAT_1459d6fd0));
        }
    }
    if (v1277 != (__int64)0) {
        v1365 = (unsigned int)(*(int*)((char*)(v1014) + 16));
        v1366 = (unsigned int)(v1365 >> (unsigned char)11);
        t86 = (unsigned char)((unsigned char)(v1366) & (unsigned char)1);
        if (t86 == (unsigned char)0) {
            v1367 = (__int64)(((unsigned char)*(unsigned char*)((char*)(v1277) + 26) == (unsigned char)65) ? v1277 : v1011);
            if (v1367 != (__int64)0) {
                v1368 = (unsigned int)(*(int*)((char*)(v1367) + 16));
                v1369 = (unsigned int)(v1368 >> (unsigned char)11);
                t90 = (unsigned char)((unsigned char)(v1369) & (unsigned char)1);
                if (t90 == (unsigned char)0) {
                    v1370 = (unsigned int)(*(unsigned char*)((char*)(v1296) + 26));
                    if (v1370 != (unsigned int)29) {
                        if (v1370 != (unsigned int)43) goto L140d9039d;
                        v1371 = (unsigned int)(*(int*)((char*)(v1296) + 680));
                        v1372 = (unsigned int)(v1371 >> (unsigned char)13);
                        t94 = (unsigned char)((unsigned char)(v1372) & (unsigned char)1);
                        if (t94 != (unsigned char)0) goto L140d9039d;
                    }
                    if (v1014 != v1295) {
                        if (v1277 != v1295) goto L140d9039d;
                    }
                    v1373 = (unsigned int)(*(int*)((char*)(v1014) + 720));
                    v1374 = (unsigned int)(v1373 >> (unsigned char)26);
                    t98 = (unsigned char)((unsigned char)(v1374) & (unsigned char)1);
                    if (t98 == (unsigned char)0) {
                        v1375 = (unsigned int)(*(int*)((char*)(v1367) + 720));
                        v1376 = (unsigned int)(v1375 >> (unsigned char)26);
                        t100 = (unsigned char)((unsigned char)(v1376) & (unsigned char)1);
                        if (t100 == (unsigned char)0) goto L140d9039d;
                    }
                    v1377 = (__int64)((v1014 != v1295) ? v1014 : v1367);
                    v1378 = (__int64)(*(__int64*)((char*)(v1377) + 768));
                    if (v1378 != (__int64)0) {
                        if ((unsigned char)*(unsigned char*)((char*)(v1378) + 223) <= (unsigned char)1) {
                            v1379 = (unsigned int)((int)577);
                            FUN_140e74920((__int64)(v1378), (int)((int)(v1379)));
                        }
                    }
                }
            }
        }
    }
    L140d9039d:;
    v1393 = (__int64)(*(__int64*)((char*)(v1013)));
    if (v1393 != (__int64)0) {
        t109 = (__int64)((__int64)&*(int*)((char*)(v1393)));
        t111 = (int)_InterlockedDecrement((long*)(t109));
        if (t111 == (int)0) {
            v1397 = (__int64)(v1393);
            FUN_140080790((__int64)(v1397));
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1411 = (__int64)((__int64)DAT_1438cce00);
                v1412 = (__int64)((__int64)DAT_1438cc980);
                FUN_141b0f450((__int64)(v1412), (__int64)(v1411));
            }
            v1426 = (__int64)((__int64)DAT_1438cc980);
            v1427 = (unsigned int)((unsigned int)0);
            v1428 = (__int64)(v1393);
            FUN_141b0f2e0((__int64)(v1426), (__int64)(v1428), (int)((int)(v1427)));
        }
    }
    return;
}
}   // namespace f4m_140d90010

// @f4 0x140d90410
namespace f4m_140d90410 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_140dd4510(void* table, void* query);

struct PathQuery {
    void* object;
    int first;
    int second;
    void* fromSelf;
    int value;
    int result;
};

// Looks up a path under the object's lock and writes the value back.
// src: reasoned from the lock pair and the signed compare.
class PathingObject {
public:
    uint64_t unk00;
    bool FUN_140d90410(void* object, int first, int second, int unused, int* value);
};

bool PathingObject::FUN_140d90410(void* object, int first, int second, int unused, int* value) {
    (void)unused;
    void* fromSelf = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 0x300);
    void* node = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 0xf8);
    PathQuery query;
    query.object = object;
    query.first = first;
    query.second = second;
    query.fromSelf = fromSelf;
    query.value = *value;
    query.result = 0;
    if (node) {
        void* lock = reinterpret_cast<unsigned char*>(node) + 0x78;
        FUN_141b10930(lock);
        FUN_140dd4510(reinterpret_cast<unsigned char*>(node) + 0x58, &query);
        if (lock)
            FUN_141b10bf0(lock);
    }
    *value = query.value;
    return query.result >= query.second;
}
}   // namespace f4m_140d90410

// @f4 0x140d905c0
namespace f4m_140d905c0 {
extern "C" void FUN_14058d890(void* self, void* obj, uint32_t a, uint32_t b);

extern "C" void FUN_140d905c0(void* self, uint8_t flag)
{
    if (flag) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void* (*GetFn)(void*);
        void* result = reinterpret_cast<GetFn>(vtable[0x2E0 / 8])(self);
        if (result != nullptr) {
            FUN_14058d890(result, self, 1, 0);
        }
    }
}
}   // namespace f4m_140d905c0

// @f4 0x140d90600
namespace f4m_140d90600 {
class Actor;
class CombatGroup;

extern Actor* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;

struct ActorVTable_140d90600
{
    uint8_t pad00[0x790];
    void* (*getCombatGroup)(Actor*);
};

struct Actor_140d90600
{
    void* vtable;
    uint8_t pad08[0x2c8];
    uint32_t flags;
};

bool FUN_140dfe140(const Actor* object);
uint32_t FUN_140dda020(void* group, void* out, uint8_t arg);
bool FUN_140d906e0(Actor* self, Actor* other, uint8_t flags);

class Actor
{
public:
    bool CanAttackActor(Actor* apActor);
};

// src: PC_PDB_2019 0x140d90600
bool Actor::CanAttackActor(Actor* apActor)
{
    if (apActor != 0 && apActor != this)
    {
        if (FUN_140dfe140(this))
        {
            if (FUN_140dfe140(apActor))
                goto return_true;
        }
        uint32_t flags = ((Actor_140d90600*)apActor)->flags;
        flags >>= 26;
        if ((uint8_t)flags & 1)
            goto return_true;
        if (apActor != DAT_145aa4388)
        {
            if (this != DAT_1459d6fd0)
            {
                uint32_t selfFlags = ((Actor_140d90600*)this)->flags;
                selfFlags >>= 26;
                if (!((uint8_t)selfFlags & 1))
                    goto tail;
            }
            ActorVTable_140d90600* vt = *(ActorVTable_140d90600**)apActor;
            void* group = vt->getCombatGroup(apActor);
            if (group != 0)
            {
                void* result;
                if (FUN_140dda020(group, &result, 0) == 0)
                    goto return_true;
            }
            if (FUN_140d906e0(apActor, DAT_145aa4388, 255))
                goto return_true;
        }
    }
tail:
    if (!FUN_140d906e0(this, apActor, 1))
        return false;
return_true:
    return true;
}
}   // namespace f4m_140d90600

// @f4 0x140d90bd0
namespace f4m_140d90bd0 {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad00[0x10];
    const ActorValueInfo* pAggression;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo* apInfo) const;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    uint8_t pad08[0x50];
};

class Actor;

extern "C" ActorValue& FUN_14006b1f0();
extern "C" bool FUN_140ca6f90(Actor& arAttacker, const Actor& arTarget, bool& arShouldAttack);
extern "C" int32_t FUN_140da3190(Actor* apThis, Actor* apTarget, bool abIgnoreCrime);

class Actor : public TESObjectREFR, public ActorValueOwner
{
public:
    uint8_t pad60[0x3DC];
    uint32_t uiFlagsLow : 15;
    uint32_t bIsEssentialOrHostile : 1;
    uint32_t uiFlagsHigh : 16;

    bool IsHostileBit() const { return bIsEssentialOrHostile != 0; }
    bool ShouldAttackWithoutCrime(Actor* apActor);
};

// src: PC_PDB_2019 0x140d90bd0
bool Actor::ShouldAttackWithoutCrime(Actor* apActor)
{
    const ActorValueInfo* pAggression = FUN_14006b1f0().pAggression;
    int32_t iAggression = static_cast<int32_t>(GetActorValue(pAggression));
    if (iAggression == -1)
    {
        return false;
    }

    bool bShouldAttack = false;
    if (!FUN_140ca6f90(*this, *apActor, bShouldAttack))
    {
        int32_t eReaction = FUN_140da3190(this, apActor, true);
        switch (iAggression)
        {
        case 0:
            if (eReaction == 1)
            {
                if (apActor->IsHostileBit())
                {
                    bShouldAttack = true;
                }
                return bShouldAttack;
            }
            break;
        case 1:
            if (eReaction == 1)
            {
                return true;
            }
            break;
        case 2:
            if (eReaction <= 1)
            {
                return true;
            }
            break;
        default:
            break;
        }
    }
    return bShouldAttack;
}
}   // namespace f4m_140d90bd0

// @f4 0x140d90cc0
namespace f4m_140d90cc0 {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
};
class ActorValue {
public:
  ActorValueInfo *earlierValues[0x158 / 8];
  ActorValueInfo *pMORALITY;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char interfaces[0x58 - 0x30];
  ActorValueOwner actorValues;
};
class AIProcess {
public:
  ActorHandle GetCommandingActor() const throw();
};
extern const ActorHandle DAT_1438cce04;
class Actor : public TESObjectREFR {
public:
  char actorData[0x2d0 - 0x60];
  unsigned m_uFlags;
  char processState[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char references[0x384 - 0x308];
  ActorHandle hMyKiller;
  char controls[0x43c - 0x388];
  unsigned uiFlags;
  ActorHandle GetCommandingActor() const {
    if (pCurrentProcess)
      return pCurrentProcess->GetCommandingActor();
    return DAT_1438cce04;
  }
  bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
  bool IsCommanded() const { return (uiFlags & 0x10000) != 0; }
  struct Methods {
    void *formMethods[192];
    bool (*IsDead)(Actor *, bool) throw();
    void *actorMethods[254 - 193];
    bool (*IsInCombat)(Actor *) throw();
  };
  Methods *QMethods() { return *reinterpret_cast<Methods **>(this); }
  bool GetShouldHelp(Actor *apActor) throw();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
class TESFaction;
class CombatManager;
extern Actor *DAT_145aa4388;
extern CombatManager *DAT_1459d9dc8;
extern class TESFaction *FUN_140d7ed10(Actor const *self) throw();
extern bool FUN_1405a60f0(TESFaction *self) throw();
extern int FUN_140e43f30(AIProcess const *self) throw();
extern bool FUN_140e2a4d0(AIProcess const *self) throw();
extern bool FUN_141085440(CombatManager *self, class Actor *apActor,
                          class Actor *apAttacker) throw();
extern class ActorValue &FUN_14006b1f0() throw();
extern bool FUN_140d91080(Actor *self, class Actor *apActor) throw();
extern bool FUN_140dff960(Actor const *self, class Actor *apActor) throw();
extern bool FUN_140d96510(Actor *self) throw();
extern int FUN_140da37c0(Actor *self) throw();
extern int FUN_140da37f0(Actor *self) throw();
extern int FUN_140da2fb0(Actor *self, class Actor *apActor) throw();

// src: PC_PDB_2019 0x140d90cc0
bool Actor::GetShouldHelp(Actor *apActor) throw() {
  bool bcrimecaused = false;
  if (!apActor)
    return false;
  if (apActor == this)
    return true;
  if (apActor->IsCommanded()) {
    const ActorHandle handle = apActor->GetCommandingActor();
    NiPointer<Actor> spowner;
    ActorManager::GetSmartPointer(handle, spowner);
    if (spowner.ptr)
      return GetShouldHelp(spowner.ptr);
  }
  if (IsCommanded()) {
    const ActorHandle handle = GetCommandingActor();
    NiPointer<Actor> spowner;
    ActorManager::GetSmartPointer(handle, spowner);
    if (spowner.ptr)
      return spowner->GetShouldHelp(apActor);
  }
  TESFaction *faction;
  if ((apActor == DAT_145aa4388 && (faction = FUN_140d7ed10(this)) &&
       FUN_1405a60f0(faction)) ||
      (apActor->pCurrentProcess &&
       (FUN_140e43f30(apActor->pCurrentProcess) > 0 ||
        (FUN_140e2a4d0(apActor->pCurrentProcess) &&
         apActor->QMethods()->IsInCombat(apActor) &&
         !FUN_141085440(DAT_1459d9dc8, this, apActor))))) {
    const ActorValueInfo *morality = FUN_14006b1f0().pMORALITY;
    if (actorValues.GetActorValue(*morality) > 0.0f)
      bcrimecaused = true;
  } else if (apActor->pCurrentProcess &&
             FUN_140e2a4d0(apActor->pCurrentProcess) &&
             apActor->QMethods()->IsDead(apActor, false)) {
    const ActorValueInfo *morality = FUN_14006b1f0().pMORALITY;
    if (actorValues.GetActorValue(*morality) > 0.0f) {
      const ActorHandle handle = apActor->hMyKiller;
      NiPointer<Actor> spkiller;
      ActorManager::GetSmartPointer(handle, spkiller);
      bcrimecaused = spkiller.ptr && !FUN_140d91080(this, spkiller.ptr);
    }
  }
  if (!bcrimecaused && IsPlayerTeammate()) {
    if (apActor == DAT_145aa4388) {
      if (FUN_140d96510(this))
        return false;
      else
        return true;
    }
    if (apActor->QMethods()->IsInCombat(apActor) &&
        (FUN_140dff960(apActor, DAT_145aa4388) || FUN_140dff960(apActor, this)))
      return false;
    return DAT_145aa4388->GetShouldHelp(apActor);
  }
  if (apActor->IsPlayerTeammate())
    return GetShouldHelp(DAT_145aa4388);
  bool bhelp = false;
  if (!bcrimecaused) {
    if (FUN_140da37c0(apActor) == 3)
      return false;
    int assistance = FUN_140da37f0(this);
    int reaction = FUN_140da2fb0(this, apActor);
    switch (assistance) {
    case 1:
      if (reaction == 2)
        bhelp = true;
      break;
    case 2:
      if (reaction == 3 || reaction == 2)
        bhelp = true;
      break;
    }
  }
  return bhelp;
}
}   // namespace f4m_140d90cc0
