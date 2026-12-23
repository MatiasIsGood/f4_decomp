// src/f4staging/f4blk_142ad0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf000
namespace f4m_142adf000 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf6c0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbc80();

void FUN_142adf000()
{
    FUN_141b41d40(DAT_145adf6c0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbc80);
}
}   // namespace f4m_142adf000

// @f4 0x142adf030
namespace f4m_142adf030 {
class BSFixedString;
extern BSFixedString DAT_145adf700;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbc90();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnDistanceGreaterThan" event literal.
void InitializeOnDistanceGreaterThanFixedString()
{
    FUN_141b41d40(&DAT_145adf700, "OnDistanceGreaterThan");
    FUN_142936bcc(FUN_142bfbc90);
}
}   // namespace f4m_142adf030

// @f4 0x142adf060
namespace f4m_142adf060 {
class BSFixedString;
extern BSFixedString DAT_145adf6f8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbca0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnDistanceLessThan" event literal.
void InitializeOnDistanceLessThanFixedString()
{
    FUN_141b41d40(&DAT_145adf6f8, "OnDistanceLessThan");
    FUN_142936bcc(FUN_142bfbca0);
}
}   // namespace f4m_142adf060

// @f4 0x142adf090
namespace f4m_142adf090 {
class BSFixedString;

extern BSFixedString DAT_145adf6d8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbcb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf090()
{
    FUN_141b41d40(&DAT_145adf6d8, "self");
    FUN_142936bcc(FUN_142bfbcb0);
}
}   // namespace f4m_142adf090

// @f4 0x142adf0c0
namespace f4m_142adf0c0 {
class BSFixedString;

extern BSFixedString DAT_145adf6d0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbcc0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf0c0()
{
    FUN_141b41d40(&DAT_145adf6d0, "::State");
    FUN_142936bcc(FUN_142bfbcc0);
}
}   // namespace f4m_142adf0c0

// @f4 0x142adf0f0
namespace f4m_142adf0f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf6c8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbcd0();

void FUN_142adf0f0()
{
    FUN_141b41d40(DAT_145adf6c8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbcd0);
}
}   // namespace f4m_142adf0f0

// @f4 0x142adf120
namespace f4m_142adf120 {
class BSFixedString;

extern BSFixedString DAT_145adf6f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbce0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf120()
{
    FUN_141b41d40(&DAT_145adf6f0, "conditional");
    FUN_142936bcc(FUN_142bfbce0);
}
}   // namespace f4m_142adf120

// @f4 0x142adf160
namespace f4m_142adf160 {
class BSFixedString;

extern BSFixedString DAT_145adf730;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbd00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf160()
{
    FUN_141b41d40(&DAT_145adf730, "ScriptObject");
    FUN_142936bcc(FUN_142bfbd00);
}
}   // namespace f4m_142adf160

// @f4 0x142adf190
namespace f4m_142adf190 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf710[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbd10();

void FUN_142adf190()
{
    FUN_141b41d40(DAT_145adf710, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbd10);
}
}   // namespace f4m_142adf190

// @f4 0x142adf1c0
namespace f4m_142adf1c0 {
class BSFixedString;

extern BSFixedString DAT_145adf728;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbd20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf1c0()
{
    FUN_141b41d40(&DAT_145adf728, "self");
    FUN_142936bcc(FUN_142bfbd20);
}
}   // namespace f4m_142adf1c0

// @f4 0x142adf1f0
namespace f4m_142adf1f0 {
class BSFixedString;

extern BSFixedString DAT_145adf720;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbd30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf1f0()
{
    FUN_141b41d40(&DAT_145adf720, "::State");
    FUN_142936bcc(FUN_142bfbd30);
}
}   // namespace f4m_142adf1f0

// @f4 0x142adf220
namespace f4m_142adf220 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf718[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbd40();

void FUN_142adf220()
{
    FUN_141b41d40(DAT_145adf718, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbd40);
}
}   // namespace f4m_142adf220

