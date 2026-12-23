// src/f4staging/f4blk_140690000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x140695000
namespace f4m_140695000 {
extern const __m128 DAT_142c48f50;

static inline void SetRow(NiPoint4 &row, float x, float y, float z, float w) {
  row.v.x = x;
  row.v.y = y;
  row.v.z = z;
  row.v.w = w;
}
static inline void AssignRow(NiPoint4 &row, const NiPoint4 &src) {
  SetRow(row, src.v.x, src.v.y, src.v.z, src.v.w);
}
static inline __m128 Vector(const NiPoint4 &p) { return _mm_load_ps(p.m_pt); }
static inline bool EqualRow(const NiPoint4 &row, const NiPoint4 &p) {
  enum { allTrue = 0x80, allFalse = 0x20 };
  int mask = _mm_movemask_ps(_mm_cmpeq_ps(Vector(row), Vector(p)));
  unsigned conditions = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
  return (conditions & allTrue) != 0;
}
static inline bool Equal(const NiMatrix3 &a, const NiMatrix3 &b) {
  return EqualRow(a.m_pEntry[0], b.m_pEntry[0]) && EqualRow(a.m_pEntry[1], b.m_pEntry[1]) &&
         EqualRow(a.m_pEntry[2], b.m_pEntry[2]);
}
static inline void CopyRotation(NiMatrix3 &dst, const NiMatrix3 &src) {
  _mm_store_ps(dst.m_pEntry[0].m_pt, Vector(src.m_pEntry[0]));
  _mm_store_ps(dst.m_pEntry[1].m_pt, Vector(src.m_pEntry[1]));
  _mm_store_ps(dst.m_pEntry[2].m_pt, Vector(src.m_pEntry[2]));
}
static inline void TransposeRotation(NiMatrix3 &result, const NiMatrix3 &m) {
  __m128 a = Vector(m.m_pEntry[0]), b = Vector(m.m_pEntry[1]), c = Vector(m.m_pEntry[2]);
  __m128 ab = _mm_shuffle_ps(a, b, 0x44), cd = _mm_shuffle_ps(c, DAT_142c48f50, 0x44);
  __m128 abHigh = _mm_shuffle_ps(a, b, 0xee), cdHigh = _mm_shuffle_ps(c, DAT_142c48f50, 0xee);
  _mm_store_ps(result.m_pEntry[0].m_pt, _mm_shuffle_ps(ab, cd, 0x88));
  _mm_store_ps(result.m_pEntry[1].m_pt, _mm_shuffle_ps(ab, cd, 0xdd));
  _mm_store_ps(result.m_pEntry[2].m_pt, _mm_shuffle_ps(abHigh, cdHigh, 0x88));
}
struct BoneData {
  NiMatrix3 kLocalBoneRotation;
  NiPoint3 kWorldBoneDir;
  unsigned uiParentWorldBoneRotationIndex;
};
extern const NiMatrix3 DAT_143848810;
extern char DAT_142c4a948[], DAT_142c496c8[];
struct ArrayFunctor {
  void *vtable;
  BSTArrayHeapAllocator *allocator;
};

template <class T> static inline T &At(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned i) {
  return static_cast<T *>(array.data)[i];
}
static __forceinline unsigned Find(BSTArray<NiMatrix3, BSTArrayHeapAllocator> &array,
                                   const NiMatrix3 &value) {
  unsigned found = ~0u;
  const unsigned count = array.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i)
    if (Equal(At(array, i), value))
      found = i;
  return found;
}
// The rotation array resets the allocator vtable after adding a slot.
static inline unsigned Append(BSTArray<NiMatrix3, BSTArrayHeapAllocator> &array,
                              const NiMatrix3 &value) {
  ArrayFunctor f = {DAT_142c4a948, &array};
  unsigned i = array.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                      array.capacity, sizeof(NiMatrix3));
  f.vtable = DAT_142c496c8;
  if (i != ~0u) {
    NiMatrix3 *dst = new (&At(array, i)) NiMatrix3;
    if (dst)
      CopyRotation(*dst, value);
  }
  return i;
}
extern unsigned FUN_140698290(BSTArray<NiMatrix3, BSTArrayHeapAllocator> *, const NiMatrix3 &);
struct OBJ_TREE {
  float fTrunkFlexibility, fBranchFlexibility, fTrunkAmplitude, fFrontAmplitude, fBackAmplitude,
      fSideAmplitude, fFrontFrequency, fBackFrequency, fSideFrequency, fLeafFlexibility,
      fLeafAmplitude, fLeafFrequency;
};
class BaseTreeData {
public:
  long refCount;
  BSTArray<BoneData, BSTArrayHeapAllocator> kBranchBoneData;
  BSTArray<NiMatrix3, BSTArrayHeapAllocator> kParentWorldBoneRotations;
  BaseTreeData(unsigned);
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class TESObjectTREE {
public:
  char boundModelNameAndProduce[0xd8];
  OBJ_TREE Data;
  BaseTreeData *pBaseData;
};
class NiAVObject : public NiRefObject {
public:
  char objectNET[0x18];
  NiAVObject *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char boundsAndCollision[0x60];
  TESObjectREFR *uiUserData;
};
class BSFadeNode : public NiAVObject {};
class BSTreeNode : public BSFadeNode {
public:
  char fadeAndLeafState[0xa4];
  float fLeafAmplitudeRefr, fLeafFrequency;
  char animationState[0x24];
  BSTArray<NiAVObject *, BSTArrayHeapAllocator> kTrunkBones, kBranchBones;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) : ptr(p) {
    if (p)
      p->IncRefCount();
  }
};
template <class T, class U>
static inline void Emplace(BSTArray<T, BSTArrayHeapAllocator> &array, const U &value) {
  ArrayFunctor f = {DAT_142c4a948, &array};
  unsigned index = array.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                          array.capacity, sizeof(T));
  if (index != ~0u)
    new (&At(array, index)) T(value);
}
class BSTreeManager : public BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer> {
public:
  bool bTreesEnabled, bTreeAnimationsEnabled, m_bForceFullDetail;
  class IQueryCullingCamera;
  IQueryCullingCamera *pICamera;
  BSSpinLock kSkinnedLock, kTreeLock;
  BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator> kSkinnedTreeList;
  void AddSkinnedTree(BSTreeNode *);
};
typedef int SortOrder(const NiAVObject *, const NiAVObject *);
extern SortOrder FUN_140695b20;
extern unsigned FUN_140697470(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, SortOrder &,
                              unsigned, unsigned);
