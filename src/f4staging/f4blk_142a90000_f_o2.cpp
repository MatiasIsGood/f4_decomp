// src/f4staging/f4blk_142a90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a9f010
namespace f4m_142a9f010 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9f010()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9f010

// @f4 0x142a9f020
namespace f4m_142a9f020 {
void FUN_142bd9610();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f020()
{
    FUN_142936bcc(FUN_142bd9610);
}
}   // namespace f4m_142a9f020

// @f4 0x142a9f030
namespace f4m_142a9f030 {
void FUN_142bd9620();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f030()
{
    FUN_142936bcc(FUN_142bd9620);
}
}   // namespace f4m_142a9f030

// @f4 0x142a9f040
namespace f4m_142a9f040 {
void FUN_142bd9630();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f040()
{
    FUN_142936bcc(FUN_142bd9630);
}
}   // namespace f4m_142a9f040

// @f4 0x142a9f050
namespace f4m_142a9f050 {
void FUN_142bd9640();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f050()
{
    FUN_142936bcc(FUN_142bd9640);
}
}   // namespace f4m_142a9f050

// @f4 0x142a9f060
namespace f4m_142a9f060 {
void FUN_142bd9650();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f060()
{
    FUN_142936bcc(FUN_142bd9650);
}
}   // namespace f4m_142a9f060

// @f4 0x142a9f070
namespace f4m_142a9f070 {
void FUN_142bd9660();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f070()
{
    FUN_142936bcc(FUN_142bd9660);
}
}   // namespace f4m_142a9f070

// @f4 0x142a9f080
namespace f4m_142a9f080 {
extern float DAT_145a73cdc;
extern float DAT_142c494e8;
extern float DAT_145a73ce8;

void FUN_142a9f080()
{
	DAT_145a73ce8 = DAT_142c494e8 * DAT_145a73cdc;
}
}   // namespace f4m_142a9f080

// @f4 0x142a9f0a0
namespace f4m_142a9f0a0 {
extern float DAT_14378ab64;
extern float DAT_145a73cdc;

void FUN_142a9f0a0()
{
    DAT_145a73cdc = DAT_14378ab64;
}
}   // namespace f4m_142a9f0a0

// @f4 0x142a9f0c0
namespace f4m_142a9f0c0 {
extern unsigned char DAT_145a73cd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9f0c0()
{
	FUN_1414a5bf0(DAT_145a73cd0, 0);
}
}   // namespace f4m_142a9f0c0

// @f4 0x142a9f0d0
namespace f4m_142a9f0d0 {
extern float DAT_14378ab74;
extern float DAT_145a73cd8;

float FUN_142a9f0d0()
{
    DAT_145a73cd8 = 1.0f / DAT_14378ab74;
    return 1.0f / DAT_14378ab74;
}
}   // namespace f4m_142a9f0d0

// @f4 0x142a9f160
namespace f4m_142a9f160 {
extern float DAT_145a73ce8;
extern float DAT_145a73cec;

void FUN_142a9f160()
{
    DAT_145a73cec = DAT_145a73ce8;
}
}   // namespace f4m_142a9f160

// @f4 0x142a9f180
namespace f4m_142a9f180 {
extern float DAT_145a73cdc;
extern float DAT_145a73ce0;

void FUN_142a9f180()
{
    DAT_145a73ce0 = DAT_145a73cdc;
}
}   // namespace f4m_142a9f180

// @f4 0x142a9f1a0
namespace f4m_142a9f1a0 {
extern float DAT_145a73cdc;
extern float DAT_145a73ce4;

void FUN_142a9f1a0()
{
    DAT_145a73ce4 = DAT_145a73cdc;
}
}   // namespace f4m_142a9f1a0

// @f4 0x142a9f1c0
namespace f4m_142a9f1c0 {
extern float DAT_145a73cd8;
extern float DAT_145a73d00;
extern float DAT_145a73d04;
extern float DAT_145a73d08;

void FUN_142a9f1c0()
{
	DAT_145a73d00 = DAT_145a73cd8;
	DAT_145a73d04 = DAT_145a73cd8;
	DAT_145a73d08 = DAT_145a73cd8;
}
}   // namespace f4m_142a9f1c0

