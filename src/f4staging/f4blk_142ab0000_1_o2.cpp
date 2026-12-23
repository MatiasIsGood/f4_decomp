// src/f4staging/f4blk_142ab0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab12b0
namespace f4m_142ab12b0 {
extern float DAT_145ad4250;
extern float DAT_145ad4254;

void FUN_142ab12b0()
{
    DAT_145ad4254 = DAT_145ad4250;
}
}   // namespace f4m_142ab12b0

// @f4 0x142ab12d0
namespace f4m_142ab12d0 {
extern float DAT_145ad4250;
extern float DAT_145ad4258;

void FUN_142ab12d0()
{
    DAT_145ad4258 = DAT_145ad4250;
}
}   // namespace f4m_142ab12d0

// @f4 0x142ab1660
namespace f4m_142ab1660 {
extern float DAT_145ad4264;
extern float DAT_145ad42a0;
extern float DAT_145ad42a4;
extern float DAT_145ad42a8;

// Fills three global settings from one at startup.
void FUN_142ab1660()
{
    DAT_145ad42a0 = DAT_145ad4264;
    DAT_145ad42a4 = DAT_145ad4264;
    DAT_145ad42a8 = DAT_145ad4264;
}
}   // namespace f4m_142ab1660

// @f4 0x142ab1690
namespace f4m_142ab1690 {
extern float DAT_14379a57c;
extern float DAT_145ad4290;
extern float DAT_145ad4294;
extern float DAT_145ad4298;

// Fills three global settings from one at startup.
void FUN_142ab1690()
{
    DAT_145ad4290 = DAT_14379a57c;
    DAT_145ad4294 = DAT_14379a57c;
    DAT_145ad4298 = DAT_14379a57c;
}
}   // namespace f4m_142ab1690

// @f4 0x142ab16c0
namespace f4m_142ab16c0 {
void FUN_142936bcc(void (*)());
void FUN_142be6530();

void FUN_142ab16c0()
{
    FUN_142936bcc(FUN_142be6530);
}
}   // namespace f4m_142ab16c0

// @f4 0x142ab16d0
namespace f4m_142ab16d0 {
void FUN_142936bcc(void (*)());
void FUN_142be6540();

void FUN_142ab16d0()
{
    FUN_142936bcc(FUN_142be6540);
}
}   // namespace f4m_142ab16d0

// @f4 0x142ab17d0
namespace f4m_142ab17d0 {
extern float DAT_145ad45f0;
extern float DAT_145ad45ec;

// Derives one global setting from another at startup.
void FUN_142ab17d0()
{
    DAT_145ad45ec = DAT_145ad45f0 * 15.0f;
}
}   // namespace f4m_142ab17d0

// @f4 0x142ab17f0
namespace f4m_142ab17f0 {
extern float DAT_14379b124;
extern float DAT_145ad45f0;

void FUN_142ab17f0()
{
    DAT_145ad45f0 = DAT_14379b124;
}
}   // namespace f4m_142ab17f0

// @f4 0x142ab1810
namespace f4m_142ab1810 {
extern unsigned char DAT_145ad45f8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab1810()
{
	FUN_1414a5bf0(DAT_145ad45f8, 0);
}
}   // namespace f4m_142ab1810

// @f4 0x142ab1820
namespace f4m_142ab1820 {
extern float DAT_14379b158;
extern float DAT_145ad460c;

// Derives one global setting from another at startup.
void FUN_142ab1820()
{
    DAT_145ad460c = 1.0f / DAT_14379b158;
}
}   // namespace f4m_142ab1820

// @f4 0x142ab1840
namespace f4m_142ab1840 {
extern float DAT_145ad45ec;
extern float DAT_145ad4608;

void FUN_142ab1840()
{
    DAT_145ad4608 = DAT_145ad45ec;
}
}   // namespace f4m_142ab1840

// @f4 0x142ab1860
namespace f4m_142ab1860 {
extern float DAT_145ad45ec;
extern float DAT_145ad45f4;

void FUN_142ab1860()
{
    DAT_145ad45f4 = DAT_145ad45ec;
}
}   // namespace f4m_142ab1860

