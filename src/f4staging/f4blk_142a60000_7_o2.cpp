// src/f4staging/f4blk_142a60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a67000
namespace f4m_142a67000 {
extern char DAT_145a07798;
int FUN_140798730();
void FUN_1407a6b10(void* apThis, int aiValue);
void FUN_142bbe810();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a67000()
{
	FUN_1407a6b10(&DAT_145a07798, FUN_140798730());
	FUN_142936bcc(FUN_142bbe810);
}
}   // namespace f4m_142a67000

// @f4 0x142a67030
namespace f4m_142a67030 {
extern float DAT_145a0778c;
extern float DAT_145a07790;

void FUN_142a67030()
{
    DAT_145a07790 = DAT_145a0778c;
}
}   // namespace f4m_142a67030

// @f4 0x142a67050
namespace f4m_142a67050 {
extern float DAT_145a07780;
extern float DAT_145a07784;

void FUN_142a67050()
{
    DAT_145a07784 = DAT_145a07780;
}
}   // namespace f4m_142a67050

// @f4 0x142a67070
namespace f4m_142a67070 {
extern float DAT_145a07780;
extern float DAT_145a07788;

void FUN_142a67070()
{
    DAT_145a07788 = DAT_145a07780;
}
}   // namespace f4m_142a67070

// @f4 0x142a67090
namespace f4m_142a67090 {
void FUN_142bbe820();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67090()
{
    FUN_142936bcc(FUN_142bbe820);
}
}   // namespace f4m_142a67090

// @f4 0x142a670a0
namespace f4m_142a670a0 {
void FUN_142bbe830();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a670a0()
{
    FUN_142936bcc(FUN_142bbe830);
}
}   // namespace f4m_142a670a0

// @f4 0x142a670b0
namespace f4m_142a670b0 {
void FUN_142bbe840();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a670b0()
{
    FUN_142936bcc(FUN_142bbe840);
}
}   // namespace f4m_142a670b0

// @f4 0x142a670c0
namespace f4m_142a670c0 {
void FUN_142bbe850();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a670c0()
{
    FUN_142936bcc(FUN_142bbe850);
}
}   // namespace f4m_142a670c0

// @f4 0x142a670d0
namespace f4m_142a670d0 {
void FUN_142bbe860();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a670d0()
{
    FUN_142936bcc(FUN_142bbe860);
}
}   // namespace f4m_142a670d0

// @f4 0x142a670e0
namespace f4m_142a670e0 {
void FUN_142bbe870();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a670e0()
{
    FUN_142936bcc(FUN_142bbe870);
}
}   // namespace f4m_142a670e0

// @f4 0x142a670f0
namespace f4m_142a670f0 {
void FUN_142bbe880();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a670f0()
{
    FUN_142936bcc(FUN_142bbe880);
}
}   // namespace f4m_142a670f0

