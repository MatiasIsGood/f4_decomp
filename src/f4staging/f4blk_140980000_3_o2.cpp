// src/f4staging/f4blk_140980000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140983030
namespace f4m_140983030 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409b07e0();
extern void FUN_1409b0440();
extern void FUN_1409aff70();
extern void DAT_14099c1b0();
extern void FUN_14099bed0();
extern void FUN_14099ba00();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983030()
{
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfb8] = DAT_1409b07e0;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfdc] = FUN_1409b0440;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cff4] = FUN_1409aff70;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfb8] = DAT_14099c1b0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfdc] = FUN_14099bed0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cff4] = FUN_14099ba00;
}
}   // namespace f4m_140983030

// @f4 0x140983100
namespace f4m_140983100 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409b07f0();
extern void FUN_1409b04f0();
extern void FUN_1409b0020();
extern void DAT_14099c1c0();
extern void FUN_14099bf80();
extern void FUN_14099bab0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983100()
{
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfc0] = DAT_1409b07f0;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfc4] = FUN_1409b04f0;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cff8] = FUN_1409b0020;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfc0] = DAT_14099c1c0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfc4] = FUN_14099bf80;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cff8] = FUN_14099bab0;
}
}   // namespace f4m_140983100

// @f4 0x1409831d0
namespace f4m_1409831d0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b0800();
extern void FUN_1409b05a0();
extern void FUN_1409b00d0();
extern void DAT_14099c1d0();
extern void FUN_14099c030();
extern void FUN_14099bb60();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409831d0()
{
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfd0] = DAT_1409b0800;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfe8] = FUN_1409b05a0;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5d000] = FUN_1409b00d0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfd0] = DAT_14099c1d0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfe8] = FUN_14099c030;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5d000] = FUN_14099bb60;
}
}   // namespace f4m_1409831d0

// @f4 0x1409832a0
namespace f4m_1409832a0 {
// FUN_1409832a0: registers the handler functions for one shape type in the two dispatch tables:
// against two other types, and against itself.

typedef void (*DispatchFunction)();

extern DispatchFunction** DAT_145a5cf50;
extern DispatchFunction** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfec;

void DAT_1409b0810();
void FUN_1409afd50();
void FUN_1409b0180();
void DAT_14099c1e0();
void FUN_14099b7e0();
void FUN_14099bc10();

void FUN_1409832a0()
{
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfb0] = DAT_1409b0810;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfe0] = FUN_1409afd50;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfec] = FUN_1409b0180;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfb0] = DAT_14099c1e0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfe0] = FUN_14099b7e0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfec] = FUN_14099bc10;
}
}   // namespace f4m_1409832a0

// @f4 0x140983380
namespace f4m_140983380 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409b0820();
extern void FUN_1409b0650();
extern void FUN_1409b0230();
extern void DAT_14099c1f0();
extern void FUN_14099c0e0();
extern void FUN_14099bcc0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983380()
{
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfb4] = DAT_1409b0820;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfbc] = FUN_1409b0650;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cff0] = FUN_1409b0230;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfb4] = DAT_14099c1f0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfbc] = FUN_14099c0e0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cff0] = FUN_14099bcc0;
}
}   // namespace f4m_140983380

// @f4 0x140983450
namespace f4m_140983450 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409b15d0();
extern void FUN_1409b0ef0();
extern void FUN_1409b09b0();
extern void DAT_14099ce00();
extern void FUN_14099c800();
extern void FUN_14099c2c0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983450()
{
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfc8] = DAT_1409b15d0;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfe4] = FUN_1409b0ef0;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cffc] = FUN_1409b09b0;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfc8] = DAT_14099ce00;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfe4] = FUN_14099c800;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cffc] = FUN_14099c2c0;
}
}   // namespace f4m_140983450

// @f4 0x140983520
namespace f4m_140983520 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409b15e0();
extern void FUN_1409b1010();
extern void FUN_1409b0a70();
extern void DAT_14099ce10();
extern void FUN_14099c920();
extern void FUN_14099c380();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983520()
{
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfcc] = DAT_1409b15e0;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfd8] = FUN_1409b1010;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfd4] = FUN_1409b0a70;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfcc] = DAT_14099ce10;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfd8] = FUN_14099c920;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfd4] = FUN_14099c380;
}
}   // namespace f4m_140983520

