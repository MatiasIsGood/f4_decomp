// src/f4staging/f4blk_141360000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1413610b0
namespace f4m_1413610b0 {
extern "C" void FUN_1413627f0(void* self, void* src, void* out);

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

extern "C" void* FUN_1413610b0(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    FUN_1413627f0(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413610b0

// @f4 0x141361110
namespace f4m_141361110 {
extern "C" void FUN_1413628b0(void* self, void* src, void* out);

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

extern "C" FUN_14135ff20_Dst* FUN_141361110(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    FUN_1413628b0(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_141361110

// @f4 0x141361160
namespace f4m_141361160 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91be8[];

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

// GameScript StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361160 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361160(const StoryEventArgumentsCallable_141361160& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361160 {
    const void* vtable;
    StoryEventArgumentsCallable_141361160 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361160(const StoryEventArgumentsCallable_141361160& source) : vtable(DAT_142d91be8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct_141361160(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361160& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361160 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361160));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361160(callable) : 0;
    return function;
}
}   // namespace f4m_141361160

// @f4 0x141361220
namespace f4m_141361220 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91ca8[];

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
struct StoryEventArgumentsCallable_141361220 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361220(const StoryEventArgumentsCallable_141361220& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361220 {
    const void* vtable;
    StoryEventArgumentsCallable_141361220 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361220(const StoryEventArgumentsCallable_141361220& source) : vtable(DAT_142d91ca8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361220(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361220& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361220 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361220));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361220(callable) : 0;
    return function;
}
}   // namespace f4m_141361220

// @f4 0x1413612e0
namespace f4m_1413612e0 {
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

Object* FUN_1413612e0(Object* object, const Source* source)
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
}   // namespace f4m_1413612e0

// @f4 0x141361340
namespace f4m_141361340 {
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

extern "C" void* FUN_141361340(void* self, Src_14135fdc0* src)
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
}   // namespace f4m_141361340

// @f4 0x1413613a0
namespace f4m_1413613a0 {
struct ReferenceArgument
{
    uint32_t handle;
    uint32_t formId;

    ReferenceArgument(const ReferenceArgument& source)
        : handle(source.handle), formId(source.formId) {}

};
struct EmptyArgument {};
struct Location;
struct ScriptObject;

struct StoryEventArguments
{
    ReferenceArgument subject;
    ReferenceArgument target;
    EmptyArgument placeholder;
    const Location* location;
    const ScriptObject* context;
    uint32_t condition;

    StoryEventArguments(const StoryEventArguments& source)
        : subject(source.subject), target(source.target), location(source.location),
          context(source.context), condition(source.condition)
    {
    }
};

struct StoryArgumentFunction;
struct ScrapAllocator {};

void FUN_141362c40(StoryArgumentFunction* function, StoryEventArguments arguments,
                   const ScrapAllocator& allocator);

StoryArgumentFunction* FUN_1413613a0(StoryArgumentFunction* function,
                                    const StoryEventArguments& arguments)
{
    ScrapAllocator allocator;
    FUN_141362c40(function, arguments, allocator);
    return function;
}
}   // namespace f4m_1413613a0

// @f4 0x141361400
namespace f4m_141361400 {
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

extern "C" FUN_14135ff20_Dst* FUN_141361400(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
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
}   // namespace f4m_141361400

// @f4 0x141361450
namespace f4m_141361450 {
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

extern "C" void* FUN_141361450(void* self, Src_14135fdc0* src)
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
}   // namespace f4m_141361450

// @f4 0x1413614b0
namespace f4m_1413614b0 {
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

Object* FUN_1413614b0(Object* object, const Source* source)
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
}   // namespace f4m_1413614b0

// @f4 0x141361510
namespace f4m_141361510 {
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

Object* FUN_141361510(Object* object, const Source* source)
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
}   // namespace f4m_141361510

// @f4 0x141361570
namespace f4m_141361570 {
struct Params_141361570
{
    Params_141361570(const Params_141361570& other)
    {
        a = other.a;
        b = other.b;
        c = other.c;
        d = other.d;
        e = other.e;
        f = other.f;
        g = other.g;
    }

    uint32_t a;     // 0x00
    uint32_t b;     // 0x04
    uint32_t c;     // 0x08
    uint32_t d;     // 0x0c
    char pad10[8];
    uint64_t e;     // 0x18
    uint64_t f;     // 0x20
    uint32_t g;     // 0x28
};

struct Result_141361570
{
    void* value;
};

struct Target_141361570;

Target_141361570* FUN_141362ff0(Target_141361570* self, Params_141361570 params, Result_141361570* result);

Target_141361570* FUN_141361570(Target_141361570* self, Params_141361570 params)
{
    Result_141361570 result;
    FUN_141362ff0(self, params, &result);
    return self;
}
}   // namespace f4m_141361570

// @f4 0x1413615d0
namespace f4m_1413615d0 {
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

extern "C" void* FUN_1413615d0(void* self, Src_14135fdc0* src)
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
}   // namespace f4m_1413615d0

// @f4 0x141361630
namespace f4m_141361630 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d920a8[];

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

// GameScript StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361630 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361630(const StoryEventArgumentsCallable_141361630& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361630 {
    const void* vtable;
    StoryEventArgumentsCallable_141361630 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361630(const StoryEventArgumentsCallable_141361630& source) : vtable(DAT_142d920a8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361630(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361630& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361630 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361630));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361630(callable) : 0;
    return function;
}
}   // namespace f4m_141361630

// @f4 0x1413616f0
namespace f4m_1413616f0 {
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
struct StoryEventArgumentsCallable_1413616f0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_1413616f0(const StoryEventArgumentsCallable_1413616f0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_1413616f0 {
    const void* vtable;
    StoryEventArgumentsCallable_1413616f0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_1413616f0(const StoryEventArgumentsCallable_1413616f0& source) : vtable(DAT_142d91e28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_1413616f0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_1413616f0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_1413616f0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_1413616f0));
    function->impl = block ? new (block) StoryEventFunctionImpl_1413616f0(callable) : 0;
    return function;
}
}   // namespace f4m_1413616f0

// @f4 0x1413617a0
namespace f4m_1413617a0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91ce8[];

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

// GameScript StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_1413617a0 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_1413617a0(const StoryEventArgumentsCallable_1413617a0& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_1413617a0 {
    const void* vtable;
    StoryEventArgumentsCallable_1413617a0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_1413617a0(const StoryEventArgumentsCallable_1413617a0& source) : vtable(DAT_142d91ce8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_1413617a0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_1413617a0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_1413617a0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_1413617a0));
    function->impl = block ? new (block) StoryEventFunctionImpl_1413617a0(callable) : 0;
    return function;
}
}   // namespace f4m_1413617a0

