// src/f4staging/f4blk_142a60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a62000
namespace f4m_142a62000 {
void FUN_142bbc590();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62000()
{
    FUN_142936bcc(FUN_142bbc590);
}
}   // namespace f4m_142a62000

// @f4 0x142a62010
namespace f4m_142a62010 {
void FUN_142bbc5a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62010()
{
    FUN_142936bcc(FUN_142bbc5a0);
}
}   // namespace f4m_142a62010

// @f4 0x142a62020
namespace f4m_142a62020 {
// Data object whose address is passed to the callee.
extern char DAT_142bbc5b0;

// Callee taking the object address.
void FUN_142936bcc(void* object);

// Forwards the address of the data object to the callee in tail position.
void FUN_142a62020()
{
    FUN_142936bcc(&DAT_142bbc5b0);
}
}   // namespace f4m_142a62020

// @f4 0x142a62030
namespace f4m_142a62030 {
void FUN_142bbc5c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62030()
{
    FUN_142936bcc(FUN_142bbc5c0);
}
}   // namespace f4m_142a62030

// @f4 0x142a62040
namespace f4m_142a62040 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc5d0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62040()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbc5d0);
}
}   // namespace f4m_142a62040

// @f4 0x142a62060
namespace f4m_142a62060 {
struct GlobalObject;
extern GlobalObject DAT_1458ceba0;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc5e0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62060()
{
    FUN_141b41ca0(&DAT_1458ceba0);
    return FUN_142936bcc(FUN_142bbc5e0);
}
}   // namespace f4m_142a62060

// @f4 0x142a62080
namespace f4m_142a62080 {
struct GlobalObject;
extern GlobalObject DAT_145a03240;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc5f0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62080()
{
    FUN_141b41ca0(&DAT_145a03240);
    return FUN_142936bcc(FUN_142bbc5f0);
}
}   // namespace f4m_142a62080

// @f4 0x142a620a0
namespace f4m_142a620a0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd050;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc600();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a620a0()
{
    FUN_141b41ca0(&DAT_1458cd050);
    return FUN_142936bcc(FUN_142bbc600);
}
}   // namespace f4m_142a620a0

// @f4 0x142a620c0
namespace f4m_142a620c0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc610();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a620c0()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbc610);
}
}   // namespace f4m_142a620c0

// @f4 0x142a620e0
namespace f4m_142a620e0 {
struct GlobalObject;
extern GlobalObject DAT_1458ceba8;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc620();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a620e0()
{
    FUN_141b41ca0(&DAT_1458ceba8);
    return FUN_142936bcc(FUN_142bbc620);
}
}   // namespace f4m_142a620e0

// @f4 0x142a62100
namespace f4m_142a62100 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc630();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62100()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbc630);
}
}   // namespace f4m_142a62100

// @f4 0x142a62120
namespace f4m_142a62120 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc640();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62120()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbc640);
}
}   // namespace f4m_142a62120

// @f4 0x142a62140
namespace f4m_142a62140 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc650();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62140()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbc650);
}
}   // namespace f4m_142a62140

// @f4 0x142a62160
namespace f4m_142a62160 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc660();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62160()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbc660);
}
}   // namespace f4m_142a62160

// @f4 0x142a62180
namespace f4m_142a62180 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc670();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62180()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbc670);
}
}   // namespace f4m_142a62180

// @f4 0x142a621a0
namespace f4m_142a621a0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc680();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a621a0()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbc680);
}
}   // namespace f4m_142a621a0

// @f4 0x142a621c0
namespace f4m_142a621c0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc690();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a621c0()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbc690);
}
}   // namespace f4m_142a621c0

// @f4 0x142a621e0
namespace f4m_142a621e0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc6a0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a621e0()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbc6a0);
}
}   // namespace f4m_142a621e0

// @f4 0x142a62200
namespace f4m_142a62200 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc6b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62200()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbc6b0);
}
}   // namespace f4m_142a62200

// @f4 0x142a62220
namespace f4m_142a62220 {
struct GlobalObject;
extern GlobalObject DAT_145a03248;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc6c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62220()
{
    FUN_141b41ca0(&DAT_145a03248);
    return FUN_142936bcc(FUN_142bbc6c0);
}
}   // namespace f4m_142a62220