// @f4 0x142a67100
namespace f4m_142a67100 {
extern unsigned char DAT_145a077b8[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142a67100()
{
    FUN_141b6f0e0(DAT_145a077b8, ".bto");
}
}   // namespace f4m_142a67100

// @f4 0x142a67120
namespace f4m_142a67120 {
extern unsigned char DAT_145a077b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a67120()
{
	FUN_1414a5bf0(DAT_145a077b0, 0);
}
}   // namespace f4m_142a67120

// @f4 0x142a67130
namespace f4m_142a67130 {
void FUN_142bbe890();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67130()
{
    FUN_142936bcc(FUN_142bbe890);
}
}   // namespace f4m_142a67130

// @f4 0x142a67140
namespace f4m_142a67140 {
void FUN_142bbe8a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67140()
{
    FUN_142936bcc(FUN_142bbe8a0);
}
}   // namespace f4m_142a67140

// @f4 0x142a67150
namespace f4m_142a67150 {
void FUN_142bbe8b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67150()
{
    FUN_142936bcc(FUN_142bbe8b0);
}
}   // namespace f4m_142a67150

// @f4 0x142a67160
namespace f4m_142a67160 {
void FUN_142bbe8c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67160()
{
    FUN_142936bcc(FUN_142bbe8c0);
}
}   // namespace f4m_142a67160

// @f4 0x142a67170
namespace f4m_142a67170 {
void FUN_142bbe8d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67170()
{
    FUN_142936bcc(FUN_142bbe8d0);
}
}   // namespace f4m_142a67170

// @f4 0x142a67180
namespace f4m_142a67180 {
extern uint8_t DAT_142bbe8e0;
void* FUN_142936bcc(void*);

void* FUN_142a67180(void) {
    return FUN_142936bcc(&DAT_142bbe8e0);
}
}   // namespace f4m_142a67180

// @f4 0x142a67190
namespace f4m_142a67190 {
void FUN_142bbe8f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67190()
{
    FUN_142936bcc(FUN_142bbe8f0);
}
}   // namespace f4m_142a67190

// @f4 0x142a671a0
namespace f4m_142a671a0 {
extern unsigned char DAT_145a1cbf0[];
extern unsigned char DAT_145a1cc00[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbe900();

void FUN_142a671a0()
{
    FUN_141b10fd0(DAT_145a1cbf0);
    FUN_141b10d00(DAT_145a1cc00);
    FUN_142936bcc(FUN_142bbe900);
}
}   // namespace f4m_142a671a0

// @f4 0x142a671d0
namespace f4m_142a671d0 {
void FUN_142bbe980();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a671d0()
{
    FUN_142936bcc(FUN_142bbe980);
}
}   // namespace f4m_142a671d0

// @f4 0x142a671e0
namespace f4m_142a671e0 {
void FUN_142bbe9a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a671e0()
{
    FUN_142936bcc(FUN_142bbe9a0);
}
}   // namespace f4m_142a671e0

// @f4 0x142a671f0
namespace f4m_142a671f0 {
extern unsigned char DAT_145a1cc08[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142a671f0()
{
    FUN_141b6f0e0(DAT_145a1cc08, ".btt");
}
}   // namespace f4m_142a671f0

// @f4 0x142a67210
namespace f4m_142a67210 {
extern unsigned char DAT_145a1cbd8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a67210()
{
	FUN_1414a5bf0(DAT_145a1cbd8, 0);
}
}   // namespace f4m_142a67210

// @f4 0x142a67300
namespace f4m_142a67300 {
extern unsigned char DAT_145a40040[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142a67300()
{
    FUN_141b6f0e0(DAT_145a40040, ".btr");
}
}   // namespace f4m_142a67300

// @f4 0x142a67320
namespace f4m_142a67320 {
void FUN_142bbea80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67320()
{
    FUN_142936bcc(FUN_142bbea80);
}
}   // namespace f4m_142a67320

// @f4 0x142a67330
namespace f4m_142a67330 {
extern unsigned char DAT_145a40028[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a67330()
{
	FUN_1414a5bf0(DAT_145a40028, 0);
}
}   // namespace f4m_142a67330

// @f4 0x142a67340
namespace f4m_142a67340 {
void FUN_142bbeae0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67340()
{
    FUN_142936bcc(FUN_142bbeae0);
}
}   // namespace f4m_142a67340

// @f4 0x142a67350
namespace f4m_142a67350 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbeb70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a67350() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbeb70);
}
}   // namespace f4m_142a67350

// @f4 0x142a67380
namespace f4m_142a67380 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a67380()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a67380

// @f4 0x142a67390
namespace f4m_142a67390 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a67390()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a67390

// @f4 0x142a673e0
namespace f4m_142a673e0 {
void FUN_142bbebd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a673e0()
{
    FUN_142936bcc(FUN_142bbebd0);
}
}   // namespace f4m_142a673e0

// @f4 0x142a673f0
namespace f4m_142a673f0 {
extern uint8_t DAT_142bbebe0;
void* FUN_142936bcc(void*);

void* FUN_142a673f0(void) {
    return FUN_142936bcc(&DAT_142bbebe0);
}
}   // namespace f4m_142a673f0

// @f4 0x142a67400
namespace f4m_142a67400 {
void FUN_142bbebf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67400()
{
    FUN_142936bcc(FUN_142bbebf0);
}
}   // namespace f4m_142a67400

// @f4 0x142a67410
namespace f4m_142a67410 {
void FUN_142bbec00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67410()
{
    FUN_142936bcc(FUN_142bbec00);
}
}   // namespace f4m_142a67410

// @f4 0x142a67420
namespace f4m_142a67420 {
void FUN_142bbec10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67420()
{
    FUN_142936bcc(FUN_142bbec10);
}
}   // namespace f4m_142a67420

// @f4 0x142a67430
namespace f4m_142a67430 {
void FUN_142bbec20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67430()
{
    FUN_142936bcc(FUN_142bbec20);
}
}   // namespace f4m_142a67430

// @f4 0x142a67440
namespace f4m_142a67440 {
void FUN_142bbec30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a67440()
{
    FUN_142936bcc(FUN_142bbec30);
}
}   // namespace f4m_142a67440

// @f4 0x142a67450
namespace f4m_142a67450 {
extern uint8_t DAT_142bbec40;
void* FUN_142936bcc(void*);

void* FUN_142a67450(void) {
    return FUN_142936bcc(&DAT_142bbec40);
}
}   // namespace f4m_142a67450

// @f4 0x142a67460
namespace f4m_142a67460 {
extern uint8_t DAT_142bbec50;
void* FUN_142936bcc(void*);

void* FUN_142a67460(void) {
    return FUN_142936bcc(&DAT_142bbec50);
}
}   // namespace f4m_142a67460

// @f4 0x142a67470
namespace f4m_142a67470 {
extern void* DAT_145a544e0;
extern void* DAT_145a544e8;
extern void* DAT_145a544f0;
extern void* DAT_145a544f8;
void FUN_142936bcc(void (*)());
void FUN_142bbec70();

void FUN_142a67470()
{
    DAT_145a544e0 = 0;
    DAT_145a544e8 = 0;
    DAT_145a544f0 = 0;
    DAT_145a544f8 = 0;
    FUN_142936bcc(FUN_142bbec70);
}
}   // namespace f4m_142a67470

// @f4 0x142a674a0
namespace f4m_142a674a0 {
extern uint8_t DAT_142bbecc0;
void* FUN_142936bcc(void*);

void* FUN_142a674a0(void) {
    return FUN_142936bcc(&DAT_142bbecc0);
}
}   // namespace f4m_142a674a0

// @f4 0x142a674b0
namespace f4m_142a674b0 {
extern void* DAT_145a54500;
extern void* DAT_145a54508;
extern void* DAT_145a54510;
extern void* DAT_145a54518;
void FUN_142936bcc(void (*)());
void FUN_142bbece0();

void FUN_142a674b0()
{
    DAT_145a54500 = 0;
    DAT_145a54508 = 0;
    DAT_145a54510 = 0;
    DAT_145a54518 = 0;
    FUN_142936bcc(FUN_142bbece0);
}
}   // namespace f4m_142a674b0

// @f4 0x142a674e0
namespace f4m_142a674e0 {
extern uint8_t DAT_142bbed30;
void* FUN_142936bcc(void*);

void* FUN_142a674e0(void) {
    return FUN_142936bcc(&DAT_142bbed30);
}
}   // namespace f4m_142a674e0

// @f4 0x142a674f0
namespace f4m_142a674f0 {
extern uint8_t DAT_142bbed50;
void* FUN_142936bcc(void*);

void* FUN_142a674f0(void) {
    return FUN_142936bcc(&DAT_142bbed50);
}
}   // namespace f4m_142a674f0

// @f4 0x142a67500
namespace f4m_142a67500 {
extern uint8_t DAT_142bbed70;
void* FUN_142936bcc(void*);

void* FUN_142a67500(void) {
    return FUN_142936bcc(&DAT_142bbed70);
}
}   // namespace f4m_142a67500

// @f4 0x142a67510
namespace f4m_142a67510 {
extern float DAT_145a544a0;
extern float DAT_145a544ac;

// Derives one global setting from another at startup.
void FUN_142a67510()
{
    DAT_145a544ac = DAT_145a544a0 * 15.0f;
}
}   // namespace f4m_142a67510

// @f4 0x142a67530
namespace f4m_142a67530 {
extern float DAT_1437497f4;
extern float DAT_145a544a0;

void FUN_142a67530()
{
    DAT_145a544a0 = DAT_1437497f4;
}
}   // namespace f4m_142a67530

// @f4 0x142a67550
namespace f4m_142a67550 {
extern unsigned char DAT_145a54498[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a67550()
{
	FUN_1414a5bf0(DAT_145a54498, 0);
}
}   // namespace f4m_142a67550

// @f4 0x142a67560
namespace f4m_142a67560 {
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
extern Setting DAT_143749868;   // INISetting "bDisplayCloudLOD:TerrainManager"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bbed90();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCloudLOD:TerrainManager": registers it with the INISettingCollection.
// src: STRING "bDisplayCloudLOD:TerrainManager" (the key of the setting at DAT_143749868)
void InitINISetting_bDisplayCloudLOD_TerrainManager()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143749868);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bbed90);
}
}   // namespace f4m_142a67560

