// src/f4staging/f4blk_1424d0000_b_f4_mbsscraparray-bstarrayheap-bstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x1424db040
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("GetSaveParentCell")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("QNavmeshInfo")
namespace f4m_1424db040 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0; // the thread's memory context
class AutoMemoryContext {
public:
  unsigned previous;
  AutoMemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

extern BSReadWriteLock DAT_145a05fd0;
struct BSAutoReadLock {
  BSAutoReadLock() { DAT_145a05fd0.LockForRead(); }
  ~BSAutoReadLock() { DAT_145a05fd0.UnlockRead(); }
};

struct ArrayIteratorBase {
  ~ArrayIteratorBase() {}
};
template <class T> struct ArrayIterator : ArrayIteratorBase {
  T *current;
  ArrayIterator(T *p = 0) : current(p) {}
  T &operator*() const { return *current; }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class NavmeshArrayOps : public BSTArray<T, Allocator> {
public:
  NavmeshArrayOps() {}
  ~NavmeshArrayOps() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++p)
        p->~T();
      this->Deallocate();
      size = 0;
    }
  }
  T *items() const { return static_cast<T *>(this->data); }
  bool empty() const { return size == 0; }
  ArrayIterator<T> begin() const { return empty() ? 0 : items(); }
  ArrayIterator<T> end() const { return empty() ? 0 : items() + size; }
  T &operator[](unsigned index) const { return items()[index]; }
  unsigned AddUninitializedItem() {
    BSTArrayAllocatorFunctor<Allocator> alloc(this);
    return AddUninitialized(static_cast<const IAllocatorFunctor &>(alloc),
                            this->capacity, sizeof(T));
  }
  void Add(const T &item) {
    unsigned index = AddUninitializedItem();
    if (index != ~0u)
      new (&(*this)[index]) T(item);
  }
};
template <class T>
class BSScrapArray : public NavmeshArrayOps<T, BSScrapArrayAllocator> {};

#define GetSaveParentCell FUN_14073dab0
#define QNavmeshInfo FUN_1424acdf0
class NavMeshInfo;
class BSNavmeshInfo;
class TESObjectCELL;
class bhkWorld;
class BSNavmeshObstacleData;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned uiFlags;
  unsigned uiCoverFlags;
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  virtual unsigned GetNavmeshID() const;
  long refCount;
  NavmeshArrayOps<NiPoint3> Vertices;
  NavmeshArrayOps<BSNavmeshTriangle> Triangles;
  char gridAndPortals[0x208 - 0x40];
  void CreateGrid();
  BSNavmeshInfo *QNavmeshInfo() const;
};
class TESChildCell {
public:
  virtual void *GetChildCell() const = 0;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *p = 0) : pPtr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (rhs.pPtr)
      _InterlockedIncrement(&rhs.pPtr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *p = rhs.pPtr;
    T *old = pPtr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      pPtr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  bool operator==(const BSTSmartPointer &rhs) const { return pPtr == rhs.pPtr; }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
  virtual void *GetChildCell() const;
  NavMesh();
  void SetParentCell(TESObjectCELL *apParentCell);
  TESObjectCELL *GetSaveParentCell() const;
  void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  void operator delete(void *);
};
class NavMeshArray : public NavmeshArrayOps<BSTSmartPointer<NavMesh>> {
public:
  BSTSmartPointer<NavMesh> GetNavMesh(unsigned index) const {
    BSAutoReadLock lock;
    return BSTSmartPointer<NavMesh>(index >= size ? 0 : (*this)[index].pPtr);
  }
  void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  void operator delete(void *);
};
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
  NavMeshArray *GetNavMeshArray();
  void SetNavMeshArray(NavMeshArray *apNavMeshArray);
};
class TES {
public:
  TESObjectCELL *GetCurrentCell();
};
extern TES *DAT_145aa4288;
class BSPathingCell {
public:
  virtual ~BSPathingCell();
  long refCount;
};
class Pathing {
public:
  bool GetPathingCell(TESObjectCELL *apCell,
                      BSTSmartPointer<BSPathingCell> &aspRetCell);
};
extern Pathing *DAT_1458cd038;
template <class T> class NiPointer {
public:
  T *m_pObject;
};
class BSNavmeshObstacleCutter {
public:
  char cuttingState[0x28];
  BSNavmeshObstacleCutter();
  ~BSNavmeshObstacleCutter();
  bool CutNavmesh(BSNavmesh &arNavmesh,
                  const NiPointer<BSNavmeshObstacleData> &arBox,
                  bool abRemoveOverlapped, bool abAddUndoData);
};
extern unsigned DAT_1438a3f78;
extern float DAT_14302ea68;
namespace {
void BreakNavmeshAlongCellBoundaries(
    BSTSmartPointer<NavMesh> &arspNavmesh,
    BSScrapArray<BSTSmartPointer<NavMesh>> &arOutNewNavmeshesA);
void SnapPositionToWorld(bhkWorld *apWorld, const NiPoint3A &arStartPos,
                         float afMaxZ, NiPoint3A &arOUTPos);
} // namespace

