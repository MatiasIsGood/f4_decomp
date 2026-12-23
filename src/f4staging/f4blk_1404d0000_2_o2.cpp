// src/f4staging/f4blk_1404d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1404d20a0
namespace f4m_1404d20a0 {
struct ObjectReference;
struct Quest;
struct Location;
struct DebugLog;

struct ConditionReference
{
    ObjectReference* reference;
};

extern __declspec(thread) Quest* DAT_146a8c850;
extern __declspec(thread) bool DAT_146a8c830;
extern DebugLog* DAT_1458e0ae0;

Location* FUN_1405dd0a0(Quest* quest, uint32_t aliasId);
bool FUN_14037fd10(Location* location, ObjectReference* reference, bool useEditorLocation);
void FUN_141262e90(DebugLog* log, const char* format, ...);

bool FUN_1404d20a0(const ConditionReference* subject, uint32_t aliasId,
                    const void* conditionArgument, float* result)
{
    *result = 0.0f;
    if (Quest* quest = DAT_146a8c850)
    {
        Location* location = FUN_1405dd0a0(quest, aliasId);
        ObjectReference* reference = subject->reference;
        if (reference && location && FUN_14037fd10(location, reference, false))
            *result = 1.0f;
    }

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetInCurrentLocAliasConditionFunction >> %0.2f",
                      static_cast<double>(*result));
    return true;
}
}   // namespace f4m_1404d20a0

// @f4 0x1404d2150
namespace f4m_1404d2150 {
// FUN_1404d2150: GetIsAlias condition. Sets a_result to 1.0 when the subject fills alias
// a_aliasID (passed as a condition parameter) of the quest currently running conditions on this thread, and prints the answer
// when condition results are being shown.

struct RefHandle
{
    RefHandle() : value(0) {}

    unsigned int value;
};

class TESObjectREFR
{
public:
    RefHandle FUN_140411410();
};

class TESQuest
{
public:
    bool FUN_1405dcfd0(unsigned int a_aliasID, const RefHandle& a_handle);
};

class ConsoleLog;

extern __declspec(thread) TESQuest* DAT_146a8c850;
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

void FUN_141262e90(ConsoleLog* a_log, const char* a_format, ...);

bool FUN_1404d2150(TESObjectREFR** a_subject, void* a_aliasID, void* a_unused, float* a_result)
{
    unsigned int aliasID = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(a_aliasID));
    *a_result = 0.0f;
    if (DAT_146a8c850 && *a_subject) {
        if (DAT_146a8c850->FUN_1405dcfd0(aliasID, (*a_subject)->FUN_140411410())) {
            *a_result = 1.0f;
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "GetIsAlias >> %0.2f", *a_result);
    }
    return true;
}
}   // namespace f4m_1404d2150

