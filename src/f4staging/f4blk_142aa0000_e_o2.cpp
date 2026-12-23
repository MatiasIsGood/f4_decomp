// src/f4staging/f4blk_142aa0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aae020
namespace f4m_142aae020 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aae020()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aae020

// @f4 0x142aae030
namespace f4m_142aae030 {
void FUN_142936bcc(void (*)());
void FUN_142be4dc0();

void FUN_142aae030()
{
    FUN_142936bcc(FUN_142be4dc0);
}
}   // namespace f4m_142aae030

// @f4 0x142aae040
namespace f4m_142aae040 {
void FUN_142936bcc(void (*)());
void FUN_142be4dd0();

void FUN_142aae040()
{
    FUN_142936bcc(FUN_142be4dd0);
}
}   // namespace f4m_142aae040

// @f4 0x142aae050
namespace f4m_142aae050 {
void FUN_142936bcc(void (*)());
void FUN_142be4de0();

void FUN_142aae050()
{
    FUN_142936bcc(FUN_142be4de0);
}
}   // namespace f4m_142aae050

// @f4 0x142aae060
namespace f4m_142aae060 {
void FUN_142936bcc(void (*)());
void FUN_142be4df0();

void FUN_142aae060()
{
    FUN_142936bcc(FUN_142be4df0);
}
}   // namespace f4m_142aae060

// @f4 0x142aae070
namespace f4m_142aae070 {
extern float DAT_145ad2890;
extern float DAT_142c494e8;
extern float DAT_145ad289c;

void FUN_142aae070()
{
	DAT_145ad289c = DAT_142c494e8 * DAT_145ad2890;
}
}   // namespace f4m_142aae070

// @f4 0x142aae090
namespace f4m_142aae090 {
extern float DAT_143797eac;
extern float DAT_145ad2890;

void FUN_142aae090()
{
    DAT_145ad2890 = DAT_143797eac;
}
}   // namespace f4m_142aae090

// @f4 0x142aae0b0
namespace f4m_142aae0b0 {
extern unsigned char DAT_145ad28a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aae0b0()
{
	FUN_1414a5bf0(DAT_145ad28a8, 0);
}
}   // namespace f4m_142aae0b0

