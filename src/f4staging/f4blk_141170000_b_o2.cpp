// src/f4staging/f4blk_141170000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x14117bb00
namespace f4m_14117bb00 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _14117bb00_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14117bb00_Ref* __fastcall FUN_1411751c0(void* mem, void* a, void* b);

struct _14117bb00_Ptr {
    _14117bb00_Ref* p;
    void operator=(_14117bb00_Ref* rhs) {
        _14117bb00_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _14117bb00_Obj {
    _14117bb00_Ptr ptr;
    uint8_t pad8[0x18];
    uint8_t end40[8];

    // src: reasoned name
    _14117bb00_Ref* __fastcall InitPtr();
};

_14117bb00_Ref* __fastcall _14117bb00_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x198, 0, false);
    _14117bb00_Ref* res = mem ? FUN_1411751c0(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_14117bb00

// @f4 0x14117bb90
namespace f4m_14117bb90 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _14117bb90_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14117bb90_Ref* __fastcall FUN_1411752d0(void* mem, void* a, void* b);

struct _14117bb90_Ptr {
    _14117bb90_Ref* p;
    void operator=(_14117bb90_Ref* rhs) {
        _14117bb90_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _14117bb90_Obj {
    _14117bb90_Ptr ptr;
    uint8_t pad8[0x40];
    uint8_t end40[8];

    // src: reasoned name
    _14117bb90_Ref* __fastcall InitPtr();
};

_14117bb90_Ref* __fastcall _14117bb90_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1c0, 0, false);
    _14117bb90_Ref* res = mem ? FUN_1411752d0(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_14117bb90

// @f4 0x14117bc20
namespace f4m_14117bc20 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14117bb00(void*);

void FUN_14117bc20(Object* apArg1)
{
    FUN_14117bb00(&apArg1->md0);
}
}   // namespace f4m_14117bc20

// @f4 0x14117bc30
namespace f4m_14117bc30 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14117bb90(void*);

void FUN_14117bc30(Object* apArg1)
{
    FUN_14117bb90(&apArg1->md0);
}
}   // namespace f4m_14117bc30

// @f4 0x14117bc40
namespace f4m_14117bc40 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14117bb00(void*);

void FUN_14117bc40(Object* apArg1)
{
    FUN_14117bb00(&apArg1->m98);
}
}   // namespace f4m_14117bc40

// @f4 0x14117bc50
namespace f4m_14117bc50 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14117bb90(void*);

void FUN_14117bc50(Object* apArg1)
{
    FUN_14117bb90(&apArg1->m98);
}
}   // namespace f4m_14117bc50

// @f4 0x14117bc60
namespace f4m_14117bc60 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14117bb00(void*);

void FUN_14117bc60(Object* apArg1)
{
    FUN_14117bb00(&apArg1->m78);
}
}   // namespace f4m_14117bc60

// @f4 0x14117bc70
namespace f4m_14117bc70 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14117bb90(void*);

void FUN_14117bc70(Object* apArg1)
{
    FUN_14117bb90(&apArg1->m78);
}
}   // namespace f4m_14117bc70

// @f4 0x14117bc80
namespace f4m_14117bc80 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14117bb00(void*);

void FUN_14117bc80(Object* apArg1)
{
    FUN_14117bb00(&apArg1->m40);
}
}   // namespace f4m_14117bc80

// @f4 0x14117bc90
namespace f4m_14117bc90 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14117bb90(void*);

void FUN_14117bc90(Object* apArg1)
{
    FUN_14117bb90(&apArg1->m40);
}
}   // namespace f4m_14117bc90

// @f4 0x14117bca0
namespace f4m_14117bca0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14117bca0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14117bca0

