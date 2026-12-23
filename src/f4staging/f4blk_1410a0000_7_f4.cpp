// src/f4staging/f4blk_1410a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1410a7ae0
namespace f4m_1410a7ae0 {
class BSReadWriteLock {
  unsigned writerThread;
  volatile unsigned lockCount;

public:
  void UnlockWrite();
};
extern void FUN_141b109b0(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b109b0(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class CombatObject {
public:
  virtual ~CombatObject();
  virtual void DeleteThis();
  volatile long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (count == 0)
      DeleteThis();
  }
};
class CombatThreat : public CombatObject {
public:
  unsigned iThreatID;
};
extern bool FUN_1410a6300(CombatThreat *);
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);

template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      ptr->AddRef();
  }
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap;
typedef BSTHashMap<unsigned, NiPointer<CombatThreat>, BSTDefaultScatterTable>
    ThreatTable;

template <>
class BSTHashMap<unsigned, NiPointer<CombatThreat>, BSTDefaultScatterTable> {
public:
  struct Entry {
    unsigned key;
    NiPointer<CombatThreat> value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      CombatThreat *old = value.get();
      next = 0;
      if (old)
        value.~NiPointer<CombatThreat>();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
    void advance() {
      do {
        ++current;
      } while (current < limit && !current->next);
    }
  };
  unsigned size() const { return capacity - freeCount; }
  Entry *end() const { return entries ? entries + capacity : 0; }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};
class CombatThreatMap {
  char singletonState[8];
  ThreatTable ThreatMap;
  BSReadWriteLock Lock;
  float fLastThreatAddedTimeStamp;

public:
  void UpdateThreats();
};

// src: PC_PDB_2019 0x1410a7ae0
void CombatThreatMap::UpdateThreats() {
  if (ThreatMap.size() == 0)
    return;
  BSWriteLockGuard guard(Lock);
  ThreatTable::Iterator first = ThreatMap.begin();
  ThreatTable::Iterator it = {first.current, first.limit};
  while (it.current != ThreatMap.end()) {
    NiPointer<CombatThreat> threat;
    if (it.current && it.current->value.get())
      threat = it.current->value;
    if (FUN_1410a6300(threat.get())) {
      threat.get()->iThreatID = 0;
      typedef ThreatTable::Entry Entry;
      Entry *const &slot = it.current;
      Entry *next = slot;
      if (slot) {
        Entry *vacated = slot->next;
        if (vacated) {
          if (vacated == ThreatMap.sentinel) {
            unsigned hash;
            FUN_141b107a0(&hash, slot->key, 0);
            Entry *previous =
                ThreatMap.entries + (hash & (ThreatMap.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = ThreatMap.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            slot->key = vacated->key;
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++ThreatMap.freeCount;
        }
        while (ThreatTable::isEmpty(next, it.limit))
          ++next;
      }
      it.current = next;
    } else {
      it.advance();
    }
  }
}
}   // namespace f4m_1410a7ae0

// @f4 0x1410a7d50
namespace f4m_1410a7d50 {
extern "C" {
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);
void FUN_141b107a0(uint32_t*, uint32_t, uint32_t);
bool FUN_1410aa3a0(void*, void*, uint32_t, uint32_t*, void*);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoWriteLock {
    BSReadWriteLock* lock;
    BSAutoWriteLock(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct CombatThreat {
    virtual void pad0();
    virtual void DeleteThis();
    volatile long refCount;
    uint32_t pad0c;
    uint32_t val10;
};

struct ThreatPtr {
    CombatThreat* ptr;
    ThreatPtr() : ptr(0) {}
    ~ThreatPtr() {
        CombatThreat* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis();
        }
    }
};

struct TESForm {
    uint64_t m00[2];
    uint32_t m10;
    uint32_t formID14;
};

struct ThreatMap {
    uint8_t m00[0x20];
    void* table;
    bool Remove(uint32_t formID, ThreatPtr& spthreat) {
        uint32_t hash;
        FUN_141b107a0(&hash, formID, 0);
        ThreatPtr* pOut = &spthreat;
        return FUN_1410aa3a0(this, table, hash, &formID, &pOut);
    }
};

struct CombatThreatMap {
    uint64_t m00[2];
    ThreatMap map10;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410a7d50
void fn_1410a7d50(CombatThreatMap* self, TESForm* apForm) {
    BSAutoWriteLock guard(&self->Lock);
    ThreatPtr spthreat;
    if (self->map10.Remove(apForm->formID14, spthreat)) {
        spthreat.ptr->val10 = 0;
    }
}
}   // namespace f4m_1410a7d50
