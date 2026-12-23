// src/f4staging/f4blk_142aa0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aa6480
namespace f4m_142aa6480 {
extern float DAT_145ac66e0;
extern float DAT_145ac66e4;

void FUN_142aa6480()
{
    DAT_145ac66e4 = DAT_145ac66e0;
}
}   // namespace f4m_142aa6480

// @f4 0x142aa64a0
namespace f4m_142aa64a0 {
extern float DAT_145ac66e0;
extern float DAT_145ac66e8;

void FUN_142aa64a0()
{
    DAT_145ac66e8 = DAT_145ac66e0;
}
}   // namespace f4m_142aa64a0

// @f4 0x142aa66d0
namespace f4m_142aa66d0 {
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
extern Setting DAT_143792800;   // INISetting "iMaxHiPerfCombatCount:Combat"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bde5b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxHiPerfCombatCount:Combat": registers it with the INISettingCollection.
// src: STRING "iMaxHiPerfCombatCount:Combat" (the key of the setting at DAT_143792800)
void InitINISetting_iMaxHiPerfCombatCount_Combat()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792800);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bde5b0);
}
}   // namespace f4m_142aa66d0

// @f4 0x142aa6730
namespace f4m_142aa6730 {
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
extern Setting DAT_143792b30;   // INISetting "iMinBonesForForceMinimalBoneUpdate:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bde5f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMinBonesForForceMinimalBoneUpdate:Animation": registers it with the INISettingCollection.
// src: STRING "iMinBonesForForceMinimalBoneUpdate:Animation" (the key of the setting at DAT_143792b30)
void InitINISetting_iMinBonesForForceMinimalBoneUpdate_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792b30);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bde5f0);
}
}   // namespace f4m_142aa6730

// @f4 0x142aa6790
namespace f4m_142aa6790 {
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
extern Setting DAT_143792b18;   // INISetting "iMinBonesToGenerateWhileSitting:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bde630();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMinBonesToGenerateWhileSitting:Animation": registers it with the INISettingCollection.
// src: STRING "iMinBonesToGenerateWhileSitting:Animation" (the key of the setting at DAT_143792b18)
void InitINISetting_iMinBonesToGenerateWhileSitting_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792b18);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bde630);
}
}   // namespace f4m_142aa6790

// @f4 0x142aa6970
namespace f4m_142aa6970 {
extern float DAT_145ac66f4;
extern float DAT_145ac67d0;
extern float DAT_145ac67d4;
extern float DAT_145ac67d8;

void FUN_142aa6970()
{
	DAT_145ac67d0 = DAT_145ac66f4;
	DAT_145ac67d4 = DAT_145ac66f4;
	DAT_145ac67d8 = DAT_145ac66f4;
}
}   // namespace f4m_142aa6970

// @f4 0x142aa69a0
namespace f4m_142aa69a0 {
extern float DAT_143792610;
extern float DAT_145ac67c0;
extern float DAT_145ac67c4;
extern float DAT_145ac67c8;

void FUN_142aa69a0()
{
	DAT_145ac67c0 = DAT_143792610;
	DAT_145ac67c4 = DAT_143792610;
	DAT_145ac67c8 = DAT_143792610;
}
}   // namespace f4m_142aa69a0

// @f4 0x142aa69d0
namespace f4m_142aa69d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bde7c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa69d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bde7c0);
}
}   // namespace f4m_142aa69d0

// @f4 0x142aa6a00
namespace f4m_142aa6a00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa6a00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa6a00

// @f4 0x142aa6a10
namespace f4m_142aa6a10 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa6a10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa6a10

// @f4 0x142aa6a60
namespace f4m_142aa6a60 {
void FUN_142bde820();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6a60()
{
    FUN_142936bcc(FUN_142bde820);
}
}   // namespace f4m_142aa6a60

// @f4 0x142aa6a70
namespace f4m_142aa6a70 {
void FUN_142bde830();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6a70()
{
    FUN_142936bcc(FUN_142bde830);
}
}   // namespace f4m_142aa6a70

// @f4 0x142aa6a80
namespace f4m_142aa6a80 {
void FUN_142bde840();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6a80()
{
    FUN_142936bcc(FUN_142bde840);
}
}   // namespace f4m_142aa6a80

// @f4 0x142aa6a90
namespace f4m_142aa6a90 {
void FUN_142bde850();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6a90()
{
    FUN_142936bcc(FUN_142bde850);
}
}   // namespace f4m_142aa6a90

// @f4 0x142aa6aa0
namespace f4m_142aa6aa0 {
void FUN_142bde860();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6aa0()
{
    FUN_142936bcc(FUN_142bde860);
}
}   // namespace f4m_142aa6aa0

