// src/f4staging/f4blk_142a90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a9c020
namespace f4m_142a9c020 {
extern float DAT_145a6be48;
extern float DAT_145a6be4c;

void FUN_142a9c020()
{
    DAT_145a6be4c = DAT_145a6be48;
}
}   // namespace f4m_142a9c020

// @f4 0x142a9c040
namespace f4m_142a9c040 {
extern float DAT_145a6be48;
extern float DAT_145a6be50;

void FUN_142a9c040()
{
    DAT_145a6be50 = DAT_145a6be48;
}
}   // namespace f4m_142a9c040

// @f4 0x142a9c060
namespace f4m_142a9c060 {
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
extern Setting DAT_1437895a0;   // INISetting "uMaxRadioPathSearchesPerFrame:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd7db0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxRadioPathSearchesPerFrame:General": registers it with the INISettingCollection.
// src: STRING "uMaxRadioPathSearchesPerFrame:General" (the key of the setting at DAT_1437895a0)
void InitINISetting_uMaxRadioPathSearchesPerFrame_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437895a0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd7db0);
}
}   // namespace f4m_142a9c060

// @f4 0x142a9c0c0
namespace f4m_142a9c0c0 {
extern float DAT_145a6be5c;
extern float DAT_145a73300;
extern float DAT_145a73304;
extern float DAT_145a73308;

void FUN_142a9c0c0()
{
	DAT_145a73300 = DAT_145a6be5c;
	DAT_145a73304 = DAT_145a6be5c;
	DAT_145a73308 = DAT_145a6be5c;
}
}   // namespace f4m_142a9c0c0

// @f4 0x142a9c0f0
namespace f4m_142a9c0f0 {
extern float DAT_143789524;
extern float DAT_145a732f0;
extern float DAT_145a732f4;
extern float DAT_145a732f8;

void FUN_142a9c0f0()
{
	DAT_145a732f0 = DAT_143789524;
	DAT_145a732f4 = DAT_143789524;
	DAT_145a732f8 = DAT_143789524;
}
}   // namespace f4m_142a9c0f0

// @f4 0x142a9c120
namespace f4m_142a9c120 {
void FUN_142bd7df0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c120()
{
    FUN_142936bcc(FUN_142bd7df0);
}
}   // namespace f4m_142a9c120

// @f4 0x142a9c130
namespace f4m_142a9c130 {
void FUN_142bd7e00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c130()
{
    FUN_142936bcc(FUN_142bd7e00);
}
}   // namespace f4m_142a9c130

// @f4 0x142a9c140
namespace f4m_142a9c140 {
extern unsigned char DAT_145a73310[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9c140()
{
	FUN_1414a5bf0(DAT_145a73310, 0);
}
}   // namespace f4m_142a9c140

// @f4 0x142a9c150
namespace f4m_142a9c150 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7e10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9c150() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7e10);
}
}   // namespace f4m_142a9c150

// @f4 0x142a9c180
namespace f4m_142a9c180 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9c180()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9c180

// @f4 0x142a9c190
namespace f4m_142a9c190 {
void FUN_142bd7e70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c190()
{
    FUN_142936bcc(FUN_142bd7e70);
}
}   // namespace f4m_142a9c190

// @f4 0x142a9c1a0
namespace f4m_142a9c1a0 {
void FUN_142bd7e80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c1a0()
{
    FUN_142936bcc(FUN_142bd7e80);
}
}   // namespace f4m_142a9c1a0

// @f4 0x142a9c1b0
namespace f4m_142a9c1b0 {
void FUN_142bd7e90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c1b0()
{
    FUN_142936bcc(FUN_142bd7e90);
}
}   // namespace f4m_142a9c1b0

// @f4 0x142a9c1c0
namespace f4m_142a9c1c0 {
void FUN_142bd7ea0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c1c0()
{
    FUN_142936bcc(FUN_142bd7ea0);
}
}   // namespace f4m_142a9c1c0

// @f4 0x142a9c1d0
namespace f4m_142a9c1d0 {
void FUN_142bd7eb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c1d0()
{
    FUN_142936bcc(FUN_142bd7eb0);
}
}   // namespace f4m_142a9c1d0

