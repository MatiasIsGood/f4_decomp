// src/f4staging/f4blk_140980000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409820a0
namespace f4m_1409820a0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409ae2d0();
extern void FUN_1409adf00();
extern void FUN_1409ad960();
extern void DAT_140999d60();
extern void FUN_140999a50();
extern void FUN_1409994b0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409820a0()
{
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfd0] = DAT_1409ae2d0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfe8] = FUN_1409adf00;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5d000] = FUN_1409ad960;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfd0] = DAT_140999d60;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfe8] = FUN_140999a50;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5d000] = FUN_1409994b0;
}
}   // namespace f4m_1409820a0

// @f4 0x140982170
namespace f4m_140982170 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409ae2e0();
extern void FUN_1409adff0();
extern void FUN_1409ada50();
extern void DAT_140999d70();
extern void FUN_140999b40();
extern void FUN_1409995a0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982170()
{
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfb0] = DAT_1409ae2e0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfe0] = FUN_1409adff0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfec] = FUN_1409ada50;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfb0] = DAT_140999d70;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfe0] = FUN_140999b40;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfec] = FUN_1409995a0;
}
}   // namespace f4m_140982170

// @f4 0x140982240
namespace f4m_140982240 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409ae2f0();
extern void FUN_1409ae0e0();
extern void FUN_1409adb40();
extern void DAT_140999d80();
extern void FUN_140999c30();
extern void FUN_140999690();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982240()
{
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfb4] = DAT_1409ae2f0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cfbc] = FUN_1409ae0e0;
    DAT_145a5cf50[DAT_145a5cfdc][DAT_145a5cff0] = FUN_1409adb40;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfb4] = DAT_140999d80;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cfbc] = FUN_140999c30;
    DAT_145a5cf58[DAT_145a5cfdc][DAT_145a5cff0] = FUN_140999690;
}
}   // namespace f4m_140982240

// @f4 0x140982310
namespace f4m_140982310 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409af030();
extern void FUN_1409aea90();
extern void FUN_1409ae3f0();
extern void DAT_14099aac0();
extern void FUN_14099a520();
extern void FUN_140999e80();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982310()
{
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfc8] = DAT_1409af030;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfe4] = FUN_1409aea90;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cffc] = FUN_1409ae3f0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfc8] = DAT_14099aac0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfe4] = FUN_14099a520;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cffc] = FUN_140999e80;
}
}   // namespace f4m_140982310

// @f4 0x1409823e0
namespace f4m_1409823e0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409af040();
extern void FUN_1409aeb80();
extern void FUN_1409ae4e0();
extern void DAT_14099aad0();
extern void FUN_14099a610();
extern void FUN_140999f70();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409823e0()
{
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfcc] = DAT_1409af040;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfd8] = FUN_1409aeb80;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfd4] = FUN_1409ae4e0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfcc] = DAT_14099aad0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfd8] = FUN_14099a610;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfd4] = FUN_140999f70;
}
}   // namespace f4m_1409823e0

// @f4 0x1409824b0
namespace f4m_1409824b0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409af050();
extern void FUN_1409aec70();
extern void FUN_1409ae5e0();
extern void DAT_14099aae0();
extern void FUN_14099a700();
extern void FUN_14099a070();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409824b0()
{
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfb8] = DAT_1409af050;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfdc] = FUN_1409aec70;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cff4] = FUN_1409ae5e0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfb8] = DAT_14099aae0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfdc] = FUN_14099a700;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cff4] = FUN_14099a070;
}
}   // namespace f4m_1409824b0

// @f4 0x140982580
namespace f4m_140982580 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfc0;  // a shape type index
extern uint32_t DAT_145a5cfc4;  // a shape type index
extern uint32_t DAT_145a5cff8;  // a shape type index

