// src/f4staging/f4blk_1407a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1407a4810
namespace f4m_1407a4810 {
class BSNavmeshInfo;
class BSPathing;

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &o) {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  NiPoint3 &operator*=(float s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
};

class BSNavmesh {
public:
  virtual ~BSNavmesh();
  volatile long refCount;
  NiPoint3 *vertices;
  char pad[0x10];
  struct Triangle {
    uint16_t vertex[3];
    char rest[18];
  } *triangles;
};

struct BSFastNavmeshTriLocation {
  BSNavmesh *navmesh;
  uint16_t triangle;
  char alignment[6];
  NiPoint3 Location;
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(BSNavmesh *m, uint16_t t)
      : navmesh(m), triangle(t) {}
  const BSNavmesh::Triangle &GetTriangle() const {
    return navmesh->triangles[triangle];
  }
};

struct LinkEntry {
  char data[0x18];
};

template <class T> struct SmartPtr {
  T *ptr;
  SmartPtr() : ptr(0) {}
  ~SmartPtr() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSScrapArrayAllocator {
public:
  void *allocator;
  void *data;
  uint32_t capacity;
};

extern void FUN_141b10d00(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b114b0(BSScrapArrayAllocator *);

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  BSScrapArray(unsigned reserve = 0) {
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    if (reserve) {
      base.size = 0;
      FUN_141b10d50(&base,
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator),
                    reserve, sizeof(T));
    }
  }
  ~BSScrapArray() {
    if (allocator.data) {
      FUN_141b114b0(&allocator);
      base.size = 0;
    }
    FUN_141b10fc0(&base);
  }
  T &Last() { return static_cast<T *>(allocator.data)[base.size - 1]; }
};

struct BSPathingLocation {
  NiPoint3 point;
};
struct FindTriangleForLocationFilter {
  void *vtable;
  float distance, height;
  unsigned char flags;
};
class PathingRequestHide {
public:
  char requestHeader[0x10];
  BSPathingLocation start;
  char pathSettings[0xdc - 0x1c];
  unsigned char traversal;
};
class BSPathingSolution {
public:
  char header[8];
  struct VirtualNodes {
    unsigned FUN_14079af50(NiPoint3, const BSNavmeshInfo *) throw();
  } virtualNodes;
};
struct PathFilter {
  virtual ~PathFilter();
  volatile long refCount;
};

struct BSPathSmootherRayCastParams {
  float weight;
  PathFilter *filter;
  unsigned char mode, policy;
  BSPathSmootherRayCastParams() : filter(0) {}
  ~BSPathSmootherRayCastParams() {
    PathFilter *p = filter;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

extern void FUN_14252a1e0(class PathSmootherRayCastUseTrianglePath *, void *,
                          const BSPathSmootherRayCastParams &);
extern void FUN_14252a410(class PathSmootherRayCastUseTrianglePath *);
extern void FUN_142494ca0(struct ExpiredNavmeshesAutoReadLock *);
extern void FUN_142494cd0(struct ExpiredNavmeshesAutoReadLock *);

class PathSmootherRayCastUseTrianglePath {
public:
  PathSmootherRayCastUseTrianglePath(
      void *path, const BSPathSmootherRayCastParams &params) {
    FUN_14252a1e0(this, path, params);
  }
  ~PathSmootherRayCastUseTrianglePath() { FUN_14252a410(this); }
  char data[0x58];
};

class NavMeshSearchHide {
public:
  char searchState[528];
  NavMeshSearchHide(PathingRequestHide &,
                    const BSScrapArray<const BSNavmeshInfo *> &,
                    const BSScrapArray<LinkEntry> &) throw();
  ~NavMeshSearchHide() throw();
};
extern void FUN_14078a020(NavMeshSearchHide *, PathingRequestHide &,
                          const BSScrapArray<const BSNavmeshInfo *> &,
                          const BSScrapArray<LinkEntry> &) throw();
extern void FUN_14078a090(NavMeshSearchHide *) throw();
struct ExpiredNavmeshesAutoReadLock {
  ExpiredNavmeshesAutoReadLock() { FUN_142494ca0(this); }
  ~ExpiredNavmeshesAutoReadLock() { FUN_142494cd0(this); }
  char data;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};

extern void FUN_14248c5c0(FindTriangleForLocationFilter *, unsigned char, float,
                          float);

extern bool FUN_142489ab0(BSPathingLocation *,
                          FindTriangleForLocationFilter &) throw();
extern bool FUN_1424898f0(const BSPathingLocation *, SmartPtr<BSNavmesh> &,
                          uint16_t &) throw();
extern bool FUN_14078a0b0(NavMeshSearchHide *, const BSFastNavmeshTriLocation &,
                          BSScrapArray<BSFastNavmeshTriLocation> &,
                          BSScrapArray<LinkEntry> &) throw();
extern BSNavmeshInfo *FUN_1424acdf0(const BSNavmesh *) throw();
extern void FUN_14249cb80(BSPathingSolution *, int, int) throw();
extern void FUN_1424c29d0(PathingRequestHide *,
                          BSPathSmootherRayCastParams &) throw();
extern bool FUN_1424928e0(BSPathing *, PathingRequestHide &,
                          BSPathingSolution &,
                          PathSmootherRayCastUseTrianglePath &,
                          const NiPoint3 &, const NiPoint3 &,
                          const BSScrapArray<BSFastNavmeshTriLocation> &,
                          const BSScrapArray<LinkEntry> &) throw();
class BSPathing {
public:
  virtual ~BSPathing();
  virtual void Initialize();
  virtual void Shutdown();
  virtual void GetLoadedMeshes(BSScrapArray<const BSNavmeshInfo *> &);
};
extern BSPathing *DAT_1458ceb18;
inline NavMeshSearchHide::NavMeshSearchHide(
    PathingRequestHide &r, const BSScrapArray<const BSNavmeshInfo *> &m,
    const BSScrapArray<LinkEntry> &bad) throw() {
  FUN_14078a020(this, r, m, bad);
}
inline NavMeshSearchHide::~NavMeshSearchHide() throw() { FUN_14078a090(this); }
namespace PathBuilderHide {
// src: PC_PDB_2019 0x1407a4810
bool BuildHidePath(const BSTSmartPointer<PathingRequestHide> &aspRequest,
                   const BSTSmartPointer<BSPathingSolution> &aspSolution) {
  bool result = false;
  FindTriangleForLocationFilter filter;
  FUN_14248c5c0(&filter, aspRequest->traversal, 0.0f, 64.0f);
  if (FUN_142489ab0(&aspRequest->start, filter)) {
    uint16_t stri = 0xffff;
    SmartPtr<BSNavmesh> spNavMesh;
    if (FUN_1424898f0(&aspRequest->start, spNavMesh, stri)) {
      BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri);
      NiPoint3 startLocation = aspRequest->start.point;
      ExpiredNavmeshesAutoReadLock lockNavmeshes;
      BSScrapArray<const BSNavmeshInfo *> loadedMeshes;
      DAT_1458ceb18->GetLoadedMeshes(loadedMeshes);
      BSScrapArray<LinkEntry> ignoreBadNodes;
      NavMeshSearchHide hideSearch(*aspRequest.ptr, loadedMeshes,
                                   ignoreBadNodes);
      BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
      BSScrapArray<LinkEntry> links(32);
      if (FUN_14078a0b0(&hideSearch, startNode, nodes, links)) {
        const BSFastNavmeshTriLocation &last = nodes.Last();
        BSFastNavmeshTriLocation endNode(last.navmesh, last.triangle);
        BSNavmesh *mesh = endNode.navmesh;
        const BSNavmesh::Triangle &tri = endNode.GetTriangle();
        NiPoint3 endLocation = mesh->vertices[tri.vertex[0]];
        endLocation += mesh->vertices[tri.vertex[1]];
        endLocation += mesh->vertices[tri.vertex[2]];
        endLocation *= 0.333333f;
        BSPathingSolution *solution = aspSolution.ptr;
        const BSNavmeshInfo *startInfo = FUN_1424acdf0(startNode.navmesh);
        solution->virtualNodes.FUN_14079af50(startLocation, startInfo);
        solution = aspSolution.ptr;
        const BSNavmeshInfo *endInfo = FUN_1424acdf0(mesh);
        solution->virtualNodes.FUN_14079af50(endLocation, endInfo);
        FUN_14249cb80(aspSolution.ptr, 0, 1);
        BSPathSmootherRayCastParams smoothingParams;
        FUN_1424c29d0(aspRequest.ptr, smoothingParams);
        PathSmootherRayCastUseTrianglePath useTrianglePathFunctor(
            &nodes, smoothingParams);
        result = FUN_1424928e0(DAT_1458ceb18, *aspRequest.ptr, *aspSolution.ptr,
                               useTrianglePathFunctor, startLocation,
                               endLocation, nodes, links);
      }
    }
  }
  return result;
}
} // namespace PathBuilderHide
}   // namespace f4m_1407a4810

// @f4 0x1407a4e60
namespace f4m_1407a4e60 {
struct HeapManager {
    uint32_t field_00;
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool flag);
void FUN_14249c4f0(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t FUN_140796750();
bool FUN_1407a4810(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool FUN_1407a4e60(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == FUN_140796750()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = FUN_1407a4810(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}
}   // namespace f4m_1407a4e60
