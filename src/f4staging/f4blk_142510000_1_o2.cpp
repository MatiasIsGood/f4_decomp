// src/f4staging/f4blk_142510000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142511180
namespace f4m_142511180 {
struct Point3 {
  float x, y, z;
  Point3 &operator=(const Point3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct ByteTriple {
  unsigned char x, y, z;
};
struct Triangle {
  unsigned short a, b, c;
};
struct PackedMesh {
  Point3 minimum, maximum;
  const ByteTriple *triangles, *vertices;
  unsigned char triangleCount, vertexCount;
};
struct Mesh {
  Point3 minimum, maximum;
  Triangle *triangles;
  Point3 *vertices;
  unsigned short triangleCount, vertexCount;
};
struct Heap;
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern float DAT_1438a65c0;
extern void FUN_141b0f450(HeapManager *, unsigned *);
extern Heap *FUN_141b0e470(HeapManager *);
extern void *FUN_141b13f70(Heap *, unsigned __int64, unsigned);

void FUN_142511180(const PackedMesh *packed, Mesh *mesh) {
  mesh->minimum = packed->minimum;
  mesh->maximum = packed->maximum;
  mesh->triangleCount = packed->triangleCount;
  if (packed->triangleCount > 0) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    mesh->triangles = static_cast<Triangle *>(
        FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980),
                      packed->triangleCount * sizeof(Triangle), 8));
    for (unsigned short i = 0; i < packed->triangleCount; ++i) {
      mesh->triangles[i].a = packed->triangles[i].x;
      mesh->triangles[i].b = packed->triangles[i].y;
      mesh->triangles[i].c = packed->triangles[i].z;
    }
  }
  mesh->vertexCount = packed->vertexCount;
  if (packed->vertexCount > 0) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    mesh->vertices = static_cast<Point3 *>(
        FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980),
                      packed->vertexCount * sizeof(Point3), 8));
    float width = packed->maximum.x - packed->minimum.x;
    float height = packed->maximum.y - packed->minimum.y;
    float depth = packed->maximum.z - packed->minimum.z;
    float xScale = width >= 1.f ? width * DAT_1438a65c0 : DAT_1438a65c0;
    float yScale = height >= 1.f ? height * DAT_1438a65c0 : DAT_1438a65c0;
    float zScale = depth >= 1.f ? depth * DAT_1438a65c0 : DAT_1438a65c0;
    for (unsigned short i = 0; i < packed->vertexCount; ++i) {
      const ByteTriple &source = packed->vertices[i];
      Point3 &dest = mesh->vertices[i];
      dest.x = source.x * xScale + packed->minimum.x;
      dest.y = source.y * yScale + packed->minimum.y;
      dest.z = source.z * zScale + packed->minimum.z;
    }
  }
}
}   // namespace f4m_142511180

// @f4 0x1425113c0
namespace f4m_1425113c0 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(uint64_t*, int*);

static inline void* AllocateArray_1425113c0(uint64_t size)
{
    if ((*reinterpret_cast<uint32_t*>(&DAT_1438cce00)) != 2)
        FUN_141b0f450(reinterpret_cast<uint64_t*>(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), reinterpret_cast<int*>(reinterpret_cast<uint32_t*>(&DAT_1438cce00)));
    return (*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(size, 0, false);
}

struct Element_1425113c0 {
    uint8_t unk00; 
    uint8_t unk01; 
    uint8_t unk02; 

    static void* operator new[](size_t size) { return AllocateArray_1425113c0(size); }
};

struct CopyData_1425113c0 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t unk14; 
    void* firstData; 
    void* secondData; 
    uint8_t firstCount; 
    uint8_t secondCount; 
};

void FUN_1425113c0(CopyData_1425113c0* source, CopyData_1425113c0* dest)
{
    dest->unk00 = source->unk00;
    dest->unk04 = source->unk04;
    dest->unk08 = source->unk08;
    dest->unk0c = source->unk0c;
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;

    dest->firstCount = source->firstCount;
    if (source->firstCount != 0) {
        Element_1425113c0* first = new Element_1425113c0[source->firstCount];
        dest->firstData = first;
        memcpy_s(first, source->firstCount * sizeof(Element_1425113c0), source->firstData, source->firstCount * sizeof(Element_1425113c0));
    }

    dest->secondCount = source->secondCount;
    if (source->secondCount != 0) {
        Element_1425113c0* second = new Element_1425113c0[source->secondCount];
        dest->secondData = second;
        memcpy_s(second, source->secondCount * sizeof(Element_1425113c0), source->secondData, source->secondCount * sizeof(Element_1425113c0));
    }
}
}   // namespace f4m_1425113c0

