// src/f4staging/f4blk_142ad0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ad4020
namespace f4m_142ad4020 {
class BSFixedString;
extern BSFixedString DAT_145adcf58;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7880();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4020()
{
    FUN_141b41d40(&DAT_145adcf58, "ScriptObject");
    FUN_142936bcc(FUN_142bf7880);
}
}   // namespace f4m_142ad4020

// @f4 0x142ad4050
namespace f4m_142ad4050 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adcf38[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7890();

void FUN_142ad4050()
{
    FUN_141b41d40(DAT_145adcf38, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7890);
}
}   // namespace f4m_142ad4050

// @f4 0x142ad4080
namespace f4m_142ad4080 {
class BSFixedString;
extern BSFixedString DAT_145adcf68;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf78a0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4080()
{
    FUN_141b41d40(&DAT_145adcf68, "None");
    FUN_142936bcc(FUN_142bf78a0);
}
}   // namespace f4m_142ad4080

// @f4 0x142ad40b0
namespace f4m_142ad40b0 {
class BSFixedString;
extern BSFixedString DAT_145adcf50;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf78b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad40b0()
{
    FUN_141b41d40(&DAT_145adcf50, "self");
    FUN_142936bcc(FUN_142bf78b0);
}
}   // namespace f4m_142ad40b0

// @f4 0x142ad40e0
namespace f4m_142ad40e0 {
class BSFixedString;
extern BSFixedString DAT_145adcf48;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf78c0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad40e0()
{
    FUN_141b41d40(&DAT_145adcf48, "::State");
    FUN_142936bcc(FUN_142bf78c0);
}
}   // namespace f4m_142ad40e0

// @f4 0x142ad4110
namespace f4m_142ad4110 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adcf40[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf78d0();

void FUN_142ad4110()
{
    FUN_141b41d40(DAT_145adcf40, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf78d0);
}
}   // namespace f4m_142ad4110

// @f4 0x142ad4140
namespace f4m_142ad4140 {
class BSFixedString;
extern BSFixedString DAT_145adcf70;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf78e0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4140()
{
    FUN_141b41d40(&DAT_145adcf70, "<uninitialized>");
    FUN_142936bcc(FUN_142bf78e0);
}
}   // namespace f4m_142ad4140

// @f4 0x142ad4170
namespace f4m_142ad4170 {
class BSFixedString;
extern BSFixedString DAT_145adcf60;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf78f0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4170()
{
    FUN_141b41d40(&DAT_145adcf60, "??");
    FUN_142936bcc(FUN_142bf78f0);
}
}   // namespace f4m_142ad4170

// @f4 0x142ad41c0
namespace f4m_142ad41c0 {
extern unsigned char DAT_145adcf80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad41c0()
{
	FUN_1414a5bf0(DAT_145adcf80, 0);
}
}   // namespace f4m_142ad41c0

// @f4 0x142ad41d0
namespace f4m_142ad41d0 {
class BSFixedString;
extern BSFixedString DAT_145adcfc0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7920();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad41d0()
{
    FUN_141b41d40(&DAT_145adcfc0, "OnAliasShutdown");
    FUN_142936bcc(FUN_142bf7920);
}
}   // namespace f4m_142ad41d0

// @f4 0x142ad4200
namespace f4m_142ad4200 {
class BSFixedString;
extern BSFixedString DAT_145adcfc8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7930();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4200()
{
    FUN_141b41d40(&DAT_145adcfc8, "OnQuestShutdown");
    FUN_142936bcc(FUN_142bf7930);
}
}   // namespace f4m_142ad4200

// @f4 0x142ad4230
namespace f4m_142ad4230 {
extern float DAT_143810680;
extern float DAT_145adcf88;

// Derives one global setting from another at startup.
void FUN_142ad4230()
{
    DAT_145adcf88 = 1.0f / DAT_143810680;
}
}   // namespace f4m_142ad4230

// @f4 0x142ad4250
namespace f4m_142ad4250 {
class BSFixedString;
extern BSFixedString DAT_145adcfb0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7940();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4250()
{
    FUN_141b41d40(&DAT_145adcfb0, "ScriptObject");
    FUN_142936bcc(FUN_142bf7940);
}
}   // namespace f4m_142ad4250

