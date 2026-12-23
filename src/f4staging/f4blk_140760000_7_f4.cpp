// src/f4staging/f4blk_140760000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <intrin.h>

// @f4 0x140767020
namespace f4m_140767020 {


template <class T, template<class> class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class TESFile;
class TESObjectCELL;
// src: RTTI for both vtables. The base conversion is inferred from the caller.
class BSPathingCell {
public:
    virtual ~BSPathingCell();
};
class PathingCell : public BSPathingCell {
public:
    TESObjectCELL* GetCell() const;
};

class BSNavmeshInfo;
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    const BSTSmartPointer<BSPathingCell>& FUN_1424acde0() const;

    volatile long uiRefCount;
    // Offsets recovered from the pathing-cell getter and ForceSetFormID.
    unsigned char unknown00c[0x1e0 - 0xc];
    BSTSmartPointer<BSPathingCell> pathingCell;
    BSNavmeshInfo* meshInfo;
};

// src: RTTI, NavMesh secondary TESChildCell vtable
class TESChildCell {
public:
    virtual ~TESChildCell();
};

TESFile* FUN_140153690(const TESForm*, int); // TESForm::GetFile
void FUN_140153710(TESForm*, TESFile*); // TESForm::SetFile

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    void ForceSetFormID(unsigned int auiFormID);
};

class TESObjectCELL {
public:
    bool ReplaceNavmesh(const BSTSmartPointer<NavMesh>& arOld, const BSTSmartPointer<NavMesh>& arNew);
};

class BSNavmeshInfo {
public:
    void SetNavMesh(BSNavmesh* apMesh);
    unsigned int uiID;
};

struct ObstacleTaskNavMeshOperation {
    void* spObstacle;
    int eType;
    int eResult;
    uint64_t uiUnknown10;
};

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
    bool ReplaceNavMesh();

    BSNavmeshInfo* pInfo;
    BSTSmartPointer<BSNavmesh> spSrcMesh;
    BSTSmartPointer<BSNavmesh> spNewNavMesh;
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;
};

static_assert(offsetof(ObstacleTaskData, spSrcMesh) == 0x20, "source mesh");
static_assert(offsetof(ObstacleTaskData, spNewNavMesh) == 0x28, "replacement mesh");
static_assert(offsetof(ObstacleTaskData, Operations) == 0x30, "operations");
static_assert(offsetof(ObstacleTaskData, Operations) + offsetof(decltype(ObstacleTaskData::Operations), size) == 0x40, "operation count");
static_assert(offsetof(ObstacleTaskNavMeshOperation, eResult) == 12, "operation result");
static_assert(sizeof(ObstacleTaskNavMeshOperation) == 24, "operation size");

// src: PC_PDB_2019 0x140767020
bool ObstacleTaskData::ReplaceNavMesh()
{
    if (spSrcMesh && spNewNavMesh) {
        BSNavmesh* pNewMesh = spNewNavMesh.get();
        bool bResult = false;
        for (unsigned int i = 0; i < Operations.size && !bResult; ++i)
            bResult = static_cast<ObstacleTaskNavMeshOperation*>(Operations.data)[i].eResult == 0;

        BSNavmesh* pSrcMesh = spSrcMesh.get();
        if (bResult) {
            unsigned int uiFormID = pInfo->uiID;
            TESObjectCELL* pCell = static_cast<PathingCell*>(pSrcMesh->FUN_1424acde0().pPtr)->GetCell();
            if (pCell) {
                NavMesh* replacement = static_cast<NavMesh*>(pNewMesh);
                NavMesh* original = static_cast<NavMesh*>(pSrcMesh);
                pCell->ReplaceNavmesh(original, replacement);
            }
            static_cast<NavMesh*>(pSrcMesh)->ForceSetFormID(0);
            static_cast<NavMesh*>(pNewMesh)->ForceSetFormID(uiFormID);
            FUN_140153710(static_cast<NavMesh*>(pNewMesh),
                          FUN_140153690(static_cast<NavMesh*>(pSrcMesh), -1));
            pInfo->SetNavMesh(pNewMesh);
        }
        return bResult;
    }
    return false;
}



}   // namespace f4m_140767020
