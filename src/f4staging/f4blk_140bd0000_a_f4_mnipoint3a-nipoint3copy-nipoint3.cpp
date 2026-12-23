// src/f4staging/f4blk_140bd0000_a_f4_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include "Actor.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x140bda3c0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140bda3c0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


class VatsEffectTarget;
extern void FUN_1401e7e60(VatsEffectTarget *);

class VatsEffectTarget {
  long refCount;
public:
  long DecRef() { return _InterlockedDecrement(&refCount); }
  ~VatsEffectTarget() { FUN_1401e7e60(this); }
  static void operator delete(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
  }
};

template <class T, template<class> class Policy> class BSTSmartPointer {
  T *ptr;
public:
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  void Release(T *object) { if (object) object->DecRefCount(); }
  NiPointer &operator=(const NiPointer &other) {
    T *old = m_pObject;
    T *next = other.m_pObject;
    if (old != next) {
      if (next) next->IncRefCount();
      m_pObject = next;
      Release(old);
    }
    return *this;
  }
  ~NiPointer() { Release(m_pObject); }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};

// The handle result uses a hidden output pointer and the conditional copies its bits.
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectHandle;
struct RefHandle : ObjectHandle {
  RefHandle() {}
  RefHandle(const ObjectHandle &other) { iBits = other.iBits; }
  RefHandle(const RefHandle &other) { iBits = other.iBits; }
};
extern RefHandle DAT_1438cce04;
// The member receives this first and the result slot second.
extern ObjectHandle *FUN_140411410(TESObjectREFR *self, ObjectHandle *result);

namespace VATSMenuPrivate {
struct TargetHeading {
  unsigned index;
  float heading;
};
struct PotentialVATSTarget {
  unsigned targetHandle;
  size_t targetIndex;
  BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> effectTarget;
  float distance;
  bool selected;
};
} // namespace VATSMenuPrivate

template <class T> inline T *ArrayData(BSTArray<T, BSTArrayHeapAllocator>& array) {
  return static_cast<T *>(array.data);
}

extern BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator> DAT_145a68fa8;

class PlayerCharacter : public Actor {
public:
  // The player's heading comes from the primary virtual table at slot 199.
  float GetHeading() {
    typedef float (*HeadingFunction)(PlayerCharacter *);
    return (*reinterpret_cast<HeadingFunction **>(this))[199](this);
  }
};
extern NiPointer<PlayerCharacter> DAT_145aa4388;

extern bool FUN_140be88c0(void *self, unsigned aiNewSize);
extern float FUN_1424e9fa0(const NiPoint3 &aVector);
extern unsigned FUN_140be08f0(void *arArray, void *arFunctor, unsigned aiLowIndex,
                              unsigned aiHighIndex);
extern void FUN_140be0a50(void *arArray, void *arFunctor, unsigned aiLowIndex,
                          unsigned aiHighIndex);
extern int FUN_140bdedc0(void *functor, void *element);
// The partition and sort calls take the address of the same heading comparator.
extern int DAT_140bded20;
extern const float DAT_142c49dd8;

namespace VATSMenuPrivate {
class VatsMenuObj {
private:
  void CollectTargets();
public:
  char pad0[0x220];
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
  BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
  char pad1[0x1230 - 0x238 - sizeof(BSTArray<TargetHeading, BSTArrayHeapAllocator>)];
  unsigned uiHeadingTargetIndex;
};
} // namespace VATSMenuPrivate

struct BSTArrayIteratorBase { ~BSTArrayIteratorBase() {} };
struct PotentialTargetIterator : BSTArrayIteratorBase {
  VATSMenuPrivate::PotentialVATSTarget *current;
  PotentialTargetIterator(VATSMenuPrivate::PotentialVATSTarget *item) : current(item) {}
  PotentialTargetIterator &operator++() { ++current; return *this; }
};

struct TargetFinder {
  VATSMenuPrivate::VatsMenuObj *pThis;
};
struct IsTargetedLambda {
  RefHandle *handle;
  TargetFinder *finder;
  VATSMenuPrivate::VatsMenuObj *self;
};

