// src/f4staging/f4blk_1416f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x1416f4160
namespace f4m_1416f4160 {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinBudget);

struct SpinLockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct QueryKey;
struct QueryResult;

struct RegistryEntry
{
    uint64_t payload[9];
};

bool FUN_1416f5430(const RegistryEntry* entry, const QueryKey* key);
bool FUN_1416fce30(const RegistryEntry* entry, QueryResult* result);

struct EntryRegistry
{
    RegistryEntry* entries;

    RegistryEntry* At(size_t index)
    {
        RegistryEntry* base = entries;
        return base + index;
    }
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
    void* allocator;
    void* owner;
    SpinLock* lock;
};

struct RegistryOwner
{
    uint8_t ownerState[0x3a0];
    EntryRegistry* registry;
};

struct RegistryQuery
{
    bool FUN_1416f4160(const RegistryOwner& owner, const QueryKey* key, QueryResult* result);
};

bool RegistryQuery::FUN_1416f4160(const RegistryOwner& owner, const QueryKey* key,
    QueryResult* result)
{
    EntryRegistry* registry = owner.registry;
    bool found = false;
    if (registry)
    {
        SpinLockScope scope;
        scope.Enter(registry->lock);
        const uint32_t count = registry->count;
        uint32_t match = uint32_t(-1);
        for (uint32_t index = 0; index < count && match == uint32_t(-1); ++index)
        {
            if (FUN_1416f5430(registry->At(index), key))
            {
                match = index;
            }
        }
        if (match != uint32_t(-1))
        {
            found = FUN_1416fce30(registry->At(match), result);
        }
        scope.Leave();
    }
    return found;
}
}   // namespace f4m_1416f4160

// @f4 0x1416f4250
namespace f4m_1416f4250 {
struct SwapRelinkData
{
    uint8_t cHeaderData[0x18];      // 0x00
    uint64_t uiTransitionData0;     // 0x18
    uint64_t uiTransitionData1;     // 0x20
    BSSpinLock* pLock;              // 0x28
};

class BShkbAnimationGraph
{
public:
    uint8_t cGraphData[0x3A0];      // 0x000
    SwapRelinkData* pQueuedRelinkData;  // 0x3A0
};

extern "C" void FUN_1416f56f0(BShkbAnimationGraph* apGraph, SwapRelinkData* apData, uint64_t* apTransitions);

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph);
};

// src: PC_PDB_2019 0x1416f4250
bool BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph)
{
    bool bResult = false;
    SwapRelinkData* pData = arAnimationGraph.pQueuedRelinkData;
    if (pData)
    {
        BSAutoLock<BSSpinLock> lock(*pData->pLock);
        FUN_1416f56f0(&arAnimationGraph, pData, &pData->uiTransitionData0);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1416f4250

// @f4 0x1416f42f0
namespace f4m_1416f42f0 {
struct A3
{
    uint8_t m_auGap00[0x30];
    void*   m_pField30;
};

struct T
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual int  V5(uint32_t a);
};

extern "C" void* FUN_1416f4c00(void* a1, void* a2, void* a3);

int FUN_1416f42f0(void* a1, void* a2, A3* a3, uint32_t a4)
{
    if (a3->m_pField30)
    {
        T* p = (T*)FUN_1416f4c00(a1, a2, a3);
        if (p)
            return p->V5(a4);
    }
    return a4;
}
}   // namespace f4m_1416f42f0

// @f4 0x1416f4bc0
namespace f4m_1416f4bc0 {
extern "C" void* FUN_1416f4c00(void* self, uint32_t a2, uint32_t a3, uint32_t a4);

// src: reasoned name
typedef uint32_t (*VFunc)(void* self, uint32_t arg);

// src: reasoned name
uint32_t FUN_1416f4bc0(void* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    void* p = FUN_1416f4c00((char*)self - 8, a2, a3, a4);
    if (p)
        return ((VFunc*)*(void***)p)[4](p, a4);

    return a4;
}
}   // namespace f4m_1416f4bc0
