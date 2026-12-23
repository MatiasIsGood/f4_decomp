// src/f4staging/f4blk_140980000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140981020
namespace f4m_140981020 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff0;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409ab930();
extern void FUN_1409ab720();
extern void FUN_1409ab1e0();
extern void DAT_1409974b0();
extern void FUN_1409972a0();
extern void FUN_140996d60();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981020()
{
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfb0] = DAT_1409ab930;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfe0] = FUN_1409ab720;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfec] = FUN_1409ab1e0;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfb0] = DAT_1409974b0;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfe0] = FUN_1409972a0;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfec] = FUN_140996d60;
}
}   // namespace f4m_140981020

// @f4 0x1409810f0
namespace f4m_1409810f0 {
// Registers this shape type's pair handlers in both dispatch tables: against the two other registered types and
// against itself.

typedef void (*PairHandler1409810f0)();

extern PairHandler1409810f0** DAT_145a5cf50;
extern PairHandler1409810f0** DAT_145a5cf58;
extern uint32_t DAT_145a5cff0;
extern uint32_t DAT_145a5cfb4;
extern uint32_t DAT_145a5cfbc;

void DAT_1409ab940();
void FUN_1409ab800();
void FUN_1409aac90();
void DAT_1409974c0();
void FUN_140997380();
void FUN_140996810();

void FUN_1409810f0()
{
	DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfb4] = DAT_1409ab940;
	DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfbc] = FUN_1409ab800;
	DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cff0] = FUN_1409aac90;
	DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfb4] = DAT_1409974c0;
	DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfbc] = FUN_140997380;
	DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cff0] = FUN_140996810;
}
}   // namespace f4m_1409810f0

// @f4 0x1409811d0
namespace f4m_1409811d0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfc8;  // a shape type index
extern uint32_t DAT_145a5cfe4;  // a shape type index
extern uint32_t DAT_145a5cffc;  // a shape type index

void FUN_1409974d0();  // a pair handler
void FUN_1409975a0();  // a pair handler
void FUN_140998040();  // a pair handler
void FUN_1409ab950();  // a pair handler
void FUN_1409aba20();  // a pair handler
void FUN_1409ac4c0();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_1409811d0()
{
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfc8] = FUN_1409ac4c0;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfe4] = FUN_1409ab950;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cffc] = FUN_1409aba20;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfc8] = FUN_140998040;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfe4] = FUN_1409974d0;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cffc] = FUN_1409975a0;
}
}   // namespace f4m_1409811d0

// @f4 0x1409812b0
namespace f4m_1409812b0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409ac4d0();
extern void FUN_1409abfe0();
extern void FUN_1409abaf0();
extern void DAT_140998050();
extern void FUN_140997b60();
extern void FUN_140997670();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409812b0()
{
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfcc] = DAT_1409ac4d0;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfd8] = FUN_1409abfe0;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfd4] = FUN_1409abaf0;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfcc] = DAT_140998050;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfd8] = FUN_140997b60;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfd4] = FUN_140997670;
}
}   // namespace f4m_1409812b0

// @f4 0x140981380
namespace f4m_140981380 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409ac4e0();
extern void FUN_1409ac0b0();
extern void FUN_1409abbd0();
extern void DAT_140998060();
extern void FUN_140997c30();
extern void FUN_140997750();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981380()
{
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfb8] = DAT_1409ac4e0;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfdc] = FUN_1409ac0b0;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cff4] = FUN_1409abbd0;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfb8] = DAT_140998060;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfdc] = FUN_140997c30;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cff4] = FUN_140997750;
}
}   // namespace f4m_140981380

// @f4 0x140981450
namespace f4m_140981450 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409ac4f0();
extern void FUN_1409ac180();
extern void FUN_1409abca0();
extern void DAT_140998070();
extern void FUN_140997d00();
extern void FUN_140997820();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981450()
{
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfc0] = DAT_1409ac4f0;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfc4] = FUN_1409ac180;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cff8] = FUN_1409abca0;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfc0] = DAT_140998070;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfc4] = FUN_140997d00;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cff8] = FUN_140997820;
}
}   // namespace f4m_140981450

