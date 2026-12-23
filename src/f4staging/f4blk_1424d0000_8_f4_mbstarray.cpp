// src/f4staging/f4blk_1424d0000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <windows.h>

// @f4 0x1424d84c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424d84c0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019, array base classes and CopyTo declaration
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;

    BSTArray& operator=(BSTArray&& source)
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }

        std::swap(size, source.size);
        std::swap(this->capacity, source.capacity);
        std::swap(this->data, source.data);
        return *this;
    }
};

// src: PC_PDB_2019, singleton base and active precut set
class BSTSingletonSDMOpStaticBuffer;

template <class T, class Operations>
class BSTSingletonSDM {
    uintptr_t singletonState; // src: reasoned name, singleton base storage
};

class BSTScatterTableDefaultHashPolicy;

template <class Key, class HashPolicy>
class BSTSet {
    struct Entry;
    uintptr_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const Entry* sentinel;
    uintptr_t unk20;
    Entry* entries;
};

// src: PC_PDB_2019, allocation context guard
enum MEM_CONTEXT {
    DynamicNavmeshBuild = 0x4a // src: reasoned name, allocation context used for navmesh builds
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context, bool = false, const char* = nullptr, int = 0)
        : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = static_cast<uint32_t>(context);
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019, intrusive smart pointer used by the navigation mesh code
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* pointer) : pPtr(pointer)
    {
        if (pPtr)
            pPtr->IncRef();
    }

    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        T* replacement = other.pPtr;
        if (replacement != previous) {
            if (replacement)
                replacement->IncRef();
            pPtr = replacement;
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }

    bool HasValue() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PC_PDB_2019, class and member declarations
class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer> {
    struct PrecutActivationRecord;
    struct OperationRecord;

public:
    class BuildTask {
    public:
        BuildTask() throw() : refCount(0) {} // Q14: The task constructor only initializes its arrays.
        static void* operator new(size_t size) throw()
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        static void operator delete(void* memory)
        {
            MemoryManager::Instance().Deallocate(memory, false);
        }
        ~BuildTask();

        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedDecrement(&refCount); }

        long refCount; // src: reasoned name, intrusive task reference count
        BSTArray<OperationRecord> BuildOperationsA; // src: PDB 1.10.155
        BSTArray<PrecutActivationRecord> BuildPrecutTogglesA; // src: PDB 1.10.155
        BSTArray<unsigned int> BuildNewNavmeshesToPrecutA; // src: PDB 1.10.155
    };

private:
    class BuildThread {
        uintptr_t unk00;
        uintptr_t unk08;
        uintptr_t unk10;
        uintptr_t unk18;
        uintptr_t unk20;
        uintptr_t unk28;
        uintptr_t unk30;
        uintptr_t unk38;
        uintptr_t unk40;
        uintptr_t unk48;
        uintptr_t unk50;
        uintptr_t unk58;
        uintptr_t unk60;
        uintptr_t unk68;
        uintptr_t unk70;
        uintptr_t unk78;
        uintptr_t unk80;
        uintptr_t unk88;
        uintptr_t unk90;
        struct WorkEvent {
            HANDLE hEvent;
        };
        WorkEvent HasWork; // src: PDB 1.10.155
        uintptr_t unkA0;
        BSTSmartPointer<BuildTask> spBuildTask; // src: PDB 1.10.155

        void ResetAllNavmeshReplacements();
        void CreateRecordsForOverlappedNavmeshes();

    public:
        // src: reasoned name, queues a task only if the worker has no task
        void SubmitTask(const BSTSmartPointer<BuildTask>& task)
        {
            if (!spBuildTask.HasValue()) {
                spBuildTask = task;
                ResetAllNavmeshReplacements();
                CreateRecordsForOverlappedNavmeshes();
                SetEvent(HasWork.hEvent);
            }
        }
    };

    BSTArray<PrecutActivationRecord> PrecutTogglesA;
    BSTArray<unsigned int> NewNavmeshesToPrecutA;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> ActivePrecutIDsA;
    BSTArray<OperationRecord> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;

    void SubmitBuildTask();
};

// src: PC_PDB_2019 0x1424d84c0
void DynamicNavmesh::SubmitBuildTask()
{
    AutoMemContext memoryContext(DynamicNavmeshBuild);
    BSAutoLock<BSSpinLock> operationsLock(kUpdateOperationsLock);
    BSAutoLock<BSSpinLock> precutLock(kUpdatePrecutLock);
    BSTSmartPointer<BuildTask> task(new BuildTask);

    OperationsA.CopyTo(task->BuildOperationsA);
    task->BuildPrecutTogglesA = std::move(PrecutTogglesA);
    task->BuildNewNavmeshesToPrecutA = std::move(NewNavmeshesToPrecutA);
    pBuildThread->SubmitTask(task);
    bNeedsBuild = false;
}
}   // namespace f4m_1424d84c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
