// src/f4staging/f4blk_142ad0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ad8010
namespace f4m_142ad8010 {
class BSFixedString;
extern BSFixedString DAT_145ade3b0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf90c0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8010()
{
    FUN_141b41d40(&DAT_145ade3b0, "::State");
    FUN_142936bcc(FUN_142bf90c0);
}
}   // namespace f4m_142ad8010

// @f4 0x142ad8040
namespace f4m_142ad8040 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade3a8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf90d0();

void FUN_142ad8040()
{
    FUN_141b41d40(DAT_145ade3a8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf90d0);
}
}   // namespace f4m_142ad8040

// @f4 0x142ad8070
namespace f4m_142ad8070 {
class BSFixedString;
extern BSFixedString DAT_145ade3e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf90e0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8070()
{
    FUN_141b41d40(&DAT_145ade3e8, "ScriptObject");
    FUN_142936bcc(FUN_142bf90e0);
}
}   // namespace f4m_142ad8070

// @f4 0x142ad80a0
namespace f4m_142ad80a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade3c8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf90f0();

void FUN_142ad80a0()
{
    FUN_141b41d40(DAT_145ade3c8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf90f0);
}
}   // namespace f4m_142ad80a0

// @f4 0x142ad80d0
namespace f4m_142ad80d0 {
class BSFixedString;
extern BSFixedString DAT_145ade3e0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9100();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad80d0()
{
    FUN_141b41d40(&DAT_145ade3e0, "self");
    FUN_142936bcc(FUN_142bf9100);
}
}   // namespace f4m_142ad80d0

// @f4 0x142ad8100
namespace f4m_142ad8100 {
class BSFixedString;
extern BSFixedString DAT_145ade3d8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9110();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8100()
{
    FUN_141b41d40(&DAT_145ade3d8, "::State");
    FUN_142936bcc(FUN_142bf9110);
}
}   // namespace f4m_142ad8100

// @f4 0x142ad8130
namespace f4m_142ad8130 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade3d0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9120();

void FUN_142ad8130()
{
    FUN_141b41d40(DAT_145ade3d0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9120);
}
}   // namespace f4m_142ad8130

// @f4 0x142ad8160
namespace f4m_142ad8160 {
class BSFixedString;
extern BSFixedString DAT_145ade410;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9130();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8160()
{
    FUN_141b41d40(&DAT_145ade410, "ScriptObject");
    FUN_142936bcc(FUN_142bf9130);
}
}   // namespace f4m_142ad8160

// @f4 0x142ad8190
namespace f4m_142ad8190 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade3f0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9140();

void FUN_142ad8190()
{
    FUN_141b41d40(DAT_145ade3f0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9140);
}
}   // namespace f4m_142ad8190

// @f4 0x142ad81c0
namespace f4m_142ad81c0 {
class BSFixedString;
extern BSFixedString DAT_145ade408;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9150();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad81c0()
{
    FUN_141b41d40(&DAT_145ade408, "self");
    FUN_142936bcc(FUN_142bf9150);
}
}   // namespace f4m_142ad81c0

// @f4 0x142ad81f0
namespace f4m_142ad81f0 {
class BSFixedString;
extern BSFixedString DAT_145ade400;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9160();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad81f0()
{
    FUN_141b41d40(&DAT_145ade400, "::State");
    FUN_142936bcc(FUN_142bf9160);
}
}   // namespace f4m_142ad81f0

