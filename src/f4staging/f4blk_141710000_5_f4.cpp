// src/f4staging/f4blk_141710000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141715420
namespace f4m_141715420 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t DAT_146a8c9c0;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_141715420(uint64_t a1,int64_t *a2)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x73);
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 6));
        v1 = (int *)(v3 + 6);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace f4m_141715420

// @f4 0x141715f20
namespace f4m_141715f20 {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();
extern void FUN_141713670(void*) throw();

struct Table_141715fb0
{
    ~Table_141715fb0() { FUN_141713670(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder_141715fb0 : BSTArrayHeapAllocator
{
    ~AllocHolder_141715fb0() { FUN_141b11250(this); }
};

struct BaseHolder_141715fb0 : BSTArrayBase
{
    ~BaseHolder_141715fb0() { FUN_141b10fc0(this); }
};

struct Array_141715fb0 : AllocHolder_141715fb0, BaseHolder_141715fb0
{
    ~Array_141715fb0()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton_141715fb0
{
    uint8_t unk00[0x10];
    Table_141715fb0 table;
    Array_141715fb0 array;
};

extern Singleton_141715fb0* DAT_145b03590;

void FUN_141715f20()
{
    Singleton_141715fb0* instance = DAT_145b03590;
    if (instance)
    {
        instance->~Singleton_141715fb0();
        DAT_145b03590 = 0;
    }
}
}   // namespace f4m_141715f20

// @f4 0x141715fb0
namespace f4m_141715fb0 {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();
extern void FUN_141713670(void*) throw();

struct Table_141715fb0
{
    ~Table_141715fb0() { FUN_141713670(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder_141715fb0 : BSTArrayHeapAllocator
{
    ~AllocHolder_141715fb0() { FUN_141b11250(this); }
};

struct BaseHolder_141715fb0 : BSTArrayBase
{
    ~BaseHolder_141715fb0() { FUN_141b10fc0(this); }
};

struct Array_141715fb0 : AllocHolder_141715fb0, BaseHolder_141715fb0
{
    ~Array_141715fb0()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton_141715fb0
{
    uint8_t unk00[0x10];
    Table_141715fb0 table;
    Array_141715fb0 array;
};

extern Singleton_141715fb0* DAT_145b03590;

void FUN_141715fb0()
{
    Singleton_141715fb0* instance = DAT_145b03590;
    if (instance)
    {
        instance->~Singleton_141715fb0();
        DAT_145b03590 = 0;
    }
}
}   // namespace f4m_141715fb0