// @f4 0x142aae0c0
namespace f4m_142aae0c0 {
extern int DAT_1458ceaf0;
extern unsigned char DAT_145ad28b8[];
void FUN_140f23490(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142be4e00();

void FUN_142aae0c0()
{
    if (DAT_1458ceaf0 == 0)
    {
        FUN_141b10470(&DAT_1458ceaf0, "MovementParameters", 0, 0);
    }
    FUN_140f23490(DAT_145ad28b8, DAT_1458ceaf0);
    FUN_142936bcc(FUN_142be4e00);
}
}   // namespace f4m_142aae0c0

// @f4 0x142aae110
namespace f4m_142aae110 {
extern int DAT_145a5e400;
extern unsigned char DAT_145ad28c0[];
void FUN_140f23550(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142be4e10();

void FUN_142aae110()
{
    if (DAT_145a5e400 == 0)
    {
        FUN_141b10470(&DAT_145a5e400, "MovementParametersFixed", 0, 0);
    }
    FUN_140f23550(DAT_145ad28c0, DAT_145a5e400);
    FUN_142936bcc(FUN_142be4e10);
}
}   // namespace f4m_142aae110

// @f4 0x142aae160
namespace f4m_142aae160 {
extern float DAT_143797f10;
extern float DAT_145ad28a4;

float FUN_142aae160()
{
    DAT_145ad28a4 = 1.0f / DAT_143797f10;
    return 1.0f / DAT_143797f10;
}
}   // namespace f4m_142aae160

// @f4 0x142aae260
namespace f4m_142aae260 {
extern float DAT_145ad289c;
extern float DAT_145ad28a0;

void FUN_142aae260()
{
    DAT_145ad28a0 = DAT_145ad289c;
}
}   // namespace f4m_142aae260

// @f4 0x142aae280
namespace f4m_142aae280 {
extern float DAT_145ad289c;
extern float DAT_145ad28b0;

void FUN_142aae280()
{
    DAT_145ad28b0 = DAT_145ad289c;
}
}   // namespace f4m_142aae280

// @f4 0x142aae380
namespace f4m_142aae380 {
extern float DAT_145ad2890;
extern float DAT_145ad2894;

void FUN_142aae380()
{
    DAT_145ad2894 = DAT_145ad2890;
}
}   // namespace f4m_142aae380

// @f4 0x142aae3a0
namespace f4m_142aae3a0 {
extern float DAT_145ad2890;
extern float DAT_145ad2898;

void FUN_142aae3a0()
{
    DAT_145ad2898 = DAT_145ad2890;
}
}   // namespace f4m_142aae3a0

// @f4 0x142aae3c0
namespace f4m_142aae3c0 {
extern float DAT_145ad28a4;
extern float DAT_145ad28e0;
extern float DAT_145ad28e4;
extern float DAT_145ad28e8;

void FUN_142aae3c0()
{
	DAT_145ad28e0 = DAT_145ad28a4;
	DAT_145ad28e4 = DAT_145ad28a4;
	DAT_145ad28e8 = DAT_145ad28a4;
}
}   // namespace f4m_142aae3c0

// @f4 0x142aae3f0
namespace f4m_142aae3f0 {
extern float DAT_143797f10;
extern float DAT_145ad28d0;
extern float DAT_145ad28d4;
extern float DAT_145ad28d8;

void FUN_142aae3f0()
{
	DAT_145ad28d0 = DAT_143797f10;
	DAT_145ad28d4 = DAT_143797f10;
	DAT_145ad28d8 = DAT_143797f10;
}
}   // namespace f4m_142aae3f0

// @f4 0x142aae420
namespace f4m_142aae420 {
extern unsigned char DAT_1438cd038[];
void FUN_142be4f30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aae420() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be4f30);
}
}   // namespace f4m_142aae420

// @f4 0x142aae450
namespace f4m_142aae450 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aae450()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aae450

// @f4 0x142aae460
namespace f4m_142aae460 {
void FUN_142936bcc(void (*)());
void FUN_142be4f90();

void FUN_142aae460()
{
    FUN_142936bcc(FUN_142be4f90);
}
}   // namespace f4m_142aae460

// @f4 0x142aae470
namespace f4m_142aae470 {
void FUN_142936bcc(void (*)());
void FUN_142be4fa0();

void FUN_142aae470()
{
    FUN_142936bcc(FUN_142be4fa0);
}
}   // namespace f4m_142aae470

// @f4 0x142aae480
namespace f4m_142aae480 {
void FUN_142936bcc(void (*)());
void FUN_142be4fb0();

void FUN_142aae480()
{
    FUN_142936bcc(FUN_142be4fb0);
}
}   // namespace f4m_142aae480

// @f4 0x142aae490
namespace f4m_142aae490 {
extern float DAT_145ad2f30;
extern float DAT_142c494e8;
extern float DAT_145ad2f3c;

void FUN_142aae490()
{
	DAT_145ad2f3c = DAT_142c494e8 * DAT_145ad2f30;
}
}   // namespace f4m_142aae490

// @f4 0x142aae4b0
namespace f4m_142aae4b0 {
extern float DAT_143798410;
extern float DAT_145ad2f30;

void FUN_142aae4b0()
{
    DAT_145ad2f30 = DAT_143798410;
}
}   // namespace f4m_142aae4b0

