// src/f4staging/f4blk_141350000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14135f4e0
namespace f4m_14135f4e0 {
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
struct StoryEventArgumentsCallable_14135f4e0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_14135f4e0(const StoryEventArgumentsCallable_14135f4e0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_14135f4e0 {
    const void* vtable;
    StoryEventArgumentsCallable_14135f4e0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_14135f4e0(const StoryEventArgumentsCallable_14135f4e0& source) : vtable(DAT_142d91d28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct_14135f4e0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_14135f4e0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_14135f4e0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_14135f4e0));
    function->impl = block ? new (block) StoryEventFunctionImpl_14135f4e0(callable) : 0;
    return function;
}
}   // namespace f4m_14135f4e0

// @f4 0x14135f660
namespace f4m_14135f660 {
void FUN_1413625e0(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14135f660(char* arg0, char* arg1)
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
}   // namespace f4m_14135f660

// @f4 0x14135f710
namespace f4m_14135f710 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14135f710(Arg* b, Arg* c, Arg* d);
};

void FUN_1413625e0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14135f710(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1413625e0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135f710

// @f4 0x14135f730
namespace f4m_14135f730 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91b28[];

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

// GameScript StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_14135f730 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_14135f730(const StoryEventArgumentsCallable_14135f730& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_14135f730 {
    const void* vtable;
    StoryEventArgumentsCallable_14135f730 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_14135f730(const StoryEventArgumentsCallable_14135f730& source) : vtable(DAT_142d91b28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct_14135f730(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_14135f730& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_14135f730 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_14135f730));
    function->impl = block ? new (block) StoryEventFunctionImpl_14135f730(callable) : 0;
    return function;
}
}   // namespace f4m_14135f730

// @f4 0x14135f8b0
namespace f4m_14135f8b0 {
void FUN_141360ff0(void* apThis);

void* FUN_14135f8b0(void* apThis)
{
	FUN_141360ff0(apThis);
	return apThis;
}
}   // namespace f4m_14135f8b0

// @f4 0x14135f9b0
namespace f4m_14135f9b0 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    uint8_t unknown010[0x8];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void FUN_1413627f0(Object* object, Source* request, Result* result);

Object* FUN_14135f9b0(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    FUN_1413627f0(object, &request, &result);
    return object;
}
}   // namespace f4m_14135f9b0

// @f4 0x14135fa40
namespace f4m_14135fa40 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14135fa40(Arg* b, Arg* c, Arg* d);
};

void FUN_1413627f0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14135fa40(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1413627f0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fa40

// @f4 0x14135fa60
namespace f4m_14135fa60 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    uint8_t unknown00c[0x4];
    void* unknown010;
    void* unknown018;
    int unknown020;
};

struct Result {
    int unknown000;
};

void FUN_1413628b0(Object* object, Source* request, Result* result);

Object* FUN_14135fa60(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;

    Result result;
    FUN_1413628b0(object, &request, &result);
    return object;
}
}   // namespace f4m_14135fa60

// @f4 0x14135fae0
namespace f4m_14135fae0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14135fae0(Arg* b, Arg* c, Arg* d);
};

void FUN_1413628b0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14135fae0(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1413628b0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fae0

// @f4 0x14135fb00
namespace f4m_14135fb00 {
void FUN_141361160(void* apThis);

void* FUN_14135fb00(void* apThis)
{
	FUN_141361160(apThis);
	return apThis;
}
}   // namespace f4m_14135fb00

// @f4 0x14135fc00
namespace f4m_14135fc00 {
void FUN_141361220(void* apThis);

void* FUN_14135fc00(void* apThis)
{
	FUN_141361220(apThis);
	return apThis;
}
}   // namespace f4m_14135fc00

// @f4 0x14135fd00
namespace f4m_14135fd00 {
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

void FUN_141362ac0(Object* object, Source* request, Result* result);

Object* FUN_14135fd00(Object* object, const Source* source)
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
    FUN_141362ac0(object, &request, &result);
    return object;
}
}   // namespace f4m_14135fd00

// @f4 0x14135fda0
namespace f4m_14135fda0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14135fda0(Arg* b, Arg* c, Arg* d);
};

void FUN_141362ac0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14135fda0(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362ac0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fda0

// @f4 0x14135fdc0
namespace f4m_14135fdc0 {
extern "C" void FUN_141362b80(void* self, void* src, void* out);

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

extern "C" void* FUN_14135fdc0(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    FUN_141362b80(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_14135fdc0

// @f4 0x14135fe50
namespace f4m_14135fe50 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14135fe50(Arg* b, Arg* c, Arg* d);
};

void FUN_141362b80(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14135fe50(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362b80(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fe50

// @f4 0x14135fe70
namespace f4m_14135fe70 {
extern "C" void FUN_141362c40(void* self, void* src, void* out);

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

extern "C" void* FUN_14135fe70(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    FUN_141362c40(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_14135fe70

// @f4 0x14135ff00
namespace f4m_14135ff00 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14135ff00(Arg* b, Arg* c, Arg* d);
};

void FUN_141362c40(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14135ff00(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362c40(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135ff00

// @f4 0x14135ff20
namespace f4m_14135ff20 {
extern "C" void FUN_141362d00(void* self, void* src, void* out);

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

extern "C" FUN_14135ff20_Dst* FUN_14135ff20(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    FUN_141362d00(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_14135ff20

// @f4 0x14135ffa0
namespace f4m_14135ffa0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14135ffa0(Arg* b, Arg* c, Arg* d);
};

void FUN_141362d00(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14135ffa0(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_141362d00(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135ffa0

// @f4 0x14135ffc0
namespace f4m_14135ffc0 {
extern "C" void FUN_141362db0(void* self, void* src, void* out);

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

extern "C" void* FUN_14135ffc0(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    FUN_141362db0(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_14135ffc0