namespace DynamicNavmesh {
// One queued injection of the build task.
struct InjectionRequest {
  unsigned uiID;
  unsigned char ucLayer;
  // The transform starts at the next 16-byte boundary in each request.
  __declspec(align(16)) NiTransform Transform;
  char localBounds[0x20];
  BSTSmartPointer<NavMesh> spNavmesh;
  char bounds[0x30];
  NavmeshArrayOps<NiPointer<BSNavmeshObstacleData>> ObstaclesA;
};
class BuildTask {
public:
  void *vtable;
  NavmeshArrayOps<InjectionRequest> InjectionsA;
};
} // namespace DynamicNavmesh
struct NavmeshInjection {
  DynamicNavmesh::InjectionRequest *pRequest;
};

// The comparator belongs to a local class, so the sort calls it by address.
extern int FUN_1424e0690(const NavmeshInjection &arInjectionA,
                         const NavmeshInjection &arInjectionB);

template <class T, class Allocator>
__forceinline void SiftDown(NavmeshArrayOps<T, Allocator> &arArray,
                            unsigned auiRoot, unsigned auiCount,
                            int (*apCompare)(const T &, const T &)) {
  unsigned parent = auiRoot;
  unsigned child = auiRoot * 2 + 1;
  T savedRoot = arArray[auiRoot];
  T *destination;
  if (child < auiCount) {
    do {
      T *pitems = arArray.items();
      if (child + 1 < auiCount &&
          apCompare(pitems[child], pitems[child + 1]) < 0)
        ++child;
      T &rchild = pitems[child];
      if (apCompare(rchild, savedRoot) < 0) {
        destination = pitems;
        break;
      }
      pitems[parent] = rchild;
      parent = child;
      child = child * 2 + 1;
      destination = arArray.items();
    } while (child < auiCount);
  } else {
    destination = arArray.items();
  }
  destination[parent] = savedRoot;
}

static __forceinline void HeapSort(BSScrapArray<NavmeshInjection> &arArray,
                                   int (*apCompare)(const NavmeshInjection &,
                                                    const NavmeshInjection &)) {
  if (arArray.size > 1) {
    for (int i = (arArray.size >> 1) - 1; i >= 0; --i)
      SiftDown(arArray, i, arArray.size, apCompare);
    for (int last = arArray.size - 1; last > 0; --last) {
      NavmeshInjection *items = arArray.items();
      auto lastRequest = items[last].pRequest;
      auto rootRequest = items[0].pRequest;
      items[0].pRequest = lastRequest;
      items[last].pRequest = rootRequest;
      SiftDown(arArray, 0, last, apCompare);
    }
  }
}

template <class T, class Allocator>
inline int AddUnique(NavmeshArrayOps<T, Allocator> &arArray, const T &arItem) {
  unsigned found = ~0u;
  const unsigned count = arArray.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i) {
    if (arArray.items()[i] == arItem)
      found = i;
  }
  if (found == ~0u)
    arArray.Add(arItem);
  return found;
}