// @f4 0x142aae4d0
namespace f4m_142aae4d0 {
extern unsigned char DAT_145ad2f48[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aae4d0()
{
	FUN_1414a5bf0(DAT_145ad2f48, 0);
}
}   // namespace f4m_142aae4d0

// @f4 0x142aae4e0
namespace f4m_142aae4e0 {
extern float DAT_143798444;
extern float DAT_145ad2f44;

float FUN_142aae4e0()
{
    DAT_145ad2f44 = 1.0f / DAT_143798444;
    return 1.0f / DAT_143798444;
}
}   // namespace f4m_142aae4e0

// @f4 0x142aae500
namespace f4m_142aae500 {
extern float DAT_145ad2f3c;
extern float DAT_145ad2f40;

void FUN_142aae500()
{
    DAT_145ad2f40 = DAT_145ad2f3c;
}
}   // namespace f4m_142aae500

// @f4 0x142aae520
namespace f4m_142aae520 {
extern float DAT_145ad2f30;
extern float DAT_145ad2f34;

void FUN_142aae520()
{
    DAT_145ad2f34 = DAT_145ad2f30;
}
}   // namespace f4m_142aae520

// @f4 0x142aae540
namespace f4m_142aae540 {
extern float DAT_145ad2f30;
extern float DAT_145ad2f38;

void FUN_142aae540()
{
    DAT_145ad2f38 = DAT_145ad2f30;
}
}   // namespace f4m_142aae540

// @f4 0x142aae560
namespace f4m_142aae560 {
extern float DAT_145ad2f44;
extern float DAT_145ad2f60;
extern float DAT_145ad2f64;
extern float DAT_145ad2f68;

void FUN_142aae560()
{
	DAT_145ad2f60 = DAT_145ad2f44;
	DAT_145ad2f64 = DAT_145ad2f44;
	DAT_145ad2f68 = DAT_145ad2f44;
}
}   // namespace f4m_142aae560

// @f4 0x142aae590
namespace f4m_142aae590 {
extern float DAT_143798444;
extern float DAT_145ad2f50;
extern float DAT_145ad2f54;
extern float DAT_145ad2f58;

void FUN_142aae590()
{
	DAT_145ad2f50 = DAT_143798444;
	DAT_145ad2f54 = DAT_143798444;
	DAT_145ad2f58 = DAT_143798444;
}
}   // namespace f4m_142aae590

// @f4 0x142aae5c0
namespace f4m_142aae5c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be4fc0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aae5c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be4fc0);
}
}   // namespace f4m_142aae5c0

// @f4 0x142aae5f0
namespace f4m_142aae5f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aae5f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aae5f0

// @f4 0x142aae600
namespace f4m_142aae600 {
void FUN_142936bcc(void (*)());
void FUN_142be5020();

void FUN_142aae600()
{
    FUN_142936bcc(FUN_142be5020);
}
}   // namespace f4m_142aae600

// @f4 0x142aae610
namespace f4m_142aae610 {
void FUN_142936bcc(void (*)());
void FUN_142be5030();

void FUN_142aae610()
{
    FUN_142936bcc(FUN_142be5030);
}
}   // namespace f4m_142aae610

// @f4 0x142aae620
namespace f4m_142aae620 {
void FUN_142936bcc(void (*)());
void FUN_142be5040();

void FUN_142aae620()
{
    FUN_142936bcc(FUN_142be5040);
}
}   // namespace f4m_142aae620

// @f4 0x142aae630
namespace f4m_142aae630 {
extern float DAT_145ad2f80;
extern float DAT_142c494e8;
extern float DAT_145ad2f8c;

void FUN_142aae630()
{
	DAT_145ad2f8c = DAT_142c494e8 * DAT_145ad2f80;
}
}   // namespace f4m_142aae630

// @f4 0x142aae650
namespace f4m_142aae650 {
extern float DAT_1437986f8;
extern float DAT_145ad2f80;

void FUN_142aae650()
{
    DAT_145ad2f80 = DAT_1437986f8;
}
}   // namespace f4m_142aae650

