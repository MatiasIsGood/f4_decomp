// src/f4staging/f4blk_141280000_c_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x14128c410
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128c410 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" long _InterlockedDecrement(long volatile *value);
extern "C" long _InterlockedIncrement(long volatile *value);


class NiBound {
public:
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &o) {
    float r = o.radius;
    center = o.center;
    radius = r;
    return *this;
  }
};

class NiUpdateData {
public:
  NiUpdateData() : time(0.0f), a0(0), a1(0), a2(0), a3(0), flags(0) {}
  float time;
  unsigned int pad;
  unsigned int a0, a1, a2, a3;
  unsigned int flags;
};

struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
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
  void Update(NiUpdateData &arData);
  long refCount;
  char pad0C[0x30 - 0x0c];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  char pad70[0xb0 - 0x70];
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

class NiCamera;

class Renderer {
public:
  char pad00[0x1b0];
  NiCamera *camera;
};

class BSFixedString {
public:
  const char *data;
};

struct LoadedInventoryModel {
  void *spItemBase;
  void *pModelObj;
  NiAVObject *spModel;
  float minX, minZ, maxX, maxZ;
  char pad[0xa0 - 0x28];
};

extern NiPoint3 DAT_145c08da0;   // the zero vector NiBound starts from (no name in the map)
extern float DAT_14377d700;


struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry DAT_143808004;
extern void FUN_141293590(void *table);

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

namespace nsInventory3DManager {
// src: PC_PDB_2019 0x14128e9b0 (same unit; the target's load order needs this body visible, see notes.md)
// @f4-second-body 0x14128e9b0
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound) {
  if (!apObject)
    return;
  if (apObject->IsNode()) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.sentinel = &DAT_143808004;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.allocator = MemoryManager::Instance().GetThreadScrapHeap();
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
      apObject->Update(data);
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
      apObject->Update(data);
    } else {
      arBound = apObject->bound;
    }
  } else {
    arBound = apObject->bound;
  }
}
}

extern Renderer *FUN_140ae5ca0(const BSFixedString &astrName);

// The four lambdas passed to BinarySearch<lambda> (testPt, model and pcamera captured by reference); the
// instantiations bind by address only, so the closures are plain structs here.
struct Lam1 {
  Lam1(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), model(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *model; NiCamera **cam;
};
struct Lam2 {
  Lam2(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), model(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *model; NiCamera **cam;
};
struct Lam3 {
  Lam3(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), model(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *model; NiCamera **cam;
};
struct Lam4 {
  Lam4(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), model(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *model; NiCamera **cam;
};
extern float FUN_1412908f0(float a, float b, float c, const Lam1 &f);
extern float FUN_141290790(float a, float b, float c, const Lam2 &f);
extern float FUN_141290bb0(float a, float b, float c, const Lam3 &f);
extern float FUN_141290a50(float a, float b, float c, const Lam4 &f);

class Inventory3DManager {
public:
  void CenterOnBoundCenter();

  char pad00[0x10];
  bool bUseBoundForScale : 1;
  bool bStartedZoomThisFrame : 1;
  bool bUseStoredModelPosition : 1;
  bool bRotating : 1;
  bool bModelPositionInScreenCoords : 1;
  bool bCenterOnBoundCenter : 1;
  char pad14[0x30 - 0x14];
  BSTArrayHeapAllocator loadedAlloc;
  BSTArrayBase loadedBase;
  char pad44[0x48 - 0x44];
  NiPoint3 InitialPosition;
  char pad54[0x60 - 0x54];
  NiMatrix3 InitialRotation;
  char pad90[0xc0 - 0x90];
  BSFixedString str3DRendererName;
  char padc8[0x130 - 0xc8];
  float MaxZoomModifier;
};

// src: PC_PDB_2019 0x14128c410
void Inventory3DManager::CenterOnBoundCenter() {
  if (!bCenterOnBoundCenter)
    return;
  LoadedInventoryModel *models = static_cast<LoadedInventoryModel *>(loadedAlloc.data);
  NiAVObject *pModel = models[loadedBase.size - 1].spModel;
  if (pModel)
    _InterlockedIncrement(&pModel->refCount);
  NiUpdateData updateData;
  NiBound bound;
  bound.center = DAT_145c08da0;
  bound.radius = 0.0f;
  nsInventory3DManager::CalcWorldBound(pModel, bound);
  NiPoint3 kPos = pModel->translate;
  kPos.x = -(bound.center.x - kPos.x);
  pModel->translate = kPos;
  pModel->Update(updateData);
  if (!bUseStoredModelPosition) {
    InitialPosition = pModel->translate;
    InitialRotation = pModel->rotate;
  }
  LoadedInventoryModel &model = static_cast<LoadedInventoryModel *>(loadedAlloc.data)[loadedBase.size - 1];
  NiPoint3 testPt = model.spModel->translate + NiPoint3(0.0f, DAT_14377d700 * MaxZoomModifier, 0.0f);
  NiCamera *pcamera = FUN_140ae5ca0(str3DRendererName)->camera;
  model.maxX = FUN_1412908f0(0.0f, 2048.0f, 1.0f, Lam1(&testPt, &model, &pcamera)) + testPt.x;
  model.minX = FUN_141290790(-2048.0f, 0.0f, 1.0f, Lam2(&testPt, &model, &pcamera)) + testPt.x;
  model.maxZ = FUN_141290bb0(0.0f, 2048.0f, 1.0f, Lam3(&testPt, &model, &pcamera)) + testPt.z;
  model.minZ = FUN_141290a50(-2048.0f, 0.0f, 1.0f, Lam4(&testPt, &model, &pcamera)) + testPt.z;
  if (pModel) {
    unsigned int n = _InterlockedDecrement(&pModel->refCount);
    if (n == 0)
      pModel->DeleteThis();
  }
}
}   // namespace f4m_14128c410
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
