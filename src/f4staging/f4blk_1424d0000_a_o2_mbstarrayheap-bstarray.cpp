// src/f4staging/f4blk_1424d0000_a_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x1424da2c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("QNavmeshInfo")
namespace f4m_1424da2c0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;
class NavMeshInfo;
#define QNavmeshInfo FUN_1424acdf0
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
  char meshData[0x208 - 12];
  void ClearAllObstacles(bool);
  NavMeshInfo *QNavmeshInfo() const;
  void ClearAllClosedDoors();
};

class TESChildCell {
public:
  virtual void *GetChildCell() const = 0;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      _InterlockedIncrement(&rhs.ptr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  void set(T *p) {
    T *old = ptr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
  virtual void *GetChildCell() const;
  NavMesh();
  void MakeCopy(BSTSmartPointer<NavMesh> &) const;
  void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};
class BSNavmeshObstacleData : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  BSTArray(const BSTArray &);
  ~BSTArray() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++p)
        p->~T();
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](intptr_t i) { return static_cast<T *>(this->data)[i]; }
  void Add(const T &item) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<Allocator> alloc(this);
      index = AddUninitialized(static_cast<const IAllocatorFunctor &>(alloc),
                               this->capacity, sizeof(T));
    }
    if (index != ~0u)
      new (&(*this)[index]) T(item);
  }
};
class BSNavmeshObstacleCutter {
public:
  char cuttingState[0x28];
  BSNavmeshObstacleCutter();
  ~BSNavmeshObstacleCutter();
};
class BSThread {
public:
  virtual ~BSThread();
  char threadState[72];
};
class AutoMemoryContext {
public:
  unsigned previous;
  AutoMemoryContext(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  void Restore() { DAT_146a8c9c0 = previous; }
};
class DynamicNavmesh {
public:
  class BuildThread : public BSThread {
    struct NavmeshReplacementRecord {
      NavMeshInfo *pInfo;
      BSTSmartPointer<NavMesh> spNewNavmesh, spOriginalNavmesh;
      BSTArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
    };
    BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
    NavmeshReplacementRecord &GetOrCreateNavmeshReplacementRecord(
        const BSTSmartPointer<NavMesh> &arspNavmesh) throw();
  };
};
// src: PC_PDB_2019 0x1424da2c0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord &
DynamicNavmesh::BuildThread::GetOrCreateNavmeshReplacementRecord(
    const BSTSmartPointer<NavMesh> &arspNavmesh) throw() {
  AutoMemoryContext context(74);
  const unsigned count = CurrentNavmeshReplacementsA.size;
  unsigned cursor = 0;
  unsigned index = ~0u;
  for (intptr_t i = 0; i < (intptr_t)count; ++cursor, ++i) {
    NavmeshReplacementRecord &record = CurrentNavmeshReplacementsA[i];
    if (record.spOriginalNavmesh.ptr == arspNavmesh.ptr ||
        record.spNewNavmesh.ptr == arspNavmesh.ptr ||
        record.pInfo == arspNavmesh.ptr->QNavmeshInfo()) {
      index = cursor;
      break;
    }
  }

  if (index == ~0u) {
    NavmeshReplacementRecord newReplacementRecord;
    BSTSmartPointer<NavMesh> spoldNavmesh(new NavMesh);
    arspNavmesh.ptr->MakeCopy(spoldNavmesh);
    BSNavmeshObstacleCutter cutter;
    spoldNavmesh.ptr->ClearAllObstacles(false);
    spoldNavmesh.ptr->ClearAllClosedDoors();
    newReplacementRecord.spOriginalNavmesh.set(spoldNavmesh.ptr);
    newReplacementRecord.pInfo = arspNavmesh.ptr->QNavmeshInfo();
    CurrentNavmeshReplacementsA.Add(newReplacementRecord);
    index = static_cast<unsigned>(count);
  }

  NavmeshReplacementRecord *records =
      static_cast<NavmeshReplacementRecord *>(CurrentNavmeshReplacementsA.data);
  context.Restore();
  return records[index];
}
}   // namespace f4m_1424da2c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("QNavmeshInfo")