// @f4 0x1404d2210
namespace f4m_1404d2210 {
struct Location;
struct ObjectReference;
struct LocationAliasTable;
struct ConditionLogger;

extern __declspec(thread) LocationAliasTable* DAT_146a8c850;
extern __declspec(thread) bool DAT_146a8c830;
extern ConditionLogger* DAT_1458e0ae0;

Location* FUN_1405dd0a0(LocationAliasTable* aliases, uint32_t alias);
bool FUN_14037fd10(Location* location, ObjectReference* reference, bool useEditorLocation);
void FUN_141262e90(ConditionLogger* logger, const char* format, ...);

bool FUN_1404d2210(ObjectReference* const* subject, uint32_t alias, const void* condition, float* result)
{
    *result = 0.0f;
    if (DAT_146a8c850)
    {
        Location* location = FUN_1405dd0a0(DAT_146a8c850, alias);
        if (*subject && location && FUN_14037fd10(location, *subject, true))
        {
            *result = 1.0f;
        }
    }
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "GetIsEditorLocAlias >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404d2210

// @f4 0x1404d22c0
namespace f4m_1404d22c0 {
class TESObjectREFR;

bool FUN_1404db040(TESObjectREFR* ref, TESObjectREFR* other);  // whether two references have the same editor location

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasSameEditorLocationAsRef, condition function)
bool Cmd_HasSameEditorLocationAsRef_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (FUN_1404db040(params.m_actionRef, (TESObjectREFR*)param1))
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("HasSameEditorLocAsRef >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d22c0

// @f4 0x1404d2330
namespace f4m_1404d2330 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual unsigned char s1();
};

extern unsigned char DAT_142c95418[];
extern unsigned char DAT_1438cce04[];
extern unsigned char DAT_1458e0ae0[];
extern __declspec(thread) unsigned char DAT_146a8c830[];
extern __declspec(thread) unsigned char DAT_146a8c850[];
void FUN_14000ab60(__int64, __int64);
void FUN_14000ac90(__int64, __int64);
unsigned char FUN_1404db040(__int64, __int64, __int64);
void FUN_1405dcf60(__int64, __int64, int);
bool FUN_141262e90(__int64, __int64, ...) throw();
__forceinline void Help_1(__int64& v1064, __int64& v_lh3)
{
    v1064 = (__int64)(v_lh3);
}

static __forceinline void Help_2(__int64& t11, __int64& v1064, int& t13, __int64& v_lh3)
{
    t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
    t13 = (int)_InterlockedIncrement((long*)(t11));
    v1064 = (__int64)(v_lh3);
}

unsigned char FUN_1404d2330(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    unsigned int v1007;
    __int64 v1008;
    
    __int64 v1010;
    __int64 v1011;
    int v_lh0;
    __int64 v1012;
    __int64 v1013;
    
    unsigned int v1029;
    unsigned int v1030;
    __int64 v1032;
    
    unsigned int v1034;
    __int64 v1048;
    
    __int64 v_lh3;
    __int64 v1063;
    __int64 v1064;
    __int64 v1066;
    __int64 v1065;
    
    unsigned int v1067;
    unsigned int v1069;
    __int64 v1070;
    __int64 v1084;
    unsigned int v1085;
    unsigned int v1087;
    __int64 v1088;
    __int64 v1102;
    __int64 v1104;
    __int64 v1103;
    
    unsigned char v1109;
    unsigned int v1118;
    float v1119;
    __int64 v1120;
    __int64 v1121;
    double v1122;
    __int64 v1136;
    unsigned int v1138;
    __int64 v1139;
    unsigned char v1152;
    int v_lh1;
    __int64 t11;
    
    __int64 t15;
    unsigned int t17;
    __int64 t21;
    
    __int64 t35;
    unsigned int t37;
    *(int*)((char*)((__int64)(a3))) = (int)((int)0);
    v1007 = (unsigned int)((int)(*(int*)DAT_1438cce04));
    v1008 = (__int64)((__int64)(a1));
    __int64 v1009;
    v1009 = (__int64)((__int64)(a0));
    {
      __int64 v_lh2;
    v1010 = (__int64)((__int64)&v_lh2);
    v1011 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1007);
    v1012 = (__int64)((__int64)(a3));
    v1013 = (__int64)((__int64)(a2));
    v_lh2 = (__int64)((__int64)0);
    FUN_14000ac90((__int64)(v1011), (__int64)(v1010));
    v1029 = (unsigned int)((int)2128);
    v1030 = (unsigned int)((int)(-1));
    v1032 = (__int64)((__int64)(*(__int64*)DAT_146a8c850));
      __int64 v1033;
    if (v1032 != (__int64)0) {
          int t13;
          __int64 v1049;
          unsigned int t23;
        v1033 = (__int64)((__int64)&v_lh1);
        v1034 = (unsigned int)((unsigned int)(v1008));
        FUN_1405dcf60((__int64)(v1032), (__int64)(v1033), (int)((int)(v1034)));
        v1048 = (__int64)((__int64)&v_lh3);
        v1049 = (__int64)((__int64)&v_lh1);
        v_lh3 = (__int64)((__int64)0);
        FUN_14000ab60((__int64)(v1049), (__int64)(v1048));
        v1063 = (__int64)(v_lh2);
        v1064 = (__int64)(v_lh3);
        if (v1063 != v1064) {
            v1065 = (__int64)(v1063);
            if (v1064 != (__int64)0) {
                t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
                t13 = (int)_InterlockedIncrement((long*)(t11));
                v1064 = (__int64)(v_lh3);
            }
            v1063 = (__int64)(v1064);
            v_lh2 = (__int64)(v1064);
            if (v1065 != (__int64)0) {
                v1066 = (__int64)(v1065 + (__int64)32);
                v1067 = (unsigned int)(v1030);
                t15 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
                v1069 = (int)_InterlockedDecrement((long*)(t15));
                t17 = (unsigned int)(v1069 & (unsigned int)1023);
                if (t17 == (unsigned int)0) {
                    v1070 = (__int64)(*(__int64*)((char*)(v1066)));
                    ((vc0*)(v1066))->s1();
                }
                Help_1(v1064, v_lh3);
              }
                v1063 = (__int64)(v_lh2);
            
        }
        if (v1064 == (__int64)0) goto L1404d2625;
        v1084 = (__int64)(v1064 + (__int64)32);
        v1085 = (unsigned int)(v1030);
        t21 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        v1087 = (int)_InterlockedDecrement((long*)(t21));
        t23 = (unsigned int)(v1087 & (unsigned int)1023);
        if (t23 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((vc1*)(v1084))->s1();
        }
    }
    v1063 = (__int64)(v_lh2);
    }
    L1404d2625:;
    v1102 = (__int64)(*(__int64*)((char*)(v1009)));
    v1103 = (__int64)(v1013);
    v1104 = (__int64)(v1063);
    v1109 = (unsigned char)FUN_1404db040((__int64)(v1102), (__int64)(v1104), (__int64)(v1103));
    if (v1109 != (unsigned char)0) {
        *(int*)((char*)(v1012)) = (int)((int)1065353216);
    }
    v1118 = (unsigned int)((int)2096);
    if ((unsigned char)(*(unsigned char*)DAT_146a8c830) != (unsigned char)0) {
        v1119 = (float)(*(float*)((char*)(v1012)));
        v1120 = (__int64)((__int64)(*(__int64*)DAT_1458e0ae0));
        v1121 = (__int64)((__int64)DAT_142c95418);
        v1122 = (double)(v1119);
        v1118 = (unsigned char)FUN_141262e90((__int64)(v1120), (__int64)(v1121), (double)(v1122));
    }
    if (v1063 != (__int64)0) {
        v1136 = (__int64)(v1063 + (__int64)32);
        t35 = (__int64)((__int64)&*(int*)((char*)(v1136) + 8));
        v1138 = (int)_InterlockedDecrement((long*)(t35));
        t37 = (unsigned int)(v1138 & (unsigned int)1023);
        if (t37 == (unsigned int)0) {
            v1139 = (__int64)(*(__int64*)((char*)(v1136)));
            v1118 = (unsigned char)((vc2*)(v1136))->s1();
        }
    }
    v1152 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1152);
}
}   // namespace f4m_1404d2330

