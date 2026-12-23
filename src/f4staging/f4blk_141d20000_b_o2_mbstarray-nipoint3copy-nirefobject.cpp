// src/f4staging/f4blk_141d20000_b_o2_mbstarray-nipoint3copy-nirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <new>
#include <string.h>

// @f4 0x141d2bd80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_141d2bd80 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiObject : public NiRefObject {
protected:
  NiObject();
};

class NiAVObject {
public:
  struct Dispatch {
    void *objectMethods[4];
    NiAVObject *(*AsNode)(const NiAVObject *);
    void *nodeMethod;
    NiAVObject *(*AsFadeNode)(NiAVObject *);
    void *sceneMethods[39];
    NiAVObject *(*GetObjectByName)(NiAVObject *, const BSFixedString &);
  } *vtable;
  unsigned refCount;
  BSFixedString name;
  void *controllers;
  void *extraData;
  NiAVObject *parent;
};
extern void FUN_141b114f0(BSTAlignedHeapArrayAllocatorBase *);
extern void FUN_141b11790(BSTAlignedHeapArrayAllocatorBase *);
extern void FUN_141b11720(BSTAlignedHeapArrayAllocatorBase *);
struct BoneAllocator
    : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator {
  BoneAllocator() { FUN_141b114f0(this); }
  ~BoneAllocator() { FUN_141b11790(this); }
};
struct NiBound {
  NiPoint3 center;
  float radius;
  void Set(const NiBound &other) {
    float r = other.radius;
    center = other.center;
    radius = r;
  }
};
extern bool FUN_141bb4ff0(void *self, unsigned reserveSize,
                          unsigned initialSize);

namespace BSSkin {
struct BoundTransform {
  NiBound Bound;
  NiTransform Transform;

  NiBound &GetBound() { return Bound; }
  NiTransform &GetTransform() { return Transform; }
};

struct BoundArray : BSTArray<BoundTransform, BoneAllocator> {
  ~BoundArray() {
    if (pBuffer) {
      FUN_141b11720(this);
      size = 0;
    }
  }
  BoundTransform *GetData() const {
    return static_cast<BoundTransform *>(pBuffer);
  }
  BoundTransform *begin() const { return GetData(); }
  BoundTransform &operator[](size_t i) const { return begin()[i]; }
};

static inline void SetComponent(NiPoint4 &row, unsigned index, float value) {
  row.m_pt[index] = value;
}
static inline void SetRow(NiPoint4 &dst, float x, float y, float z, float w) {
  SetComponent(dst, 0, x);
  SetComponent(dst, 1, y);
  SetComponent(dst, 2, z);
  SetComponent(dst, 3, w);
}

static inline NiPoint4 &Row(NiMatrix3 &mat, unsigned i) {
  return mat.m_pEntry[i];
}
static inline const NiPoint4 &Row(const NiMatrix3 &mat, unsigned i) {
  return mat.m_pEntry[i];
}
static inline float Component(const NiPoint4 &row, unsigned index) {
  return row.m_pt[index];
}
static inline void CopyRow(NiPoint4 &dst, const NiPoint4 &src) {
  SetRow(dst, Component(src, 0), Component(src, 1), Component(src, 2),
         Component(src, 3));
}

class BoneData : public NiObject {
public:
  BoundArray DataA;
  void Set(unsigned slot, const NiBound &Bound, const NiTransform &Transform) {
    DataA[slot].GetBound().Set(Bound);
    NiTransform &to = DataA[slot].GetTransform();
    CopyRow(Row(to.m_Rotate, 0), Row(Transform.m_Rotate, 0));
    CopyRow(Row(to.m_Rotate, 1), Row(Transform.m_Rotate, 1));
    CopyRow(Row(to.m_Rotate, 2), Row(Transform.m_Rotate, 2));
    to.m_Translate = Transform.m_Translate;
    to.m_fScale = Transform.m_fScale;
  }
  BoneData(unsigned count) { FUN_141bb4ff0(&DataA, count, count); }
};
} // namespace BSSkin

struct NewBones : BSTArray<const NiAVObject *, BSTArrayHeapAllocator> {
  ~NewBones() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  const NiAVObject **items() const {
    return static_cast<const NiAVObject **>(data);
  }
  void Add(const NiAVObject *bone) {
    unsigned idx;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      idx = AddUninitialized(functor, capacity, sizeof(bone));
    }
    if (idx != ~0u)
      new (&items()[idx]) const NiAVObject *(bone);
  }
};

template <> class NiPointer<BSSkin::BoneData> {
public:
  BSSkin::BoneData *m_pObject;
  BSSkin::BoneData *operator->() const { return m_pObject; }
};
namespace BSSkin {
class Instance : public NiObject {
public:
  struct BoneArray {
    const NiAVObject **data;
    unsigned capacity;
    unsigned allocatorTail;
    unsigned size;
  } BoneA;
  BSTArray<const NiTransform *, BSTArrayHeapAllocator> BoneTransA;
  NiPointer<BoneData> spBoneData;
};
} // namespace BSSkin
typedef BSSkin::Instance SkinInstance;

