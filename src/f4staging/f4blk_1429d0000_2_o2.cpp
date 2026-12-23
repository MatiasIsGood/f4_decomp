// src/f4staging/f4blk_1429d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429d2000
namespace f4m_1429d2000 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca60();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d2000() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142b6ca60);
}
}   // namespace f4m_1429d2000

// @f4 0x1429d2020
namespace f4m_1429d2020 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca70();
extern uint64_t DAT_1458cd170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d2020() {
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142b6ca70);
}
}   // namespace f4m_1429d2020

// @f4 0x1429d2040
namespace f4m_1429d2040 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca80();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d2040() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142b6ca80);
}
}   // namespace f4m_1429d2040

// @f4 0x1429d2060
namespace f4m_1429d2060 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca90();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d2060() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142b6ca90);
}
}   // namespace f4m_1429d2060

// @f4 0x1429d2080
namespace f4m_1429d2080 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6caa0();
extern uint64_t DAT_1458cd158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d2080() {
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142b6caa0);
}
}   // namespace f4m_1429d2080

// @f4 0x1429d20a0
namespace f4m_1429d20a0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6cab0();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d20a0() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142b6cab0);
}
}   // namespace f4m_1429d20a0

// @f4 0x1429d20c0
namespace f4m_1429d20c0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6cac0();
extern uint64_t DAT_1458cd148;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d20c0() {
    FUN_141b41ca0(&DAT_1458cd148);
    FUN_142936bcc(DAT_142b6cac0);
}
}   // namespace f4m_1429d20c0

// @f4 0x1429d20e0
namespace f4m_1429d20e0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6cad0();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d20e0() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142b6cad0);
}
}   // namespace f4m_1429d20e0

// @f4 0x1429d2110
namespace f4m_1429d2110 {
extern float DAT_1459da140;
extern float DAT_142c494e8;
extern float DAT_1459da14c;

void FUN_1429d2110()
{
	DAT_1459da14c = DAT_142c494e8 * DAT_1459da140;
}
}   // namespace f4m_1429d2110

// @f4 0x1429d2130
namespace f4m_1429d2130 {
extern float DAT_1436f1084;
extern float DAT_1459da140;

void FUN_1429d2130()
{
    DAT_1459da140 = DAT_1436f1084;
}
}   // namespace f4m_1429d2130

