// src/f4staging/f4blk_1424b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x1424b40e0
namespace f4m_1424b40e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424b40e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }

    void Add(const T& item)
    {
        Unknown1424b40e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// An edge between two navmesh vertices.  src: PC_PDB_2019 (layout)
struct BSNavmeshEdge {
    bool operator==(const BSNavmeshEdge& other) const
    {
        return (Vertices[0] == other.Vertices[0] && Vertices[1] == other.Vertices[1])
            || (Vertices[0] == other.Vertices[1] && Vertices[1] == other.Vertices[0]);
    }

    uint16_t Vertices[2];
};

// A navmesh triangle.  src: PC_PDB_2019 (layout)
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

struct BSNavmeshVertex;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

// A navmesh.  src: PC_PDB_2019 (layout, up to the triangles)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void BuildEdgeList(BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>* apReturnArray);

    BSIntrusiveRefCounted refCounted;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// Adds every edge of every triangle to the array, once whichever its direction.
// src: PC_PDB_2019 0x1424b40e0
void BSNavmesh::BuildEdgeList(BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>* apReturnArray)
{
    for (uint32_t i = 0; i < Triangles.size; ++i) {
        BSNavmeshTriangle& triangle = Triangles[i];
        BSNavmeshEdge newEdges[3];
        newEdges[0].Vertices[0] = triangle.Vertices[0];
        newEdges[0].Vertices[1] = triangle.Vertices[1];
        newEdges[1].Vertices[0] = triangle.Vertices[1];
        newEdges[1].Vertices[1] = triangle.Vertices[2];
        newEdges[2].Vertices[0] = triangle.Vertices[2];
        newEdges[2].Vertices[1] = triangle.Vertices[0];
        for (uint32_t j = 0; j < 3; ++j) {
            bool found = false;
            for (uint32_t k = 0; k < apReturnArray->size; ++k) {
                BSNavmeshEdge edge = (*apReturnArray)[k];
                if (edge == newEdges[j]) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                apReturnArray->Add(newEdges[j]);
            }
        }
    }
}
}   // namespace f4m_1424b40e0

// @f4 0x1424b4530
namespace f4m_1424b4530 {
class NiPoint2 {
public:
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
  NiPoint2 &operator=(const NiPoint2 &p) {
    x = p.x;
    y = p.y;
    return *this;
  }
  NiPoint2 &operator-=(const NiPoint2 &other) {
    x -= other.x;
    y -= other.y;
    return *this;
  }
  NiPoint2 operator-(const NiPoint2 &rhs) const {
    NiPoint2 copy(*this);
    copy -= rhs;
    return copy;
  }
};
typedef NiPoint3 BSNavmeshVertex;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned triangleFlags;
  char traversalFlags[4];
};
template <class T> struct NavArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned pad2;
  T &operator[](unsigned i) const { return data[i]; }
};

extern bool FUN_1424c6c40(const NiPoint2 &aSegment1Start,
                          const NiPoint2 &aSegment1End,
                          const NiPoint2 &aSegment2Start,
                          const NiPoint2 &aSegment2End,
                          NiPoint2 *apReturnIntersection);

class BSNavmesh {
public:
  char header[0x10];
  NavArray<BSNavmeshVertex> Vertices;
  NavArray<BSNavmeshTriangle> Triangles;
  int FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge,
                          const NiPoint2 &aStartPoint,
                          const NiPoint2 &aEndPoint,
                          NiPoint2 *apReturnIntersection);
};

// src: PC_PDB_2019 0x1424b4530
int BSNavmesh::FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge,
                                   const NiPoint2 &aStartPoint,
                                   const NiPoint2 &aEndPoint,
                                   NiPoint2 *apReturnIntersection) {
  NiPoint2 edgeVerts2D[3];
  for (int i = 0; i < 3; ++i) {
    const BSNavmeshVertex &vert = Vertices[Triangles[ausTri].vertices[i]];
    edgeVerts2D[i] = NiPoint2(vert.x, vert.y);
  }
  int iEdge = -1;
  for (int i = 0; i < 3 && iEdge == -1; ++i) {
    int iNext = (i + 1) % 3;
    if (i != aIgnoreEdge &&
        FUN_1424c6c40(edgeVerts2D[i], edgeVerts2D[iNext], aStartPoint,
                      aEndPoint, apReturnIntersection)) {
      NiPoint2 vec = aEndPoint - aStartPoint;
      NiPoint2 edgeVec = edgeVerts2D[iNext] - edgeVerts2D[i];
      if (vec.x * edgeVec.y - vec.y * edgeVec.x > 0.0f)
        iEdge = i;
    }
  }
  return iEdge;
}
}   // namespace f4m_1424b4530
