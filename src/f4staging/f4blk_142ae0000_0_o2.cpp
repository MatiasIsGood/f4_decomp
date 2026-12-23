// src/f4staging/f4blk_142ae0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae00c0
namespace f4m_142ae00c0 {
class BSFixedString;
extern BSFixedString DAT_145b02e50;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfc0f0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "BShkbAnimationGraph" string literal.
void InitializeBShkbAnimationGraphFixedString()
{
    FUN_141b41d40(&DAT_145b02e50, "BShkbAnimationGraph");
    FUN_142936bcc(FUN_142bfc0f0);
}
}   // namespace f4m_142ae00c0

// @f4 0x142ae0100
namespace f4m_142ae0100 {
extern unsigned char DAT_145b02cf0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae0100()
{
	FUN_1414a5bf0(DAT_145b02cf0, 0);
}
}   // namespace f4m_142ae0100

// @f4 0x142ae0110
namespace f4m_142ae0110 {
class BSFixedString;

extern BSFixedString DAT_145b02d08;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfc110();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ae0110()
{
    FUN_141b41d40(&DAT_145b02d08, "$-NoMoreVariables-$");
    FUN_142936bcc(FUN_142bfc110);
}
}   // namespace f4m_142ae0110

// @f4 0x142ae0140
namespace f4m_142ae0140 {
class BSFixedString;
extern BSFixedString DAT_145b02d00;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfc140();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "iState" string literal.
void InitializeIStateFixedString()
{
    FUN_141b41d40(&DAT_145b02d00, "iState");
    FUN_142936bcc(FUN_142bfc140);
}
}   // namespace f4m_142ae0140

// @f4 0x142ae0170
namespace f4m_142ae0170 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382b4b0;   // INISetting "bAlwaysSaveAllInfo:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc150();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAlwaysSaveAllInfo:Animation": registers it with the INISettingCollection.
// src: STRING "bAlwaysSaveAllInfo:Animation" (the key of the setting at DAT_14382b4b0)
void InitINISetting_bAlwaysSaveAllInfo_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382b4b0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc150);
}
}   // namespace f4m_142ae0170

// @f4 0x142ae01d0
namespace f4m_142ae01d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382b5a0;   // INISetting "bDrawAnimPoseInVDB:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc190();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawAnimPoseInVDB:Animation": registers it with the INISettingCollection.
// src: STRING "bDrawAnimPoseInVDB:Animation" (the key of the setting at DAT_14382b5a0)
void InitINISetting_bDrawAnimPoseInVDB_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382b5a0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc190);
}
}   // namespace f4m_142ae01d0

// @f4 0x142ae0230
namespace f4m_142ae0230 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382b5b8;   // INISetting "bDrawRagdollPoseInVDB:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc1d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawRagdollPoseInVDB:Animation": registers it with the INISettingCollection.
// src: STRING "bDrawRagdollPoseInVDB:Animation" (the key of the setting at DAT_14382b5b8)
void InitINISetting_bDrawRagdollPoseInVDB_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382b5b8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc1d0);
}
}   // namespace f4m_142ae0230

// @f4 0x142ae0290
namespace f4m_142ae0290 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382b588;   // INISetting "bDriveRagdollWithGraph:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc210();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDriveRagdollWithGraph:Animation": registers it with the INISettingCollection.
// src: STRING "bDriveRagdollWithGraph:Animation" (the key of the setting at DAT_14382b588)
void InitINISetting_bDriveRagdollWithGraph_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382b588);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc210);
}
}   // namespace f4m_142ae0290

// @f4 0x142ae02f0
namespace f4m_142ae02f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382b558;   // INISetting "bFootIK:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc250();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootIK:Animation": registers it with the INISettingCollection.
// src: STRING "bFootIK:Animation" (the key of the setting at DAT_14382b558)
void InitINISetting_bFootIK_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382b558);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc250);
}
}   // namespace f4m_142ae02f0

// @f4 0x142ae0350
namespace f4m_142ae0350 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14382b570;   // INISetting "bHandIK:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc290();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHandIK:Animation": registers it with the INISettingCollection.
// src: STRING "bHandIK:Animation" (the key of the setting at DAT_14382b570)
void InitINISetting_bHandIK_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14382b570);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc290);
}
}   // namespace f4m_142ae0350

