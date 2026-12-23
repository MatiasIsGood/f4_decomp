#include "f4_common.h"
#include <memory>

struct MemoryManager
{
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c66988;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper and returns the wrapper.
Callback* FUN_14021e490(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c66988;
    object->closure = closure;
    callback->implementation = object;
    return callback;
}

