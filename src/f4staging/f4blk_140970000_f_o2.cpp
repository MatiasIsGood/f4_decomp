// src/f4staging/f4blk_140970000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14097f020
namespace f4m_14097f020 {
struct CollisionInput;
struct CollisionOutput;
struct CollisionBody;

typedef void (*CollisionHandler)(const CollisionBody* first, const CollisionBody* second,
    const CollisionInput* input, CollisionOutput* output);

extern CollisionHandler** DAT_145a5cf50;
extern CollisionHandler** DAT_145a5cf58;
extern uint32_t DAT_145a5cfcc;
extern uint32_t DAT_145a5cfd4;
extern uint32_t DAT_145a5cfd8;

void DAT_1409a7170(const CollisionBody* first, const CollisionBody* second,
    const CollisionInput* input, CollisionOutput* output);
void FUN_1409a6980(const CollisionBody* first, const CollisionBody* second,
    const CollisionInput* input, CollisionOutput* output);
void FUN_1409a5f00(const CollisionBody* first, const CollisionBody* second,
    const CollisionInput* input, CollisionOutput* output);
void DAT_140992cf0(const CollisionBody* first, const CollisionBody* second,
    const CollisionInput* input, CollisionOutput* output);
void FUN_140992500(const CollisionBody* first, const CollisionBody* second,
    const CollisionInput* input, CollisionOutput* output);
void FUN_140991a80(const CollisionBody* first, const CollisionBody* second,
    const CollisionInput* input, CollisionOutput* output);

void FUN_14097f020()
{
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfcc] = DAT_1409a7170;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfd8] = FUN_1409a6980;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfd4] = FUN_1409a5f00;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfcc] = DAT_140992cf0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfd8] = FUN_140992500;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfd4] = FUN_140991a80;
}
}   // namespace f4m_14097f020

// @f4 0x14097f100
namespace f4m_14097f100 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd4;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409a7180();
extern void FUN_1409a6ad0();
extern void FUN_1409a61a0();
extern void DAT_140992d00();
extern void FUN_140992650();
extern void FUN_140991d20();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f100()
{
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfb8] = DAT_1409a7180;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfdc] = FUN_1409a6ad0;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cff4] = FUN_1409a61a0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfb8] = DAT_140992d00;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfdc] = FUN_140992650;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cff4] = FUN_140991d20;
}
}   // namespace f4m_14097f100

// @f4 0x14097f1d0
namespace f4m_14097f1d0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd4;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409a7190();
extern void FUN_1409a6c20();
extern void FUN_1409a62f0();
extern void DAT_140992d10();
extern void FUN_1409927a0();
extern void FUN_140991e70();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f1d0()
{
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfc0] = DAT_1409a7190;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfc4] = FUN_1409a6c20;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cff8] = FUN_1409a62f0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfc0] = DAT_140992d10;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfc4] = FUN_1409927a0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cff8] = FUN_140991e70;
}
}   // namespace f4m_14097f1d0

// @f4 0x14097f2a0
namespace f4m_14097f2a0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd4;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409a71a0();
extern void FUN_1409a6d70();
extern void FUN_1409a6440();
extern void DAT_140992d20();
extern void FUN_1409928f0();
extern void FUN_140991fc0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f2a0()
{
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfd0] = DAT_1409a71a0;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfe8] = FUN_1409a6d70;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5d000] = FUN_1409a6440;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfd0] = DAT_140992d20;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfe8] = FUN_1409928f0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5d000] = FUN_140991fc0;
}
}   // namespace f4m_14097f2a0

// @f4 0x14097f370
namespace f4m_14097f370 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd4;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409a71b0();
extern void FUN_1409a6ec0();
extern void FUN_1409a6590();
extern void DAT_140992d30();
extern void FUN_140992a40();
extern void FUN_140992110();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f370()
{
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfb0] = DAT_1409a71b0;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfe0] = FUN_1409a6ec0;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfec] = FUN_1409a6590;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfb0] = DAT_140992d30;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfe0] = FUN_140992a40;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfec] = FUN_140992110;
}
}   // namespace f4m_14097f370

// @f4 0x14097f440
namespace f4m_14097f440 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd4;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409a71c0();
extern void FUN_1409a7010();
extern void FUN_1409a66e0();
extern void DAT_140992d40();
extern void FUN_140992b90();
extern void FUN_140992260();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f440()
{
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfb4] = DAT_1409a71c0;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfbc] = FUN_1409a7010;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cff0] = FUN_1409a66e0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfb4] = DAT_140992d40;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfbc] = FUN_140992b90;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cff0] = FUN_140992260;
}
}   // namespace f4m_14097f440

