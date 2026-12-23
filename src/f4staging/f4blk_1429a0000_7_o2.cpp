// src/f4staging/f4blk_1429a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a7680
namespace f4m_1429a7680 {
extern "C" float DAT_1458d06e4;
extern "C" float DAT_1458d0740;
extern "C" float DAT_1458d0744;
extern "C" float DAT_1458d0748;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a7680()
{
    float v = DAT_1458d06e4;
    DAT_1458d0740 = v;
    DAT_1458d0744 = v;
    DAT_1458d0748 = v;
}
}   // namespace f4m_1429a7680

// @f4 0x1429a76b0
namespace f4m_1429a76b0 {
extern "C" float DAT_1436d2988;
extern "C" float DAT_1458d0730;
extern "C" float DAT_1458d0734;
extern "C" float DAT_1458d0738;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a76b0()
{
    float v = DAT_1436d2988;
    DAT_1458d0730 = v;
    DAT_1458d0734 = v;
    DAT_1458d0738 = v;
}
}   // namespace f4m_1429a76b0

// @f4 0x1429a76e0
namespace f4m_1429a76e0 {
void DAT_142b55190();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a76e0()
{
    return FUN_142936bcc(DAT_142b55190);
}
}   // namespace f4m_1429a76e0

// @f4 0x1429a76f0
namespace f4m_1429a76f0 {
void DAT_142b551a0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a76f0()
{
    return FUN_142936bcc(DAT_142b551a0);
}
}   // namespace f4m_1429a76f0

// @f4 0x1429a7700
namespace f4m_1429a7700 {
extern unsigned char DAT_1458d0798[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a7700()
{
	FUN_1414a5bf0(DAT_1458d0798, 0);
}
}   // namespace f4m_1429a7700

// @f4 0x1429a7710
namespace f4m_1429a7710 {
extern unsigned char DAT_1438cd038[];
void FUN_142b551b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a7710() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b551b0);
}
}   // namespace f4m_1429a7710

// @f4 0x1429a7740
namespace f4m_1429a7740 {
extern uint8_t DAT_142b55210;
void* FUN_142936bcc(void*);

void* FUN_1429a7740(void) {
    return FUN_142936bcc(&DAT_142b55210);
}
}   // namespace f4m_1429a7740

// @f4 0x1429a7750
namespace f4m_1429a7750 {
extern uint8_t DAT_142b55220;
void* FUN_142936bcc(void*);

void* FUN_1429a7750(void) {
    return FUN_142936bcc(&DAT_142b55220);
}
}   // namespace f4m_1429a7750

// @f4 0x1429a7760
namespace f4m_1429a7760 {
extern unsigned char DAT_1458d07a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a7760()
{
	FUN_1414a5bf0(DAT_1458d07a0, 0);
}
}   // namespace f4m_1429a7760

// @f4 0x1429a7770
namespace f4m_1429a7770 {
extern unsigned char DAT_1438cd038[];
void FUN_142b55230();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a7770() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b55230);
}
}   // namespace f4m_1429a7770

// @f4 0x1429a77a0
namespace f4m_1429a77a0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a77a0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a77a0

// @f4 0x1429a77b0
namespace f4m_1429a77b0 {
extern uint8_t DAT_142b55290;
void* FUN_142936bcc(void*);

void* FUN_1429a77b0(void) {
    return FUN_142936bcc(&DAT_142b55290);
}
}   // namespace f4m_1429a77b0

// @f4 0x1429a77c0
namespace f4m_1429a77c0 {
extern uint8_t DAT_142b552a0;
void* FUN_142936bcc(void*);

void* FUN_1429a77c0(void) {
    return FUN_142936bcc(&DAT_142b552a0);
}
}   // namespace f4m_1429a77c0

// @f4 0x1429a77d0
namespace f4m_1429a77d0 {
extern uint8_t DAT_142b552b0;
void* FUN_142936bcc(void*);

void* FUN_1429a77d0(void) {
    return FUN_142936bcc(&DAT_142b552b0);
}
}   // namespace f4m_1429a77d0

