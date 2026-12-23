// src/f4staging/f4blk_142a60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a64070
namespace f4m_142a64070 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145a05ec0;
extern TypeInfo DAT_145a05dd8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectParticle type by name.  src: STRING "BSTempEffectParticle"
void FUN_142a64070()
{
    FUN_141ba6400(&DAT_145a05ec0, "BSTempEffectParticle", &DAT_145a05dd8);
}
}   // namespace f4m_142a64070

// @f4 0x142a64090
namespace f4m_142a64090 {
extern unsigned char DAT_145a05eb8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64090()
{
	FUN_1414a5bf0(DAT_145a05eb8, 0);
}
}   // namespace f4m_142a64090

// @f4 0x142a640a0
namespace f4m_142a640a0 {
void FUN_142bbd4f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a640a0()
{
    FUN_142936bcc(FUN_142bbd4f0);
}
}   // namespace f4m_142a640a0

// @f4 0x142a640b0
namespace f4m_142a640b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbd500();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a640b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbd500);
}
}   // namespace f4m_142a640b0

// @f4 0x142a640e0
namespace f4m_142a640e0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a640e0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a640e0

// @f4 0x142a640f0
namespace f4m_142a640f0 {
void FUN_142bbd560();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a640f0()
{
    FUN_142936bcc(FUN_142bbd560);
}
}   // namespace f4m_142a640f0

// @f4 0x142a64100
namespace f4m_142a64100 {
void FUN_142bbd570();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64100()
{
    FUN_142936bcc(FUN_142bbd570);
}
}   // namespace f4m_142a64100

// @f4 0x142a64110
namespace f4m_142a64110 {
void FUN_142bbd580();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64110()
{
    FUN_142936bcc(FUN_142bbd580);
}
}   // namespace f4m_142a64110

// @f4 0x142a64120
namespace f4m_142a64120 {
void FUN_142bbd590();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64120()
{
    FUN_142936bcc(FUN_142bbd590);
}
}   // namespace f4m_142a64120

// @f4 0x142a64130
namespace f4m_142a64130 {
void FUN_142bbd5a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64130()
{
    FUN_142936bcc(FUN_142bbd5a0);
}
}   // namespace f4m_142a64130

// @f4 0x142a64140
namespace f4m_142a64140 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145a05ef0;
extern TypeInfo DAT_145a05dd8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectSPG type by name.  src: STRING "BSTempEffectSPG"
void FUN_142a64140()
{
    FUN_141ba6400(&DAT_145a05ef0, "BSTempEffectSPG", &DAT_145a05dd8);
}
}   // namespace f4m_142a64140

// @f4 0x142a64160
namespace f4m_142a64160 {
extern float DAT_145a05ed8;
extern float DAT_145a05ee4;

// Derives one global setting from another at startup.
void FUN_142a64160()
{
    DAT_145a05ee4 = DAT_145a05ed8 * 15.0f;
}
}   // namespace f4m_142a64160

// @f4 0x142a64180
namespace f4m_142a64180 {
extern float DAT_143743ba0;
extern float DAT_145a05ed8;

void FUN_142a64180()
{
    DAT_145a05ed8 = DAT_143743ba0;
}
}   // namespace f4m_142a64180

// @f4 0x142a641a0
namespace f4m_142a641a0 {
extern unsigned char DAT_145a05ed0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a641a0()
{
	FUN_1414a5bf0(DAT_145a05ed0, 0);
}
}   // namespace f4m_142a641a0

// @f4 0x142a641b0
namespace f4m_142a641b0 {
extern float DAT_143743c04;
extern float DAT_145a05eec;

// Derives one global setting from another at startup.
void FUN_142a641b0()
{
    DAT_145a05eec = 1.0f / DAT_143743c04;
}
}   // namespace f4m_142a641b0

// @f4 0x142a641d0
namespace f4m_142a641d0 {
extern float DAT_145a05ee4;
extern float DAT_145a05ee8;

void FUN_142a641d0()
{
    DAT_145a05ee8 = DAT_145a05ee4;
}
}   // namespace f4m_142a641d0

