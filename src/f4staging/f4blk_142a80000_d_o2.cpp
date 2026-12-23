// src/f4staging/f4blk_142a80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>

// @f4 0x142a8d3c0
namespace f4m_142a8d3c0 {
extern float DAT_145a68f88;
extern float DAT_145a68fd0;
extern float DAT_145a68fd4;
extern float DAT_145a68fd8;

// Fills three global settings from one at startup.
void FUN_142a8d3c0()
{
    DAT_145a68fd0 = DAT_145a68f88;
    DAT_145a68fd4 = DAT_145a68f88;
    DAT_145a68fd8 = DAT_145a68f88;
}
}   // namespace f4m_142a8d3c0

// @f4 0x142a8d3f0
namespace f4m_142a8d3f0 {
extern float DAT_143782c28;
extern float DAT_145a68fc0;
extern float DAT_145a68fc4;
extern float DAT_145a68fc8;

// Fills three global settings from one at startup.
void FUN_142a8d3f0()
{
    DAT_145a68fc0 = DAT_143782c28;
    DAT_145a68fc4 = DAT_143782c28;
    DAT_145a68fc8 = DAT_143782c28;
}
}   // namespace f4m_142a8d3f0

// @f4 0x142a8d420
namespace f4m_142a8d420 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd1ac0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8d420() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd1ac0);
}
}   // namespace f4m_142a8d420

// @f4 0x142a8d450
namespace f4m_142a8d450 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8d450()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8d450

// @f4 0x142a8d460
namespace f4m_142a8d460 {
struct FloatPair
{
    float first;
    float second;
};

extern FloatPair DAT_1458d0810, DAT_1458d0818, DAT_1458d0820;
extern FloatPair DAT_1458d0828, DAT_1458d0830, DAT_1458d0838;

void FUN_142a8d460()
{
    std::memset(&DAT_1458d0810, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0820, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0838, 0, sizeof(FloatPair));

    DAT_1458d0810.first = 1.0f;
    DAT_1458d0820.second = 1.0f;
    DAT_1458d0838.first = 1.0f;

    std::memset(&DAT_1458d0818, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0828, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0830, 0, sizeof(FloatPair));
}
}   // namespace f4m_142a8d460

// @f4 0x142a8d4b0
namespace f4m_142a8d4b0 {
void FUN_142936bcc(void (*)());
void FUN_142bd1b20();

void FUN_142a8d4b0()
{
    FUN_142936bcc(FUN_142bd1b20);
}
}   // namespace f4m_142a8d4b0

// @f4 0x142a8d4c0
namespace f4m_142a8d4c0 {
void FUN_142936bcc(void (*)());
void FUN_142bd1b30();

void FUN_142a8d4c0()
{
    FUN_142936bcc(FUN_142bd1b30);
}
}   // namespace f4m_142a8d4c0

// @f4 0x142a8d4d0
namespace f4m_142a8d4d0 {
void FUN_142936bcc(void (*)());
void FUN_142bd1b40();

void FUN_142a8d4d0()
{
    FUN_142936bcc(FUN_142bd1b40);
}
}   // namespace f4m_142a8d4d0

// @f4 0x142a8d4e0
namespace f4m_142a8d4e0 {
void FUN_142936bcc(void (*)());
void FUN_142bd1b50();

void FUN_142a8d4e0()
{
    FUN_142936bcc(FUN_142bd1b50);
}
}   // namespace f4m_142a8d4e0

// @f4 0x142a8d4f0
namespace f4m_142a8d4f0 {
extern float DAT_145a69074;
extern float DAT_145a69070;

// Derives one global setting from another at startup.
void FUN_142a8d4f0()
{
    DAT_145a69070 = DAT_145a69074 * 15.0f;
}
}   // namespace f4m_142a8d4f0

// @f4 0x142a8d510
namespace f4m_142a8d510 {
extern float DAT_1437832c0;
extern float DAT_145a69074;

void FUN_142a8d510()
{
    DAT_145a69074 = DAT_1437832c0;
}
}   // namespace f4m_142a8d510

// @f4 0x142a8d530
namespace f4m_142a8d530 {
extern unsigned char DAT_145a69080[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8d530()
{
	FUN_1414a5bf0(DAT_145a69080, 0);
}
}   // namespace f4m_142a8d530

// @f4 0x142a8d540
namespace f4m_142a8d540 {
extern float DAT_1437832f4;
extern float DAT_145a69090;

// Derives one global setting from another at startup.
void FUN_142a8d540()
{
    DAT_145a69090 = 1.0f / DAT_1437832f4;
}
}   // namespace f4m_142a8d540

// @f4 0x142a8d560
namespace f4m_142a8d560 {
extern float DAT_145a69070;
extern float DAT_145a6908c;

void FUN_142a8d560()
{
    DAT_145a6908c = DAT_145a69070;
}
}   // namespace f4m_142a8d560

// @f4 0x142a8d580
namespace f4m_142a8d580 {
extern float DAT_145a69070;
extern float DAT_145a69078;

void FUN_142a8d580()
{
    DAT_145a69078 = DAT_145a69070;
}
}   // namespace f4m_142a8d580

// @f4 0x142a8d5a0
namespace f4m_142a8d5a0 {
extern float DAT_145a69074;
extern float DAT_145a6907c;

void FUN_142a8d5a0()
{
    DAT_145a6907c = DAT_145a69074;
}
}   // namespace f4m_142a8d5a0

// @f4 0x142a8d5c0
namespace f4m_142a8d5c0 {
extern float DAT_145a69074;
extern float DAT_145a69088;

void FUN_142a8d5c0()
{
    DAT_145a69088 = DAT_145a69074;
}
}   // namespace f4m_142a8d5c0

// @f4 0x142a8d5e0
namespace f4m_142a8d5e0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140be9c30();

uint64_t FUN_142a8d5e0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "VertibirdMenu", (void*)&FUN_140be9c30, 0);
}
}   // namespace f4m_142a8d5e0

