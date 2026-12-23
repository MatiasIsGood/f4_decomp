// src/f4staging/f4blk_1424d0000_f_f5_mbsintrusiverefcounted-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x1424df8c0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424df8c0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap {
public:
  void Deallocate(void *apMem);
};

class TESObjectCELL : public TESForm {
public:
  int GetDataX() const;
  int GetDataY() const;
  bool IsBorderCell() const { return ((iFormFlags >> 13) & 1) != 0; }
};

struct BSNavmeshTriangle {
  bool IsDeleted() const { return ((triangleFlags >> 5) & 1) != 0; }
  unsigned short GetCoverCount() const {
    return (unsigned short)((triangleFlags >> 13) & 7);
  }
  void SetCoverCount(unsigned short ausCount) {
    if (ausCount > 7)
      ausCount = 7;
    triangleFlags =
        (triangleFlags & 0xffff1fff) | ((unsigned int)ausCount << 13);
  }

  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned int triangleFlags;
  char traversalFlags;
};

static __forceinline float NiMin(float a, float b) { return a < b ? a : b; }
static __forceinline float NiMax(float a, float b) { return a > b ? a : b; }

struct BSNavmeshVertex {
  NiPoint3 location;
  NiPoint2 XY() const {
    NiPoint2 pos = {location.x, location.y};
    return pos;
  }
};

template <class T, class Allocator>
class NavArray : public BSTArray<T, Allocator> {
public:
  T *begin() { return static_cast<T *>(this->data); }
  T &operator[](unsigned int i) { return static_cast<T *>(this->data)[i]; }
  unsigned int NewElement() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    return AddUninitialized(functor, this->capacity, sizeof(T));
  }
  void Add(const T &arElement) {
    unsigned int index = NewElement();
    if (index != 0xffffffff)
      new (static_cast<T *>(this->data) + index) T(arElement);
  }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  long IncRefCount() {
    return _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned short GetOrCreateVertexAt(const NiPoint3 &arPosition,
                                     float afMaxError);
  unsigned short AddTriangle(const BSNavmeshTriangle &aTriangle);

  NavArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  NavArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  char navmeshData[0x1c8];
};

class TESChildCell {
public:
  virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
  // Construction skips a null allocation.
  static __forceinline void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  NavMesh();
  void SetParentCell(TESObjectCELL *apParentCell);
};

template <class T> class NavMeshPointer {
public:
  NavMeshPointer() : pObject(0) {}
  NavMeshPointer(const NavMeshPointer &arRhs) : pObject(arRhs.pObject) {
    if (pObject)
      pObject->IncRefCount();
  }
  ~NavMeshPointer() {
    if (pObject && pObject->DecRef() == 0)
      delete pObject;
  }
  void reset(T *apObject) {
    T *old = pObject;
    if (apObject != old) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (old && old->DecRef() == 0)
        delete old;
    }
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }

  T *pObject;
};

struct NoOpPreviousValueFunctor {};

struct ScatterEntry {
  unsigned short key;
  unsigned short value;
  ScatterEntry *pNext;
};

extern void FUN_1424e5bd0(const unsigned short &arKey,
                          const unsigned short &arValue);
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue);

struct ScatterTable {
  bool FUN_1424e2ae0(ScatterEntry *apTable, unsigned int auiHash,
                     const unsigned short &arKey, const unsigned short &arValue,
                     NoOpPreviousValueFunctor &arHandler);
  void FUN_1424e5c50();

  static __forceinline unsigned int HashKey(unsigned short ausKey) {
    unsigned int crc;
    FUN_141b107a0(crc, ausKey, 0);
    return crc;
  }
  __forceinline void Clear() {
    if (pEntries) {
      ScatterEntry *e = pEntries;
      unsigned int n = uiSize;
      while (n) {
        --n;
        if (!e->pNext) {
          ++e;
          continue;
        }
        FUN_1424e5bd0(e->key, e->value);
        e->pNext = 0;
        ++e;
      }
      pScrapHeap->Deallocate(pEntries);
      pEntries = 0;
    }
    uiSize = 0;
    freeSlots = 0;
  }
  __forceinline ScatterEntry *Find(unsigned short ausKey) const {
    unsigned int hash = HashKey(ausKey);
    ScatterEntry *pResult = 0;
    if (pEntries) {
      ScatterEntry *e = &pEntries[hash & (uiSize - 1)];
      if (e && e->pNext) {
        do {
          if (e->key == ausKey) {
            pResult = e;
            break;
          }
          e = e->pNext;
        } while (e && e != pTerminator);
      }
    }
    return pResult;
  }
  __forceinline bool GetAt(unsigned short ausKey,
                           unsigned short &arValue) const {
    ScatterEntry *e = Find(ausKey);
    bool bFound = e != 0;
    if (bFound)
      arValue = e->value;
    return bFound;
  }
  __forceinline void SetAt(const unsigned short &arKey, unsigned int hash,
                           const unsigned short &arValue) {

    NoOpPreviousValueFunctor handler;
    while (!FUN_1424e2ae0(pEntries, hash, arKey, arValue, handler))
      FUN_1424e5c50();
  }