// @f4 0x141361860
namespace f4m_141361860 {
// Request settings; the field at 0x10 is not carried over when copied.
struct Settings_141361860
{
    Settings_141361860(const Settings_141361860& other) :
        unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }

    uint32_t unk00; // 0x00
    uint32_t unk04; // 0x04
    uint32_t unk08; // 0x08
    uint32_t unk0C; // 0x0C
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint32_t unk28; // 0x28
};

struct Object_141361860
{
    Object_141361860* FUN_141361860(const Settings_141361860& settings);
    void              FUN_141363370(Settings_141361860* settings, uint32_t* result); // applies a copy of the settings
};

// Applies a copy of the settings and returns this.
Object_141361860* Object_141361860::FUN_141361860(const Settings_141361860& settings)
{
    Settings_141361860 copy(settings);
    uint32_t result;
    FUN_141363370(&copy, &result);
    return this;
}
}   // namespace f4m_141361860

// @f4 0x1413618c0
namespace f4m_1413618c0 {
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

extern "C" FUN_14135ff20_Dst* FUN_1413618c0(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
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
}   // namespace f4m_1413618c0

// @f4 0x141361910
namespace f4m_141361910 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d92028[];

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

// GameScript StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361910 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361910(const StoryEventArgumentsCallable_141361910& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361910 {
    const void* vtable;
    StoryEventArgumentsCallable_141361910 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361910(const StoryEventArgumentsCallable_141361910& source) : vtable(DAT_142d92028), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361910(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361910& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361910 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361910));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361910(callable) : 0;
    return function;
}
}   // namespace f4m_141361910

