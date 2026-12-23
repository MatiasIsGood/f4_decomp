// src/f4staging/f4blk_142ad0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ad7010
namespace f4m_142ad7010 {
class BSFixedString;
extern BSFixedString DAT_145ade150;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8a90();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7010()
{
    FUN_141b41d40(&DAT_145ade150, "ScriptObject");
    FUN_142936bcc(FUN_142bf8a90);
}
}   // namespace f4m_142ad7010

// @f4 0x142ad7040
namespace f4m_142ad7040 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade130[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8aa0();

void FUN_142ad7040()
{
    FUN_141b41d40(DAT_145ade130, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8aa0);
}
}   // namespace f4m_142ad7040

// @f4 0x142ad7070
namespace f4m_142ad7070 {
class BSFixedString;
extern BSFixedString DAT_145ade148;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8ab0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7070()
{
    FUN_141b41d40(&DAT_145ade148, "self");
    FUN_142936bcc(FUN_142bf8ab0);
}
}   // namespace f4m_142ad7070

// @f4 0x142ad70a0
namespace f4m_142ad70a0 {
class BSFixedString;
extern BSFixedString DAT_145ade140;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8ac0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad70a0()
{
    FUN_141b41d40(&DAT_145ade140, "::State");
    FUN_142936bcc(FUN_142bf8ac0);
}
}   // namespace f4m_142ad70a0

// @f4 0x142ad70d0
namespace f4m_142ad70d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade138[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8ad0();

void FUN_142ad70d0()
{
    FUN_141b41d40(DAT_145ade138, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8ad0);
}
}   // namespace f4m_142ad70d0

// @f4 0x142ad71c0
namespace f4m_142ad71c0 {
extern float DAT_145ade190;
extern float DAT_145ade19c;

// Derives one global setting from another at startup.
void FUN_142ad71c0()
{
    DAT_145ade19c = DAT_145ade190 * 15.0f;
}
}   // namespace f4m_142ad71c0

// @f4 0x142ad71e0
namespace f4m_142ad71e0 {
extern float DAT_143818400;
extern float DAT_145ade190;

void FUN_142ad71e0()
{
    DAT_145ade190 = DAT_143818400;
}
}   // namespace f4m_142ad71e0