// @f4 0x142ad8220
namespace f4m_142ad8220 {
struct FixedString;
extern FixedString DAT_145ade3f8;

void FUN_141b41d40(FixedString* value, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142bf9170();

int FUN_142ad8220()
{
    FUN_141b41d40(&DAT_145ade3f8, "");
    return FUN_142936bcc(DAT_142bf9170);
}
}   // namespace f4m_142ad8220

// @f4 0x142ad8250
namespace f4m_142ad8250 {
class BSFixedString;
extern BSFixedString DAT_145ade438;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9180();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8250()
{
    FUN_141b41d40(&DAT_145ade438, "ScriptObject");
    FUN_142936bcc(FUN_142bf9180);
}
}   // namespace f4m_142ad8250

// @f4 0x142ad8280
namespace f4m_142ad8280 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade418[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9190();

void FUN_142ad8280()
{
    FUN_141b41d40(DAT_145ade418, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9190);
}
}   // namespace f4m_142ad8280

// @f4 0x142ad82b0
namespace f4m_142ad82b0 {
class BSFixedString;
extern BSFixedString DAT_145ade430;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf91a0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad82b0()
{
    FUN_141b41d40(&DAT_145ade430, "self");
    FUN_142936bcc(FUN_142bf91a0);
}
}   // namespace f4m_142ad82b0

// @f4 0x142ad82e0
namespace f4m_142ad82e0 {
class BSFixedString;
extern BSFixedString DAT_145ade428;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf91b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad82e0()
{
    FUN_141b41d40(&DAT_145ade428, "::State");
    FUN_142936bcc(FUN_142bf91b0);
}
}   // namespace f4m_142ad82e0

// @f4 0x142ad8310
namespace f4m_142ad8310 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade420[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf91c0();

void FUN_142ad8310()
{
    FUN_141b41d40(DAT_145ade420, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf91c0);
}
}   // namespace f4m_142ad8310

// @f4 0x142ad8430
namespace f4m_142ad8430 {
extern unsigned char DAT_145ade440[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad8430()
{
	FUN_1414a5bf0(DAT_145ade440, 0);
}
}   // namespace f4m_142ad8430

// @f4 0x142ad8440
namespace f4m_142ad8440 {
class BSFixedString;
extern BSFixedString DAT_145ade468;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9290();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8440()
{
    FUN_141b41d40(&DAT_145ade468, "ScriptObject");
    FUN_142936bcc(FUN_142bf9290);
}
}   // namespace f4m_142ad8440

// @f4 0x142ad8470
namespace f4m_142ad8470 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade448[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf92a0();

void FUN_142ad8470()
{
    FUN_141b41d40(DAT_145ade448, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf92a0);
}
}   // namespace f4m_142ad8470

// @f4 0x142ad84a0
namespace f4m_142ad84a0 {
class BSFixedString;
extern BSFixedString DAT_145ade460;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf92b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad84a0()
{
    FUN_141b41d40(&DAT_145ade460, "self");
    FUN_142936bcc(FUN_142bf92b0);
}
}   // namespace f4m_142ad84a0

// @f4 0x142ad84d0
namespace f4m_142ad84d0 {
class BSFixedString;
extern BSFixedString DAT_145ade458;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf92c0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad84d0()
{
    FUN_141b41d40(&DAT_145ade458, "::State");
    FUN_142936bcc(FUN_142bf92c0);
}
}   // namespace f4m_142ad84d0

// @f4 0x142ad8500
namespace f4m_142ad8500 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade450[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf92d0();

void FUN_142ad8500()
{
    FUN_141b41d40(DAT_145ade450, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf92d0);
}
}   // namespace f4m_142ad8500

// @f4 0x142ad8530
namespace f4m_142ad8530 {
class BSFixedString;
extern BSFixedString DAT_145ade490;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf92e0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8530()
{
    FUN_141b41d40(&DAT_145ade490, "ScriptObject");
    FUN_142936bcc(FUN_142bf92e0);
}
}   // namespace f4m_142ad8530

// @f4 0x142ad8560
namespace f4m_142ad8560 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade470[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf92f0();

void FUN_142ad8560()
{
    FUN_141b41d40(DAT_145ade470, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf92f0);
}
}   // namespace f4m_142ad8560

// @f4 0x142ad8590
namespace f4m_142ad8590 {
class BSFixedString;
extern BSFixedString DAT_145ade488;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9300();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8590()
{
    FUN_141b41d40(&DAT_145ade488, "self");
    FUN_142936bcc(FUN_142bf9300);
}
}   // namespace f4m_142ad8590

// @f4 0x142ad85c0
namespace f4m_142ad85c0 {
class BSFixedString;
extern BSFixedString DAT_145ade480;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9310();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad85c0()
{
    FUN_141b41d40(&DAT_145ade480, "::State");
    FUN_142936bcc(FUN_142bf9310);
}
}   // namespace f4m_142ad85c0

// @f4 0x142ad85f0
namespace f4m_142ad85f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade478[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9320();

void FUN_142ad85f0()
{
    FUN_141b41d40(DAT_145ade478, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9320);
}
}   // namespace f4m_142ad85f0

// @f4 0x142ad8620
namespace f4m_142ad8620 {
class BSFixedString;
extern BSFixedString DAT_145ade4b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9330();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8620()
{
    FUN_141b41d40(&DAT_145ade4b8, "ScriptObject");
    FUN_142936bcc(FUN_142bf9330);
}
}   // namespace f4m_142ad8620

// @f4 0x142ad8650
namespace f4m_142ad8650 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade498[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9340();

void FUN_142ad8650()
{
    FUN_141b41d40(DAT_145ade498, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9340);
}
}   // namespace f4m_142ad8650

// @f4 0x142ad8680
namespace f4m_142ad8680 {
class BSFixedString;
extern BSFixedString DAT_145ade4b0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9350();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8680()
{
    FUN_141b41d40(&DAT_145ade4b0, "self");
    FUN_142936bcc(FUN_142bf9350);
}
}   // namespace f4m_142ad8680

// @f4 0x142ad86b0
namespace f4m_142ad86b0 {
class BSFixedString;
extern BSFixedString DAT_145ade4a8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9360();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad86b0()
{
    FUN_141b41d40(&DAT_145ade4a8, "::State");
    FUN_142936bcc(FUN_142bf9360);
}
}   // namespace f4m_142ad86b0

// @f4 0x142ad86e0
namespace f4m_142ad86e0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade4a0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9370();

void FUN_142ad86e0()
{
    FUN_141b41d40(DAT_145ade4a0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9370);
}
}   // namespace f4m_142ad86e0

// @f4 0x142ad8800
namespace f4m_142ad8800 {
extern float DAT_145ade4f4;
extern float DAT_145ade4f0;

// Derives one global setting from another at startup.
void FUN_142ad8800()
{
    DAT_145ade4f0 = DAT_145ade4f4 * 15.0f;
}
}   // namespace f4m_142ad8800

// @f4 0x142ad8820
namespace f4m_142ad8820 {
extern float DAT_143818d80;
extern float DAT_145ade4f4;

void FUN_142ad8820()
{
    DAT_145ade4f4 = DAT_143818d80;
}
}   // namespace f4m_142ad8820

// @f4 0x142ad8840
namespace f4m_142ad8840 {
extern unsigned char DAT_145ade500[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad8840()
{
	FUN_1414a5bf0(DAT_145ade500, 0);
}
}   // namespace f4m_142ad8840

// @f4 0x142ad88b0
namespace f4m_142ad88b0 {
extern float DAT_143818db4;
extern float DAT_145ade510;

// Derives one global setting from another at startup.
void FUN_142ad88b0()
{
    DAT_145ade510 = 1.0f / DAT_143818db4;
}
}   // namespace f4m_142ad88b0

// @f4 0x142ad88d0
namespace f4m_142ad88d0 {
extern float DAT_145ade4f0;
extern float DAT_145ade50c;

void FUN_142ad88d0()
{
    DAT_145ade50c = DAT_145ade4f0;
}
}   // namespace f4m_142ad88d0

// @f4 0x142ad88f0
namespace f4m_142ad88f0 {
extern float DAT_145ade4f0;
extern float DAT_145ade4f8;

void FUN_142ad88f0()
{
    DAT_145ade4f8 = DAT_145ade4f0;
}
}   // namespace f4m_142ad88f0

// @f4 0x142ad8910
namespace f4m_142ad8910 {
extern float DAT_145ade4f4;
extern float DAT_145ade4fc;

void FUN_142ad8910()
{
    DAT_145ade4fc = DAT_145ade4f4;
}
}   // namespace f4m_142ad8910

// @f4 0x142ad8930
namespace f4m_142ad8930 {
extern float DAT_145ade4f4;
extern float DAT_145ade508;

void FUN_142ad8930()
{
    DAT_145ade508 = DAT_145ade4f4;
}
}   // namespace f4m_142ad8930

// @f4 0x142ad8950
namespace f4m_142ad8950 {
extern uint32_t DAT_145ade51c;

void FUN_142ad8950()
{
    DAT_145ade51c = 0;
}
}   // namespace f4m_142ad8950

// @f4 0x142ad8960
namespace f4m_142ad8960 {
class BSFixedString;
extern BSFixedString DAT_145ade4e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf94d0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8960()
{
    FUN_141b41d40(&DAT_145ade4e8, "ScriptObject");
    FUN_142936bcc(FUN_142bf94d0);
}
}   // namespace f4m_142ad8960

// @f4 0x142ad8990
namespace f4m_142ad8990 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade4c8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf94e0();

void FUN_142ad8990()
{
    FUN_141b41d40(DAT_145ade4c8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf94e0);
}
}   // namespace f4m_142ad8990

// @f4 0x142ad89c0
namespace f4m_142ad89c0 {
class BSFixedString;
extern BSFixedString DAT_145ade4e0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf94f0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad89c0()
{
    FUN_141b41d40(&DAT_145ade4e0, "self");
    FUN_142936bcc(FUN_142bf94f0);
}
}   // namespace f4m_142ad89c0

// @f4 0x142ad89f0
namespace f4m_142ad89f0 {
class BSFixedString;
extern BSFixedString DAT_145ade4d8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9500();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad89f0()
{
    FUN_141b41d40(&DAT_145ade4d8, "::State");
    FUN_142936bcc(FUN_142bf9500);
}
}   // namespace f4m_142ad89f0

// @f4 0x142ad8a20
namespace f4m_142ad8a20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade4d0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9510();

void FUN_142ad8a20()
{
    FUN_141b41d40(DAT_145ade4d0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9510);
}
}   // namespace f4m_142ad8a20

