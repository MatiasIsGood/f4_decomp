// src/f4staging/f4blk_141330000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141334010
namespace f4m_141334010 {
extern char DAT_142d907a8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_141334010(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d907a8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141334010

// @f4 0x141334090
namespace f4m_141334090 {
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

extern char DAT_142d8dce0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141334090(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141334090

// @f4 0x141334110
namespace f4m_141334110 {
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

extern char DAT_142d90778;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141334110(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d90778;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141334110

// @f4 0x141334190
namespace f4m_141334190 {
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

extern char DAT_142d907d8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141334190(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d907d8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141334190

// @f4 0x141334210
namespace f4m_141334210 {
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

extern char DAT_142d90790;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141334210(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d90790;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141334210

// @f4 0x1413342c0
namespace f4m_1413342c0 {
// A stored callback target keeps its callable and allocator in a heap block taken
// from the engine's per-thread scrap memory.  src: RTTI (the block's vtable is
// std::_Func_impl with BSTThreadScrapSTLAllocator and a BSScrapArray argument).

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142d90848[];

extern "C" void FUN_141b0f450(void* memory, uint32_t* state);
extern "C" void* FUN_141b0e470(void* memory);
extern "C" void* FUN_141b13f70(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0e470(&DAT_1438cc980);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(FUN_141b13f70(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The three words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
    void* third;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&DAT_142d90848), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void FUN_1413342c0(ScrapFunctionHolder* holder, const ScrapFunctionTarget* target, ScrapFunctionAllocator<void> given)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*target, given);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = given;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*target, allocator);
    }
    holder->impl = impl;
}
}   // namespace f4m_1413342c0

// @f4 0x141334390
namespace f4m_141334390 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90848;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_5016f41b {
    explicit ScriptArrayCallbackImpl_5016f41b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90848), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_5016f41b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_5016f41b));
    function->impl = new (block) ScriptArrayCallbackImpl_5016f41b(*lambda);
}
}   // namespace f4m_141334390

// @f4 0x141334500
namespace f4m_141334500 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141334500(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141334500

// @f4 0x141334640
namespace f4m_141334640 {
extern char DAT_142d907f0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141334640(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907f0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334640

// @f4 0x141334680
namespace f4m_141334680 {
extern char DAT_142d907c0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141334680(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907c0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334680

// @f4 0x1413346c0
namespace f4m_1413346c0 {
extern char DAT_142d907a8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413346c0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907a8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413346c0

// @f4 0x141334700
namespace f4m_141334700 {
extern char DAT_142d90778;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141334700(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90778;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334700

// @f4 0x141334740
namespace f4m_141334740 {
extern char DAT_142d907d8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141334740(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907d8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334740

// @f4 0x141334780
namespace f4m_141334780 {
extern char DAT_142d90790;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141334780(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90790;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334780

// @f4 0x141334830
namespace f4m_141334830 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142d90478[];
extern unsigned char DAT_142d904c8[];
void FUN_1426ed160(void*, Object2*, void*, void*);

Object* FUN_141334830(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4, int apArg5)
{
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_142d90478;
    apArg1->m10 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        FUN_1426ed160(apArg2->m0, apArg2, apArg3, apArg4);
    }
    apArg1->m18 = apArg3;
    apArg1->m28 = apArg5;
    apArg1->m20 = apArg4;
    apArg1->m0 = DAT_142d904c8;
    return apArg1;
}
}   // namespace f4m_141334830

// @f4 0x1413348d0
namespace f4m_1413348d0 {
// src: RTTI / vtable symbols in the executable
extern void* DAT_142d90478;
extern void* DAT_142d90518;

struct BSFixedString { void* unk00; };
extern "C" void FUN_141b41d70(BSFixedString* self, const BSFixedString* src);
extern "C" void FUN_1426ed160(void* object);

struct EventData {
    void*    vtable;
    uint32_t unk08;
    uint8_t  unk0c[4];
    void*    source;
    void*    target;
    void*    unk20;
    uint32_t unk28;
    uint8_t  unk2c[4];
    BSFixedString name;
    BSFixedString value;
};

EventData* FUN_1413348d0(EventData* self, void** arg2, void* arg3, void* arg4,
                         uint32_t arg5, const BSFixedString* arg6, const BSFixedString* arg7)
{
    uint32_t* p = (uint32_t*)self + 2;
    *p = 0;
    self->vtable = &DAT_142d90478;
    self->source = *arg2;
    if (*arg2)
        FUN_1426ed160(*arg2);
    self->unk28 = arg5;
    self->target = arg3;
    self->vtable = &DAT_142d90518;
    self->unk20 = arg4;
    FUN_141b41d70(&self->name, arg6);
    FUN_141b41d70(&self->value, arg7);
    return self;
}
}   // namespace f4m_1413348d0

// @f4 0x141334960
namespace f4m_141334960 {
void FUN_141b41ca0(char*);
extern char DAT_142d90518[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141334960(char* p0)
{
    *reinterpret_cast<uint32_t*>(((p0 + 0x30) - 0x28)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x20)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x18)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((p0 + 0x30) - 0x8)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x30)) = DAT_142d90518;
    FUN_141b41ca0((p0 + 0x30));
    FUN_141b41ca0((p0 + 0x38));
    return p0;
}
}   // namespace f4m_141334960

// @f4 0x1413349e0
namespace f4m_1413349e0 {
// The event-data vtable.  src: RTTI (??_7LOSEventData@Internal@GameScript@@6B@)
extern "C" uint8_t DAT_142d90478[];

// Locks the referenced object while the event is built.  src: traced callee
extern "C" void FUN_1426ed160(void* object);

// The reference holder passed by the caller.  src: reasoned name
struct ObjectRef {
    void* m_pObject00;  // +0x00
};

// The line-of-sight event data.  src: RTTI (LOSEventData)
struct LOSEventData {
    void* m_pVtable;      // 0x00
    uint32_t m_field08;   // 0x08
    uint32_t m_pad0c;     // 0x0c
    void* m_pField10;     // 0x10
    void* m_pField18;     // 0x18
    void* m_pField20;     // 0x20
    uint32_t m_field28;   // 0x28
};

// src: reasoned name — initialises a line-of-sight event from its arguments.
LOSEventData* FUN_1413349e0(LOSEventData* self, ObjectRef* ref, void* arg3, void* arg4,
                            uint32_t arg5)
{
    uint32_t& field08 = self->m_field08;
    field08 = 0;

    self->m_pVtable = DAT_142d90478;

    self->m_pField10 = ref->m_pObject00;
    if (ref->m_pObject00 != NULL)
        FUN_1426ed160(ref->m_pObject00);

    self->m_pField18 = arg3;
    self->m_pField20 = arg4;
    self->m_field28 = arg5;
    return self;
}
}   // namespace f4m_1413349e0

// @f4 0x141334a40
namespace f4m_141334a40 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_141334a40 {
    virtual ~RefCountedItem_141334a40();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_141334a40 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141334a40(RefCountedItemArray_141334a40* array)
{
    RefCountedItem_141334a40** items = static_cast<RefCountedItem_141334a40**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_141334a40* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_141334a40

// @f4 0x141334b30
namespace f4m_141334b30 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_141334b30();
};

void ObjectStub::FUN_141334b30()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_141334b30

// @f4 0x141334ba0
namespace f4m_141334ba0 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141334ba0(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141334ba0

// @f4 0x141334bc0
namespace f4m_141334bc0 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141334bc0(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141334bc0

// @f4 0x141334be0
namespace f4m_141334be0 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141334be0(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141334be0

// @f4 0x141334c00
namespace f4m_141334c00 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141334c00(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141334c00

// @f4 0x141334c20
namespace f4m_141334c20 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141334c20(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141334c20

// @f4 0x141334c40
namespace f4m_141334c40 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141334c40(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141334c40

// @f4 0x141334c70
namespace f4m_141334c70 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_141334c70(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141334c70

// @f4 0x141334cc0
namespace f4m_141334cc0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_141334cc0();
};

void ObjectStub::FUN_141334cc0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_141334cc0

// @f4 0x141334d20
namespace f4m_141334d20 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141334d50(uint64_t);

uint64_t FUN_141334d20(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x38));
    FUN_141b41e60(arg1 + 0x30);
    return FUN_141334d50(arg1);
}
}   // namespace f4m_141334d20

// @f4 0x141334d50
namespace f4m_141334d50 {
extern uint8_t DAT_142d90478[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_1426ebfa0(uint64_t);
extern uint32_t FUN_1426ed210(uint64_t);

void FUN_141334d50(uint64_t *argument1)
{
  int64_t value1;
  int value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d90478);
  if (value1 != 0) {
    value2 = FUN_1426ed210((uint64_t)(value1));
    if (value2 == 0) {
      FUN_1426ebfa0((uint64_t)(value1));
      if (DAT_1438cce00 != 2) {
        FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
      }
      FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
      return;
    }
  }
  return;
}
}   // namespace f4m_141334d50

// @f4 0x141334dd0
namespace f4m_141334dd0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_141334dd0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_141334dd0

// @f4 0x141334e10
namespace f4m_141334e10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1426ed160(char*);
uint32_t FUN_1426ed210(char*);
void FUN_1426ebfa0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141334e10(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (arg1 != 0) {
            FUN_1426ed160(arg1);
        }
        *reinterpret_cast<char**>(arg0) = arg1;
        if (value1 != 0) {
            uint32_t result3 = FUN_1426ed210(value1);
            if (result3 == 0) {
                FUN_1426ebfa0(value1);
                int value5 = DAT_1438cce00;
                if (value5 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(value1, false);
            }
        }
    }
    return arg0;
}
}   // namespace f4m_141334e10

// @f4 0x141334f30
namespace f4m_141334f30 {
namespace std
{
    // The standard bad-function-call handler.  src: CRT
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

// The stored callback object.  src: reasoned name
struct Callback
{
    virtual void Slot00();  // 0x00
    virtual void Slot08();  // 0x08
    virtual void Invoke(int a2, unsigned char& a3, void*& a4, void*& a5);  // 0x10
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x18];
    Callback* m_p18;  // 0x18
};

// Invokes the stored callback with the forwarded arguments.
// src: reasoned name
void FUN_141334f30(Self* self, int a2, unsigned char a3, void* a4, void* a5)
{
    if (self->m_p18 == NULL)
        std::_Xbad_function_call();

    self->m_p18->Invoke(a2, a3, a4, a5);
}
}   // namespace f4m_141334f30

// @f4 0x141334f70
namespace f4m_141334f70 {
struct ObjectPool;

struct RefCounted
{
    void** vtable;
    long count;
};

struct Holder
{
    uint64_t value;
};
extern int32_t DAT_1438cce00;
extern ObjectPool DAT_1438cc980;
void FUN_141b0f450(ObjectPool*,int32_t*);
void FUN_141b0f2e0(ObjectPool*,void*,uint32_t);

Holder* FUN_141334f70(Holder* holder, int flags)
{
    RefCounted* object = (RefCounted*)holder->value;
    if (object != nullptr)
    {
        if (_InterlockedDecrement(&object->count) == 0)
            ((void (*)(RefCounted*, int))object->vtable[0])(object, 1);
    }

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
        FUN_141b0f2e0((ObjectPool*)&DAT_1438cc980, holder, false);
    }

    return holder;
}
}   // namespace f4m_141334f70

// @f4 0x141334fe0
namespace f4m_141334fe0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141334fe0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141334fe0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141334fe0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141334fe0* CachedErrorMessageImpl141334fe0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141334fe0
