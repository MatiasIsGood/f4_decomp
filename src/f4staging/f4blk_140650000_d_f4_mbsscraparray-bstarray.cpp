// src/f4staging/f4blk_140650000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x14065d050
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14065d050 {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ExtraDataList;
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  float w;
  __m128 Packed() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(Packed(), other.Packed()));
    return result;
  }
  float SqrLength() const {
    __m128 sq = _mm_mul_ps(Packed(), Packed());
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(sq, yz));
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0x90];
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
  char referenceAlignment[8];
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned writer, count;
};
template <class T> struct ReadLockPolicy {
  static void Lock(T &lock) { lock.LockForRead(); }
  static void Unlock(T &lock) { lock.UnlockRead(); }
};
class ExtraFollower {
public:
  struct FollowerInfo {
    ActorHandle hActor;
    float fIntendedFollowDistance;
  };
  char extraData[0x18];
  struct Followers : BSTArrayHeapAllocator, BSTArrayBase {
    FollowerInfo &operator[](unsigned i) const {
      return static_cast<FollowerInfo *>(data)[i];
    }
  } ActorFollowerArray;
};
class ExtraDataList {
public:
  char extraData[0x20];
  BSReadWriteLock ExtraRWLock;
};
struct FollowerDist {
  Actor *pActor;
  float fActualDistSqr, fPackDesiredDist, fActorRadius;
};
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
  FollowerDistArrayScrap(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    size = 0;
    if (InitialReserve(functor, count, sizeof(FollowerDist)) && count)
      size = count;
  }
  ~FollowerDistArrayScrap() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  FollowerDist &operator[](unsigned i) {
    return static_cast<FollowerDist *>(data)[i];
  }
  bool SetSize(unsigned);
};
extern ExtraFollower *FUN_1400891b0(ExtraDataList *);
struct ArrayQuickSortFunctor {};
extern unsigned FUN_14065e3b0(FollowerDistArrayScrap &,
                              const ArrayQuickSortFunctor &, unsigned,
                              unsigned);
extern void FUN_14065e5e0(FollowerDistArrayScrap &,
                          const ArrayQuickSortFunctor &, unsigned, unsigned);
extern float DAT_14371c1d0;
class AiFormulas {
public:
  static float GetFollowRadiusFudgeForMultipleFollowers(Actor *, Actor *);
};
// src: PC_PDB_2019 0x14065d050
float AiFormulas::GetFollowRadiusFudgeForMultipleFollowers(
    Actor *apActor, Actor *apFollowTarget) {
  float fudge = 0.0f;
  if (apFollowTarget) {
    BSAutoLock<BSReadWriteLock, ReadLockPolicy> lock(
        apFollowTarget->spExtraList->ExtraRWLock);
    ExtraFollower *extra = FUN_1400891b0(apFollowTarget->spExtraList);
    if (extra) {
      unsigned count = extra->ActorFollowerArray.size;
      if (count > 1) {
        FollowerDistArrayScrap followerDists(count);
        unsigned read = 0;
        for (unsigned used = 0; used < count;) {
          const ExtraFollower::FollowerInfo &info =
              extra->ActorFollowerArray[read];
          NiPointer<Actor> spfollower;
          BSPointerHandleManagerInterface<
              Actor, HandleManager>::GetSmartPointer(info.hActor, spfollower);
          if (spfollower.ptr) {
            FollowerDist &dist = followerDists[used];
            dist.pActor = spfollower.ptr;
            dist.fActualDistSqr =
                (apFollowTarget->Location - spfollower.ptr->Location)
                    .SqrLength();
            dist.fPackDesiredDist = info.fIntendedFollowDistance;
            dist.fActorRadius = spfollower.ptr->GetRadius();
            ++used;
          } else
            --count;
          ++read;
        }
        followerDists.SetSize(count);
        const ArrayQuickSortFunctor compare = {};
        if (followerDists.size > 1) {
          unsigned high = followerDists.size - 1;
          if (high) {
            unsigned pivot = FUN_14065e3b0(followerDists, compare, 0, high);
            if (pivot)
              FUN_14065e5e0(followerDists, compare, 0, pivot - 1);
            if (pivot < followerDists.size - 1)
              FUN_14065e5e0(followerDists, compare, pivot + 1, high);
          }
        }
        float distance = 0;
        unsigned i = 0;
        if (count) {
          FollowerDist *current =
              static_cast<FollowerDist *>(followerDists.data);
          do {
            FollowerDist &entry = *current;
            if (i)
              distance += followerDists[i - 1].fActorRadius +
                          entry.fActorRadius + DAT_14371c1d0;
            distance = distance > entry.fPackDesiredDist
                           ? distance
                           : entry.fPackDesiredDist;
            if (entry.pActor == apActor) {
              fudge = distance - entry.fPackDesiredDist;
              break;
            }
            ++current;
          } while (++i < count);
        }
      }
    }
  }
  return fudge;
}
}   // namespace f4m_14065d050
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