// @f4 0x142511500
namespace f4m_142511500 {
extern "C" void FUN_141b10d00(void* self);

struct FUN_142498a70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" FUN_142498a70_Struct* FUN_142511500(FUN_142498a70_Struct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x38);
    return self;
}
}   // namespace f4m_142511500

// @f4 0x1425115c0
namespace f4m_1425115c0 {
extern "C" {
    extern char DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    void FUN_141b10fc0(BSTArrayBase* base);
}

class ScrapHeap {
public:
    void Deallocate(void* ptr);
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        Clear();
        FUN_141b10fc0(this);
    }

    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

struct EditorNavMeshBoundsVertex {
    uint64_t unk00[2];
    BSScrapArray<void*> unk10;
};

struct EditorNavMeshBoundsTriangle {
    uint64_t unk00;
};

class EditorNavMeshBounds {
public:
    void Clear();

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// src: PC_PDB_2019 0x1425115c0
void EditorNavMeshBounds::Clear() {
    const uint32_t vertexCount = Vertices.size;
    for (uint32_t i = 0; i < vertexCount; ++i) {
        EditorNavMeshBoundsVertex* vertex = Vertices[i];
        vertex->~EditorNavMeshBoundsVertex();
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(vertex);
    }
    Vertices.Clear();

    const uint32_t triangleCount = Triangles.size;
    for (uint32_t i = 0; i < triangleCount; ++i) {
        EditorNavMeshBoundsTriangle* triangle = Triangles[i];
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(triangle);
    }
    Triangles.Clear();
}
}   // namespace f4m_1425115c0

// @f4 0x142511810
namespace f4m_142511810 {
class ScrapHeap {
public:
    void Deallocate(void* apMem) throw();
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*) throw();
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap() throw();
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(0), pData(0), uiCapacity(0) {}
    void Deallocate() throw();
    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};
extern void FUN_141b10d00(BSTArrayBase*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b10d10(BSTArrayBase* self, void* apBuffer, unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount, unsigned int auiElemSize) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSScrapArray() { FUN_141b10d00(&Base); }
    ~BSScrapArray() throw() {
        if (pData) {
            BSScrapArrayAllocator::Deallocate();
            Base.size = 0;
        }
        FUN_141b10fc0(&Base);
    }
    T* GetData() { return static_cast<T*>(pData); }
    T& operator[](uint32_t i) { return GetData()[i]; }
    uint32_t size() const { return Base.size; }
    void RemoveFast(const T& item) {
        uint32_t index = 0xFFFFFFFF;
        for (int32_t i = 0; (uint32_t)i < Base.size && index == 0xFFFFFFFF; ++i)
            if (GetData()[i] == item) index = i;
        T* data = GetData();
        uint32_t remaining = Base.size - index - 1;
        uint32_t moved = remaining < 1 ? remaining : 1;
        FUN_141b10d10(&Base, data, index, Base.size - moved, moved, sizeof(T));
        --Base.size;
    }
    BSTArrayBase Base;
};

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex {
    float Position[4];
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

class EditorNavMeshBounds {
public:
    void Simplify();
private:
    bool IsOutsideVert(const EditorNavMeshBoundsVertex* apVertex) throw();
    void GetConnectedVerts(const EditorNavMeshBoundsVertex* apVertex, BSScrapArray<EditorNavMeshBoundsVertex*>* apAdjancentVerts) throw();
    float ComputeVertCollapseBoundsAreaDelta(const EditorNavMeshBoundsVertex* apVertToCollapse, const EditorNavMeshBoundsVertex* apVertToCollapseTo) const throw();
    void VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo) throw();

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// src: PC_PDB_2019 0x142511810
void EditorNavMeshBounds::Simplify() {
    bool bChanged;
    do {
        bChanged = false;
        for (uint32_t i = 0; i < Vertices.size(); ++i) {
            EditorNavMeshBoundsVertex* pVert = Vertices[i];
            if (IsOutsideVert(pVert)) continue;
            BSScrapArray<EditorNavMeshBoundsVertex*> AdjacentVerts;
            GetConnectedVerts(pVert, &AdjacentVerts);
            for (uint32_t j = 0; j < AdjacentVerts.size(); ++j) {
                if (ComputeVertCollapseBoundsAreaDelta(pVert, AdjacentVerts[j]) >= -1.0f) {
                    VertCollapse(pVert, AdjacentVerts[j]);
                    Vertices.RemoveFast(pVert);
                    pVert->~EditorNavMeshBoundsVertex();
                    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(pVert);
                    bChanged = true;
                    break;
                }
            }
        }
    } while (bChanged);
}
}   // namespace f4m_142511810

// @f4 0x142511cb0
namespace f4m_142511cb0 {
class ScrapHeap { public: void* FUN_141b13f70(size_t, unsigned); };
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, unsigned*);
void FUN_141b14580(ScrapHeap*, void*);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

inline ScrapHeap* GetScrapHeap() { return GetMemoryManager().GetThreadScrapHeap(); }

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 position;
    char connectivity[36];
    unsigned short index;
};
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* vertices[3];
};
class BSNavmeshBounds {
public:
    struct NavMeshBoundsTriangle { unsigned short indices[3]; };
    NiPoint3 BoundingBoxMin, BoundingBoxMax;
    NavMeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    unsigned short uiNumTriangles, uiNumVertices;
};
template<class T> struct BSScrapArray {
    ScrapHeap* heap;
    T* data;
    size_t capacity;
    BSTArrayBase count;
};
class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    void ToNavMeshBounds(BSNavmeshBounds* apBounds) const;
};

