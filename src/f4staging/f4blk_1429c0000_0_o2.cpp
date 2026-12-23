// src/f4staging/f4blk_1429c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c0010
namespace f4m_1429c0010 {
extern "C" float DAT_1458e2a60;
extern "C" float DAT_1458e2a80;
extern "C" float DAT_1458e2a84;
extern "C" float DAT_1458e2a88;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0010()
{
    float v = DAT_1458e2a60;
    DAT_1458e2a80 = v;
    DAT_1458e2a84 = v;
    DAT_1458e2a88 = v;
}
}   // namespace f4m_1429c0010

// @f4 0x1429c0040
namespace f4m_1429c0040 {
extern "C" float DAT_1436e0294;
extern "C" float DAT_1458e2a70;
extern "C" float DAT_1458e2a74;
extern "C" float DAT_1458e2a78;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0040()
{
    float v = DAT_1436e0294;
    DAT_1458e2a70 = v;
    DAT_1458e2a74 = v;
    DAT_1458e2a78 = v;
}
}   // namespace f4m_1429c0040

// @f4 0x1429c0070
namespace f4m_1429c0070 {
extern unsigned char DAT_1438cd038[];
void FUN_142b62180();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c0070() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b62180);
}
}   // namespace f4m_1429c0070

// @f4 0x1429c00a0
namespace f4m_1429c00a0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c00a0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c00a0

// @f4 0x1429c00b0
namespace f4m_1429c00b0 {
extern uint8_t DAT_142b621e0;
void* FUN_142936bcc(void*);

void* FUN_1429c00b0(void) {
    return FUN_142936bcc(&DAT_142b621e0);
}
}   // namespace f4m_1429c00b0

// @f4 0x1429c00c0
namespace f4m_1429c00c0 {
extern uint8_t DAT_142b621f0;
void* FUN_142936bcc(void*);

void* FUN_1429c00c0(void) {
    return FUN_142936bcc(&DAT_142b621f0);
}
}   // namespace f4m_1429c00c0

// @f4 0x1429c00d0
namespace f4m_1429c00d0 {
extern uint8_t DAT_142b62200;
void* FUN_142936bcc(void*);

void* FUN_1429c00d0(void) {
    return FUN_142936bcc(&DAT_142b62200);
}
}   // namespace f4m_1429c00d0

// @f4 0x1429c00e0
namespace f4m_1429c00e0 {
extern uint8_t DAT_142b62210;
void* FUN_142936bcc(void*);

void* FUN_1429c00e0(void) {
    return FUN_142936bcc(&DAT_142b62210);
}
}   // namespace f4m_1429c00e0

// @f4 0x1429c00f0
namespace f4m_1429c00f0 {
extern float DAT_1458e2a9c;
extern float DAT_142c494e8;
extern float DAT_1458e2a98;

void FUN_1429c00f0()
{
	DAT_1458e2a98 = DAT_142c494e8 * DAT_1458e2a9c;
}
}   // namespace f4m_1429c00f0

// @f4 0x1429c0110
namespace f4m_1429c0110 {
extern float DAT_1436e02f8;
extern float DAT_1458e2a9c;

void FUN_1429c0110()
{
    DAT_1458e2a9c = DAT_1436e02f8;
}
}   // namespace f4m_1429c0110

// @f4 0x1429c0130
namespace f4m_1429c0130 {
extern unsigned char DAT_1458e2a90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c0130()
{
	FUN_1414a5bf0(DAT_1458e2a90, 0);
}
}   // namespace f4m_1429c0130

// @f4 0x1429c0140
namespace f4m_1429c0140 {
extern float DAT_1436e0334;
extern float DAT_1458e2ab0;

float FUN_1429c0140()
{
    DAT_1458e2ab0 = 1.0f / DAT_1436e0334;
    return 1.0f / DAT_1436e0334;
}
}   // namespace f4m_1429c0140

// @f4 0x1429c0160
namespace f4m_1429c0160 {
extern float DAT_1458e2a98;
extern float DAT_1458e2aac;

void FUN_1429c0160()
{
    DAT_1458e2aac = DAT_1458e2a98;
}
}   // namespace f4m_1429c0160