// @f4 0x142ad7200
namespace f4m_142ad7200 {
extern unsigned char DAT_145ade188[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad7200()
{
	FUN_1414a5bf0(DAT_145ade188, 0);
}
}   // namespace f4m_142ad7200

// @f4 0x142ad7210
namespace f4m_142ad7210 {
extern float DAT_143818434;
extern float DAT_145ade1a4;

// Derives one global setting from another at startup.
void FUN_142ad7210()
{
    DAT_145ade1a4 = 1.0f / DAT_143818434;
}
}   // namespace f4m_142ad7210

// @f4 0x142ad7230
namespace f4m_142ad7230 {
extern float DAT_145ade19c;
extern float DAT_145ade1a0;

void FUN_142ad7230()
{
    DAT_145ade1a0 = DAT_145ade19c;
}
}   // namespace f4m_142ad7230

// @f4 0x142ad7250
namespace f4m_142ad7250 {
extern float DAT_145ade190;
extern float DAT_145ade194;

void FUN_142ad7250()
{
    DAT_145ade194 = DAT_145ade190;
}
}   // namespace f4m_142ad7250

// @f4 0x142ad7270
namespace f4m_142ad7270 {
extern float DAT_145ade190;
extern float DAT_145ade198;

void FUN_142ad7270()
{
    DAT_145ade198 = DAT_145ade190;
}
}   // namespace f4m_142ad7270

// @f4 0x142ad7290
namespace f4m_142ad7290 {
class BSFixedString;
extern BSFixedString DAT_145ade180;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8b70();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7290()
{
    FUN_141b41d40(&DAT_145ade180, "ScriptObject");
    FUN_142936bcc(FUN_142bf8b70);
}
}   // namespace f4m_142ad7290

// @f4 0x142ad72c0
namespace f4m_142ad72c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade160[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8b80();

void FUN_142ad72c0()
{
    FUN_141b41d40(DAT_145ade160, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8b80);
}
}   // namespace f4m_142ad72c0

// @f4 0x142ad72f0
namespace f4m_142ad72f0 {
class BSFixedString;
extern BSFixedString DAT_145ade178;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8b90();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad72f0()
{
    FUN_141b41d40(&DAT_145ade178, "self");
    FUN_142936bcc(FUN_142bf8b90);
}
}   // namespace f4m_142ad72f0

// @f4 0x142ad7320
namespace f4m_142ad7320 {
class BSFixedString;
extern BSFixedString DAT_145ade170;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8ba0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7320()
{
    FUN_141b41d40(&DAT_145ade170, "::State");
    FUN_142936bcc(FUN_142bf8ba0);
}
}   // namespace f4m_142ad7320

// @f4 0x142ad7350
namespace f4m_142ad7350 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade168[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8bb0();

void FUN_142ad7350()
{
    FUN_141b41d40(DAT_145ade168, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8bb0);
}
}   // namespace f4m_142ad7350

// @f4 0x142ad7380
namespace f4m_142ad7380 {
class BSFixedString;
extern BSFixedString DAT_145ade1a8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8bc0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7380()
{
    FUN_141b41d40(&DAT_145ade1a8, "conditional");
    FUN_142936bcc(FUN_142bf8bc0);
}
}   // namespace f4m_142ad7380

// @f4 0x142ad73b0
namespace f4m_142ad73b0 {
extern float DAT_145ade1a4;
extern float DAT_145ade1c0;
extern float DAT_145ade1c4;
extern float DAT_145ade1c8;

void FUN_142ad73b0()
{
	DAT_145ade1c0 = DAT_145ade1a4;
	DAT_145ade1c4 = DAT_145ade1a4;
	DAT_145ade1c8 = DAT_145ade1a4;
}
}   // namespace f4m_142ad73b0

// @f4 0x142ad73e0
namespace f4m_142ad73e0 {
extern float DAT_143818434;
extern float DAT_145ade1b0;
extern float DAT_145ade1b4;
extern float DAT_145ade1b8;

void FUN_142ad73e0()
{
	DAT_145ade1b0 = DAT_143818434;
	DAT_145ade1b4 = DAT_143818434;
	DAT_145ade1b8 = DAT_143818434;
}
}   // namespace f4m_142ad73e0

// @f4 0x142ad7410
namespace f4m_142ad7410 {
class BSFixedString;
extern BSFixedString DAT_145ade1f0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8bd0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7410()
{
    FUN_141b41d40(&DAT_145ade1f0, "ScriptObject");
    FUN_142936bcc(FUN_142bf8bd0);
}
}   // namespace f4m_142ad7410

// @f4 0x142ad7440
namespace f4m_142ad7440 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade1d0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8be0();

void FUN_142ad7440()
{
    FUN_141b41d40(DAT_145ade1d0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8be0);
}
}   // namespace f4m_142ad7440

// @f4 0x142ad7470
namespace f4m_142ad7470 {
class BSFixedString;
extern BSFixedString DAT_145ade1e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8bf0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7470()
{
    FUN_141b41d40(&DAT_145ade1e8, "self");
    FUN_142936bcc(FUN_142bf8bf0);
}
}   // namespace f4m_142ad7470

// @f4 0x142ad74a0
namespace f4m_142ad74a0 {
class BSFixedString;
extern BSFixedString DAT_145ade1e0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8c00();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad74a0()
{
    FUN_141b41d40(&DAT_145ade1e0, "::State");
    FUN_142936bcc(FUN_142bf8c00);
}
}   // namespace f4m_142ad74a0

// @f4 0x142ad74d0
namespace f4m_142ad74d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade1d8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8c10();

void FUN_142ad74d0()
{
    FUN_141b41d40(DAT_145ade1d8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8c10);
}
}   // namespace f4m_142ad74d0

// @f4 0x142ad7500
namespace f4m_142ad7500 {
class BSFixedString;
extern BSFixedString DAT_145ade218;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8c20();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7500()
{
    FUN_141b41d40(&DAT_145ade218, "ScriptObject");
    FUN_142936bcc(FUN_142bf8c20);
}
}   // namespace f4m_142ad7500

// @f4 0x142ad7530
namespace f4m_142ad7530 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade1f8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8c30();

void FUN_142ad7530()
{
    FUN_141b41d40(DAT_145ade1f8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8c30);
}
}   // namespace f4m_142ad7530

// @f4 0x142ad7560
namespace f4m_142ad7560 {
class BSFixedString;
extern BSFixedString DAT_145ade210;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8c40();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7560()
{
    FUN_141b41d40(&DAT_145ade210, "self");
    FUN_142936bcc(FUN_142bf8c40);
}
}   // namespace f4m_142ad7560

