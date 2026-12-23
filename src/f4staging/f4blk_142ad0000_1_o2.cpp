// src/f4staging/f4blk_142ad0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142ad1230
namespace f4m_142ad1230 {
extern float DAT_145adc5a0;
extern float DAT_145adc5ac;

// Derives one global setting from another at startup.
void FUN_142ad1230()
{
    DAT_145adc5ac = DAT_145adc5a0 * 15.0f;
}
}   // namespace f4m_142ad1230

// @f4 0x142ad1250
namespace f4m_142ad1250 {
extern float DAT_14380aaa8;
extern float DAT_145adc5a0;

void FUN_142ad1250()
{
    DAT_145adc5a0 = DAT_14380aaa8;
}
}   // namespace f4m_142ad1250

// @f4 0x142ad1270
namespace f4m_142ad1270 {
extern unsigned char DAT_145adc598[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad1270()
{
	FUN_1414a5bf0(DAT_145adc598, 0);
}
}   // namespace f4m_142ad1270

// @f4 0x142ad1280
namespace f4m_142ad1280 {
extern float DAT_14380aadc;
extern float DAT_145adc5b4;

// Derives one global setting from another at startup.
void FUN_142ad1280()
{
    DAT_145adc5b4 = 1.0f / DAT_14380aadc;
}
}   // namespace f4m_142ad1280

// @f4 0x142ad12a0
namespace f4m_142ad12a0 {
extern float DAT_145adc5ac;
extern float DAT_145adc5b0;

void FUN_142ad12a0()
{
    DAT_145adc5b0 = DAT_145adc5ac;
}
}   // namespace f4m_142ad12a0

// @f4 0x142ad12c0
namespace f4m_142ad12c0 {
extern float DAT_145adc5a0;
extern float DAT_145adc5a4;

void FUN_142ad12c0()
{
    DAT_145adc5a4 = DAT_145adc5a0;
}
}   // namespace f4m_142ad12c0

// @f4 0x142ad12e0
namespace f4m_142ad12e0 {
extern float DAT_145adc5a0;
extern float DAT_145adc5a8;

void FUN_142ad12e0()
{
    DAT_145adc5a8 = DAT_145adc5a0;
}
}   // namespace f4m_142ad12e0

// @f4 0x142ad1300
namespace f4m_142ad1300 {
extern float DAT_145adc5b4;
extern float DAT_145adc5d0;
extern float DAT_145adc5d4;
extern float DAT_145adc5d8;

void FUN_142ad1300()
{
	DAT_145adc5d0 = DAT_145adc5b4;
	DAT_145adc5d4 = DAT_145adc5b4;
	DAT_145adc5d8 = DAT_145adc5b4;
}
}   // namespace f4m_142ad1300

// @f4 0x142ad1330
namespace f4m_142ad1330 {
extern float DAT_14380aadc;
extern float DAT_145adc5c0;
extern float DAT_145adc5c4;
extern float DAT_145adc5c8;

void FUN_142ad1330()
{
	DAT_145adc5c0 = DAT_14380aadc;
	DAT_145adc5c4 = DAT_14380aadc;
	DAT_145adc5c8 = DAT_14380aadc;
}
}   // namespace f4m_142ad1330

// @f4 0x142ad1360
namespace f4m_142ad1360 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf6870();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ad1360() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf6870);
}
}   // namespace f4m_142ad1360

// @f4 0x142ad1390
namespace f4m_142ad1390 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ad1390()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ad1390

// @f4 0x142ad13a0
namespace f4m_142ad13a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad13a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ad13a0

// @f4 0x142ad13f0
namespace f4m_142ad13f0 {
void FUN_142936bcc(void (*)());
void FUN_142bf68d0();

void FUN_142ad13f0()
{
    FUN_142936bcc(FUN_142bf68d0);
}
}   // namespace f4m_142ad13f0

// @f4 0x142ad1400
namespace f4m_142ad1400 {
void FUN_142936bcc(void (*)());
void FUN_142bf68e0();

void FUN_142ad1400()
{
    FUN_142936bcc(FUN_142bf68e0);
}
}   // namespace f4m_142ad1400