// @f4 0x142a641f0
namespace f4m_142a641f0 {
extern float DAT_145a05ed8;
extern float DAT_145a05edc;

void FUN_142a641f0()
{
    DAT_145a05edc = DAT_145a05ed8;
}
}   // namespace f4m_142a641f0

// @f4 0x142a64210
namespace f4m_142a64210 {
extern float DAT_145a05ed8;
extern float DAT_145a05ee0;

void FUN_142a64210()
{
    DAT_145a05ee0 = DAT_145a05ed8;
}
}   // namespace f4m_142a64210

// @f4 0x142a64230
namespace f4m_142a64230 {
extern unsigned char DAT_143743c08[];
void FUN_14072e470(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bbd5b0();

void FUN_142a64230()
{
    FUN_14072e470(6, DAT_143743c08);
    FUN_142936bcc(FUN_142bbd5b0);
}
}   // namespace f4m_142a64230

// @f4 0x142a64260
namespace f4m_142a64260 {
extern float DAT_145a05eec;
extern float DAT_145a05f10;
extern float DAT_145a05f14;
extern float DAT_145a05f18;

// Fills three global settings from one at startup.
void FUN_142a64260()
{
    DAT_145a05f10 = DAT_145a05eec;
    DAT_145a05f14 = DAT_145a05eec;
    DAT_145a05f18 = DAT_145a05eec;
}
}   // namespace f4m_142a64260

// @f4 0x142a64290
namespace f4m_142a64290 {
extern float DAT_143743c04;
extern float DAT_145a05f00;
extern float DAT_145a05f04;
extern float DAT_145a05f08;

// Fills three global settings from one at startup.
void FUN_142a64290()
{
    DAT_145a05f00 = DAT_143743c04;
    DAT_145a05f04 = DAT_143743c04;
    DAT_145a05f08 = DAT_143743c04;
}
}   // namespace f4m_142a64290

// @f4 0x142a642c0
namespace f4m_142a642c0 {
void FUN_142bbd5e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a642c0()
{
    FUN_142936bcc(FUN_142bbd5e0);
}
}   // namespace f4m_142a642c0

// @f4 0x142a64520
namespace f4m_142a64520 {
extern float DAT_145a05f24;
extern float DAT_145a05f30;

// Derives one global setting from another at startup.
void FUN_142a64520()
{
    DAT_145a05f30 = DAT_145a05f24 * 15.0f;
}
}   // namespace f4m_142a64520

// @f4 0x142a64540
namespace f4m_142a64540 {
extern float DAT_143743d50;
extern float DAT_145a05f24;

void FUN_142a64540()
{
    DAT_145a05f24 = DAT_143743d50;
}
}   // namespace f4m_142a64540

// @f4 0x142a64560
namespace f4m_142a64560 {
extern unsigned char DAT_145a05f38[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64560()
{
	FUN_1414a5bf0(DAT_145a05f38, 0);
}
}   // namespace f4m_142a64560

// @f4 0x142a64570
namespace f4m_142a64570 {
extern float DAT_143743d5c;
extern float DAT_145a05f20;

// Derives one global setting from another at startup.
void FUN_142a64570()
{
    DAT_145a05f20 = 1.0f / DAT_143743d5c;
}
}   // namespace f4m_142a64570

// @f4 0x142a64590
namespace f4m_142a64590 {
extern float DAT_145a05f30;
extern float DAT_145a05f34;

void FUN_142a64590()
{
    DAT_145a05f34 = DAT_145a05f30;
}
}   // namespace f4m_142a64590

// @f4 0x142a645b0
namespace f4m_142a645b0 {
extern float DAT_145a05f24;
extern float DAT_145a05f28;

void FUN_142a645b0()
{
    DAT_145a05f28 = DAT_145a05f24;
}
}   // namespace f4m_142a645b0

// @f4 0x142a645d0
namespace f4m_142a645d0 {
extern float DAT_145a05f24;
extern float DAT_145a05f2c;

void FUN_142a645d0()
{
    DAT_145a05f2c = DAT_145a05f24;
}
}   // namespace f4m_142a645d0

// @f4 0x142a645f0
namespace f4m_142a645f0 {
extern unsigned char DAT_143743d98[];
void FUN_14072e470(int, void*);
void FUN_142936bcc(void (*)());
void FUN_142bbd7a0();

void FUN_142a645f0()
{
    FUN_14072e470(0, DAT_143743d98);
    FUN_142936bcc(FUN_142bbd7a0);
}
}   // namespace f4m_142a645f0

// @f4 0x142a64620
namespace f4m_142a64620 {
extern float DAT_145a05f20;
extern float DAT_145a05f50;
extern float DAT_145a05f54;
extern float DAT_145a05f58;

// Fills three global settings from one at startup.
void FUN_142a64620()
{
    DAT_145a05f50 = DAT_145a05f20;
    DAT_145a05f54 = DAT_145a05f20;
    DAT_145a05f58 = DAT_145a05f20;
}
}   // namespace f4m_142a64620

// @f4 0x142a64650
namespace f4m_142a64650 {
extern float DAT_143743d5c;
extern float DAT_145a05f40;
extern float DAT_145a05f44;
extern float DAT_145a05f48;

// Fills three global settings from one at startup.
void FUN_142a64650()
{
    DAT_145a05f40 = DAT_143743d5c;
    DAT_145a05f44 = DAT_143743d5c;
    DAT_145a05f48 = DAT_143743d5c;
}
}   // namespace f4m_142a64650

// @f4 0x142a64680
namespace f4m_142a64680 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbd7d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a64680() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbd7d0);
}
}   // namespace f4m_142a64680

