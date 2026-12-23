// src/f4staging/f4blk_1429d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1429d5000
namespace f4m_1429d5000 {
extern unsigned char DAT_1459da980[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d5000()
{
	FUN_1414a5bf0(DAT_1459da980, 0);
}
}   // namespace f4m_1429d5000

// @f4 0x1429d5010
namespace f4m_1429d5010 {
extern float DAT_1437149dc;
extern float DAT_1459da9a0;

float FUN_1429d5010()
{
    DAT_1459da9a0 = 1.0f / DAT_1437149dc;
    return 1.0f / DAT_1437149dc;
}
}   // namespace f4m_1429d5010

// @f4 0x1429d5030
namespace f4m_1429d5030 {
extern float DAT_1459da988;
extern float DAT_1459da99c;

void FUN_1429d5030()
{
    DAT_1459da99c = DAT_1459da988;
}
}   // namespace f4m_1429d5030

// @f4 0x1429d5050
namespace f4m_1429d5050 {
extern float DAT_1459da988;
extern float DAT_1459da990;

void FUN_1429d5050()
{
    DAT_1459da990 = DAT_1459da988;
}
}   // namespace f4m_1429d5050

// @f4 0x1429d5070
namespace f4m_1429d5070 {
extern float DAT_1459da98c;
extern float DAT_1459da994;

void FUN_1429d5070()
{
    DAT_1459da994 = DAT_1459da98c;
}
}   // namespace f4m_1429d5070

// @f4 0x1429d5090
namespace f4m_1429d5090 {
extern float DAT_1459da98c;
extern float DAT_1459da998;

void FUN_1429d5090()
{
    DAT_1459da998 = DAT_1459da98c;
}
}   // namespace f4m_1429d5090

// @f4 0x1429d50b0
namespace f4m_1429d50b0 {
extern float DAT_1459da9a0;
extern float DAT_1459da9c0;
extern float DAT_1459da9c4;
extern float DAT_1459da9c8;

void FUN_1429d50b0()
{
	DAT_1459da9c0 = DAT_1459da9a0;
	DAT_1459da9c4 = DAT_1459da9a0;
	DAT_1459da9c8 = DAT_1459da9a0;
}
}   // namespace f4m_1429d50b0

// @f4 0x1429d50e0
namespace f4m_1429d50e0 {
extern float DAT_1437149dc;
extern float DAT_1459da9b0;
extern float DAT_1459da9b4;
extern float DAT_1459da9b8;

void FUN_1429d50e0()
{
	DAT_1459da9b0 = DAT_1437149dc;
	DAT_1459da9b4 = DAT_1437149dc;
	DAT_1459da9b8 = DAT_1437149dc;
}
}   // namespace f4m_1429d50e0

// @f4 0x1429d5110
namespace f4m_1429d5110 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6df10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d5110() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6df10);
}
}   // namespace f4m_1429d5110