// @f4 0x142ad4280
namespace f4m_142ad4280 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adcf90[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7950();

void FUN_142ad4280()
{
    FUN_141b41d40(DAT_145adcf90, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7950);
}
}   // namespace f4m_142ad4280

// @f4 0x142ad42b0
namespace f4m_142ad42b0 {
class BSFixedString;
extern BSFixedString DAT_145adcfa8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7960();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad42b0()
{
    FUN_141b41d40(&DAT_145adcfa8, "self");
    FUN_142936bcc(FUN_142bf7960);
}
}   // namespace f4m_142ad42b0

// @f4 0x142ad42e0
namespace f4m_142ad42e0 {
class BSFixedString;
extern BSFixedString DAT_145adcfa0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7970();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad42e0()
{
    FUN_141b41d40(&DAT_145adcfa0, "::State");
    FUN_142936bcc(FUN_142bf7970);
}
}   // namespace f4m_142ad42e0

// @f4 0x142ad4310
namespace f4m_142ad4310 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adcf98[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7980();

void FUN_142ad4310()
{
    FUN_141b41d40(DAT_145adcf98, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7980);
}
}   // namespace f4m_142ad4310

// @f4 0x142ad4340
namespace f4m_142ad4340 {
class BSFixedString;
extern BSFixedString DAT_145adcfb8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7990();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4340()
{
    FUN_141b41d40(&DAT_145adcfb8, "conditional");
    FUN_142936bcc(FUN_142bf7990);
}
}   // namespace f4m_142ad4340

// @f4 0x142ad4370
namespace f4m_142ad4370 {
extern float DAT_145adcf88;
extern float DAT_145adcfe0;
extern float DAT_145adcfe4;
extern float DAT_145adcfe8;

// Static initializer: sets all three components of the vector to the same scale.
void FUN_142ad4370()
{
    DAT_145adcfe0 = DAT_145adcf88;
    DAT_145adcfe4 = DAT_145adcf88;
    DAT_145adcfe8 = DAT_145adcf88;
}
}   // namespace f4m_142ad4370

// @f4 0x142ad43a0
namespace f4m_142ad43a0 {
extern float DAT_143810680;
extern float DAT_145adcfd0;
extern float DAT_145adcfd4;
extern float DAT_145adcfd8;

void FUN_142ad43a0()
{
	DAT_145adcfd0 = DAT_143810680;
	DAT_145adcfd4 = DAT_143810680;
	DAT_145adcfd8 = DAT_143810680;
}
}   // namespace f4m_142ad43a0

// @f4 0x142ad43d0
namespace f4m_142ad43d0 {
class BSFixedString;
extern BSFixedString DAT_145add018;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf79a0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad43d0()
{
    FUN_141b41d40(&DAT_145add018, "ScriptObject");
    FUN_142936bcc(FUN_142bf79a0);
}
}   // namespace f4m_142ad43d0

// @f4 0x142ad4400
namespace f4m_142ad4400 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adcff8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf79b0();

void FUN_142ad4400()
{
    FUN_141b41d40(DAT_145adcff8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf79b0);
}
}   // namespace f4m_142ad4400

// @f4 0x142ad4430
namespace f4m_142ad4430 {
class BSFixedString;
extern BSFixedString DAT_145add010;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf79c0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4430()
{
    FUN_141b41d40(&DAT_145add010, "self");
    FUN_142936bcc(FUN_142bf79c0);
}
}   // namespace f4m_142ad4430

// @f4 0x142ad4460
namespace f4m_142ad4460 {
class BSFixedString;
extern BSFixedString DAT_145add008;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf79d0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4460()
{
    FUN_141b41d40(&DAT_145add008, "::State");
    FUN_142936bcc(FUN_142bf79d0);
}
}   // namespace f4m_142ad4460

// @f4 0x142ad4490
namespace f4m_142ad4490 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add000[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf79e0();

void FUN_142ad4490()
{
    FUN_141b41d40(DAT_145add000, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf79e0);
}
}   // namespace f4m_142ad4490

