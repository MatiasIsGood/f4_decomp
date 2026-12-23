// src/f4staging/f4blk_1422f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1422fd360
namespace f4m_1422fd360 {
// Name unknown; returns zero.
int FUN_1422fd360()
{
    return 0;
}
}   // namespace f4m_1422fd360

// @f4 0x1422fd370
namespace f4m_1422fd370 {
// Reasoned: 2D distance between two points.
struct FUN_1422fd370_Point
{
    float FUN_1422fd370(const FUN_1422fd370_Point& other) const;
    float x;
    float y;
};

float FUN_1422fd370_Point::FUN_1422fd370(const FUN_1422fd370_Point& other) const
{
    float dx = other.x - x;
    float dy = other.y - y;
    return sqrtf(dx * dx + dy * dy);
}
}   // namespace f4m_1422fd370

// @f4 0x1422fd3a0
namespace f4m_1422fd3a0 {
struct Point2_1422fd3a0 {
    float x;
    float y;
};

float FUN_1422fd3a0(const Point2_1422fd3a0* a, const Point2_1422fd3a0* b, const Point2_1422fd3a0* p)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float result = 0.0f;
    if (dx != 0.0f || dy != 0.0f)
    {
        float px = p->x - a->x;
        float py = p->y - a->y;
        result = (px * dx + py * dy) / (dx * dx + dy * dy);
    }
    return result;
}
}   // namespace f4m_1422fd3a0

// @f4 0x1422fd400
namespace f4m_1422fd400 {
// FUN_1422fd400: 38 bytes. Rounds a float to the nearest integer, away from
// zero on halves, and truncates the result to int.

extern "C" double DAT_142c68000;

int FUN_1422fd400(float value)
{
    if (value > 0.0f)
        return (int)((double)value + DAT_142c68000);
    return (int)((double)value - DAT_142c68000);
}
}   // namespace f4m_1422fd400

// @f4 0x1422fd430
namespace f4m_1422fd430 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd430(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd430

// @f4 0x1422fd450
namespace f4m_1422fd450 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd450(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd450

// @f4 0x1422fd470
namespace f4m_1422fd470 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd470(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd470

// @f4 0x1422fd490
namespace f4m_1422fd490 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd490(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd490

// @f4 0x1422fd4b0
namespace f4m_1422fd4b0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd4b0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd4b0

// @f4 0x1422fd4d0
namespace f4m_1422fd4d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd4d0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd4d0

// @f4 0x1422fd4f0
namespace f4m_1422fd4f0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd4f0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd4f0

// @f4 0x1422fd510
namespace f4m_1422fd510 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd510(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd510

// @f4 0x1422fd530
namespace f4m_1422fd530 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd530(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd530

// @f4 0x1422fd550
namespace f4m_1422fd550 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd550(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd550

// @f4 0x1422fd570
namespace f4m_1422fd570 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd570(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd570

// @f4 0x1422fd590
namespace f4m_1422fd590 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1422fd590(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1422fd590

// @f4 0x1422fd5b0
namespace f4m_1422fd5b0 {
struct FUN_1422fd5b0_Object
{
    uint64_t unk00;
    uint32_t refCount; // 0x08
};

// Reasoned: a counted pointer; the copy constructor.
struct FUN_1422fd5b0_Ptr
{
    FUN_1422fd5b0_Ptr* FUN_1422fd5b0(const FUN_1422fd5b0_Ptr& other);
    FUN_1422fd5b0_Object* object;
};

FUN_1422fd5b0_Ptr* FUN_1422fd5b0_Ptr::FUN_1422fd5b0(const FUN_1422fd5b0_Ptr& other)
{
    if (other.object)
        ++other.object->refCount;
    object = other.object;
    return this;
}
}   // namespace f4m_1422fd5b0

// @f4 0x1422fd5d0
namespace f4m_1422fd5d0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1422fd5d0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1422fd5d0

// @f4 0x1422fd5e0
namespace f4m_1422fd5e0 {
void* FUN_1422fd5e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1422fd5e0

// @f4 0x1422fd5f0
namespace f4m_1422fd5f0 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1422fd5f0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1422fd5f0(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    object = other;
    return this;
}
}   // namespace f4m_1422fd5f0

// @f4 0x1422fd670
namespace f4m_1422fd670 {
struct ValueHolder;

void FUN_1423e76e0(ValueHolder* holder);

// Runs the holder's setup and returns the holder.
ValueHolder* FUN_1422fd670(ValueHolder* holder)
{
    FUN_1423e76e0(holder);
    return holder;
}
}   // namespace f4m_1422fd670
