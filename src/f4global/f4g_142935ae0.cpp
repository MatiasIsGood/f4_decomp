#include "f4_common.h"
#include "BSTArray.h"

void FUN_141b10d00(void* pThis);
void FUN_141b10fd0(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { FUN_141b10fd0(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { FUN_141b10d00(this); }
};

template <class T, class Allocator>
class BSTArray : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x142935ae0
template class BSTArray<short, BSTArrayHeapAllocator>;