// @f4 0x142a62240
namespace f4m_142a62240 {
extern float DAT_145a05af4;
extern float DAT_145a05af0;

// Derives one global setting from another at startup.
void FUN_142a62240()
{
    DAT_145a05af0 = DAT_145a05af4 * 15.0f;
}
}   // namespace f4m_142a62240

// @f4 0x142a62260
namespace f4m_142a62260 {
extern float DAT_1437428f4;
extern float DAT_145a05af4;

void FUN_142a62260()
{
    DAT_145a05af4 = DAT_1437428f4;
}
}   // namespace f4m_142a62260

// @f4 0x142a62280
namespace f4m_142a62280 {
extern unsigned char DAT_145a05b00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a62280()
{
	FUN_1414a5bf0(DAT_145a05b00, 0);
}
}   // namespace f4m_142a62280

// @f4 0x142a62290
namespace f4m_142a62290 {
extern float DAT_14374297c;
extern float DAT_145a05b10;

// Derives one global setting from another at startup.
void FUN_142a62290()
{
    DAT_145a05b10 = 1.0f / DAT_14374297c;
}
}   // namespace f4m_142a62290

// @f4 0x142a622b0
namespace f4m_142a622b0 {
extern float DAT_145a05af0;
extern float DAT_145a05b0c;

void FUN_142a622b0()
{
    DAT_145a05b0c = DAT_145a05af0;
}
}   // namespace f4m_142a622b0

// @f4 0x142a622d0
namespace f4m_142a622d0 {
extern float DAT_145a05af0;
extern float DAT_145a05af8;

void FUN_142a622d0()
{
    DAT_145a05af8 = DAT_145a05af0;
}
}   // namespace f4m_142a622d0

// @f4 0x142a622f0
namespace f4m_142a622f0 {
extern float DAT_145a05af4;
extern float DAT_145a05afc;

void FUN_142a622f0()
{
    DAT_145a05afc = DAT_145a05af4;
}
}   // namespace f4m_142a622f0

// @f4 0x142a62310
namespace f4m_142a62310 {
extern float DAT_145a05af4;
extern float DAT_145a05b08;

void FUN_142a62310()
{
    DAT_145a05b08 = DAT_145a05af4;
}
}   // namespace f4m_142a62310

// @f4 0x142a62390
namespace f4m_142a62390 {
extern const char* DAT_143742918;
extern const char* DAT_143742930;
extern const char* DAT_143742948;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_143742910;
extern unsigned char DAT_143742928;
extern unsigned char DAT_143742940;
extern unsigned char DAT_143742958;
extern void* DAT_143742908;
extern void* DAT_143742920;
extern void* DAT_143742938;
extern void* DAT_143742950;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
extern void* DAT_145a05130;
void* FUN_142936bcc(void (*)());
void FUN_142b519d0();
void FUN_142b519e0();
void FUN_142bb9860();

void* FUN_142a62390()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_143742910 = 1;
    DAT_143742908 = &DAT_145a05130;
    DAT_143742918 = "Preferred Path Only";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742928 = 1;
    DAT_143742920 = &DAT_1458cd1b8;
    DAT_143742930 = "RideHorseIfPossible";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742938 = &DAT_1458cd1b8;
    DAT_143742940 = 0;
    DAT_143742948 = "MinimumDistance";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        DAT_1458cd1c8 = DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143742958 = 0;
    DAT_143742950 = &DAT_1458cd1c8;
    return &DAT_1458cd1c8;
}
}   // namespace f4m_142a62390

// @f4 0x142a624d0
namespace f4m_142a624d0 {
extern float DAT_145a05b10;
extern float DAT_145a05b30;
extern float DAT_145a05b34;
extern float DAT_145a05b38;

// Fills three global settings from one at startup.
void FUN_142a624d0()
{
    DAT_145a05b30 = DAT_145a05b10;
    DAT_145a05b34 = DAT_145a05b10;
    DAT_145a05b38 = DAT_145a05b10;
}
}   // namespace f4m_142a624d0

// @f4 0x142a62500
namespace f4m_142a62500 {
extern float DAT_14374297c;
extern float DAT_145a05b20;
extern float DAT_145a05b24;
extern float DAT_145a05b28;

// Fills three global settings from one at startup.
void FUN_142a62500()
{
    DAT_145a05b20 = DAT_14374297c;
    DAT_145a05b24 = DAT_14374297c;
    DAT_145a05b28 = DAT_14374297c;
}
}   // namespace f4m_142a62500