// src: PC_PDB_2019 0x142511cb0
void EditorNavMeshBounds::ToNavMeshBounds(BSNavmeshBounds* apBounds) const
{
    if (apBounds->pVertices) {
        FUN_141b14580(GetScrapHeap(), apBounds->pVertices);
        apBounds->pVertices = 0;
    }
    if (apBounds->pTriangles) {
        FUN_141b14580(GetScrapHeap(), apBounds->pTriangles);
        apBounds->pTriangles = 0;
    }
    if (!Vertices.count.size)
        return;
    apBounds->uiNumVertices = static_cast<unsigned short>(Vertices.count.size);
    const unsigned vertexCount = Vertices.count.size;
    MemoryManager& vertexMgr = GetMemoryManager();
    apBounds->pVertices = static_cast<NiPoint3*>(vertexMgr.GetThreadScrapHeap()->FUN_141b13f70(vertexCount * sizeof(NiPoint3), 8));
    for (unsigned i = 0; i < Vertices.count.size; ++i) {
        apBounds->pVertices[i] = Vertices.data[i]->position;
        Vertices.data[i]->index = static_cast<unsigned short>(i);
    }
    if (!Triangles.count.size)
        return;
    apBounds->uiNumTriangles = static_cast<unsigned short>(Triangles.count.size);
    const unsigned triangleCount = Triangles.count.size;
    MemoryManager& triangleMgr = GetMemoryManager();
    apBounds->pTriangles = static_cast<BSNavmeshBounds::NavMeshBoundsTriangle*>(
        triangleMgr.GetThreadScrapHeap()->FUN_141b13f70(triangleCount * sizeof(BSNavmeshBounds::NavMeshBoundsTriangle), 8));
    for (unsigned i = 0; i < Triangles.count.size; ++i) {
        BSNavmeshBounds::NavMeshBoundsTriangle& triangle = apBounds->pTriangles[i];
        triangle.indices[0] = Triangles.data[i]->vertices[0]->index;
        triangle.indices[1] = Triangles.data[i]->vertices[1]->index;
        triangle.indices[2] = Triangles.data[i]->vertices[2]->index;
    }
}
}   // namespace f4m_142511cb0

// @f4 0x142511ec0
namespace f4m_142511ec0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
    void Deallocate(void* apMemory);
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142511ec0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* ScrapAlloc(size_t auiSize, size_t auiAlignment);
    static void ScrapFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::ScrapAlloc(size_t auiSize, size_t auiAlignment)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.GetThreadScrapHeap()->Allocate(auiSize, auiAlignment);
}

inline void MemoryManager::ScrapFree(void* apMemory)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.GetThreadScrapHeap()->Deallocate(apMemory);
}

// A point.  src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

// A BSScrapArray<T*>.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
class Unknown142511ec0Array {
public:
    Unknown142511ec0Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~Unknown142511ec0Array()
    {
        Free();
        FUN_141b10fc0(&base);
    }

