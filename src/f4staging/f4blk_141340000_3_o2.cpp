// src/f4staging/f4blk_141340000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141343680
namespace f4m_141343680 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_141b10830(uint32_t& crc, const void* key, uint32_t seed);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct TrackedObject {
    void FUN_141cf38f0();
};

struct TrackedEntry {
    const void* key;
    TrackedObject* value;
    TrackedEntry* next;
};

struct TrackedTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    TrackedEntry* sentinel;
    void* unk18;
    TrackedEntry* entries;

    bool Find(const void* key, TrackedObject*& value)
    {
        uint32_t crc;
        FUN_141b10830(crc, key, 0);
        TrackedEntry* found = 0;
        if (entries) {
            TrackedEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            value = found->value;
        return ok;
    }
};

struct SpinLockScope {
    BSSpinLock* lock;
};

struct TrackedObjectMap {
    void* unk00;
    BSSpinLock lock;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    TrackedTable table;

    void FUN_141343680(const void* key);
};

void TrackedObjectMap::FUN_141343680(const void* key)
{
    SpinLockScope scope = { &lock };
    FUN_1400244d0(scope.lock, 0);
    TrackedObject* object;
    if (table.Find(key, object)) {
        if (object) {
            object->FUN_141cf38f0();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(object, false);
        }
        uint32_t crc;
        FUN_141b10830(crc, key, 0);
        if (table.entries) {
            TrackedEntry* entry = &table.entries[crc & (table.capacity - 1)];
            if (entry->next) {
                TrackedEntry* previous = 0;
                bool removed = false;
                do {
                    if (entry->key == key) {
                        TrackedEntry* next = entry->next;
                        if (next == table.sentinel) {
                            if (previous)
                                previous->next = table.sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(TrackedEntry), next, sizeof(TrackedEntry));
                            next->next = 0;
                        }
                        ++table.free;
                        removed = true;
                    } else {
                        previous = entry;
                        entry = entry->next;
                    }
                } while (!removed && entry != table.sentinel);
            }
        }
    }
    if (scope.lock) {
        uint32_t count = scope.lock->lockCount;
        if (count - 1 == 0) {
            scope.lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&scope.lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&scope.lock->lockCount);
        }
    }
}
}   // namespace f4m_141343680

// @f4 0x141343a10
namespace f4m_141343a10 {
struct BSLog;
struct ScrapHeap {
  void FUN_141b14580(void *);
};
struct MemoryManager {
  void FUN_141b0f450(int *);
  ScrapHeap *FUN_141b0e470();
};
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void FUN_1400244d0(BSSpinLock *, const char *);

struct ProfileLock {
  BSSpinLock *lock;
  ProfileLock(BSSpinLock &value) : lock(&value) { FUN_1400244d0(lock, 0); }
  void release() {
    if (lock) {
      long count = lock->lockCount;
      long remaining = count - 1;
      if (!remaining) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount,
                                    remaining, count);
      } else {
        _InterlockedDecrement((long*)&lock->lockCount);
      }
    }
  }
};
template <class Key> struct LogMap {
  struct Entry {
    Key key;
    BSLog *log;
    Entry *next;
  };
  struct Iterator {
    enum Position { First, End };
    Entry *current;
    Entry *limit;
    bool atOccupiedOrEnd() const { return current >= limit || current->next; }
    void skip() {
      while (!atOccupiedOrEnd())
        ++current;
    }
    Iterator(const LogMap &map, Position position) : current(0), limit(0) {
      if (position == First) {
        if (map.entries) {
          limit = map.entries + map.capacity;
          current = map.entries;
          skip();
        }
      } else {
        current = map.entries ? map.entries + map.capacity : 0;
        limit = current;
      }
    }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    const Entry &operator*() const { return *current; }
    Iterator &operator++() {
      do {
        ++current;
      } while (current < limit && !current->next);
      return *this;
    }
  };
  unsigned long long allocatorState;
  unsigned state, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Iterator begin() const { return Iterator(*this, Iterator::First); }
  Iterator end() const { return Iterator(*this, Iterator::End); }
};
struct Profiler;
struct ProfileEvent {
  char *&buffer;
  const char *&message;
  Profiler *profiler;
  void FUN_141344b90(BSLog *);
};
struct Profiler {
  void *methods;
  BSSpinLock dataLock;
  BSLog *globalProfilingLog;
  LogMap<unsigned> watchedStacks;
  LogMap<const char *> watchedScripts;
  LogMap<size_t> watchedObjects;
  void FUN_141343a10(bool paused);
};

