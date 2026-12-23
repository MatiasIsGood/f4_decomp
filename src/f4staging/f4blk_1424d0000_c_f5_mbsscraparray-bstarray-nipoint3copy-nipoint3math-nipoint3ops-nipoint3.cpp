// src/f4staging/f4blk_1424d0000_c_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1424dc540
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424dc540 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline float BroadcastDot(__m128 v) { return _mm_shuffle_ps(v, v, 0).m128_f32[0]; }

// Packed operations load and store each point at a 16-byte boundary.
class __declspec(align(16)) NiPoint3ASSE : public NiPoint3A {
  public:
    NiPoint3ASSE() {}
    NiPoint3ASSE(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
    }
    NiPoint3ASSE(const NiPoint3ASSE& arPt) { _mm_store_ps(&x, _mm_load_ps(&arPt.x)); }
    NiPoint3ASSE& operator=(const NiPoint3ASSE& arPt) {
        _mm_store_ps(&x, _mm_load_ps(&arPt.x));
        return *this;
    }
    NiPoint3ASSE& operator*=(float afScalar) {
        _mm_store_ps(&x, _mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScalar)));
        return *this;
    }
    NiPoint3ASSE operator-(const NiPoint3ASSE& arPt) const {
        NiPoint3ASSE result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x)));
        return result;
    }
    NiPoint3ASSE operator+(const NiPoint3ASSE& arPt) const {
        NiPoint3ASSE result;
        _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x)));
        return result;
    }
    NiPoint3ASSE operator*(float afScalar) const {
        NiPoint3ASSE result(*this);
        result *= afScalar;
        return result;
    }
    __m128 DotSimd(const NiPoint3ASSE& arPt) const {
        __m128 prod = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x));
        __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
        prod = _mm_add_ss(prod, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        prod = _mm_add_ss(prod, yz);
        return prod;
    }
    __m128 SqrLengthSimd() const {
        __m128 prod = _mm_load_ps(&x);
        prod = _mm_mul_ps(prod, prod);
        __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
        prod = _mm_add_ss(prod, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        prod = _mm_add_ss(prod, yz);
        return prod;
    }
    float SqrLength() const { return SqrLengthSimd().m128_f32[0]; }
};

struct BSNavmeshVertex {
    BSNavmeshVertex(const NiPoint3& arLocation) : location(arLocation) {}
    NiPoint3 location;
};

struct BSNavmeshTriangle {
    bool IsDeleted() const { return ((triangleFlags >> 5) & 1) != 0; }
    unsigned short GetVertexIndex(unsigned int aiIndex) const { return vertices[aiIndex]; }
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class NavmeshArray : public BSTArray<T, Allocator> {
  public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    unsigned int QSize() const { return size; }
};

template <class T> class BSScrapArray : public NavmeshArray<T, BSScrapArrayAllocator> {
  public:
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    unsigned short AddVertex(const BSNavmeshVertex& aVertex);

    NavmeshArray<BSNavmeshVertex> Vertices;
    NavmeshArray<BSNavmeshTriangle> Triangles;
};

class TESObjectCELL;
class TESChildCell {
  public:
    virtual TESObjectCELL* GetSaveParentCell() const;
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
  public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;

struct BSFastNavmeshTriangleHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangleIndex;
};
struct BSFastNavmeshEdgeHandle {
    BSFastNavmeshTriangleHandle Triangle;
    int iEdgeIndex;
};

// GatherOpenEdges has internal linkage and takes a mesh pointer and a scrap array by reference.
extern void FUN_1424defc0(const NavMeshPtr& arspNavmesh, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA,
                          unsigned short aStartTriIndex, unsigned short aEndTriIndex);

// Edge direction tolerance and maximum vertical separation.
extern const float DAT_14302ea60;
static const float DAT_142c66a64 = 32.0f;

namespace DynamicNavmesh {
class BuildThread {
  private:
    void TessellateConnectableEdges(NavMeshPtr& arspNavmeshA, NavMeshPtr& arspNavmeshB, bool& arOUTTouchedA,
                                    bool& arOUTTouchedB);
    void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex,
                                        unsigned short aVertIndex,
                                        BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA);
};
} // namespace DynamicNavmesh

