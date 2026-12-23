// src/f4staging/f4blk_1408b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include <string.h>

// @f4 0x1408b0210
namespace f4m_1408b0210 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FUN_1424b46f0(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool FUN_1424aedf0(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool FUN_1424b3360(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE FUN_1424af6b0(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool FUN_1424af450(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool FUN_1424c75f0(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::FUN_1424af450(edge, matchingEdge);
    }
};

// A lambda that decides edge by edge whether the ray may cross (its type has no name in C++).
struct EdgeFilterLambda_1408b0210 {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return FUN_1408af750(from, to, edgeType);
    }

    // the lambda's operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_1408af750(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    bool FUN_1408b0210(FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterLambda_1408b0210& canTraverse,
                       BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float DAT_14302e784;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
bool BSNavmeshRaycast::FUN_1408b0210(FindMatchingEdgeFunctorUseHandles& matchEdge,
                                     EdgeFilterLambda_1408b0210& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FUN_1424b46f0(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::FUN_1424af6b0(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->FUN_1424aedf0(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::FUN_1424c75f0(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * DAT_14302e784;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->FUN_1424b3360(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}
}   // namespace f4m_1408b0210

// @f4 0x1408b0690
namespace f4m_1408b0690 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = FUN_1410b6b10(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_1408b0690(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1408b0690

// @f4 0x1408b08a0
namespace f4m_1408b08a0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = FUN_1410b6b10(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_1408b08a0(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1408b08a0

// @f4 0x1408b0ab0
namespace f4m_1408b0ab0 {
// NiPoint3  // src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    void* pNavMesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
    }
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : BSFastNavmeshTriHandle(other), Location(other.Location)
    {
    }
};

// CombatFlagsT  // src: PDB 1.10.155
struct CombatFlagsT
{
    char Flags;
};

// CombatNavmeshSearchNode  // src: PDB 1.10.155
struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT Flags;

    CombatNavmeshSearchNode() {}

    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& other)
        : BSFastNavmeshTriLocation(other), fDistance(other.fDistance), usUserData(other.usUserData),
          ucGoalIndex(other.ucGoalIndex), Flags(other.Flags)
    {
    }
};

// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct CombatNavmeshSearchNodeArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_1408b0ab0(CombatNavmeshSearchNodeArray* array, unsigned int aiStartIndex, int aiCount, const CombatNavmeshSearchNode* aP0)
{
    CombatNavmeshSearchNode* dest = (CombatNavmeshSearchNode*)array->allocator.data + aiStartIndex;
    for (unsigned int i = 0; i < (unsigned int)aiCount; ++i)
    {
        if (dest != nullptr)
            new (dest) CombatNavmeshSearchNode(*aP0);
        ++dest;
    }
}
}   // namespace f4m_1408b0ab0

// @f4 0x1408b0ca0
namespace f4m_1408b0ca0 {
namespace CombatMathUtilities
{
	// A shape kept as a raw 160-byte buffer.  src: PC_PDB_2019 0x1408b0ca0
	class GenericShape {
	public:
		unsigned char pBuffer[160];
	};
}

// Small-buffer allocator: a capacity word (bit 31 set while the elements live in the inline
// buffer), then either the heap pointer or N bytes of inline storage.  src: PC_PDB_2019 0x1408b0ca0
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
	void* GetBuffer() { return (capacity & 0x80000000u) ? static_cast<void*>(data.local) : data.heap; }

	uint32_t capacity;
	union {
		void* heap;
		char local[N];
	} data;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b0ca0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x1408b0ca0
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->GetBuffer()) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::
	ConstructItems<const CombatMathUtilities::GenericShape&>(uint32_t, uint32_t, const CombatMathUtilities::GenericShape&);
}   // namespace f4m_1408b0ca0

// @f4 0x1408b0da0
namespace f4m_1408b0da0 {
namespace CombatMathUtilities {
struct Cone { unsigned char data[40]; };
struct GenericShape {
    unsigned char data[160];
    GenericShape(const Cone& cone) { memcpy_s(data, sizeof(data), &cone, sizeof(cone)); }
};
}
template <unsigned N>
struct BSTSmallArrayHeapAllocator {
    unsigned capacity;
    union { void* heap; unsigned char local[N]; };
};
template <class T, class Allocator>
struct BSTArray : Allocator {
    unsigned size;
    template <class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
typedef BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > ShapeArray;
template <> template <>
// src: PC_PDB_2019 0x1408b0da0
void ShapeArray::ConstructItems<CombatMathUtilities::Cone>(unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::Cone aP0)
{
    using CombatMathUtilities::GenericShape;
    GenericShape* next = static_cast<GenericShape*>(capacity & 0x80000000 ? static_cast<void*>(local) : heap) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) GenericShape(aP0);
}
}   // namespace f4m_1408b0da0

// @f4 0x1408b0e20
namespace f4m_1408b0e20 {
// A 3D point.  src: PC_PDB_2019 0x1408b0e20; copy form: Library L0320 / L0369
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

	float x;
	float y;
	float z;
};

// Two values kept together.  src: PC_PDB_2019 0x1408b0e20
template <class T1, class T2>
struct BSTTuple {
	BSTTuple(const T1& a, const T2& b) : first(a), second(b) {}

	T1 first;
	T2 second;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b0e20
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
	template <class P0, class P1>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0, P1 aP1);
};

// Constructs aiCount elements from (aP0, aP1), starting at aiStartIndex.
// src: PC_PDB_2019 0x1408b0e20
template <class T, class Allocator>
template <class P0, class P1>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0, P1 aP1)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0, aP1);
	}
}

template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::
	ConstructItems<NiPoint3, float>(uint32_t, uint32_t, NiPoint3, float);
}   // namespace f4m_1408b0e20

// @f4 0x1408b0f30
namespace f4m_1408b0f30 {
struct Elem_1408b0f30
{
    explicit Elem_1408b0f30(const void* src) { memcpy_s(data, 0xa0, src, 0x14); }
    char data[0xa0];
};

struct Storage_1408b0f30
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union {
        Elem_1408b0f30* heap;   // 0x08
        char inlineData[8];
    };
};

void FUN_1408b0f30(Storage_1408b0f30* self, uint32_t index, uint32_t count, const void* src)
{
    Elem_1408b0f30* base = (self->flags & 0x80000000) ? (Elem_1408b0f30*)&self->heap : self->heap;
    Elem_1408b0f30* p = base + index;
    for (uint32_t i = 0; i < count; ++i, ++p)
        new (p) Elem_1408b0f30(src);
}
}   // namespace f4m_1408b0f30

// @f4 0x1408b0fb0
namespace f4m_1408b0fb0 {
namespace CombatMathUtilities {
class __declspec(align(16)) GenericShape {
public:
    float fData[40];
};
}

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return bLocal ? (void*)LocalBuffer : pHeapBuffer; }
    const void* QBuffer() const { return bLocal ? (const void*)LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;
    const_iterator begin() const { if (!size) return 0; return (const T*)this->QBuffer(); }
    const_iterator end() const { if (!size) return 0; return (const T*)this->QBuffer() + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->QBuffer())[auiIndex]; }
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);
    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDestArray) const;
};

typedef CombatMathUtilities::GenericShape Shape_1408b0fb0;
typedef BSTSmallArrayHeapAllocator<320> ShapeAllocator_1408b0fb0;

// src: PC_PDB_2019 0x1408b0fb0
template <>
template <>
bool BSTArray<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>::CopyTo<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>(BSTArray<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.uiCapacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<ShapeAllocator_1408b0fb0>(&arDestArray), uiCapacity, size, sizeof(Shape_1408b0fb0)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1408b0fb0
