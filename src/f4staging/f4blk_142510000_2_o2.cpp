// src/f4staging/f4blk_142510000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x142512850
namespace f4m_142512850 {
// src: PC_PDB_2019 0x142512850

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

template <class T>
struct BSScrapArray {
    T operator[](unsigned int auiIndex) const { return m_pData[auiIndex]; }
    unsigned int GetSize() const { return m_uiSize; }

    char m_pad0[8];
    T* m_pData;
    char m_pad1[0x18 - 0x10];
    unsigned int m_uiSize;
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 m_Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> m_Triangles;
    unsigned short m_iIndex;
    char m_pad0[0x34 - 0x32];
    unsigned int m_iEdgeCounter;
};

struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* m_pVertices[3];
};

class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> m_Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> m_Triangles;
};

bool FUN_142512850(EditorNavMeshBounds* pThis, EditorNavMeshBoundsVertex const* apVertex)
{
    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        apVertex->m_Triangles[i]->m_pVertices[0]->m_iEdgeCounter = 0;
        apVertex->m_Triangles[i]->m_pVertices[1]->m_iEdgeCounter = 0;
        apVertex->m_Triangles[i]->m_pVertices[2]->m_iEdgeCounter = 0;
    }

    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        apVertex->m_Triangles[i]->m_pVertices[0]->m_iEdgeCounter++;
        apVertex->m_Triangles[i]->m_pVertices[1]->m_iEdgeCounter++;
        apVertex->m_Triangles[i]->m_pVertices[2]->m_iEdgeCounter++;
    }

    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        for (__int64 j = 0; j < 3; ++j)
        {
            if (apVertex->m_Triangles[i]->m_pVertices[j]->m_iEdgeCounter == 1)
                return true;
        }
    }

    return false;
}
}   // namespace f4m_142512850

// @f4 0x142512950
namespace f4m_142512950 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142512950Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void clear()
    {
        if (data) {
            size = 0;
        }
    }

    uint32_t push_back(T value)
    {
        Unknown142512950Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

struct GraphNode;

// Up to three neighbours of a node.
struct NodeLinks {
    GraphNode* nodes[3];
};

struct GraphNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArrayHeapAllocator links;
    BSTArrayBase linkCount;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t mark;
};

void FUN_142512950(void* owner, GraphNode* node, ScrapArray<GraphNode*>* result)
{
    if (!node || !result) {
        return;
    }
    result->clear();
    uint32_t count = node->linkCount.size;
    NodeLinks** links;
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                if (entry->nodes[j]) {
                    entry->nodes[j]->mark = 0;
                }
            }
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                if (entry->nodes[j]) {
                    ++entry->nodes[j]->mark;
                }
            }
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                GraphNode* other = entry->nodes[j];
                if (other && other->mark == 1 && other != node) {
                    result->push_back(other);
                }
            }
        }
    }
}
}   // namespace f4m_142512950

// @f4 0x142512b20
namespace f4m_142512b20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown142512b20Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142512b20Functor {
    const void* const* vtable;
    Unknown142512b20Allocator* allocator;
};

// A BSScrapArray of pointers.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
struct Unknown142512b20Array {
    T* Data() const { return static_cast<T*>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown142512b20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }

    Unknown142512b20Allocator allocator;
    BSTArrayBase base;
};

struct EditorNavMeshBoundsTriangle;

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 (EditorNavMeshBoundsVertex)
struct EditorNavMeshBoundsVertex {
    float Location[3];
    Unknown142512b20Array<EditorNavMeshBoundsTriangle*> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 (EditorNavMeshBoundsTriangle)
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// The editor's navmesh bounds.  src: PC_PDB_2019 (EditorNavMeshBounds)
class EditorNavMeshBounds {
public:
    void FUN_142512b20(const EditorNavMeshBoundsVertex* apVertex, Unknown142512b20Array<EditorNavMeshBoundsVertex*>* apAdjancentVerts);

    Unknown142512b20Array<EditorNavMeshBoundsVertex*> Vertices;
    Unknown142512b20Array<EditorNavMeshBoundsTriangle*> Triangles;
};

// Fills the array with the other vertices of every triangle using the vertex, each once.  src: PC_PDB_2019 0x142512b20
void EditorNavMeshBounds::FUN_142512b20(const EditorNavMeshBoundsVertex* apVertex, Unknown142512b20Array<EditorNavMeshBoundsVertex*>* apAdjancentVerts)
{
    apAdjancentVerts->Clear();
    for (uint32_t i = 0; i < apVertex->Triangles.base.size; ++i) {
        for (int32_t j = 0; j < 3; ++j) {
            EditorNavMeshBoundsVertex* vertex = apVertex->Triangles.Data()[i]->Vertices[j];
            if (vertex != apVertex && apAdjancentVerts->GetItemIndex(vertex) == 0xffffffff) {
                apAdjancentVerts->Add(vertex);
            }
        }
    }
}
}   // namespace f4m_142512b20

// @f4 0x142512c50
namespace f4m_142512c50 {
// src: PC_PDB_2019 0x142512c50

struct NavMeshVertex;

struct NavMeshTrianglePtr {
    NavMeshVertex* v[3];

    bool HasVertex(NavMeshVertex* p) const {
        return v[0] == p || v[1] == p || v[2] == p;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* getData() { return (T*)data; }
    uint32_t getSize() const { return size; }
    T& operator[](uint32_t i) { return getData()[i]; }
};

class EditorNavMeshBounds;
extern bool FUN_142512dd0(EditorNavMeshBounds*, NavMeshVertex*, NavMeshVertex*, NavMeshTrianglePtr*);

class EditorNavMeshBounds {
public:
    uint8_t unk00[8];
    BSTArray<EditorNavMeshBounds*> children;
    uint8_t unk20[8];
    BSTArray<NavMeshTrianglePtr*> triangles;

    bool CanMakeTriangle(NavMeshVertex* apV1, NavMeshVertex* apV2, NavMeshVertex* apV3, EditorNavMeshBounds* apBounds);
};

bool EditorNavMeshBounds::CanMakeTriangle(NavMeshVertex* apV1, NavMeshVertex* apV2, NavMeshVertex* apV3, EditorNavMeshBounds* apBounds) {
    uint32_t n = triangles.getSize();
    for (uint32_t i = 0; i < n; ++i) {
        NavMeshTrianglePtr* tri = triangles[i];
        int32_t h1 = tri->HasVertex(apV1) ? 1 : 0;
        int32_t h2 = tri->HasVertex(apV2) ? 1 : 0;
        int32_t h3 = tri->HasVertex(apV3) ? 1 : 0;
        if (h1 + h2 + h3 == 3) {
            return false;
        }
        if (h1 != 1 || h3 != h1) {
            if (!FUN_142512dd0(this, apV1, apV3, tri)) {
                return false;
            }
        }
    }

    for (uint32_t i = 0; i < apBounds->children.getSize(); ++i) {
        if (apBounds->children[i]) {
            for (uint32_t j = 0; j < apBounds->children[i]->triangles.getSize(); ++j) {
                if (!FUN_142512dd0(this, apV1, apV3, apBounds->children[i]->triangles[j])) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_142512c50
