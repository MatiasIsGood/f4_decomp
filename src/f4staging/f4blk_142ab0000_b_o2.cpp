// src/f4staging/f4blk_142ab0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142abb000
namespace f4m_142abb000 {
extern unsigned char DAT_1438cd038[];
void FUN_142beaf00();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abb000() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beaf00);
}
}   // namespace f4m_142abb000

// @f4 0x142abb030
namespace f4m_142abb030 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abb030()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abb030

// @f4 0x142abb040
namespace f4m_142abb040 {
void FUN_142936bcc(void (*)());
void FUN_142beaf60();

void FUN_142abb040()
{
    FUN_142936bcc(FUN_142beaf60);
}
}   // namespace f4m_142abb040

// @f4 0x142abb050
namespace f4m_142abb050 {
extern char DAT_142beaf70;
void FUN_142936bcc(void *object);

void FUN_142abb050() { FUN_142936bcc(&DAT_142beaf70); }
}   // namespace f4m_142abb050

// @f4 0x142abb060
namespace f4m_142abb060 {
void FUN_142936bcc(void (*)());
void FUN_142beaf80();

void FUN_142abb060()
{
    FUN_142936bcc(FUN_142beaf80);
}
}   // namespace f4m_142abb060

// @f4 0x142abb070
namespace f4m_142abb070 {
void FUN_142936bcc(void (*)());
void FUN_142beaf90();

void FUN_142abb070()
{
    FUN_142936bcc(FUN_142beaf90);
}
}   // namespace f4m_142abb070

// @f4 0x142abb080
namespace f4m_142abb080 {
void FUN_142936bcc(void (*)());
void FUN_142beafa0();

void FUN_142abb080()
{
    FUN_142936bcc(FUN_142beafa0);
}
}   // namespace f4m_142abb080

// @f4 0x142abb090
namespace f4m_142abb090 {
extern float DAT_145ad8748;
extern float DAT_145ad8754;

// Derives one global setting from another at startup.
void FUN_142abb090()
{
    DAT_145ad8754 = DAT_145ad8748 * 15.0f;
}
}   // namespace f4m_142abb090

// @f4 0x142abb0b0
namespace f4m_142abb0b0 {
extern float DAT_1437cc884;
extern float DAT_145ad8748;

void FUN_142abb0b0()
{
    DAT_145ad8748 = DAT_1437cc884;
}
}   // namespace f4m_142abb0b0

