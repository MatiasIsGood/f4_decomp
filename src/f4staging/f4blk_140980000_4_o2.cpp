// src/f4staging/f4blk_140980000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409840b0
namespace f4m_1409840b0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409b1910();
extern void DAT_1409b18a0();
extern void DAT_1409b1830();
extern void DAT_14099d120();
extern void DAT_14099d0b0();
extern void DAT_14099d040();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409840b0()
{
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfc8] = DAT_1409b1910;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfe4] = DAT_1409b18a0;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cffc] = DAT_1409b1830;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfc8] = DAT_14099d120;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfe4] = DAT_14099d0b0;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cffc] = DAT_14099d040;
}
}   // namespace f4m_1409840b0

// @f4 0x140984180
namespace f4m_140984180 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409b1920();
extern void DAT_1409b18c0();
extern void DAT_1409b1850();
extern void DAT_14099d130();
extern void DAT_14099d0d0();
extern void DAT_14099d060();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984180()
{
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfb8] = DAT_1409b1920;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfdc] = DAT_1409b18c0;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cff4] = DAT_1409b1850;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfb8] = DAT_14099d130;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfdc] = DAT_14099d0d0;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cff4] = DAT_14099d060;
}
}   // namespace f4m_140984180

// @f4 0x140984250
namespace f4m_140984250 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409b1930();
extern void DAT_1409b18d0();
extern void DAT_1409b1860();
extern void DAT_14099d140();
extern void DAT_14099d0e0();
extern void DAT_14099d070();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984250()
{
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfc0] = DAT_1409b1930;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfc4] = DAT_1409b18d0;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cff8] = DAT_1409b1860;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfc0] = DAT_14099d140;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfc4] = DAT_14099d0e0;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cff8] = DAT_14099d070;
}
}   // namespace f4m_140984250

// @f4 0x140984320
namespace f4m_140984320 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b1940();
extern void DAT_1409b18e0();
extern void DAT_1409b1870();
extern void DAT_14099d150();
extern void DAT_14099d0f0();
extern void DAT_14099d080();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984320()
{
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfd0] = DAT_1409b1940;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfe8] = DAT_1409b18e0;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5d000] = DAT_1409b1870;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfd0] = DAT_14099d150;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfe8] = DAT_14099d0f0;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5d000] = DAT_14099d080;
}
}   // namespace f4m_140984320

// @f4 0x1409843f0
namespace f4m_1409843f0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409b1950();
extern void DAT_1409b18f0();
extern void DAT_1409b1880();
extern void FUN_14099d160();
extern void DAT_14099d100();
extern void DAT_14099d090();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409843f0()
{
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfb0] = DAT_1409b1950;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfe0] = DAT_1409b18f0;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfec] = DAT_1409b1880;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfb0] = FUN_14099d160;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfe0] = DAT_14099d100;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfec] = DAT_14099d090;
}
}   // namespace f4m_1409843f0

// @f4 0x1409844c0
namespace f4m_1409844c0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void FUN_1409b1960();
extern void DAT_1409b1900();
extern void DAT_1409b1890();
extern void FUN_14099d190();
extern void DAT_14099d110();
extern void DAT_14099d0a0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409844c0()
{
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfb4] = FUN_1409b1960;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cfbc] = DAT_1409b1900;
    DAT_145a5cf50[DAT_145a5cfcc][DAT_145a5cff0] = DAT_1409b1890;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfb4] = FUN_14099d190;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cfbc] = DAT_14099d110;
    DAT_145a5cf58[DAT_145a5cfcc][DAT_145a5cff0] = DAT_14099d0a0;
}
}   // namespace f4m_1409844c0

// @f4 0x140984590
namespace f4m_140984590 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfb8;  // a shape type index
extern uint32_t DAT_145a5cfdc;  // a shape type index
extern uint32_t DAT_145a5cff4;  // a shape type index