// @f4 0x142ad7590
namespace f4m_142ad7590 {
class BSFixedString;
extern BSFixedString DAT_145ade208;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8c50();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7590()
{
    FUN_141b41d40(&DAT_145ade208, "::State");
    FUN_142936bcc(FUN_142bf8c50);
}
}   // namespace f4m_142ad7590

// @f4 0x142ad75c0
namespace f4m_142ad75c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade200[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8c60();

void FUN_142ad75c0()
{
    FUN_141b41d40(DAT_145ade200, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8c60);
}
}   // namespace f4m_142ad75c0

// @f4 0x142ad7600
namespace f4m_142ad7600 {
class BSFixedString;
extern BSFixedString DAT_145ade240;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8c80();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7600()
{
    FUN_141b41d40(&DAT_145ade240, "ScriptObject");
    FUN_142936bcc(FUN_142bf8c80);
}
}   // namespace f4m_142ad7600

// @f4 0x142ad7630
namespace f4m_142ad7630 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade220[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8c90();

void FUN_142ad7630()
{
    FUN_141b41d40(DAT_145ade220, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8c90);
}
}   // namespace f4m_142ad7630

// @f4 0x142ad7660
namespace f4m_142ad7660 {
class BSFixedString;
extern BSFixedString DAT_145ade238;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8ca0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7660()
{
    FUN_141b41d40(&DAT_145ade238, "self");
    FUN_142936bcc(FUN_142bf8ca0);
}
}   // namespace f4m_142ad7660

// @f4 0x142ad7690
namespace f4m_142ad7690 {
class BSFixedString;
extern BSFixedString DAT_145ade230;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8cb0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7690()
{
    FUN_141b41d40(&DAT_145ade230, "::State");
    FUN_142936bcc(FUN_142bf8cb0);
}
}   // namespace f4m_142ad7690

// @f4 0x142ad76c0
namespace f4m_142ad76c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade228[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8cc0();

void FUN_142ad76c0()
{
    FUN_141b41d40(DAT_145ade228, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8cc0);
}
}   // namespace f4m_142ad76c0

// @f4 0x142ad76f0
namespace f4m_142ad76f0 {
class BSFixedString;
extern BSFixedString DAT_145ade268;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8cd0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad76f0()
{
    FUN_141b41d40(&DAT_145ade268, "ScriptObject");
    FUN_142936bcc(FUN_142bf8cd0);
}
}   // namespace f4m_142ad76f0

// @f4 0x142ad7720
namespace f4m_142ad7720 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade248[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8ce0();

void FUN_142ad7720()
{
    FUN_141b41d40(DAT_145ade248, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8ce0);
}
}   // namespace f4m_142ad7720

// @f4 0x142ad7750
namespace f4m_142ad7750 {
class BSFixedString;
extern BSFixedString DAT_145ade260;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8cf0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7750()
{
    FUN_141b41d40(&DAT_145ade260, "self");
    FUN_142936bcc(FUN_142bf8cf0);
}
}   // namespace f4m_142ad7750

// @f4 0x142ad7780
namespace f4m_142ad7780 {
class BSFixedString;
extern BSFixedString DAT_145ade258;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8d00();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7780()
{
    FUN_141b41d40(&DAT_145ade258, "::State");
    FUN_142936bcc(FUN_142bf8d00);
}
}   // namespace f4m_142ad7780

// @f4 0x142ad77b0
namespace f4m_142ad77b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade250[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8d10();

void FUN_142ad77b0()
{
    FUN_141b41d40(DAT_145ade250, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8d10);
}
}   // namespace f4m_142ad77b0

// @f4 0x142ad77e0
namespace f4m_142ad77e0 {
class BSFixedString;
extern BSFixedString DAT_145ade290;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8d20();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad77e0()
{
    FUN_141b41d40(&DAT_145ade290, "ScriptObject");
    FUN_142936bcc(FUN_142bf8d20);
}
}   // namespace f4m_142ad77e0

// @f4 0x142ad7810
namespace f4m_142ad7810 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade270[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8d30();

void FUN_142ad7810()
{
    FUN_141b41d40(DAT_145ade270, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8d30);
}
}   // namespace f4m_142ad7810

// @f4 0x142ad7840
namespace f4m_142ad7840 {
class BSFixedString;
extern BSFixedString DAT_145ade288;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8d40();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7840()
{
    FUN_141b41d40(&DAT_145ade288, "self");
    FUN_142936bcc(FUN_142bf8d40);
}
}   // namespace f4m_142ad7840