// @f4 0x142abb0d0
namespace f4m_142abb0d0 {
extern unsigned char DAT_145ad8740[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abb0d0()
{
	FUN_1414a5bf0(DAT_145ad8740, 0);
}
}   // namespace f4m_142abb0d0

// @f4 0x142abb140
namespace f4m_142abb140 {
extern float DAT_1437cc8b8;
extern float DAT_145ad875c;

// Derives one global setting from another at startup.
void FUN_142abb140()
{
    DAT_145ad875c = 1.0f / DAT_1437cc8b8;
}
}   // namespace f4m_142abb140

// @f4 0x142abb160
namespace f4m_142abb160 {
extern float DAT_145ad8754;
extern float DAT_145ad8758;

void FUN_142abb160()
{
    DAT_145ad8758 = DAT_145ad8754;
}
}   // namespace f4m_142abb160

// @f4 0x142abb180
namespace f4m_142abb180 {
extern float DAT_145ad8748;
extern float DAT_145ad874c;

void FUN_142abb180()
{
    DAT_145ad874c = DAT_145ad8748;
}
}   // namespace f4m_142abb180

// @f4 0x142abb1a0
namespace f4m_142abb1a0 {
extern float DAT_145ad8748;
extern float DAT_145ad8750;

void FUN_142abb1a0()
{
    DAT_145ad8750 = DAT_145ad8748;
}
}   // namespace f4m_142abb1a0

// @f4 0x142abb1c0
namespace f4m_142abb1c0 {
struct GlobalObject;
extern GlobalObject DAT_145ad8760;
void FUN_1410ab820(GlobalObject* object);
void FUN_142beaff0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abb1c0()
{
    FUN_1410ab820(&DAT_145ad8760);
    return FUN_142936bcc(FUN_142beaff0);
}
}   // namespace f4m_142abb1c0

// @f4 0x142abb1e0
namespace f4m_142abb1e0 {
struct GlobalObject;
extern GlobalObject DAT_145ad8770;
void FUN_1410ab910(GlobalObject* object);
void FUN_142beb000();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abb1e0()
{
    FUN_1410ab910(&DAT_145ad8770);
    return FUN_142936bcc(FUN_142beb000);
}
}   // namespace f4m_142abb1e0

// @f4 0x142abb200
namespace f4m_142abb200 {
struct GlobalObject;
extern GlobalObject DAT_145ad8778;
void FUN_1410aba00(GlobalObject* object);
void FUN_142beb010();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abb200()
{
    FUN_1410aba00(&DAT_145ad8778);
    return FUN_142936bcc(FUN_142beb010);
}
}   // namespace f4m_142abb200

// @f4 0x142abb220
namespace f4m_142abb220 {
struct GlobalObject;
extern GlobalObject DAT_145ad8768;
void FUN_1410abaf0(GlobalObject* object);
void FUN_142beb020();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abb220()
{
    FUN_1410abaf0(&DAT_145ad8768);
    return FUN_142936bcc(FUN_142beb020);
}
}   // namespace f4m_142abb220

// @f4 0x142abb240
namespace f4m_142abb240 {
extern float DAT_145ad875c;
extern float DAT_145ad8790;
extern float DAT_145ad8794;
extern float DAT_145ad8798;

void FUN_142abb240()
{
	DAT_145ad8790 = DAT_145ad875c;
	DAT_145ad8794 = DAT_145ad875c;
	DAT_145ad8798 = DAT_145ad875c;
}
}   // namespace f4m_142abb240

// @f4 0x142abb270
namespace f4m_142abb270 {
extern float DAT_1437cc8b8;
extern float DAT_145ad8780;
extern float DAT_145ad8784;
extern float DAT_145ad8788;

void FUN_142abb270()
{
	DAT_145ad8780 = DAT_1437cc8b8;
	DAT_145ad8784 = DAT_1437cc8b8;
	DAT_145ad8788 = DAT_1437cc8b8;
}
}   // namespace f4m_142abb270

// @f4 0x142abb2a0
namespace f4m_142abb2a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb030();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abb2a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb030);
}
}   // namespace f4m_142abb2a0

// @f4 0x142abb2d0
namespace f4m_142abb2d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abb2d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abb2d0

// @f4 0x142abb2e0
namespace f4m_142abb2e0 {
void FUN_142936bcc(void (*)());
void FUN_142beb090();

void FUN_142abb2e0()
{
    FUN_142936bcc(FUN_142beb090);
}
}   // namespace f4m_142abb2e0

// @f4 0x142abb2f0
namespace f4m_142abb2f0 {
void FUN_142936bcc(void (*)());
void FUN_142beb0a0();

void FUN_142abb2f0()
{
    FUN_142936bcc(FUN_142beb0a0);
}
}   // namespace f4m_142abb2f0

// @f4 0x142abb300
namespace f4m_142abb300 {
void FUN_142936bcc(void (*)());
void FUN_142beb0b0();

void FUN_142abb300()
{
    FUN_142936bcc(FUN_142beb0b0);
}
}   // namespace f4m_142abb300

// @f4 0x142abb310
namespace f4m_142abb310 {
void FUN_142936bcc(void (*)());
void FUN_142beb0c0();

void FUN_142abb310()
{
    FUN_142936bcc(FUN_142beb0c0);
}
}   // namespace f4m_142abb310

// @f4 0x142abb320
namespace f4m_142abb320 {
void FUN_142936bcc(void (*)());
void FUN_142beb0d0();

void FUN_142abb320()
{
    FUN_142936bcc(FUN_142beb0d0);
}
}   // namespace f4m_142abb320

// @f4 0x142abb330
namespace f4m_142abb330 {
void FUN_142936bcc(void (*)());
void FUN_142beb0e0();

void FUN_142abb330()
{
    FUN_142936bcc(FUN_142beb0e0);
}
}   // namespace f4m_142abb330

