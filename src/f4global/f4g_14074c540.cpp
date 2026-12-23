#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void FUN_141b0f450(unsigned *);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  return DAT_1438cc980;
}
inline void *operator new[](size_t size) {
  return GetMemoryManager().Allocate(size, 0, false);
}
inline void operator delete[](void *p) {
  GetMemoryManager().Deallocate(p, false);
}

extern const void *DAT_142c49db8[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void *DAT_142c496c8[]; // BSTArrayBase::IAllocatorFunctor vtable

struct BSIntrusiveRefCounted {
  volatile long refCount;
  long DecRef() { return _InterlockedDecrement(&refCount); }
  void IncRef() { _InterlockedIncrement(&refCount); }
};
struct BSPathingDoor : BSIntrusiveRefCounted {
  virtual ~BSPathingDoor();
};
struct BSPathingCell : BSIntrusiveRefCounted {
  virtual ~BSPathingCell();
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      rhs.ptr->IncRef();
  }
  static void Release(T *p) {
    if (p && !p->DecRef())
      delete p;
  }
  ~BSTSmartPointer() { Release(ptr); }
  bool operator==(const BSTSmartPointer &rhs) const { return ptr == rhs.ptr; }
  BSTSmartPointer &operator=(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->IncRef();
      ptr = value;
      Release(old);
    }
    return *this;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.ptr != ptr) {
      T *old = ptr;
      T *value = rhs.ptr;
      if (value)
        value->IncRef();
      ptr = value;
      Release(old);
    }
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &pt) {
    x += pt.x;
    y += pt.y;
    z += pt.z;
    return *this;
  }
  NiPoint3 &operator/=(float f) {
    float inv = 1.0f / f;
    x *= inv;
    y *= inv;
    z *= inv;
    return *this;
  }
};
extern NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

class BSCompressedNavmeshBounds {
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  void *pTriangles;
  void *pVertices;
  unsigned char uiNumTriangles, uiNumVertices;

public:
  void FUN_142510ea0();
  ~BSCompressedNavmeshBounds() { FUN_142510ea0(); }
  static void operator delete(void *p) {
    GetMemoryManager().Deallocate(p, false);
  }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<const T *>(data)[i]; }
};