void FUN_14099d1d0();  // a pair handler
void FUN_14099d250();  // a pair handler
void FUN_14099d2c0();  // a pair handler
void FUN_1409b1990();  // a pair handler
void FUN_1409b19f0();  // a pair handler
void FUN_1409b1a60();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140984590()
{
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfb8] = FUN_1409b1990;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfdc] = FUN_1409b1a60;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cff4] = FUN_1409b19f0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfb8] = FUN_14099d1d0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfdc] = FUN_14099d2c0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cff4] = FUN_14099d250;
}
}   // namespace f4m_140984590

// @f4 0x140984670
namespace f4m_140984670 {
struct DispatchEntry;

extern const DispatchEntry*** DAT_145a5cf50;
extern const DispatchEntry*** DAT_145a5cf58;
extern uint32_t DAT_145a5cfb8;
extern uint32_t DAT_145a5cfc8;
extern uint32_t DAT_145a5cfe4;
extern uint32_t DAT_145a5cffc;

extern const DispatchEntry DAT_1409b1ab0;
extern const DispatchEntry DAT_1409b1a40;
extern const DispatchEntry DAT_1409b19d0;
extern const DispatchEntry DAT_14099d310;
extern const DispatchEntry DAT_14099d2a0;
extern const DispatchEntry DAT_14099d230;

void FUN_140984670()
{
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfc8] = &DAT_1409b1ab0;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfe4] = &DAT_1409b1a40;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cffc] = &DAT_1409b19d0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfc8] = &DAT_14099d310;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfe4] = &DAT_14099d2a0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cffc] = &DAT_14099d230;
}
}   // namespace f4m_140984670

// @f4 0x140984740
namespace f4m_140984740 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409b1ac0();
extern void DAT_1409b1a50();
extern void DAT_1409b19e0();
extern void DAT_14099d320();
extern void DAT_14099d2b0();
extern void DAT_14099d240();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984740()
{
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfcc] = DAT_1409b1ac0;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfd8] = DAT_1409b1a50;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfd4] = DAT_1409b19e0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfcc] = DAT_14099d320;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfd8] = DAT_14099d2b0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfd4] = DAT_14099d240;
}
}   // namespace f4m_140984740

// @f4 0x140984810
namespace f4m_140984810 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409b1ad0();
extern void DAT_1409b1a70();
extern void DAT_1409b1a00();
extern void DAT_14099d330();
extern void DAT_14099d2d0();
extern void DAT_14099d260();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984810()
{
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfc0] = DAT_1409b1ad0;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfc4] = DAT_1409b1a70;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cff8] = DAT_1409b1a00;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfc0] = DAT_14099d330;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfc4] = DAT_14099d2d0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cff8] = DAT_14099d260;
}
}   // namespace f4m_140984810

// @f4 0x1409848e0
namespace f4m_1409848e0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b1ae0();
extern void DAT_1409b1a80();
extern void DAT_1409b1a10();
extern void DAT_14099d340();
extern void DAT_14099d2e0();
extern void DAT_14099d270();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409848e0()
{
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfd0] = DAT_1409b1ae0;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfe8] = DAT_1409b1a80;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5d000] = DAT_1409b1a10;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfd0] = DAT_14099d340;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfe8] = DAT_14099d2e0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5d000] = DAT_14099d270;
}
}   // namespace f4m_1409848e0

// @f4 0x1409849b0
namespace f4m_1409849b0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void FUN_1409b1af0();
extern void DAT_1409b1a90();
extern void DAT_1409b1a20();
extern void FUN_14099d350();
extern void DAT_14099d2f0();
extern void DAT_14099d280();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409849b0()
{
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfb0] = FUN_1409b1af0;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfe0] = DAT_1409b1a90;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfec] = DAT_1409b1a20;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfb0] = FUN_14099d350;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfe0] = DAT_14099d2f0;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfec] = DAT_14099d280;
}
}   // namespace f4m_1409849b0

// @f4 0x140984a80
namespace f4m_140984a80 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void FUN_1409b1b20();
extern void DAT_1409b1aa0();
extern void DAT_1409b1a30();
extern void FUN_14099d390();
extern void DAT_14099d300();
extern void DAT_14099d290();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984a80()
{
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfb4] = FUN_1409b1b20;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cfbc] = DAT_1409b1aa0;
    DAT_145a5cf50[DAT_145a5cfb8][DAT_145a5cff0] = DAT_1409b1a30;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfb4] = FUN_14099d390;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cfbc] = DAT_14099d300;
    DAT_145a5cf58[DAT_145a5cfb8][DAT_145a5cff0] = DAT_14099d290;
}
}   // namespace f4m_140984a80