// @f4 0x142abb340
namespace f4m_142abb340 {
extern float DAT_145ad87c4;
extern float DAT_145ad87d0;

// Derives one global setting from another at startup.
void FUN_142abb340()
{
    DAT_145ad87d0 = DAT_145ad87c4 * 15.0f;
}
}   // namespace f4m_142abb340

// @f4 0x142abb360
namespace f4m_142abb360 {
extern float DAT_145ad87c4;
extern float DAT_145ad87f8;

// Derives one global setting from another at startup.
void FUN_142abb360()
{
    DAT_145ad87f8 = DAT_145ad87c4 * 180.0f;
}
}   // namespace f4m_142abb360

// @f4 0x142abb380
namespace f4m_142abb380 {
extern float DAT_1437cd120;
extern float DAT_145ad87c4;

void FUN_142abb380()
{
    DAT_145ad87c4 = DAT_1437cd120;
}
}   // namespace f4m_142abb380

// @f4 0x142abb3a0
namespace f4m_142abb3a0 {
extern float DAT_145ad87c4;
extern float DAT_145ad87e8;

// Derives one global setting from another at startup.
void FUN_142abb3a0()
{
    DAT_145ad87e8 = DAT_145ad87c4 * 360.0f;
}
}   // namespace f4m_142abb3a0

// @f4 0x142abb3c0
namespace f4m_142abb3c0 {
extern float DAT_145ad87c4;
extern float DAT_145ad87f0;

// Derives one global setting from another at startup.
void FUN_142abb3c0()
{
    DAT_145ad87f0 = DAT_145ad87c4 * 45.0f;
}
}   // namespace f4m_142abb3c0

// @f4 0x142abb3e0
namespace f4m_142abb3e0 {
extern float DAT_145ad87c4;
extern float DAT_145ad87f4;

// Derives one global setting from another at startup.
void FUN_142abb3e0()
{
    DAT_145ad87f4 = DAT_145ad87c4 * 60.0f;
}
}   // namespace f4m_142abb3e0

// @f4 0x142abb400
namespace f4m_142abb400 {
extern float DAT_145ad87c4;
extern float DAT_145ad87fc;

// Derives one global setting from another at startup.
void FUN_142abb400()
{
    DAT_145ad87fc = DAT_145ad87c4 * 90.0f;
}
}   // namespace f4m_142abb400

// @f4 0x142abb420
namespace f4m_142abb420 {
extern unsigned char DAT_145ad87d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abb420()
{
	FUN_1414a5bf0(DAT_145ad87d8, 0);
}
}   // namespace f4m_142abb420

// @f4 0x142abb550
namespace f4m_142abb550 {
extern const float DAT_142c48d60;
extern const float DAT_1437cd160;
extern float DAT_145ad87e0;

// Static initializer: stores the ratio of two constants in a global float.
void FUN_142abb550()
{
    DAT_145ad87e0 = DAT_142c48d60 / DAT_1437cd160;
}
}   // namespace f4m_142abb550

// @f4 0x142abb6c0
namespace f4m_142abb6c0 {
extern float DAT_145ad87d0;
extern float DAT_145ad87d4;

void FUN_142abb6c0()
{
    DAT_145ad87d4 = DAT_145ad87d0;
}
}   // namespace f4m_142abb6c0

// @f4 0x142abb6e0
namespace f4m_142abb6e0 {
extern float DAT_145ad87d0;
extern float DAT_145ad87e4;

void FUN_142abb6e0()
{
    DAT_145ad87e4 = DAT_145ad87d0;
}
}   // namespace f4m_142abb6e0

// @f4 0x142abb770
namespace f4m_142abb770 {
extern float DAT_145ad87c4;
extern float DAT_145ad87c8;

void FUN_142abb770()
{
    DAT_145ad87c8 = DAT_145ad87c4;
}
}   // namespace f4m_142abb770

// @f4 0x142abb790
namespace f4m_142abb790 {
extern float DAT_145ad87c4;
extern float DAT_145ad87cc;

void FUN_142abb790()
{
    DAT_145ad87cc = DAT_145ad87c4;
}
}   // namespace f4m_142abb790

