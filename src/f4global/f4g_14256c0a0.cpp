#include "f4_common.h"
#include "BSTArray.h"

void FUN_141b10fd0(BSTArrayHeapAllocator& allocator);
void FUN_141b10d00(BSTArrayBase& base);
void FUN_141b11250(BSTArrayHeapAllocator& allocator);
void FUN_141b10fc0(BSTArrayBase& base);
bool FUN_141b10d50(BSTArrayBase& base,
    const BSTArrayBase::IAllocatorFunctor& functor, unsigned int reserveSize,
    unsigned int itemSize);

// Delegate base construction and cleanup to the engine using the shared layouts.
class BSTArrayHeapStorage : public BSTArrayHeapAllocator
{
protected:
    BSTArrayHeapStorage() { FUN_141b10fd0(*this); }
    ~BSTArrayHeapStorage() { FUN_141b11250(*this); }
};

class BSTArrayStorageBase : public BSTArrayBase
{
protected:
    BSTArrayStorageBase() { FUN_141b10d00(*this); }
    ~BSTArrayStorageBase() { FUN_141b10fc0(*this); }

    bool InitialReserve(const IAllocatorFunctor& functor, unsigned int reserveSize, unsigned int itemSize)
    {
        return FUN_141b10d50(*this, functor, reserveSize, itemSize);
    }
};

// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

template <class T, class Allocator>
class BSTArray;

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapStorage, public BSTArrayStorageBase
{
public:
    explicit BSTArray(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x14256c0a0
template <>
BSTArray<int, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
{
    FunctorScope<BSTArrayHeapAllocator> scope(this);
    InitialReserve(scope.functor, aiReserveSize, sizeof(int));
}
