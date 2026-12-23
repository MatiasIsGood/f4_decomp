// src/f4staging/f4blk_142880000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14288ff60
namespace f4m_14288ff60 {
// A 2D point of the image-space effect.  src: PDB 1.10.155
struct NiPoint2 {
    float x;  // 0x00
    float y;  // 0x04
};

// The functor handed to BSTArrayBase::InitialReserve: the allocator functor's vtable pointer and
// the allocator whose heap block gets reserved.  src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArray<NiPoint2, BSTArrayHeapAllocator>: the allocator's block first, the element count at 0x10.
// src: PDB 1.10.155
struct BSTArrayNiPoint2 {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern const unsigned char DAT_142c4a948[];

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTArray<NiPoint2, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
// src: PDB 1.10.155
BSTArrayNiPoint2* FUN_14288ff60(BSTArrayNiPoint2* array, unsigned int aiReserveSize)
{
    AllocatorFunctor functor;

    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    functor.vftable = DAT_142c4a948;
    functor.allocator = &array->allocator;
    FUN_141b10d50(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 8);
    return array;
}
}   // namespace f4m_14288ff60

// @f4 0x14288ffc0
namespace f4m_14288ffc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14288ee50(void*, int);

void* FUN_14288ffc0(void* apArg1, int apArg2)
{
    FUN_14288ee50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14288ffc0