// @f4 0x142abb7b0
namespace f4m_142abb7b0 {
extern float DAT_145ad87e0;
extern float DAT_145ad8810;
extern float DAT_145ad8814;
extern float DAT_145ad8818;

void FUN_142abb7b0()
{
	DAT_145ad8810 = DAT_145ad87e0;
	DAT_145ad8814 = DAT_145ad87e0;
	DAT_145ad8818 = DAT_145ad87e0;
}
}   // namespace f4m_142abb7b0

// @f4 0x142abb7e0
namespace f4m_142abb7e0 {
extern float DAT_1437cd160;
extern float DAT_145ad8800;
extern float DAT_145ad8804;
extern float DAT_145ad8808;

void FUN_142abb7e0()
{
	DAT_145ad8800 = DAT_1437cd160;
	DAT_145ad8804 = DAT_1437cd160;
	DAT_145ad8808 = DAT_1437cd160;
}
}   // namespace f4m_142abb7e0

// @f4 0x142abb810
namespace f4m_142abb810 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb2b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abb810() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb2b0);
}
}   // namespace f4m_142abb810

// @f4 0x142abb840
namespace f4m_142abb840 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abb840()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abb840

// @f4 0x142abb850
namespace f4m_142abb850 {
void FUN_142936bcc(void (*)());
void FUN_142beb310();

void FUN_142abb850()
{
    FUN_142936bcc(FUN_142beb310);
}
}   // namespace f4m_142abb850

// @f4 0x142abb860
namespace f4m_142abb860 {
void FUN_142936bcc(void (*)());
void FUN_142beb320();

void FUN_142abb860()
{
    FUN_142936bcc(FUN_142beb320);
}
}   // namespace f4m_142abb860

// @f4 0x142abb870
namespace f4m_142abb870 {
void FUN_142936bcc(void (*)());
void FUN_142beb330();

void FUN_142abb870()
{
    FUN_142936bcc(FUN_142beb330);
}
}   // namespace f4m_142abb870

// @f4 0x142abb880
namespace f4m_142abb880 {
extern float DAT_145ad8828;
extern float DAT_145ad8834;

// Derives one global setting from another at startup.
void FUN_142abb880()
{
    DAT_145ad8834 = DAT_145ad8828 * 15.0f;
}
}   // namespace f4m_142abb880

// @f4 0x142abb8a0
namespace f4m_142abb8a0 {
extern float DAT_1437cd240;
extern float DAT_145ad8828;

void FUN_142abb8a0()
{
    DAT_145ad8828 = DAT_1437cd240;
}
}   // namespace f4m_142abb8a0

// @f4 0x142abb8c0
namespace f4m_142abb8c0 {
extern unsigned char DAT_145ad8820[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abb8c0()
{
	FUN_1414a5bf0(DAT_145ad8820, 0);
}
}   // namespace f4m_142abb8c0

// @f4 0x142abb8d0
namespace f4m_142abb8d0 {
extern float DAT_1437cd274;
extern float DAT_145ad883c;

// Derives one global setting from another at startup.
void FUN_142abb8d0()
{
    DAT_145ad883c = 1.0f / DAT_1437cd274;
}
}   // namespace f4m_142abb8d0

// @f4 0x142abb8f0
namespace f4m_142abb8f0 {
extern float DAT_145ad8834;
extern float DAT_145ad8838;

void FUN_142abb8f0()
{
    DAT_145ad8838 = DAT_145ad8834;
}
}   // namespace f4m_142abb8f0

// @f4 0x142abb910
namespace f4m_142abb910 {
extern float DAT_145ad8828;
extern float DAT_145ad882c;

void FUN_142abb910()
{
    DAT_145ad882c = DAT_145ad8828;
}
}   // namespace f4m_142abb910

// @f4 0x142abb930
namespace f4m_142abb930 {
extern float DAT_145ad8828;
extern float DAT_145ad8830;

void FUN_142abb930()
{
    DAT_145ad8830 = DAT_145ad8828;
}
}   // namespace f4m_142abb930

// @f4 0x142abb950
namespace f4m_142abb950 {
extern float DAT_145ad883c;
extern float DAT_145ad8850;
extern float DAT_145ad8854;
extern float DAT_145ad8858;

void FUN_142abb950()
{
	DAT_145ad8850 = DAT_145ad883c;
	DAT_145ad8854 = DAT_145ad883c;
	DAT_145ad8858 = DAT_145ad883c;
}
}   // namespace f4m_142abb950

// @f4 0x142abb980
namespace f4m_142abb980 {
extern float DAT_1437cd274;
extern float DAT_145ad8840;
extern float DAT_145ad8844;
extern float DAT_145ad8848;

void FUN_142abb980()
{
	DAT_145ad8840 = DAT_1437cd274;
	DAT_145ad8844 = DAT_1437cd274;
	DAT_145ad8848 = DAT_1437cd274;
}
}   // namespace f4m_142abb980

// @f4 0x142abb9b0
namespace f4m_142abb9b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb340();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abb9b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb340);
}
}   // namespace f4m_142abb9b0