// @f4 0x142a9c1e0
namespace f4m_142a9c1e0 {
extern float DAT_145a73328;
extern float DAT_142c494e8;
extern float DAT_145a73334;

void FUN_142a9c1e0()
{
	DAT_145a73334 = DAT_142c494e8 * DAT_145a73328;
}
}   // namespace f4m_142a9c1e0

// @f4 0x142a9c200
namespace f4m_142a9c200 {
extern float DAT_143789828;
extern float DAT_145a73328;

void FUN_142a9c200()
{
    DAT_145a73328 = DAT_143789828;
}
}   // namespace f4m_142a9c200

// @f4 0x142a9c220
namespace f4m_142a9c220 {
extern unsigned char DAT_145a73320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9c220()
{
	FUN_1414a5bf0(DAT_145a73320, 0);
}
}   // namespace f4m_142a9c220

// @f4 0x142a9c230
namespace f4m_142a9c230 {
extern float DAT_14378985c; // the divisor setting
extern float DAT_145a7333c;

// Static initialiser: the reciprocal of the setting.
void FUN_142a9c230()
{
    DAT_145a7333c = 1.0f / DAT_14378985c;
}
}   // namespace f4m_142a9c230

// @f4 0x142a9c250
namespace f4m_142a9c250 {
extern float DAT_145a73334;
extern float DAT_145a73338;

void FUN_142a9c250()
{
    DAT_145a73338 = DAT_145a73334;
}
}   // namespace f4m_142a9c250

// @f4 0x142a9c270
namespace f4m_142a9c270 {
extern float DAT_145a73328;
extern float DAT_145a7332c;

void FUN_142a9c270()
{
    DAT_145a7332c = DAT_145a73328;
}
}   // namespace f4m_142a9c270

// @f4 0x142a9c290
namespace f4m_142a9c290 {
extern float DAT_145a73328;
extern float DAT_145a73330;

void FUN_142a9c290()
{
    DAT_145a73330 = DAT_145a73328;
}
}   // namespace f4m_142a9c290

// @f4 0x142a9c2b0
namespace f4m_142a9c2b0 {
extern float DAT_145a7333c;
extern float DAT_145a73350;
extern float DAT_145a73354;
extern float DAT_145a73358;

void FUN_142a9c2b0()
{
	DAT_145a73350 = DAT_145a7333c;
	DAT_145a73354 = DAT_145a7333c;
	DAT_145a73358 = DAT_145a7333c;
}
}   // namespace f4m_142a9c2b0

// @f4 0x142a9c2e0
namespace f4m_142a9c2e0 {
extern float DAT_14378985c;
extern float DAT_145a73340;
extern float DAT_145a73344;
extern float DAT_145a73348;

void FUN_142a9c2e0()
{
	DAT_145a73340 = DAT_14378985c;
	DAT_145a73344 = DAT_14378985c;
	DAT_145a73348 = DAT_14378985c;
}
}   // namespace f4m_142a9c2e0

// @f4 0x142a9c310
namespace f4m_142a9c310 {
void FUN_142bd7ec0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c310()
{
    FUN_142936bcc(FUN_142bd7ec0);
}
}   // namespace f4m_142a9c310

// @f4 0x142a9c320
namespace f4m_142a9c320 {
void FUN_142bd7ed0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c320()
{
    FUN_142936bcc(FUN_142bd7ed0);
}
}   // namespace f4m_142a9c320

// @f4 0x142a9c330
namespace f4m_142a9c330 {
void FUN_142bd7ee0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c330()
{
    FUN_142936bcc(FUN_142bd7ee0);
}
}   // namespace f4m_142a9c330

// @f4 0x142a9c340
namespace f4m_142a9c340 {
void FUN_142bd7ef0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c340()
{
    FUN_142936bcc(FUN_142bd7ef0);
}
}   // namespace f4m_142a9c340

// @f4 0x142a9c350
namespace f4m_142a9c350 {
void FUN_142bd7f00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c350()
{
    FUN_142936bcc(FUN_142bd7f00);
}
}   // namespace f4m_142a9c350

// @f4 0x142a9c360
namespace f4m_142a9c360 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7f10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9c360() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7f10);
}
}   // namespace f4m_142a9c360