// @f4 0x142ab1880
namespace f4m_142ab1880 {
extern float DAT_145ad45f0;
extern float DAT_145ad4600;

void FUN_142ab1880()
{
    DAT_145ad4600 = DAT_145ad45f0;
}
}   // namespace f4m_142ab1880

// @f4 0x142ab18a0
namespace f4m_142ab18a0 {
extern float DAT_145ad45f0;
extern float DAT_145ad4604;

void FUN_142ab18a0()
{
    DAT_145ad4604 = DAT_145ad45f0;
}
}   // namespace f4m_142ab18a0

// @f4 0x142ab18c0
namespace f4m_142ab18c0 {
extern float DAT_145ad460c;
extern float DAT_145ad4620;
extern float DAT_145ad4624;
extern float DAT_145ad4628;

// Fills three global settings from one at startup.
void FUN_142ab18c0()
{
    DAT_145ad4620 = DAT_145ad460c;
    DAT_145ad4624 = DAT_145ad460c;
    DAT_145ad4628 = DAT_145ad460c;
}
}   // namespace f4m_142ab18c0

// @f4 0x142ab18f0
namespace f4m_142ab18f0 {
extern float DAT_14379b158;
extern float DAT_145ad4610;
extern float DAT_145ad4614;
extern float DAT_145ad4618;

// Fills three global settings from one at startup.
void FUN_142ab18f0()
{
    DAT_145ad4610 = DAT_14379b158;
    DAT_145ad4614 = DAT_14379b158;
    DAT_145ad4618 = DAT_14379b158;
}
}   // namespace f4m_142ab18f0

// @f4 0x142ab1920
namespace f4m_142ab1920 {
void FUN_142936bcc(void (*)());
void FUN_142be6630();

void FUN_142ab1920()
{
    FUN_142936bcc(FUN_142be6630);
}
}   // namespace f4m_142ab1920

// @f4 0x142ab1930
namespace f4m_142ab1930 {
void FUN_142936bcc(void (*)());
void FUN_142be6640();

void FUN_142ab1930()
{
    FUN_142936bcc(FUN_142be6640);
}
}   // namespace f4m_142ab1930

// @f4 0x142ab1940
namespace f4m_142ab1940 {
void FUN_142936bcc(void (*)());
void FUN_142be6650();

void FUN_142ab1940()
{
    FUN_142936bcc(FUN_142be6650);
}
}   // namespace f4m_142ab1940

// @f4 0x142ab1950
namespace f4m_142ab1950 {
void FUN_142936bcc(void (*)());
void FUN_142be6660();

void FUN_142ab1950()
{
    FUN_142936bcc(FUN_142be6660);
}
}   // namespace f4m_142ab1950

// @f4 0x142ab1960
namespace f4m_142ab1960 {
extern float DAT_145ad463c;
extern float DAT_145ad4638;

// Derives one global setting from another at startup.
void FUN_142ab1960()
{
    DAT_145ad4638 = DAT_145ad463c * 15.0f;
}
}   // namespace f4m_142ab1960

// @f4 0x142ab1980
namespace f4m_142ab1980 {
extern float DAT_14379b164;
extern float DAT_145ad463c;

void FUN_142ab1980()
{
    DAT_145ad463c = DAT_14379b164;
}
}   // namespace f4m_142ab1980

// @f4 0x142ab19a0
namespace f4m_142ab19a0 {
extern unsigned char DAT_145ad4630[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab19a0()
{
	FUN_1414a5bf0(DAT_145ad4630, 0);
}
}   // namespace f4m_142ab19a0

// @f4 0x142ab19b0
namespace f4m_142ab19b0 {
extern float DAT_145ad4638;
extern float DAT_145ad4640;

void FUN_142ab19b0()
{
    DAT_145ad4640 = DAT_145ad4638;
}
}   // namespace f4m_142ab19b0

// @f4 0x142ab19d0
namespace f4m_142ab19d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6670();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab19d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6670);
}
}   // namespace f4m_142ab19d0

// @f4 0x142ab1a00
namespace f4m_142ab1a00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab1a00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab1a00