// @f4 0x142adf270
namespace f4m_142adf270 {
extern unsigned char DAT_145adf768[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142adf270()
{
	FUN_1414a5bf0(DAT_145adf768, 0);
}
}   // namespace f4m_142adf270

// @f4 0x142adf280
namespace f4m_142adf280 {
extern float DAT_1438271cc;
extern float DAT_145adf770;

// Derives one global setting from another at startup.
void FUN_142adf280()
{
    DAT_145adf770 = 1.0f / DAT_1438271cc;
}
}   // namespace f4m_142adf280

// @f4 0x142adf2a0
namespace f4m_142adf2a0 {
class BSFixedString;

extern BSFixedString DAT_145adf760;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbd70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf2a0()
{
    FUN_141b41d40(&DAT_145adf760, "ScriptObject");
    FUN_142936bcc(FUN_142bfbd70);
}
}   // namespace f4m_142adf2a0

// @f4 0x142adf2d0
namespace f4m_142adf2d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf740[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbd80();

void FUN_142adf2d0()
{
    FUN_141b41d40(DAT_145adf740, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbd80);
}
}   // namespace f4m_142adf2d0

// @f4 0x142adf300
namespace f4m_142adf300 {
class BSFixedString;
extern BSFixedString DAT_145adf778;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbd90();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStart" event literal.
void InitializeOnPlayerWaitStartFixedString()
{
    FUN_141b41d40(&DAT_145adf778, "OnPlayerWaitStart");
    FUN_142936bcc(FUN_142bfbd90);
}
}   // namespace f4m_142adf300

// @f4 0x142adf330
namespace f4m_142adf330 {
class BSFixedString;
extern BSFixedString DAT_145adf780;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbda0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStop" event literal.
void InitializeOnPlayerWaitStopFixedString()
{
    FUN_141b41d40(&DAT_145adf780, "OnPlayerWaitStop");
    FUN_142936bcc(FUN_142bfbda0);
}
}   // namespace f4m_142adf330

// @f4 0x142adf360
namespace f4m_142adf360 {
class BSFixedString;

extern BSFixedString DAT_145adf758;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbdb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf360()
{
    FUN_141b41d40(&DAT_145adf758, "self");
    FUN_142936bcc(FUN_142bfbdb0);
}
}   // namespace f4m_142adf360

// @f4 0x142adf390
namespace f4m_142adf390 {
class BSFixedString;

extern BSFixedString DAT_145adf750;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbdc0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf390()
{
    FUN_141b41d40(&DAT_145adf750, "::State");
    FUN_142936bcc(FUN_142bfbdc0);
}
}   // namespace f4m_142adf390

// @f4 0x142adf3c0
namespace f4m_142adf3c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adf748[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbdd0();

void FUN_142adf3c0()
{
    FUN_141b41d40(DAT_145adf748, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bfbdd0);
}
}   // namespace f4m_142adf3c0

// @f4 0x142adf3f0
namespace f4m_142adf3f0 {
extern float DAT_145adf770;
extern float DAT_145adf7a0;
extern float DAT_145adf7a4;
extern float DAT_145adf7a8;

void FUN_142adf3f0()
{
	DAT_145adf7a0 = DAT_145adf770;
	DAT_145adf7a4 = DAT_145adf770;
	DAT_145adf7a8 = DAT_145adf770;
}
}   // namespace f4m_142adf3f0

// @f4 0x142adf420
namespace f4m_142adf420 {
extern float DAT_1438271cc;
extern float DAT_145adf790;
extern float DAT_145adf794;
extern float DAT_145adf798;

void FUN_142adf420()
{
	DAT_145adf790 = DAT_1438271cc;
	DAT_145adf794 = DAT_1438271cc;
	DAT_145adf798 = DAT_1438271cc;
}
}   // namespace f4m_142adf420

// @f4 0x142adf450
namespace f4m_142adf450 {
void DAT_142bfbe80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142adf450()
{
    return FUN_142936bcc(DAT_142bfbe80);
}
}   // namespace f4m_142adf450

// @f4 0x142adf460
namespace f4m_142adf460 {
void DAT_142bfbe90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142adf460()
{
    return FUN_142936bcc(DAT_142bfbe90);
}
}   // namespace f4m_142adf460

// @f4 0x142adf470
namespace f4m_142adf470 {
void DAT_142bfbea0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142adf470()
{
    return FUN_142936bcc(DAT_142bfbea0);
}
}   // namespace f4m_142adf470

// @f4 0x142adf480
namespace f4m_142adf480 {
// src: FUN_142adf480 (32 B, family cd1b24141a21b921, 15 members, zero variation).
// Two adjacent 16-byte thunks: each passes the address of a global object with a zero argument to the
// callback pointer at DAT_142c17798 and tail-jumps into it.

extern "C" char DAT_145a73890;
extern "C" char DAT_145a73898;
extern "C" void (*DAT_142c17798)(void*, int);

extern "C" void FUN_142adf480()
{
    DAT_142c17798(&DAT_145a73890, 0);
}

extern "C" void FUN_142adf490()
{
    DAT_142c17798(&DAT_145a73898, 0);
}
}   // namespace f4m_142adf480

// @f4 0x142adf4a0
namespace f4m_142adf4a0 {
extern float DAT_145adf97c;
extern float DAT_145adf944;

// Static initializer: derives one global from another, scaled by ten.
void FUN_142adf4a0()
{
    DAT_145adf944 = DAT_145adf97c * 10.0f;
}
}   // namespace f4m_142adf4a0

// @f4 0x142adf4c0
namespace f4m_142adf4c0 {
extern float DAT_145adf97c;
extern float DAT_145adf92c;

void FUN_142adf4c0()
{
    DAT_145adf92c = DAT_145adf97c * 120.0f;
}
}   // namespace f4m_142adf4c0

// @f4 0x142adf4e0
namespace f4m_142adf4e0 {
extern float DAT_145adf97c;
extern float DAT_145adf958;

// Derives one global setting from another at startup.
void FUN_142adf4e0()
{
    DAT_145adf958 = DAT_145adf97c * 135.0f;
}
}   // namespace f4m_142adf4e0

// @f4 0x142adf500
namespace f4m_142adf500 {
extern float DAT_145adf97c;
extern float DAT_145adf95c;

// Derives one global setting from another at startup.
void FUN_142adf500()
{
    DAT_145adf95c = DAT_145adf97c * 150.0f;
}
}   // namespace f4m_142adf500

// @f4 0x142adf520
namespace f4m_142adf520 {
extern float DAT_145adf97c;
extern float DAT_145adf938;

// Derives one global setting from another at startup.
void FUN_142adf520()
{
    DAT_145adf938 = DAT_145adf97c * 15.0f;
}
}   // namespace f4m_142adf520

// @f4 0x142adf540
namespace f4m_142adf540 {
extern float DAT_145adf97c;
extern float DAT_145adf93c;

// Derives one global setting from another at startup.
void FUN_142adf540()
{
    DAT_145adf93c = DAT_145adf97c * 180.0f;
}
}   // namespace f4m_142adf540

// @f4 0x142adf560
namespace f4m_142adf560 {
extern float DAT_1438277f4;
extern float DAT_145adf97c;

void FUN_142adf560()
{
    DAT_145adf97c = DAT_1438277f4;
}
}   // namespace f4m_142adf560

// @f4 0x142adf580
namespace f4m_142adf580 {
extern float DAT_145adf97c;
extern float DAT_145adf940;

// Derives one global setting from another at startup.
void FUN_142adf580()
{
    DAT_145adf940 = DAT_145adf97c * 270.0f;
}
}   // namespace f4m_142adf580

// @f4 0x142adf5a0
namespace f4m_142adf5a0 {
extern float DAT_145adf97c;
extern float DAT_145adf924;

// Derives one global setting from another at startup.
void FUN_142adf5a0()
{
    DAT_145adf924 = DAT_145adf97c * 30.0f;
}
}   // namespace f4m_142adf5a0

// @f4 0x142adf5c0
namespace f4m_142adf5c0 {
extern float DAT_145adf97c;
extern float DAT_145adf950;

// Derives one global setting from another at startup.
void FUN_142adf5c0()
{
    DAT_145adf950 = DAT_145adf97c * 360.0f;
}
}   // namespace f4m_142adf5c0

// @f4 0x142adf5e0
namespace f4m_142adf5e0 {
extern float DAT_145adf97c;
extern float DAT_145adf930;

// Derives one global setting from another at startup.
void FUN_142adf5e0()
{
    DAT_145adf930 = DAT_145adf97c * 45.0f;
}
}   // namespace f4m_142adf5e0

// @f4 0x142adf600
namespace f4m_142adf600 {
extern float DAT_145adf97c;
extern float DAT_145adf928;

// Derives one global setting from another at startup.
void FUN_142adf600()
{
    DAT_145adf928 = DAT_145adf97c * 5.0f;
}
}   // namespace f4m_142adf600

// @f4 0x142adf620
namespace f4m_142adf620 {
extern float DAT_145adf97c;
extern float DAT_145adf934;

// Derives one global setting from another at startup.
void FUN_142adf620()
{
    DAT_145adf934 = DAT_145adf97c * 60.0f;
}
}   // namespace f4m_142adf620

// @f4 0x142adf640
namespace f4m_142adf640 {
extern float DAT_145adf97c;
extern float DAT_145adf954;

// Derives one global setting from another at startup.
void FUN_142adf640()
{
    DAT_145adf954 = DAT_145adf97c * 75.0f;
}
}   // namespace f4m_142adf640

// @f4 0x142adf660
namespace f4m_142adf660 {
extern float DAT_145adf97c;
extern float DAT_145adf948;

// Derives one global setting from another at startup.
void FUN_142adf660()
{
    DAT_145adf948 = DAT_145adf97c * 90.0f;
}
}   // namespace f4m_142adf660

// @f4 0x142adf680
namespace f4m_142adf680 {
void DAT_142bfbeb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142adf680()
{
    return FUN_142936bcc(DAT_142bfbeb0);
}
}   // namespace f4m_142adf680

// @f4 0x142adf690
namespace f4m_142adf690 {
void DAT_142bfbec0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142adf690()
{
    return FUN_142936bcc(DAT_142bfbec0);
}
}   // namespace f4m_142adf690

// @f4 0x142adf6a0
namespace f4m_142adf6a0 {
void DAT_142bfbed0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142adf6a0()
{
    return FUN_142936bcc(DAT_142bfbed0);
}
}   // namespace f4m_142adf6a0

// @f4 0x142adf6b0
namespace f4m_142adf6b0 {
extern void* DAT_145a73890;

void FUN_142adf6b0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142adf6b0

// @f4 0x142adf6c0
namespace f4m_142adf6c0 {
extern void* DAT_145a73898;

void FUN_142adf6c0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142adf6c0

// @f4 0x142adf6d0
namespace f4m_142adf6d0 {
extern uint64_t DAT_1438278e0;
extern uint64_t DAT_145adfa98;

void FUN_142adf6d0()
{
    DAT_145adfa98 = DAT_1438278e0;
}
}   // namespace f4m_142adf6d0

// @f4 0x142adf6e0
namespace f4m_142adf6e0 {
extern uint64_t DAT_145adfa98;
extern uint64_t DAT_145adfa90;

void FUN_142adf6e0()
{
    DAT_145adfa90 = DAT_145adfa98;
}
}   // namespace f4m_142adf6e0

// @f4 0x142adf6f0
namespace f4m_142adf6f0 {
void FUN_142936bcc(void (*)());
void FUN_142bfbee0();

void FUN_142adf6f0()
{
    FUN_142936bcc(FUN_142bfbee0);
}
}   // namespace f4m_142adf6f0

// @f4 0x142adf700
namespace f4m_142adf700 {
extern float DAT_145adfaac;
extern float DAT_145adfaa8;

// Derives one global setting from another at startup.
void FUN_142adf700()
{
    DAT_145adfaa8 = DAT_145adfaac * 15.0f;
}
}   // namespace f4m_142adf700

// @f4 0x142adf720
namespace f4m_142adf720 {
extern float DAT_143827b60;
extern float DAT_145adfaac;

void FUN_142adf720()
{
    DAT_145adfaac = DAT_143827b60;
}
}   // namespace f4m_142adf720

// @f4 0x142adf740
namespace f4m_142adf740 {
extern unsigned char DAT_145adfab8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142adf740()
{
	FUN_1414a5bf0(DAT_145adfab8, 0);
}
}   // namespace f4m_142adf740

// @f4 0x142adf750
namespace f4m_142adf750 {
class BSFixedString;

extern BSFixedString DAT_145adfac8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbef0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf750()
{
    FUN_141b41d40(&DAT_145adfac8, ".hkt");
    FUN_142936bcc(FUN_142bfbef0);
}
}   // namespace f4m_142adf750

// @f4 0x142adf780
namespace f4m_142adf780 {
extern unsigned char DAT_145adfac8[];
extern unsigned char DAT_145adfb08[];

void* FUN_141b41fe0(void*);
void FUN_141b6f0e0(void*, void*);

void FUN_142adf780()
{
    FUN_141b6f0e0(DAT_145adfb08, FUN_141b41fe0(DAT_145adfac8));
}
}   // namespace f4m_142adf780

// @f4 0x142adf7b0
namespace f4m_142adf7b0 {
class BSFixedString;

extern BSFixedString DAT_145adfac0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbf00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf7b0()
{
    FUN_141b41d40(&DAT_145adfac0, ".hkx");
    FUN_142936bcc(FUN_142bfbf00);
}
}   // namespace f4m_142adf7b0

// @f4 0x142adf7e0
namespace f4m_142adf7e0 {
extern unsigned char DAT_145adfac0[];
extern unsigned char DAT_145adfae8[];

void* FUN_141b41fe0(void*);
void FUN_141b6f0e0(void*, void*);

void FUN_142adf7e0()
{
    FUN_141b6f0e0(DAT_145adfae8, FUN_141b41fe0(DAT_145adfac0));
}
}   // namespace f4m_142adf7e0

// @f4 0x142adf810
namespace f4m_142adf810 {
class BSFixedString;
extern BSFixedString DAT_145adfae0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbf10();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "ProjecthkxDBData" string literal.
void InitializeProjecthkxDBDataFixedString()
{
    FUN_141b41d40(&DAT_145adfae0, "ProjecthkxDBData");
    FUN_142936bcc(FUN_142bfbf10);
}
}   // namespace f4m_142adf810

// @f4 0x142adf840
namespace f4m_142adf840 {
class BSFixedString;

extern BSFixedString DAT_145adfad0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfbf20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142adf840()
{
    FUN_141b41d40(&DAT_145adfad0, ".txt");
    FUN_142936bcc(FUN_142bfbf20);
}
}   // namespace f4m_142adf840

// @f4 0x142adf870
namespace f4m_142adf870 {
extern unsigned char DAT_145adfad0[];
extern unsigned char DAT_145adfaf8[];

void* FUN_141b41fe0(void*);
void FUN_141b6f0e0(void*, void*);

void FUN_142adf870()
{
    FUN_141b6f0e0(DAT_145adfaf8, FUN_141b41fe0(DAT_145adfad0));
}
}   // namespace f4m_142adf870

// @f4 0x142adf8a0
namespace f4m_142adf8a0 {
extern float DAT_145adfaa8;
extern float DAT_145adfab0;

void FUN_142adf8a0()
{
    DAT_145adfab0 = DAT_145adfaa8;
}
}   // namespace f4m_142adf8a0

// @f4 0x142adf8c0
namespace f4m_142adf8c0 {
class BSFixedString;
extern BSFixedString DAT_145adfad8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfbf30();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "hkxDBData" string literal.
void InitializeHkxDBDataFixedString()
{
    FUN_141b41d40(&DAT_145adfad8, "hkxDBData");
    FUN_142936bcc(FUN_142bfbf30);
}
}   // namespace f4m_142adf8c0

// @f4 0x142adf8f0
namespace f4m_142adf8f0 {
extern unsigned char DAT_142bfbf50[];
extern unsigned char DAT_142db9c08[];
extern unsigned char DAT_143827b88[];
extern unsigned char DAT_145adfae0[];
unsigned char FUN_1414a8b60(__int64, __int64, int, __int64, __int64, __int64);
__int64 FUN_1414ad010();
void FUN_1414ad320(__int64);
void FUN_141b10830(__int64, __int64, int);

void FUN_142adf8f0(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)DAT_143827b88);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)FUN_1414ad010();
        v1017 = (__int64)((__int64)(*(__int64*)DAT_145adfae0));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        FUN_141b10830((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)DAT_145adfae0);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)FUN_1414a8b60((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                FUN_1414ad320((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)DAT_145adfae0);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)FUN_1414a8b60((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142db9c08);
    __int64 v1088 = (__int64)((__int64)DAT_142bfbf50);
    *(__int64*)DAT_143827b88 = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142adf8f0

// @f4 0x142adf9c0
namespace f4m_142adf9c0 {
extern unsigned char DAT_142bfbf60[];
extern unsigned char DAT_142db9ba8[];
extern unsigned char DAT_143827b80[];
extern unsigned char DAT_145adfad8[];
unsigned char FUN_1414a8b60(__int64, __int64, int, __int64, __int64, __int64);
__int64 FUN_1414ad010();
void FUN_1414ad320(__int64);
void FUN_141b10830(__int64, __int64, int);

void FUN_142adf9c0(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)DAT_143827b80);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)FUN_1414ad010();
        v1017 = (__int64)((__int64)(*(__int64*)DAT_145adfad8));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        FUN_141b10830((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)DAT_145adfad8);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)FUN_1414a8b60((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                FUN_1414ad320((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)DAT_145adfad8);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)FUN_1414a8b60((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142db9ba8);
    __int64 v1088 = (__int64)((__int64)DAT_142bfbf60);
    *(__int64*)DAT_143827b80 = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142adf9c0

// @f4 0x142adfaf0
namespace f4m_142adfaf0 {
extern uint32_t DAT_145b02960;
extern uint32_t DAT_142bfbfb0;

void FUN_142936bcc(uint32_t* key);

void FUN_142adfaf0()
{
    uint32_t key = TlsAlloc();
    DAT_145b02960 = key;
    FUN_142936bcc(&DAT_142bfbfb0);
}
}   // namespace f4m_142adfaf0

// @f4 0x142adfb20
namespace f4m_142adfb20 {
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
extern Setting DAT_143828f30;   // INISetting "sAnimationArchiveName:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfbfd0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sAnimationArchiveName:Archive": registers it with the INISettingCollection.
// src: STRING "sAnimationArchiveName:Archive" (the key of the setting at DAT_143828f30)
void InitINISetting_sAnimationArchiveName_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143828f30);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfbfd0);
}
}   // namespace f4m_142adfb20