// @f4 0x1429d5140
namespace f4m_1429d5140 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d5140(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d5140

// @f4 0x1429d5150
namespace f4m_1429d5150 {
extern uint8_t DAT_142b6df70;
void* FUN_142936bcc(void*);

void* FUN_1429d5150(void) {
    return FUN_142936bcc(&DAT_142b6df70);
}
}   // namespace f4m_1429d5150

// @f4 0x1429d5160
namespace f4m_1429d5160 {
extern uint8_t DAT_142b6df80;
void* FUN_142936bcc(void*);

void* FUN_1429d5160(void) {
    return FUN_142936bcc(&DAT_142b6df80);
}
}   // namespace f4m_1429d5160

// @f4 0x1429d5170
namespace f4m_1429d5170 {
extern uint8_t DAT_142b6df90;
void* FUN_142936bcc(void*);

void* FUN_1429d5170(void) {
    return FUN_142936bcc(&DAT_142b6df90);
}
}   // namespace f4m_1429d5170

// @f4 0x1429d5180
namespace f4m_1429d5180 {
extern uint8_t DAT_142b6dfa0;
void* FUN_142936bcc(void*);

void* FUN_1429d5180(void) {
    return FUN_142936bcc(&DAT_142b6dfa0);
}
}   // namespace f4m_1429d5180

// @f4 0x1429d5190
namespace f4m_1429d5190 {
extern float DAT_1459da9d8;
extern float DAT_142c494e8;
extern float DAT_1459da9e4;

void FUN_1429d5190()
{
	DAT_1459da9e4 = DAT_142c494e8 * DAT_1459da9d8;
}
}   // namespace f4m_1429d5190

// @f4 0x1429d51b0
namespace f4m_1429d51b0 {
extern float DAT_143714a60;
extern float DAT_1459da9d8;

void FUN_1429d51b0()
{
    DAT_1459da9d8 = DAT_143714a60;
}
}   // namespace f4m_1429d51b0

// @f4 0x1429d51d0
namespace f4m_1429d51d0 {
extern unsigned char DAT_1459da9d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d51d0()
{
	FUN_1414a5bf0(DAT_1459da9d0, 0);
}
}   // namespace f4m_1429d51d0

// @f4 0x1429d51e0
namespace f4m_1429d51e0 {
extern float DAT_143714a94;
extern float DAT_1459da9ec;

float FUN_1429d51e0()
{
    DAT_1459da9ec = 1.0f / DAT_143714a94;
    return 1.0f / DAT_143714a94;
}
}   // namespace f4m_1429d51e0

// @f4 0x1429d5200
namespace f4m_1429d5200 {
extern float DAT_1459da9e4;
extern float DAT_1459da9e8;

void FUN_1429d5200()
{
    DAT_1459da9e8 = DAT_1459da9e4;
}
}   // namespace f4m_1429d5200

// @f4 0x1429d5220
namespace f4m_1429d5220 {
extern float DAT_1459da9e4;
extern float DAT_1459da9f0;

void FUN_1429d5220()
{
    DAT_1459da9f0 = DAT_1459da9e4;
}
}   // namespace f4m_1429d5220

// @f4 0x1429d5240
namespace f4m_1429d5240 {
extern float DAT_1459da9d8;
extern float DAT_1459da9dc;

void FUN_1429d5240()
{
    DAT_1459da9dc = DAT_1459da9d8;
}
}   // namespace f4m_1429d5240

// @f4 0x1429d5260
namespace f4m_1429d5260 {
extern float DAT_1459da9d8;
extern float DAT_1459da9e0;

void FUN_1429d5260()
{
    DAT_1459da9e0 = DAT_1459da9d8;
}
}   // namespace f4m_1429d5260

// @f4 0x1429d5280
namespace f4m_1429d5280 {
extern float DAT_1459da9ec;
extern float DAT_1459daa10;
extern float DAT_1459daa14;
extern float DAT_1459daa18;

void FUN_1429d5280()
{
	DAT_1459daa10 = DAT_1459da9ec;
	DAT_1459daa14 = DAT_1459da9ec;
	DAT_1459daa18 = DAT_1459da9ec;
}
}   // namespace f4m_1429d5280

// @f4 0x1429d52b0
namespace f4m_1429d52b0 {
extern float DAT_143714a94;
extern float DAT_1459daa00;
extern float DAT_1459daa04;
extern float DAT_1459daa08;

void FUN_1429d52b0()
{
	DAT_1459daa00 = DAT_143714a94;
	DAT_1459daa04 = DAT_143714a94;
	DAT_1459daa08 = DAT_143714a94;
}
}   // namespace f4m_1429d52b0

// @f4 0x1429d52e0
namespace f4m_1429d52e0 {
extern uint8_t DAT_142b6dfb0;
void* FUN_142936bcc(void*);

void* FUN_1429d52e0(void) {
    return FUN_142936bcc(&DAT_142b6dfb0);
}
}   // namespace f4m_1429d52e0

// @f4 0x1429d52f0
namespace f4m_1429d52f0 {
extern uint8_t DAT_142b6dfc0;
void* FUN_142936bcc(void*);

void* FUN_1429d52f0(void) {
    return FUN_142936bcc(&DAT_142b6dfc0);
}
}   // namespace f4m_1429d52f0

// @f4 0x1429d5300
namespace f4m_1429d5300 {
class BSFixedString;

extern BSFixedString DAT_1459daa30;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6dfd0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d5300()
{
    FUN_141b41d40(&DAT_1459daa30, "SceneActionResults");
    FUN_142936bcc(FUN_142b6dfd0);
}
}   // namespace f4m_1429d5300

// @f4 0x1429d5330
namespace f4m_1429d5330 {
extern uint8_t DAT_142b6dfe0;
void* FUN_142936bcc(void*);

void* FUN_1429d5330(void) {
    return FUN_142936bcc(&DAT_142b6dfe0);
}
}   // namespace f4m_1429d5330

// @f4 0x1429d5340
namespace f4m_1429d5340 {
extern unsigned char DAT_1459daa20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d5340()
{
	FUN_1414a5bf0(DAT_1459daa20, 0);
}
}   // namespace f4m_1429d5340

// @f4 0x1429d5350
namespace f4m_1429d5350 {
extern float DAT_143714a9c;
extern float DAT_1459daa28;

float FUN_1429d5350()
{
    DAT_1459daa28 = 1.0f / DAT_143714a9c;
    return 1.0f / DAT_143714a9c;
}
}   // namespace f4m_1429d5350

// @f4 0x1429d5370
namespace f4m_1429d5370 {
struct StringBox_1429d5370
{
    uint64_t unk00;              
};

struct CallbackFactory_1429d5370
{
    const void* vtable;          
    char name[0x50];             
    uint64_t unk58;              
};

typedef int (__cdecl *StrncpySFunc_1429d5370)(char*, size_t, const char*, size_t);

extern "C" {
    extern StringBox_1429d5370 DAT_1459daa30;
    extern CallbackFactory_1429d5370 DAT_1459daa40;
    extern char DAT_142cb7c48;
    extern char DAT_142b6dff0;
    extern StrncpySFunc_1429d5370 DAT_142c178f8;

    const char* FUN_141b41fe0(StringBox_1429d5370* box);
    void FUN_140434400(CallbackFactory_1429d5370* factory);
    void FUN_142936bcc(const void* callback);
}

void FUN_1429d5370()
{
    const char* name = FUN_141b41fe0(&DAT_1459daa30);
    DAT_1459daa40.vtable = &DAT_142cb7c48;
    DAT_1459daa40.unk58 = 0;
    DAT_142c178f8(&DAT_1459daa40.name[0], 0x50, name, 0x4f);
    FUN_140434400(&DAT_1459daa40);
    FUN_142936bcc(&DAT_142b6dff0);
}
}   // namespace f4m_1429d5370

// @f4 0x1429d53d0
namespace f4m_1429d53d0 {
extern float DAT_1459daa28;
extern float DAT_1459daab0;
extern float DAT_1459daab4;
extern float DAT_1459daab8;

void FUN_1429d53d0()
{
	DAT_1459daab0 = DAT_1459daa28;
	DAT_1459daab4 = DAT_1459daa28;
	DAT_1459daab8 = DAT_1459daa28;
}
}   // namespace f4m_1429d53d0

// @f4 0x1429d5400
namespace f4m_1429d5400 {
extern float DAT_143714a9c;
extern float DAT_1459daaa0;
extern float DAT_1459daaa4;
extern float DAT_1459daaa8;

void FUN_1429d5400()
{
	DAT_1459daaa0 = DAT_143714a9c;
	DAT_1459daaa4 = DAT_143714a9c;
	DAT_1459daaa8 = DAT_143714a9c;
}
}   // namespace f4m_1429d5400

// @f4 0x1429d5430
namespace f4m_1429d5430 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6e020();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d5430() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6e020);
}
}   // namespace f4m_1429d5430