// @f4 0x1404d24b0
namespace f4m_1404d24b0 {
class TESObjectREFR;

bool FUN_1404db0e0(TESObjectREFR* subject, void* target);

extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "IsInSameCurrentLocAsRef >> %0.2f"
bool IsInSameCurrentLocAsRef(TESObjectREFR** subject, void* target, void* unused, float* result)
{
    *result = 0.0f;
    if (FUN_1404db0e0(*subject, target))
        *result = 1.0f;
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "IsInSameCurrentLocAsRef >> %0.2f", *result);
    return true;
}
}   // namespace f4m_1404d24b0

// @f4 0x1404d2520
namespace f4m_1404d2520 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual unsigned char s1();
};

extern unsigned char DAT_142c95468[];
extern unsigned char DAT_1438cce04[];
extern unsigned char DAT_1458e0ae0[];
extern __declspec(thread) unsigned char DAT_146a8c830[];
extern __declspec(thread) unsigned char DAT_146a8c850[];
void FUN_14000ab60(__int64, __int64);
void FUN_14000ac90(__int64, __int64);
unsigned char FUN_1404db0e0(__int64, __int64, __int64);
void FUN_1405dcf60(__int64, __int64, int);
bool FUN_141262e90(__int64, __int64, ...) throw();
__forceinline void Help_1(__int64& v1064, __int64& v_lh3)
{
    v1064 = (__int64)(v_lh3);
}