// @f4 0x1409835f0
namespace f4m_1409835f0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409b15f0();
extern void FUN_1409b1130();
extern void FUN_1409b0b30();
extern void DAT_14099ce20();
extern void FUN_14099ca40();
extern void FUN_14099c440();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409835f0()
{
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfb8] = DAT_1409b15f0;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfdc] = FUN_1409b1130;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cff4] = FUN_1409b0b30;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfb8] = DAT_14099ce20;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfdc] = FUN_14099ca40;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cff4] = FUN_14099c440;
}
}   // namespace f4m_1409835f0

// @f4 0x1409836c0
namespace f4m_1409836c0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409b1600();
extern void FUN_1409b1260();
extern void FUN_1409b0bf0();
extern void DAT_14099ce30();
extern void FUN_14099cb00();
extern void FUN_14099c500();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409836c0()
{
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfc0] = DAT_1409b1600;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfc4] = FUN_1409b1260;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cff8] = FUN_1409b0bf0;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfc0] = DAT_14099ce30;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfc4] = FUN_14099cb00;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cff8] = FUN_14099c500;
}
}   // namespace f4m_1409836c0

// @f4 0x140983790
namespace f4m_140983790 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b1610();
extern void FUN_1409b1380();
extern void FUN_1409b0cb0();
extern void DAT_14099ce40();
extern void FUN_14099cc20();
extern void FUN_14099c5c0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983790()
{
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfd0] = DAT_1409b1610;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfe8] = FUN_1409b1380;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5d000] = FUN_1409b0cb0;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfd0] = DAT_14099ce40;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfe8] = FUN_14099cc20;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5d000] = FUN_14099c5c0;
}
}   // namespace f4m_140983790

// @f4 0x140983860
namespace f4m_140983860 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409b1620();
extern void FUN_1409b14a0();
extern void FUN_1409b0d70();
extern void DAT_14099ce50();
extern void FUN_14099cd40();
extern void FUN_14099c680();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983860()
{
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfb0] = DAT_1409b1620;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfe0] = FUN_1409b14a0;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfec] = FUN_1409b0d70;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfb0] = DAT_14099ce50;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfe0] = FUN_14099cd40;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfec] = FUN_14099c680;
}
}   // namespace f4m_140983860

// @f4 0x140983930
namespace f4m_140983930 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfb4;  // a shape type index
extern uint32_t DAT_145a5cfbc;  // a shape type index
extern uint32_t DAT_145a5cff0;  // a shape type index

void FUN_14099c200();  // a pair handler
void FUN_14099c740();  // a pair handler
void FUN_14099ce60();  // a pair handler
void FUN_1409b0830();  // a pair handler
void FUN_1409b0e30();  // a pair handler
void FUN_1409b1630();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140983930()
{
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfb4] = FUN_1409b1630;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cfbc] = FUN_1409b0830;
    DAT_145a5cf50[DAT_145a5cfbc][DAT_145a5cff0] = FUN_1409b0e30;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfb4] = FUN_14099ce60;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cfbc] = FUN_14099c200;
    DAT_145a5cf58[DAT_145a5cfbc][DAT_145a5cff0] = FUN_14099c740;
}
}   // namespace f4m_140983930

// @f4 0x140983a10
namespace f4m_140983a10 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfc8;  // a shape type index
extern uint32_t DAT_145a5cfe4;  // a shape type index
extern uint32_t DAT_145a5cffc;  // a shape type index

void FUN_14099ce70();  // a pair handler
void FUN_14099cea0();  // a pair handler
void FUN_14099cf10();  // a pair handler
void FUN_1409b1640();  // a pair handler
void FUN_1409b1690();  // a pair handler
void FUN_1409b1700();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140983a10()
{
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfc8] = FUN_1409b1640;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfe4] = FUN_1409b1700;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cffc] = FUN_1409b1690;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfc8] = FUN_14099ce70;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfe4] = FUN_14099cf10;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cffc] = FUN_14099cea0;
}
}   // namespace f4m_140983a10

