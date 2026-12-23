// src/f4staging/f4blk_142a80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a81090
namespace f4m_142a81090 {
extern float DAT_145a65fc8;
extern float DAT_145a65fd4;

// Derives one global setting from another at startup.
void FUN_142a81090()
{
    DAT_145a65fd4 = DAT_145a65fc8 * 15.0f;
}
}   // namespace f4m_142a81090

// @f4 0x142a810b0
namespace f4m_142a810b0 {
extern float DAT_143776580;
extern float DAT_145a65fc8;

void FUN_142a810b0()
{
    DAT_145a65fc8 = DAT_143776580;
}
}   // namespace f4m_142a810b0

// @f4 0x142a810d0
namespace f4m_142a810d0 {
extern unsigned char DAT_145a65fc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a810d0()
{
	FUN_1414a5bf0(DAT_145a65fc0, 0);
}
}   // namespace f4m_142a810d0

// @f4 0x142a81140
namespace f4m_142a81140 {
extern float DAT_1437765b4;
extern float DAT_145a65fdc;

// Derives one global setting from another at startup.
void FUN_142a81140()
{
    DAT_145a65fdc = 1.0f / DAT_1437765b4;
}
}   // namespace f4m_142a81140

// @f4 0x142a81160
namespace f4m_142a81160 {
extern float DAT_145a65fd4;
extern float DAT_145a65fd8;

void FUN_142a81160()
{
    DAT_145a65fd8 = DAT_145a65fd4;
}
}   // namespace f4m_142a81160

// @f4 0x142a811f0
namespace f4m_142a811f0 {
extern float DAT_145a65fc8;
extern float DAT_145a65fcc;

void FUN_142a811f0()
{
    DAT_145a65fcc = DAT_145a65fc8;
}
}   // namespace f4m_142a811f0

// @f4 0x142a81210
namespace f4m_142a81210 {
extern float DAT_145a65fc8;
extern float DAT_145a65fd0;

void FUN_142a81210()
{
    DAT_145a65fd0 = DAT_145a65fc8;
}
}   // namespace f4m_142a81210

// @f4 0x142a813b0
namespace f4m_142a813b0 {
extern float DAT_145a65fdc;
extern float DAT_145a65ff0;
extern float DAT_145a65ff4;
extern float DAT_145a65ff8;

// Fills three global settings from one at startup.
void FUN_142a813b0()
{
    DAT_145a65ff0 = DAT_145a65fdc;
    DAT_145a65ff4 = DAT_145a65fdc;
    DAT_145a65ff8 = DAT_145a65fdc;
}
}   // namespace f4m_142a813b0

// @f4 0x142a813e0
namespace f4m_142a813e0 {
extern float DAT_1437765b4;
extern float DAT_145a65fe0;
extern float DAT_145a65fe4;
extern float DAT_145a65fe8;

// Fills three global settings from one at startup.
void FUN_142a813e0()
{
    DAT_145a65fe0 = DAT_1437765b4;
    DAT_145a65fe4 = DAT_1437765b4;
    DAT_145a65fe8 = DAT_1437765b4;
}
}   // namespace f4m_142a813e0

// @f4 0x142a81410
namespace f4m_142a81410 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcaf80();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a81410() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcaf80);
}
}   // namespace f4m_142a81410

// @f4 0x142a81440
namespace f4m_142a81440 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a81440()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a81440

// @f4 0x142a81450
namespace f4m_142a81450 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81450()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a81450

// @f4 0x142a814a0
namespace f4m_142a814a0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcafe0;

void FUN_142a814a0()
{
    FUN_142936bcc(&DAT_142bcafe0);
}
}   // namespace f4m_142a814a0

// @f4 0x142a814b0
namespace f4m_142a814b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcaff0;

void FUN_142a814b0()
{
    FUN_142936bcc(&DAT_142bcaff0);
}
}   // namespace f4m_142a814b0

