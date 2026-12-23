// src/f4staging/f4blk_142050000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1420500c0
namespace f4m_1420500c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142eaee80[];
void FUN_1420502b0(void*);

void* FUN_1420500c0(Object* apArg1)
{
    FUN_1420502b0(apArg1);
    apArg1->m0 = DAT_142eaee80;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1420500c0

// @f4 0x142050170
namespace f4m_142050170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c9c110[];
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142050260(Object*, int);

void* FUN_142050170(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c9c110;
    FUN_142050260(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142050170

// @f4 0x142050220
namespace f4m_142050220 {
extern "C" void* DAT_142eaeea0;
extern "C" void FUN_141b41d70(void* self, const void* other);

struct UIMessage_142050220 {
    void* vtable;
    void* unk08;
    uint32_t unk10;
};

extern "C" UIMessage_142050220* FUN_142050220(UIMessage_142050220* self, const void* other, uint32_t value)
{
    self->vtable = &DAT_142eaeea0;
    FUN_141b41d70(&self->unk08, other);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_142050220

// @f4 0x142050260
namespace f4m_142050260 {
extern void* DAT_142eaeea0[]; // ??_7UIMessage@@6B@

// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

// src: RTTI
class UIMessage
{
public:
    void FUN_142050260(); // destructor

    void**        vtable; // 0x00
    BSFixedString menu;   // 0x08
};

void UIMessage::FUN_142050260()
{
    vtable = DAT_142eaeea0;
    menu.~BSFixedString();
}
}   // namespace f4m_142050260

// @f4 0x142050280
namespace f4m_142050280 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

unsigned __int64 FUN_141b41ed0(void*);

void FUN_142050280(Object* apThis, void*, unsigned int auiArg2)
{
	unsigned __int64 r0 = FUN_141b41ed0(&apThis->k8);
	unsigned __int64 v0 = r0;
	apThis->u10 = (unsigned int)auiArg2;
}
}   // namespace f4m_142050280

// @f4 0x1420502b0
namespace f4m_1420502b0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned int u10;
};
extern void* DAT_142eaeea0[];
void FUN_141b41ca0(void* apThis);

Object* FUN_1420502b0(Object* apThis)
{
	apThis->pVtable = DAT_142eaeea0;
	FUN_141b41ca0(&apThis->k8);
	apThis->u10 = 0xd;
	return apThis;
}
}   // namespace f4m_1420502b0

// @f4 0x1420502e0
namespace f4m_1420502e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142eaeea0[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1420502e0(void** self, uint32_t flags) {
    self[0] = DAT_142eaeea0;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 8);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1420502e0

// @f4 0x142050350
namespace f4m_142050350 {
class UIMessage;

int FUN_142050350(const UIMessage*)
{
    return 0;
}
}   // namespace f4m_142050350

// @f4 0x142050360
namespace f4m_142050360 {
class UIMessage;

int FUN_142050360(const UIMessage*)
{
    return 0;
}
}   // namespace f4m_142050360

// @f4 0x142050370
namespace f4m_142050370 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146577ce0;
extern void (*DAT_146577cd8)(uint64_t, void*, Object*, void*);

void FUN_142050370(int32_t first, void* second, Object* object, void* value)
{
    DAT_146577cd8(DAT_146577ce0 + object->unknown010, value, object, value);
}
}   // namespace f4m_142050370

// @f4 0x142050390
namespace f4m_142050390 {
extern int DAT_146577cf0;
extern void (*DAT_146577ce8)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void FUN_142050390(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146577ce8(static_cast<long long>(DAT_146577cf0) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_142050390

// @f4 0x1420504c0
namespace f4m_1420504c0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420504c0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420504c0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420504c0

// @f4 0x142050500
namespace f4m_142050500 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142050500(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_142050500(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_142050500

// @f4 0x142050550
namespace f4m_142050550 {
// src: PC_PDB_2019 0x142050550
namespace Scaleform { namespace GFx { namespace AS3 {
struct Array550;
struct SPtr550 { Array550*  pObject; };
struct Value550 {
 volatile uint32_t Flags;
 uint8_t pad04[4];
 volatile uint64_t Bonus;
 uint64_t value0;
 volatile uint64_t value1;
 Value550(SPtr550& v, uint32_t pickType);
};
struct Uninitialized550 { uint64_t a; volatile uint64_t x; Uninitialized550() {} };
Value550::Value550(SPtr550& v, uint32_t pickType) {
 Uninitialized550 u;
 Flags = 0; Bonus = 0;
 uint32_t f=Flags; uint64_t p=(uint64_t)v.pObject; Flags=(f&0xffffffec)|0xc; value0=p; value1=u.x;
 v.pObject = nullptr;
}
} } }
}   // namespace f4m_142050550

// @f4 0x142050590
namespace f4m_142050590 {
// src: PC_PDB_2019 0x142050590

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value590
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    volatile uint64_t Bonus;   // 0x08
    volatile uint64_t value[2];// 0x10

    Value590(uint64_t v);
};

struct Uninitialized590
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized590() {}
};

Value590::Value590(uint64_t v)
{
    Uninitialized590 u;
    Flags = 0;
    Bonus = 0;
    uint64_t saved = u.x;
    Flags &= 0xffffffec;
    Flags |= 0xc;
    value[0] = v;
    value[1] = saved;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142050590

// @f4 0x1420505c0
namespace f4m_1420505c0 {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* FUN_1420505c0(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace f4m_1420505c0

// @f4 0x1420505f0
namespace f4m_1420505f0 {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};
void FUN_14219a230(Object* apThis);

Object* FUN_1420505f0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	FUN_14219a230(apThis);
	return apThis;
}
}   // namespace f4m_1420505f0

// @f4 0x142050630
namespace f4m_142050630 {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};
void FUN_14219a1d0(Object* apThis);

Object* FUN_142050630(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	FUN_14219a1d0(apThis);
	return apThis;
}
}   // namespace f4m_142050630

// @f4 0x142050650
namespace f4m_142050650 {
// src: PC_PDB_2019 0x142050650

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct GlobalObjectCPP650;
struct SPtr650 { GlobalObjectCPP650* volatile pObject; };
struct GASObj650 { uint8_t pad[0x20]; volatile uint32_t refCount; };

struct Value650
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    volatile uint64_t Bonus;   // 0x08
    volatile uint64_t value0;  // 0x10
    volatile uint64_t value1;  // 0x18

    Value650(SPtr650& v);
};

struct Uninitialized650
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized650() {}
};

Value650::Value650(SPtr650& v)
{
    Uninitialized650 u;
    Flags = 0;
    Bonus = 0;
    uint64_t p = (uint64_t)v.pObject;
    uint32_t f = Flags;
    value0 = p;
    Flags = (f & 0xffffffec) | 0xc;
    uint64_t saved = u.x;
    value1 = saved;
    if (p)
    {
        GASObj650* o = (GASObj650*)p;
        uint32_t r = o->refCount;
        ++r;
        r &= 0x8fbfffff;
        o->refCount = r;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142050650

// @f4 0x1420506a0
namespace f4m_1420506a0 {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* FUN_1420506a0(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace f4m_1420506a0

// @f4 0x142050710
namespace f4m_142050710 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142050710(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_142050710(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_142050710

// @f4 0x142050760
namespace f4m_142050760 {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* FUN_142050760(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace f4m_142050760

// @f4 0x1420507b0
namespace f4m_1420507b0 {
extern "C" {
    void FUN_14219a1f0(void* param);
}

struct TargetObject {
    uint32_t field_0;
    uint64_t field_8;
};

void* FUN_1420507b0(void* self) {
    TargetObject* obj = (TargetObject*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    FUN_14219a1f0(self);
    return self;
}
}   // namespace f4m_1420507b0

// @f4 0x142050810
namespace f4m_142050810 {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* FUN_142050810(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace f4m_142050810

// @f4 0x142050850
namespace f4m_142050850 {
extern "C" void FUN_14210ecb0(void* self);

struct RefCounted_142050850 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted_142050850* FUN_142050850(RefCounted_142050850** self, RefCounted_142050850** other)
{
    RefCounted_142050850* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142050850* current = *self;
    if (current != nullptr) {
        FUN_14210ecb0(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted_142050850*>(self);
}
}   // namespace f4m_142050850

// @f4 0x142050890
namespace f4m_142050890 {
void FUN_1420be0d0(void* apThis);

void* FUN_142050890(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_142050890

// @f4 0x1420508b0
namespace f4m_1420508b0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1420508b0(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1420508b0

// @f4 0x1420508f0
namespace f4m_1420508f0 {
struct StrData {
    uint64_t sizeFlags;
    uint32_t refCount;
    char chars[1];
};

struct StrRep {
    void* unk00;
    void* allocator;
    uint32_t pad10;
    uint32_t pad14;
    int refCount;
};

struct StrHolder {
    StrRep* rep;
};

StrRep* FUN_1421ac390(void* allocator, const char* data, uint64_t length);
void FUN_1421aca00(StrRep* rep);
static const char* CharsOf(const uint64_t* s)
{
    return ((StrData*)(*s & 0xfffffffffffffffcULL))->chars;
}

static uint64_t SizeOf(const char* chars)
{
    return ((const StrData*)(chars - offsetof(StrData, chars)))->sizeFlags & 0x7fffffffffffffffULL;
}

void FUN_1420508f0(StrHolder* self, uint64_t* source)
{
    const char* chars = CharsOf(source);
    uint64_t len = SizeOf(chars);
    void* alloc = self->rep->allocator;
    StrRep* n = FUN_1421ac390(alloc, chars, len);
    ++n->refCount;
    StrRep* old = self->rep;
    if (--old->refCount == 0)
        FUN_1421aca00(old);
    self->rep = n;
}
}   // namespace f4m_1420508f0

// @f4 0x142050960
namespace f4m_142050960 {
void FUN_1420be050(void* apThis);

void* FUN_142050960(void* apThis)
{
	FUN_1420be050(apThis);
	return apThis;
}
}   // namespace f4m_142050960

// @f4 0x142050980
namespace f4m_142050980 {
void FUN_1420be0d0(void* apThis);

void* FUN_142050980(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_142050980
