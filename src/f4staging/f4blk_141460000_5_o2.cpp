// src/f4staging/f4blk_141460000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141465ef0
namespace f4m_141465ef0 {
// Installs a cached callback by allocating a _Func_impl-style wrapper for a
// lambda closure.  src: RTTI (vtable of std::_Func_impl over
// <lambda_20bd48cc4695620b1b9bf55287c67586>)
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142db4f78[];
void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* allocator, uint32_t bytes, uint32_t alignment);
}

typedef volatile uint32_t shared_word;

struct CallableObj {
    uint64_t callable0;
    uint64_t callable1;
};

struct FuncImplStorage {
    void* vftable;
    CallableObj callable;
    void* allocator;
};

struct CallbackHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImplStorage* callback;
};

void FUN_141465ef0(CallbackHolder* self, CallableObj* closure)
{
    CallbackHolder* holder = self;
    CallableObj* captured = closure;
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    const uint32_t bytes = sizeof(FuncImplStorage);
    FuncImplStorage* stored = static_cast<FuncImplStorage*>(FUN_141b13f70(heap, bytes, bytes - 0x18));
    if (stored) {
        stored->vftable = &DAT_142db4f78;
        stored->callable = *captured;
        holder->callback = stored;
    } else {
        holder->callback = nullptr;
    }
    (void)scratch;
}
}   // namespace f4m_141465ef0