// @f4 0x1429a77e0
namespace f4m_1429a77e0 {
extern uint8_t DAT_142b552c0;
void* FUN_142936bcc(void*);

void* FUN_1429a77e0(void) {
    return FUN_142936bcc(&DAT_142b552c0);
}
}   // namespace f4m_1429a77e0

// @f4 0x1429a77f0
namespace f4m_1429a77f0 {
extern uint8_t DAT_142b552d0;
void* FUN_142936bcc(void*);

void* FUN_1429a77f0(void) {
    return FUN_142936bcc(&DAT_142b552d0);
}
}   // namespace f4m_1429a77f0

// @f4 0x1429a7800
namespace f4m_1429a7800 {
extern unsigned char DAT_1458d07a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a7800()
{
	FUN_1414a5bf0(DAT_1458d07a8, 0);
}
}   // namespace f4m_1429a7800

// @f4 0x1429a78b0
namespace f4m_1429a78b0 {
// The global 3x4 matrix, stored as three four-component rows.
struct Vec4 {
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0c
};

extern Vec4 DAT_1458d0810;

// Resets the global 3x4 matrix to identity.
// src: reasoned name
void FUN_1429a78b0()
{
    float* m = (float*)&DAT_1458d0810;
    for (int i = 0; i < 12; ++i)
        m[i] = 0.0f;
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
}
}   // namespace f4m_1429a78b0

// @f4 0x1429a7900
namespace f4m_1429a7900 {
extern uint8_t DAT_142b55380;
void* FUN_142936bcc(void*);

void* FUN_1429a7900(void) {
    return FUN_142936bcc(&DAT_142b55380);
}
}   // namespace f4m_1429a7900

// @f4 0x1429a7910
namespace f4m_1429a7910 {
extern uint8_t DAT_142b55390;
void* FUN_142936bcc(void*);

void* FUN_1429a7910(void) {
    return FUN_142936bcc(&DAT_142b55390);
}
}   // namespace f4m_1429a7910

// @f4 0x1429a7920
namespace f4m_1429a7920 {
extern uint8_t DAT_142b553a0;
void* FUN_142936bcc(void*);

void* FUN_1429a7920(void) {
    return FUN_142936bcc(&DAT_142b553a0);
}
}   // namespace f4m_1429a7920

// @f4 0x1429a7930
namespace f4m_1429a7930 {
extern uint8_t DAT_142b553b0;
void* FUN_142936bcc(void*);

void* FUN_1429a7930(void) {
    return FUN_142936bcc(&DAT_142b553b0);
}
}   // namespace f4m_1429a7930

// @f4 0x1429a7940
namespace f4m_1429a7940 {
extern uint8_t DAT_142b553c0;
void* FUN_142936bcc(void*);

void* FUN_1429a7940(void) {
    return FUN_142936bcc(&DAT_142b553c0);
}
}   // namespace f4m_1429a7940

// @f4 0x1429a7950
namespace f4m_1429a7950 {
extern uint8_t DAT_142b553d0;
void* FUN_142936bcc(void*);

void* FUN_1429a7950(void) {
    return FUN_142936bcc(&DAT_142b553d0);
}
}   // namespace f4m_1429a7950

// @f4 0x1429a7960
namespace f4m_1429a7960 {
extern uint8_t DAT_142b553e0;
void* FUN_142936bcc(void*);

void* FUN_1429a7960(void) {
    return FUN_142936bcc(&DAT_142b553e0);
}
}   // namespace f4m_1429a7960

// @f4 0x1429a7970
namespace f4m_1429a7970 {
extern uint8_t DAT_142b553f0;
void* FUN_142936bcc(void*);

void* FUN_1429a7970(void) {
    return FUN_142936bcc(&DAT_142b553f0);
}
}   // namespace f4m_1429a7970

