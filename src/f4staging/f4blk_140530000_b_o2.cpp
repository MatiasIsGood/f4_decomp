// src/f4staging/f4blk_140530000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14053b340
namespace f4m_14053b340 {
void FUN_14053d280(void* apThis);

void* FUN_14053b340(void* apThis)
{
	FUN_14053d280(apThis);
	return apThis;
}
}   // namespace f4m_14053b340

// @f4 0x14053b360
namespace f4m_14053b360 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct RefCounted_14053b360 {
    void** vtable;
    volatile long refCount;
};

struct BSFixedString_14053b360 {
    RefCounted_14053b360* data;
};

struct Target_14053b360 {
    RefCounted_14053b360* ptr;
    BSFixedString_14053b360 str;
    uint64_t unk10;
};

extern "C" Target_14053b360* FUN_14053b360(Target_14053b360* self, const Target_14053b360* other)
{
    self->ptr = other->ptr;
    RefCounted_14053b360* p = other->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    FUN_141b41d70(&self->str, &other->str);
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_14053b360

// @f4 0x14053b3b0
namespace f4m_14053b3b0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct RefCounted_14053b360 {
    void** vtable;
    volatile long refCount;
};

struct BSFixedString_14053b360 {
    RefCounted_14053b360* data;
};

struct Target_14053b360 {
    RefCounted_14053b360* ptr;
    BSFixedString_14053b360 str;
    uint64_t unk10;
};

extern "C" Target_14053b360* FUN_14053b3b0(Target_14053b360* self, const Target_14053b360* other)
{
    self->ptr = other->ptr;
    RefCounted_14053b360* p = other->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    FUN_141b41d70(&self->str, &other->str);
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_14053b3b0

// @f4 0x14053b400
namespace f4m_14053b400 {
extern uint8_t DAT_142ca23c8[];
void FUN_141b41d70(uint64_t, uint64_t);

uint64_t * FUN_14053b400(uint64_t *argument1,int64_t *argument2)

{
  int *value1;
  
  *argument1 = (uint64_t)DAT_142ca23c8;
  argument1[1] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  FUN_141b41d70((uint64_t)(argument1 + 2),(uint64_t)(argument2 + 1));
  argument1[3] = argument2[2];
  return argument1;
}
}   // namespace f4m_14053b400

// @f4 0x14053b840
namespace f4m_14053b840 {
// The vtable shared by these function wrappers.  // src: PDB 1.10.155
extern const void *DAT_142ca23c8[];

// BSFixedString's copy constructor (one pointer field).  // src: PDB 1.10.155
void FUN_141b41d70(void *destination, const void *source);

struct RefCountedObject
{
    void *pad_0;
    long refCount;
};

struct SetPapyrusVarFunctor
{
    RefCountedObject *pObject;
    const char *strVar;
    void *pValue;
};

struct FuncImpl
{
    const void **vftable;
    SetPapyrusVarFunctor callee;
};

// std::_Func_impl<...>::_Func_impl(...)  // src: PDB 1.10.155
FuncImpl *FUN_14053b840(FuncImpl *self, const SetPapyrusVarFunctor *value, void *allocator)
{
    self->vftable = DAT_142ca23c8;
    self->callee.pObject = value->pObject;
    if (value->pObject != nullptr)
        _InterlockedIncrement(&value->pObject->refCount);
    FUN_141b41d70(&self->callee.strVar, &value->strVar);
    self->callee.pValue = value->pValue;
    return self;
}
}   // namespace f4m_14053b840

// @f4 0x14053b900
namespace f4m_14053b900 {
void FUN_14053d3c0(void* apThis);

void* FUN_14053b900(void* apThis)
{
	FUN_14053d3c0(apThis);
	return apThis;
}
}   // namespace f4m_14053b900

// @f4 0x14053b960
namespace f4m_14053b960 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053b960(Arg* b, Arg* c, Arg* d);
};

void FUN_1405469c0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053b960(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1405469c0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053b960

// @f4 0x14053baa0
namespace f4m_14053baa0 {
void FUN_14053d470(void* apThis);

void* FUN_14053baa0(void* apThis)
{
	FUN_14053d470(apThis);
	return apThis;
}
}   // namespace f4m_14053baa0

// @f4 0x14053bb00
namespace f4m_14053bb00 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053bb00(Arg* b, Arg* c, Arg* d);
};

void FUN_140546af0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053bb00(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546af0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053bb00

// @f4 0x14053be20
namespace f4m_14053be20 {
void FUN_14053d520(void* apThis);

void* FUN_14053be20(void* apThis)
{
	FUN_14053d520(apThis);
	return apThis;
}
}   // namespace f4m_14053be20

// @f4 0x14053be80
namespace f4m_14053be80 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053be80(Arg* b, Arg* c, Arg* d);
};

void FUN_140546d10(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053be80(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546d10(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053be80

// @f4 0x14053bee0
namespace f4m_14053bee0 {
extern "C" {
    extern uint64_t DAT_1438cc980;
    extern int DAT_1438cce00;
    extern const void* const DAT_142ca2308[];
    __declspec(dllimport, noreturn) void FUN_142c17848();
    void FUN_141b0f450(uint64_t* heap, int* state);
    void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
}

struct SourcePair_14053bee0
{
    uint64_t first;      
    uint64_t second;     
};

struct FuncImpl_14053bee0
{
    const void* const* vtable;   
    uint64_t unk08;              
    uint64_t unk10;              
};

struct CallableHolder_14053bee0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    FuncImpl_14053bee0* callable;     
};

CallableHolder_14053bee0* FUN_14053bee0(CallableHolder_14053bee0* holder, const SourcePair_14053bee0* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl_14053bee0* impl = (FuncImpl_14053bee0*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (!impl)
        FUN_142c17848();

    impl->vtable = DAT_142ca2308;
    impl->unk08 = source->first;
    impl->unk10 = source->second;
    holder->callable = impl;

    return holder;
}
}   // namespace f4m_14053bee0

// @f4 0x14053bfd0
namespace f4m_14053bfd0 {
void FUN_14053d5d0(void* apThis);

void* FUN_14053bfd0(void* apThis)
{
	FUN_14053d5d0(apThis);
	return apThis;
}
}   // namespace f4m_14053bfd0