// @f4 0x140981520
namespace f4m_140981520 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409ac500();
extern void FUN_1409ac250();
extern void FUN_1409abd70();
extern void DAT_140998080();
extern void FUN_140997dd0();
extern void FUN_1409978f0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981520()
{
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfd0] = DAT_1409ac500;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfe8] = FUN_1409ac250;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5d000] = FUN_1409abd70;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfd0] = DAT_140998080;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfe8] = FUN_140997dd0;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5d000] = FUN_1409978f0;
}
}   // namespace f4m_140981520

// @f4 0x1409815f0
namespace f4m_1409815f0 {
// Installs six function pointers into two dispatch tables. // src: reasoned name

extern "C" {
    extern void*** DAT_145a5cf50;
    extern void*** DAT_145a5cf58;
    extern unsigned int DAT_145a5cfe4;
    extern unsigned int DAT_145a5cfb0;
    extern unsigned int DAT_145a5cfe0;
    extern unsigned int DAT_145a5cfec;
    extern char DAT_1409ac510[];
    extern char FUN_1409ac320[];
    extern char FUN_1409abe40[];
    extern char DAT_140998090[];
    extern char FUN_140997ea0[];
    extern char FUN_1409979c0[];
}

void InstallHandlers()
{
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfb0] = DAT_1409ac510;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfe0] = FUN_1409ac320;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfec] = FUN_1409abe40;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfb0] = DAT_140998090;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfe0] = FUN_140997ea0;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfec] = FUN_1409979c0;
}
}   // namespace f4m_1409815f0

// @f4 0x1409816c0
namespace f4m_1409816c0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409ac520();
extern void FUN_1409ac3f0();
extern void FUN_1409abf10();
extern void DAT_1409980a0();
extern void FUN_140997f70();
extern void FUN_140997a90();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409816c0()
{
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfb4] = DAT_1409ac520;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cfbc] = FUN_1409ac3f0;
    DAT_145a5cf50[DAT_145a5cfe4][DAT_145a5cff0] = FUN_1409abf10;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfb4] = DAT_1409980a0;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cfbc] = FUN_140997f70;
    DAT_145a5cf58[DAT_145a5cfe4][DAT_145a5cff0] = FUN_140997a90;
}
}   // namespace f4m_1409816c0

// @f4 0x140981790
namespace f4m_140981790 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409ad410();
extern void FUN_1409acdb0();
extern void FUN_1409ac640();
extern void DAT_140998f90();
extern void FUN_140998930();
extern void FUN_1409981c0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981790()
{
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfc8] = DAT_1409ad410;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfe4] = FUN_1409acdb0;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cffc] = FUN_1409ac640;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfc8] = DAT_140998f90;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfe4] = FUN_140998930;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cffc] = FUN_1409981c0;
}
}   // namespace f4m_140981790

// @f4 0x140981860
namespace f4m_140981860 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfcc;  // a shape type index
extern uint32_t DAT_145a5cfd4;  // a shape type index
extern uint32_t DAT_145a5cfd8;  // a shape type index

void FUN_1409980b0();  // a pair handler
void FUN_1409982d0();  // a pair handler
void FUN_140998fa0();  // a pair handler
void FUN_1409ac530();  // a pair handler
void FUN_1409ac750();  // a pair handler
void FUN_1409ad420();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140981860()
{
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfcc] = FUN_1409ad420;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfd8] = FUN_1409ac530;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfd4] = FUN_1409ac750;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfcc] = FUN_140998fa0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfd8] = FUN_1409980b0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfd4] = FUN_1409982d0;
}
}   // namespace f4m_140981860

// @f4 0x140981940
namespace f4m_140981940 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409ad430();
extern void FUN_1409acec0();
extern void FUN_1409ac860();
extern void DAT_140998fb0();
extern void FUN_140998a40();
extern void FUN_1409983e0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981940()
{
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfb8] = DAT_1409ad430;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfdc] = FUN_1409acec0;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cff4] = FUN_1409ac860;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfb8] = DAT_140998fb0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfdc] = FUN_140998a40;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cff4] = FUN_1409983e0;
}
}   // namespace f4m_140981940

// @f4 0x140981a10
namespace f4m_140981a10 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409ad440();
extern void FUN_1409acfd0();
extern void FUN_1409ac970();
extern void DAT_140998fc0();
extern void FUN_140998b50();
extern void FUN_1409984f0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981a10()
{
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfc0] = DAT_1409ad440;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfc4] = FUN_1409acfd0;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cff8] = FUN_1409ac970;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfc0] = DAT_140998fc0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfc4] = FUN_140998b50;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cff8] = FUN_1409984f0;
}
}   // namespace f4m_140981a10