// @f4 0x142a814c0
namespace f4m_142a814c0 {
extern unsigned char DAT_145a660e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a814c0()
{
	FUN_1414a5bf0(DAT_145a660e8, 0);
}
}   // namespace f4m_142a814c0

// @f4 0x142a814d0
namespace f4m_142a814d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcb000();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a814d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcb000);
}
}   // namespace f4m_142a814d0

// @f4 0x142a81500
namespace f4m_142a81500 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a81500()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a81500

// @f4 0x142a81510
namespace f4m_142a81510 {
// A 3x4 orientation transform stored as three rows of four floats.
struct Transform {
    float r0c0, r0c1, r0c2, r0c3;
    float r1c0, r1c1, r1c2, r1c3;
    float r2c0, r2c1, r2c2, r2c3;
};

extern "C" {
extern Transform DAT_1458d0810;
}

// Reset the transform to the identity orientation.  // src: RTTI of the global transform object
void FUN_142a81510()
{
    uint64_t z = 0;
    *(uint64_t*)&DAT_1458d0810.r0c0 = z;
    *(uint64_t*)&DAT_1458d0810.r1c0 = z;
    *(uint64_t*)&DAT_1458d0810.r2c2 = z;
    DAT_1458d0810.r0c0 = 1.0f;
    DAT_1458d0810.r1c1 = 1.0f;
    DAT_1458d0810.r2c2 = 1.0f;
    *(uint64_t*)&DAT_1458d0810.r0c2 = z;
    *(uint64_t*)&DAT_1458d0810.r1c2 = z;
    *(uint64_t*)&DAT_1458d0810.r2c0 = z;
}
}   // namespace f4m_142a81510

// @f4 0x142a81560
namespace f4m_142a81560 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb060;

void FUN_142a81560()
{
    FUN_142936bcc(&DAT_142bcb060);
}
}   // namespace f4m_142a81560

// @f4 0x142a81570
namespace f4m_142a81570 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb070;

void FUN_142a81570()
{
    FUN_142936bcc(&DAT_142bcb070);
}
}   // namespace f4m_142a81570

// @f4 0x142a81580
namespace f4m_142a81580 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb080;

void FUN_142a81580()
{
    FUN_142936bcc(&DAT_142bcb080);
}
}   // namespace f4m_142a81580

// @f4 0x142a81590
namespace f4m_142a81590 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb090;

void FUN_142a81590()
{
    FUN_142936bcc(&DAT_142bcb090);
}
}   // namespace f4m_142a81590

// @f4 0x142a815a0
namespace f4m_142a815a0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb0a0;

void FUN_142a815a0()
{
    FUN_142936bcc(&DAT_142bcb0a0);
}
}   // namespace f4m_142a815a0

// @f4 0x142a815b0
namespace f4m_142a815b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb0b0;

void FUN_142a815b0()
{
    FUN_142936bcc(&DAT_142bcb0b0);
}
}   // namespace f4m_142a815b0

// @f4 0x142a815c0
namespace f4m_142a815c0 {
extern float DAT_145a662dc;
extern float DAT_145a662e8;

// Derives one global setting from another at startup.
void FUN_142a815c0()
{
    DAT_145a662e8 = DAT_145a662dc * 15.0f;
}
}   // namespace f4m_142a815c0

// @f4 0x142a815e0
namespace f4m_142a815e0 {
extern float DAT_143778170;
extern float DAT_145a662dc;

void FUN_142a815e0()
{
    DAT_145a662dc = DAT_143778170;
}
}   // namespace f4m_142a815e0

// @f4 0x142a81600
namespace f4m_142a81600 {
extern unsigned char DAT_145a662d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a81600()
{
	FUN_1414a5bf0(DAT_145a662d0, 0);
}
}   // namespace f4m_142a81600

// @f4 0x142a81610
namespace f4m_142a81610 {
extern float DAT_143778178;
extern float DAT_145a662d8;

// Derives one global setting from another at startup.
void FUN_142a81610()
{
    DAT_145a662d8 = 1.0f / DAT_143778178;
}
}   // namespace f4m_142a81610

