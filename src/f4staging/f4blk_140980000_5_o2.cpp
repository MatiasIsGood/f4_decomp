// src/f4staging/f4blk_140980000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140985040
namespace f4m_140985040 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void FUN_1409b1ca0();
extern void DAT_1409b1c40();
extern void DAT_1409b1bd0();
extern void FUN_14099d550();
extern void DAT_14099d4d0();
extern void DAT_14099d460();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985040()
{
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfb4] = FUN_1409b1ca0;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfbc] = DAT_1409b1c40;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cff0] = DAT_1409b1bd0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfb4] = FUN_14099d550;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfbc] = DAT_14099d4d0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cff0] = DAT_14099d460;
}
}   // namespace f4m_140985040

// @f4 0x140985110
namespace f4m_140985110 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfd0;  // a shape type index
extern uint32_t DAT_145a5cfe8;  // a shape type index
extern uint32_t DAT_145a5d000;  // a shape type index

void FUN_14099d590();  // a pair handler
void FUN_14099d5e0();  // a pair handler
void FUN_14099d650();  // a pair handler
void FUN_1409b1cd0();  // a pair handler
void FUN_1409b1d20();  // a pair handler
void FUN_1409b1d90();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140985110()
{
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfd0] = FUN_1409b1cd0;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfe8] = FUN_1409b1d90;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5d000] = FUN_1409b1d20;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfd0] = FUN_14099d590;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfe8] = FUN_14099d650;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5d000] = FUN_14099d5e0;
}
}   // namespace f4m_140985110

// @f4 0x1409851f0
namespace f4m_1409851f0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409b1dc0();
extern void DAT_1409b1d50();
extern void DAT_1409b1ce0();
extern void DAT_14099d680();
extern void DAT_14099d610();
extern void DAT_14099d5a0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409851f0()
{
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfc8] = DAT_1409b1dc0;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfe4] = DAT_1409b1d50;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cffc] = DAT_1409b1ce0;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfc8] = DAT_14099d680;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfe4] = DAT_14099d610;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cffc] = DAT_14099d5a0;
}
}   // namespace f4m_1409851f0

// @f4 0x1409852c0
namespace f4m_1409852c0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409b1dd0();
extern void DAT_1409b1d60();
extern void DAT_1409b1cf0();
extern void DAT_14099d690();
extern void DAT_14099d620();
extern void DAT_14099d5b0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409852c0()
{
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfcc] = DAT_1409b1dd0;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfd8] = DAT_1409b1d60;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfd4] = DAT_1409b1cf0;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfcc] = DAT_14099d690;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfd8] = DAT_14099d620;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfd4] = DAT_14099d5b0;
}
}   // namespace f4m_1409852c0

// @f4 0x140985390
namespace f4m_140985390 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409b1de0();
extern void DAT_1409b1d70();
extern void DAT_1409b1d00();
extern void DAT_14099d6a0();
extern void DAT_14099d630();
extern void DAT_14099d5c0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985390()
{
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfb8] = DAT_1409b1de0;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfdc] = DAT_1409b1d70;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cff4] = DAT_1409b1d00;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfb8] = DAT_14099d6a0;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfdc] = DAT_14099d630;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cff4] = DAT_14099d5c0;
}
}   // namespace f4m_140985390

// @f4 0x140985460
namespace f4m_140985460 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409b1df0();
extern void DAT_1409b1d80();
extern void DAT_1409b1d10();
extern void DAT_14099d6b0();
extern void DAT_14099d640();
extern void DAT_14099d5d0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985460()
{
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfc0] = DAT_1409b1df0;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfc4] = DAT_1409b1d80;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cff8] = DAT_1409b1d10;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfc0] = DAT_14099d6b0;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfc4] = DAT_14099d640;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cff8] = DAT_14099d5d0;
}
}   // namespace f4m_140985460

// @f4 0x140985530
namespace f4m_140985530 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409b1e00();
extern void DAT_1409b1da0();
extern void DAT_1409b1d30();
extern void DAT_14099d6c0();
extern void DAT_14099d660();
extern void DAT_14099d5f0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985530()
{
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfb0] = DAT_1409b1e00;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfe0] = DAT_1409b1da0;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfec] = DAT_1409b1d30;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfb0] = DAT_14099d6c0;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfe0] = DAT_14099d660;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfec] = DAT_14099d5f0;
}
}   // namespace f4m_140985530