// @f4 0x142ab1a10
namespace f4m_142ab1a10 {
void FUN_142936bcc(void (*)());
void FUN_142be66d0();

void FUN_142ab1a10()
{
    FUN_142936bcc(FUN_142be66d0);
}
}   // namespace f4m_142ab1a10

// @f4 0x142ab1a20
namespace f4m_142ab1a20 {
void FUN_142936bcc(void (*)());
void FUN_142be66e0();

void FUN_142ab1a20()
{
    FUN_142936bcc(FUN_142be66e0);
}
}   // namespace f4m_142ab1a20

// @f4 0x142ab1a30
namespace f4m_142ab1a30 {
void FUN_142936bcc(void (*)());
void FUN_142be66f0();

void FUN_142ab1a30()
{
    FUN_142936bcc(FUN_142be66f0);
}
}   // namespace f4m_142ab1a30

// @f4 0x142ab1a40
namespace f4m_142ab1a40 {
extern float DAT_145ad4658;
extern float DAT_145ad4664;

// Derives one global setting from another at startup.
void FUN_142ab1a40()
{
    DAT_145ad4664 = DAT_145ad4658 * 15.0f;
}
}   // namespace f4m_142ab1a40

// @f4 0x142ab1a60
namespace f4m_142ab1a60 {
extern float DAT_14379b198;
extern float DAT_145ad4658;

void FUN_142ab1a60()
{
    DAT_145ad4658 = DAT_14379b198;
}
}   // namespace f4m_142ab1a60

// @f4 0x142ab1a80
namespace f4m_142ab1a80 {
extern unsigned char DAT_145ad4650[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab1a80()
{
	FUN_1414a5bf0(DAT_145ad4650, 0);
}
}   // namespace f4m_142ab1a80

// @f4 0x142ab1a90
namespace f4m_142ab1a90 {
extern float DAT_14379b1cc;
extern float DAT_145ad466c;

// Derives one global setting from another at startup.
void FUN_142ab1a90()
{
    DAT_145ad466c = 1.0f / DAT_14379b1cc;
}
}   // namespace f4m_142ab1a90

// @f4 0x142ab1ab0
namespace f4m_142ab1ab0 {
extern float DAT_145ad4664;
extern float DAT_145ad4668;

void FUN_142ab1ab0()
{
    DAT_145ad4668 = DAT_145ad4664;
}
}   // namespace f4m_142ab1ab0

// @f4 0x142ab1ad0
namespace f4m_142ab1ad0 {
extern float DAT_145ad4658;
extern float DAT_145ad465c;

void FUN_142ab1ad0()
{
    DAT_145ad465c = DAT_145ad4658;
}
}   // namespace f4m_142ab1ad0

// @f4 0x142ab1af0
namespace f4m_142ab1af0 {
extern float DAT_145ad4658;
extern float DAT_145ad4660;

void FUN_142ab1af0()
{
    DAT_145ad4660 = DAT_145ad4658;
}
}   // namespace f4m_142ab1af0

// @f4 0x142ab1b10
namespace f4m_142ab1b10 {
extern float DAT_145ad466c;
extern float DAT_145ad4680;
extern float DAT_145ad4684;
extern float DAT_145ad4688;

// Fills three global settings from one at startup.
void FUN_142ab1b10()
{
    DAT_145ad4680 = DAT_145ad466c;
    DAT_145ad4684 = DAT_145ad466c;
    DAT_145ad4688 = DAT_145ad466c;
}
}   // namespace f4m_142ab1b10

// @f4 0x142ab1b40
namespace f4m_142ab1b40 {
extern float DAT_14379b1cc;
extern float DAT_145ad4670;
extern float DAT_145ad4674;
extern float DAT_145ad4678;

// Fills three global settings from one at startup.
void FUN_142ab1b40()
{
    DAT_145ad4670 = DAT_14379b1cc;
    DAT_145ad4674 = DAT_14379b1cc;
    DAT_145ad4678 = DAT_14379b1cc;
}
}   // namespace f4m_142ab1b40

// @f4 0x142ab1b70
namespace f4m_142ab1b70 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6700();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab1b70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6700);
}
}   // namespace f4m_142ab1b70

