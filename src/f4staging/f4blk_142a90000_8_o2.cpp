// src/f4staging/f4blk_142a90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a98000
namespace f4m_142a98000 {
extern float DAT_145a6acd8;
extern float DAT_145a6ace0;

void FUN_142a98000()
{
    DAT_145a6ace0 = DAT_145a6acd8;
}
}   // namespace f4m_142a98000

// @f4 0x142a98020
namespace f4m_142a98020 {
extern float DAT_145a6acdc;
extern float DAT_145a6ace4;

void FUN_142a98020()
{
    DAT_145a6ace4 = DAT_145a6acdc;
}
}   // namespace f4m_142a98020

// @f4 0x142a98040
namespace f4m_142a98040 {
extern float DAT_145a6acdc;
extern float DAT_145a6ace8;

void FUN_142a98040()
{
    DAT_145a6ace8 = DAT_145a6acdc;
}
}   // namespace f4m_142a98040

// @f4 0x142a98060
namespace f4m_142a98060 {
extern float DAT_145a6acf0;
extern float DAT_145a6ad10;
extern float DAT_145a6ad14;
extern float DAT_145a6ad18;

void FUN_142a98060()
{
	DAT_145a6ad10 = DAT_145a6acf0;
	DAT_145a6ad14 = DAT_145a6acf0;
	DAT_145a6ad18 = DAT_145a6acf0;
}
}   // namespace f4m_142a98060

// @f4 0x142a98090
namespace f4m_142a98090 {
extern float DAT_1437875ac;
extern float DAT_145a6ad00;
extern float DAT_145a6ad04;
extern float DAT_145a6ad08;

void FUN_142a98090()
{
	DAT_145a6ad00 = DAT_1437875ac;
	DAT_145a6ad04 = DAT_1437875ac;
	DAT_145a6ad08 = DAT_1437875ac;
}
}   // namespace f4m_142a98090

// @f4 0x142a980c0
namespace f4m_142a980c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5e80();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a980c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5e80);
}
}   // namespace f4m_142a980c0

// @f4 0x142a980f0
namespace f4m_142a980f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a980f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a980f0

// @f4 0x142a98100
namespace f4m_142a98100 {
void FUN_142936bcc(void (*)());
void FUN_142bd5ee0();

void FUN_142a98100()
{
    FUN_142936bcc(FUN_142bd5ee0);
}
}   // namespace f4m_142a98100

// @f4 0x142a98110
namespace f4m_142a98110 {
void FUN_142936bcc(void (*)());
void FUN_142bd5ef0();

void FUN_142a98110()
{
    FUN_142936bcc(FUN_142bd5ef0);
}
}   // namespace f4m_142a98110

// @f4 0x142a98120
namespace f4m_142a98120 {
void FUN_142936bcc(void (*)());
void FUN_142bd5f00();

void FUN_142a98120()
{
    FUN_142936bcc(FUN_142bd5f00);
}
}   // namespace f4m_142a98120

// @f4 0x142a98130
namespace f4m_142a98130 {
extern float DAT_145a6ad28;
extern float DAT_142c494e8;
extern float DAT_145a6ad34;

void FUN_142a98130()
{
	DAT_145a6ad34 = DAT_142c494e8 * DAT_145a6ad28;
}
}   // namespace f4m_142a98130

// @f4 0x142a98150
namespace f4m_142a98150 {
extern float DAT_1437875f0;
extern float DAT_145a6ad28;

void FUN_142a98150()
{
    DAT_145a6ad28 = DAT_1437875f0;
}
}   // namespace f4m_142a98150

// @f4 0x142a98170
namespace f4m_142a98170 {
extern unsigned char DAT_145a6ad20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a98170()
{
	FUN_1414a5bf0(DAT_145a6ad20, 0);
}
}   // namespace f4m_142a98170

// @f4 0x142a98180
namespace f4m_142a98180 {
extern float DAT_143787624;
extern float DAT_145a6ad3c;

float FUN_142a98180()
{
    DAT_145a6ad3c = 1.0f / DAT_143787624;
    return 1.0f / DAT_143787624;
}
}   // namespace f4m_142a98180

// @f4 0x142a981a0
namespace f4m_142a981a0 {
extern float DAT_145a6ad34;
extern float DAT_145a6ad38;

void FUN_142a981a0()
{
    DAT_145a6ad38 = DAT_145a6ad34;
}
}   // namespace f4m_142a981a0

// @f4 0x142a981c0
namespace f4m_142a981c0 {
extern float DAT_145a6ad28;
extern float DAT_145a6ad2c;

void FUN_142a981c0()
{
    DAT_145a6ad2c = DAT_145a6ad28;
}
}   // namespace f4m_142a981c0

// @f4 0x142a981e0
namespace f4m_142a981e0 {
extern float DAT_145a6ad28;
extern float DAT_145a6ad30;

void FUN_142a981e0()
{
    DAT_145a6ad30 = DAT_145a6ad28;
}
}   // namespace f4m_142a981e0