    T** Data() const { return static_cast<T**>(allocator.data); }

    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(T* const& item) const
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
        base.MoveItems(Data(), index, base.size - moved, moved, sizeof(T*));
        --base.size;
    }

    void Add(T* const& item)
    {
        Unknown142511ec0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T*(item);
        }
    }

    bool SetSize(uint32_t auiSize)
    {
        if (auiSize == 0) {
            Clear();
        } else if (auiSize != base.size && auiSize > allocator.capacity) {
            bool allocated;
            if (allocator.capacity == 0) {
                allocated = allocator.Allocate(auiSize, sizeof(T*));
            } else {
                allocated = allocator.Reallocate(auiSize, base.size, 0, 0, sizeof(T*));
            }
            if (!allocated) {
                return false;
            }
        }
        base.size = auiSize;
        return true;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The vertices of the bounds, whose SetSize is not inlined.
class Unknown142511ec0VertexArray : public Unknown142511ec0Array<EditorNavMeshBoundsVertex> {
public:
    // BSTArray<EditorNavMeshBoundsVertex*,BSScrapArrayAllocator>::SetSize  src: f4decomp_symbols.json
    bool FUN_142513f20(uint32_t auiSize);
};

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 EditorNavMeshBoundsVertex
struct EditorNavMeshBoundsVertex {
    NiPoint3 Location;
    Unknown142511ec0Array<EditorNavMeshBoundsTriangle> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 EditorNavMeshBoundsTriangle
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// A vertex of a navmesh.  src: PC_PDB_2019 BSNavmeshVertex
struct BSNavmeshVertex {
    NiPoint3 Location;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray<T, BSTArrayHeapAllocator>.
template <class T>
class Unknown142511ec0HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// A navmesh, up to its triangles.  src: PC_PDB_2019 BSNavmesh (layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    uint32_t uiRefCount;
    Unknown142511ec0HeapArray<BSNavmeshVertex> Vertices;
    Unknown142511ec0HeapArray<BSNavmeshTriangle> Triangles;
};

// The reference counting policy of BSTSmartPointer.  src: f4decomp_symbols.json (mangled name)
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: f4decomp_symbols.json (mangled name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// The editor's navmesh bounds.  src: PC_PDB_2019 EditorNavMeshBounds
class EditorNavMeshBounds {
public:
    void FromNavMesh(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& apMesh);

    Unknown142511ec0VertexArray Vertices;
    Unknown142511ec0Array<EditorNavMeshBoundsTriangle> Triangles;
};

// Builds the bounds from the vertices and triangles of a navmesh, linking every vertex to its triangles and dropping
// the vertices no triangle uses.
// src: PC_PDB_2019 0x142511ec0
void EditorNavMeshBounds::FromNavMesh(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& apMesh)
{
    uint32_t vertexCount = apMesh->Vertices.size;
    Vertices.FUN_142513f20(vertexCount);
    for (uint32_t i = 0; i < vertexCount; ++i) {
        EditorNavMeshBoundsVertex* vertex = new (MemoryManager::ScrapAlloc(sizeof(EditorNavMeshBoundsVertex), 8)) EditorNavMeshBoundsVertex;
        uint16_t index = static_cast<uint16_t>(i);
        vertex->Location = apMesh->Vertices[index].Location;
        vertex->iIndex = index;
        Vertices.Data()[i] = vertex;
    }
    uint32_t triangleCount = apMesh->Triangles.size;
    Triangles.SetSize(triangleCount);
    for (uint32_t i = 0; i < triangleCount; ++i) {
        EditorNavMeshBoundsTriangle* triangle = static_cast<EditorNavMeshBoundsTriangle*>(MemoryManager::ScrapAlloc(sizeof(EditorNavMeshBoundsTriangle), 8));
        uint16_t index = static_cast<uint16_t>(i);
        for (uint32_t j = 0; j < 3; ++j) {
            EditorNavMeshBoundsVertex* vertex = Vertices.Data()[apMesh->Triangles[index].Vertices[j]];
            triangle->Vertices[j] = vertex;
            if (vertex->Triangles.GetItemIndex(triangle) == 0xffffffff) {
                vertex->Triangles.Add(triangle);
            }
        }
        Triangles.Data()[i] = triangle;
    }
    for (uint32_t i = 0; i < Vertices.base.size; ++i) {
        EditorNavMeshBoundsVertex* vertex = Vertices.Data()[i];
        if (vertex->Triangles.base.size == 0) {
            vertex->Triangles.~Unknown142511ec0Array<EditorNavMeshBoundsTriangle>();
            MemoryManager::ScrapFree(vertex);
            Vertices.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_142511ec0