static __forceinline void Help_2(__int64& t11, __int64& v1064, int& t13, __int64& v_lh3)
{
    t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
    t13 = (int)_InterlockedIncrement((long*)(t11));
    v1064 = (__int64)(v_lh3);
}

unsigned char FUN_1404d2520(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    unsigned int v1007;
    __int64 v1008;
    
    __int64 v1010;
    __int64 v1011;
    int v_lh0;
    __int64 v1012;
    __int64 v1013;
    
    unsigned int v1029;
    unsigned int v1030;
    __int64 v1032;
    
    unsigned int v1034;
    __int64 v1048;
    
    __int64 v_lh3;
    __int64 v1063;
    __int64 v1064;
    __int64 v1066;
    __int64 v1065;
    
    unsigned int v1067;
    unsigned int v1069;
    __int64 v1070;
    __int64 v1084;
    unsigned int v1085;
    unsigned int v1087;
    __int64 v1088;
    __int64 v1102;
    __int64 v1104;
    __int64 v1103;
    
    unsigned char v1109;
    unsigned int v1118;
    float v1119;
    __int64 v1120;
    __int64 v1121;
    double v1122;
    __int64 v1136;
    unsigned int v1138;
    __int64 v1139;
    unsigned char v1152;
    int v_lh1;
    __int64 t11;
    
    __int64 t15;
    unsigned int t17;
    __int64 t21;
    
    __int64 t35;
    unsigned int t37;
    *(int*)((char*)((__int64)(a3))) = (int)((int)0);
    v1007 = (unsigned int)((int)(*(int*)DAT_1438cce04));
    v1008 = (__int64)((__int64)(a1));
    __int64 v1009;
    v1009 = (__int64)((__int64)(a0));
    {
      __int64 v_lh2;
    v1010 = (__int64)((__int64)&v_lh2);
    v1011 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1007);
    v1012 = (__int64)((__int64)(a3));
    v1013 = (__int64)((__int64)(a2));
    v_lh2 = (__int64)((__int64)0);
    FUN_14000ac90((__int64)(v1011), (__int64)(v1010));
    v1029 = (unsigned int)((int)2128);
    v1030 = (unsigned int)((int)(-1));
    v1032 = (__int64)((__int64)(*(__int64*)DAT_146a8c850));
      __int64 v1033;
    if (v1032 != (__int64)0) {
          int t13;
          __int64 v1049;
          unsigned int t23;
        v1033 = (__int64)((__int64)&v_lh1);
        v1034 = (unsigned int)((unsigned int)(v1008));
        FUN_1405dcf60((__int64)(v1032), (__int64)(v1033), (int)((int)(v1034)));
        v1048 = (__int64)((__int64)&v_lh3);
        v1049 = (__int64)((__int64)&v_lh1);
        v_lh3 = (__int64)((__int64)0);
        FUN_14000ab60((__int64)(v1049), (__int64)(v1048));
        v1063 = (__int64)(v_lh2);
        v1064 = (__int64)(v_lh3);
        if (v1063 != v1064) {
            v1065 = (__int64)(v1063);
            if (v1064 != (__int64)0) {
                t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
                t13 = (int)_InterlockedIncrement((long*)(t11));
                v1064 = (__int64)(v_lh3);
            }
            v1063 = (__int64)(v1064);
            v_lh2 = (__int64)(v1064);
            if (v1065 != (__int64)0) {
                v1066 = (__int64)(v1065 + (__int64)32);
                v1067 = (unsigned int)(v1030);
                t15 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
                v1069 = (int)_InterlockedDecrement((long*)(t15));
                t17 = (unsigned int)(v1069 & (unsigned int)1023);
                if (t17 == (unsigned int)0) {
                    v1070 = (__int64)(*(__int64*)((char*)(v1066)));
                    ((vc0*)(v1066))->s1();
                }
                Help_1(v1064, v_lh3);
              }
                v1063 = (__int64)(v_lh2);
            
        }
        if (v1064 == (__int64)0) goto L1404d2625;
        v1084 = (__int64)(v1064 + (__int64)32);
        v1085 = (unsigned int)(v1030);
        t21 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        v1087 = (int)_InterlockedDecrement((long*)(t21));
        t23 = (unsigned int)(v1087 & (unsigned int)1023);
        if (t23 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((vc1*)(v1084))->s1();
        }
    }
    v1063 = (__int64)(v_lh2);
    }
    L1404d2625:;
    v1102 = (__int64)(*(__int64*)((char*)(v1009)));
    v1103 = (__int64)(v1013);
    v1104 = (__int64)(v1063);
    v1109 = (unsigned char)FUN_1404db0e0((__int64)(v1102), (__int64)(v1104), (__int64)(v1103));
    if (v1109 != (unsigned char)0) {
        *(int*)((char*)(v1012)) = (int)((int)1065353216);
    }
    v1118 = (unsigned int)((int)2096);
    if ((unsigned char)(*(unsigned char*)DAT_146a8c830) != (unsigned char)0) {
        v1119 = (float)(*(float*)((char*)(v1012)));
        v1120 = (__int64)((__int64)(*(__int64*)DAT_1458e0ae0));
        v1121 = (__int64)((__int64)DAT_142c95468);
        v1122 = (double)(v1119);
        v1118 = (unsigned char)FUN_141262e90((__int64)(v1120), (__int64)(v1121), (double)(v1122));
    }
    if (v1063 != (__int64)0) {
        v1136 = (__int64)(v1063 + (__int64)32);
        t35 = (__int64)((__int64)&*(int*)((char*)(v1136) + 8));
        v1138 = (int)_InterlockedDecrement((long*)(t35));
        t37 = (unsigned int)(v1138 & (unsigned int)1023);
        if (t37 == (unsigned int)0) {
            v1139 = (__int64)(*(__int64*)((char*)(v1136)));
            v1118 = (unsigned char)((vc2*)(v1136))->s1();
        }
    }
    v1152 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1152);
}
}   // namespace f4m_1404d2520