void Profiler::FUN_141343a10(bool paused) {
  char *buffer = 0;
  const char *message = paused ? "VM_PAUSE" : "VM_RESUME";
  ProfileEvent event = {buffer, message, this};
  ProfileLock guard(dataLock);
  if (globalProfilingLog)
    event.FUN_141344b90(globalProfilingLog);
  for (const auto &entry : watchedStacks) {
    if (entry.log)
      event.FUN_141344b90(entry.log);
  }
  for (const auto &entry : watchedScripts) {
    if (entry.log)
      event.FUN_141344b90(entry.log);
  }
  for (const auto &entry : watchedObjects) {
    if (entry.log)
      event.FUN_141344b90(entry.log);
  }
  guard.release();
  if (buffer) {
    if (DAT_1438cce00 != 2)
      DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    DAT_1438cc980.FUN_141b0e470()->FUN_141b14580(buffer);
  }
}
}   // namespace f4m_141343a10

// @f4 0x141343db0
namespace f4m_141343db0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub_1343db0 {
    uint64_t raw;
    uint64_t c;
    Sub_1343db0() : raw(0) {
        *reinterpret_cast<uint32_t*>(&raw) = 0;
        c = 0;
    }
};

struct Pack_1343db0 {
    void* vtbl;
    Sub_1343db0 sub;
    uint64_t s1;
    uint64_t s2;
    uint64_t s3;
};

struct Obj_1343db0 {
    uint8_t unk00[8];
    BSSpinLock lock;
};

extern uint8_t DAT_142d90d20;
extern "C" void __fastcall FUN_1426f0fb0(void* dst, void* arg4);
extern "C" void __fastcall FUN_141b41d70(uint64_t* dst, void* src);
extern "C" uint8_t __fastcall FUN_141344270(Obj_1343db0* self, Pack_1343db0* pack);
extern "C" void __fastcall FUN_1413427d0(Obj_1343db0* self, uint32_t a2);
extern "C" void __fastcall FUN_141344490(Obj_1343db0* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343db0* pack);
extern "C" void __fastcall FUN_141b41e60(uint64_t* s);
extern "C" void __fastcall FUN_1426f0960(void* p);

void __fastcall target_141343db0(Obj_1343db0* self, uint32_t a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7) {
    Pack_1343db0 pack;
    pack.vtbl = &DAT_142d90d20;
    FUN_1426f0fb0(&pack.sub, a4);
    FUN_141b41d70(&pack.s1, a5);
    FUN_141b41d70(&pack.s2, a6);
    FUN_141b41d70(&pack.s3, a7);
    {
        LockGuard guard(&self->lock);
        if (a3 == 0 && FUN_141344270(self, &pack)) {
            FUN_1413427d0(self, a2);
        }
        FUN_141344490(self, "PUSH", a2, a3, &pack);
    }
    FUN_141b41e60(&pack.s3);
    FUN_141b41e60(&pack.s2);
    FUN_141b41e60(&pack.s1);
    FUN_1426f0960(&pack.sub);
}
}   // namespace f4m_141343db0

// @f4 0x141343ef0
namespace f4m_141343ef0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub_1343ef0 {
    uint64_t raw;
    uint64_t c;
    Sub_1343ef0() : raw(0) {
        *reinterpret_cast<uint32_t*>(&raw) = 0;
        c = 0;
    }
};

struct Pack_1343ef0 {
    void* vtbl;
    Sub_1343ef0 sub;
    uint64_t s1;
    uint64_t s2;
    uint64_t s3;
};

struct Obj_1343ef0 {
    uint8_t unk00[8];
    BSSpinLock lock;
};

extern uint8_t DAT_142d90d20;
extern "C" void __fastcall FUN_1426f0fb0(void* dst, void* arg4);
extern "C" void __fastcall FUN_141b41d70(uint64_t* dst, void* src);
extern "C" void __fastcall FUN_141344490(Obj_1343ef0* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343ef0* pack);
extern "C" void __fastcall FUN_141b41e60(uint64_t* s);
extern "C" void __fastcall FUN_1426f0960(void* p);

void __fastcall target_141343ef0(Obj_1343ef0* self, uint32_t a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7) {
    Pack_1343ef0 pack;
    pack.vtbl = &DAT_142d90d20;
    FUN_1426f0fb0(&pack.sub, a4);
    FUN_141b41d70(&pack.s1, a5);
    FUN_141b41d70(&pack.s2, a6);
    FUN_141b41d70(&pack.s3, a7);
    {
        LockGuard guard(&self->lock);
        FUN_141344490(self, "QUEUE_POP", a2, a3, &pack);
    }
    FUN_141b41e60(&pack.s3);
    FUN_141b41e60(&pack.s2);
    FUN_141b41e60(&pack.s1);
    FUN_1426f0960(&pack.sub);
}
}   // namespace f4m_141343ef0