struct BSEventFlag {
  void *handle;
};
class BSThread {
public:
  virtual ~BSThread();
  char threadState[72];
};
namespace DynamicNavmesh {
class BuildThread : public BSThread {
public:
  struct NavmeshReplacementRecord {
    BSNavmeshInfo *pInfo;
    BSTSmartPointer<NavMesh> spNewNavmesh, spOriginalNavmesh;
    NavmeshArrayOps<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
  };
  struct InjectedNavmeshRecord {
    unsigned uiID;
    BSTSmartPointer<BSPathingCell> spCell;
    NavMeshInfo *pInfo;
    BSTSmartPointer<NavMesh> spNavmesh;
  };
  NavmeshArrayOps<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
  NavmeshArrayOps<InjectedNavmeshRecord> InjectedNavmeshesA;
  NavmeshArrayOps<NavMeshInfo *> PreviousInjectedNavmeshesA;
  BSEventFlag HasWork;
  BSEventFlag WorkComplete;
  BSTSmartPointer<BuildTask> spBuildTask;
  bool Exiting;

  NavmeshReplacementRecord *
  GetNavmeshReplacementRecord(const BSTSmartPointer<NavMesh> &arspNavmesh) {
    const unsigned count = CurrentNavmeshReplacementsA.size;
    unsigned cursor = 0;
    for (intptr_t i = 0; i < (intptr_t)count; ++cursor, ++i) {
      NavmeshReplacementRecord &record = CurrentNavmeshReplacementsA.items()[i];
      if (record.spOriginalNavmesh.pPtr == arspNavmesh.pPtr ||
          record.spNewNavmesh.pPtr == arspNavmesh.pPtr ||
          record.pInfo == arspNavmesh.pPtr->QNavmeshInfo())
        return &CurrentNavmeshReplacementsA[cursor];
    }
    return 0;
  }

private:
  void AppendNavmeshToNavmesh(const BSTSmartPointer<NavMesh> &arspSourceNavmesh,
                              unsigned char aLayer,
                              const NiTransform &arTransform,
                              BSTSmartPointer<NavMesh> &arspDestNavmesh);
  void TessellateConnectableEdges(BSTSmartPointer<NavMesh> &arspNavmeshA,
                                  BSTSmartPointer<NavMesh> &arspNavmeshB,
                                  bool &arOUTTouchedA, bool &arOUTTouchedB);
  void InjectNewNavmeshes();
};
// src: PC_PDB_2019 0x1424db040
void BuildThread::InjectNewNavmeshes() {
  AutoMemoryContext context(74);
  TESObjectCELL *pcurrentCell = DAT_145aa4288->GetCurrentCell();
  if (pcurrentCell && spBuildTask->InjectionsA.size != 0) {
    BSTSmartPointer<NavMesh> spcollectorNavmesh(new NavMesh);
    spcollectorNavmesh->SetParentCell(pcurrentCell);
    BSNavmeshObstacleCutter cutter;
    BSScrapArray<NavmeshInjection> injectionsA;
    for (auto &request : spBuildTask->InjectionsA) {
      if (request.spNavmesh.pPtr)
        injectionsA[injectionsA.AddUninitializedItem()].pRequest = &request;
    }
    HeapSort(injectionsA, FUN_1424e0690);
    for (auto &injection : injectionsA) {
      for (auto &spobstacle : injection.pRequest->ObstaclesA)
        cutter.CutNavmesh(*static_cast<BSNavmesh *>(spcollectorNavmesh.pPtr),
                          spobstacle, true, false);
      AppendNavmeshToNavmesh(injection.pRequest->spNavmesh,
                             injection.pRequest->ucLayer,
                             injection.pRequest->Transform, spcollectorNavmesh);
      spcollectorNavmesh->CreateGrid();
    }
    BSScrapArray<BSTSmartPointer<NavMesh>> touchedNavmeshesA;
    if (spcollectorNavmesh->Triangles.size > 0) {
      const unsigned short triangleCount =
          static_cast<unsigned short>(spcollectorNavmesh->Triangles.size);
      const int triangleTotal = triangleCount;
      unsigned short i = 0;
      if (i < triangleTotal) {
        const unsigned keptFlags = ~DAT_1438a3f78;
        do {
          spcollectorNavmesh->Triangles[i].uiFlags &= keptFlags & 0xffff1fff;
          ++i;
        } while (i < triangleTotal);
      }
      BSScrapArray<BSTSmartPointer<NavMesh>> newNavmeshesA;
      BreakNavmeshAlongCellBoundaries(spcollectorNavmesh, newNavmeshesA);
      for (auto &spnewNavmesh : newNavmeshesA) {
        if (spnewNavmesh->Triangles.size > 0) {
          const unsigned short vertexCount =
              static_cast<unsigned short>(spnewNavmesh->Vertices.size);
          for (unsigned short i = 0; i < vertexCount; ++i) {
            NiPoint3 &rvertex = spnewNavmesh->Vertices[i];
            if (DAT_145aa4288->GetCurrentCell()) {
              bhkWorld *pworld = DAT_145aa4288->GetCurrentCell()->GetbhkWorld();
              // The two positions occupy aligned vector slots.
              __declspec(align(16)) NiPoint3A startPos;
              startPos.x = rvertex.x;
              startPos.y = rvertex.y;
              startPos.z = rvertex.z;
              __declspec(align(16)) NiPoint3A finalPos;
              SnapPositionToWorld(pworld, startPos, startPos.z + DAT_14302ea68,
                                  finalPos);
              rvertex.x = finalPos.x;
              rvertex.y = finalPos.y;
              rvertex.z = finalPos.z;
            }
          }
          TESObjectCELL *pcell = spnewNavmesh->GetSaveParentCell();
          if (!pcell->GetNavMeshArray())
            pcell->SetNavMeshArray(new NavMeshArray);
          NavMeshArray *pnavmeshes = pcell->GetNavMeshArray();
          const unsigned navmeshCount = pnavmeshes->size;
          for (unsigned i = 0; i < navmeshCount; ++i) {
            BSTSmartPointer<NavMesh> spnavmesh = pnavmeshes->GetNavMesh(i);
            const unsigned flags = spnavmesh->iFormFlags;
            if (!(static_cast<unsigned char>(flags >> 11) & 1) &&
                !(static_cast<unsigned char>(flags >> 5) & 1)) {
              NavmeshReplacementRecord *precord =
                  GetNavmeshReplacementRecord(spnavmesh);
              if (precord && precord->spNewNavmesh.pPtr) {
                bool touchedA = false;
                bool touchedB = false;
                TessellateConnectableEdges(spnewNavmesh, precord->spNewNavmesh,
                                           touchedA, touchedB);
                if (touchedA)
                  AddUnique(touchedNavmeshesA, spnewNavmesh);
                if (touchedB)
                  AddUnique(touchedNavmeshesA, precord->spNewNavmesh);
              }
            }
          }
        }
      }
      for (auto &spnewNavmesh : newNavmeshesA) {
        if (spnewNavmesh->Triangles.size > 0) {
          spnewNavmesh->CreateGrid();
          InjectedNavmeshRecord inr;
          inr.spNavmesh = spnewNavmesh;
          inr.uiID = spnewNavmesh->GetNavmeshID();
          inr.pInfo = 0;
          Pathing *ppathing = DAT_1458cd038;
          ppathing->GetPathingCell(spnewNavmesh->GetSaveParentCell(),
                                   inr.spCell);
          InjectedNavmeshesA.Add(inr);
        }
      }
    }
  }
}
} // namespace DynamicNavmesh
}   // namespace f4m_1424db040
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("GetSaveParentCell")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("QNavmeshInfo")