void FUN_140999d90();  // a pair handler
void FUN_14099a160();  // a pair handler
void FUN_14099aaf0();  // a pair handler
void FUN_1409ae300();  // a pair handler
void FUN_1409ae6d0();  // a pair handler
void FUN_1409af060();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140982580()
{
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfc0] = FUN_1409af060;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfc4] = FUN_1409ae300;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cff8] = FUN_1409ae6d0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfc0] = FUN_14099aaf0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfc4] = FUN_140999d90;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cff8] = FUN_14099a160;
}
}   // namespace f4m_140982580

// @f4 0x140982660
namespace f4m_140982660 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409af070();
extern void FUN_1409aed60();
extern void FUN_1409ae7c0();
extern void DAT_14099ab00();
extern void FUN_14099a7f0();
extern void FUN_14099a250();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982660()
{
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfd0] = DAT_1409af070;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfe8] = FUN_1409aed60;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5d000] = FUN_1409ae7c0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfd0] = DAT_14099ab00;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfe8] = FUN_14099a7f0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5d000] = FUN_14099a250;
}
}   // namespace f4m_140982660

// @f4 0x140982730
namespace f4m_140982730 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409af080();
extern void FUN_1409aee50();
extern void FUN_1409ae8b0();
extern void DAT_14099ab10();
extern void FUN_14099a8e0();
extern void FUN_14099a340();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982730()
{
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfb0] = DAT_1409af080;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfe0] = FUN_1409aee50;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfec] = FUN_1409ae8b0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfb0] = DAT_14099ab10;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfe0] = FUN_14099a8e0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfec] = FUN_14099a340;
}
}   // namespace f4m_140982730

// @f4 0x140982800
namespace f4m_140982800 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409af090();
extern void FUN_1409aef40();
extern void FUN_1409ae9a0();
extern void DAT_14099ab20();
extern void FUN_14099a9d0();
extern void FUN_14099a430();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982800()
{
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfb4] = DAT_1409af090;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cfbc] = FUN_1409aef40;
    DAT_145a5cf50[DAT_145a5cfc4][DAT_145a5cff0] = FUN_1409ae9a0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfb4] = DAT_14099ab20;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cfbc] = FUN_14099a9d0;
    DAT_145a5cf58[DAT_145a5cfc4][DAT_145a5cff0] = FUN_14099a430;
}
}   // namespace f4m_140982800

// @f4 0x1409828d0
namespace f4m_1409828d0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409afce0();
extern void FUN_1409af7a0();
extern void FUN_1409af180();
extern void DAT_14099b770();
extern void FUN_14099b230();
extern void FUN_14099ac10();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409828d0()
{
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfc8] = DAT_1409afce0;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfe4] = FUN_1409af7a0;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cffc] = FUN_1409af180;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfc8] = DAT_14099b770;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfe4] = FUN_14099b230;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cffc] = FUN_14099ac10;
}
}   // namespace f4m_1409828d0

// @f4 0x1409829a0
namespace f4m_1409829a0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409afcf0();
extern void FUN_1409af880();
extern void FUN_1409af260();
extern void DAT_14099b780();
extern void FUN_14099b310();
extern void FUN_14099acf0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409829a0()
{
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfcc] = DAT_1409afcf0;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfd8] = FUN_1409af880;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfd4] = FUN_1409af260;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfcc] = DAT_14099b780;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfd8] = FUN_14099b310;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfd4] = FUN_14099acf0;
}
}   // namespace f4m_1409829a0

// @f4 0x140982a70
namespace f4m_140982a70 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409afd00();
extern void FUN_1409af960();
extern void FUN_1409af340();
extern void DAT_14099b790();
extern void FUN_14099b3f0();
extern void FUN_14099add0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982a70()
{
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfb8] = DAT_1409afd00;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfdc] = FUN_1409af960;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cff4] = FUN_1409af340;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfb8] = DAT_14099b790;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfdc] = FUN_14099b3f0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cff4] = FUN_14099add0;
}
}   // namespace f4m_140982a70

