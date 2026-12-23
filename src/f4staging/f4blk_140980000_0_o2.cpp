// src/f4staging/f4blk_140980000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140980090
namespace f4m_140980090 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5d000;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409a9f70();
extern void FUN_1409a9870();
extern void FUN_1409a9260();
extern void DAT_140995af0();
extern void FUN_1409953f0();
extern void FUN_140994de0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980090()
{
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfc8] = DAT_1409a9f70;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfe4] = FUN_1409a9870;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cffc] = FUN_1409a9260;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfc8] = DAT_140995af0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfe4] = FUN_1409953f0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cffc] = FUN_140994de0;
}
}   // namespace f4m_140980090

// @f4 0x140980160
namespace f4m_140980160 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5d000;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409a9f80();
extern void FUN_1409a9970();
extern void FUN_1409a9360();
extern void DAT_140995b00();
extern void FUN_1409954f0();
extern void FUN_140994ee0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980160()
{
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfcc] = DAT_1409a9f80;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfd8] = FUN_1409a9970;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfd4] = FUN_1409a9360;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfcc] = DAT_140995b00;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfd8] = FUN_1409954f0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfd4] = FUN_140994ee0;
}
}   // namespace f4m_140980160

// @f4 0x140980230
namespace f4m_140980230 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5d000;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409a9f90();
extern void FUN_1409a9a70();
extern void FUN_1409a9470();
extern void DAT_140995b10();
extern void FUN_1409955f0();
extern void FUN_140994ff0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980230()
{
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfb8] = DAT_1409a9f90;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfdc] = FUN_1409a9a70;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cff4] = FUN_1409a9470;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfb8] = DAT_140995b10;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfdc] = FUN_1409955f0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cff4] = FUN_140994ff0;
}
}   // namespace f4m_140980230

// @f4 0x140980300
namespace f4m_140980300 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5d000;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409a9fa0();
extern void FUN_1409a9b70();
extern void FUN_1409a9570();
extern void DAT_140995b20();
extern void FUN_1409956f0();
extern void FUN_1409950f0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980300()
{
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfc0] = DAT_1409a9fa0;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfc4] = FUN_1409a9b70;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cff8] = FUN_1409a9570;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfc0] = DAT_140995b20;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfc4] = FUN_1409956f0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cff8] = FUN_1409950f0;
}
}   // namespace f4m_140980300

// @f4 0x1409803d0
namespace f4m_1409803d0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfd0;  // a shape type index
extern uint32_t DAT_145a5cfe8;  // a shape type index
extern uint32_t DAT_145a5d000;  // a shape type index

void FUN_140994ce0();  // a pair handler
void FUN_1409957f0();  // a pair handler
void FUN_140995b30();  // a pair handler
void FUN_1409a9160();  // a pair handler
void FUN_1409a9c70();  // a pair handler
void FUN_1409a9fb0();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_1409803d0()
{
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfd0] = FUN_1409a9fb0;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfe8] = FUN_1409a9c70;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5d000] = FUN_1409a9160;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfd0] = FUN_140995b30;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfe8] = FUN_1409957f0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5d000] = FUN_140994ce0;
}
}   // namespace f4m_1409803d0

// @f4 0x1409804b0
namespace f4m_1409804b0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5d000;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409a9fc0();
extern void FUN_1409a9d70();
extern void FUN_1409a9670();
extern void DAT_140995b40();
extern void FUN_1409958f0();
extern void FUN_1409951f0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409804b0()
{
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfb0] = DAT_1409a9fc0;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfe0] = FUN_1409a9d70;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfec] = FUN_1409a9670;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfb0] = DAT_140995b40;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfe0] = FUN_1409958f0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfec] = FUN_1409951f0;
}
}   // namespace f4m_1409804b0

// @f4 0x140980580
namespace f4m_140980580 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5d000;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409a9fd0();
extern void FUN_1409a9e70();
extern void FUN_1409a9770();
extern void DAT_140995b50();
extern void FUN_1409959f0();
extern void FUN_1409952f0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980580()
{
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfb4] = DAT_1409a9fd0;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cfbc] = FUN_1409a9e70;
    DAT_145a5cf50[DAT_145a5d000][DAT_145a5cff0] = FUN_1409a9770;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfb4] = DAT_140995b50;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cfbc] = FUN_1409959f0;
    DAT_145a5cf58[DAT_145a5d000][DAT_145a5cff0] = FUN_1409952f0;
}
}   // namespace f4m_140980580