// @f4 0x140985600
namespace f4m_140985600 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409b1e30();
extern void DAT_1409b1db0();
extern void DAT_1409b1d40();
extern void DAT_14099d700();
extern void DAT_14099d670();
extern void DAT_14099d600();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985600()
{
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfb4] = DAT_1409b1e30;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cfbc] = DAT_1409b1db0;
    DAT_145a5cf50[DAT_145a5cfd0][DAT_145a5cff0] = DAT_1409b1d40;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfb4] = DAT_14099d700;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cfbc] = DAT_14099d670;
    DAT_145a5cf58[DAT_145a5cfd0][DAT_145a5cff0] = DAT_14099d600;
}
}   // namespace f4m_140985600

// @f4 0x1409856d0
namespace f4m_1409856d0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfb0;  // a shape type index
extern uint32_t DAT_145a5cfe0;  // a shape type index
extern uint32_t DAT_145a5cfec;  // a shape type index

void FUN_14099d750();  // a pair handler
void FUN_14099d7b0();  // a pair handler
void FUN_14099d820();  // a pair handler
void FUN_1409b1e70();  // a pair handler
void FUN_1409b1ed0();  // a pair handler
void FUN_1409b1f40();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_1409856d0()
{
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfb0] = FUN_1409b1e70;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfe0] = FUN_1409b1f40;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfec] = FUN_1409b1ed0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfb0] = FUN_14099d750;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfe0] = FUN_14099d820;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfec] = FUN_14099d7b0;
}
}   // namespace f4m_1409856d0

// @f4 0x1409857b0
namespace f4m_1409857b0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409b1f60();
extern void DAT_1409b1ef0();
extern void DAT_1409b1e80();
extern void FUN_14099d840();
extern void DAT_14099d7d0();
extern void DAT_14099d760();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409857b0()
{
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfc8] = DAT_1409b1f60;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfe4] = DAT_1409b1ef0;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cffc] = DAT_1409b1e80;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfc8] = FUN_14099d840;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfe4] = DAT_14099d7d0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cffc] = DAT_14099d760;
}
}   // namespace f4m_1409857b0

// @f4 0x140985880
namespace f4m_140985880 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409b1fa0();
extern void DAT_1409b1f00();
extern void DAT_1409b1e90();
extern void FUN_14099d870();
extern void DAT_14099d7e0();
extern void DAT_14099d770();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985880()
{
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfcc] = DAT_1409b1fa0;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfd8] = DAT_1409b1f00;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfd4] = DAT_1409b1e90;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfcc] = FUN_14099d870;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfd8] = DAT_14099d7e0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfd4] = DAT_14099d770;
}
}   // namespace f4m_140985880

// @f4 0x140985950
namespace f4m_140985950 {
// A callback slot in a dispatch table.
typedef void (*Handler)();

// Two dispatch tables, each indexed by category and then by event.
extern Handler** DAT_145a5cf50;
extern Handler** DAT_145a5cf58;
extern uint32_t DAT_145a5cfb0;
extern uint32_t DAT_145a5cfb8;
extern uint32_t DAT_145a5cfdc;
extern uint32_t DAT_145a5cff4;

void FUN_1409b1fb0();
void DAT_1409b1f10();
void DAT_1409b1ea0();
void FUN_14099d8a0();
void DAT_14099d7f0();
void DAT_14099d780();

// Registers the three event handlers of this category in both dispatch tables.
void FUN_140985950()
{
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfb8] = FUN_1409b1fb0;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfdc] = DAT_1409b1f10;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cff4] = DAT_1409b1ea0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfb8] = FUN_14099d8a0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfdc] = DAT_14099d7f0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cff4] = DAT_14099d780;
}
}   // namespace f4m_140985950

// @f4 0x140985a20
namespace f4m_140985a20 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409b1ff0();
extern void DAT_1409b1f20();
extern void DAT_1409b1eb0();
extern void FUN_14099d8e0();
extern void DAT_14099d800();
extern void DAT_14099d790();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985a20()
{
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfc0] = DAT_1409b1ff0;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfc4] = DAT_1409b1f20;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cff8] = DAT_1409b1eb0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfc0] = FUN_14099d8e0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfc4] = DAT_14099d800;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cff8] = DAT_14099d790;
}
}   // namespace f4m_140985a20