// @f4 0x142a81630
namespace f4m_142a81630 {
extern float DAT_145a662e8;
extern float DAT_145a662ec;

void FUN_142a81630()
{
    DAT_145a662ec = DAT_145a662e8;
}
}   // namespace f4m_142a81630

// @f4 0x142a81650
namespace f4m_142a81650 {
extern float DAT_145a662e8;
extern float DAT_145a662f0;

void FUN_142a81650()
{
    DAT_145a662f0 = DAT_145a662e8;
}
}   // namespace f4m_142a81650

// @f4 0x142a81670
namespace f4m_142a81670 {
extern float DAT_145a662dc;
extern float DAT_145a662e0;

void FUN_142a81670()
{
    DAT_145a662e0 = DAT_145a662dc;
}
}   // namespace f4m_142a81670

// @f4 0x142a81690
namespace f4m_142a81690 {
extern float DAT_145a662dc;
extern float DAT_145a662e4;

void FUN_142a81690()
{
    DAT_145a662e4 = DAT_145a662dc;
}
}   // namespace f4m_142a81690

// @f4 0x142a816b0
namespace f4m_142a816b0 {
extern float DAT_145a662d8;
extern float DAT_145a66310;
extern float DAT_145a66314;
extern float DAT_145a66318;

// Fills three global settings from one at startup.
void FUN_142a816b0()
{
    DAT_145a66310 = DAT_145a662d8;
    DAT_145a66314 = DAT_145a662d8;
    DAT_145a66318 = DAT_145a662d8;
}
}   // namespace f4m_142a816b0

// @f4 0x142a816e0
namespace f4m_142a816e0 {
extern float DAT_143778178;
extern float DAT_145a66300;
extern float DAT_145a66304;
extern float DAT_145a66308;

// Fills three global settings from one at startup.
void FUN_142a816e0()
{
    DAT_145a66300 = DAT_143778178;
    DAT_145a66304 = DAT_143778178;
    DAT_145a66308 = DAT_143778178;
}
}   // namespace f4m_142a816e0

// @f4 0x142a81710
namespace f4m_142a81710 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcb0e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a81710() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcb0e0);
}
}   // namespace f4m_142a81710

// @f4 0x142a81740
namespace f4m_142a81740 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a81740()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a81740

// @f4 0x142a81750
namespace f4m_142a81750 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81750()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a81750

// @f4 0x142a817a0
namespace f4m_142a817a0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb140;

void FUN_142a817a0()
{
    FUN_142936bcc(&DAT_142bcb140);
}
}   // namespace f4m_142a817a0

// @f4 0x142a817b0
namespace f4m_142a817b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb150;

void FUN_142a817b0()
{
    FUN_142936bcc(&DAT_142bcb150);
}
}   // namespace f4m_142a817b0