// @f4 0x142ad8a50
namespace f4m_142ad8a50 {
extern float DAT_145ade510;
extern float DAT_145ade530;
extern float DAT_145ade534;
extern float DAT_145ade538;

void FUN_142ad8a50()
{
	DAT_145ade530 = DAT_145ade510;
	DAT_145ade534 = DAT_145ade510;
	DAT_145ade538 = DAT_145ade510;
}
}   // namespace f4m_142ad8a50

// @f4 0x142ad8a80
namespace f4m_142ad8a80 {
extern float DAT_143818db4;
extern float DAT_145ade520;
extern float DAT_145ade524;
extern float DAT_145ade528;

void FUN_142ad8a80() {
    float v = DAT_143818db4;
    DAT_145ade520 = v;
    DAT_145ade524 = v;
    DAT_145ade528 = v;
}
}   // namespace f4m_142ad8a80

// @f4 0x142ad8ab0
namespace f4m_142ad8ab0 {
void FUN_142936bcc(void (*)());
void FUN_142bf9520();

void FUN_142ad8ab0()
{
    FUN_142936bcc(FUN_142bf9520);
}
}   // namespace f4m_142ad8ab0

// @f4 0x142ad8ac0
namespace f4m_142ad8ac0 {
void FUN_142936bcc(void (*)());
void FUN_142bf9530();

void FUN_142ad8ac0()
{
    FUN_142936bcc(FUN_142bf9530);
}
}   // namespace f4m_142ad8ac0

