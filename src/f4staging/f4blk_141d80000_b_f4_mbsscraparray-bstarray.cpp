// src/f4staging/f4blk_141d80000_b_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d8bf10
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d8bf10 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;
class bhkPhysicsSystem;
class bhkNPCollisionObject;
class bhkWorld;
class hknpBSWorld {
public:
  char worldState[0x6d0];
  bhkWorld *m_userData;
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  WorldLock(bhkWorld *wrapper, Mode access = Write) : mode(access) {
    if (!DAT_146a8d539) {
      world = wrapper ? wrapper->spWorldNP : 0;
      if (world)
        FUN_141d6d890(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
  }
  ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct SystemVTable {
  void *precedingMethods[41];
  void (*removeBodies)(bhkPhysicsSystem *, hkArray<unsigned> &);
};
class bhkPhysicsSystem {
public:
  SystemVTable *methods;
};
class bhkNPCollisionObject {
public:
  char collisionState[0x20];
  bhkPhysicsSystem *spSystem;
};
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

struct SystemArray : BSScrapArrayAllocator, BSTArrayBase {
  SystemArray() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(this);
    InitialReserve(alloc, 8, sizeof(bhkPhysicsSystem *));
  }
  ~SystemArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<bhkPhysicsSystem *> Iterator;
  Iterator begin() {
    return Iterator(size == 0 ? 0 : static_cast<bhkPhysicsSystem **>(data));
  }
  Iterator end() {
    return Iterator(size == 0 ? 0
                              : static_cast<bhkPhysicsSystem **>(data) + size);
  }
};
struct GatherSystems {
  SystemArray &systems;
};
struct GatherBodies {
  bhkPhysicsSystem *&system;
  bhkNPCollisionObject *&first;
  hkLocalArray<unsigned> &bodies;
};
extern void FUN_141d921a0(NiAVObject &, const GatherSystems &);
extern void FUN_141d92c10(NiAVObject &, const GatherBodies &);
extern unsigned FUN_141d84030(const bhkPhysicsSystem *);
extern hknpBSWorld *FUN_141d7f860(const bhkNPCollisionObject *);
namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8bf10
bool RemoveAllPhysicsSubSystemsFromWorld(NiAVObject &ar3d) {
  bool removed = false;
  SystemArray systemA;
  {
    GatherSystems gather = {systemA};
    FUN_141d921a0(ar3d, gather);
  }
  for (bhkPhysicsSystem *psystem : systemA) {
    hkLocalArray<unsigned> bodyIdA(FUN_141d84030(psystem));
    bhkNPCollisionObject *pfirstCO = 0;
    GatherBodies visit = {psystem, pfirstCO, bodyIdA};
    FUN_141d92c10(ar3d, visit);
    if (bodyIdA.getSize() && pfirstCO) {
      removed = true;
      hknpBSWorld *world = FUN_141d7f860(pfirstCO);
      WorldLock lock(world ? world->m_userData : 0);
      pfirstCO->spSystem->methods->removeBodies(pfirstCO->spSystem, bodyIdA);
    }
  }
  return removed;
}
} // namespace bhkUtilFunctions
}   // namespace f4m_141d8bf10
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
