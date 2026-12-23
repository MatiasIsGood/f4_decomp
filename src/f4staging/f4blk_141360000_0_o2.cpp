// src/f4staging/f4blk_141360000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141360050
namespace f4m_141360050 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_141360050(Arg* b, Arg* c, Arg* d);
};

void FUN_141362db0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_141360050(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362db0(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360050

// @f4 0x141360070
namespace f4m_141360070 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void FUN_141362e70(Object* object, Source* request, Result* result);

Object* FUN_141360070(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    FUN_141362e70(object, &request, &result);
    return object;
}
}   // namespace f4m_141360070

// @f4 0x141360110
namespace f4m_141360110 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_141360110(Arg* b, Arg* c, Arg* d);
};

void FUN_141362e70(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_141360110(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362e70(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360110

// @f4 0x141360130
namespace f4m_141360130 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void FUN_141362f30(Object* object, Source* request, Result* result);

Object* FUN_141360130(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    FUN_141362f30(object, &request, &result);
    return object;
}
}   // namespace f4m_141360130

// @f4 0x1413601d0
namespace f4m_1413601d0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_1413601d0(Arg* b, Arg* c, Arg* d);
};

void FUN_141362f30(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_1413601d0(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362f30(this, d, &scratch);
    return this;
}
}   // namespace f4m_1413601d0

// @f4 0x1413601f0
namespace f4m_1413601f0 {
extern "C" void FUN_141362ff0(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* FUN_1413601f0(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    FUN_141362ff0(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413601f0

// @f4 0x141360280
namespace f4m_141360280 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_141360280(Arg* b, Arg* c, Arg* d);
};

void FUN_141362ff0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_141360280(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362ff0(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360280

// @f4 0x1413602a0
namespace f4m_1413602a0 {
extern "C" void FUN_1413630b0(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* FUN_1413602a0(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    FUN_1413630b0(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413602a0

// @f4 0x141360330
namespace f4m_141360330 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_141360330(Arg* b, Arg* c, Arg* d);
};

void FUN_1413630b0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_141360330(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1413630b0(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360330

// @f4 0x141360350
namespace f4m_141360350 {
void FUN_141361630(void* apThis);

void* FUN_141360350(void* apThis)
{
	FUN_141361630(apThis);
	return apThis;
}
}   // namespace f4m_141360350

// @f4 0x141360450
namespace f4m_141360450 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91e28[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360450 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360450(const StoryEventArgumentsCallable_141360450& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360450 {
    const void* vtable;
    StoryEventArgumentsCallable_141360450 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360450(const StoryEventArgumentsCallable_141360450& source) : vtable(DAT_142d91e28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141360450(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360450& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360450 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360450));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360450(callable) : 0;
    return function;
}
}   // namespace f4m_141360450

// @f4 0x1413605d0
namespace f4m_1413605d0 {
void FUN_1413617a0(void* apThis);

void* FUN_1413605d0(void* apThis)
{
	FUN_1413617a0(apThis);
	return apThis;
}
}   // namespace f4m_1413605d0

// @f4 0x1413606d0
namespace f4m_1413606d0 {
extern "C" void FUN_141363370(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* FUN_1413606d0(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    FUN_141363370(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413606d0

// @f4 0x141360760
namespace f4m_141360760 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_141360760(Arg* b, Arg* c, Arg* d);
};

void FUN_141363370(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_141360760(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141363370(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360760

// @f4 0x141360780
namespace f4m_141360780 {
extern "C" void FUN_141363430(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" FUN_14135ff20_Dst* FUN_141360780(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    FUN_141363430(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_141360780

// @f4 0x141360800
namespace f4m_141360800 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_141360800(Arg* b, Arg* c, Arg* d);
};

void FUN_141363430(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_141360800(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141363430(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360800

// @f4 0x141360820
namespace f4m_141360820 {
void FUN_141361910(void* apThis);

void* FUN_141360820(void* apThis)
{
	FUN_141361910(apThis);
	return apThis;
}
}   // namespace f4m_141360820

// @f4 0x141360920
namespace f4m_141360920 {
extern "C" void FUN_141363590(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" FUN_14135ff20_Dst* FUN_141360920(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    FUN_141363590(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_141360920

// @f4 0x1413609a0
namespace f4m_1413609a0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_1413609a0(Arg* b, Arg* c, Arg* d);
};

void FUN_141363590(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_1413609a0(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141363590(this, d, &scratch);
    return this;
}
}   // namespace f4m_1413609a0

// @f4 0x1413609c0
namespace f4m_1413609c0 {
void FUN_141361a20();

void *FUN_1413609c0(void *object) {
  FUN_141361a20();
  return object;
}
}   // namespace f4m_1413609c0

// @f4 0x141360ac0
namespace f4m_141360ac0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91da8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360ac0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360ac0(const StoryEventArgumentsCallable_141360ac0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360ac0 {
    const void* vtable;
    StoryEventArgumentsCallable_141360ac0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360ac0(const StoryEventArgumentsCallable_141360ac0& source) : vtable(DAT_142d91da8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct_141360ac0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360ac0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360ac0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360ac0));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360ac0(callable) : 0;
    return function;
}
}   // namespace f4m_141360ac0

// @f4 0x141360e20
namespace f4m_141360e20 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91d28[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360e20 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360e20(const StoryEventArgumentsCallable_141360e20& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360e20 {
    const void* vtable;
    StoryEventArgumentsCallable_141360e20 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360e20(const StoryEventArgumentsCallable_141360e20& source) : vtable(DAT_142d91d28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct_141360e20(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360e20& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360e20 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360e20));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360e20(callable) : 0;
    return function;
}
}   // namespace f4m_141360e20

// @f4 0x141360ed0
namespace f4m_141360ed0 {
void FUN_1413625e0(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141360ed0(char* arg0, char* arg1)
{
    struct Local20 {
        uint32_t f0;
        uint32_t f4;
        uint32_t f8;
        uint32_t fC;
        uint32_t f10;
        uint32_t f14;
        char* f18;
        char* f20;
        uint32_t f28;
    };
    Local20 out1;
    uint64_t out2;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1.f0 = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    out1.f4 = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    out1.f8 = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    out1.fC = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    out1.f10 = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    out1.f14 = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x18));
    out1.f18 = value7;
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x20));
    out1.f20 = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    out1.f28 = value9;
    FUN_1413625e0(arg0, &out1, &out2);
    return arg0;
}
}   // namespace f4m_141360ed0

// @f4 0x141360f40
namespace f4m_141360f40 {
// BSCore::CreateThreadScrapFunction<StoryEventArguments>  // src: PDB 1.10.155

extern const unsigned char DAT_142d91b28[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f450(void* buffer, unsigned* fence);
extern void* FUN_141b0e470(void* buffer);
extern void* FUN_141b13f70(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

struct StoryEventArguments
{
    unsigned int uiVarIndex;      // 0x00
    unsigned char pad0[0x0C];     // 0x04
    const void* TheEvent;         // 0x10
    void* rVM;                    // 0x18
    unsigned int uiArgCount;      // 0x20
    unsigned char pad1[0x0C];     // 0x24
};

struct ScrapFunctionImpl
{
    const void* vftable;          // 0x00
    unsigned int uiVarIndex;      // 0x08
    unsigned char pad0[0x0C];     // 0x0C
    const void* TheEvent;         // 0x18
    void* rVM;                    // 0x20
    unsigned int uiArgCount;      // 0x28
    unsigned char pad1[0x0C];     // 0x2C
};

struct ThreadScrapFunction
{
    unsigned char pad0[0x18];     // 0x00
    ScrapFunctionImpl* impl;      // 0x18
};

ThreadScrapFunction* FUN_141360f40(ThreadScrapFunction* result, StoryEventArguments* arFunctor)
{
    Guard guard;
    guard.state = 0;

    unsigned int uiVarIndex = arFunctor->uiVarIndex;
    const void* TheEvent = arFunctor->TheEvent;
    void* rVM = arFunctor->rVM;
    unsigned int uiArgCount = arFunctor->uiArgCount;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* heap = FUN_141b0e470(DAT_1438cc980);
    ScrapFunctionImpl* impl = (ScrapFunctionImpl*)FUN_141b13f70(heap, 0x38, 8);
    if (impl != nullptr)
    {
        const void** vt = &impl->vftable;
        *vt = DAT_142d91b28;
        impl->uiVarIndex = uiVarIndex;
        impl->TheEvent = TheEvent;
        impl->rVM = rVM;
        impl->uiArgCount = uiArgCount;
        result->impl = impl;
    }
    else
    {
        result->impl = nullptr;
    }
    return result;
}
}   // namespace f4m_141360f40

// @f4 0x141360ff0
namespace f4m_141360ff0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91f68[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360ff0 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360ff0(const StoryEventArgumentsCallable_141360ff0& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360ff0 {
    const void* vtable;
    StoryEventArgumentsCallable_141360ff0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360ff0(const StoryEventArgumentsCallable_141360ff0& source) : vtable(DAT_142d91f68), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct_141360ff0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360ff0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360ff0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360ff0));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360ff0(callable) : 0;
    return function;
}
}   // namespace f4m_141360ff0
