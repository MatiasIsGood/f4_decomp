// src/f4staging/f4blk_1424d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1424d6ab0
namespace f4m_1424d6ab0 {
class DynamicNavmesh;

extern "C" {
extern DynamicNavmesh* DAT_1458e0ae8;
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* alloc);
void FUN_1400ab2d0(void* table);
void FUN_141b15b20(void* thread);
void FUN_1424da020(void* thread);
void FUN_1424e5690(void* arr, uint32_t start, uint32_t count);
}

template <class T>
class BSTSingletonSDMBase {
public:
    ~BSTSingletonSDMBase() {
        DAT_1458e0ae8 = 0;
    }
};

struct BSTSetUint32 {
    ~BSTSetUint32() {
        FUN_1400ab2d0(&tableStorage);
    }

    uint64_t pad0;
    uint8_t tableStorage[40];
};

template <class T, bool NeedsDestruct>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~LocalBSTArray() {
        if (data) {
            if (NeedsDestruct) {
                FUN_1424e5690(this, 0, size);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

class DynamicNavmesh : public BSTSingletonSDMBase<DynamicNavmesh> {
public:
    struct PrecutActivationRecord {
        uint8_t pad[8];
    };

    struct OperationRecord {
        uint8_t pad[8];
    };

    class BuildThread {
    public:
        virtual ~BuildThread();

        uint8_t pad08[0x40];
        volatile bool bIsRunning;
    };

    ~DynamicNavmesh();

    uint64_t pad00;
    LocalBSTArray<PrecutActivationRecord, false> PrecutTogglesA;
    LocalBSTArray<uint32_t, false> NewNavmeshesToPrecutA;
    BSTSetUint32 ActivePrecutIDsA;
    LocalBSTArray<OperationRecord, true> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d6ab0
DynamicNavmesh::~DynamicNavmesh() {
    if (pBuildThread) {
        if (pBuildThread->bIsRunning) {
            FUN_1424da020(pBuildThread);
            FUN_141b15b20(pBuildThread);
        }
        delete pBuildThread;
        pBuildThread = 0;
    }
}
}   // namespace f4m_1424d6ab0
