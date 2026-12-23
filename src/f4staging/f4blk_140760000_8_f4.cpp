// src/f4staging/f4blk_140760000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>

// @f4 0x140768510
namespace f4m_140768510 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint32_t GetFormID() const { return formID; }

    char pad08[0x0C];
    uint32_t formID;                // 0x14
    char pad18[0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_145aa42d4;
extern TESObjectREFR* DAT_1459d6fd0;

class Pathing
{
public:
    virtual unsigned int GetSelectedDebugRef() const;
};

// src: PC_PDB_2019 0x140768510
unsigned int Pathing::GetSelectedDebugRef() const
{
    unsigned int result = 0;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_145aa42d4, spRef);
    if (spRef && spRef != DAT_1459d6fd0)
        result = spRef->GetFormID();
    return result;
}
}   // namespace f4m_140768510

// @f4 0x140768b50
namespace f4m_140768b50 {
struct NiPoint3 {
    __forceinline NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    __forceinline void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }

    volatile long refCount;
};

template<class T> struct NiPointer {
    __forceinline ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

struct PathQuery {
    NiPoint3 point;
    uint8_t unk0c[0x24];
};

void FUN_142488fd0(PathQuery* query, void* start, void* end);
bool FUN_142489fb0(PathQuery* query, void* filter);
bool FUN_1424898f0(PathQuery* query, NiRefObject** result, uint32_t* extra);
void FUN_1424891c0(PathQuery* query);

struct PathFinder {
    bool FUN_140768b50(void* end, void* start, void* filter, NiPoint3* point);
};

// Finds a point on the path between start and end.
bool PathFinder::FUN_140768b50(void* end, void* start, void* filter, NiPoint3* point) {
    bool found = false;
    PathQuery query;
    FUN_142488fd0(&query, start, end);
    if (FUN_142489fb0(&query, filter)) {
        uint32_t extra;
        NiPointer<NiRefObject> result;
        result.object = 0;
        if (FUN_1424898f0(&query, &result.object, &extra)) {
            *point = query.point;
            found = true;
        }
    }
    FUN_1424891c0(&query);
    return found;
}
}   // namespace f4m_140768b50

// @f4 0x140768f60
namespace f4m_140768f60 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() throw() {}
  NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) throw() : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) throw() {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &o) const throw() {
    return NiPoint3(x - o.x, y - o.y, z - o.z);
  }
  NiPoint3 operator+(const NiPoint3 &o) const throw() {
    return NiPoint3(x + o.x, y + o.y, z + o.z);
  }
  NiPoint3 operator*(float s) const throw() {
    return NiPoint3(x * s, y * s, z * s);
  }
  NiPoint3 &operator+=(const NiPoint3 &o) throw() {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  NiPoint3 &operator*=(float s) throw() {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  float SqrLength() const throw() { return x * x + y * y + z * z; }
  float Length() const throw() { return sqrtf(x * x + y * y + z * z); }
  __forceinline float Unitize() throw() {
    float length = Length();
    if (length > 1e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
};

extern BSNavmeshInfo *FUN_1424acdf0(const class BSNavmesh *) throw();

class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  void DeleteThis() throw() { delete this; }
  BSNavmeshInfo *QNavmeshInfo() const throw() { return FUN_1424acdf0(this); }
  volatile long refCount;
  NiPoint3 *vertices;
  char pad[0x10];
  struct Triangle {
    uint16_t vertex[3];
    char rest[18];
  } *triangles;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  BSTSmartPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis();
  }
  T *operator->() const throw() { return ptr; }
  T &operator*() const throw() { return *ptr; }
  operator T *() const throw() { return ptr; }
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *navmesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs)
      : navmesh(rhs.navmesh), triangle(rhs.triangle) {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short t)
      : navmesh(m), triangle(t) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 center;
  BSFastNavmeshTriLocation(BSNavmesh *p, unsigned short t, const NiPoint3 &pos)
      : BSFastNavmeshTriHandle(p, t), center(pos) {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &o)
      : BSFastNavmeshTriHandle(o), center(o.center) {}
};
static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "node stride");
struct BSFastNavmeshEdgeHandle {
  char edgeData[24];
};
struct FindTriangleForLocationFilter {
  virtual bool Accept() throw();
  ~FindTriangleForLocationFilter() throw() {}
  float distance;
  float height;
};

