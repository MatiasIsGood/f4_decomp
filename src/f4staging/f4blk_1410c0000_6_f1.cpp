// src/f4staging/f4blk_1410c0000_6_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410c6370
namespace f4m_1410c6370 {
// FUN_1410c6370: releases the two references held by the owner and reports
// one of them to the global tracking state.  // src: reasoned name

extern "C" void FUN_1410c7810(void* handle);
extern "C" void FUN_141b0f450(uint8_t* tracking, int* state);
extern "C" void FUN_141b0f2e0(uint8_t* tracking, void* handle, int flags);

extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct TrackedHandle {
    virtual void destroy();
    virtual void release();
    volatile long refCount;
};

struct Owner {
    TrackedHandle* resource;
    uint64_t reserved;
    void* handle;
};

void FUN_1410c6370(Owner* self)
{
    char dummy[8];
    char* pd = dummy;
    (void)pd;
    void* handle = self->handle;
    if (handle) {
        FUN_1410c7810(handle);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, handle, 0);
    }
    TrackedHandle* resource = self->resource;
    if (resource) {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            resource->release();
    }
}
}   // namespace f4m_1410c6370
