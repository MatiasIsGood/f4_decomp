// src/f4staging/f4blk_142860000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142860790
namespace f4m_142860790 {

// The engine heap.
class MemoryManager
{
public:
    static MemoryManager& Instance();

    void Deallocate(void* block, bool aligned);

protected:
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Frees the block of an array of plain items.
    void FreeAll()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSJobs {
class JobList
{
public:
    ~JobList();

    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
}

// The thread's memory-context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// One group of the manager's per-stage arrays.
struct BSMTAStageArrays
{
    BSTArray<void*, BSTArrayHeapAllocator> first;   // 00
    BSTArray<void*, BSTArrayHeapAllocator> second;  // 18
    uint64_t unk30;                                  // 30

    void FreeAll()
    {
        first.FreeAll();
        second.FreeAll();
    }
};

extern BSJobs::JobList* DAT_146723a48;
extern BSTArray<void*, BSTArrayHeapAllocator> DAT_146723a68;
extern BSTArray<void*, BSTArrayHeapAllocator> DAT_146723a80;
extern BSMTAStageArrays DAT_146723aa0[3];
extern BSTArray<void*, BSTArrayHeapAllocator> DAT_146723b48;
extern BSTArray<void*, BSTArrayHeapAllocator> DAT_146723b60;

// Sets the thread's memory-context id for a scope.
struct ScrapMemoryContext
{
    explicit ScrapMemoryContext(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ScrapMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSMTAManager
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x142860790
void BSMTAManager::KillSDM()
{
    ScrapMemoryContext context(0x1e);

    for (uint32_t i = 0; i < 3; ++i)
        DAT_146723aa0[i].FreeAll();
    DAT_146723b48.FreeAll();
    DAT_146723b60.FreeAll();

    delete DAT_146723a48;
    DAT_146723a48 = 0;

    DAT_146723a68.FreeAll();
    DAT_146723a80.FreeAll();
}
}   // namespace f4m_142860790

// @f4 0x142860ca0
namespace f4m_142860ca0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_142860ca0
{
    uint32_t saved;
    ScopedMemoryContext_142860ca0(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_142860ca0() throw() { DAT_146a8c9c0 = saved; }
};

struct BSMTAManager
{
struct JobData
{
    char pad00[0x10];
    uint32_t uiSizeA;           // 0x10  RegisterBatchRendererPassA size
    char pad14[0x14];
    uint32_t uiSizeB;           // 0x28  RegisterGeometryGroupPassA size
};

struct RegisterObjectTask
{
    void Execute();

    char pad00[0x20];
    JobData* pJobData;          // 0x20
    uint32_t uiStartA;          // 0x28
    uint32_t uiCountA;          // 0x2c
    uint32_t uiStartB;          // 0x30
    uint32_t uiCountB;          // 0x34
};

static void RegisterObjects(JobData& arJobData);
};

extern long DAT_146723a60;
extern uint32_t DAT_146723a78;
extern BSMTAManager::RegisterObjectTask* DAT_146723a68;

// src: PC_PDB_2019 0x142860ca0
void BSMTAManager::RegisterObjects(BSMTAManager::JobData& arJobData)
{
    ScopedMemoryContext_142860ca0 scope(0x1e);
    uint32_t idx = _InterlockedExchangeAdd(&DAT_146723a60, 1);
    while (idx < DAT_146723a78)
    {
        RegisterObjectTask& task = DAT_146723a68[idx];
        task.pJobData = &arJobData;
        task.uiStartA = arJobData.uiSizeA;
        task.uiStartB = arJobData.uiSizeB;
        task.Execute();
        task.uiCountA = arJobData.uiSizeA - task.uiStartA;
        task.uiCountB = arJobData.uiSizeB - task.uiStartB;
        idx = _InterlockedExchangeAdd(&DAT_146723a60, 1);
    }
}
}   // namespace f4m_142860ca0