// @f4 0x142ad1410
namespace f4m_142ad1410 {
extern unsigned char DAT_145adc5e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad1410()
{
	FUN_1414a5bf0(DAT_145adc5e0, 0);
}
}   // namespace f4m_142ad1410

// @f4 0x142ad1560
namespace f4m_142ad1560 {
extern float DAT_145adc5f8;
extern float DAT_145adc604;

// Derives one global setting from another at startup.
void FUN_142ad1560()
{
    DAT_145adc604 = DAT_145adc5f8 * 15.0f;
}
}   // namespace f4m_142ad1560

// @f4 0x142ad1580
namespace f4m_142ad1580 {
extern float DAT_14380abb0;
extern float DAT_145adc5f8;

void FUN_142ad1580()
{
    DAT_145adc5f8 = DAT_14380abb0;
}
}   // namespace f4m_142ad1580

// @f4 0x142ad15a0
namespace f4m_142ad15a0 {
extern unsigned char DAT_145adc5f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad15a0()
{
	FUN_1414a5bf0(DAT_145adc5f0, 0);
}
}   // namespace f4m_142ad15a0

// @f4 0x142ad15b0
namespace f4m_142ad15b0 {
extern float DAT_14380abe4;
extern float DAT_145adc60c;

// src: reasoned name; caches the reciprocal of a floating-point configuration value.
void InitializeReciprocalConfigurationValue()
{
    DAT_145adc60c = 1.0f / DAT_14380abe4;
}
}   // namespace f4m_142ad15b0

// @f4 0x142ad15d0
namespace f4m_142ad15d0 {
extern float DAT_145adc604;
extern float DAT_145adc608;

void FUN_142ad15d0()
{
    DAT_145adc608 = DAT_145adc604;
}
}   // namespace f4m_142ad15d0

// @f4 0x142ad15f0
namespace f4m_142ad15f0 {
extern float DAT_145adc5f8;
extern float DAT_145adc5fc;

void FUN_142ad15f0()
{
    DAT_145adc5fc = DAT_145adc5f8;
}
}   // namespace f4m_142ad15f0

// @f4 0x142ad1610
namespace f4m_142ad1610 {
extern float DAT_145adc5f8;
extern float DAT_145adc600;

void FUN_142ad1610()
{
    DAT_145adc600 = DAT_145adc5f8;
}
}   // namespace f4m_142ad1610

// @f4 0x142ad1630
namespace f4m_142ad1630 {
extern float DAT_145adc60c;
extern float DAT_145adc620;
extern float DAT_145adc624;
extern float DAT_145adc628;

void FUN_142ad1630()
{
	DAT_145adc620 = DAT_145adc60c;
	DAT_145adc624 = DAT_145adc60c;
	DAT_145adc628 = DAT_145adc60c;
}
}   // namespace f4m_142ad1630

// @f4 0x142ad1660
namespace f4m_142ad1660 {
extern float DAT_14380abe4;
extern float DAT_145adc610;
extern float DAT_145adc614;
extern float DAT_145adc618;

void FUN_142ad1660()
{
	DAT_145adc610 = DAT_14380abe4;
	DAT_145adc614 = DAT_14380abe4;
	DAT_145adc618 = DAT_14380abe4;
}
}   // namespace f4m_142ad1660

// @f4 0x142ad1690
namespace f4m_142ad1690 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf69e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ad1690() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf69e0);
}
}   // namespace f4m_142ad1690

// @f4 0x142ad16c0
namespace f4m_142ad16c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ad16c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ad16c0

// @f4 0x142ad16d0
namespace f4m_142ad16d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad16d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ad16d0

// @f4 0x142ad1720
namespace f4m_142ad1720 {
void FUN_142936bcc(void (*)());
void FUN_142bf6a40();

void FUN_142ad1720()
{
    FUN_142936bcc(FUN_142bf6a40);
}
}   // namespace f4m_142ad1720

// @f4 0x142ad1730
namespace f4m_142ad1730 {
void FUN_142936bcc(void (*)());
void FUN_142bf6a50();

void FUN_142ad1730()
{
    FUN_142936bcc(FUN_142bf6a50);
}
}   // namespace f4m_142ad1730