// @f4 0x142a9c390
namespace f4m_142a9c390 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9c390()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9c390

// @f4 0x142a9c3a0
namespace f4m_142a9c3a0 {
void FUN_142bd7f70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c3a0()
{
    FUN_142936bcc(FUN_142bd7f70);
}
}   // namespace f4m_142a9c3a0

// @f4 0x142a9c3b0
namespace f4m_142a9c3b0 {
void FUN_142bd7f80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c3b0()
{
    FUN_142936bcc(FUN_142bd7f80);
}
}   // namespace f4m_142a9c3b0

// @f4 0x142a9c3c0
namespace f4m_142a9c3c0 {
void FUN_142bd7f90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c3c0()
{
    FUN_142936bcc(FUN_142bd7f90);
}
}   // namespace f4m_142a9c3c0

// @f4 0x142a9c3d0
namespace f4m_142a9c3d0 {
void FUN_142bd7fa0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c3d0()
{
    FUN_142936bcc(FUN_142bd7fa0);
}
}   // namespace f4m_142a9c3d0

// @f4 0x142a9c3e0
namespace f4m_142a9c3e0 {
void FUN_142bd7fb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c3e0()
{
    FUN_142936bcc(FUN_142bd7fb0);
}
}   // namespace f4m_142a9c3e0

// @f4 0x142a9c3f0
namespace f4m_142a9c3f0 {
extern float DAT_145a73370;
extern float DAT_142c494e8;
extern float DAT_145a7337c;

void FUN_142a9c3f0()
{
	DAT_145a7337c = DAT_142c494e8 * DAT_145a73370;
}
}   // namespace f4m_142a9c3f0

// @f4 0x142a9c410
namespace f4m_142a9c410 {
extern float DAT_143789878;
extern float DAT_145a73370;

void FUN_142a9c410()
{
    DAT_145a73370 = DAT_143789878;
}
}   // namespace f4m_142a9c410

// @f4 0x142a9c430
namespace f4m_142a9c430 {
extern unsigned char DAT_145a73368[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9c430()
{
	FUN_1414a5bf0(DAT_145a73368, 0);
}
}   // namespace f4m_142a9c430

// @f4 0x142a9c440
namespace f4m_142a9c440 {
void FUN_142bd7fc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c440()
{
    FUN_142936bcc(FUN_142bd7fc0);
}
}   // namespace f4m_142a9c440

// @f4 0x142a9c450
namespace f4m_142a9c450 {
class BSFixedString;

extern BSFixedString DAT_145a73388;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd7fd0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9c450()
{
    FUN_141b41d40(&DAT_145a73388, "<Unknown>");
    FUN_142936bcc(FUN_142bd7fd0);
}
}   // namespace f4m_142a9c450

// @f4 0x142a9c480
namespace f4m_142a9c480 {
extern float DAT_1437898ac;
extern float DAT_145a73384;

float FUN_142a9c480()
{
    DAT_145a73384 = 1.0f / DAT_1437898ac;
    return 1.0f / DAT_1437898ac;
}
}   // namespace f4m_142a9c480

// @f4 0x142a9c4a0
namespace f4m_142a9c4a0 {
extern float DAT_145a7337c;
extern float DAT_145a73380;

void FUN_142a9c4a0()
{
    DAT_145a73380 = DAT_145a7337c;
}
}   // namespace f4m_142a9c4a0

// @f4 0x142a9c4c0
namespace f4m_142a9c4c0 {
extern float DAT_145a73370;
extern float DAT_145a73374;

void FUN_142a9c4c0()
{
    DAT_145a73374 = DAT_145a73370;
}
}   // namespace f4m_142a9c4c0

// @f4 0x142a9c4e0
namespace f4m_142a9c4e0 {
extern float DAT_145a73370;
extern float DAT_145a73378;

void FUN_142a9c4e0()
{
    DAT_145a73378 = DAT_145a73370;
}
}   // namespace f4m_142a9c4e0

// @f4 0x142a9c500
namespace f4m_142a9c500 {
extern float DAT_145a73384;
extern float DAT_145a733b0;
extern float DAT_145a733b4;
extern float DAT_145a733b8;

void FUN_142a9c500()
{
	DAT_145a733b0 = DAT_145a73384;
	DAT_145a733b4 = DAT_145a73384;
	DAT_145a733b8 = DAT_145a73384;
}
}   // namespace f4m_142a9c500

// @f4 0x142a9c530
namespace f4m_142a9c530 {
extern float DAT_1437898ac;
extern float DAT_145a733a0;
extern float DAT_145a733a4;
extern float DAT_145a733a8;

void FUN_142a9c530()
{
	DAT_145a733a0 = DAT_1437898ac;
	DAT_145a733a4 = DAT_1437898ac;
	DAT_145a733a8 = DAT_1437898ac;
}
}   // namespace f4m_142a9c530

// @f4 0x142a9c560
namespace f4m_142a9c560 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd7fe0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9c560() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd7fe0);
}
}   // namespace f4m_142a9c560