// @f4 0x142aa6ab0
namespace f4m_142aa6ab0 {
extern float DAT_145ac6f58;
extern float DAT_142c494e8;
extern float DAT_145ac6f64;

void FUN_142aa6ab0()
{
	DAT_145ac6f64 = DAT_142c494e8 * DAT_145ac6f58;
}
}   // namespace f4m_142aa6ab0

// @f4 0x142aa6ad0
namespace f4m_142aa6ad0 {
extern float DAT_1437944d0;
extern float DAT_145ac6f58;

void FUN_142aa6ad0()
{
    DAT_145ac6f58 = DAT_1437944d0;
}
}   // namespace f4m_142aa6ad0

// @f4 0x142aa6af0
namespace f4m_142aa6af0 {
extern unsigned char DAT_145ac6f50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa6af0()
{
	FUN_1414a5bf0(DAT_145ac6f50, 0);
}
}   // namespace f4m_142aa6af0

// @f4 0x142aa6b60
namespace f4m_142aa6b60 {
extern float DAT_143794504;
extern float DAT_145ac6f6c;

float FUN_142aa6b60()
{
    DAT_145ac6f6c = 1.0f / DAT_143794504;
    return 1.0f / DAT_143794504;
}
}   // namespace f4m_142aa6b60

// @f4 0x142aa6b80
namespace f4m_142aa6b80 {
extern float DAT_145ac6f64;
extern float DAT_145ac6f68;

void FUN_142aa6b80()
{
    DAT_145ac6f68 = DAT_145ac6f64;
}
}   // namespace f4m_142aa6b80

// @f4 0x142aa6ba0
namespace f4m_142aa6ba0 {
extern float DAT_145ac6f64;
extern float DAT_145ac6f70;

void FUN_142aa6ba0()
{
    DAT_145ac6f70 = DAT_145ac6f64;
}
}   // namespace f4m_142aa6ba0

// @f4 0x142aa6bc0
namespace f4m_142aa6bc0 {
extern float DAT_145ac6f58;
extern float DAT_145ac6f5c;

void FUN_142aa6bc0()
{
    DAT_145ac6f5c = DAT_145ac6f58;
}
}   // namespace f4m_142aa6bc0

// @f4 0x142aa6be0
namespace f4m_142aa6be0 {
extern float DAT_145ac6f58;
extern float DAT_145ac6f60;

void FUN_142aa6be0()
{
    DAT_145ac6f60 = DAT_145ac6f58;
}
}   // namespace f4m_142aa6be0

// @f4 0x142aa6c00
namespace f4m_142aa6c00 {
extern float DAT_145ac6f6c;
extern float DAT_145ac6f90;
extern float DAT_145ac6f94;
extern float DAT_145ac6f98;

void FUN_142aa6c00()
{
	DAT_145ac6f90 = DAT_145ac6f6c;
	DAT_145ac6f94 = DAT_145ac6f6c;
	DAT_145ac6f98 = DAT_145ac6f6c;
}
}   // namespace f4m_142aa6c00

// @f4 0x142aa6c30
namespace f4m_142aa6c30 {
extern float DAT_143794504;
extern float DAT_145ac6f80;
extern float DAT_145ac6f84;
extern float DAT_145ac6f88;

void FUN_142aa6c30()
{
	DAT_145ac6f80 = DAT_143794504;
	DAT_145ac6f84 = DAT_143794504;
	DAT_145ac6f88 = DAT_143794504;
}
}   // namespace f4m_142aa6c30

// @f4 0x142aa6c60
namespace f4m_142aa6c60 {
extern unsigned char DAT_1438cd038[];
void FUN_142bde9a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa6c60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bde9a0);
}
}   // namespace f4m_142aa6c60

// @f4 0x142aa6c90
namespace f4m_142aa6c90 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa6c90()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa6c90

// @f4 0x142aa6ca0
namespace f4m_142aa6ca0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa6ca0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa6ca0

// @f4 0x142aa6cf0
namespace f4m_142aa6cf0 {
void FUN_142bdea00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6cf0()
{
    FUN_142936bcc(FUN_142bdea00);
}
}   // namespace f4m_142aa6cf0

// @f4 0x142aa6d00
namespace f4m_142aa6d00 {
void FUN_142bdea10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6d00()
{
    FUN_142936bcc(FUN_142bdea10);
}
}   // namespace f4m_142aa6d00

// @f4 0x142aa6d10
namespace f4m_142aa6d10 {
void FUN_142bdea20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6d10()
{
    FUN_142936bcc(FUN_142bdea20);
}
}   // namespace f4m_142aa6d10

// @f4 0x142aa6d20
namespace f4m_142aa6d20 {
void FUN_142bdea30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6d20()
{
    FUN_142936bcc(FUN_142bdea30);
}
}   // namespace f4m_142aa6d20

