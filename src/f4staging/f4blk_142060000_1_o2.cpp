// src/f4staging/f4blk_142060000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142061100
namespace f4m_142061100 {
extern "C" void FUN_1420d1dc0(void* self, void* arg);

struct Obj_142061100 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

struct Target_142061100 {
    uint8_t unk00[0x20];
    uint32_t flags;
};

extern "C" Obj_142061100* FUN_142061100(Obj_142061100* self, Target_142061100* target, void* arg)
{
    self->unk00 = 0;
    self->unk08 = target;
    if (target != nullptr) {
        uint32_t f = target->flags;
        f = (f + 1) & 0x8FBFFFFF;
        target->flags = f;
    }
    self->unk10 = 0;
    self->unk18 = nullptr;
    FUN_1420d1dc0(self, arg);
    return self;
}
}   // namespace f4m_142061100

// @f4 0x1420615e0
namespace f4m_1420615e0 {
struct ObservedLayout2 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ObservedLayout1 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

uint64_t FUN_1420615e0(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint32_t value1 = typed2->field0;
    typed1->field0 = value1;
    const uint64_t value41 = typed2->field8;
    typed1->field8 = value41;
    if (!(value41 == 0)) {
        const uint32_t value171 = *reinterpret_cast<const uint32_t*>(value41 + 0x20);
        *reinterpret_cast<uint32_t*>(value41 + 0x20) = ((value171 + 1) & 0x8fbfffffu);
    }
    const uint32_t value321 = typed2->field10;
    typed1->field10 = value321;
    const uint64_t value381 = typed2->field18;
    typed1->field18 = value381;
    const uint64_t value461 = typed2->field20;
    typed1->field20 = value461;
    const uint64_t value541 = typed2->field28;
    typed1->field28 = value541;
    const uint32_t value621 = typed2->field10;
    if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value621 >> 9)) & 1) == 0)) {
            const uint64_t value871 = typed2->field18;
            *reinterpret_cast<uint32_t*>(value871) = (*reinterpret_cast<const uint32_t*>(value871) + 1);
        } else {
            if (!((value621 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value621 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value1141 = typed2->field28;
                            if (!(value1141 == 0)) {
                                const uint32_t value1231 = *reinterpret_cast<const uint32_t*>(value1141 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1141 + 0x20) = ((value1231 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1421 = typed2->field20;
                        if (!(value1421 == 0)) {
                            const uint32_t value1511 = *reinterpret_cast<const uint32_t*>(value1421 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1421 + 0x20) = ((value1511 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1701 = typed2->field20;
                *reinterpret_cast<uint32_t*>(value1701 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1701 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_1420615e0

// @f4 0x142061b30
namespace f4m_142061b30 {
// src: reasoned name for the independently copied scalar configuration.
struct CopyConfiguration {
    uint32_t mode;
    uint32_t flags;
    uint32_t category;
    uint32_t priority;
    uint32_t index;
    uint32_t count;
    uint32_t limit;
    uint32_t mask;
    uint32_t state;
    uint32_t options;
    uint32_t group;
    uint32_t version;
};

// src: reasoned name for the separately constructed sixteen-byte member.
struct CopyStorage {
    void* data;
    uint64_t size;
};

// src: reasoned name for a tagged three-component value.
struct TaggedVector {
    TaggedVector& operator=(const TaggedVector& other)
    {
        uint32_t valueTag = other.tag;
        float valueZ = other.z;
        float valueY = other.y;
        float valueX = other.x;
        tag = valueTag;
        x = valueX;
        y = valueY;
        z = valueZ;
        return *this;
    }

    uint32_t tag;
    float x;
    float y;
    float z;
};

// src: reasoned name for the object whose members are copied here.
struct CopyObject {
    void* vtable;
    uint16_t memoryFlags;
    uint16_t referenceCount;
    __declspec(align(16)) CopyConfiguration configuration;
    CopyStorage storage;
    void* owner;
    void* context;
    void* source;
    void* target;
    TaggedVector position;
    TaggedVector direction;
};

extern "C" unsigned char DAT_142eafc40;
extern "C" unsigned char DAT_142eafdc0;
extern void FUN_1421cb760(CopyStorage* destination, const CopyStorage* source);

// src: reasoned name for construction from an existing object's members.
CopyObject* FUN_142061b30(CopyObject* destination, const CopyObject* source)
{
    destination->vtable = &DAT_142eafc40;
    destination->memoryFlags = source->memoryFlags;
    destination->referenceCount = source->referenceCount;
    destination->vtable = &DAT_142eafdc0;
    destination->configuration = source->configuration;
    FUN_1421cb760(&destination->storage, &source->storage);
    destination->owner = source->owner;
    destination->context = source->context;
    destination->source = source->source;
    destination->target = source->target;
    destination->position = source->position;
    destination->direction = source->direction;
    return destination;
}
}   // namespace f4m_142061b30

// @f4 0x142061c50
namespace f4m_142061c50 {
extern uint8_t DAT_142eafdc0[];
void FUN_142936d38(uint64_t, uint64_t, uint64_t);
void FUN_1421ad990(uint64_t);

uint64_t * FUN_142061c50(uint64_t *argument1,uint16_t argument2)

{
  *(uint16_t *)(argument1 + 1) = argument2;
  *(uint16_t *)((int64_t)argument1 + 10) = 1;
  *argument1 = (uint64_t)DAT_142eafdc0;
  FUN_142936d38((uint64_t)(argument1 + 2),(uint64_t)(0),(uint64_t)(0x30));
  *(uint32_t *)(argument1 + 2) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0x3f800000;
  *(uint32_t *)(argument1 + 7) = 0x3f800000;
  argument1[8] = 0;
  argument1[9] = 0;
  FUN_1421ad990((uint64_t)(argument1 + 10));
  argument1[0xe] = 0;
  argument1[0xf] = 0;
  argument1[0x10] = 0;
  argument1[0x11] = 0;
  return argument1;
}
}   // namespace f4m_142061c50

// @f4 0x142061cd0
namespace f4m_142061cd0 {
extern "C" void FUN_142061b30(void* self, void* src);
extern "C" void* DAT_142eaff20;

struct Cls_142061cd0 {
    void* vtable;
    uint8_t unk08[0x88];
    void* ptr90;
    uint32_t unk98;
};

extern "C" Cls_142061cd0* FUN_142061cd0(Cls_142061cd0* self, Cls_142061cd0* src)
{
    FUN_142061b30(self, src);
    self->vtable = &DAT_142eaff20;
    void* p = src->ptr90;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[1])(static_cast<uint8_t*>(p) + 0x10);
    }
    self->ptr90 = src->ptr90;
    self->unk98 = src->unk98;
    return self;
}
}   // namespace f4m_142061cd0

// @f4 0x142061d30
namespace f4m_142061d30 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned int u98;
};

extern char DAT_142eaff20[];
void FUN_142061c50(Object*, unsigned int);

Object* FUN_142061d30(Object* apThis)
{
	FUN_142061c50(apThis, 3);
	apThis->p0 = DAT_142eaff20;
	apThis->u90 = 0;
	apThis->u98 = 0;
	return apThis;
}
}   // namespace f4m_142061d30

// @f4 0x142061e40
namespace f4m_142061e40 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Object
{
	char* p0;
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

extern char DAT_142eaf400[];

Object* FUN_142061e40(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u18;
	apThis->u20 = 1;
	apThis->u8 = v0;
	apThis->p0 = DAT_142eaf400;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_142061e40

// @f4 0x142061e70
namespace f4m_142061e70 {
extern uint8_t DAT_142eaf400[];

uint64_t * FUN_142061e70(uint64_t *argument1,int64_t argument2)

{
  uint64_t value1;
  
  value1 = *(uint64_t *)(*(int64_t *)(argument2 + 0x80) + 0x18);
  *(uint32_t *)(argument1 + 4) = 1;
  *argument1 = (uint64_t)DAT_142eaf400;
  argument1[1] = value1;
  argument1[5] = argument2;
  *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  argument1[6] = 0;
  argument1[7] = 0;
  return argument1;
}
}   // namespace f4m_142061e70

// @f4 0x142061eb0
namespace f4m_142061eb0 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142eaff70;
Obj* FUN_142061eb0(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142eaff70; return self; }
}   // namespace f4m_142061eb0

// @f4 0x142061ed0
namespace f4m_142061ed0 {
uint64_t FUN_142063420(uint64_t, uint64_t);

uint64_t FUN_142061ed0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        *reinterpret_cast<uint32_t*>(value61 + 0x18) = (*reinterpret_cast<const uint32_t*>(value61 + 0x18) + 1);
    }
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value201;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value351;
    FUN_142063420((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace f4m_142061ed0

// @f4 0x142061f10
namespace f4m_142061f10 {
struct Counted
{
    uint8_t unknown000[0x18];
    int32_t count;
};

struct Container
{
    Counted* object;
    uint64_t index;
};

void FUN_142063420(Container* next);

Container* FUN_142061f10(Container* container, void* context, Counted* const* source)
{
    Counted* counted = *source;
    if (counted != NULL)
        ++counted->count;

    Container* next = container + 1;
    next[-1].object = *source;
    next[-1].index = -1;
    FUN_142063420(next);
    return container;
}
}   // namespace f4m_142061f10

// @f4 0x142061f50
namespace f4m_142061f50 {
uint64_t FUN_142063420(uint64_t, uint64_t);

uint64_t FUN_142061f50(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        *reinterpret_cast<uint32_t*>(value61 + 0x18) = (*reinterpret_cast<const uint32_t*>(value61 + 0x18) + 1);
    }
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value201;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value351;
    FUN_142063420((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace f4m_142061f50

// @f4 0x142061f90
namespace f4m_142061f90 {
extern "C" void FUN_142063420(void* self);

struct Cls_142061f90 {
    void* unk00;
    void* unk08;
    void* ptr10;
    uint64_t unk18;
};

extern "C" Cls_142061f90* FUN_142061f90(Cls_142061f90* self, void* a, void** b)
{
    void* p = *b;
    if (p != nullptr) {
        ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    }
    void* q = *b;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(rcx - 0x10) = q;
    *reinterpret_cast<uint64_t*>(rcx - 8) = 0xFFFFFFFFFFFFFFFFULL;
    FUN_142063420(rcx);
    return self;
}
}   // namespace f4m_142061f90