// @f4 0x142ab1ba0
namespace f4m_142ab1ba0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab1ba0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab1ba0

// @f4 0x142ab1bb0
namespace f4m_142ab1bb0 {
void FUN_142936bcc(void (*)());
void FUN_142be6760();

void FUN_142ab1bb0()
{
    FUN_142936bcc(FUN_142be6760);
}
}   // namespace f4m_142ab1bb0

// @f4 0x142ab1bc0
namespace f4m_142ab1bc0 {
void FUN_142936bcc(void (*)());
void FUN_142be6770();

void FUN_142ab1bc0()
{
    FUN_142936bcc(FUN_142be6770);
}
}   // namespace f4m_142ab1bc0

// @f4 0x142ab1bd0
namespace f4m_142ab1bd0 {
void FUN_142936bcc(void (*)());
void FUN_142be6780();

void FUN_142ab1bd0()
{
    FUN_142936bcc(FUN_142be6780);
}
}   // namespace f4m_142ab1bd0

// @f4 0x142ab1be0
namespace f4m_142ab1be0 {
extern float DAT_145ad4698;
extern float DAT_145ad46a4;

// Derives one global setting from another at startup.
void FUN_142ab1be0()
{
    DAT_145ad46a4 = DAT_145ad4698 * 15.0f;
}
}   // namespace f4m_142ab1be0

// @f4 0x142ab1c00
namespace f4m_142ab1c00 {
extern float DAT_14379b1d0;
extern float DAT_145ad4698;

void FUN_142ab1c00()
{
    DAT_145ad4698 = DAT_14379b1d0;
}
}   // namespace f4m_142ab1c00

// @f4 0x142ab1c20
namespace f4m_142ab1c20 {
extern unsigned char DAT_145ad4690[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab1c20()
{
	FUN_1414a5bf0(DAT_145ad4690, 0);
}
}   // namespace f4m_142ab1c20

// @f4 0x142ab1c30
namespace f4m_142ab1c30 {
extern float DAT_14379b204;
extern float DAT_145ad46ac;

// Derives one global setting from another at startup.
void FUN_142ab1c30()
{
    DAT_145ad46ac = 1.0f / DAT_14379b204;
}
}   // namespace f4m_142ab1c30

// @f4 0x142ab1c50
namespace f4m_142ab1c50 {
extern float DAT_145ad46a4;
extern float DAT_145ad46a8;

void FUN_142ab1c50()
{
    DAT_145ad46a8 = DAT_145ad46a4;
}
}   // namespace f4m_142ab1c50

// @f4 0x142ab1c70
namespace f4m_142ab1c70 {
extern float DAT_145ad4698;
extern float DAT_145ad469c;

void FUN_142ab1c70()
{
    DAT_145ad469c = DAT_145ad4698;
}
}   // namespace f4m_142ab1c70

// @f4 0x142ab1c90
namespace f4m_142ab1c90 {
extern float DAT_145ad4698;
extern float DAT_145ad46a0;

void FUN_142ab1c90()
{
    DAT_145ad46a0 = DAT_145ad4698;
}
}   // namespace f4m_142ab1c90

// @f4 0x142ab1cb0
namespace f4m_142ab1cb0 {
extern float DAT_145ad46ac;
extern float DAT_145ad46c0;
extern float DAT_145ad46c4;
extern float DAT_145ad46c8;

// Fills three global settings from one at startup.
void FUN_142ab1cb0()
{
    DAT_145ad46c0 = DAT_145ad46ac;
    DAT_145ad46c4 = DAT_145ad46ac;
    DAT_145ad46c8 = DAT_145ad46ac;
}
}   // namespace f4m_142ab1cb0

// @f4 0x142ab1ce0
namespace f4m_142ab1ce0 {
extern float DAT_14379b204;
extern float DAT_145ad46b0;
extern float DAT_145ad46b4;
extern float DAT_145ad46b8;

// Fills three global settings from one at startup.
void FUN_142ab1ce0()
{
    DAT_145ad46b0 = DAT_14379b204;
    DAT_145ad46b4 = DAT_14379b204;
    DAT_145ad46b8 = DAT_14379b204;
}
}   // namespace f4m_142ab1ce0

// @f4 0x142ab1d10
namespace f4m_142ab1d10 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6790();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab1d10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6790);
}
}   // namespace f4m_142ab1d10