// @f4 0x142a817c0
namespace f4m_142a817c0 {
extern unsigned char DAT_145a66958[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a817c0()
{
	FUN_1414a5bf0(DAT_145a66958, 0);
}
}   // namespace f4m_142a817c0

// @f4 0x142a81b50
namespace f4m_142a81b50 {
extern float DAT_145a66a58;
extern float DAT_145a66a64;

// Derives one global setting from another at startup.
void FUN_142a81b50()
{
    DAT_145a66a64 = DAT_145a66a58 * 15.0f;
}
}   // namespace f4m_142a81b50

// @f4 0x142a81b70
namespace f4m_142a81b70 {
extern float DAT_14377c508;
extern float DAT_145a66a58;

void FUN_142a81b70()
{
    DAT_145a66a58 = DAT_14377c508;
}
}   // namespace f4m_142a81b70

// @f4 0x142a81b90
namespace f4m_142a81b90 {
extern unsigned char DAT_145a66a50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a81b90()
{
	FUN_1414a5bf0(DAT_145a66a50, 0);
}
}   // namespace f4m_142a81b90

// @f4 0x142a81ba0
namespace f4m_142a81ba0 {
extern float DAT_14377c53c;
extern float DAT_145a66a6c;

// Derives one global setting from another at startup.
void FUN_142a81ba0()
{
    DAT_145a66a6c = 1.0f / DAT_14377c53c;
}
}   // namespace f4m_142a81ba0

// @f4 0x142a81bc0
namespace f4m_142a81bc0 {
extern float DAT_145a66a64;
extern float DAT_145a66a68;

void FUN_142a81bc0()
{
    DAT_145a66a68 = DAT_145a66a64;
}
}   // namespace f4m_142a81bc0

// @f4 0x142a81be0
namespace f4m_142a81be0 {
extern float DAT_145a66a58;
extern float DAT_145a66a5c;

void FUN_142a81be0()
{
    DAT_145a66a5c = DAT_145a66a58;
}
}   // namespace f4m_142a81be0

// @f4 0x142a81c00
namespace f4m_142a81c00 {
extern float DAT_145a66a58;
extern float DAT_145a66a60;

void FUN_142a81c00()
{
    DAT_145a66a60 = DAT_145a66a58;
}
}   // namespace f4m_142a81c00

// @f4 0x142a81ce0
namespace f4m_142a81ce0 {
extern float DAT_145a66a6c;
extern float DAT_145a66a80;
extern float DAT_145a66a84;
extern float DAT_145a66a88;

// Fills three global settings from one at startup.
void FUN_142a81ce0()
{
    DAT_145a66a80 = DAT_145a66a6c;
    DAT_145a66a84 = DAT_145a66a6c;
    DAT_145a66a88 = DAT_145a66a6c;
}
}   // namespace f4m_142a81ce0

// @f4 0x142a81d10
namespace f4m_142a81d10 {
extern float DAT_14377c53c;
extern float DAT_145a66a70;
extern float DAT_145a66a74;
extern float DAT_145a66a78;

// Fills three global settings from one at startup.
void FUN_142a81d10()
{
    DAT_145a66a70 = DAT_14377c53c;
    DAT_145a66a74 = DAT_14377c53c;
    DAT_145a66a78 = DAT_14377c53c;
}
}   // namespace f4m_142a81d10

// @f4 0x142a81d40
namespace f4m_142a81d40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcb440();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a81d40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcb440);
}
}   // namespace f4m_142a81d40

// @f4 0x142a81d70
namespace f4m_142a81d70 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a81d70()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a81d70

// @f4 0x142a81d80
namespace f4m_142a81d80 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81d80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a81d80

// @f4 0x142a81dd0
namespace f4m_142a81dd0 {
void FUN_142936bcc(void* object);
extern char DAT_142bcb4a0;

void FUN_142a81dd0()
{
    FUN_142936bcc(&DAT_142bcb4a0);
}
}   // namespace f4m_142a81dd0

// @f4 0x142a81de0
namespace f4m_142a81de0 {
void FUN_142936bcc(void (*)());
void FUN_142bcb4b0();

void FUN_142a81de0()
{
    FUN_142936bcc(FUN_142bcb4b0);
}
}   // namespace f4m_142a81de0

// @f4 0x142a81df0
namespace f4m_142a81df0 {
extern unsigned char DAT_145a66a90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a81df0()
{
	FUN_1414a5bf0(DAT_145a66a90, 0);
}
}   // namespace f4m_142a81df0

// @f4 0x142a81e00
namespace f4m_142a81e00 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcb4c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a81e00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcb4c0);
}
}   // namespace f4m_142a81e00

// @f4 0x142a81e30
namespace f4m_142a81e30 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a81e30()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a81e30

// @f4 0x142a81e40
namespace f4m_142a81e40 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81e40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a81e40

// @f4 0x142a81e90
namespace f4m_142a81e90 {
void FUN_142936bcc(void (*)());
void FUN_142bcb520();

void FUN_142a81e90()
{
    FUN_142936bcc(FUN_142bcb520);
}
}   // namespace f4m_142a81e90

