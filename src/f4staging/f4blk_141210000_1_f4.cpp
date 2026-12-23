// src/f4staging/f4blk_141210000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141211320
namespace f4m_141211320 {
// Stand-in for the CombatPath base (src: RTTI); its destructor is FUN_1411d8ee0.
class CombatPathBase_FUN_1411d8ee0
{
public:
    virtual ~CombatPathBase_FUN_1411d8ee0();

    char pad08[0xc];
    uint32_t state;             // 0x14
};

class RefObject_1411211320
{
public:
    virtual ~RefObject_1411211320();
    volatile long refCount;     // 0x08
};

class CombatPath;
class CombatPathRequestFlyingAttack;
class CombatPathDestinationNone;

void FUN_1411d9840(void* path);

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_FUN_1411d8ee0
{
public:
    virtual ~CombatPathT();

    char pad18[0x28];
    RefObject_1411211320* shared;   // 0x40
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT()
{
    if (state - 1 <= 3)
        FUN_1411d9840(this);
    RefObject_1411211320* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}

template class CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>;
}   // namespace f4m_141211320

// @f4 0x141211ad0
namespace f4m_141211ad0 {
// src: PC_PDB_2019 0x141211ad0
// CombatPathRequestWeightedMultiGoal::~CombatPathRequestWeightedMultiGoal() (Game/AI/Combat/CombatPathUtilities.cpp):
// frees the goal costs, then the multi-goal request part (releases its goals).

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// The goals a request refers to (reduced: reference count at +8, deleted through the virtual destructor).
class CombatPathGoals141211ad0
{
public:
    virtual ~CombatPathGoals141211ad0();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (CombatPathRequestMultiGoal, reduced)
class CombatPathRequestMultiGoal
{
public:
    BSTSmartPointer<CombatPathGoals141211ad0> spGoals;   // 00
};

// src: PC_PDB_2019 (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal
{
public:
    ~CombatPathRequestWeightedMultiGoal();

    BSTArray<float, BSTArrayHeapAllocator> CostArray;   // 08
};

CombatPathRequestWeightedMultiGoal::~CombatPathRequestWeightedMultiGoal()
{
}
}   // namespace f4m_141211ad0