// @f4 0x1429d2150
namespace f4m_1429d2150 {
extern unsigned char DAT_1459da158[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d2150()
{
	FUN_1414a5bf0(DAT_1459da158, 0);
}
}   // namespace f4m_1429d2150

// @f4 0x1429d2160
namespace f4m_1429d2160 {
extern float DAT_1436f10c0;
extern float DAT_1459da160;

float FUN_1429d2160()
{
    DAT_1459da160 = 1.0f / DAT_1436f10c0;
    return 1.0f / DAT_1436f10c0;
}
}   // namespace f4m_1429d2160

// @f4 0x1429d2180
namespace f4m_1429d2180 {
extern float DAT_1459da14c;
extern float DAT_1459da150;

void FUN_1429d2180()
{
    DAT_1459da150 = DAT_1459da14c;
}
}   // namespace f4m_1429d2180

// @f4 0x1429d21a0
namespace f4m_1429d21a0 {
extern float DAT_1459da14c;
extern float DAT_1459da154;

void FUN_1429d21a0()
{
    DAT_1459da154 = DAT_1459da14c;
}
}   // namespace f4m_1429d21a0

// @f4 0x1429d21c0
namespace f4m_1429d21c0 {
extern float DAT_1459da140;
extern float DAT_1459da144;

void FUN_1429d21c0()
{
    DAT_1459da144 = DAT_1459da140;
}
}   // namespace f4m_1429d21c0

// @f4 0x1429d21e0
namespace f4m_1429d21e0 {
extern float DAT_1459da140;
extern float DAT_1459da148;

void FUN_1429d21e0()
{
    DAT_1459da148 = DAT_1459da140;
}
}   // namespace f4m_1429d21e0

// @f4 0x1429d2200
namespace f4m_1429d2200 {
class BSFixedString;

extern BSFixedString DAT_1459da188;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6cb00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d2200()
{
    FUN_141b41d40(&DAT_1459da188, "ScriptObject");
    FUN_142936bcc(FUN_142b6cb00);
}
}   // namespace f4m_1429d2200

// @f4 0x1429d2230
namespace f4m_1429d2230 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1459da168[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6cb10();

void FUN_1429d2230()
{
    FUN_141b41d40(DAT_1459da168, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b6cb10);
}
}   // namespace f4m_1429d2230

// @f4 0x1429d2260
namespace f4m_1429d2260 {
class BSFixedString;

extern BSFixedString DAT_1459da180;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6cb30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d2260()
{
    FUN_141b41d40(&DAT_1459da180, "self");
    FUN_142936bcc(FUN_142b6cb30);
}
}   // namespace f4m_1429d2260

// @f4 0x1429d2290
namespace f4m_1429d2290 {
class BSFixedString;

extern BSFixedString DAT_1459da178;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6cb40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d2290()
{
    FUN_141b41d40(&DAT_1459da178, "::State");
    FUN_142936bcc(FUN_142b6cb40);
}
}   // namespace f4m_1429d2290

// @f4 0x1429d22c0
namespace f4m_1429d22c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1459da170[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6cb50();

void FUN_1429d22c0()
{
    FUN_141b41d40(DAT_1459da170, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b6cb50);
}
}   // namespace f4m_1429d22c0

// @f4 0x1429d22f0
namespace f4m_1429d22f0 {
class BSFixedString;

extern BSFixedString DAT_1459da190;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6cb60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d22f0()
{
    FUN_141b41d40(&DAT_1459da190, "conditional");
    FUN_142936bcc(FUN_142b6cb60);
}
}   // namespace f4m_1429d22f0

// @f4 0x1429d2320
namespace f4m_1429d2320 {
extern float DAT_1459da160;
extern float DAT_1459da1b0;
extern float DAT_1459da1b4;
extern float DAT_1459da1b8;

void FUN_1429d2320()
{
	DAT_1459da1b0 = DAT_1459da160;
	DAT_1459da1b4 = DAT_1459da160;
	DAT_1459da1b8 = DAT_1459da160;
}
}   // namespace f4m_1429d2320

// @f4 0x1429d2350
namespace f4m_1429d2350 {
extern float DAT_1436f10c0;
extern float DAT_1459da1a0;
extern float DAT_1459da1a4;
extern float DAT_1459da1a8;

void FUN_1429d2350()
{
	DAT_1459da1a0 = DAT_1436f10c0;
	DAT_1459da1a4 = DAT_1436f10c0;
	DAT_1459da1a8 = DAT_1436f10c0;
}
}   // namespace f4m_1429d2350

// @f4 0x1429d2380
namespace f4m_1429d2380 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d2380()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d2380

// @f4 0x1429d23d0
namespace f4m_1429d23d0 {
void FUN_142b6cb70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d23d0()
{
    FUN_142936bcc(FUN_142b6cb70);
}
}   // namespace f4m_1429d23d0

// @f4 0x1429d23e0
namespace f4m_1429d23e0 {
void FUN_142b6cb80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d23e0()
{
    FUN_142936bcc(FUN_142b6cb80);
}
}   // namespace f4m_1429d23e0

// @f4 0x1429d23f0
namespace f4m_1429d23f0 {
void FUN_142b6cb90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d23f0()
{
    FUN_142936bcc(FUN_142b6cb90);
}
}   // namespace f4m_1429d23f0

// @f4 0x1429d2400
namespace f4m_1429d2400 {
void FUN_142b6cba0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2400()
{
    FUN_142936bcc(FUN_142b6cba0);
}
}   // namespace f4m_1429d2400

// @f4 0x1429d2410
namespace f4m_1429d2410 {
extern unsigned char DAT_1459da280[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d2410()
{
	FUN_1414a5bf0(DAT_1459da280, 0);
}
}   // namespace f4m_1429d2410

// @f4 0x1429d2420
namespace f4m_1429d2420 {
void FUN_142b6cc20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2420()
{
    FUN_142936bcc(FUN_142b6cc20);
}
}   // namespace f4m_1429d2420

// @f4 0x1429d2430
namespace f4m_1429d2430 {
void FUN_142b6cc30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2430()
{
    FUN_142936bcc(FUN_142b6cc30);
}
}   // namespace f4m_1429d2430

// @f4 0x1429d2440
namespace f4m_1429d2440 {
extern unsigned char DAT_1459da2a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d2440()
{
	FUN_1414a5bf0(DAT_1459da2a0, 0);
}
}   // namespace f4m_1429d2440

// @f4 0x1429d2450
namespace f4m_1429d2450 {
void FUN_142b6cc40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2450()
{
    FUN_142936bcc(FUN_142b6cc40);
}
}   // namespace f4m_1429d2450

// @f4 0x1429d2460
namespace f4m_1429d2460 {
void FUN_142b6cc50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2460()
{
    FUN_142936bcc(FUN_142b6cc50);
}
}   // namespace f4m_1429d2460

// @f4 0x1429d29b0
namespace f4m_1429d29b0 {
extern void* DAT_1437114c0;
extern void* DAT_142cb1608[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6cf60();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d29b0()
{
	FUN_140151bd0(0x7b, &DAT_1437114c0);
	DAT_1437114c0 = DAT_142cb1608;
	FUN_142936bcc(FUN_142b6cf60);
}
}   // namespace f4m_1429d29b0

// @f4 0x1429d2a00
namespace f4m_1429d2a00 {
extern unsigned char DAT_1459da2a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d2a00()
{
	FUN_1414a5bf0(DAT_1459da2a8, 0);
}
}   // namespace f4m_1429d2a00

// @f4 0x1429d2a10
namespace f4m_1429d2a10 {
extern void* DAT_143711560;
extern void* DAT_142cb19e8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6cfb0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d2a10()
{
	FUN_140151bd0(0x12, &DAT_143711560);
	DAT_143711560 = DAT_142cb19e8;
	FUN_142936bcc(FUN_142b6cfb0);
}
}   // namespace f4m_1429d2a10

// @f4 0x1429d2a40
namespace f4m_1429d2a40 {
extern void* DAT_143711620;
extern void* DAT_142cb1d48[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6cfe0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d2a40()
{
	FUN_140151bd0(0x7a, &DAT_143711620);
	DAT_143711620 = DAT_142cb1d48;
	FUN_142936bcc(FUN_142b6cfe0);
}
}   // namespace f4m_1429d2a40

// @f4 0x1429d2a70
namespace f4m_1429d2a70 {
extern void* DAT_143711708;
extern void* DAT_142cb2058[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d010();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d2a70()
{
	FUN_140151bd0(6, &DAT_143711708);
	DAT_143711708 = DAT_142cb2058;
	FUN_142936bcc(FUN_142b6d010);
}
}   // namespace f4m_1429d2a70

// @f4 0x1429d2aa0
namespace f4m_1429d2aa0 {
extern void* DAT_1437117d0;
extern void* DAT_142cb2368[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d040();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d2aa0()
{
	FUN_140151bd0(0x7f, &DAT_1437117d0);
	DAT_1437117d0 = DAT_142cb2368;
	FUN_142936bcc(FUN_142b6d040);
}
}   // namespace f4m_1429d2aa0

// @f4 0x1429d2b40
namespace f4m_1429d2b40 {
void FUN_142b6d100();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2b40()
{
    FUN_142936bcc(FUN_142b6d100);
}
}   // namespace f4m_1429d2b40

// @f4 0x1429d2b50
namespace f4m_1429d2b50 {
extern float DAT_1459da2c8;
extern float DAT_142c494e8;
extern float DAT_1459da2d4;

void FUN_1429d2b50()
{
	DAT_1459da2d4 = DAT_142c494e8 * DAT_1459da2c8;
}
}   // namespace f4m_1429d2b50

// @f4 0x1429d2b70
namespace f4m_1429d2b70 {
extern float DAT_143711990;
extern float DAT_1459da2c8;

void FUN_1429d2b70()
{
    DAT_1459da2c8 = DAT_143711990;
}
}   // namespace f4m_1429d2b70

// @f4 0x1429d2b90
namespace f4m_1429d2b90 {
extern unsigned char DAT_1459da2c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d2b90()
{
	FUN_1414a5bf0(DAT_1459da2c0, 0);
}
}   // namespace f4m_1429d2b90

// @f4 0x1429d2ba0
namespace f4m_1429d2ba0 {
extern float DAT_1437119c4;
extern float DAT_1459da2dc;

float FUN_1429d2ba0()
{
    DAT_1459da2dc = 1.0f / DAT_1437119c4;
    return 1.0f / DAT_1437119c4;
}
}   // namespace f4m_1429d2ba0

// @f4 0x1429d2bc0
namespace f4m_1429d2bc0 {
extern float DAT_1459da2d4;
extern float DAT_1459da2d8;

void FUN_1429d2bc0()
{
    DAT_1459da2d8 = DAT_1459da2d4;
}
}   // namespace f4m_1429d2bc0

// @f4 0x1429d2be0
namespace f4m_1429d2be0 {
extern float DAT_1459da2c8;
extern float DAT_1459da2cc;

void FUN_1429d2be0()
{
    DAT_1459da2cc = DAT_1459da2c8;
}
}   // namespace f4m_1429d2be0

// @f4 0x1429d2c00
namespace f4m_1429d2c00 {
extern float DAT_1459da2c8;
extern float DAT_1459da2d0;

void FUN_1429d2c00()
{
    DAT_1459da2d0 = DAT_1459da2c8;
}
}   // namespace f4m_1429d2c00

// @f4 0x1429d2c20
namespace f4m_1429d2c20 {
extern float DAT_1459da2dc;
extern float DAT_1459da2f0;
extern float DAT_1459da2f4;
extern float DAT_1459da2f8;

void FUN_1429d2c20()
{
	DAT_1459da2f0 = DAT_1459da2dc;
	DAT_1459da2f4 = DAT_1459da2dc;
	DAT_1459da2f8 = DAT_1459da2dc;
}
}   // namespace f4m_1429d2c20

// @f4 0x1429d2c50
namespace f4m_1429d2c50 {
extern float DAT_1437119c4;
extern float DAT_1459da2e0;
extern float DAT_1459da2e4;
extern float DAT_1459da2e8;

void FUN_1429d2c50()
{
	DAT_1459da2e0 = DAT_1437119c4;
	DAT_1459da2e4 = DAT_1437119c4;
	DAT_1459da2e8 = DAT_1437119c4;
}
}   // namespace f4m_1429d2c50

// @f4 0x1429d2c80
namespace f4m_1429d2c80 {
void FUN_142b6d110();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2c80()
{
    FUN_142936bcc(FUN_142b6d110);
}
}   // namespace f4m_1429d2c80

// @f4 0x1429d2c90
namespace f4m_1429d2c90 {
void FUN_142b6d120();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2c90()
{
    FUN_142936bcc(FUN_142b6d120);
}
}   // namespace f4m_1429d2c90

// @f4 0x1429d2ca0
namespace f4m_1429d2ca0 {
void FUN_142b6d130();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d2ca0()
{
    FUN_142936bcc(FUN_142b6d130);
}
}   // namespace f4m_1429d2ca0

// @f4 0x1429d2cb0
namespace f4m_1429d2cb0 {
extern unsigned char DAT_1459da310[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d2cb0()
{
	FUN_1414a5bf0(DAT_1459da310, 0);
}
}   // namespace f4m_1429d2cb0

// @f4 0x1429d2cc0
namespace f4m_1429d2cc0 {
extern void* DAT_1437119f8;
extern void* DAT_142cb2978[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d140();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d2cc0()
{
	FUN_140151bd0(0x60, &DAT_1437119f8);
	DAT_1437119f8 = DAT_142cb2978;
	FUN_142936bcc(FUN_142b6d140);
}
}   // namespace f4m_1429d2cc0

// @f4 0x1429d2d00
namespace f4m_1429d2d00 {
extern unsigned char DAT_143711ad8[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6d180();

void FUN_1429d2d00()
{
    FUN_140151bd0(0x77, DAT_143711ad8);
    FUN_142936bcc(FUN_142b6d180);
}
}   // namespace f4m_1429d2d00

// @f4 0x1429d2d30
namespace f4m_1429d2d30 {
struct ConditionParameter;
struct ConditionSignature {
    size_t count;
    const ConditionParameter* parameters;
};

struct PerkEntryPoint {
    const char* name;
    ConditionSignature conditions;
    size_t flags;
};

extern PerkEntryPoint DAT_143711fc0[];
extern const ConditionSignature DAT_143711e80;
extern const ConditionSignature DAT_143711e90;
extern const ConditionSignature DAT_143711ea0;
extern const ConditionSignature DAT_143711eb0;
extern const ConditionSignature DAT_143711ec0;
extern const ConditionSignature DAT_143711ed0;
extern const ConditionSignature DAT_143711ee0;
extern const ConditionSignature DAT_143711ef0;
extern const ConditionSignature DAT_143711f00;
extern const ConditionSignature DAT_143711f20;
extern const ConditionSignature DAT_143711f30;
extern const ConditionSignature DAT_143711f40;
extern const ConditionSignature DAT_143711f50;
extern const ConditionSignature DAT_143711f60;
extern const ConditionSignature DAT_143711f70;
extern const ConditionSignature DAT_143711f80;
extern const ConditionSignature DAT_143711f90;
extern const ConditionSignature DAT_143711fa0;

void FUN_1429d2d30() {
    DAT_143711fc0[0].conditions = DAT_143711e80;  // Mod Breath Timer
    DAT_143711fc0[1].conditions = DAT_143711eb0;  // Mod My Critical Hit Chance
    DAT_143711fc0[2].conditions = DAT_143711eb0;  // Mod My Critical Hit Damage Mult
    DAT_143711fc0[3].conditions = DAT_143711f30;  // Mod Mine Explode Chance
    DAT_143711fc0[4].conditions = DAT_143711ef0;  // Mod Incoming Limb Damage
    DAT_143711fc0[5].conditions = DAT_143711e80;  // Mod Book Actor Value Bonus
    DAT_143711fc0[6].conditions = DAT_143711e80;  // Mod Recovered Health
    DAT_143711fc0[7].conditions = DAT_143711ee0;  // Set Should Attack
    DAT_143711fc0[8].conditions = DAT_143711ed0;  // Mod Buy Prices
    DAT_143711fc0[9].conditions = DAT_143711ed0;  // Add Leveled List On Death
    DAT_143711fc0[10].conditions = DAT_143711e80;  // Set Max Carry Weight
    DAT_143711fc0[11].conditions = DAT_143711f40;  // Mod Addiction Chance
    DAT_143711fc0[12].conditions = DAT_143711e80;  // Mod Addiction Duration
    DAT_143711fc0[13].conditions = DAT_143711e80;  // Mod Positive Chem Duration
    DAT_143711fc0[14].conditions = DAT_143711ed0;  // Activate
    DAT_143711fc0[15].conditions = DAT_143711e80;  // Ignore Running During Detection
    DAT_143711fc0[16].conditions = DAT_143711e80;  // Ignore Broken Lock
    DAT_143711fc0[17].conditions = DAT_143711eb0;  // Mod Enemy Critical Hit Chance
    DAT_143711fc0[18].conditions = DAT_143711eb0;  // Mod Sneak Attack Mult
    DAT_143711fc0[19].conditions = DAT_143711e80;  // Mod Max Placeable Mines
    DAT_143711fc0[20].conditions = DAT_143711e90;  // Mod Bow Zoom
    DAT_143711fc0[21].conditions = DAT_143711e80;  // Mod Recover Arrow Chance
    DAT_143711fc0[22].conditions = DAT_143711eb0;  // Mod Exp
    DAT_143711fc0[23].conditions = DAT_143711e80;  // Mod Telekinesis Distance
    DAT_143711fc0[24].conditions = DAT_143711e80;  // Mod Telekinesis Damage Mult
    DAT_143711fc0[25].conditions = DAT_143711ed0;  // Mod Telekinesis Damage
    DAT_143711fc0[26].conditions = DAT_143711ed0;  // Mod Bashing Damage
    DAT_143711fc0[27].conditions = DAT_143711e90;  // Mod Power Attack Action Points
    DAT_143711fc0[28].conditions = DAT_143711eb0;  // Mod Power Attack Damage
    DAT_143711fc0[29].conditions = DAT_143711f50;  // Mod Spell Magnitude
    DAT_143711fc0[30].conditions = DAT_143711f50;  // Mod Spell Duration
    DAT_143711fc0[31].conditions = DAT_143711f50;  // Mod Secondary Value Weight
    DAT_143711fc0[32].conditions = DAT_143711f20;  // Mod Armor Weight
    DAT_143711fc0[33].conditions = DAT_143711ee0;  // Mod Incoming Stagger
    DAT_143711fc0[34].conditions = DAT_143711ed0;  // Mod Target Stagger
    DAT_143711fc0[35].conditions = DAT_143711eb0;  // Mod Weapon Attack Damage
    DAT_143711fc0[36].conditions = DAT_143711ef0;  // Mod Incoming Weapon Damage
    DAT_143711fc0[37].conditions = DAT_143711eb0;  // Mod Target Damage Resistance
    DAT_143711fc0[38].conditions = DAT_143711f40;  // Mod Spell Cost
    DAT_143711fc0[39].conditions = DAT_143711e80;  // Mod Percent Blocked
    DAT_143711fc0[40].conditions = DAT_143711e80;  // Mod Shield Deflect Arrow Chance
    DAT_143711fc0[41].conditions = DAT_143711f40;  // Mod Incoming Spell Magnitude
    DAT_143711fc0[42].conditions = DAT_143711f40;  // Mod Incoming Spell Duration
    DAT_143711fc0[43].conditions = DAT_143711ed0;  // Mod Player Intimidation
    DAT_143711fc0[44].conditions = DAT_143711eb0;  // Mod Ricochet Chance
    DAT_143711fc0[45].conditions = DAT_143711eb0;  // Mod Ricochet Damage
    DAT_143711fc0[46].conditions = DAT_143711ed0;  // Mod Bribe Amount
    DAT_143711fc0[47].conditions = DAT_143711ed0;  // Mod Detection Light
    DAT_143711fc0[48].conditions = DAT_143711ed0;  // Mod Detection Movement
    DAT_143711fc0[49].conditions = DAT_143711e80;  // Mod Scrap Reward Mult
    DAT_143711fc0[50].conditions = DAT_143711e90;  // Set Sweep Attack
    DAT_143711fc0[51].conditions = DAT_143711eb0;  // Apply Combat Hit Spell
    DAT_143711fc0[52].conditions = DAT_143711ed0;  // Apply Bashing Spell
    DAT_143711fc0[53].conditions = DAT_143711f50;  // Apply Reanimate Spell
    DAT_143711fc0[54].conditions = DAT_143711e80;  // Set Boolean Graph Variable
    DAT_143711fc0[55].conditions = DAT_143711f40;  // Mod Spell Casting Sound Event
    DAT_143711fc0[56].conditions = DAT_143711f70;  // Mod Pickpocket Chance
    DAT_143711fc0[57].conditions = DAT_143711ed0;  // Mod Detection Sneak Skill
    DAT_143711fc0[58].conditions = DAT_143711e80;  // Mod Falling Damage
    DAT_143711fc0[59].conditions = DAT_143711f80;  // Mod Lockpick Sweet Spot
    DAT_143711fc0[60].conditions = DAT_143711ed0;  // Mod Sell Prices
    DAT_143711fc0[61].conditions = DAT_143711f70;  // Set Pickpocket Equipped Item
    DAT_143711fc0[62].conditions = DAT_143711e80;  // Set Player Gate Lockpick
    DAT_143711fc0[63].conditions = DAT_143711e80;  // Set Lockpick Starting Arc
    DAT_143711fc0[64].conditions = DAT_143711e80;  // Set Progression Picking
    DAT_143711fc0[65].conditions = DAT_143711e80;  // Set Lockpicks Unbreakable 
    DAT_143711fc0[66].conditions = DAT_143711e80;  // Mod Alchemy Effectiveness
    DAT_143711fc0[67].conditions = DAT_143711ef0;  // Apply Weapon Swing Spell
    DAT_143711fc0[68].conditions = DAT_143711f40;  // Mod Commanded Actor Limit
    DAT_143711fc0[69].conditions = DAT_143711e80;  // Apply Sneaking Spell
    DAT_143711fc0[70].conditions = DAT_143711f40;  // Mod Player Magic Slowdown
    DAT_143711fc0[71].conditions = DAT_143711f40;  // Mod Ward Magicka Absorption Pct
    DAT_143711fc0[72].conditions = DAT_143711f40;  // Mod Initial Ingredient Effects Learned
    DAT_143711fc0[73].conditions = DAT_143711e80;  // Purify Alchemy Ingredients
    DAT_143711fc0[74].conditions = DAT_143711ed0;  // Set Filter Activation
    DAT_143711fc0[75].conditions = DAT_143711f40;  // Set Dual Cast
    DAT_143711fc0[76].conditions = DAT_143711ed0;  // Mod Outgoing Explosion Limb Damage
    DAT_143711fc0[77].conditions = DAT_143711f60;  // Mod Enchantment Power
    DAT_143711fc0[78].conditions = DAT_143711f70;  // Mod Soul Pct Captured to Weapon
    DAT_143711fc0[79].conditions = DAT_143711eb0;  // Mod VATS Attack Action Points
    DAT_143711fc0[80].conditions = DAT_143711eb0;  // Mod Reflect Damage Chance
    DAT_143711fc0[81].conditions = DAT_143711ed0;  // Set Activate Label
    DAT_143711fc0[82].conditions = DAT_143711ed0;  // Mod Kill Experience
    DAT_143711fc0[83].conditions = DAT_143711ea0;  // Mod Poison Dose Count
    DAT_143711fc0[84].conditions = DAT_143711f70;  // Set Apply Placed Item
    DAT_143711fc0[85].conditions = DAT_143711f20;  // Mod Armor Rating
    DAT_143711fc0[86].conditions = DAT_143711f80;  // Mod lockpicking crime chance
    DAT_143711fc0[87].conditions = DAT_143711f20;  // Mod ingredients harvested
    DAT_143711fc0[88].conditions = DAT_143711f40;  // Mod Spell Range (Target Loc.)
    DAT_143711fc0[89].conditions = DAT_143711ed0;  // Mod Critical Charge Mult on Ricochet
    DAT_143711fc0[90].conditions = DAT_143711f80;  // Mod lockpicking key reward chance
    DAT_143711fc0[91].conditions = DAT_143711f80;  // Mod Auto Lockpicking Chance
    DAT_143711fc0[92].conditions = DAT_143711f80;  // Mod Auto Hacking Chance
    DAT_143711fc0[93].conditions = DAT_143711ec0;  // Mod Typed Weapon Attack Damage
    DAT_143711fc0[94].conditions = DAT_143711f00;  // Mod Typed Incoming Weapon Damage
    DAT_143711fc0[95].conditions = DAT_143711ed0;  // Mod Charisma Challenge Chance
    DAT_143711fc0[96].conditions = DAT_143711e80;  // Mod Sprint AP Drain Rate
    DAT_143711fc0[97].conditions = DAT_143711e80;  // Mod Drawn Weapon Weight Speed Effect
    DAT_143711fc0[98].conditions = DAT_143711e80;  // Set Player Gate Hacking
    DAT_143711fc0[99].conditions = DAT_143711e90;  // Mod Player Explosion Damage
    DAT_143711fc0[100].conditions = DAT_143711e80;  // Mod Player Explosion Scale
    DAT_143711fc0[101].conditions = DAT_143711e80;  // Set Rads To Health Mult
    DAT_143711fc0[102].conditions = DAT_143711e80;  // Mod Actor Scope Stability
    DAT_143711fc0[103].conditions = DAT_143711e80;  // Mod Actor Grenade Speed Mult
    DAT_143711fc0[104].conditions = DAT_143711e80;  // Mod Explosion Force
    DAT_143711fc0[105].conditions = DAT_143711e90;  // Mod VATS Penetration Min Visibility
    DAT_143711fc0[106].conditions = DAT_143711e80;  // Mod Rads for Rad Health Max
    DAT_143711fc0[107].conditions = DAT_143711eb0;  // Mod VATS Player AP On Kill Chance
    DAT_143711fc0[108].conditions = DAT_143711eb0;  // Set VATS Fill Critical Bar On Hit
    DAT_143711fc0[109].conditions = DAT_143711eb0;  // Mod VATS Concentrated Fire Chance Bonus
    DAT_143711fc0[110].conditions = DAT_143711e80;  // Mod VATS Critical Count
    DAT_143711fc0[111].conditions = DAT_143711eb0;  // Mod VATS Hold Em Steady Bonus
    DAT_143711fc0[112].conditions = DAT_143711fa0;  // Mod Typed Spell Magnitude
    DAT_143711fc0[113].conditions = DAT_143711f90;  // Mod Typed Incoming Spell Magnitude
    DAT_143711fc0[114].conditions = DAT_143711e90;  // Set VATS Gun-Fu Num Targets For Crits
    DAT_143711fc0[115].conditions = DAT_143711ef0;  // Mod Outgoing Limb Damage
    DAT_143711fc0[116].conditions = DAT_143711e80;  // Mod Restore Action Cost Value
    DAT_143711fc0[117].conditions = DAT_143711e80;  // Mod VATS Reload Action Points
    DAT_143711fc0[118].conditions = DAT_143711ef0;  // Mod Incoming Battery Damage
    DAT_143711fc0[119].conditions = DAT_143711e80;  // Mod VATS Critical Charge
    DAT_143711fc0[120].conditions = DAT_143711e80;  // Mod Exp Location
    DAT_143711fc0[121].conditions = DAT_143711ed0;  // Mod Exp Speech
    DAT_143711fc0[122].conditions = DAT_143711e90;  // Mod VATS Head Shot Chance
    DAT_143711fc0[123].conditions = DAT_143711e80;  // Mod VATS Hit Chance
    DAT_143711fc0[124].conditions = DAT_143711e80;  // Mod Incoming Explosion Damage
    DAT_143711fc0[125].conditions = DAT_143711ed0;  // Mod Ammo Health Mult
    DAT_143711fc0[126].conditions = DAT_143711e80;  // Mod Hacking Guesses
    DAT_143711fc0[127].conditions = DAT_143711e80;  // Mod Terminal Lockout Time
    DAT_143711fc0[128].conditions = DAT_143711ed0;  // Set Undetectable
    DAT_143711fc0[129].conditions = DAT_143711ed0;  // Invest In Vendor
    DAT_143711fc0[130].conditions = DAT_143711eb0;  // Mod Outgoing Limb Bash Damage
    DAT_143711fc0[131].conditions = DAT_143711e80;  // Set Run While Over Encumbered
    DAT_143711fc0[132].conditions = DAT_143711e80;  // Get Component Radar Distance
    DAT_143711fc0[133].conditions = DAT_143711e80;  // Show Grenade Trajectory
    DAT_143711fc0[134].conditions = DAT_143711e90;  // Mod Cone-of-fire Mult
    DAT_143711fc0[135].conditions = DAT_143711e80;  // Mod VATS Concentrated Fire Damage Mult
    DAT_143711fc0[136].conditions = DAT_143711eb0;  // Apply Bloody Mess Spell
    DAT_143711fc0[137].conditions = DAT_143711e80;  // Mod VATS Critical Fill Chance On Bank
    DAT_143711fc0[138].conditions = DAT_143711e80;  // Mod VATS Critical Fill Chance On Use
    DAT_143711fc0[139].conditions = DAT_143711e80;  // Set VATS Critical Fill On AP Reward
    DAT_143711fc0[140].conditions = DAT_143711e80;  // Set VATS Critical Fill On Stranger
    DAT_143711fc0[141].conditions = DAT_143711e90;  // Mod Gun Range Mult
    DAT_143711fc0[142].conditions = DAT_143711e80;  // Mod Scope Hold Breath AP Drain Mult
    DAT_143711fc0[143].conditions = DAT_143711eb0;  // Set Force Decapitate
    DAT_143711fc0[144].conditions = DAT_143711e80;  // Mod VATS Shoot Explosive Damage Mult
    DAT_143711fc0[145].conditions = DAT_143711e90;  // Mod Scrounger Fill Ammo Chance
    DAT_143711fc0[146].conditions = DAT_143711ed0;  // Set Can Explode Pants
    DAT_143711fc0[147].conditions = DAT_143711e90;  // Set VATS Penetration Full Damage
    DAT_143711fc0[148].conditions = DAT_143711e90;  // Mod VATS Gun-Fu 2nd Target Dmg Mult
    DAT_143711fc0[149].conditions = DAT_143711e90;  // Mod VATS Gun-Fu 3rd Target Dmg Mult
    DAT_143711fc0[150].conditions = DAT_143711e90;  // Mod VATS Gun-Fu 4th+ Target Dmg Mult
    DAT_143711fc0[151].conditions = DAT_143711e90;  // Mod VATS Blitz Max Distance
    DAT_143711fc0[152].conditions = DAT_143711e90;  // Set VATS Blitz Max Dmg Mult
    DAT_143711fc0[153].conditions = DAT_143711e90;  // Mod VATS Blitz Dmg Bonus Dist
    DAT_143711fc0[154].conditions = DAT_143711e90;  // Mod Bash Critical Chance
    DAT_143711fc0[155].conditions = DAT_143711eb0;  // VATS Apply Paralyzing Palm Spell
    DAT_143711fc0[156].conditions = DAT_143711e80;  // Mod Fatigue for Fatigue AP Max
    DAT_143711fc0[157].conditions = DAT_143711e80;  // Set Fatigue to AP Mult
}
}   // namespace f4m_1429d2d30