// @f4 0x142a98200
namespace f4m_142a98200 {
extern unsigned char DAT_145a6ad41[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, int64_t);
void FUN_140c7ec80();

void FUN_142a98200()
{
    FUN_140c6b080(DAT_145a6ad41, 1, FUN_140c7ec80, 0, 0);
}
}   // namespace f4m_142a98200

// @f4 0x142a98230
namespace f4m_142a98230 {
extern unsigned char DAT_145a6ad40[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c7f980();
void FUN_140c7fcf0();

void FUN_142a98230()
{
    FUN_140c6b080(DAT_145a6ad40, 43, FUN_140c7fcf0, 0, FUN_140c7f980);
}
}   // namespace f4m_142a98230

// @f4 0x142a98260
namespace f4m_142a98260 {
extern float DAT_145a6ad3c;
extern float DAT_145a6ad60;
extern float DAT_145a6ad64;
extern float DAT_145a6ad68;

// Copies one float constant into three float globals.
void FUN_142a98260() {
    float value = DAT_145a6ad3c;
    DAT_145a6ad60 = value;
    DAT_145a6ad64 = value;
    DAT_145a6ad68 = value;
}
}   // namespace f4m_142a98260

// @f4 0x142a98290
namespace f4m_142a98290 {
extern float DAT_143787624;
extern float DAT_145a6ad50;
extern float DAT_145a6ad54;
extern float DAT_145a6ad58;

void FUN_142a98290()
{
	DAT_145a6ad50 = DAT_143787624;
	DAT_145a6ad54 = DAT_143787624;
	DAT_145a6ad58 = DAT_143787624;
}
}   // namespace f4m_142a98290

// @f4 0x142a982c0
namespace f4m_142a982c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5f10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a982c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5f10);
}
}   // namespace f4m_142a982c0

// @f4 0x142a982f0
namespace f4m_142a982f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a982f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a982f0

// @f4 0x142a98300
namespace f4m_142a98300 {
void FUN_142936bcc(void (*)());
void FUN_142bd5f70();

void FUN_142a98300()
{
    FUN_142936bcc(FUN_142bd5f70);
}
}   // namespace f4m_142a98300

// @f4 0x142a98310
namespace f4m_142a98310 {
void FUN_142936bcc(void (*)());
void FUN_142bd5f80();

void FUN_142a98310()
{
    FUN_142936bcc(FUN_142bd5f80);
}
}   // namespace f4m_142a98310

// @f4 0x142a98320
namespace f4m_142a98320 {
void FUN_142936bcc(void (*)());
void FUN_142bd5f90();

void FUN_142a98320()
{
    FUN_142936bcc(FUN_142bd5f90);
}
}   // namespace f4m_142a98320

// @f4 0x142a98330
namespace f4m_142a98330 {
void FUN_142936bcc(void (*)());
void FUN_142bd5fa0();

void FUN_142a98330()
{
    FUN_142936bcc(FUN_142bd5fa0);
}
}   // namespace f4m_142a98330

// @f4 0x142a98340
namespace f4m_142a98340 {
void FUN_142936bcc(void (*)());
void FUN_142bd5fb0();

void FUN_142a98340()
{
    FUN_142936bcc(FUN_142bd5fb0);
}
}   // namespace f4m_142a98340

// @f4 0x142a98350
namespace f4m_142a98350 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145a6ada0;
extern uint8_t DAT_145a6ac98;
}

// src: string ShaderReferenceEffect; registers this Gamebryo type.
void RegisterType_ShaderReferenceEffect()
{
    FUN_141ba6400(&DAT_145a6ada0, "ShaderReferenceEffect", &DAT_145a6ac98);
}
}   // namespace f4m_142a98350

// @f4 0x142a98370
namespace f4m_142a98370 {
extern float DAT_145a6ad88;
extern float DAT_142c494e8;
extern float DAT_145a6ad94;

void FUN_142a98370()
{
	DAT_145a6ad94 = DAT_142c494e8 * DAT_145a6ad88;
}
}   // namespace f4m_142a98370

// @f4 0x142a98390
namespace f4m_142a98390 {
extern float DAT_143787678;
extern float DAT_145a6ad88;

void FUN_142a98390()
{
    DAT_145a6ad88 = DAT_143787678;
}
}   // namespace f4m_142a98390

// @f4 0x142a983b0
namespace f4m_142a983b0 {
extern unsigned char DAT_145a6ad80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a983b0()
{
	FUN_1414a5bf0(DAT_145a6ad80, 0);
}
}   // namespace f4m_142a983b0

// @f4 0x142a983c0
namespace f4m_142a983c0 {
extern float DAT_1437876ac;
extern float DAT_145a6ad9c;

float FUN_142a983c0()
{
    DAT_145a6ad9c = 1.0f / DAT_1437876ac;
    return 1.0f / DAT_1437876ac;
}
}   // namespace f4m_142a983c0

