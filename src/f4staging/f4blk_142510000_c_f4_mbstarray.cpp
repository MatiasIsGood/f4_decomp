// src/f4staging/f4blk_142510000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14251c1c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14251c1c0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSNavmesh;
BSNavmeshInfo* FUN_1424acdf0(BSNavmesh* navMesh);

// src: PC_PDB_2019 0x1424b6fa0
class BSNavmesh {
public:
    uint32_t GetGridCellCount() const;
    BSNavmeshInfo* QNavmeshInfo() { return FUN_1424acdf0(this); }
};

// src: PC_PDB_2019 0x14251c1c0
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

void FUN_141b0f450(char* buffer, unsigned int* initFence);
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x14251c1c0 and shared array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void SetAllocSize(uint32_t count)
    {
        const uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase::SetAllocSize(allocator, capacity, count, sizeof(T));
    }

    void Add(const T& value)
    {
        uint32_t index;
        {
            const uint32_t capacity = this->capacity;
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
        }
        new (static_cast<T*>(this->data) + index) T(value);
    }
};

// src: PC_PDB_2019 0x14251dd60 (class and constructor), reasoned member names
class BSPathingLOSGridCell {
public:
    BSPathingLOSGridCell(BSNavmeshInfo* navMeshInfo, uint32_t cellIndex)
    {
        hasSeenTriangles = false;
        pNavMeshInfo = navMeshInfo;
        index = cellIndex;
    }

    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

private:
    bool hasSeenTriangles;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* pNavMeshInfo;
    uint32_t index;
};

// src: PC_PDB_2019 0x14251c1c0
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    void Setup(const BSTSmartPointer<BSNavmesh>& aspNavMesh);

private:
    BSTArray<BSPathingLOSGridCell*> LOSGridCells;
    BSNavmeshInfo* pNavMeshInfo;
};

// src: PC_PDB_2019 0x14251c1c0
void BSPathingLOSGrid::Setup(const BSTSmartPointer<BSNavmesh>& aspNavMesh)
{
    const uint32_t cellCount = aspNavMesh->GetGridCellCount();
    if (pNavMeshInfo && LOSGridCells.size == cellCount)
        return;

    LOSGridCells.Clear();
    LOSGridCells.SetAllocSize(cellCount);
    uint32_t cellIndex = 0;
    if (cellCount) {
        do {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            MemoryManager& manager = DAT_1438cc980;
            void* memory = manager.Allocate(sizeof(BSPathingLOSGridCell), 0, false);
            LOSGridCells.Add(new (memory) BSPathingLOSGridCell(
                aspNavMesh->QNavmeshInfo(), cellIndex));
        } while (++cellIndex < cellCount);
    }
    pNavMeshInfo = aspNavMesh->QNavmeshInfo();
}
}   // namespace f4m_14251c1c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