class BSGeometry {
public:
  uint64_t GetVertexDesc() const;
  char sceneObject[0x140];
  SkinInstance *skin;
  void *rendererData;
  uint64_t vertexDesc;
  unsigned char type;
};
class BSTriShape : public BSGeometry {
public:
  unsigned triangleCount;
  unsigned short vertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess;
class Renderer {
public:
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA);
};
class DynamicTriShape;
class TriShapeDataAccess {
public:
  char vertexBuffer[0x28];
  unsigned char *vertices;
};

} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;
// The two renderer entry points share a signature. The shape type selects one.
extern BSGraphics::TriShapeDataAccess *
FUN_141d0dd30(BSGraphics::Renderer *, BSGraphics::DynamicTriShape *, bool);
extern BSGraphics::TriShapeDataAccess *
FUN_141d0dd50(BSGraphics::Renderer *, BSGraphics::DynamicTriShape *, bool);
namespace BSGraphics {
namespace Utility {
class BSExtendableSkinInstance : public BSSkin::Instance {
public:
  void AppendBones(const BSTArray<const NiAVObject *, BSTArrayHeapAllocator> &,
                   const BSSkin::BoneData &);
};
} // namespace Utility
} // namespace BSGraphics

static inline unsigned char FindBone(const NiAVObject *const *bones,
                                     unsigned count, const BSFixedString &name,
                                     unsigned start) {
  for (unsigned char i = 0; i < count; ++i) {
    if (bones[i]->name.pData == name.pData)
      return static_cast<unsigned char>(start + i);
  }
  return 0xff;
}

namespace BSGraphics {
namespace Utility {
// src: PC_PDB_2019 0x141d2bd80
bool CreateCustomizationRemapData(BSTriShape *apDestTriShape,
                                  BSTriShape *apSrcTriShape,
                                  unsigned char *apDataOut) {
  bool success = true;
  // The output uses the source mesh's skeleton and the destination mesh's
  // weights.
  SkinInstance *dst = apSrcTriShape->skin;
  SkinInstance *src = apDestTriShape->skin;
  uint64_t desc = apDestTriShape->GetVertexDesc();
  unsigned skinOffset = (desc >> 26) & 60;
  TriShapeDataAccess *access =
      apDestTriShape->type != 4
          ? FUN_141d0dd30(
                &DAT_1461e0900,
                static_cast<DynamicTriShape *>(apDestTriShape->rendererData),
                true)
          : FUN_141d0dd50(
                &DAT_1461e0900,
                static_cast<DynamicTriShape *>(apDestTriShape->rendererData),
                true);
  unsigned char *weights = access->vertices + skinOffset;
  size_t stride = (desc * 4) & 60;
  unsigned oldCount = dst->BoneTransA.size, srcCount = src->BoneTransA.size;

  NewBones kdstnewbones;
  BSSkin::BoneData kdstnewbonedata(srcCount);
  MemoryManager::AutoScrapBuffer buffer(srcCount, 8);
  unsigned char *indices = static_cast<unsigned char *>(buffer.pPtr);

  NiAVObject *root = 0;
  for (unsigned char i = 0; i < srcCount; ++i) {
    const NiAVObject *const *bones = src->BoneA.data;
    const BSFixedString &name = bones[i]->name;
    unsigned char index = FindBone(dst->BoneA.data, oldCount, name, 0);
    if (index == 0xff)
      index = FindBone(kdstnewbones.items(), kdstnewbones.size, name, oldCount);
    if (index == 0xff) {
      if (!root) {
        NiAVObject *last =
            dst->BoneA.data[0]->vtable->AsNode(dst->BoneA.data[0]);
        for (root = dst->BoneA.data[0]->parent;
             root && !root->vtable->AsFadeNode(root); root = root->parent)
          last = root;
        if (!root)
          root = last;
      }
      NiAVObject *bone = root->vtable->GetObjectByName(root, name);
      if (bone) {
        kdstnewbones.Add(bone);
        kdstnewbonedata.Set(kdstnewbones.size - 1,
                            src->spBoneData->DataA[i].GetBound(),
                            src->spBoneData->DataA[i].GetTransform());
        index = static_cast<unsigned char>(oldCount + kdstnewbones.size - 1);
      } else {
        success = false;
        index = 0;
      }
    }
    indices[i] = index;
  }

  if (success) {
    if (kdstnewbones.size)
      static_cast<BSExtendableSkinInstance *>(dst)->AppendBones(
          kdstnewbones, kdstnewbonedata);

    unsigned in = 0, out = 0;
    for (unsigned i = 0; i < apSrcTriShape->vertexCount;
         ++i, in += static_cast<unsigned>(stride), out += 12) {
      memcpy_s(apDataOut + out, 8, weights + in, 8);
      apDataOut[out + 8] = indices[weights[in + 8]];
      apDataOut[out + 9] = indices[weights[in + 9]];
      apDataOut[out + 10] = indices[weights[in + 10]];
      const unsigned lastBone = weights[in + 11];
      apDataOut[out + 11] = indices[lastBone];
    }
  }

  DAT_1461e0900.ReleaseTriShapeDataAccess(access);
  return success;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace f4m_141d2bd80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
