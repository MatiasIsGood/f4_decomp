// src/f4staging/f4blk_140760000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x140766650
namespace f4m_140766650 {
class BSNavmesh;
class BSNavmeshInfo;
class ObstacleTaskNavMeshOperation;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer();

private:
    T* pPtr;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(reinterpret_cast<BSTArrayBase*>(&this->size));
    }
    ~BSTArray();
};

class BSTaskJobber {
public:
    class Task {
    public:
        Task();
        virtual ~Task();
        virtual void Process() = 0;

    private:
        uint8_t taskState[0x10];
    };
};

class ObstacleTaskData : public BSTaskJobber::Task {
public:
    ObstacleTaskData(BSNavmeshInfo* navmeshInfo);
    virtual ~ObstacleTaskData();
    virtual void Process();

private:
    BSNavmeshInfo* pNavmeshInfo;
    BSTSmartPointer<BSNavmesh> spOldNavmesh;
    BSTSmartPointer<BSNavmesh> spNewNavmesh;
    BSTArray<ObstacleTaskNavMeshOperation> operations;
};

// src: PC_PDB_2019 0x140766650
ObstacleTaskData::ObstacleTaskData(BSNavmeshInfo* navmeshInfo)
{
    pNavmeshInfo = navmeshInfo;
}
}   // namespace f4m_140766650

// @f4 0x140766d30
namespace f4m_140766d30 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            p->DeleteThis(1);
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr)
                _InterlockedIncrement(&apPtr->uiRefCount);
            pPtr = apPtr;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->DeleteThis(1);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSNavmeshObstacleData {
public:
    char pad00[0x118];
    unsigned int uiDoorID;
};

class BSPathingDoor {
public:
    virtual void DeleteThis(unsigned int auiFlags);
    volatile long uiRefCount;
};

class BSNavmesh {
public:
    virtual void DeleteThis(unsigned int auiFlags);

    bool AddObstacle(const NiPointer<BSNavmeshObstacleData>& arObstacle);
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& arObstacle, bool abForce);
    bool AddClosedDoor(const BSTSmartPointer<BSPathingDoor>& arDoor, const NiPointer<BSNavmeshObstacleData>& arObstacle);
    bool RemoveClosedDoor(unsigned int aiDoorID);

    volatile long uiRefCount;
};

class NavMeshBase {
public:
    virtual void DeleteThis(unsigned int auiFlags);
    char pad08[0x20];
};

class NavMesh : public NavMeshBase, public BSNavmesh {
public:
    NavMesh();
    virtual void DeleteThis(unsigned int auiFlags);
    void MakeCopyForObstacle(BSTSmartPointer<NavMesh>& arCopy) const;

    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    char pad38[0x230 - 0x38];
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arMesh) const;
};

class PathingDoor : public BSPathingDoor {
};

class Pathing {
public:
    PathingDoor* MakePathingDoor(unsigned int auiDoorID);
};

struct ObstacleTaskNavMeshOperation {
    NiPointer<BSNavmeshObstacleData> spObstacle;
    int eType;
    int eResult;
    uint64_t uiUnknown10;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) { T* p = static_cast<T*>(data); return p[auiIndex]; }
};

class ObstacleTaskData;

class NavMeshObstacleManager {
public:
    void AddProcessedTask(ObstacleTaskData* apTask);
};

extern Pathing* DAT_1458cd038;
extern NavMeshObstacleManager* DAT_1458d0af8;

namespace BSTaskJobber {
    class Task {
    public:
        virtual ~Task();
        virtual void Process() = 0;
        char pad08[0x10];
    };
}

class ObstacleTaskData : public BSTaskJobber::Task {
public:
    virtual void Process();
    void SortOperations();

    BSNavmeshInfo* pInfo;
    BSTSmartPointer<BSNavmesh> spSrcMesh;
    BSTSmartPointer<BSNavmesh> spNewNavMesh;
    BSTArray<ObstacleTaskNavMeshOperation> Operations;
};

// src: PC_PDB_2019 0x140766d30
void ObstacleTaskData::Process()
{
    MemoryContextScope kContext(0x4b);
    if (pInfo->GetNavMesh(spSrcMesh)) {
        spNewNavMesh = new NavMesh();
        BSNavmesh* pSrcMesh = spSrcMesh.get();
        BSTSmartPointer<NavMesh> spmesh(static_cast<NavMesh*>(spNewNavMesh.get()));
        static_cast<NavMesh*>(pSrcMesh)->MakeCopyForObstacle(spmesh);
        SortOperations();
        for (unsigned int i = 0; i < Operations.size; ++i) {
            switch (Operations[i].eType) {
            case 0x10:
            case 0x11:
                if (spNewNavMesh->AddObstacle(Operations[i].spObstacle))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            case 0x20:
            case 0x21:
                if (spNewNavMesh->RemoveObstacle(Operations[i].spObstacle, true))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            case 0x40:
                if (spNewNavMesh->RemoveClosedDoor(Operations[i].spObstacle->uiDoorID))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            case 0x30: {
                BSTSmartPointer<BSPathingDoor> spdoor(DAT_1458cd038->MakePathingDoor(Operations[i].spObstacle->uiDoorID));
                if (spNewNavMesh->AddClosedDoor(spdoor, Operations[i].spObstacle))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            }
            }
        }
    } else {
        for (unsigned int i = 0; i < Operations.size; ++i)
            Operations[i].eResult = 1;
    }
    DAT_1458d0af8->AddProcessedTask(this);
}
}   // namespace f4m_140766d30