// @f4 0x142ab1d40
namespace f4m_142ab1d40 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab1d40()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab1d40

// @f4 0x142ab1d50
namespace f4m_142ab1d50 {
void FUN_142936bcc(void (*)());
void FUN_142be67f0();

void FUN_142ab1d50()
{
    FUN_142936bcc(FUN_142be67f0);
}
}   // namespace f4m_142ab1d50

// @f4 0x142ab1d60
namespace f4m_142ab1d60 {
void FUN_142936bcc(void (*)());
void FUN_142be6800();

void FUN_142ab1d60()
{
    FUN_142936bcc(FUN_142be6800);
}
}   // namespace f4m_142ab1d60

// @f4 0x142ab1d70
namespace f4m_142ab1d70 {
void FUN_142936bcc(void (*)());
void FUN_142be6810();

void FUN_142ab1d70()
{
    FUN_142936bcc(FUN_142be6810);
}
}   // namespace f4m_142ab1d70

// @f4 0x142ab1d80
namespace f4m_142ab1d80 {
void FUN_142936bcc(void (*)());
void FUN_142be6820();

void FUN_142ab1d80()
{
    FUN_142936bcc(FUN_142be6820);
}
}   // namespace f4m_142ab1d80

// @f4 0x142ab1d90
namespace f4m_142ab1d90 {
extern float DAT_145ad46e8;
extern float DAT_145ad46f4;

// Derives one global setting from another at startup.
void FUN_142ab1d90()
{
    DAT_145ad46f4 = DAT_145ad46e8 * 15.0f;
}
}   // namespace f4m_142ab1d90

// @f4 0x142ab1db0
namespace f4m_142ab1db0 {
extern float DAT_14379b23c;
extern float DAT_145ad46e8;

void FUN_142ab1db0()
{
    DAT_145ad46e8 = DAT_14379b23c;
}
}   // namespace f4m_142ab1db0

// @f4 0x142ab1dd0
namespace f4m_142ab1dd0 {
extern unsigned char DAT_145ad46e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab1dd0()
{
	FUN_1414a5bf0(DAT_145ad46e0, 0);
}
}   // namespace f4m_142ab1dd0

// @f4 0x142ab1de0
namespace f4m_142ab1de0 {
extern float DAT_14379b270;
extern float DAT_145ad46fc;

// Derives one global setting from another at startup.
void FUN_142ab1de0()
{
    DAT_145ad46fc = 1.0f / DAT_14379b270;
}
}   // namespace f4m_142ab1de0

// @f4 0x142ab1e00
namespace f4m_142ab1e00 {
extern float DAT_145ad46f4;
extern float DAT_145ad46f8;

void FUN_142ab1e00()
{
    DAT_145ad46f8 = DAT_145ad46f4;
}
}   // namespace f4m_142ab1e00

// @f4 0x142ab1e20
namespace f4m_142ab1e20 {
extern float DAT_145ad46f4;
extern float DAT_145ad4700;

void FUN_142ab1e20()
{
    DAT_145ad4700 = DAT_145ad46f4;
}
}   // namespace f4m_142ab1e20

// @f4 0x142ab1e40
namespace f4m_142ab1e40 {
extern float DAT_145ad46e8;
extern float DAT_145ad46ec;

void FUN_142ab1e40()
{
    DAT_145ad46ec = DAT_145ad46e8;
}
}   // namespace f4m_142ab1e40

// @f4 0x142ab1e60
namespace f4m_142ab1e60 {
extern float DAT_145ad46e8;
extern float DAT_145ad46f0;

void FUN_142ab1e60()
{
    DAT_145ad46f0 = DAT_145ad46e8;
}
}   // namespace f4m_142ab1e60

// @f4 0x142ab1e80
namespace f4m_142ab1e80 {
void FUN_142936bcc(void (*)());
void FUN_142be6830();

void FUN_142ab1e80()
{
    FUN_142936bcc(FUN_142be6830);
}
}   // namespace f4m_142ab1e80

