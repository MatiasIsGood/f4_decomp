// src/f4staging/f4blk_142ac0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ac80a0
namespace f4m_142ac80a0 {
extern float DAT_145adb5d4;
extern float DAT_145adb5d8;

void FUN_142ac80a0()
{
    DAT_145adb5d8 = DAT_145adb5d4;
}
}   // namespace f4m_142ac80a0

// @f4 0x142ac80c0
namespace f4m_142ac80c0 {
extern float DAT_145adb5c8;
extern float DAT_145adb5cc;

void FUN_142ac80c0()
{
    DAT_145adb5cc = DAT_145adb5c8;
}
}   // namespace f4m_142ac80c0

// @f4 0x142ac80e0
namespace f4m_142ac80e0 {
extern float DAT_145adb5c8;
extern float DAT_145adb5d0;

void FUN_142ac80e0()
{
    DAT_145adb5d0 = DAT_145adb5c8;
}
}   // namespace f4m_142ac80e0

// @f4 0x142ac8100
namespace f4m_142ac8100 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_14126c860();

uint64_t FUN_142ac8100()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "DialogueMenu", (void*)&FUN_14126c860, 0);
}
}   // namespace f4m_142ac8100

// @f4 0x142ac8800
namespace f4m_142ac8800 {
extern float DAT_145adb5dc;
extern float DAT_145adb600;
extern float DAT_145adb604;
extern float DAT_145adb608;

void FUN_142ac8800()
{
	DAT_145adb600 = DAT_145adb5dc;
	DAT_145adb604 = DAT_145adb5dc;
	DAT_145adb608 = DAT_145adb5dc;
}
}   // namespace f4m_142ac8800

// @f4 0x142ac8830
namespace f4m_142ac8830 {
extern float DAT_143805f14;
extern float DAT_145adb5f0;
extern float DAT_145adb5f4;
extern float DAT_145adb5f8;

void FUN_142ac8830()
{
	DAT_145adb5f0 = DAT_143805f14;
	DAT_145adb5f4 = DAT_143805f14;
	DAT_145adb5f8 = DAT_143805f14;
}
}   // namespace f4m_142ac8830

// @f4 0x142ac8860
namespace f4m_142ac8860 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf1790();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac8860() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf1790);
}
}   // namespace f4m_142ac8860

// @f4 0x142ac8890
namespace f4m_142ac8890 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac8890()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac8890

// @f4 0x142ac88a0
namespace f4m_142ac88a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac88a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac88a0

// @f4 0x142ac88f0
namespace f4m_142ac88f0 {
void FUN_142bf17f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac88f0()
{
    FUN_142936bcc(FUN_142bf17f0);
}
}   // namespace f4m_142ac88f0

// @f4 0x142ac8900
namespace f4m_142ac8900 {
void FUN_142bf1800();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac8900()
{
    FUN_142936bcc(FUN_142bf1800);
}
}   // namespace f4m_142ac8900

// @f4 0x142ac8910
namespace f4m_142ac8910 {
extern unsigned char DAT_145adb650[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac8910()
{
	FUN_1414a5bf0(DAT_145adb650, 0);
}
}   // namespace f4m_142ac8910

// @f4 0x142ac8980
namespace f4m_142ac8980 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_14126e840();

uint64_t FUN_142ac8980()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "FaderMenu", (void*)&FUN_14126e840, 0);
}
}   // namespace f4m_142ac8980

// @f4 0x142ac8a90
namespace f4m_142ac8a90 {
extern float DAT_145adb668;
extern float DAT_142c494e8;
extern float DAT_145adb674;

void FUN_142ac8a90()
{
	DAT_145adb674 = DAT_142c494e8 * DAT_145adb668;
}
}   // namespace f4m_142ac8a90

// @f4 0x142ac8ab0
namespace f4m_142ac8ab0 {
extern float DAT_143806350;
extern float DAT_145adb668;

void FUN_142ac8ab0()
{
    DAT_145adb668 = DAT_143806350;
}
}   // namespace f4m_142ac8ab0

