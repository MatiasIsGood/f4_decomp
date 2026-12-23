// src/f4staging/f4blk_140970000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"

// @f4 0x14097e540
namespace f4m_14097e540 {
void FUN_1409891e0(void*, void*, void*, int);

void* FUN_14097e540(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1409891e0(apArg1, apArg2, apArg3, 0);
    return apArg1;
}
}   // namespace f4m_14097e540

// @f4 0x14097e6b0
namespace f4m_14097e6b0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void GetPosition(NiPoint3& position) const { position = origin; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<SweptShape<Box> >>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<SweptShape<Box> >&>(shape).GetPosition(position);
}

}
}   // namespace f4m_14097e6b0

// @f4 0x14097e6d0
namespace f4m_14097e6d0 {
struct Record_14097e6d0 { unsigned char unknown[0xc]; unsigned values[3]; };

void FUN_14097e6d0(const Record_14097e6d0* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e6d0

// @f4 0x14097e6f0
namespace f4m_14097e6f0 {
struct Record_14097e6f0 { unsigned char unknown[0xc]; unsigned values[3]; };

void FUN_14097e6f0(const Record_14097e6f0* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e6f0

// @f4 0x14097e710
namespace f4m_14097e710 {
struct Record_14097e710 { unsigned char unknown[0x1c]; unsigned values[3]; };

void FUN_14097e710(const Record_14097e710* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e710

// @f4 0x14097e730
namespace f4m_14097e730 {
struct Record_14097e730 { unsigned char unknown[0xc]; unsigned values[3]; };

void FUN_14097e730(const Record_14097e730* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e730

// @f4 0x14097e750
namespace f4m_14097e750 {
struct Record_14097e750 { unsigned char unknown[0xc]; unsigned values[3]; };

void FUN_14097e750(const Record_14097e750* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e750

// @f4 0x14097e7c0
namespace f4m_14097e7c0 {
struct Record_14097e7c0 { unsigned char unknown[0x50]; unsigned values[3]; };

void FUN_14097e7c0(const Record_14097e7c0* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e7c0

// @f4 0x14097e7e0
namespace f4m_14097e7e0 {
struct Record_14097e7e0 { unsigned char unknown[8]; unsigned values[3]; };

void FUN_14097e7e0(const Record_14097e7e0* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e7e0

// @f4 0x14097e800
namespace f4m_14097e800 {
struct Record_14097e800 { unsigned char unknown[8]; unsigned values[3]; };

void FUN_14097e800(const Record_14097e800* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e800

// @f4 0x14097e820
namespace f4m_14097e820 {
struct Record_14097e820 { unsigned char unknown[0x18]; unsigned values[3]; };

void FUN_14097e820(const Record_14097e820* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e820

// @f4 0x14097e840
namespace f4m_14097e840 {
struct Record_14097e840 { unsigned char unknown[8]; unsigned values[3]; };

void FUN_14097e840(const Record_14097e840* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e840

// @f4 0x14097e860
namespace f4m_14097e860 {
struct Record_14097e860 { unsigned char unknown[8]; unsigned values[3]; };

void FUN_14097e860(const Record_14097e860* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e860

// @f4 0x14097e8d0
namespace f4m_14097e8d0 {
struct Record_14097e8d0 { unsigned char unknown[0x40]; unsigned values[3]; };

void FUN_14097e8d0(const Record_14097e8d0* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e8d0

// @f4 0x14097e8f0
namespace f4m_14097e8f0 {
struct Record_14097e8f0 { unsigned char unknown[4]; unsigned values[3]; };

void FUN_14097e8f0(const Record_14097e8f0* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e8f0

// @f4 0x14097e910
namespace f4m_14097e910 {
struct Record_14097e910 { unsigned char unknown[4]; unsigned values[3]; };

void FUN_14097e910(const Record_14097e910* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e910

// @f4 0x14097e930
namespace f4m_14097e930 {
struct Record_14097e930 { unsigned char unknown[0x14]; unsigned values[3]; };

void FUN_14097e930(const Record_14097e930* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e930

// @f4 0x14097e950
namespace f4m_14097e950 {
struct Record_14097e950 { unsigned char unknown[4]; unsigned values[3]; };

void FUN_14097e950(const Record_14097e950* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e950

// @f4 0x14097e970
namespace f4m_14097e970 {
struct Record_14097e970 { unsigned char unknown[4]; unsigned values[3]; };

void FUN_14097e970(const Record_14097e970* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_14097e970

// @f4 0x14097e990
namespace f4m_14097e990 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types
extern CollisionPairHandler** DAT_145a5cf58;  // a collision pair dispatch table, indexed by the two shape types
extern uint32_t DAT_145a5cfc8;  // a shape type index
extern uint32_t DAT_145a5cfe4;  // a shape type index
extern uint32_t DAT_145a5cffc;  // a shape type index

void FUN_140990c10();  // a pair handler
void FUN_140991310();  // a pair handler
void FUN_140991a10();  // a pair handler
void FUN_1409a5090();  // a pair handler
void FUN_1409a5790();  // a pair handler
void FUN_1409a5e90();  // a pair handler

// src: reasoned name (one of the collision dispatch registration functions). Fills in this group of pair
// handlers in the dispatch tables.
void FUN_14097e990()
{
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfc8] = FUN_1409a5e90;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfe4] = FUN_1409a5790;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cffc] = FUN_1409a5090;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfc8] = FUN_140991a10;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfe4] = FUN_140991310;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cffc] = FUN_140990c10;
}
}   // namespace f4m_14097e990

// @f4 0x14097ea70
namespace f4m_14097ea70 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cffc;
extern unsigned int DAT_145a5cfcc;
extern unsigned int DAT_145a5cfd8;
extern unsigned int DAT_145a5cfd4;

extern void DAT_1409a5ea0();
extern void FUN_1409a5890();
extern void FUN_1409a5190();
extern void DAT_140991a20();
extern void FUN_140991410();
extern void FUN_140990d10();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097ea70()
{
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfcc] = DAT_1409a5ea0;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfd8] = FUN_1409a5890;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfd4] = FUN_1409a5190;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfcc] = DAT_140991a20;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfd8] = FUN_140991410;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfd4] = FUN_140990d10;
}
}   // namespace f4m_14097ea70

// @f4 0x14097eb40
namespace f4m_14097eb40 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cffc;
extern unsigned int DAT_145a5cfb8;
extern unsigned int DAT_145a5cfdc;
extern unsigned int DAT_145a5cff4;

extern void DAT_1409a5eb0();
extern void FUN_1409a5990();
extern void FUN_1409a5290();
extern void DAT_140991a30();
extern void FUN_140991510();
extern void FUN_140990e10();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097eb40()
{
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfb8] = DAT_1409a5eb0;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfdc] = FUN_1409a5990;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cff4] = FUN_1409a5290;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfb8] = DAT_140991a30;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfdc] = FUN_140991510;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cff4] = FUN_140990e10;
}
}   // namespace f4m_14097eb40

// @f4 0x14097ec10
namespace f4m_14097ec10 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cffc;
extern unsigned int DAT_145a5cfc0;
extern unsigned int DAT_145a5cfc4;
extern unsigned int DAT_145a5cff8;

extern void DAT_1409a5ec0();
extern void FUN_1409a5a90();
extern void FUN_1409a5390();
extern void DAT_140991a40();
extern void FUN_140991610();
extern void FUN_140990f10();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097ec10()
{
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfc0] = DAT_1409a5ec0;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfc4] = FUN_1409a5a90;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cff8] = FUN_1409a5390;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfc0] = DAT_140991a40;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfc4] = FUN_140991610;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cff8] = FUN_140990f10;
}
}   // namespace f4m_14097ec10

// @f4 0x14097ece0
namespace f4m_14097ece0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cffc;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409a5ed0();
extern void FUN_1409a5b90();
extern void FUN_1409a5490();
extern void DAT_140991a50();
extern void FUN_140991710();
extern void FUN_140991010();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097ece0()
{
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfd0] = DAT_1409a5ed0;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfe8] = FUN_1409a5b90;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5d000] = FUN_1409a5490;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfd0] = DAT_140991a50;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfe8] = FUN_140991710;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5d000] = FUN_140991010;
}
}   // namespace f4m_14097ece0