// @f4 0x142ad7870
namespace f4m_142ad7870 {
class BSFixedString;
extern BSFixedString DAT_145ade280;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8d50();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7870()
{
    FUN_141b41d40(&DAT_145ade280, "::State");
    FUN_142936bcc(FUN_142bf8d50);
}
}   // namespace f4m_142ad7870

// @f4 0x142ad78a0
namespace f4m_142ad78a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade278[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8d60();

void FUN_142ad78a0()
{
    FUN_141b41d40(DAT_145ade278, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8d60);
}
}   // namespace f4m_142ad78a0

// @f4 0x142ad78d0
namespace f4m_142ad78d0 {
class BSFixedString;
extern BSFixedString DAT_145ade2b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8d70();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad78d0()
{
    FUN_141b41d40(&DAT_145ade2b8, "ScriptObject");
    FUN_142936bcc(FUN_142bf8d70);
}
}   // namespace f4m_142ad78d0

// @f4 0x142ad7900
namespace f4m_142ad7900 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade298[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8d80();

void FUN_142ad7900()
{
    FUN_141b41d40(DAT_145ade298, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8d80);
}
}   // namespace f4m_142ad7900

// @f4 0x142ad7930
namespace f4m_142ad7930 {
class BSFixedString;
extern BSFixedString DAT_145ade2b0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8d90();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7930()
{
    FUN_141b41d40(&DAT_145ade2b0, "self");
    FUN_142936bcc(FUN_142bf8d90);
}
}   // namespace f4m_142ad7930

// @f4 0x142ad7960
namespace f4m_142ad7960 {
class BSFixedString;
extern BSFixedString DAT_145ade2a8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8da0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7960()
{
    FUN_141b41d40(&DAT_145ade2a8, "::State");
    FUN_142936bcc(FUN_142bf8da0);
}
}   // namespace f4m_142ad7960

// @f4 0x142ad7990
namespace f4m_142ad7990 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade2a0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8db0();

void FUN_142ad7990()
{
    FUN_141b41d40(DAT_145ade2a0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8db0);
}
}   // namespace f4m_142ad7990

// @f4 0x142ad7a10
namespace f4m_142ad7a10 {
extern unsigned char DAT_145ade2e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad7a10()
{
	FUN_1414a5bf0(DAT_145ade2e8, 0);
}
}   // namespace f4m_142ad7a10

// @f4 0x142ad7a20
namespace f4m_142ad7a20 {
class BSFixedString;
extern BSFixedString DAT_145ade2e0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8e40();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7a20()
{
    FUN_141b41d40(&DAT_145ade2e0, "ScriptObject");
    FUN_142936bcc(FUN_142bf8e40);
}
}   // namespace f4m_142ad7a20

// @f4 0x142ad7a50
namespace f4m_142ad7a50 {
// Dynamic initializer: builds a global fixed string from "" and schedules its release at exit.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_145ade2c0[];

void FUN_141b41d40(void* string, const char* text);   // fixed-string constructor
void FUN_142bf8e50();                                 // its exit-time destructor
int FUN_142936bcc(void (*function)());                // atexit

int FUN_142ad7a50()
{
    FUN_141b41d40(DAT_145ade2c0, "");
    return FUN_142936bcc(FUN_142bf8e50);
}
}   // namespace f4m_142ad7a50

// @f4 0x142ad7a80
namespace f4m_142ad7a80 {
struct FixedString {
    const char* text;
};

extern FixedString DAT_145ade2d8;
extern void FUN_141b41d40(FixedString* destination, const char* text);
extern void DAT_142bf8e60();
extern void FUN_142936bcc(void (*cleanup)());

void FUN_142ad7a80() {
    FUN_141b41d40(&DAT_145ade2d8, "self");
    FUN_142936bcc(DAT_142bf8e60);
}
}   // namespace f4m_142ad7a80

// @f4 0x142ad7ab0
namespace f4m_142ad7ab0 {
class BSFixedString;
extern BSFixedString DAT_145ade2d0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8e70();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7ab0()
{
    FUN_141b41d40(&DAT_145ade2d0, "::State");
    FUN_142936bcc(FUN_142bf8e70);
}
}   // namespace f4m_142ad7ab0

// @f4 0x142ad7ae0
namespace f4m_142ad7ae0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade2c8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8e80();