// @f4 0x142ae05e0
namespace f4m_142ae05e0 {
extern float DAT_14382b4a0;
extern float DAT_145b02cf8;

void FUN_142ae05e0()
{
    DAT_145b02cf8 = 1.0f / DAT_14382b4a0;
}
}   // namespace f4m_142ae05e0

// @f4 0x142ae0670
namespace f4m_142ae0670 {
extern __m128 DAT_145b02e60;
extern float DAT_145b02cfc;

// Stores the squared length of the xyz part of the vector at 0x145b02e60.
void FUN_142ae0670()
{
    __m128 v = DAT_145b02e60;
    v = _mm_mul_ps(v, v);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(v, v, 0xAA));
    _mm_store_ss(&DAT_145b02cfc, sum);
}
}   // namespace f4m_142ae0670

// @f4 0x142ae06a0
namespace f4m_142ae06a0 {
extern __m128 DAT_142d411f0;
extern __m128 DAT_145b02e60;

// src: REASONED; Copies the static scalar value.
void FUN_142ae06a0() {
    DAT_145b02e60 = DAT_142d411f0;
}
}   // namespace f4m_142ae06a0

// @f4 0x142ae06b0
namespace f4m_142ae06b0 {
extern unsigned char DAT_142bfc450[];
extern unsigned char DAT_14382b5d0[];
extern unsigned char DAT_145b02e50[];
__int64 FUN_14160d760();
unsigned char FUN_14162cc00(__int64, __int64, int, __int64, __int64, __int64);
void FUN_141643ae0(__int64);
void FUN_141b10830(__int64, __int64, int);
void FUN_142936bcc(__int64);

void FUN_142ae06b0(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)DAT_14382b5d0);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)FUN_14160d760();
        v1017 = (__int64)((__int64)(*(__int64*)DAT_145b02e50));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        FUN_141b10830((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 216));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)DAT_145b02e50);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)FUN_14162cc00((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                FUN_141643ae0((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 216));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)DAT_145b02e50);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)FUN_14162cc00((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142bfc450);
    return FUN_142936bcc((__int64)(v1087));
}
}   // namespace f4m_142ae06b0

// @f4 0x142ae0770
namespace f4m_142ae0770 {
struct GlobalObject;
extern GlobalObject DAT_145b02d10;
void FUN_1416335b0(GlobalObject* object);
void FUN_142bfc460();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ae0770()
{
    FUN_1416335b0(&DAT_145b02d10);
    return FUN_142936bcc(FUN_142bfc460);
}
}   // namespace f4m_142ae0770

// @f4 0x142ae0790
namespace f4m_142ae0790 {
extern float DAT_145b02cf8;
extern float DAT_145b02e70;
extern float DAT_145b02e74;
extern float DAT_145b02e78;

void FUN_142ae0790()
{
	DAT_145b02e70 = DAT_145b02cf8;
	DAT_145b02e74 = DAT_145b02cf8;
	DAT_145b02e78 = DAT_145b02cf8;
}
}   // namespace f4m_142ae0790

// @f4 0x142ae07c0
namespace f4m_142ae07c0 {
void FUN_142bfc470();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae07c0()
{
    FUN_142936bcc(FUN_142bfc470);
}
}   // namespace f4m_142ae07c0

// @f4 0x142ae07d0
namespace f4m_142ae07d0 {
class BSFixedString;
extern BSFixedString DAT_145b02eb8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfc480();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "AnimationSpeedInformationDBData" string literal.
void InitializeAnimationSpeedInformationDBDataFixedString()
{
    FUN_141b41d40(&DAT_145b02eb8, "AnimationSpeedInformationDBData");
    FUN_142936bcc(FUN_142bfc480);
}
}   // namespace f4m_142ae07d0

// @f4 0x142ae0800
namespace f4m_142ae0800 {
extern float DAT_145b02eac;
extern float DAT_145b02ea8;

// Derives one global setting from another at startup.
void FUN_142ae0800()
{
    DAT_145b02ea8 = DAT_145b02eac * 15.0f;
}
}   // namespace f4m_142ae0800