// @f4 0x142a983e0
namespace f4m_142a983e0 {
extern float DAT_145a6ad94;
extern float DAT_145a6ad98;

void FUN_142a983e0()
{
    DAT_145a6ad98 = DAT_145a6ad94;
}
}   // namespace f4m_142a983e0

// @f4 0x142a98400
namespace f4m_142a98400 {
extern float DAT_145a6ad88;
extern float DAT_145a6ad8c;

void FUN_142a98400()
{
    DAT_145a6ad8c = DAT_145a6ad88;
}
}   // namespace f4m_142a98400

// @f4 0x142a98420
namespace f4m_142a98420 {
extern float DAT_145a6ad88;
extern float DAT_145a6ad90;

void FUN_142a98420()
{
    DAT_145a6ad90 = DAT_145a6ad88;
}
}   // namespace f4m_142a98420

// @f4 0x142a98440
namespace f4m_142a98440 {
extern unsigned char DAT_1437876b8[];
void FUN_14072e470(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd5fc0();

void FUN_142a98440()
{
    FUN_14072e470(0xa, DAT_1437876b8);
    FUN_142936bcc(FUN_142bd5fc0);
}
}   // namespace f4m_142a98440

// @f4 0x142a98470
namespace f4m_142a98470 {
extern float DAT_145a6ad9c;
extern float DAT_145a6adc0;
extern float DAT_145a6adc4;
extern float DAT_145a6adc8;

void FUN_142a98470()
{
	DAT_145a6adc0 = DAT_145a6ad9c;
	DAT_145a6adc4 = DAT_145a6ad9c;
	DAT_145a6adc8 = DAT_145a6ad9c;
}
}   // namespace f4m_142a98470

// @f4 0x142a984a0
namespace f4m_142a984a0 {
extern float DAT_1437876ac;
extern float DAT_145a6adb0;
extern float DAT_145a6adb4;
extern float DAT_145a6adb8;

void FUN_142a984a0()
{
	DAT_145a6adb0 = DAT_1437876ac;
	DAT_145a6adb4 = DAT_1437876ac;
	DAT_145a6adb8 = DAT_1437876ac;
}
}   // namespace f4m_142a984a0

// @f4 0x142a984d0
namespace f4m_142a984d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5ff0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a984d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5ff0);
}
}   // namespace f4m_142a984d0

// @f4 0x142a98500
namespace f4m_142a98500 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a98500()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a98500

// @f4 0x142a98510
namespace f4m_142a98510 {
// A 3x3 rotation matrix stored as three 16-byte rows (the fourth float of each row is padding).
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Static initializer of an identity matrix: clears every entry, then sets the diagonal to one.
void FUN_142a98510()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            DAT_1458d0810.entry[row][column] = 0.0f;
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142a98510

// @f4 0x142a98560
namespace f4m_142a98560 {
void FUN_142936bcc(void (*)());
void FUN_142bd6050();

void FUN_142a98560()
{
    FUN_142936bcc(FUN_142bd6050);
}
}   // namespace f4m_142a98560

// @f4 0x142a98570
namespace f4m_142a98570 {
void FUN_142936bcc(void (*)());
void FUN_142bd6060();

void FUN_142a98570()
{
    FUN_142936bcc(FUN_142bd6060);
}
}   // namespace f4m_142a98570

// @f4 0x142a98580
namespace f4m_142a98580 {
void FUN_142936bcc(void (*)());
void FUN_142bd6070();

void FUN_142a98580()
{
    FUN_142936bcc(FUN_142bd6070);
}
}   // namespace f4m_142a98580

// @f4 0x142a98590
namespace f4m_142a98590 {
extern float DAT_145a6add8;
extern float DAT_142c494e8;
extern float DAT_145a6ade4;

void FUN_142a98590()
{
	DAT_145a6ade4 = DAT_142c494e8 * DAT_145a6add8;
}
}   // namespace f4m_142a98590

// @f4 0x142a985b0
namespace f4m_142a985b0 {
extern float DAT_143787760;
extern float DAT_145a6add8;

void FUN_142a985b0()
{
    DAT_145a6add8 = DAT_143787760;
}
}   // namespace f4m_142a985b0

// @f4 0x142a985d0
namespace f4m_142a985d0 {
extern unsigned char DAT_145a6add0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a985d0()
{
	FUN_1414a5bf0(DAT_145a6add0, 0);
}
}   // namespace f4m_142a985d0

// @f4 0x142a985e0
namespace f4m_142a985e0 {
extern float DAT_143787794;
extern float DAT_145a6adec;

float FUN_142a985e0()
{
    DAT_145a6adec = 1.0f / DAT_143787794;
    return 1.0f / DAT_143787794;
}
}   // namespace f4m_142a985e0

// @f4 0x142a98600
namespace f4m_142a98600 {
extern float DAT_145a6ade4;
extern float DAT_145a6ade8;

void FUN_142a98600()
{
    DAT_145a6ade8 = DAT_145a6ade4;
}
}   // namespace f4m_142a98600

// @f4 0x142a98620
namespace f4m_142a98620 {
extern float DAT_145a6add8;
extern float DAT_145a6addc;

void FUN_142a98620()
{
    DAT_145a6addc = DAT_145a6add8;
}
}   // namespace f4m_142a98620

// @f4 0x142a98640
namespace f4m_142a98640 {
extern float DAT_145a6add8;
extern float DAT_145a6ade0;

void FUN_142a98640()
{
    DAT_145a6ade0 = DAT_145a6add8;
}
}   // namespace f4m_142a98640

// @f4 0x142a98660
namespace f4m_142a98660 {
extern unsigned char DAT_145a6adf0[];

void FUN_140c6b080(void*, uint32_t, void (*)(), void (*)(), void (*)());
void FUN_140c83230();
void FUN_140c835e0();
void FUN_140c83920();

void FUN_142a98660()
{
    FUN_140c6b080(DAT_145a6adf0, 37, FUN_140c83230, FUN_140c835e0, FUN_140c83920);
}
}   // namespace f4m_142a98660

// @f4 0x142a986a0
namespace f4m_142a986a0 {
extern float DAT_145a6adec;
extern float DAT_145a6ae10;
extern float DAT_145a6ae14;
extern float DAT_145a6ae18;

void FUN_142a986a0()
{
	DAT_145a6ae10 = DAT_145a6adec;
	DAT_145a6ae14 = DAT_145a6adec;
	DAT_145a6ae18 = DAT_145a6adec;
}
}   // namespace f4m_142a986a0

// @f4 0x142a986d0
namespace f4m_142a986d0 {
extern float DAT_143787794;
extern float DAT_145a6ae00;
extern float DAT_145a6ae04;
extern float DAT_145a6ae08;

void FUN_142a986d0()
{
	DAT_145a6ae00 = DAT_143787794;
	DAT_145a6ae04 = DAT_143787794;
	DAT_145a6ae08 = DAT_143787794;
}
}   // namespace f4m_142a986d0

// @f4 0x142a98700
namespace f4m_142a98700 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd6080();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a98700() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd6080);
}
}   // namespace f4m_142a98700

