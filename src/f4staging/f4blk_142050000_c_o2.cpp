// src/f4staging/f4blk_142050000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14205c3b0
namespace f4m_14205c3b0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c3b0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14205c3b0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14205c3b0

// @f4 0x14205c420
namespace f4m_14205c420 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c420(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14205c420(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14205c420

// @f4 0x14205c460
namespace f4m_14205c460 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c460(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14205c460(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14205c460

// @f4 0x14205c4b0
namespace f4m_14205c4b0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c4b0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14205c4b0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14205c4b0

// @f4 0x14205c5d0
namespace f4m_14205c5d0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c5d0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14205c5d0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14205c5d0

// @f4 0x14205c620
namespace f4m_14205c620 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c620(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14205c620(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14205c620

// @f4 0x14205c670
namespace f4m_14205c670 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c670(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14205c670(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14205c670

// @f4 0x14205c6b0
namespace f4m_14205c6b0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c6b0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14205c6b0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14205c6b0

// @f4 0x14205c7c0
namespace f4m_14205c7c0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c7c0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14205c7c0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14205c7c0

// @f4 0x14205c800
namespace f4m_14205c800 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c800(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14205c800(const ObjectPtr& other)
{
    if (other.object)
        FUN_1421281b0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14205c800

// @f4 0x14205c840
namespace f4m_14205c840 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c840(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14205c840(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    object = other;
    return this;
}
}   // namespace f4m_14205c840

// @f4 0x14205c8c0
namespace f4m_14205c8c0 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14205c8c0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14205c8c0(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    object = other;
    return this;
}
}   // namespace f4m_14205c8c0

// @f4 0x14205c920
namespace f4m_14205c920 {
struct FUN_14205c920_Obj {
    void* unk00;
};

extern "C" void FUN_14205c920_Release(void* self);

extern "C" FUN_14205c920_Obj* FUN_14205c920(FUN_14205c920_Obj* out, FUN_14205c920_Obj** src)
{
    FUN_14205c920_Obj* p = *src;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*ReleaseFn)(void*);
        ReleaseFn fn = reinterpret_cast<ReleaseFn>(vtable[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    out->unk00 = *src;
    return out;
}
}   // namespace f4m_14205c920

// @f4 0x14205cdd0
namespace f4m_14205cdd0 {
extern "C" bool FUN_142086f10(void* self);
extern "C" void FUN_1420ce7d0(void* self, uint8_t flag);

struct Cls_14205cdd0 {
    uint8_t unk00[0x10];
    uint8_t f10;
};

extern "C" Cls_14205cdd0* FUN_14205cdd0(uint8_t* out, Cls_14205cdd0** cursor)
{
    out[0] = 1;
    Cls_14205cdd0* obj = *cursor;
    bool flag = FUN_142086f10(obj);
    FUN_1420ce7d0(obj, static_cast<uint8_t>(flag));
    out[1] = obj->f10;
    *cursor = reinterpret_cast<Cls_14205cdd0*>(reinterpret_cast<uint8_t*>(*cursor) - 0x20);
    return reinterpret_cast<Cls_14205cdd0*>(out);
}
}   // namespace f4m_14205cdd0
