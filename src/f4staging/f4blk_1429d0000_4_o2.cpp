// src/f4staging/f4blk_1429d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1429d4020
namespace f4m_1429d4020 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d4020()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d4020

// @f4 0x1429d4030
namespace f4m_1429d4030 {
void FUN_142b6d5f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d4030()
{
    FUN_142936bcc(FUN_142b6d5f0);
}
}   // namespace f4m_1429d4030

// @f4 0x1429d4040
namespace f4m_1429d4040 {
extern uint8_t DAT_142b6d600;
void* FUN_142936bcc(void*);

void* FUN_1429d4040(void) {
    return FUN_142936bcc(&DAT_142b6d600);
}
}   // namespace f4m_1429d4040

// @f4 0x1429d4050
namespace f4m_1429d4050 {
extern uint8_t DAT_142b6d610;
void* FUN_142936bcc(void*);

void* FUN_1429d4050(void) {
    return FUN_142936bcc(&DAT_142b6d610);
}
}   // namespace f4m_1429d4050

// @f4 0x1429d4060
namespace f4m_1429d4060 {
extern uint8_t DAT_142b6d620;
void* FUN_142936bcc(void*);

void* FUN_1429d4060(void) {
    return FUN_142936bcc(&DAT_142b6d620);
}
}   // namespace f4m_1429d4060

// @f4 0x1429d4070
namespace f4m_1429d4070 {
extern int DAT_1459da654;

void FUN_1429d4070()
{
    DAT_1459da654 = 0;
}
}   // namespace f4m_1429d4070

// @f4 0x1429d4080
namespace f4m_1429d4080 {
extern float DAT_1459da638;
extern float DAT_142c494e8;
extern float DAT_1459da644;

void FUN_1429d4080()
{
	DAT_1459da644 = DAT_142c494e8 * DAT_1459da638;
}
}   // namespace f4m_1429d4080

// @f4 0x1429d40a0
namespace f4m_1429d40a0 {
extern float DAT_143713ec0;
extern float DAT_1459da638;

void FUN_1429d40a0()
{
    DAT_1459da638 = DAT_143713ec0;
}
}   // namespace f4m_1429d40a0

