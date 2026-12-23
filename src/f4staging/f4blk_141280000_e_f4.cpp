// src/f4staging/f4blk_141280000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14128e9b0
namespace f4m_14128e9b0 {
class NiNode;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
};
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &o) {
    float r = o.radius;
    center = o.center;
    radius = r;
    return *this;
  }
};
class NiAVObject {
public:
  virtual void a0();
  virtual void a1();
  virtual void a2();
  virtual void a3();
  virtual NiNode *IsNode();
  virtual void a5();
  virtual void a6();
  virtual void a7();
  virtual void a8();
  virtual void a9();
  virtual void a10();
  virtual void a11();
  virtual void a12();
  virtual void a13();
  virtual void a14();
  virtual void a15();
  virtual void a16();
  virtual void a17();
  virtual void a18();
  virtual void a19();
  virtual void a20();
  virtual void a21();
  virtual void a22();
  virtual void a23();
  virtual void a24();
  virtual void a25();
  virtual void a26();
  virtual void a27();
  virtual void a28();
  virtual void a29();
  virtual void a30();
  virtual void a31();
  virtual void a32();
  virtual void a33();
  virtual void a34();
  virtual void a35();
  virtual void a36();
  virtual void a37();
  virtual void a38();
  virtual void a39();
  virtual void a40();
  virtual void a41();
  virtual void a42();
  virtual void a43();
  virtual void a44();
  virtual void a45();
  virtual void a46();
  virtual void a47();
  virtual void a48();
  virtual void a49();
  virtual void a50();
  virtual void UpdateWorldBound();

  char pad08[0xa8];
  NiBound bound;
};
class NiNode : public NiAVObject {
public:
  virtual void n52();
  virtual void n53();
  virtual void n54();
  virtual void n55();
  virtual void n56();
  virtual void n57();
  virtual void AttachChild(NiAVObject *child, bool first);
  virtual void n59();
  virtual void n60();
  virtual void DetachChild(NiAVObject *child);
};

struct NiUpdateData {
  float time;
  void *a;
  void *b;
  unsigned flags;
  NiUpdateData() : time(0), a(0), b(0), flags(0) {}
};

class ScrapHeap;
class MemoryManager {
public:
  static void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry DAT_143808004;
extern void FUN_141293590(void *table);
void ProcessForwardableRequest(void *, void *);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { FUN_141293590(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};
extern void FUN_141292800(NiAVObject *apObject, Closure &arFunc);

// src: PC_PDB_2019 0x14128e9b0
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound) {
  if (!apObject)
    return;
  if (apObject->IsNode()) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.sentinel = &DAT_143808004;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    Closure fn = {objsToIgnore};
    FUN_141292800(apObject, fn);
    ScatterBase &t = objsToIgnore.table;
    if (t.capacity != t.freeList) {
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->DetachChild(iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
      NiUpdateData data;
      ProcessForwardableRequest(apObject, &data);
      apObject->UpdateWorldBound();
      arBound = apObject->bound;
      Entry *first2 = 0, *bound2 = 0;
      if (t.entries) {
        bound2 = t.entries + t.capacity;
        first2 = Seek(t.entries, bound2);
      }
      Cursor iter2;
      iter2.p = first2;
      iter2.limit = bound2;
      Entry *limit2 = iter2.limit;
      Entry *end2 = t.entries ? t.entries + t.capacity : 0;
      for (; iter2.p != end2;) {
        iter2.p->value->AttachChild(iter2.p->key, true);
        do {
          ++iter2.p;
        } while (IsEmpty(iter2.p, limit2));
      }
      ProcessForwardableRequest(apObject, &data);
    } else {
      arBound = apObject->bound;
    }
  } else {
    arBound = apObject->bound;
  }
}
}
}   // namespace f4m_14128e9b0