struct FindTriangleForLocationTraversableFilter;
extern void FUN_14248c5c0(FindTriangleForLocationTraversableFilter *,
                          unsigned char, float, float) throw();

struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  FindTriangleForLocationTraversableFilter(unsigned char traversal, float a,
                                           float b) throw();
  unsigned char flags;
};

class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;

  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
extern bool FUN_142489fb0(BSPathingLocation *,
                          FindTriangleForLocationFilter &) throw();
extern bool FUN_1424898f0(const BSPathingLocation *,
                          BSTSmartPointer<BSNavmesh> &,
                          unsigned short &) throw();
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  unsigned alignment;
  BSPathingLocation Start;
  char startSettings[24];
  BSPathingLocation Goal;
  char pathSettings[0xdc - 0x88];
  unsigned char traversal;
  char searchParameters[0x140 - 0xdd];
  void DeleteThis() throw() { delete this; }
};
class PathingRequestClosePoint : public BSPathingRequest {
public:
  char parameters[0x42];
  bool bUseGoal;
};
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    FUN_141b10d00(this);
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    FUN_141b10d50(this, f, reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
class NavMeshSearchClosePoint;
extern void FUN_140780b80(NavMeshSearchClosePoint *);
extern void FUN_140780bc0(NavMeshSearchClosePoint *);
class NavMeshSearchClosePoint {
public:
  void *searchState[58];
  NavMeshSearchClosePoint() { FUN_140780b80(this); }
  ~NavMeshSearchClosePoint() { FUN_140780bc0(this); }
  bool BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint> &,
                     const BSFastNavmeshTriLocation &,
                     BSScrapArray<BSFastNavmeshTriLocation> &,
                     BSScrapArray<BSFastNavmeshEdgeHandle> &);
};
extern void FUN_1424c9220(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class Pathing {
public:
  bool
  FindClosePointViaNavMesh(const BSTSmartPointer<PathingRequestClosePoint> &,
                           NiPoint3 *);
};
// src: PC_PDB_2019 0x140768f60
bool Pathing::FindClosePointViaNavMesh(
    const BSTSmartPointer<PathingRequestClosePoint> &aspRequest,
    NiPoint3 *apRetPt) {
  MemoryContext ctx(71);
  FindTriangleForLocationTraversableFilter filter(aspRequest->traversal, 0.0f,
                                                  64.0f);
  if (!FUN_142489fb0(&aspRequest->Start, filter))
    return false;
  BSTSmartPointer<BSNavmesh> spNavMesh;
  unsigned short stri = 0xffff;
  if (!FUN_1424898f0(&aspRequest->Start, spNavMesh, stri))
    return false;
  BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri,
                                     aspRequest->Start.Location);
  NavMeshSearchClosePoint closePointSearch;
  BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
  BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
  if (!closePointSearch.BuildNodePath(aspRequest, startNode, nodes, links))
    return false;
  if (aspRequest->bUseGoal) {
    if ((aspRequest->Goal.uiFlags & 2u) <= 0)
      *apRetPt = aspRequest->Goal.Location;
  } else {
    BSFastNavmeshTriLocation endNode = nodes.back();
    BSNavmesh::Triangle &tri = endNode.navmesh->triangles[endNode.triangle];
    NiPoint3 verts[3] = {endNode.navmesh->vertices[tri.vertex[0]],
                         endNode.navmesh->vertices[tri.vertex[1]],
                         endNode.navmesh->vertices[tri.vertex[2]]};
    FUN_1424c9220(verts[0], verts[1], verts[2], *apRetPt);
  }
  return true;
}
}   // namespace f4m_140768f60