// @f4 0x142a62530
namespace f4m_142a62530 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbc720();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a62530() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbc720);
}
}   // namespace f4m_142a62530

// @f4 0x142a62560
namespace f4m_142a62560 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a62560()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a62560

// @f4 0x142a62570
namespace f4m_142a62570 {
void FUN_142bbc780();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62570()
{
    FUN_142936bcc(FUN_142bbc780);
}
}   // namespace f4m_142a62570

// @f4 0x142a62580
namespace f4m_142a62580 {
void FUN_142bbc790();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62580()
{
    FUN_142936bcc(FUN_142bbc790);
}
}   // namespace f4m_142a62580

// @f4 0x142a62590
namespace f4m_142a62590 {
void FUN_142bbc7a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62590()
{
    FUN_142936bcc(FUN_142bbc7a0);
}
}   // namespace f4m_142a62590

// @f4 0x142a625a0
namespace f4m_142a625a0 {
extern float DAT_145a05b58;
extern float DAT_145a05b64;

// Derives one global setting from another at startup.
void FUN_142a625a0()
{
    DAT_145a05b64 = DAT_145a05b58 * 15.0f;
}
}   // namespace f4m_142a625a0

// @f4 0x142a625c0
namespace f4m_142a625c0 {
extern float DAT_143742c90;
extern float DAT_145a05b58;

void FUN_142a625c0()
{
    DAT_145a05b58 = DAT_143742c90;
}
}   // namespace f4m_142a625c0

// @f4 0x142a625e0
namespace f4m_142a625e0 {
extern unsigned char DAT_145a05b50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a625e0()
{
	FUN_1414a5bf0(DAT_145a05b50, 0);
}
}   // namespace f4m_142a625e0

// @f4 0x142a625f0
namespace f4m_142a625f0 {
extern float DAT_143742cc4;
extern float DAT_145a05b6c;

// Derives one global setting from another at startup.
void FUN_142a625f0()
{
    DAT_145a05b6c = 1.0f / DAT_143742cc4;
}
}   // namespace f4m_142a625f0

// @f4 0x142a62610
namespace f4m_142a62610 {
extern float DAT_145a05b64;
extern float DAT_145a05b68;

void FUN_142a62610()
{
    DAT_145a05b68 = DAT_145a05b64;
}
}   // namespace f4m_142a62610

// @f4 0x142a62630
namespace f4m_142a62630 {
extern float DAT_145a05b58;
extern float DAT_145a05b5c;

void FUN_142a62630()
{
    DAT_145a05b5c = DAT_145a05b58;
}
}   // namespace f4m_142a62630

// @f4 0x142a62650
namespace f4m_142a62650 {
extern float DAT_145a05b58;
extern float DAT_145a05b60;

void FUN_142a62650()
{
    DAT_145a05b60 = DAT_145a05b58;
}
}   // namespace f4m_142a62650

// @f4 0x142a62670
namespace f4m_142a62670 {
extern float DAT_145a05b6c;
extern float DAT_145a05b80;
extern float DAT_145a05b84;
extern float DAT_145a05b88;

// Fills three global settings from one at startup.
void FUN_142a62670()
{
    DAT_145a05b80 = DAT_145a05b6c;
    DAT_145a05b84 = DAT_145a05b6c;
    DAT_145a05b88 = DAT_145a05b6c;
}
}   // namespace f4m_142a62670

// @f4 0x142a626a0
namespace f4m_142a626a0 {
extern float DAT_143742cc4;
extern float DAT_145a05b70;
extern float DAT_145a05b74;
extern float DAT_145a05b78;

// Fills three global settings from one at startup.
void FUN_142a626a0()
{
    DAT_145a05b70 = DAT_143742cc4;
    DAT_145a05b74 = DAT_143742cc4;
    DAT_145a05b78 = DAT_143742cc4;
}
}   // namespace f4m_142a626a0

// @f4 0x142a626d0
namespace f4m_142a626d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbc7b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a626d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbc7b0);
}
}   // namespace f4m_142a626d0

// @f4 0x142a62700
namespace f4m_142a62700 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a62700()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a62700