// @f4 0x142ad1740
namespace f4m_142ad1740 {
void FUN_142936bcc(void (*)());
void FUN_142bf6a60();

void FUN_142ad1740()
{
    FUN_142936bcc(FUN_142bf6a60);
}
}   // namespace f4m_142ad1740

// @f4 0x142ad1750
namespace f4m_142ad1750 {
void FUN_142936bcc(void (*)());
void FUN_142bf6a70();

void FUN_142ad1750()
{
    FUN_142936bcc(FUN_142bf6a70);
}
}   // namespace f4m_142ad1750

// @f4 0x142ad1760
namespace f4m_142ad1760 {
void FUN_142936bcc(void (*)());
void FUN_142bf6a80();

void FUN_142ad1760()
{
    FUN_142936bcc(FUN_142bf6a80);
}
}   // namespace f4m_142ad1760

// @f4 0x142ad1770
namespace f4m_142ad1770 {
void FUN_142936bcc(void (*)());
void FUN_142bf6a90();

void FUN_142ad1770()
{
    FUN_142936bcc(FUN_142bf6a90);
}
}   // namespace f4m_142ad1770

// @f4 0x142ad1780
namespace f4m_142ad1780 {
void FUN_142936bcc(void (*)());
void FUN_142bf6aa0();

void FUN_142ad1780()
{
    FUN_142936bcc(FUN_142bf6aa0);
}
}   // namespace f4m_142ad1780

// @f4 0x142ad1790
namespace f4m_142ad1790 {
void FUN_142936bcc(void (*)());
void FUN_142bf6ab0();

void FUN_142ad1790()
{
    FUN_142936bcc(FUN_142bf6ab0);
}
}   // namespace f4m_142ad1790

// @f4 0x142ad17a0
namespace f4m_142ad17a0 {
void FUN_142936bcc(void (*)());
void FUN_142bf6ac0();

void FUN_142ad17a0()
{
    FUN_142936bcc(FUN_142bf6ac0);
}
}   // namespace f4m_142ad17a0

// @f4 0x142ad17b0
namespace f4m_142ad17b0 {
extern float DAT_145adc660;
extern float DAT_145adc66c;

// Derives one global setting from another at startup.
void FUN_142ad17b0()
{
    DAT_145adc66c = DAT_145adc660 * 15.0f;
}
}   // namespace f4m_142ad17b0

// @f4 0x142ad17d0
namespace f4m_142ad17d0 {
extern float DAT_14380ac08;
extern float DAT_145adc660;

void FUN_142ad17d0()
{
    DAT_145adc660 = DAT_14380ac08;
}
}   // namespace f4m_142ad17d0

// @f4 0x142ad17f0
namespace f4m_142ad17f0 {
extern unsigned char DAT_145adc658[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad17f0()
{
	FUN_1414a5bf0(DAT_145adc658, 0);
}
}   // namespace f4m_142ad17f0

// @f4 0x142ad1800
namespace f4m_142ad1800 {
struct GlobalObject;
extern GlobalObject DAT_14380ac78;
void FUN_140d3e560(GlobalObject* object);
void FUN_142bf6ad0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ad1800()
{
    FUN_140d3e560(&DAT_14380ac78);
    return FUN_142936bcc(FUN_142bf6ad0);
}
}   // namespace f4m_142ad1800

// @f4 0x142ad1820
namespace f4m_142ad1820 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145adc688;
extern float DAT_145adc68c;
extern float DAT_145adc690;

void FUN_142ad1820()
{
    DAT_145adc688 = DAT_145c08da0;
    DAT_145adc68c = DAT_145c08da4;
    DAT_145adc690 = DAT_145c08da8;
}
}   // namespace f4m_142ad1820

// @f4 0x142ad1860
namespace f4m_142ad1860 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145adc678;
extern float DAT_145adc67c;
extern float DAT_145adc680;

