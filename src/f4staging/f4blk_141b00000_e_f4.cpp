// src/f4staging/f4blk_141b00000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdlib.h>

// @f4 0x141b0ee10
namespace f4m_141b0ee10 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern char DAT_145b59880[];
extern void* DAT_145b59860;
class ScopedHeapContext {
    unsigned previous;
public:
    explicit ScopedHeapContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedHeapContext() { DAT_146a8c9c0 = previous; }
};
class BSThreadEvent { public: static void InitSDM(); };
class IMemoryHeap;
class BSSmallBlockAllocator;
namespace CompactingStore { class Store; }
class MemoryManager {
protected:
    MemoryManager();
    void SpecifyMemoryLayout();
    void SpecifyPools();
    void RegisterMemoryManager();
    struct ThreadScrapHeap;
    bool bInitialized;
    unsigned short iNumHeaps, iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap *pBigAllocHeap, *pEmergencyHeap;
    BSSmallBlockAllocator* pSmallBlockAllocator;
    CompactingStore::Store* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps, bAllowPoolUse;
    unsigned iSysAllocBytes, iMallocBytes, iAlignmentForPools, iMainThreadMemoryProblemPassSignal;
    uint64_t iFailedAllocationSize;
    unsigned iNumMemoryProblemPassesRun;
    uint64_t iTimeOfLastMemoryProblemPass;
    IMemoryHeap* pDefaultHeap;
};

// src: PC_PDB_2019 0x141b0ee10
MemoryManager::MemoryManager() : bInitialized(false), iNumHeaps(0), iNumPhysicalHeaps(0),
    ppHeaps(0), pAllowOtherContextAllocs(0), pThreadScrapHeap(0), ppPhysicalHeaps(0),
    pBigAllocHeap(0), pEmergencyHeap(0), pSmallBlockAllocator(0), pCompactingStore(0),
    pExternalHavokAllocator(0), bSpecialHeaps(true), bAllowPoolUse(true), iSysAllocBytes(0),
    iMallocBytes(0), iAlignmentForPools(4), iMainThreadMemoryProblemPassSignal(0),
    iFailedAllocationSize(0), iNumMemoryProblemPassesRun(0), iTimeOfLastMemoryProblemPass(0)
{
    ScopedHeapContext defaultContext(0);
    MEMORYSTATUSEX memoryStatus;
    memoryStatus.dwLength = sizeof(memoryStatus);
    if (GlobalMemoryStatusEx(&memoryStatus) && memoryStatus.ullAvailPageFile < 512ULL * 1024 * 1024) {
        MessageBoxA(NULL, "Not enough memory to run application.", "Memory Error", MB_ICONERROR);
        exit(0);
    }
    SpecifyMemoryLayout();
    bInitialized = true;
    SpecifyPools();
    DAT_145b59860 = []() -> void* {
        ScopedHeapContext zeroAllocationContext(0);
        return DAT_145b59880;
    }();
    RegisterMemoryManager();
    BSThreadEvent::InitSDM();
}
}   // namespace f4m_141b0ee10