// @f4 0x142ad8ad0
namespace f4m_142ad8ad0 {
class BSFixedString;
extern BSFixedString DAT_145ade598;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9540();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8ad0()
{
    FUN_141b41d40(&DAT_145ade598, "ScriptObject");
    FUN_142936bcc(FUN_142bf9540);
}
}   // namespace f4m_142ad8ad0

// @f4 0x142ad8b00
namespace f4m_142ad8b00 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade578[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9550();

void FUN_142ad8b00()
{
    FUN_141b41d40(DAT_145ade578, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9550);
}
}   // namespace f4m_142ad8b00

// @f4 0x142ad8b30
namespace f4m_142ad8b30 {
class BSFixedString;
extern BSFixedString DAT_145ade590;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9560();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8b30()
{
    FUN_141b41d40(&DAT_145ade590, "self");
    FUN_142936bcc(FUN_142bf9560);
}
}   // namespace f4m_142ad8b30

// @f4 0x142ad8b60
namespace f4m_142ad8b60 {
class BSFixedString;
extern BSFixedString DAT_145ade588;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9570();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8b60()
{
    FUN_141b41d40(&DAT_145ade588, "::State");
    FUN_142936bcc(FUN_142bf9570);
}
}   // namespace f4m_142ad8b60

// @f4 0x142ad8b90
namespace f4m_142ad8b90 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade580[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9580();

void FUN_142ad8b90()
{
    FUN_141b41d40(DAT_145ade580, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9580);
}
}   // namespace f4m_142ad8b90

