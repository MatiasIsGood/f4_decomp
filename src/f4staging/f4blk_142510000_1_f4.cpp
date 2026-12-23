// src/f4staging/f4blk_142510000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142511550
namespace f4m_142511550 {
struct ScrapHeap;

// Block header of an array whose storage comes from the thread's scrap heap.
// src: PDB 1.10.155
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;  // 00
    void* pBuffer;          // 08
    uint32_t uiAllocSize;   // 10
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);

// A growable array of pointers backed by the scrap heap.
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;  // 18

    ~BSScrapArray()
    {
        if (pBuffer != nullptr) {
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

// Vertices and triangles of a navigation mesh in editor form.
// src: PDB 1.10.155
struct EditorNavMeshBounds {
    void Clear();

    BSScrapArray Vertices;   // 00
    BSScrapArray Triangles;  // 20

    // Releases both arrays after dropping their elements.
    ~EditorNavMeshBounds();
};

void FUN_1425115c0(EditorNavMeshBounds* self);

void EditorNavMeshBounds::Clear()
{
    FUN_1425115c0(this);
}

EditorNavMeshBounds::~EditorNavMeshBounds()
{
    Clear();
}
}   // namespace f4m_142511550

// @f4 0x142511700
namespace f4m_142511700 {
// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct EditorNavMeshBoundsVertex;
struct EditorNavMeshBoundsTriangle;

// src: PC_PDB_2019 (class name)
class EditorNavMeshBounds {
public:
    // src: PC_PDB_2019 0x142511700
    void MakeConvex(const BSScrapArray<EditorNavMeshBounds*>& otherBounds);

private:
    // src: PC_PDB_2019 0x142512950
    void GetAdjacentVerts(const EditorNavMeshBoundsVertex* vertex, BSScrapArray<EditorNavMeshBoundsVertex*>* adjacent);
    // src: PC_PDB_2019 0x142512c50
    bool CanMakeTriangle(const EditorNavMeshBoundsVertex* a, const EditorNavMeshBoundsVertex* b,
                         const EditorNavMeshBoundsVertex* c, const BSScrapArray<EditorNavMeshBounds*>& otherBounds) const;
    // src: PC_PDB_2019 0x142513240
    EditorNavMeshBoundsTriangle* AddNewTri(EditorNavMeshBoundsVertex* a, EditorNavMeshBoundsVertex* b, EditorNavMeshBoundsVertex* c);

    uint64_t unk00;
    BSTArray<EditorNavMeshBoundsVertex*, BSTArrayHeapAllocator> vertices;
};

// Keeps closing triangles over vertices with exactly two neighbours until none can be added.
void EditorNavMeshBounds::MakeConvex(const BSScrapArray<EditorNavMeshBounds*>& otherBounds)
{
    bool added;
    do {
        added = false;
        uint32_t count = vertices.size;
        for (uint32_t i = 0; i < count; ++i) {
            EditorNavMeshBoundsVertex* vertex = vertices[i];
            BSScrapArray<EditorNavMeshBoundsVertex*> adjacent;
            GetAdjacentVerts(vertex, &adjacent);
            if (adjacent.size == 2 && CanMakeTriangle(adjacent[0], vertex, adjacent[1], otherBounds)) {
                AddNewTri(adjacent[0], vertex, adjacent[1]);
                added = true;
            }
        }
    } while (added);
}
}   // namespace f4m_142511700

// @f4 0x142511a10
namespace f4m_142511a10 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    bool Allocate(uint32_t auiCount, uint32_t auiItemSize);
    bool Reallocate(uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount, uint32_t auiBackCount,
                    uint32_t auiItemSize);

    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// BSTArrayBase's constructor (0x141b10d00).
void FUN_141b10d00(uint32_t* apSize);

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayAllocatorFunctor
{
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { FUN_141b10d00(&size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
    uint32_t GetSize() const { return size; }

    void Clear()
    {
        if (this->pData)
        {
            size = 0;
        }
    }

    bool SetSize(uint32_t auiNewSize)
    {
        bool bResult = true;
        if (auiNewSize == 0)
        {
            Clear();
        }
        else if (auiNewSize != size)
        {
            if (auiNewSize > this->uiCapacity)
            {
                if (this->uiCapacity == 0)
                {
                    bResult = Allocator::Allocate(auiNewSize, sizeof(T));
                }
                else
                {
                    bResult = Allocator::Reallocate(auiNewSize, size, 0, 0, sizeof(T));
                }
            }
        }
        if (bResult)
        {
            size = auiNewSize;
        }
        return bResult;
    }

    uint32_t Add(const T& aItem)
    {
        ScrapArrayAllocatorFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                            this->uiCapacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (uiIndex != (uint32_t)-1)
        {
            new (&static_cast<T*>(this->pData)[uiIndex]) T(aItem);
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& aItem)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (arArray[i] == aItem)
        {
            uiIndex = i;
        }
    }
    if (uiIndex == (uint32_t)-1)
    {
        uiIndex = arArray.Add(aItem);
    }
    return uiIndex;
}

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex
{
    static void* operator new(size_t stSize)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(stSize, 8);
    }

    NiPoint3 kPosition;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    void* pUnknown30;
};

struct EditorNavMeshBoundsTriangle
{
    static void* operator new(size_t stSize)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(stSize, 8);
    }

    EditorNavMeshBoundsVertex* pVertices[3];
};

// The vertex array's SetSize is out of line in the game (0x142513f20); the triangle array's is inlined.
template <>
bool BSTArray<EditorNavMeshBoundsVertex*, BSScrapArrayAllocator>::SetSize(uint32_t auiNewSize);

struct BSNavmeshBoundsTriangle
{
    uint16_t usVertices[3];
};

class BSNavmeshBounds
{
public:
    char pad00[0x18];
    BSNavmeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    uint16_t usTriangleCount;
    uint16_t usVertexCount;
};

class EditorNavMeshBounds
{
public:
    void FromNavMeshBounds(const BSNavmeshBounds* apBounds);

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// Builds the editable vertex and triangle lists from a navmesh's bounds: one scrap-heap vertex per bounds vertex,
// one triangle per bounds triangle, and each triangle registered once with each of its three vertices.
// src: PC_PDB_2019 0x142511a10
void EditorNavMeshBounds::FromNavMeshBounds(const BSNavmeshBounds* apBounds)
{
    uint16_t usVertexCount = apBounds->usVertexCount;
    Vertices.SetSize(usVertexCount);
    for (uint16_t i = 0; i < usVertexCount; ++i)
    {
        EditorNavMeshBoundsVertex* pVertex = new EditorNavMeshBoundsVertex;
        pVertex->kPosition = apBounds->pVertices[i];
        Vertices[i] = pVertex;
    }

    uint32_t uiTriangleCount = apBounds->usTriangleCount;
    Triangles.SetSize(uiTriangleCount);
    for (uint16_t j = 0; j < uiTriangleCount; ++j)
    {
        EditorNavMeshBoundsTriangle* pTriangle = new EditorNavMeshBoundsTriangle;
        for (uint32_t k = 0; k < 3; ++k)
        {
            EditorNavMeshBoundsVertex* pVertex = Vertices[apBounds->pTriangles[j].usVertices[k]];
            pTriangle->pVertices[k] = pVertex;
            AddUnique(pVertex->Triangles, pTriangle);
        }
        Triangles[j] = pTriangle;
    }
}
}   // namespace f4m_142511a10