// @f4 0x140982b40
namespace f4m_140982b40 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409afd10();
extern void FUN_1409afa40();
extern void FUN_1409af420();
extern void DAT_14099b7a0();
extern void FUN_14099b4d0();
extern void FUN_14099aeb0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982b40()
{
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfc0] = DAT_1409afd10;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfc4] = FUN_1409afa40;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cff8] = FUN_1409af420;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfc0] = DAT_14099b7a0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfc4] = FUN_14099b4d0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cff8] = FUN_14099aeb0;
}
}   // namespace f4m_140982b40

// @f4 0x140982c10
namespace f4m_140982c10 {
extern void*** DAT_145a5cf50;
extern void*** DAT_145a5cf58;
extern uint32_t DAT_145a5cfe8;
extern uint32_t DAT_145a5cfd0;
extern uint32_t DAT_145a5d000;

extern char DAT_1409afd20;
extern char DAT_14099b7b0;
void FUN_1409af0a0();
void FUN_1409af500();
void FUN_14099ab30();
void FUN_14099af90();

void FUN_140982c10()
{
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfd0] = &DAT_1409afd20;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfe8] = (void*)FUN_1409af0a0;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5d000] = (void*)FUN_1409af500;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfd0] = &DAT_14099b7b0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfe8] = (void*)FUN_14099ab30;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5d000] = (void*)FUN_14099af90;
}
}   // namespace f4m_140982c10

// @f4 0x140982cf0
namespace f4m_140982cf0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409afd30();
extern void FUN_1409afb20();
extern void FUN_1409af5e0();
extern void DAT_14099b7c0();
extern void FUN_14099b5b0();
extern void FUN_14099b070();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982cf0()
{
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfb0] = DAT_1409afd30;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfe0] = FUN_1409afb20;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfec] = FUN_1409af5e0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfb0] = DAT_14099b7c0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfe0] = FUN_14099b5b0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfec] = FUN_14099b070;
}
}   // namespace f4m_140982cf0

// @f4 0x140982dc0
namespace f4m_140982dc0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409afd40();
extern void FUN_1409afc00();
extern void FUN_1409af6c0();
extern void DAT_14099b7d0();
extern void FUN_14099b690();
extern void FUN_14099b150();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982dc0()
{
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfb4] = DAT_1409afd40;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cfbc] = FUN_1409afc00;
    DAT_145a5cf50[DAT_145a5cfe8][DAT_145a5cff0] = FUN_1409af6c0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfb4] = DAT_14099b7d0;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cfbc] = FUN_14099b690;
    DAT_145a5cf58[DAT_145a5cfe8][DAT_145a5cff0] = FUN_14099b150;
}
}   // namespace f4m_140982dc0

// @f4 0x140982e90
namespace f4m_140982e90 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409b07c0();
extern void FUN_1409b02e0();
extern void FUN_1409afe00();
extern void DAT_14099c190();
extern void FUN_14099bd70();
extern void FUN_14099b890();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982e90()
{
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfc8] = DAT_1409b07c0;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfe4] = FUN_1409b02e0;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cffc] = FUN_1409afe00;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfc8] = DAT_14099c190;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfe4] = FUN_14099bd70;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cffc] = FUN_14099b890;
}
}   // namespace f4m_140982e90

// @f4 0x140982f60
namespace f4m_140982f60 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409b07d0();
extern void FUN_1409b0390();
extern void FUN_1409afeb0();
extern void DAT_14099c1a0();
extern void FUN_14099be20();
extern void FUN_14099b940();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140982f60()
{
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfcc] = DAT_1409b07d0;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfd8] = FUN_1409b0390;
    DAT_145a5cf50[DAT_145a5cfe0][DAT_145a5cfd4] = FUN_1409afeb0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfcc] = DAT_14099c1a0;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfd8] = FUN_14099be20;
    DAT_145a5cf58[DAT_145a5cfe0][DAT_145a5cfd4] = FUN_14099b940;
}
}   // namespace f4m_140982f60