// @f4 0x1429a7980
namespace f4m_1429a7980 {
extern uint8_t DAT_142b55400;
void* FUN_142936bcc(void*);

void* FUN_1429a7980(void) {
    return FUN_142936bcc(&DAT_142b55400);
}
}   // namespace f4m_1429a7980

// @f4 0x1429a7990
namespace f4m_1429a7990 {
extern uint8_t DAT_142b55410;
void* FUN_142936bcc(void*);

void* FUN_1429a7990(void) {
    return FUN_142936bcc(&DAT_142b55410);
}
}   // namespace f4m_1429a7990

// @f4 0x1429a79a0
namespace f4m_1429a79a0 {
extern uint8_t DAT_142b55420;
void* FUN_142936bcc(void*);

void* FUN_1429a79a0(void) {
    return FUN_142936bcc(&DAT_142b55420);
}
}   // namespace f4m_1429a79a0

// @f4 0x1429a79b0
namespace f4m_1429a79b0 {
extern float DAT_1458d07b4;
extern float DAT_1458d07c8;

// Derives one global setting from another at startup.
void FUN_1429a79b0()
{
    DAT_1458d07c8 = DAT_1458d07b4 * 15.0f;
}
}   // namespace f4m_1429a79b0

// @f4 0x1429a79d0
namespace f4m_1429a79d0 {
extern float DAT_1436d4018;
extern float DAT_1458d07b4;

void FUN_1429a79d0()
{
    DAT_1458d07b4 = DAT_1436d4018;
}
}   // namespace f4m_1429a79d0

// @f4 0x1429a79f0
namespace f4m_1429a79f0 {
extern unsigned char DAT_1458d07b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a79f0()
{
	FUN_1414a5bf0(DAT_1458d07b8, 0);
}
}   // namespace f4m_1429a79f0

// @f4 0x1429a7a00
namespace f4m_1429a7a00 {
extern float DAT_1436d4054;
extern float DAT_1458d07d0;

// Derives one global setting from another at startup.
void FUN_1429a7a00()
{
    DAT_1458d07d0 = 1.0f / DAT_1436d4054;
}
}   // namespace f4m_1429a7a00

// @f4 0x1429a7b00
namespace f4m_1429a7b00 {
extern float DAT_1458d07c8;
extern float DAT_1458d07cc;

void FUN_1429a7b00()
{
    DAT_1458d07cc = DAT_1458d07c8;
}
}   // namespace f4m_1429a7b00

// @f4 0x1429a7b20
namespace f4m_1429a7b20 {
extern float DAT_1458d07c8;
extern float DAT_1458d07d4;

void FUN_1429a7b20()
{
    DAT_1458d07d4 = DAT_1458d07c8;
}
}   // namespace f4m_1429a7b20

// @f4 0x1429a7b40
namespace f4m_1429a7b40 {
extern float DAT_1458d07b4;
extern float DAT_1458d07c0;

void FUN_1429a7b40()
{
    DAT_1458d07c0 = DAT_1458d07b4;
}
}   // namespace f4m_1429a7b40

// @f4 0x1429a7b60
namespace f4m_1429a7b60 {
extern float DAT_1458d07b4;
extern float DAT_1458d07c4;

void FUN_1429a7b60()
{
    DAT_1458d07c4 = DAT_1458d07b4;
}
}   // namespace f4m_1429a7b60

// @f4 0x1429a7b80
namespace f4m_1429a7b80 {
extern "C" float DAT_1458d07d0;
extern "C" float DAT_1458d07f0;
extern "C" float DAT_1458d07f4;
extern "C" float DAT_1458d07f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a7b80()
{
    float v = DAT_1458d07d0;
    DAT_1458d07f0 = v;
    DAT_1458d07f4 = v;
    DAT_1458d07f8 = v;
}
}   // namespace f4m_1429a7b80