// @f4 0x142ad44e0
namespace f4m_142ad44e0 {
extern unsigned char DAT_145add048[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad44e0()
{
	FUN_1414a5bf0(DAT_145add048, 0);
}
}   // namespace f4m_142ad44e0

// @f4 0x142ad44f0
namespace f4m_142ad44f0 {
extern float DAT_143810974;
extern float DAT_145add050;

// Derives one global setting from another at startup.
void FUN_142ad44f0()
{
    DAT_145add050 = 1.0f / DAT_143810974;
}
}   // namespace f4m_142ad44f0

// @f4 0x142ad4510
namespace f4m_142ad4510 {
class BSFixedString;
extern BSFixedString DAT_145add040;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7a10();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4510()
{
    FUN_141b41d40(&DAT_145add040, "ScriptObject");
    FUN_142936bcc(FUN_142bf7a10);
}
}   // namespace f4m_142ad4510

// @f4 0x142ad4540
namespace f4m_142ad4540 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add020[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7a20();

void FUN_142ad4540()
{
    FUN_141b41d40(DAT_145add020, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7a20);
}
}   // namespace f4m_142ad4540

// @f4 0x142ad4570
namespace f4m_142ad4570 {
class BSFixedString;
extern BSFixedString DAT_145add058;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7a30();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4570()
{
    FUN_141b41d40(&DAT_145add058, "OnPlayerSleepStart");
    FUN_142936bcc(FUN_142bf7a30);
}
}   // namespace f4m_142ad4570

// @f4 0x142ad45a0
namespace f4m_142ad45a0 {
class BSFixedString;
extern BSFixedString DAT_145add060;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7a40();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad45a0()
{
    FUN_141b41d40(&DAT_145add060, "OnPlayerSleepStop");
    FUN_142936bcc(FUN_142bf7a40);
}
}   // namespace f4m_142ad45a0

// @f4 0x142ad45d0
namespace f4m_142ad45d0 {
class BSFixedString;
extern BSFixedString DAT_145add038;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7a50();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad45d0()
{
    FUN_141b41d40(&DAT_145add038, "self");
    FUN_142936bcc(FUN_142bf7a50);
}
}   // namespace f4m_142ad45d0

// @f4 0x142ad4600
namespace f4m_142ad4600 {
class BSFixedString;
extern BSFixedString DAT_145add030;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7a60();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4600()
{
    FUN_141b41d40(&DAT_145add030, "::State");
    FUN_142936bcc(FUN_142bf7a60);
}
}   // namespace f4m_142ad4600

// @f4 0x142ad4630
namespace f4m_142ad4630 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add028[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7a70();

void FUN_142ad4630()
{
    FUN_141b41d40(DAT_145add028, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7a70);
}
}   // namespace f4m_142ad4630

// @f4 0x142ad4660
namespace f4m_142ad4660 {
extern float DAT_145add050;
extern float DAT_145add080;
extern float DAT_145add084;
extern float DAT_145add088;

void FUN_142ad4660()
{
	DAT_145add080 = DAT_145add050;
	DAT_145add084 = DAT_145add050;
	DAT_145add088 = DAT_145add050;
}
}   // namespace f4m_142ad4660

// @f4 0x142ad4690
namespace f4m_142ad4690 {
extern float DAT_143810974;
extern float DAT_145add070;
extern float DAT_145add074;
extern float DAT_145add078;

void FUN_142ad4690()
{
	DAT_145add070 = DAT_143810974;
	DAT_145add074 = DAT_143810974;
	DAT_145add078 = DAT_143810974;
}
}   // namespace f4m_142ad4690

// @f4 0x142ad46c0
namespace f4m_142ad46c0 {
class BSFixedString;
extern BSFixedString DAT_145add0b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7a80();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad46c0()
{
    FUN_141b41d40(&DAT_145add0b8, "ScriptObject");
    FUN_142936bcc(FUN_142bf7a80);
}
}   // namespace f4m_142ad46c0

// @f4 0x142ad46f0
namespace f4m_142ad46f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add098[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7a90();

void FUN_142ad46f0()
{
    FUN_141b41d40(DAT_145add098, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7a90);
}
}   // namespace f4m_142ad46f0

// @f4 0x142ad4720
namespace f4m_142ad4720 {
class BSFixedString;
extern BSFixedString DAT_145add0b0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7aa0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4720()
{
    FUN_141b41d40(&DAT_145add0b0, "self");
    FUN_142936bcc(FUN_142bf7aa0);
}
}   // namespace f4m_142ad4720

// @f4 0x142ad4750
namespace f4m_142ad4750 {
class BSFixedString;
extern BSFixedString DAT_145add0a8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7ab0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4750()
{
    FUN_141b41d40(&DAT_145add0a8, "::State");
    FUN_142936bcc(FUN_142bf7ab0);
}
}   // namespace f4m_142ad4750

// @f4 0x142ad4780
namespace f4m_142ad4780 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add0a0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7ac0();

void FUN_142ad4780()
{
    FUN_141b41d40(DAT_145add0a0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7ac0);
}
}   // namespace f4m_142ad4780