// @f4 0x140983af0
namespace f4m_140983af0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409b1770();
extern void DAT_1409b1710();
extern void DAT_1409b16a0();
extern void DAT_14099cf80();
extern void DAT_14099cf20();
extern void DAT_14099ceb0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983af0()
{
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfcc] = DAT_1409b1770;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfd8] = DAT_1409b1710;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfd4] = DAT_1409b16a0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfcc] = DAT_14099cf80;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfd8] = DAT_14099cf20;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfd4] = DAT_14099ceb0;
}
}   // namespace f4m_140983af0

// @f4 0x140983bc0
namespace f4m_140983bc0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409b1780();
extern void DAT_1409b1720();
extern void DAT_1409b16b0();
extern void DAT_14099cf90();
extern void DAT_14099cf30();
extern void DAT_14099cec0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983bc0()
{
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfb8] = DAT_1409b1780;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfdc] = DAT_1409b1720;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cff4] = DAT_1409b16b0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfb8] = DAT_14099cf90;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfdc] = DAT_14099cf30;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cff4] = DAT_14099cec0;
}
}   // namespace f4m_140983bc0

// @f4 0x140983c90
namespace f4m_140983c90 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409b1790();
extern void DAT_1409b1730();
extern void DAT_1409b16c0();
extern void DAT_14099cfa0();
extern void DAT_14099cf40();
extern void DAT_14099ced0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983c90()
{
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfc0] = DAT_1409b1790;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfc4] = DAT_1409b1730;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cff8] = DAT_1409b16c0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfc0] = DAT_14099cfa0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfc4] = DAT_14099cf40;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cff8] = DAT_14099ced0;
}
}   // namespace f4m_140983c90

// @f4 0x140983d60
namespace f4m_140983d60 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b17a0();
extern void DAT_1409b1740();
extern void DAT_1409b16d0();
extern void DAT_14099cfb0();
extern void DAT_14099cf50();
extern void DAT_14099cee0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983d60()
{
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfd0] = DAT_1409b17a0;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfe8] = DAT_1409b1740;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5d000] = DAT_1409b16d0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfd0] = DAT_14099cfb0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfe8] = DAT_14099cf50;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5d000] = DAT_14099cee0;
}
}   // namespace f4m_140983d60

// @f4 0x140983e30
namespace f4m_140983e30 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409b17b0();
extern void DAT_1409b1750();
extern void DAT_1409b16e0();
extern void FUN_14099cfc0();
extern void DAT_14099cf60();
extern void DAT_14099cef0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983e30()
{
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfb0] = DAT_1409b17b0;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfe0] = DAT_1409b1750;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfec] = DAT_1409b16e0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfb0] = FUN_14099cfc0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfe0] = DAT_14099cf60;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfec] = DAT_14099cef0;
}
}   // namespace f4m_140983e30

// @f4 0x140983f00
namespace f4m_140983f00 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void FUN_1409b17f0();
extern void DAT_1409b1760();
extern void DAT_1409b16f0();
extern void FUN_14099cff0();
extern void DAT_14099cf70();
extern void DAT_14099cf00();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140983f00()
{
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfb4] = FUN_1409b17f0;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cfbc] = DAT_1409b1760;
    DAT_145a5cf50[DAT_145a5cfc8][DAT_145a5cff0] = DAT_1409b16f0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfb4] = FUN_14099cff0;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cfbc] = DAT_14099cf70;
    DAT_145a5cf58[DAT_145a5cfc8][DAT_145a5cff0] = DAT_14099cf00;
}
}   // namespace f4m_140983f00

// @f4 0x140983fd0
namespace f4m_140983fd0 {
// Registers class dispatch entries on two per-index tables.  The three data symbols are vtable/record pointers
// stored at the slots named by the two size indices.
extern "C" {
extern uint32_t DAT_145a5cfcc;
extern uint32_t DAT_145a5cfd4;
extern uint32_t DAT_145a5cfd8;
extern void*** DAT_145a5cf50;
extern void*** DAT_145a5cf58;
extern char DAT_1409b1820;
extern char DAT_1409b1840;
extern char DAT_1409b18b0;
extern char DAT_14099d030;
extern char DAT_14099d050;
extern char DAT_14099d0c0;
}

void FUN_140983fd0()
{
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfcc] = &DAT_1409b1820;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfd8] = &DAT_1409b18b0;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfd4] = &DAT_1409b1840;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfcc] = &DAT_14099d030;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfd8] = &DAT_14099d0c0;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfd4] = &DAT_14099d050;
}
}   // namespace f4m_140983fd0