// @f4 0x142a9c590
namespace f4m_142a9c590 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9c590()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9c590

// @f4 0x142a9c5a0
namespace f4m_142a9c5a0 {
void FUN_142bd8040();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c5a0()
{
    FUN_142936bcc(FUN_142bd8040);
}
}   // namespace f4m_142a9c5a0

// @f4 0x142a9c5b0
namespace f4m_142a9c5b0 {
void FUN_142bd8050();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c5b0()
{
    FUN_142936bcc(FUN_142bd8050);
}
}   // namespace f4m_142a9c5b0

// @f4 0x142a9c5c0
namespace f4m_142a9c5c0 {
void FUN_142bd8060();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c5c0()
{
    FUN_142936bcc(FUN_142bd8060);
}
}   // namespace f4m_142a9c5c0

// @f4 0x142a9c5d0
namespace f4m_142a9c5d0 {
void FUN_142bd8070();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c5d0()
{
    FUN_142936bcc(FUN_142bd8070);
}
}   // namespace f4m_142a9c5d0

// @f4 0x142a9c5e0
namespace f4m_142a9c5e0 {
void FUN_142bd8080();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c5e0()
{
    FUN_142936bcc(FUN_142bd8080);
}
}   // namespace f4m_142a9c5e0

// @f4 0x142a9c5f0
namespace f4m_142a9c5f0 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8090();

void FUN_142a9c5f0()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bd8090);
}
}   // namespace f4m_142a9c5f0

// @f4 0x142a9c610
namespace f4m_142a9c610 {
extern unsigned char DAT_1458ceae0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd80a0();

void FUN_142a9c610()
{
    FUN_141b41ca0(DAT_1458ceae0);
    FUN_142936bcc(FUN_142bd80a0);
}
}   // namespace f4m_142a9c610

// @f4 0x142a9c630
namespace f4m_142a9c630 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd80b0();

void FUN_142a9c630()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bd80b0);
}
}   // namespace f4m_142a9c630

// @f4 0x142a9c650
namespace f4m_142a9c650 {
extern unsigned char DAT_1458ceae8[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd80c0();

void FUN_142a9c650()
{
    FUN_141b41ca0(DAT_1458ceae8);
    FUN_142936bcc(FUN_142bd80c0);
}
}   // namespace f4m_142a9c650

// @f4 0x142a9c670
namespace f4m_142a9c670 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd80d0();

void FUN_142a9c670()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bd80d0);
}
}   // namespace f4m_142a9c670

// @f4 0x142a9c690
namespace f4m_142a9c690 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd80e0();

void FUN_142a9c690()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bd80e0);
}
}   // namespace f4m_142a9c690

// @f4 0x142a9c6b0
namespace f4m_142a9c6b0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_1458cd170;
extern void DAT_142bd80f0();
FixedString* FUN_141b41ca0(FixedString* destination);
int FUN_142936bcc(void (*cleanup)());

void FUN_142a9c6b0()
{
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142bd80f0);
}
}   // namespace f4m_142a9c6b0

// @f4 0x142a9c6d0
namespace f4m_142a9c6d0 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8100();

void FUN_142a9c6d0()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bd8100);
}
}   // namespace f4m_142a9c6d0

// @f4 0x142a9c6f0
namespace f4m_142a9c6f0 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8110();