// @f4 0x142abb9e0
namespace f4m_142abb9e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abb9e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abb9e0

// @f4 0x142abb9f0
namespace f4m_142abb9f0 {
void FUN_142936bcc(void (*)());
void FUN_142beb3a0();

void FUN_142abb9f0()
{
    FUN_142936bcc(FUN_142beb3a0);
}
}   // namespace f4m_142abb9f0

// @f4 0x142abba00
namespace f4m_142abba00 {
void FUN_142936bcc(void (*)());
void FUN_142beb3b0();

void FUN_142abba00()
{
    FUN_142936bcc(FUN_142beb3b0);
}
}   // namespace f4m_142abba00

// @f4 0x142abba10
namespace f4m_142abba10 {
void FUN_142936bcc(void (*)());
void FUN_142beb3c0();

void FUN_142abba10()
{
    FUN_142936bcc(FUN_142beb3c0);
}
}   // namespace f4m_142abba10

// @f4 0x142abba20
namespace f4m_142abba20 {
extern float DAT_145ad8868;
extern float DAT_145ad8874;

// Derives one global setting from another at startup.
void FUN_142abba20()
{
    DAT_145ad8874 = DAT_145ad8868 * 15.0f;
}
}   // namespace f4m_142abba20

// @f4 0x142abba40
namespace f4m_142abba40 {
extern float DAT_1437cd278;
extern float DAT_145ad8868;

void FUN_142abba40()
{
    DAT_145ad8868 = DAT_1437cd278;
}
}   // namespace f4m_142abba40

// @f4 0x142abba60
namespace f4m_142abba60 {
extern unsigned char DAT_145ad8860[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abba60()
{
	FUN_1414a5bf0(DAT_145ad8860, 0);
}
}   // namespace f4m_142abba60

// @f4 0x142abba70
namespace f4m_142abba70 {
extern float DAT_1437cd2ac;
extern float DAT_145ad887c;

// Derives one global setting from another at startup.
void FUN_142abba70()
{
    DAT_145ad887c = 1.0f / DAT_1437cd2ac;
}
}   // namespace f4m_142abba70

// @f4 0x142abba90
namespace f4m_142abba90 {
extern float DAT_145ad8874;
extern float DAT_145ad8878;

void FUN_142abba90()
{
    DAT_145ad8878 = DAT_145ad8874;
}
}   // namespace f4m_142abba90

// @f4 0x142abbab0
namespace f4m_142abbab0 {
extern float DAT_145ad8868;
extern float DAT_145ad886c;

void FUN_142abbab0()
{
    DAT_145ad886c = DAT_145ad8868;
}
}   // namespace f4m_142abbab0

// @f4 0x142abbad0
namespace f4m_142abbad0 {
extern float DAT_145ad8868;
extern float DAT_145ad8870;

void FUN_142abbad0()
{
    DAT_145ad8870 = DAT_145ad8868;
}
}   // namespace f4m_142abbad0

// @f4 0x142abbaf0
namespace f4m_142abbaf0 {
extern float DAT_145ad887c;
extern float DAT_145ad8890;
extern float DAT_145ad8894;
extern float DAT_145ad8898;

void FUN_142abbaf0()
{
	DAT_145ad8890 = DAT_145ad887c;
	DAT_145ad8894 = DAT_145ad887c;
	DAT_145ad8898 = DAT_145ad887c;
}
}   // namespace f4m_142abbaf0

// @f4 0x142abbb20
namespace f4m_142abbb20 {
extern float DAT_1437cd2ac;
extern float DAT_145ad8880;
extern float DAT_145ad8884;
extern float DAT_145ad8888;

void FUN_142abbb20()
{
	DAT_145ad8880 = DAT_1437cd2ac;
	DAT_145ad8884 = DAT_1437cd2ac;
	DAT_145ad8888 = DAT_1437cd2ac;
}
}   // namespace f4m_142abbb20

// @f4 0x142abbb50
namespace f4m_142abbb50 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb3d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abbb50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb3d0);
}
}   // namespace f4m_142abbb50

