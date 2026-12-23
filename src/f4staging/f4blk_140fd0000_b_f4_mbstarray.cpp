// src/f4staging/f4blk_140fd0000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSTEventSource.h"
#include <new>

// @f4 0x140fdb070
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140fdb070 {
#define BSTARRAY_SPECIAL_MEMBERS

// Private stand-ins (Q5 debt): the kit has no Projectile or handle smart pointer header.
class Projectile {
public:
  char form[0x10];
  unsigned formFlags;
  char pad14[0x20 - 0x14];
  BSHandleRefObject handleRef;
  char pad30[0xb8 - 0x30];
  void *unk0B8;
  char padC0[0x120 - 0xc0];
  unsigned unk120;
  char pad128[0x260 - 0x128];
  unsigned long long stateFlags;
};

// FUN_ stand-in: Projectile::Check3DLoaded is protected in the game and this code calls it from a Projectile member
// (the lambda lives in one); a free function declaration binds to the same address.
extern bool FUN_140fd75f0(Projectile *self);

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {};
template <class H> class BSPointerHandleSmartPointer {
public:
  Projectile *ptr;
  // Copy: the listing stores the pointer, then takes the reference and stores it again (an inline Set-style helper
  // after a member copy; the exact original spelling is unknown, this shape reproduces the bytes).
  BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer &rhs) : ptr(rhs.ptr) { Set(rhs.ptr); }
  void Set(Projectile *object) {
    if (object)
      object->handleRef.IncRefCount();
    ptr = object;
  }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

class ProjectileBeginUpdateEvent {
public:
  Projectile *projectile;
};
extern void FUN_140fde3d0(BSTEventSource<ProjectileBeginUpdateEvent> *self, const ProjectileBeginUpdateEvent &arEvent);

template <class T, class Allocator> class BSTArray;
template <>
class BSTArray<ProjectileHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ProjectileHandle *entries() const { return static_cast<ProjectileHandle *>(data); }
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
  void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
  // The game inlines the append here; the temporary functor is destroyed (vtable reset) right after AddUninitialized.
  void Push(const ProjectileHandle &item) {
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(ProjectileHandle));
    if (index != 0xffffffff)
      new (&entries()[index]) ProjectileHandle(item);
  }
  template <class F> void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};
typedef BSTArray<ProjectileHandle, BSTArrayHeapAllocator> ProjectileHandleList;

struct HandleIterator {
  ProjectileHandle *entry;
  HandleIterator(ProjectileHandleList &list, unsigned index) {
    entry = !list.size ? 0 : list.entries() + index;
  }
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const { return entry != other.entry; }
};

enum VisitAction { Stop, Continue };

// The object the lambda captures by reference: a pending list at +8 and an event source at +0x70.
struct ProjectileUpdateState {
  char pad00[8];
  BSTArray<ProjectileHandle, BSTArrayHeapAllocator> beginUpdate;
  char pad20[0x70 - 0x20];
  BSTEventSource<ProjectileBeginUpdateEvent> beginUpdateEvent;
};

class lambda_18394d3d1f885d14bf03714a86260bdf {
public:
  ProjectileUpdateState &state;
  // __forceinline: the game inlines the lambda body into ConditionalRemove (no separate operator() in the listing).
  __forceinline VisitAction operator()(ProjectileHandle &handle, bool &remove) const {
    Projectile *projectile = handle.ptr;
    if (!projectile) {
      remove = true;
    } else if (!static_cast<bool>((projectile->formFlags >> 21) & 1) && FUN_140fd75f0(projectile)) {
      state.beginUpdate.Push(handle);
      ProjectileBeginUpdateEvent event;
      event.projectile = handle.ptr;
      FUN_140fde3d0(&state.beginUpdateEvent, event);
      remove = true;
    } else {
      projectile = handle.ptr;
      remove = !projectile->unk0B8 ||
               (static_cast<bool>((projectile->stateFlags >> 25) & 1) &&
                (!projectile->unk120 || static_cast<bool>((projectile->stateFlags >> 22) & 1)));
    }
    return Continue;
  }
};

// src: PC_PDB_2019 0x140fdb070
template <>
void ProjectileHandleList::ConditionalRemove<lambda_18394d3d1f885d14bf03714a86260bdf>(
    const lambda_18394d3d1f885d14bf03714a86260bdf &aFunctor, bool abRemoveFast) {
  ProjectileHandleList &list = *this;
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        list.RemoveFast(index, 1);
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        list.Remove(index, 1);
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace f4m_140fdb070
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