void FUN_142a9c6f0()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bd8110);
}
}   // namespace f4m_142a9c6f0

// @f4 0x142a9c710
namespace f4m_142a9c710 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8120();

void FUN_142a9c710()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bd8120);
}
}   // namespace f4m_142a9c710

// @f4 0x142a9c730
namespace f4m_142a9c730 {
void FUN_141b41ca0(void* dst);
void FUN_142936bcc(void* target);

extern unsigned char DAT_1458cd160;
extern unsigned char DAT_142bd8130;

void FUN_142a9c730() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(&DAT_142bd8130);
}
}   // namespace f4m_142a9c730

// @f4 0x142a9c750
namespace f4m_142a9c750 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8140();

void FUN_142a9c750()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bd8140);
}
}   // namespace f4m_142a9c750

// @f4 0x142a9c770
namespace f4m_142a9c770 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8150();

void FUN_142a9c770()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bd8150);
}
}   // namespace f4m_142a9c770

// @f4 0x142a9c790
namespace f4m_142a9c790 {
extern float DAT_145a733c8;
extern float DAT_142c494e8;
extern float DAT_145a733d4;

void FUN_142a9c790()
{
	DAT_145a733d4 = DAT_142c494e8 * DAT_145a733c8;
}
}   // namespace f4m_142a9c790

// @f4 0x142a9c7b0
namespace f4m_142a9c7b0 {
extern float DAT_1437899f0;
extern float DAT_145a733c8;

void FUN_142a9c7b0()
{
    DAT_145a733c8 = DAT_1437899f0;
}
}   // namespace f4m_142a9c7b0

// @f4 0x142a9c7d0
namespace f4m_142a9c7d0 {
extern unsigned char DAT_145a733c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9c7d0()
{
	FUN_1414a5bf0(DAT_145a733c0, 0);
}
}   // namespace f4m_142a9c7d0

// @f4 0x142a9c7e0
namespace f4m_142a9c7e0 {
extern float DAT_143789a24;
extern float DAT_145a733dc;

float FUN_142a9c7e0()
{
    DAT_145a733dc = 1.0f / DAT_143789a24;
    return 1.0f / DAT_143789a24;
}
}   // namespace f4m_142a9c7e0

// @f4 0x142a9c800
namespace f4m_142a9c800 {
extern float DAT_145a733d4;
extern float DAT_145a733d8;

void FUN_142a9c800()
{
    DAT_145a733d8 = DAT_145a733d4;
}
}   // namespace f4m_142a9c800

// @f4 0x142a9c820
namespace f4m_142a9c820 {
extern float DAT_145a733c8;
extern float DAT_145a733cc;

void FUN_142a9c820()
{
    DAT_145a733cc = DAT_145a733c8;
}
}   // namespace f4m_142a9c820

// @f4 0x142a9c840
namespace f4m_142a9c840 {
extern float DAT_145a733c8;
extern float DAT_145a733d0;

void FUN_142a9c840()
{
    DAT_145a733d0 = DAT_145a733c8;
}
}   // namespace f4m_142a9c840

// @f4 0x142a9c860
namespace f4m_142a9c860 {
class BSFixedString;

extern BSFixedString DAT_145a73400;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd8160();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9c860()
{
    FUN_141b41d40(&DAT_145a73400, "ScriptObject");
    FUN_142936bcc(FUN_142bd8160);
}
}   // namespace f4m_142a9c860

// @f4 0x142a9c890
namespace f4m_142a9c890 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a733e0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd8170();

void FUN_142a9c890()
{
    FUN_141b41d40(DAT_145a733e0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd8170);
}
}   // namespace f4m_142a9c890

// @f4 0x142a9c8c0
namespace f4m_142a9c8c0 {
class BSFixedString;

extern BSFixedString DAT_145a733f8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd8180();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9c8c0()
{
    FUN_141b41d40(&DAT_145a733f8, "self");
    FUN_142936bcc(FUN_142bd8180);
}
}   // namespace f4m_142a9c8c0

