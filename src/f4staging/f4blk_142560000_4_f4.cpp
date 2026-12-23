// src/f4staging/f4blk_142560000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142564d50
namespace f4m_142564d50 {
extern const void* const DAT_142c496c8[];

// BSTArrayBase::SetAllocSize
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, unsigned int capacity,
                   unsigned int newCapacity, unsigned int itemSize);

// The allocator functor for the length of one call. When it goes out of scope the functor's destructor
// leaves the table of its base class (BSTArrayBase::IAllocatorFunctor, at DAT_142c496c8) in the object.
template <class Allocator>
struct BSTArrayAllocatorFunctorScope {
    BSTArrayAllocatorFunctorScope(Allocator* allocator) : functor(allocator) {}
    ~BSTArrayAllocatorFunctorScope() { *reinterpret_cast<const void* const**>(&functor) = DAT_142c496c8; }

    BSTArrayAllocatorFunctor<Allocator> functor;
};

class ScrapHeap;

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }
    unsigned int GetSize() const { return size; }

    const T* begin() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data);
        }
        return pResult;
    }

    const T* end() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data) + size;
        }
        return pResult;
    }

    // Makes sure there is room for the given number of elements.
    bool Reserve(unsigned int uiCount)
    {
        if (capacity < uiCount) {
            BSTArrayAllocatorFunctorScope<Allocator> scope(this);
            return FUN_141b10f40(this, scope.functor, capacity, uiCount, sizeof(T));
        }
        return true;
    }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctorScope<Allocator> scope(this);
        unsigned int uiIndex = capacity;
        uiIndex = BSTArrayBase::AddUninitialized(scope.functor, uiIndex, sizeof(T));
        return uiIndex;
    }

    unsigned int Add(const T& arValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF) {
            new (GetData() + uiIndex) T(arValue);
        }
        return uiIndex;
    }

    template <class T2, class Allocator2>
    bool AppendTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSNavmesh;

// A vertex of a navmesh, named by the mesh and the vertex's index in it.
struct BSFastNavmeshVertHandle {
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle& arOther) : pNavmesh(arOther.pNavmesh), usVertex(arOther.usVertex) {}

    BSNavmesh* pNavmesh;
    unsigned short usVertex;
};

// src: PC_PDB_2019 0x142564d50
template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = true;
    if (arDestArray.Reserve(arDestArray.GetSize() + GetSize())) {
        const T* pIter = begin();
        const T* pEnd = end();
        for (; pIter != pEnd; ++pIter) {
            arDestArray.Add(*pIter);
        }
    } else {
        bResult = false;
    }
    return bResult;
}

template bool BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshVertHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>&) const;
}   // namespace f4m_142564d50
