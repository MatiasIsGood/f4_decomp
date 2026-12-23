#include "f4_common.h"
#include <intrin.h>

class Shared_1416484f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct Entry_1416484f0
{
    Entry_1416484f0() throw() : ptr(0) {}

    Shared_1416484f0* ptr;
    uint32_t value;
    uint32_t pad;
};

inline void* operator new(size_t, void* p) throw() { return p; }

void FUN_1414d7200(void* allocator, void* array, int elemSize);
extern char DAT_14382a4d0;

struct Array_1416484f0
{
    Entry_1416484f0* data;      // 0x00
    uint32_t pad08;
    uint32_t capacityAndFlags;  // 0x0c

    uint16_t* FUN_1416484f0(uint16_t* outSize, Shared_1416484f0* ptr, uint32_t value);
};

uint16_t* Array_1416484f0::FUN_1416484f0(uint16_t* outSize, Shared_1416484f0* ptr, uint32_t value)
{
    int* sizePtr = (int*)&pad08;
    *outSize = (uint16_t)*sizePtr;
    if (*sizePtr == (int)(capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, this, 0x10);
    new (&data[*sizePtr]) Entry_1416484f0();
    Entry_1416484f0* e = &data[*sizePtr];
    ++*sizePtr;
    Shared_1416484f0* old = e->ptr;
    if (old && old != ptr)
        old->Release();
    e->ptr = ptr;
    e->value = value;
    return outSize;
}