void FUN_142ad1860()
{
    DAT_145adc678 = DAT_145c08da0;
    DAT_145adc67c = DAT_145c08da4;
    DAT_145adc680 = DAT_145c08da8;
}
}   // namespace f4m_142ad1860

// @f4 0x142ad18a0
namespace f4m_142ad18a0 {
extern float DAT_14380ac3c;
extern float DAT_145adc674;

// Derives one global setting from another at startup.
void FUN_142ad18a0()
{
    DAT_145adc674 = 1.0f / DAT_14380ac3c;
}
}   // namespace f4m_142ad18a0

// @f4 0x142ad18c0
namespace f4m_142ad18c0 {
extern float DAT_145adc66c;
extern float DAT_145adc670;

void FUN_142ad18c0()
{
    DAT_145adc670 = DAT_145adc66c;
}
}   // namespace f4m_142ad18c0

// @f4 0x142ad18e0
namespace f4m_142ad18e0 {
extern float DAT_145adc660;
extern float DAT_145adc664;

void FUN_142ad18e0()
{
    DAT_145adc664 = DAT_145adc660;
}
}   // namespace f4m_142ad18e0

// @f4 0x142ad1900
namespace f4m_142ad1900 {
extern float DAT_145adc660;
extern float DAT_145adc668;

void FUN_142ad1900()
{
    DAT_145adc668 = DAT_145adc660;
}
}   // namespace f4m_142ad1900

// @f4 0x142ad1920
namespace f4m_142ad1920 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145adc698;
extern float DAT_145adc69c;
extern float DAT_145adc6a0;

void FUN_142ad1920()
{
    DAT_145adc698 = DAT_145c08da0;
    DAT_145adc69c = DAT_145c08da4;
    DAT_145adc6a0 = DAT_145c08da8;
}
}   // namespace f4m_142ad1920

// @f4 0x142ad1960
namespace f4m_142ad1960 {
struct DefaultObjectSource
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	void* unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	void* unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	void* unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	void* unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	void* unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	void* unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	void* unk248;  // 248
};

DefaultObjectSource* FUN_14006b1f0();  // the source singleton

extern void* DAT_145adc6d0[7];  // cached default objects

// src: reasoned - static initializer caching seven entries of the singleton.
void FUN_142ad1960()
{
	DAT_145adc6d0[0] = FUN_14006b1f0()->unk248;
	DAT_145adc6d0[1] = FUN_14006b1f0()->unk170;
	DAT_145adc6d0[2] = FUN_14006b1f0()->unk0C0;
	DAT_145adc6d0[3] = FUN_14006b1f0()->unk088;
	DAT_145adc6d0[4] = FUN_14006b1f0()->unk100;
	DAT_145adc6d0[5] = FUN_14006b1f0()->unk018;
	DAT_145adc6d0[6] = FUN_14006b1f0()->unk140;
}
}   // namespace f4m_142ad1960

// @f4 0x142ad19f0
namespace f4m_142ad19f0 {
extern float DAT_145adc674;
extern float DAT_145adc6c0;
extern float DAT_145adc6c4;
extern float DAT_145adc6c8;

void FUN_142ad19f0()
{
	DAT_145adc6c0 = DAT_145adc674;
	DAT_145adc6c4 = DAT_145adc674;
	DAT_145adc6c8 = DAT_145adc674;
}
}   // namespace f4m_142ad19f0

// @f4 0x142ad1a20
namespace f4m_142ad1a20 {
extern float DAT_14380ac3c;
extern float DAT_145adc6b0;
extern float DAT_145adc6b4;
extern float DAT_145adc6b8;

void FUN_142ad1a20()
{
	DAT_145adc6b0 = DAT_14380ac3c;
	DAT_145adc6b4 = DAT_14380ac3c;
	DAT_145adc6b8 = DAT_14380ac3c;
}
}   // namespace f4m_142ad1a20

// @f4 0x142ad1a50
namespace f4m_142ad1a50 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf6b10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ad1a50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf6b10);
}
}   // namespace f4m_142ad1a50

// @f4 0x142ad1a80
namespace f4m_142ad1a80 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ad1a80()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ad1a80

