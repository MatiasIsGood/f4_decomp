// src/f4staging/f4blk_1424b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1424b5180
namespace f4m_1424b5180 {
struct CirclePoint {
  float x, y, z;
  CirclePoint() {}
  CirclePoint &operator=(const CirclePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  CirclePoint(const CirclePoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct FlatCircle {
  CirclePoint center;
  float radius;
};
struct CircleSegment {
  CirclePoint start, end;
  CircleSegment(const CirclePoint &a, const CirclePoint &b)
      : start(a), end(b) {}
};

enum IntersectionKind {
  NoContact,
  SecondOnly,
  FirstOnly,
  Tangent,
  TwoCrossings,
  Enclosed
};
enum SegmentLocation { Unclassified, Interior, Endpoint };

struct NavXY {
  float x, y;
  NavXY &operator=(const NavXY &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct CircleContact {
  SegmentLocation location;
  NavXY point;
  float fraction;
};

struct CircleIntersections {
  IntersectionKind kind;
  CircleContact contacts[2];
};

struct NavTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  float height;
  unsigned flags;
  signed char traversal;
};

template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};

struct NavMeshGeometry {
  void *vtable;
  unsigned referenceCount;
  NavArray<CirclePoint> vertices;
  NavArray<NavTriangle> triangles;
};

extern bool FUN_1424c8a80(const FlatCircle &, const CircleSegment &,
                          CircleIntersections &);
extern float FUN_141b12e50(float low, float high);

struct NavCrossing {
  int found, edge;
  NavXY point;
};

struct EdgeContact {
  int edge;
  NavXY point;
  NavXY start;
  int direction;
  void assign(int index, const NavXY &hit, const NavXY &origin, int ordering) {
    edge = index;
    point = hit;
    start = origin;
    direction = ordering;
  }
};
extern int FUN_1424b9480(const void *, const void *);

void FUN_1424b5180(const NavMeshGeometry &mesh, NavCrossing &out,
                   unsigned short face, const NavXY &start, int direction,
                   FlatCircle &circle) {
  out.found = 0;
  CirclePoint corners[3];
  for (int i = 0; i < 3; ++i)
    corners[i] = mesh.vertices[mesh.triangles[face].vertices[i]];
  EdgeContact contacts[6];
  unsigned count = 0;
  for (int edge = 0; edge < 3; ++edge) {
    CircleSegment segment(corners[edge], corners[(edge + 1) % 3]);
    CircleIntersections hits;
    FUN_1424c8a80(circle, segment, hits);
    switch (hits.kind) {
    case TwoCrossings:
      contacts[count++].assign(edge, hits.contacts[1].point, start, direction);
      // Fall through to record the first contact as well.
    case SecondOnly:
    case FirstOnly:
      contacts[count++].assign(edge, hits.contacts[0].point, start, direction);
      break;
    case Tangent:
      circle.radius += FUN_141b12e50(-0.1f, 0.1f);
      --edge;
      break;
    }
  }
  if (count) {
    qsort(contacts, count, sizeof(EdgeContact), FUN_1424b9480);
    const EdgeContact &hit = direction ? contacts[count - 1] : contacts[0];
    out.found = 1;
    out.point = hit.point;
    out.edge = hit.edge;
  }
}
}   // namespace f4m_1424b5180

// @f4 0x1424b5450
namespace f4m_1424b5450 {
class NiPoint2
{
public:
    NiPoint2(float aX, float aY) : x(aX), y(aY) {}
    float x;
    float y;
};

struct BSNavmeshVertex
{
    float x, y, z;
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];  // Three corner indices; field name inferred.
    uint16_t edges[3];     // Three neighbor indices; field name inferred.
    float uiUnknown0C;      // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
    uint8_t uiUnknown14;   // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

struct BSNavmeshEdge
{
    uint16_t first, second;  // Endpoint names inferred.
    BSNavmeshEdge() {}
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;

    BSNavmeshEdge GetEdge(unsigned short aiTriangle, int aiEdge)
    {
        BSNavmeshEdge edge;
        edge.first = Triangles[aiTriangle].vertices[static_cast<unsigned int>(aiEdge)];
        edge.second = Triangles[aiTriangle].vertices[static_cast<unsigned int>((aiEdge + 1) % 3)];
        return edge;
    }

    bool DoesSegmentCrossEdge(unsigned short aiTriangle, int aiEdge,
        const NiPoint2& aSegmentStart, const NiPoint2& aSegmentEnd);
};

class BSNavmeshMath
{
public:
    static bool Find2DIntersection(const NiPoint2&, const NiPoint2&,
        const NiPoint2&, const NiPoint2&);
};

// src: PC_PDB_2019 0x1424b5450
bool BSNavmesh::DoesSegmentCrossEdge(unsigned short aiTriangle, int aiEdge,
    const NiPoint2& aSegmentStart, const NiPoint2& aSegmentEnd)
{
    const BSNavmeshEdge edge = GetEdge(aiTriangle, aiEdge);
    const BSNavmeshVertex& start = Vertices[edge.first];
    const BSNavmeshVertex& end = Vertices[edge.second];
    NiPoint2 vert1(start.x, start.y);
    NiPoint2 vert2(end.x, end.y);
    return BSNavmeshMath::Find2DIntersection(vert1, vert2, aSegmentStart, aSegmentEnd);
}
}   // namespace f4m_1424b5450

// @f4 0x1424b5510
namespace f4m_1424b5510 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
};

struct Work {
    uint8_t body[0x30];
};

void FUN_14255b100(Work* w);
bool FUN_14255b1a0(Work* w, void* a, void* b, bool x, bool y);
void FUN_14255b140(Work* w);

bool FUN_1424b5510(void* a, void* b)
{
    ContextSlot context(0x48);
    Work w;
    FUN_14255b100(&w);
    bool ok = FUN_14255b1a0(&w, a, b, true, true);
    FUN_14255b140(&w);
    context.Restore();
    return ok;
}
}   // namespace f4m_1424b5510

// @f4 0x1424b5a00
namespace f4m_1424b5a00 {
class DoorReference {
public:
    virtual ~DoorReference();
    volatile long references;
};
struct BSNavmeshClosedDoorInfo {
    DoorReference* door;
    unsigned long long triangles;
    ~BSNavmeshClosedDoorInfo() {
        DoorReference* ref = door;
        if (ref && _InterlockedDecrement(&ref->references) == 0) delete ref;
    }
};
struct BSNavmeshTriangle {
    unsigned short vertexIndices[3], adjacentTriangles[3];
    unsigned edgeData, traversalData;
    unsigned char flags;
};
template<class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* items() { return static_cast<T*>(data); }
    void clear() {
        T* it = items();
        if (it) {
            if (size) { size_t remaining = size; do { it->~T(); ++it; } while (--remaining); }
            Deallocate();
            size = 0;
        }
    }
};
class BSNavmesh {
public:
    void* methods;
    unsigned long long refState;
    NavArray<void*> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
    NavArray<void*> ExtraEdgeInfo;
    NavArray<void*> DoorPortals;
    NavArray<BSNavmeshClosedDoorInfo> ClosedDoors;
    void ClearAllClosedDoors();
};
// src: PC_PDB_2019 0x1424b5a00
void BSNavmesh::ClearAllClosedDoors() {
    const unsigned short count = static_cast<unsigned short>(Triangles.size);
    for (unsigned short index = 0; index < count; ++index)
        Triangles.items()[index].flags &= ~8;
    ClosedDoors.clear();
}
}   // namespace f4m_1424b5a00