// @f4 0x1429c0180
namespace f4m_1429c0180 {
extern float DAT_1458e2a98;
extern float DAT_1458e2aa0;

void FUN_1429c0180()
{
    DAT_1458e2aa0 = DAT_1458e2a98;
}
}   // namespace f4m_1429c0180

// @f4 0x1429c01a0
namespace f4m_1429c01a0 {
extern float DAT_1458e2a9c;
extern float DAT_1458e2aa4;

void FUN_1429c01a0()
{
    DAT_1458e2aa4 = DAT_1458e2a9c;
}
}   // namespace f4m_1429c01a0

// @f4 0x1429c01c0
namespace f4m_1429c01c0 {
extern float DAT_1458e2a9c;
extern float DAT_1458e2aa8;

void FUN_1429c01c0()
{
    DAT_1458e2aa8 = DAT_1458e2a9c;
}
}   // namespace f4m_1429c01c0

// @f4 0x1429c01e0
namespace f4m_1429c01e0 {
extern "C" float DAT_1458e2ab0;
extern "C" float DAT_1458e2ad0;
extern "C" float DAT_1458e2ad4;
extern "C" float DAT_1458e2ad8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c01e0()
{
    float v = DAT_1458e2ab0;
    DAT_1458e2ad0 = v;
    DAT_1458e2ad4 = v;
    DAT_1458e2ad8 = v;
}
}   // namespace f4m_1429c01e0

// @f4 0x1429c0210
namespace f4m_1429c0210 {
extern "C" float DAT_1436e0334;
extern "C" float DAT_1458e2ac0;
extern "C" float DAT_1458e2ac4;
extern "C" float DAT_1458e2ac8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0210()
{
    float v = DAT_1436e0334;
    DAT_1458e2ac0 = v;
    DAT_1458e2ac4 = v;
    DAT_1458e2ac8 = v;
}
}   // namespace f4m_1429c0210

// @f4 0x1429c0240
namespace f4m_1429c0240 {
extern unsigned char DAT_1438cd038[];
void FUN_142b62220();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c0240() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b62220);
}
}   // namespace f4m_1429c0240