// @f4 0x142a81ea0
namespace f4m_142a81ea0 {
void FUN_142936bcc(void (*)());
void FUN_142bcb530();

void FUN_142a81ea0()
{
    FUN_142936bcc(FUN_142bcb530);
}
}   // namespace f4m_142a81ea0

// @f4 0x142a81eb0
namespace f4m_142a81eb0 {
void FUN_142936bcc(void (*)());
void FUN_142bcb540();

void FUN_142a81eb0()
{
    FUN_142936bcc(FUN_142bcb540);
}
}   // namespace f4m_142a81eb0

// @f4 0x142a81ec0
namespace f4m_142a81ec0 {
extern float DAT_145a66af0;
extern float DAT_145a66afc;

// Derives one global setting from another at startup.
void FUN_142a81ec0()
{
    DAT_145a66afc = DAT_145a66af0 * 15.0f;
}
}   // namespace f4m_142a81ec0

// @f4 0x142a81ee0
namespace f4m_142a81ee0 {
extern float DAT_14377c660;
extern float DAT_145a66af0;

void FUN_142a81ee0()
{
    DAT_145a66af0 = DAT_14377c660;
}
}   // namespace f4m_142a81ee0

// @f4 0x142a81f00
namespace f4m_142a81f00 {
extern unsigned char DAT_145a66ae8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a81f00()
{
	FUN_1414a5bf0(DAT_145a66ae8, 0);
}
}   // namespace f4m_142a81f00

// @f4 0x142a81f10
namespace f4m_142a81f10 {
extern float DAT_14377c694;
extern float DAT_145a66b04;

// Derives one global setting from another at startup.
void FUN_142a81f10()
{
    DAT_145a66b04 = 1.0f / DAT_14377c694;
}
}   // namespace f4m_142a81f10

// @f4 0x142a81f30
namespace f4m_142a81f30 {
extern float DAT_145a66afc;
extern float DAT_145a66b00;

void FUN_142a81f30()
{
    DAT_145a66b00 = DAT_145a66afc;
}
}   // namespace f4m_142a81f30

// @f4 0x142a81f50
namespace f4m_142a81f50 {
extern float DAT_145a66af0;
extern float DAT_145a66af4;

void FUN_142a81f50()
{
    DAT_145a66af4 = DAT_145a66af0;
}
}   // namespace f4m_142a81f50

// @f4 0x142a81f70
namespace f4m_142a81f70 {
extern float DAT_145a66af0;
extern float DAT_145a66af8;

void FUN_142a81f70()
{
    DAT_145a66af8 = DAT_145a66af0;
}
}   // namespace f4m_142a81f70

// @f4 0x142a81f90
namespace f4m_142a81f90 {
extern uint32_t DAT_145a66b0c;

void FUN_142a81f90()
{
    DAT_145a66b0c = 0;
}
}   // namespace f4m_142a81f90

// @f4 0x142a81fa0
namespace f4m_142a81fa0 {
extern float DAT_145a66b04;
extern float DAT_145a66b20;
extern float DAT_145a66b24;
extern float DAT_145a66b28;

// Fills three global settings from one at startup.
void FUN_142a81fa0()
{
    DAT_145a66b20 = DAT_145a66b04;
    DAT_145a66b24 = DAT_145a66b04;
    DAT_145a66b28 = DAT_145a66b04;
}
}   // namespace f4m_142a81fa0

// @f4 0x142a81fd0
namespace f4m_142a81fd0 {
extern float DAT_14377c694;
extern float DAT_145a66b10;
extern float DAT_145a66b14;
extern float DAT_145a66b18;

// Fills three global settings from one at startup.
void FUN_142a81fd0()
{
    DAT_145a66b10 = DAT_14377c694;
    DAT_145a66b14 = DAT_14377c694;
    DAT_145a66b18 = DAT_14377c694;
}
}   // namespace f4m_142a81fd0