// @f4 0x142a646b0
namespace f4m_142a646b0 {
// At-exit destructor of a global.
void DAT_1438cd028();
// atexit
int FUN_141b10910(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void FUN_142a646b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a646b0

// @f4 0x142a646c0
namespace f4m_142a646c0 {
void FUN_142bbd830();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a646c0()
{
    FUN_142936bcc(FUN_142bbd830);
}
}   // namespace f4m_142a646c0

// @f4 0x142a646d0
namespace f4m_142a646d0 {
void FUN_142bbd840();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a646d0()
{
    FUN_142936bcc(FUN_142bbd840);
}
}   // namespace f4m_142a646d0

// @f4 0x142a646e0
namespace f4m_142a646e0 {
void FUN_142bbd850();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a646e0()
{
    FUN_142936bcc(FUN_142bbd850);
}
}   // namespace f4m_142a646e0

// @f4 0x142a646f0
namespace f4m_142a646f0 {
void FUN_142bbd860();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a646f0()
{
    FUN_142936bcc(FUN_142bbd860);
}
}   // namespace f4m_142a646f0

// @f4 0x142a64700
namespace f4m_142a64700 {
void FUN_142bbd870();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64700()
{
    FUN_142936bcc(FUN_142bbd870);
}
}   // namespace f4m_142a64700

// @f4 0x142a64710
namespace f4m_142a64710 {
extern unsigned char DAT_145a05f60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64710()
{
	FUN_1414a5bf0(DAT_145a05f60, 0);
}
}   // namespace f4m_142a64710

// @f4 0x142a64780
namespace f4m_142a64780 {
extern float DAT_143743eb8;
extern float DAT_145a05f68;

// Derives one global setting from another at startup.
void FUN_142a64780()
{
    DAT_145a05f68 = 1.0f / DAT_143743eb8;
}
}   // namespace f4m_142a64780

// @f4 0x142a647a0
namespace f4m_142a647a0 {
extern unsigned char DAT_143743ed8[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bbd8c0();

void FUN_142a647a0()
{
    FUN_140151bd0(0x4c, DAT_143743ed8);
    FUN_142936bcc(FUN_142bbd8c0);
}
}   // namespace f4m_142a647a0

// @f4 0x142a647d0
namespace f4m_142a647d0 {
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
extern Setting DAT_143743f00;   // INISetting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbd8f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration": registers it with the INISettingCollection.
// src: STRING "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration" (the key of the setting at DAT_143743f00)
void InitINISetting_uNavmeshTriangleCountInteriorWarnThreshold_NavMeshGeneration()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143743f00);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbd8f0);
}
}   // namespace f4m_142a647d0

