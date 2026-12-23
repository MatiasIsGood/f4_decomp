// src/f4staging/f4blk_141d80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d8dca0
namespace f4m_141d8dca0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  void *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  struct Body {
    char properties[0x68];
    unsigned motionId;
    char dynamics[0x24];
  };
  hknpConstraintManager::Iterator getConstraintIterator() {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return hknpConstraintManager::Iterator(m_constraintManager);
  }
  const Body &getBody(hknpBodyId id) {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return bodies[(int)id.value()];
  }
  char worldHeader[0x20];
  Body *bodies;
  char bodyAndMotionManagers[0xf8];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void FUN_141d92600(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *FUN_141d7f880(const bhkNPCollisionObject *) throw();
extern bool FUN_141d80f50(const bhkNPCollisionObject *) throw();
extern void FUN_1414c0640(hknpBSWorld *, unsigned) throw();
extern void FUN_141d6d830(hknpBSWorld *, hknpBodyId, const hknpBodyId *, int, int) throw();
extern float FUN_141d803e0(const bhkNPCollisionObject *) throw();
extern void FUN_1414bff50(hknpBSWorld *, unsigned, int) throw();
extern void FUN_141d6d630(hknpBSWorld *, hknpBodyId, float) throw();
namespace bhkUtilFunctions {
namespace AttachCollisionObjectsMassMode {
enum Enum { RebuildMass, CombinedMass, KeepMass };
}
// src: PC_PDB_2019 0x141d8dca0
void AttachCollisionObjects(
    NiAVObject *apObject,
    AttachCollisionObjectsMassMode::Enum aeAttachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  FUN_141d92600(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = FUN_141d7f880(*collisionObjectsA.begin());
    float totalMass = 0.0f;
    hkLocalArray<hknpBodyId> bodiesToAttach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (FUN_141d80f50(*object)) {
        bodiesToAttach.pushBack((*object)->GetBodyId());
        totalMass += FUN_141d803e0(*object);
      }
    if (bodiesToAttach.getSize() > 1) {
      hknpConstraintManager::Iterator it = world->getConstraintIterator();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToAttach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToAttach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          FUN_1414c0640(world, it.id.value());
      }
      FUN_141d6d830(world, bodiesToAttach[0], bodiesToAttach.begin() + 1,
                    bodiesToAttach.getSize() - 1, 2);
      if (aeAttachCollisionObjectsMassMode != AttachCollisionObjectsMassMode::KeepMass) {
        const hknpBSWorld::Body &body = world->getBody(bodiesToAttach[0]);
        FUN_1414bff50(world, body.motionId, 0);
        if (aeAttachCollisionObjectsMassMode == AttachCollisionObjectsMassMode::CombinedMass)
          FUN_141d6d630(world, bodiesToAttach[0], totalMass);
      }
    }
  }
}
}
}   // namespace f4m_141d8dca0