// @f4 0x142aa6d30
namespace f4m_142aa6d30 {
void FUN_142bdea40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6d30()
{
    FUN_142936bcc(FUN_142bdea40);
}
}   // namespace f4m_142aa6d30

// @f4 0x142aa6d40
namespace f4m_142aa6d40 {
void FUN_142bdea50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa6d40()
{
    FUN_142936bcc(FUN_142bdea50);
}
}   // namespace f4m_142aa6d40

// @f4 0x142aa6d50
namespace f4m_142aa6d50 {
extern float DAT_145ac7008;
extern float DAT_142c494e8;
extern float DAT_145ac7014;

void FUN_142aa6d50()
{
	DAT_145ac7014 = DAT_142c494e8 * DAT_145ac7008;
}
}   // namespace f4m_142aa6d50

// @f4 0x142aa6d70
namespace f4m_142aa6d70 {
extern float DAT_143794578;
extern float DAT_145ac7008;

void FUN_142aa6d70()
{
    DAT_145ac7008 = DAT_143794578;
}
}   // namespace f4m_142aa6d70

// @f4 0x142aa6d90
namespace f4m_142aa6d90 {
extern float DAT_145ac7008;
extern float DAT_142c66a6c;
extern float DAT_145ac7024;

void FUN_142aa6d90()
{
	DAT_145ac7024 = DAT_142c66a6c * DAT_145ac7008;
}
}   // namespace f4m_142aa6d90

// @f4 0x142aa6db0
namespace f4m_142aa6db0 {
extern unsigned char DAT_145ac7000[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa6db0()
{
	FUN_1414a5bf0(DAT_145ac7000, 0);
}
}   // namespace f4m_142aa6db0

// @f4 0x142aa6dc0
namespace f4m_142aa6dc0 {
extern int DAT_145ac702c;

void FUN_142aa6dc0()
{
    DAT_145ac702c = 0;
}
}   // namespace f4m_142aa6dc0

// @f4 0x142aa6e90
namespace f4m_142aa6e90 {
extern float DAT_1437945ac;
extern float DAT_145ac701c;

float FUN_142aa6e90()
{
    DAT_145ac701c = 1.0f / DAT_1437945ac;
    return 1.0f / DAT_1437945ac;
}
}   // namespace f4m_142aa6e90

// @f4 0x142aa6eb0
namespace f4m_142aa6eb0 {
extern float DAT_145ac7014;
extern float DAT_145ac7018;

void FUN_142aa6eb0()
{
    DAT_145ac7018 = DAT_145ac7014;
}
}   // namespace f4m_142aa6eb0

// @f4 0x142aa6ed0
namespace f4m_142aa6ed0 {
extern float DAT_145ac7014;
extern float DAT_145ac7020;

void FUN_142aa6ed0()
{
    DAT_145ac7020 = DAT_145ac7014;
}
}   // namespace f4m_142aa6ed0

// @f4 0x142aa6ef0
namespace f4m_142aa6ef0 {
extern float DAT_145ac7008;
extern float DAT_145ac700c;

void FUN_142aa6ef0()
{
    DAT_145ac700c = DAT_145ac7008;
}
}   // namespace f4m_142aa6ef0

// @f4 0x142aa6f10
namespace f4m_142aa6f10 {
extern float DAT_145ac7008;
extern float DAT_145ac7010;

void FUN_142aa6f10()
{
    DAT_145ac7010 = DAT_145ac7008;
}
}   // namespace f4m_142aa6f10

// @f4 0x142aa6f30
namespace f4m_142aa6f30 {
extern float DAT_145ac701c;
extern float DAT_145ac7040;
extern float DAT_145ac7044;
extern float DAT_145ac7048;

void FUN_142aa6f30()
{
	DAT_145ac7040 = DAT_145ac701c;
	DAT_145ac7044 = DAT_145ac701c;
	DAT_145ac7048 = DAT_145ac701c;
}
}   // namespace f4m_142aa6f30

// @f4 0x142aa6f60
namespace f4m_142aa6f60 {
extern float DAT_1437945ac;
extern float DAT_145ac7030;
extern float DAT_145ac7034;
extern float DAT_145ac7038;

void FUN_142aa6f60()
{
	DAT_145ac7030 = DAT_1437945ac;
	DAT_145ac7034 = DAT_1437945ac;
	DAT_145ac7038 = DAT_1437945ac;
}
}   // namespace f4m_142aa6f60

// @f4 0x142aa6f90
namespace f4m_142aa6f90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdecc0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa6f90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdecc0);
}
}   // namespace f4m_142aa6f90

// @f4 0x142aa6fc0
namespace f4m_142aa6fc0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa6fc0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa6fc0

// @f4 0x142aa6fd0
namespace f4m_142aa6fd0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa6fd0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa6fd0
