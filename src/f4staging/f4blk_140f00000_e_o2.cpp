// src/f4staging/f4blk_140f00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <utility>

// @f4 0x140f0e2a0
namespace f4m_140f0e2a0 {
extern uint32_t DAT_1438cce04;

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140f0e2a0
{
    explicit BSAutoLock_140f0e2a0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140f0e2a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Query_140f0e2a0
{
    uint32_t id;
    uint32_t tag;
    void* pad08;
    void* result;
};

struct Table_140f0e2a0
{
    char storage[0x18];
};

struct Registry_140f0e2a0
{
    char pad00[0xf8];
    Table_140f0e2a0 secondary;      // 0xf8
    BSSpinLock secondaryLock;       // 0x110
    Table_140f0e2a0 primary;        // 0x118
    BSSpinLock primaryLock;         // 0x130

    void* FUN_140f0e2a0(uint32_t id) throw();
};

void FUN_140f160e0(Table_140f0e2a0* table, Query_140f0e2a0* query) throw();
void FUN_140f16020(Table_140f0e2a0* table, Query_140f0e2a0* query) throw();

void* Registry_140f0e2a0::FUN_140f0e2a0(uint32_t id) throw()
{
    Query_140f0e2a0 query;
    query.id = id;
    query.tag = DAT_1438cce04;
    query.pad08 = 0;
    query.result = 0;
    {
        BSAutoLock_140f0e2a0 guard(&primaryLock);
        FUN_140f160e0(&primary, &query);
    }
    if (!query.result)
    {
        query.result = 0;
        BSAutoLock_140f0e2a0 guard(&secondaryLock);
        FUN_140f16020(&secondary, &query);
    }
    return query.result;
}
}   // namespace f4m_140f0e2a0

// @f4 0x140f0e380
namespace f4m_140f0e380 {
extern void FUN_1400244d0(BSSpinLock *, const char *);
struct LockGuard {
  BSSpinLock *lock;
  explicit LockGuard(BSSpinLock &target) : lock(&target) {
    FUN_1400244d0(lock, 0);
  }
  LockGuard &operator=(LockGuard &&rhs) {
    if (rhs.lock != lock) {
      std::swap(lock, rhs.lock);
    }
    return *this;
  }
  void unlock() {
    if (lock) {
      long count = lock->lockCount;
      long remaining = count - 1;
      if (remaining == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&lock->lockCount, remaining, count);
      } else {
        _InterlockedDecrement((long *)&lock->lockCount);
      }
    }
  }
};

struct BSTempEffect;
struct EffectMethods {
  void (*destruct)(BSTempEffect *);
  void (*deleteThis)(BSTempEffect *);
  void (*objectMethods[40])();
  void (*detach)(BSTempEffect *);
};
struct BSTempEffect {
  EffectMethods *methods;
  long refCount;
};
struct EffectPointer {
  BSTempEffect *object;
  void release() {
    BSTempEffect *p = object;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->methods->deleteThis(p);
  }
};
struct TempEffectArray {
  struct Iterator {
    EffectPointer *cursor;
    Iterator() : cursor(0) {}
    Iterator(EffectPointer *p) : cursor(p) {}
    Iterator &operator=(EffectPointer *p) {
      cursor = p;
      return *this;
    }
    EffectPointer &operator*() const { return *cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  BSTArrayHeapAllocator allocator;
  BSTArrayBase storage;
  EffectPointer *data() const {
    return static_cast<EffectPointer *>(allocator.data);
  }
  bool empty() const { return !storage.size; }
  void end(Iterator &out) const { out = empty() ? 0 : data() + storage.size; }
  void clearStorage() {
    EffectPointer *first = data();
    if (first) {
      unsigned count = storage.size;
      if (count) {
        size_t left = count;
        do {
          first->release();
          ++first;
        } while (--left);
      }
      allocator.Deallocate();
      storage.size = 0;
    }
  }
  Iterator begin() const { return empty() ? 0 : data(); }
};
struct ProcessLists {
  void FUN_140f0e380(bool immediate);
  char state[0xf8];
  TempEffectArray globalTempEffects;
  BSSpinLock globalEffectsLock;
  TempEffectArray magicEffects;
  BSSpinLock magicEffectsLock;
  TempEffectArray interfaceEffects;
  BSSpinLock interfaceEffectsLock;
};
struct EffectManager;
extern EffectManager *DAT_145ac64f0;
extern void FUN_140d5d630(EffectManager *, BSTempEffect *);
extern void FUN_140d5d000(EffectManager *, bool);
void ProcessLists::FUN_140f0e380(bool immediate) {
  LockGuard guard(globalEffectsLock);
  {
    auto &&it = globalTempEffects.begin();
    TempEffectArray::Iterator last;
    globalTempEffects.end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = (*it).object;
      if (effect) {
        if (immediate)
          effect->methods->detach(effect);
        else
          FUN_140d5d630(DAT_145ac64f0, effect);
      }
    }
    globalTempEffects.clearStorage();
  }
  {
    LockGuard next(magicEffectsLock);
    guard = std::move(next);
    next.unlock();
  }
  {
    auto &&it = magicEffects.begin();
    TempEffectArray::Iterator last;
    magicEffects.end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = (*it).object;
      if (effect) {
        if (immediate)
          effect->methods->detach(effect);
        else
          FUN_140d5d630(DAT_145ac64f0, effect);
      }
    }
    magicEffects.clearStorage();
  }
  FUN_140d5d000(DAT_145ac64f0, true);
  guard.unlock();
}
}   // namespace f4m_140f0e380

// @f4 0x140f0e5d0
namespace f4m_140f0e5d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Mgr_140f0e5d0 {
    uint8_t unk00[0xf8];
    uint8_t sub_f8[0x18];
    BSSpinLock lock;
};

extern "C" {
extern Mgr_140f0e5d0* DAT_1458cee98;
void FUN_140f16360(void* sub, void** arg);
}

void FUN_140f0e5d0(void* arg) {
    Mgr_140f0e5d0* mgr = DAT_1458cee98;
    void* local = arg;
    LockGuard guard(&mgr->lock);
    FUN_140f16360(mgr->sub_f8, &local);
}
}   // namespace f4m_140f0e5d0

// @f4 0x140f0e650
namespace f4m_140f0e650 {
// Does nothing (an empty override or callback).
void FUN_140f0e650()
{
}
}   // namespace f4m_140f0e650