// @f4 0x1429d40c0
namespace f4m_1429d40c0 {
extern unsigned char DAT_1459da630[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d40c0()
{
	FUN_1414a5bf0(DAT_1459da630, 0);
}
}   // namespace f4m_1429d40c0

// @f4 0x1429d40d0
namespace f4m_1429d40d0 {
extern float DAT_143713efc;
extern float DAT_1459da64c;

float FUN_1429d40d0()
{
    DAT_1459da64c = 1.0f / DAT_143713efc;
    return 1.0f / DAT_143713efc;
}
}   // namespace f4m_1429d40d0

// @f4 0x1429d40f0
namespace f4m_1429d40f0 {
extern float DAT_1459da644;
extern float DAT_1459da648;

void FUN_1429d40f0()
{
    DAT_1459da648 = DAT_1459da644;
}
}   // namespace f4m_1429d40f0

// @f4 0x1429d4110
namespace f4m_1429d4110 {
extern float DAT_1459da638;
extern float DAT_1459da63c;

void FUN_1429d4110()
{
    DAT_1459da63c = DAT_1459da638;
}
}   // namespace f4m_1429d4110

// @f4 0x1429d4130
namespace f4m_1429d4130 {
extern float DAT_1459da638;
extern float DAT_1459da640;

void FUN_1429d4130()
{
    DAT_1459da640 = DAT_1459da638;
}
}   // namespace f4m_1429d4130

// @f4 0x1429d4150
namespace f4m_1429d4150 {
extern void* DAT_143713f00;
extern void* DAT_142cb6668[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d720();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d4150()
{
	FUN_140151bd0(0x5f, &DAT_143713f00);
	DAT_143713f00 = DAT_142cb6668;
	FUN_142936bcc(FUN_142b6d720);
}
}   // namespace f4m_1429d4150

// @f4 0x1429d4180
namespace f4m_1429d4180 {
extern uint8_t DAT_142b6d750;
void* FUN_142936bcc(void*);

void* FUN_1429d4180(void) {
    return FUN_142936bcc(&DAT_142b6d750);
}
}   // namespace f4m_1429d4180

// @f4 0x1429d4190
namespace f4m_1429d4190 {
void DAT_142b6d7a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143713f10 is statically initialised with the `anonymous namespace'::MainStatusHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MainStatusHandler object.
int RegisterExitDestructor_MainStatusHandler()
{
    return FUN_142936bcc(DAT_142b6d7a0);
}
}   // namespace f4m_1429d4190

// @f4 0x1429d41a0
namespace f4m_1429d41a0 {
extern float DAT_1459da64c;
extern float DAT_1459da670;
extern float DAT_1459da674;
extern float DAT_1459da678;

void FUN_1429d41a0()
{
	DAT_1459da670 = DAT_1459da64c;
	DAT_1459da674 = DAT_1459da64c;
	DAT_1459da678 = DAT_1459da64c;
}
}   // namespace f4m_1429d41a0

// @f4 0x1429d41d0
namespace f4m_1429d41d0 {
extern float DAT_143713efc;
extern float DAT_1459da660;
extern float DAT_1459da664;
extern float DAT_1459da668;

void FUN_1429d41d0()
{
	DAT_1459da660 = DAT_143713efc;
	DAT_1459da664 = DAT_143713efc;
	DAT_1459da668 = DAT_143713efc;
}
}   // namespace f4m_1429d41d0

// @f4 0x1429d4200
namespace f4m_1429d4200 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6d7b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d4200() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6d7b0);
}
}   // namespace f4m_1429d4200

// @f4 0x1429d4230
namespace f4m_1429d4230 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d4230(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d4230

// @f4 0x1429d4240
namespace f4m_1429d4240 {
extern uint8_t DAT_142b6d810;
void* FUN_142936bcc(void*);

void* FUN_1429d4240(void) {
    return FUN_142936bcc(&DAT_142b6d810);
}
}   // namespace f4m_1429d4240

// @f4 0x1429d4250
namespace f4m_1429d4250 {
extern uint8_t DAT_142b6d820;
void* FUN_142936bcc(void*);

void* FUN_1429d4250(void) {
    return FUN_142936bcc(&DAT_142b6d820);
}
}   // namespace f4m_1429d4250

// @f4 0x1429d4260
namespace f4m_1429d4260 {
extern uint8_t DAT_142b6d830;
void* FUN_142936bcc(void*);

void* FUN_1429d4260(void) {
    return FUN_142936bcc(&DAT_142b6d830);
}
}   // namespace f4m_1429d4260

// @f4 0x1429d4270
namespace f4m_1429d4270 {
extern uint8_t DAT_142b6d840;
void* FUN_142936bcc(void*);

void* FUN_1429d4270(void) {
    return FUN_142936bcc(&DAT_142b6d840);
}
}   // namespace f4m_1429d4270

// @f4 0x1429d4280
namespace f4m_1429d4280 {
class BSFixedString;

extern BSFixedString DAT_1459da720;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6d850();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d4280()
{
    FUN_141b41d40(&DAT_1459da720, "Alias");
    FUN_142936bcc(FUN_142b6d850);
}
}   // namespace f4m_1429d4280

// @f4 0x1429d42b0
namespace f4m_1429d42b0 {
class BSFixedString;

extern BSFixedString DAT_1459da740;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6d860();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d42b0()
{
    FUN_141b41d40(&DAT_1459da740, "CurrentName");
    FUN_142936bcc(FUN_142b6d860);
}
}   // namespace f4m_1429d42b0

// @f4 0x1429d42e0
namespace f4m_1429d42e0 {
extern float DAT_1459da708;
extern float DAT_142c494e8;
extern float DAT_1459da714;

void FUN_1429d42e0()
{
	DAT_1459da714 = DAT_142c494e8 * DAT_1459da708;
}
}   // namespace f4m_1429d42e0

// @f4 0x1429d4300
namespace f4m_1429d4300 {
extern float DAT_143714098;
extern float DAT_1459da708;

void FUN_1429d4300()
{
    DAT_1459da708 = DAT_143714098;
}
}   // namespace f4m_1429d4300

// @f4 0x1429d4320
namespace f4m_1429d4320 {
extern unsigned char DAT_1459da700[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d4320()
{
	FUN_1414a5bf0(DAT_1459da700, 0);
}
}   // namespace f4m_1429d4320

// @f4 0x1429d4330
namespace f4m_1429d4330 {
class BSFixedString;

extern BSFixedString DAT_1459da728;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6d870();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d4330()
{
    FUN_141b41d40(&DAT_1459da728, "Global");
    FUN_142936bcc(FUN_142b6d870);
}
}   // namespace f4m_1429d4330

// @f4 0x1429d4360
namespace f4m_1429d4360 {
extern const char* DAT_1459da738;

void FUN_141b41d40(const char** storage, const char* text);
void FUN_142b6d880();
int FUN_142936bcc(void (*cleanup)());

int FUN_1429d4360()
{
    FUN_141b41d40(&DAT_1459da738, "Player");
    return FUN_142936bcc(FUN_142b6d880);
}
}   // namespace f4m_1429d4360

// @f4 0x1429d4390
namespace f4m_1429d4390 {
class BSFixedString;

extern BSFixedString DAT_1459da730;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6d890();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d4390()
{
    FUN_141b41d40(&DAT_1459da730, "Relationship");
    FUN_142936bcc(FUN_142b6d890);
}
}   // namespace f4m_1429d4390

// @f4 0x1429d43c0
namespace f4m_1429d43c0 {
extern float DAT_1437140d4;
extern float DAT_1459da71c;

float FUN_1429d43c0()
{
    DAT_1459da71c = 1.0f / DAT_1437140d4;
    return 1.0f / DAT_1437140d4;
}
}   // namespace f4m_1429d43c0

// @f4 0x1429d43e0
namespace f4m_1429d43e0 {
extern float DAT_1459da714;
extern float DAT_1459da718;

void FUN_1429d43e0()
{
    DAT_1459da718 = DAT_1459da714;
}
}   // namespace f4m_1429d43e0

// @f4 0x1429d4400
namespace f4m_1429d4400 {
extern float DAT_1459da708;
extern float DAT_1459da70c;

void FUN_1429d4400()
{
    DAT_1459da70c = DAT_1459da708;
}
}   // namespace f4m_1429d4400

// @f4 0x1429d4420
namespace f4m_1429d4420 {
extern float DAT_1459da708;
extern float DAT_1459da710;

void FUN_1429d4420()
{
    DAT_1459da710 = DAT_1459da708;
}
}   // namespace f4m_1429d4420

// @f4 0x1429d4440
namespace f4m_1429d4440 {
extern float DAT_1459da71c;
extern float DAT_1459da760;
extern float DAT_1459da764;
extern float DAT_1459da768;

void FUN_1429d4440()
{
	DAT_1459da760 = DAT_1459da71c;
	DAT_1459da764 = DAT_1459da71c;
	DAT_1459da768 = DAT_1459da71c;
}
}   // namespace f4m_1429d4440

// @f4 0x1429d4470
namespace f4m_1429d4470 {
extern float DAT_1437140d4;
extern float DAT_1459da750;
extern float DAT_1459da754;
extern float DAT_1459da758;

void FUN_1429d4470()
{
	DAT_1459da750 = DAT_1437140d4;
	DAT_1459da754 = DAT_1437140d4;
	DAT_1459da758 = DAT_1437140d4;
}
}   // namespace f4m_1429d4470

// @f4 0x1429d44a0
namespace f4m_1429d44a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6d8a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d44a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6d8a0);
}
}   // namespace f4m_1429d44a0

// @f4 0x1429d44d0
namespace f4m_1429d44d0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d44d0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d44d0

// @f4 0x1429d44e0
namespace f4m_1429d44e0 {
extern uint8_t DAT_142b6d900;
void* FUN_142936bcc(void*);

void* FUN_1429d44e0(void) {
    return FUN_142936bcc(&DAT_142b6d900);
}
}   // namespace f4m_1429d44e0

// @f4 0x1429d44f0
namespace f4m_1429d44f0 {
extern uint8_t DAT_142b6d910;
void* FUN_142936bcc(void*);

void* FUN_1429d44f0(void) {
    return FUN_142936bcc(&DAT_142b6d910);
}
}   // namespace f4m_1429d44f0

// @f4 0x1429d4500
namespace f4m_1429d4500 {
extern uint8_t DAT_142b6d920;
void* FUN_142936bcc(void*);

void* FUN_1429d4500(void) {
    return FUN_142936bcc(&DAT_142b6d920);
}
}   // namespace f4m_1429d4500

// @f4 0x1429d4510
namespace f4m_1429d4510 {
extern float DAT_1459da778;
extern float DAT_142c494e8;
extern float DAT_1459da784;

void FUN_1429d4510()
{
	DAT_1459da784 = DAT_142c494e8 * DAT_1459da778;
}
}   // namespace f4m_1429d4510

// @f4 0x1429d4530
namespace f4m_1429d4530 {
extern float DAT_1437140d8;
extern float DAT_1459da778;

void FUN_1429d4530()
{
    DAT_1459da778 = DAT_1437140d8;
}
}   // namespace f4m_1429d4530

// @f4 0x1429d4550
namespace f4m_1429d4550 {
extern unsigned char DAT_1459da770[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d4550()
{
	FUN_1414a5bf0(DAT_1459da770, 0);
}
}   // namespace f4m_1429d4550

// @f4 0x1429d4560
namespace f4m_1429d4560 {
extern float DAT_14371410c;
extern float DAT_1459da78c;

float FUN_1429d4560()
{
    DAT_1459da78c = 1.0f / DAT_14371410c;
    return 1.0f / DAT_14371410c;
}
}   // namespace f4m_1429d4560

// @f4 0x1429d4580
namespace f4m_1429d4580 {
extern float DAT_1459da784;
extern float DAT_1459da788;

void FUN_1429d4580()
{
    DAT_1459da788 = DAT_1459da784;
}
}   // namespace f4m_1429d4580

// @f4 0x1429d45a0
namespace f4m_1429d45a0 {
extern float DAT_1459da778;
extern float DAT_1459da77c;

void FUN_1429d45a0()
{
    DAT_1459da77c = DAT_1459da778;
}
}   // namespace f4m_1429d45a0

// @f4 0x1429d45c0
namespace f4m_1429d45c0 {
extern float DAT_1459da778;
extern float DAT_1459da780;

void FUN_1429d45c0()
{
    DAT_1459da780 = DAT_1459da778;
}
}   // namespace f4m_1429d45c0

// @f4 0x1429d4640
namespace f4m_1429d4640 {
extern float DAT_1459da78c;
extern float DAT_1459da7a0;
extern float DAT_1459da7a4;
extern float DAT_1459da7a8;

void FUN_1429d4640()
{
	DAT_1459da7a0 = DAT_1459da78c;
	DAT_1459da7a4 = DAT_1459da78c;
	DAT_1459da7a8 = DAT_1459da78c;
}
}   // namespace f4m_1429d4640

// @f4 0x1429d4670
namespace f4m_1429d4670 {
extern float DAT_14371410c;
extern float DAT_1459da790;
extern float DAT_1459da794;
extern float DAT_1459da798;

void FUN_1429d4670()
{
	DAT_1459da790 = DAT_14371410c;
	DAT_1459da794 = DAT_14371410c;
	DAT_1459da798 = DAT_14371410c;
}
}   // namespace f4m_1429d4670

// @f4 0x1429d46a0
namespace f4m_1429d46a0 {
extern uint8_t DAT_142b6da60;
void* FUN_142936bcc(void*);

void* FUN_1429d46a0(void) {
    return FUN_142936bcc(&DAT_142b6da60);
}
}   // namespace f4m_1429d46a0

// @f4 0x1429d46b0
namespace f4m_1429d46b0 {
extern uint8_t DAT_142b6da70;
void* FUN_142936bcc(void*);

void* FUN_1429d46b0(void) {
    return FUN_142936bcc(&DAT_142b6da70);
}
}   // namespace f4m_1429d46b0

// @f4 0x1429d46c0
namespace f4m_1429d46c0 {
extern uint8_t DAT_142b6da80;
void* FUN_142936bcc(void*);

void* FUN_1429d46c0(void) {
    return FUN_142936bcc(&DAT_142b6da80);
}
}   // namespace f4m_1429d46c0

// @f4 0x1429d46d0
namespace f4m_1429d46d0 {
extern uint8_t DAT_142b6da90;
void* FUN_142936bcc(void*);

void* FUN_1429d46d0(void) {
    return FUN_142936bcc(&DAT_142b6da90);
}
}   // namespace f4m_1429d46d0

// @f4 0x1429d46e0
namespace f4m_1429d46e0 {
extern uint8_t DAT_142b6daa0;
void* FUN_142936bcc(void*);

void* FUN_1429d46e0(void) {
    return FUN_142936bcc(&DAT_142b6daa0);
}
}   // namespace f4m_1429d46e0

// @f4 0x1429d46f0
namespace f4m_1429d46f0 {
extern uint8_t DAT_142b6dab0;
void* FUN_142936bcc(void*);

void* FUN_1429d46f0(void) {
    return FUN_142936bcc(&DAT_142b6dab0);
}
}   // namespace f4m_1429d46f0

// @f4 0x1429d4700
namespace f4m_1429d4700 {
extern uint8_t DAT_142b6dac0;
void* FUN_142936bcc(void*);

void* FUN_1429d4700(void) {
    return FUN_142936bcc(&DAT_142b6dac0);
}
}   // namespace f4m_1429d4700

// @f4 0x1429d4710
namespace f4m_1429d4710 {
extern uint8_t DAT_142b6dad0;
void* FUN_142936bcc(void*);

void* FUN_1429d4710(void) {
    return FUN_142936bcc(&DAT_142b6dad0);
}
}   // namespace f4m_1429d4710

// @f4 0x1429d4720
namespace f4m_1429d4720 {
extern uint8_t DAT_142b6dae0;
void* FUN_142936bcc(void*);

void* FUN_1429d4720(void) {
    return FUN_142936bcc(&DAT_142b6dae0);
}
}   // namespace f4m_1429d4720

// @f4 0x1429d4730
namespace f4m_1429d4730 {
extern uint8_t DAT_142b6daf0;
void* FUN_142936bcc(void*);

void* FUN_1429d4730(void) {
    return FUN_142936bcc(&DAT_142b6daf0);
}
}   // namespace f4m_1429d4730

// @f4 0x1429d4740
namespace f4m_1429d4740 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6db00();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d4740() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6db00);
}
}   // namespace f4m_1429d4740

// @f4 0x1429d4770
namespace f4m_1429d4770 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d4770(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d4770

// @f4 0x1429d4780
namespace f4m_1429d4780 {
extern uint8_t DAT_142b6db60;
void* FUN_142936bcc(void*);

void* FUN_1429d4780(void) {
    return FUN_142936bcc(&DAT_142b6db60);
}
}   // namespace f4m_1429d4780

// @f4 0x1429d4790
namespace f4m_1429d4790 {
extern uint8_t DAT_142b6db70;
void* FUN_142936bcc(void*);

void* FUN_1429d4790(void) {
    return FUN_142936bcc(&DAT_142b6db70);
}
}   // namespace f4m_1429d4790

// @f4 0x1429d47a0
namespace f4m_1429d47a0 {
extern uint8_t DAT_142b6db80;
void* FUN_142936bcc(void*);

void* FUN_1429d47a0(void) {
    return FUN_142936bcc(&DAT_142b6db80);
}
}   // namespace f4m_1429d47a0

// @f4 0x1429d47b0
namespace f4m_1429d47b0 {
extern uint8_t DAT_142b6db90;
void* FUN_142936bcc(void*);

void* FUN_1429d47b0(void) {
    return FUN_142936bcc(&DAT_142b6db90);
}
}   // namespace f4m_1429d47b0

// @f4 0x1429d47c0
namespace f4m_1429d47c0 {
extern uint8_t DAT_142b6dba0;
void* FUN_142936bcc(void*);

void* FUN_1429d47c0(void) {
    return FUN_142936bcc(&DAT_142b6dba0);
}
}   // namespace f4m_1429d47c0

// @f4 0x1429d47d0
namespace f4m_1429d47d0 {
extern uint8_t DAT_142b6dbb0;
void* FUN_142936bcc(void*);

void* FUN_1429d47d0(void) {
    return FUN_142936bcc(&DAT_142b6dbb0);
}
}   // namespace f4m_1429d47d0

// @f4 0x1429d47e0
namespace f4m_1429d47e0 {
extern unsigned char DAT_1459da838[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6dbc0();

void FUN_1429d47e0()
{
    FUN_141b41d40(DAT_1459da838, "Ref");
    FUN_142936bcc(FUN_142b6dbc0);
}
}   // namespace f4m_1429d47e0

// @f4 0x1429d4810
namespace f4m_1429d4810 {
extern uint8_t DAT_142b6dbd0;
void* FUN_142936bcc(void*);

void* FUN_1429d4810(void) {
    return FUN_142936bcc(&DAT_142b6dbd0);
}
}   // namespace f4m_1429d4810

// @f4 0x1429d4820
namespace f4m_1429d4820 {
extern uint8_t DAT_142b6dbe0;
void* FUN_142936bcc(void*);

void* FUN_1429d4820(void) {
    return FUN_142936bcc(&DAT_142b6dbe0);
}
}   // namespace f4m_1429d4820

// @f4 0x1429d4830
namespace f4m_1429d4830 {
extern float DAT_1459da818;
extern float DAT_142c494e8;
extern float DAT_1459da824;

void FUN_1429d4830()
{
	DAT_1459da824 = DAT_142c494e8 * DAT_1459da818;
}
}   // namespace f4m_1429d4830

// @f4 0x1429d4850
namespace f4m_1429d4850 {
extern float DAT_143714128;
extern float DAT_1459da818;

void FUN_1429d4850()
{
    DAT_1459da818 = DAT_143714128;
}
}   // namespace f4m_1429d4850

// @f4 0x1429d4870
namespace f4m_1429d4870 {
extern unsigned char DAT_1459da810[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d4870()
{
	FUN_1414a5bf0(DAT_1459da810, 0);
}
}   // namespace f4m_1429d4870

// @f4 0x1429d4880
namespace f4m_1429d4880 {
extern float DAT_143714344;
extern float DAT_1459da82c;

float FUN_1429d4880()
{
    DAT_1459da82c = 1.0f / DAT_143714344;
    return 1.0f / DAT_143714344;
}
}   // namespace f4m_1429d4880

// @f4 0x1429d48a0
namespace f4m_1429d48a0 {
extern float DAT_1459da824;
extern float DAT_1459da828;

void FUN_1429d48a0()
{
    DAT_1459da828 = DAT_1459da824;
}
}   // namespace f4m_1429d48a0

// @f4 0x1429d48c0
namespace f4m_1429d48c0 {
extern float DAT_1459da824;
extern float DAT_1459da830;

void FUN_1429d48c0()
{
    DAT_1459da830 = DAT_1459da824;
}
}   // namespace f4m_1429d48c0

// @f4 0x1429d48e0
namespace f4m_1429d48e0 {
extern float DAT_1459da818;
extern float DAT_1459da81c;

void FUN_1429d48e0()
{
    DAT_1459da81c = DAT_1459da818;
}
}   // namespace f4m_1429d48e0

// @f4 0x1429d4900
namespace f4m_1429d4900 {
extern float DAT_1459da818;
extern float DAT_1459da820;

void FUN_1429d4900()
{
    DAT_1459da820 = DAT_1459da818;
}
}   // namespace f4m_1429d4900

// @f4 0x1429d4920
namespace f4m_1429d4920 {
extern float DAT_1459da82c;
extern float DAT_1459da850;
extern float DAT_1459da854;
extern float DAT_1459da858;

void FUN_1429d4920()
{
	DAT_1459da850 = DAT_1459da82c;
	DAT_1459da854 = DAT_1459da82c;
	DAT_1459da858 = DAT_1459da82c;
}
}   // namespace f4m_1429d4920

// @f4 0x1429d4950
namespace f4m_1429d4950 {
extern float DAT_143714344;
extern float DAT_1459da840;
extern float DAT_1459da844;
extern float DAT_1459da848;

void FUN_1429d4950()
{
	DAT_1459da840 = DAT_143714344;
	DAT_1459da844 = DAT_143714344;
	DAT_1459da848 = DAT_143714344;
}
}   // namespace f4m_1429d4950

// @f4 0x1429d4980
namespace f4m_1429d4980 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6dbf0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d4980() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6dbf0);
}
}   // namespace f4m_1429d4980

// @f4 0x1429d49b0
namespace f4m_1429d49b0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d49b0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d49b0

// @f4 0x1429d49c0
namespace f4m_1429d49c0 {
extern uint8_t DAT_142b6dc50;
void* FUN_142936bcc(void*);

void* FUN_1429d49c0(void) {
    return FUN_142936bcc(&DAT_142b6dc50);
}
}   // namespace f4m_1429d49c0

// @f4 0x1429d49d0
namespace f4m_1429d49d0 {
extern uint8_t DAT_142b6dc60;
void* FUN_142936bcc(void*);

void* FUN_1429d49d0(void) {
    return FUN_142936bcc(&DAT_142b6dc60);
}
}   // namespace f4m_1429d49d0

// @f4 0x1429d49e0
namespace f4m_1429d49e0 {
extern uint8_t DAT_142b6dc70;
void* FUN_142936bcc(void*);

void* FUN_1429d49e0(void) {
    return FUN_142936bcc(&DAT_142b6dc70);
}
}   // namespace f4m_1429d49e0

// @f4 0x1429d49f0
namespace f4m_1429d49f0 {
extern uint8_t DAT_142b6dc80;
void* FUN_142936bcc(void*);

void* FUN_1429d49f0(void) {
    return FUN_142936bcc(&DAT_142b6dc80);
}
}   // namespace f4m_1429d49f0

// @f4 0x1429d4a00
namespace f4m_1429d4a00 {
extern float DAT_1459da878;
extern float DAT_142c494e8;
extern float DAT_1459da884;

void FUN_1429d4a00()
{
	DAT_1459da884 = DAT_142c494e8 * DAT_1459da878;
}
}   // namespace f4m_1429d4a00

// @f4 0x1429d4a20
namespace f4m_1429d4a20 {
extern float DAT_1437144e8;
extern float DAT_1459da878;

void FUN_1429d4a20()
{
    DAT_1459da878 = DAT_1437144e8;
}
}   // namespace f4m_1429d4a20

// @f4 0x1429d4a40
namespace f4m_1429d4a40 {
extern unsigned char DAT_1459da870[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d4a40()
{
	FUN_1414a5bf0(DAT_1459da870, 0);
}
}   // namespace f4m_1429d4a40

// @f4 0x1429d4a50
namespace f4m_1429d4a50 {
extern float DAT_14371455c;
extern float DAT_1459da88c;

float FUN_1429d4a50()
{
    DAT_1459da88c = 1.0f / DAT_14371455c;
    return 1.0f / DAT_14371455c;
}
}   // namespace f4m_1429d4a50

// @f4 0x1429d4a70
namespace f4m_1429d4a70 {
extern float DAT_1459da884;
extern float DAT_1459da888;

void FUN_1429d4a70()
{
    DAT_1459da888 = DAT_1459da884;
}
}   // namespace f4m_1429d4a70

// @f4 0x1429d4a90
namespace f4m_1429d4a90 {
extern float DAT_1459da878;
extern float DAT_1459da87c;

void FUN_1429d4a90()
{
    DAT_1459da87c = DAT_1459da878;
}
}   // namespace f4m_1429d4a90

// @f4 0x1429d4ab0
namespace f4m_1429d4ab0 {
extern float DAT_1459da878;
extern float DAT_1459da880;

void FUN_1429d4ab0()
{
    DAT_1459da880 = DAT_1459da878;
}
}   // namespace f4m_1429d4ab0

// @f4 0x1429d4ad0
namespace f4m_1429d4ad0 {
extern void* DAT_143714520;
extern void* DAT_142cb6f88[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6dc90();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d4ad0()
{
	FUN_140151bd0(0x7d, &DAT_143714520);
	DAT_143714520 = DAT_142cb6f88;
	FUN_142936bcc(FUN_142b6dc90);
}
}   // namespace f4m_1429d4ad0

// @f4 0x1429d4b00
namespace f4m_1429d4b00 {
extern float DAT_1459da88c;
extern float DAT_1459da8a0;
extern float DAT_1459da8a4;
extern float DAT_1459da8a8;

void FUN_1429d4b00()
{
	DAT_1459da8a0 = DAT_1459da88c;
	DAT_1459da8a4 = DAT_1459da88c;
	DAT_1459da8a8 = DAT_1459da88c;
}
}   // namespace f4m_1429d4b00

// @f4 0x1429d4b30
namespace f4m_1429d4b30 {
extern float DAT_14371455c;
extern float DAT_1459da890;
extern float DAT_1459da894;
extern float DAT_1459da898;

void FUN_1429d4b30()
{
	DAT_1459da890 = DAT_14371455c;
	DAT_1459da894 = DAT_14371455c;
	DAT_1459da898 = DAT_14371455c;
}
}   // namespace f4m_1429d4b30

// @f4 0x1429d4b60
namespace f4m_1429d4b60 {
extern uint8_t DAT_142b6dcc0;
void* FUN_142936bcc(void*);

void* FUN_1429d4b60(void) {
    return FUN_142936bcc(&DAT_142b6dcc0);
}
}   // namespace f4m_1429d4b60

// @f4 0x1429d4b70
namespace f4m_1429d4b70 {
extern uint8_t DAT_142b6dcd0;
void* FUN_142936bcc(void*);

void* FUN_1429d4b70(void) {
    return FUN_142936bcc(&DAT_142b6dcd0);
}
}   // namespace f4m_1429d4b70

// @f4 0x1429d4b80
namespace f4m_1429d4b80 {
extern uint8_t DAT_142b6dce0;
void* FUN_142936bcc(void*);

void* FUN_1429d4b80(void) {
    return FUN_142936bcc(&DAT_142b6dce0);
}
}   // namespace f4m_1429d4b80

// @f4 0x1429d4b90
namespace f4m_1429d4b90 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6dcf0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d4b90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6dcf0);
}
}   // namespace f4m_1429d4b90

// @f4 0x1429d4bc0
namespace f4m_1429d4bc0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d4bc0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d4bc0

// @f4 0x1429d4bd0
namespace f4m_1429d4bd0 {
// The three 16-byte blocks hold a lone unit float at offsets 0, 4 and 8
// respectively; the remaining words are cleared.
union InitWord {
    uint64_t all;
    struct { float lo; float hi; } half;
};

struct InitBlock {
    InitWord first;
    InitWord second;
};

extern InitBlock DAT_1458d0810;
extern InitBlock DAT_1458d0820;
extern InitBlock DAT_1458d0830;

void FUN_1429d4bd0()
{
    DAT_1458d0810.first.all = 0;
    DAT_1458d0820.first.all = 0;
    DAT_1458d0830.second.all = 0;

    DAT_1458d0810.first.half.lo = 1.0f;
    DAT_1458d0820.first.half.hi = 1.0f;
    DAT_1458d0830.second.half.lo = 1.0f;

    DAT_1458d0810.second.all = 0;
    DAT_1458d0820.second.all = 0;
    DAT_1458d0830.first.all = 0;
}
}   // namespace f4m_1429d4bd0

// @f4 0x1429d4c20
namespace f4m_1429d4c20 {
extern uint8_t DAT_142b6dd50;
void* FUN_142936bcc(void*);

void* FUN_1429d4c20(void) {
    return FUN_142936bcc(&DAT_142b6dd50);
}
}   // namespace f4m_1429d4c20

// @f4 0x1429d4c30
namespace f4m_1429d4c30 {
extern uint8_t DAT_142b6dd60;
void* FUN_142936bcc(void*);

void* FUN_1429d4c30(void) {
    return FUN_142936bcc(&DAT_142b6dd60);
}
}   // namespace f4m_1429d4c30

// @f4 0x1429d4c40
namespace f4m_1429d4c40 {
extern uint8_t DAT_142b6dd70;
void* FUN_142936bcc(void*);

void* FUN_1429d4c40(void) {
    return FUN_142936bcc(&DAT_142b6dd70);
}
}   // namespace f4m_1429d4c40

// @f4 0x1429d4c50
namespace f4m_1429d4c50 {
extern uint8_t DAT_142b6dd80;
void* FUN_142936bcc(void*);

void* FUN_1429d4c50(void) {
    return FUN_142936bcc(&DAT_142b6dd80);
}
}   // namespace f4m_1429d4c50

// @f4 0x1429d4c60
namespace f4m_1429d4c60 {
extern uint8_t DAT_142b6dd90;
void* FUN_142936bcc(void*);

void* FUN_1429d4c60(void) {
    return FUN_142936bcc(&DAT_142b6dd90);
}
}   // namespace f4m_1429d4c60

// @f4 0x1429d4c70
namespace f4m_1429d4c70 {
extern uint8_t DAT_142b6dda0;
void* FUN_142936bcc(void*);

void* FUN_1429d4c70(void) {
    return FUN_142936bcc(&DAT_142b6dda0);
}
}   // namespace f4m_1429d4c70

// @f4 0x1429d4c80
namespace f4m_1429d4c80 {
extern uint8_t DAT_142b6ddb0;
void* FUN_142936bcc(void*);

void* FUN_1429d4c80(void) {
    return FUN_142936bcc(&DAT_142b6ddb0);
}
}   // namespace f4m_1429d4c80

// @f4 0x1429d4c90
namespace f4m_1429d4c90 {
extern uint8_t DAT_142b6ddc0;
void* FUN_142936bcc(void*);

void* FUN_1429d4c90(void) {
    return FUN_142936bcc(&DAT_142b6ddc0);
}
}   // namespace f4m_1429d4c90

// @f4 0x1429d4ca0
namespace f4m_1429d4ca0 {
class BSFixedString;

extern BSFixedString DAT_1459da8e0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6ddd0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d4ca0()
{
    FUN_141b41d40(&DAT_1459da8e0, "SceneResults");
    FUN_142936bcc(FUN_142b6ddd0);
}
}   // namespace f4m_1429d4ca0

// @f4 0x1429d4cd0
namespace f4m_1429d4cd0 {
extern float DAT_1459da8c4;
extern float DAT_142c494e8;
extern float DAT_1459da8d0;

void FUN_1429d4cd0()
{
	DAT_1459da8d0 = DAT_142c494e8 * DAT_1459da8c4;
}
}   // namespace f4m_1429d4cd0

// @f4 0x1429d4cf0
namespace f4m_1429d4cf0 {
extern float DAT_143714654;
extern float DAT_1459da8c4;

void FUN_1429d4cf0()
{
    DAT_1459da8c4 = DAT_143714654;
}
}   // namespace f4m_1429d4cf0

// @f4 0x1429d4d10
namespace f4m_1429d4d10 {
extern unsigned char DAT_1459da8b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d4d10()
{
	FUN_1414a5bf0(DAT_1459da8b8, 0);
}
}   // namespace f4m_1429d4d10

// @f4 0x1429d4d20
namespace f4m_1429d4d20 {
extern float DAT_143714754;
extern float DAT_1459da8c0;

float FUN_1429d4d20()
{
    DAT_1459da8c0 = 1.0f / DAT_143714754;
    return 1.0f / DAT_143714754;
}
}   // namespace f4m_1429d4d20

// @f4 0x1429d4d40
namespace f4m_1429d4d40 {
extern float DAT_1459da8d0;
extern float DAT_1459da8d4;

void FUN_1429d4d40()
{
    DAT_1459da8d4 = DAT_1459da8d0;
}
}   // namespace f4m_1429d4d40

// @f4 0x1429d4d60
namespace f4m_1429d4d60 {
extern float DAT_1459da8d0;
extern float DAT_1459da8d8;

void FUN_1429d4d60()
{
    DAT_1459da8d8 = DAT_1459da8d0;
}
}   // namespace f4m_1429d4d60

// @f4 0x1429d4d80
namespace f4m_1429d4d80 {
extern float DAT_1459da8c4;
extern float DAT_1459da8c8;

void FUN_1429d4d80()
{
    DAT_1459da8c8 = DAT_1459da8c4;
}
}   // namespace f4m_1429d4d80

// @f4 0x1429d4da0
namespace f4m_1429d4da0 {
extern float DAT_1459da8c4;
extern float DAT_1459da8cc;

void FUN_1429d4da0()
{
    DAT_1459da8cc = DAT_1459da8c4;
}
}   // namespace f4m_1429d4da0

// @f4 0x1429d4dc0
namespace f4m_1429d4dc0 {
extern char DAT_143714788;
void FUN_140151bd0(unsigned char type, void *factory);
void FUN_142b6dde0();
void FUN_142936bcc(void (*callback)());

void FUN_1429d4dc0()
{
    FUN_140151bd0(0x7e, &DAT_143714788);
    FUN_142936bcc(FUN_142b6dde0);
}
}   // namespace f4m_1429d4dc0

// @f4 0x1429d4df0
namespace f4m_1429d4df0 {
const char* FUN_141b41fe0(void* name);
void FUN_140434400(void* factory);
int FUN_142936bcc(void (*handler)());
void FUN_142b6de10();

extern char DAT_1459da8e0;
extern void* DAT_1459da8f0;
extern char DAT_1459da8f8[0x50];
extern void* DAT_1459da948;
extern void* DAT_142cb7420[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void FUN_1429d4df0()
{
    const char* name = FUN_141b41fe0(&DAT_1459da8e0);
    DAT_1459da8f0 = DAT_142cb7420;
    DAT_1459da948 = 0;
    strncpy_s(DAT_1459da8f8, 0x50, name, 0x4f);
    FUN_140434400(&DAT_1459da8f0);
    FUN_142936bcc(FUN_142b6de10);
}
}   // namespace f4m_1429d4df0

// @f4 0x1429d4e50
namespace f4m_1429d4e50 {
extern float DAT_1459da8c0;
extern float DAT_1459da960;
extern float DAT_1459da964;
extern float DAT_1459da968;

// Copies one float constant into three consecutive float globals.
void FUN_1429d4e50()
{
    float value = DAT_1459da8c0;
    DAT_1459da960 = value;
    DAT_1459da964 = value;
    DAT_1459da968 = value;
}
}   // namespace f4m_1429d4e50

// @f4 0x1429d4e80
namespace f4m_1429d4e80 {
extern float DAT_143714754;
extern float DAT_1459da950;
extern float DAT_1459da954;
extern float DAT_1459da958;

void FUN_1429d4e80()
{
	DAT_1459da950 = DAT_143714754;
	DAT_1459da954 = DAT_143714754;
	DAT_1459da958 = DAT_143714754;
}
}   // namespace f4m_1429d4e80

// @f4 0x1429d4eb0
namespace f4m_1429d4eb0 {
extern uint8_t DAT_142b6de40;
void* FUN_142936bcc(void*);

void* FUN_1429d4eb0(void) {
    return FUN_142936bcc(&DAT_142b6de40);
}
}   // namespace f4m_1429d4eb0

// @f4 0x1429d4ec0
namespace f4m_1429d4ec0 {
extern uint8_t DAT_142b6de50;
void* FUN_142936bcc(void*);

void* FUN_1429d4ec0(void) {
    return FUN_142936bcc(&DAT_142b6de50);
}
}   // namespace f4m_1429d4ec0

// @f4 0x1429d4ed0
namespace f4m_1429d4ed0 {
extern unsigned char DAT_1459da970[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d4ed0()
{
	FUN_1414a5bf0(DAT_1459da970, 0);
}
}   // namespace f4m_1429d4ed0

// @f4 0x1429d4ee0
namespace f4m_1429d4ee0 {
void FUN_142936bcc(void (*callback)());
void FUN_142b6de60();
extern uint64_t DAT_1438cd038;

// Clears the first quadword of each 16-byte entry in the table, walking
// downward through 0x200000 entries, then hands the completion callback
// to the registrar.
void FUN_1429d4ee0() {
    int remaining = 0x1fffff;
    uint64_t* entry = &DAT_1438cd038;
    do {
        --remaining;
        *entry = 0;
        entry += 2;
    } while (remaining >= 0);
    FUN_142936bcc(FUN_142b6de60);
}
}   // namespace f4m_1429d4ee0

// @f4 0x1429d4f10
namespace f4m_1429d4f10 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d4f10(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d4f10

// @f4 0x1429d4f20
namespace f4m_1429d4f20 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d4f20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d4f20

// @f4 0x1429d4f70
namespace f4m_1429d4f70 {
extern uint8_t DAT_142b6dec0;
void* FUN_142936bcc(void*);

void* FUN_1429d4f70(void) {
    return FUN_142936bcc(&DAT_142b6dec0);
}
}   // namespace f4m_1429d4f70

// @f4 0x1429d4f80
namespace f4m_1429d4f80 {
extern uint8_t DAT_142b6ded0;
void* FUN_142936bcc(void*);

void* FUN_1429d4f80(void) {
    return FUN_142936bcc(&DAT_142b6ded0);
}
}   // namespace f4m_1429d4f80

// @f4 0x1429d4f90
namespace f4m_1429d4f90 {
extern uint8_t DAT_142b6dee0;
void* FUN_142936bcc(void*);

void* FUN_1429d4f90(void) {
    return FUN_142936bcc(&DAT_142b6dee0);
}
}   // namespace f4m_1429d4f90

// @f4 0x1429d4fa0
namespace f4m_1429d4fa0 {
extern uint8_t DAT_142b6def0;
void* FUN_142936bcc(void*);

void* FUN_1429d4fa0(void) {
    return FUN_142936bcc(&DAT_142b6def0);
}
}   // namespace f4m_1429d4fa0

// @f4 0x1429d4fb0
namespace f4m_1429d4fb0 {
extern uint8_t DAT_142b6df00;
void* FUN_142936bcc(void*);

void* FUN_1429d4fb0(void) {
    return FUN_142936bcc(&DAT_142b6df00);
}
}   // namespace f4m_1429d4fb0

// @f4 0x1429d4fc0
namespace f4m_1429d4fc0 {
extern float DAT_1459da98c;
extern float DAT_142c494e8;
extern float DAT_1459da988;

void FUN_1429d4fc0()
{
	DAT_1459da988 = DAT_142c494e8 * DAT_1459da98c;
}
}   // namespace f4m_1429d4fc0

// @f4 0x1429d4fe0
namespace f4m_1429d4fe0 {
extern float DAT_143714970;
extern float DAT_1459da98c;

void FUN_1429d4fe0()
{
    DAT_1459da98c = DAT_143714970;
}
}   // namespace f4m_1429d4fe0