// @f4 0x1429a7bb0
namespace f4m_1429a7bb0 {
extern "C" float DAT_1436d4054;
extern "C" float DAT_1458d07e0;
extern "C" float DAT_1458d07e4;
extern "C" float DAT_1458d07e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a7bb0()
{
    float v = DAT_1436d4054;
    DAT_1458d07e0 = v;
    DAT_1458d07e4 = v;
    DAT_1458d07e8 = v;
}
}   // namespace f4m_1429a7bb0

// @f4 0x1429a7be0
namespace f4m_1429a7be0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b554c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a7be0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b554c0);
}
}   // namespace f4m_1429a7be0

// @f4 0x1429a7c10
namespace f4m_1429a7c10 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a7c10(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a7c10

// @f4 0x1429a7c20
namespace f4m_1429a7c20 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429a7c20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429a7c20

// @f4 0x1429a7c70
namespace f4m_1429a7c70 {
extern uint8_t DAT_142b55520;
void* FUN_142936bcc(void*);

void* FUN_1429a7c70(void) {
    return FUN_142936bcc(&DAT_142b55520);
}
}   // namespace f4m_1429a7c70

// @f4 0x1429a7c80
namespace f4m_1429a7c80 {
extern uint8_t DAT_142b55530;
void* FUN_142936bcc(void*);

void* FUN_1429a7c80(void) {
    return FUN_142936bcc(&DAT_142b55530);
}
}   // namespace f4m_1429a7c80

// @f4 0x1429a7c90
namespace f4m_1429a7c90 {
extern uint8_t DAT_142b55540;
void* FUN_142936bcc(void*);

void* FUN_1429a7c90(void) {
    return FUN_142936bcc(&DAT_142b55540);
}
}   // namespace f4m_1429a7c90

// @f4 0x1429a7ca0
namespace f4m_1429a7ca0 {
extern uint8_t DAT_142b55550;
void* FUN_142936bcc(void*);

void* FUN_1429a7ca0(void) {
    return FUN_142936bcc(&DAT_142b55550);
}
}   // namespace f4m_1429a7ca0

// @f4 0x1429a7cb0
namespace f4m_1429a7cb0 {
extern uint8_t DAT_142b55560;
void* FUN_142936bcc(void*);

void* FUN_1429a7cb0(void) {
    return FUN_142936bcc(&DAT_142b55560);
}
}   // namespace f4m_1429a7cb0

// @f4 0x1429a7cc0
namespace f4m_1429a7cc0 {
extern uint8_t DAT_142b55570;
void* FUN_142936bcc(void*);

void* FUN_1429a7cc0(void) {
    return FUN_142936bcc(&DAT_142b55570);
}
}   // namespace f4m_1429a7cc0

// @f4 0x1429a7cd0
namespace f4m_1429a7cd0 {
extern uint8_t DAT_142b55580;
void* FUN_142936bcc(void*);

void* FUN_1429a7cd0(void) {
    return FUN_142936bcc(&DAT_142b55580);
}
}   // namespace f4m_1429a7cd0

// @f4 0x1429a7ce0
namespace f4m_1429a7ce0 {
extern uint8_t DAT_142b55590;
void* FUN_142936bcc(void*);

void* FUN_1429a7ce0(void) {
    return FUN_142936bcc(&DAT_142b55590);
}
}   // namespace f4m_1429a7ce0

// @f4 0x1429a7cf0
namespace f4m_1429a7cf0 {
extern uint8_t DAT_142b555a0;
void* FUN_142936bcc(void*);

void* FUN_1429a7cf0(void) {
    return FUN_142936bcc(&DAT_142b555a0);
}
}   // namespace f4m_1429a7cf0

// @f4 0x1429a7d00
namespace f4m_1429a7d00 {
extern uint8_t DAT_142b555b0;
void* FUN_142936bcc(void*);

void* FUN_1429a7d00(void) {
    return FUN_142936bcc(&DAT_142b555b0);
}
}   // namespace f4m_1429a7d00

// @f4 0x1429a7d10
namespace f4m_1429a7d10 {
extern uint8_t DAT_142b555c0;
void* FUN_142936bcc(void*);

void* FUN_1429a7d10(void) {
    return FUN_142936bcc(&DAT_142b555c0);
}
}   // namespace f4m_1429a7d10

// @f4 0x1429a7d20
namespace f4m_1429a7d20 {
extern uint8_t DAT_142b555d0;
void* FUN_142936bcc(void*);

void* FUN_1429a7d20(void) {
    return FUN_142936bcc(&DAT_142b555d0);
}
}   // namespace f4m_1429a7d20

// @f4 0x1429a7d30
namespace f4m_1429a7d30 {
extern uint8_t DAT_142b555e0;
void* FUN_142936bcc(void*);

void* FUN_1429a7d30(void) {
    return FUN_142936bcc(&DAT_142b555e0);
}
}   // namespace f4m_1429a7d30

// @f4 0x1429a7d40
namespace f4m_1429a7d40 {
extern uint8_t DAT_142b555f0;
void* FUN_142936bcc(void*);

void* FUN_1429a7d40(void) {
    return FUN_142936bcc(&DAT_142b555f0);
}
}   // namespace f4m_1429a7d40

// @f4 0x1429a7d50
namespace f4m_1429a7d50 {
extern uint8_t DAT_142b55600;
void* FUN_142936bcc(void*);

void* FUN_1429a7d50(void) {
    return FUN_142936bcc(&DAT_142b55600);
}
}   // namespace f4m_1429a7d50

// @f4 0x1429a7d60
namespace f4m_1429a7d60 {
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
extern Setting DAT_1436d47f0;   // INISetting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b55610();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad" (the key of the setting at DAT_1436d47f0)
void InitINISetting_bSelectivePurgeUnusedOnFastTravel_BackgroundLoad()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d47f0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b55610);
}
}   // namespace f4m_1429a7d60

