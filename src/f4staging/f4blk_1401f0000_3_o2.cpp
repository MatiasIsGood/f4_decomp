// src/f4staging/f4blk_1401f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401f30f0
namespace f4m_1401f30f0 {
// Always false (a trivial override).
bool FUN_1401f30f0()
{
    return false;
}
}   // namespace f4m_1401f30f0

// @f4 0x1401f3b50
namespace f4m_1401f3b50 {
extern "C" {
    extern void* DAT_1458df790;
    extern void FUN_140481020(void* rcx, uint32_t rdx, void* r8);
}

extern "C" void FUN_1401f3b50(void* rcx, uint32_t rdx, void* r8)
{
    void* ptr = DAT_1458df790;

    if (ptr != nullptr)
    {
        FUN_140481020(rcx, 0, ptr);
    }
}
}   // namespace f4m_1401f3b50

// @f4 0x1401f3be0
namespace f4m_1401f3be0 {
extern uint32_t DAT_1458df96c; // the default value

struct Object_1401f3be0
{
    Object_1401f3be0* FUN_1401f3be0();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object_1401f3be0* Object_1401f3be0::FUN_1401f3be0()
{
    value = DAT_1458df96c;
    return this;
}
}   // namespace f4m_1401f3be0

// @f4 0x1401f3dd0
namespace f4m_1401f3dd0 {
struct Object;
struct Owner;
Owner* FUN_14022a0c0(Object* object);
void FUN_1402493c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3dd0(Object* object)
{
    FUN_1402493c0(FUN_14022a0c0(object), object);
}
}   // namespace f4m_1401f3dd0

// @f4 0x1401f3e00
namespace f4m_1401f3e00 {
struct Object;
struct Owner;
Owner* FUN_14022a0c0(Object* object);
void FUN_14024dd10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3e00(Object* object)
{
    FUN_14024dd10(FUN_14022a0c0(object), object);
}
}   // namespace f4m_1401f3e00

// @f4 0x1401f3e30
namespace f4m_1401f3e30 {
struct Object;
struct Owner;
Owner* FUN_14022a160(Object* object);
void FUN_140249570(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3e30(Object* object)
{
    FUN_140249570(FUN_14022a160(object), object);
}
}   // namespace f4m_1401f3e30

// @f4 0x1401f3e60
namespace f4m_1401f3e60 {
struct Object;
struct Owner;
Owner* FUN_14022a160(Object* object);
void FUN_14024deb0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3e60(Object* object)
{
    FUN_14024deb0(FUN_14022a160(object), object);
}
}   // namespace f4m_1401f3e60

// @f4 0x1401f3e90
namespace f4m_1401f3e90 {
struct Object;
struct Owner;
Owner* FUN_140229ee0(Object* object);
void FUN_140248eb0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3e90(Object* object)
{
    FUN_140248eb0(FUN_140229ee0(object), object);
}
}   // namespace f4m_1401f3e90

// @f4 0x1401f3ec0
namespace f4m_1401f3ec0 {
struct Object;
struct Owner;
Owner* FUN_140229ee0(Object* object);
void FUN_14024d830(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3ec0(Object* object)
{
    FUN_14024d830(FUN_140229ee0(object), object);
}
}   // namespace f4m_1401f3ec0

// @f4 0x1401f3ef0
namespace f4m_1401f3ef0 {
struct Object;
struct Owner;
Owner* FUN_14022a020(Object* object);
void FUN_140249210(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3ef0(Object* object)
{
    FUN_140249210(FUN_14022a020(object), object);
}
}   // namespace f4m_1401f3ef0

// @f4 0x1401f3f20
namespace f4m_1401f3f20 {
struct Object;
struct Owner;
Owner* FUN_14022a020(Object* object);
void FUN_14024db70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3f20(Object* object)
{
    FUN_14024db70(FUN_14022a020(object), object);
}
}   // namespace f4m_1401f3f20

// @f4 0x1401f3f50
namespace f4m_1401f3f50 {
struct Object;
struct Owner;
Owner* FUN_140229f80(Object* object);
void FUN_140249060(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3f50(Object* object)
{
    FUN_140249060(FUN_140229f80(object), object);
}
}   // namespace f4m_1401f3f50

// @f4 0x1401f3f80
namespace f4m_1401f3f80 {
struct Object;
struct Owner;
Owner* FUN_140229f80(Object* object);
void FUN_14024d9d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3f80(Object* object)
{
    FUN_14024d9d0(FUN_140229f80(object), object);
}
}   // namespace f4m_1401f3f80

// @f4 0x1401f3fb0
namespace f4m_1401f3fb0 {
struct Object;
struct Owner;
Owner* FUN_14022a480(Object* object);
void FUN_140249de0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3fb0(Object* object)
{
    FUN_140249de0(FUN_14022a480(object), object);
}
}   // namespace f4m_1401f3fb0

// @f4 0x1401f3fe0
namespace f4m_1401f3fe0 {
struct Object;
struct Owner;
Owner* FUN_14022a480(Object* object);
void FUN_14024e6d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401f3fe0(Object* object)
{
    FUN_14024e6d0(FUN_14022a480(object), object);
}
}   // namespace f4m_1401f3fe0