// @f4 0x142a62710
namespace f4m_142a62710 {
void FUN_142bbc810();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62710()
{
    FUN_142936bcc(FUN_142bbc810);
}
}   // namespace f4m_142a62710

// @f4 0x142a62720
namespace f4m_142a62720 {
void FUN_142bbc820();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62720()
{
    FUN_142936bcc(FUN_142bbc820);
}
}   // namespace f4m_142a62720

// @f4 0x142a62730
namespace f4m_142a62730 {
void FUN_142bbc830();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62730()
{
    FUN_142936bcc(FUN_142bbc830);
}
}   // namespace f4m_142a62730

// @f4 0x142a62740
namespace f4m_142a62740 {
void FUN_142bbc840();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62740()
{
    FUN_142936bcc(FUN_142bbc840);
}
}   // namespace f4m_142a62740

// @f4 0x142a62750
namespace f4m_142a62750 {
void FUN_142bbc850();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62750()
{
    FUN_142936bcc(FUN_142bbc850);
}
}   // namespace f4m_142a62750

// @f4 0x142a62760
namespace f4m_142a62760 {
void FUN_142bbc860();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62760()
{
    FUN_142936bcc(FUN_142bbc860);
}
}   // namespace f4m_142a62760

// @f4 0x142a62770
namespace f4m_142a62770 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc870();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62770()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbc870);
}
}   // namespace f4m_142a62770

// @f4 0x142a62790
namespace f4m_142a62790 {
struct GlobalObject;
extern GlobalObject DAT_145a03168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc880();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62790()
{
    FUN_141b41ca0(&DAT_145a03168);
    return FUN_142936bcc(FUN_142bbc880);
}
}   // namespace f4m_142a62790

// @f4 0x142a627b0
namespace f4m_142a627b0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc890();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a627b0()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbc890);
}
}   // namespace f4m_142a627b0

// @f4 0x142a627d0
namespace f4m_142a627d0 {
struct GlobalObject;
extern GlobalObject DAT_145a03170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc8a0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a627d0()
{
    FUN_141b41ca0(&DAT_145a03170);
    return FUN_142936bcc(FUN_142bbc8a0);
}
}   // namespace f4m_142a627d0

// @f4 0x142a627f0
namespace f4m_142a627f0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc8b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a627f0()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbc8b0);
}
}   // namespace f4m_142a627f0

// @f4 0x142a62810
namespace f4m_142a62810 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc8c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62810()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbc8c0);
}
}   // namespace f4m_142a62810

// @f4 0x142a62830
namespace f4m_142a62830 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc8d0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62830()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbc8d0);
}
}   // namespace f4m_142a62830

// @f4 0x142a62850
namespace f4m_142a62850 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc8e0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62850()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbc8e0);
}
}   // namespace f4m_142a62850

// @f4 0x142a62870
namespace f4m_142a62870 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc8f0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62870()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbc8f0);
}
}   // namespace f4m_142a62870

// @f4 0x142a62890
namespace f4m_142a62890 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc900();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62890()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbc900);
}
}   // namespace f4m_142a62890

// @f4 0x142a628b0
namespace f4m_142a628b0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc910();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a628b0()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbc910);
}
}   // namespace f4m_142a628b0

// @f4 0x142a628d0
namespace f4m_142a628d0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc920();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a628d0()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbc920);
}
}   // namespace f4m_142a628d0

// @f4 0x142a628f0
namespace f4m_142a628f0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc930();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a628f0()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbc930);
}
}   // namespace f4m_142a628f0

// @f4 0x142a62910
namespace f4m_142a62910 {
extern float DAT_145a05b9c;
extern float DAT_145a05b98;

// Derives one global setting from another at startup.
void FUN_142a62910()
{
    DAT_145a05b98 = DAT_145a05b9c * 15.0f;
}
}   // namespace f4m_142a62910

// @f4 0x142a62930
namespace f4m_142a62930 {
extern float DAT_143742fe8;
extern float DAT_145a05b9c;

void FUN_142a62930()
{
    DAT_145a05b9c = DAT_143742fe8;
}
}   // namespace f4m_142a62930

// @f4 0x142a62950
namespace f4m_142a62950 {
extern unsigned char DAT_145a05ba8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a62950()
{
	FUN_1414a5bf0(DAT_145a05ba8, 0);
}
}   // namespace f4m_142a62950