// @f4 0x142a8d620
namespace f4m_142a8d620 {
extern float DAT_145a69090;
extern float DAT_145a690b0;
extern float DAT_145a690b4;
extern float DAT_145a690b8;

// Fills three global settings from one at startup.
void FUN_142a8d620()
{
    DAT_145a690b0 = DAT_145a69090;
    DAT_145a690b4 = DAT_145a69090;
    DAT_145a690b8 = DAT_145a69090;
}
}   // namespace f4m_142a8d620

// @f4 0x142a8d650
namespace f4m_142a8d650 {
extern float DAT_1437832f4;
extern float DAT_145a690a0;
extern float DAT_145a690a4;
extern float DAT_145a690a8;

// Fills three global settings from one at startup.
void FUN_142a8d650()
{
    DAT_145a690a0 = DAT_1437832f4;
    DAT_145a690a4 = DAT_1437832f4;
    DAT_145a690a8 = DAT_1437832f4;
}
}   // namespace f4m_142a8d650

// @f4 0x142a8d680
namespace f4m_142a8d680 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8d680()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8d680

// @f4 0x142a8d6d0
namespace f4m_142a8d6d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140be9f00();

uint64_t FUN_142a8d6d0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "VignetteMenu", (void*)&FUN_140be9f00, 0);
}
}   // namespace f4m_142a8d6d0

// @f4 0x142a8d810
namespace f4m_142a8d810 {
extern float DAT_145a690e0;
extern float DAT_145a690ec;

// Derives one global setting from another at startup.
void FUN_142a8d810()
{
    DAT_145a690ec = DAT_145a690e0 * 15.0f;
}
}   // namespace f4m_142a8d810

// @f4 0x142a8d830
namespace f4m_142a8d830 {
extern float DAT_1437833a8;
extern float DAT_145a690e0;

void FUN_142a8d830()
{
    DAT_145a690e0 = DAT_1437833a8;
}
}   // namespace f4m_142a8d830

// @f4 0x142a8d850
namespace f4m_142a8d850 {
extern unsigned char DAT_145a690d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8d850()
{
	FUN_1414a5bf0(DAT_145a690d8, 0);
}
}   // namespace f4m_142a8d850

// @f4 0x142a8d860
namespace f4m_142a8d860 {
extern float DAT_1437833dc;
extern float DAT_145a690f4;

// Derives one global setting from another at startup.
void FUN_142a8d860()
{
    DAT_145a690f4 = 1.0f / DAT_1437833dc;
}
}   // namespace f4m_142a8d860

// @f4 0x142a8d9d0
namespace f4m_142a8d9d0 {
extern float DAT_145a690ec;
extern float DAT_145a690f0;

void FUN_142a8d9d0()
{
    DAT_145a690f0 = DAT_145a690ec;
}
}   // namespace f4m_142a8d9d0

// @f4 0x142a8d9f0
namespace f4m_142a8d9f0 {
extern float DAT_145a690e0;
extern float DAT_145a690e4;

void FUN_142a8d9f0()
{
    DAT_145a690e4 = DAT_145a690e0;
}
}   // namespace f4m_142a8d9f0

// @f4 0x142a8da10
namespace f4m_142a8da10 {
extern float DAT_145a690e0;
extern float DAT_145a690e8;

void FUN_142a8da10()
{
    DAT_145a690e8 = DAT_145a690e0;
}
}   // namespace f4m_142a8da10

// @f4 0x142a8daa0
namespace f4m_142a8daa0 {
class BSFixedString;

extern BSFixedString DAT_145a690f8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd1d40();

// src: The initializer's string literal supplies the name.
void InitializeWorkbenchItem3DFixedString()
{
    FUN_141b41d40(&DAT_145a690f8, "WorkbenchItem3D");
    FUN_142936bcc(FUN_142bd1d40);
}
}   // namespace f4m_142a8daa0

// @f4 0x142a8db30
namespace f4m_142a8db30 {
extern float DAT_145a690f4;
extern float DAT_145a69110;
extern float DAT_145a69114;
extern float DAT_145a69118;

// Fills three global settings from one at startup.
void FUN_142a8db30()
{
    DAT_145a69110 = DAT_145a690f4;
    DAT_145a69114 = DAT_145a690f4;
    DAT_145a69118 = DAT_145a690f4;
}
}   // namespace f4m_142a8db30

