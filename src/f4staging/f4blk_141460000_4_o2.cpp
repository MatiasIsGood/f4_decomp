// src/f4staging/f4blk_141460000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141464100
namespace f4m_141464100 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142db5078[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_141464100 {
    uint8_t field00;
    uint8_t unknown01[0x7];
    uint64_t field08;
    SingleSimpleArgumentCallable_141464100(const SingleSimpleArgumentCallable_141464100& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_141464100 {
    const void* vtable;
    SingleSimpleArgumentCallable_141464100 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_141464100(const SingleSimpleArgumentCallable_141464100& source) : vtable(DAT_142db5078), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_141464100(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_141464100& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_141464100 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_141464100));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_141464100(callable) : 0;
    return function;
}
}   // namespace f4m_141464100

// @f4 0x141464d20
namespace f4m_141464d20 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142db5078[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_141464d20 {
    uint8_t field00;
    uint8_t unknown01[0x7];
    uint64_t field08;
    SingleSimpleArgumentCallable_141464d20(const SingleSimpleArgumentCallable_141464d20& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_141464d20 {
    const void* vtable;
    SingleSimpleArgumentCallable_141464d20 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_141464d20(const SingleSimpleArgumentCallable_141464d20& source) : vtable(DAT_142db5078), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_141464d20(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_141464d20& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_141464d20 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_141464d20));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_141464d20(callable) : 0;
    return function;
}
}   // namespace f4m_141464d20

// @f4 0x141464dd0
namespace f4m_141464dd0 {
struct Item;
struct Visitor;

uint32_t FUN_14145fce0(Visitor* visitor, Item* item);

struct ItemArray
{
    Item** entries;
    uint8_t reserved[8];
    uint32_t count;

    Item** GetIterator(uint32_t index)
    {
        Item** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t FUN_141464dd0(Visitor* visitor);
};

// Calls the visitor on each item; stops at the first result other than 1 and returns it.
uint32_t ItemArray::FUN_141464dd0(Visitor* visitor)
{
    Item** begin = GetIterator(0);
    Item** end = GetIterator(count);
    Item** current = begin;
    uint32_t result = 1;
    while (current != end)
    {
        result = FUN_14145fce0(visitor, *current);
        if (result != 1)
        {
            break;
        }
        ++current;
    }
    return result;
}
}   // namespace f4m_141464dd0

// @f4 0x141464e40
namespace f4m_141464e40 {
struct Item;
struct Record;

struct RecordFactory
{
    typedef Record* (*CreateRecord)(RecordFactory*, uint32_t, Item*);
    CreateRecord* dispatch;
};

struct RecordSink
{
    typedef void (*StoreRecord)(RecordSink*, Record*);
    StoreRecord* dispatch;
};

struct VisitorServices
{
    unsigned char state[0x208];
    RecordFactory* factory;
    void* registry;
    RecordSink* sink;
};

struct RecordVisitor
{
    VisitorServices* services;

    void Visit(Item* item)
    {
        RecordFactory* factory = services->factory;
        Record* record = factory->dispatch[7](factory, 0xa0, item);
        RecordSink* sink = services->sink;
        sink->dispatch[33](sink, record);
    }
};

struct ItemArray
{
    Item** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Item** GetIterator(uint32_t index) const
    {
        Item** position = 0;
        if (count)
        {
            position = entries + index;
        }
        return position;
    }
};

uint32_t FUN_141464e40(const ItemArray* items, RecordVisitor* visitor)
{
    Item** begin = items->GetIterator(0);
    Item** end = items->GetIterator(items->count);
    for (; begin != end; ++begin)
    {
        visitor->Visit(*begin);
    }
    return 1;
}
}   // namespace f4m_141464e40