// @f4 0x142a9f1f0
namespace f4m_142a9f1f0 {
extern float DAT_14378ab74;
extern float DAT_145a73cf0;
extern float DAT_145a73cf4;
extern float DAT_145a73cf8;

void FUN_142a9f1f0()
{
	DAT_145a73cf0 = DAT_14378ab74;
	DAT_145a73cf4 = DAT_14378ab74;
	DAT_145a73cf8 = DAT_14378ab74;
}
}   // namespace f4m_142a9f1f0

// @f4 0x142a9f220
namespace f4m_142a9f220 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd96b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a9f220() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd96b0);
}
}   // namespace f4m_142a9f220

// @f4 0x142a9f250
namespace f4m_142a9f250 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a9f250()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a9f250

// @f4 0x142a9f260
namespace f4m_142a9f260 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9f260()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a9f260

// @f4 0x142a9f2b0
namespace f4m_142a9f2b0 {
void FUN_142bd9710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f2b0()
{
    FUN_142936bcc(FUN_142bd9710);
}
}   // namespace f4m_142a9f2b0

// @f4 0x142a9f2c0
namespace f4m_142a9f2c0 {
void FUN_142bd9720();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f2c0()
{
    FUN_142936bcc(FUN_142bd9720);
}
}   // namespace f4m_142a9f2c0

// @f4 0x142a9f2d0
namespace f4m_142a9f2d0 {
void FUN_142bd9730();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f2d0()
{
    FUN_142936bcc(FUN_142bd9730);
}
}   // namespace f4m_142a9f2d0

// @f4 0x142a9f2e0
namespace f4m_142a9f2e0 {
void FUN_142bd9740();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f2e0()
{
    FUN_142936bcc(FUN_142bd9740);
}
}   // namespace f4m_142a9f2e0

// @f4 0x142a9f2f0
namespace f4m_142a9f2f0 {
void FUN_142bd9750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f2f0()
{
    FUN_142936bcc(FUN_142bd9750);
}
}   // namespace f4m_142a9f2f0

// @f4 0x142a9f300
namespace f4m_142a9f300 {
void FUN_142bd9760();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f300()
{
    FUN_142936bcc(FUN_142bd9760);
}
}   // namespace f4m_142a9f300

// @f4 0x142a9f310
namespace f4m_142a9f310 {
void FUN_142bd9770();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f310()
{
    FUN_142936bcc(FUN_142bd9770);
}
}   // namespace f4m_142a9f310

// @f4 0x142a9f320
namespace f4m_142a9f320 {
void FUN_142bd9780();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f320()
{
    FUN_142936bcc(FUN_142bd9780);
}
}   // namespace f4m_142a9f320

// @f4 0x142a9f330
namespace f4m_142a9f330 {
void FUN_142bd9790();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f330()
{
    FUN_142936bcc(FUN_142bd9790);
}
}   // namespace f4m_142a9f330

// @f4 0x142a9f340
namespace f4m_142a9f340 {
void FUN_142bd97a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f340()
{
    FUN_142936bcc(FUN_142bd97a0);
}
}   // namespace f4m_142a9f340

// @f4 0x142a9f350
namespace f4m_142a9f350 {
void FUN_142bd97b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f350()
{
    FUN_142936bcc(FUN_142bd97b0);
}
}   // namespace f4m_142a9f350

// @f4 0x142a9f360
namespace f4m_142a9f360 {
void FUN_142bd97c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f360()
{
    FUN_142936bcc(FUN_142bd97c0);
}
}   // namespace f4m_142a9f360

// @f4 0x142a9f370
namespace f4m_142a9f370 {
void FUN_142bd97d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f370()
{
    FUN_142936bcc(FUN_142bd97d0);
}
}   // namespace f4m_142a9f370