// @f4 0x142aae670
namespace f4m_142aae670 {
extern unsigned char DAT_145ad2f98[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aae670()
{
	FUN_1414a5bf0(DAT_145ad2f98, 0);
}
}   // namespace f4m_142aae670

// @f4 0x142aae6f0
namespace f4m_142aae6f0 {
extern float DAT_14379872c;
extern float DAT_145ad2f94;

float FUN_142aae6f0()
{
    DAT_145ad2f94 = 1.0f / DAT_14379872c;
    return 1.0f / DAT_14379872c;
}
}   // namespace f4m_142aae6f0

// @f4 0x142aae710
namespace f4m_142aae710 {
extern float DAT_145ad2f8c;
extern float DAT_145ad2f90;

void FUN_142aae710()
{
    DAT_145ad2f90 = DAT_145ad2f8c;
}
}   // namespace f4m_142aae710

// @f4 0x142aae730
namespace f4m_142aae730 {
extern float DAT_145ad2f80;
extern float DAT_145ad2f84;

void FUN_142aae730()
{
    DAT_145ad2f84 = DAT_145ad2f80;
}
}   // namespace f4m_142aae730

// @f4 0x142aae750
namespace f4m_142aae750 {
extern float DAT_145ad2f80;
extern float DAT_145ad2f88;

void FUN_142aae750()
{
    DAT_145ad2f88 = DAT_145ad2f80;
}
}   // namespace f4m_142aae750

// @f4 0x142aae770
namespace f4m_142aae770 {
extern float DAT_145ad2f94;
extern float DAT_145ad2fb0;
extern float DAT_145ad2fb4;
extern float DAT_145ad2fb8;

void FUN_142aae770()
{
	DAT_145ad2fb0 = DAT_145ad2f94;
	DAT_145ad2fb4 = DAT_145ad2f94;
	DAT_145ad2fb8 = DAT_145ad2f94;
}
}   // namespace f4m_142aae770

// @f4 0x142aae7a0
namespace f4m_142aae7a0 {
extern float DAT_14379872c;
extern float DAT_145ad2fa0;
extern float DAT_145ad2fa4;
extern float DAT_145ad2fa8;

void FUN_142aae7a0()
{
	DAT_145ad2fa0 = DAT_14379872c;
	DAT_145ad2fa4 = DAT_14379872c;
	DAT_145ad2fa8 = DAT_14379872c;
}
}   // namespace f4m_142aae7a0

// @f4 0x142aae7d0
namespace f4m_142aae7d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be5090();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aae7d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be5090);
}
}   // namespace f4m_142aae7d0

// @f4 0x142aae800
namespace f4m_142aae800 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aae800()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aae800

// @f4 0x142aae810
namespace f4m_142aae810 {
void FUN_142936bcc(void (*)());
void FUN_142be50f0();

void FUN_142aae810()
{
    FUN_142936bcc(FUN_142be50f0);
}
}   // namespace f4m_142aae810

// @f4 0x142aae820
namespace f4m_142aae820 {
void FUN_142936bcc(void (*)());
void FUN_142be5100();

void FUN_142aae820()
{
    FUN_142936bcc(FUN_142be5100);
}
}   // namespace f4m_142aae820

// @f4 0x142aae830
namespace f4m_142aae830 {
void FUN_142936bcc(void (*)());
void FUN_142be5110();

void FUN_142aae830()
{
    FUN_142936bcc(FUN_142be5110);
}
}   // namespace f4m_142aae830

// @f4 0x142aae840
namespace f4m_142aae840 {
void FUN_142936bcc(void (*)());
void FUN_142be5120();

void FUN_142aae840()
{
    FUN_142936bcc(FUN_142be5120);
}
}   // namespace f4m_142aae840

// @f4 0x142aae850
namespace f4m_142aae850 {
class BSFixedString;

extern BSFixedString DAT_145ad2ff8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be5130();

// src: The initializer's string literal supplies the name.
void InitializeIMovementDirectControlFixedString()
{
    FUN_141b41d40(&DAT_145ad2ff8, "IMovementDirectControl");
    FUN_142936bcc(FUN_142be5130);
}
}   // namespace f4m_142aae850