// @f4 0x140981ae0
namespace f4m_140981ae0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409ad450();
extern void FUN_1409ad0e0();
extern void FUN_1409aca80();
extern void DAT_140998fd0();
extern void FUN_140998c60();
extern void FUN_140998600();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981ae0()
{
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfd0] = DAT_1409ad450;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfe8] = FUN_1409ad0e0;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5d000] = FUN_1409aca80;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfd0] = DAT_140998fd0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfe8] = FUN_140998c60;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5d000] = FUN_140998600;
}
}   // namespace f4m_140981ae0

// @f4 0x140981bb0
namespace f4m_140981bb0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409ad460();
extern void FUN_1409ad1f0();
extern void FUN_1409acb90();
extern void DAT_140998fe0();
extern void FUN_140998d70();
extern void FUN_140998710();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981bb0()
{
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfb0] = DAT_1409ad460;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfe0] = FUN_1409ad1f0;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfec] = FUN_1409acb90;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfb0] = DAT_140998fe0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfe0] = FUN_140998d70;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfec] = FUN_140998710;
}
}   // namespace f4m_140981bb0

// @f4 0x140981c80
namespace f4m_140981c80 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409ad470();
extern void FUN_1409ad300();
extern void FUN_1409acca0();
extern void DAT_140998ff0();
extern void FUN_140998e80();
extern void FUN_140998820();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981c80()
{
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfb4] = DAT_1409ad470;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cfbc] = FUN_1409ad300;
    DAT_145a5cf50[DAT_145a5cfd8][DAT_145a5cff0] = FUN_1409acca0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfb4] = DAT_140998ff0;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cfbc] = FUN_140998e80;
    DAT_145a5cf58[DAT_145a5cfd8][DAT_145a5cff0] = FUN_140998820;
}
}   // namespace f4m_140981c80

// @f4 0x140981d50
namespace f4m_140981d50 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409ae290();
extern void FUN_1409adc30();
extern void FUN_1409ad5a0();
extern void DAT_140999d20();
extern void FUN_140999780();
extern void FUN_1409990f0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981d50()
{
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfc8] = DAT_1409ae290;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfe4] = FUN_1409adc30;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cffc] = FUN_1409ad5a0;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfc8] = DAT_140999d20;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfe4] = FUN_140999780;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cffc] = FUN_1409990f0;
}
}   // namespace f4m_140981d50

// @f4 0x140981e20
namespace f4m_140981e20 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409ae2a0();
extern void FUN_1409add20();
extern void FUN_1409ad690();
extern void DAT_140999d30();
extern void FUN_140999870();
extern void FUN_1409991e0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981e20()
{
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfcc] = DAT_1409ae2a0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfd8] = FUN_1409add20;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfd4] = FUN_1409ad690;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfcc] = DAT_140999d30;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfd8] = FUN_140999870;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfd4] = FUN_1409991e0;
}
}   // namespace f4m_140981e20

// @f4 0x140981ef0
namespace f4m_140981ef0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfb8;  // a shape type index
extern uint32_t DAT_145a5cfdc;  // a shape type index
extern uint32_t DAT_145a5cff4;  // a shape type index

void FUN_140999000();  // a pair handler
void FUN_1409992d0();  // a pair handler
void FUN_140999d40();  // a pair handler
void FUN_1409ad480();  // a pair handler
void FUN_1409ad780();  // a pair handler
void FUN_1409ae2b0();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140981ef0()
{
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfb8] = FUN_1409ae2b0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfdc] = FUN_1409ad480;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cff4] = FUN_1409ad780;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfb8] = FUN_140999d40;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfdc] = FUN_140999000;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cff4] = FUN_1409992d0;
}
}   // namespace f4m_140981ef0

// @f4 0x140981fd0
namespace f4m_140981fd0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409ae2c0();
extern void FUN_1409ade10();
extern void FUN_1409ad870();
extern void DAT_140999d50();
extern void FUN_140999960();
extern void FUN_1409993c0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140981fd0()
{
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfc0] = DAT_1409ae2c0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfc4] = FUN_1409ade10;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cff8] = FUN_1409ad870;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfc0] = DAT_140999d50;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfc4] = FUN_140999960;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cff8] = FUN_1409993c0;
}
}   // namespace f4m_140981fd0