// @f4 0x1429c0270
namespace f4m_1429c0270 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c0270(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c0270

// @f4 0x1429c0280
namespace f4m_1429c0280 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c0280()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429c0280

// @f4 0x1429c02d0
namespace f4m_1429c02d0 {
extern uint8_t DAT_142b62280;
void* FUN_142936bcc(void*);

void* FUN_1429c02d0(void) {
    return FUN_142936bcc(&DAT_142b62280);
}
}   // namespace f4m_1429c02d0

// @f4 0x1429c02e0
namespace f4m_1429c02e0 {
extern uint8_t DAT_142b62290;
void* FUN_142936bcc(void*);

void* FUN_1429c02e0(void) {
    return FUN_142936bcc(&DAT_142b62290);
}
}   // namespace f4m_1429c02e0

// @f4 0x1429c02f0
namespace f4m_1429c02f0 {
extern uint8_t DAT_142b622a0;
void* FUN_142936bcc(void*);

void* FUN_1429c02f0(void) {
    return FUN_142936bcc(&DAT_142b622a0);
}
}   // namespace f4m_1429c02f0

// @f4 0x1429c0300
namespace f4m_1429c0300 {
extern uint8_t DAT_142b622b0;
void* FUN_142936bcc(void*);

void* FUN_1429c0300(void) {
    return FUN_142936bcc(&DAT_142b622b0);
}
}   // namespace f4m_1429c0300

// @f4 0x1429c0310
namespace f4m_1429c0310 {
extern float DAT_1458e2af4;
extern float DAT_142c494e8;
extern float DAT_1458e2af0;

void FUN_1429c0310()
{
	DAT_1458e2af0 = DAT_142c494e8 * DAT_1458e2af4;
}
}   // namespace f4m_1429c0310

// @f4 0x1429c0330
namespace f4m_1429c0330 {
extern float DAT_1436e0370;
extern float DAT_1458e2af4;

void FUN_1429c0330()
{
    DAT_1458e2af4 = DAT_1436e0370;
}
}   // namespace f4m_1429c0330

// @f4 0x1429c0350
namespace f4m_1429c0350 {
extern unsigned char DAT_1458e2ae8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c0350()
{
	FUN_1414a5bf0(DAT_1458e2ae8, 0);
}
}   // namespace f4m_1429c0350

// @f4 0x1429c0360
namespace f4m_1429c0360 {
extern float DAT_1436e03ac;
extern float DAT_1458e2b08;

float FUN_1429c0360()
{
    DAT_1458e2b08 = 1.0f / DAT_1436e03ac;
    return 1.0f / DAT_1436e03ac;
}
}   // namespace f4m_1429c0360

// @f4 0x1429c0380
namespace f4m_1429c0380 {
extern float DAT_1458e2af0;
extern float DAT_1458e2b04;

void FUN_1429c0380()
{
    DAT_1458e2b04 = DAT_1458e2af0;
}
}   // namespace f4m_1429c0380

// @f4 0x1429c03a0
namespace f4m_1429c03a0 {
extern float DAT_1458e2af0;
extern float DAT_1458e2af8;

void FUN_1429c03a0()
{
    DAT_1458e2af8 = DAT_1458e2af0;
}
}   // namespace f4m_1429c03a0

// @f4 0x1429c03c0
namespace f4m_1429c03c0 {
extern float DAT_1458e2af4;
extern float DAT_1458e2afc;

void FUN_1429c03c0()
{
    DAT_1458e2afc = DAT_1458e2af4;
}
}   // namespace f4m_1429c03c0

// @f4 0x1429c03e0
namespace f4m_1429c03e0 {
extern float DAT_1458e2af4;
extern float DAT_1458e2b00;

void FUN_1429c03e0()
{
    DAT_1458e2b00 = DAT_1458e2af4;
}
}   // namespace f4m_1429c03e0

// @f4 0x1429c0400
namespace f4m_1429c0400 {
extern "C" float DAT_1458e2b08;
extern "C" float DAT_1458e2b20;
extern "C" float DAT_1458e2b24;
extern "C" float DAT_1458e2b28;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0400()
{
    float v = DAT_1458e2b08;
    DAT_1458e2b20 = v;
    DAT_1458e2b24 = v;
    DAT_1458e2b28 = v;
}
}   // namespace f4m_1429c0400

// @f4 0x1429c0430
namespace f4m_1429c0430 {
extern "C" float DAT_1436e03ac;
extern "C" float DAT_1458e2b10;
extern "C" float DAT_1458e2b14;
extern "C" float DAT_1458e2b18;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0430()
{
    float v = DAT_1436e03ac;
    DAT_1458e2b10 = v;
    DAT_1458e2b14 = v;
    DAT_1458e2b18 = v;
}
}   // namespace f4m_1429c0430

// @f4 0x1429c0460
namespace f4m_1429c0460 {
extern unsigned char DAT_1438cd038[];
void FUN_142b622c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c0460() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b622c0);
}
}   // namespace f4m_1429c0460

