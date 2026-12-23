// src/f4staging/f4blk_141420000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1414212b0
namespace f4m_1414212b0 {
class ScrapHeap;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

// std::_Func_impl<lambda, BSTThreadScrapSTLAllocator<void>, void, ExtraDataList&> vtable
extern const void* DAT_142db0ea8[];

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

// Values captured by the extra-data callback lambda.
struct ExtraDataCapture {
    BSFixedString name;
    void* value;
};

// Per-thread scrap allocator used by the callback.
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
    void* Allocate(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), size, 8);
    }
};

// Heap-stored callable: vtable, the lambda and its allocator.
struct ExtraDataFunctionImpl {
    const void* const* vtable;
    ExtraDataCapture callee;
    ScrapAllocator allocator;

    ExtraDataFunctionImpl(const ExtraDataCapture& capture, const ScrapAllocator& source = ScrapAllocator())
        : vtable(DAT_142db0ea8), callee(capture), allocator(source) {}
};

// Function object with three words of inline space and the implementation pointer.
struct ExtraDataFunction {
    void* space[3];
    ExtraDataFunctionImpl* impl;

    void FUN_1414212b0(const ExtraDataCapture& capture);
};

// Stores the lambda on the thread's scrap heap (it does not fit the inline space).
void ExtraDataFunction::FUN_1414212b0(const ExtraDataCapture& capture) {
    ScrapAllocator allocator;
    void* memory = allocator.Allocate(sizeof(ExtraDataFunctionImpl));
    impl = memory ? ::new (memory) ExtraDataFunctionImpl(capture) : 0;
}
}   // namespace f4m_1414212b0