// @f4 0x142adfb80
namespace f4m_142adfb80 {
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
extern Setting DAT_143828f48;   // INISetting "sDLCArchiveNameSuffix:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfc010();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDLCArchiveNameSuffix:Archive": registers it with the INISettingCollection.
// src: STRING "sDLCArchiveNameSuffix:Archive" (the key of the setting at DAT_143828f48)
void InitINISetting_sDLCArchiveNameSuffix_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143828f48);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfc010);
}
}   // namespace f4m_142adfb80

// @f4 0x142adfbe0
namespace f4m_142adfbe0 {
extern unsigned char DAT_145b02970[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142adfbe0()
{
    FUN_141b6f0e0(DAT_145b02970, "DirList.txt");
}
}   // namespace f4m_142adfbe0

// @f4 0x142adfc00
namespace f4m_142adfc00 {
extern unsigned char DAT_145b02968[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142adfc00()
{
	FUN_1414a5bf0(DAT_145b02968, 0);
}
}   // namespace f4m_142adfc00

// @f4 0x142adfc10
namespace f4m_142adfc10 {
extern unsigned char DAT_145b02a48[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142adfc10()
{
	FUN_1414a5bf0(DAT_145b02a48, 0);
}
}   // namespace f4m_142adfc10

// @f4 0x142adfc20
namespace f4m_142adfc20 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* FUN_1414ba380();
void FUN_1414ba360();
void FUN_1414ba370();

extern const char* DAT_145b02a58;
extern const char* DAT_145b02a60;
extern void (*DAT_145b02a68)();
extern void (*DAT_145b02a70)();
extern void* DAT_145b02a78;
extern uint64_t DAT_145b02a80;

void FUN_142adfc20()
{
    void* parent = FUN_1414ba380();
    DAT_145b02a80 = 0x10;
    DAT_145b02a58 = "hkBaseObject";
    DAT_145b02a60 = "!hkBaseObject";
    DAT_145b02a68 = FUN_1414ba360;
    DAT_145b02a70 = FUN_1414ba370;
    DAT_145b02a78 = parent;
}
}   // namespace f4m_142adfc20

// @f4 0x142adfc80
namespace f4m_142adfc80 {
extern unsigned char DAT_143829278[];
extern void* DAT_143829288;
extern void* DAT_145b06c80;

void* FUN_142adfc80()
{
    DAT_143829288 = DAT_145b06c80;
    DAT_145b06c80 = DAT_143829278;
    return DAT_143829278;
}
}   // namespace f4m_142adfc80

// @f4 0x142adfca0
namespace f4m_142adfca0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint64_t DAT_14382a0a0;
extern uint64_t DAT_14382a0d0;
extern uint64_t DAT_143830008;
extern uint64_t DAT_14382a120;

void FUN_142adfca0()
{
    DAT_14382a0d0 = DAT_14382a0a0;
    DAT_14382a120 = DAT_143830008;
}
}   // namespace f4m_142adfca0

// @f4 0x142adfcc0
namespace f4m_142adfcc0 {
extern unsigned char DAT_142dbbb40[];
extern unsigned char DAT_14382a0c0[];
extern unsigned char DAT_145b02a90[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142adfcc0()
{
    FUN_1414ff350(DAT_145b02a90, "hknpShape", DAT_145b06e30, 48, 0, 0, DAT_142dbbb40, 3, DAT_14382a0c0, 6, 0, 0, 0, 2);
}
}   // namespace f4m_142adfcc0

// @f4 0x142adfd30
namespace f4m_142adfd30 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142dbbbb8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b02b10[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142adfd30()
{
    FUN_1414ff350(DAT_145b02b10, "hknpShapeMassProperties", DAT_145b06e30, 48,
                  0, 0, 0, 0, DAT_142dbbbb8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142adfd30

// @f4 0x142adfda0
namespace f4m_142adfda0 {
struct TypeRecord
{
    const char* name;
    const char* otherName;
    const void* first;
    const void* second;
    void* parent;
    size_t size;
};

extern TypeRecord DAT_145b02b60;
extern char DAT_142dbbea8;
extern char DAT_142dbbec0;
extern char DAT_1414d8490;
extern char DAT_1414d84b0;
extern void* FUN_1414d84c0();

// Fills in a static type record at startup.
void FUN_142adfda0()
{
    void* parent = FUN_1414d84c0();
    DAT_145b02b60.size = 0x30;
    DAT_145b02b60.name = &DAT_142dbbea8;
    DAT_145b02b60.otherName = &DAT_142dbbec0;
    DAT_145b02b60.first = &DAT_1414d8490;
    DAT_145b02b60.second = &DAT_1414d84b0;
    DAT_145b02b60.parent = parent;
}
}   // namespace f4m_142adfda0

// @f4 0x142adfe00
namespace f4m_142adfe00 {
extern const char* DAT_145b02ae0;
extern const char* DAT_145b02ae8;
extern void* DAT_145b02af0;
extern void* DAT_145b02af8;
extern void* DAT_145b02b00;
extern unsigned __int64 DAT_145b02b08;
void* FUN_1414d8470();
void FUN_1414d8440(void* apObject);
void FUN_1414d8460(void* apObject);

void FUN_142adfe00()
{
	void* pType = FUN_1414d8470();
	DAT_145b02ae0 = "hknpShape";
	DAT_145b02ae8 = "!hknpShape";
	DAT_145b02af0 = FUN_1414d8440;
	DAT_145b02af8 = FUN_1414d8460;
	DAT_145b02b00 = pType;
	DAT_145b02b08 = 0x30;
}
}   // namespace f4m_142adfe00

// @f4 0x142adfe60
namespace f4m_142adfe60 {
void FUN_142936bcc(void (*)());
void FUN_142bfc050();

void FUN_142adfe60()
{
    FUN_142936bcc(FUN_142bfc050);
}
}   // namespace f4m_142adfe60

// @f4 0x142adfe70
namespace f4m_142adfe70 {
void FUN_142936bcc(void (*)());
void FUN_142bfc060();

void FUN_142adfe70()
{
    FUN_142936bcc(FUN_142bfc060);
}
}   // namespace f4m_142adfe70

// @f4 0x142adfe80
namespace f4m_142adfe80 {
void FUN_142936bcc(void (*)());
void FUN_142bfc070();

void FUN_142adfe80()
{
    FUN_142936bcc(FUN_142bfc070);
}
}   // namespace f4m_142adfe80

// @f4 0x142adfe90
namespace f4m_142adfe90 {
extern unsigned char DAT_142e40880[];
extern unsigned char DAT_145b02b98[];

void FUN_1417fb400(void*, void*, uint32_t, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bfc080();

void FUN_142adfe90(void*, void*, uint32_t value3)
{
    FUN_1417fb400(DAT_145b02b98, DAT_142e40880, value3 | 0xffffffff, "hk_2014.1.0-r1");
    FUN_142936bcc(FUN_142bfc080);
}
}   // namespace f4m_142adfe90

// @f4 0x142adfed0
namespace f4m_142adfed0 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_14382a5d8;
    extern float DAT_14382a5c8;
}

void FUN_142adfed0() {
    void* temp = DAT_145b06c80;
    DAT_14382a5d8 = temp;
    DAT_145b06c80 = (void*)&DAT_14382a5c8;
}
}   // namespace f4m_142adfed0

// @f4 0x142adfef0
namespace f4m_142adfef0 {
void FUN_142bfc090();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142adfef0()
{
    FUN_142936bcc(FUN_142bfc090);
}
}   // namespace f4m_142adfef0

// @f4 0x142adff00
namespace f4m_142adff00 {
extern char DAT_145b02bc0;
void FUN_1414a5bf0(void *object, int value);

void FUN_142adff00() { FUN_1414a5bf0(&DAT_145b02bc0, 0); }
}   // namespace f4m_142adff00

// @f4 0x142adff10
namespace f4m_142adff10 {
void FUN_142bfc0b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142adff10()
{
    FUN_142936bcc(FUN_142bfc0b0);
}
}   // namespace f4m_142adff10

// @f4 0x142adff20
namespace f4m_142adff20 {
extern float DAT_145b02cc4;
extern float DAT_145b02cc0;

// Derives one global setting from another at startup.
void FUN_142adff20()
{
    DAT_145b02cc0 = DAT_145b02cc4 * 15.0f;
}
}   // namespace f4m_142adff20

// @f4 0x142adff40
namespace f4m_142adff40 {
extern float DAT_14382b058;
extern float DAT_145b02cc4;

void FUN_142adff40()
{
    DAT_145b02cc4 = DAT_14382b058;
}
}   // namespace f4m_142adff40

// @f4 0x142adff60
namespace f4m_142adff60 {
extern unsigned char DAT_145b02cd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142adff60()
{
	FUN_1414a5bf0(DAT_145b02cd0, 0);
}
}   // namespace f4m_142adff60

// @f4 0x142adff70
namespace f4m_142adff70 {
extern unsigned char DAT_145b02cd8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bfc0c0();

void FUN_142adff70()
{
    FUN_141b41d40(DAT_145b02cd8, "Meshes/AnimTextData/BehaviorClipInformationAndSubgraphAnimationOffsetsSingleFile.txt");
    FUN_142936bcc(FUN_142bfc0c0);
}
}   // namespace f4m_142adff70

// @f4 0x142adffa0
namespace f4m_142adffa0 {
class BSFixedString;
extern BSFixedString DAT_145b02ce0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bfc0d0();
int FUN_142936bcc(void (*cleanup)());

// src: reasoned from the "SubgraphClipDataDBDataName" string literal.
void InitializeSubgraphClipDataDBDataNameFixedString()
{
    FUN_141b41d40(&DAT_145b02ce0, "SubgraphClipDataDBDataName");
    FUN_142936bcc(FUN_142bfc0d0);
}
}   // namespace f4m_142adffa0

// @f4 0x142adffd0
namespace f4m_142adffd0 {
extern float DAT_145b02cc0;
extern float DAT_145b02cc8;

void FUN_142adffd0()
{
    DAT_145b02cc8 = DAT_145b02cc0;
}
}   // namespace f4m_142adffd0

// @f4 0x142adfff0
namespace f4m_142adfff0 {
extern unsigned char DAT_142bfc0e0[];
extern unsigned char DAT_142dbeaf8[];
extern unsigned char DAT_14382b060[];
extern unsigned char DAT_145b02ce0[];
unsigned char FUN_1414a8b60(__int64, __int64, int, __int64, __int64, __int64);
__int64 FUN_1414ad010();
void FUN_1414ad320(__int64);
void FUN_141b10830(__int64, __int64, int);

void FUN_142adfff0(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)DAT_14382b060);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)FUN_1414ad010();
        v1017 = (__int64)((__int64)(*(__int64*)DAT_145b02ce0));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        FUN_141b10830((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)DAT_145b02ce0);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)FUN_1414a8b60((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                FUN_1414ad320((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)DAT_145b02ce0);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)FUN_1414a8b60((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142dbeaf8);
    __int64 v1088 = (__int64)((__int64)DAT_142bfc0e0);
    *(__int64*)DAT_14382b060 = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142adfff0
