// src/f4staging/f4blk_141020000_d_f4_mbsscraparray-bstarray-bsuntypedpointerhandle-nipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <new>

// @f4 0x14102dfe0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_14102dfe0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// The handle is copied by value before both resolution and insertion.
class ActorHandle
    : public BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> {
public:
  ActorHandle() {}
  ActorHandle(const ActorHandle &other) { iBits = other.iBits; }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// Resolution can invalidate the local handle and writes the owning pointer.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

template <class T> class CombatHandlePtr {
public:
  NiPointer<T> reference;
  T *actor;
  CombatHandlePtr(ActorHandle aHandle) {
    FUN_140023740(aHandle, reference);
    actor = reference;
  }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {}
  explicit BSScrapArray(unsigned auiReserve) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, auiReserve, sizeof(T));
  }
  template <class A, class B, class C>
  __forceinline void construct(unsigned i, A a, B b, C c) {
    new (static_cast<T *>(data) + i) T(a, b, c);
  }
  template <class A, class B, class C> void emplace(A a, B b, C c) {
    unsigned i =
        AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                         capacity, sizeof(T));

    if (i != ~0u)
      construct(i, a, b, c);
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};

template <class T>
class CombatArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  void ConstructItems(unsigned i, unsigned count, T item) {
    T *p = static_cast<T *>(data) + i;
    for (unsigned j = 0; j < count; ++j, ++p)
      new (p) T(item);
  }
  void Add(T item) {
    unsigned i =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(T));

    if (i != ~0u)
      ConstructItems(i, 1, item);
  }
  bool empty() const { return size == 0; }
  struct iterator {
    T *ptr;
    explicit iterator(T *p) : ptr(p) {}
    T &operator*() const { return *ptr; }
    iterator &operator++() {
      ++ptr;
      return *this;
    }
    bool operator!=(const iterator &other) const { return ptr != other.ptr; }
  };
  iterator begin() const {
    return iterator(empty() ? 0 : static_cast<T *>(data));
  }
  iterator end() const {
    return iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
};

class CombatCluster : public NiRefObject {
public:
  CombatArray<ActorHandle> MemberArray;
  char clusterData[0x90 - 0x28];
  float distance;
  char timing[12];
  CombatCluster();
  static void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  template <class Member> void AddMember(Member *member, bool active) {
    if (active)
      MemberArray.Add(member->hActor);
  }
  void Update();
};

class CombatMember {
public:
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  unsigned uiFlags;
  NiPointer<CombatCluster> spCluster;
  const CombatCluster *QActiveCluster() const;
  static void SetFlag(unsigned &flags, unsigned mask, const bool &enabled) {
    if (enabled)
      flags |= mask;
    else
      flags &= ~mask;
  }
  void SetActive(const bool &flag) { SetFlag(uiFlags, 0x10000, flag); }
  void SetCluster(CombatCluster *p, bool active) {
    spCluster = p;
    SetActive(spCluster && active);
  }
};

// Appending a position copies all four lanes before extracting the three
// coordinates.
struct ClusterPosition {
  __m128 position;
  ClusterPosition(const NiPoint3A &p) { position = _mm_load_ps(&p.x); }
  ClusterPosition(const ClusterPosition &p) { position = p.position; }
};

struct ClusterMember {
  CombatMember *member;
  const CombatCluster *cluster;
  NiPoint3 position;
  ClusterMember(CombatMember *m, const CombatCluster *c,
                const ClusterPosition &p)
      : member(m), cluster(c) {
    position.x = p.position.m128_f32[0];
    position.y = p.position.m128_f32[1];
    position.z = p.position.m128_f32[2];
  }
};

struct ClusterDistance {
  ClusterDistance() {}
};
extern unsigned FUN_141034b00(BSScrapArray<ClusterMember> &,
                              const ClusterDistance &, float,
                              BSScrapArray<unsigned> &, float);
extern float DAT_14371d1b0, DAT_14371d1c8;
// The resize call takes the cluster array as its receiver and the new size.
extern bool FUN_14103cc50(CombatArray<NiPointer<CombatCluster>> *, unsigned);
// The cell check takes only the reference as its receiver.
extern bool FUN_1403f4d70(const TESObjectREFR *);
class CombatTarget;
class CombatGroup {
public:
  unsigned uiGroupID, uiGroupNum;
  CombatArray<CombatTarget> TargetArray;
  CombatArray<CombatMember> MemberArray;
  NiPointer<class CombatGroupDetectionListener> spDetectionListener;
  CombatArray<NiPointer<CombatCluster>> ClusterArray;
  void UpdateClusters();
};

// src: PC_PDB_2019 0x14102dfe0
void CombatGroup::UpdateClusters() {
  BSScrapArray<ClusterMember> clusterMemberArray(MemberArray.size);
  for (CombatMember &member : MemberArray) {
    CombatHandlePtr<Actor> spmember(member.hActor);
    Actor *actor = spmember.actor;
    if (actor && FUN_1403f4d70(actor))
      clusterMemberArray.emplace(&member, member.QActiveCluster(),
                                 ClusterPosition(actor->data.Location));
    member.SetCluster(0, true);
  }
  BSScrapArray<unsigned> clusterIndexArray;
  unsigned count = FUN_141034b00(
      clusterMemberArray, ClusterDistance(), DAT_14371d1b0 * DAT_14371d1b0,
      clusterIndexArray, DAT_14371d1c8 * DAT_14371d1c8);
  for (auto &p : ClusterArray) {
    CombatCluster *cluster = p;
    if (cluster->MemberArray.data)
      cluster->MemberArray.size = 0;
    cluster->distance = 3.402823466e38F;
  }
  unsigned previous = ClusterArray.size;
  FUN_14103cc50(&ClusterArray, count);
  for (unsigned i = previous; i < count; ++i)
    ClusterArray[i] = new CombatCluster;
  for (unsigned i = 0; i < clusterMemberArray.size; ++i) {
    // Indices in the second range identify inactive members of the same clusters.
    unsigned index = clusterIndexArray[i];
    CombatCluster *cluster =
        index < ~0u ? ClusterArray[index < count ? index : index - count]
                    : NiPointer<CombatCluster>();
    const unsigned memberIndex = i;
    clusterMemberArray[memberIndex].member->SetCluster(cluster, index < count);
    if (cluster)
      cluster->AddMember(clusterMemberArray[memberIndex].member, index < count);
  }
  for (auto &p : ClusterArray)
    p->Update();
}
}   // namespace f4m_14102dfe0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