// @f4 0x142a98730
namespace f4m_142a98730 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a98730()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a98730

// @f4 0x142a98740
namespace f4m_142a98740 {
void FUN_142936bcc(void (*)());
void FUN_142bd60e0();

void FUN_142a98740()
{
    FUN_142936bcc(FUN_142bd60e0);
}
}   // namespace f4m_142a98740

// @f4 0x142a98750
namespace f4m_142a98750 {
void FUN_142936bcc(void (*)());
void FUN_142bd60f0();

void FUN_142a98750()
{
    FUN_142936bcc(FUN_142bd60f0);
}
}   // namespace f4m_142a98750

// @f4 0x142a98760
namespace f4m_142a98760 {
void FUN_142936bcc(void (*)());
void FUN_142bd6100();

void FUN_142a98760()
{
    FUN_142936bcc(FUN_142bd6100);
}
}   // namespace f4m_142a98760

// @f4 0x142a98770
namespace f4m_142a98770 {
extern float DAT_145a6ae28;
extern float DAT_142c494e8;
extern float DAT_145a6ae34;

void FUN_142a98770()
{
	DAT_145a6ae34 = DAT_142c494e8 * DAT_145a6ae28;
}
}   // namespace f4m_142a98770

// @f4 0x142a98790
namespace f4m_142a98790 {
extern float DAT_1437877c0;
extern float DAT_145a6ae28;

void FUN_142a98790()
{
    DAT_145a6ae28 = DAT_1437877c0;
}
}   // namespace f4m_142a98790

// @f4 0x142a987b0
namespace f4m_142a987b0 {
extern unsigned char DAT_145a6ae20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a987b0()
{
	FUN_1414a5bf0(DAT_145a6ae20, 0);
}
}   // namespace f4m_142a987b0

// @f4 0x142a987c0
namespace f4m_142a987c0 {
extern float DAT_1437877f4;
extern float DAT_145a6ae3c;

float FUN_142a987c0()
{
    DAT_145a6ae3c = 1.0f / DAT_1437877f4;
    return 1.0f / DAT_1437877f4;
}
}   // namespace f4m_142a987c0

// @f4 0x142a987e0
namespace f4m_142a987e0 {
extern float DAT_145a6ae34;
extern float DAT_145a6ae38;

void FUN_142a987e0()
{
    DAT_145a6ae38 = DAT_145a6ae34;
}
}   // namespace f4m_142a987e0

// @f4 0x142a98800
namespace f4m_142a98800 {
extern float DAT_145a6ae28;
extern float DAT_145a6ae2c;

void FUN_142a98800()
{
    DAT_145a6ae2c = DAT_145a6ae28;
}
}   // namespace f4m_142a98800