// @f4 0x142a9c8f0
namespace f4m_142a9c8f0 {
class BSFixedString;

extern BSFixedString DAT_145a733f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd8190();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a9c8f0()
{
    FUN_141b41d40(&DAT_145a733f0, "::State");
    FUN_142936bcc(FUN_142bd8190);
}
}   // namespace f4m_142a9c8f0

// @f4 0x142a9c920
namespace f4m_142a9c920 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a733e8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd81a0();

void FUN_142a9c920()
{
    FUN_141b41d40(DAT_145a733e8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd81a0);
}
}   // namespace f4m_142a9c920

// @f4 0x142a9c950
namespace f4m_142a9c950 {
extern float DAT_145a733dc;
extern float DAT_145a73420;
extern float DAT_145a73424;
extern float DAT_145a73428;

void FUN_142a9c950()
{
	DAT_145a73420 = DAT_145a733dc;
	DAT_145a73424 = DAT_145a733dc;
	DAT_145a73428 = DAT_145a733dc;
}
}   // namespace f4m_142a9c950

// @f4 0x142a9c980
namespace f4m_142a9c980 {
extern float DAT_143789a24;
extern float DAT_145a73410;
extern float DAT_145a73414;
extern float DAT_145a73418;

void FUN_142a9c980()
{
	DAT_145a73410 = DAT_143789a24;
	DAT_145a73414 = DAT_143789a24;
	DAT_145a73418 = DAT_143789a24;
}
}   // namespace f4m_142a9c980

// @f4 0x142a9c9b0
namespace f4m_142a9c9b0 {
void FUN_142bd81b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c9b0()
{
    FUN_142936bcc(FUN_142bd81b0);
}
}   // namespace f4m_142a9c9b0

// @f4 0x142a9c9c0
namespace f4m_142a9c9c0 {
void FUN_142bd81c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9c9c0()
{
    FUN_142936bcc(FUN_142bd81c0);
}
}   // namespace f4m_142a9c9c0

// @f4 0x142a9c9d0
namespace f4m_142a9c9d0 {
extern unsigned char DAT_145a73430[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9c9d0()
{
	FUN_1414a5bf0(DAT_145a73430, 0);
}
}   // namespace f4m_142a9c9d0

// @f4 0x142a9c9e0
namespace f4m_142a9c9e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd81d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9c9e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd81d0);
}
}   // namespace f4m_142a9c9e0

// @f4 0x142a9ca10
namespace f4m_142a9ca10 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9ca10()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9ca10

// @f4 0x142a9ca20
namespace f4m_142a9ca20 {
void FUN_142bd8230();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9ca20()
{
    FUN_142936bcc(FUN_142bd8230);
}
}   // namespace f4m_142a9ca20

// @f4 0x142a9ca30
namespace f4m_142a9ca30 {
void FUN_142bd8240();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9ca30()
{
    FUN_142936bcc(FUN_142bd8240);
}
}   // namespace f4m_142a9ca30

// @f4 0x142a9ca40
namespace f4m_142a9ca40 {
void FUN_142bd8250();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9ca40()
{
    FUN_142936bcc(FUN_142bd8250);
}
}   // namespace f4m_142a9ca40

// @f4 0x142a9ca50
namespace f4m_142a9ca50 {
extern float DAT_145a73448;
extern float DAT_142c494e8;
extern float DAT_145a73454;

void FUN_142a9ca50()
{
	DAT_145a73454 = DAT_142c494e8 * DAT_145a73448;
}
}   // namespace f4m_142a9ca50

// @f4 0x142a9ca70
namespace f4m_142a9ca70 {
extern float DAT_143789a40;
extern float DAT_145a73448;

void FUN_142a9ca70()
{
    DAT_145a73448 = DAT_143789a40;
}
}   // namespace f4m_142a9ca70