// @f4 0x142ac8ad0
namespace f4m_142ac8ad0 {
extern unsigned char DAT_145adb660[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac8ad0()
{
	FUN_1414a5bf0(DAT_145adb660, 0);
}
}   // namespace f4m_142ac8ad0

// @f4 0x142ac8ae0
namespace f4m_142ac8ae0 {
extern float DAT_143806384;
extern float DAT_145adb67c;

float FUN_142ac8ae0()
{
    DAT_145adb67c = 1.0f / DAT_143806384;
    return 1.0f / DAT_143806384;
}
}   // namespace f4m_142ac8ae0

// @f4 0x142ac8b00
namespace f4m_142ac8b00 {
extern float DAT_145adb674;
extern float DAT_145adb678;

void FUN_142ac8b00()
{
    DAT_145adb678 = DAT_145adb674;
}
}   // namespace f4m_142ac8b00

// @f4 0x142ac8b20
namespace f4m_142ac8b20 {
extern float DAT_145adb674;
extern float DAT_145adb680;

void FUN_142ac8b20()
{
    DAT_145adb680 = DAT_145adb674;
}
}   // namespace f4m_142ac8b20

// @f4 0x142ac8b40
namespace f4m_142ac8b40 {
extern float DAT_145adb668;
extern float DAT_145adb66c;

void FUN_142ac8b40()
{
    DAT_145adb66c = DAT_145adb668;
}
}   // namespace f4m_142ac8b40

// @f4 0x142ac8b60
namespace f4m_142ac8b60 {
extern float DAT_145adb668;
extern float DAT_145adb670;

void FUN_142ac8b60()
{
    DAT_145adb670 = DAT_145adb668;
}
}   // namespace f4m_142ac8b60

// @f4 0x142ac8b80
namespace f4m_142ac8b80 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_141274d90();

uint64_t FUN_142ac8b80()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "FavoritesMenu", (void*)&FUN_141274d90, 0);
}
}   // namespace f4m_142ac8b80

// @f4 0x142ac8bc0
namespace f4m_142ac8bc0 {
void FUN_142bf1a00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac8bc0()
{
    FUN_142936bcc(FUN_142bf1a00);
}
}   // namespace f4m_142ac8bc0

// @f4 0x142ac8bd0
namespace f4m_142ac8bd0 {
extern float DAT_145adb67c;
extern float DAT_145adb6a0;
extern float DAT_145adb6a4;
extern float DAT_145adb6a8;

void FUN_142ac8bd0()
{
	DAT_145adb6a0 = DAT_145adb67c;
	DAT_145adb6a4 = DAT_145adb67c;
	DAT_145adb6a8 = DAT_145adb67c;
}
}   // namespace f4m_142ac8bd0

// @f4 0x142ac8c00
namespace f4m_142ac8c00 {
extern float DAT_143806384;
extern float DAT_145adb690;
extern float DAT_145adb694;
extern float DAT_145adb698;

void FUN_142ac8c00()
{
	DAT_145adb690 = DAT_143806384;
	DAT_145adb694 = DAT_143806384;
	DAT_145adb698 = DAT_143806384;
}
}   // namespace f4m_142ac8c00

// @f4 0x142ac8c30
namespace f4m_142ac8c30 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac8c30()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac8c30

// @f4 0x142ac8c80
namespace f4m_142ac8c80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf1a60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac8c80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf1a60);
}
}   // namespace f4m_142ac8c80

// @f4 0x142ac8cb0
namespace f4m_142ac8cb0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac8cb0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac8cb0

// @f4 0x142ac8cc0
namespace f4m_142ac8cc0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac8cc0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac8cc0

// @f4 0x142ac8d10
namespace f4m_142ac8d10 {
void FUN_142bf1ac0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac8d10()
{
    FUN_142936bcc(FUN_142bf1ac0);
}
}   // namespace f4m_142ac8d10

// @f4 0x142ac8d20
namespace f4m_142ac8d20 {
void FUN_142bf1ad0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac8d20()
{
    FUN_142936bcc(FUN_142bf1ad0);
}
}   // namespace f4m_142ac8d20

// @f4 0x142ac8d30
namespace f4m_142ac8d30 {
void FUN_142bf1ae0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac8d30()
{
    FUN_142936bcc(FUN_142bf1ae0);
}
}   // namespace f4m_142ac8d30

// @f4 0x142ac8d40
namespace f4m_142ac8d40 {
void FUN_142bf1af0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac8d40()
{
    FUN_142936bcc(FUN_142bf1af0);
}
}   // namespace f4m_142ac8d40