// @f4 0x142a98820
namespace f4m_142a98820 {
extern float DAT_145a6ae28;
extern float DAT_145a6ae30;

void FUN_142a98820()
{
    DAT_145a6ae30 = DAT_145a6ae28;
}
}   // namespace f4m_142a98820

// @f4 0x142a98840
namespace f4m_142a98840 {
extern unsigned char DAT_145a6ae40[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c83a70();
void FUN_140c83b30();

void FUN_142a98840()
{
    FUN_140c6b080(DAT_145a6ae40, 23, FUN_140c83a70, 0, FUN_140c83b30);
}
}   // namespace f4m_142a98840

// @f4 0x142a98870
namespace f4m_142a98870 {
extern float DAT_145a6ae3c;
extern float DAT_145a6ae60;
extern float DAT_145a6ae64;
extern float DAT_145a6ae68;

void FUN_142a98870()
{
	DAT_145a6ae60 = DAT_145a6ae3c;
	DAT_145a6ae64 = DAT_145a6ae3c;
	DAT_145a6ae68 = DAT_145a6ae3c;
}
}   // namespace f4m_142a98870

// @f4 0x142a988a0
namespace f4m_142a988a0 {
extern float DAT_1437877f4;
extern float DAT_145a6ae50;
extern float DAT_145a6ae54;
extern float DAT_145a6ae58;

void FUN_142a988a0()
{
	DAT_145a6ae50 = DAT_1437877f4;
	DAT_145a6ae54 = DAT_1437877f4;
	DAT_145a6ae58 = DAT_1437877f4;
}
}   // namespace f4m_142a988a0

// @f4 0x142a988d0
namespace f4m_142a988d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd6110();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a988d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd6110);
}
}   // namespace f4m_142a988d0

// @f4 0x142a98900
namespace f4m_142a98900 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a98900()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a98900

// @f4 0x142a98910
namespace f4m_142a98910 {
void FUN_142936bcc(void (*)());
void FUN_142bd6170();

void FUN_142a98910()
{
    FUN_142936bcc(FUN_142bd6170);
}
}   // namespace f4m_142a98910

// @f4 0x142a98920
namespace f4m_142a98920 {
void FUN_142936bcc(void (*)());
void FUN_142bd6180();

void FUN_142a98920()
{
    FUN_142936bcc(FUN_142bd6180);
}
}   // namespace f4m_142a98920

// @f4 0x142a98930
namespace f4m_142a98930 {
void FUN_142936bcc(void (*)());
void FUN_142bd6190();

void FUN_142a98930()
{
    FUN_142936bcc(FUN_142bd6190);
}
}   // namespace f4m_142a98930

// @f4 0x142a98940
namespace f4m_142a98940 {
extern float DAT_145a6ae78;
extern float DAT_142c494e8;
extern float DAT_145a6ae84;

void FUN_142a98940()
{
	DAT_145a6ae84 = DAT_142c494e8 * DAT_145a6ae78;
}
}   // namespace f4m_142a98940

// @f4 0x142a98960
namespace f4m_142a98960 {
extern float DAT_143787820;
extern float DAT_145a6ae78;

void FUN_142a98960()
{
    DAT_145a6ae78 = DAT_143787820;
}
}   // namespace f4m_142a98960

// @f4 0x142a98980
namespace f4m_142a98980 {
extern unsigned char DAT_145a6ae70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a98980()
{
	FUN_1414a5bf0(DAT_145a6ae70, 0);
}
}   // namespace f4m_142a98980

// @f4 0x142a98990
namespace f4m_142a98990 {
extern float DAT_143787854;
extern float DAT_145a6ae8c;

float FUN_142a98990()
{
    DAT_145a6ae8c = 1.0f / DAT_143787854;
    return 1.0f / DAT_143787854;
}
}   // namespace f4m_142a98990

// @f4 0x142a989b0
namespace f4m_142a989b0 {
extern float DAT_145a6ae84;
extern float DAT_145a6ae88;

void FUN_142a989b0()
{
    DAT_145a6ae88 = DAT_145a6ae84;
}
}   // namespace f4m_142a989b0

// @f4 0x142a989d0
namespace f4m_142a989d0 {
extern float DAT_145a6ae78;
extern float DAT_145a6ae7c;

void FUN_142a989d0()
{
    DAT_145a6ae7c = DAT_145a6ae78;
}
}   // namespace f4m_142a989d0

// @f4 0x142a989f0
namespace f4m_142a989f0 {
extern float DAT_145a6ae78;
extern float DAT_145a6ae80;

void FUN_142a989f0()
{
    DAT_145a6ae80 = DAT_145a6ae78;
}
}   // namespace f4m_142a989f0