// @f4 0x142a64830
namespace f4m_142a64830 {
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
extern Setting DAT_143743ee8;   // INISetting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbd930();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration": registers it with the INISettingCollection.
// src: STRING "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration" (the key of the setting at DAT_143743ee8)
void InitINISetting_uNavmeshTriangleCountWarnThreshold_NavMeshGeneration()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143743ee8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbd930);
}
}   // namespace f4m_142a64830

// @f4 0x142a64890
namespace f4m_142a64890 {
extern float DAT_145a05f68;
extern float DAT_145a05f80;
extern float DAT_145a05f84;
extern float DAT_145a05f88;

// Fills three global settings from one at startup.
void FUN_142a64890()
{
    DAT_145a05f80 = DAT_145a05f68;
    DAT_145a05f84 = DAT_145a05f68;
    DAT_145a05f88 = DAT_145a05f68;
}
}   // namespace f4m_142a64890

// @f4 0x142a648c0
namespace f4m_142a648c0 {
extern float DAT_143743eb8;
extern float DAT_145a05f70;
extern float DAT_145a05f74;
extern float DAT_145a05f78;

// Fills three global settings from one at startup.
void FUN_142a648c0()
{
    DAT_145a05f70 = DAT_143743eb8;
    DAT_145a05f74 = DAT_143743eb8;
    DAT_145a05f78 = DAT_143743eb8;
}
}   // namespace f4m_142a648c0

// @f4 0x142a648f0
namespace f4m_142a648f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbd970();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a648f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbd970);
}
}   // namespace f4m_142a648f0

// @f4 0x142a64920
namespace f4m_142a64920 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a64920()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a64920

// @f4 0x142a64930
namespace f4m_142a64930 {
void FUN_142bbd9d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64930()
{
    FUN_142936bcc(FUN_142bbd9d0);
}
}   // namespace f4m_142a64930

// @f4 0x142a64940
namespace f4m_142a64940 {
void FUN_142bbd9e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64940()
{
    FUN_142936bcc(FUN_142bbd9e0);
}
}   // namespace f4m_142a64940

// @f4 0x142a64950
namespace f4m_142a64950 {
void FUN_142bbd9f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64950()
{
    FUN_142936bcc(FUN_142bbd9f0);
}
}   // namespace f4m_142a64950

// @f4 0x142a64960
namespace f4m_142a64960 {
void FUN_142bbda00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64960()
{
    FUN_142936bcc(FUN_142bbda00);
}
}   // namespace f4m_142a64960

// @f4 0x142a64970
namespace f4m_142a64970 {
void FUN_142bbda10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64970()
{
    FUN_142936bcc(FUN_142bbda10);
}
}   // namespace f4m_142a64970

// @f4 0x142a64980
namespace f4m_142a64980 {
void FUN_142bbda20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64980()
{
    FUN_142936bcc(FUN_142bbda20);
}
}   // namespace f4m_142a64980

// @f4 0x142a64990
namespace f4m_142a64990 {
extern unsigned char DAT_145a05fa0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64990()
{
	FUN_1414a5bf0(DAT_145a05fa0, 0);
}
}   // namespace f4m_142a64990

// @f4 0x142a64a60
namespace f4m_142a64a60 {
extern float DAT_143743fa8;
extern float DAT_145a05fa8;

// Derives one global setting from another at startup.
void FUN_142a64a60()
{
    DAT_145a05fa8 = 1.0f / DAT_143743fa8;
}
}   // namespace f4m_142a64a60

// @f4 0x142a64a80
namespace f4m_142a64a80 {
extern float DAT_145a05fa8;
extern float DAT_145a05fc0;
extern float DAT_145a05fc4;
extern float DAT_145a05fc8;

// Fills three global settings from one at startup.
void FUN_142a64a80()
{
    DAT_145a05fc0 = DAT_145a05fa8;
    DAT_145a05fc4 = DAT_145a05fa8;
    DAT_145a05fc8 = DAT_145a05fa8;
}
}   // namespace f4m_142a64a80

// @f4 0x142a64ab0
namespace f4m_142a64ab0 {
extern float DAT_143743fa8;
extern float DAT_145a05fb0;
extern float DAT_145a05fb4;
extern float DAT_145a05fb8;

// Fills three global settings from one at startup.
void FUN_142a64ab0()
{
    DAT_145a05fb0 = DAT_143743fa8;
    DAT_145a05fb4 = DAT_143743fa8;
    DAT_145a05fb8 = DAT_143743fa8;
}
}   // namespace f4m_142a64ab0