// @f4 0x1404d26a0
namespace f4m_1404d26a0 {
struct TESQuest;
struct BGSLocation;

// Console logging enabled for the calling thread.  // src: PDB 1.10.155
extern "C" __declspec(thread) unsigned char DAT_146a8c830;

// The quest whose alias is being resolved on this thread.  // src: PDB 1.10.155
extern "C" __declspec(thread) TESQuest* DAT_146a8c850;

// The ConsoleLog singleton.  // src: PDB 1.10.155
extern void* DAT_1458e0ae0;

extern const char DAT_142c95490[];  // "LocAliasIsLocation >> %0.2f"

// TESQuest::GetAliasedLoc  // src: PDB 1.10.155
extern BGSLocation* FUN_1405dd0a0(TESQuest* quest, unsigned int alias);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern void FUN_141262e90(void* console, const char* format, ...);

// Script::LocAliasIsLocationConditionFunction  // src: PDB 1.10.155
bool LocAliasIsLocationConditionFunction(void* arData, void* apParam1, BGSLocation* apParam2, float* afReturnValue)
{
    BGSLocation* aliasedLoc = nullptr;
    *afReturnValue = 0.0f;
    TESQuest* quest = DAT_146a8c850;
    if (quest != nullptr)
        aliasedLoc = FUN_1405dd0a0(quest, (unsigned int)apParam1);
    if (aliasedLoc == apParam2)
        *afReturnValue = 1.0f;
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c95490, static_cast<double>(*afReturnValue));
    return true;
}
}   // namespace f4m_1404d26a0

