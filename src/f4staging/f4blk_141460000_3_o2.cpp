// src/f4staging/f4blk_141460000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141463d10
namespace f4m_141463d10 {
// The stored callable (std::_Func_impl for the captured lambda) lives on the
// thread's scrap heap.  src: RTTI (the lambda's _Func_impl vtable).
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142db52b8[];
void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, unsigned int bytes, unsigned int align);
}

// The two words captured by the lambda.  src: RTTI
struct CapturedState {
    void* first;
    void* second;
};

// The empty per-thread scrap allocator.  src: RTTI
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
};

// One allocated callable: vptr, captured state and the empty allocator.
struct StoredCallback {
    StoredCallback(const CapturedState& value, const ScrapAllocator& alloc)
        : vtable(DAT_142db52b8), captured(value), allocator(alloc)
    {
    }
    void* vtable;
    CapturedState captured;
    ScrapAllocator allocator;
};

struct FUN_141463d10_target {
    void* field0;
    void* field8;
    void* field10;
    StoredCallback* callback;
};

FUN_141463d10_target* FUN_141463d10(FUN_141463d10_target* self, const CapturedState* captured)
{
    __declspec(align(16)) CapturedState value = *captured;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), 0x20, 8);
    if (memory)
        self->callback = new (memory) StoredCallback(value, ScrapAllocator());
    else
        self->callback = 0;
    return self;
}
}   // namespace f4m_141463d10