// @f4 0x1413619d0
namespace f4m_1413619d0 {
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

extern "C" FUN_14135ff20_Dst* FUN_1413619d0(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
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
}   // namespace f4m_1413619d0

// @f4 0x141361a20
namespace f4m_141361a20 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91e68[];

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

// GameScript StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361a20 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361a20(const StoryEventArgumentsCallable_141361a20& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361a20 {
    const void* vtable;
    StoryEventArgumentsCallable_141361a20 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361a20(const StoryEventArgumentsCallable_141361a20& source) : vtable(DAT_142d91e68), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361a20(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361a20& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361a20 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361a20));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361a20(callable) : 0;
    return function;
}
}   // namespace f4m_141361a20

// @f4 0x141361ae0
namespace f4m_141361ae0 {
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
struct StoryEventArgumentsCallable_141361ae0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361ae0(const StoryEventArgumentsCallable_141361ae0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361ae0 {
    const void* vtable;
    StoryEventArgumentsCallable_141361ae0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361ae0(const StoryEventArgumentsCallable_141361ae0& source) : vtable(DAT_142d91da8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct_141361ae0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361ae0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361ae0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361ae0));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361ae0(callable) : 0;
    return function;
}
}   // namespace f4m_141361ae0

// @f4 0x141361b90
namespace f4m_141361b90 {
class BSStorage;

namespace GameScript {
class SuspendedScript {
public:
    bool Save(BSStorage& arStorage) const;
    unsigned char pad00[0x10];
};
}

struct SaveFunctor_141361b90 {
    int operator()(const GameScript::SuspendedScript& arScript)
    {
        bOK = bOK && arScript.Save(*pStorage);
        return bOK ? 1 : 0;
    }
    bool bOK;
    BSStorage* pStorage;
};

struct ScriptArray_141361b90 {
    GameScript::SuspendedScript* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x141361b90
int FUN_141361b90(ScriptArray_141361b90* apArray, SaveFunctor_141361b90* apFunctor)
{
    GameScript::SuspendedScript* pIter = !apArray->uiSize ? 0 : apArray->pData;
    GameScript::SuspendedScript* pEnd = !apArray->uiSize ? 0 : apArray->pData + apArray->uiSize;
    int iResult = 1;
    for (; pIter != pEnd; ++pIter) {
        iResult = (*apFunctor)(*pIter);
        if (iResult != 1)
            break;
    }
    return iResult;
}
}   // namespace f4m_141361b90

// @f4 0x141361c30
namespace f4m_141361c30 {
extern char DAT_142d91a50;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void FUN_141361c30(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d91a50;
    message.lambda = (void**)&capture;
    FUN_141b41ca0(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141361c30

// @f4 0x141361cb0
namespace f4m_141361cb0 {
extern char DAT_142d91a08;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void FUN_141361cb0(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d91a08;
    message.lambda = (void**)&capture;
    FUN_141b41ca0(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141361cb0

// @f4 0x141361d30
namespace f4m_141361d30 {
extern char DAT_142d91a20;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void FUN_141361d30(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d91a20;
    message.lambda = (void**)&capture;
    FUN_141b41ca0(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141361d30

// @f4 0x141361db0
namespace f4m_141361db0 {
extern char DAT_142d91a38;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void FUN_141361db0(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d91a38;
    message.lambda = (void**)&capture;
    FUN_141b41ca0(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141361db0

// @f4 0x141361fe0
namespace f4m_141361fe0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d919d0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141361fe0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d919d0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141361fe0
