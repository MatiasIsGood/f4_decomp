// src/f4staging/f4blk_1424b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424b6290
namespace f4m_1424b6290 {
extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Sets the thread's allocation context for a scope.
struct Unknown1424b6290ContextScope {
    explicit Unknown1424b6290ContextScope(int32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown1424b6290ContextScope() { DAT_146a8c9c0 = previous; }

    int32_t previous;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424b6290Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// What an obstacle changed in a navmesh, to undo it.  src: PC_PDB_2019 BSNavmeshObstacleUndoData
class BSNavmeshObstacleUndoData : public NiRefObject {
};

// Holds a reference to a BSNavmeshObstacleUndoData.  src: PC_PDB_2019 NiPointer<BSNavmeshObstacleUndoData>
class Unknown1424b6290UndoPtr {
public:
    Unknown1424b6290UndoPtr(BSNavmeshObstacleUndoData* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    BSNavmeshObstacleUndoData* m_pObject;
};

// A BSTArray on the heap allocator whose items this function never reaches.
struct Unknown1424b6290HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<NiPointer<BSNavmeshObstacleUndoData> > on the heap allocator.
class Unknown1424b6290UndoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A hash map whose entries this function never reaches.  src: PC_PDB_2019 BSTHashMap (layout)
struct Unknown1424b6290HashMap {
    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocSize;
    void* pEntries;
};

// src: PC_PDB_2019 BSNavmeshGrid
struct BSNavmeshGrid {
    uint32_t iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    void* GridData;
};

// A navmesh, up to its obstacles.  src: PC_PDB_2019 BSNavmesh (layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    // src: PC_PDB_2019 0x1424b6290
    uint32_t AddObstacleUndoData(BSNavmeshObstacleUndoData* apUndoData);

    uint32_t uiRefCount;
    Unknown1424b6290HeapArray Vertices;
    Unknown1424b6290HeapArray Triangles;
    Unknown1424b6290HeapArray ExtraEdgeInfo;
    Unknown1424b6290HeapArray DoorPortals;
    Unknown1424b6290HeapArray ClosedDoors;
    Unknown1424b6290HeapArray CoverArray;
    Unknown1424b6290HashMap CoverMap;
    BSNavmeshGrid MeshGrid;
    Unknown1424b6290UndoArray Obstacles;
};

static_assert(offsetof(BSNavmesh, Obstacles) == 0x100, "Obstacles");

// Adds the undo data of an obstacle and returns its index.
uint32_t BSNavmesh::AddObstacleUndoData(BSNavmeshObstacleUndoData* apUndoData)
{
    Unknown1424b6290ContextScope kContext(0x48);
    Unknown1424b6290UndoArray& kArray = Obstacles;
    Unknown1424b6290Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &kArray;
    uint32_t index = kArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), kArray.capacity, sizeof(Unknown1424b6290UndoPtr));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1424b6290UndoPtr*>(kArray.data) + index) Unknown1424b6290UndoPtr(apUndoData);
    }
    return index;
}
}   // namespace f4m_1424b6290

// @f4 0x1424b6350
namespace f4m_1424b6350 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1424b6350
{
    explicit ScopedMemoryContext_1424b6350(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1424b6350() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiRefObject_1424b6350
{
public:
    virtual void Unknown00() throw();
    virtual void DeleteThis() throw();   // 0x08

    volatile long refCount;      // 0x08
};

class Owner_1424b6350
{
public:
    void FUN_1424b6350(uint32_t index);

    char pad00[0x100];
    NiRefObject_1424b6350** data;   // 0x100
    uint32_t capacity;              // 0x108
    uint32_t pad10C;
    BSTArrayBase base;              // 0x110
};

void Owner_1424b6350::FUN_1424b6350(uint32_t index)
{
    ScopedMemoryContext_1424b6350 context(0x48);
    uint32_t remaining = base.size - index - 1;
    uint32_t count = remaining < 1 ? remaining : 1;
    NiRefObject_1424b6350* object = data[index];
    if (object && AtomicDecrement(&object->refCount) == 0)
        object->DeleteThis();
    base.MoveItems(data, index, base.size - count, count, sizeof(NiRefObject_1424b6350*));
    --base.size;
}
}   // namespace f4m_1424b6350