// @f4 0x1429a7dc0
namespace f4m_1429a7dc0 {
extern float DAT_1458d08d4;
extern float DAT_1458d08e0;

// Derives one global setting from another at startup.
void FUN_1429a7dc0()
{
    DAT_1458d08e0 = DAT_1458d08d4 * 15.0f;
}
}   // namespace f4m_1429a7dc0

// @f4 0x1429a7de0
namespace f4m_1429a7de0 {
extern float DAT_1436d47ec;
extern float DAT_1458d08d4;

void FUN_1429a7de0()
{
    DAT_1458d08d4 = DAT_1436d47ec;
}
}   // namespace f4m_1429a7de0

// @f4 0x1429a7e00
namespace f4m_1429a7e00 {
extern unsigned char DAT_1458d08c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a7e00()
{
	FUN_1414a5bf0(DAT_1458d08c8, 0);
}
}   // namespace f4m_1429a7e00

// @f4 0x1429a7e10
namespace f4m_1429a7e10 {
extern unsigned char DAT_1458d0930[];
extern unsigned char DAT_1458d0940[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b55650();

void FUN_1429a7e10()
{
    FUN_141b10fd0(DAT_1458d0930);
    FUN_141b10d00(DAT_1458d0940);
    FUN_142936bcc(FUN_142b55650);
}
}   // namespace f4m_1429a7e10

// @f4 0x1429a7e40
namespace f4m_1429a7e40 {
extern unsigned char DAT_1458d0908[];
extern unsigned char DAT_1458d0918[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b556b0();

void FUN_1429a7e40()
{
    FUN_141b10fd0(DAT_1458d0908);
    FUN_141b10d00(DAT_1458d0918);
    FUN_142936bcc(FUN_142b556b0);
}
}   // namespace f4m_1429a7e40

// @f4 0x1429a7e70
namespace f4m_1429a7e70 {
extern unsigned char DAT_1458d08f0[];
extern unsigned char DAT_1458d0900[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b55710();

void FUN_1429a7e70()
{
    FUN_141b10fd0(DAT_1458d08f0);
    FUN_141b10d00(DAT_1458d0900);
    FUN_142936bcc(FUN_142b55710);
}
}   // namespace f4m_1429a7e70