// @f4 0x142a67680
namespace f4m_142a67680 {
extern uint32_t DAT_145a54524;

void FUN_142a67680()
{
    DAT_145a54524 = 0;
}
}   // namespace f4m_142a67680

// @f4 0x142a67690
namespace f4m_142a67690 {
extern float DAT_143749830;
extern float DAT_145a544b4;

// Derives one global setting from another at startup.
void FUN_142a67690()
{
    DAT_145a544b4 = 1.0f / DAT_143749830;
}
}   // namespace f4m_142a67690

// @f4 0x142a67720
namespace f4m_142a67720 {
extern float DAT_145a544ac;
extern float DAT_145a544b0;

void FUN_142a67720()
{
    DAT_145a544b0 = DAT_145a544ac;
}
}   // namespace f4m_142a67720

// @f4 0x142a67740
namespace f4m_142a67740 {
extern float DAT_145a544a0;
extern float DAT_145a544a4;

void FUN_142a67740()
{
    DAT_145a544a4 = DAT_145a544a0;
}
}   // namespace f4m_142a67740

// @f4 0x142a67760
namespace f4m_142a67760 {
extern float DAT_145a544a0;
extern float DAT_145a544a8;

void FUN_142a67760()
{
    DAT_145a544a8 = DAT_145a544a0;
}
}   // namespace f4m_142a67760