// @f4 0x142ad47b0
namespace f4m_142ad47b0 {
class BSFixedString;
extern BSFixedString DAT_145add0c0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7ad0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad47b0()
{
    FUN_141b41d40(&DAT_145add0c0, "conditional");
    FUN_142936bcc(FUN_142bf7ad0);
}
}   // namespace f4m_142ad47b0

// @f4 0x142ad47e0
namespace f4m_142ad47e0 {
extern unsigned char DAT_145add0f8[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142ad47e0()
{
    FUN_141b6f0e0(DAT_145add0f8, ".pex");
}
}   // namespace f4m_142ad47e0

// @f4 0x142ad4800
namespace f4m_142ad4800 {
class BSFixedString;
extern BSFixedString DAT_145add0f0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7ae0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4800()
{
    FUN_141b41d40(&DAT_145add0f0, "ScriptObject");
    FUN_142936bcc(FUN_142bf7ae0);
}
}   // namespace f4m_142ad4800

// @f4 0x142ad4830
namespace f4m_142ad4830 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add0d0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7af0();

void FUN_142ad4830()
{
    FUN_141b41d40(DAT_145add0d0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7af0);
}
}   // namespace f4m_142ad4830

// @f4 0x142ad4860
namespace f4m_142ad4860 {
class BSFixedString;
extern BSFixedString DAT_145add0e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7b00();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4860()
{
    FUN_141b41d40(&DAT_145add0e8, "self");
    FUN_142936bcc(FUN_142bf7b00);
}
}   // namespace f4m_142ad4860

// @f4 0x142ad4890
namespace f4m_142ad4890 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_145add0e0;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142bf7b10();
void FUN_142936bcc(void (*cleanup)());

void FUN_142ad4890()
{
    FUN_141b41d40(&DAT_145add0e0, "::State");
    return FUN_142936bcc(FUN_142bf7b10);
}
}   // namespace f4m_142ad4890

// @f4 0x142ad48c0
namespace f4m_142ad48c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add0d8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7b20();

void FUN_142ad48c0()
{
    FUN_141b41d40(DAT_145add0d8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7b20);
}
}   // namespace f4m_142ad48c0

// @f4 0x142ad4960
namespace f4m_142ad4960 {
extern uint32_t DAT_145add294;

void FUN_142ad4960()
{
    DAT_145add294 = 0;
}
}   // namespace f4m_142ad4960

// @f4 0x142ad4970
namespace f4m_142ad4970 {
extern float DAT_145add114;
extern float DAT_145add150;

// Derives one global setting from another at startup.
void FUN_142ad4970()
{
    DAT_145add150 = DAT_145add114 * 15.0f;
}
}   // namespace f4m_142ad4970

// @f4 0x142ad4990
namespace f4m_142ad4990 {
extern float DAT_143811100;
extern float DAT_145add114;

void FUN_142ad4990()
{
    DAT_145add114 = DAT_143811100;
}
}   // namespace f4m_142ad4990