// @f4 0x140980650
namespace f4m_140980650 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfec;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409aac20();
extern void FUN_1409aa600();
extern void FUN_1409aa0c0();
extern void DAT_1409967a0();
extern void FUN_140996180();
extern void FUN_140995c40();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980650()
{
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfc8] = DAT_1409aac20;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfe4] = FUN_1409aa600;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cffc] = FUN_1409aa0c0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfc8] = DAT_1409967a0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfe4] = FUN_140996180;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cffc] = FUN_140995c40;
}
}   // namespace f4m_140980650

// @f4 0x140980720
namespace f4m_140980720 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfec;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409aac30();
extern void FUN_1409aa6e0();
extern void FUN_1409aa1a0();
extern void DAT_1409967b0();
extern void FUN_140996260();
extern void FUN_140995d20();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980720()
{
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfcc] = DAT_1409aac30;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfd8] = FUN_1409aa6e0;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfd4] = FUN_1409aa1a0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfcc] = DAT_1409967b0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfd8] = FUN_140996260;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfd4] = FUN_140995d20;
}
}   // namespace f4m_140980720

// @f4 0x1409807f0
namespace f4m_1409807f0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfec;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409aac40();
extern void FUN_1409aa7c0();
extern void FUN_1409aa280();
extern void DAT_1409967c0();
extern void FUN_140996340();
extern void FUN_140995e00();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409807f0()
{
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfb8] = DAT_1409aac40;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfdc] = FUN_1409aa7c0;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cff4] = FUN_1409aa280;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfb8] = DAT_1409967c0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfdc] = FUN_140996340;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cff4] = FUN_140995e00;
}
}   // namespace f4m_1409807f0

// @f4 0x1409808c0
namespace f4m_1409808c0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfec;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409aac50();
extern void FUN_1409aa8a0();
extern void FUN_1409aa360();
extern void DAT_1409967d0();
extern void FUN_140996420();
extern void FUN_140995ee0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409808c0()
{
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfc0] = DAT_1409aac50;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfc4] = FUN_1409aa8a0;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cff8] = FUN_1409aa360;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfc0] = DAT_1409967d0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfc4] = FUN_140996420;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cff8] = FUN_140995ee0;
}
}   // namespace f4m_1409808c0

// @f4 0x140980990
namespace f4m_140980990 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfec;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409aac60();
extern void FUN_1409aa980();
extern void FUN_1409aa440();
extern void DAT_1409967e0();
extern void FUN_140996500();
extern void FUN_140995fc0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980990()
{
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfd0] = DAT_1409aac60;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfe8] = FUN_1409aa980;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5d000] = FUN_1409aa440;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfd0] = DAT_1409967e0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfe8] = FUN_140996500;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5d000] = FUN_140995fc0;
}
}   // namespace f4m_140980990

// @f4 0x140980a60
namespace f4m_140980a60 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfb0;  // a shape type index
extern uint32_t DAT_145a5cfe0;  // a shape type index
extern uint32_t DAT_145a5cfec;  // a shape type index

void FUN_140995b60();  // a pair handler
void FUN_1409965e0();  // a pair handler
void FUN_1409967f0();  // a pair handler
void FUN_1409a9fe0();  // a pair handler
void FUN_1409aaa60();  // a pair handler
void FUN_1409aac70();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_140980a60()
{
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfb0] = FUN_1409aac70;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfe0] = FUN_1409aaa60;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfec] = FUN_1409a9fe0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfb0] = FUN_1409967f0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfe0] = FUN_1409965e0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfec] = FUN_140995b60;
}
}   // namespace f4m_140980a60

// @f4 0x140980b40
namespace f4m_140980b40 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfec;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409aac80();
extern void FUN_1409aab40();
extern void FUN_1409aa520();
extern void DAT_140996800();
extern void FUN_1409966c0();
extern void FUN_1409960a0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980b40()
{
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfb4] = DAT_1409aac80;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cfbc] = FUN_1409aab40;
    DAT_145a5cf50[DAT_145a5cfec][DAT_145a5cff0] = FUN_1409aa520;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfb4] = DAT_140996800;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cfbc] = FUN_1409966c0;
    DAT_145a5cf58[DAT_145a5cfec][DAT_145a5cff0] = FUN_1409960a0;
}
}   // namespace f4m_140980b40