void FUN_142ad7ae0()
{
    FUN_141b41d40(DAT_145ade2c8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8e80);
}
}   // namespace f4m_142ad7ae0

// @f4 0x142ad7b10
namespace f4m_142ad7b10 {
class BSFixedString;
extern BSFixedString DAT_145ade2f0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8e90();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7b10()
{
    FUN_141b41d40(&DAT_145ade2f0, "conditional");
    FUN_142936bcc(FUN_142bf8e90);
}
}   // namespace f4m_142ad7b10

// @f4 0x142ad7b60
namespace f4m_142ad7b60 {
extern unsigned char DAT_145ade320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad7b60()
{
	FUN_1414a5bf0(DAT_145ade320, 0);
}
}   // namespace f4m_142ad7b60

// @f4 0x142ad7b70
namespace f4m_142ad7b70 {
class BSFixedString;
extern BSFixedString DAT_145ade318;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8ec0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7b70()
{
    FUN_141b41d40(&DAT_145ade318, "ScriptObject");
    FUN_142936bcc(FUN_142bf8ec0);
}
}   // namespace f4m_142ad7b70

// @f4 0x142ad7ba0
namespace f4m_142ad7ba0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade2f8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8ed0();

void FUN_142ad7ba0()
{
    FUN_141b41d40(DAT_145ade2f8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8ed0);
}
}   // namespace f4m_142ad7ba0

// @f4 0x142ad7bd0
namespace f4m_142ad7bd0 {
class BSFixedString;
extern BSFixedString DAT_145ade310;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8ee0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7bd0()
{
    FUN_141b41d40(&DAT_145ade310, "self");
    FUN_142936bcc(FUN_142bf8ee0);
}
}   // namespace f4m_142ad7bd0

// @f4 0x142ad7c00
namespace f4m_142ad7c00 {
class BSFixedString;
extern BSFixedString DAT_145ade308;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8ef0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7c00()
{
    FUN_141b41d40(&DAT_145ade308, "::State");
    FUN_142936bcc(FUN_142bf8ef0);
}
}   // namespace f4m_142ad7c00

// @f4 0x142ad7c30
namespace f4m_142ad7c30 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade300[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8f00();

void FUN_142ad7c30()
{
    FUN_141b41d40(DAT_145ade300, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8f00);
}
}   // namespace f4m_142ad7c30

// @f4 0x142ad7c60
namespace f4m_142ad7c60 {
class BSFixedString;
extern BSFixedString DAT_145ade328;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8f10();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7c60()
{
    FUN_141b41d40(&DAT_145ade328, "conditional");
    FUN_142936bcc(FUN_142bf8f10);
}
}   // namespace f4m_142ad7c60

// @f4 0x142ad7cf0
namespace f4m_142ad7cf0 {
void FUN_142936bcc(void (*)());
void FUN_142bf8fa0();

void FUN_142ad7cf0()
{
    FUN_142936bcc(FUN_142bf8fa0);
}
}   // namespace f4m_142ad7cf0