// @f4 0x142ad1a90
namespace f4m_142ad1a90 {
void FUN_142936bcc(void (*)());
void FUN_142bf6b70();

void FUN_142ad1a90()
{
    FUN_142936bcc(FUN_142bf6b70);
}
}   // namespace f4m_142ad1a90

// @f4 0x142ad1aa0
namespace f4m_142ad1aa0 {
void FUN_142936bcc(void (*)());
void FUN_142bf6b80();

void FUN_142ad1aa0()
{
    FUN_142936bcc(FUN_142bf6b80);
}
}   // namespace f4m_142ad1aa0

// @f4 0x142ad1ab0
namespace f4m_142ad1ab0 {
void FUN_142936bcc(void (*)());
void FUN_142bf6b90();

void FUN_142ad1ab0()
{
    FUN_142936bcc(FUN_142bf6b90);
}
}   // namespace f4m_142ad1ab0

// @f4 0x142ad1ac0
namespace f4m_142ad1ac0 {
extern float DAT_145adc718;
extern float DAT_145adc724;

// Derives one global setting from another at startup.
void FUN_142ad1ac0()
{
    DAT_145adc724 = DAT_145adc718 * 15.0f;
}
}   // namespace f4m_142ad1ac0

// @f4 0x142ad1ae0
namespace f4m_142ad1ae0 {
extern float DAT_14380ad00;
extern float DAT_145adc718;

void FUN_142ad1ae0()
{
    DAT_145adc718 = DAT_14380ad00;
}
}   // namespace f4m_142ad1ae0