// @f4 0x142a9ca90
namespace f4m_142a9ca90 {
extern unsigned char DAT_145a73440[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9ca90()
{
	FUN_1414a5bf0(DAT_145a73440, 0);
}
}   // namespace f4m_142a9ca90

// @f4 0x142a9caa0
namespace f4m_142a9caa0 {
extern float DAT_143789a74;
extern float DAT_145a7345c;

float FUN_142a9caa0()
{
    DAT_145a7345c = 1.0f / DAT_143789a74;
    return 1.0f / DAT_143789a74;
}
}   // namespace f4m_142a9caa0

// @f4 0x142a9cac0
namespace f4m_142a9cac0 {
extern float DAT_145a73454;
extern float DAT_145a73458;

void FUN_142a9cac0()
{
    DAT_145a73458 = DAT_145a73454;
}
}   // namespace f4m_142a9cac0

// @f4 0x142a9cae0
namespace f4m_142a9cae0 {
extern float DAT_145a73448;
extern float DAT_145a7344c;

void FUN_142a9cae0()
{
    DAT_145a7344c = DAT_145a73448;
}
}   // namespace f4m_142a9cae0

// @f4 0x142a9cb00
namespace f4m_142a9cb00 {
extern float DAT_145a73448;
extern float DAT_145a73450;

void FUN_142a9cb00()
{
    DAT_145a73450 = DAT_145a73448;
}
}   // namespace f4m_142a9cb00

// @f4 0x142a9cbe0
namespace f4m_142a9cbe0 {
extern float DAT_145a7345c;
extern float DAT_145a73470;
extern float DAT_145a73474;
extern float DAT_145a73478;

void FUN_142a9cbe0()
{
	DAT_145a73470 = DAT_145a7345c;
	DAT_145a73474 = DAT_145a7345c;
	DAT_145a73478 = DAT_145a7345c;
}
}   // namespace f4m_142a9cbe0

// @f4 0x142a9cc10
namespace f4m_142a9cc10 {
extern float DAT_143789a74;
extern float DAT_145a73460;
extern float DAT_145a73464;
extern float DAT_145a73468;

void FUN_142a9cc10()
{
	DAT_145a73460 = DAT_143789a74;
	DAT_145a73464 = DAT_143789a74;
	DAT_145a73468 = DAT_143789a74;
}
}   // namespace f4m_142a9cc10

// @f4 0x142a9cd30
namespace f4m_142a9cd30 {
extern float DAT_145a73488;
extern float DAT_142c494e8;
extern float DAT_145a73494;

void FUN_142a9cd30()
{
	DAT_145a73494 = DAT_142c494e8 * DAT_145a73488;
}
}   // namespace f4m_142a9cd30

// @f4 0x142a9cd50
namespace f4m_142a9cd50 {
extern float DAT_143789ad8;
extern float DAT_145a73488;

void FUN_142a9cd50()
{
    DAT_145a73488 = DAT_143789ad8;
}
}   // namespace f4m_142a9cd50

// @f4 0x142a9cd70
namespace f4m_142a9cd70 {
extern unsigned char DAT_145a73480[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9cd70()
{
	FUN_1414a5bf0(DAT_145a73480, 0);
}
}   // namespace f4m_142a9cd70

// @f4 0x142a9cd80
namespace f4m_142a9cd80 {
extern float DAT_143789b0c;
extern float DAT_145a7349c;

float FUN_142a9cd80()
{
    DAT_145a7349c = 1.0f / DAT_143789b0c;
    return 1.0f / DAT_143789b0c;
}
}   // namespace f4m_142a9cd80

// @f4 0x142a9cda0
namespace f4m_142a9cda0 {
extern float DAT_145a73494;
extern float DAT_145a73498;

void FUN_142a9cda0()
{
    DAT_145a73498 = DAT_145a73494;
}
}   // namespace f4m_142a9cda0

// @f4 0x142a9cdc0
namespace f4m_142a9cdc0 {
extern float DAT_145a73488;
extern float DAT_145a7348c;

void FUN_142a9cdc0()
{
    DAT_145a7348c = DAT_145a73488;
}
}   // namespace f4m_142a9cdc0

// @f4 0x142a9cde0
namespace f4m_142a9cde0 {
extern float DAT_145a73488;
extern float DAT_145a73490;

void FUN_142a9cde0()
{
    DAT_145a73490 = DAT_145a73488;
}
}   // namespace f4m_142a9cde0

// @f4 0x142a9ce00
namespace f4m_142a9ce00 {
extern float DAT_145a7349c;
extern float DAT_145a734b0;
extern float DAT_145a734b4;
extern float DAT_145a734b8;

void FUN_142a9ce00()
{
	DAT_145a734b0 = DAT_145a7349c;
	DAT_145a734b4 = DAT_145a7349c;
	DAT_145a734b8 = DAT_145a7349c;
}
}   // namespace f4m_142a9ce00

// @f4 0x142a9ce30
namespace f4m_142a9ce30 {
extern float DAT_143789b0c;
extern float DAT_145a734a0;
extern float DAT_145a734a4;
extern float DAT_145a734a8;

void FUN_142a9ce30()
{
	DAT_145a734a0 = DAT_143789b0c;
	DAT_145a734a4 = DAT_143789b0c;
	DAT_145a734a8 = DAT_143789b0c;
}
}   // namespace f4m_142a9ce30

// @f4 0x142a9ce60
namespace f4m_142a9ce60 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd83d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9ce60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd83d0);
}
}   // namespace f4m_142a9ce60

