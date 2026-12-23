// src/f4staging/f4blk_140f10000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x140f172f0
namespace f4m_140f172f0 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESForm {
  virtual ~TESForm();
  char formData[0x18];
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
struct ActorHandle {
  unsigned value;
};
extern bool FUN_140023740(ActorHandle &, Actor *&) throw();
extern Actor *DAT_145aa4388;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};

extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
struct BSScrapArrayAllocator {
  void* scrapHeap;
  ActorPtr* data;
  unsigned capacity;
};
extern unsigned FUN_141b10d80(BSTArrayBase*, void*, unsigned, unsigned) throw();
struct ScrapFunctor {
  const void* const* vtable;
  BSScrapArrayAllocator* allocator;
};
template<class Allocator>
struct CollectedActors : Allocator {
  BSTArrayBase arrayBase;
  ActorPtr* appendSlot() {
    ScrapFunctor functor = { DAT_142c49db8, this };
    unsigned index = FUN_141b10d80(&arrayBase, &functor, this->capacity, sizeof(ActorPtr));
    functor.vtable = DAT_142c496c8;
    return index == unsigned(-1) ? 0 : &this->data[index];
  }
};
struct ActorPredicate {
  virtual ~ActorPredicate();
  virtual bool accepts(Actor*) const throw();
};
namespace {
template<class Allocator>
struct GetActorsbyPtrFunctorFilter {
  CollectedActors<Allocator>& output;
  const ActorPredicate& predicate;
};
}
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
  template<class Visitor> void GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius, Visitor& aVisitor) const;
};
template<>
// src: PC_PDB_2019 0x140f172f0
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius,
                      GetActorsbyPtrFunctorFilter<BSScrapArrayAllocator>& aVisitor) const {
  for (ActorHandle hactor : highActors) {
    Actor* spotherActor = 0;
    FUN_140023740(hactor, spotherActor);
    Actor* current = spotherActor;
    if (current) {
      const NiPoint3A delta = current->position - NiPoint3A(arCenter);
      const float xSquared = delta.x * delta.x;
      float distance = xSquared + delta.y * delta.y + delta.z * delta.z;
      if (!(distance >= afRadius * afRadius) && aVisitor.predicate.accepts(current)) {
        ActorPtr* slot = aVisitor.output.appendSlot();
        if (slot) {
          new (slot) ActorPtr(current);
          current = spotherActor;
          slot->ptr = current;
        }
      }
      current->release();
    }
  }
  Actor* player = DAT_145aa4388;
  float distance = (player->position - NiPoint3A(arCenter)).lengthSquared();
  if (!(distance >= afRadius * afRadius)) {
    ActorPtr selected(player);
    if (aVisitor.predicate.accepts(selected.ptr)) {
      ActorPtr* slot = aVisitor.output.appendSlot();
      if (slot) {
        new (slot) ActorPtr(selected.ptr);
        slot->ptr = selected.ptr;
      }
    }
  }
}
}   // namespace f4m_140f172f0

// @f4 0x140f175b0
namespace f4m_140f175b0 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    NiPoint3A operator-(const NiPoint3A &other) const {
        return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
    }
    float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    volatile long references;
    void release() throw() {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};
struct TESForm {
    virtual ~TESForm();
    char formData[0x18];
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
    char referenceState[0x90];
    NiPoint3A angle, position;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(T *object) : ptr(object) { if (ptr) _InterlockedIncrement(&ptr->references); }
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->references);
      ptr = value;
      if (old)
        old->release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->references) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }

};
extern Actor *DAT_145aa4388;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    const ActorHandle *begin() const { return empty() ? 0 : static_cast<ActorHandle *>(data); }
    const ActorHandle *end() const { return empty() ? 0 : static_cast<ActorHandle *>(data) + size; }
};
class ProcessLists {
    template<class Visitor> void GetActorsWithinRangeOfPoint(const NiPoint3 &arCenter, float afRadius, Visitor &aVisitor) const;
    char processTimersAndFlags[0x40];
    ActorHandles HighActorHandleArray;
};
namespace { struct GetClosestActorPtrFunctor {
    NiPointer<Actor> &result;
    float bestDistance;
    void consider(Actor *const &actor, float distance) throw() {
        if (!(distance >= bestDistance)) {
            bestDistance = distance;
            result.Set(actor);
        }
    }
};

}

// src: PC_PDB_2019 0x140f175b0
template<> void ProcessLists::GetActorsWithinRangeOfPoint<GetClosestActorPtrFunctor>(const NiPoint3 &arCenter, float afRadius, GetClosestActorPtrFunctor &aVisitor) const {
    for (ActorHandle hactor : HighActorHandleArray) {
        NiPointer<Actor> spotherActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spotherActor);
        Actor *actor = spotherActor.ptr;
        if (actor) {
            float distance = (actor->position - NiPoint3A(arCenter)).lengthSquared();
            if (!(distance >= afRadius * afRadius))
                aVisitor.consider(actor, distance);
        }
    }
    Actor *player = DAT_145aa4388;
    float distance = (player->position - NiPoint3A(arCenter)).lengthSquared();
    if (!(distance >= afRadius * afRadius)) {
        NiPointer<Actor> selected(player);
        aVisitor.consider(selected.ptr, distance);
    }
}
}   // namespace f4m_140f175b0