// @f4 0x142a9f380
namespace f4m_142a9f380 {
void FUN_142bd97e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f380()
{
    FUN_142936bcc(FUN_142bd97e0);
}
}   // namespace f4m_142a9f380

// @f4 0x142a9f390
namespace f4m_142a9f390 {
void FUN_142bd97f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f390()
{
    FUN_142936bcc(FUN_142bd97f0);
}
}   // namespace f4m_142a9f390

// @f4 0x142a9f3a0
namespace f4m_142a9f3a0 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9800();

void FUN_142a9f3a0()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bd9800);
}
}   // namespace f4m_142a9f3a0

// @f4 0x142a9f3c0
namespace f4m_142a9f3c0 {
extern unsigned char DAT_1458ceae0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9810();

void FUN_142a9f3c0()
{
    FUN_141b41ca0(DAT_1458ceae0);
    FUN_142936bcc(FUN_142bd9810);
}
}   // namespace f4m_142a9f3c0

// @f4 0x142a9f3e0
namespace f4m_142a9f3e0 {
extern unsigned char DAT_1459da1c0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9820();

void FUN_142a9f3e0()
{
    FUN_141b41ca0(DAT_1459da1c0);
    FUN_142936bcc(FUN_142bd9820);
}
}   // namespace f4m_142a9f3e0

// @f4 0x142a9f400
namespace f4m_142a9f400 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9830();

void FUN_142a9f400()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bd9830);
}
}   // namespace f4m_142a9f400

// @f4 0x142a9f420
namespace f4m_142a9f420 {
extern unsigned char DAT_1458ceae8[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9840();

void FUN_142a9f420()
{
    FUN_141b41ca0(DAT_1458ceae8);
    FUN_142936bcc(FUN_142bd9840);
}
}   // namespace f4m_142a9f420

// @f4 0x142a9f440
namespace f4m_142a9f440 {
extern unsigned char DAT_1459da1c8[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9850();

void FUN_142a9f440()
{
    FUN_141b41ca0(DAT_1459da1c8);
    FUN_142936bcc(FUN_142bd9850);
}
}   // namespace f4m_142a9f440

// @f4 0x142a9f460
namespace f4m_142a9f460 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9860();

void FUN_142a9f460()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bd9860);
}
}   // namespace f4m_142a9f460

// @f4 0x142a9f480
namespace f4m_142a9f480 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9870();

void FUN_142a9f480()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bd9870);
}
}   // namespace f4m_142a9f480

// @f4 0x142a9f4a0
namespace f4m_142a9f4a0 {
// FUN_142a9f4a0: runs the FUN_141b41ca0 one-time setup over its singleton state at
// DAT_1458cd170, then forwards to FUN_142936bcc whose result is the return value;
// the second singleton DAT_142bd9880 travels to that callee in rcx.

extern unsigned char DAT_1458cd170; // singleton state consumed by FUN_141b41ca0
extern unsigned char DAT_142bd9880; // singleton forwarded to FUN_142936bcc

void FUN_141b41ca0(unsigned char* state);
int FUN_142936bcc(unsigned char* singleton);

int FUN_142a9f4a0()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(&DAT_142bd9880);
}
}   // namespace f4m_142a9f4a0

// @f4 0x142a9f4c0
namespace f4m_142a9f4c0 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd9890();

void FUN_142a9f4c0()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bd9890);
}
}   // namespace f4m_142a9f4c0

// @f4 0x142a9f4e0
namespace f4m_142a9f4e0 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd98a0();

void FUN_142a9f4e0()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bd98a0);
}
}   // namespace f4m_142a9f4e0

// @f4 0x142a9f500
namespace f4m_142a9f500 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd98b0();

void FUN_142a9f500()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bd98b0);
}
}   // namespace f4m_142a9f500

// @f4 0x142a9f520
namespace f4m_142a9f520 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd98c0();

void FUN_142a9f520()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bd98c0);
}
}   // namespace f4m_142a9f520