// @f4 0x1404d2740
namespace f4m_1404d2740 {
class BGSKeyword;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLinkedTo, condition function)
bool Cmd_IsLinkedTo_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->GetLinkedRef((BGSKeyword*)param2) == param1)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsLinkedTo >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d2740

// @f4 0x1404d27d0
namespace f4m_1404d27d0 {
class BGSKeyword;

// stand-in: BGSLocation
class BGSLocation {
public:
    float FUN_14037fd70(BGSKeyword* keyword);   // the value the location keeps for a keyword
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    BGSLocation* FUN_14040eff0();       // the reference's current location
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetKeywordDataForCurrentLocation, condition function)
bool Cmd_GetKeywordDataForCurrentLocation_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        BGSLocation* location = params.m_actionRef->FUN_14040eff0();
        if (location)
            result = location->FUN_14037fd70((BGSKeyword*)param1);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetKeywordDataForCurrentLocation >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d27d0

// @f4 0x1404d2860
namespace f4m_1404d2860 {
// Condition function: the location's data value for the keyword. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4, F4SE and the code.
class TESObjectREFR;
class BGSLocation;
class BGSKeyword;

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
float FUN_14037fd70(BGSLocation* location, BGSKeyword* keyword);

bool FUN_1404d2860(ConditionCheckParams& data, BGSLocation* location, BGSKeyword* keyword, float& result)
{
    result = 0.0f;
    if (location)
        result = FUN_14037fd70(location, keyword);
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetKeywordDataForLocation >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d2860

// @f4 0x1404d28e0
namespace f4m_1404d28e0 {
class TESObjectREFR;
class BGSKeyword;


// stand-in: BGSLocation
class BGSLocation {
public:
    float FUN_14037fd70(BGSKeyword* keyword);       // the keyword data value of the location
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* FUN_1405dd0a0(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest the condition runs for

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetKeywordDataForAlias, condition function)
bool Cmd_GetKeywordDataForAlias_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESQuest* quest = DAT_146a8c850;
    if (quest) {
        BGSLocation* location = quest->FUN_1405dd0a0((uint32_t)(uintptr_t)param1);
        if (location)
            result = location->FUN_14037fd70((BGSKeyword*)param2);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetKeywordDataForLocAlias >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d28e0

// @f4 0x1404d2980
namespace f4m_1404d2980 {
class TESObjectREFR;
class BGSKeyword;
class TBO_InstanceData;

// stand-in: BGSKeywordForm (the keyword list component of a form)
class BGSKeywordForm {
public:
    virtual void Unk_00();
    virtual bool HasKeyword(BGSKeyword* keyword, TBO_InstanceData* data) const;
};

// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x38];
    BGSKeywordForm m_keywordForm;       // 38
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* FUN_1405dd0a0(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest the condition runs for

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: LocationAliasHasKeyword, condition function)
bool Cmd_LocationAliasHasKeyword_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESQuest* quest = DAT_146a8c850;
    if (quest) {
        BGSLocation* location = quest->FUN_1405dd0a0((uint32_t)(uintptr_t)param1);
        BGSKeyword* keyword = (BGSKeyword*)param2;
        if (location && keyword) {
            if (location->m_keywordForm.HasKeyword(keyword, 0))
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("LocAliasHasKeyword >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d2980

// @f4 0x1404d2d10
namespace f4m_1404d2d10 {
class TESNPC;

// stand-in: BGSRelationship
class BGSRelationship {
public:
    int32_t FUN_1405887b0();            // the relationship level
};

BGSRelationship* FUN_1405b3b80(TESNPC* npc);        // the highest relationship of an NPC

extern const int32_t DAT_143714428[];   // relationship level -> script relationship rank

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor's base NPC
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetHighestRelationshipRank, condition function)
bool Cmd_GetHighestRelationshipRank_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            BGSRelationship* relationship = FUN_1405b3b80(actor->FUN_140d702a0());
            if (relationship)
                result = (float)DAT_143714428[relationship->FUN_1405887b0()];
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetHighestRelationshipRank >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d2d10

// @f4 0x1404d2dc0
namespace f4m_1404d2dc0 {
struct TESForm {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Actor : TESForm {
};

struct ActorBase;
struct RelationshipHolder;
struct ConsoleLog;

// The value a condition function reports: a float that is cleared through its bits.
union ConditionResult {
    float value;
    uint32_t bits;
};

// What a condition function is run on.
struct ConditionSubject {
    TESForm* reference;
};

ActorBase* FUN_140d702a0(Actor* actor);
RelationshipHolder* FUN_1405b3c40(ActorBase* base);
int32_t FUN_1405887b0(RelationshipHolder* holder);
void FUN_141262e90(ConsoleLog* log, const char* format, ...);

// The value reported for each relationship rank.
extern int32_t DAT_143714428[];
// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

// Condition function: the lowest relationship rank of the subject, when it is an actor (form type 0x41).
// src: STRING "GetLowestRelationshipRank >> %0.2f"
bool GetLowestRelationshipRank(ConditionSubject* subject, void* param1, void* param2, ConditionResult* result)
{
    result->bits = 0;
    TESForm* reference = subject->reference;
    if (reference) {
        Actor* actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor) {
            RelationshipHolder* holder = FUN_1405b3c40(FUN_140d702a0(actor));
            if (holder) {
                result->value = static_cast<float>(DAT_143714428[FUN_1405887b0(holder)]);
            }
            if (DAT_146a8c830) {
                FUN_141262e90(DAT_1458e0ae0, "GetLowestRelationshipRank >> %0.2f", result->value);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d2dc0

// @f4 0x1404d2e70
namespace f4m_1404d2e70 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (the actor base)
class TESNPC;

bool FUN_1405b3b20(TESNPC* npc);        // whether an actor base has any family relationship

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor base
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasFamilyRelationshipAny, condition function)
bool Cmd_HasFamilyRelationshipAny_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (FUN_1405b3b20(actor->FUN_140d702a0()))
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("HasFamilyRelationshipAny >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d2e70

// @f4 0x1404d2f00
namespace f4m_1404d2f00 {
class TESNPC;
class BGSAssociationType;
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor's base NPC
};

bool FUN_1405b3ac0(TESNPC* npc, BGSAssociationType* type);  // whether an NPC has any relationship of an association type

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasAssociationTypeAny, condition function)
bool Cmd_HasAssociationTypeAny_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        BGSAssociationType* type = (BGSAssociationType*)param1;
        if (actor && type) {
            if (FUN_1405b3ac0(actor->FUN_140d702a0(), type))
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("HasAssociationTypeAny >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d2f00

// @f4 0x1404d2fa0
namespace f4m_1404d2fa0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the story manager event a condition runs for
class StoryEventData {
public:
    uint32_t FUN_1407ee340(uint32_t function, uint32_t member, void* data);  // the value of an event data member
};

extern __declspec(thread) StoryEventData* DAT_146a8c888;   // the event the running condition belongs to

void FUN_14072e040(void* param, uint16_t& function, uint16_t& member);   // unpacks an event data parameter

// src: string in the executable (console command table: GetEventData, condition function)
bool Cmd_GetEventData_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    uint16_t function = 0;
    uint16_t member = 0;
    FUN_14072e040(param1, function, member);
    result = (float)DAT_146a8c888->FUN_1407ee340(function, member, param2);
    return true;
}
}   // namespace f4m_1404d2fa0
