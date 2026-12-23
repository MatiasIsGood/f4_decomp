// src/f4staging/f4blk_142510000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142512520
namespace f4m_142512520 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142512520Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void ScrapFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void MemoryManager::ScrapFree(void* apMemory)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.GetThreadScrapHeap()->Deallocate(apMemory);
}

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

// A BSScrapArray<EditorNavMeshBoundsTriangle*>.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown142513470Array {
public:
    Unknown142513470Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~Unknown142513470Array()
    {
        Free();
        FUN_141b10fc0(&base);
    }

    EditorNavMeshBoundsTriangle** Data() const { return static_cast<EditorNavMeshBoundsTriangle**>(allocator.data); }

    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(EditorNavMeshBoundsTriangle* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = base.size - index - 1;
        if (count < moved) {
            moved = count;
        }
        base.MoveItems(Data(), index, base.size - moved, moved, sizeof(EditorNavMeshBoundsTriangle*));
        --base.size;
    }

    void Add(EditorNavMeshBoundsTriangle* const& item)
    {
        Unknown142512520Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(EditorNavMeshBoundsTriangle*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) EditorNavMeshBoundsTriangle*(item);
        }
    }

    // BSTArray::CopyTo.  src: f4decomp_symbols.json
    bool CopyTo(Unknown142513470Array& other) const;

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 (EditorNavMeshBoundsVertex)
struct EditorNavMeshBoundsVertex {
    float Location[3];
    Unknown142513470Array Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 (EditorNavMeshBoundsTriangle)
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// The editor's navmesh bounds.  src: PC_PDB_2019 (EditorNavMeshBounds)
class EditorNavMeshBounds {
private:
    void RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle);
    void VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo);

public:
    Unknown142513470Array Vertices;
    Unknown142513470Array Triangles;
};

// Merges one vertex into another: drops the triangles the two share and moves the others to the kept vertex.
// src: PC_PDB_2019 0x142512520
void EditorNavMeshBounds::VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo)
{
    Unknown142513470Array modifiedTris;
    apVertToCollapse->Triangles.CopyTo(modifiedTris);
    Unknown142513470Array trianglesToDelete;

    for (uint32_t i = 0; i < apVertToCollapseTo->Triangles.base.size; ++i) {
        uint32_t index = modifiedTris.GetItemIndex(apVertToCollapseTo->Triangles.Data()[i]);
        if (index != 0xffffffff) {
            modifiedTris.RemoveFast(index);
            trianglesToDelete.Add(apVertToCollapseTo->Triangles.Data()[i]);
        }
    }

    for (uint32_t i = 0; i < trianglesToDelete.base.size; ++i) {
        EditorNavMeshBoundsTriangle* triangle = trianglesToDelete.Data()[i];
        RemoveTriangle(triangle);
        MemoryManager::ScrapFree(triangle);
    }

    for (uint32_t i = 0; i < modifiedTris.base.size; ++i) {
        for (uint32_t j = 0; j < 3; ++j) {
            if (modifiedTris.Data()[i]->Vertices[j] == apVertToCollapse) {
                modifiedTris.Data()[i]->Vertices[j] = apVertToCollapseTo;
                apVertToCollapseTo->Triangles.Add(modifiedTris.Data()[i]);
            }
        }
    }

    apVertToCollapse->Triangles.Free();
}
}   // namespace f4m_142512520