struct ScrapFunctor {
  const void *const *vtable;
  void *allocator;
};
class BSScrapArrayAllocator {
public:
  void Deallocate();
  void *allocator;
  void *data;
  uint32_t capacity;
};
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern bool FUN_141b10e10(BSTArrayBase *self, void *arFunctor, void *apBuffer, unsigned auiAllocSize, unsigned auiIndex, unsigned auiElemSize);

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  __forceinline BSScrapArray() {
    allocator = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      DestroyRange(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  static __forceinline void DestroyRange(T *p, unsigned n) {
    for (unsigned i = 0; i < n; ++i)
      p[i].~T();
  }
  __forceinline unsigned Find(const T &value) const {
    unsigned index = 0xffffffff;
    for (int i = 0; static_cast<unsigned>(i) < size && index == 0xffffffff; ++i) {
      if (static_cast<const T *>(data)[i] == value)
        index = i;
    }
    return index;
  }
  static void Swap(T &a, T &b) {
    T temp = b;
    b = a;
    a = temp;
  }
  __forceinline void Add(const T &value) {
    ScrapFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = static_cast<BSScrapArrayAllocator *>(this);
    uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (&static_cast<T *>(data)[index]) T(value);
  }
  __forceinline void Insert(unsigned index, const T &value) {
    ScrapFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = static_cast<BSScrapArrayAllocator *>(this);
    bool ok = FUN_141b10e10(this, &functor, data, capacity, index, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (ok)
      new (&static_cast<T *>(data)[index]) T(value);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class TESObjectCELL;
struct TESForm {
  virtual ~TESForm();
  void *pad08;
  unsigned formFlags;
  unsigned formID;
  char pad18[8];
  bool IsDeleted() const { return (formFlags >> 5) & 1; }
};
struct TESChildCell {
  virtual TESObjectCELL *GetSaveParentCell() const;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char bFlag0 : 1;
  unsigned char bPreferred : 1;
};
struct BSNavmeshTriangleEdgePortal {
  unsigned OtherMeshID;
  unsigned short Triangle;
  char EdgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
  int Type;
  BSNavmeshTriangleEdgePortal Portal;
};
struct BSNavmeshTriangleDoorPortal {
  BSTSmartPointer<BSPathingDoor> spDoor;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<NiPoint3> Vertices;
  BSTArray<BSNavmeshTriangle> Triangles;
  BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
  BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;

  const NiPoint3 &GetVertex(unsigned short i) const { return Vertices[i]; }
  const BSNavmeshTriangle &GetTriangle(unsigned short i) const { return Triangles[i]; }
  const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(const BSNavmeshTriangle &tri, int edge) const {
    if (tri.TriangleFlags & (1 << edge))
      return &ExtraEdgeInfo[tri.Triangles[edge]];
    return 0;
  }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

extern TESObjectCELL *FUN_14073dab0(const NavMesh *self);
class Pathing;
extern bool FUN_14076c130(Pathing *self, TESObjectCELL *apCell, void *aspRetCell);
extern Pathing *DAT_1458cd038;
extern bool FUN_142510040(const BSNavmeshTriangleEdgePortal *self);
extern const BSNavmeshTriangleDoorPortal *FUN_1424af7b0(const BSNavmesh *self, unsigned short aiDoorPortalIndex);
class TESDataHandler;
extern bool FUN_14011b060(TESDataHandler *self, unsigned aiFormID);
extern TESDataHandler *DAT_1458cf080;

struct BSNavmeshInfo {
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  BSTSmartPointer<BSPathingDoor> *pConnectedDoorsA;
  unsigned *pAdjacentMeshesA;
  BSTArray<unsigned> AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  BSNavmesh *pNavMesh;
  BSCompressedNavmeshBounds *pBounds;
  BSTSmartPointer<BSPathingCell> spCell;
  unsigned short usPreferredStartIndex;
  unsigned char uiFlags;
  void SetFlag(unsigned char flag, bool set) {
    if (set)
      uiFlags |= flag;
    else
      uiFlags &= ~flag;
  }
};
class BSNavmeshInfoMap {
public:
  virtual void Unknown00();
  virtual void Unknown01();
  virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *DAT_145a05f90;

class NavMeshInfo : public BSNavmeshInfo {
public:
  void CreateFromNavMesh(const NavMesh &arNavmesh);
};
// src: PC_PDB_2019 0x14074c540
void NavMeshInfo::CreateFromNavMesh(const NavMesh &arNavmesh) {
  NavMeshID = arNavmesh.formID;
  Pathing *pathing = DAT_1458cd038;
  FUN_14076c130(pathing, FUN_14073dab0(&arNavmesh), &spCell);
  if (!spCell.ptr)
    return;
  delete[] pAdjacentMeshesA;
  pAdjacentMeshesA = 0;
  delete[] pConnectedDoorsA;
  pConnectedDoorsA = 0;
  usConnectedDoorCount = 0;
  usAdjacentMeshCount = 0;
  usPreferredStartIndex = 0;
  BSScrapArray<unsigned> adjacentMeshes;
  uiFlags = 0;
  if (pBounds) {
    delete pBounds;
    pBounds = 0;
  }
  unsigned triangleCount = arNavmesh.Triangles.size;
  for (unsigned i = 0; i < triangleCount; ++i) {
    const BSNavmeshTriangle &triangle = arNavmesh.GetTriangle(i);
    if (triangle.TriangleFlags & 7) {
      bool preferred = triangle.bPreferred;
      for (int edge = 0; edge < 3; ++edge) {
        const BSNavmeshEdgeExtraInfo *info = arNavmesh.GetEdgeExtraInfo(triangle, edge);
        if (info && info->Type != 1) {
          const BSNavmeshTriangleEdgePortal *portal = &info->Portal;
          if (FUN_142510040(portal) && portal->OtherMeshID != NavMeshID) {
            BSTSmartPointer<NavMesh> spOtherMesh;
            BSNavmeshInfo *otherInfo = DAT_145a05f90->GetNavMeshInfo(portal->OtherMeshID);
            if (otherInfo) {
              spOtherMesh = static_cast<NavMesh *>(otherInfo->pNavMesh);
              if (otherInfo->pNavMesh && !spOtherMesh.ptr->IsDeleted()) {
                unsigned index = adjacentMeshes.Find(portal->OtherMeshID);
                bool notFound = index == 0xffffffff;
                if (preferred && index != 0xffffffff && index < usPreferredStartIndex) {
                  unsigned last = usPreferredStartIndex - 1;
                  if (index < last) {
                    adjacentMeshes.Swap(adjacentMeshes[index], adjacentMeshes[last]);
                  }
                  --usPreferredStartIndex;
                }
                if (notFound) {
                  if (preferred) {
                    adjacentMeshes.Add(portal->OtherMeshID);
                  } else {
                    adjacentMeshes.Insert(0, portal->OtherMeshID);
                    ++usPreferredStartIndex;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  SetFlag(8, triangleCount == 0);
  unsigned doorCount = arNavmesh.DoorPortals.size;
  BSScrapArray<BSTSmartPointer<BSPathingDoor> > newConnectedDoorsA;
  for (unsigned i = 0; i < doorCount; ++i) {
    const BSNavmeshTriangleDoorPortal *doorPortal = FUN_1424af7b0(&arNavmesh, i);
    if (doorPortal && doorPortal->spDoor.ptr) {
      if (newConnectedDoorsA.Find(doorPortal->spDoor) == 0xffffffff)
        newConnectedDoorsA.Add(doorPortal->spDoor);
    }
  }
  usConnectedDoorCount = newConnectedDoorsA.size;
  if (usConnectedDoorCount) {
    pConnectedDoorsA = new BSTSmartPointer<BSPathingDoor>[usConnectedDoorCount];
    for (unsigned i = 0; i < usConnectedDoorCount; ++i)
      pConnectedDoorsA[i] = newConnectedDoorsA[i];
  }
  usAdjacentMeshCount = adjacentMeshes.size;
  if (adjacentMeshes.size) {
    pAdjacentMeshesA = new unsigned[usAdjacentMeshCount];
    memcpy_s(pAdjacentMeshesA, usAdjacentMeshCount * sizeof(unsigned), adjacentMeshes.data, adjacentMeshes.size * sizeof(unsigned));
  }
  ApproxLocation = DAT_145c08da0;
  unsigned vertexCount = arNavmesh.Vertices.size;
  if (vertexCount) {
    for (unsigned i = 0; i < vertexCount; ++i)
      ApproxLocation += arNavmesh.GetVertex(i);
    ApproxLocation /= (float)vertexCount;
  }
  unsigned count = arNavmesh.Triangles.size;
  unsigned preferredCount = 0;
  for (unsigned i = 0; i < count; ++i) {
    if (arNavmesh.GetTriangle(i).bPreferred)
      ++preferredCount;
  }
  if (count)
    fPreferredPercent = (float)preferredCount / (float)count;
  SetFlag(0x80, FUN_14011b060(DAT_1458cf080, NavMeshID));
}
