// src/f4staging/f4blk_142510000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x14251d070
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14251d070 {
#define BSTARRAY_SPECIAL_MEMBERS


class BSNavmeshInfo;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingLOSGridCell;

// src: reasoned name for the heap-backed storage of the triangle visibility flags.
struct SeenTriangleArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PC_PDB_2019 0x14251d320 (BSTArray<char, BSTArrayHeapAllocator>::CopyTo).
bool FUN_14251d320(const SeenTriangleArray* source, SeenTriangleArray* destination);

// src: RTTI. Member names describe the visibility state and its navmesh cell.
class BSPathingLOSGridCell
{
public:
    BSPathingLOSGridCell()
    {
        allSeen = false;
        navmeshInfo = nullptr;
        navmeshCellIndex = UINT32_MAX;
    }

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

    bool allSeen;
    SeenTriangleArray seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    uint32_t navmeshCellIndex;
};

// src: reasoned name for the array of cell pointers owned by the grid.
struct LOSGridCellArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Add(BSPathingLOSGridCell* const& cell)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(cell));
        if (index != UINT32_MAX)
            new (static_cast<BSPathingLOSGridCell**>(data) + index) BSPathingLOSGridCell*(cell);
        return index;
    }
};

// src: RTTI.
class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();

    LOSGridCellArray cells;
};

// src: PC_PDB_2019 0x14251d070
struct LOSGridCellCopy
{
    BSPathingLOSGrid* destination;
};

int FUN_14251d070(const LOSGridCellCopy* copier, BSPathingLOSGridCell* apLOSGridCell)
{
    BSPathingLOSGridCell* cell = new BSPathingLOSGridCell;
    FUN_14251d320(&apLOSGridCell->seenTriangles, &cell->seenTriangles);
    cell->allSeen = apLOSGridCell->allSeen;
    cell->navmeshInfo = apLOSGridCell->navmeshInfo;
    cell->navmeshCellIndex = apLOSGridCell->navmeshCellIndex;
    copier->destination->cells.Add(cell);
    return 1;
}
}   // namespace f4m_14251d070
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251dc90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14251dc90 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14251dc90 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, slots, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (member, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0); a private stand-in until include/ has it
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PDB 1.10.155 (member, constructor, destructor); the intrusive count is let go at the end, and the object
// deleted with the last reference
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && object->DecRef() == 0)
            delete object;
    }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (GetNavMesh and its parameter); a private stand-in until include/ has it
class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aReturnNavMeshPtr) const;
};

class BSPathingLOSGridCell;
class BSPathingStreamRead;
class BSPathingStreamWrite;

// src: PDB 1.10.155 (members, the constructor, Setup's two overloads, the virtual functions); a private stand-in
// until include/ has it
class BSPathingLOSGrid
{
public:
    BSPathingLOSGrid(BSNavmeshInfo* apNavMeshInfo);
    virtual ~BSPathingLOSGrid();

    void Setup(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspNavMesh);
    void Setup(BSNavmeshInfo* apNavMeshInfo);

    virtual void Read(BSPathingStreamRead& aStream);
    virtual void Write(BSPathingStreamWrite& aStream) const;

private:
    BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator> LOSGridCells;
    BSNavmeshInfo* pNavMeshInfo;
};

// Takes the navmesh info and builds the grid from its navmesh; without a navmesh the grid keeps no navmesh info.
void BSPathingLOSGrid::Setup(BSNavmeshInfo* apNavMeshInfo)
{
    pNavMeshInfo = apNavMeshInfo;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
    if (!pNavMeshInfo->GetNavMesh(spmesh))
        pNavMeshInfo = 0;
    else
        Setup(spmesh);
}

// A line-of-sight grid over the navmesh of the given navmesh info.
BSPathingLOSGrid::BSPathingLOSGrid(BSNavmeshInfo* apNavMeshInfo)
{
    Setup(apNavMeshInfo);
}
}   // namespace f4m_14251dc90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