// @f4 0x14097f510
namespace f4m_14097f510 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff4;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409a80c0();
extern void FUN_1409a7950();
extern void FUN_1409a72e0();
extern void DAT_140993c40();
extern void FUN_1409934d0();
extern void FUN_140992e60();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f510()
{
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfc8] = DAT_1409a80c0;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfe4] = FUN_1409a7950;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cffc] = FUN_1409a72e0;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfc8] = DAT_140993c40;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfe4] = FUN_1409934d0;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cffc] = FUN_140992e60;
}
}   // namespace f4m_14097f510

// @f4 0x14097f5e0
namespace f4m_14097f5e0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff4;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409a80d0();
extern void FUN_1409a7a60();
extern void FUN_1409a73f0();
extern void DAT_140993c50();
extern void FUN_1409935e0();
extern void FUN_140992f70();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f5e0()
{
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfcc] = DAT_1409a80d0;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfd8] = FUN_1409a7a60;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfd4] = FUN_1409a73f0;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfcc] = DAT_140993c50;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfd8] = FUN_1409935e0;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfd4] = FUN_140992f70;
}
}   // namespace f4m_14097f5e0

// @f4 0x14097f6b0
namespace f4m_14097f6b0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfb8;  // a shape type index
extern uint32_t DAT_145a5cfdc;  // a shape type index
extern uint32_t DAT_145a5cff4;  // a shape type index

void FUN_140992d50();  // a pair handler
void FUN_1409936f0();  // a pair handler
void FUN_140993c60();  // a pair handler
void FUN_1409a71d0();  // a pair handler
void FUN_1409a7b70();  // a pair handler
void FUN_1409a80e0();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_14097f6b0()
{
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfb8] = FUN_1409a80e0;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfdc] = FUN_1409a7b70;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cff4] = FUN_1409a71d0;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfb8] = FUN_140993c60;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfdc] = FUN_1409936f0;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cff4] = FUN_140992d50;
}
}   // namespace f4m_14097f6b0

// @f4 0x14097f790
namespace f4m_14097f790 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff4;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409a80f0();
extern void FUN_1409a7c80();
extern void FUN_1409a7510();
extern void DAT_140993c70();
extern void FUN_140993800();
extern void FUN_140993090();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f790()
{
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfc0] = DAT_1409a80f0;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfc4] = FUN_1409a7c80;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cff8] = FUN_1409a7510;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfc0] = DAT_140993c70;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfc4] = FUN_140993800;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cff8] = FUN_140993090;
}
}   // namespace f4m_14097f790

// @f4 0x14097f860
namespace f4m_14097f860 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff4;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409a8100();
extern void FUN_1409a7d90();
extern void FUN_1409a7620();
extern void DAT_140993c80();
extern void FUN_140993910();
extern void FUN_1409931a0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f860()
{
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfd0] = DAT_1409a8100;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfe8] = FUN_1409a7d90;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5d000] = FUN_1409a7620;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfd0] = DAT_140993c80;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfe8] = FUN_140993910;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5d000] = FUN_1409931a0;
}
}   // namespace f4m_14097f860

// @f4 0x14097f930
namespace f4m_14097f930 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff4;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409a8110();
extern void FUN_1409a7ea0();
extern void FUN_1409a7730();
extern void DAT_140993c90();
extern void FUN_140993a20();
extern void FUN_1409932b0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097f930()
{
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfb0] = DAT_1409a8110;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfe0] = FUN_1409a7ea0;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfec] = FUN_1409a7730;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfb0] = DAT_140993c90;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfe0] = FUN_140993a20;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfec] = FUN_1409932b0;
}
}   // namespace f4m_14097f930

// @f4 0x14097fa00
namespace f4m_14097fa00 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff4;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409a8120();
extern void FUN_1409a7fb0();
extern void FUN_1409a7840();
extern void DAT_140993ca0();
extern void FUN_140993b30();
extern void FUN_1409933c0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097fa00()
{
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfb4] = DAT_1409a8120;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cfbc] = FUN_1409a7fb0;
    DAT_145a5cf50[DAT_145a5cff4][DAT_145a5cff0] = FUN_1409a7840;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfb4] = DAT_140993ca0;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cfbc] = FUN_140993b30;
    DAT_145a5cf58[DAT_145a5cff4][DAT_145a5cff0] = FUN_1409933c0;
}
}   // namespace f4m_14097fa00