// @f4 0x142aae880
namespace f4m_142aae880 {
class BSFixedString;

extern BSFixedString DAT_145ad3000;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be5140();

// src: The initializer's string literal supplies the name.
void InitializeIMovementPlannerDirectControlFixedString()
{
    FUN_141b41d40(&DAT_145ad3000, "IMovementPlannerDirectControl");
    FUN_142936bcc(FUN_142be5140);
}
}   // namespace f4m_142aae880

// @f4 0x142aae8b0
namespace f4m_142aae8b0 {
extern float DAT_145ad2fd0;
extern float DAT_142c494e8;
extern float DAT_145ad2fdc;

void FUN_142aae8b0()
{
	DAT_145ad2fdc = DAT_142c494e8 * DAT_145ad2fd0;
}
}   // namespace f4m_142aae8b0

// @f4 0x142aae8d0
namespace f4m_142aae8d0 {
extern float DAT_1437989e8;
extern float DAT_145ad2fd0;

void FUN_142aae8d0()
{
    DAT_145ad2fd0 = DAT_1437989e8;
}
}   // namespace f4m_142aae8d0

// @f4 0x142aae8f0
namespace f4m_142aae8f0 {
extern unsigned char DAT_145ad2fe8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aae8f0()
{
	FUN_1414a5bf0(DAT_145ad2fe8, 0);
}
}   // namespace f4m_142aae8f0

// @f4 0x142aae900
namespace f4m_142aae900 {
extern float DAT_143798a1c;
extern float DAT_145ad2fe4;

float FUN_142aae900()
{
    DAT_145ad2fe4 = 1.0f / DAT_143798a1c;
    return 1.0f / DAT_143798a1c;
}
}   // namespace f4m_142aae900

// @f4 0x142aae920
namespace f4m_142aae920 {
extern float DAT_145ad2fdc;
extern float DAT_145ad2fe0;

void FUN_142aae920()
{
    DAT_145ad2fe0 = DAT_145ad2fdc;
}
}   // namespace f4m_142aae920

// @f4 0x142aae940
namespace f4m_142aae940 {
extern float DAT_145ad2fdc;
extern float DAT_145ad2ff0;

void FUN_142aae940()
{
    DAT_145ad2ff0 = DAT_145ad2fdc;
}
}   // namespace f4m_142aae940

// @f4 0x142aae960
namespace f4m_142aae960 {
extern float DAT_145ad2fd0;
extern float DAT_145ad2fd4;

void FUN_142aae960()
{
    DAT_145ad2fd4 = DAT_145ad2fd0;
}
}   // namespace f4m_142aae960

// @f4 0x142aae980
namespace f4m_142aae980 {
extern float DAT_145ad2fd0;
extern float DAT_145ad2fd8;

void FUN_142aae980()
{
    DAT_145ad2fd8 = DAT_145ad2fd0;
}
}   // namespace f4m_142aae980

// @f4 0x142aae9a0
namespace f4m_142aae9a0 {
extern float DAT_145ad2fe4;
extern float DAT_145ad3020;
extern float DAT_145ad3024;
extern float DAT_145ad3028;

void FUN_142aae9a0()
{
	DAT_145ad3020 = DAT_145ad2fe4;
	DAT_145ad3024 = DAT_145ad2fe4;
	DAT_145ad3028 = DAT_145ad2fe4;
}
}   // namespace f4m_142aae9a0

// @f4 0x142aae9d0
namespace f4m_142aae9d0 {
extern float DAT_143798a1c;
extern float DAT_145ad3010;
extern float DAT_145ad3014;
extern float DAT_145ad3018;

void FUN_142aae9d0()
{
	DAT_145ad3010 = DAT_143798a1c;
	DAT_145ad3014 = DAT_143798a1c;
	DAT_145ad3018 = DAT_143798a1c;
}
}   // namespace f4m_142aae9d0