// @f4 0x142a67780
namespace f4m_142a67780 {
extern float DAT_145a544b4;
extern float DAT_145a54540;
extern float DAT_145a54544;
extern float DAT_145a54548;

// Fills three global settings from one at startup.
void FUN_142a67780()
{
    DAT_145a54540 = DAT_145a544b4;
    DAT_145a54544 = DAT_145a544b4;
    DAT_145a54548 = DAT_145a544b4;
}
}   // namespace f4m_142a67780

// @f4 0x142a677b0
namespace f4m_142a677b0 {
extern float DAT_143749830;
extern float DAT_145a54530;
extern float DAT_145a54534;
extern float DAT_145a54538;

// Fills three global settings from one at startup.
void FUN_142a677b0()
{
    DAT_145a54530 = DAT_143749830;
    DAT_145a54534 = DAT_143749830;
    DAT_145a54538 = DAT_143749830;
}
}   // namespace f4m_142a677b0

// @f4 0x142a677e0
namespace f4m_142a677e0 {
extern uint8_t DAT_142bbee90;
void* FUN_142936bcc(void*);

void* FUN_142a677e0(void) {
    return FUN_142936bcc(&DAT_142bbee90);
}
}   // namespace f4m_142a677e0

// @f4 0x142a677f0
namespace f4m_142a677f0 {
extern uint8_t DAT_142bbeea0;
void* FUN_142936bcc(void*);

void* FUN_142a677f0(void) {
    return FUN_142936bcc(&DAT_142bbeea0);
}
}   // namespace f4m_142a677f0

// @f4 0x142a67800
namespace f4m_142a67800 {
extern uint8_t DAT_142bbeeb0;
void* FUN_142936bcc(void*);

void* FUN_142a67800(void) {
    return FUN_142936bcc(&DAT_142bbeeb0);
}
}   // namespace f4m_142a67800