// @f4 0x142ad49b0
namespace f4m_142ad49b0 {
extern unsigned char DAT_145add140[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad49b0()
{
	FUN_1414a5bf0(DAT_145add140, 0);
}
}   // namespace f4m_142ad49b0

// @f4 0x142ad49c0
namespace f4m_142ad49c0 {
extern float DAT_143811108;
extern float DAT_145add110;

// Derives one global setting from another at startup.
void FUN_142ad49c0()
{
    DAT_145add110 = 1.0f / DAT_143811108;
}
}   // namespace f4m_142ad49c0

// @f4 0x142ad49e0
namespace f4m_142ad49e0 {
extern float DAT_145add150;
extern float DAT_145add154;

void FUN_142ad49e0()
{
    DAT_145add154 = DAT_145add150;
}
}   // namespace f4m_142ad49e0

// @f4 0x142ad4a00
namespace f4m_142ad4a00 {
extern float DAT_145add114;
extern float DAT_145add148;

void FUN_142ad4a00()
{
    DAT_145add148 = DAT_145add114;
}
}   // namespace f4m_142ad4a00

// @f4 0x142ad4a20
namespace f4m_142ad4a20 {
extern float DAT_145add114;
extern float DAT_145add14c;

void FUN_142ad4a20()
{
    DAT_145add14c = DAT_145add114;
}
}   // namespace f4m_142ad4a20

// @f4 0x142ad4a40
namespace f4m_142ad4a40 {
class BSFixedString;
extern BSFixedString DAT_145add138;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7bc0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4a40()
{
    FUN_141b41d40(&DAT_145add138, "ScriptObject");
    FUN_142936bcc(FUN_142bf7bc0);
}
}   // namespace f4m_142ad4a40

// @f4 0x142ad4a70
namespace f4m_142ad4a70 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145add118[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf7bd0();

void FUN_142ad4a70()
{
    FUN_141b41d40(DAT_145add118, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf7bd0);
}
}   // namespace f4m_142ad4a70

// @f4 0x142ad4aa0
namespace f4m_142ad4aa0 {
class BSFixedString;
extern BSFixedString DAT_145add160;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7be0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4aa0()
{
    FUN_141b41d40(&DAT_145add160, "None");
    FUN_142936bcc(FUN_142bf7be0);
}
}   // namespace f4m_142ad4aa0

// @f4 0x142ad4ad0
namespace f4m_142ad4ad0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145add1a0;
extern void FUN_141b41d40(FixedString*, const char*);
extern void DAT_142bf7bf0();
extern int FUN_142936bcc(void (*)());

int FUN_142ad4ad0()
{
    FUN_141b41d40(&DAT_145add1a0, "OnStoryActivateActor");
    return FUN_142936bcc(&DAT_142bf7bf0);
}
}   // namespace f4m_142ad4ad0

// @f4 0x142ad4b00
namespace f4m_142ad4b00 {
class BSFixedString;
extern BSFixedString DAT_145add258;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c00();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4b00()
{
    FUN_141b41d40(&DAT_145add258, "OnStoryActorAttach");
    FUN_142936bcc(FUN_142bf7c00);
}
}   // namespace f4m_142ad4b00

// @f4 0x142ad4b30
namespace f4m_142ad4b30 {
class BSFixedString;
extern BSFixedString DAT_145add1a8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c10();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4b30()
{
    FUN_141b41d40(&DAT_145add1a8, "OnStoryAddToPlayer");
    FUN_142936bcc(FUN_142bf7c10);
}
}   // namespace f4m_142ad4b30

// @f4 0x142ad4b60
namespace f4m_142ad4b60 {
class BSFixedString;
extern BSFixedString DAT_145add248;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c20();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4b60()
{
    FUN_141b41d40(&DAT_145add248, "OnStoryArrest");
    FUN_142936bcc(FUN_142bf7c20);
}
}   // namespace f4m_142ad4b60

// @f4 0x142ad4b90
namespace f4m_142ad4b90 {
class BSFixedString;
extern BSFixedString DAT_145add170;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c30();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4b90()
{
    FUN_141b41d40(&DAT_145add170, "OnStoryAssaultActor");
    FUN_142936bcc(FUN_142bf7c30);
}
}   // namespace f4m_142ad4b90