// @f4 0x14117bce0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bce0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bce0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bce0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bd00
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bd00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bd00(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bd00
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bd20
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bd20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bd20(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bd20
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bd40
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bd40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bd40(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bd40
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bd60
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bd60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bd60(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bd60
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bd80
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bd80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bd80(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bd80
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bda0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bda0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bda0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bda0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bdc0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117bdc0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117bdc0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117bdc0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117bde0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14117bde0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14117bde0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14117bde0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14117be00
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14117be00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14117be00(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14117be00
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14117be20
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14117be20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14117be20(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14117be20
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14117be40
namespace f4m_14117be40 {
struct Self14117be40 {
    void* f0;
    void* value;
};

void FUN_14117be40(Self14117be40* self)
{
    self->value = nullptr;
}
}   // namespace f4m_14117be40

// @f4 0x14117be50
namespace f4m_14117be50 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* items;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* FUN_14117be50(Object* object, OutputRange* result)
{
    if (object->items != nullptr)
    {
        Item* item = &object->items[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_14117be50

// @f4 0x14117be80
namespace f4m_14117be80 {
struct Source_14117be80;
struct Actor_14117be80
{
    uint8_t  unk000[0x148];
    uint32_t unk148; // 0x148
};

Source_14117be80* FUN_1410c0b30();
void              FUN_1410c7c40(Actor_14117be80* actor, uint32_t value);
void              FUN_1410c7be0(Actor_14117be80* actor);

struct Check_14117be80
{
    void FUN_14117be80(Actor_14117be80* actor);

    uint8_t unk00[0x28];
    int32_t (*getCount)(Source_14117be80* source); // 0x28
    int32_t limit;                                 // 0x30
    uint32_t unk34;
    bool    mark;                                  // 0x38
};

// Applies the check to the actor: over the limit, or marked and under it.
void Check_14117be80::FUN_14117be80(Actor_14117be80* actor)
{
    if (getCount(FUN_1410c0b30()) > limit)
    {
        FUN_1410c7c40(actor, 0);
        return;
    }
    if (mark)
    {
        actor->unk148 = 1;
    }
    FUN_1410c7be0(actor);
}
}   // namespace f4m_14117be80

// @f4 0x14117bee0
namespace f4m_14117bee0 {
extern __declspec(thread) int64_t DAT_146a8c8f0;
void FUN_14086c050(uint64_t, uint32_t);
void FUN_141173cd0(uint64_t);

void FUN_14117bee0(uint64_t argument1,int64_t *argument2)

{
  uint32_t *destination1;
  uint32_t value2;
  int value3;
  int64_t value4;
  value3 = *(int *)((int64_t)argument2 + 0xc) + 8;
  FUN_14086c050((uint64_t)(argument2),(uint32_t)(value3));
  value2 = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(int *)((int64_t)argument2 + 0xc) = value3;
  value4 = (uint64_t)value2 + *argument2;
  if (value4 != 0) {
    FUN_141173cd0((uint64_t)(value4 + 1));
    *(uint32_t *)(value4 + 4) = 3;
  }
  destination1 = (uint32_t *)((uint64_t)*(uint32_t *)(argument2 + 0x24) + 4 + *argument2);
  *destination1 = *destination1 | 4;
  destination1 = (uint32_t *)(DAT_146a8c8f0
                   + 0x150);
  *destination1 = *destination1 | 1;
  return;
}
}   // namespace f4m_14117bee0

// @f4 0x14117bf60
namespace f4m_14117bf60 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141173dd0(void* self);
extern "C" void FUN_141173d50(void* self);
extern "C" void FUN_14116d8f0(void* self);
extern "C" uint8_t DAT_1437dff54;

struct Cls_14117bf60 {
    uint8_t* unk00;
    uint8_t unk08[4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_14117bf60(Cls_14117bf60* self, Cls_14117bf60* other)
{
    uint32_t old = other->unk0c;
    uint32_t newSize = old + 0x50;
    FUN_14086c050(other, newSize);
    uint32_t prev = other->unk0c;
    other->unk0c = newSize;
    uint8_t* p = other->unk00 + prev;
    if (p != nullptr) {
        FUN_141173dd0(p + 1);
        FUN_141173d50(p + 2);
        *reinterpret_cast<uint64_t*>(p + 0x14) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x1c) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x30) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x20) = reinterpret_cast<uint64_t>(&DAT_1437dff54);
        *reinterpret_cast<uint64_t*>(p + 0x38) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x40) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(p + 0x44) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(p + 0x48) = 0;
    }
    uint8_t* q = other->unk00 + other->unk120;
    FUN_14116d8f0(q);
}
}   // namespace f4m_14117bf60

// @f4 0x14117bff0
namespace f4m_14117bff0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class StackRefObject {
public:
    virtual ~StackRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct FramePushPointer {
    StackRefObject* object;

    FramePushPointer() throw() : object(0) {}
};

// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePushStack8 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void FUN_14086c050(FramePushStack8* stack, uint32_t size);   // makes room for the new size
void FUN_14116f0f0(void* frame);                              // works on the current frame

// src: the function's name is not known. Pushes an empty pointer element onto the stack, then runs FUN_14116f0f0 on the
// current frame.
void FUN_14117bff0(void* owner, FramePushStack8* stack)
{
    uint32_t size = stack->size + sizeof(FramePushPointer);
    FUN_14086c050(stack, size);
    uint32_t top = stack->size;
    stack->size = size;
    new (stack->data + top) FramePushPointer();
    FUN_14116f0f0(stack->data + stack->frame);
}
}   // namespace f4m_14117bff0