// @f4 0x142ad1b00
namespace f4m_142ad1b00 {
extern unsigned char DAT_145adc710[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad1b00()
{
	FUN_1414a5bf0(DAT_145adc710, 0);
}
}   // namespace f4m_142ad1b00

// @f4 0x142ad1b10
namespace f4m_142ad1b10 {
extern float DAT_14380ad34;
extern float DAT_145adc72c;

// Derives one global setting from another at startup.
void FUN_142ad1b10()
{
    DAT_145adc72c = 1.0f / DAT_14380ad34;
}
}   // namespace f4m_142ad1b10

// @f4 0x142ad1b30
namespace f4m_142ad1b30 {
extern float DAT_145adc724;
extern float DAT_145adc728;

void FUN_142ad1b30()
{
    DAT_145adc728 = DAT_145adc724;
}
}   // namespace f4m_142ad1b30

// @f4 0x142ad1b50
namespace f4m_142ad1b50 {
extern float DAT_145adc718;
extern float DAT_145adc71c;

void FUN_142ad1b50()
{
    DAT_145adc71c = DAT_145adc718;
}
}   // namespace f4m_142ad1b50

// @f4 0x142ad1b70
namespace f4m_142ad1b70 {
extern float DAT_145adc718;
extern float DAT_145adc720;

void FUN_142ad1b70()
{
    DAT_145adc720 = DAT_145adc718;
}
}   // namespace f4m_142ad1b70

// @f4 0x142ad1b90
namespace f4m_142ad1b90 {
struct BSFixedString;
extern BSFixedString DAT_145adc750;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6ba0();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_142ad1b90()
{
    FUN_141b41d40(&DAT_145adc750, "ScriptObject");
    return FUN_142936bcc(FUN_142bf6ba0);
}
}   // namespace f4m_142ad1b90

// @f4 0x142ad1bc0
namespace f4m_142ad1bc0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adc730[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf6bb0();

void FUN_142ad1bc0()
{
    FUN_141b41d40(DAT_145adc730, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf6bb0);
}
}   // namespace f4m_142ad1bc0

// @f4 0x142ad1bf0
namespace f4m_142ad1bf0 {
struct BSFixedString;
extern BSFixedString DAT_145adc748;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6bc0();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_142ad1bf0()
{
    FUN_141b41d40(&DAT_145adc748, "self");
    return FUN_142936bcc(FUN_142bf6bc0);
}
}   // namespace f4m_142ad1bf0

// @f4 0x142ad1c20
namespace f4m_142ad1c20 {
struct BSFixedString;
extern BSFixedString DAT_145adc740;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6bd0();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_142ad1c20()
{
    FUN_141b41d40(&DAT_145adc740, "::State");
    return FUN_142936bcc(FUN_142bf6bd0);
}
}   // namespace f4m_142ad1c20

// @f4 0x142ad1c50
namespace f4m_142ad1c50 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adc738[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf6be0();

void FUN_142ad1c50()
{
    FUN_141b41d40(DAT_145adc738, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf6be0);
}
}   // namespace f4m_142ad1c50

// @f4 0x142ad1c80
namespace f4m_142ad1c80 {
extern float DAT_145adc72c;
extern float DAT_145adc770;
extern float DAT_145adc774;
extern float DAT_145adc778;

void FUN_142ad1c80()
{
	DAT_145adc770 = DAT_145adc72c;
	DAT_145adc774 = DAT_145adc72c;
	DAT_145adc778 = DAT_145adc72c;
}
}   // namespace f4m_142ad1c80

// @f4 0x142ad1cb0
namespace f4m_142ad1cb0 {
extern float DAT_14380ad34;
extern float DAT_145adc760;
extern float DAT_145adc764;
extern float DAT_145adc768;

void FUN_142ad1cb0()
{
	DAT_145adc760 = DAT_14380ad34;
	DAT_145adc764 = DAT_14380ad34;
	DAT_145adc768 = DAT_14380ad34;
}
}   // namespace f4m_142ad1cb0

// @f4 0x142ad1ce0
namespace f4m_142ad1ce0 {
void FUN_142936bcc(void (*)());
void FUN_142bf6bf0();

void FUN_142ad1ce0()
{
    FUN_142936bcc(FUN_142bf6bf0);
}
}   // namespace f4m_142ad1ce0

// @f4 0x142ad1cf0
namespace f4m_142ad1cf0 {
void FUN_142936bcc(void (*)());
void FUN_142bf6c00();

void FUN_142ad1cf0()
{
    FUN_142936bcc(FUN_142bf6c00);
}
}   // namespace f4m_142ad1cf0

// @f4 0x142ad1d00
namespace f4m_142ad1d00 {
extern unsigned char DAT_145adc780[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad1d00()
{
	FUN_1414a5bf0(DAT_145adc780, 0);
}
}   // namespace f4m_142ad1d00

// @f4 0x142ad1d10
namespace f4m_142ad1d10 {
extern float DAT_14380ad3c;
extern float DAT_145adc788;

// Derives one global setting from another at startup.
void FUN_142ad1d10()
{
    DAT_145adc788 = 1.0f / DAT_14380ad3c;
}
}   // namespace f4m_142ad1d10

// @f4 0x142ad1d30
namespace f4m_142ad1d30 {
struct BSFixedString;
extern BSFixedString DAT_145adc7b0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6c10();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_142ad1d30()
{
    FUN_141b41d40(&DAT_145adc7b0, "ScriptObject");
    return FUN_142936bcc(FUN_142bf6c10);
}
}   // namespace f4m_142ad1d30

// @f4 0x142ad1d60
namespace f4m_142ad1d60 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adc790[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf6c20();

void FUN_142ad1d60()
{
    FUN_141b41d40(DAT_145adc790, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf6c20);
}
}   // namespace f4m_142ad1d60

// @f4 0x142ad1d90
namespace f4m_142ad1d90 {
struct BSFixedString;
extern BSFixedString DAT_145adc7a8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6c30();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_142ad1d90()
{
    FUN_141b41d40(&DAT_145adc7a8, "self");
    return FUN_142936bcc(FUN_142bf6c30);
}
}   // namespace f4m_142ad1d90

// @f4 0x142ad1dc0
namespace f4m_142ad1dc0 {
struct BSFixedString;
extern BSFixedString DAT_145adc7a0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6c40();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_142ad1dc0()
{
    FUN_141b41d40(&DAT_145adc7a0, "::State");
    return FUN_142936bcc(FUN_142bf6c40);
}
}   // namespace f4m_142ad1dc0

// @f4 0x142ad1df0
namespace f4m_142ad1df0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145adc798;
extern void DAT_142bf6c50();

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());

int FUN_142ad1df0()
{
    FUN_141b41d40(&DAT_145adc798, "");
    return FUN_142936bcc(&DAT_142bf6c50);
}
}   // namespace f4m_142ad1df0