// @f4 0x142a67810
namespace f4m_142a67810 {
extern uint8_t DAT_142bbeec0;
void* FUN_142936bcc(void*);

void* FUN_142a67810(void) {
    return FUN_142936bcc(&DAT_142bbeec0);
}
}   // namespace f4m_142a67810

// @f4 0x142a67820
namespace f4m_142a67820 {
extern uint8_t DAT_142bbeed0;
void* FUN_142936bcc(void*);

void* FUN_142a67820(void) {
    return FUN_142936bcc(&DAT_142bbeed0);
}
}   // namespace f4m_142a67820

// @f4 0x142a67830
namespace f4m_142a67830 {
extern uint8_t DAT_142bbeee0;
void* FUN_142936bcc(void*);

void* FUN_142a67830(void) {
    return FUN_142936bcc(&DAT_142bbeee0);
}
}   // namespace f4m_142a67830

// @f4 0x142a67840
namespace f4m_142a67840 {
extern float DAT_145a54574;

void FUN_142a67840()
{
    DAT_145a54574 = 4096.0f;
}
}   // namespace f4m_142a67840

// @f4 0x142a67d20
namespace f4m_142a67d20 {
extern unsigned char DAT_145a54578[];
extern unsigned char DAT_142bbf1e0[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142a67d20()
{
    InitializeCriticalSection(&DAT_145a54578);
    FUN_142936bcc((void (*)())&DAT_142bbf1e0);
}
}   // namespace f4m_142a67d20

// @f4 0x142a67d80
namespace f4m_142a67d80 {
struct BSFixedString;
extern BSFixedString DAT_145a545a0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bbf220();
int FUN_142936bcc(void (*function)());

// Builds the global "ToggleRefID" string and schedules its release.  src: STRING "ToggleRefID"
int FUN_142a67d80()
{
    FUN_141b41d40(&DAT_145a545a0, "ToggleRefID");
    return FUN_142936bcc(FUN_142bbf220);
}
}   // namespace f4m_142a67d80

// @f4 0x142a67e20
namespace f4m_142a67e20 {
extern unsigned char DAT_145a545a8[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142a67e20()
{
    FUN_141b6f0e0(DAT_145a545a8, ".vis");
}
}   // namespace f4m_142a67e20

// @f4 0x142a67e40
namespace f4m_142a67e40 {
extern uint8_t DAT_142bbf2a0;
void* FUN_142936bcc(void*);

void* FUN_142a67e40(void) {
    return FUN_142936bcc(&DAT_142bbf2a0);
}
}   // namespace f4m_142a67e40

// @f4 0x142a67e50
namespace f4m_142a67e50 {
extern uint8_t DAT_142bbf2b0;
void* FUN_142936bcc(void*);

void* FUN_142a67e50(void) {
    return FUN_142936bcc(&DAT_142bbf2b0);
}
}   // namespace f4m_142a67e50

// @f4 0x142a67e60
namespace f4m_142a67e60 {
extern uint8_t DAT_142bbf2c0;
void* FUN_142936bcc(void*);

void* FUN_142a67e60(void) {
    return FUN_142936bcc(&DAT_142bbf2c0);
}
}   // namespace f4m_142a67e60

// @f4 0x142a67e70
namespace f4m_142a67e70 {
extern uint8_t DAT_142bbf2d0;
void* FUN_142936bcc(void*);

void* FUN_142a67e70(void) {
    return FUN_142936bcc(&DAT_142bbf2d0);
}
}   // namespace f4m_142a67e70

// @f4 0x142a67e80
namespace f4m_142a67e80 {
extern unsigned char DAT_145a579c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a67e80()
{
	FUN_1414a5bf0(DAT_145a579c0, 0);
}
}   // namespace f4m_142a67e80

// @f4 0x142a67e90
namespace f4m_142a67e90 {
extern float DAT_145a579c8;
extern float DAT_145a579cc;

// Derives one global setting from another at startup.
void FUN_142a67e90()
{
    DAT_145a579cc = DAT_145a579c8 * 1.5f;
}
}   // namespace f4m_142a67e90

// @f4 0x142a67eb0
namespace f4m_142a67eb0 {
extern float DAT_142c86928;
extern float DAT_142d02434;
extern float DAT_145a579c8;

void FUN_142a67eb0()
{
	DAT_145a579c8 = DAT_142d02434 * DAT_142c86928;
}
}   // namespace f4m_142a67eb0

// @f4 0x142a67ed0
namespace f4m_142a67ed0 {
extern uint8_t DAT_142bbf2e0;
void* FUN_142936bcc(void*);

void* FUN_142a67ed0(void) {
    return FUN_142936bcc(&DAT_142bbf2e0);
}
}   // namespace f4m_142a67ed0

// @f4 0x142a67ee0
namespace f4m_142a67ee0 {
extern uint8_t DAT_142bbf2f0;
void* FUN_142936bcc(void*);

void* FUN_142a67ee0(void) {
    return FUN_142936bcc(&DAT_142bbf2f0);
}
}   // namespace f4m_142a67ee0

// @f4 0x142a67ef0
namespace f4m_142a67ef0 {
extern uint8_t DAT_142bbf300;
void* FUN_142936bcc(void*);

void* FUN_142a67ef0(void) {
    return FUN_142936bcc(&DAT_142bbf300);
}
}   // namespace f4m_142a67ef0

// @f4 0x142a67f00
namespace f4m_142a67f00 {
extern uint8_t DAT_142bbf310;
void* FUN_142936bcc(void*);

void* FUN_142a67f00(void) {
    return FUN_142936bcc(&DAT_142bbf310);
}
}   // namespace f4m_142a67f00

// @f4 0x142a67f10
namespace f4m_142a67f10 {
extern uint32_t DAT_145a57a14;

void FUN_142a67f10()
{
    DAT_145a57a14 = 0;
}
}   // namespace f4m_142a67f10

// @f4 0x142a67f20
namespace f4m_142a67f20 {
extern unsigned char DAT_145a579f8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a67f20()
{
	FUN_1414a5bf0(DAT_145a579f8, 0);
}
}   // namespace f4m_142a67f20

// @f4 0x142a67f30
namespace f4m_142a67f30 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145a57a00;
extern float DAT_145a57a04;
extern float DAT_145a57a08;

void FUN_142a67f30()
{
    DAT_145a57a00 = DAT_145c08da0;
    DAT_145a57a04 = DAT_145c08da4;
    DAT_145a57a08 = DAT_145c08da8;
}
}   // namespace f4m_142a67f30

// @f4 0x142a67f70
namespace f4m_142a67f70 {
extern uint8_t DAT_142bbf320;
void* FUN_142936bcc(void*);

void* FUN_142a67f70(void) {
    return FUN_142936bcc(&DAT_142bbf320);
}
}   // namespace f4m_142a67f70

// @f4 0x142a67f80
namespace f4m_142a67f80 {
struct BSFixedString;
extern BSFixedString DAT_145a57a18;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bbf330();
int FUN_142936bcc(void (*function)());

// Builds the global "SoundNode" string and schedules its release.  src: STRING "SoundNode"
int FUN_142a67f80()
{
    FUN_141b41d40(&DAT_145a57a18, "SoundNode");
    return FUN_142936bcc(FUN_142bbf330);
}
}   // namespace f4m_142a67f80

// @f4 0x142a67fb0
namespace f4m_142a67fb0 {
struct GlobalObject;
extern GlobalObject DAT_14374a058;
void FUN_141b10d00(GlobalObject* object);
void FUN_142bbf340();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a67fb0()
{
    FUN_141b10d00(&DAT_14374a058);
    return FUN_142936bcc(FUN_142bbf340);
}
}   // namespace f4m_142a67fb0

// @f4 0x142a67fd0
namespace f4m_142a67fd0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_143749f50;
void DestroyINISetting_fWaterAudioFadeInSeconds_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWaterAudioFadeInSeconds:Audio"
void InitINISetting_fWaterAudioFadeInSeconds_Audio()
{
    INISettingCollection::Register(&DAT_143749f50, 3.0f);
    FUN_142936bcc(DestroyINISetting_fWaterAudioFadeInSeconds_Audio);
}
}   // namespace f4m_142a67fd0