// @f4 0x1429c0490
namespace f4m_1429c0490 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c0490(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c0490

// @f4 0x1429c04a0
namespace f4m_1429c04a0 {
extern uint8_t DAT_142b62320;
void* FUN_142936bcc(void*);

void* FUN_1429c04a0(void) {
    return FUN_142936bcc(&DAT_142b62320);
}
}   // namespace f4m_1429c04a0

// @f4 0x1429c04b0
namespace f4m_1429c04b0 {
extern uint8_t DAT_142b62330;
void* FUN_142936bcc(void*);

void* FUN_1429c04b0(void) {
    return FUN_142936bcc(&DAT_142b62330);
}
}   // namespace f4m_1429c04b0

// @f4 0x1429c04c0
namespace f4m_1429c04c0 {
extern uint8_t DAT_142b62340;
void* FUN_142936bcc(void*);

void* FUN_1429c04c0(void) {
    return FUN_142936bcc(&DAT_142b62340);
}
}   // namespace f4m_1429c04c0

// @f4 0x1429c04d0
namespace f4m_1429c04d0 {
extern uint8_t DAT_142b62350;
void* FUN_142936bcc(void*);

void* FUN_1429c04d0(void) {
    return FUN_142936bcc(&DAT_142b62350);
}
}   // namespace f4m_1429c04d0

// @f4 0x1429c04e0
namespace f4m_1429c04e0 {
extern float DAT_1458e2b4c;
extern float DAT_142c494e8;
extern float DAT_1458e2b48;

void FUN_1429c04e0()
{
	DAT_1458e2b48 = DAT_142c494e8 * DAT_1458e2b4c;
}
}   // namespace f4m_1429c04e0

// @f4 0x1429c0500
namespace f4m_1429c0500 {
extern float DAT_1436e03e8;
extern float DAT_1458e2b4c;

void FUN_1429c0500()
{
    DAT_1458e2b4c = DAT_1436e03e8;
}
}   // namespace f4m_1429c0500

// @f4 0x1429c0520
namespace f4m_1429c0520 {
extern unsigned char DAT_1458e2b40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c0520()
{
	FUN_1414a5bf0(DAT_1458e2b40, 0);
}
}   // namespace f4m_1429c0520

// @f4 0x1429c0530
namespace f4m_1429c0530 {
extern float DAT_1436e0424;
extern float DAT_1458e2b60;

float FUN_1429c0530()
{
    DAT_1458e2b60 = 1.0f / DAT_1436e0424;
    return 1.0f / DAT_1436e0424;
}
}   // namespace f4m_1429c0530

// @f4 0x1429c0550
namespace f4m_1429c0550 {
extern float DAT_1458e2b48;
extern float DAT_1458e2b5c;

void FUN_1429c0550()
{
    DAT_1458e2b5c = DAT_1458e2b48;
}
}   // namespace f4m_1429c0550

// @f4 0x1429c0570
namespace f4m_1429c0570 {
extern float DAT_1458e2b48;
extern float DAT_1458e2b50;

void FUN_1429c0570()
{
    DAT_1458e2b50 = DAT_1458e2b48;
}
}   // namespace f4m_1429c0570

// @f4 0x1429c0590
namespace f4m_1429c0590 {
extern float DAT_1458e2b4c;
extern float DAT_1458e2b54;

void FUN_1429c0590()
{
    DAT_1458e2b54 = DAT_1458e2b4c;
}
}   // namespace f4m_1429c0590

// @f4 0x1429c05b0
namespace f4m_1429c05b0 {
extern float DAT_1458e2b4c;
extern float DAT_1458e2b58;

void FUN_1429c05b0()
{
    DAT_1458e2b58 = DAT_1458e2b4c;
}
}   // namespace f4m_1429c05b0

// @f4 0x1429c05d0
namespace f4m_1429c05d0 {
extern "C" float DAT_1458e2b60;
extern "C" float DAT_1458e2b80;
extern "C" float DAT_1458e2b84;
extern "C" float DAT_1458e2b88;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c05d0()
{
    float v = DAT_1458e2b60;
    DAT_1458e2b80 = v;
    DAT_1458e2b84 = v;
    DAT_1458e2b88 = v;
}
}   // namespace f4m_1429c05d0

// @f4 0x1429c0600
namespace f4m_1429c0600 {
extern "C" float DAT_1436e0424;
extern "C" float DAT_1458e2b70;
extern "C" float DAT_1458e2b74;
extern "C" float DAT_1458e2b78;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0600()
{
    float v = DAT_1436e0424;
    DAT_1458e2b70 = v;
    DAT_1458e2b74 = v;
    DAT_1458e2b78 = v;
}
}   // namespace f4m_1429c0600

// @f4 0x1429c0630
namespace f4m_1429c0630 {
extern unsigned char DAT_1438cd038[];
void FUN_142b62360();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c0630() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b62360);
}
}   // namespace f4m_1429c0630

