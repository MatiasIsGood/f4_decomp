// src/f4staging/f4blk_142730000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x142734060
namespace f4m_142734060 {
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

struct Obj_142734060 {
    uint8_t unk00[0xbdf8];
    BSSpinLock lock;
};

extern "C" bool FUN_142743340(Obj_142734060* self, void* a, void* b, uint8_t c, uint8_t e, void* d);

bool FUN_142734060(Obj_142734060* self, void* a, void* b, uint8_t c, void* d, uint8_t e) {
    LockGuard guard(&self->lock);
    return FUN_142743340(self, a, b, c, e, d);
}
}   // namespace f4m_142734060

// @f4 0x142734530
namespace f4m_142734530 {
typedef unsigned __int64 u64;

extern void FUN_141b10830(unsigned &, u64, unsigned) throw();
namespace BSScript {
namespace Internal {
class VirtualMachine;
}
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo() throw();
  volatile long refCount;
  char typeData[0x34];
  unsigned eLinkedValid : 2;
  unsigned bConst : 1;
  void Release() throw() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }
  bool IsConst() const { return bConst != 0; }
};
class Object {
public:
  void IncRef() throw();

private:
  unsigned header;
  ObjectTypeInfo *pType;
  void *sCurrentState;
  u64 pLockStructure;
  void FUN_1426ed400() throw();
  friend class Internal::VirtualMachine;
};
namespace Internal {
struct AttachedScript {
  u64 bits;
};
extern void *FUN_141334e10(void *, Object *) throw();
extern void *FUN_142761180(void *, unsigned) throw();
struct Scripts {
  unsigned count;
  u64 slot;
  AttachedScript *single() { return reinterpret_cast<AttachedScript *>(&slot); }
  AttachedScript *multiple() const {
    return reinterpret_cast<AttachedScript *>(slot);
  }
  Scripts() : count(0) {}
  ~Scripts() throw() {
    if (count == 1)
      FUN_142761180(&slot, 0);
  }
  AttachedScript &operator[](unsigned i) {
    return (count > 1 ? multiple() : single())[i];
  }
  __forceinline void AssignOut(const Scripts &o) throw() {
    if (o.count == 1) {
      if (count == 1) {
        u64 raw = o.slot;
        slot &= ~1ull;
        FUN_141334e10(&slot, reinterpret_cast<Object *>(raw & ~1ull));
        slot = raw;
        count = o.count;
        return;
      }
      Object *p = reinterpret_cast<Object *>(o.slot & ~1ull);
      slot = reinterpret_cast<u64>(p);
      if (p)
        p->IncRef();
    } else if (count == 1) {
      FUN_142761180(&slot, 0);
    }
    slot = o.slot;
    count = o.count;
  }
};
struct Entry {
  u64 key;
  Scripts value;
  Entry *next;
};
struct ScriptMap {

  unsigned tableFlags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline Entry *Find(u64 key) {
    unsigned hash;
    FUN_141b10830(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(u64 key, Scripts &out) throw() {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out.AssignOut(e->value);
    return hit;
  }
};
extern void FUN_1400244d0(BSSpinLock *, const char *) throw();
template <class T> struct ScriptLockPolicy {
  static __forceinline void Lock(T &lock) throw() { FUN_1400244d0(&lock, 0); }
  static void Unlock(T &lock) throw() { lock.Unlock(); }
};
struct HandlePolicy {
  struct Methods {
    void *preceding[6];
    u64 (*EmptyHandle)(HandlePolicy *);
  } *methods;
};
struct ResetQueue {
  unsigned FUN_14274e590(Object *) throw();
};
class VirtualMachine {
public:
  char runtime[0x90 - sizeof(void *)];
  HandlePolicy &rkHandlePolicy;
  char stacks[0xbdf8 - 0x98];
  BSSpinLock kAttachedScriptsLock;
  void *mapPolicy;
  ScriptMap kAttachedScripts;
  char otherCollections[0xbea8 - 0xbe30];
  BSSpinLock kObjectResetLock;
  ResetQueue kObjectsAwaitingReset;
  virtual void ResetAllBoundObjects(u64 auiCObjHandle);
};
// src: PC_PDB_2019 0x142734530
void VirtualMachine::ResetAllBoundObjects(u64 auiCObjHandle) {
  if (auiCObjHandle == rkHandlePolicy.methods->EmptyHandle(&rkHandlePolicy))
    return;
  BSAutoLock<BSSpinLock, ScriptLockPolicy> resetLock(kObjectResetLock);
  BSAutoLock<BSSpinLock, ScriptLockPolicy> scriptsLock(kAttachedScriptsLock);
  Scripts kattached;
  if (kAttachedScripts.Get(auiCObjHandle, kattached)) {
    for (unsigned i = 0; i < kattached.count; ++i) {
      Object *object = reinterpret_cast<Object *>(kattached[i].bits & ~1ull);
      if (object && !(object->pLockStructure & 1)) {
        ObjectTypeInfo *type = object->pType;
        if (type) {
          _InterlockedIncrement(&type->refCount);
          if (!type->IsConst()) {
            object->FUN_1426ed400();
            kObjectsAwaitingReset.FUN_14274e590(object);
          }
          type->Release();
        }
      }
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142734530
