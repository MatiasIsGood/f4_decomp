// src/f4staging/f4blk_141cd0000_1_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSNonReentrantSpinLock.h"
#include <new>

// @f4 0x141cd1d80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141cd1d80 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) int __stdcall ResetEvent(void *hEvent);

class NiCamera;
class NiPlane;
class BSCompoundFrustum;

struct BSEventFlag {
  void *handle;
};

class BSCuller {
public:
  char cullData[0x3a60];
  BSCompoundFrustum *pCompoundFrustum;
  unsigned uiSize;
  bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas,
      bIgnorePrecull;
};

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->items + N) {
        page = page->next;
        if (page)
          cur = page->items;
      }
    }
  };

  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), pEnd(0), pBegin(0),
        size(0) {}

  T *EndCursor() {
    T *e = pEnd;
    if (tail && e >= tail->items + N) {
      Page *n = tail->next;
      if (n)
        e = n->items;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return pBegin == pEnd ? iterator(EndCursor(), 0)
                          : iterator(head ? pBegin : 0, head);
  }

  T *Add() {
    void *storage = Reserve();
    return storage ? new (storage) T : 0;
  }

  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *pEnd;
  T *pBegin;
  unsigned size;

private:
  void *Reserve();
};

namespace CullingJob {
struct SubGroupAlloc {};
struct SubGroup {
  SubGroup() : pCurrent(0) {}
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  BSCuller *pCurrent;
};
} // namespace CullingJob

class BSCullingGroup {
public:
  struct CullerArenaAlloc {};

  char pCullingPlanes[0x60];
  BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
};

namespace BSJobs {
enum SyncType { kSyncNone = 0, kSyncBegin = 1, kSyncEnd = 2 };
class JobList {
public:
  void InsertSyncPoint(SyncType aeSyncType);
  void AddJob(void (*aFunction)(void *), void *apData, const char *apName);
  void Submit(JobList *apWaitForJobList, bool abSingleThreaded);

  void *pImpl;
};
} // namespace BSJobs

template <class T> class BatchArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  struct iterator {
    T *p;
    iterator(T *a) : p(a) {}
    T &operator*() const { return *p; }
    iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  iterator begin() {
    T *p = 0;
    if (BSTArrayBase::size)
      p = static_cast<T *>(this->QBuffer());
    return iterator(p);
  }
  iterator end() {
    T *p;
    if (!BSTArrayBase::size)
      p = 0;
    else
      p = static_cast<T *>(this->QBuffer()) + BSTArrayBase::size;
    return p;
  }
  unsigned size() const { return BSTArrayBase::size; }
  T &AddUninitialized() {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(T));
    }
    return static_cast<T *>(this->QBuffer())[index];
  }
};

namespace CullingJob {
class BatchCull : public BSTSingletonSDM<BatchCull, BSTSingletonSDMOpStaticBuffer> {
public:
  struct BatchParam {
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
    char cullParameters[0x4c];
    bool bUseExistingVis;
    bool bFirstStageOnly;
  };
  struct CullParam {
    SubGroup *pSubGroup;
    BSCuller *pCuller;
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
  };

  void EndBatch();

private:
  static void BatchProcessNodeCuller(void *);
  static void BatchProcessCuller(void *);
  static void BatchCullP1Arena(void *);
  static void BatchAccum(void *);

  __forceinline void AddGeomJobs(BatchParam &param) {
    for (BSCuller &culler : param.pGroup->kP2GeomCuller) {
      if (culler.uiSize) {
        CullParam &cull = CullParamA.AddUninitialized();
        cull.pCuller = &culler;
        cull.pCamera = param.pCamera;
        cull.pPlanes = param.pPlanes;
        BatchList.AddJob(BatchProcessCuller, &cull, 0);
      }
    }
  }

  BatchArray<BatchParam> BatchParamA;
  BatchArray<CullParam> CullParamA;
  BSEventFlag BatchCompleteEvent;
  BSJobs::JobList BatchList;
  BSNonReentrantSpinLock SubGroupAllocLock;
};

// src: PC_PDB_2019 0x141cd1d80
void BatchCull::EndBatch() {
  if (!BatchParamA.size())
    return;

  BSCullingGroup *plastGroup = 0;
  auto current = BatchParamA.begin();
  const auto last = BatchParamA.end();
  for (; current != last; plastGroup = (*current).pGroup, ++current) {
    BatchParam &param = *current;
    if (plastGroup == param.pGroup) {
      BatchList.InsertSyncPoint(BSJobs::kSyncBegin);
      BatchList.InsertSyncPoint(BSJobs::kSyncEnd);
    }
    if (!param.bUseExistingVis) {
      if (!param.pGroup->kP1SubGroupA.size) {
        for (BSCuller &culler : param.pGroup->kNodeCuller) {
          if (culler.uiSize) {
            CullParam &cull = CullParamA.AddUninitialized();
            cull.pCuller = &culler;
            cull.pGroup = param.pGroup;
            cull.pCamera = param.pCamera;
            cull.pPlanes = param.pPlanes;
            cull.pSubGroup = param.pGroup->kP1SubGroupA.Add();
            BatchList.AddJob(BatchProcessNodeCuller, &cull, 0);
          }
        }
        if (param.bFirstStageOnly)
          continue;
      } else {
        BSTObjectArena<SubGroup, BSCullingGroup::CullerArenaAlloc,
                       16>::iterator subGroup =
            param.pGroup->kP1SubGroupA.begin();
        for (BSCuller &culler : param.pGroup->kNodeCuller) {
          if (culler.uiSize) {
            CullParam &cull = CullParamA.AddUninitialized();
            cull.pCuller = &culler;
            cull.pGroup = param.pGroup;
            cull.pCamera = param.pCamera;
            cull.pPlanes = param.pPlanes;
            cull.pSubGroup = &*subGroup;
            BatchList.AddJob(BatchProcessNodeCuller, &cull, 0);
            ++subGroup;
          }
        }
        if (param.bFirstStageOnly)
          continue;
      }
      BatchList.InsertSyncPoint(BSJobs::kSyncBegin);
      AddGeomJobs(param);
      BatchList.InsertSyncPoint(BSJobs::kSyncEnd);
    } else {
      if (param.bFirstStageOnly)
        continue;
      AddGeomJobs(param);
    }
    if (param.pGroup->kP1SubGroupA.size) {
      BatchList.AddJob(BatchCullP1Arena, &param, 0);
      BatchList.AddJob(BatchCullP1Arena, &param, 0);
      BatchList.AddJob(BatchCullP1Arena, &param, 0);
    }
    BatchList.InsertSyncPoint(BSJobs::kSyncBegin);
    BatchList.InsertSyncPoint(BSJobs::kSyncEnd);
    BatchList.AddJob(BatchAccum, &param, 0);
  }
  ResetEvent(BatchCompleteEvent.handle);
  BatchList.Submit(0, false);
}
} // namespace CullingJob
}   // namespace f4m_141cd1d80
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