// @f4 0x142ac8d50
namespace f4m_142ac8d50 {
extern float DAT_145adb7d0;
extern float DAT_142c494e8;
extern float DAT_145adb7dc;

void FUN_142ac8d50()
{
	DAT_145adb7dc = DAT_142c494e8 * DAT_145adb7d0;
}
}   // namespace f4m_142ac8d50

// @f4 0x142ac8d70
namespace f4m_142ac8d70 {
extern float DAT_143806648;
extern float DAT_145adb7d0;

void FUN_142ac8d70()
{
    DAT_145adb7d0 = DAT_143806648;
}
}   // namespace f4m_142ac8d70

// @f4 0x142ac8d90
namespace f4m_142ac8d90 {
extern unsigned char DAT_145adb7c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac8d90()
{
	FUN_1414a5bf0(DAT_145adb7c8, 0);
}
}   // namespace f4m_142ac8d90

// @f4 0x142ac8da0
namespace f4m_142ac8da0 {
class BSFixedString;

extern BSFixedString DAT_145adb7f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1b10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac8da0()
{
    FUN_141b41d40(&DAT_145adb7f0, "SetHealthMeterPercent");
    FUN_142936bcc(FUN_142bf1b10);
}
}   // namespace f4m_142ac8da0

// @f4 0x142ac8dd0
namespace f4m_142ac8dd0 {
class BSFixedString;

extern BSFixedString DAT_145adb808;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1b20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac8dd0()
{
    FUN_141b41d40(&DAT_145adb808, "StartMagickaBlinking");
    FUN_142936bcc(FUN_142bf1b20);
}
}   // namespace f4m_142ac8dd0

// @f4 0x142ac8e00
namespace f4m_142ac8e00 {
class BSFixedString;

extern BSFixedString DAT_145adb7f8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1b30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac8e00()
{
    FUN_141b41d40(&DAT_145adb7f8, "SetMagickaMeterPercent");
    FUN_142936bcc(FUN_142bf1b30);
}
}   // namespace f4m_142ac8e00

// @f4 0x142ac8e30
namespace f4m_142ac8e30 {
class BSFixedString;

extern BSFixedString DAT_145adb810;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1b50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac8e30()
{
    FUN_141b41d40(&DAT_145adb810, "StartStaminaBlinking");
    FUN_142936bcc(FUN_142bf1b50);
}
}   // namespace f4m_142ac8e30

// @f4 0x142ac8e60
namespace f4m_142ac8e60 {
class BSFixedString;

extern BSFixedString DAT_145adb818;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1b60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac8e60()
{
    FUN_141b41d40(&DAT_145adb818, "FadeOutStamina");
    FUN_142936bcc(FUN_142bf1b60);
}
}   // namespace f4m_142ac8e60

// @f4 0x142ac8e90
namespace f4m_142ac8e90 {
class BSFixedString;

extern BSFixedString DAT_145adb800;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1b70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac8e90()
{
    FUN_141b41d40(&DAT_145adb800, "SetStaminaMeterPercent");
    FUN_142936bcc(FUN_142bf1b70);
}
}   // namespace f4m_142ac8e90

// @f4 0x142ac8ec0
namespace f4m_142ac8ec0 {
extern unsigned char DAT_1438069a0[];
void FUN_140d3e560(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf1b80();

void FUN_142ac8ec0()
{
    FUN_140d3e560(DAT_1438069a0);
    FUN_142936bcc(FUN_142bf1b80);
}
}   // namespace f4m_142ac8ec0

// @f4 0x142ac8f40
namespace f4m_142ac8f40 {
extern float DAT_14380667c;
extern float DAT_145adb7e4;

float FUN_142ac8f40()
{
    DAT_145adb7e4 = 1.0f / DAT_14380667c;
    return 1.0f / DAT_14380667c;
}
}   // namespace f4m_142ac8f40

// @f4 0x142ac8f60
namespace f4m_142ac8f60 {
extern float DAT_145adb7dc;
extern float DAT_145adb7e0;

void FUN_142ac8f60()
{
    DAT_145adb7e0 = DAT_145adb7dc;
}
}   // namespace f4m_142ac8f60

// @f4 0x142ac8f80
namespace f4m_142ac8f80 {
extern float DAT_145adb7dc;
extern float DAT_145adb7e8;

void FUN_142ac8f80()
{
    DAT_145adb7e8 = DAT_145adb7dc;
}
}   // namespace f4m_142ac8f80