// @f4 0x142ad8be0
namespace f4m_142ad8be0 {
class BSFixedString;
extern BSFixedString DAT_145ade5c0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf95b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8be0()
{
    FUN_141b41d40(&DAT_145ade5c0, "ScriptObject");
    FUN_142936bcc(FUN_142bf95b0);
}
}   // namespace f4m_142ad8be0

// @f4 0x142ad8c10
namespace f4m_142ad8c10 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade5a0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf95c0();

void FUN_142ad8c10()
{
    FUN_141b41d40(DAT_145ade5a0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf95c0);
}
}   // namespace f4m_142ad8c10

// @f4 0x142ad8c40
namespace f4m_142ad8c40 {
class BSFixedString;
extern BSFixedString DAT_145ade5b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf95d0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8c40()
{
    FUN_141b41d40(&DAT_145ade5b8, "self");
    FUN_142936bcc(FUN_142bf95d0);
}
}   // namespace f4m_142ad8c40

// @f4 0x142ad8c70
namespace f4m_142ad8c70 {
class BSFixedString;
extern BSFixedString DAT_145ade5b0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf95e0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8c70()
{
    FUN_141b41d40(&DAT_145ade5b0, "::State");
    FUN_142936bcc(FUN_142bf95e0);
}
}   // namespace f4m_142ad8c70

// @f4 0x142ad8ca0
namespace f4m_142ad8ca0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade5a8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf95f0();

void FUN_142ad8ca0()
{
    FUN_141b41d40(DAT_145ade5a8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf95f0);
}
}   // namespace f4m_142ad8ca0

// @f4 0x142ad8dc0
namespace f4m_142ad8dc0 {
extern float DAT_145ade604;
extern float DAT_145ade600;

// Derives one global setting from another at startup.
void FUN_142ad8dc0()
{
    DAT_145ade600 = DAT_145ade604 * 15.0f;
}
}   // namespace f4m_142ad8dc0

// @f4 0x142ad8de0
namespace f4m_142ad8de0 {
extern float DAT_143819480;
extern float DAT_145ade604;

void FUN_142ad8de0()
{
    DAT_145ade604 = DAT_143819480;
}
}   // namespace f4m_142ad8de0