// @f4 0x142a9ce90
namespace f4m_142a9ce90 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9ce90()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9ce90

// @f4 0x142a9cea0
namespace f4m_142a9cea0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9cea0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a9cea0

// @f4 0x142a9cef0
namespace f4m_142a9cef0 {
void FUN_142bd8430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cef0()
{
    FUN_142936bcc(FUN_142bd8430);
}
}   // namespace f4m_142a9cef0

// @f4 0x142a9cf00
namespace f4m_142a9cf00 {
void FUN_142bd8440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cf00()
{
    FUN_142936bcc(FUN_142bd8440);
}
}   // namespace f4m_142a9cf00

// @f4 0x142a9cf10
namespace f4m_142a9cf10 {
void FUN_142bd8450();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cf10()
{
    FUN_142936bcc(FUN_142bd8450);
}
}   // namespace f4m_142a9cf10

// @f4 0x142a9cf20
namespace f4m_142a9cf20 {
void FUN_142bd8460();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cf20()
{
    FUN_142936bcc(FUN_142bd8460);
}
}   // namespace f4m_142a9cf20

// @f4 0x142a9cf30
namespace f4m_142a9cf30 {
void FUN_142bd8470();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cf30()
{
    FUN_142936bcc(FUN_142bd8470);
}
}   // namespace f4m_142a9cf30

// @f4 0x142a9cf40
namespace f4m_142a9cf40 {
void FUN_142bd8480();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cf40()
{
    FUN_142936bcc(FUN_142bd8480);
}
}   // namespace f4m_142a9cf40

// @f4 0x142a9cf50
namespace f4m_142a9cf50 {
void FUN_142bd8490();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cf50()
{
    FUN_142936bcc(FUN_142bd8490);
}
}   // namespace f4m_142a9cf50

// @f4 0x142a9cf60
namespace f4m_142a9cf60 {
void FUN_142bd84a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9cf60()
{
    FUN_142936bcc(FUN_142bd84a0);
}
}   // namespace f4m_142a9cf60

// @f4 0x142a9cf70
namespace f4m_142a9cf70 {
extern float DAT_145a735d8;
extern float DAT_142c494e8;
extern float DAT_145a735e4;

void FUN_142a9cf70()
{
	DAT_145a735e4 = DAT_142c494e8 * DAT_145a735d8;
}
}   // namespace f4m_142a9cf70

// @f4 0x142a9cf90
namespace f4m_142a9cf90 {
extern float DAT_143789b3c;
extern float DAT_145a735d8;

void FUN_142a9cf90()
{
    DAT_145a735d8 = DAT_143789b3c;
}
}   // namespace f4m_142a9cf90

// @f4 0x142a9cfb0
namespace f4m_142a9cfb0 {
extern unsigned char DAT_145a735d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9cfb0()
{
	FUN_1414a5bf0(DAT_145a735d0, 0);
}
}   // namespace f4m_142a9cfb0

// @f4 0x142a9cfc0
namespace f4m_142a9cfc0 {
void DAT_142bd84b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143789d18 is statically initialised with the `anonymous namespace'::PlayerIDUpdater vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerIDUpdater object.
int RegisterExitDestructor_PlayerIDUpdater()
{
    return FUN_142936bcc(DAT_142bd84b0);
}
}   // namespace f4m_142a9cfc0
