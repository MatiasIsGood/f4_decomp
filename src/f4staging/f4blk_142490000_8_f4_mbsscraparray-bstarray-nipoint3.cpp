// src/f4staging/f4blk_142490000_8_f4_mbsscraparray-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x1424986e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424986e0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 71; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
    bool IsDeleted() const { return static_cast<unsigned char>(TriangleFlags >> 5) & 1; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
};

struct BSNavmeshVertex;
class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSNavmeshTriangle *GetTriangle(unsigned short index) const {
        return static_cast<BSNavmeshTriangle *>(Triangles.data) + index;
    }
    void GetTrianglesForAABB(const NiPoint3 &, const NiPoint3 &,
                             BSScrapArray<unsigned short> &) const;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
template <> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSNavmesh *pPtr;
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshRef;

namespace BSPathing {
struct EdgeFoundVisitor {
    virtual ~EdgeFoundVisitor();
    virtual int Visit(BSNavmesh *, unsigned short, int) = 0;
};
} // namespace BSPathing
typedef bool SelectEdge(BSNavmesh *, unsigned short, int, const BSNavmeshTriangle &, unsigned char);
namespace {
template <class F>
bool ForEachEdgeWithinRadius(F &, const MeshRef &, const NiPoint3 &, float, unsigned char,
                             BSPathing::EdgeFoundVisitor &);

// src: PC_PDB_2019 0x1424986e0
template <>
bool ForEachEdgeWithinRadius<SelectEdge>(SelectEdge &arSelectionFunctor, const MeshRef &aspMesh,
                                         const NiPoint3 &arLocation, float afRadius,
                                         unsigned char aucActorTraversalFlags,
                                         BSPathing::EdgeFoundVisitor &arVisitor) {
    MemoryContext context;
    BSNavmesh *mesh = aspMesh.pPtr;
    float bound = afRadius * 1.41421356f;
    BSScrapArray<unsigned short> trianglesA;
    const float &x = arLocation.x;
    const float &y = arLocation.y;
    const float &z = arLocation.z;
    mesh->GetTrianglesForAABB(NiPoint3(x - bound, y - bound, z), NiPoint3(x + bound, y + bound, z),
                              trianglesA);

    bool more = true;
    unsigned count = trianglesA.size;
    for (unsigned i = 0; i < count && more; ++i) {
        unsigned short index = trianglesA[i];
        const BSNavmeshTriangle *triangle = mesh->GetTriangle(index);
        if (triangle && !triangle->IsDeleted()) {
            for (int edge = 0; edge < 3 && more; ++edge) {
                if (arSelectionFunctor(mesh, index, edge, *triangle, aucActorTraversalFlags))
                    more = arVisitor.Visit(mesh, index, edge) == 1;
            }
        }
    }
    return more;
}
} // namespace
}   // namespace f4m_1424986e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