// @f4 0x142ad8e00
namespace f4m_142ad8e00 {
extern unsigned char DAT_145ade5f8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad8e00()
{
	FUN_1414a5bf0(DAT_145ade5f8, 0);
}
}   // namespace f4m_142ad8e00

// @f4 0x142ad8e10
namespace f4m_142ad8e10 {
extern float DAT_1438194bc;
extern float DAT_145ade618;

// Derives one global setting from another at startup.
void FUN_142ad8e10()
{
    DAT_145ade618 = 1.0f / DAT_1438194bc;
}
}   // namespace f4m_142ad8e10

// @f4 0x142ad8e30
namespace f4m_142ad8e30 {
extern float DAT_145ade600;
extern float DAT_145ade614;

void FUN_142ad8e30()
{
    DAT_145ade614 = DAT_145ade600;
}
}   // namespace f4m_142ad8e30

// @f4 0x142ad8e50
namespace f4m_142ad8e50 {
extern float DAT_145ade600;
extern float DAT_145ade608;

void FUN_142ad8e50()
{
    DAT_145ade608 = DAT_145ade600;
}
}   // namespace f4m_142ad8e50

// @f4 0x142ad8e70
namespace f4m_142ad8e70 {
extern float DAT_145ade604;
extern float DAT_145ade60c;

void FUN_142ad8e70()
{
    DAT_145ade60c = DAT_145ade604;
}
}   // namespace f4m_142ad8e70

// @f4 0x142ad8e90
namespace f4m_142ad8e90 {
extern float DAT_145ade604;
extern float DAT_145ade610;

void FUN_142ad8e90()
{
    DAT_145ade610 = DAT_145ade604;
}
}   // namespace f4m_142ad8e90

// @f4 0x142ad8eb0
namespace f4m_142ad8eb0 {
class BSFixedString;
extern BSFixedString DAT_145ade5f0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf96c0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8eb0()
{
    FUN_141b41d40(&DAT_145ade5f0, "ScriptObject");
    FUN_142936bcc(FUN_142bf96c0);
}
}   // namespace f4m_142ad8eb0

// @f4 0x142ad8ee0
namespace f4m_142ad8ee0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade5d0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf96d0();

void FUN_142ad8ee0()
{
    FUN_141b41d40(DAT_145ade5d0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf96d0);
}
}   // namespace f4m_142ad8ee0

// @f4 0x142ad8f10
namespace f4m_142ad8f10 {
extern unsigned char DAT_1438194c0[];
void FUN_1412d4920(int, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf96e0();

void FUN_142ad8f10()
{
    FUN_1412d4920(0x19, DAT_1438194c0);
    FUN_142936bcc(FUN_142bf96e0);
}
}   // namespace f4m_142ad8f10

// @f4 0x142ad8f40
namespace f4m_142ad8f40 {
class BSFixedString;
extern BSFixedString DAT_145ade5e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9710();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8f40()
{
    FUN_141b41d40(&DAT_145ade5e8, "self");
    FUN_142936bcc(FUN_142bf9710);
}
}   // namespace f4m_142ad8f40

// @f4 0x142ad8f70
namespace f4m_142ad8f70 {
class BSFixedString;
extern BSFixedString DAT_145ade5e0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9720();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8f70()
{
    FUN_141b41d40(&DAT_145ade5e0, "::State");
    FUN_142936bcc(FUN_142bf9720);
}
}   // namespace f4m_142ad8f70

// @f4 0x142ad8fa0
namespace f4m_142ad8fa0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade5d8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9730();

void FUN_142ad8fa0()
{
    FUN_141b41d40(DAT_145ade5d8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9730);
}
}   // namespace f4m_142ad8fa0

// @f4 0x142ad8fd0
namespace f4m_142ad8fd0 {
class BSFixedString;
extern BSFixedString DAT_145ade620;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9740();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad8fd0()
{
    FUN_141b41d40(&DAT_145ade620, "conditional");
    FUN_142936bcc(FUN_142bf9740);
}
}   // namespace f4m_142ad8fd0