// @f4 0x142aaea00
namespace f4m_142aaea00 {
extern float DAT_145ad399c;
extern float DAT_142c494e8;
extern float DAT_145ad39a8;

void FUN_142aaea00()
{
	DAT_145ad39a8 = DAT_142c494e8 * DAT_145ad399c;
}
}   // namespace f4m_142aaea00

// @f4 0x142aaea20
namespace f4m_142aaea20 {
extern float DAT_143798c00;
extern float DAT_145ad399c;

void FUN_142aaea20()
{
    DAT_145ad399c = DAT_143798c00;
}
}   // namespace f4m_142aaea20

// @f4 0x142aaea40
namespace f4m_142aaea40 {
extern float DAT_145ad39a8;
extern float DAT_145ad39ac;

void FUN_142aaea40()
{
    DAT_145ad39ac = DAT_145ad39a8;
}
}   // namespace f4m_142aaea40

// @f4 0x142aaea60
namespace f4m_142aaea60 {
extern float DAT_145ad399c;
extern float DAT_145ad39a0;

void FUN_142aaea60()
{
    DAT_145ad39a0 = DAT_145ad399c;
}
}   // namespace f4m_142aaea60

// @f4 0x142aaea80
namespace f4m_142aaea80 {
extern float DAT_145ad399c;
extern float DAT_145ad39a4;

void FUN_142aaea80()
{
    DAT_145ad39a4 = DAT_145ad399c;
}
}   // namespace f4m_142aaea80

// @f4 0x142aaeaa0
namespace f4m_142aaeaa0 {
extern float DAT_145ad39b0;
extern float DAT_142c494e8;
extern float DAT_145ad39bc;

void FUN_142aaeaa0()
{
	DAT_145ad39bc = DAT_142c494e8 * DAT_145ad39b0;
}
}   // namespace f4m_142aaeaa0

// @f4 0x142aaeac0
namespace f4m_142aaeac0 {
extern float DAT_143798d00;
extern float DAT_145ad39b0;

void FUN_142aaeac0()
{
    DAT_145ad39b0 = DAT_143798d00;
}
}   // namespace f4m_142aaeac0