// @f4 0x142a8db60
namespace f4m_142a8db60 {
extern float DAT_1437833dc;
extern float DAT_145a69100;
extern float DAT_145a69104;
extern float DAT_145a69108;

// Fills three global settings from one at startup.
void FUN_142a8db60()
{
    DAT_145a69100 = DAT_1437833dc;
    DAT_145a69104 = DAT_1437833dc;
    DAT_145a69108 = DAT_1437833dc;
}
}   // namespace f4m_142a8db60

// @f4 0x142a8db90
namespace f4m_142a8db90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd1d90();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8db90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd1d90);
}
}   // namespace f4m_142a8db90

// @f4 0x142a8dbc0
namespace f4m_142a8dbc0 {
extern char DAT_1438cd028;
void FUN_141b10910(void *object);

void FUN_142a8dbc0() { FUN_141b10910(&DAT_1438cd028); }
}   // namespace f4m_142a8dbc0

// @f4 0x142a8dbd0
namespace f4m_142a8dbd0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8dbd0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8dbd0

// @f4 0x142a8dc20
namespace f4m_142a8dc20 {
void FUN_142936bcc(void (*)());
void FUN_142bd1df0();

void FUN_142a8dc20()
{
    FUN_142936bcc(FUN_142bd1df0);
}
}   // namespace f4m_142a8dc20

// @f4 0x142a8dc30
namespace f4m_142a8dc30 {
void FUN_142936bcc(void (*)());
void FUN_142bd1e00();

void FUN_142a8dc30()
{
    FUN_142936bcc(FUN_142bd1e00);
}
}   // namespace f4m_142a8dc30

// @f4 0x142a8dc40
namespace f4m_142a8dc40 {
void FUN_142936bcc(void (*)());
void FUN_142bd1e10();

void FUN_142a8dc40()
{
    FUN_142936bcc(FUN_142bd1e10);
}
}   // namespace f4m_142a8dc40

// @f4 0x142a8dc50
namespace f4m_142a8dc50 {
void FUN_142936bcc(void (*)());
void FUN_142bd1e20();

void FUN_142a8dc50()
{
    FUN_142936bcc(FUN_142bd1e20);
}
}   // namespace f4m_142a8dc50

// @f4 0x142a8dc60
namespace f4m_142a8dc60 {
void FUN_142936bcc(void (*)());
void FUN_142bd1e30();

void FUN_142a8dc60()
{
    FUN_142936bcc(FUN_142bd1e30);
}
}   // namespace f4m_142a8dc60

// @f4 0x142a8dc70
namespace f4m_142a8dc70 {
void FUN_142936bcc(void (*)());
void FUN_142bd1e40();

void FUN_142a8dc70()
{
    FUN_142936bcc(FUN_142bd1e40);
}
}   // namespace f4m_142a8dc70

// @f4 0x142a8dc80
namespace f4m_142a8dc80 {
extern float DAT_145a69138;
extern float DAT_145a69144;

// Derives one global setting from another at startup.
void FUN_142a8dc80()
{
    DAT_145a69144 = DAT_145a69138 * 15.0f;
}
}   // namespace f4m_142a8dc80

// @f4 0x142a8dca0
namespace f4m_142a8dca0 {
extern float DAT_143783544;
extern float DAT_145a69138;

void FUN_142a8dca0()
{
    DAT_145a69138 = DAT_143783544;
}
}   // namespace f4m_142a8dca0

// @f4 0x142a8dcc0
namespace f4m_142a8dcc0 {
extern unsigned char DAT_145a69130[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8dcc0()
{
	FUN_1414a5bf0(DAT_145a69130, 0);
}
}   // namespace f4m_142a8dcc0

// @f4 0x142a8dd30
namespace f4m_142a8dd30 {
extern float DAT_143783578;
extern float DAT_145a6914c;

// Derives one global setting from another at startup.
void FUN_142a8dd30()
{
    DAT_145a6914c = 1.0f / DAT_143783578;
}
}   // namespace f4m_142a8dd30

// @f4 0x142a8dd50
namespace f4m_142a8dd50 {
extern float DAT_145a69144;
extern float DAT_145a69148;

void FUN_142a8dd50()
{
    DAT_145a69148 = DAT_145a69144;
}
}   // namespace f4m_142a8dd50

// @f4 0x142a8dd70
namespace f4m_142a8dd70 {
extern float DAT_145a69138;
extern float DAT_145a6913c;

void FUN_142a8dd70()
{
    DAT_145a6913c = DAT_145a69138;
}
}   // namespace f4m_142a8dd70

// @f4 0x142a8dd90
namespace f4m_142a8dd90 {
extern float DAT_145a69138;
extern float DAT_145a69140;

void FUN_142a8dd90()
{
    DAT_145a69140 = DAT_145a69138;
}
}   // namespace f4m_142a8dd90
