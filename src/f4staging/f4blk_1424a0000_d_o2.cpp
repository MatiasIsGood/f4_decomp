// src/f4staging/f4blk_1424a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1424ad090
namespace f4m_1424ad090 {
struct Entry_1424ad090
{
    char data[24];
};


class Holder_1424ad090
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;         // 0x08
    char pad10[0x18];
    Entry_1424ad090* entries;       // 0x28
    char pad30[8];
    uint32_t count;                 // 0x38
};

struct Handle_1424ad090
{
    void* object;                   // 0x00
    uint16_t index;                 // 0x08
};

bool FUN_14250edb0(void* object, Holder_1424ad090** out);

Entry_1424ad090* FUN_1424ad090(Handle_1424ad090* handle)
{
    Entry_1424ad090* result = 0;
    Holder_1424ad090* holder = 0;
    if (handle->object && FUN_14250edb0(handle->object, &holder))
    {
        if (handle->index < holder->count)
            result = holder->entries + handle->index;
    }
    Holder_1424ad090* p = holder;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace f4m_1424ad090

// @f4 0x1424ad540
namespace f4m_1424ad540 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Part1424ad540;

struct Object1424ad540 {
    uint8_t unk00[0x10];
    uint8_t part[0x8];
};

void FUN_1407462c0(void* part, void* argument);

// Runs the part's update under memory context 0x48.
void FUN_1424ad540(Object1424ad540* object, void* argument)
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x48;
    FUN_1407462c0(object->part, argument);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_1424ad540