// @f4 0x142a64ae0
namespace f4m_142a64ae0 {
void FUN_141b10910(void* object);
extern char DAT_145a05fd0;

void FUN_142a64ae0()
{
    FUN_141b10910(&DAT_145a05fd0);
}
}   // namespace f4m_142a64ae0

// @f4 0x142a64af0
namespace f4m_142a64af0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbdab0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a64af0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbdab0);
}
}   // namespace f4m_142a64af0

// @f4 0x142a64b20
namespace f4m_142a64b20 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a64b20()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a64b20

// @f4 0x142a64b30
namespace f4m_142a64b30 {
void FUN_142bbdb10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64b30()
{
    FUN_142936bcc(FUN_142bbdb10);
}
}   // namespace f4m_142a64b30

// @f4 0x142a64b40
namespace f4m_142a64b40 {
void FUN_142bbdb20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64b40()
{
    FUN_142936bcc(FUN_142bbdb20);
}
}   // namespace f4m_142a64b40

// @f4 0x142a64b50
namespace f4m_142a64b50 {
void FUN_142bbdb30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64b50()
{
    FUN_142936bcc(FUN_142bbdb30);
}
}   // namespace f4m_142a64b50

// @f4 0x142a64b60
namespace f4m_142a64b60 {
void FUN_142bbdb40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64b60()
{
    FUN_142936bcc(FUN_142bbdb40);
}
}   // namespace f4m_142a64b60

// @f4 0x142a64b70
namespace f4m_142a64b70 {
void FUN_142bbdb50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64b70()
{
    FUN_142936bcc(FUN_142bbdb50);
}
}   // namespace f4m_142a64b70

// @f4 0x142a64b80
namespace f4m_142a64b80 {
extern unsigned char DAT_145a05fd8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64b80()
{
	FUN_1414a5bf0(DAT_145a05fd8, 0);
}
}   // namespace f4m_142a64b80

// @f4 0x142a64b90
namespace f4m_142a64b90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbdb60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a64b90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbdb60);
}
}   // namespace f4m_142a64b90

// @f4 0x142a64bc0
namespace f4m_142a64bc0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a64bc0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a64bc0

// @f4 0x142a64bd0
namespace f4m_142a64bd0 {
void FUN_142bbdbc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64bd0()
{
    FUN_142936bcc(FUN_142bbdbc0);
}
}   // namespace f4m_142a64bd0

// @f4 0x142a64be0
namespace f4m_142a64be0 {
void FUN_142bbdbd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64be0()
{
    FUN_142936bcc(FUN_142bbdbd0);
}
}   // namespace f4m_142a64be0

// @f4 0x142a64bf0
namespace f4m_142a64bf0 {
void FUN_142bbdbe0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64bf0()
{
    FUN_142936bcc(FUN_142bbdbe0);
}
}   // namespace f4m_142a64bf0

// @f4 0x142a64c00
namespace f4m_142a64c00 {
void FUN_142bbdbf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64c00()
{
    FUN_142936bcc(FUN_142bbdbf0);
}
}   // namespace f4m_142a64c00

// @f4 0x142a64c10
namespace f4m_142a64c10 {
void FUN_142bbdc00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64c10()
{
    FUN_142936bcc(FUN_142bbdc00);
}
}   // namespace f4m_142a64c10

// @f4 0x142a64c20
namespace f4m_142a64c20 {
extern unsigned char DAT_145a05fe0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64c20()
{
	FUN_1414a5bf0(DAT_145a05fe0, 0);
}
}   // namespace f4m_142a64c20

// @f4 0x142a64c30
namespace f4m_142a64c30 {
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
extern Setting DAT_143744030;   // INISetting "bFixNavmeshInfosOnLoad:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbdc10();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFixNavmeshInfosOnLoad:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the key of the setting at DAT_143744030)
void InitINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143744030);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbdc10);
}
}   // namespace f4m_142a64c30