// @f4 0x142ae0820
namespace f4m_142ae0820 {
extern float DAT_14382bad0;
extern float DAT_145b02eac;

void FUN_142ae0820()
{
    DAT_145b02eac = DAT_14382bad0;
}
}   // namespace f4m_142ae0820

// @f4 0x142ae0840
namespace f4m_142ae0840 {
extern unsigned char DAT_145b02ea0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae0840()
{
	FUN_1414a5bf0(DAT_145b02ea0, 0);
}
}   // namespace f4m_142ae0840

// @f4 0x142ae0850
namespace f4m_142ae0850 {
extern float DAT_145b02ea8;
extern float DAT_145b02eb0;

void FUN_142ae0850()
{
    DAT_145b02eb0 = DAT_145b02ea8;
}
}   // namespace f4m_142ae0850

// @f4 0x142ae0870
namespace f4m_142ae0870 {
extern unsigned char DAT_142bfc490[];
extern unsigned char DAT_142dbf350[];
extern unsigned char DAT_14382bad8[];
extern unsigned char DAT_145b02eb8[];
unsigned char FUN_1414a8b60(__int64, __int64, int, __int64, __int64, __int64);
__int64 FUN_1414ad010();
void FUN_1414ad320(__int64);
void FUN_141b10830(__int64, __int64, int);

void FUN_142ae0870(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)DAT_14382bad8);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)FUN_1414ad010();
        v1017 = (__int64)((__int64)(*(__int64*)DAT_145b02eb8));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        FUN_141b10830((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)DAT_145b02eb8);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)FUN_1414a8b60((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                FUN_1414ad320((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)DAT_145b02eb8);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)FUN_1414a8b60((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142dbf350);
    __int64 v1088 = (__int64)((__int64)DAT_142bfc490);
    *(__int64*)DAT_14382bad8 = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142ae0870

// @f4 0x142ae0940
namespace f4m_142ae0940 {
extern const char DAT_142dbf4ac[];
extern _locale_t DAT_145b02f10;

// Creates the "C" locale used for number formatting.
void FUN_142ae0940()
{
    DAT_145b02f10 = _create_locale(LC_ALL, DAT_142dbf4ac);
}
}   // namespace f4m_142ae0940

// @f4 0x142ae0960
namespace f4m_142ae0960 {
extern uint32_t DAT_145b02f18;
extern uint32_t DAT_142bfc4a0;

void FUN_142936bcc(uint32_t* key);

void FUN_142ae0960()
{
    uint32_t key = TlsAlloc();
    DAT_145b02f18 = key;
    FUN_142936bcc(&DAT_142bfc4a0);
}
}   // namespace f4m_142ae0960

// @f4 0x142ae0980
namespace f4m_142ae0980 {
extern __m128 DAT_145b02f20;

// Static initializer: all four lanes of the vector constant hold 1e-05f.
void FUN_142ae0980()
{
    float value = 1e-05f;
    __m128 v = _mm_load_ss(&value);
    DAT_145b02f20 = _mm_shuffle_ps(v, v, 0);
}
}   // namespace f4m_142ae0980

// @f4 0x142ae09a0
namespace f4m_142ae09a0 {
void FUN_142bfc4b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae09a0()
{
    FUN_142936bcc(FUN_142bfc4b0);
}
}   // namespace f4m_142ae09a0

// @f4 0x142ae09b0
namespace f4m_142ae09b0 {
extern unsigned char DAT_145b02f30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae09b0()
{
	FUN_1414a5bf0(DAT_145b02f30, 0);
}
}   // namespace f4m_142ae09b0

// @f4 0x142ae09c0
namespace f4m_142ae09c0 {
extern unsigned char DAT_145b02f38[];
extern unsigned char DAT_145b02f48[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfc4c0();

void FUN_142ae09c0()
{
    FUN_141b10fd0(DAT_145b02f38);
    FUN_141b10d00(DAT_145b02f48);
    FUN_142936bcc(FUN_142bfc4c0);
}
}   // namespace f4m_142ae09c0

// @f4 0x142ae09f0
namespace f4m_142ae09f0 {
extern unsigned char DAT_145b02f50[];
void FUN_141b10910(void*);

void FUN_142ae09f0()
{
    FUN_141b10910(DAT_145b02f50);
}
}   // namespace f4m_142ae09f0

// @f4 0x142ae0a00
namespace f4m_142ae0a00 {
extern unsigned char DAT_145b02f58[];
extern unsigned char DAT_145b02f68[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfc530();

void FUN_142ae0a00()
{
    FUN_141b10fd0(DAT_145b02f58);
    FUN_141b10d00(DAT_145b02f68);
    FUN_142936bcc(FUN_142bfc530);
}
}   // namespace f4m_142ae0a00

// @f4 0x142ae0a30
namespace f4m_142ae0a30 {
extern unsigned char DAT_145b02f70[];
extern unsigned char DAT_145b02f80[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfc5a0();

void FUN_142ae0a30()
{
    FUN_141b10fd0(DAT_145b02f70);
    FUN_141b10d00(DAT_145b02f80);
    FUN_142936bcc(FUN_142bfc5a0);
}
}   // namespace f4m_142ae0a30

// @f4 0x142ae0a70
namespace f4m_142ae0a70 {
class BSFixedString;
extern BSFixedString DAT_145b02fb0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfc680();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "AnimationStanceDBData" string literal.
void InitializeAnimationStanceDBDataFixedString()
{
    FUN_141b41d40(&DAT_145b02fb0, "AnimationStanceDBData");
    FUN_142936bcc(FUN_142bfc680);
}
}   // namespace f4m_142ae0a70

// @f4 0x142ae0aa0
namespace f4m_142ae0aa0 {
extern float DAT_145b02f9c;
extern float DAT_145b02f98;

// Derives one global setting from another at startup.
void FUN_142ae0aa0()
{
    DAT_145b02f98 = DAT_145b02f9c * 15.0f;
}
}   // namespace f4m_142ae0aa0

// @f4 0x142ae0ac0
namespace f4m_142ae0ac0 {
extern float DAT_14382c0b8;
extern float DAT_145b02f9c;

void FUN_142ae0ac0()
{
    DAT_145b02f9c = DAT_14382c0b8;
}
}   // namespace f4m_142ae0ac0

// @f4 0x142ae0ae0
namespace f4m_142ae0ae0 {
extern unsigned char DAT_145b02fa8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae0ae0()
{
	FUN_1414a5bf0(DAT_145b02fa8, 0);
}
}   // namespace f4m_142ae0ae0

// @f4 0x142ae0af0
namespace f4m_142ae0af0 {
extern float DAT_145b02f98;
extern float DAT_145b02fa0;

void FUN_142ae0af0()
{
    DAT_145b02fa0 = DAT_145b02f98;
}
}   // namespace f4m_142ae0af0

// @f4 0x142ae0b10
namespace f4m_142ae0b10 {
extern unsigned char DAT_142bfc6a0[];
extern unsigned char DAT_142dc0920[];
extern unsigned char DAT_14382c0c0[];
extern unsigned char DAT_145b02fb0[];
unsigned char FUN_1414a8b60(__int64, __int64, int, __int64, __int64, __int64);
__int64 FUN_1414ad010();
void FUN_1414ad320(__int64);
void FUN_141b10830(__int64, __int64, int);

void FUN_142ae0b10(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)DAT_14382c0c0);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)FUN_1414ad010();
        v1017 = (__int64)((__int64)(*(__int64*)DAT_145b02fb0));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        FUN_141b10830((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)DAT_145b02fb0);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)FUN_1414a8b60((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                FUN_1414ad320((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)DAT_145b02fb0);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)FUN_1414a8b60((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142dc0920);
    __int64 v1088 = (__int64)((__int64)DAT_142bfc6a0);
    *(__int64*)DAT_14382c0c0 = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142ae0b10

// @f4 0x142ae0be0
namespace f4m_142ae0be0 {
class BSFixedString;
extern BSFixedString DAT_145b03108;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfc6b0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "AnimationBoneTransform" string literal.
void InitializeAnimationBoneTransformFixedString()
{
    FUN_141b41d40(&DAT_145b03108, "AnimationBoneTransform");
    FUN_142936bcc(FUN_142bfc6b0);
}
}   // namespace f4m_142ae0be0

// @f4 0x142ae0c10
namespace f4m_142ae0c10 {
class BSFixedString;
extern BSFixedString DAT_145b03100;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfc6c0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "NiPoint3" string literal.
void InitializeNiPoint3FixedString()
{
    FUN_141b41d40(&DAT_145b03100, "NiPoint3");
    FUN_142936bcc(FUN_142bfc6c0);
}
}   // namespace f4m_142ae0c10

// @f4 0x142ae0c40
namespace f4m_142ae0c40 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_14382c868;
    extern float DAT_14382c858;
}

void FUN_142ae0c40() {
    void* temp = DAT_145b06c80;
    DAT_14382c868 = temp;
    DAT_145b06c80 = (void*)&DAT_14382c858;
}
}   // namespace f4m_142ae0c40

// @f4 0x142ae0c60
namespace f4m_142ae0c60 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_14382c8b0;
    extern float DAT_14382c8a0;
}

void FUN_142ae0c60() {
    void* temp = DAT_145b06c80;
    DAT_14382c8b0 = temp;
    DAT_145b06c80 = (void*)&DAT_14382c8a0;
}
}   // namespace f4m_142ae0c60

// @f4 0x142ae0c80
namespace f4m_142ae0c80 {
void FUN_142bfc6f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae0c80()
{
    FUN_142936bcc(FUN_142bfc6f0);
}
}   // namespace f4m_142ae0c80

// @f4 0x142ae0c90
namespace f4m_142ae0c90 {
extern unsigned char DAT_145b03150[];
extern unsigned char DAT_145b03160[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfc700();

void FUN_142ae0c90()
{
    FUN_141b10fd0(DAT_145b03150);
    FUN_141b10d00(DAT_145b03160);
    FUN_142936bcc(FUN_142bfc700);
}
}   // namespace f4m_142ae0c90

// @f4 0x142ae0cc0
namespace f4m_142ae0cc0 {
struct StaticObject_145b03140;
extern StaticObject_145b03140 DAT_145b03140;

void FUN_1414a5bf0(StaticObject_145b03140* object, void* argument);

// Start-up initialiser: constructs a static object with a null argument.
void FUN_142ae0cc0()
{
    FUN_1414a5bf0(&DAT_145b03140, NULL);
}
}   // namespace f4m_142ae0cc0

// @f4 0x142ae0cd0
namespace f4m_142ae0cd0 {
class BSFixedString;

extern BSFixedString DAT_145b03148;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfc770();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ae0cd0()
{
    FUN_141b41d40(&DAT_145b03148, "Meshes/AnimTextData/AnimationFileData/");
    FUN_142936bcc(FUN_142bfc770);
}
}   // namespace f4m_142ae0cd0

// @f4 0x142ae0d00
namespace f4m_142ae0d00 {
extern float DAT_145b031ec;
extern float DAT_145b031fc;

// Derives one global setting from another at startup.
void FUN_142ae0d00()
{
    DAT_145b031fc = DAT_145b031ec * 120.0f;
}
}   // namespace f4m_142ae0d00

// @f4 0x142ae0d20
namespace f4m_142ae0d20 {
extern float DAT_145b031ec;
extern float DAT_145b031e8;

// Derives one global setting from another at startup.
void FUN_142ae0d20()
{
    DAT_145b031e8 = DAT_145b031ec * 15.0f;
}
}   // namespace f4m_142ae0d20

// @f4 0x142ae0d40
namespace f4m_142ae0d40 {
extern float DAT_14382ccb4;
extern float DAT_145b031ec;

void FUN_142ae0d40()
{
    DAT_145b031ec = DAT_14382ccb4;
}
}   // namespace f4m_142ae0d40

// @f4 0x142ae0d60
namespace f4m_142ae0d60 {
extern float DAT_145b031ec;
extern float DAT_145b031f4;

// Derives one global setting from another at startup.
void FUN_142ae0d60()
{
    DAT_145b031f4 = DAT_145b031ec * 90.0f;
}
}   // namespace f4m_142ae0d60

// @f4 0x142ae0d80
namespace f4m_142ae0d80 {
extern float DAT_145b031f4;
extern float DAT_145b031f8;

void FUN_142ae0d80()
{
    DAT_145b031f8 = DAT_145b031f4;
}
}   // namespace f4m_142ae0d80

// @f4 0x142ae0da0
namespace f4m_142ae0da0 {
extern float DAT_145b031e8;
extern float DAT_145b031f0;

void FUN_142ae0da0()
{
    DAT_145b031f0 = DAT_145b031e8;
}
}   // namespace f4m_142ae0da0

// @f4 0x142ae0e30
namespace f4m_142ae0e30 {
class BSFixedString;

extern BSFixedString DAT_145b03560;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfc7d0();

// src: The initializer's string literal supplies the name.
void InitializeCollectionAnimationSpeedContourNameFixedString()
{
    FUN_141b41d40(&DAT_145b03560, "CollectionAnimationSpeedContourName");
    FUN_142936bcc(FUN_142bfc7d0);
}
}   // namespace f4m_142ae0e30

// @f4 0x142ae0e60
namespace f4m_142ae0e60 {
extern float DAT_145b03544;
extern float DAT_145b03540;

// Derives one global setting from another at startup.
void FUN_142ae0e60()
{
    DAT_145b03540 = DAT_145b03544 * 15.0f;
}
}   // namespace f4m_142ae0e60

// @f4 0x142ae0e80
namespace f4m_142ae0e80 {
extern float DAT_14382cd0c;
extern float DAT_145b03544;

void FUN_142ae0e80()
{
    DAT_145b03544 = DAT_14382cd0c;
}
}   // namespace f4m_142ae0e80

// @f4 0x142ae0ea0
namespace f4m_142ae0ea0 {
class BSFixedString;

extern BSFixedString DAT_145b03550;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfc7e0();

// src: The initializer's string literal supplies the name.
void InitializeIndividualClipAnimationSpeedContourFixedString()
{
    FUN_141b41d40(&DAT_145b03550, "IndividualClipAnimationSpeedContour");
    FUN_142936bcc(FUN_142bfc7e0);
}
}   // namespace f4m_142ae0ea0

// @f4 0x142ae0ed0
namespace f4m_142ae0ed0 {
class BSFixedString;

extern BSFixedString DAT_145b03558;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfc7f0();

// src: The initializer's string literal supplies the name.
void InitializeSpeedSampledAnimationSpeedContourFixedString()
{
    FUN_141b41d40(&DAT_145b03558, "SpeedSampledAnimationSpeedContour");
    FUN_142936bcc(FUN_142bfc7f0);
}
}   // namespace f4m_142ae0ed0

// @f4 0x142ae0f00
namespace f4m_142ae0f00 {
extern float DAT_145b03544;
extern float DAT_145b0354c;

void FUN_142ae0f00()
{
    DAT_145b0354c = DAT_145b03544;
}
}   // namespace f4m_142ae0f00

// @f4 0x142ae0f20
namespace f4m_142ae0f20 {
extern float DAT_145b03540;
extern float DAT_145b03548;

void FUN_142ae0f20()
{
    DAT_145b03548 = DAT_145b03540;
}
}   // namespace f4m_142ae0f20

// @f4 0x142ae0fc0
namespace f4m_142ae0fc0 {
extern unsigned char DAT_145b03588[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae0fc0()
{
	FUN_1414a5bf0(DAT_145b03588, 0);
}
}   // namespace f4m_142ae0fc0

// @f4 0x142ae0fd0
namespace f4m_142ae0fd0 {
void FUN_142bfc880();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae0fd0()
{
    FUN_142936bcc(FUN_142bfc880);
}
}   // namespace f4m_142ae0fd0

// @f4 0x142ae0fe0
namespace f4m_142ae0fe0 {
extern unsigned char DAT_145b04540[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ae0fe0()
{
	FUN_1414a5bf0(DAT_145b04540, 0);
}
}   // namespace f4m_142ae0fe0

// @f4 0x142ae0ff0
namespace f4m_142ae0ff0 {
void FUN_142bfc890();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ae0ff0()
{
    FUN_142936bcc(FUN_142bfc890);
}
}   // namespace f4m_142ae0ff0
