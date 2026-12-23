// src/f4staging/f4blk_1420f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>

// @f4 0x1420f7000
namespace f4m_1420f7000 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f7000(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420f7000(const ObjectPtr& other)
{
    if (other.object)
        FUN_1421281b0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420f7000

// @f4 0x1420f7070
namespace f4m_1420f7070 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f7070(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420f7070(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420f7070

// @f4 0x1420f70b0
namespace f4m_1420f70b0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f70b0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f70b0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f70b0

// @f4 0x1420f7390
namespace f4m_1420f7390 {
extern "C" void FUN_1421281b0(void* ptr);

struct Pair_1420f7390 {
    void* first;
    void* second;
};

extern "C" Pair_1420f7390* FUN_1420f7390(Pair_1420f7390* self, Pair_1420f7390* src)
{
    void* p = src->first;
    if (p != nullptr) {
        FUN_1421281b0(p);
    }
    self->first = src->first;
    void* q = src->second;
    if (q != nullptr) {
        FUN_1421281b0(q);
    }
    self->second = src->second;
    return self;
}
}   // namespace f4m_1420f7390

// @f4 0x1420f7580
namespace f4m_1420f7580 {
extern "C" void FUN_1421281b0(void* self);

struct Src_1420f7580 {
    uint64_t unk00;
    void* unk08;
};

extern "C" Src_1420f7580* FUN_1420f7580(Src_1420f7580* self, Src_1420f7580* src)
{
    self->unk00 = src->unk00;
    void* p = src->unk08;
    if (p != nullptr) {
        FUN_1421281b0(p);
    }
    self->unk08 = src->unk08;
    return self;
}
}   // namespace f4m_1420f7580

// @f4 0x1420f7c90
namespace f4m_1420f7c90 {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};
extern void* DAT_142eb44e0[];
void FUN_142061c50(Object* apThis);

Object* FUN_1420f7c90(Object* apThis)
{
	FUN_142061c50(apThis);
	apThis->pVtable = DAT_142eb44e0;
	apThis->u98 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_1420f7c90

// @f4 0x1420f7cd0
namespace f4m_1420f7cd0 {
struct Arg1;
struct Object;

struct Member90_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	Member90_Arg1 k90;
};

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x88];
	Member90_Object k90;
};

extern char DAT_142eb44e0[];
void FUN_142061b30();
void FUN_1421cca60(void*, void*);

Object* FUN_1420f7cd0(Object* apThis, Arg1* apArg1)
{
	FUN_142061b30();
	apThis->p0 = DAT_142eb44e0;
	FUN_1421cca60(&apThis->k90, &apArg1->k90);
	return apThis;
}
}   // namespace f4m_1420f7cd0

// @f4 0x1420f7d10
namespace f4m_1420f7d10 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};

extern char DAT_142eb44e0[];
void FUN_142061c50(Object*, unsigned int);

Object* FUN_1420f7d10(Object* apThis)
{
	FUN_142061c50(apThis, 2);
	apThis->p0 = DAT_142eb44e0;
	apThis->u98 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_1420f7d10

// @f4 0x1420f7d50
namespace f4m_1420f7d50 {
uint64_t FUN_142061b30();
uint64_t FUN_1421cca60(uint64_t, uint64_t);

extern unsigned char DAT_142eb44e0[];
extern unsigned char DAT_142eb4580[];

uint64_t FUN_1420f7d50(uint64_t arg1, uint64_t arg2)
{
    FUN_142061b30();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb44e0);
    FUN_1421cca60(arg1 + 0x90, arg2 + 0x90);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb4580);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa4) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa8) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0xac);
    *reinterpret_cast<uint32_t*>(arg1 + 0xac) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb4) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc8) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0xbc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xbc) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc0) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc4) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0xcc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xcc) = value27;
    return arg1;
}
}   // namespace f4m_1420f7d50

// @f4 0x1420f7e30
namespace f4m_1420f7e30 {
extern "C" void FUN_142061c50(void* self, int flag);
extern "C" void* DAT_142eb4580;

struct Cls_1420f7e30 {
    void* vtable;
    uint8_t unk08[0x88];
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint32_t unkb0;
    uint32_t unkb4;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
};

extern "C" Cls_1420f7e30* FUN_1420f7e30(Cls_1420f7e30* self)
{
    FUN_142061c50(self, 1);
    void* vt = &DAT_142eb4580;
    self->unk98 = 0;
    self->unk90 = 0;
    self->vtable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unka0 = 0;
    self->unka8 = 0;
    self->unkb4 = 1;
    self->unkb0 = 1;
    self->unkc0 = 0;
    self->unkb8 = 0;
    self->unkc8 = 0;
    return self;
}
}   // namespace f4m_1420f7e30

// @f4 0x1420f7ee0
namespace f4m_1420f7ee0 {
extern "C" void* FUN_1421abe60(void* self, const char* name, uint32_t a, uint32_t b);
extern "C" void FUN_1421aca00(void* self);
extern "C" char DAT_142c4bb83;

struct Cls_1420f7ee0 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct RefCounted_1420f7ee0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls_1420f7ee0* FUN_1420f7ee0(Cls_1420f7ee0* self, void* arg)
{
    self->unk00 = nullptr;
    self->unk08 = 0;
    void* rax = FUN_1421abe60(arg, &DAT_142c4bb83, 0, 0);
    RefCounted_1420f7ee0* rc = static_cast<RefCounted_1420f7ee0*>(rax);
    ++rc->refCount;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk28 = rax;
    long ecx = rc->refCount;
    rc->refCount = ecx;
    if (ecx == 0) {
        FUN_1421aca00(rax);
    }
    self->unk30 = 0;
    return self;
}
}   // namespace f4m_1420f7ee0

// @f4 0x1420f7f50
namespace f4m_1420f7f50 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_1420f7f50(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0x7f7fffff;
    FUN_142936d38((arg1 + 16), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = 0x3f800000;
    FUN_142936d38(arg1 + 0x50, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30));
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = 0x3f800000;
    FUN_142936d38(arg1 + 0x80, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30));
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x94) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xa8) = 0x3f800000;
    FUN_142936d38(arg1 + 0xb0, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc4) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xd8) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xec) = 0x3f800000;
    return arg1;
}
}   // namespace f4m_1420f7f50