// @f4 0x140980c10
namespace f4m_140980c10 {
// CombatMathUtilities dispatch tables.
extern unsigned __int64 DAT_145a5cf50;  // pCheckIntersectionFunctionArray  // src: PDB 1.10.155
extern unsigned __int64 DAT_145a5cf58;  // pCalculateDistanceFunctionArray  // src: PDB 1.10.155
extern unsigned DAT_145a5cfc8;          // ShapeT<AABB>::uiShapeType  // src: PDB 1.10.155
extern unsigned DAT_145a5cfe4;          // ShapeT<SweptShape<AABB>>::uiShapeType  // src: PDB 1.10.155
extern unsigned DAT_145a5cff0;          // row: ShapeT<SweptShape<SweptShape<Sphere>>>::uiShapeType  // src: PDB 1.10.155
extern unsigned DAT_145a5cffc;          // ShapeT<SweptShape<SweptShape<AABB>>>::uiShapeType  // src: PDB 1.10.155

extern "C" void FUN_1409ab8e0(void);
extern "C" void FUN_1409ab2c0(void);
extern "C" void FUN_1409aad70(void);
extern "C" void FUN_140997460(void);
extern "C" void FUN_140996e40(void);
extern "C" void FUN_1409968f0(void);

typedef void (*DispatchFn)(void);

// CombatMathUtilities::InitDispatchTable<SweptShape<SweptShape<Sphere>>, AABB>  // src: PDB 1.10.155
void FUN_140980c10()
{
    ((DispatchFn**)DAT_145a5cf50)[DAT_145a5cff0][DAT_145a5cfc8] = &FUN_1409ab8e0;
    ((DispatchFn**)DAT_145a5cf50)[DAT_145a5cff0][DAT_145a5cfe4] = &FUN_1409ab2c0;
    ((DispatchFn**)DAT_145a5cf50)[DAT_145a5cff0][DAT_145a5cffc] = &FUN_1409aad70;
    ((DispatchFn**)DAT_145a5cf58)[DAT_145a5cff0][DAT_145a5cfc8] = &FUN_140997460;
    ((DispatchFn**)DAT_145a5cf58)[DAT_145a5cff0][DAT_145a5cfe4] = &FUN_140996e40;
    ((DispatchFn**)DAT_145a5cf58)[DAT_145a5cff0][DAT_145a5cffc] = &FUN_1409968f0;
}
}   // namespace f4m_140980c10

// @f4 0x140980ce0
namespace f4m_140980ce0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff0;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409ab8f0();
extern void FUN_1409ab3a0();
extern void FUN_1409aae50();
extern void DAT_140997470();
extern void FUN_140996f20();
extern void FUN_1409969d0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980ce0()
{
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfcc] = DAT_1409ab8f0;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfd8] = FUN_1409ab3a0;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfd4] = FUN_1409aae50;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfcc] = DAT_140997470;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfd8] = FUN_140996f20;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfd4] = FUN_1409969d0;
}
}   // namespace f4m_140980ce0

// @f4 0x140980db0
namespace f4m_140980db0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff0;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409ab900();
extern void FUN_1409ab480();
extern void FUN_1409aaf40();
extern void DAT_140997480();
extern void FUN_140997000();
extern void FUN_140996ac0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980db0()
{
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfb8] = DAT_1409ab900;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfdc] = FUN_1409ab480;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cff4] = FUN_1409aaf40;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfb8] = DAT_140997480;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfdc] = FUN_140997000;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cff4] = FUN_140996ac0;
}
}   // namespace f4m_140980db0

// @f4 0x140980e80
namespace f4m_140980e80 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cff0;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409ab910();
extern void FUN_1409ab560();
extern void FUN_1409ab020();
extern void DAT_140997490();
extern void FUN_1409970e0();
extern void FUN_140996ba0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140980e80()
{
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfc0] = DAT_1409ab910;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfc4] = FUN_1409ab560;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cff8] = FUN_1409ab020;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfc0] = DAT_140997490;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfc4] = FUN_1409970e0;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cff8] = FUN_140996ba0;
}
}   // namespace f4m_140980e80

// @f4 0x140980f50
namespace f4m_140980f50 {
typedef void (*Handler)();

// Handler tables indexed by group, then by operation.
extern Handler** DAT_145a5cf50;
extern Handler** DAT_145a5cf58;
extern uint32_t DAT_145a5cff0;
extern uint32_t DAT_145a5cfd0;
extern uint32_t DAT_145a5cfe8;
extern uint32_t DAT_145a5d000;

void DAT_1409ab920();
void FUN_1409ab640();
void FUN_1409ab100();
void DAT_1409974a0();
void FUN_1409971c0();
void FUN_140996c80();

// Installs this group's three operation handlers into both handler tables.
void FUN_140980f50()
{
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfd0] = DAT_1409ab920;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5cfe8] = FUN_1409ab640;
    DAT_145a5cf50[DAT_145a5cff0][DAT_145a5d000] = FUN_1409ab100;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfd0] = DAT_1409974a0;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5cfe8] = FUN_1409971c0;
    DAT_145a5cf58[DAT_145a5cff0][DAT_145a5d000] = FUN_140996c80;
}
}   // namespace f4m_140980f50