// @f4 0x142a62960
namespace f4m_142a62960 {
extern float DAT_143743024;
extern float DAT_145a05bb8;

// Derives one global setting from another at startup.
void FUN_142a62960()
{
    DAT_145a05bb8 = 1.0f / DAT_143743024;
}
}   // namespace f4m_142a62960

// @f4 0x142a62980
namespace f4m_142a62980 {
extern float DAT_145a05b98;
extern float DAT_145a05bb4;

void FUN_142a62980()
{
    DAT_145a05bb4 = DAT_145a05b98;
}
}   // namespace f4m_142a62980

// @f4 0x142a629a0
namespace f4m_142a629a0 {
extern float DAT_145a05b98;
extern float DAT_145a05ba0;

void FUN_142a629a0()
{
    DAT_145a05ba0 = DAT_145a05b98;
}
}   // namespace f4m_142a629a0

// @f4 0x142a629c0
namespace f4m_142a629c0 {
extern float DAT_145a05b9c;
extern float DAT_145a05ba4;

void FUN_142a629c0()
{
    DAT_145a05ba4 = DAT_145a05b9c;
}
}   // namespace f4m_142a629c0

// @f4 0x142a629e0
namespace f4m_142a629e0 {
extern float DAT_145a05b9c;
extern float DAT_145a05bb0;

void FUN_142a629e0()
{
    DAT_145a05bb0 = DAT_145a05b9c;
}
}   // namespace f4m_142a629e0

// @f4 0x142a62cb0
namespace f4m_142a62cb0 {
extern unsigned char DAT_143743040[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bbcb00();

void FUN_142a62cb0()
{
    FUN_140151bd0(0x52, DAT_143743040);
    FUN_142936bcc(FUN_142bbcb00);
}
}   // namespace f4m_142a62cb0

// @f4 0x142a62ce0
namespace f4m_142a62ce0 {
extern float DAT_145a05bb8;
extern float DAT_145a05bd0;
extern float DAT_145a05bd4;
extern float DAT_145a05bd8;

// Fills three global settings from one at startup.
void FUN_142a62ce0()
{
    DAT_145a05bd0 = DAT_145a05bb8;
    DAT_145a05bd4 = DAT_145a05bb8;
    DAT_145a05bd8 = DAT_145a05bb8;
}
}   // namespace f4m_142a62ce0

// @f4 0x142a62d10
namespace f4m_142a62d10 {
extern float DAT_143743024;
extern float DAT_145a05bc0;
extern float DAT_145a05bc4;
extern float DAT_145a05bc8;

// Fills three global settings from one at startup.
void FUN_142a62d10()
{
    DAT_145a05bc0 = DAT_143743024;
    DAT_145a05bc4 = DAT_143743024;
    DAT_145a05bc8 = DAT_143743024;
}
}   // namespace f4m_142a62d10

// @f4 0x142a62d40
namespace f4m_142a62d40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbcb30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a62d40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbcb30);
}
}   // namespace f4m_142a62d40

// @f4 0x142a62d70
namespace f4m_142a62d70 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a62d70()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a62d70

// @f4 0x142a62d80
namespace f4m_142a62d80 {
void FUN_142bbcb90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62d80()
{
    FUN_142936bcc(FUN_142bbcb90);
}
}   // namespace f4m_142a62d80

// @f4 0x142a62d90
namespace f4m_142a62d90 {
void FUN_142bbcba0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62d90()
{
    FUN_142936bcc(FUN_142bbcba0);
}
}   // namespace f4m_142a62d90

// @f4 0x142a62da0
namespace f4m_142a62da0 {
extern char DAT_142bbcbb0;
void FUN_142936bcc(void *object);

void FUN_142a62da0() { FUN_142936bcc(&DAT_142bbcbb0); }
}   // namespace f4m_142a62da0

// @f4 0x142a62db0
namespace f4m_142a62db0 {
void FUN_142bbcbc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62db0()
{
    FUN_142936bcc(FUN_142bbcbc0);
}
}   // namespace f4m_142a62db0

// @f4 0x142a62dc0
namespace f4m_142a62dc0 {
void FUN_142bbcbd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62dc0()
{
    FUN_142936bcc(FUN_142bbcbd0);
}
}   // namespace f4m_142a62dc0