// @f4 0x142ad7d00
namespace f4m_142ad7d00 {
extern unsigned char DAT_145ade358[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad7d00()
{
	FUN_1414a5bf0(DAT_145ade358, 0);
}
}   // namespace f4m_142ad7d00

// @f4 0x142ad7d10
namespace f4m_142ad7d10 {
class BSFixedString;
extern BSFixedString DAT_145ade350;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8fb0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7d10()
{
    FUN_141b41d40(&DAT_145ade350, "ScriptObject");
    FUN_142936bcc(FUN_142bf8fb0);
}
}   // namespace f4m_142ad7d10

// @f4 0x142ad7d40
namespace f4m_142ad7d40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade330[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8fc0();

void FUN_142ad7d40()
{
    FUN_141b41d40(DAT_145ade330, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8fc0);
}
}   // namespace f4m_142ad7d40

// @f4 0x142ad7d70
namespace f4m_142ad7d70 {
class BSFixedString;
extern BSFixedString DAT_145ade348;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8fd0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7d70()
{
    FUN_141b41d40(&DAT_145ade348, "self");
    FUN_142936bcc(FUN_142bf8fd0);
}
}   // namespace f4m_142ad7d70

// @f4 0x142ad7da0
namespace f4m_142ad7da0 {
class BSFixedString;
extern BSFixedString DAT_145ade340;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8fe0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7da0()
{
    FUN_141b41d40(&DAT_145ade340, "::State");
    FUN_142936bcc(FUN_142bf8fe0);
}
}   // namespace f4m_142ad7da0

// @f4 0x142ad7dd0
namespace f4m_142ad7dd0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade338[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8ff0();

void FUN_142ad7dd0()
{
    FUN_141b41d40(DAT_145ade338, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8ff0);
}
}   // namespace f4m_142ad7dd0

// @f4 0x142ad7e00
namespace f4m_142ad7e00 {
class BSFixedString;
extern BSFixedString DAT_145ade360;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9000();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7e00()
{
    FUN_141b41d40(&DAT_145ade360, "conditional");
    FUN_142936bcc(FUN_142bf9000);
}
}   // namespace f4m_142ad7e00

// @f4 0x142ad7e50
namespace f4m_142ad7e50 {
extern unsigned char DAT_145ade390[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad7e50()
{
	FUN_1414a5bf0(DAT_145ade390, 0);
}
}   // namespace f4m_142ad7e50

// @f4 0x142ad7e60
namespace f4m_142ad7e60 {
class BSFixedString;
extern BSFixedString DAT_145ade388;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9030();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7e60()
{
    FUN_141b41d40(&DAT_145ade388, "ScriptObject");
    FUN_142936bcc(FUN_142bf9030);
}
}   // namespace f4m_142ad7e60

// @f4 0x142ad7e90
namespace f4m_142ad7e90 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade368[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9040();

void FUN_142ad7e90()
{
    FUN_141b41d40(DAT_145ade368, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9040);
}
}   // namespace f4m_142ad7e90

// @f4 0x142ad7ec0
namespace f4m_142ad7ec0 {
class BSFixedString;
extern BSFixedString DAT_145ade380;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9050();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7ec0()
{
    FUN_141b41d40(&DAT_145ade380, "self");
    FUN_142936bcc(FUN_142bf9050);
}
}   // namespace f4m_142ad7ec0

// @f4 0x142ad7ef0
namespace f4m_142ad7ef0 {
class BSFixedString;
extern BSFixedString DAT_145ade378;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9060();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7ef0()
{
    FUN_141b41d40(&DAT_145ade378, "::State");
    FUN_142936bcc(FUN_142bf9060);
}
}   // namespace f4m_142ad7ef0

// @f4 0x142ad7f20
namespace f4m_142ad7f20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade370[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf9070();

void FUN_142ad7f20()
{
    FUN_141b41d40(DAT_145ade370, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf9070);
}
}   // namespace f4m_142ad7f20

// @f4 0x142ad7f50
namespace f4m_142ad7f50 {
class BSFixedString;
extern BSFixedString DAT_145ade398;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9080();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7f50()
{
    FUN_141b41d40(&DAT_145ade398, "conditional");
    FUN_142936bcc(FUN_142bf9080);
}
}   // namespace f4m_142ad7f50

// @f4 0x142ad7f80
namespace f4m_142ad7f80 {
class BSFixedString;
extern BSFixedString DAT_145ade3c0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf9090();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7f80()
{
    FUN_141b41d40(&DAT_145ade3c0, "ScriptObject");
    FUN_142936bcc(FUN_142bf9090);
}
}   // namespace f4m_142ad7f80

// @f4 0x142ad7fb0
namespace f4m_142ad7fb0 {
struct BSFixedString { // src: PDB 1.10.155
};

extern BSFixedString DAT_145ade3a0; // sEmptyStateNameC // src: PDB 1.10.155
extern const unsigned char DAT_142c4bb83[];

void __fastcall FUN_141b41d40(BSFixedString *thisPtr, const unsigned char *src); // BSFixedString::BSFixedString // src: PDB 1.10.155
__int64 __fastcall FUN_142936bcc(void (*func)(void)); // atexit wrapper
void __fastcall FUN_142bf90a0(void); // dynamic atexit destructor for sEmptyStateNameC // src: PDB 1.10.155

// Dynamic initializer for sEmptyStateNameC // src: PDB 1.10.155
void __fastcall FUN_142ad7fb0(void)
{
    FUN_141b41d40(&DAT_145ade3a0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf90a0);
}
}   // namespace f4m_142ad7fb0

// @f4 0x142ad7fe0
namespace f4m_142ad7fe0 {
class BSFixedString;
extern BSFixedString DAT_145ade3b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf90b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad7fe0()
{
    FUN_141b41d40(&DAT_145ade3b8, "self");
    FUN_142936bcc(FUN_142bf90b0);
}
}   // namespace f4m_142ad7fe0