// @f4 0x142a9f540
namespace f4m_142a9f540 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd98d0();

void FUN_142a9f540()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bd98d0);
}
}   // namespace f4m_142a9f540

// @f4 0x142a9f560
namespace f4m_142a9f560 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd98e0();

void FUN_142a9f560()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bd98e0);
}
}   // namespace f4m_142a9f560

// @f4 0x142a9f580
namespace f4m_142a9f580 {
extern int DAT_1438cce04;
extern int DAT_145aa42d4;

void FUN_142a9f580()
{
	DAT_145aa42d4 = DAT_1438cce04;
}
}   // namespace f4m_142a9f580

// @f4 0x142a9f590
namespace f4m_142a9f590 {
void FUN_142bd98f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f590()
{
    FUN_142936bcc(FUN_142bd98f0);
}
}   // namespace f4m_142a9f590

// @f4 0x142a9f5a0
namespace f4m_142a9f5a0 {
void FUN_142bd9910();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f5a0()
{
    FUN_142936bcc(FUN_142bd9910);
}
}   // namespace f4m_142a9f5a0

// @f4 0x142a9f5b0
namespace f4m_142a9f5b0 {
void FUN_142bd9930();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f5b0()
{
    FUN_142936bcc(FUN_142bd9930);
}
}   // namespace f4m_142a9f5b0

// @f4 0x142a9f5c0
namespace f4m_142a9f5c0 {
void FUN_142bd9950();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f5c0()
{
    FUN_142936bcc(FUN_142bd9950);
}
}   // namespace f4m_142a9f5c0

// @f4 0x142a9f5d0
namespace f4m_142a9f5d0 {
void FUN_142bd9970();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f5d0()
{
    FUN_142936bcc(FUN_142bd9970);
}
}   // namespace f4m_142a9f5d0

// @f4 0x142a9f5e0
namespace f4m_142a9f5e0 {
void FUN_142bd9990();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f5e0()
{
    FUN_142936bcc(FUN_142bd9990);
}
}   // namespace f4m_142a9f5e0

// @f4 0x142a9f5f0
namespace f4m_142a9f5f0 {
void FUN_142bd99b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a9f5f0()
{
    FUN_142936bcc(FUN_142bd99b0);
}
}   // namespace f4m_142a9f5f0

// @f4 0x142a9f600
namespace f4m_142a9f600 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145aa43a0[];
extern unsigned char DAT_145aa43b0[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd99c0();

void FUN_142a9f600()
{
    FUN_141b10fd0(DAT_145aa43a0);
    FUN_141b10d00(DAT_145aa43b0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145aa43a0;
        FUN_141b10d50(DAT_145aa43b0, &tmp, 8 + 2, 8);
    }
    FUN_142936bcc(FUN_142bd99c0);
}
}   // namespace f4m_142a9f600

// @f4 0x142a9f660
namespace f4m_142a9f660 {
extern float DAT_145aa42bc;
extern float DAT_142c494e8;
extern float DAT_145aa42c8;

void FUN_142a9f660()
{
	DAT_145aa42c8 = DAT_142c494e8 * DAT_145aa42bc;
}
}   // namespace f4m_142a9f660

// @f4 0x142a9f680
namespace f4m_142a9f680 {
extern float DAT_14378e430;
extern float DAT_145aa42bc;

void FUN_142a9f680()
{
    DAT_145aa42bc = DAT_14378e430;
}
}   // namespace f4m_142a9f680

// @f4 0x142a9f6a0
namespace f4m_142a9f6a0 {
extern unsigned char DAT_145aa42b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a9f6a0()
{
	FUN_1414a5bf0(DAT_145aa42b0, 0);
}
}   // namespace f4m_142a9f6a0

// @f4 0x142a9f720
namespace f4m_142a9f720 {
extern unsigned char DAT_145aa42ad[];
void FUN_141c61a50(void*);

void FUN_142a9f720()
{
    FUN_141c61a50(DAT_145aa42ad);
}
}   // namespace f4m_142a9f720
