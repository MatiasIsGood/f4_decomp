// src/f4staging/f4blk_140ea0000_6_o2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x140ea61b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140ea61b0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class PlayerCamera;
// The camera call passes the offset by reference immediately after the camera pointer.
extern void FUN_14124a6f0(PlayerCamera *self, NiPoint3 &arOffset);
extern PlayerCamera *DAT_1458ceb28;
extern __declspec(thread) unsigned DAT_146a8c9c0;
class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0x800), RenderObjects(0), FadeNodeDepth(0) {}
};

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
  dest.m_pt[0] = src.m_pt[0];
  dest.m_pt[1] = src.m_pt[1];
  dest.m_pt[2] = src.m_pt[2];
  dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
  void SetLocalTransform(const NiTransform &transform) {
    copyRotation(m_kLocal.m_Rotate, transform.m_Rotate);
    m_kLocal.m_Translate = transform.m_Translate;
    m_kLocal.m_fScale = transform.m_fScale;
  }
  void Update(NiUpdateData &arData);
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};
class BSSceneGraph {
public:
  char node[0x140];
  NiPointer<NiCamera> spCamera;
};
extern NiPointer<BSSceneGraph> DAT_145aa4358;
struct RefMethods {
  void *beforeGet3D[139];
  NiAVObject *(*Get3D)(TESObjectREFR *, bool);
};
class PlayerCharacter : public Actor {
public:
  void Update3rdPSceneGraph();
};

// src: PC_PDB_2019 0x140ea61b0
void PlayerCharacter::Update3rdPSceneGraph() {
  const RefMethods *methods = *reinterpret_cast<const RefMethods *const *>(this);
  NiAVObject *root = methods->Get3D(this, false);
  if (root) {
    NiPoint3 rootOffset;
    FUN_14124a6f0(DAT_1458ceb28, rootOffset);
    NiTransform localTrans;
    struct PackedTransform {
      __m128 row[4];
    } rows;
    rows.row[0] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[0].m_pt);
    rows.row[1] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[1].m_pt);
    rows.row[2] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[2].m_pt);
    // Q14: Initialize scale between the basis and translation loads.
    localTrans.m_fScale = 1.0f;
    rows.row[3] = _mm_load_ps(&root->m_kLocal.m_Translate.x);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[0].m_pt, rows.row[0]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[1].m_pt, rows.row[1]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[2].m_pt, rows.row[2]);
    _mm_store_ps(&localTrans.m_Translate.x, rows.row[3]);
    rootOffset = localTrans.m_Rotate * rootOffset;
    localTrans.m_Translate += rootOffset;
    root->SetLocalTransform(localTrans);
    {
      unsigned previous = DAT_146a8c9c0;
      DAT_146a8c9c0 = 102;
      NiUpdateData updateData;
      updateData.pCamera = DAT_145aa4358->spCamera;
      root->Update(updateData);
      DAT_146a8c9c0 = previous;
    }
    localTrans.m_Translate -= rootOffset;
    root->SetLocalTransform(localTrans);
  }
}
}   // namespace f4m_140ea61b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