// @f4 0x14097fad0
namespace f4m_14097fad0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff8;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409a90f0();
extern void FUN_1409a8910();
extern void FUN_1409a8250();
extern void DAT_140994c70();
extern void FUN_140994490();
extern void FUN_140993dd0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097fad0()
{
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfc8] = DAT_1409a90f0;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfe4] = FUN_1409a8910;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cffc] = FUN_1409a8250;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfc8] = DAT_140994c70;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfe4] = FUN_140994490;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cffc] = FUN_140993dd0;
}
}   // namespace f4m_14097fad0

// @f4 0x14097fba0
namespace f4m_14097fba0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff8;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409a9100();
extern void FUN_1409a8a30();
extern void FUN_1409a8370();
extern void DAT_140994c80();
extern void FUN_1409945b0();
extern void FUN_140993ef0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097fba0()
{
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfcc] = DAT_1409a9100;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfd8] = FUN_1409a8a30;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfd4] = FUN_1409a8370;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfcc] = DAT_140994c80;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfd8] = FUN_1409945b0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfd4] = FUN_140993ef0;
}
}   // namespace f4m_14097fba0

// @f4 0x14097fc70
namespace f4m_14097fc70 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff8;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409a9110();
extern void FUN_1409a8b50();
extern void FUN_1409a8490();
extern void DAT_140994c90();
extern void FUN_1409946d0();
extern void FUN_140994010();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097fc70()
{
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfb8] = DAT_1409a9110;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfdc] = FUN_1409a8b50;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cff4] = FUN_1409a8490;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfb8] = DAT_140994c90;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfdc] = FUN_1409946d0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cff4] = FUN_140994010;
}
}   // namespace f4m_14097fc70

// @f4 0x14097fd40
namespace f4m_14097fd40 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfc0;  // a shape type index
extern uint32_t DAT_145a5cfc4;  // a shape type index
extern uint32_t DAT_145a5cff8;  // a shape type index

void FUN_140993cb0();  // a pair handler
void FUN_1409947f0();  // a pair handler
void FUN_140994ca0();  // a pair handler
void FUN_1409a8130();  // a pair handler
void FUN_1409a8c70();  // a pair handler
void FUN_1409a9120();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_14097fd40()
{
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfc0] = FUN_1409a9120;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfc4] = FUN_1409a8c70;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cff8] = FUN_1409a8130;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfc0] = FUN_140994ca0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfc4] = FUN_1409947f0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cff8] = FUN_140993cb0;
}
}   // namespace f4m_14097fd40

// @f4 0x14097fe20
namespace f4m_14097fe20 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff8;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409a9130();
extern void FUN_1409a8d90();
extern void FUN_1409a85b0();
extern void DAT_140994cb0();
extern void FUN_140994910();
extern void FUN_140994130();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097fe20()
{
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfd0] = DAT_1409a9130;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfe8] = FUN_1409a8d90;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5d000] = FUN_1409a85b0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfd0] = DAT_140994cb0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfe8] = FUN_140994910;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5d000] = FUN_140994130;
}
}   // namespace f4m_14097fe20

// @f4 0x14097fef0
namespace f4m_14097fef0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff8;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409a9140();
extern void FUN_1409a8eb0();
extern void FUN_1409a86d0();
extern void DAT_140994cc0();
extern void FUN_140994a30();
extern void FUN_140994250();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097fef0()
{
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfb0] = DAT_1409a9140;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfe0] = FUN_1409a8eb0;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfec] = FUN_1409a86d0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfb0] = DAT_140994cc0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfe0] = FUN_140994a30;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfec] = FUN_140994250;
}
}   // namespace f4m_14097fef0

// @f4 0x14097ffc0
namespace f4m_14097ffc0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff8;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409a9150();
extern void FUN_1409a8fd0();
extern void FUN_1409a87f0();
extern void DAT_140994cd0();
extern void FUN_140994b50();
extern void FUN_140994370();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097ffc0()
{
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfb4] = DAT_1409a9150;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cfbc] = FUN_1409a8fd0;
    DAT_145a5cf50[DAT_145a5cff8][DAT_145a5cff0] = FUN_1409a87f0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfb4] = DAT_140994cd0;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cfbc] = FUN_140994b50;
    DAT_145a5cf58[DAT_145a5cff8][DAT_145a5cff0] = FUN_140994370;
}
}   // namespace f4m_14097ffc0