// The menu object precedes the output reference in the member call.
// @f4-second-body 0x140bdb7a0
bool FUN_140bdb7a0(VATSMenuPrivate::VatsMenuObj *self, NiPointer<TESObjectREFR> &aspTarget) {
  if (self->uiHeadingTargetIndex < self->TargetsByHeadingA.size) {
    unsigned index = ArrayData(self->TargetsByHeadingA)[self->uiHeadingTargetIndex].index;
    aspTarget = ArrayData(self->TargetsA)[index];
  } else if (aspTarget.m_pObject) {
    TESObjectREFR *old = aspTarget.m_pObject;
    aspTarget.m_pObject = nullptr;
    aspTarget.Release(old);
  }
  return aspTarget != nullptr;
}

// src: PC_PDB_2019 0x140bda3c0
void VATSMenuPrivate::VatsMenuObj::CollectTargets() {
  NiPointer<TESObjectREFR> spcurrentTarget;
  FUN_140bdb7a0(this, spcurrentTarget);
  ObjectHandle handle;
  RefHandle hcurrentTarget =
      spcurrentTarget ? RefHandle(*FUN_140411410(spcurrentTarget, &handle)) : DAT_1438cce04;
  uiHeadingTargetIndex = 0xffffffff;
  auto &targets = TargetsA;
  if (targets.data) {
    unsigned count = targets.size;
    if (count) {
      NiPointer<TESObjectREFR> *p = ArrayData(targets);
      size_t remaining = count;
      do {
        p->~NiPointer();
        ++p;
      } while (--remaining);
    }
    TargetsA.size = 0;
  }
  auto &byHeading = TargetsByHeadingA;
  if (byHeading.data)
    byHeading.size = 0;

  TargetFinder targetFinder;
  targetFinder.pThis = this;
  IsTargetedLambda isREFRTargeted;
  isREFRTargeted.handle = &hcurrentTarget;
  isREFRTargeted.finder = &targetFinder;
  isREFRTargeted.self = this;
  {
    PotentialTargetIterator it =
        !DAT_145a68fa8.size ? 0 : ArrayData(DAT_145a68fa8);
    VATSMenuPrivate::PotentialVATSTarget *end =
        !DAT_145a68fa8.size ? 0 : ArrayData(DAT_145a68fa8) + DAT_145a68fa8.size;
    while (it.current != end) {
      if (FUN_140bdedc0(&isREFRTargeted, it.current) != 1)
        break;
      ++it;
    }
  }
  if (DAT_145a68fa8.data) {
    unsigned count = DAT_145a68fa8.size;
    if (count) {
      VATSMenuPrivate::PotentialVATSTarget *item = ArrayData(DAT_145a68fa8);
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~PotentialVATSTarget();
    }
    DAT_145a68fa8.Deallocate();
    DAT_145a68fa8.size = 0;
  }

  FUN_140be88c0(&byHeading, TargetsA.size);
  float playerHeading = DAT_145aa4388->GetHeading();
  float playerX = DAT_145aa4388->data.Location.x;
  float playerY = DAT_145aa4388->data.Location.y;
  float playerZ = DAT_145aa4388->data.Location.z;
  for (unsigned i = 0; i < TargetsA.size; ++i) {
    TargetHeading *headings = ArrayData(byHeading);
    __declspec(align(16)) NiPoint3A playerPosition(NiPoint3(playerX, playerY, playerZ));
    __declspec(align(16)) float direction[4];
    _mm_store_ps(direction, _mm_sub_ps(ArrayData(TargetsA)[i]->data.Location, playerPosition));
    NiPoint3 targetDir(direction[0], direction[1], direction[2]);
    headings[i].index = i;
    float h = FUN_1424e9fa0(targetDir) - playerHeading;
    if (h > DAT_142c49dd8)
      h = fmodf(h - (-3.14159274f), 6.28318548f) - DAT_142c49dd8;
    else if (!(h >= (-3.14159274f)))
      h = fmodf(h - (-3.14159274f), 6.28318548f) + DAT_142c49dd8;
    headings[i].heading = h;
  }
  unsigned count = byHeading.size;
  if (count > 1) {
    unsigned high = count - 1;
    if (high) {
      unsigned pivot = FUN_140be08f0(&byHeading, &DAT_140bded20, 0, high);
      if (pivot)
        FUN_140be0a50(&byHeading, &DAT_140bded20, 0, pivot - 1);
      if (pivot < byHeading.size - 1)
        FUN_140be0a50(&byHeading, &DAT_140bded20, pivot + 1, high);
    }
  }
}
}   // namespace f4m_140bda3c0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