// @f4 0x142abbb80
namespace f4m_142abbb80 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abbb80()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abbb80

// @f4 0x142abbb90
namespace f4m_142abbb90 {
void FUN_142936bcc(void (*)());
void FUN_142beb430();

void FUN_142abbb90()
{
    FUN_142936bcc(FUN_142beb430);
}
}   // namespace f4m_142abbb90

// @f4 0x142abbba0
namespace f4m_142abbba0 {
void FUN_142936bcc(void (*)());
void FUN_142beb440();

void FUN_142abbba0()
{
    FUN_142936bcc(FUN_142beb440);
}
}   // namespace f4m_142abbba0

// @f4 0x142abbbb0
namespace f4m_142abbbb0 {
void FUN_142936bcc(void (*)());
void FUN_142beb450();

void FUN_142abbbb0()
{
    FUN_142936bcc(FUN_142beb450);
}
}   // namespace f4m_142abbbb0

// @f4 0x142abbbc0
namespace f4m_142abbbc0 {
extern float DAT_145ad88a8;
extern float DAT_145ad88b4;

// Derives one global setting from another at startup.
void FUN_142abbbc0()
{
    DAT_145ad88b4 = DAT_145ad88a8 * 15.0f;
}
}   // namespace f4m_142abbbc0

// @f4 0x142abbbe0
namespace f4m_142abbbe0 {
extern float DAT_1437cd2b8;
extern float DAT_145ad88a8;

void FUN_142abbbe0()
{
    DAT_145ad88a8 = DAT_1437cd2b8;
}
}   // namespace f4m_142abbbe0

// @f4 0x142abbc00
namespace f4m_142abbc00 {
extern unsigned char DAT_145ad88a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abbc00()
{
	FUN_1414a5bf0(DAT_145ad88a0, 0);
}
}   // namespace f4m_142abbc00

// @f4 0x142abbc10
namespace f4m_142abbc10 {
extern float DAT_1437cd2ec;
extern float DAT_145ad88bc;

// Derives one global setting from another at startup.
void FUN_142abbc10()
{
    DAT_145ad88bc = 1.0f / DAT_1437cd2ec;
}
}   // namespace f4m_142abbc10

// @f4 0x142abbc30
namespace f4m_142abbc30 {
extern float DAT_145ad88b4;
extern float DAT_145ad88b8;

void FUN_142abbc30()
{
    DAT_145ad88b8 = DAT_145ad88b4;
}
}   // namespace f4m_142abbc30

// @f4 0x142abbc50
namespace f4m_142abbc50 {
extern float DAT_145ad88a8;
extern float DAT_145ad88ac;

void FUN_142abbc50()
{
    DAT_145ad88ac = DAT_145ad88a8;
}
}   // namespace f4m_142abbc50

// @f4 0x142abbc70
namespace f4m_142abbc70 {
extern float DAT_145ad88a8;
extern float DAT_145ad88b0;

// Copies one float setting into its dependent global
// src: reasoned name (static initializer)
void FUN_142abbc70()
{
    DAT_145ad88b0 = DAT_145ad88a8;
}
}   // namespace f4m_142abbc70

// @f4 0x142abbc90
namespace f4m_142abbc90 {
extern float DAT_145ad88bc;
extern float DAT_145ad88d0;
extern float DAT_145ad88d4;
extern float DAT_145ad88d8;

void FUN_142abbc90()
{
	DAT_145ad88d0 = DAT_145ad88bc;
	DAT_145ad88d4 = DAT_145ad88bc;
	DAT_145ad88d8 = DAT_145ad88bc;
}
}   // namespace f4m_142abbc90