// @f4 0x142aaeae0
namespace f4m_142aaeae0 {
extern "C" char DAT_145ad39d0;
extern "C" unsigned int DAT_145ad39d8;
extern "C" void* DAT_145ad39c8;
extern "C" char DAT_142d47bd8;
extern "C" char DAT_142d47c18;
extern "C" char DAT_142d47c30;
extern "C" char DAT_142be5190;
extern "C" char DAT_142be5180;
extern "C" void FUN_141b41d40(void* str, const char* text);
extern "C" void FUN_142936bcc(void (*fn)());
extern "C" void* FUN_140282470();
extern "C" void FUN_141b10830(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool FUN_1402816e0(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void FUN_140282630(void* table);
extern "C" void FUN_1424e6dc0(unsigned char flags, const void* name);

void FUN_142b3df60()
{
	unsigned int guard = DAT_145ad39d8;
	if ((guard & 1) == 0)
	{
		DAT_145ad39d8 = guard | 1;
		FUN_141b41d40(&DAT_145ad39d0, &DAT_142d47c30);
		FUN_142936bcc((void (*)())&DAT_142be5190);
	}

	void* factory = &DAT_142d47bd8;
	DAT_145ad39c8 = factory;
	{
		void* factoryObj = &DAT_145ad39c8;
		void* table;
		{
			void* mgr = FUN_140282470();
			table = (char*)mgr + 8;
		}
		unsigned int crc;
		FUN_141b10830(&crc, *(unsigned __int64*)&DAT_145ad39d0, 0);
		unsigned int crcVal = crc;
		char functor;
		void** valueSlot = &factoryObj;
		while (!FUN_1402816e0(table, *(void**)((char*)table + 0x618), crcVal, &DAT_145ad39d0, valueSlot, &functor))
			FUN_140282630(table);
	}

	void* vt2 = &DAT_142d47c18;
	DAT_145ad39c8 = vt2;
	FUN_1424e6dc0(0x84, &DAT_145ad39d0);
	FUN_142936bcc((void (*)())&DAT_142be5180);
}
}   // namespace f4m_142aaeae0

// @f4 0x142aaec00
namespace f4m_142aaec00 {
extern float DAT_145ad39bc;
extern float DAT_145ad39c0;

void FUN_142aaec00()
{
    DAT_145ad39c0 = DAT_145ad39bc;
}
}   // namespace f4m_142aaec00

// @f4 0x142aaec20
namespace f4m_142aaec20 {
extern float DAT_145ad39b0;
extern float DAT_145ad39b4;

void FUN_142aaec20()
{
    DAT_145ad39b4 = DAT_145ad39b0;
}
}   // namespace f4m_142aaec20

// @f4 0x142aaec40
namespace f4m_142aaec40 {
extern float DAT_145ad39b0;
extern float DAT_145ad39b8;

void FUN_142aaec40()
{
    DAT_145ad39b8 = DAT_145ad39b0;
}
}   // namespace f4m_142aaec40

// @f4 0x142aaec60
namespace f4m_142aaec60 {
extern unsigned char DAT_1438cd038[];
void FUN_142be51a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aaec60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be51a0);
}
}   // namespace f4m_142aaec60

// @f4 0x142aaec90
namespace f4m_142aaec90 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aaec90()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aaec90

// @f4 0x142aaeca0
namespace f4m_142aaeca0 {
void FUN_142936bcc(void (*)());
void FUN_142be5200();

void FUN_142aaeca0()
{
    FUN_142936bcc(FUN_142be5200);
}
}   // namespace f4m_142aaeca0

// @f4 0x142aaecb0
namespace f4m_142aaecb0 {
void FUN_142936bcc(void (*)());
void FUN_142be5210();

void FUN_142aaecb0()
{
    FUN_142936bcc(FUN_142be5210);
}
}   // namespace f4m_142aaecb0

// @f4 0x142aaecc0
namespace f4m_142aaecc0 {
void FUN_142936bcc(void (*)());
void FUN_142be5220();

void FUN_142aaecc0()
{
    FUN_142936bcc(FUN_142be5220);
}
}   // namespace f4m_142aaecc0

// @f4 0x142aaecd0
namespace f4m_142aaecd0 {
extern float DAT_145ad39e8;
extern float DAT_142c494e8;
extern float DAT_145ad39f4;

void FUN_142aaecd0()
{
	DAT_145ad39f4 = DAT_142c494e8 * DAT_145ad39e8;
}
}   // namespace f4m_142aaecd0

// @f4 0x142aaecf0
namespace f4m_142aaecf0 {
extern float DAT_143798f90;
extern float DAT_145ad39e8;

void FUN_142aaecf0()
{
    DAT_145ad39e8 = DAT_143798f90;
}
}   // namespace f4m_142aaecf0

// @f4 0x142aaed10
namespace f4m_142aaed10 {
extern unsigned char DAT_145ad39e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aaed10()
{
	FUN_1414a5bf0(DAT_145ad39e0, 0);
}
}   // namespace f4m_142aaed10

// @f4 0x142aaee40
namespace f4m_142aaee40 {
extern const float DAT_142c48d60;
extern const float DAT_143798fc4;
extern float DAT_145ad39fc;

// Static initializer: stores the ratio of two constants in a global float.
void FUN_142aaee40()
{
    DAT_145ad39fc = DAT_142c48d60 / DAT_143798fc4;
}
}   // namespace f4m_142aaee40