// @f4 0x142ad4bc0
namespace f4m_142ad4bc0 {
class BSFixedString;
extern BSFixedString DAT_145add268;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c40();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4bc0()
{
    FUN_141b41d40(&DAT_145add268, "OnStoryAttractionObject");
    FUN_142936bcc(FUN_142bf7c40);
}
}   // namespace f4m_142ad4bc0

// @f4 0x142ad4bf0
namespace f4m_142ad4bf0 {
class BSFixedString;
extern BSFixedString DAT_145add200;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c50();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4bf0()
{
    FUN_141b41d40(&DAT_145add200, "OnStoryBribeNPC");
    FUN_142936bcc(FUN_142bf7c50);
}
}   // namespace f4m_142ad4bf0

// @f4 0x142ad4c20
namespace f4m_142ad4c20 {
class BSFixedString;
extern BSFixedString DAT_145add250;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c60();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4c20()
{
    FUN_141b41d40(&DAT_145add250, "OnStoryCastMagic");
    FUN_142936bcc(FUN_142bf7c60);
}
}   // namespace f4m_142ad4c20

// @f4 0x142ad4c50
namespace f4m_142ad4c50 {
class BSFixedString;
extern BSFixedString DAT_145add178;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c70();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4c50()
{
    FUN_141b41d40(&DAT_145add178, "OnStoryChangeLocation");
    FUN_142936bcc(FUN_142bf7c70);
}
}   // namespace f4m_142ad4c50

// @f4 0x142ad4c80
namespace f4m_142ad4c80 {
class BSFixedString;
extern BSFixedString DAT_145add180;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c80();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4c80()
{
    FUN_141b41d40(&DAT_145add180, "OnStoryClearLocation");
    FUN_142936bcc(FUN_142bf7c80);
}
}   // namespace f4m_142ad4c80

// @f4 0x142ad4cb0
namespace f4m_142ad4cb0 {
class BSFixedString;
extern BSFixedString DAT_145add1b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7c90();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4cb0()
{
    FUN_141b41d40(&DAT_145add1b8, "OnStoryCraftItem");
    FUN_142936bcc(FUN_142bf7c90);
}
}   // namespace f4m_142ad4cb0

// @f4 0x142ad4ce0
namespace f4m_142ad4ce0 {
class BSFixedString;
extern BSFixedString DAT_145add240;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7ca0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4ce0()
{
    FUN_141b41d40(&DAT_145add240, "OnStoryCrimeGold");
    FUN_142936bcc(FUN_142bf7ca0);
}
}   // namespace f4m_142ad4ce0

// @f4 0x142ad4d10
namespace f4m_142ad4d10 {
class BSFixedString;
extern BSFixedString DAT_145add1d0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7cb0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4d10()
{
    FUN_141b41d40(&DAT_145add1d0, "OnStoryCure");
    FUN_142936bcc(FUN_142bf7cb0);
}
}   // namespace f4m_142ad4d10

// @f4 0x142ad4d40
namespace f4m_142ad4d40 {
class BSFixedString;
extern BSFixedString DAT_145add190;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7cc0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4d40()
{
    FUN_141b41d40(&DAT_145add190, "OnStoryDialogue");
    FUN_142936bcc(FUN_142bf7cc0);
}
}   // namespace f4m_142ad4d40

// @f4 0x142ad4d70
namespace f4m_142ad4d70 {
class BSFixedString;
extern BSFixedString DAT_145add1e0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7cd0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4d70()
{
    FUN_141b41d40(&DAT_145add1e0, "OnStoryDiscoverDeadBody");
    FUN_142936bcc(FUN_142bf7cd0);
}
}   // namespace f4m_142ad4d70

// @f4 0x142ad4da0
namespace f4m_142ad4da0 {
class BSFixedString;
extern BSFixedString DAT_145add230;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7ce0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4da0()
{
    FUN_141b41d40(&DAT_145add230, "OnStoryEscapeJail");
    FUN_142936bcc(FUN_142bf7ce0);
}
}   // namespace f4m_142ad4da0

// @f4 0x142ad4dd0
namespace f4m_142ad4dd0 {
class BSFixedString;
extern BSFixedString DAT_145add208;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7cf0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4dd0()
{
    FUN_141b41d40(&DAT_145add208, "OnStoryFlatterNPC");
    FUN_142936bcc(FUN_142bf7cf0);
}
}   // namespace f4m_142ad4dd0