// @f4 0x142a98a10
namespace f4m_142a98a10 {
extern unsigned char DAT_145a6ae90[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c841b0();
void FUN_140c84270();

void FUN_142a98a10()
{
    FUN_140c6b080(DAT_145a6ae90, 33, FUN_140c841b0, 0, FUN_140c84270);
}
}   // namespace f4m_142a98a10

// @f4 0x142a98a40
namespace f4m_142a98a40 {
extern float DAT_145a6ae8c;
extern float DAT_145a6aeb0;
extern float DAT_145a6aeb4;
extern float DAT_145a6aeb8;

void FUN_142a98a40()
{
	DAT_145a6aeb0 = DAT_145a6ae8c;
	DAT_145a6aeb4 = DAT_145a6ae8c;
	DAT_145a6aeb8 = DAT_145a6ae8c;
}
}   // namespace f4m_142a98a40

// @f4 0x142a98a70
namespace f4m_142a98a70 {
extern float DAT_143787854;
extern float DAT_145a6aea0;
extern float DAT_145a6aea4;
extern float DAT_145a6aea8;

void FUN_142a98a70()
{
	DAT_145a6aea0 = DAT_143787854;
	DAT_145a6aea4 = DAT_143787854;
	DAT_145a6aea8 = DAT_143787854;
}
}   // namespace f4m_142a98a70

// @f4 0x142a98aa0
namespace f4m_142a98aa0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd61a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a98aa0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd61a0);
}
}   // namespace f4m_142a98aa0

// @f4 0x142a98ad0
namespace f4m_142a98ad0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a98ad0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a98ad0

// @f4 0x142a98ae0
namespace f4m_142a98ae0 {
void FUN_142936bcc(void (*)());
void FUN_142bd6200();

void FUN_142a98ae0()
{
    FUN_142936bcc(FUN_142bd6200);
}
}   // namespace f4m_142a98ae0

// @f4 0x142a98af0
namespace f4m_142a98af0 {
void FUN_142936bcc(void (*)());
void FUN_142bd6210();

void FUN_142a98af0()
{
    FUN_142936bcc(FUN_142bd6210);
}
}   // namespace f4m_142a98af0

// @f4 0x142a98b00
namespace f4m_142a98b00 {
void FUN_142936bcc(void (*)());
void FUN_142bd6220();

void FUN_142a98b00()
{
    FUN_142936bcc(FUN_142bd6220);
}
}   // namespace f4m_142a98b00

// @f4 0x142a98b10
namespace f4m_142a98b10 {
extern unsigned char DAT_145a6aee0[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c84cf0();
void FUN_140c8aa70();

void FUN_142a98b10()
{
    FUN_140c6b080(DAT_145a6aee0, 31, FUN_140c84cf0, 0, FUN_140c8aa70);
}
}   // namespace f4m_142a98b10

// @f4 0x142a98b40
namespace f4m_142a98b40 {
extern float DAT_145a6aec8;
extern float DAT_142c494e8;
extern float DAT_145a6aed4;

void FUN_142a98b40()
{
	DAT_145a6aed4 = DAT_142c494e8 * DAT_145a6aec8;
}
}   // namespace f4m_142a98b40

// @f4 0x142a98b60
namespace f4m_142a98b60 {
extern float DAT_143787858;
extern float DAT_145a6aec8;

void FUN_142a98b60()
{
    DAT_145a6aec8 = DAT_143787858;
}
}   // namespace f4m_142a98b60

// @f4 0x142a98b80
namespace f4m_142a98b80 {
extern unsigned char DAT_145a6aec0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a98b80()
{
	FUN_1414a5bf0(DAT_145a6aec0, 0);
}
}   // namespace f4m_142a98b80

// @f4 0x142a98b90
namespace f4m_142a98b90 {
extern float DAT_14378788c;
extern float DAT_145a6aedc;

float FUN_142a98b90()
{
    DAT_145a6aedc = 1.0f / DAT_14378788c;
    return 1.0f / DAT_14378788c;
}
}   // namespace f4m_142a98b90

// @f4 0x142a98bb0
namespace f4m_142a98bb0 {
extern float DAT_145a6aed4;
extern float DAT_145a6aed8;

void FUN_142a98bb0()
{
    DAT_145a6aed8 = DAT_145a6aed4;
}
}   // namespace f4m_142a98bb0

// @f4 0x142a98bd0
namespace f4m_142a98bd0 {
extern float DAT_145a6aec8;
extern float DAT_145a6aecc;

void FUN_142a98bd0()
{
    DAT_145a6aecc = DAT_145a6aec8;
}
}   // namespace f4m_142a98bd0

// @f4 0x142a98bf0
namespace f4m_142a98bf0 {
extern float DAT_145a6aec8;
extern float DAT_145a6aed0;

void FUN_142a98bf0()
{
    DAT_145a6aed0 = DAT_145a6aec8;
}
}   // namespace f4m_142a98bf0

// @f4 0x142a98c10
namespace f4m_142a98c10 {
extern float DAT_145a6aedc;
extern float DAT_145a6af00;
extern float DAT_145a6af04;
extern float DAT_145a6af08;

void FUN_142a98c10()
{
	DAT_145a6af00 = DAT_145a6aedc;
	DAT_145a6af04 = DAT_145a6aedc;
	DAT_145a6af08 = DAT_145a6aedc;
}
}   // namespace f4m_142a98c10

// @f4 0x142a98c40
namespace f4m_142a98c40 {
extern float DAT_14378788c;
extern float DAT_145a6aef0;
extern float DAT_145a6aef4;
extern float DAT_145a6aef8;

void FUN_142a98c40()
{
	DAT_145a6aef0 = DAT_14378788c;
	DAT_145a6aef4 = DAT_14378788c;
	DAT_145a6aef8 = DAT_14378788c;
}
}   // namespace f4m_142a98c40

// @f4 0x142a98c70
namespace f4m_142a98c70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd6230();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a98c70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd6230);
}
}   // namespace f4m_142a98c70