// @f4 0x1429d5460
namespace f4m_1429d5460 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d5460(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d5460

// @f4 0x1429d5470
namespace f4m_1429d5470 {
extern uint8_t DAT_142b6e080;
void* FUN_142936bcc(void*);

void* FUN_1429d5470(void) {
    return FUN_142936bcc(&DAT_142b6e080);
}
}   // namespace f4m_1429d5470

// @f4 0x1429d5480
namespace f4m_1429d5480 {
extern uint8_t DAT_142b6e090;
void* FUN_142936bcc(void*);

void* FUN_1429d5480(void) {
    return FUN_142936bcc(&DAT_142b6e090);
}
}   // namespace f4m_1429d5480

// @f4 0x1429d5490
namespace f4m_1429d5490 {
extern uint8_t DAT_142b6e0a0;
void* FUN_142936bcc(void*);

void* FUN_1429d5490(void) {
    return FUN_142936bcc(&DAT_142b6e0a0);
}
}   // namespace f4m_1429d5490

// @f4 0x1429d54a0
namespace f4m_1429d54a0 {
class BSFixedString;

extern BSFixedString DAT_1459daae0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e0b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d54a0()
{
    FUN_141b41d40(&DAT_1459daae0, "ScenePhaseResults");
    FUN_142936bcc(FUN_142b6e0b0);
}
}   // namespace f4m_1429d54a0

// @f4 0x1429d54d0
namespace f4m_1429d54d0 {
extern uint8_t DAT_142b6e0c0;
void* FUN_142936bcc(void*);

void* FUN_1429d54d0(void) {
    return FUN_142936bcc(&DAT_142b6e0c0);
}
}   // namespace f4m_1429d54d0

// @f4 0x1429d54e0
namespace f4m_1429d54e0 {
extern float DAT_1459daacc;
extern float DAT_142c494e8;
extern float DAT_1459daad8;

void FUN_1429d54e0()
{
	DAT_1459daad8 = DAT_142c494e8 * DAT_1459daacc;
}
}   // namespace f4m_1429d54e0

// @f4 0x1429d5500
namespace f4m_1429d5500 {
extern float DAT_143714bc8;
extern float DAT_1459daacc;

void FUN_1429d5500()
{
    DAT_1459daacc = DAT_143714bc8;
}
}   // namespace f4m_1429d5500

// @f4 0x1429d5520
namespace f4m_1429d5520 {
extern unsigned char DAT_1459daac0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d5520()
{
	FUN_1414a5bf0(DAT_1459daac0, 0);
}
}   // namespace f4m_1429d5520

// @f4 0x1429d5530
namespace f4m_1429d5530 {
extern float DAT_143714bd0;
extern float DAT_1459daac8;

float FUN_1429d5530()
{
    DAT_1459daac8 = 1.0f / DAT_143714bd0;
    return 1.0f / DAT_143714bd0;
}
}   // namespace f4m_1429d5530

// @f4 0x1429d5550
namespace f4m_1429d5550 {
extern float DAT_1459daad8;
extern float DAT_1459daadc;

void FUN_1429d5550()
{
    DAT_1459daadc = DAT_1459daad8;
}
}   // namespace f4m_1429d5550

// @f4 0x1429d5570
namespace f4m_1429d5570 {
extern float DAT_1459daacc;
extern float DAT_1459daad0;

void FUN_1429d5570()
{
    DAT_1459daad0 = DAT_1459daacc;
}
}   // namespace f4m_1429d5570

// @f4 0x1429d5590
namespace f4m_1429d5590 {
extern float DAT_1459daacc;
extern float DAT_1459daad4;

void FUN_1429d5590()
{
    DAT_1459daad4 = DAT_1459daacc;
}
}   // namespace f4m_1429d5590

// @f4 0x1429d55b0
namespace f4m_1429d55b0 {
const char* FUN_141b41fe0(void* name);
void FUN_140434400(void* factory);
int FUN_142936bcc(void (*handler)());
void FUN_142b6e0d0();

extern char DAT_1459daae0;
extern void* DAT_1459daaf0;
extern char DAT_1459daaf8[0x50];
extern void* DAT_1459dab48;
extern void* DAT_142cb7de0[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void FUN_1429d55b0()
{
    const char* name = FUN_141b41fe0(&DAT_1459daae0);
    DAT_1459daaf0 = DAT_142cb7de0;
    DAT_1459dab48 = 0;
    strncpy_s(DAT_1459daaf8, 0x50, name, 0x4f);
    FUN_140434400(&DAT_1459daaf0);
    FUN_142936bcc(FUN_142b6e0d0);
}
}   // namespace f4m_1429d55b0

// @f4 0x1429d5610
namespace f4m_1429d5610 {
extern float DAT_1459daac8;
extern float DAT_1459dab60;
extern float DAT_1459dab64;
extern float DAT_1459dab68;

void FUN_1429d5610()
{
	DAT_1459dab60 = DAT_1459daac8;
	DAT_1459dab64 = DAT_1459daac8;
	DAT_1459dab68 = DAT_1459daac8;
}
}   // namespace f4m_1429d5610

// @f4 0x1429d5640
namespace f4m_1429d5640 {
extern float DAT_143714bd0;
extern float DAT_1459dab50;
extern float DAT_1459dab54;
extern float DAT_1459dab58;

void FUN_1429d5640()
{
	DAT_1459dab50 = DAT_143714bd0;
	DAT_1459dab54 = DAT_143714bd0;
	DAT_1459dab58 = DAT_143714bd0;
}
}   // namespace f4m_1429d5640

// @f4 0x1429d5670
namespace f4m_1429d5670 {
extern unsigned char DAT_1459dab70[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e100();

void FUN_1429d5670()
{
    FUN_1402d1b70(DAT_1459dab70, "DefaultFemaleVoice_DO", 0x65, "Default female voice type.");
    FUN_142936bcc(FUN_142b6e100);
}
}   // namespace f4m_1429d5670

// @f4 0x1429d56b0
namespace f4m_1429d56b0 {
extern unsigned char DAT_1459daba8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e110();

void FUN_1429d56b0()
{
    FUN_1402d1b70(DAT_1459daba8, "DefaultMaleVoice_DO", 0x65, "Default male voice type.");
    FUN_142936bcc(FUN_142b6e110);
}
}   // namespace f4m_1429d56b0

// @f4 0x1429d56f0
namespace f4m_1429d56f0 {
extern void* DAT_143714cf8;
extern void* DAT_142cb80c8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6e120();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d56f0()
{
	FUN_140151bd0(0x65, &DAT_143714cf8);
	DAT_143714cf8 = DAT_142cb80c8;
	FUN_142936bcc(FUN_142b6e120);
}
}   // namespace f4m_1429d56f0

// @f4 0x1429d5730
namespace f4m_1429d5730 {
class BSFixedString;

extern BSFixedString DAT_1459dabe0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e160();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d5730()
{
    FUN_141b41d40(&DAT_1459dabe0, "enum_awake");
    FUN_142936bcc(FUN_142b6e160);
}
}   // namespace f4m_1429d5730

// @f4 0x1429d57e0
namespace f4m_1429d57e0 {
extern float DAT_1459dabfc;
extern float DAT_142c494e8;
extern float DAT_1459dabf8;

void FUN_1429d57e0()
{
	DAT_1459dabf8 = DAT_142c494e8 * DAT_1459dabfc;
}
}   // namespace f4m_1429d57e0

// @f4 0x1429d5800
namespace f4m_1429d5800 {
extern float DAT_143714da8;
extern float DAT_1459dabfc;

void FUN_1429d5800()
{
    DAT_1459dabfc = DAT_143714da8;
}
}   // namespace f4m_1429d5800

// @f4 0x1429d5820
namespace f4m_1429d5820 {
extern unsigned char DAT_1459dabf0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d5820()
{
	FUN_1414a5bf0(DAT_1459dabf0, 0);
}
}   // namespace f4m_1429d5820

// @f4 0x1429d5830
namespace f4m_1429d5830 {
extern float DAT_143714de4;
extern float DAT_1459dac10;

float FUN_1429d5830()
{
    DAT_1459dac10 = 1.0f / DAT_143714de4;
    return 1.0f / DAT_143714de4;
}
}   // namespace f4m_1429d5830

// @f4 0x1429d5850
namespace f4m_1429d5850 {
extern float DAT_1459dabf8;
extern float DAT_1459dac0c;

void FUN_1429d5850()
{
    DAT_1459dac0c = DAT_1459dabf8;
}
}   // namespace f4m_1429d5850

// @f4 0x1429d5870
namespace f4m_1429d5870 {
extern float DAT_1459dabf8;
extern float DAT_1459dac00;

void FUN_1429d5870()
{
    DAT_1459dac00 = DAT_1459dabf8;
}
}   // namespace f4m_1429d5870

// @f4 0x1429d5890
namespace f4m_1429d5890 {
extern float DAT_1459dabfc;
extern float DAT_1459dac04;

void FUN_1429d5890()
{
    DAT_1459dac04 = DAT_1459dabfc;
}
}   // namespace f4m_1429d5890

// @f4 0x1429d58b0
namespace f4m_1429d58b0 {
extern float DAT_1459dabfc;
extern float DAT_1459dac08;

void FUN_1429d58b0()
{
    DAT_1459dac08 = DAT_1459dabfc;
}
}   // namespace f4m_1429d58b0

// @f4 0x1429d58d0
namespace f4m_1429d58d0 {
extern float DAT_1459dac10;
extern float DAT_1459dac30;
extern float DAT_1459dac34;
extern float DAT_1459dac38;

void FUN_1429d58d0()
{
	DAT_1459dac30 = DAT_1459dac10;
	DAT_1459dac34 = DAT_1459dac10;
	DAT_1459dac38 = DAT_1459dac10;
}
}   // namespace f4m_1429d58d0

// @f4 0x1429d5900
namespace f4m_1429d5900 {
extern float DAT_143714de4;
extern float DAT_1459dac20;
extern float DAT_1459dac24;
extern float DAT_1459dac28;

void FUN_1429d5900()
{
	DAT_1459dac20 = DAT_143714de4;
	DAT_1459dac24 = DAT_143714de4;
	DAT_1459dac28 = DAT_143714de4;
}
}   // namespace f4m_1429d5900

// @f4 0x1429d5930
namespace f4m_1429d5930 {
extern uint8_t DAT_142b6e210;
void* FUN_142936bcc(void*);

void* FUN_1429d5930(void) {
    return FUN_142936bcc(&DAT_142b6e210);
}
}   // namespace f4m_1429d5930

// @f4 0x1429d5940
namespace f4m_1429d5940 {
extern unsigned char DAT_1459dac40[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_1405a35b0();

void FUN_1429d5940()
{
    FUN_140151e10(DAT_1459dac40, 0xd, FUN_1405a35b0);
}
}   // namespace f4m_1429d5940

// @f4 0x1429d5960
namespace f4m_1429d5960 {
extern void* DAT_143714e18;
extern void* DAT_142cb86d8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6e220();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d5960()
{
	FUN_140151bd0(0xd, &DAT_143714e18);
	DAT_143714e18 = DAT_142cb86d8;
	FUN_142936bcc(FUN_142b6e220);
}
}   // namespace f4m_1429d5960

// @f4 0x1429d5990
namespace f4m_1429d5990 {
extern void* DAT_143714ee0;
extern void* DAT_142cb8a88[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6e250();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d5990()
{
	FUN_140151bd0(0x10, &DAT_143714ee0);
	DAT_143714ee0 = DAT_142cb8a88;
	FUN_142936bcc(FUN_142b6e250);
}
}   // namespace f4m_1429d5990

// @f4 0x1429d5a30
namespace f4m_1429d5a30 {
extern float DAT_1459dac58;
extern float DAT_142c494e8;
extern float DAT_1459dac64;

void FUN_1429d5a30()
{
	DAT_1459dac64 = DAT_142c494e8 * DAT_1459dac58;
}
}   // namespace f4m_1429d5a30

// @f4 0x1429d5a50
namespace f4m_1429d5a50 {
extern float DAT_143714f80;
extern float DAT_1459dac58;

void FUN_1429d5a50()
{
    DAT_1459dac58 = DAT_143714f80;
}
}   // namespace f4m_1429d5a50

// @f4 0x1429d5a70
namespace f4m_1429d5a70 {
extern unsigned char DAT_1459dac50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d5a70()
{
	FUN_1414a5bf0(DAT_1459dac50, 0);
}
}   // namespace f4m_1429d5a70

// @f4 0x1429d5a80
namespace f4m_1429d5a80 {
extern float DAT_143714fb4;
extern float DAT_1459dac6c;

float FUN_1429d5a80()
{
    DAT_1459dac6c = 1.0f / DAT_143714fb4;
    return 1.0f / DAT_143714fb4;
}
}   // namespace f4m_1429d5a80

// @f4 0x1429d5aa0
namespace f4m_1429d5aa0 {
extern float DAT_1459dac64;
extern float DAT_1459dac68;

void FUN_1429d5aa0()
{
    DAT_1459dac68 = DAT_1459dac64;
}
}   // namespace f4m_1429d5aa0

// @f4 0x1429d5ac0
namespace f4m_1429d5ac0 {
extern float DAT_1459dac58;
extern float DAT_1459dac5c;

void FUN_1429d5ac0()
{
    DAT_1459dac5c = DAT_1459dac58;
}
}   // namespace f4m_1429d5ac0

// @f4 0x1429d5ae0
namespace f4m_1429d5ae0 {
extern float DAT_1459dac58;
extern float DAT_1459dac60;

void FUN_1429d5ae0()
{
    DAT_1459dac60 = DAT_1459dac58;
}
}   // namespace f4m_1429d5ae0

// @f4 0x1429d5b60
namespace f4m_1429d5b60 {
extern void* DAT_143714fb8;
extern void* DAT_142cb8f38[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6e350();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d5b60()
{
	FUN_140151bd0(0xe, &DAT_143714fb8);
	DAT_143714fb8 = DAT_142cb8f38;
	FUN_142936bcc(FUN_142b6e350);
}
}   // namespace f4m_1429d5b60

// @f4 0x1429d5b90
namespace f4m_1429d5b90 {
extern float DAT_1459dac6c;
extern float DAT_1459dac80;
extern float DAT_1459dac84;
extern float DAT_1459dac88;

void FUN_1429d5b90()
{
	DAT_1459dac80 = DAT_1459dac6c;
	DAT_1459dac84 = DAT_1459dac6c;
	DAT_1459dac88 = DAT_1459dac6c;
}
}   // namespace f4m_1429d5b90

// @f4 0x1429d5bc0
namespace f4m_1429d5bc0 {
extern float DAT_143714fb4;
extern float DAT_1459dac70;
extern float DAT_1459dac74;
extern float DAT_1459dac78;

void FUN_1429d5bc0()
{
	DAT_1459dac70 = DAT_143714fb4;
	DAT_1459dac74 = DAT_143714fb4;
	DAT_1459dac78 = DAT_143714fb4;
}
}   // namespace f4m_1429d5bc0

// @f4 0x1429d5bf0
namespace f4m_1429d5bf0 {
extern uint8_t DAT_142b6e380;
void* FUN_142936bcc(void*);

void* FUN_1429d5bf0(void) {
    return FUN_142936bcc(&DAT_142b6e380);
}
}   // namespace f4m_1429d5bf0

// @f4 0x1429d5c00
namespace f4m_1429d5c00 {
extern unsigned char DAT_143715080[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6e390();

void FUN_1429d5c00()
{
    FUN_140151bd0(0x51, DAT_143715080);
    FUN_142936bcc(FUN_142b6e390);
}
}   // namespace f4m_1429d5c00

// @f4 0x1429d5ca0
namespace f4m_1429d5ca0 {
extern float DAT_1459dac98;
extern float DAT_142c494e8;
extern float DAT_1459daca4;

void FUN_1429d5ca0()
{
	DAT_1459daca4 = DAT_142c494e8 * DAT_1459dac98;
}
}   // namespace f4m_1429d5ca0

// @f4 0x1429d5cc0
namespace f4m_1429d5cc0 {
extern float DAT_1437150d0;
extern float DAT_1459dac98;

void FUN_1429d5cc0()
{
    DAT_1459dac98 = DAT_1437150d0;
}
}   // namespace f4m_1429d5cc0

// @f4 0x1429d5ce0
namespace f4m_1429d5ce0 {
extern unsigned char DAT_1459dac90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d5ce0()
{
	FUN_1414a5bf0(DAT_1459dac90, 0);
}
}   // namespace f4m_1429d5ce0

// @f4 0x1429d5cf0
namespace f4m_1429d5cf0 {
extern float DAT_143715104;
extern float DAT_1459dacac;

float FUN_1429d5cf0()
{
    DAT_1459dacac = 1.0f / DAT_143715104;
    return 1.0f / DAT_143715104;
}
}   // namespace f4m_1429d5cf0

// @f4 0x1429d5d10
namespace f4m_1429d5d10 {
extern float DAT_1459daca4;
extern float DAT_1459daca8;

void FUN_1429d5d10()
{
    DAT_1459daca8 = DAT_1459daca4;
}
}   // namespace f4m_1429d5d10

// @f4 0x1429d5d30
namespace f4m_1429d5d30 {
extern float DAT_1459dac98;
extern float DAT_1459dac9c;

void FUN_1429d5d30()
{
    DAT_1459dac9c = DAT_1459dac98;
}
}   // namespace f4m_1429d5d30

// @f4 0x1429d5d50
namespace f4m_1429d5d50 {
extern float DAT_1459dac98;
extern float DAT_1459daca0;

void FUN_1429d5d50()
{
    DAT_1459daca0 = DAT_1459dac98;
}
}   // namespace f4m_1429d5d50

// @f4 0x1429d5d70
namespace f4m_1429d5d70 {
extern float DAT_1459dacac;
extern float DAT_1459dacc0;
extern float DAT_1459dacc4;
extern float DAT_1459dacc8;

void FUN_1429d5d70()
{
    const float component = DAT_1459dacac;
    DAT_1459dacc0 = component;
    DAT_1459dacc4 = component;
    DAT_1459dacc8 = component;
}
}   // namespace f4m_1429d5d70

// @f4 0x1429d5da0
namespace f4m_1429d5da0 {
struct Point1429d5da0 {
    float x, y, z;
};

extern Point1429d5da0 DAT_1459dacb0;
extern const float DAT_143715104;

// Static initializer: set every component of the global point at DAT_1459dacb0 to DAT_143715104.
void FUN_1429d5da0()
{
    const float value = DAT_143715104;
    DAT_1459dacb0.x = value;
    DAT_1459dacb0.y = value;
    DAT_1459dacb0.z = value;
}
}   // namespace f4m_1429d5da0

// @f4 0x1429d5dd0
namespace f4m_1429d5dd0 {
extern uint8_t DAT_142b6e450;
void* FUN_142936bcc(void*);

void* FUN_1429d5dd0(void) {
    return FUN_142936bcc(&DAT_142b6e450);
}
}   // namespace f4m_1429d5dd0

// @f4 0x1429d5de0
namespace f4m_1429d5de0 {
extern uint8_t DAT_142b6e460;
void* FUN_142936bcc(void*);

void* FUN_1429d5de0(void) {
    return FUN_142936bcc(&DAT_142b6e460);
}
}   // namespace f4m_1429d5de0

// @f4 0x1429d5df0
namespace f4m_1429d5df0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6e470();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d5df0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6e470);
}
}   // namespace f4m_1429d5df0

// @f4 0x1429d5e20
namespace f4m_1429d5e20 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d5e20(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d5e20

// @f4 0x1429d5e30
namespace f4m_1429d5e30 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d5e30()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d5e30

// @f4 0x1429d5e80
namespace f4m_1429d5e80 {
extern uint8_t DAT_142b6e4d0;
void* FUN_142936bcc(void*);

void* FUN_1429d5e80(void) {
    return FUN_142936bcc(&DAT_142b6e4d0);
}
}   // namespace f4m_1429d5e80

// @f4 0x1429d5e90
namespace f4m_1429d5e90 {
extern uint8_t DAT_142b6e4e0;
void* FUN_142936bcc(void*);

void* FUN_1429d5e90(void) {
    return FUN_142936bcc(&DAT_142b6e4e0);
}
}   // namespace f4m_1429d5e90

// @f4 0x1429d5ea0
namespace f4m_1429d5ea0 {
extern uint8_t DAT_142b6e4f0;
void* FUN_142936bcc(void*);

void* FUN_1429d5ea0(void) {
    return FUN_142936bcc(&DAT_142b6e4f0);
}
}   // namespace f4m_1429d5ea0

// @f4 0x1429d5eb0
namespace f4m_1429d5eb0 {
extern uint8_t DAT_142b6e500;
void* FUN_142936bcc(void*);

void* FUN_1429d5eb0(void) {
    return FUN_142936bcc(&DAT_142b6e500);
}
}   // namespace f4m_1429d5eb0

// @f4 0x1429d5ec0
namespace f4m_1429d5ec0 {
extern uint8_t DAT_142b6e510;
void* FUN_142936bcc(void*);

void* FUN_1429d5ec0(void) {
    return FUN_142936bcc(&DAT_142b6e510);
}
}   // namespace f4m_1429d5ec0

// @f4 0x1429d5ed0
namespace f4m_1429d5ed0 {
extern uint8_t DAT_142b6e520;
void* FUN_142936bcc(void*);

void* FUN_1429d5ed0(void) {
    return FUN_142936bcc(&DAT_142b6e520);
}
}   // namespace f4m_1429d5ed0

// @f4 0x1429d5ee0
namespace f4m_1429d5ee0 {
extern uint8_t DAT_142b6e530;
void* FUN_142936bcc(void*);

void* FUN_1429d5ee0(void) {
    return FUN_142936bcc(&DAT_142b6e530);
}
}   // namespace f4m_1429d5ee0

// @f4 0x1429d5ef0
namespace f4m_1429d5ef0 {
extern uint8_t DAT_142b6e540;
void* FUN_142936bcc(void*);

void* FUN_1429d5ef0(void) {
    return FUN_142936bcc(&DAT_142b6e540);
}
}   // namespace f4m_1429d5ef0

// @f4 0x1429d5f00
namespace f4m_1429d5f00 {
extern uint8_t DAT_142b6e550;
void* FUN_142936bcc(void*);

void* FUN_1429d5f00(void) {
    return FUN_142936bcc(&DAT_142b6e550);
}
}   // namespace f4m_1429d5f00

// @f4 0x1429d5f10
namespace f4m_1429d5f10 {
extern uint8_t DAT_142b6e560;
void* FUN_142936bcc(void*);

void* FUN_1429d5f10(void) {
    return FUN_142936bcc(&DAT_142b6e560);
}
}   // namespace f4m_1429d5f10

// @f4 0x1429d5f20
namespace f4m_1429d5f20 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1437152e8;
void SettingDestructor_fNPCGeneticVariation();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fNPCGeneticVariation"
void InitGameSetting_fNPCGeneticVariation()
{
    GameSettingCollection::Register(&DAT_1437152e8, 0.5f);
    FUN_142936bcc(SettingDestructor_fNPCGeneticVariation);
}
}   // namespace f4m_1429d5f20

// @f4 0x1429d5f90
namespace f4m_1429d5f90 {
extern uint8_t DAT_142b6e5b0;
void* FUN_142936bcc(void*);

void* FUN_1429d5f90(void) {
    return FUN_142936bcc(&DAT_142b6e5b0);
}
}   // namespace f4m_1429d5f90

// @f4 0x1429d5fa0
namespace f4m_1429d5fa0 {
extern float DAT_1459dace0;
extern float DAT_142c494e8;
extern float DAT_1459dacec;

void FUN_1429d5fa0()
{
	DAT_1459dacec = DAT_142c494e8 * DAT_1459dace0;
}
}   // namespace f4m_1429d5fa0

// @f4 0x1429d5fc0
namespace f4m_1429d5fc0 {
extern float DAT_1437152e0;
extern float DAT_1459dace0;

void FUN_1429d5fc0()
{
    DAT_1459dace0 = DAT_1437152e0;
}
}   // namespace f4m_1429d5fc0

// @f4 0x1429d5fe0
namespace f4m_1429d5fe0 {
extern unsigned char DAT_1459dae98[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e5c0();

void FUN_1429d5fe0()
{
    FUN_1402d1b70(DAT_1459dae98, "DefaultRace_DO", 0x11, "Default race for newly-created NPCs.");
    FUN_142936bcc(FUN_142b6e5c0);
}
}   // namespace f4m_1429d5fe0