// @f4 0x142ad4e00
namespace f4m_142ad4e00 {
class BSFixedString;
extern BSFixedString DAT_145add278;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d00();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4e00()
{
    FUN_141b41d40(&DAT_145add278, "OnStoryHackTerminal");
    FUN_142936bcc(FUN_142bf7d00);
}
}   // namespace f4m_142ad4e00

// @f4 0x142ad4e30
namespace f4m_142ad4e30 {
class BSFixedString;
extern BSFixedString DAT_145add198;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d10();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4e30()
{
    FUN_141b41d40(&DAT_145add198, "OnStoryHello");
    FUN_142936bcc(FUN_142bf7d10);
}
}   // namespace f4m_142ad4e30

// @f4 0x142ad4e60
namespace f4m_142ad4e60 {
class BSFixedString;
extern BSFixedString DAT_145add1e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d20();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4e60()
{
    FUN_141b41d40(&DAT_145add1e8, "OnStoryIncreaseLevel");
    FUN_142936bcc(FUN_142bf7d20);
}
}   // namespace f4m_142ad4e60

// @f4 0x142ad4e90
namespace f4m_142ad4e90 {
class BSFixedString;
extern BSFixedString DAT_145add1f8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d30();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4e90()
{
    FUN_141b41d40(&DAT_145add1f8, "OnStoryIntimidateNPC");
    FUN_142936bcc(FUN_142bf7d30);
}
}   // namespace f4m_142ad4e90

// @f4 0x142ad4ec0
namespace f4m_142ad4ec0 {
class BSFixedString;
extern BSFixedString DAT_145add270;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d40();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4ec0()
{
    FUN_141b41d40(&DAT_145add270, "OnStoryIronSights");
    FUN_142936bcc(FUN_142bf7d40);
}
}   // namespace f4m_142ad4ec0

// @f4 0x142ad4ef0
namespace f4m_142ad4ef0 {
class BSFixedString;
extern BSFixedString DAT_145add220;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d50();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4ef0()
{
    FUN_141b41d40(&DAT_145add220, "OnStoryJail");
    FUN_142936bcc(FUN_142bf7d50);
}
}   // namespace f4m_142ad4ef0

// @f4 0x142ad4f20
namespace f4m_142ad4f20 {
class BSFixedString;
extern BSFixedString DAT_145add168;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d60();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4f20()
{
    FUN_141b41d40(&DAT_145add168, "OnStoryKillActor");
    FUN_142936bcc(FUN_142bf7d60);
}
}   // namespace f4m_142ad4f20

// @f4 0x142ad4f50
namespace f4m_142ad4f50 {
class BSFixedString;
extern BSFixedString DAT_145add260;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d70();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4f50()
{
    FUN_141b41d40(&DAT_145add260, "OnStoryLocationLoaded");
    FUN_142936bcc(FUN_142bf7d70);
}
}   // namespace f4m_142ad4f50

// @f4 0x142ad4f80
namespace f4m_142ad4f80 {
class BSFixedString;
extern BSFixedString DAT_145add280;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d80();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4f80()
{
    FUN_141b41d40(&DAT_145add280, "OnStoryMineExplosion");
    FUN_142936bcc(FUN_142bf7d80);
}
}   // namespace f4m_142ad4f80

// @f4 0x142ad4fb0
namespace f4m_142ad4fb0 {
class BSFixedString;
extern BSFixedString DAT_145add1d8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7d90();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4fb0()
{
    FUN_141b41d40(&DAT_145add1d8, "OnStoryNewVoicePower");
    FUN_142936bcc(FUN_142bf7d90);
}
}   // namespace f4m_142ad4fb0

// @f4 0x142ad4fe0
namespace f4m_142ad4fe0 {
class BSFixedString;
extern BSFixedString DAT_145add218;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf7da0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad4fe0()
{
    FUN_141b41d40(&DAT_145add218, "OnStoryPayFine");
    FUN_142936bcc(FUN_142bf7da0);
}
}   // namespace f4m_142ad4fe0