// @f4 0x142ad1e20
namespace f4m_142ad1e20 {
extern float DAT_145adc788;
extern float DAT_145adc7d0;
extern float DAT_145adc7d4;
extern float DAT_145adc7d8;

void FUN_142ad1e20()
{
	DAT_145adc7d0 = DAT_145adc788;
	DAT_145adc7d4 = DAT_145adc788;
	DAT_145adc7d8 = DAT_145adc788;
}
}   // namespace f4m_142ad1e20

// @f4 0x142ad1e50
namespace f4m_142ad1e50 {
extern float DAT_14380ad3c;
extern float DAT_145adc7c0;
extern float DAT_145adc7c4;
extern float DAT_145adc7c8;

void FUN_142ad1e50()
{
	DAT_145adc7c0 = DAT_14380ad3c;
	DAT_145adc7c4 = DAT_14380ad3c;
	DAT_145adc7c8 = DAT_14380ad3c;
}
}   // namespace f4m_142ad1e50

// @f4 0x142ad1e80
namespace f4m_142ad1e80 {
struct BSFixedString;
extern BSFixedString DAT_145adc800;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6c60();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_142ad1e80()
{
    FUN_141b41d40(&DAT_145adc800, "ScriptObject");
    return FUN_142936bcc(FUN_142bf6c60);
}
}   // namespace f4m_142ad1e80

// @f4 0x142ad1eb0
namespace f4m_142ad1eb0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adc7e0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf6c70();

void FUN_142ad1eb0()
{
    FUN_141b41d40(DAT_145adc7e0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf6c70);
}
}   // namespace f4m_142ad1eb0

// @f4 0x142ad1ee0
namespace f4m_142ad1ee0 {
struct BSFixedString;
extern BSFixedString DAT_145adc7f8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6c80();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_142ad1ee0()
{
    FUN_141b41d40(&DAT_145adc7f8, "self");
    return FUN_142936bcc(FUN_142bf6c80);
}
}   // namespace f4m_142ad1ee0

// @f4 0x142ad1f10
namespace f4m_142ad1f10 {
struct BSFixedString;
extern BSFixedString DAT_145adc7f0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6c90();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_142ad1f10()
{
    FUN_141b41d40(&DAT_145adc7f0, "::State");
    return FUN_142936bcc(FUN_142bf6c90);
}
}   // namespace f4m_142ad1f10

// @f4 0x142ad1f40
namespace f4m_142ad1f40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145adc7e8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf6ca0();

void FUN_142ad1f40()
{
    FUN_141b41d40(DAT_145adc7e8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf6ca0);
}
}   // namespace f4m_142ad1f40

// @f4 0x142ad1f70
namespace f4m_142ad1f70 {
struct BSFixedString;
extern BSFixedString DAT_145adc828;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6cb0();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_142ad1f70()
{
    FUN_141b41d40(&DAT_145adc828, "ScriptObject");
    return FUN_142936bcc(FUN_142bf6cb0);
}
}   // namespace f4m_142ad1f70

// @f4 0x142ad1fa0
namespace f4m_142ad1fa0 {
// FUN_142ad1fa0: static initialiser for the "" node name string; schedules its
// release at exit.

extern BSFixedString DAT_145adc808;

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void FUN_142bf6cc0();
int FUN_142936bcc(void (*a_function)());

int FUN_142ad1fa0()
{
    FUN_141b41d40(&DAT_145adc808, "");
    return FUN_142936bcc(FUN_142bf6cc0);
}
}   // namespace f4m_142ad1fa0

// @f4 0x142ad1fd0
namespace f4m_142ad1fd0 {
struct BSFixedString;
extern BSFixedString DAT_145adc820;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf6cd0();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_142ad1fd0()
{
    FUN_141b41d40(&DAT_145adc820, "self");
    return FUN_142936bcc(FUN_142bf6cd0);
}
}   // namespace f4m_142ad1fd0