// @f4 0x140985af0
namespace f4m_140985af0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b2000();
extern void DAT_1409b1f30();
extern void DAT_1409b1ec0();
extern void DAT_14099d910();
extern void DAT_14099d810();
extern void DAT_14099d7a0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985af0()
{
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfd0] = DAT_1409b2000;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfe8] = DAT_1409b1f30;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5d000] = DAT_1409b1ec0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfd0] = DAT_14099d910;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfe8] = DAT_14099d810;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5d000] = DAT_14099d7a0;
}
}   // namespace f4m_140985af0

// @f4 0x140985bc0
namespace f4m_140985bc0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409b2030();
extern void DAT_1409b1f50();
extern void DAT_1409b1ee0();
extern void DAT_14099d950();
extern void DAT_14099d830();
extern void DAT_14099d7c0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985bc0()
{
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfb4] = DAT_1409b2030;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cfbc] = DAT_1409b1f50;
    DAT_145a5cf50[DAT_145a5cfb0][DAT_145a5cff0] = DAT_1409b1ee0;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfb4] = DAT_14099d950;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cfbc] = DAT_14099d830;
    DAT_145a5cf58[DAT_145a5cfb0][DAT_145a5cff0] = DAT_14099d7c0;
}
}   // namespace f4m_140985bc0

// @f4 0x140985c90
namespace f4m_140985c90 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfb4;  // a shape type index
extern uint32_t DAT_145a5cfbc;  // a shape type index
extern uint32_t DAT_145a5cff0;  // a shape type index

void FUN_14099d9a0();  // a pair handler
void FUN_14099da60();  // a pair handler
void FUN_14099dad0();  // a pair handler
void FUN_1409b2080();  // a pair handler
void FUN_1409b2130();  // a pair handler
void FUN_1409b21a0();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140985c90()
{
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfb4] = FUN_1409b2080;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfbc] = FUN_1409b21a0;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cff0] = FUN_1409b2130;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfb4] = FUN_14099d9a0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfbc] = FUN_14099dad0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cff0] = FUN_14099da60;
}
}   // namespace f4m_140985c90

// @f4 0x140985d70
namespace f4m_140985d70 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void FUN_1409b21b0();
extern void DAT_1409b2140();
extern void DAT_1409b20d0();
extern void FUN_14099dae0();
extern void DAT_14099da70();
extern void DAT_14099da00();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985d70()
{
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfc8] = FUN_1409b21b0;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfe4] = DAT_1409b2140;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cffc] = DAT_1409b20d0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfc8] = FUN_14099dae0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfe4] = DAT_14099da70;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cffc] = DAT_14099da00;
}
}   // namespace f4m_140985d70

// @f4 0x140985e40
namespace f4m_140985e40 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void FUN_1409b21f0();
extern void DAT_1409b2150();
extern void DAT_1409b20e0();
extern void FUN_14099db20();
extern void DAT_14099da80();
extern void DAT_14099da10();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985e40()
{
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfcc] = FUN_1409b21f0;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfd8] = DAT_1409b2150;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfd4] = DAT_1409b20e0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfcc] = FUN_14099db20;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfd8] = DAT_14099da80;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfd4] = DAT_14099da10;
}
}   // namespace f4m_140985e40

// @f4 0x140985f10
namespace f4m_140985f10 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void FUN_1409b2220();
extern void DAT_1409b2160();
extern void DAT_1409b20f0();
extern void FUN_14099db60();
extern void DAT_14099da90();
extern void DAT_14099da20();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985f10()
{
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfb8] = FUN_1409b2220;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfdc] = DAT_1409b2160;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cff4] = DAT_1409b20f0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfb8] = FUN_14099db60;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfdc] = DAT_14099da90;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cff4] = DAT_14099da20;
}
}   // namespace f4m_140985f10

// @f4 0x140985fe0
namespace f4m_140985fe0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void FUN_1409b2260();
extern void DAT_1409b2170();
extern void DAT_1409b2100();
extern void FUN_14099dbc0();
extern void DAT_14099daa0();
extern void DAT_14099da30();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140985fe0()
{
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfc0] = FUN_1409b2260;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfc4] = DAT_1409b2170;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cff8] = DAT_1409b2100;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfc0] = FUN_14099dbc0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfc4] = DAT_14099daa0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cff8] = DAT_14099da30;
}
}   // namespace f4m_140985fe0
