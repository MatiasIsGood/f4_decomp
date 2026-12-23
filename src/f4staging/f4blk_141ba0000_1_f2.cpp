// src/f4staging/f4blk_141ba0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <math.h>
#include <stddef.h>

// @f4 0x141ba1910
namespace f4m_141ba1910 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
struct __declspec(align(16)) NiRow {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiRow &operator=(const NiRow &o) {
    Set(o.x, o.y, o.z, o.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiRow row[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiBound {
  NiPoint3 center;
  float radius;
};
class NiNode;
struct NiRefObject;
struct NiDispatch {
  void *deletingDestructor;
  void (*deleteThis)(NiRefObject *);
  void *objectMethods[43];
  void (*setAppCulled)(NiNode *, bool);
  void *updateMethods[12];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
struct NiRefObject {
  NiDispatch *methods;
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long remaining = _InterlockedDecrement(&references);
    if (remaining == 0)
      methods->deleteThis(this);
    return remaining;
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(T *object) {
    T *previous = ptr;
    if (previous != object) {
      if (object)
        object->IncRefCount();
      ptr = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return ptr; }
};
struct ChildArray {
  void *methods;
  NiNode **data;
  unsigned short capacity, freeIndex, size, growBy;
};
struct NiExtraData;
class NiNode : public NiRefObject {
public:
  void AttachChild(NiNode *child, bool firstAvailable) {
    methods->attachChild(this, child, firstAvailable);
  }
  const char *name;
  void *controller;
  void *extraData;
  NiNode *parent;
  NiTransform local, world;
  NiBound worldBound;
  NiTransform previousWorld;
  void *collisionObject;
  unsigned __int64 flags;
  void *userData;
  float fadeAmount;
  unsigned meshLOD;
  ChildArray children;
  long dirtyState;
  float meshLODFadeAmount;
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
struct MemoryManager {
  void *FUN_141b0efd0(size_t size, unsigned alignment, bool aligned);
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
  }
};
extern BSFixedString DAT_14609a098;
extern NiNode *FUN_141b98920(void *, unsigned);
extern void FUN_141b97810(NiNode *, BSFixedString &&);
extern NiExtraData *FUN_141b97a10(NiNode *, const BSFixedString &);
extern void FUN_141cdd8e0(NiExtraData *, NiNode *);

struct FlattenedBone {
  NiTransform Local, World;
  short iParent, iFirstChild;
  unsigned short uiChildCount;
  short iNextSibling;
  NiPointer<NiNode> spGBNode;
  BSFixedString Name;
  bool bDeferredAttach;
};

struct BSFlattenedBoneTree : NiNode {
  NiNode *GetOrCreateBoneNode(int aiBone, bool &arDefer);
  NiNode *GetBoneNode(int i) const {
    NiNode *node = 0;
    if (i >= 0) {
      const FlattenedBone *bone = &pBoneA[i];
      if (bone->spGBNode != 0)
        node = bone->spGBNode;
    } else
      return const_cast<BSFlattenedBoneTree *>(this);
    return node;
  }
  int iBoneCount;
  int iExpandedBoneCount;
  FlattenedBone *pBoneA;
};

// src: PC_PDB_2019 0x141ba1910
NiNode *BSFlattenedBoneTree::GetOrCreateBoneNode(int aiBone, bool &arDefer) {
  NiNode *pCur = GetBoneNode(aiBone);
  if (!pCur) {
    NiNode *pNode = 0;
    FlattenedBone &rBone = pBoneA[aiBone];
    NiNode *pParent = GetOrCreateBoneNode(rBone.iParent, arDefer);
    void *storage =
        MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(NiNode), 16, true);
    if (storage)
      pNode = FUN_141b98920(storage, 0);
    if (arDefer) {
      rBone.bDeferredAttach = true;
      flags |= 1ULL << 50;
      arDefer = false;
    } else {
      pParent->AttachChild(pNode, true);
    }
    rBone.spGBNode = pNode;
    ++iExpandedBoneCount;
    FUN_141b97810(pNode, static_cast<BSFixedString &&>(rBone.Name));
    pNode->local.rotate = rBone.Local.rotate;
    pNode->local.translate = rBone.Local.translate;
    pNode->local.scale = fabsf(rBone.Local.scale);
    pNode->world = rBone.World;
    if (parent) {
      NiExtraData *pData = FUN_141b97a10(parent, DAT_14609a098);
      if (pData)
        FUN_141cdd8e0(pData, pNode);
    }
    return pNode;
  }
  return pCur;
}
}   // namespace f4m_141ba1910