// Split only at an interior projection that clears both endpoints and lies near the other vertex.
static inline bool FindTessellationPoint(const NiPoint3ASSE& arPoint, const NiPoint3ASSE& arStart,
                                         const NiPoint3ASSE& arEnd, NiPoint3ASSE& arOut) {
    NiPoint3ASSE edge = arEnd - arStart;
    float t = BroadcastDot((arPoint - arStart).DotSimd(edge)) / _mm_cvtss_f32(edge.SqrLengthSimd());
    if (t > 0.0f && t < 1.0f) {
        NiPoint3ASSE closest = edge * t + arStart;
        if ((closest - arStart).SqrLength() > 25.0f && (closest - arEnd).SqrLength() > 25.0f &&
            fabs(closest.z - arPoint.z) < DAT_142c66a64 && (closest - arPoint).SqrXYLength() < 1024.0f) {
            arOut = closest;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x1424dc540
void DynamicNavmesh::BuildThread::TessellateConnectableEdges(NavMeshPtr& arspNavmeshA,
                                                             NavMeshPtr& arspNavmeshB, bool& arOUTTouchedA,
                                                             bool& arOUTTouchedB) {
    arOUTTouchedA = false;
    arOUTTouchedB = false;
    bool bDone;
    do {
        bDone = true;
        BSScrapArray<BSFastNavmeshEdgeHandle> openEdgesA;
        BSScrapArray<BSFastNavmeshEdgeHandle> openEdgesB;
        FUN_1424defc0(arspNavmeshA, openEdgesA, 0, 0xffff);
        FUN_1424defc0(arspNavmeshB, openEdgesB, 0, 0xffff);
        for (unsigned int a = 0; a < openEdgesA.QSize(); ++a) {
            const BSFastNavmeshEdgeHandle& edgeA = openEdgesA[a];
            const BSNavmeshTriangle& triA = arspNavmeshA->Triangles[edgeA.Triangle.usTriangleIndex];
            if (triA.IsDeleted())
                continue;
            const NiPoint3& a0 = arspNavmeshA->Vertices[triA.GetVertexIndex(edgeA.iEdgeIndex)].location;
            const NiPoint3& a1 =
                arspNavmeshA->Vertices[triA.GetVertexIndex((edgeA.iEdgeIndex + 1) % 3)].location;
            NiPoint3 dirA = a1 - a0;
            dirA.Unitize();
            for (unsigned int b = 0; b < openEdgesB.QSize(); ++b) {
                const BSFastNavmeshEdgeHandle& edgeB = openEdgesB[b];
                const BSNavmeshTriangle& triB = arspNavmeshB->Triangles[edgeB.Triangle.usTriangleIndex];
                if (triB.IsDeleted())
                    continue;
                const NiPoint3& b0 = arspNavmeshB->Vertices[triB.GetVertexIndex(edgeB.iEdgeIndex)].location;
                const NiPoint3& b1 =
                    arspNavmeshB->Vertices[triB.GetVertexIndex((edgeB.iEdgeIndex + 1) % 3)].location;
                NiPoint3 dirB = b1 - b0;
                dirB.Unitize();
                if (dirB.Dot(-dirA) < DAT_14302ea60)
                    continue;
                NiPoint3ASSE newVertLoc;
                if (FindTessellationPoint(b0, a0, a1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshA;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, a, usNewVert, openEdgesA);
                    bDone = false;
                    arOUTTouchedA = true;
                    break;
                } else if (FindTessellationPoint(b1, a0, a1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshA;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, a, usNewVert, openEdgesA);
                    bDone = false;
                    arOUTTouchedA = true;
                    break;
                } else if (FindTessellationPoint(a0, b0, b1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshB;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, b, usNewVert, openEdgesB);
                    bDone = false;
                    arOUTTouchedB = true;
                } else if (FindTessellationPoint(a1, b0, b1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshB;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, b, usNewVert, openEdgesB);
                    bDone = false;
                    arOUTTouchedB = true;
                }
            }
        }
    } while (!bDone);
}
}   // namespace f4m_1424dc540
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