  unsigned int uiFlags;
  unsigned int uiSize;
  union {
    struct {
      unsigned int uiFree, uiLastFree;
    } counters;
    unsigned long long freeSlots;
  };
  ScatterEntry *pTerminator;
  ScrapHeap *pScrapHeap;
  ScatterEntry *pEntries;
};

struct VertexMap {
  void *allocator;
  ScatterTable table;
};

struct Closure {
  TESObjectCELL **ppParentCell;
  VertexMap *pVertexMap;
  NavMeshPointer<NavMesh> *pspOriginal;
  NavArray<NavMeshPointer<NavMesh>, BSScrapArrayAllocator> *pNewNavmeshes;
};

// The cell visitor receives four captures before the cell reference and returns
// a full word.
// src: PC_PDB_2019 0x1424df8c0
unsigned int FUN_1424df8c0(const Closure *self, TESObjectCELL &arCurrentCell) {
  if (!arCurrentCell.IsBorderCell() && &arCurrentCell != *self->ppParentCell) {
    NavMeshPointer<NavMesh> spNewNavmesh;
    float fMinX = (float)(arCurrentCell.GetDataX() << 12);
    float fMinY = (float)(arCurrentCell.GetDataY() << 12);
    float fMaxX = fMinX + 4096.0f;
    float fMaxY = fMinY + 4096.0f;
    self->pVertexMap->table.Clear();
    for (unsigned short i = 0;; ++i) {
      if (i >=
          static_cast<unsigned short>((*self->pspOriginal)->Triangles.size))
        break;
      BSNavmeshTriangle &triangle = (*self->pspOriginal)->Triangles[i];
      if (triangle.IsDeleted())
        continue;
      unsigned short usverts[3];
      usverts[0] = triangle.vertices[0];
      usverts[1] = triangle.vertices[1];
      usverts[2] = triangle.vertices[2];
      const NiPoint2 p0 = (*self->pspOriginal)->Vertices[usverts[0]].XY();
      const NiPoint2 p1 = (*self->pspOriginal)->Vertices[usverts[1]].XY();
      const NiPoint2 p2 = (*self->pspOriginal)->Vertices[usverts[2]].XY();
      float fTriMinY = NiMin(p0.y, NiMin(p1.y, p2.y));
      float fTriMinX = NiMin(p0.x, NiMin(p1.x, p2.x));
      float fTriMaxY = NiMax(p0.y, NiMax(p1.y, p2.y));
      float fTriMaxX = NiMax(p0.x, NiMax(p1.x, p2.x));
      if (fTriMinX > fMaxX || fTriMaxX < fMinX || fTriMinY > fMaxY ||
          fTriMaxY < fMinY)
        continue;
      if (!spNewNavmesh) {
        spNewNavmesh.reset(new NavMesh);
        self->pNewNavmeshes->Add(spNewNavmesh);
        spNewNavmesh->SetParentCell(&arCurrentCell);
      }
      BSNavmeshTriangle newTri;
      const float height = triangle.height;
      const unsigned int triangleFlags = triangle.triangleFlags;
      newTri.traversalFlags = triangle.traversalFlags;
      newTri.height = height;
      newTri.triangleFlags = triangleFlags;
      newTri.SetCoverCount(newTri.GetCoverCount());
      newTri.triangles[0] = 0xffff;
      newTri.triangles[1] = 0xffff;
      newTri.triangles[2] = 0xffff;
      unsigned short newVertIndex[3];
      newVertIndex[0] = 0xffff;
      newVertIndex[1] = 0xffff;
      newVertIndex[2] = 0xffff;
      for (int j = 0; j < 3; ++j) {
        const unsigned short originalVertIndex = triangle.vertices[j];
        // Keep the index available while insertion takes the original by
        // reference.
        const unsigned short vertexIndex = originalVertIndex;
        if (!self->pVertexMap->table.GetAt(vertexIndex, newVertIndex[j])) {
          newVertIndex[j] = spNewNavmesh->GetOrCreateVertexAt(
              (*self->pspOriginal)->Vertices.begin()[vertexIndex].location,
              -1.0f);
          ScatterTable &map = self->pVertexMap->table;
          map.SetAt(originalVertIndex, ScatterTable::HashKey(vertexIndex),
                    newVertIndex[j]);
        }
      }
      newTri.vertices[0] = newVertIndex[0];
      newTri.vertices[1] = newVertIndex[1];
      newTri.vertices[2] = newVertIndex[2];
      spNewNavmesh->AddTriangle(newTri);
    }
  }
  return 1;
}
}   // namespace f4m_1424df8c0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