// @f4 0x142abbcc0
namespace f4m_142abbcc0 {
extern float DAT_1437cd2ec;
extern float DAT_145ad88c0;
extern float DAT_145ad88c4;
extern float DAT_145ad88c8;

void FUN_142abbcc0()
{
	DAT_145ad88c0 = DAT_1437cd2ec;
	DAT_145ad88c4 = DAT_1437cd2ec;
	DAT_145ad88c8 = DAT_1437cd2ec;
}
}   // namespace f4m_142abbcc0

// @f4 0x142abbcf0
namespace f4m_142abbcf0 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb480();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abbcf0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb480);
}
}   // namespace f4m_142abbcf0

// @f4 0x142abbd20
namespace f4m_142abbd20 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abbd20()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abbd20

// @f4 0x142abbd30
namespace f4m_142abbd30 {
void FUN_142936bcc(void (*)());
void FUN_142beb4e0();

void FUN_142abbd30()
{
    FUN_142936bcc(FUN_142beb4e0);
}
}   // namespace f4m_142abbd30

// @f4 0x142abbd40
namespace f4m_142abbd40 {
void FUN_142936bcc(void (*)());
void FUN_142beb4f0();

void FUN_142abbd40()
{
    FUN_142936bcc(FUN_142beb4f0);
}
}   // namespace f4m_142abbd40

// @f4 0x142abbd50
namespace f4m_142abbd50 {
void FUN_142936bcc(void (*)());
void FUN_142beb500();

void FUN_142abbd50()
{
    FUN_142936bcc(FUN_142beb500);
}
}   // namespace f4m_142abbd50

// @f4 0x142abbd60
namespace f4m_142abbd60 {
extern float DAT_145ad88e8;
extern float DAT_145ad88f4;

// Derives one global setting from another at startup.
void FUN_142abbd60()
{
    DAT_145ad88f4 = DAT_145ad88e8 * 15.0f;
}
}   // namespace f4m_142abbd60

// @f4 0x142abbd80
namespace f4m_142abbd80 {
extern float DAT_1437cd2f0;
extern float DAT_145ad88e8;

void FUN_142abbd80()
{
    DAT_145ad88e8 = DAT_1437cd2f0;
}
}   // namespace f4m_142abbd80

// @f4 0x142abbda0
namespace f4m_142abbda0 {
extern unsigned char DAT_145ad88e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abbda0()
{
	FUN_1414a5bf0(DAT_145ad88e0, 0);
}
}   // namespace f4m_142abbda0

// @f4 0x142abbdb0
namespace f4m_142abbdb0 {
extern float DAT_1437cd324;
extern float DAT_145ad88fc;

// Derives one global setting from another at startup.
void FUN_142abbdb0()
{
    DAT_145ad88fc = 1.0f / DAT_1437cd324;
}
}   // namespace f4m_142abbdb0

// @f4 0x142abbdd0
namespace f4m_142abbdd0 {
extern float DAT_145ad88f4;
extern float DAT_145ad88f8;

void FUN_142abbdd0()
{
    DAT_145ad88f8 = DAT_145ad88f4;
}
}   // namespace f4m_142abbdd0

// @f4 0x142abbdf0
namespace f4m_142abbdf0 {
extern float DAT_145ad88e8;
extern float DAT_145ad88ec;

void FUN_142abbdf0()
{
    DAT_145ad88ec = DAT_145ad88e8;
}
}   // namespace f4m_142abbdf0

// @f4 0x142abbe10
namespace f4m_142abbe10 {
extern float DAT_145ad88e8;
extern float DAT_145ad88f0;

void FUN_142abbe10()
{
    DAT_145ad88f0 = DAT_145ad88e8;
}
}   // namespace f4m_142abbe10

// @f4 0x142abbe30
namespace f4m_142abbe30 {
extern float DAT_145ad88fc;
extern float DAT_145ad8910;
extern float DAT_145ad8914;
extern float DAT_145ad8918;

void FUN_142abbe30()
{
	DAT_145ad8910 = DAT_145ad88fc;
	DAT_145ad8914 = DAT_145ad88fc;
	DAT_145ad8918 = DAT_145ad88fc;
}
}   // namespace f4m_142abbe30

