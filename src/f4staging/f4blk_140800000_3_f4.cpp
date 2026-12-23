// src/f4staging/f4blk_140800000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140803b40
namespace f4m_140803b40 {
// src: PC_PDB_2019 0x140803b40
// bool AnimationSystemUtils::IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager>&,
// const BSTSmallArray<SubgraphHandle,2>&, const IO_TASK_PRIORITY&) (Shared/Animation/AnimationSystemUtils.cpp):
// true when there is nothing to check; otherwise asks every behaviour graph of the manager whether the sub-graphs
// are loaded (the query starts out true).

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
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

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    bool empty() const { return this->size == 0; }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    uint64_t uiHandle;
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
};

// The sub-behaviour "loaded" query (anonymous namespace in the original).
struct SubBehaviorLoadedQueryFunctor140803b40
{
    SubBehaviorLoadedQueryFunctor140803b40(const BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arHandles,
                                           const IO_TASK_PRIORITY& arePriority)
        : HandlesA(arHandles), ePriority(arePriority), bResult(true)
    {
    }

    BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> > HandlesA;   // 00
    IO_TASK_PRIORITY ePriority;                                            // 20
    bool bResult;                                                          // 24
};

// src: PC_PDB_2019 (AnimationSystemUtils::VisithkbGraphFunctor<F>)
template <class F>
struct VisithkbGraphFunctor
{
    F* pFunctor;
};

// src: PC_PDB_2019 (BSAnimationGraphManager)
class BSAnimationGraphManager
{
public:
    // ForEachAnimationGraph<VisithkbGraphFunctor<SubBehaviorLoadedQueryFunctor> >
    void FUN_140804900(VisithkbGraphFunctor<SubBehaviorLoadedQueryFunctor140803b40>& arFunctor);
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (AnimationSystemUtils)
namespace AnimationSystemUtils {

bool IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager,
                               const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA,
                               const IO_TASK_PRIORITY& arePriorityC)
{
    bool bLoaded = arSubGraphHandleA.empty();
    if (!bLoaded && arspGraphManager) {
        SubBehaviorLoadedQueryFunctor140803b40 query(arSubGraphHandleA, arePriorityC);
        VisithkbGraphFunctor<SubBehaviorLoadedQueryFunctor140803b40> visitor = { &query };
        arspGraphManager->FUN_140804900(visitor);
        bLoaded = query.bResult;
    }
    return bLoaded;
}

}   // namespace AnimationSystemUtils
}   // namespace f4m_140803b40

// @f4 0x140803cc0
namespace f4m_140803cc0 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString* str);

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }
    ~BSFixedString();

    const char* data;
};

struct LookupResult
{
    void* first;
    void* second;
};

struct MatchedTarget
{
    void* first;
    void* second;
    float unk10;
    float unk14;
    uint32_t unk18;
};

struct TargetItem
{
    void* unk00;
    uint8_t keyData;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint32_t unk0C;
    uint8_t lookupData;
};

bool FUN_14002aec0(uint8_t* key, void* context, BSFixedString* name);
bool FUN_14160e970(void* manager, uint8_t* data, BSFixedString* name, LookupResult* result);
extern void* DAT_1458d0770;

// Visitor capture: found flag, lookup context and the target to fill.
struct TargetVisitor
{
    bool* found;
    void* context;
    MatchedTarget* target;

    int FUN_140803cc0(TargetItem* item);
};

// Resolves the item's name and lookup data; on success fills the target and stops the visit.
int TargetVisitor::FUN_140803cc0(TargetItem* item)
{
    BSFixedString name;
    LookupResult result;
    result.first = 0;
    result.second = 0;
    *found = FUN_14002aec0(&item->keyData, context, &name) && FUN_14160e970(DAT_1458d0770, &item->lookupData, &name, &result);
    if (*found)
    {
        target->first = result.first;
        target->second = result.second;
        target->unk14 = 1.0f;
        target->unk10 = 1.0f;
        target->unk18 = 0;
    }
    return *found ? 0 : 1;
}
}   // namespace f4m_140803cc0