// @f4 0x142ab1e90
namespace f4m_142ab1e90 {
extern float DAT_145ad46fc;
extern float DAT_145ad4720;
extern float DAT_145ad4724;
extern float DAT_145ad4728;

// Fills three global settings from one at startup.
void FUN_142ab1e90()
{
    DAT_145ad4720 = DAT_145ad46fc;
    DAT_145ad4724 = DAT_145ad46fc;
    DAT_145ad4728 = DAT_145ad46fc;
}
}   // namespace f4m_142ab1e90

// @f4 0x142ab1ec0
namespace f4m_142ab1ec0 {
extern float DAT_14379b270;
extern float DAT_145ad4710;
extern float DAT_145ad4714;
extern float DAT_145ad4718;

// Fills three global settings from one at startup.
void FUN_142ab1ec0()
{
    DAT_145ad4710 = DAT_14379b270;
    DAT_145ad4714 = DAT_14379b270;
    DAT_145ad4718 = DAT_14379b270;
}
}   // namespace f4m_142ab1ec0

// @f4 0x142ab1ef0
namespace f4m_142ab1ef0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6860();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab1ef0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6860);
}
}   // namespace f4m_142ab1ef0

// @f4 0x142ab1f20
namespace f4m_142ab1f20 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab1f20()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab1f20

// @f4 0x142ab1f30
namespace f4m_142ab1f30 {
void FUN_142936bcc(void (*)());
void FUN_142be68c0();

void FUN_142ab1f30()
{
    FUN_142936bcc(FUN_142be68c0);
}
}   // namespace f4m_142ab1f30

// @f4 0x142ab1f40
namespace f4m_142ab1f40 {
void FUN_142936bcc(void (*)());
void FUN_142be68d0();

void FUN_142ab1f40()
{
    FUN_142936bcc(FUN_142be68d0);
}
}   // namespace f4m_142ab1f40

// @f4 0x142ab1f50
namespace f4m_142ab1f50 {
void FUN_142936bcc(void (*)());
void FUN_142be68e0();

void FUN_142ab1f50()
{
    FUN_142936bcc(FUN_142be68e0);
}
}   // namespace f4m_142ab1f50

// @f4 0x142ab1f60
namespace f4m_142ab1f60 {
void FUN_142936bcc(void (*)());
void FUN_142be68f0();

void FUN_142ab1f60()
{
    FUN_142936bcc(FUN_142be68f0);
}
}   // namespace f4m_142ab1f60

// @f4 0x142ab1f70
namespace f4m_142ab1f70 {
extern float DAT_145ad4738;
extern float DAT_145ad4744;

// Derives one global setting from another at startup.
void FUN_142ab1f70()
{
    DAT_145ad4744 = DAT_145ad4738 * 15.0f;
}
}   // namespace f4m_142ab1f70

// @f4 0x142ab1f90
namespace f4m_142ab1f90 {
extern float DAT_14379b280;
extern float DAT_145ad4738;

void FUN_142ab1f90()
{
    DAT_145ad4738 = DAT_14379b280;
}
}   // namespace f4m_142ab1f90

// @f4 0x142ab1fb0
namespace f4m_142ab1fb0 {
extern unsigned char DAT_145ad4730[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab1fb0()
{
	FUN_1414a5bf0(DAT_145ad4730, 0);
}
}   // namespace f4m_142ab1fb0

// @f4 0x142ab1fc0
namespace f4m_142ab1fc0 {
extern float DAT_14379b2b4;
extern float DAT_145ad474c;

// Derives one global setting from another at startup.
void FUN_142ab1fc0()
{
    DAT_145ad474c = 1.0f / DAT_14379b2b4;
}
}   // namespace f4m_142ab1fc0

// @f4 0x142ab1fe0
namespace f4m_142ab1fe0 {
extern float DAT_145ad4744;
extern float DAT_145ad4748;

void FUN_142ab1fe0()
{
    DAT_145ad4748 = DAT_145ad4744;
}
}   // namespace f4m_142ab1fe0