extern void FUN_1406975f0(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, SortOrder &, unsigned,
                          unsigned);
// SetLODMultType receives the fade node and the integer mode 4.
extern void FUN_1427d1d40(BSFadeNode *, int);

static inline float ClampTreeParameter(float v, float limit) {
  float result = limit;
  if (v <= limit) {
    result = v;
    if (v < 0)
      return 0;
  }
  return result;
}

// src: PC_PDB_2019 0x140695000
void BSTreeManager::AddSkinnedTree(BSTreeNode *apTreeNode) {
  if (!bTreesEnabled || !apTreeNode)
    return;
  TESObjectTREE *tree =
      apTreeNode->uiUserData
          ? reinterpret_cast<TESObjectTREE *>(apTreeNode->uiUserData->data.pObjectReference)
          : 0;
  FUN_1427d1d40(apTreeNode, 4);
  BSTArray<NiAVObject *, BSTArrayHeapAllocator> &branches = apTreeNode->kBranchBones;
  if (branches.size > 1) {
    unsigned high = branches.size - 1;
    if (high) {
      unsigned pivot = FUN_140697470(branches, FUN_140695b20, 0, high);
      if (pivot > 0)
        FUN_1406975f0(branches, FUN_140695b20, 0, pivot - 1);
      if (pivot < branches.size - 1)
        FUN_1406975f0(branches, FUN_140695b20, pivot + 1, high);
    }
  }
  if (!tree->pBaseData) {
    unsigned count = apTreeNode->kBranchBones.size;
    BaseTreeData *base = new BaseTreeData(count);
    for (unsigned i = 0; i < count; ++i) {
      BoneData &bone = At(base->kBranchBoneData, i);

      NiAVObject *node = At(branches, i);
      for (int row = 0; row < 3; ++row)
        AssignRow(bone.kLocalBoneRotation.m_pEntry[row], node->m_kLocal.m_Rotate.m_pEntry[row]);

      NiAVObject *parent = At(branches, i)->m_pkParent;

      if (parent) {
        NiMatrix3 parentWorldRot;
        TransposeRotation(parentWorldRot, parent->m_kWorld.m_Rotate);
        unsigned index = Find(base->kParentWorldBoneRotations, parentWorldRot);
        if (index == ~0u)
          index = Append(base->kParentWorldBoneRotations, parentWorldRot);
        bone.uiParentWorldBoneRotationIndex = index;
      } else {
        unsigned index = Find(base->kParentWorldBoneRotations, DAT_143848810);
        if (index == ~0u)
          index = FUN_140698290(&base->kParentWorldBoneRotations, DAT_143848810);
        bone.uiParentWorldBoneRotationIndex = index;
      }

      const NiTransform &world = At(branches, i)->m_kWorld;
      NiTransform worldtrans;
      CopyRotation(worldtrans.m_Rotate, world.m_Rotate);
      // Translation and scale occupy the final aligned row.
      _mm_store_ps(&worldtrans.m_Translate.x, _mm_load_ps(&world.m_Translate.x));
      bone.kWorldBoneDir.x = worldtrans.m_Rotate.m_pEntry[0].v.x;
      bone.kWorldBoneDir.y = worldtrans.m_Rotate.m_pEntry[0].v.y;
      bone.kWorldBoneDir.z = worldtrans.m_Rotate.m_pEntry[0].v.z;
    }
    _InterlockedIncrement(&base->refCount);
    OBJ_TREE &data = tree->Data;
    data.fTrunkAmplitude = data.fTrunkFlexibility * 0.1f * 0.4f;
    float flex = data.fBranchFlexibility * 0.1f;
    data.fBackAmplitude = ClampTreeParameter(flex * 0.4f, 0.4f);
    data.fFrontAmplitude = data.fBackAmplitude * 0.75f;
    data.fSideAmplitude = data.fBackAmplitude * 0.85f;
    // Store the base pointer between the paired frequencies and the side frequency.
    float freq = ClampTreeParameter(flex * 5.0f, 5.0f);
    data.fFrontFrequency = freq;
    data.fBackFrequency = freq;
    tree->pBaseData = base;
    data.fSideFrequency = freq * 0.8f;
  } else {
    _InterlockedIncrement(&tree->pBaseData->refCount);
  }
  if (bTreeAnimationsEnabled) {
    apTreeNode->fLeafAmplitudeRefr = tree->Data.fLeafAmplitude;
    apTreeNode->fLeafFrequency = tree->Data.fLeafFrequency;
  } else {
    apTreeNode->fLeafAmplitudeRefr = 0;
    apTreeNode->fLeafFrequency = 0;
  }
  BSAutoLock<BSSpinLock> lock(kSkinnedLock);
  Emplace(kSkinnedTreeList, apTreeNode);
}
}   // namespace f4m_140695000