// @f4 0x142aaee60
namespace f4m_142aaee60 {
extern float DAT_145ad39f4;
extern float DAT_145ad39f8;

void FUN_142aaee60()
{
    DAT_145ad39f8 = DAT_145ad39f4;
}
}   // namespace f4m_142aaee60

// @f4 0x142aaee80
namespace f4m_142aaee80 {
extern float DAT_145ad39e8;
extern float DAT_145ad39ec;

void FUN_142aaee80()
{
    DAT_145ad39ec = DAT_145ad39e8;
}
}   // namespace f4m_142aaee80

// @f4 0x142aaeea0
namespace f4m_142aaeea0 {
extern float DAT_145ad39e8;
extern float DAT_145ad39f0;

void FUN_142aaeea0()
{
    DAT_145ad39f0 = DAT_145ad39e8;
}
}   // namespace f4m_142aaeea0

// @f4 0x142aaeec0
namespace f4m_142aaeec0 {
extern float DAT_145ad39fc;
extern float DAT_145ad3a20;
extern float DAT_145ad3a24;
extern float DAT_145ad3a28;

void FUN_142aaeec0()
{
	DAT_145ad3a20 = DAT_145ad39fc;
	DAT_145ad3a24 = DAT_145ad39fc;
	DAT_145ad3a28 = DAT_145ad39fc;
}
}   // namespace f4m_142aaeec0

// @f4 0x142aaeef0
namespace f4m_142aaeef0 {
extern float DAT_143798fc4;
extern float DAT_145ad3a10;
extern float DAT_145ad3a14;
extern float DAT_145ad3a18;

void FUN_142aaeef0()
{
	DAT_145ad3a10 = DAT_143798fc4;
	DAT_145ad3a14 = DAT_143798fc4;
	DAT_145ad3a18 = DAT_143798fc4;
}
}   // namespace f4m_142aaeef0

// @f4 0x142aaef20
namespace f4m_142aaef20 {
extern unsigned char DAT_1438cd038[];
void FUN_142be5250();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aaef20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be5250);
}
}   // namespace f4m_142aaef20

// @f4 0x142aaef50
namespace f4m_142aaef50 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aaef50()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aaef50

// @f4 0x142aaef60
namespace f4m_142aaef60 {
void FUN_142936bcc(void (*)());
void FUN_142be52b0();

void FUN_142aaef60()
{
    FUN_142936bcc(FUN_142be52b0);
}
}   // namespace f4m_142aaef60

// @f4 0x142aaef70
namespace f4m_142aaef70 {
void FUN_142936bcc(void (*)());
void FUN_142be52c0();

void FUN_142aaef70()
{
    FUN_142936bcc(FUN_142be52c0);
}
}   // namespace f4m_142aaef70

// @f4 0x142aaef80
namespace f4m_142aaef80 {
void FUN_142936bcc(void (*)());
void FUN_142be52d0();

void FUN_142aaef80()
{
    FUN_142936bcc(FUN_142be52d0);
}
}   // namespace f4m_142aaef80

// @f4 0x142aaef90
namespace f4m_142aaef90 {
extern float DAT_145ad3a40;
extern float DAT_142c494e8;
extern float DAT_145ad3a4c;

void FUN_142aaef90()
{
	DAT_145ad3a4c = DAT_142c494e8 * DAT_145ad3a40;
}
}   // namespace f4m_142aaef90

// @f4 0x142aaefb0
namespace f4m_142aaefb0 {
extern float DAT_143799280;
extern float DAT_145ad3a40;

void FUN_142aaefb0()
{
    DAT_145ad3a40 = DAT_143799280;
}
}   // namespace f4m_142aaefb0

// @f4 0x142aaefd0
namespace f4m_142aaefd0 {
extern unsigned char DAT_145ad3a58[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aaefd0()
{
	FUN_1414a5bf0(DAT_145ad3a58, 0);
}
}   // namespace f4m_142aaefd0