// @f4 0x142a98ca0
namespace f4m_142a98ca0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a98ca0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a98ca0

// @f4 0x142a98cb0
namespace f4m_142a98cb0 {
void FUN_142936bcc(void (*)());
void FUN_142bd6290();

void FUN_142a98cb0()
{
    FUN_142936bcc(FUN_142bd6290);
}
}   // namespace f4m_142a98cb0

// @f4 0x142a98cc0
namespace f4m_142a98cc0 {
void FUN_142936bcc(void (*)());
void FUN_142bd62a0();

void FUN_142a98cc0()
{
    FUN_142936bcc(FUN_142bd62a0);
}
}   // namespace f4m_142a98cc0

// @f4 0x142a98cd0
namespace f4m_142a98cd0 {
void FUN_142936bcc(void (*)());
void FUN_142bd62b0();

void FUN_142a98cd0()
{
    FUN_142936bcc(FUN_142bd62b0);
}
}   // namespace f4m_142a98cd0

// @f4 0x142a98ce0
namespace f4m_142a98ce0 {
void FUN_142bd62c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a98ce0()
{
    FUN_142936bcc(FUN_142bd62c0);
}
}   // namespace f4m_142a98ce0

// @f4 0x142a98cf0
namespace f4m_142a98cf0 {
void FUN_142bd62d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a98cf0()
{
    FUN_142936bcc(FUN_142bd62d0);
}
}   // namespace f4m_142a98cf0

// @f4 0x142a98d00
namespace f4m_142a98d00 {
void FUN_142bd62e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a98d00()
{
    FUN_142936bcc(FUN_142bd62e0);
}
}   // namespace f4m_142a98d00

// @f4 0x142a98d10
namespace f4m_142a98d10 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145a6af40;
extern uint8_t DAT_145a6ac98;
}

// src: string SummonPlacementEffect; registers this Gamebryo type.
void RegisterType_SummonPlacementEffect()
{
    FUN_141ba6400(&DAT_145a6af40, "SummonPlacementEffect", &DAT_145a6ac98);
}
}   // namespace f4m_142a98d10

// @f4 0x142a98d30
namespace f4m_142a98d30 {
extern float DAT_145a6af1c;
extern float DAT_145a6af18;

// Static initializer: DAT_145a6af18 = DAT_145a6af1c * 15.
void FUN_142a98d30()
{
    DAT_145a6af18 = DAT_145a6af1c * 15.0f;
}
}   // namespace f4m_142a98d30

// @f4 0x142a98d50
namespace f4m_142a98d50 {
extern float DAT_1437878bc;
extern float DAT_145a6af1c;

void FUN_142a98d50()
{
    DAT_145a6af1c = DAT_1437878bc;
}
}   // namespace f4m_142a98d50

// @f4 0x142a98d70
namespace f4m_142a98d70 {
extern unsigned char DAT_145a6af10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a98d70()
{
	FUN_1414a5bf0(DAT_145a6af10, 0);
}
}   // namespace f4m_142a98d70

// @f4 0x142a98d80
namespace f4m_142a98d80 {
class BSFixedString;

extern BSFixedString DAT_145a6af38;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd62f0();

// src: The initializer's string literal supplies the name.
void InitializePlaceActorFixedString()
{
    FUN_141b41d40(&DAT_145a6af38, "PlaceActor");
    FUN_142936bcc(FUN_142bd62f0);
}
}   // namespace f4m_142a98d80

// @f4 0x142a98db0
namespace f4m_142a98db0 {
extern float DAT_1437878f0;
extern float DAT_145a6af30;

float FUN_142a98db0()
{
    DAT_145a6af30 = 1.0f / DAT_1437878f0;
    return 1.0f / DAT_1437878f0;
}
}   // namespace f4m_142a98db0

// @f4 0x142a98dd0
namespace f4m_142a98dd0 {
extern float DAT_145a6af18;
extern float DAT_145a6af2c;

void FUN_142a98dd0()
{
    DAT_145a6af2c = DAT_145a6af18;
}
}   // namespace f4m_142a98dd0