// @f4 0x142a62dd0
namespace f4m_142a62dd0 {
void FUN_142bbcbe0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a62dd0()
{
    FUN_142936bcc(FUN_142bbcbe0);
}
}   // namespace f4m_142a62dd0

// @f4 0x142a62de0
namespace f4m_142a62de0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcbf0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62de0()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbcbf0);
}
}   // namespace f4m_142a62de0

// @f4 0x142a62e00
namespace f4m_142a62e00 {
struct GlobalObject;
extern GlobalObject DAT_145a03130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc00();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62e00()
{
    FUN_141b41ca0(&DAT_145a03130);
    return FUN_142936bcc(FUN_142bbcc00);
}
}   // namespace f4m_142a62e00

// @f4 0x142a62e20
namespace f4m_142a62e20 {
struct GlobalObject;
extern GlobalObject DAT_145a03138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc10();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62e20()
{
    FUN_141b41ca0(&DAT_145a03138);
    return FUN_142936bcc(FUN_142bbcc10);
}
}   // namespace f4m_142a62e20

// @f4 0x142a62e40
namespace f4m_142a62e40 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc20();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62e40()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbcc20);
}
}   // namespace f4m_142a62e40

// @f4 0x142a62e60
namespace f4m_142a62e60 {
struct GlobalObject;
extern GlobalObject DAT_145a03140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc30();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62e60()
{
    FUN_141b41ca0(&DAT_145a03140);
    return FUN_142936bcc(FUN_142bbcc30);
}
}   // namespace f4m_142a62e60

// @f4 0x142a62e80
namespace f4m_142a62e80 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc40();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62e80()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbcc40);
}
}   // namespace f4m_142a62e80

// @f4 0x142a62ea0
namespace f4m_142a62ea0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc50();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62ea0()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbcc50);
}
}   // namespace f4m_142a62ea0

// @f4 0x142a62ec0
namespace f4m_142a62ec0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc60();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62ec0()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbcc60);
}
}   // namespace f4m_142a62ec0

// @f4 0x142a62ee0
namespace f4m_142a62ee0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc70();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62ee0()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbcc70);
}
}   // namespace f4m_142a62ee0

// @f4 0x142a62f00
namespace f4m_142a62f00 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcc80();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62f00()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbcc80);
}
}   // namespace f4m_142a62f00

// @f4 0x142a62f20
namespace f4m_142a62f20 {
struct InternedString
{
    const char* text;
};

extern InternedString DAT_1458cd158;
void DAT_142bbcc90();

InternedString* FUN_141b41ca0(InternedString* string);
int FUN_142936bcc(void (*cleanup)());

int FUN_142a62f20()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(DAT_142bbcc90);
}
}   // namespace f4m_142a62f20

// @f4 0x142a62f40
namespace f4m_142a62f40 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbcca0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62f40()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbcca0);
}
}   // namespace f4m_142a62f40

// @f4 0x142a62f60
namespace f4m_142a62f60 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbccb0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62f60()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbccb0);
}
}   // namespace f4m_142a62f60

// @f4 0x142a62f80
namespace f4m_142a62f80 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbccc0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a62f80()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbccc0);
}
}   // namespace f4m_142a62f80

// @f4 0x142a62fa0
namespace f4m_142a62fa0 {
extern float DAT_145a05be4;
extern float DAT_145a05be0;

// Derives one global setting from another at startup.
void FUN_142a62fa0()
{
    DAT_145a05be0 = DAT_145a05be4 * 15.0f;
}
}   // namespace f4m_142a62fa0

// @f4 0x142a62fc0
namespace f4m_142a62fc0 {
extern float DAT_143743180;
extern float DAT_145a05be4;

void FUN_142a62fc0()
{
    DAT_145a05be4 = DAT_143743180;
}
}   // namespace f4m_142a62fc0

// @f4 0x142a62fe0
namespace f4m_142a62fe0 {
extern unsigned char DAT_145a05bf0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a62fe0()
{
	FUN_1414a5bf0(DAT_145a05bf0, 0);
}
}   // namespace f4m_142a62fe0

// @f4 0x142a62ff0
namespace f4m_142a62ff0 {
extern float DAT_1437431b4;
extern float DAT_145a05c00;

// Derives one global setting from another at startup.
void FUN_142a62ff0()
{
    DAT_145a05c00 = 1.0f / DAT_1437431b4;
}
}   // namespace f4m_142a62ff0
