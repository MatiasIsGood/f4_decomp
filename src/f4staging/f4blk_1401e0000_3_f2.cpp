// src/f4staging/f4blk_1401e0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x1401e33b0
namespace f4m_1401e33b0 {
struct Rag { unsigned char kind; char pad[7]; void* data; float a, b, c; };
unsigned char FUN_1401e33b0(const Rag* self, const Rag* other) {

    if (!other) return 1;
    unsigned char k = self->kind;
    if (k != other->kind) return 1;
    if (self->a != other->a || self->b != other->b || self->c != other->c) return 1;
    if (k && memcmp(self->data, other->data, (size_t)k * 0x1c) != 0) return 1;
    return 0;
}
}   // namespace f4m_1401e33b0

// @f4 0x1401e3550
namespace f4m_1401e3550 {
struct NiPoint3 {
  float x, y, z;
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  __forceinline bool equals(const NiPoint4 &rhs) const {
    int mask =
        _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    enum { allTrue = 0x80, allFalse = 0x20 };
    unsigned result = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (result & allTrue) != 0;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  __forceinline bool operator==(const NiMatrix3 &other) const {
    return row[0].equals(other.row[0]) && row[1].equals(other.row[1]) &&
           row[2].equals(other.row[2]);
  }
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
class NiNode;
class NiAVObject {
public:
  struct Methods {
    void *inherited[4];
    NiNode *(*AsNode)(NiAVObject *);
  } *methods;
  char objectState[0x28];
  NiMatrix3 m_kLocalRotate;
  NiPoint3 m_kLocalTranslate;
};
static inline NiNode *AsNode(NiAVObject *o) throw();
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData() throw()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class bhkNPCollisionObject;
class hknpBSWorld;
struct HandleRefObject {
  virtual ~HandleRefObject();
  long refCount;
};
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long refCount;
};
struct ManagerPtr;
class IAnimationGraphManagerHolder;
class IAnimationGraphManagerHolder;
struct ManagerPtr {
  BSAnimationGraphManager *ptr;
  ManagerPtr() throw() : ptr(0) {}
  ManagerPtr(IAnimationGraphManagerHolder &h, bool &found) throw();
  static void Destroy(BSAnimationGraphManager *p) throw() { delete p; }
  ~ManagerPtr() throw() {
    BSAnimationGraphManager *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      Destroy(p);
  }
};
class IAnimationGraphManagerHolder {
public:
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual bool GetAnimationGraphManager(ManagerPtr &arManager);
  bool HasAnimationGraphManager() const throw();
  bool GetManager(ManagerPtr &m) throw() { return GetAnimationGraphManager(m); }
};
inline ManagerPtr::ManagerPtr(IAnimationGraphManagerHolder &h, bool &found) throw() : ptr(0) { found = h.GetAnimationGraphManager(*this); }
class TESObjectREFR {
public:
  virtual NiAVObject *Get3D() const throw();
  char formState[0x12];
  unsigned char cFormType;
  char refState[0x48 - 0x1b];
  IAnimationGraphManagerHolder animationHolder;
  char refData[0xd0 - 0x50];
  NiPoint3 location;
  TESObjectREFR *AsActor() throw() {
    return cFormType == 0x41 ? this : 0;
  }
};
struct RagdollFlag {
  bool value;
};
static inline NiNode *AsNode(NiAVObject *o) throw() { return o->methods->AsNode(o); }
static inline NiAVObject *Get3DOf(TESObjectREFR *r) throw() { return r->TESObjectREFR::Get3D(); }
class RagDollBone;
class RagDollData {
  unsigned char iBoneCount;
  RagDollBone *pBoneArray;
  NiPoint3 Bip01Rot;
public:
  bool UpdateReferenceFromData(TESObjectREFR *apRef);
};

extern bhkNPCollisionObject *FUN_141d8ce70(NiAVObject *apObject) throw();
extern hknpBSWorld *FUN_141d7f860(const bhkNPCollisionObject *self) throw();
extern void FUN_141d6d890(const hknpBSWorld *self) throw();
extern void FUN_141d6d8b0(const hknpBSWorld *self) throw();
extern void FUN_141d6d8f0(const hknpBSWorld *self) throw();
extern void FUN_1401e3f50(RagDollData *self, TESObjectREFR *apRef) throw();
extern bool FUN_1401e3cd0(RagDollData *self, NiNode *apNode,
                          unsigned &aiBoneIndex) throw();
extern NiMatrix3 &FUN_140408790(const TESObjectREFR *self, NiMatrix3 &arRot) throw();
extern void FUN_141d81150(NiAVObject *apObject, bool) throw();
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData) throw();
extern bool FUN_141d70e90(NiAVObject *apObject, int aeType, bool abRecurse,
                          bool abForce, bool abAllowActivate) throw();
extern void FUN_1401e4680(BSAnimationGraphManager *self, RagdollFlag &arFunctor) throw();
extern void FUN_1401e4550(BSAnimationGraphManager *self, RagdollFlag &arFunctor) throw();
extern void FUN_1401e4420(BSAnimationGraphManager *self, RagdollFlag &arFunctor) throw();
extern void FUN_1401e47b0(NiAVObject *self, const RagdollFlag &arFlag) throw();
extern __declspec(thread) bool DAT_146a8d539;

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(hknpBSWorld *w) throw() : world(w), mode(Write) {
    if (!DAT_146a8d539) {
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

// src: PC_PDB_2019 0x1401e3550
bool RagDollData::UpdateReferenceFromData(TESObjectREFR *apRef) {
  unsigned ibone = 0;
  bool bUpdated = true;
  if (apRef && Get3DOf(apRef) && iBoneCount) {
    NiAVObject *object = Get3DOf(apRef);
    NiNode *node = object ? AsNode(object) : 0;
    bhkNPCollisionObject *collision = FUN_141d8ce70(object);
    hknpBSWorld *world = collision ? FUN_141d7f860(collision) : 0;
    WorldLock lock(world);
    if (apRef->AsActor())
      FUN_1401e3f50(this, apRef);
    bUpdated = FUN_1401e3cd0(this, node, ibone);
    NiMatrix3 rot;
    FUN_140408790(apRef, rot);
    if (object) {
      if (!(object->m_kLocalTranslate == apRef->location &&
            object->m_kLocalRotate == rot)) {
        object->m_kLocalTranslate = apRef->location;
        object->m_kLocalRotate = rot;
        FUN_141d81150(object, true);
        NiUpdateData UpdateData;
        FUN_141ba3be0(object, UpdateData);
      }
    }
    if (!bUpdated)
      FUN_141d70e90((NiAVObject *)node, 1, true, false, true);
    if (apRef->animationHolder.HasAnimationGraphManager()) {
      RagdollFlag syncTransfFunc = {false};
      {
        bool found;
        ManagerPtr spManager(apRef->animationHolder, found);
        if (found)
          FUN_1401e4680(spManager.ptr, syncTransfFunc);
      }
      RagdollFlag initRagdollFunc = {false};
      {
        bool found;
        ManagerPtr spManager(apRef->animationHolder, found);
        if (found)
          FUN_1401e4550(spManager.ptr, initRagdollFunc);
      }
      RagdollFlag hasRagdollFunc = {false};
      {
        bool found;
        ManagerPtr spManager(apRef->animationHolder, found);
        if (found)
          FUN_1401e4420(spManager.ptr, hasRagdollFunc);
      }
      if (hasRagdollFunc.value) {
        FUN_1401e47b0(Get3DOf(apRef), RagdollFlag());
      }
    }
  }
  return ibone == iBoneCount && bUpdated;
}
}   // namespace f4m_1401e3550

// @f4 0x1401e3f50
namespace f4m_1401e3f50 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct NiMatrix3 {
    float data[3][3];
};

struct RagDollBone;

class TESObjectREFR;

typedef TESObjectREFR* (*TESObjectREFRVirtFunc)(TESObjectREFR*);

struct TESObjectREFRVtbl {
    void* pad00[0x460 / 8];
    TESObjectREFRVirtFunc GetContainer;
};

class TESObjectREFR {
public:
    TESObjectREFRVtbl* vtbl;
};

void FUN_1401e4070(TESObjectREFR* node, NiMatrix3* rot);
void FUN_141b90da0(NiMatrix3* rot, float x, float y, float z);

class RagDollData {
public:
    uint8_t iBoneCount;
    uint8_t pad01[7];
    RagDollBone* pBoneArray;
    NiPoint3 Bip01Rot;

    // src: PC_PDB_2019 0x1401e3f50
    void UpdateBip01NodeFromRagdollData(TESObjectREFR* apRef);
};

void RagDollData::UpdateBip01NodeFromRagdollData(TESObjectREFR* apRef)
{
    TESObjectREFR* node = nullptr;
    if (apRef) {
        TESObjectREFR* checked = *(uint8_t*)((uint8_t*)apRef + 0x1A) == 0x41 ? apRef : nullptr;
        if (checked) {
            node = apRef->vtbl->GetContainer(apRef);
        }
    }

    if (Bip01Rot.x == DAT_145c08da0 && Bip01Rot.y == DAT_145c08da4 &&
        Bip01Rot.z == DAT_145c08da8) {
        return;
    }

    if (node) {
        NiMatrix3 rot;
        FUN_141b90da0(&rot, Bip01Rot.x, Bip01Rot.y, Bip01Rot.z);
        FUN_1401e4070(node, &rot);
    }
}
}   // namespace f4m_1401e3f50