// @f4 0x142a98df0
namespace f4m_142a98df0 {
extern float DAT_145a6af18;
extern float DAT_145a6af20;

void FUN_142a98df0()
{
    DAT_145a6af20 = DAT_145a6af18;
}
}   // namespace f4m_142a98df0

// @f4 0x142a98e10
namespace f4m_142a98e10 {
extern float DAT_145a6af1c;
extern float DAT_145a6af24;

void FUN_142a98e10()
{
    DAT_145a6af24 = DAT_145a6af1c;
}
}   // namespace f4m_142a98e10

// @f4 0x142a98e30
namespace f4m_142a98e30 {
extern float DAT_145a6af1c;
extern float DAT_145a6af28;

void FUN_142a98e30()
{
    DAT_145a6af28 = DAT_145a6af1c;
}
}   // namespace f4m_142a98e30

// @f4 0x142a98e50
namespace f4m_142a98e50 {
extern unsigned char DAT_1437878f8[];
void FUN_14072e470(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd6300();

void FUN_142a98e50()
{
    FUN_14072e470(0xb, DAT_1437878f8);
    FUN_142936bcc(FUN_142bd6300);
}
}   // namespace f4m_142a98e50

// @f4 0x142a98e80
namespace f4m_142a98e80 {
extern unsigned char DAT_145a6af34[];

void FUN_140c4e750();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c85310();

void FUN_142a98e80()
{
    FUN_140c6b080(DAT_145a6af34, 18, FUN_140c85310, 0, FUN_140c4e750);
}
}   // namespace f4m_142a98e80

// @f4 0x142a98eb0
namespace f4m_142a98eb0 {
extern float DAT_145a6af30;
extern float DAT_145a6af60;
extern float DAT_145a6af64;
extern float DAT_145a6af68;

void FUN_142a98eb0()
{
	DAT_145a6af60 = DAT_145a6af30;
	DAT_145a6af64 = DAT_145a6af30;
	DAT_145a6af68 = DAT_145a6af30;
}
}   // namespace f4m_142a98eb0

// @f4 0x142a98ee0
namespace f4m_142a98ee0 {
extern float DAT_1437878f0;
extern float DAT_145a6af50;
extern float DAT_145a6af54;
extern float DAT_145a6af58;

void FUN_142a98ee0()
{
	DAT_145a6af50 = DAT_1437878f0;
	DAT_145a6af54 = DAT_1437878f0;
	DAT_145a6af58 = DAT_1437878f0;
}
}   // namespace f4m_142a98ee0

// @f4 0x142a98f10
namespace f4m_142a98f10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd6330();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a98f10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd6330);
}
}   // namespace f4m_142a98f10

// @f4 0x142a98f40
namespace f4m_142a98f40 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a98f40()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a98f40

// @f4 0x142a98f50
namespace f4m_142a98f50 {
void FUN_142bd6390();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a98f50()
{
    FUN_142936bcc(FUN_142bd6390);
}
}   // namespace f4m_142a98f50

// @f4 0x142a98f60
namespace f4m_142a98f60 {
void FUN_142bd63a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a98f60()
{
    FUN_142936bcc(FUN_142bd63a0);
}
}   // namespace f4m_142a98f60

// @f4 0x142a98f70
namespace f4m_142a98f70 {
void FUN_142bd63b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a98f70()
{
    FUN_142936bcc(FUN_142bd63b0);
}
}   // namespace f4m_142a98f70

// @f4 0x142a98f80
namespace f4m_142a98f80 {
void FUN_142bd63c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a98f80()
{
    FUN_142936bcc(FUN_142bd63c0);
}
}   // namespace f4m_142a98f80

// @f4 0x142a98f90
namespace f4m_142a98f90 {
extern float DAT_145a6af78;
extern float DAT_142c494e8;
extern float DAT_145a6af84;

void FUN_142a98f90()
{
	DAT_145a6af84 = DAT_142c494e8 * DAT_145a6af78;
}
}   // namespace f4m_142a98f90

// @f4 0x142a98fb0
namespace f4m_142a98fb0 {
extern float DAT_143787a20;
extern float DAT_145a6af78;

void FUN_142a98fb0()
{
    DAT_145a6af78 = DAT_143787a20;
}
}   // namespace f4m_142a98fb0

// @f4 0x142a98fd0
namespace f4m_142a98fd0 {
extern unsigned char DAT_145a6af70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a98fd0()
{
	FUN_1414a5bf0(DAT_145a6af70, 0);
}
}   // namespace f4m_142a98fd0

// @f4 0x142a98fe0
namespace f4m_142a98fe0 {
extern unsigned char DAT_145a6af99[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c87eb0();
void FUN_140c880d0();

void FUN_142a98fe0()
{
    FUN_140c6b080(DAT_145a6af99, 42, FUN_140c87eb0, 0, FUN_140c880d0);
}
}   // namespace f4m_142a98fe0