// @f4 0x142abbe60
namespace f4m_142abbe60 {
struct Vec3
{
    float x;
    float y;
    float z;
};

extern float DAT_1437cd324;
extern Vec3 DAT_145ad8900;

// Sets every component of a three-float global to one value.
void FUN_142abbe60()
{
    float v = DAT_1437cd324;
    DAT_145ad8900.x = v;
    DAT_145ad8900.y = v;
    DAT_145ad8900.z = v;
}
}   // namespace f4m_142abbe60

// @f4 0x142abbe90
namespace f4m_142abbe90 {
extern unsigned char DAT_1438cd038[];
void FUN_142beb510();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abbe90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beb510);
}
}   // namespace f4m_142abbe90

// @f4 0x142abbec0
namespace f4m_142abbec0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abbec0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abbec0

// @f4 0x142abbed0
namespace f4m_142abbed0 {
void FUN_142936bcc(void (*)());
void FUN_142beb570();

void FUN_142abbed0()
{
    FUN_142936bcc(FUN_142beb570);
}
}   // namespace f4m_142abbed0

// @f4 0x142abbee0
namespace f4m_142abbee0 {
void FUN_142936bcc(void (*)());
void FUN_142beb580();

void FUN_142abbee0()
{
    FUN_142936bcc(FUN_142beb580);
}
}   // namespace f4m_142abbee0

// @f4 0x142abbef0
namespace f4m_142abbef0 {
void FUN_142936bcc(void (*)());
void FUN_142beb590();

void FUN_142abbef0()
{
    FUN_142936bcc(FUN_142beb590);
}
}   // namespace f4m_142abbef0

// @f4 0x142abbf00
namespace f4m_142abbf00 {
extern float DAT_145ad8928;
extern float DAT_145ad8934;

// Derives one global setting from another at startup.
void FUN_142abbf00()
{
    DAT_145ad8934 = DAT_145ad8928 * 15.0f;
}
}   // namespace f4m_142abbf00

// @f4 0x142abbf20
namespace f4m_142abbf20 {
extern float DAT_1437cd358;
extern float DAT_145ad8928;

void FUN_142abbf20()
{
    DAT_145ad8928 = DAT_1437cd358;
}
}   // namespace f4m_142abbf20

// @f4 0x142abbf40
namespace f4m_142abbf40 {
extern unsigned char DAT_145ad8920[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abbf40()
{
	FUN_1414a5bf0(DAT_145ad8920, 0);
}
}   // namespace f4m_142abbf40

// @f4 0x142abbf50
namespace f4m_142abbf50 {
extern float DAT_1437cd38c;
extern float DAT_145ad893c;

// Derives one global setting from another at startup.
void FUN_142abbf50()
{
    DAT_145ad893c = 1.0f / DAT_1437cd38c;
}
}   // namespace f4m_142abbf50

// @f4 0x142abbf70
namespace f4m_142abbf70 {
extern float DAT_145ad8934;
extern float DAT_145ad8938;

void FUN_142abbf70()
{
    DAT_145ad8938 = DAT_145ad8934;
}
}   // namespace f4m_142abbf70

// @f4 0x142abbf90
namespace f4m_142abbf90 {
extern float DAT_145ad8928;
extern float DAT_145ad892c;

void FUN_142abbf90()
{
    DAT_145ad892c = DAT_145ad8928;
}
}   // namespace f4m_142abbf90

// @f4 0x142abbfb0
namespace f4m_142abbfb0 {
extern float DAT_145ad8928;
extern float DAT_145ad8930;

void FUN_142abbfb0()
{
    DAT_145ad8930 = DAT_145ad8928;
}
}   // namespace f4m_142abbfb0

// @f4 0x142abbfd0
namespace f4m_142abbfd0 {
extern float DAT_145ad893c;
extern float DAT_145ad8950;
extern float DAT_145ad8954;
extern float DAT_145ad8958;

void FUN_142abbfd0()
{
	DAT_145ad8950 = DAT_145ad893c;
	DAT_145ad8954 = DAT_145ad893c;
	DAT_145ad8958 = DAT_145ad893c;
}
}   // namespace f4m_142abbfd0