// @f4 0x14097edb0
namespace f4m_14097edb0 {
typedef void (*DispatchFunc)();

void DAT_1409a5ee0();
void FUN_1409a5c90();
void FUN_1409a5590();
void DAT_140991a60();
void FUN_140991810();
void FUN_140991110();

extern DispatchFunc** DAT_145a5cf50;
extern DispatchFunc** DAT_145a5cf58;
extern uint32_t DAT_145a5cffc;
extern uint32_t DAT_145a5cfb0;
extern uint32_t DAT_145a5cfe0;
extern uint32_t DAT_145a5cfec;

// Fills one row of two function dispatch tables; its name is not known yet.
void FUN_14097edb0()
{
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfb0] = DAT_1409a5ee0;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfe0] = FUN_1409a5c90;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfec] = FUN_1409a5590;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfb0] = DAT_140991a60;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfe0] = FUN_140991810;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfec] = FUN_140991110;
}
}   // namespace f4m_14097edb0

// @f4 0x14097ee80
namespace f4m_14097ee80 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cffc;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfbc;
extern unsigned int DAT_145a5cff0;

extern void DAT_1409a5ef0();
extern void FUN_1409a5d90();
extern void FUN_1409a5690();
extern void DAT_140991a70();
extern void FUN_140991910();
extern void FUN_140991210();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097ee80()
{
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfb4] = DAT_1409a5ef0;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cfbc] = FUN_1409a5d90;
    DAT_145a5cf50[DAT_145a5cffc][DAT_145a5cff0] = FUN_1409a5690;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfb4] = DAT_140991a70;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cfbc] = FUN_140991910;
    DAT_145a5cf58[DAT_145a5cffc][DAT_145a5cff0] = FUN_140991210;
}
}   // namespace f4m_14097ee80

// @f4 0x14097ef50
namespace f4m_14097ef50 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfd4;
extern unsigned int DAT_145a5cfc8;
extern unsigned int DAT_145a5cfe4;
extern unsigned int DAT_145a5cffc;

extern void DAT_1409a7160();
extern void FUN_1409a6830();
extern void FUN_1409a6050();
extern void DAT_140992ce0();
extern void FUN_1409923b0();
extern void FUN_140991bd0();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_14097ef50()
{
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfc8] = DAT_1409a7160;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cfe4] = FUN_1409a6830;
    DAT_145a5cf50[DAT_145a5cfd4][DAT_145a5cffc] = FUN_1409a6050;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfc8] = DAT_140992ce0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cfe4] = FUN_1409923b0;
    DAT_145a5cf58[DAT_145a5cfd4][DAT_145a5cffc] = FUN_140991bd0;
}
}   // namespace f4m_14097ef50
