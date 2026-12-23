// src/f4staging/f4blk_142520000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <float.h>

// @f4 0x142525910
namespace f4m_142525910 {
class NiPoint3 {
  public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 &operator*=(float k) {
        x *= k;
        y *= k;
        z *= k;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &p) const {
        return NiPoint3(x + p.x, y + p.y, z + p.z);
    }
    NiPoint3 operator-(const NiPoint3 &p) const {
        return NiPoint3(x - p.x, y - p.y, z - p.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmeshInfo {
  public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
};
class BSPathingLocation {
  public:
    NiPoint3 Location;
    const BSNavmeshInfo *pNavMesh;
    void *pNavMeshes, *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *,
                      unsigned short) throw();
    BSPathingLocation &operator=(const BSPathingLocation &) throw();
    ~BSPathingLocation() throw();
};
class BSVirtualPathingNode {
  public:
    BSPathingLocation Location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned triangleFlags;
    unsigned char traversalFlags;
};
template <class T> struct NavmeshArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T &operator[](unsigned i) const {
        return static_cast<const T *>(data)[i];
    }
};
class BSNavmesh {
  public:
    void *vtable;
    unsigned long long refCount;
    NavmeshArray<NiPoint3> Vertices;
    NavmeshArray<BSNavmeshTriangle> Triangles;
    NiPoint3 GetCenter(unsigned short index) const {
        const BSNavmeshTriangle &triangle = Triangles[index];
        NiPoint3 center(Vertices[triangle.vertices[0]]);
        center += Vertices[triangle.vertices[1]];
        center += Vertices[triangle.vertices[2]];
        center *= 0.333333f;
        return center;
    }
};
class IPathBuilderTracker {};
class NullPathBuilderTracker : public IPathBuilderTracker {};
struct BSPathingActorAttributes {
    float fRadius;
};
class BSPathingRequest {
  public:
    char pathingParameters[192];
    BSPathingActorAttributes ActorAttributes;
};
class BSScrapArrayAllocator {
  public:
    void *pScrapHeap;
    void *pBuffer;
    unsigned uiAllocSize;
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_14248a5b0(BSPathingLocation *self) throw();
extern class BSNavmeshInfo const *
FUN_142489760(BSPathingLocation const *self) throw();
extern bool FUN_14250ee00(BSNavmeshInfo const *self,
                          class BSNavmesh *&aReturnNavMeshPtr) throw();
extern bool FUN_1424b2d30(BSNavmesh *self, class NiPoint3 const &aLocation,
                          float afRadius, unsigned short *apRetTriIndex,
                          int *apRetEdgeIndex, bool abFlipForStartNode) throw();
extern bool FUN_1424aedf0(BSNavmesh *self, unsigned short ausTriIndex,
                          int aiEdgeIndex, class NiPoint3 *apRetVert1,
                          class NiPoint3 *apRetVert2) throw();
extern class BSNavmeshInfo *FUN_1424acdf0(BSNavmesh const *self) throw();
extern bool FUN_141b10d50(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiReserveSize,
                          unsigned int auiElemSize) throw();
extern bool FUN_1424afdf0(BSNavmesh *self,
                          class BSNavmeshInfo const *apNavMeshInfo,
                          void *arOUTPortalTriangleIndicesA) throw();
extern class IPathBuilderTracker &
FUN_1424c2a60(BSPathingRequest const *self) throw();
extern class NullPathBuilderTracker &FUN_1424c3d40() throw();
extern void FUN_142520480(IPathBuilderTracker *self, char const *apFormatString,
                          ...) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator *self) throw();
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {
        pScrapHeap = 0;
        pBuffer = 0;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, &functor, 0, sizeof(T));
    }
    ~BSScrapArray() {
        if (pBuffer) {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(pBuffer)[i]; }
};
class BSPathBuilder {
    void *vtable;
    BSPathingLocation StartLocation;
    BSPathingRequest *spRequest;
    bool FindEntryPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                        BSPathingLocation &);
};

// src: PC_PDB_2019 0x142525910
bool BSPathBuilder::FindEntryPoint(BSVirtualPathingNode *apPrevNode,
                                   BSVirtualPathingNode *apCurrentNode,
                                   BSPathingLocation &aRetLocation) {
    FUN_14248a5b0(&apCurrentNode->Location);
    BSNavmesh *pcurrentMesh = 0;
    if (!FUN_14250ee00(FUN_142489760(&apCurrentNode->Location), pcurrentMesh))
        return false;
    if (apCurrentNode->Location.uiClientData & 2) {
        const NiPoint3 &previous = apPrevNode->Location.Location;
        const NiPoint3 &origin =
            FUN_142489760(&apCurrentNode->Location)->ApproxLocation;
        float dx = previous.x - origin.x;
        float dy = previous.y - origin.y;
        float dz = previous.z - origin.z;
        float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        int iedge = -1;
        unsigned short usTriIndex = 0xffff;
        if (FUN_1424b2d30(pcurrentMesh, apPrevNode->Location.Location,
                          distance * 2, &usTriIndex, &iedge, true)) {
            NiPoint3 point1, point2;
            FUN_1424aedf0(pcurrentMesh, usTriIndex, iedge, &point1, &point2);
            NiPoint3 center = pcurrentMesh->GetCenter(usTriIndex);
            aRetLocation =
                BSPathingLocation((point1 + point2) * 0.45f + center * 0.1f,
                                  FUN_1424acdf0(pcurrentMesh), usTriIndex);
            return true;
        }
    } else {
        BSScrapArray<int> portalTriangles;
        FUN_1424afdf0(pcurrentMesh, FUN_142489760(&apPrevNode->Location),
                      &portalTriangles);
        int bestTriangle = 0xffff;
        const unsigned count = portalTriangles.size;
        for (unsigned i = 0; i < count; ++i) {
            if (spRequest->ActorAttributes.fRadius > 150 &&
                (pcurrentMesh
                     ->Triangles[static_cast<unsigned short>(
                         portalTriangles[i])]
                     .traversalFlags &
                 1))
                continue;
            if ((pcurrentMesh->GetCenter(
                     static_cast<unsigned short>(portalTriangles[i])) -
                 StartLocation.Location)
                    .Length() < FLT_MAX)
                bestTriangle = portalTriangles[i];
        }
        if (bestTriangle != 0xffff) {
            IPathBuilderTracker &tracker =
                spRequest ? FUN_1424c2a60(spRequest) : FUN_1424c3d40();
            FUN_142520480(&tracker, "Found valid portal");
            unsigned short index = static_cast<unsigned short>(bestTriangle);
            NiPoint3 center = pcurrentMesh->GetCenter(index);
            aRetLocation = BSPathingLocation(
                center, FUN_142489760(&apCurrentNode->Location), index);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142525910