// @f4 0x1429c0660
namespace f4m_1429c0660 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c0660(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c0660

// @f4 0x1429c0670
namespace f4m_1429c0670 {
extern uint8_t DAT_142b623c0;
void* FUN_142936bcc(void*);

void* FUN_1429c0670(void) {
    return FUN_142936bcc(&DAT_142b623c0);
}
}   // namespace f4m_1429c0670

// @f4 0x1429c0680
namespace f4m_1429c0680 {
extern uint8_t DAT_142b623d0;
void* FUN_142936bcc(void*);

void* FUN_1429c0680(void) {
    return FUN_142936bcc(&DAT_142b623d0);
}
}   // namespace f4m_1429c0680

// @f4 0x1429c0690
namespace f4m_1429c0690 {
extern uint8_t DAT_142b623e0;
void* FUN_142936bcc(void*);

void* FUN_1429c0690(void) {
    return FUN_142936bcc(&DAT_142b623e0);
}
}   // namespace f4m_1429c0690

// @f4 0x1429c06a0
namespace f4m_1429c06a0 {
extern float DAT_1458e2b98;
extern float DAT_142c494e8;
extern float DAT_1458e2ba4;

void FUN_1429c06a0()
{
	DAT_1458e2ba4 = DAT_142c494e8 * DAT_1458e2b98;
}
}   // namespace f4m_1429c06a0

// @f4 0x1429c06c0
namespace f4m_1429c06c0 {
extern float DAT_1436e0458;
extern float DAT_1458e2b98;

void FUN_1429c06c0()
{
    DAT_1458e2b98 = DAT_1436e0458;
}
}   // namespace f4m_1429c06c0

// @f4 0x1429c06e0
namespace f4m_1429c06e0 {
extern unsigned char DAT_1458e2b90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c06e0()
{
	FUN_1414a5bf0(DAT_1458e2b90, 0);
}
}   // namespace f4m_1429c06e0

// @f4 0x1429c06f0
namespace f4m_1429c06f0 {
extern float DAT_1436e048c;
extern float DAT_1458e2bac;

float FUN_1429c06f0()
{
    DAT_1458e2bac = 1.0f / DAT_1436e048c;
    return 1.0f / DAT_1436e048c;
}
}   // namespace f4m_1429c06f0

// @f4 0x1429c0710
namespace f4m_1429c0710 {
extern float DAT_1458e2ba4;
extern float DAT_1458e2ba8;

void FUN_1429c0710()
{
    DAT_1458e2ba8 = DAT_1458e2ba4;
}
}   // namespace f4m_1429c0710

// @f4 0x1429c0730
namespace f4m_1429c0730 {
extern float DAT_1458e2b98;
extern float DAT_1458e2b9c;

void FUN_1429c0730()
{
    DAT_1458e2b9c = DAT_1458e2b98;
}
}   // namespace f4m_1429c0730

// @f4 0x1429c0750
namespace f4m_1429c0750 {
extern float DAT_1458e2b98;
extern float DAT_1458e2ba0;

void FUN_1429c0750()
{
    DAT_1458e2ba0 = DAT_1458e2b98;
}
}   // namespace f4m_1429c0750

// @f4 0x1429c0770
namespace f4m_1429c0770 {
extern "C" float DAT_1458e2bac;
extern "C" float DAT_1458e2bc0;
extern "C" float DAT_1458e2bc4;
extern "C" float DAT_1458e2bc8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0770()
{
    float v = DAT_1458e2bac;
    DAT_1458e2bc0 = v;
    DAT_1458e2bc4 = v;
    DAT_1458e2bc8 = v;
}
}   // namespace f4m_1429c0770

// @f4 0x1429c07a0
namespace f4m_1429c07a0 {
extern "C" float DAT_1436e048c;
extern "C" float DAT_1458e2bb0;
extern "C" float DAT_1458e2bb4;
extern "C" float DAT_1458e2bb8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c07a0()
{
    float v = DAT_1436e048c;
    DAT_1458e2bb0 = v;
    DAT_1458e2bb4 = v;
    DAT_1458e2bb8 = v;
}
}   // namespace f4m_1429c07a0

// @f4 0x1429c07d0
namespace f4m_1429c07d0 {
extern void* DAT_1436e0540;
extern void* DAT_142c6c188[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62400();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c07d0()
{
	FUN_140151bd0(0x95, &DAT_1436e0540);
	DAT_1436e0540 = DAT_142c6c188;
	FUN_142936bcc(FUN_142b62400);
}
}   // namespace f4m_1429c07d0

// @f4 0x1429c0800
namespace f4m_1429c0800 {
extern uint32_t DAT_1458e2cd0;
extern void* DAT_1458e2cd8;
extern char DAT_142c6c358;
extern char DAT_142c6c378;
extern char DAT_142b62440;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void FUN_141b10470(uint32_t* id, const char* name, int flag_a, int flag_b);
void* FUN_1402ccd30();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flag);
bool FUN_1402cbc20(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void FUN_1402ccea0(Registry* registry);
int FUN_142936bcc(void* function);

// Registers a creator with the factory manager during static initialisation.
int FUN_1429c0800() {
    if (DAT_1458e2cd0 == 0) {
        FUN_141b10470(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1458e2cd0;
        DAT_1458e2cd8 = &DAT_142c6c358;
        void* factory = &DAT_1458e2cd8;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(FUN_1402ccd30()) + 8);
        uint32_t key;
        FUN_141b107a0(&key, id, 0);
        uint32_t hash = key;
        while (!FUN_1402cbc20(registry, registry->table, hash, &id, &factory, &result)) {
            FUN_1402ccea0(registry);
        }
    }
    DAT_1458e2cd8 = &DAT_142c6c378;
    return FUN_142936bcc(&DAT_142b62440);
}
}   // namespace f4m_1429c0800

// @f4 0x1429c0970
namespace f4m_1429c0970 {
extern unsigned char DAT_1458e2e00[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_1402cd8b0();

void FUN_1429c0970()
{
    FUN_140151e10(DAT_1458e2e00, 8, FUN_1402cd8b0);
}
}   // namespace f4m_1429c0970

// @f4 0x1429c0990
namespace f4m_1429c0990 {
extern float DAT_1458e2de8;
extern float DAT_142c494e8;
extern float DAT_1458e2df4;

void FUN_1429c0990()
{
	DAT_1458e2df4 = DAT_142c494e8 * DAT_1458e2de8;
}
}   // namespace f4m_1429c0990

// @f4 0x1429c09b0
namespace f4m_1429c09b0 {
extern float DAT_1436e0918;
extern float DAT_1458e2de8;

void FUN_1429c09b0()
{
    DAT_1458e2de8 = DAT_1436e0918;
}
}   // namespace f4m_1429c09b0

// @f4 0x1429c09d0
namespace f4m_1429c09d0 {
extern unsigned char DAT_1458e2de0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c09d0()
{
	FUN_1414a5bf0(DAT_1458e2de0, 0);
}
}   // namespace f4m_1429c09d0

// @f4 0x1429c09e0
namespace f4m_1429c09e0 {
extern float DAT_1436e094c;
extern float DAT_1458e2dfc;

float FUN_1429c09e0()
{
    DAT_1458e2dfc = 1.0f / DAT_1436e094c;
    return 1.0f / DAT_1436e094c;
}
}   // namespace f4m_1429c09e0

// @f4 0x1429c0a00
namespace f4m_1429c0a00 {
extern float DAT_1458e2df4;
extern float DAT_1458e2df8;

void FUN_1429c0a00()
{
    DAT_1458e2df8 = DAT_1458e2df4;
}
}   // namespace f4m_1429c0a00

// @f4 0x1429c0a20
namespace f4m_1429c0a20 {
extern float DAT_1458e2de8;
extern float DAT_1458e2dec;

void FUN_1429c0a20()
{
    DAT_1458e2dec = DAT_1458e2de8;
}
}   // namespace f4m_1429c0a20

// @f4 0x1429c0a40
namespace f4m_1429c0a40 {
extern float DAT_1458e2de8;
extern float DAT_1458e2df0;

void FUN_1429c0a40()
{
    DAT_1458e2df0 = DAT_1458e2de8;
}
}   // namespace f4m_1429c0a40

// @f4 0x1429c0a60
namespace f4m_1429c0a60 {
extern void* DAT_1436e0950;
extern void* DAT_142c6c938[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b624e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0a60()
{
	FUN_140151bd0(8, &DAT_1436e0950);
	DAT_1436e0950 = DAT_142c6c938;
	FUN_142936bcc(FUN_142b624e0);
}
}   // namespace f4m_1429c0a60

// @f4 0x1429c0a90
namespace f4m_1429c0a90 {
extern "C" float DAT_1458e2dfc;
extern "C" float DAT_1458e2e20;
extern "C" float DAT_1458e2e24;
extern "C" float DAT_1458e2e28;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0a90()
{
    float v = DAT_1458e2dfc;
    DAT_1458e2e20 = v;
    DAT_1458e2e24 = v;
    DAT_1458e2e28 = v;
}
}   // namespace f4m_1429c0a90

// @f4 0x1429c0ac0
namespace f4m_1429c0ac0 {
extern "C" float DAT_1436e094c;
extern "C" float DAT_1458e2e10;
extern "C" float DAT_1458e2e14;
extern "C" float DAT_1458e2e18;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c0ac0()
{
    float v = DAT_1436e094c;
    DAT_1458e2e10 = v;
    DAT_1458e2e14 = v;
    DAT_1458e2e18 = v;
}
}   // namespace f4m_1429c0ac0

// @f4 0x1429c0af0
namespace f4m_1429c0af0 {
extern uint32_t DAT_1458e2e30;
extern void* DAT_1458e2e38;
extern char DAT_142c6ca18;
extern char DAT_142c6ca38;
extern char DAT_142b62510;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void FUN_141b10470(uint32_t* id, const char* name, int flag_a, int flag_b);
void* FUN_1402ccd30();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flag);
bool FUN_1402cbc20(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void FUN_1402ccea0(Registry* registry);
int FUN_142936bcc(void* function);

// Registers a creator with the factory manager during static initialisation.
int FUN_1429c0af0() {
    if (DAT_1458e2e30 == 0) {
        FUN_141b10470(&DAT_1458e2e30, "BGSCompoundSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1458e2e30;
        DAT_1458e2e38 = &DAT_142c6ca18;
        void* factory = &DAT_1458e2e38;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(FUN_1402ccd30()) + 8);
        uint32_t key;
        FUN_141b107a0(&key, id, 0);
        uint32_t hash = key;
        while (!FUN_1402cbc20(registry, registry->table, hash, &id, &factory, &result)) {
            FUN_1402ccea0(registry);
        }
    }
    DAT_1458e2e38 = &DAT_142c6ca38;
    return FUN_142936bcc(&DAT_142b62510);
}
}   // namespace f4m_1429c0af0

// @f4 0x1429c0c10
namespace f4m_1429c0c10 {
extern unsigned char DAT_1458e2e40[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62540();

void FUN_1429c0c10()
{
    FUN_1402d1b70(DAT_1458e2e40, "DamageTypePhysical_DO", 0xc, "Physical damage type form");
    FUN_142936bcc(FUN_142b62540);
}
}   // namespace f4m_1429c0c10

// @f4 0x1429c0c50
namespace f4m_1429c0c50 {
extern void* DAT_1436e0c48;
extern void* DAT_142c6cd78[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62550();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0c50()
{
	FUN_140151bd0(0xc, &DAT_1436e0c48);
	DAT_1436e0c48 = DAT_142c6cd78;
	FUN_142936bcc(FUN_142b62550);
}
}   // namespace f4m_1429c0c50

// @f4 0x1429c0c80
namespace f4m_1429c0c80 {
extern unsigned char DAT_1436e0d18[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b62580();

void FUN_1429c0c80()
{
    FUN_140151bd0(0x6f, DAT_1436e0d18);
    FUN_142936bcc(FUN_142b62580);
}
}   // namespace f4m_1429c0c80

// @f4 0x1429c0cd0
namespace f4m_1429c0cd0 {
extern void* DAT_1436e0db0;
extern void* DAT_142c6d348[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b625d0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0cd0()
{
	FUN_140151bd0(0x93, &DAT_1436e0db0);
	DAT_1436e0db0 = DAT_142c6d348;
	FUN_142936bcc(FUN_142b625d0);
}
}   // namespace f4m_1429c0cd0

// @f4 0x1429c0d00
namespace f4m_1429c0d00 {
extern void* DAT_1436e0ea0;
extern void* DAT_142c6d678[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62600();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0d00()
{
	FUN_140151bd0(0x91, &DAT_1436e0ea0);
	DAT_1436e0ea0 = DAT_142c6d678;
	FUN_142936bcc(FUN_142b62600);
}
}   // namespace f4m_1429c0d00

// @f4 0x1429c0d30
namespace f4m_1429c0d30 {
extern void* DAT_1436e0f68;
extern void* DAT_142c6d988[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62630();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0d30()
{
	FUN_140151bd0(0x98, &DAT_1436e0f68);
	DAT_1436e0f68 = DAT_142c6d988;
	FUN_142936bcc(FUN_142b62630);
}
}   // namespace f4m_1429c0d30

// @f4 0x1429c0dd0
namespace f4m_1429c0dd0 {
extern void* DAT_1436e1078;
extern void* DAT_142c6dcb8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b626a0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0dd0()
{
	FUN_140151bd0(0x94, &DAT_1436e1078);
	DAT_1436e1078 = DAT_142c6dcb8;
	FUN_142936bcc(FUN_142b626a0);
}
}   // namespace f4m_1429c0dd0

// @f4 0x1429c0e00
namespace f4m_1429c0e00 {
extern void* DAT_1436e1170;
extern void* DAT_142c6dfc8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b626d0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0e00()
{
	FUN_140151bd0(0x99, &DAT_1436e1170);
	DAT_1436e1170 = DAT_142c6dfc8;
	FUN_142936bcc(FUN_142b626d0);
}
}   // namespace f4m_1429c0e00

// @f4 0x1429c0e40
namespace f4m_1429c0e40 {
extern void* DAT_1436e1238;
extern void* DAT_142c6e2d8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62710();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0e40()
{
	FUN_140151bd0(7, &DAT_1436e1238);
	DAT_1436e1238 = DAT_142c6e2d8;
	FUN_142936bcc(FUN_142b62710);
}
}   // namespace f4m_1429c0e40

// @f4 0x1429c0e80
namespace f4m_1429c0e80 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1458e2e98;
extern uint8_t DAT_145c08e90;
}

// src: string BGSAddonNodeSoundHandleExtra; registers this Gamebryo type.
void RegisterType_BGSAddonNodeSoundHandleExtra()
{
    FUN_141ba6400(&DAT_1458e2e98, "BGSAddonNodeSoundHandleExtra", &DAT_145c08e90);
}
}   // namespace f4m_1429c0e80

// @f4 0x1429c0ea0
namespace f4m_1429c0ea0 {
extern int DAT_1458e2e94;

void FUN_1429c0ea0()
{
    DAT_1458e2e94 = 0;
}
}   // namespace f4m_1429c0ea0

// @f4 0x1429c0eb0
namespace f4m_1429c0eb0 {
void FUN_142b62750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c0eb0()
{
    FUN_142936bcc(FUN_142b62750);
}
}   // namespace f4m_1429c0eb0

// @f4 0x1429c0ec0
namespace f4m_1429c0ec0 {
extern void* DAT_1436e12e0;
extern void* DAT_142c6e898[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62780();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0ec0()
{
	FUN_140151bd0(0x61, &DAT_1436e12e0);
	DAT_1436e12e0 = DAT_142c6e898;
	FUN_142936bcc(FUN_142b62780);
}
}   // namespace f4m_1429c0ec0

// @f4 0x1429c0ef0
namespace f4m_1429c0ef0 {
extern void* DAT_1436e13f8;
extern void* DAT_142c6ebc8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b627b0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0ef0()
{
	FUN_140151bd0(0x8d, &DAT_1436e13f8);
	DAT_1436e13f8 = DAT_142c6ebc8;
	FUN_142936bcc(FUN_142b627b0);
}
}   // namespace f4m_1429c0ef0

// @f4 0x1429c0f40
namespace f4m_1429c0f40 {
extern unsigned char DAT_1458e2ea8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c0f40()
{
	FUN_1414a5bf0(DAT_1458e2ea8, 0);
}
}   // namespace f4m_1429c0f40

// @f4 0x1429c0f50
namespace f4m_1429c0f50 {
extern void* DAT_1436e14c0;
extern void* DAT_142c6f248[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62800();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c0f50()
{
	FUN_140151bd0(0x81, &DAT_1436e14c0);
	DAT_1436e14c0 = DAT_142c6f248;
	FUN_142936bcc(FUN_142b62800);
}
}   // namespace f4m_1429c0f50