// @f4 0x142a64c90
namespace f4m_142a64c90 {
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
extern Setting DAT_143744048;   // INISetting "bUseTaskletsToRecomputeBounds:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbdc50();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTaskletsToRecomputeBounds:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the key of the setting at DAT_143744048)
void InitINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143744048);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbdc50);
}
}   // namespace f4m_142a64c90

// @f4 0x142a64d30
namespace f4m_142a64d30 {
extern unsigned char DAT_145a05fe8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64d30()
{
	FUN_1414a5bf0(DAT_145a05fe8, 0);
}
}   // namespace f4m_142a64d30

// @f4 0x142a64d40
namespace f4m_142a64d40 {
void FUN_142bbdcd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64d40()
{
    FUN_142936bcc(FUN_142bbdcd0);
}
}   // namespace f4m_142a64d40

// @f4 0x142a64d50
namespace f4m_142a64d50 {
void FUN_142bbdce0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64d50()
{
    FUN_142936bcc(FUN_142bbdce0);
}
}   // namespace f4m_142a64d50

// @f4 0x142a64d60
namespace f4m_142a64d60 {
void FUN_142bbdcf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64d60()
{
    FUN_142936bcc(FUN_142bbdcf0);
}
}   // namespace f4m_142a64d60

// @f4 0x142a64d70
namespace f4m_142a64d70 {
void FUN_142bbdd00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64d70()
{
    FUN_142936bcc(FUN_142bbdd00);
}
}   // namespace f4m_142a64d70

// @f4 0x142a64d80
namespace f4m_142a64d80 {
void FUN_142bbdd10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a64d80()
{
    FUN_142936bcc(FUN_142bbdd10);
}
}   // namespace f4m_142a64d80

// @f4 0x142a64d90
namespace f4m_142a64d90 {
extern uint32_t DAT_145a06044;

void FUN_142a64d90()
{
    DAT_145a06044 = 0;
}
}   // namespace f4m_142a64d90

// @f4 0x142a64da0
namespace f4m_142a64da0 {
extern float DAT_145a05ff4;
extern float DAT_145a06008;

// Derives one global setting from another at startup.
void FUN_142a64da0()
{
    DAT_145a06008 = DAT_145a05ff4 * 15.0f;
}
}   // namespace f4m_142a64da0

// @f4 0x142a64dc0
namespace f4m_142a64dc0 {
extern float DAT_14374424c;
extern float DAT_145a05ff4;

void FUN_142a64dc0()
{
    DAT_145a05ff4 = DAT_14374424c;
}
}   // namespace f4m_142a64dc0

// @f4 0x142a64de0
namespace f4m_142a64de0 {
extern unsigned char DAT_145a05ff8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a64de0()
{
	FUN_1414a5bf0(DAT_145a05ff8, 0);
}
}   // namespace f4m_142a64de0

// @f4 0x142a64df0
namespace f4m_142a64df0 {
extern unsigned char DAT_145a06018[];
extern unsigned char DAT_142bbdd20[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142a64df0()
{
    InitializeCriticalSection(&DAT_145a06018);
    FUN_142936bcc((void (*)())&DAT_142bbdd20);
}
}   // namespace f4m_142a64df0

// @f4 0x142a64e20
namespace f4m_142a64e20 {
extern uint32_t DAT_145a0604c;

void FUN_142a64e20()
{
    DAT_145a0604c = 0;
}
}   // namespace f4m_142a64e20

// @f4 0x142a64e30
namespace f4m_142a64e30 {
void FUN_141b10910(void* object);
extern char DAT_145a06010;

void FUN_142a64e30()
{
    FUN_141b10910(&DAT_145a06010);
}
}   // namespace f4m_142a64e30

// @f4 0x142a64f00
namespace f4m_142a64f00 {
extern float DAT_14374425c;
extern float DAT_145a05ff0;

// Derives one global setting from another at startup.
void FUN_142a64f00()
{
    DAT_145a05ff0 = 1.0f / DAT_14374425c;
}
}   // namespace f4m_142a64f00

// @f4 0x142a64f20
namespace f4m_142a64f20 {
extern float DAT_145a06008;
extern float DAT_145a0600c;

void FUN_142a64f20()
{
    DAT_145a0600c = DAT_145a06008;
}
}   // namespace f4m_142a64f20
