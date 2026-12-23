// src/f4staging/f4blk_1426f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426fea70
namespace f4m_1426fea70 {
extern "C" long _InterlockedIncrement(long volatile *);
extern "C" long _InterlockedDecrement(long volatile *);

extern __declspec(thread) int DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager *, uint32_t *) throw();
extern void *FUN_140cf8d40(void *, unsigned) throw();

class MemoryManager {
public:
  static MemoryManager &Instance() throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
  }
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  BSFixedString &operator=(const BSFixedString &) throw();
};

namespace BSScript {
class BoundScript {
public:
  enum DiffType { Unchanged, Modified, Inherited, Added };
  class SimpleValue {
  public:
    unsigned eType : 16;
    unsigned eDiffType : 16;
    __int64 data[2];
    __forceinline SimpleValue() throw() : eType(0), eDiffType(1) {
      data[1] = 0;
      data[0] = 0;
    }
    SimpleValue(const SimpleValue &arOther) throw();
    __forceinline SimpleValue &operator=(const SimpleValue &rhs) throw() {
      if (&rhs != this) {
        DestructValue();
        new (this) SimpleValue(rhs);
      }
      return *this;
    }

  private:
    void DestructValue() throw();
  };
  struct PropertySetting {
    BSFixedString name;
    SimpleValue value;
  };
  volatile long refCount;
  BSFixedString sType;
  DiffType eDiffType : 3;
  unsigned uiPropertyCount : 29;

  __forceinline BoundScript(const BSFixedString &asType, DiffType aeDiff,
                            unsigned count) throw()
      : refCount(0), sType(asType), eDiffType(aeDiff), uiPropertyCount(count) {
    for (unsigned i = 0; i < uiPropertyCount; ++i)
      new (&properties()[i]) PropertySetting();
  }
  __forceinline PropertySetting *properties() throw() {
    return reinterpret_cast<PropertySetting *>(this + 1);
  }
  static void Create(struct BoundScriptPtr &arOutResult,
                     const BSFixedString &asType, DiffType aeDiffType,
                     const struct ScrapMap &arMap) throw();
};

struct BoundScriptPtr {
  BoundScript *p;
};

struct MapEntry {
  BSFixedString key;
  BoundScript::SimpleValue value;
  void *next;
};
struct ScrapMap {
  void *vtable;
  unsigned policy, capacity, freeSlots, freeIndex;
  void *sentinel, *heap;
  MapEntry *entries;
};

static __forceinline bool IsEmpty(const MapEntry *cur, const MapEntry *end) throw() {
  return cur < end && cur->next == 0;
}

struct MemoryContext {
  __forceinline explicit MemoryContext(int c) throw() : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = c;
  }
  __forceinline ~MemoryContext() throw() { DAT_146a8c9c0 = saved; }
  int saved;
};

// src: PC_PDB_2019 0x1426fea70
void BoundScript::Create(BoundScriptPtr &arOutResult, const BSFixedString &asType,
                         DiffType aeDiffType, const ScrapMap &arMap) throw() {
  MemoryContext scope(0x16);
  unsigned count = arMap.capacity - arMap.freeSlots;
  void *mem = MemoryManager::Instance().Allocate(((unsigned __int64)count << 5) + 0x18, 0, false);
  BoundScript *script = mem ? new (mem) BoundScript(asType, aeDiffType, count) : 0;
  BoundScript *old = arOutResult.p;
  if (script != old) {
    if (script)
      _InterlockedIncrement(&script->refCount);
    arOutResult.p = script;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
      FUN_140cf8d40(old, 1);
  }
  MapEntry *it = 0, *last = 0;
  if (arMap.entries) {
    it = arMap.entries;
    last = it + arMap.capacity;
    while (IsEmpty(it, last))
      ++it;
  }
  MapEntry *end = arMap.entries ? arMap.entries + arMap.capacity : 0;
  unsigned idx = 0;
  while (it != end) {
    PropertySetting &dst = *reinterpret_cast<PropertySetting *>(
        reinterpret_cast<char *>(arOutResult.p) + (((unsigned __int64)idx++ << 5) + 0x18));
    SimpleValue &value = dst.value;
    if (it) {
      dst.name = it->key;
      value = it->value;
    }
    do {
      ++it;
    } while (it < last && !it->next);
  }
}
}
}   // namespace f4m_1426fea70