// @f4 0x140984b50
namespace f4m_140984b50 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfc0;  // a shape type index
extern uint32_t DAT_145a5cfc4;  // a shape type index
extern uint32_t DAT_145a5cff8;  // a shape type index

void FUN_14099d3f0();  // a pair handler
void FUN_14099d430();  // a pair handler
void FUN_14099d4a0();  // a pair handler
void FUN_1409b1b60();  // a pair handler
void FUN_1409b1ba0();  // a pair handler
void FUN_1409b1c10();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140984b50()
{
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfc0] = FUN_1409b1b60;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfc4] = FUN_1409b1c10;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cff8] = FUN_1409b1ba0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfc0] = FUN_14099d3f0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfc4] = FUN_14099d4a0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cff8] = FUN_14099d430;
}
}   // namespace f4m_140984b50

// @f4 0x140984c30
namespace f4m_140984c30 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409b1c50();
extern void DAT_1409b1be0();
extern void DAT_1409b1b70();
extern void DAT_14099d4e0();
extern void DAT_14099d470();
extern void DAT_14099d400();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984c30()
{
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfc8] = DAT_1409b1c50;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfe4] = DAT_1409b1be0;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cffc] = DAT_1409b1b70;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfc8] = DAT_14099d4e0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfe4] = DAT_14099d470;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cffc] = DAT_14099d400;
}
}   // namespace f4m_140984c30

// @f4 0x140984d00
namespace f4m_140984d00 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409b1c60();
extern void DAT_1409b1bf0();
extern void DAT_1409b1b80();
extern void DAT_14099d4f0();
extern void DAT_14099d480();
extern void DAT_14099d410();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984d00()
{
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfcc] = DAT_1409b1c60;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfd8] = DAT_1409b1bf0;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfd4] = DAT_1409b1b80;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfcc] = DAT_14099d4f0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfd8] = DAT_14099d480;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfd4] = DAT_14099d410;
}
}   // namespace f4m_140984d00

// @f4 0x140984dd0
namespace f4m_140984dd0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409b1c70();
extern void DAT_1409b1c00();
extern void DAT_1409b1b90();
extern void DAT_14099d500();
extern void DAT_14099d490();
extern void DAT_14099d420();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984dd0()
{
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfb8] = DAT_1409b1c70;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfdc] = DAT_1409b1c00;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cff4] = DAT_1409b1b90;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfb8] = DAT_14099d500;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfdc] = DAT_14099d490;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cff4] = DAT_14099d420;
}
}   // namespace f4m_140984dd0

// @f4 0x140984ea0
namespace f4m_140984ea0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b1c80();
extern void DAT_1409b1c20();
extern void DAT_1409b1bb0();
extern void DAT_14099d510();
extern void DAT_14099d4b0();
extern void DAT_14099d440();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984ea0()
{
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfd0] = DAT_1409b1c80;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfe8] = DAT_1409b1c20;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5d000] = DAT_1409b1bb0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfd0] = DAT_14099d510;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfe8] = DAT_14099d4b0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5d000] = DAT_14099d440;
}
}   // namespace f4m_140984ea0

// @f4 0x140984f70
namespace f4m_140984f70 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409b1c90();
extern void DAT_1409b1c30();
extern void DAT_1409b1bc0();
extern void FUN_14099d520();
extern void DAT_14099d4c0();
extern void DAT_14099d450();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140984f70()
{
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfb0] = DAT_1409b1c90;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfe0] = DAT_1409b1c30;
    DAT_145a5cf50[DAT_145a5cfc0][DAT_145a5cfec] = DAT_1409b1bc0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfb0] = FUN_14099d520;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfe0] = DAT_14099d4c0;
    DAT_145a5cf58[DAT_145a5cfc0][DAT_145a5cfec] = DAT_14099d450;
}
}   // namespace f4m_140984f70
